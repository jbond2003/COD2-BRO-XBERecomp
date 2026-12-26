// qcommon / qcommon_fs: decompiled functions of this engine module, gathered from the batches they were done in
// (each part below keeps its batch's notes). Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine
// (GPL-2.0-or-later, used here under GPL-3.0); the code is rebuilt from the game's own code.
#include <cmath>
#include "decomp/fpu.h"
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

}  // namespace
}  // namespace
namespace decomp::exact {
using regs::R32, regs::W32, regs::R16, regs::W16, regs::R8, regs::W8, regs::F, regs::Push, regs::Pop, regs::CallAt, regs::Jump, regs::Ret,
    regs::LoadSS, regs::SetLow8, regs::SetHigh8, regs::SetLow16;
// Pain_ForwardToOwner (00250B70): pain callback - health back to 99999, the damage to the owner (handle +0x1a0).
static void Pain_ForwardToOwner(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.esp + 0x4u);  // 00250B70 mov eax, [esp+0x04]
    c.ecx = R32(c.eax + 0x1A0u);  // 00250B74 mov ecx, [eax+0x1A0]
    W32(c.eax + 0x350u, 0x1869Fu);  // 00250B7A mov dword ptr [eax+0x350], 0x1869F
    c.eax = c.ecx;  // 00250B84 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00250B86 and eax, 0xFFF
    c.edx = 0u;  // 00250B8B xor edx, edx
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00250BAB;  // 00250B92 jnl 0x00250BAB
    Push(c, c.esi);  // 00250B94 push esi
    c.esi = R32(c.eax * 8 + 0x97A96Cu);  // 00250B95 mov esi, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00250B9C shr ecx, 0x0C
    ua = c.ecx; ub = c.esi;
    c.esi = Pop(c);  // 00250BA1 pop esi
    if (ua != ub) goto loc_00250BAB;  // 00250BA2 jnz 0x00250BAB
    c.edx = R32(c.eax * 8 + 0x97A968u);  // 00250BA4 mov edx, [eax*8+0x97A968]
loc_00250BAB:
    c.eax = R32(c.edx + 0x29Cu);  // 00250BAB mov eax, [edx+0x29C]
    if (c.eax != 0) {  // 00250BB3 jz 0x00250BE0
        c.eax = R32(c.esp + 0x1Cu);  // 00250BB5 mov eax, [esp+0x1C]
        c.ecx = R32(c.esp + 0x14u);  // 00250BB9 mov ecx, [esp+0x14]
        Push(c, 0xFFFFFFFFu);  // 00250BBD push 0xFFFFFFFF
        Push(c, c.eax);  // 00250BBF push eax
        c.eax = R32(c.esp + 0x14u);  // 00250BC0 mov eax, [esp+0x14]
        Push(c, c.ecx);  // 00250BC4 push ecx
        c.ecx = R32(c.esp + 0x24u);  // 00250BC5 mov ecx, [esp+0x24]
        Push(c, 0x0u);  // 00250BC9 push 0x00
        Push(c, c.eax);  // 00250BCB push eax
        c.eax = R32(c.esp + 0x1Cu);  // 00250BCC mov eax, [esp+0x1C]
        Push(c, c.ecx);  // 00250BD0 push ecx
        Push(c, c.eax);  // 00250BD1 push eax
        Push(c, c.eax);  // 00250BD2 push eax
        c.eax = R32(c.esp + 0x30u);  // 00250BD3 mov eax, [esp+0x30]
        Push(c, c.edx);  // 00250BD7 push edx
        CallAt(c, 0x00250340, 0x00250BDD);  // 00250BD8 call 0x00250340
        c.esp = c.esp + 0x24u;  // 00250BDD add esp, 0x24
    }
    return Ret(c);  // 00250BE0 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(00250B70) { decomp::exact::Pain_ForwardToOwner(ctx); }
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

}  // namespace
}  // namespace
namespace decomp::exact {
// FS_ShutdownPackBuffers (0028BC10): File_ShutdownDevices, then the file system memory pointer (0x0095f63c)
// cleared.
static void FS_ShutdownPackBuffers(X86Context& c) {
    CallAt(c, 0x000C9910, 0x0028BC15);  // 0028BC10 call 0x000C9910
    W32(0x95F63Cu, 0x0u);  // 0028BC15 mov dword ptr [0x0095F63C], 0x00
    return Ret(c);  // 0028BC1F ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0028BC10) { decomp::exact::FS_ShutdownPackBuffers(ctx); }
namespace decomp::exact {
// Nfl_PrintWarning (0028BC20): / 0x0028bc30 (text in EAX): printf "NFL WARNING: %s\n" / "NFL ERROR: %s\n".
static void Nfl_PrintWarning(X86Context& c) {
    Push(c, c.eax);  // 0028BC20 push eax
    Push(c, 0x83832Cu);  // 0028BC21 push 0x83832C
    CallAt(c, 0x001EFC4D, 0x0028BC2B);  // 0028BC26 call 0x001EFC4D
    c.esp = c.esp + 0x8u;  // 0028BC2B add esp, 0x08
    return Ret(c);  // 0028BC2E ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0028BC20) { decomp::exact::Nfl_PrintWarning(ctx); }
namespace decomp::exact {
// Nfl_PrintError (0028BC30)
static void Nfl_PrintError(X86Context& c) {
    Push(c, c.eax);  // 0028BC30 push eax
    Push(c, 0x838340u);  // 0028BC31 push 0x838340
    CallAt(c, 0x001EFC4D, 0x0028BC3B);  // 0028BC36 call 0x001EFC4D
    c.esp = c.esp + 0x8u;  // 0028BC3B add esp, 0x08
    return Ret(c);  // 0028BC3E ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0028BC30) { decomp::exact::Nfl_PrintError(ctx); }
namespace decomp::exact {
// Com_Shutdown (0029C5B0): Q3's Com_Shutdown - the ring flag and name cleared, logfile and com_journalFile closed.
static void Com_Shutdown(X86Context& c) {
    c.eax = R32(0x95F590u);  // 0029C5B0 mov eax, [0x0095F590]
    if (c.eax != 0) {  // 0029C5B7 jz 0x0029C5C3
        W32(0x95F590u, 0x0u);  // 0029C5B9 mov dword ptr [0x0095F590], 0x00
    }
    c.eax = R32(0x965CE8u);  // 0029C5C3 mov eax, [0x00965CE8]
    if (c.eax == 0) goto loc_0029C5E0;  // 0029C5CA jz 0x0029C5E0
    c.eax = c.eax + 0x6u;  // 0029C5CC add eax, 0x06
    if (c.eax == 0) goto loc_0029C5E0;  // 0029C5CF jz 0x0029C5E0
    if (uint32_t(R8(c.eax)) == 0x0u) goto loc_0029C5E0;  // 0029C5D4 jz 0x0029C5E0
    c.ecx = 0x965CE8u;  // 0029C5D6 mov ecx, 0x965CE8
    CallAt(c, 0x0011D660, 0x0029C5E0);  // 0029C5DB call 0x0011D660
loc_0029C5E0:
    c.eax = R32(0x9476FCu);  // 0029C5E0 mov eax, [0x009476FC]
    if (c.eax != 0) {  // 0029C5E7 jz 0x0029C5FC
        Push(c, c.eax);  // 0029C5E9 push eax
        CallAt(c, 0x00297D70, 0x0029C5EF);  // 0029C5EA call 0x00297D70
        c.esp = c.esp + 0x4u;  // 0029C5EF add esp, 0x04
        W32(0x9476FCu, 0x0u);  // 0029C5F2 mov dword ptr [0x009476FC], 0x00
    }
    c.eax = R32(0x93FCE0u);  // 0029C5FC mov eax, [0x0093FCE0]
    if (c.eax != 0) {  // 0029C603 jz 0x0029C618
        Push(c, c.eax);  // 0029C605 push eax
        CallAt(c, 0x00297D70, 0x0029C60B);  // 0029C606 call 0x00297D70
        c.esp = c.esp + 0x4u;  // 0029C60B add esp, 0x04
        W32(0x93FCE0u, 0x0u);  // 0029C60E mov dword ptr [0x0093FCE0], 0x00
    }
    return Ret(c);  // 0029C618 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0029C5B0) { decomp::exact::Com_Shutdown(ctx); }
namespace decomp::exact {
// FS_FileExists (0029D4A0): (pointer table 0x002f115b only): 1 when fopen(homepath/gamedir/name, "rb") succeeds.
static void FS_FileExists(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 0029D4A0 mov ecx, [esp+0x04]
    c.edx = R32(0x947798u);  // 0029D4A4 mov edx, [0x00947798]
    c.esp = c.esp - 0x80u;  // 0029D4AA sub esp, 0x80
    Push(c, 0x0u);  // 0029D4B0 push 0x00
    c.eax = c.esp + 0x4u;  // 0029D4B2 lea eax, [esp+0x04]
    Push(c, c.eax);  // 0029D4B6 push eax
    Push(c, c.ecx);  // 0029D4B7 push ecx
    c.ecx = R32(c.edx + 0x4u);  // 0029D4B8 mov ecx, [edx+0x04]
    c.eax = 0x93FC30u;  // 0029D4BB mov eax, 0x93FC30
    CallAt(c, 0x00297EF0, 0x0029D4C5);  // 0029D4C0 call 0x00297EF0
    c.eax = c.esp + 0xCu;  // 0029D4C5 lea eax, [esp+0x0C]
    Push(c, 0x838080u);  // 0029D4C9 push 0x838080
    Push(c, c.eax);  // 0029D4CE push eax
    CallAt(c, 0x001EFFB3, 0x0029D4D4);  // 0029D4CF call 0x001EFFB3
    c.esp = c.esp + 0x14u;  // 0029D4D4 add esp, 0x14
    if (c.eax != 0) {  // 0029D4D9 jz 0x0029D4F0
        Push(c, c.eax);  // 0029D4DB push eax
        CallAt(c, 0x001F0790, 0x0029D4E1);  // 0029D4DC call 0x001F0790
        c.esp = c.esp + 0x4u;  // 0029D4E1 add esp, 0x04
        c.eax = 0x1u;  // 0029D4E4 mov eax, 0x01
        c.esp = c.esp + 0x80u;  // 0029D4E9 add esp, 0x80
        return Ret(c);  // 0029D4EF ret
    }
    c.eax = 0u;  // 0029D4F0 xor eax, eax
    c.esp = c.esp + 0x80u;  // 0029D4F2 add esp, 0x80
    return Ret(c);  // 0029D4F8 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0029D4A0) { decomp::exact::FS_FileExists(ctx); }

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

}  // namespace

// the record in esi; it is returned in eax
namespace decomp::exact {
// CM_WorldTrees_Construct: the world trees record (0x0095f4fc; vtable 0x00832788, first its base's 0x00838220)
// registered in the list of up to 20 (0x009719f8 count, 0x009719fc the list), its debug draw 0x0001d0d0 on the list of
// up to 32 (0x00988780 count, 0x00988784 the list), the rest (+4 .. +0x19c) zeroed and the command 0x00833520 added
// (Cmd_AddCommand 0x002ba5c0, handler 0x002afb90)
static void CM_WorldTrees_Construct(X86Context& c) {
    W32(c.esi, 0x838220u);  // 002D8A10 mov dword ptr [esi], 0x838220
    c.eax = R32(0x9719F8u);  // 002D8A16 mov eax, [0x009719F8]
    if (int32_t(c.eax) < int32_t(0x14u)) {  // 002D8A1E jnl 0x002D8A2D
        W32(c.eax * 4 + 0x9719FCu, c.esi);  // 002D8A20 mov [eax*4+0x9719FC], esi
        W32(0x9719F8u, R32(0x9719F8u) + 1u);  // 002D8A27 inc [0x009719F8]
    }
    W32(c.esi, 0x832788u);  // 002D8A2D mov dword ptr [esi], 0x832788
    c.eax = R32(0x988780u);  // 002D8A33 mov eax, [0x00988780]
    if (int32_t(c.eax) < int32_t(0x20u)) {  // 002D8A3B jnl 0x002D8A4E
        W32(c.eax * 4 + 0x988784u, 0x1D0D0u);  // 002D8A3D mov dword ptr [eax*4+0x988784], 0x1D0D0
        W32(0x988780u, R32(0x988780u) + 1u);  // 002D8A48 inc [0x00988780]
    }
    Push(c, c.edi);  // 002D8A4E push edi
    W32(c.esi + 0xCu, 0x0u);  // 002D8A4F mov dword ptr [esi+0x0C], 0x00
    c.eax = 0u;  // 002D8A56 xor eax, eax
    c.edi = c.esi + 0x10u;  // 002D8A58 lea edi, [esi+0x10]
    c.ecx = 0x63u;  // 002D8A5B mov ecx, 0x63
    x86_rep_stos(c, kernel::g_base, 4);  // 002D8A60 rep stosd
    c.eax = c.esi + 0x4u;  // 002D8A62 lea eax, [esi+0x04]
    c.ecx = 0u;  // 002D8A65 xor ecx, ecx
    c.edx = c.eax;  // 002D8A67 mov edx, eax
    W32(c.edx, c.ecx);  // 002D8A69 mov [edx], ecx
    W32(c.edx + 0x4u, c.ecx);  // 002D8A6B mov [edx+0x04], ecx
    c.edi = R32(c.eax);  // 002D8A6E mov edi, [eax]
    Push(c, 0x2AFB90u);  // 002D8A70 push 0x2AFB90
    c.edi = c.edi & 0xFFFFFFFEu;  // 002D8A75 and edi, 0xFFFFFFFE
    Push(c, 0x833520u);  // 002D8A78 push 0x833520
    W32(c.eax, c.edi);  // 002D8A7D mov [eax], edi
    CallAt(c, 0x002BA5C0, 0x002D8A84);  // 002D8A7F call 0x002BA5C0
    c.esp = c.esp + 0x8u;  // 002D8A84 add esp, 0x08
    c.eax = c.esi;  // 002D8A87 mov eax, esi
    c.edi = Pop(c);  // 002D8A89 pop edi
    return Ret(c);  // 002D8A8A ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002D8A10) { decomp::exact::CM_WorldTrees_Construct(ctx); }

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
namespace decomp::exact {
static void Bounds_AddPoints8(X86Context& c) {
    Push(c, c.ebp);  // 0023C400 push ebp
    c.ebp = c.esp;  // 0023C401 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 0023C403 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x1Cu;  // 0023C406 sub esp, 0x1C
    Push(c, c.ebx);  // 0023C409 push ebx
    c.ebx = 0u;  // 0023C40A xor ebx, ebx
    c.esp = c.esp;  // 0023C40C lea esp, [esp]
loc_0023C410:
    if (((c.ebx & 0xFF) & 0x4u) != 0) {  // 0023C413 jz 0x0023C41B
        LoadSS(c, 2, R32(c.edi));  // 0023C415 movss xmm2, dword ptr [edi]
        goto loc_0023C420;  // 0023C419 jmp 0x0023C420
    }
    LoadSS(c, 2, R32(c.edi + 0x10u));  // 0023C41B movss xmm2, dword ptr [edi+0x10]
loc_0023C420:
    if (((c.ebx & 0xFF) & 0x2u) != 0) {  // 0023C423 jz 0x0023C42C
        LoadSS(c, 0, R32(c.edi + 0x4u));  // 0023C425 movss xmm0, dword ptr [edi+0x04]
        goto loc_0023C431;  // 0023C42A jmp 0x0023C431
    }
    LoadSS(c, 0, R32(c.edi + 0x14u));  // 0023C42C movss xmm0, dword ptr [edi+0x14]
loc_0023C431:
    if (((c.ebx & 0xFF) & 0x1u) != 0) {  // 0023C434 jz 0x0023C43D
        LoadSS(c, 1, R32(c.edi + 0x8u));  // 0023C436 movss xmm1, dword ptr [edi+0x08]
        goto loc_0023C442;  // 0023C43B jmp 0x0023C442
    }
    LoadSS(c, 1, R32(c.edi + 0x18u));  // 0023C43D movss xmm1, dword ptr [edi+0x18]
loc_0023C442:
    LoadSS(c, 3, R32(c.esi));  // 0023C442 movss xmm3, dword ptr [esi]
    c.eax = R32(c.ebp + 0x8u);  // 0023C446 mov eax, [ebp+0x08]
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 0023C449 mulss xmm3, xmm2
    c.xmm[4] = c.xmm[1];  // 0023C44D movaps xmm4, xmm1
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], F(c.esi + 0x18u));  // 0023C450 mulss xmm4, [esi+0x18]
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[4].f[0]);  // 0023C455 addss xmm3, xmm4
    c.xmm[4] = c.xmm[0];  // 0023C459 movaps xmm4, xmm0
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], F(c.esi + 0xCu));  // 0023C45C mulss xmm4, [esi+0x0C]
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[4].f[0]);  // 0023C461 addss xmm3, xmm4
    LoadSS(c, 4, R32(c.esi + 0x1Cu));  // 0023C465 movss xmm4, dword ptr [esi+0x1C]
    W32(c.esp + 0x10u, c.xmm[3].u[0]);  // 0023C46A movss [esp+0x10], xmm3
    LoadSS(c, 3, R32(c.esi + 0x10u));  // 0023C470 movss xmm3, dword ptr [esi+0x10]
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[0].f[0]);  // 0023C475 mulss xmm3, xmm0
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esi + 0x14u));  // 0023C479 mulss xmm0, [esi+0x14]
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[1].f[0]);  // 0023C47E mulss xmm4, xmm1
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[4].f[0]);  // 0023C482 addss xmm3, xmm4
    LoadSS(c, 4, R32(c.esi + 0x4u));  // 0023C486 movss xmm4, dword ptr [esi+0x04]
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[2].f[0]);  // 0023C48B mulss xmm4, xmm2
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[4].f[0]);  // 0023C48F addss xmm3, xmm4
    W32(c.esp + 0x14u, c.xmm[3].u[0]);  // 0023C493 movss [esp+0x14], xmm3
    LoadSS(c, 3, R32(c.esi + 0x20u));  // 0023C499 movss xmm3, dword ptr [esi+0x20]
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[1].f[0]);  // 0023C49E mulss xmm3, xmm1
    LoadSS(c, 1, R32(c.esi + 0x8u));  // 0023C4A2 movss xmm1, dword ptr [esi+0x08]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 0023C4A7 mulss xmm1, xmm2
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[1].f[0]);  // 0023C4AB addss xmm3, xmm1
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[0].f[0]);  // 0023C4AF addss xmm3, xmm0
    c.ecx = c.esp + 0x10u;  // 0023C4B3 lea ecx, [esp+0x10]
    W32(c.esp + 0x18u, c.xmm[3].u[0]);  // 0023C4B7 movss [esp+0x18], xmm3
    CallAt(c, 0x00029380, 0x0023C4C2);  // 0023C4BD call 0x00029380
    c.ebx = c.ebx + 1u;  // 0023C4C2 inc ebx
    if (int32_t(c.ebx) < int32_t(0x8u)) goto loc_0023C410;  // 0023C4C6 jl 0x0023C410
    c.ebx = Pop(c);  // 0023C4CC pop ebx
    c.esp = c.ebp;  // 0023C4CD mov esp, ebp
    c.ebp = Pop(c);  // 0023C4CF pop ebp
    return Ret(c);  // 0023C4D0 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0023C400) { decomp::exact::Bounds_AddPoints8(ctx); }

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

}  // namespace
}  // namespace
namespace decomp::exact {
// Msg_Clear (002AA800): (EAX message): its cursor (+0xC) and size (+0x0) cleared (in: EAX)
static void Msg_Clear(X86Context& c) {
    W32(c.eax + 0xCu, 0x0u);  // 002AA800 mov dword ptr [eax+0x0C], 0x00
    W32(c.eax, 0x0u);  // 002AA807 mov dword ptr [eax], 0x00
    return Ret(c);  // 002AA80D ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002AA800) { decomp::exact::Msg_Clear(ctx); }
namespace decomp::exact {
// Netchan_Process (002B13B0): a received packet: its sequence read and checked against the channel's, out of order
// and duplicate packets dropped (in: EAX, EBX)
static void Netchan_Process(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.esi);  // 002B13B0 push esi
    c.esi = c.eax;  // 002B13B1 mov esi, eax
    Push(c, c.edi);  // 002B13B3 push edi
    c.eax = c.ebx;  // 002B13B4 mov eax, ebx
    W32(c.ebx + 0x10u, 0x0u);  // 002B13B6 mov dword ptr [ebx+0x10], 0x00
    CallAt(c, 0x002AA5B0, 0x002B13C2);  // 002B13BD call 0x002AA5B0
    c.edi = c.eax;  // 002B13C2 mov edi, eax
    if (R32(c.esi) == 0x1u) {  // 002B13C7 jnz 0x002B13CD
        W32(c.ebx + 0x10u, R32(c.ebx + 0x10u) + 0x2u);  // 002B13C9 add dword ptr [ebx+0x10], 0x02
    }
    c.eax = R32(c.esi + 0x20u);  // 002B13CD mov eax, [esi+0x20]
    if (int32_t(c.edi) > int32_t(c.eax)) goto loc_002B141E;  // 002B13D2 jnle 0x002B141E
    c.eax = R32(0x935118u);  // 002B13D4 mov eax, [0x00935118]
    c.ecx = R32(c.eax + 0x20u);  // 002B13D9 mov ecx, [eax+0x20]
    if (c.ecx == 0) {  // 002B13DE jnz 0x002B13ED
        c.ecx = R32(0x927C30u);  // 002B13E0 mov ecx, [0x00927C30]
        c.eax = R32(c.ecx + 0x20u);  // 002B13E6 mov eax, [ecx+0x20]
        if (c.eax == 0) goto loc_002B1419;  // 002B13EB jz 0x002B1419
    }
    c.esi = c.esi + 0x8u;  // 002B13ED add esi, 0x08
    c.eax = R32(c.esi);  // 002B13F0 mov eax, [esi]
    c.ecx = R32(c.esi + 0x4u);  // 002B13F2 mov ecx, [esi+0x04]
    c.esp = c.esp - 0x14u;  // 002B13F5 sub esp, 0x14
    c.edx = c.esp;  // 002B13F8 mov edx, esp
    W32(c.edx, c.eax);  // 002B13FA mov [edx], eax
    c.eax = R32(c.esi + 0x8u);  // 002B13FC mov eax, [esi+0x08]
    W32(c.edx + 0x4u, c.ecx);  // 002B13FF mov [edx+0x04], ecx
    c.ecx = R32(c.esi + 0xCu);  // 002B1402 mov ecx, [esi+0x0C]
    W32(c.edx + 0x8u, c.eax);  // 002B1405 mov [edx+0x08], eax
    c.eax = R32(c.esi + 0x10u);  // 002B1408 mov eax, [esi+0x10]
    W32(c.edx + 0xCu, c.ecx);  // 002B140B mov [edx+0x0C], ecx
    W32(c.edx + 0x10u, c.eax);  // 002B140E mov [edx+0x10], eax
    CallAt(c, 0x002AA2F0, 0x002B1416);  // 002B1411 call 0x002AA2F0
    c.esp = c.esp + 0x14u;  // 002B1416 add esp, 0x14
loc_002B1419:
    c.eax = 0u;  // 002B1419 xor eax, eax
    c.edi = Pop(c);  // 002B141B pop edi
    c.esi = Pop(c);  // 002B141C pop esi
    return Ret(c);  // 002B141D ret
loc_002B141E:
    c.ecx = c.edi;  // 002B141E mov ecx, edi
    c.ecx = c.ecx - c.eax;  // 002B1420 sub ecx, eax
    c.eax = c.ecx - 0x1u;  // 002B1422 lea eax, [ecx-0x01]
    ua = c.eax;
    W32(c.esi + 0x4u, c.eax);  // 002B1427 mov [esi+0x04], eax
    if (int32_t(ua) <= 0) goto loc_002B1471;  // 002B142A jle 0x002B1471
    c.edx = R32(0x935118u);  // 002B142C mov edx, [0x00935118]
    c.eax = R32(c.edx + 0x20u);  // 002B1432 mov eax, [edx+0x20]
    if (c.eax == 0) {  // 002B1437 jnz 0x002B1445
        c.eax = R32(0x927C30u);  // 002B1439 mov eax, [0x00927C30]
        c.ecx = R32(c.eax + 0x20u);  // 002B143E mov ecx, [eax+0x20]
        if (c.ecx == 0) goto loc_002B1471;  // 002B1443 jz 0x002B1471
    }
    c.ecx = c.esi + 0x8u;  // 002B1445 lea ecx, [esi+0x08]
    c.eax = R32(c.ecx);  // 002B1448 mov eax, [ecx]
    c.esp = c.esp - 0x14u;  // 002B144A sub esp, 0x14
    c.edx = c.esp;  // 002B144D mov edx, esp
    W32(c.edx, c.eax);  // 002B144F mov [edx], eax
    c.eax = R32(c.ecx + 0x4u);  // 002B1451 mov eax, [ecx+0x04]
    W32(c.edx + 0x4u, c.eax);  // 002B1454 mov [edx+0x04], eax
    c.eax = R32(c.ecx + 0x8u);  // 002B1457 mov eax, [ecx+0x08]
    W32(c.edx + 0x8u, c.eax);  // 002B145A mov [edx+0x08], eax
    c.eax = R32(c.ecx + 0xCu);  // 002B145D mov eax, [ecx+0x0C]
    c.ecx = R32(c.ecx + 0x10u);  // 002B1460 mov ecx, [ecx+0x10]
    W32(c.edx + 0xCu, c.eax);  // 002B1463 mov [edx+0x0C], eax
    W32(c.edx + 0x10u, c.ecx);  // 002B1466 mov [edx+0x10], ecx
    CallAt(c, 0x002AA2F0, 0x002B146E);  // 002B1469 call 0x002AA2F0
    c.esp = c.esp + 0x14u;  // 002B146E add esp, 0x14
loc_002B1471:
    W32(c.esi + 0x20u, c.edi);  // 002B1471 mov [esi+0x20], edi
    c.edi = Pop(c);  // 002B1474 pop edi
    c.eax = 0x1u;  // 002B1475 mov eax, 0x01
    c.esi = Pop(c);  // 002B147A pop esi
    return Ret(c);  // 002B147B ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002B13B0) { decomp::exact::Netchan_Process(ctx); }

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

}  // namespace
}  // namespace

// the mission totals: stdcall (the list, out), ret 8
namespace decomp::exact {
// the profile's mission totals (Profile_SumMissionStats): 17 counters of each mission record (0x48 bytes from list)
// summed over the missions played ([0x8dce44], all 14 when [0x8dce54] is set), an 18th 0, into out. The game counts
// the missions down in its own first argument's slot, which ends 0 when there were any. eax out
static void Profile_SumMissionStats(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x48u;  // 00312E30 sub esp, 0x48
    c.ecx = R32(0x8DCE44u);  // 00312E33 mov ecx, [0x008DCE44]
    c.edx = 0u;  // 00312E39 xor edx, edx
    Push(c, c.ebx);  // 00312E3B push ebx
    Push(c, c.ebp);  // 00312E3C push ebp
    Push(c, c.esi);  // 00312E3D push esi
    Push(c, c.edi);  // 00312E3E push edi
    c.esi = 0u;  // 00312E3F xor esi, esi
    c.edi = 0u;  // 00312E41 xor edi, edi
    c.ebx = 0u;  // 00312E43 xor ebx, ebx
    c.ebp = 0u;  // 00312E45 xor ebp, ebp
    ua = c.ecx; ub = 0x1u;
    W32(c.esp + 0x10u, c.edx);  // 00312E4A mov [esp+0x10], edx
    W32(c.esp + 0x14u, c.esi);  // 00312E4E mov [esp+0x14], esi
    W32(c.esp + 0x18u, c.edi);  // 00312E52 mov [esp+0x18], edi
    W32(c.esp + 0x1Cu, c.ebx);  // 00312E56 mov [esp+0x1C], ebx
    W32(c.esp + 0x20u, c.ebp);  // 00312E5A mov [esp+0x20], ebp
    W32(c.esp + 0x24u, c.edx);  // 00312E5E mov [esp+0x24], edx
    W32(c.esp + 0x28u, c.edx);  // 00312E62 mov [esp+0x28], edx
    W32(c.esp + 0x2Cu, c.edx);  // 00312E66 mov [esp+0x2C], edx
    W32(c.esp + 0x30u, c.edx);  // 00312E6A mov [esp+0x30], edx
    W32(c.esp + 0x34u, c.edx);  // 00312E6E mov [esp+0x34], edx
    W32(c.esp + 0x38u, c.edx);  // 00312E72 mov [esp+0x38], edx
    W32(c.esp + 0x3Cu, c.edx);  // 00312E76 mov [esp+0x3C], edx
    W32(c.esp + 0x40u, c.edx);  // 00312E7A mov [esp+0x40], edx
    W32(c.esp + 0x44u, c.edx);  // 00312E7E mov [esp+0x44], edx
    W32(c.esp + 0x48u, c.edx);  // 00312E82 mov [esp+0x48], edx
    W32(c.esp + 0x4Cu, c.edx);  // 00312E86 mov [esp+0x4C], edx
    W32(c.esp + 0x50u, c.edx);  // 00312E8A mov [esp+0x50], edx
    W32(c.esp + 0x54u, c.edx);  // 00312E8E mov [esp+0x54], edx
    if (int32_t(ua) < int32_t(ub)) goto loc_00312F44;  // 00312E92 jl 0x00312F44
    c.eax = c.ecx;  // 00312E98 mov eax, ecx
    if (uint32_t(R8(0x8DCE54u)) != (c.edx & 0xFF)) {  // 00312EA0 jz 0x00312EA7
        c.eax = 0xEu;  // 00312EA2 mov eax, 0x0E
    }
    if (int32_t(c.eax) <= int32_t(c.edx)) goto loc_00312F44;  // 00312EA9 jle 0x00312F44
    c.ecx = R32(c.esp + 0x5Cu);  // 00312EAF mov ecx, [esp+0x5C]
    c.ecx = c.ecx + 0x8u;  // 00312EB3 add ecx, 0x08
    W32(c.esp + 0x5Cu, c.eax);  // 00312EB6 mov [esp+0x5C], eax
    c.ebx = c.ebx;  // 00312EBA lea ebx, [ebx]
loc_00312EC0:
    c.edx = c.edx + R32(c.ecx - 0x8u);  // 00312EC0 add edx, [ecx-0x08]
    c.esi = c.esi + R32(c.ecx - 0x4u);  // 00312EC3 add esi, [ecx-0x04]
    c.edi = c.edi + R32(c.ecx);  // 00312EC6 add edi, [ecx]
    c.ebx = c.ebx + R32(c.ecx + 0x4u);  // 00312EC8 add ebx, [ecx+0x04]
    c.ebp = c.ebp + R32(c.ecx + 0x8u);  // 00312ECB add ebp, [ecx+0x08]
    c.eax = R32(c.ecx + 0xCu);  // 00312ECE mov eax, [ecx+0x0C]
    W32(c.esp + 0x24u, R32(c.esp + 0x24u) + c.eax);  // 00312ED1 add [esp+0x24], eax
    c.eax = R32(c.ecx + 0x10u);  // 00312ED5 mov eax, [ecx+0x10]
    W32(c.esp + 0x28u, R32(c.esp + 0x28u) + c.eax);  // 00312ED8 add [esp+0x28], eax
    c.eax = R32(c.ecx + 0x14u);  // 00312EDC mov eax, [ecx+0x14]
    W32(c.esp + 0x2Cu, R32(c.esp + 0x2Cu) + c.eax);  // 00312EDF add [esp+0x2C], eax
    c.eax = R32(c.ecx + 0x18u);  // 00312EE3 mov eax, [ecx+0x18]
    W32(c.esp + 0x30u, R32(c.esp + 0x30u) + c.eax);  // 00312EE6 add [esp+0x30], eax
    c.eax = R32(c.ecx + 0x1Cu);  // 00312EEA mov eax, [ecx+0x1C]
    W32(c.esp + 0x34u, R32(c.esp + 0x34u) + c.eax);  // 00312EED add [esp+0x34], eax
    c.eax = R32(c.ecx + 0x20u);  // 00312EF1 mov eax, [ecx+0x20]
    W32(c.esp + 0x38u, R32(c.esp + 0x38u) + c.eax);  // 00312EF4 add [esp+0x38], eax
    c.eax = R32(c.ecx + 0x24u);  // 00312EF8 mov eax, [ecx+0x24]
    W32(c.esp + 0x3Cu, R32(c.esp + 0x3Cu) + c.eax);  // 00312EFB add [esp+0x3C], eax
    c.eax = R32(c.ecx + 0x30u);  // 00312EFF mov eax, [ecx+0x30]
    W32(c.esp + 0x48u, R32(c.esp + 0x48u) + c.eax);  // 00312F02 add [esp+0x48], eax
    c.eax = R32(c.ecx + 0x2Cu);  // 00312F06 mov eax, [ecx+0x2C]
    W32(c.esp + 0x44u, R32(c.esp + 0x44u) + c.eax);  // 00312F09 add [esp+0x44], eax
    c.eax = R32(c.ecx + 0x28u);  // 00312F0D mov eax, [ecx+0x28]
    W32(c.esp + 0x40u, R32(c.esp + 0x40u) + c.eax);  // 00312F10 add [esp+0x40], eax
    c.eax = R32(c.ecx + 0x34u);  // 00312F14 mov eax, [ecx+0x34]
    W32(c.esp + 0x4Cu, R32(c.esp + 0x4Cu) + c.eax);  // 00312F17 add [esp+0x4C], eax
    c.eax = R32(c.ecx + 0x38u);  // 00312F1B mov eax, [ecx+0x38]
    W32(c.esp + 0x50u, R32(c.esp + 0x50u) + c.eax);  // 00312F1E add [esp+0x50], eax
    c.eax = R32(c.esp + 0x5Cu);  // 00312F22 mov eax, [esp+0x5C]
    c.ecx = c.ecx + 0x48u;  // 00312F26 add ecx, 0x48
    c.eax = c.eax - 1u;  // 00312F29 dec eax
    ua = c.eax;
    W32(c.esp + 0x5Cu, c.eax);  // 00312F2A mov [esp+0x5C], eax
    if (ua != 0) goto loc_00312EC0;  // 00312F2E jnz 0x00312EC0
    W32(c.esp + 0x20u, c.ebp);  // 00312F30 mov [esp+0x20], ebp
    W32(c.esp + 0x1Cu, c.ebx);  // 00312F34 mov [esp+0x1C], ebx
    W32(c.esp + 0x18u, c.edi);  // 00312F38 mov [esp+0x18], edi
    W32(c.esp + 0x14u, c.esi);  // 00312F3C mov [esp+0x14], esi
    W32(c.esp + 0x10u, c.edx);  // 00312F40 mov [esp+0x10], edx
loc_00312F44:
    c.eax = R32(c.esp + 0x60u);  // 00312F44 mov eax, [esp+0x60]
    c.esi = c.esp + 0x10u;  // 00312F48 lea esi, [esp+0x10]
    c.edi = c.eax;  // 00312F4C mov edi, eax
    c.ecx = 0x12u;  // 00312F4E mov ecx, 0x12
    x86_rep_movs(c, kernel::g_base, 4);  // 00312F53 rep movsd
    c.edi = Pop(c);  // 00312F55 pop edi
    c.esi = Pop(c);  // 00312F56 pop esi
    c.ebp = Pop(c);  // 00312F57 pop ebp
    c.ebx = Pop(c);  // 00312F58 pop ebx
    c.esp = c.esp + 0x48u;  // 00312F59 add esp, 0x48
    return Ret(c, 0x8);  // 00312F5C ret 0x08
}
}  // namespace decomp::exact
DECOMP_FUNC(00312E30) { decomp::exact::Profile_SumMissionStats(ctx); }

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

}  // namespace
}  // namespace
namespace decomp::exact {
// Mem_InitLargeBlockPools (00234A00): the FX pools cleared and the large block pools added, one per size
static void Mem_InitLargeBlockPools(X86Context& c) {
    CallAt(c, 0x0009C180, 0x00234A05);  // 00234A00 call 0x0009C180
    Push(c, 0x40u);  // 00234A05 push 0x40
    Push(c, 0x1F4u);  // 00234A07 push 0x1F4
    CallAt(c, 0x0009C050, 0x00234A11);  // 00234A0C call 0x0009C050
    Push(c, 0x80u);  // 00234A11 push 0x80
    Push(c, 0x190u);  // 00234A16 push 0x190
    CallAt(c, 0x0009C050, 0x00234A20);  // 00234A1B call 0x0009C050
    Push(c, 0x100u);  // 00234A20 push 0x100
    Push(c, 0x190u);  // 00234A25 push 0x190
    CallAt(c, 0x0009C050, 0x00234A2F);  // 00234A2A call 0x0009C050
    Push(c, 0x200u);  // 00234A2F push 0x200
    Push(c, 0x12Cu);  // 00234A34 push 0x12C
    CallAt(c, 0x0009C050, 0x00234A3E);  // 00234A39 call 0x0009C050
    Push(c, 0x400u);  // 00234A3E push 0x400
    Push(c, 0xC8u);  // 00234A43 push 0xC8
    CallAt(c, 0x0009C050, 0x00234A4D);  // 00234A48 call 0x0009C050
    Push(c, 0x800u);  // 00234A4D push 0x800
    Push(c, 0x64u);  // 00234A52 push 0x64
    CallAt(c, 0x0009C050, 0x00234A59);  // 00234A54 call 0x0009C050
    Push(c, 0xC00u);  // 00234A59 push 0xC00
    Push(c, 0x3Cu);  // 00234A5E push 0x3C
    CallAt(c, 0x0009C050, 0x00234A65);  // 00234A60 call 0x0009C050
    Push(c, 0x1000u);  // 00234A65 push 0x1000
    Push(c, 0x32u);  // 00234A6A push 0x32
    CallAt(c, 0x0009C050, 0x00234A71);  // 00234A6C call 0x0009C050
    c.esp = c.esp + 0x40u;  // 00234A71 add esp, 0x40
    Push(c, 0x1400u);  // 00234A74 push 0x1400
    Push(c, 0x32u);  // 00234A79 push 0x32
    CallAt(c, 0x0009C050, 0x00234A80);  // 00234A7B call 0x0009C050
    Push(c, 0x1800u);  // 00234A80 push 0x1800
    Push(c, 0x1Eu);  // 00234A85 push 0x1E
    CallAt(c, 0x0009C050, 0x00234A8C);  // 00234A87 call 0x0009C050
    Push(c, 0x1C00u);  // 00234A8C push 0x1C00
    Push(c, 0x1Eu);  // 00234A91 push 0x1E
    CallAt(c, 0x0009C050, 0x00234A98);  // 00234A93 call 0x0009C050
    Push(c, 0x2000u);  // 00234A98 push 0x2000
    Push(c, 0x32u);  // 00234A9D push 0x32
    CallAt(c, 0x0009C050, 0x00234AA4);  // 00234A9F call 0x0009C050
    Push(c, 0x4000u);  // 00234AA4 push 0x4000
    Push(c, 0xFu);  // 00234AA9 push 0x0F
    CallAt(c, 0x0009C050, 0x00234AB0);  // 00234AAB call 0x0009C050
    c.esp = c.esp + 0x28u;  // 00234AB0 add esp, 0x28
    return Ret(c);  // 00234AB3 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(00234A00) { decomp::exact::Mem_InitLargeBlockPools(ctx); }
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

}  // namespace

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

}  // namespace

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

// ProfileSave_Dtor: the save in ecx
namespace decomp::exact {
static void ProfileSave_Dtor(X86Context& c) {
    Push(c, c.ebx);  // 003124F0 push ebx
    Push(c, c.esi);  // 003124F1 push esi
    c.ebx = c.ecx;  // 003124F2 mov ebx, ecx
    Push(c, c.edi);  // 003124F4 push edi
    W32(c.ebx, 0x8287DCu);  // 003124F5 mov dword ptr [ebx], 0x8287DC
    c.esi = c.ebx + 0x11C0u;  // 003124FB lea esi, [ebx+0x11C0]
    c.edi = 0x4u;  // 00312501 mov edi, 0x04
loc_00312506:
    c.eax = R32(c.esi);  // 00312506 mov eax, [esi]
    Push(c, c.eax);  // 00312508 push eax
    CallAt(c, 0x000428D0, 0x0031250E);  // 00312509 call 0x000428D0
    c.esp = c.esp + 0x4u;  // 0031250E add esp, 0x04
    c.esi = c.esi + 0x4u;  // 00312511 add esi, 0x04
    c.edi = c.edi - 1u;  // 00312514 dec edi
    if (c.edi != 0) goto loc_00312506;  // 00312515 jnz 0x00312506
    c.ecx = R32(c.ebx + 0x11BCu);  // 00312517 mov ecx, [ebx+0x11BC]
    Push(c, c.ecx);  // 0031251D push ecx
    CallAt(c, 0x000428D0, 0x00312523);  // 0031251E call 0x000428D0
    c.esp = c.esp + 0x4u;  // 00312523 add esp, 0x04
    c.edi = Pop(c);  // 00312526 pop edi
    c.esi = Pop(c);  // 00312527 pop esi
    c.ebx = Pop(c);  // 00312528 pop ebx
    return Ret(c);  // 00312529 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(003124F0) { decomp::exact::ProfileSave_Dtor(ctx); }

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


}  // namespace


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
namespace decomp::exact {
// SetPlaneSignbits (002940C0): the sign bits of the plane normal at ecx into byte +0x11 (in: ECX)
static void SetPlaneSignbits(X86Context& c) {
    c.xmm[0] = X86Xmm{};  // 002940C0 xorps xmm0, xmm0
    SetLow8(c.eax, 0u);  // 002940C3 xor al, al
    if (c.xmm[0].f[0] > F(c.ecx)) {  // 002940C8 jbe 0x002940CC
        SetLow8(c.eax, 0x1u);  // 002940CA mov al, 0x01
    }
    if (c.xmm[0].f[0] > F(c.ecx + 0x4u)) {  // 002940D0 jbe 0x002940D4
        SetLow8(c.eax, (c.eax & 0xFF) | 0x2u);  // 002940D2 or al, 0x02
    }
    if (c.xmm[0].f[0] > F(c.ecx + 0x8u)) {  // 002940D8 jbe 0x002940DC
        SetLow8(c.eax, (c.eax & 0xFF) | 0x4u);  // 002940DA or al, 0x04
    }
    W8(c.ecx + 0x11u, uint8_t((c.eax & 0xFF)));  // 002940DC mov byte ptr [ecx+0x11], al
    return Ret(c);  // 002940DF ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002940C0) { decomp::exact::SetPlaneSignbits(ctx); }
namespace decomp::exact {
// ProjectPointOnPlane (002940E0): the point at ecx projected onto the plane with the normal at eax, into edx (in:
// EAX, ECX, EDX)
static void ProjectPointOnPlane(X86Context& c) {
    LoadSS(c, 2, R32(c.eax + 0x4u));  // 002940E0 movss xmm2, dword ptr [eax+0x04]
    LoadSS(c, 1, R32(c.eax + 0x8u));  // 002940E5 movss xmm1, dword ptr [eax+0x08]
    LoadSS(c, 0, R32(c.eax));  // 002940EA movss xmm0, dword ptr [eax]
    LoadSS(c, 4, R32(c.ecx));  // 002940EE movss xmm4, dword ptr [ecx]
    c.xmm[3] = c.xmm[2];  // 002940F2 movaps xmm3, xmm2
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 002940F5 mulss xmm3, xmm2
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[0].f[0]);  // 002940F9 mulss xmm0, xmm0
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 002940FD addss xmm0, xmm3
    c.xmm[2] = c.xmm[1];  // 00294101 movaps xmm2, xmm1
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 00294104 mulss xmm2, xmm1
    LoadSS(c, 1, R32(0x83EB20u));  // 00294108 movss xmm1, dword ptr [0x0083EB20]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 00294110 addss xmm0, xmm2
    LoadSS(c, 2, R32(c.ecx + 0x4u));  // 00294114 movss xmm2, dword ptr [ecx+0x04]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(c.eax + 0x4u));  // 00294119 mulss xmm2, [eax+0x04]
    c.xmm[1].f[0] = c.xmm[1].f[0] / c.xmm[0].f[0];  // 0029411E divss xmm1, xmm0
    LoadSS(c, 0, R32(c.ecx + 0x8u));  // 00294122 movss xmm0, dword ptr [ecx+0x08]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.eax + 0x8u));  // 00294127 mulss xmm0, [eax+0x08]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 0029412C addss xmm0, xmm2
    LoadSS(c, 2, R32(c.ecx));  // 00294130 movss xmm2, dword ptr [ecx]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(c.eax));  // 00294134 mulss xmm2, [eax]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 00294138 addss xmm0, xmm2
    LoadSS(c, 2, R32(c.eax));  // 0029413C movss xmm2, dword ptr [eax]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00294140 mulss xmm0, xmm1
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 00294144 mulss xmm2, xmm1
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 00294148 mulss xmm2, xmm0
    c.xmm[3] = c.xmm[1];  // 0029414C movaps xmm3, xmm1
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], F(c.eax + 0x4u));  // 0029414F mulss xmm3, [eax+0x04]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.eax + 0x8u));  // 00294154 mulss xmm1, [eax+0x08]
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[2].f[0];  // 00294159 subss xmm4, xmm2
    W32(c.edx, c.xmm[4].u[0]);  // 0029415D movss [edx], xmm4
    LoadSS(c, 2, R32(c.ecx + 0x4u));  // 00294161 movss xmm2, dword ptr [ecx+0x04]
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[0].f[0]);  // 00294166 mulss xmm3, xmm0
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[3].f[0];  // 0029416A subss xmm2, xmm3
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0029416E mulss xmm1, xmm0
    W32(c.edx + 0x4u, c.xmm[2].u[0]);  // 00294172 movss [edx+0x04], xmm2
    LoadSS(c, 0, R32(c.ecx + 0x8u));  // 00294177 movss xmm0, dword ptr [ecx+0x08]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 0029417C subss xmm0, xmm1
    W32(c.edx + 0x8u, c.xmm[0].u[0]);  // 00294180 movss [edx+0x08], xmm0
    return Ret(c);  // 00294185 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002940E0) { decomp::exact::ProjectPointOnPlane(ctx); }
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

// out in eax, in in ecx
namespace decomp::exact {
// AxisCopy: a 3x3 axis copied; ecx the last float and edx the one before it, as the game leaves them
static void AxisCopy(X86Context& c) {
    c.edx = R32(c.ecx);  // 00294190 mov edx, [ecx]
    W32(c.eax, c.edx);  // 00294192 mov [eax], edx
    c.edx = R32(c.ecx + 0x4u);  // 00294194 mov edx, [ecx+0x04]
    W32(c.eax + 0x4u, c.edx);  // 00294197 mov [eax+0x04], edx
    c.edx = R32(c.ecx + 0x8u);  // 0029419A mov edx, [ecx+0x08]
    W32(c.eax + 0x8u, c.edx);  // 0029419D mov [eax+0x08], edx
    c.edx = R32(c.ecx + 0xCu);  // 002941A0 mov edx, [ecx+0x0C]
    W32(c.eax + 0xCu, c.edx);  // 002941A3 mov [eax+0x0C], edx
    c.edx = R32(c.ecx + 0x10u);  // 002941A6 mov edx, [ecx+0x10]
    W32(c.eax + 0x10u, c.edx);  // 002941A9 mov [eax+0x10], edx
    c.edx = R32(c.ecx + 0x14u);  // 002941AC mov edx, [ecx+0x14]
    W32(c.eax + 0x14u, c.edx);  // 002941AF mov [eax+0x14], edx
    c.edx = R32(c.ecx + 0x18u);  // 002941B2 mov edx, [ecx+0x18]
    W32(c.eax + 0x18u, c.edx);  // 002941B5 mov [eax+0x18], edx
    c.edx = R32(c.ecx + 0x1Cu);  // 002941B8 mov edx, [ecx+0x1C]
    W32(c.eax + 0x1Cu, c.edx);  // 002941BB mov [eax+0x1C], edx
    c.ecx = R32(c.ecx + 0x20u);  // 002941BE mov ecx, [ecx+0x20]
    W32(c.eax + 0x20u, c.ecx);  // 002941C1 mov [eax+0x20], ecx
    return Ret(c);  // 002941C4 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(00294190) { decomp::exact::AxisCopy(ctx); }


// a in xmm0, b on the stack
DECOMP_FUNC(0029A020) {
    decomp::AngleDeltaQuantized(decomp::ArgF(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// the range in xmm0 and xmm1
namespace decomp::exact {
// st(i) of the x87 stack
[[maybe_unused]] static inline double& ST(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }
// fstp dword [a]: st0 stored as a float and popped
[[maybe_unused]] static inline void FstpF(X86Context& c, uint32_t a) {
    kernel::G<float>(a) = float(ST(c, 0));
    x87_pop(c);
}
// Rand_StepSeed: the game's random seed (0x008d5a70) stepped (times 0x343fd plus 0x269ec3) and its bits 17 to 31 used
// for a value between xmm1 and xmm0: xmm1 + (xmm0 - xmm1) * r / 32768 (0x0083ebc8); eax r, ecx r as a float
static void Rand_StepSeed(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ecx);  // 00293E10 push ecx
    c.eax = R32(0x8D5A70u);  // 00293E11 mov eax, [0x008D5A70]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x343FDu));  // 00293E16 imul eax, eax, 0x343FD
    c.eax = c.eax + 0x269EC3u;  // 00293E1C add eax, 0x269EC3
    W32(0x8D5A70u, c.eax);  // 00293E21 mov [0x008D5A70], eax
    c.eax = c.eax >> 17u;  // 00293E26 shr eax, 0x11
    ua = c.eax;
    W32(c.esp, c.eax);  // 00293E2B mov [esp], eax
    { uint32_t ea = (uint32_t)(c.esp); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 00293E2E fild [esp]
    if (int32_t(ua) < 0) {  // 00293E31 jnl 0x00293E39
        { uint32_t ea = (uint32_t)(0x83EB2Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00293E33 fadd [0x0083EB2C]
    }
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 00293E39 subss xmm0, xmm1
    FstpF(c, c.esp);  // 00293E3D fstp [esp]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp));  // 00293E40 mulss xmm0, [esp]
    c.xmm[0].f[0] = c.xmm[0].f[0] / F(0x83EBC8u);  // 00293E45 divss xmm0, [0x0083EBC8]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00293E4D addss xmm0, xmm1
    c.ecx = Pop(c);  // 00293E51 pop ecx
    return Ret(c);  // 00293E52 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(00293E10) { decomp::exact::Rand_StepSeed(ctx); }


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

}  // namespace
}  // namespace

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

}  // namespace

namespace {
// the cheat commands' common check: cheats allowed and the player alive, else a message why not
bool CheatAllowed(uint32_t ent) {
    if (title_global<uint32_t>(kCheats) == 0) {
        return false;
    }
    if (int32_t(at<uint32_t>(ent, 0x350)) <= 0) {
        return false;
    }
    return true;
}
}  // namespace

// Cmd_God_f: the entity's god flag (1) toggled, the global god byte set to match, with its message
void Cmd_God_f(uint32_t ent) {
    if (!CheatAllowed(ent)) return;
    const uint32_t flags = at<uint32_t>(ent, 0x2A4) ^ 1;
    at<uint32_t>(ent, 0x2A4) = flags;
    title_global<uint8_t>(0x0095F678) = (flags & 1) ? 1 : 0;
}
}  // namespace

namespace decomp::exact {
// Netchan_Init: the two network cvars made (flags 0x100) and the channel state (0x49e words) cleared. eax and ecx
// 0 as the clear leaves them
static void Netchan_Init(X86Context& c) {
    Push(c, c.edi);  // 002C0CE0 push edi
    Push(c, 0x100u);  // 002C0CE1 push 0x100
    Push(c, 0x82E098u);  // 002C0CE6 push 0x82E098
    Push(c, 0x833C5Cu);  // 002C0CEB push 0x833C5C
    CallAt(c, 0x0029C2D0, 0x002C0CF5);  // 002C0CF0 call 0x0029C2D0
    Push(c, 0x100u);  // 002C0CF5 push 0x100
    Push(c, 0x82E098u);  // 002C0CFA push 0x82E098
    Push(c, 0x833C50u);  // 002C0CFF push 0x833C50
    W32(0x927C30u, c.eax);  // 002C0D04 mov [0x00927C30], eax
    CallAt(c, 0x0029C2D0, 0x002C0D0E);  // 002C0D09 call 0x0029C2D0
    W32(0x935118u, c.eax);  // 002C0D0E mov [0x00935118], eax
    c.ecx = 0x49Eu;  // 002C0D13 mov ecx, 0x49E
    c.eax = 0u;  // 002C0D18 xor eax, eax
    c.edi = 0x928590u;  // 002C0D1A mov edi, 0x928590
    c.esp = c.esp + 0x18u;  // 002C0D1F add esp, 0x18
    x86_rep_stos(c, kernel::g_base, 4);  // 002C0D22 rep stosd
    c.edi = Pop(c);  // 002C0D24 pop edi
    return Ret(c);  // 002C0D25 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002C0CE0) { decomp::exact::Netchan_Init(ctx); }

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

}  // namespace
}  // namespace

// Bounds_AddPointSplit: mins in ecx, maxs in eax, the point on the stack
DECOMP_FUNC(0029EA20) {
    decomp::Bounds_AddPointSplit(ctx, ctx.ecx, ctx.eax, decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}
namespace decomp {
namespace {

}  // namespace
}  // namespace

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

// std_exception_Ctor: std::exception with no message (its text and "free it" flag cleared, its vtable set); this in
// ecx, returned
DECOMP_FUNC(001EF700) {
    decomp::at<uint32_t>(ctx.ecx, 4) = 0;
    decomp::at<uint32_t>(ctx.ecx, 8) = 0;
    decomp::at<uint32_t>(ctx.ecx, 0) = decomp::kStdExceptionVtable;
    ctx.eax = ctx.ecx;
    decomp::ReturnCdecl(ctx);
}

// out and the vector's x, y, z and the scale on the stack
DECOMP_FUNC(00182090) {
    ctx.eax = decomp::Vec3_SetScaled(ctx, Arg(ctx, 0), Arg(ctx, 1), Arg(ctx, 2), Arg(ctx, 3), Arg(ctx, 4));
    decomp::ReturnCdecl(ctx);
}

// the array and the value on the stack
namespace decomp::exact {
// PtrArray_RemoveValue: the first item equal to value taken out of the array (data +0, count +8), the ones after it
// moved down; eax, ecx and edx as the game's loops leave them
static void PtrArray_RemoveValue(X86Context& c) {
    Push(c, c.esi);  // 0019BA60 push esi
    c.esi = R32(c.esp + 0x8u);  // 0019BA61 mov esi, [esp+0x08]
    c.eax = R32(c.esi);  // 0019BA65 mov eax, [esi]
    c.ecx = R32(c.esi + 0x8u);  // 0019BA67 mov ecx, [esi+0x08]
    c.ecx = c.eax + c.ecx * 4;  // 0019BA6A lea ecx, [eax+ecx*4]
    if (c.eax == c.ecx) goto loc_0019BA9F;  // 0019BA6F jz 0x0019BA9F
    c.edx = R32(c.esp + 0xCu);  // 0019BA71 mov edx, [esp+0x0C]
loc_0019BA75:
    if (R32(c.eax) != c.edx) {  // 0019BA77 jz 0x0019BA80
        c.eax = c.eax + 0x4u;  // 0019BA79 add eax, 0x04
        if (c.eax != c.ecx) goto loc_0019BA75;  // 0019BA7E jnz 0x0019BA75
    }
    if (c.eax == c.ecx) goto loc_0019BA9F;  // 0019BA82 jz 0x0019BA9F
    c.ecx = c.ecx + 0xFFFFFFFCu;  // 0019BA84 add ecx, 0xFFFFFFFC
    if (c.eax == c.ecx) goto loc_0019BA9C;  // 0019BA89 jz 0x0019BA9C
    goto loc_0019BA90;  // 0019BA8B jmp 0x0019BA90
loc_0019BA90:
    c.edx = R32(c.eax + 0x4u);  // 0019BA90 mov edx, [eax+0x04]
    W32(c.eax, c.edx);  // 0019BA93 mov [eax], edx
    c.eax = c.eax + 0x4u;  // 0019BA95 add eax, 0x04
    if (c.eax != c.ecx) goto loc_0019BA90;  // 0019BA9A jnz 0x0019BA90
loc_0019BA9C:
    W32(c.esi + 0x8u, R32(c.esi + 0x8u) - 1u);  // 0019BA9C dec [esi+0x08]
loc_0019BA9F:
    c.esi = Pop(c);  // 0019BA9F pop esi
    return Ret(c);  // 0019BAA0 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0019BA60) { decomp::exact::PtrArray_RemoveValue(ctx); }

// the pak in ecx
namespace decomp::exact {
// Pak_Clear: the pak's state cleared: its flag byte +0x14, +0x1c, +0x24, +0x350, +0x354, +0x358 and the 100-entry
// arrays at +0x38 and +0x1c4. edx 0 and eax past the second array, as the game leaves them
static void Pak_Clear(X86Context& c) {
    c.edx = 0u;  // 0028BDB0 xor edx, edx
    Push(c, c.esi);  // 0028BDB2 push esi
    W8(c.ecx + 0x14u, uint8_t((c.edx & 0xFF)));  // 0028BDB3 mov byte ptr [ecx+0x14], dl
    W32(c.ecx + 0x358u, c.edx);  // 0028BDB6 mov [ecx+0x358], edx
    W32(c.ecx + 0x1Cu, c.edx);  // 0028BDBC mov [ecx+0x1C], edx
    W32(c.ecx + 0x24u, c.edx);  // 0028BDBF mov [ecx+0x24], edx
    W32(c.ecx + 0x354u, c.edx);  // 0028BDC2 mov [ecx+0x354], edx
    c.eax = c.ecx + 0x1C4u;  // 0028BDC8 lea eax, [ecx+0x1C4]
    c.esi = 0x64u;  // 0028BDCE mov esi, 0x64
loc_0028BDD3:
    W32(c.eax - 0x18Cu, c.edx);  // 0028BDD3 mov [eax-0x18C], edx
    W32(c.eax, c.edx);  // 0028BDD9 mov [eax], edx
    c.eax = c.eax + 0x4u;  // 0028BDDB add eax, 0x04
    c.esi = c.esi - 1u;  // 0028BDDE dec esi
    if (c.esi != 0) goto loc_0028BDD3;  // 0028BDDF jnz 0x0028BDD3
    W32(c.ecx + 0x350u, c.edx);  // 0028BDE1 mov [ecx+0x350], edx
    c.esi = Pop(c);  // 0028BDE7 pop esi
    return Ret(c);  // 0028BDE8 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0028BDB0) { decomp::exact::Pak_Clear(ctx); }

// the pak in ecx, the zone on the stack (removed by the function)
namespace decomp::exact {
static void Pak_PushZoneIds_r(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebx);  // 0028BC50 push ebx
    Push(c, c.esi);  // 0028BC51 push esi
    Push(c, c.edi);  // 0028BC52 push edi
    c.edi = R32(c.esp + 0x10u);  // 0028BC53 mov edi, [esp+0x10]
    c.eax = R32(c.edi + 0x1Cu);  // 0028BC57 mov eax, [edi+0x1C]
    c.esi = 0u;  // 0028BC5A xor esi, esi
    ua = c.eax;
    c.ebx = c.ecx;  // 0028BC5E mov ebx, ecx
    if (int32_t(ua) == 0) goto loc_0028BC81;  // 0028BC60 jbe 0x0028BC81
loc_0028BC62:
    ua = c.esi; ub = R32(c.edi + 0x1Cu);
    c.eax = c.esi;  // 0028BC65 mov eax, esi
    if (ua >= ub) {  // 0028BC67 jb 0x0028BC6B
        c.eax = 0u;  // 0028BC69 xor eax, eax
    }
    c.ecx = R32(c.edi + 0x20u);  // 0028BC6B mov ecx, [edi+0x20]
    c.edx = R32(c.ecx + c.eax * 4);  // 0028BC6E mov edx, [ecx+eax*4]
    Push(c, c.edx);  // 0028BC71 push edx
    c.ecx = c.ebx;  // 0028BC72 mov ecx, ebx
    CallAt(c, 0x0028BC50, 0x0028BC79);  // 0028BC74 call 0x0028BC50
    c.eax = R32(c.edi + 0x1Cu);  // 0028BC79 mov eax, [edi+0x1C]
    c.esi = c.esi + 1u;  // 0028BC7C inc esi
    if (c.esi < c.eax) goto loc_0028BC62;  // 0028BC7F jb 0x0028BC62
loc_0028BC81:
    c.eax = R32(c.ebx + 0x374u);  // 0028BC81 mov eax, [ebx+0x374]
    if (int32_t(c.eax) < int32_t(0x80u)) {  // 0028BC8C jnl 0x0028BC9E
        c.ecx = R32(c.edi + 0x28u);  // 0028BC8E mov ecx, [edi+0x28]
        W32(c.ebx + c.eax * 4 + 0x378u, c.ecx);  // 0028BC91 mov [ebx+eax*4+0x378], ecx
        W32(c.ebx + 0x374u, R32(c.ebx + 0x374u) + 1u);  // 0028BC98 inc [ebx+0x374]
    }
    c.edi = Pop(c);  // 0028BC9E pop edi
    c.esi = Pop(c);  // 0028BC9F pop esi
    c.ebx = Pop(c);  // 0028BCA0 pop ebx
    return Ret(c, 0x4);  // 0028BCA1 ret 0x04
}
}  // namespace decomp::exact
DECOMP_FUNC(0028BC50) { decomp::exact::Pak_PushZoneIds_r(ctx); }


namespace decomp::exact {
static void Func_002AA870(X86Context& c) {
    return Ret(c);  // 002AA870 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002AA870) { decomp::exact::Func_002AA870(ctx); }
namespace decomp::exact {
static void Func_002AAAD0(X86Context& c) {
    return Ret(c);  // 002AAAD0 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002AAAD0) { decomp::exact::Func_002AAAD0(ctx); }

// HashMap_Find_2: the same with signed keys
namespace decomp::exact {
static void Func_001E6330(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 001E6330 push ecx
    c.eax = R32(c.esp + 0xCu);  // 001E6331 mov eax, [esp+0x0C]
    c.edx = R32(c.ecx + 0x20u);  // 001E6335 mov edx, [ecx+0x20]
    Push(c, c.esi);  // 001E6338 push esi
    c.esi = R32(c.eax);  // 001E6339 mov esi, [eax]
    c.eax = c.esi;  // 001E633B mov eax, esi
    c.eax = c.eax ^ 0xDEADBEEFu;  // 001E633D xor eax, 0xDEADBEEF
    Push(c, c.edi);  // 001E6342 push edi
    c.edi = R32(c.ecx + 0x24u);  // 001E6343 mov edi, [ecx+0x24]
    c.eax = c.eax & c.edx;  // 001E6346 and eax, edx
    if (c.edi <= c.eax) {  // 001E634A jnbe 0x001E6355
        c.edx = c.edx >> 1u;  // 001E634C shr edx, 0x01
        c.edi = c.edi | 0xFFFFFFFFu;  // 001E634E or edi, 0xFFFFFFFF
        c.edi = c.edi - c.edx;  // 001E6351 sub edi, edx
        c.eax = c.eax + c.edi;  // 001E6353 add eax, edi
    }
    c.edx = R32(c.ecx + 0x14u);  // 001E6355 mov edx, [ecx+0x14]
    c.edi = R32(c.edx + c.eax * 4 + 0x4u);  // 001E6358 mov edi, [edx+eax*4+0x04]
    c.edx = c.edx + c.eax * 4;  // 001E635C lea edx, [edx+eax*4]
    c.eax = R32(c.edx);  // 001E635F mov eax, [edx]
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x14u, c.eax);  // 001E6363 mov [esp+0x14], eax
    if (ua == ub) goto loc_001E637F;  // 001E6367 jz 0x001E637F
    c.edx = c.edi;  // 001E6369 mov edx, edi
    goto loc_001E6370;  // 001E636B jmp 0x001E6370
loc_001E6370:
    if (int32_t(R32(c.eax + 0x8u)) >= int32_t(c.esi)) goto loc_001E638E;  // 001E6373 jnl 0x001E638E
    c.eax = R32(c.eax);  // 001E6375 mov eax, [eax]
    if (c.eax != c.edx) goto loc_001E6370;  // 001E6379 jnz 0x001E6370
    W32(c.esp + 0x14u, c.eax);  // 001E637B mov [esp+0x14], eax
loc_001E637F:
    c.edx = R32(c.ecx + 0x8u);  // 001E637F mov edx, [ecx+0x08]
    c.eax = R32(c.esp + 0x10u);  // 001E6382 mov eax, [esp+0x10]
    c.edi = Pop(c);  // 001E6386 pop edi
    W32(c.eax, c.edx);  // 001E6387 mov [eax], edx
    c.esi = Pop(c);  // 001E6389 pop esi
    c.ecx = Pop(c);  // 001E638A pop ecx
    return Ret(c, 0x8);  // 001E638B ret 0x08
loc_001E638E:
    ua = c.esi; ub = R32(c.eax + 0x8u);
    W32(c.esp + 0x14u, c.eax);  // 001E6391 mov [esp+0x14], eax
    if (int32_t(ua) < int32_t(ub)) {  // 001E6395 jnl 0x001E63B0
        c.eax = R32(c.ecx + 0x8u);  // 001E6397 mov eax, [ecx+0x08]
        W32(c.esp + 0x8u, c.eax);  // 001E639A mov [esp+0x08], eax
        c.eax = c.esp + 0x8u;  // 001E639E lea eax, [esp+0x08]
        c.ecx = R32(c.eax);  // 001E63A2 mov ecx, [eax]
        c.eax = R32(c.esp + 0x10u);  // 001E63A4 mov eax, [esp+0x10]
        c.edi = Pop(c);  // 001E63A8 pop edi
        W32(c.eax, c.ecx);  // 001E63A9 mov [eax], ecx
        c.esi = Pop(c);  // 001E63AB pop esi
        c.ecx = Pop(c);  // 001E63AC pop ecx
        return Ret(c, 0x8);  // 001E63AD ret 0x08
    }
    c.eax = c.esp + 0x14u;  // 001E63B0 lea eax, [esp+0x14]
    c.ecx = R32(c.eax);  // 001E63B4 mov ecx, [eax]
    c.eax = R32(c.esp + 0x10u);  // 001E63B6 mov eax, [esp+0x10]
    c.edi = Pop(c);  // 001E63BA pop edi
    W32(c.eax, c.ecx);  // 001E63BB mov [eax], ecx
    c.esi = Pop(c);  // 001E63BD pop esi
    c.ecx = Pop(c);  // 001E63BE pop ecx
    return Ret(c, 0x8);  // 001E63BF ret 0x08
}
}  // namespace decomp::exact
DECOMP_FUNC(001E6330) { decomp::exact::Func_001E6330(ctx); }


namespace decomp::exact {
// Com_ResetNodeRing: the ring set up again: its ready flag (0x0095f590) cleared, the ring's name released when it has
// one, the ring linked again, the flag set
static void Com_ResetNodeRing(X86Context& c) {
    c.eax = R32(0x95F590u);  // 0029C570 mov eax, [0x0095F590]
    if (c.eax != 0) {  // 0029C577 jz 0x0029C583
        W32(0x95F590u, 0x0u);  // 0029C579 mov dword ptr [0x0095F590], 0x00
    }
    c.eax = R32(0x965CE8u);  // 0029C583 mov eax, [0x00965CE8]
    if (c.eax == 0) goto loc_0029C5A0;  // 0029C58A jz 0x0029C5A0
    c.eax = c.eax + 0x6u;  // 0029C58C add eax, 0x06
    if (c.eax == 0) goto loc_0029C5A0;  // 0029C58F jz 0x0029C5A0
    if (uint32_t(R8(c.eax)) == 0x0u) goto loc_0029C5A0;  // 0029C594 jz 0x0029C5A0
    c.ecx = 0x965CE8u;  // 0029C596 mov ecx, 0x965CE8
    CallAt(c, 0x0011D660, 0x0029C5A0);  // 0029C59B call 0x0011D660
loc_0029C5A0:
    CallAt(c, 0x002A8410, 0x0029C5A5);  // 0029C5A0 call 0x002A8410
    W32(0x95F590u, 0x1u);  // 0029C5A5 mov dword ptr [0x0095F590], 0x01
    return Ret(c);  // 0029C5AF ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0029C570) { decomp::exact::Com_ResetNodeRing(ctx); }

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


// the message in edi
namespace decomp::exact {
// MSG_ReadStringLine: the string at a message's read position (data +4, read count +0x10) copied into the static
// buffer at 0x0098b3c8 when it is shorter than 0x100 and ends before the message's size (+0xc), the read count moved
// past it and its terminator; else the buffer emptied. Returns the buffer; ecx and edx as the game leaves them
static void MSG_ReadStringLine(X86Context& c) {
    c.eax = R32(c.edi + 0x4u);  // 002AA480 mov eax, [edi+0x04]
    Push(c, c.ebx);  // 002AA483 push ebx
    Push(c, c.esi);  // 002AA484 push esi
    c.esi = R32(c.edi + 0x10u);  // 002AA485 mov esi, [edi+0x10]
    c.ecx = c.eax + c.esi * 1;  // 002AA488 lea ecx, [eax+esi*1]
    c.eax = c.ecx;  // 002AA48B mov eax, ecx
    c.ebx = c.eax + 0x1u;  // 002AA48D lea ebx, [eax+0x01]
loc_002AA490:
    SetLow8(c.edx, uint32_t(R8(c.eax)));  // 002AA490 mov dl, byte ptr [eax]
    c.eax = c.eax + 1u;  // 002AA492 inc eax
    if ((c.edx & 0xFF) != 0) goto loc_002AA490;  // 002AA495 jnz 0x002AA490
    c.eax = c.eax - c.ebx;  // 002AA497 sub eax, ebx
    if (int32_t(c.eax) >= int32_t(0x100u)) goto loc_002AA4DC;  // 002AA49E jnl 0x002AA4DC
    c.esi = c.esi + c.eax;  // 002AA4A0 add esi, eax
    if (int32_t(c.esi) >= int32_t(R32(c.edi + 0xCu))) goto loc_002AA4DC;  // 002AA4A5 jnl 0x002AA4DC
    c.edx = 0x98B3C8u;  // 002AA4A7 mov edx, 0x98B3C8
    c.esp = c.esp;  // 002AA4AC lea esp, [esp]
loc_002AA4B0:
    SetLow8(c.eax, uint32_t(R8(c.ecx)));  // 002AA4B0 mov al, byte ptr [ecx]
    c.ecx = c.ecx + 1u;  // 002AA4B2 inc ecx
    W8(c.edx, uint8_t((c.eax & 0xFF)));  // 002AA4B3 mov byte ptr [edx], al
    c.edx = c.edx + 1u;  // 002AA4B5 inc edx
    if ((c.eax & 0xFF) != 0) goto loc_002AA4B0;  // 002AA4B8 jnz 0x002AA4B0
    c.eax = 0x98B3C8u;  // 002AA4BA mov eax, 0x98B3C8
    c.edx = c.eax + 0x1u;  // 002AA4BF lea edx, [eax+0x01]
loc_002AA4C2:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 002AA4C2 mov cl, byte ptr [eax]
    c.eax = c.eax + 1u;  // 002AA4C4 inc eax
    if ((c.ecx & 0xFF) != 0) goto loc_002AA4C2;  // 002AA4C7 jnz 0x002AA4C2
    c.ecx = R32(c.edi + 0x10u);  // 002AA4C9 mov ecx, [edi+0x10]
    c.eax = c.eax - c.edx;  // 002AA4CC sub eax, edx
    c.eax = c.eax + 1u;  // 002AA4CE inc eax
    c.ecx = c.ecx + c.eax;  // 002AA4CF add ecx, eax
    c.esi = Pop(c);  // 002AA4D1 pop esi
    W32(c.edi + 0x10u, c.ecx);  // 002AA4D2 mov [edi+0x10], ecx
    c.eax = 0x98B3C8u;  // 002AA4D5 mov eax, 0x98B3C8
    c.ebx = Pop(c);  // 002AA4DA pop ebx
    return Ret(c);  // 002AA4DB ret
loc_002AA4DC:
    c.esi = Pop(c);  // 002AA4DC pop esi
    W8(0x98B3C8u, uint8_t(0x0u));  // 002AA4DD mov byte ptr [0x0098B3C8], 0x00
    c.eax = 0x98B3C8u;  // 002AA4E4 mov eax, 0x98B3C8
    c.ebx = Pop(c);  // 002AA4E9 pop ebx
    return Ret(c);  // 002AA4EA ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002AA480) { decomp::exact::MSG_ReadStringLine(ctx); }
namespace decomp {
namespace {

constexpr uint32_t kLocStrings = 0x0095F5D8;    // the localized strings' table
constexpr uint32_t kLocHashName = 0x00024440;   // the name's key (the name in eax)
constexpr uint32_t kLocFind = 0x002984F0;       // the table's entry for a key (the table in eax; the key, popped)
constexpr uint32_t kLocMissing = 0x008379B4;    // what an entry with no text gives

}  // namespace
}  // namespace

// the name in esi
namespace decomp::exact {
static void Loc_GetString(X86Context& c) {
    uint32_t ua = 0;
    ua = c.esi;
    Push(c, c.edi);  // 0029D5F2 push edi
    c.edi = R32(0x95F5D8u);  // 0029D5F3 mov edi, [0x0095F5D8]
    c.eax = c.esi;  // 0029D5F9 mov eax, esi
    if (ua == 0) goto loc_0029D61E;  // 0029D5FB jz 0x0029D61E
    CallAt(c, 0x00024440, 0x0029D602);  // 0029D5FD call 0x00024440
    Push(c, c.eax);  // 0029D602 push eax
    c.eax = c.edi;  // 0029D603 mov eax, edi
    CallAt(c, 0x002984F0, 0x0029D60A);  // 0029D605 call 0x002984F0
    if (c.eax != 0) {  // 0029D60C jz 0x0029D61C
        c.eax = R32(c.eax + 0x8u);  // 0029D60E mov eax, [eax+0x08]
        if (c.eax != 0) goto loc_0029D61E;  // 0029D613 jnz 0x0029D61E
        c.eax = 0x8379B4u;  // 0029D615 mov eax, 0x8379B4
        c.edi = Pop(c);  // 0029D61A pop edi
        return Ret(c);  // 0029D61B ret
    }
    c.eax = c.esi;  // 0029D61C mov eax, esi
loc_0029D61E:
    c.edi = Pop(c);  // 0029D61E pop edi
    return Ret(c);  // 0029D61F ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0029D5F0) { decomp::exact::Loc_GetString(ctx); }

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

}  // namespace

using decomp::Arg;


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

namespace {

// vectoangles' SSE registers xmm0..xmm4: each write fills the low lane and clears the other three, as every write in
// the game's code does (movss from memory, movaps from a register already so, xorps, or a scalar op on one)
struct VecRegs {
    X86Context& c;
    float operator[](int i) const { return c.xmm[i].f[0]; }
    void set(int i, float v) { SetLanes(c.xmm[i], v, 0.0f, 0.0f, 0.0f); }
};

}  // namespace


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

}  // namespace

using decomp::Arg;


// vectoangles: the vector in esi, the angles out in edi
namespace decomp::exact {
// lahf after ucomiss a, b (or fucomip with st0 a, st(i) b): ah from the compare's flags (zf 0x40, pf 4, cf 1;
// bit 1 is always set, sf and af clear)
[[maybe_unused]] static inline uint32_t LahfOf(double a, double b) {
    const bool un = a != a || b != b;
    return ((un || a == b) ? 0x40u : 0u) | (un ? 0x4u : 0u) | 0x2u | ((un || a < b) ? 0x1u : 0u);
}
// the parity flag: set when the low byte of a result has an even number of bits set
[[maybe_unused]] static inline bool EvenParity(uint32_t v) {
    v &= 0xFF;
    v ^= v >> 4;
    v ^= v >> 2;
    v ^= v >> 1;
    return !(v & 1);
}
// vectoangles: the pitch, yaw and roll (0) in degrees of the vector v (esi) into angles (edi; it may be v). A
// vector along z (x and y both 0) gets yaw 0 and pitch 270 (up, z > 0) or 90. Otherwise each angle is an arc
// tangent built from the game's arc sine series: the yaw of (x, y), then the pitch of z against the length of (x, y),
// each skipped (0) when the two sizes add to 0 (0x0083ed20), turned into its quadrant, scaled to degrees (180 and
// -180 over pi) and brought to [0, 360). Square roots go through the C library (__CIsqrt), x87 sums at the game's
// precision. eax as the last lahf leaves it (after ecx = y and the square roots' eax, ecx and edx; edx = z), xmm0
// the yaw, xmm1 0, xmm2 to xmm4 as the series leave them
static void VecToAngles(X86Context& c) {
    float fa = 0, fb = 0;
    double da = 0, db = 0;
    LoadSS(c, 0, R32(c.esi + 0x4u));  // 002A0850 movss xmm0, dword ptr [esi+0x04]
    c.xmm[1] = X86Xmm{};  // 002A0855 xorps xmm1, xmm1
    c.esp = c.esp - 0x18u;  // 002A0858 sub esp, 0x18
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[1].f[0]));  // 002A085E lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_002A089B;  // 002A0862 jp 0x002A089B
    LoadSS(c, 0, R32(c.esi));  // 002A0864 movss xmm0, dword ptr [esi]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[1].f[0]));  // 002A086B lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_002A089B;  // 002A086F jp 0x002A089B
    LoadSS(c, 0, R32(c.esi + 0x8u));  // 002A0871 movss xmm0, dword ptr [esi+0x08]
    fa = c.xmm[0].f[0]; fb = c.xmm[1].f[0];
    W32(c.esp + 0xCu, c.xmm[1].u[0]);  // 002A0879 movss [esp+0x0C], xmm1
    if (fa > fb) {  // 002A087F jbe 0x002A088E
        LoadSS(c, 0, R32(0x83EFCCu));  // 002A0881 movss xmm0, dword ptr [0x0083EFCC]
        goto loc_002A0E7C;  // 002A0889 jmp 0x002A0E7C
    }
    LoadSS(c, 0, R32(0x83EB64u));  // 002A088E movss xmm0, dword ptr [0x0083EB64]
    goto loc_002A0E7C;  // 002A0896 jmp 0x002A0E7C
loc_002A089B:
    c.eax = R32(c.esi);  // 002A089B mov eax, [esi]
    c.ecx = R32(c.esi + 0x4u);  // 002A089D mov ecx, [esi+0x04]
    W32(c.esp, c.eax);  // 002A08A0 mov [esp], eax
    x87_push(c, double(F(c.esp)));  // 002A08A3 fld [esp]
    W32(c.esp + 0x4u, c.ecx);  // 002A08A6 mov [esp+0x04], ecx
    { ST(c, 0) = std::fabs(ST(c, 0)); }  // 002A08AA fabs
    FstpF(c, c.esp + 0x14u);  // 002A08AC fstp [esp+0x14]
    x87_push(c, double(F(c.esp + 0x14u)));  // 002A08B0 fld [esp+0x14]
    FstpF(c, c.esp + 0x8u);  // 002A08B4 fstp [esp+0x08]
    x87_push(c, double(F(c.esp + 0x4u)));  // 002A08B8 fld [esp+0x04]
    { ST(c, 0) = std::fabs(ST(c, 0)); }  // 002A08BC fabs
    FstpF(c, c.esp + 0x14u);  // 002A08BE fstp [esp+0x14]
    x87_push(c, double(F(c.esp + 0x14u)));  // 002A08C2 fld [esp+0x14]
    FstpF(c, c.esp + 0xCu);  // 002A08C6 fstp [esp+0x0C]
    x87_push(c, double(F(c.esp + 0xCu)));  // 002A08CA fld [esp+0x0C]
    { uint32_t ea = (uint32_t)(c.esp + 0x8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002A08CE fadd [esp+0x08]
    { uint32_t ea = (uint32_t)(0x83ED20u); x87_push(c, kernel::G<double>(ea)); }  // 002A08D2 fld [0x0083ED20]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 002A08D8 fucomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 002A08DA fstp st0
    SetHigh8(c.eax, LahfOf(da, db));  // 002A08DC lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 002A08E0 jp 0x002A08EA
        c.xmm[0] = c.xmm[1];  // 002A08E2 movaps xmm0, xmm1
        goto loc_002A0B58;  // 002A08E5 jmp 0x002A0B58
    }
    x87_push(c, double(F(c.esp + 0x4u)));  // 002A08EA fld [esp+0x04]
    { uint32_t ea = (uint32_t)(c.esp + 0x4u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002A08EE fmul [esp+0x04]
    x87_push(c, double(F(c.esp)));  // 002A08F2 fld [esp]
    { uint32_t ea = (uint32_t)(c.esp); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002A08F5 fmul [esp]
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, X87Add(d, s)); x87_pop(c); }  // 002A08F8 faddp st1, st0
    CallAt(c, 0x0033ACF4, 0x002A08FF);  // 002A08FA call 0x0033ACF4
    FstpF(c, c.esp + 0x14u);  // 002A08FF fstp [esp+0x14]
    x87_push(c, double(F(c.esp + 0x14u)));  // 002A0903 fld [esp+0x14]
    LoadSS(c, 0, R32(c.esp + 0xCu));  // 002A0907 movss xmm0, dword ptr [esp+0x0C]
    { uint32_t ea = (uint32_t)(0x83EB20u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87DivR(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002A090D fdivr [0x0083EB20]
    LoadSS(c, 1, R32(c.esp + 0x8u));  // 002A0913 movss xmm1, dword ptr [esp+0x08]
    fa = c.xmm[0].f[0]; fb = c.xmm[1].f[0];
    FstpF(c, c.esp + 0x10u);  // 002A091C fstp [esp+0x10]
    LoadSS(c, 4, R32(c.esp + 0x10u));  // 002A0920 movss xmm4, dword ptr [esp+0x10]
    if (fa > fb) {  // 002A0926 jbe 0x002A0A39
        LoadSS(c, 0, R32(0x83EB24u));  // 002A092C movss xmm0, dword ptr [0x0083EB24]
        c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[1].f[0]);  // 002A0934 mulss xmm4, xmm1
        fa = c.xmm[0].f[0]; fb = c.xmm[4].f[0];
        W32(c.esp + 0x8u, c.xmm[4].u[0]);  // 002A093B movss [esp+0x08], xmm4
        if (fa > fb) {  // 002A0941 jbe 0x002A0994
            c.xmm[2] = c.xmm[4];  // 002A0943 movaps xmm2, xmm4
            c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[4].f[0]);  // 002A0946 mulss xmm2, xmm4
            c.xmm[0] = c.xmm[2];  // 002A094A movaps xmm0, xmm2
            c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 002A094D mulss xmm0, xmm4
            c.xmm[1] = c.xmm[0];  // 002A0951 movaps xmm1, xmm0
            c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EE9Cu));  // 002A0954 mulss xmm0, [0x0083EE9C]
            c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 002A095C mulss xmm1, xmm2
            c.xmm[3] = c.xmm[1];  // 002A0960 movaps xmm3, xmm1
            c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(0x83EE98u));  // 002A0963 mulss xmm1, [0x0083EE98]
            c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 002A096B mulss xmm3, xmm2
            c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], F(0x83EE94u));  // 002A096F mulss xmm3, [0x0083EE94]
            c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 002A0977 addss xmm1, xmm3
            c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002A097B addss xmm0, xmm1
            LoadSS(c, 1, R32(0x83ED0Cu));  // 002A097F movss xmm1, dword ptr [0x0083ED0C]
            c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 002A0987 addss xmm0, xmm4
            c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 002A098B subss xmm1, xmm0
            goto loc_002A0B2C;  // 002A098F jmp 0x002A0B2C
        }
        x87_push(c, double(F(0x83EB20u)));  // 002A0994 fld [0x0083EB20]
        { uint32_t ea = (uint32_t)(c.esp + 0x8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Sub(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002A099A fsub [esp+0x08]
        { uint32_t ea = (uint32_t)(0x83EB24u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002A099E fmul [0x0083EB24]
        FstpF(c, c.esp + 0x14u);  // 002A09A4 fstp [esp+0x14]
        x87_push(c, double(F(c.esp + 0x14u)));  // 002A09A8 fld [esp+0x14]
        { ST(c, 0) = std::fabs(ST(c, 0)); }  // 002A09AC fabs
        FstpF(c, c.esp + 0x14u);  // 002A09AE fstp [esp+0x14]
        x87_push(c, double(F(c.esp + 0x14u)));  // 002A09B2 fld [esp+0x14]
        FstpF(c, c.esp + 0x14u);  // 002A09B6 fstp [esp+0x14]
        x87_push(c, double(F(c.esp + 0x14u)));  // 002A09BA fld [esp+0x14]
        CallAt(c, 0x0033ACF4, 0x002A09C3);  // 002A09BE call 0x0033ACF4
        FstpF(c, c.esp + 0x14u);  // 002A09C3 fstp [esp+0x14]
        x87_push(c, double(F(c.esp + 0x14u)));  // 002A09C7 fld [esp+0x14]
        FstpF(c, c.esp + 0x8u);  // 002A09CB fstp [esp+0x08]
        LoadSS(c, 2, R32(c.esp + 0x8u));  // 002A09CF movss xmm2, dword ptr [esp+0x08]
        c.xmm[3] = c.xmm[2];  // 002A09D5 movaps xmm3, xmm2
        c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 002A09D8 mulss xmm3, xmm2
        c.xmm[0] = c.xmm[3];  // 002A09DC movaps xmm0, xmm3
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 002A09DF mulss xmm0, xmm2
        c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(0x83EBA8u));  // 002A09E3 mulss xmm2, [0x0083EBA8]
        c.xmm[1] = c.xmm[0];  // 002A09EB movaps xmm1, xmm0
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EE90u));  // 002A09EE mulss xmm0, [0x0083EE90]
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 002A09F6 mulss xmm1, xmm3
        c.xmm[4] = c.xmm[1];  // 002A09FA movaps xmm4, xmm1
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(0x83ED2Cu));  // 002A09FD mulss xmm1, [0x0083ED2C]
        c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[3].f[0]);  // 002A0A05 mulss xmm4, xmm3
        c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], F(0x83EE8Cu));  // 002A0A09 mulss xmm4, [0x0083EE8C]
        c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[1].f[0];  // 002A0A11 subss xmm4, xmm1
        LoadSS(c, 1, R32(0x83ED0Cu));  // 002A0A15 movss xmm1, dword ptr [0x0083ED0C]
        c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[0].f[0];  // 002A0A1D subss xmm4, xmm0
        c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[2].f[0];  // 002A0A21 subss xmm4, xmm2
        c.xmm[4].f[0] = AddSS(c.xmm[4].f[0], F(0x83EE88u));  // 002A0A25 addss xmm4, [0x0083EE88]
        c.xmm[0] = c.xmm[4];  // 002A0A2D movaps xmm0, xmm4
        c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 002A0A30 subss xmm1, xmm0
        goto loc_002A0B2C;  // 002A0A34 jmp 0x002A0B2C
    }
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[0].f[0]);  // 002A0A39 mulss xmm4, xmm0
    LoadSS(c, 0, R32(0x83EB24u));  // 002A0A3D movss xmm0, dword ptr [0x0083EB24]
    fa = c.xmm[0].f[0]; fb = c.xmm[4].f[0];
    W32(c.esp + 0x8u, c.xmm[4].u[0]);  // 002A0A48 movss [esp+0x08], xmm4
    if (fa > fb) {  // 002A0A4E jbe 0x002A0A95
        c.xmm[2] = c.xmm[4];  // 002A0A50 movaps xmm2, xmm4
        c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[4].f[0]);  // 002A0A53 mulss xmm2, xmm4
        c.xmm[0] = c.xmm[2];  // 002A0A57 movaps xmm0, xmm2
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 002A0A5A mulss xmm0, xmm4
        c.xmm[1] = c.xmm[0];  // 002A0A5E movaps xmm1, xmm0
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EE9Cu));  // 002A0A61 mulss xmm0, [0x0083EE9C]
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 002A0A69 mulss xmm1, xmm2
        c.xmm[3] = c.xmm[1];  // 002A0A6D movaps xmm3, xmm1
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(0x83EE98u));  // 002A0A70 mulss xmm1, [0x0083EE98]
        c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 002A0A78 mulss xmm3, xmm2
        c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], F(0x83EE94u));  // 002A0A7C mulss xmm3, [0x0083EE94]
        c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 002A0A84 addss xmm1, xmm3
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002A0A88 addss xmm0, xmm1
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 002A0A8C addss xmm0, xmm4
        goto loc_002A0B29;  // 002A0A90 jmp 0x002A0B29
    }
    x87_push(c, double(F(0x83EB20u)));  // 002A0A95 fld [0x0083EB20]
    { uint32_t ea = (uint32_t)(c.esp + 0x8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Sub(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002A0A9B fsub [esp+0x08]
    { uint32_t ea = (uint32_t)(0x83EB24u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002A0A9F fmul [0x0083EB24]
    FstpF(c, c.esp + 0x14u);  // 002A0AA5 fstp [esp+0x14]
    x87_push(c, double(F(c.esp + 0x14u)));  // 002A0AA9 fld [esp+0x14]
    { ST(c, 0) = std::fabs(ST(c, 0)); }  // 002A0AAD fabs
    FstpF(c, c.esp + 0x14u);  // 002A0AAF fstp [esp+0x14]
    x87_push(c, double(F(c.esp + 0x14u)));  // 002A0AB3 fld [esp+0x14]
    FstpF(c, c.esp + 0x14u);  // 002A0AB7 fstp [esp+0x14]
    x87_push(c, double(F(c.esp + 0x14u)));  // 002A0ABB fld [esp+0x14]
    CallAt(c, 0x0033ACF4, 0x002A0AC4);  // 002A0ABF call 0x0033ACF4
    FstpF(c, c.esp + 0x14u);  // 002A0AC4 fstp [esp+0x14]
    x87_push(c, double(F(c.esp + 0x14u)));  // 002A0AC8 fld [esp+0x14]
    FstpF(c, c.esp + 0x8u);  // 002A0ACC fstp [esp+0x08]
    LoadSS(c, 2, R32(c.esp + 0x8u));  // 002A0AD0 movss xmm2, dword ptr [esp+0x08]
    c.xmm[3] = c.xmm[2];  // 002A0AD6 movaps xmm3, xmm2
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 002A0AD9 mulss xmm3, xmm2
    c.xmm[0] = c.xmm[3];  // 002A0ADD movaps xmm0, xmm3
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 002A0AE0 mulss xmm0, xmm2
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(0x83EBA8u));  // 002A0AE4 mulss xmm2, [0x0083EBA8]
    c.xmm[1] = c.xmm[0];  // 002A0AEC movaps xmm1, xmm0
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EE90u));  // 002A0AEF mulss xmm0, [0x0083EE90]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 002A0AF7 mulss xmm1, xmm3
    c.xmm[4] = c.xmm[1];  // 002A0AFB movaps xmm4, xmm1
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(0x83ED2Cu));  // 002A0AFE mulss xmm1, [0x0083ED2C]
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[3].f[0]);  // 002A0B06 mulss xmm4, xmm3
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], F(0x83EE8Cu));  // 002A0B0A mulss xmm4, [0x0083EE8C]
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[1].f[0];  // 002A0B12 subss xmm4, xmm1
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[0].f[0];  // 002A0B16 subss xmm4, xmm0
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[2].f[0];  // 002A0B1A subss xmm4, xmm2
    c.xmm[4].f[0] = AddSS(c.xmm[4].f[0], F(0x83EE88u));  // 002A0B1E addss xmm4, [0x0083EE88]
    c.xmm[0] = c.xmm[4];  // 002A0B26 movaps xmm0, xmm4
loc_002A0B29:
    c.xmm[1] = c.xmm[0];  // 002A0B29 movaps xmm1, xmm0
loc_002A0B2C:
    c.xmm[0] = X86Xmm{};  // 002A0B2C xorps xmm0, xmm0
    if (c.xmm[0].f[0] > F(c.esp)) {  // 002A0B33 jbe 0x002A0B44
        LoadSS(c, 2, R32(0x83ED00u));  // 002A0B35 movss xmm2, dword ptr [0x0083ED00]
        c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[1].f[0];  // 002A0B3D subss xmm2, xmm1
        c.xmm[1] = c.xmm[2];  // 002A0B41 movaps xmm1, xmm2
    }
    if (c.xmm[0].f[0] > F(c.esp + 0x4u)) {  // 002A0B49 jbe 0x002A0B52
        c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 002A0B4B subss xmm0, xmm1
        c.xmm[1] = c.xmm[0];  // 002A0B4F movaps xmm1, xmm0
    }
    c.xmm[0] = c.xmm[1];  // 002A0B52 movaps xmm0, xmm1
    c.xmm[1] = X86Xmm{};  // 002A0B55 xorps xmm1, xmm1
loc_002A0B58:
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EB60u));  // 002A0B58 mulss xmm0, [0x0083EB60]
    c.xmm[0].f[0] = c.xmm[0].f[0] / F(0x83ED00u);  // 002A0B60 divss xmm0, [0x0083ED00]
    fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 002A0B6B movss [esp+0x0C], xmm0
    if (fa > fb) {  // 002A0B71 jbe 0x002A0B81
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EBCCu));  // 002A0B73 addss xmm0, [0x0083EBCC]
        W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 002A0B7B movss [esp+0x0C], xmm0
    }
    LoadSS(c, 0, R32(c.esi + 0x4u));  // 002A0B81 movss xmm0, dword ptr [esi+0x04]
    LoadSS(c, 1, R32(c.esi));  // 002A0B86 movss xmm1, dword ptr [esi]
    c.xmm[2] = c.xmm[0];  // 002A0B8A movaps xmm2, xmm0
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 002A0B8D mulss xmm2, xmm0
    c.xmm[0] = c.xmm[1];  // 002A0B91 movaps xmm0, xmm1
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002A0B94 mulss xmm0, xmm1
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 002A0B98 addss xmm2, xmm0
    W32(c.esp + 0x14u, c.xmm[2].u[0]);  // 002A0B9C movss [esp+0x14], xmm2
    x87_push(c, double(F(c.esp + 0x14u)));  // 002A0BA2 fld [esp+0x14]
    CallAt(c, 0x0033ACF4, 0x002A0BAB);  // 002A0BA6 call 0x0033ACF4
    FstpF(c, c.esp + 0x14u);  // 002A0BAB fstp [esp+0x14]
    x87_push(c, double(F(c.esp + 0x14u)));  // 002A0BAF fld [esp+0x14]
    c.edx = R32(c.esi + 0x8u);  // 002A0BB3 mov edx, [esi+0x08]
    FstpF(c, c.esp + 0x4u);  // 002A0BB6 fstp [esp+0x04]
    x87_push(c, double(F(c.esp + 0x4u)));  // 002A0BBA fld [esp+0x04]
    W32(c.esp, c.edx);  // 002A0BBE mov [esp], edx
    { ST(c, 0) = std::fabs(ST(c, 0)); }  // 002A0BC1 fabs
    FstpF(c, c.esp + 0x14u);  // 002A0BC3 fstp [esp+0x14]
    x87_push(c, double(F(c.esp + 0x14u)));  // 002A0BC7 fld [esp+0x14]
    FstpF(c, c.esp + 0x8u);  // 002A0BCB fstp [esp+0x08]
    x87_push(c, double(F(c.esp)));  // 002A0BCF fld [esp]
    { ST(c, 0) = std::fabs(ST(c, 0)); }  // 002A0BD2 fabs
    FstpF(c, c.esp + 0x14u);  // 002A0BD4 fstp [esp+0x14]
    x87_push(c, double(F(c.esp + 0x14u)));  // 002A0BD8 fld [esp+0x14]
    FstpF(c, c.esp + 0x10u);  // 002A0BDC fstp [esp+0x10]
    x87_push(c, double(F(c.esp + 0x10u)));  // 002A0BE0 fld [esp+0x10]
    { uint32_t ea = (uint32_t)(c.esp + 0x8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002A0BE4 fadd [esp+0x08]
    { uint32_t ea = (uint32_t)(0x83ED20u); x87_push(c, kernel::G<double>(ea)); }  // 002A0BE8 fld [0x0083ED20]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 002A0BEE fucomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 002A0BF0 fstp st0
    SetHigh8(c.eax, LahfOf(da, db));  // 002A0BF2 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 002A0BF6 jp 0x002A0C00
        c.xmm[0] = X86Xmm{};  // 002A0BF8 xorps xmm0, xmm0
        goto loc_002A0E5C;  // 002A0BFB jmp 0x002A0E5C
    }
    x87_push(c, double(F(c.esp)));  // 002A0C00 fld [esp]
    { uint32_t ea = (uint32_t)(c.esp); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002A0C03 fmul [esp]
    x87_push(c, double(F(c.esp + 0x4u)));  // 002A0C06 fld [esp+0x04]
    { uint32_t ea = (uint32_t)(c.esp + 0x4u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002A0C0A fmul [esp+0x04]
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, X87Add(d, s)); x87_pop(c); }  // 002A0C0E faddp st1, st0
    CallAt(c, 0x0033ACF4, 0x002A0C15);  // 002A0C10 call 0x0033ACF4
    FstpF(c, c.esp + 0x14u);  // 002A0C15 fstp [esp+0x14]
    x87_push(c, double(F(c.esp + 0x14u)));  // 002A0C19 fld [esp+0x14]
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 002A0C1D movss xmm0, dword ptr [esp+0x10]
    { uint32_t ea = (uint32_t)(0x83EB20u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87DivR(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002A0C23 fdivr [0x0083EB20]
    LoadSS(c, 1, R32(c.esp + 0x8u));  // 002A0C29 movss xmm1, dword ptr [esp+0x08]
    fa = c.xmm[0].f[0]; fb = c.xmm[1].f[0];
    FstpF(c, c.esp + 0x14u);  // 002A0C32 fstp [esp+0x14]
    LoadSS(c, 4, R32(c.esp + 0x14u));  // 002A0C36 movss xmm4, dword ptr [esp+0x14]
    if (!(fa > fb)) goto loc_002A0D46;  // 002A0C3C jbe 0x002A0D46
    LoadSS(c, 0, R32(0x83EB24u));  // 002A0C42 movss xmm0, dword ptr [0x0083EB24]
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[1].f[0]);  // 002A0C4A mulss xmm4, xmm1
    fa = c.xmm[0].f[0]; fb = c.xmm[4].f[0];
    W32(c.esp + 0x8u, c.xmm[4].u[0]);  // 002A0C51 movss [esp+0x08], xmm4
    if (fa > fb) {  // 002A0C57 jbe 0x002A0C9E
        c.xmm[2] = c.xmm[4];  // 002A0C59 movaps xmm2, xmm4
        c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[4].f[0]);  // 002A0C5C mulss xmm2, xmm4
        c.xmm[0] = c.xmm[2];  // 002A0C60 movaps xmm0, xmm2
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 002A0C63 mulss xmm0, xmm4
        c.xmm[1] = c.xmm[0];  // 002A0C67 movaps xmm1, xmm0
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EE9Cu));  // 002A0C6A mulss xmm0, [0x0083EE9C]
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 002A0C72 mulss xmm1, xmm2
        c.xmm[3] = c.xmm[1];  // 002A0C76 movaps xmm3, xmm1
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(0x83EE98u));  // 002A0C79 mulss xmm1, [0x0083EE98]
        c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 002A0C81 mulss xmm3, xmm2
        c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], F(0x83EE94u));  // 002A0C85 mulss xmm3, [0x0083EE94]
        c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 002A0C8D addss xmm1, xmm3
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002A0C91 addss xmm0, xmm1
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 002A0C95 addss xmm0, xmm4
        goto loc_002A0D32;  // 002A0C99 jmp 0x002A0D32
    }
    x87_push(c, double(F(0x83EB20u)));  // 002A0C9E fld [0x0083EB20]
    { uint32_t ea = (uint32_t)(c.esp + 0x8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Sub(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002A0CA4 fsub [esp+0x08]
    { uint32_t ea = (uint32_t)(0x83EB24u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002A0CA8 fmul [0x0083EB24]
    FstpF(c, c.esp + 0x14u);  // 002A0CAE fstp [esp+0x14]
    x87_push(c, double(F(c.esp + 0x14u)));  // 002A0CB2 fld [esp+0x14]
    { ST(c, 0) = std::fabs(ST(c, 0)); }  // 002A0CB6 fabs
    FstpF(c, c.esp + 0x14u);  // 002A0CB8 fstp [esp+0x14]
    x87_push(c, double(F(c.esp + 0x14u)));  // 002A0CBC fld [esp+0x14]
    FstpF(c, c.esp + 0x14u);  // 002A0CC0 fstp [esp+0x14]
    x87_push(c, double(F(c.esp + 0x14u)));  // 002A0CC4 fld [esp+0x14]
    CallAt(c, 0x0033ACF4, 0x002A0CCD);  // 002A0CC8 call 0x0033ACF4
    FstpF(c, c.esp + 0x14u);  // 002A0CCD fstp [esp+0x14]
    x87_push(c, double(F(c.esp + 0x14u)));  // 002A0CD1 fld [esp+0x14]
    FstpF(c, c.esp + 0x8u);  // 002A0CD5 fstp [esp+0x08]
    LoadSS(c, 2, R32(c.esp + 0x8u));  // 002A0CD9 movss xmm2, dword ptr [esp+0x08]
    c.xmm[3] = c.xmm[2];  // 002A0CDF movaps xmm3, xmm2
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 002A0CE2 mulss xmm3, xmm2
    c.xmm[0] = c.xmm[3];  // 002A0CE6 movaps xmm0, xmm3
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 002A0CE9 mulss xmm0, xmm2
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(0x83EBA8u));  // 002A0CED mulss xmm2, [0x0083EBA8]
    c.xmm[1] = c.xmm[0];  // 002A0CF5 movaps xmm1, xmm0
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EE90u));  // 002A0CF8 mulss xmm0, [0x0083EE90]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 002A0D00 mulss xmm1, xmm3
    c.xmm[4] = c.xmm[1];  // 002A0D04 movaps xmm4, xmm1
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(0x83ED2Cu));  // 002A0D07 mulss xmm1, [0x0083ED2C]
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[3].f[0]);  // 002A0D0F mulss xmm4, xmm3
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], F(0x83EE8Cu));  // 002A0D13 mulss xmm4, [0x0083EE8C]
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[1].f[0];  // 002A0D1B subss xmm4, xmm1
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[0].f[0];  // 002A0D1F subss xmm4, xmm0
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[2].f[0];  // 002A0D23 subss xmm4, xmm2
    c.xmm[4].f[0] = AddSS(c.xmm[4].f[0], F(0x83EE88u));  // 002A0D27 addss xmm4, [0x0083EE88]
    c.xmm[0] = c.xmm[4];  // 002A0D2F movaps xmm0, xmm4
loc_002A0D32:
    LoadSS(c, 1, R32(0x83ED0Cu));  // 002A0D32 movss xmm1, dword ptr [0x0083ED0C]
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 002A0D3A subss xmm1, xmm0
    c.xmm[0] = c.xmm[1];  // 002A0D3E movaps xmm0, xmm1
    goto loc_002A0E36;  // 002A0D41 jmp 0x002A0E36
loc_002A0D46:
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[0].f[0]);  // 002A0D46 mulss xmm4, xmm0
    LoadSS(c, 0, R32(0x83EB24u));  // 002A0D4A movss xmm0, dword ptr [0x0083EB24]
    fa = c.xmm[0].f[0]; fb = c.xmm[4].f[0];
    W32(c.esp + 0x8u, c.xmm[4].u[0]);  // 002A0D55 movss [esp+0x08], xmm4
    if (fa > fb) {  // 002A0D5B jbe 0x002A0DA2
        c.xmm[2] = c.xmm[4];  // 002A0D5D movaps xmm2, xmm4
        c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[4].f[0]);  // 002A0D60 mulss xmm2, xmm4
        c.xmm[0] = c.xmm[2];  // 002A0D64 movaps xmm0, xmm2
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 002A0D67 mulss xmm0, xmm4
        c.xmm[1] = c.xmm[0];  // 002A0D6B movaps xmm1, xmm0
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EE9Cu));  // 002A0D6E mulss xmm0, [0x0083EE9C]
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 002A0D76 mulss xmm1, xmm2
        c.xmm[3] = c.xmm[1];  // 002A0D7A movaps xmm3, xmm1
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(0x83EE98u));  // 002A0D7D mulss xmm1, [0x0083EE98]
        c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 002A0D85 mulss xmm3, xmm2
        c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], F(0x83EE94u));  // 002A0D89 mulss xmm3, [0x0083EE94]
        c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 002A0D91 addss xmm1, xmm3
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002A0D95 addss xmm0, xmm1
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 002A0D99 addss xmm0, xmm4
        goto loc_002A0E36;  // 002A0D9D jmp 0x002A0E36
    }
    x87_push(c, double(F(0x83EB20u)));  // 002A0DA2 fld [0x0083EB20]
    { uint32_t ea = (uint32_t)(c.esp + 0x8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Sub(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002A0DA8 fsub [esp+0x08]
    { uint32_t ea = (uint32_t)(0x83EB24u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002A0DAC fmul [0x0083EB24]
    FstpF(c, c.esp + 0x14u);  // 002A0DB2 fstp [esp+0x14]
    x87_push(c, double(F(c.esp + 0x14u)));  // 002A0DB6 fld [esp+0x14]
    { ST(c, 0) = std::fabs(ST(c, 0)); }  // 002A0DBA fabs
    FstpF(c, c.esp + 0x14u);  // 002A0DBC fstp [esp+0x14]
    x87_push(c, double(F(c.esp + 0x14u)));  // 002A0DC0 fld [esp+0x14]
    FstpF(c, c.esp + 0x14u);  // 002A0DC4 fstp [esp+0x14]
    x87_push(c, double(F(c.esp + 0x14u)));  // 002A0DC8 fld [esp+0x14]
    CallAt(c, 0x0033ACF4, 0x002A0DD1);  // 002A0DCC call 0x0033ACF4
    FstpF(c, c.esp + 0x14u);  // 002A0DD1 fstp [esp+0x14]
    x87_push(c, double(F(c.esp + 0x14u)));  // 002A0DD5 fld [esp+0x14]
    FstpF(c, c.esp + 0x8u);  // 002A0DD9 fstp [esp+0x08]
    LoadSS(c, 2, R32(c.esp + 0x8u));  // 002A0DDD movss xmm2, dword ptr [esp+0x08]
    c.xmm[3] = c.xmm[2];  // 002A0DE3 movaps xmm3, xmm2
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 002A0DE6 mulss xmm3, xmm2
    c.xmm[0] = c.xmm[3];  // 002A0DEA movaps xmm0, xmm3
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 002A0DED mulss xmm0, xmm2
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(0x83EBA8u));  // 002A0DF1 mulss xmm2, [0x0083EBA8]
    c.xmm[1] = c.xmm[0];  // 002A0DF9 movaps xmm1, xmm0
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EE90u));  // 002A0DFC mulss xmm0, [0x0083EE90]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 002A0E04 mulss xmm1, xmm3
    c.xmm[4] = c.xmm[1];  // 002A0E08 movaps xmm4, xmm1
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(0x83ED2Cu));  // 002A0E0B mulss xmm1, [0x0083ED2C]
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[3].f[0]);  // 002A0E13 mulss xmm4, xmm3
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], F(0x83EE8Cu));  // 002A0E17 mulss xmm4, [0x0083EE8C]
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[1].f[0];  // 002A0E1F subss xmm4, xmm1
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[0].f[0];  // 002A0E23 subss xmm4, xmm0
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[2].f[0];  // 002A0E27 subss xmm4, xmm2
    c.xmm[4].f[0] = AddSS(c.xmm[4].f[0], F(0x83EE88u));  // 002A0E2B addss xmm4, [0x0083EE88]
    c.xmm[0] = c.xmm[4];  // 002A0E33 movaps xmm0, xmm4
loc_002A0E36:
    c.xmm[1] = X86Xmm{};  // 002A0E36 xorps xmm1, xmm1
    if (c.xmm[1].f[0] > F(c.esp + 0x4u)) {  // 002A0E3E jbe 0x002A0E4F
        LoadSS(c, 2, R32(0x83ED00u));  // 002A0E40 movss xmm2, dword ptr [0x0083ED00]
        c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[0].f[0];  // 002A0E48 subss xmm2, xmm0
        c.xmm[0] = c.xmm[2];  // 002A0E4C movaps xmm0, xmm2
    }
    if (!(c.xmm[1].f[0] > F(c.esp))) goto loc_002A0E5C;  // 002A0E53 jbe 0x002A0E5C
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 002A0E55 subss xmm1, xmm0
    c.xmm[0] = c.xmm[1];  // 002A0E59 movaps xmm0, xmm1
loc_002A0E5C:
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EBD0u));  // 002A0E5C mulss xmm0, [0x0083EBD0]
    c.xmm[0].f[0] = c.xmm[0].f[0] / F(0x83ED00u);  // 002A0E64 divss xmm0, [0x0083ED00]
    c.xmm[1] = X86Xmm{};  // 002A0E6C xorps xmm1, xmm1
    if (!(c.xmm[1].f[0] > c.xmm[0].f[0])) goto loc_002A0E7C;  // 002A0E72 jbe 0x002A0E7C
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EBCCu));  // 002A0E74 addss xmm0, [0x0083EBCC]
loc_002A0E7C:
    W32(c.edi, c.xmm[0].u[0]);  // 002A0E7C movss [edi], xmm0
    LoadSS(c, 0, R32(c.esp + 0xCu));  // 002A0E80 movss xmm0, dword ptr [esp+0x0C]
    W32(c.edi + 0x4u, c.xmm[0].u[0]);  // 002A0E86 movss [edi+0x04], xmm0
    W32(c.edi + 0x8u, c.xmm[1].u[0]);  // 002A0E8B movss [edi+0x08], xmm1
    c.esp = c.esp + 0x18u;  // 002A0E90 add esp, 0x18
    return Ret(c);  // 002A0E93 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002A0850) { decomp::exact::VecToAngles(ctx); }

// vectoangles_2: the vector in esi, the angles out in edi
namespace decomp::exact {
// vectoangles_2: vectoangles (above) without the wrap to [0, 360): the pitch, yaw and roll (0) in degrees of the
// vector v (esi) into angles (edi; it may be v), each in (-180, 180]. A vector along z (x and y both 0) gets yaw 0 and
// pitch -90 (up, z > 0, 0x0083efc8) or 90. The same arc tangents as vectoangles, but the game keeps the vector's y
// in xmm1 and the zero in xmm0 at the start, the yaw on the stack instead of xmm0, and leaves xmm0 0, xmm1 the pitch
// and xmm2 the yaw at the end. eax as the last lahf leaves it (after ecx = y and the square roots' eax, ecx and edx;
// edx = z), xmm3 and xmm4 as the series leave them
static void VecToAngles2(X86Context& c) {
    float fa = 0, fb = 0;
    double da = 0, db = 0;
    LoadSS(c, 1, R32(c.esi + 0x4u));  // 002A0210 movss xmm1, dword ptr [esi+0x04]
    c.xmm[0] = X86Xmm{};  // 002A0215 xorps xmm0, xmm0
    c.esp = c.esp - 0x18u;  // 002A0218 sub esp, 0x18
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 002A021E lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_002A0272;  // 002A0222 jp 0x002A0272
    LoadSS(c, 1, R32(c.esi));  // 002A0224 movss xmm1, dword ptr [esi]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 002A022B lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_002A0272;  // 002A022F jp 0x002A0272
    LoadSS(c, 1, R32(c.esi + 0x8u));  // 002A0231 movss xmm1, dword ptr [esi+0x08]
    fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
    c.xmm[2] = c.xmm[0];  // 002A0239 movaps xmm2, xmm0
    if (fa > fb) {  // 002A023C jbe 0x002A0258
        LoadSS(c, 1, R32(0x83EFC8u));  // 002A023E movss xmm1, dword ptr [0x0083EFC8]
        W32(c.edi, c.xmm[1].u[0]);  // 002A0246 movss [edi], xmm1
        W32(c.edi + 0x4u, c.xmm[2].u[0]);  // 002A024A movss [edi+0x04], xmm2
        W32(c.edi + 0x8u, c.xmm[0].u[0]);  // 002A024F movss [edi+0x08], xmm0
        c.esp = c.esp + 0x18u;  // 002A0254 add esp, 0x18
        return Ret(c);  // 002A0257 ret
    }
    LoadSS(c, 1, R32(0x83EB64u));  // 002A0258 movss xmm1, dword ptr [0x0083EB64]
    W32(c.edi, c.xmm[1].u[0]);  // 002A0260 movss [edi], xmm1
    W32(c.edi + 0x4u, c.xmm[2].u[0]);  // 002A0264 movss [edi+0x04], xmm2
    W32(c.edi + 0x8u, c.xmm[0].u[0]);  // 002A0269 movss [edi+0x08], xmm0
    c.esp = c.esp + 0x18u;  // 002A026E add esp, 0x18
    return Ret(c);  // 002A0271 ret
loc_002A0272:
    c.eax = R32(c.esi);  // 002A0272 mov eax, [esi]
    c.ecx = R32(c.esi + 0x4u);  // 002A0274 mov ecx, [esi+0x04]
    W32(c.esp, c.eax);  // 002A0277 mov [esp], eax
    x87_push(c, double(F(c.esp)));  // 002A027A fld [esp]
    W32(c.esp + 0x4u, c.ecx);  // 002A027D mov [esp+0x04], ecx
    { ST(c, 0) = std::fabs(ST(c, 0)); }  // 002A0281 fabs
    FstpF(c, c.esp + 0x10u);  // 002A0283 fstp [esp+0x10]
    x87_push(c, double(F(c.esp + 0x10u)));  // 002A0287 fld [esp+0x10]
    FstpF(c, c.esp + 0xCu);  // 002A028B fstp [esp+0x0C]
    x87_push(c, double(F(c.esp + 0x4u)));  // 002A028F fld [esp+0x04]
    { ST(c, 0) = std::fabs(ST(c, 0)); }  // 002A0293 fabs
    FstpF(c, c.esp + 0x10u);  // 002A0295 fstp [esp+0x10]
    x87_push(c, double(F(c.esp + 0x10u)));  // 002A0299 fld [esp+0x10]
    FstpF(c, c.esp + 0x8u);  // 002A029D fstp [esp+0x08]
    x87_push(c, double(F(c.esp + 0x8u)));  // 002A02A1 fld [esp+0x08]
    { uint32_t ea = (uint32_t)(c.esp + 0xCu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002A02A5 fadd [esp+0x0C]
    { uint32_t ea = (uint32_t)(0x83ED20u); x87_push(c, kernel::G<double>(ea)); }  // 002A02A9 fld [0x0083ED20]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 002A02AF fucomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 002A02B1 fstp st0
    SetHigh8(c.eax, LahfOf(da, db));  // 002A02B3 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_002A0528;  // 002A02B7 jnp 0x002A0528
    x87_push(c, double(F(c.esp + 0x4u)));  // 002A02BD fld [esp+0x04]
    { uint32_t ea = (uint32_t)(c.esp + 0x4u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002A02C1 fmul [esp+0x04]
    x87_push(c, double(F(c.esp)));  // 002A02C5 fld [esp]
    { uint32_t ea = (uint32_t)(c.esp); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002A02C8 fmul [esp]
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, X87Add(d, s)); x87_pop(c); }  // 002A02CB faddp st1, st0
    CallAt(c, 0x0033ACF4, 0x002A02D2);  // 002A02CD call 0x0033ACF4
    FstpF(c, c.esp + 0x10u);  // 002A02D2 fstp [esp+0x10]
    x87_push(c, double(F(c.esp + 0x10u)));  // 002A02D6 fld [esp+0x10]
    LoadSS(c, 0, R32(c.esp + 0x8u));  // 002A02DA movss xmm0, dword ptr [esp+0x08]
    { uint32_t ea = (uint32_t)(0x83EB20u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87DivR(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002A02E0 fdivr [0x0083EB20]
    LoadSS(c, 1, R32(c.esp + 0xCu));  // 002A02E6 movss xmm1, dword ptr [esp+0x0C]
    fa = c.xmm[0].f[0]; fb = c.xmm[1].f[0];
    FstpF(c, c.esp + 0x10u);  // 002A02EF fstp [esp+0x10]
    LoadSS(c, 4, R32(c.esp + 0x10u));  // 002A02F3 movss xmm4, dword ptr [esp+0x10]
    if (fa > fb) {  // 002A02F9 jbe 0x002A040C
        LoadSS(c, 0, R32(0x83EB24u));  // 002A02FF movss xmm0, dword ptr [0x0083EB24]
        c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[1].f[0]);  // 002A0307 mulss xmm4, xmm1
        fa = c.xmm[0].f[0]; fb = c.xmm[4].f[0];
        W32(c.esp + 0x8u, c.xmm[4].u[0]);  // 002A030E movss [esp+0x08], xmm4
        if (fa > fb) {  // 002A0314 jbe 0x002A0367
            c.xmm[2] = c.xmm[4];  // 002A0316 movaps xmm2, xmm4
            c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[4].f[0]);  // 002A0319 mulss xmm2, xmm4
            c.xmm[0] = c.xmm[2];  // 002A031D movaps xmm0, xmm2
            c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 002A0320 mulss xmm0, xmm4
            c.xmm[1] = c.xmm[0];  // 002A0324 movaps xmm1, xmm0
            c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EE9Cu));  // 002A0327 mulss xmm0, [0x0083EE9C]
            c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 002A032F mulss xmm1, xmm2
            c.xmm[3] = c.xmm[1];  // 002A0333 movaps xmm3, xmm1
            c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(0x83EE98u));  // 002A0336 mulss xmm1, [0x0083EE98]
            c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 002A033E mulss xmm3, xmm2
            c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], F(0x83EE94u));  // 002A0342 mulss xmm3, [0x0083EE94]
            c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 002A034A addss xmm1, xmm3
            c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002A034E addss xmm0, xmm1
            LoadSS(c, 1, R32(0x83ED0Cu));  // 002A0352 movss xmm1, dword ptr [0x0083ED0C]
            c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 002A035A addss xmm0, xmm4
            c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 002A035E subss xmm1, xmm0
            goto loc_002A04FF;  // 002A0362 jmp 0x002A04FF
        }
        x87_push(c, double(F(0x83EB20u)));  // 002A0367 fld [0x0083EB20]
        { uint32_t ea = (uint32_t)(c.esp + 0x8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Sub(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002A036D fsub [esp+0x08]
        { uint32_t ea = (uint32_t)(0x83EB24u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002A0371 fmul [0x0083EB24]
        FstpF(c, c.esp + 0x10u);  // 002A0377 fstp [esp+0x10]
        x87_push(c, double(F(c.esp + 0x10u)));  // 002A037B fld [esp+0x10]
        { ST(c, 0) = std::fabs(ST(c, 0)); }  // 002A037F fabs
        FstpF(c, c.esp + 0x10u);  // 002A0381 fstp [esp+0x10]
        x87_push(c, double(F(c.esp + 0x10u)));  // 002A0385 fld [esp+0x10]
        FstpF(c, c.esp + 0x10u);  // 002A0389 fstp [esp+0x10]
        x87_push(c, double(F(c.esp + 0x10u)));  // 002A038D fld [esp+0x10]
        CallAt(c, 0x0033ACF4, 0x002A0396);  // 002A0391 call 0x0033ACF4
        FstpF(c, c.esp + 0x10u);  // 002A0396 fstp [esp+0x10]
        x87_push(c, double(F(c.esp + 0x10u)));  // 002A039A fld [esp+0x10]
        FstpF(c, c.esp + 0x8u);  // 002A039E fstp [esp+0x08]
        LoadSS(c, 2, R32(c.esp + 0x8u));  // 002A03A2 movss xmm2, dword ptr [esp+0x08]
        c.xmm[3] = c.xmm[2];  // 002A03A8 movaps xmm3, xmm2
        c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 002A03AB mulss xmm3, xmm2
        c.xmm[0] = c.xmm[3];  // 002A03AF movaps xmm0, xmm3
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 002A03B2 mulss xmm0, xmm2
        c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(0x83EBA8u));  // 002A03B6 mulss xmm2, [0x0083EBA8]
        c.xmm[1] = c.xmm[0];  // 002A03BE movaps xmm1, xmm0
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EE90u));  // 002A03C1 mulss xmm0, [0x0083EE90]
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 002A03C9 mulss xmm1, xmm3
        c.xmm[4] = c.xmm[1];  // 002A03CD movaps xmm4, xmm1
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(0x83ED2Cu));  // 002A03D0 mulss xmm1, [0x0083ED2C]
        c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[3].f[0]);  // 002A03D8 mulss xmm4, xmm3
        c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], F(0x83EE8Cu));  // 002A03DC mulss xmm4, [0x0083EE8C]
        c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[1].f[0];  // 002A03E4 subss xmm4, xmm1
        LoadSS(c, 1, R32(0x83ED0Cu));  // 002A03E8 movss xmm1, dword ptr [0x0083ED0C]
        c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[0].f[0];  // 002A03F0 subss xmm4, xmm0
        c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[2].f[0];  // 002A03F4 subss xmm4, xmm2
        c.xmm[4].f[0] = AddSS(c.xmm[4].f[0], F(0x83EE88u));  // 002A03F8 addss xmm4, [0x0083EE88]
        c.xmm[0] = c.xmm[4];  // 002A0400 movaps xmm0, xmm4
        c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 002A0403 subss xmm1, xmm0
        goto loc_002A04FF;  // 002A0407 jmp 0x002A04FF
    }
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[0].f[0]);  // 002A040C mulss xmm4, xmm0
    LoadSS(c, 0, R32(0x83EB24u));  // 002A0410 movss xmm0, dword ptr [0x0083EB24]
    fa = c.xmm[0].f[0]; fb = c.xmm[4].f[0];
    W32(c.esp + 0x8u, c.xmm[4].u[0]);  // 002A041B movss [esp+0x08], xmm4
    if (fa > fb) {  // 002A0421 jbe 0x002A0468
        c.xmm[2] = c.xmm[4];  // 002A0423 movaps xmm2, xmm4
        c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[4].f[0]);  // 002A0426 mulss xmm2, xmm4
        c.xmm[0] = c.xmm[2];  // 002A042A movaps xmm0, xmm2
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 002A042D mulss xmm0, xmm4
        c.xmm[1] = c.xmm[0];  // 002A0431 movaps xmm1, xmm0
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EE9Cu));  // 002A0434 mulss xmm0, [0x0083EE9C]
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 002A043C mulss xmm1, xmm2
        c.xmm[3] = c.xmm[1];  // 002A0440 movaps xmm3, xmm1
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(0x83EE98u));  // 002A0443 mulss xmm1, [0x0083EE98]
        c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 002A044B mulss xmm3, xmm2
        c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], F(0x83EE94u));  // 002A044F mulss xmm3, [0x0083EE94]
        c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 002A0457 addss xmm1, xmm3
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002A045B addss xmm0, xmm1
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 002A045F addss xmm0, xmm4
        goto loc_002A04FC;  // 002A0463 jmp 0x002A04FC
    }
    x87_push(c, double(F(0x83EB20u)));  // 002A0468 fld [0x0083EB20]
    { uint32_t ea = (uint32_t)(c.esp + 0x8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Sub(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002A046E fsub [esp+0x08]
    { uint32_t ea = (uint32_t)(0x83EB24u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002A0472 fmul [0x0083EB24]
    FstpF(c, c.esp + 0x10u);  // 002A0478 fstp [esp+0x10]
    x87_push(c, double(F(c.esp + 0x10u)));  // 002A047C fld [esp+0x10]
    { ST(c, 0) = std::fabs(ST(c, 0)); }  // 002A0480 fabs
    FstpF(c, c.esp + 0x10u);  // 002A0482 fstp [esp+0x10]
    x87_push(c, double(F(c.esp + 0x10u)));  // 002A0486 fld [esp+0x10]
    FstpF(c, c.esp + 0x10u);  // 002A048A fstp [esp+0x10]
    x87_push(c, double(F(c.esp + 0x10u)));  // 002A048E fld [esp+0x10]
    CallAt(c, 0x0033ACF4, 0x002A0497);  // 002A0492 call 0x0033ACF4
    FstpF(c, c.esp + 0x10u);  // 002A0497 fstp [esp+0x10]
    x87_push(c, double(F(c.esp + 0x10u)));  // 002A049B fld [esp+0x10]
    FstpF(c, c.esp + 0x8u);  // 002A049F fstp [esp+0x08]
    LoadSS(c, 2, R32(c.esp + 0x8u));  // 002A04A3 movss xmm2, dword ptr [esp+0x08]
    c.xmm[3] = c.xmm[2];  // 002A04A9 movaps xmm3, xmm2
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 002A04AC mulss xmm3, xmm2
    c.xmm[0] = c.xmm[3];  // 002A04B0 movaps xmm0, xmm3
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 002A04B3 mulss xmm0, xmm2
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(0x83EBA8u));  // 002A04B7 mulss xmm2, [0x0083EBA8]
    c.xmm[1] = c.xmm[0];  // 002A04BF movaps xmm1, xmm0
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EE90u));  // 002A04C2 mulss xmm0, [0x0083EE90]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 002A04CA mulss xmm1, xmm3
    c.xmm[4] = c.xmm[1];  // 002A04CE movaps xmm4, xmm1
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(0x83ED2Cu));  // 002A04D1 mulss xmm1, [0x0083ED2C]
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[3].f[0]);  // 002A04D9 mulss xmm4, xmm3
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], F(0x83EE8Cu));  // 002A04DD mulss xmm4, [0x0083EE8C]
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[1].f[0];  // 002A04E5 subss xmm4, xmm1
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[0].f[0];  // 002A04E9 subss xmm4, xmm0
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[2].f[0];  // 002A04ED subss xmm4, xmm2
    c.xmm[4].f[0] = AddSS(c.xmm[4].f[0], F(0x83EE88u));  // 002A04F1 addss xmm4, [0x0083EE88]
    c.xmm[0] = c.xmm[4];  // 002A04F9 movaps xmm0, xmm4
loc_002A04FC:
    c.xmm[1] = c.xmm[0];  // 002A04FC movaps xmm1, xmm0
loc_002A04FF:
    c.xmm[0] = X86Xmm{};  // 002A04FF xorps xmm0, xmm0
    if (c.xmm[0].f[0] > F(c.esp)) {  // 002A0506 jbe 0x002A0517
        LoadSS(c, 2, R32(0x83ED00u));  // 002A0508 movss xmm2, dword ptr [0x0083ED00]
        c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[1].f[0];  // 002A0510 subss xmm2, xmm1
        c.xmm[1] = c.xmm[2];  // 002A0514 movaps xmm1, xmm2
    }
    if (c.xmm[0].f[0] > F(c.esp + 0x4u)) {  // 002A051C jbe 0x002A0525
        c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 002A051E subss xmm0, xmm1
        c.xmm[1] = c.xmm[0];  // 002A0522 movaps xmm1, xmm0
    }
    c.xmm[0] = c.xmm[1];  // 002A0525 movaps xmm0, xmm1
loc_002A0528:
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EB60u));  // 002A0528 mulss xmm0, [0x0083EB60]
    c.xmm[0].f[0] = c.xmm[0].f[0] / F(0x83ED00u);  // 002A0530 divss xmm0, [0x0083ED00]
    LoadSS(c, 1, R32(c.esi));  // 002A0538 movss xmm1, dword ptr [esi]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 002A053C movss [esp+0x14], xmm0
    LoadSS(c, 0, R32(c.esi + 0x4u));  // 002A0542 movss xmm0, dword ptr [esi+0x04]
    c.xmm[2] = c.xmm[0];  // 002A0547 movaps xmm2, xmm0
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 002A054A mulss xmm2, xmm0
    c.xmm[0] = c.xmm[1];  // 002A054E movaps xmm0, xmm1
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002A0551 mulss xmm0, xmm1
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 002A0555 addss xmm2, xmm0
    W32(c.esp + 0x10u, c.xmm[2].u[0]);  // 002A0559 movss [esp+0x10], xmm2
    x87_push(c, double(F(c.esp + 0x10u)));  // 002A055F fld [esp+0x10]
    CallAt(c, 0x0033ACF4, 0x002A0568);  // 002A0563 call 0x0033ACF4
    FstpF(c, c.esp + 0x10u);  // 002A0568 fstp [esp+0x10]
    x87_push(c, double(F(c.esp + 0x10u)));  // 002A056C fld [esp+0x10]
    c.edx = R32(c.esi + 0x8u);  // 002A0570 mov edx, [esi+0x08]
    FstpF(c, c.esp + 0x4u);  // 002A0573 fstp [esp+0x04]
    x87_push(c, double(F(c.esp + 0x4u)));  // 002A0577 fld [esp+0x04]
    W32(c.esp, c.edx);  // 002A057B mov [esp], edx
    { ST(c, 0) = std::fabs(ST(c, 0)); }  // 002A057E fabs
    FstpF(c, c.esp + 0x10u);  // 002A0580 fstp [esp+0x10]
    x87_push(c, double(F(c.esp + 0x10u)));  // 002A0584 fld [esp+0x10]
    FstpF(c, c.esp + 0xCu);  // 002A0588 fstp [esp+0x0C]
    x87_push(c, double(F(c.esp)));  // 002A058C fld [esp]
    { ST(c, 0) = std::fabs(ST(c, 0)); }  // 002A058F fabs
    FstpF(c, c.esp + 0x10u);  // 002A0591 fstp [esp+0x10]
    x87_push(c, double(F(c.esp + 0x10u)));  // 002A0595 fld [esp+0x10]
    FstpF(c, c.esp + 0x10u);  // 002A0599 fstp [esp+0x10]
    x87_push(c, double(F(c.esp + 0x10u)));  // 002A059D fld [esp+0x10]
    { uint32_t ea = (uint32_t)(c.esp + 0xCu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002A05A1 fadd [esp+0x0C]
    { uint32_t ea = (uint32_t)(0x83ED20u); x87_push(c, kernel::G<double>(ea)); }  // 002A05A5 fld [0x0083ED20]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 002A05AB fucomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 002A05AD fstp st0
    SetHigh8(c.eax, LahfOf(da, db));  // 002A05AF lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 002A05B3 jp 0x002A05BD
        c.xmm[0] = X86Xmm{};  // 002A05B5 xorps xmm0, xmm0
        goto loc_002A0819;  // 002A05B8 jmp 0x002A0819
    }
    x87_push(c, double(F(c.esp)));  // 002A05BD fld [esp]
    { uint32_t ea = (uint32_t)(c.esp); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002A05C0 fmul [esp]
    x87_push(c, double(F(c.esp + 0x4u)));  // 002A05C3 fld [esp+0x04]
    { uint32_t ea = (uint32_t)(c.esp + 0x4u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002A05C7 fmul [esp+0x04]
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, X87Add(d, s)); x87_pop(c); }  // 002A05CB faddp st1, st0
    CallAt(c, 0x0033ACF4, 0x002A05D2);  // 002A05CD call 0x0033ACF4
    FstpF(c, c.esp + 0x8u);  // 002A05D2 fstp [esp+0x08]
    x87_push(c, double(F(c.esp + 0x8u)));  // 002A05D6 fld [esp+0x08]
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 002A05DA movss xmm0, dword ptr [esp+0x10]
    { uint32_t ea = (uint32_t)(0x83EB20u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87DivR(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002A05E0 fdivr [0x0083EB20]
    LoadSS(c, 1, R32(c.esp + 0xCu));  // 002A05E6 movss xmm1, dword ptr [esp+0x0C]
    fa = c.xmm[0].f[0]; fb = c.xmm[1].f[0];
    FstpF(c, c.esp + 0x8u);  // 002A05EF fstp [esp+0x08]
    LoadSS(c, 4, R32(c.esp + 0x8u));  // 002A05F3 movss xmm4, dword ptr [esp+0x08]
    if (!(fa > fb)) goto loc_002A0703;  // 002A05F9 jbe 0x002A0703
    LoadSS(c, 0, R32(0x83EB24u));  // 002A05FF movss xmm0, dword ptr [0x0083EB24]
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[1].f[0]);  // 002A0607 mulss xmm4, xmm1
    fa = c.xmm[0].f[0]; fb = c.xmm[4].f[0];
    W32(c.esp + 0x8u, c.xmm[4].u[0]);  // 002A060E movss [esp+0x08], xmm4
    if (fa > fb) {  // 002A0614 jbe 0x002A065B
        c.xmm[2] = c.xmm[4];  // 002A0616 movaps xmm2, xmm4
        c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[4].f[0]);  // 002A0619 mulss xmm2, xmm4
        c.xmm[0] = c.xmm[2];  // 002A061D movaps xmm0, xmm2
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 002A0620 mulss xmm0, xmm4
        c.xmm[1] = c.xmm[0];  // 002A0624 movaps xmm1, xmm0
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EE9Cu));  // 002A0627 mulss xmm0, [0x0083EE9C]
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 002A062F mulss xmm1, xmm2
        c.xmm[3] = c.xmm[1];  // 002A0633 movaps xmm3, xmm1
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(0x83EE98u));  // 002A0636 mulss xmm1, [0x0083EE98]
        c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 002A063E mulss xmm3, xmm2
        c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], F(0x83EE94u));  // 002A0642 mulss xmm3, [0x0083EE94]
        c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 002A064A addss xmm1, xmm3
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002A064E addss xmm0, xmm1
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 002A0652 addss xmm0, xmm4
        goto loc_002A06EF;  // 002A0656 jmp 0x002A06EF
    }
    x87_push(c, double(F(0x83EB20u)));  // 002A065B fld [0x0083EB20]
    { uint32_t ea = (uint32_t)(c.esp + 0x8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Sub(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002A0661 fsub [esp+0x08]
    { uint32_t ea = (uint32_t)(0x83EB24u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002A0665 fmul [0x0083EB24]
    FstpF(c, c.esp + 0x10u);  // 002A066B fstp [esp+0x10]
    x87_push(c, double(F(c.esp + 0x10u)));  // 002A066F fld [esp+0x10]
    { ST(c, 0) = std::fabs(ST(c, 0)); }  // 002A0673 fabs
    FstpF(c, c.esp + 0x10u);  // 002A0675 fstp [esp+0x10]
    x87_push(c, double(F(c.esp + 0x10u)));  // 002A0679 fld [esp+0x10]
    FstpF(c, c.esp + 0x10u);  // 002A067D fstp [esp+0x10]
    x87_push(c, double(F(c.esp + 0x10u)));  // 002A0681 fld [esp+0x10]
    CallAt(c, 0x0033ACF4, 0x002A068A);  // 002A0685 call 0x0033ACF4
    FstpF(c, c.esp + 0x10u);  // 002A068A fstp [esp+0x10]
    x87_push(c, double(F(c.esp + 0x10u)));  // 002A068E fld [esp+0x10]
    FstpF(c, c.esp + 0x8u);  // 002A0692 fstp [esp+0x08]
    LoadSS(c, 2, R32(c.esp + 0x8u));  // 002A0696 movss xmm2, dword ptr [esp+0x08]
    c.xmm[3] = c.xmm[2];  // 002A069C movaps xmm3, xmm2
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 002A069F mulss xmm3, xmm2
    c.xmm[0] = c.xmm[3];  // 002A06A3 movaps xmm0, xmm3
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 002A06A6 mulss xmm0, xmm2
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(0x83EBA8u));  // 002A06AA mulss xmm2, [0x0083EBA8]
    c.xmm[1] = c.xmm[0];  // 002A06B2 movaps xmm1, xmm0
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EE90u));  // 002A06B5 mulss xmm0, [0x0083EE90]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 002A06BD mulss xmm1, xmm3
    c.xmm[4] = c.xmm[1];  // 002A06C1 movaps xmm4, xmm1
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(0x83ED2Cu));  // 002A06C4 mulss xmm1, [0x0083ED2C]
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[3].f[0]);  // 002A06CC mulss xmm4, xmm3
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], F(0x83EE8Cu));  // 002A06D0 mulss xmm4, [0x0083EE8C]
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[1].f[0];  // 002A06D8 subss xmm4, xmm1
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[0].f[0];  // 002A06DC subss xmm4, xmm0
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[2].f[0];  // 002A06E0 subss xmm4, xmm2
    c.xmm[4].f[0] = AddSS(c.xmm[4].f[0], F(0x83EE88u));  // 002A06E4 addss xmm4, [0x0083EE88]
    c.xmm[0] = c.xmm[4];  // 002A06EC movaps xmm0, xmm4
loc_002A06EF:
    LoadSS(c, 1, R32(0x83ED0Cu));  // 002A06EF movss xmm1, dword ptr [0x0083ED0C]
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 002A06F7 subss xmm1, xmm0
    c.xmm[0] = c.xmm[1];  // 002A06FB movaps xmm0, xmm1
    goto loc_002A07F3;  // 002A06FE jmp 0x002A07F3
loc_002A0703:
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[0].f[0]);  // 002A0703 mulss xmm4, xmm0
    LoadSS(c, 0, R32(0x83EB24u));  // 002A0707 movss xmm0, dword ptr [0x0083EB24]
    fa = c.xmm[0].f[0]; fb = c.xmm[4].f[0];
    W32(c.esp + 0x8u, c.xmm[4].u[0]);  // 002A0712 movss [esp+0x08], xmm4
    if (fa > fb) {  // 002A0718 jbe 0x002A075F
        c.xmm[2] = c.xmm[4];  // 002A071A movaps xmm2, xmm4
        c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[4].f[0]);  // 002A071D mulss xmm2, xmm4
        c.xmm[0] = c.xmm[2];  // 002A0721 movaps xmm0, xmm2
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 002A0724 mulss xmm0, xmm4
        c.xmm[1] = c.xmm[0];  // 002A0728 movaps xmm1, xmm0
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EE9Cu));  // 002A072B mulss xmm0, [0x0083EE9C]
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 002A0733 mulss xmm1, xmm2
        c.xmm[3] = c.xmm[1];  // 002A0737 movaps xmm3, xmm1
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(0x83EE98u));  // 002A073A mulss xmm1, [0x0083EE98]
        c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 002A0742 mulss xmm3, xmm2
        c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], F(0x83EE94u));  // 002A0746 mulss xmm3, [0x0083EE94]
        c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 002A074E addss xmm1, xmm3
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002A0752 addss xmm0, xmm1
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 002A0756 addss xmm0, xmm4
        goto loc_002A07F3;  // 002A075A jmp 0x002A07F3
    }
    x87_push(c, double(F(0x83EB20u)));  // 002A075F fld [0x0083EB20]
    { uint32_t ea = (uint32_t)(c.esp + 0x8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Sub(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002A0765 fsub [esp+0x08]
    { uint32_t ea = (uint32_t)(0x83EB24u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002A0769 fmul [0x0083EB24]
    FstpF(c, c.esp + 0x10u);  // 002A076F fstp [esp+0x10]
    x87_push(c, double(F(c.esp + 0x10u)));  // 002A0773 fld [esp+0x10]
    { ST(c, 0) = std::fabs(ST(c, 0)); }  // 002A0777 fabs
    FstpF(c, c.esp + 0x10u);  // 002A0779 fstp [esp+0x10]
    x87_push(c, double(F(c.esp + 0x10u)));  // 002A077D fld [esp+0x10]
    FstpF(c, c.esp + 0x10u);  // 002A0781 fstp [esp+0x10]
    x87_push(c, double(F(c.esp + 0x10u)));  // 002A0785 fld [esp+0x10]
    CallAt(c, 0x0033ACF4, 0x002A078E);  // 002A0789 call 0x0033ACF4
    FstpF(c, c.esp + 0x10u);  // 002A078E fstp [esp+0x10]
    x87_push(c, double(F(c.esp + 0x10u)));  // 002A0792 fld [esp+0x10]
    FstpF(c, c.esp + 0x8u);  // 002A0796 fstp [esp+0x08]
    LoadSS(c, 2, R32(c.esp + 0x8u));  // 002A079A movss xmm2, dword ptr [esp+0x08]
    c.xmm[3] = c.xmm[2];  // 002A07A0 movaps xmm3, xmm2
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 002A07A3 mulss xmm3, xmm2
    c.xmm[0] = c.xmm[3];  // 002A07A7 movaps xmm0, xmm3
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 002A07AA mulss xmm0, xmm2
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(0x83EBA8u));  // 002A07AE mulss xmm2, [0x0083EBA8]
    c.xmm[1] = c.xmm[0];  // 002A07B6 movaps xmm1, xmm0
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EE90u));  // 002A07B9 mulss xmm0, [0x0083EE90]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 002A07C1 mulss xmm1, xmm3
    c.xmm[4] = c.xmm[1];  // 002A07C5 movaps xmm4, xmm1
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(0x83ED2Cu));  // 002A07C8 mulss xmm1, [0x0083ED2C]
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[3].f[0]);  // 002A07D0 mulss xmm4, xmm3
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], F(0x83EE8Cu));  // 002A07D4 mulss xmm4, [0x0083EE8C]
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[1].f[0];  // 002A07DC subss xmm4, xmm1
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[0].f[0];  // 002A07E0 subss xmm4, xmm0
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[2].f[0];  // 002A07E4 subss xmm4, xmm2
    c.xmm[4].f[0] = AddSS(c.xmm[4].f[0], F(0x83EE88u));  // 002A07E8 addss xmm4, [0x0083EE88]
    c.xmm[0] = c.xmm[4];  // 002A07F0 movaps xmm0, xmm4
loc_002A07F3:
    c.xmm[1] = X86Xmm{};  // 002A07F3 xorps xmm1, xmm1
    if (c.xmm[1].f[0] > F(c.esp + 0x4u)) {  // 002A07FB jbe 0x002A080C
        LoadSS(c, 2, R32(0x83ED00u));  // 002A07FD movss xmm2, dword ptr [0x0083ED00]
        c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[0].f[0];  // 002A0805 subss xmm2, xmm0
        c.xmm[0] = c.xmm[2];  // 002A0809 movaps xmm0, xmm2
    }
    if (!(c.xmm[1].f[0] > F(c.esp))) goto loc_002A0819;  // 002A0810 jbe 0x002A0819
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 002A0812 subss xmm1, xmm0
    c.xmm[0] = c.xmm[1];  // 002A0816 movaps xmm0, xmm1
loc_002A0819:
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EBD0u));  // 002A0819 mulss xmm0, [0x0083EBD0]
    c.xmm[0].f[0] = c.xmm[0].f[0] / F(0x83ED00u);  // 002A0821 divss xmm0, [0x0083ED00]
    LoadSS(c, 2, R32(c.esp + 0x14u));  // 002A0829 movss xmm2, dword ptr [esp+0x14]
    c.xmm[1] = c.xmm[0];  // 002A082F movaps xmm1, xmm0
    c.xmm[0] = X86Xmm{};  // 002A0832 xorps xmm0, xmm0
    W32(c.edi, c.xmm[1].u[0]);  // 002A0835 movss [edi], xmm1
    W32(c.edi + 0x4u, c.xmm[2].u[0]);  // 002A0839 movss [edi+0x04], xmm2
    W32(c.edi + 0x8u, c.xmm[0].u[0]);  // 002A083E movss [edi+0x08], xmm0
    c.esp = c.esp + 0x18u;  // 002A0843 add esp, 0x18
    return Ret(c);  // 002A0846 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002A0210) { decomp::exact::VecToAngles2(ctx); }

// the vector in ecx; the yaw in xmm0
namespace decomp::exact {
static void vectoyaw(X86Context& c) {
    float fa = 0, fb = 0;
    double da = 0, db = 0;
    LoadSS(c, 0, R32(c.ecx + 0x4u));  // 002A1830 movss xmm0, dword ptr [ecx+0x04]
    c.xmm[1] = X86Xmm{};  // 002A1835 xorps xmm1, xmm1
    c.esp = c.esp - 0x14u;  // 002A1838 sub esp, 0x14
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[1].f[0]));  // 002A183E lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_002A1858;  // 002A1842 jp 0x002A1858
    LoadSS(c, 0, R32(c.ecx));  // 002A1844 movss xmm0, dword ptr [ecx]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[1].f[0]));  // 002A184B lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_002A1858;  // 002A184F jp 0x002A1858
    c.xmm[0] = c.xmm[1];  // 002A1851 movaps xmm0, xmm1
    c.esp = c.esp + 0x14u;  // 002A1854 add esp, 0x14
    return Ret(c);  // 002A1857 ret
loc_002A1858:
    c.eax = R32(c.ecx);  // 002A1858 mov eax, [ecx]
    c.ecx = R32(c.ecx + 0x4u);  // 002A185A mov ecx, [ecx+0x04]
    W32(c.esp, c.eax);  // 002A185D mov [esp], eax
    x87_push(c, double(F(c.esp)));  // 002A1860 fld [esp]
    W32(c.esp + 0x4u, c.ecx);  // 002A1863 mov [esp+0x04], ecx
    { ST(c, 0) = std::fabs(ST(c, 0)); }  // 002A1867 fabs
    FstpF(c, c.esp + 0x10u);  // 002A1869 fstp [esp+0x10]
    x87_push(c, double(F(c.esp + 0x10u)));  // 002A186D fld [esp+0x10]
    FstpF(c, c.esp + 0xCu);  // 002A1871 fstp [esp+0x0C]
    x87_push(c, double(F(c.esp + 0x4u)));  // 002A1875 fld [esp+0x04]
    { ST(c, 0) = std::fabs(ST(c, 0)); }  // 002A1879 fabs
    FstpF(c, c.esp + 0x10u);  // 002A187B fstp [esp+0x10]
    x87_push(c, double(F(c.esp + 0x10u)));  // 002A187F fld [esp+0x10]
    FstpF(c, c.esp + 0x8u);  // 002A1883 fstp [esp+0x08]
    x87_push(c, double(F(c.esp + 0x8u)));  // 002A1887 fld [esp+0x08]
    { uint32_t ea = (uint32_t)(c.esp + 0xCu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002A188B fadd [esp+0x0C]
    { uint32_t ea = (uint32_t)(0x83ED20u); x87_push(c, kernel::G<double>(ea)); }  // 002A188F fld [0x0083ED20]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 002A1895 fucomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 002A1897 fstp st0
    SetHigh8(c.eax, LahfOf(da, db));  // 002A1899 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 002A189D jp 0x002A18A7
        c.xmm[0] = c.xmm[1];  // 002A189F movaps xmm0, xmm1
        goto loc_002A1B0F;  // 002A18A2 jmp 0x002A1B0F
    }
    x87_push(c, double(F(c.esp + 0x4u)));  // 002A18A7 fld [esp+0x04]
    { uint32_t ea = (uint32_t)(c.esp + 0x4u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002A18AB fmul [esp+0x04]
    x87_push(c, double(F(c.esp)));  // 002A18AF fld [esp]
    { uint32_t ea = (uint32_t)(c.esp); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002A18B2 fmul [esp]
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, X87Add(d, s)); x87_pop(c); }  // 002A18B5 faddp st1, st0
    CallAt(c, 0x0033ACF4, 0x002A18BC);  // 002A18B7 call 0x0033ACF4
    FstpF(c, c.esp + 0x10u);  // 002A18BC fstp [esp+0x10]
    x87_push(c, double(F(c.esp + 0x10u)));  // 002A18C0 fld [esp+0x10]
    LoadSS(c, 0, R32(c.esp + 0x8u));  // 002A18C4 movss xmm0, dword ptr [esp+0x08]
    { uint32_t ea = (uint32_t)(0x83EB20u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87DivR(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002A18CA fdivr [0x0083EB20]
    LoadSS(c, 1, R32(c.esp + 0xCu));  // 002A18D0 movss xmm1, dword ptr [esp+0x0C]
    fa = c.xmm[0].f[0]; fb = c.xmm[1].f[0];
    FstpF(c, c.esp + 0x10u);  // 002A18D9 fstp [esp+0x10]
    LoadSS(c, 4, R32(c.esp + 0x10u));  // 002A18DD movss xmm4, dword ptr [esp+0x10]
    if (fa > fb) {  // 002A18E3 jbe 0x002A19F6
        LoadSS(c, 0, R32(0x83EB24u));  // 002A18E9 movss xmm0, dword ptr [0x0083EB24]
        c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[1].f[0]);  // 002A18F1 mulss xmm4, xmm1
        fa = c.xmm[0].f[0]; fb = c.xmm[4].f[0];
        W32(c.esp + 0x8u, c.xmm[4].u[0]);  // 002A18F8 movss [esp+0x08], xmm4
        if (fa > fb) {  // 002A18FE jbe 0x002A1954
            c.xmm[2] = c.xmm[4];  // 002A1900 movaps xmm2, xmm4
            c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[4].f[0]);  // 002A1903 mulss xmm2, xmm4
            c.xmm[0] = c.xmm[2];  // 002A1907 movaps xmm0, xmm2
            c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 002A190A mulss xmm0, xmm4
            c.xmm[1] = c.xmm[0];  // 002A190E movaps xmm1, xmm0
            c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EE9Cu));  // 002A1911 mulss xmm0, [0x0083EE9C]
            c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 002A1919 mulss xmm1, xmm2
            c.xmm[3] = c.xmm[1];  // 002A191D movaps xmm3, xmm1
            c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(0x83EE98u));  // 002A1920 mulss xmm1, [0x0083EE98]
            c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 002A1928 mulss xmm3, xmm2
            c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], F(0x83EE94u));  // 002A192C mulss xmm3, [0x0083EE94]
            c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 002A1934 addss xmm1, xmm3
            c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002A1938 addss xmm0, xmm1
            c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 002A193C addss xmm0, xmm4
            c.xmm[4] = c.xmm[0];  // 002A1940 movaps xmm4, xmm0
            LoadSS(c, 0, R32(0x83ED0Cu));  // 002A1943 movss xmm0, dword ptr [0x0083ED0C]
            c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[4].f[0];  // 002A194B subss xmm0, xmm4
            goto loc_002A1AE6;  // 002A194F jmp 0x002A1AE6
        }
        x87_push(c, double(F(0x83EB20u)));  // 002A1954 fld [0x0083EB20]
        { uint32_t ea = (uint32_t)(c.esp + 0x8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Sub(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002A195A fsub [esp+0x08]
        { uint32_t ea = (uint32_t)(0x83EB24u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002A195E fmul [0x0083EB24]
        FstpF(c, c.esp + 0x10u);  // 002A1964 fstp [esp+0x10]
        x87_push(c, double(F(c.esp + 0x10u)));  // 002A1968 fld [esp+0x10]
        { ST(c, 0) = std::fabs(ST(c, 0)); }  // 002A196C fabs
        FstpF(c, c.esp + 0x10u);  // 002A196E fstp [esp+0x10]
        x87_push(c, double(F(c.esp + 0x10u)));  // 002A1972 fld [esp+0x10]
        FstpF(c, c.esp + 0x10u);  // 002A1976 fstp [esp+0x10]
        x87_push(c, double(F(c.esp + 0x10u)));  // 002A197A fld [esp+0x10]
        CallAt(c, 0x0033ACF4, 0x002A1983);  // 002A197E call 0x0033ACF4
        FstpF(c, c.esp + 0x10u);  // 002A1983 fstp [esp+0x10]
        x87_push(c, double(F(c.esp + 0x10u)));  // 002A1987 fld [esp+0x10]
        FstpF(c, c.esp + 0x8u);  // 002A198B fstp [esp+0x08]
        LoadSS(c, 2, R32(c.esp + 0x8u));  // 002A198F movss xmm2, dword ptr [esp+0x08]
        c.xmm[3] = c.xmm[2];  // 002A1995 movaps xmm3, xmm2
        c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 002A1998 mulss xmm3, xmm2
        c.xmm[0] = c.xmm[3];  // 002A199C movaps xmm0, xmm3
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 002A199F mulss xmm0, xmm2
        c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(0x83EBA8u));  // 002A19A3 mulss xmm2, [0x0083EBA8]
        c.xmm[1] = c.xmm[0];  // 002A19AB movaps xmm1, xmm0
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EE90u));  // 002A19AE mulss xmm0, [0x0083EE90]
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 002A19B6 mulss xmm1, xmm3
        c.xmm[4] = c.xmm[1];  // 002A19BA movaps xmm4, xmm1
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(0x83ED2Cu));  // 002A19BD mulss xmm1, [0x0083ED2C]
        c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[3].f[0]);  // 002A19C5 mulss xmm4, xmm3
        c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], F(0x83EE8Cu));  // 002A19C9 mulss xmm4, [0x0083EE8C]
        c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[1].f[0];  // 002A19D1 subss xmm4, xmm1
        c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[0].f[0];  // 002A19D5 subss xmm4, xmm0
        LoadSS(c, 0, R32(0x83ED0Cu));  // 002A19D9 movss xmm0, dword ptr [0x0083ED0C]
        c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[2].f[0];  // 002A19E1 subss xmm4, xmm2
        c.xmm[4].f[0] = AddSS(c.xmm[4].f[0], F(0x83EE88u));  // 002A19E5 addss xmm4, [0x0083EE88]
        c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[4].f[0];  // 002A19ED subss xmm0, xmm4
        goto loc_002A1AE6;  // 002A19F1 jmp 0x002A1AE6
    }
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[0].f[0]);  // 002A19F6 mulss xmm4, xmm0
    LoadSS(c, 0, R32(0x83EB24u));  // 002A19FA movss xmm0, dword ptr [0x0083EB24]
    fa = c.xmm[0].f[0]; fb = c.xmm[4].f[0];
    W32(c.esp + 0x8u, c.xmm[4].u[0]);  // 002A1A05 movss [esp+0x08], xmm4
    if (fa > fb) {  // 002A1A0B jbe 0x002A1A52
        c.xmm[2] = c.xmm[4];  // 002A1A0D movaps xmm2, xmm4
        c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[4].f[0]);  // 002A1A10 mulss xmm2, xmm4
        c.xmm[0] = c.xmm[2];  // 002A1A14 movaps xmm0, xmm2
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 002A1A17 mulss xmm0, xmm4
        c.xmm[1] = c.xmm[0];  // 002A1A1B movaps xmm1, xmm0
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EE9Cu));  // 002A1A1E mulss xmm0, [0x0083EE9C]
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 002A1A26 mulss xmm1, xmm2
        c.xmm[3] = c.xmm[1];  // 002A1A2A movaps xmm3, xmm1
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(0x83EE98u));  // 002A1A2D mulss xmm1, [0x0083EE98]
        c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 002A1A35 mulss xmm3, xmm2
        c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], F(0x83EE94u));  // 002A1A39 mulss xmm3, [0x0083EE94]
        c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 002A1A41 addss xmm1, xmm3
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002A1A45 addss xmm0, xmm1
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 002A1A49 addss xmm0, xmm4
        goto loc_002A1AE6;  // 002A1A4D jmp 0x002A1AE6
    }
    x87_push(c, double(F(0x83EB20u)));  // 002A1A52 fld [0x0083EB20]
    { uint32_t ea = (uint32_t)(c.esp + 0x8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Sub(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002A1A58 fsub [esp+0x08]
    { uint32_t ea = (uint32_t)(0x83EB24u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002A1A5C fmul [0x0083EB24]
    FstpF(c, c.esp + 0x10u);  // 002A1A62 fstp [esp+0x10]
    x87_push(c, double(F(c.esp + 0x10u)));  // 002A1A66 fld [esp+0x10]
    { ST(c, 0) = std::fabs(ST(c, 0)); }  // 002A1A6A fabs
    FstpF(c, c.esp + 0x10u);  // 002A1A6C fstp [esp+0x10]
    x87_push(c, double(F(c.esp + 0x10u)));  // 002A1A70 fld [esp+0x10]
    FstpF(c, c.esp + 0x10u);  // 002A1A74 fstp [esp+0x10]
    x87_push(c, double(F(c.esp + 0x10u)));  // 002A1A78 fld [esp+0x10]
    CallAt(c, 0x0033ACF4, 0x002A1A81);  // 002A1A7C call 0x0033ACF4
    FstpF(c, c.esp + 0x10u);  // 002A1A81 fstp [esp+0x10]
    x87_push(c, double(F(c.esp + 0x10u)));  // 002A1A85 fld [esp+0x10]
    FstpF(c, c.esp + 0x8u);  // 002A1A89 fstp [esp+0x08]
    LoadSS(c, 2, R32(c.esp + 0x8u));  // 002A1A8D movss xmm2, dword ptr [esp+0x08]
    c.xmm[3] = c.xmm[2];  // 002A1A93 movaps xmm3, xmm2
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 002A1A96 mulss xmm3, xmm2
    c.xmm[0] = c.xmm[3];  // 002A1A9A movaps xmm0, xmm3
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 002A1A9D mulss xmm0, xmm2
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(0x83EBA8u));  // 002A1AA1 mulss xmm2, [0x0083EBA8]
    c.xmm[1] = c.xmm[0];  // 002A1AA9 movaps xmm1, xmm0
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EE90u));  // 002A1AAC mulss xmm0, [0x0083EE90]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 002A1AB4 mulss xmm1, xmm3
    c.xmm[4] = c.xmm[1];  // 002A1AB8 movaps xmm4, xmm1
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(0x83ED2Cu));  // 002A1ABB mulss xmm1, [0x0083ED2C]
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[3].f[0]);  // 002A1AC3 mulss xmm4, xmm3
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], F(0x83EE8Cu));  // 002A1AC7 mulss xmm4, [0x0083EE8C]
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[1].f[0];  // 002A1ACF subss xmm4, xmm1
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[0].f[0];  // 002A1AD3 subss xmm4, xmm0
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[2].f[0];  // 002A1AD7 subss xmm4, xmm2
    c.xmm[4].f[0] = AddSS(c.xmm[4].f[0], F(0x83EE88u));  // 002A1ADB addss xmm4, [0x0083EE88]
    c.xmm[0] = c.xmm[4];  // 002A1AE3 movaps xmm0, xmm4
loc_002A1AE6:
    c.xmm[1] = X86Xmm{};  // 002A1AE6 xorps xmm1, xmm1
    if (c.xmm[1].f[0] > F(c.esp)) {  // 002A1AED jbe 0x002A1AFE
        LoadSS(c, 2, R32(0x83ED00u));  // 002A1AEF movss xmm2, dword ptr [0x0083ED00]
        c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[0].f[0];  // 002A1AF7 subss xmm2, xmm0
        c.xmm[0] = c.xmm[2];  // 002A1AFB movaps xmm0, xmm2
    }
    if (c.xmm[1].f[0] > F(c.esp + 0x4u)) {  // 002A1B03 jbe 0x002A1B0C
        c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 002A1B05 subss xmm1, xmm0
        c.xmm[0] = c.xmm[1];  // 002A1B09 movaps xmm0, xmm1
    }
    c.xmm[1] = X86Xmm{};  // 002A1B0C xorps xmm1, xmm1
loc_002A1B0F:
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EB60u));  // 002A1B0F mulss xmm0, [0x0083EB60]
    c.xmm[0].f[0] = c.xmm[0].f[0] / F(0x83ED00u);  // 002A1B17 divss xmm0, [0x0083ED00]
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 002A1B22 jbe 0x002A1B2C
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EBCCu));  // 002A1B24 addss xmm0, [0x0083EBCC]
    }
    c.esp = c.esp + 0x14u;  // 002A1B2C add esp, 0x14
    return Ret(c);  // 002A1B2F ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002A1830) { decomp::exact::vectoyaw(ctx); }
namespace decomp::exact {
// vectoyaw_2: the same without the wrap: (-180, 180]. 0 for no x and y (xmm1 left the coordinate last tested), or
// when |x| + |y| is 0x83ed20
static void vectoyaw_2(X86Context& c) {
    float fa = 0, fb = 0;
    double da = 0, db = 0;
    LoadSS(c, 1, R32(c.ecx + 0x4u));  // 002A1540 movss xmm1, dword ptr [ecx+0x04]
    c.xmm[0] = X86Xmm{};  // 002A1545 xorps xmm0, xmm0
    c.esp = c.esp - 0x14u;  // 002A1548 sub esp, 0x14
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 002A154E lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 002A1552 jp 0x002A1565
        LoadSS(c, 1, R32(c.ecx));  // 002A1554 movss xmm1, dword ptr [ecx]
        SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 002A155B lahf
        if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_002A1825;  // 002A155F jnp 0x002A1825
    }
    c.eax = R32(c.ecx);  // 002A1565 mov eax, [ecx]
    c.ecx = R32(c.ecx + 0x4u);  // 002A1567 mov ecx, [ecx+0x04]
    W32(c.esp, c.eax);  // 002A156A mov [esp], eax
    x87_push(c, double(F(c.esp)));  // 002A156D fld [esp]
    W32(c.esp + 0x4u, c.ecx);  // 002A1570 mov [esp+0x04], ecx
    { ST(c, 0) = std::fabs(ST(c, 0)); }  // 002A1574 fabs
    FstpF(c, c.esp + 0x10u);  // 002A1576 fstp [esp+0x10]
    x87_push(c, double(F(c.esp + 0x10u)));  // 002A157A fld [esp+0x10]
    FstpF(c, c.esp + 0xCu);  // 002A157E fstp [esp+0x0C]
    x87_push(c, double(F(c.esp + 0x4u)));  // 002A1582 fld [esp+0x04]
    { ST(c, 0) = std::fabs(ST(c, 0)); }  // 002A1586 fabs
    FstpF(c, c.esp + 0x10u);  // 002A1588 fstp [esp+0x10]
    x87_push(c, double(F(c.esp + 0x10u)));  // 002A158C fld [esp+0x10]
    FstpF(c, c.esp + 0x8u);  // 002A1590 fstp [esp+0x08]
    x87_push(c, double(F(c.esp + 0x8u)));  // 002A1594 fld [esp+0x08]
    { uint32_t ea = (uint32_t)(c.esp + 0xCu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002A1598 fadd [esp+0x0C]
    { uint32_t ea = (uint32_t)(0x83ED20u); x87_push(c, kernel::G<double>(ea)); }  // 002A159C fld [0x0083ED20]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 002A15A2 fucomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 002A15A4 fstp st0
    SetHigh8(c.eax, LahfOf(da, db));  // 002A15A6 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_002A1815;  // 002A15AA jnp 0x002A1815
    x87_push(c, double(F(c.esp + 0x4u)));  // 002A15B0 fld [esp+0x04]
    { uint32_t ea = (uint32_t)(c.esp + 0x4u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002A15B4 fmul [esp+0x04]
    x87_push(c, double(F(c.esp)));  // 002A15B8 fld [esp]
    { uint32_t ea = (uint32_t)(c.esp); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002A15BB fmul [esp]
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, X87Add(d, s)); x87_pop(c); }  // 002A15BE faddp st1, st0
    CallAt(c, 0x0033ACF4, 0x002A15C5);  // 002A15C0 call 0x0033ACF4
    FstpF(c, c.esp + 0x10u);  // 002A15C5 fstp [esp+0x10]
    x87_push(c, double(F(c.esp + 0x10u)));  // 002A15C9 fld [esp+0x10]
    LoadSS(c, 0, R32(c.esp + 0x8u));  // 002A15CD movss xmm0, dword ptr [esp+0x08]
    { uint32_t ea = (uint32_t)(0x83EB20u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87DivR(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002A15D3 fdivr [0x0083EB20]
    LoadSS(c, 1, R32(c.esp + 0xCu));  // 002A15D9 movss xmm1, dword ptr [esp+0x0C]
    fa = c.xmm[0].f[0]; fb = c.xmm[1].f[0];
    FstpF(c, c.esp + 0x10u);  // 002A15E2 fstp [esp+0x10]
    LoadSS(c, 4, R32(c.esp + 0x10u));  // 002A15E6 movss xmm4, dword ptr [esp+0x10]
    if (fa > fb) {  // 002A15EC jbe 0x002A16FF
        LoadSS(c, 0, R32(0x83EB24u));  // 002A15F2 movss xmm0, dword ptr [0x0083EB24]
        c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[1].f[0]);  // 002A15FA mulss xmm4, xmm1
        fa = c.xmm[0].f[0]; fb = c.xmm[4].f[0];
        W32(c.esp + 0x8u, c.xmm[4].u[0]);  // 002A1601 movss [esp+0x08], xmm4
        if (fa > fb) {  // 002A1607 jbe 0x002A165D
            c.xmm[2] = c.xmm[4];  // 002A1609 movaps xmm2, xmm4
            c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[4].f[0]);  // 002A160C mulss xmm2, xmm4
            c.xmm[0] = c.xmm[2];  // 002A1610 movaps xmm0, xmm2
            c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 002A1613 mulss xmm0, xmm4
            c.xmm[1] = c.xmm[0];  // 002A1617 movaps xmm1, xmm0
            c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EE9Cu));  // 002A161A mulss xmm0, [0x0083EE9C]
            c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 002A1622 mulss xmm1, xmm2
            c.xmm[3] = c.xmm[1];  // 002A1626 movaps xmm3, xmm1
            c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(0x83EE98u));  // 002A1629 mulss xmm1, [0x0083EE98]
            c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 002A1631 mulss xmm3, xmm2
            c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], F(0x83EE94u));  // 002A1635 mulss xmm3, [0x0083EE94]
            c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 002A163D addss xmm1, xmm3
            c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002A1641 addss xmm0, xmm1
            c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 002A1645 addss xmm0, xmm4
            c.xmm[4] = c.xmm[0];  // 002A1649 movaps xmm4, xmm0
            LoadSS(c, 0, R32(0x83ED0Cu));  // 002A164C movss xmm0, dword ptr [0x0083ED0C]
            c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[4].f[0];  // 002A1654 subss xmm0, xmm4
            goto loc_002A17EF;  // 002A1658 jmp 0x002A17EF
        }
        x87_push(c, double(F(0x83EB20u)));  // 002A165D fld [0x0083EB20]
        { uint32_t ea = (uint32_t)(c.esp + 0x8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Sub(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002A1663 fsub [esp+0x08]
        { uint32_t ea = (uint32_t)(0x83EB24u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002A1667 fmul [0x0083EB24]
        FstpF(c, c.esp + 0x10u);  // 002A166D fstp [esp+0x10]
        x87_push(c, double(F(c.esp + 0x10u)));  // 002A1671 fld [esp+0x10]
        { ST(c, 0) = std::fabs(ST(c, 0)); }  // 002A1675 fabs
        FstpF(c, c.esp + 0x10u);  // 002A1677 fstp [esp+0x10]
        x87_push(c, double(F(c.esp + 0x10u)));  // 002A167B fld [esp+0x10]
        FstpF(c, c.esp + 0x10u);  // 002A167F fstp [esp+0x10]
        x87_push(c, double(F(c.esp + 0x10u)));  // 002A1683 fld [esp+0x10]
        CallAt(c, 0x0033ACF4, 0x002A168C);  // 002A1687 call 0x0033ACF4
        FstpF(c, c.esp + 0x10u);  // 002A168C fstp [esp+0x10]
        x87_push(c, double(F(c.esp + 0x10u)));  // 002A1690 fld [esp+0x10]
        FstpF(c, c.esp + 0x8u);  // 002A1694 fstp [esp+0x08]
        LoadSS(c, 2, R32(c.esp + 0x8u));  // 002A1698 movss xmm2, dword ptr [esp+0x08]
        c.xmm[3] = c.xmm[2];  // 002A169E movaps xmm3, xmm2
        c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 002A16A1 mulss xmm3, xmm2
        c.xmm[0] = c.xmm[3];  // 002A16A5 movaps xmm0, xmm3
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 002A16A8 mulss xmm0, xmm2
        c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(0x83EBA8u));  // 002A16AC mulss xmm2, [0x0083EBA8]
        c.xmm[1] = c.xmm[0];  // 002A16B4 movaps xmm1, xmm0
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EE90u));  // 002A16B7 mulss xmm0, [0x0083EE90]
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 002A16BF mulss xmm1, xmm3
        c.xmm[4] = c.xmm[1];  // 002A16C3 movaps xmm4, xmm1
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(0x83ED2Cu));  // 002A16C6 mulss xmm1, [0x0083ED2C]
        c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[3].f[0]);  // 002A16CE mulss xmm4, xmm3
        c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], F(0x83EE8Cu));  // 002A16D2 mulss xmm4, [0x0083EE8C]
        c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[1].f[0];  // 002A16DA subss xmm4, xmm1
        c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[0].f[0];  // 002A16DE subss xmm4, xmm0
        LoadSS(c, 0, R32(0x83ED0Cu));  // 002A16E2 movss xmm0, dword ptr [0x0083ED0C]
        c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[2].f[0];  // 002A16EA subss xmm4, xmm2
        c.xmm[4].f[0] = AddSS(c.xmm[4].f[0], F(0x83EE88u));  // 002A16EE addss xmm4, [0x0083EE88]
        c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[4].f[0];  // 002A16F6 subss xmm0, xmm4
        goto loc_002A17EF;  // 002A16FA jmp 0x002A17EF
    }
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[0].f[0]);  // 002A16FF mulss xmm4, xmm0
    LoadSS(c, 0, R32(0x83EB24u));  // 002A1703 movss xmm0, dword ptr [0x0083EB24]
    fa = c.xmm[0].f[0]; fb = c.xmm[4].f[0];
    W32(c.esp + 0x8u, c.xmm[4].u[0]);  // 002A170E movss [esp+0x08], xmm4
    if (fa > fb) {  // 002A1714 jbe 0x002A175B
        c.xmm[2] = c.xmm[4];  // 002A1716 movaps xmm2, xmm4
        c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[4].f[0]);  // 002A1719 mulss xmm2, xmm4
        c.xmm[0] = c.xmm[2];  // 002A171D movaps xmm0, xmm2
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 002A1720 mulss xmm0, xmm4
        c.xmm[1] = c.xmm[0];  // 002A1724 movaps xmm1, xmm0
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EE9Cu));  // 002A1727 mulss xmm0, [0x0083EE9C]
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 002A172F mulss xmm1, xmm2
        c.xmm[3] = c.xmm[1];  // 002A1733 movaps xmm3, xmm1
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(0x83EE98u));  // 002A1736 mulss xmm1, [0x0083EE98]
        c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 002A173E mulss xmm3, xmm2
        c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], F(0x83EE94u));  // 002A1742 mulss xmm3, [0x0083EE94]
        c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 002A174A addss xmm1, xmm3
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002A174E addss xmm0, xmm1
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 002A1752 addss xmm0, xmm4
        goto loc_002A17EF;  // 002A1756 jmp 0x002A17EF
    }
    x87_push(c, double(F(0x83EB20u)));  // 002A175B fld [0x0083EB20]
    { uint32_t ea = (uint32_t)(c.esp + 0x8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Sub(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002A1761 fsub [esp+0x08]
    { uint32_t ea = (uint32_t)(0x83EB24u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002A1765 fmul [0x0083EB24]
    FstpF(c, c.esp + 0x10u);  // 002A176B fstp [esp+0x10]
    x87_push(c, double(F(c.esp + 0x10u)));  // 002A176F fld [esp+0x10]
    { ST(c, 0) = std::fabs(ST(c, 0)); }  // 002A1773 fabs
    FstpF(c, c.esp + 0x10u);  // 002A1775 fstp [esp+0x10]
    x87_push(c, double(F(c.esp + 0x10u)));  // 002A1779 fld [esp+0x10]
    FstpF(c, c.esp + 0x10u);  // 002A177D fstp [esp+0x10]
    x87_push(c, double(F(c.esp + 0x10u)));  // 002A1781 fld [esp+0x10]
    CallAt(c, 0x0033ACF4, 0x002A178A);  // 002A1785 call 0x0033ACF4
    FstpF(c, c.esp + 0x10u);  // 002A178A fstp [esp+0x10]
    x87_push(c, double(F(c.esp + 0x10u)));  // 002A178E fld [esp+0x10]
    FstpF(c, c.esp + 0x8u);  // 002A1792 fstp [esp+0x08]
    LoadSS(c, 2, R32(c.esp + 0x8u));  // 002A1796 movss xmm2, dword ptr [esp+0x08]
    c.xmm[3] = c.xmm[2];  // 002A179C movaps xmm3, xmm2
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 002A179F mulss xmm3, xmm2
    c.xmm[0] = c.xmm[3];  // 002A17A3 movaps xmm0, xmm3
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 002A17A6 mulss xmm0, xmm2
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(0x83EBA8u));  // 002A17AA mulss xmm2, [0x0083EBA8]
    c.xmm[1] = c.xmm[0];  // 002A17B2 movaps xmm1, xmm0
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EE90u));  // 002A17B5 mulss xmm0, [0x0083EE90]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 002A17BD mulss xmm1, xmm3
    c.xmm[4] = c.xmm[1];  // 002A17C1 movaps xmm4, xmm1
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(0x83ED2Cu));  // 002A17C4 mulss xmm1, [0x0083ED2C]
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[3].f[0]);  // 002A17CC mulss xmm4, xmm3
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], F(0x83EE8Cu));  // 002A17D0 mulss xmm4, [0x0083EE8C]
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[1].f[0];  // 002A17D8 subss xmm4, xmm1
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[0].f[0];  // 002A17DC subss xmm4, xmm0
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[2].f[0];  // 002A17E0 subss xmm4, xmm2
    c.xmm[4].f[0] = AddSS(c.xmm[4].f[0], F(0x83EE88u));  // 002A17E4 addss xmm4, [0x0083EE88]
    c.xmm[0] = c.xmm[4];  // 002A17EC movaps xmm0, xmm4
loc_002A17EF:
    c.xmm[1] = X86Xmm{};  // 002A17EF xorps xmm1, xmm1
    if (c.xmm[1].f[0] > F(c.esp)) {  // 002A17F6 jbe 0x002A1807
        LoadSS(c, 2, R32(0x83ED00u));  // 002A17F8 movss xmm2, dword ptr [0x0083ED00]
        c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[0].f[0];  // 002A1800 subss xmm2, xmm0
        c.xmm[0] = c.xmm[2];  // 002A1804 movaps xmm0, xmm2
    }
    if (!(c.xmm[1].f[0] > F(c.esp + 0x4u))) goto loc_002A1815;  // 002A180C jbe 0x002A1815
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 002A180E subss xmm1, xmm0
    c.xmm[0] = c.xmm[1];  // 002A1812 movaps xmm0, xmm1
loc_002A1815:
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EB60u));  // 002A1815 mulss xmm0, [0x0083EB60]
    c.xmm[0].f[0] = c.xmm[0].f[0] / F(0x83ED00u);  // 002A181D divss xmm0, [0x0083ED00]
loc_002A1825:
    c.esp = c.esp + 0x14u;  // 002A1825 add esp, 0x14
    return Ret(c);  // 002A1828 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002A1540) { decomp::exact::vectoyaw_2(ctx); }
// the vector in esi; the pitch in xmm0
namespace decomp::exact {
// vectopitch: a vector's pitch in degrees (xmm0): straight up or down (0x83efc8 for z above 0, else 0x83eb64) with
// no x and y; else the angle of (forward, z), forward the length of x and y (__CIsqrt), times 0x83ebd0 over pi
static void vectopitch(X86Context& c) {
    float fa = 0, fb = 0;
    double da = 0, db = 0;
    LoadSS(c, 1, R32(c.esi + 0x4u));  // 002A0EA0 movss xmm1, dword ptr [esi+0x04]
    c.xmm[0] = X86Xmm{};  // 002A0EA5 xorps xmm0, xmm0
    c.esp = c.esp - 0x14u;  // 002A0EA8 sub esp, 0x14
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 002A0EAE lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_002A0EE3;  // 002A0EB2 jp 0x002A0EE3
    LoadSS(c, 1, R32(c.esi));  // 002A0EB4 movss xmm1, dword ptr [esi]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 002A0EBB lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_002A0EE3;  // 002A0EBF jp 0x002A0EE3
    LoadSS(c, 1, R32(c.esi + 0x8u));  // 002A0EC1 movss xmm1, dword ptr [esi+0x08]
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 002A0EC9 jbe 0x002A0ED7
        LoadSS(c, 0, R32(0x83EFC8u));  // 002A0ECB movss xmm0, dword ptr [0x0083EFC8]
        c.esp = c.esp + 0x14u;  // 002A0ED3 add esp, 0x14
        return Ret(c);  // 002A0ED6 ret
    }
    LoadSS(c, 0, R32(0x83EB64u));  // 002A0ED7 movss xmm0, dword ptr [0x0083EB64]
    c.esp = c.esp + 0x14u;  // 002A0EDF add esp, 0x14
    return Ret(c);  // 002A0EE2 ret
loc_002A0EE3:
    LoadSS(c, 0, R32(c.esi + 0x4u));  // 002A0EE3 movss xmm0, dword ptr [esi+0x04]
    LoadSS(c, 1, R32(c.esi));  // 002A0EE8 movss xmm1, dword ptr [esi]
    c.xmm[2] = c.xmm[0];  // 002A0EEC movaps xmm2, xmm0
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 002A0EEF mulss xmm2, xmm0
    c.xmm[0] = c.xmm[1];  // 002A0EF3 movaps xmm0, xmm1
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002A0EF6 mulss xmm0, xmm1
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 002A0EFA addss xmm2, xmm0
    W32(c.esp + 0x10u, c.xmm[2].u[0]);  // 002A0EFE movss [esp+0x10], xmm2
    x87_push(c, double(F(c.esp + 0x10u)));  // 002A0F04 fld [esp+0x10]
    CallAt(c, 0x0033ACF4, 0x002A0F0D);  // 002A0F08 call 0x0033ACF4
    FstpF(c, c.esp + 0x10u);  // 002A0F0D fstp [esp+0x10]
    x87_push(c, double(F(c.esp + 0x10u)));  // 002A0F11 fld [esp+0x10]
    c.eax = R32(c.esi + 0x8u);  // 002A0F15 mov eax, [esi+0x08]
    FstpF(c, c.esp);  // 002A0F18 fstp [esp]
    x87_push(c, double(F(c.esp)));  // 002A0F1B fld [esp]
    W32(c.esp + 0x4u, c.eax);  // 002A0F1E mov [esp+0x04], eax
    { ST(c, 0) = std::fabs(ST(c, 0)); }  // 002A0F22 fabs
    FstpF(c, c.esp + 0x10u);  // 002A0F24 fstp [esp+0x10]
    x87_push(c, double(F(c.esp + 0x10u)));  // 002A0F28 fld [esp+0x10]
    FstpF(c, c.esp + 0xCu);  // 002A0F2C fstp [esp+0x0C]
    x87_push(c, double(F(c.esp + 0x4u)));  // 002A0F30 fld [esp+0x04]
    { ST(c, 0) = std::fabs(ST(c, 0)); }  // 002A0F34 fabs
    FstpF(c, c.esp + 0x10u);  // 002A0F36 fstp [esp+0x10]
    x87_push(c, double(F(c.esp + 0x10u)));  // 002A0F3A fld [esp+0x10]
    FstpF(c, c.esp + 0x8u);  // 002A0F3E fstp [esp+0x08]
    x87_push(c, double(F(c.esp + 0x8u)));  // 002A0F42 fld [esp+0x08]
    { uint32_t ea = (uint32_t)(c.esp + 0xCu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002A0F46 fadd [esp+0x0C]
    { uint32_t ea = (uint32_t)(0x83ED20u); x87_push(c, kernel::G<double>(ea)); }  // 002A0F4A fld [0x0083ED20]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 002A0F50 fucomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 002A0F52 fstp st0
    SetHigh8(c.eax, LahfOf(da, db));  // 002A0F54 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 002A0F58 jp 0x002A0F71
        c.xmm[0] = X86Xmm{};  // 002A0F5A xorps xmm0, xmm0
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EBD0u));  // 002A0F5D mulss xmm0, [0x0083EBD0]
        c.xmm[0].f[0] = c.xmm[0].f[0] / F(0x83ED00u);  // 002A0F65 divss xmm0, [0x0083ED00]
        c.esp = c.esp + 0x14u;  // 002A0F6D add esp, 0x14
        return Ret(c);  // 002A0F70 ret
    }
    x87_push(c, double(F(c.esp + 0x4u)));  // 002A0F71 fld [esp+0x04]
    { uint32_t ea = (uint32_t)(c.esp + 0x4u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002A0F75 fmul [esp+0x04]
    x87_push(c, double(F(c.esp)));  // 002A0F79 fld [esp]
    { uint32_t ea = (uint32_t)(c.esp); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002A0F7C fmul [esp]
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, X87Add(d, s)); x87_pop(c); }  // 002A0F7F faddp st1, st0
    CallAt(c, 0x0033ACF4, 0x002A0F86);  // 002A0F81 call 0x0033ACF4
    FstpF(c, c.esp + 0x10u);  // 002A0F86 fstp [esp+0x10]
    x87_push(c, double(F(c.esp + 0x10u)));  // 002A0F8A fld [esp+0x10]
    LoadSS(c, 0, R32(c.esp + 0x8u));  // 002A0F8E movss xmm0, dword ptr [esp+0x08]
    { uint32_t ea = (uint32_t)(0x83EB20u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87DivR(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002A0F94 fdivr [0x0083EB20]
    LoadSS(c, 1, R32(c.esp + 0xCu));  // 002A0F9A movss xmm1, dword ptr [esp+0x0C]
    fa = c.xmm[0].f[0]; fb = c.xmm[1].f[0];
    FstpF(c, c.esp + 0x10u);  // 002A0FA3 fstp [esp+0x10]
    LoadSS(c, 4, R32(c.esp + 0x10u));  // 002A0FA7 movss xmm4, dword ptr [esp+0x10]
    if (fa > fb) {  // 002A0FAD jbe 0x002A10C0
        LoadSS(c, 0, R32(0x83EB24u));  // 002A0FB3 movss xmm0, dword ptr [0x0083EB24]
        c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[1].f[0]);  // 002A0FBB mulss xmm4, xmm1
        fa = c.xmm[0].f[0]; fb = c.xmm[4].f[0];
        W32(c.esp + 0x8u, c.xmm[4].u[0]);  // 002A0FC2 movss [esp+0x08], xmm4
        if (fa > fb) {  // 002A0FC8 jbe 0x002A101E
            c.xmm[2] = c.xmm[4];  // 002A0FCA movaps xmm2, xmm4
            c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[4].f[0]);  // 002A0FCD mulss xmm2, xmm4
            c.xmm[0] = c.xmm[2];  // 002A0FD1 movaps xmm0, xmm2
            c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 002A0FD4 mulss xmm0, xmm4
            c.xmm[1] = c.xmm[0];  // 002A0FD8 movaps xmm1, xmm0
            c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EE9Cu));  // 002A0FDB mulss xmm0, [0x0083EE9C]
            c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 002A0FE3 mulss xmm1, xmm2
            c.xmm[3] = c.xmm[1];  // 002A0FE7 movaps xmm3, xmm1
            c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(0x83EE98u));  // 002A0FEA mulss xmm1, [0x0083EE98]
            c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 002A0FF2 mulss xmm3, xmm2
            c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], F(0x83EE94u));  // 002A0FF6 mulss xmm3, [0x0083EE94]
            c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 002A0FFE addss xmm1, xmm3
            c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002A1002 addss xmm0, xmm1
            c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 002A1006 addss xmm0, xmm4
            c.xmm[4] = c.xmm[0];  // 002A100A movaps xmm4, xmm0
            LoadSS(c, 0, R32(0x83ED0Cu));  // 002A100D movss xmm0, dword ptr [0x0083ED0C]
            c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[4].f[0];  // 002A1015 subss xmm0, xmm4
            goto loc_002A11B0;  // 002A1019 jmp 0x002A11B0
        }
        x87_push(c, double(F(0x83EB20u)));  // 002A101E fld [0x0083EB20]
        { uint32_t ea = (uint32_t)(c.esp + 0x8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Sub(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002A1024 fsub [esp+0x08]
        { uint32_t ea = (uint32_t)(0x83EB24u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002A1028 fmul [0x0083EB24]
        FstpF(c, c.esp + 0x10u);  // 002A102E fstp [esp+0x10]
        x87_push(c, double(F(c.esp + 0x10u)));  // 002A1032 fld [esp+0x10]
        { ST(c, 0) = std::fabs(ST(c, 0)); }  // 002A1036 fabs
        FstpF(c, c.esp + 0x10u);  // 002A1038 fstp [esp+0x10]
        x87_push(c, double(F(c.esp + 0x10u)));  // 002A103C fld [esp+0x10]
        FstpF(c, c.esp + 0x10u);  // 002A1040 fstp [esp+0x10]
        x87_push(c, double(F(c.esp + 0x10u)));  // 002A1044 fld [esp+0x10]
        CallAt(c, 0x0033ACF4, 0x002A104D);  // 002A1048 call 0x0033ACF4
        FstpF(c, c.esp + 0x10u);  // 002A104D fstp [esp+0x10]
        x87_push(c, double(F(c.esp + 0x10u)));  // 002A1051 fld [esp+0x10]
        FstpF(c, c.esp + 0x8u);  // 002A1055 fstp [esp+0x08]
        LoadSS(c, 2, R32(c.esp + 0x8u));  // 002A1059 movss xmm2, dword ptr [esp+0x08]
        c.xmm[3] = c.xmm[2];  // 002A105F movaps xmm3, xmm2
        c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 002A1062 mulss xmm3, xmm2
        c.xmm[0] = c.xmm[3];  // 002A1066 movaps xmm0, xmm3
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 002A1069 mulss xmm0, xmm2
        c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(0x83EBA8u));  // 002A106D mulss xmm2, [0x0083EBA8]
        c.xmm[1] = c.xmm[0];  // 002A1075 movaps xmm1, xmm0
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EE90u));  // 002A1078 mulss xmm0, [0x0083EE90]
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 002A1080 mulss xmm1, xmm3
        c.xmm[4] = c.xmm[1];  // 002A1084 movaps xmm4, xmm1
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(0x83ED2Cu));  // 002A1087 mulss xmm1, [0x0083ED2C]
        c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[3].f[0]);  // 002A108F mulss xmm4, xmm3
        c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], F(0x83EE8Cu));  // 002A1093 mulss xmm4, [0x0083EE8C]
        c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[1].f[0];  // 002A109B subss xmm4, xmm1
        c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[0].f[0];  // 002A109F subss xmm4, xmm0
        LoadSS(c, 0, R32(0x83ED0Cu));  // 002A10A3 movss xmm0, dword ptr [0x0083ED0C]
        c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[2].f[0];  // 002A10AB subss xmm4, xmm2
        c.xmm[4].f[0] = AddSS(c.xmm[4].f[0], F(0x83EE88u));  // 002A10AF addss xmm4, [0x0083EE88]
        c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[4].f[0];  // 002A10B7 subss xmm0, xmm4
        goto loc_002A11B0;  // 002A10BB jmp 0x002A11B0
    }
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[0].f[0]);  // 002A10C0 mulss xmm4, xmm0
    LoadSS(c, 0, R32(0x83EB24u));  // 002A10C4 movss xmm0, dword ptr [0x0083EB24]
    fa = c.xmm[0].f[0]; fb = c.xmm[4].f[0];
    W32(c.esp + 0x8u, c.xmm[4].u[0]);  // 002A10CF movss [esp+0x08], xmm4
    if (fa > fb) {  // 002A10D5 jbe 0x002A111C
        c.xmm[2] = c.xmm[4];  // 002A10D7 movaps xmm2, xmm4
        c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[4].f[0]);  // 002A10DA mulss xmm2, xmm4
        c.xmm[0] = c.xmm[2];  // 002A10DE movaps xmm0, xmm2
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 002A10E1 mulss xmm0, xmm4
        c.xmm[1] = c.xmm[0];  // 002A10E5 movaps xmm1, xmm0
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EE9Cu));  // 002A10E8 mulss xmm0, [0x0083EE9C]
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 002A10F0 mulss xmm1, xmm2
        c.xmm[3] = c.xmm[1];  // 002A10F4 movaps xmm3, xmm1
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(0x83EE98u));  // 002A10F7 mulss xmm1, [0x0083EE98]
        c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 002A10FF mulss xmm3, xmm2
        c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], F(0x83EE94u));  // 002A1103 mulss xmm3, [0x0083EE94]
        c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 002A110B addss xmm1, xmm3
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002A110F addss xmm0, xmm1
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 002A1113 addss xmm0, xmm4
        goto loc_002A11B0;  // 002A1117 jmp 0x002A11B0
    }
    x87_push(c, double(F(0x83EB20u)));  // 002A111C fld [0x0083EB20]
    { uint32_t ea = (uint32_t)(c.esp + 0x8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Sub(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002A1122 fsub [esp+0x08]
    { uint32_t ea = (uint32_t)(0x83EB24u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002A1126 fmul [0x0083EB24]
    FstpF(c, c.esp + 0x10u);  // 002A112C fstp [esp+0x10]
    x87_push(c, double(F(c.esp + 0x10u)));  // 002A1130 fld [esp+0x10]
    { ST(c, 0) = std::fabs(ST(c, 0)); }  // 002A1134 fabs
    FstpF(c, c.esp + 0x10u);  // 002A1136 fstp [esp+0x10]
    x87_push(c, double(F(c.esp + 0x10u)));  // 002A113A fld [esp+0x10]
    FstpF(c, c.esp + 0x10u);  // 002A113E fstp [esp+0x10]
    x87_push(c, double(F(c.esp + 0x10u)));  // 002A1142 fld [esp+0x10]
    CallAt(c, 0x0033ACF4, 0x002A114B);  // 002A1146 call 0x0033ACF4
    FstpF(c, c.esp + 0x10u);  // 002A114B fstp [esp+0x10]
    x87_push(c, double(F(c.esp + 0x10u)));  // 002A114F fld [esp+0x10]
    FstpF(c, c.esp + 0x8u);  // 002A1153 fstp [esp+0x08]
    LoadSS(c, 2, R32(c.esp + 0x8u));  // 002A1157 movss xmm2, dword ptr [esp+0x08]
    c.xmm[3] = c.xmm[2];  // 002A115D movaps xmm3, xmm2
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 002A1160 mulss xmm3, xmm2
    c.xmm[0] = c.xmm[3];  // 002A1164 movaps xmm0, xmm3
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 002A1167 mulss xmm0, xmm2
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(0x83EBA8u));  // 002A116B mulss xmm2, [0x0083EBA8]
    c.xmm[1] = c.xmm[0];  // 002A1173 movaps xmm1, xmm0
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EE90u));  // 002A1176 mulss xmm0, [0x0083EE90]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 002A117E mulss xmm1, xmm3
    c.xmm[4] = c.xmm[1];  // 002A1182 movaps xmm4, xmm1
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(0x83ED2Cu));  // 002A1185 mulss xmm1, [0x0083ED2C]
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[3].f[0]);  // 002A118D mulss xmm4, xmm3
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], F(0x83EE8Cu));  // 002A1191 mulss xmm4, [0x0083EE8C]
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[1].f[0];  // 002A1199 subss xmm4, xmm1
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[0].f[0];  // 002A119D subss xmm4, xmm0
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[2].f[0];  // 002A11A1 subss xmm4, xmm2
    c.xmm[4].f[0] = AddSS(c.xmm[4].f[0], F(0x83EE88u));  // 002A11A5 addss xmm4, [0x0083EE88]
    c.xmm[0] = c.xmm[4];  // 002A11AD movaps xmm0, xmm4
loc_002A11B0:
    c.xmm[1] = X86Xmm{};  // 002A11B0 xorps xmm1, xmm1
    if (c.xmm[1].f[0] > F(c.esp)) {  // 002A11B7 jbe 0x002A11C8
        LoadSS(c, 2, R32(0x83ED00u));  // 002A11B9 movss xmm2, dword ptr [0x0083ED00]
        c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[0].f[0];  // 002A11C1 subss xmm2, xmm0
        c.xmm[0] = c.xmm[2];  // 002A11C5 movaps xmm0, xmm2
    }
    if (c.xmm[1].f[0] > F(c.esp + 0x4u)) {  // 002A11CD jbe 0x002A11D6
        c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 002A11CF subss xmm1, xmm0
        c.xmm[0] = c.xmm[1];  // 002A11D3 movaps xmm0, xmm1
    }
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EBD0u));  // 002A11D6 mulss xmm0, [0x0083EBD0]
    c.xmm[0].f[0] = c.xmm[0].f[0] / F(0x83ED00u);  // 002A11DE divss xmm0, [0x0083ED00]
    c.esp = c.esp + 0x14u;  // 002A11E6 add esp, 0x14
    return Ret(c);  // 002A11E9 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002A0EA0) { decomp::exact::vectopitch(ctx); }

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
namespace decomp::exact {
static void PushBackWords(X86Context& c) {
    Push(c, c.ecx);  // 001E48F0 push ecx
    Push(c, c.esi);  // 001E48F1 push esi
    c.esi = c.ecx;  // 001E48F2 mov esi, ecx
    c.eax = R32(c.esi + 0x8u);  // 001E48F4 mov eax, [esi+0x08]
    if (c.eax < R32(c.esi + 0x4u)) goto loc_001E496F;  // 001E48FA jb 0x001E496F
    Push(c, c.ebx);  // 001E48FC push ebx
    c.ebx = c.eax + 0x4u;  // 001E48FD lea ebx, [eax+0x04]
    Push(c, c.edi);  // 001E4900 push edi
    c.eax = c.eax + 1u;  // 001E4901 inc eax
    Push(c, c.eax);  // 001E4902 push eax
    Push(c, c.ebx);  // 001E4903 push ebx
    c.ecx = c.esi;  // 001E4904 mov ecx, esi
    W32(c.esp + 0x14u, c.ebx);  // 001E4906 mov [esp+0x14], ebx
    CallAt(c, 0x001E4570, 0x001E490F);  // 001E490A call 0x001E4570
    c.edi = c.eax;  // 001E490F mov edi, eax
    c.eax = R32(c.esi + 0x8u);  // 001E4911 mov eax, [esi+0x08]
    c.ecx = 0u;  // 001E4914 xor ecx, ecx
    if (int32_t(c.eax) == 0) goto loc_001E4959;  // 001E4918 jbe 0x001E4959
    c.eax = 0u;  // 001E491A xor eax, eax
    Push(c, c.ebp);  // 001E491C push ebp
    c.ecx = c.ecx;  // 001E491D lea ecx, [ecx]
loc_001E4920:
    c.edx = R32(c.esi);  // 001E4920 mov edx, [esi]
    c.edx = c.edx + c.eax;  // 001E4922 add edx, eax
    c.ebp = R32(c.edx);  // 001E4924 mov ebp, [edx]
    c.ebx = c.eax + c.edi * 1;  // 001E4926 lea ebx, [eax+edi*1]
    W32(c.ebx, c.ebp);  // 001E4929 mov [ebx], ebp
    c.ebp = R32(c.edx + 0x4u);  // 001E492B mov ebp, [edx+0x04]
    W32(c.ebx + 0x4u, c.ebp);  // 001E492E mov [ebx+0x04], ebp
    c.ebp = R32(c.edx + 0x8u);  // 001E4931 mov ebp, [edx+0x08]
    W32(c.ebx + 0x8u, c.ebp);  // 001E4934 mov [ebx+0x08], ebp
    c.ebp = R32(c.edx + 0xCu);  // 001E4937 mov ebp, [edx+0x0C]
    W32(c.ebx + 0xCu, c.ebp);  // 001E493A mov [ebx+0x0C], ebp
    c.ebp = R32(c.edx + 0x10u);  // 001E493D mov ebp, [edx+0x10]
    W32(c.ebx + 0x10u, c.ebp);  // 001E4940 mov [ebx+0x10], ebp
    c.edx = R32(c.edx + 0x14u);  // 001E4943 mov edx, [edx+0x14]
    W32(c.ebx + 0x14u, c.edx);  // 001E4946 mov [ebx+0x14], edx
    c.edx = R32(c.esi + 0x8u);  // 001E4949 mov edx, [esi+0x08]
    c.ecx = c.ecx + 1u;  // 001E494C inc ecx
    c.eax = c.eax + 0x18u;  // 001E494D add eax, 0x18
    if (c.ecx < c.edx) goto loc_001E4920;  // 001E4952 jb 0x001E4920
    c.ebx = R32(c.esp + 0x10u);  // 001E4954 mov ebx, [esp+0x10]
    c.ebp = Pop(c);  // 001E4958 pop ebp
loc_001E4959:
    c.eax = R32(c.esi);  // 001E4959 mov eax, [esi]
    if (c.eax != 0) {  // 001E495D jz 0x001E4968
        Push(c, c.eax);  // 001E495F push eax
        CallAt(c, 0x002F5E10, 0x001E4965);  // 001E4960 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 001E4965 add esp, 0x04
    }
    W32(c.esi, c.edi);  // 001E4968 mov [esi], edi
    c.edi = Pop(c);  // 001E496A pop edi
    W32(c.esi + 0x4u, c.ebx);  // 001E496B mov [esi+0x04], ebx
    c.ebx = Pop(c);  // 001E496E pop ebx
loc_001E496F:
    c.eax = R32(c.esi + 0x8u);  // 001E496F mov eax, [esi+0x08]
    c.ecx = R32(c.esi);  // 001E4972 mov ecx, [esi]
    c.eax = c.eax + c.eax * 2;  // 001E4974 lea eax, [eax+eax*2]
    c.edx = c.ecx + c.eax * 8;  // 001E4977 lea edx, [ecx+eax*8]
    c.eax = R32(c.esp + 0xCu);  // 001E497A mov eax, [esp+0x0C]
    c.ecx = R32(c.eax);  // 001E497E mov ecx, [eax]
    W32(c.edx, c.ecx);  // 001E4980 mov [edx], ecx
    c.ecx = R32(c.eax + 0x4u);  // 001E4982 mov ecx, [eax+0x04]
    W32(c.edx + 0x4u, c.ecx);  // 001E4985 mov [edx+0x04], ecx
    c.ecx = R32(c.eax + 0x8u);  // 001E4988 mov ecx, [eax+0x08]
    W32(c.edx + 0x8u, c.ecx);  // 001E498B mov [edx+0x08], ecx
    c.ecx = R32(c.eax + 0xCu);  // 001E498E mov ecx, [eax+0x0C]
    W32(c.edx + 0xCu, c.ecx);  // 001E4991 mov [edx+0x0C], ecx
    c.ecx = R32(c.eax + 0x10u);  // 001E4994 mov ecx, [eax+0x10]
    W32(c.edx + 0x10u, c.ecx);  // 001E4997 mov [edx+0x10], ecx
    c.eax = R32(c.eax + 0x14u);  // 001E499A mov eax, [eax+0x14]
    W32(c.edx + 0x14u, c.eax);  // 001E499D mov [edx+0x14], eax
    W32(c.esi + 0x8u, R32(c.esi + 0x8u) + 1u);  // 001E49A0 inc [esi+0x08]
    c.esi = Pop(c);  // 001E49A3 pop esi
    c.ecx = Pop(c);  // 001E49A4 pop ecx
    return Ret(c, 0x4);  // 001E49A5 ret 0x04
}
}  // namespace decomp::exact
DECOMP_FUNC(001E48F0) { decomp::exact::PushBackWords(ctx); }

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
namespace decomp::exact {
static void ScrField_InitInt(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0018F410 mov eax, [esp+0x04]
    Push(c, c.esi);  // 0018F414 push esi
    Push(c, c.eax);  // 0018F415 push eax
    CallAt(c, 0x0011DB20, 0x0018F41B);  // 0018F416 call 0x0011DB20
    c.esi = c.eax;  // 0018F41B mov esi, eax
    c.esp = c.esp + 0x4u;  // 0018F41D add esp, 0x04
    if (c.esi == 0) {  // 0018F422 jnz 0x0018F429
        c.esi = 0x922E94u;  // 0018F424 mov esi, 0x922E94
    }
    Push(c, 0xF3B8DCE5u);  // 0018F429 push 0xF3B8DCE5
    c.ecx = c.esi;  // 0018F42E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0018F435);  // 0018F430 call 0x0011DB70
    if (c.eax == 0) {  // 0018F437 jnz 0x0018F44B
        c.eax = R32(0x922EC0u);  // 0018F439 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0018F43E push eax
        Push(c, 0xF3B8DCE5u);  // 0018F43F push 0xF3B8DCE5
        c.ecx = c.esi;  // 0018F444 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0018F44B);  // 0018F446 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0018F44B pop esi
    return Ret(c);  // 0018F44C ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0018F410) { decomp::exact::ScrField_InitInt(ctx); }
namespace decomp::exact {
static void ScrField_IsIntSet(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0018F450 push esi
    c.esi = R32(c.esp + 0xCu);  // 0018F451 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0018F455 push esi
    CallAt(c, R32(0x922214u), 0x0018F45C);  // 0018F456 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0018F45C add esp, 0x04
    if (c.eax != 0) {  // 0018F461 jz 0x0018F470
        Push(c, c.esi);  // 0018F463 push esi
        CallAt(c, 0x0011DB20, 0x0018F469);  // 0018F464 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0018F469 add esp, 0x04
        if (c.eax != 0) goto loc_0018F479;  // 0018F46E jnz 0x0018F479
    }
    c.eax = R32(c.esp + 0x8u);  // 0018F470 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0018F474 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0018F477 pop esi
    return Ret(c);  // 0018F478 ret
loc_0018F479:
    Push(c, 0xF3B8DCE5u);  // 0018F479 push 0xF3B8DCE5
    c.ecx = c.eax;  // 0018F47E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0018F485);  // 0018F480 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 0018F487 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 0018F48D jz 0x0018F49E
        c.eax = R32(c.eax);  // 0018F48F mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 0018F493 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0018F497 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0018F49A mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0018F49C pop esi
        return Ret(c);  // 0018F49D ret
    }
    c.eax = c.ecx;  // 0018F49E mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 0018F4A2 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0018F4A6 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0018F4A9 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0018F4AB pop esi
    return Ret(c);  // 0018F4AC ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0018F450) { decomp::exact::ScrField_IsIntSet(ctx); }
namespace decomp::exact {
static void ScrField_InitInt_0018F890(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0018F890 mov eax, [esp+0x04]
    Push(c, c.esi);  // 0018F894 push esi
    Push(c, c.eax);  // 0018F895 push eax
    CallAt(c, 0x0011DB20, 0x0018F89B);  // 0018F896 call 0x0011DB20
    c.esi = c.eax;  // 0018F89B mov esi, eax
    c.esp = c.esp + 0x4u;  // 0018F89D add esp, 0x04
    if (c.esi == 0) {  // 0018F8A2 jnz 0x0018F8A9
        c.esi = 0x922E94u;  // 0018F8A4 mov esi, 0x922E94
    }
    Push(c, 0xCE29C482u);  // 0018F8A9 push 0xCE29C482
    c.ecx = c.esi;  // 0018F8AE mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0018F8B5);  // 0018F8B0 call 0x0011DB70
    if (c.eax == 0) {  // 0018F8B7 jnz 0x0018F8CB
        c.eax = R32(0x922EC0u);  // 0018F8B9 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0018F8BE push eax
        Push(c, 0xCE29C482u);  // 0018F8BF push 0xCE29C482
        c.ecx = c.esi;  // 0018F8C4 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0018F8CB);  // 0018F8C6 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0018F8CB pop esi
    return Ret(c);  // 0018F8CC ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0018F890) { decomp::exact::ScrField_InitInt_0018F890(ctx); }
namespace decomp::exact {
static void ScrField_IsIntSet_0018F8D0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0018F8D0 push esi
    c.esi = R32(c.esp + 0xCu);  // 0018F8D1 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0018F8D5 push esi
    CallAt(c, R32(0x922214u), 0x0018F8DC);  // 0018F8D6 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0018F8DC add esp, 0x04
    if (c.eax != 0) {  // 0018F8E1 jz 0x0018F8F0
        Push(c, c.esi);  // 0018F8E3 push esi
        CallAt(c, 0x0011DB20, 0x0018F8E9);  // 0018F8E4 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0018F8E9 add esp, 0x04
        if (c.eax != 0) goto loc_0018F8F9;  // 0018F8EE jnz 0x0018F8F9
    }
    c.eax = R32(c.esp + 0x8u);  // 0018F8F0 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0018F8F4 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0018F8F7 pop esi
    return Ret(c);  // 0018F8F8 ret
loc_0018F8F9:
    Push(c, 0xCE29C482u);  // 0018F8F9 push 0xCE29C482
    c.ecx = c.eax;  // 0018F8FE mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0018F905);  // 0018F900 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 0018F907 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 0018F90D jz 0x0018F91E
        c.eax = R32(c.eax);  // 0018F90F mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 0018F913 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0018F917 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0018F91A mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0018F91C pop esi
        return Ret(c);  // 0018F91D ret
    }
    c.eax = c.ecx;  // 0018F91E mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 0018F922 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0018F926 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0018F929 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0018F92B pop esi
    return Ret(c);  // 0018F92C ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0018F8D0) { decomp::exact::ScrField_IsIntSet_0018F8D0(ctx); }
namespace decomp::exact {
static void ScrField_IsIntSet_0018F970(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0018F970 push esi
    c.esi = R32(c.esp + 0xCu);  // 0018F971 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0018F975 push esi
    CallAt(c, R32(0x922214u), 0x0018F97C);  // 0018F976 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0018F97C add esp, 0x04
    if (c.eax != 0) {  // 0018F981 jz 0x0018F990
        Push(c, c.esi);  // 0018F983 push esi
        CallAt(c, 0x0011DB20, 0x0018F989);  // 0018F984 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0018F989 add esp, 0x04
        if (c.eax != 0) goto loc_0018F999;  // 0018F98E jnz 0x0018F999
    }
    c.eax = R32(c.esp + 0x8u);  // 0018F990 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0018F994 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0018F997 pop esi
    return Ret(c);  // 0018F998 ret
loc_0018F999:
    Push(c, 0xD66DCF8Cu);  // 0018F999 push 0xD66DCF8C
    c.ecx = c.eax;  // 0018F99E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0018F9A5);  // 0018F9A0 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 0018F9A7 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 0018F9AD jz 0x0018F9BE
        c.eax = R32(c.eax);  // 0018F9AF mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 0018F9B3 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0018F9B7 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0018F9BA mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0018F9BC pop esi
        return Ret(c);  // 0018F9BD ret
    }
    c.eax = c.ecx;  // 0018F9BE mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 0018F9C2 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0018F9C6 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0018F9C9 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0018F9CB pop esi
    return Ret(c);  // 0018F9CC ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0018F970) { decomp::exact::ScrField_IsIntSet_0018F970(ctx); }
namespace decomp::exact {
static void ScrField_InitInt_0018FA70(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0018FA70 mov eax, [esp+0x04]
    Push(c, c.esi);  // 0018FA74 push esi
    Push(c, c.eax);  // 0018FA75 push eax
    CallAt(c, 0x0011DB20, 0x0018FA7B);  // 0018FA76 call 0x0011DB20
    c.esi = c.eax;  // 0018FA7B mov esi, eax
    c.esp = c.esp + 0x4u;  // 0018FA7D add esp, 0x04
    if (c.esi == 0) {  // 0018FA82 jnz 0x0018FA89
        c.esi = 0x922E94u;  // 0018FA84 mov esi, 0x922E94
    }
    Push(c, 0x3375C37u);  // 0018FA89 push 0x3375C37
    c.ecx = c.esi;  // 0018FA8E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0018FA95);  // 0018FA90 call 0x0011DB70
    if (c.eax == 0) {  // 0018FA97 jnz 0x0018FAAB
        c.eax = R32(0x922EC0u);  // 0018FA99 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0018FA9E push eax
        Push(c, 0x3375C37u);  // 0018FA9F push 0x3375C37
        c.ecx = c.esi;  // 0018FAA4 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0018FAAB);  // 0018FAA6 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0018FAAB pop esi
    return Ret(c);  // 0018FAAC ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0018FA70) { decomp::exact::ScrField_InitInt_0018FA70(ctx); }
namespace decomp::exact {
static void ScrField_IsIntSet_0018FAB0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0018FAB0 push esi
    c.esi = R32(c.esp + 0xCu);  // 0018FAB1 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0018FAB5 push esi
    CallAt(c, R32(0x922214u), 0x0018FABC);  // 0018FAB6 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0018FABC add esp, 0x04
    if (c.eax != 0) {  // 0018FAC1 jz 0x0018FAD0
        Push(c, c.esi);  // 0018FAC3 push esi
        CallAt(c, 0x0011DB20, 0x0018FAC9);  // 0018FAC4 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0018FAC9 add esp, 0x04
        if (c.eax != 0) goto loc_0018FAD9;  // 0018FACE jnz 0x0018FAD9
    }
    c.eax = R32(c.esp + 0x8u);  // 0018FAD0 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0018FAD4 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0018FAD7 pop esi
    return Ret(c);  // 0018FAD8 ret
loc_0018FAD9:
    Push(c, 0x3375C37u);  // 0018FAD9 push 0x3375C37
    c.ecx = c.eax;  // 0018FADE mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0018FAE5);  // 0018FAE0 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 0018FAE7 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 0018FAED jz 0x0018FAFE
        c.eax = R32(c.eax);  // 0018FAEF mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 0018FAF3 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0018FAF7 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0018FAFA mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0018FAFC pop esi
        return Ret(c);  // 0018FAFD ret
    }
    c.eax = c.ecx;  // 0018FAFE mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 0018FB02 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0018FB06 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0018FB09 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0018FB0B pop esi
    return Ret(c);  // 0018FB0C ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0018FAB0) { decomp::exact::ScrField_IsIntSet_0018FAB0(ctx); }
namespace decomp::exact {
static void ScrField_IsFloatSet_0018FB60(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ecx);  // 0018FB60 push ecx
    Push(c, c.esi);  // 0018FB61 push esi
    c.esi = R32(c.esp + 0x10u);  // 0018FB62 mov esi, [esp+0x10]
    Push(c, c.esi);  // 0018FB66 push esi
    CallAt(c, R32(0x922214u), 0x0018FB6D);  // 0018FB67 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0018FB6D add esp, 0x04
    if (c.eax != 0) {  // 0018FB72 jz 0x0018FB81
        Push(c, c.esi);  // 0018FB74 push esi
        CallAt(c, 0x0011DB20, 0x0018FB7A);  // 0018FB75 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0018FB7A add esp, 0x04
        if (c.eax != 0) goto loc_0018FB8B;  // 0018FB7F jnz 0x0018FB8B
    }
    c.eax = R32(c.esp + 0xCu);  // 0018FB81 mov eax, [esp+0x0C]
    W8(c.eax, uint8_t(0x0u));  // 0018FB85 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0018FB88 pop esi
    c.ecx = Pop(c);  // 0018FB89 pop ecx
    return Ret(c);  // 0018FB8A ret
loc_0018FB8B:
    Push(c, 0x6C663F49u);  // 0018FB8B push 0x6C663F49
    c.ecx = c.eax;  // 0018FB90 mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0018FB97);  // 0018FB92 call 0x0011DB70
    ua = c.eax;
    LoadSS(c, 0, R32(0x922EACu));  // 0018FB99 movss xmm0, dword ptr [0x00922EAC]
    if (ua != 0) {  // 0018FBA1 jz 0x0018FBA7
        c.eax = R32(c.eax);  // 0018FBA3 mov eax, [eax]
        goto loc_0018FBB1;  // 0018FBA5 jmp 0x0018FBB1
    }
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 0018FBA7 movss [esp+0x04], xmm0
    c.eax = R32(c.esp + 0x4u);  // 0018FBAD mov eax, [esp+0x04]
loc_0018FBB1:
    W32(c.esp + 0x4u, c.eax);  // 0018FBB1 mov [esp+0x04], eax
    LoadSS(c, 1, R32(c.esp + 0x4u));  // 0018FBB5 movss xmm1, dword ptr [esp+0x04]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 0018FBBE lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0018FBC2 jnp 0x0018FBD7
        c.eax = 0x1u;  // 0018FBC4 mov eax, 0x01
        ua = (c.eax & 0xFF);
        c.eax = R32(c.esp + 0xCu);  // 0018FBCB mov eax, [esp+0x0C]
        SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 0018FBCF setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0018FBD2 mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0018FBD4 pop esi
        c.ecx = Pop(c);  // 0018FBD5 pop ecx
        return Ret(c);  // 0018FBD6 ret
    }
    c.eax = 0u;  // 0018FBD7 xor eax, eax
    ua = (c.eax & 0xFF);
    c.eax = R32(c.esp + 0xCu);  // 0018FBDB mov eax, [esp+0x0C]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 0018FBDF setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0018FBE2 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0018FBE4 pop esi
    c.ecx = Pop(c);  // 0018FBE5 pop ecx
    return Ret(c);  // 0018FBE6 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0018FB60) { decomp::exact::ScrField_IsFloatSet_0018FB60(ctx); }
namespace decomp::exact {
static void ScrField_IsIntSet_0018FCD0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0018FCD0 push esi
    c.esi = R32(c.esp + 0xCu);  // 0018FCD1 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0018FCD5 push esi
    CallAt(c, R32(0x922214u), 0x0018FCDC);  // 0018FCD6 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0018FCDC add esp, 0x04
    if (c.eax != 0) {  // 0018FCE1 jz 0x0018FCF0
        Push(c, c.esi);  // 0018FCE3 push esi
        CallAt(c, 0x0011DB20, 0x0018FCE9);  // 0018FCE4 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0018FCE9 add esp, 0x04
        if (c.eax != 0) goto loc_0018FCF9;  // 0018FCEE jnz 0x0018FCF9
    }
    c.eax = R32(c.esp + 0x8u);  // 0018FCF0 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0018FCF4 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0018FCF7 pop esi
    return Ret(c);  // 0018FCF8 ret
loc_0018FCF9:
    Push(c, 0x26E8E55u);  // 0018FCF9 push 0x26E8E55
    c.ecx = c.eax;  // 0018FCFE mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0018FD05);  // 0018FD00 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 0018FD07 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 0018FD0D jz 0x0018FD1E
        c.eax = R32(c.eax);  // 0018FD0F mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 0018FD13 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0018FD17 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0018FD1A mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0018FD1C pop esi
        return Ret(c);  // 0018FD1D ret
    }
    c.eax = c.ecx;  // 0018FD1E mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 0018FD22 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0018FD26 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0018FD29 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0018FD2B pop esi
    return Ret(c);  // 0018FD2C ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0018FCD0) { decomp::exact::ScrField_IsIntSet_0018FCD0(ctx); }
namespace decomp::exact {
static void ScrField_IsIntSet_0018FE00(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0018FE00 push esi
    c.esi = R32(c.esp + 0xCu);  // 0018FE01 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0018FE05 push esi
    CallAt(c, R32(0x922214u), 0x0018FE0C);  // 0018FE06 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0018FE0C add esp, 0x04
    if (c.eax != 0) {  // 0018FE11 jz 0x0018FE20
        Push(c, c.esi);  // 0018FE13 push esi
        CallAt(c, 0x0011DB20, 0x0018FE19);  // 0018FE14 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0018FE19 add esp, 0x04
        if (c.eax != 0) goto loc_0018FE29;  // 0018FE1E jnz 0x0018FE29
    }
    c.eax = R32(c.esp + 0x8u);  // 0018FE20 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0018FE24 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0018FE27 pop esi
    return Ret(c);  // 0018FE28 ret
loc_0018FE29:
    Push(c, 0x8BBE4822u);  // 0018FE29 push 0x8BBE4822
    c.ecx = c.eax;  // 0018FE2E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0018FE35);  // 0018FE30 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 0018FE37 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 0018FE3D jz 0x0018FE4E
        c.eax = R32(c.eax);  // 0018FE3F mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 0018FE43 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0018FE47 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0018FE4A mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0018FE4C pop esi
        return Ret(c);  // 0018FE4D ret
    }
    c.eax = c.ecx;  // 0018FE4E mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 0018FE52 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0018FE56 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0018FE59 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0018FE5B pop esi
    return Ret(c);  // 0018FE5C ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0018FE00) { decomp::exact::ScrField_IsIntSet_0018FE00(ctx); }
namespace decomp::exact {
static void ScrField_InitFloat_0018FE60(X86Context& c) {
    Push(c, c.ecx);  // 0018FE60 push ecx
    c.eax = R32(c.esp + 0x8u);  // 0018FE61 mov eax, [esp+0x08]
    Push(c, c.esi);  // 0018FE65 push esi
    Push(c, c.eax);  // 0018FE66 push eax
    CallAt(c, 0x0011DB20, 0x0018FE6C);  // 0018FE67 call 0x0011DB20
    c.esi = c.eax;  // 0018FE6C mov esi, eax
    c.esp = c.esp + 0x4u;  // 0018FE6E add esp, 0x04
    if (c.esi == 0) {  // 0018FE73 jnz 0x0018FE7A
        c.esi = 0x922E94u;  // 0018FE75 mov esi, 0x922E94
    }
    Push(c, 0xAFF9C3B8u);  // 0018FE7A push 0xAFF9C3B8
    c.ecx = c.esi;  // 0018FE7F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0018FE86);  // 0018FE81 call 0x0011DB70
    if (c.eax == 0) {  // 0018FE88 jnz 0x0018FEA9
        LoadSS(c, 0, R32(0x922EACu));  // 0018FE8A movss xmm0, dword ptr [0x00922EAC]
        W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 0018FE92 movss [esp+0x04], xmm0
        c.ecx = R32(c.esp + 0x4u);  // 0018FE98 mov ecx, [esp+0x04]
        Push(c, c.ecx);  // 0018FE9C push ecx
        Push(c, 0xAFF9C3B8u);  // 0018FE9D push 0xAFF9C3B8
        c.ecx = c.esi;  // 0018FEA2 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0018FEA9);  // 0018FEA4 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0018FEA9 pop esi
    c.ecx = Pop(c);  // 0018FEAA pop ecx
    return Ret(c);  // 0018FEAB ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0018FE60) { decomp::exact::ScrField_InitFloat_0018FE60(ctx); }
namespace decomp::exact {
static void ScrField_IsFloatSet_0018FEB0(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ecx);  // 0018FEB0 push ecx
    Push(c, c.esi);  // 0018FEB1 push esi
    c.esi = R32(c.esp + 0x10u);  // 0018FEB2 mov esi, [esp+0x10]
    Push(c, c.esi);  // 0018FEB6 push esi
    CallAt(c, R32(0x922214u), 0x0018FEBD);  // 0018FEB7 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0018FEBD add esp, 0x04
    if (c.eax != 0) {  // 0018FEC2 jz 0x0018FED1
        Push(c, c.esi);  // 0018FEC4 push esi
        CallAt(c, 0x0011DB20, 0x0018FECA);  // 0018FEC5 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0018FECA add esp, 0x04
        if (c.eax != 0) goto loc_0018FEDB;  // 0018FECF jnz 0x0018FEDB
    }
    c.eax = R32(c.esp + 0xCu);  // 0018FED1 mov eax, [esp+0x0C]
    W8(c.eax, uint8_t(0x0u));  // 0018FED5 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0018FED8 pop esi
    c.ecx = Pop(c);  // 0018FED9 pop ecx
    return Ret(c);  // 0018FEDA ret
loc_0018FEDB:
    Push(c, 0xAFF9C3B8u);  // 0018FEDB push 0xAFF9C3B8
    c.ecx = c.eax;  // 0018FEE0 mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0018FEE7);  // 0018FEE2 call 0x0011DB70
    ua = c.eax;
    LoadSS(c, 0, R32(0x922EACu));  // 0018FEE9 movss xmm0, dword ptr [0x00922EAC]
    if (ua != 0) {  // 0018FEF1 jz 0x0018FEF7
        c.eax = R32(c.eax);  // 0018FEF3 mov eax, [eax]
        goto loc_0018FF01;  // 0018FEF5 jmp 0x0018FF01
    }
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 0018FEF7 movss [esp+0x04], xmm0
    c.eax = R32(c.esp + 0x4u);  // 0018FEFD mov eax, [esp+0x04]
loc_0018FF01:
    W32(c.esp + 0x4u, c.eax);  // 0018FF01 mov [esp+0x04], eax
    LoadSS(c, 1, R32(c.esp + 0x4u));  // 0018FF05 movss xmm1, dword ptr [esp+0x04]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 0018FF0E lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0018FF12 jnp 0x0018FF27
        c.eax = 0x1u;  // 0018FF14 mov eax, 0x01
        ua = (c.eax & 0xFF);
        c.eax = R32(c.esp + 0xCu);  // 0018FF1B mov eax, [esp+0x0C]
        SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 0018FF1F setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0018FF22 mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0018FF24 pop esi
        c.ecx = Pop(c);  // 0018FF25 pop ecx
        return Ret(c);  // 0018FF26 ret
    }
    c.eax = 0u;  // 0018FF27 xor eax, eax
    ua = (c.eax & 0xFF);
    c.eax = R32(c.esp + 0xCu);  // 0018FF2B mov eax, [esp+0x0C]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 0018FF2F setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0018FF32 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0018FF34 pop esi
    c.ecx = Pop(c);  // 0018FF35 pop ecx
    return Ret(c);  // 0018FF36 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0018FEB0) { decomp::exact::ScrField_IsFloatSet_0018FEB0(ctx); }
namespace decomp::exact {
static void ScrField_IsIntSet_0018FF80(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0018FF80 push esi
    c.esi = R32(c.esp + 0xCu);  // 0018FF81 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0018FF85 push esi
    CallAt(c, R32(0x922214u), 0x0018FF8C);  // 0018FF86 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0018FF8C add esp, 0x04
    if (c.eax != 0) {  // 0018FF91 jz 0x0018FFA0
        Push(c, c.esi);  // 0018FF93 push esi
        CallAt(c, 0x0011DB20, 0x0018FF99);  // 0018FF94 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0018FF99 add esp, 0x04
        if (c.eax != 0) goto loc_0018FFA9;  // 0018FF9E jnz 0x0018FFA9
    }
    c.eax = R32(c.esp + 0x8u);  // 0018FFA0 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0018FFA4 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0018FFA7 pop esi
    return Ret(c);  // 0018FFA8 ret
loc_0018FFA9:
    Push(c, 0xBFD0E20u);  // 0018FFA9 push 0xBFD0E20
    c.ecx = c.eax;  // 0018FFAE mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0018FFB5);  // 0018FFB0 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 0018FFB7 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 0018FFBD jz 0x0018FFCE
        c.eax = R32(c.eax);  // 0018FFBF mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 0018FFC3 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0018FFC7 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0018FFCA mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0018FFCC pop esi
        return Ret(c);  // 0018FFCD ret
    }
    c.eax = c.ecx;  // 0018FFCE mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 0018FFD2 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0018FFD6 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0018FFD9 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0018FFDB pop esi
    return Ret(c);  // 0018FFDC ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0018FF80) { decomp::exact::ScrField_IsIntSet_0018FF80(ctx); }
namespace decomp::exact {
static void ScrField_InitInt_00190070(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00190070 mov eax, [esp+0x04]
    Push(c, c.esi);  // 00190074 push esi
    Push(c, c.eax);  // 00190075 push eax
    CallAt(c, 0x0011DB20, 0x0019007B);  // 00190076 call 0x0011DB20
    c.esi = c.eax;  // 0019007B mov esi, eax
    c.esp = c.esp + 0x4u;  // 0019007D add esp, 0x04
    if (c.esi == 0) {  // 00190082 jnz 0x00190089
        c.esi = 0x922E94u;  // 00190084 mov esi, 0x922E94
    }
    Push(c, 0x764918AEu);  // 00190089 push 0x764918AE
    c.ecx = c.esi;  // 0019008E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00190095);  // 00190090 call 0x0011DB70
    if (c.eax == 0) {  // 00190097 jnz 0x001900AB
        c.eax = R32(0x922EB4u);  // 00190099 mov eax, [0x00922EB4]
        Push(c, c.eax);  // 0019009E push eax
        Push(c, 0x764918AEu);  // 0019009F push 0x764918AE
        c.ecx = c.esi;  // 001900A4 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x001900AB);  // 001900A6 call 0x0011EA10
    }
    c.esi = Pop(c);  // 001900AB pop esi
    return Ret(c);  // 001900AC ret
}
}  // namespace decomp::exact
DECOMP_FUNC(00190070) { decomp::exact::ScrField_InitInt_00190070(ctx); }
namespace decomp::exact {
static void ScrField_InitInt_00190270(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00190270 mov eax, [esp+0x04]
    Push(c, c.esi);  // 00190274 push esi
    Push(c, c.eax);  // 00190275 push eax
    CallAt(c, 0x0011DB20, 0x0019027B);  // 00190276 call 0x0011DB20
    c.esi = c.eax;  // 0019027B mov esi, eax
    c.esp = c.esp + 0x4u;  // 0019027D add esp, 0x04
    if (c.esi == 0) {  // 00190282 jnz 0x00190289
        c.esi = 0x922E94u;  // 00190284 mov esi, 0x922E94
    }
    Push(c, 0x175567A8u);  // 00190289 push 0x175567A8
    c.ecx = c.esi;  // 0019028E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00190295);  // 00190290 call 0x0011DB70
    if (c.eax == 0) {  // 00190297 jnz 0x001902AB
        c.eax = R32(0x922EB4u);  // 00190299 mov eax, [0x00922EB4]
        Push(c, c.eax);  // 0019029E push eax
        Push(c, 0x175567A8u);  // 0019029F push 0x175567A8
        c.ecx = c.esi;  // 001902A4 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x001902AB);  // 001902A6 call 0x0011EA10
    }
    c.esi = Pop(c);  // 001902AB pop esi
    return Ret(c);  // 001902AC ret
}
}  // namespace decomp::exact
DECOMP_FUNC(00190270) { decomp::exact::ScrField_InitInt_00190270(ctx); }
namespace decomp::exact {
static void ScrField_InitInt_00190450(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00190450 mov eax, [esp+0x04]
    Push(c, c.esi);  // 00190454 push esi
    Push(c, c.eax);  // 00190455 push eax
    CallAt(c, 0x0011DB20, 0x0019045B);  // 00190456 call 0x0011DB20
    c.esi = c.eax;  // 0019045B mov esi, eax
    c.esp = c.esp + 0x4u;  // 0019045D add esp, 0x04
    if (c.esi == 0) {  // 00190462 jnz 0x00190469
        c.esi = 0x922E94u;  // 00190464 mov esi, 0x922E94
    }
    Push(c, 0x2266F963u);  // 00190469 push 0x2266F963
    c.ecx = c.esi;  // 0019046E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00190475);  // 00190470 call 0x0011DB70
    if (c.eax == 0) {  // 00190477 jnz 0x0019048B
        c.eax = R32(0x922EC0u);  // 00190479 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0019047E push eax
        Push(c, 0x2266F963u);  // 0019047F push 0x2266F963
        c.ecx = c.esi;  // 00190484 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0019048B);  // 00190486 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0019048B pop esi
    return Ret(c);  // 0019048C ret
}
}  // namespace decomp::exact
DECOMP_FUNC(00190450) { decomp::exact::ScrField_InitInt_00190450(ctx); }
namespace decomp::exact {
static void ScrField_IsIntSet_00190490(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 00190490 push esi
    c.esi = R32(c.esp + 0xCu);  // 00190491 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 00190495 push esi
    CallAt(c, R32(0x922214u), 0x0019049C);  // 00190496 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0019049C add esp, 0x04
    if (c.eax != 0) {  // 001904A1 jz 0x001904B0
        Push(c, c.esi);  // 001904A3 push esi
        CallAt(c, 0x0011DB20, 0x001904A9);  // 001904A4 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 001904A9 add esp, 0x04
        if (c.eax != 0) goto loc_001904B9;  // 001904AE jnz 0x001904B9
    }
    c.eax = R32(c.esp + 0x8u);  // 001904B0 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 001904B4 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 001904B7 pop esi
    return Ret(c);  // 001904B8 ret
loc_001904B9:
    Push(c, 0x2266F963u);  // 001904B9 push 0x2266F963
    c.ecx = c.eax;  // 001904BE mov ecx, eax
    CallAt(c, 0x0011DB70, 0x001904C5);  // 001904C0 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 001904C7 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 001904CD jz 0x001904DE
        c.eax = R32(c.eax);  // 001904CF mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 001904D3 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 001904D7 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 001904DA mov byte ptr [eax], cl
        c.esi = Pop(c);  // 001904DC pop esi
        return Ret(c);  // 001904DD ret
    }
    c.eax = c.ecx;  // 001904DE mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 001904E2 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 001904E6 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 001904E9 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 001904EB pop esi
    return Ret(c);  // 001904EC ret
}
}  // namespace decomp::exact
DECOMP_FUNC(00190490) { decomp::exact::ScrField_IsIntSet_00190490(ctx); }
namespace decomp::exact {
static void ScrField_IsFloatSet_00190540(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ecx);  // 00190540 push ecx
    Push(c, c.esi);  // 00190541 push esi
    c.esi = R32(c.esp + 0x10u);  // 00190542 mov esi, [esp+0x10]
    Push(c, c.esi);  // 00190546 push esi
    CallAt(c, R32(0x922214u), 0x0019054D);  // 00190547 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0019054D add esp, 0x04
    if (c.eax != 0) {  // 00190552 jz 0x00190561
        Push(c, c.esi);  // 00190554 push esi
        CallAt(c, 0x0011DB20, 0x0019055A);  // 00190555 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0019055A add esp, 0x04
        if (c.eax != 0) goto loc_0019056B;  // 0019055F jnz 0x0019056B
    }
    c.eax = R32(c.esp + 0xCu);  // 00190561 mov eax, [esp+0x0C]
    W8(c.eax, uint8_t(0x0u));  // 00190565 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 00190568 pop esi
    c.ecx = Pop(c);  // 00190569 pop ecx
    return Ret(c);  // 0019056A ret
loc_0019056B:
    Push(c, 0x6C663E5Fu);  // 0019056B push 0x6C663E5F
    c.ecx = c.eax;  // 00190570 mov ecx, eax
    CallAt(c, 0x0011DB70, 0x00190577);  // 00190572 call 0x0011DB70
    ua = c.eax;
    LoadSS(c, 0, R32(0x922EACu));  // 00190579 movss xmm0, dword ptr [0x00922EAC]
    if (ua != 0) {  // 00190581 jz 0x00190587
        c.eax = R32(c.eax);  // 00190583 mov eax, [eax]
        goto loc_00190591;  // 00190585 jmp 0x00190591
    }
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 00190587 movss [esp+0x04], xmm0
    c.eax = R32(c.esp + 0x4u);  // 0019058D mov eax, [esp+0x04]
loc_00190591:
    W32(c.esp + 0x4u, c.eax);  // 00190591 mov [esp+0x04], eax
    LoadSS(c, 1, R32(c.esp + 0x4u));  // 00190595 movss xmm1, dword ptr [esp+0x04]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 0019059E lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 001905A2 jnp 0x001905B7
        c.eax = 0x1u;  // 001905A4 mov eax, 0x01
        ua = (c.eax & 0xFF);
        c.eax = R32(c.esp + 0xCu);  // 001905AB mov eax, [esp+0x0C]
        SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 001905AF setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 001905B2 mov byte ptr [eax], cl
        c.esi = Pop(c);  // 001905B4 pop esi
        c.ecx = Pop(c);  // 001905B5 pop ecx
        return Ret(c);  // 001905B6 ret
    }
    c.eax = 0u;  // 001905B7 xor eax, eax
    ua = (c.eax & 0xFF);
    c.eax = R32(c.esp + 0xCu);  // 001905BB mov eax, [esp+0x0C]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 001905BF setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 001905C2 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 001905C4 pop esi
    c.ecx = Pop(c);  // 001905C5 pop ecx
    return Ret(c);  // 001905C6 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(00190540) { decomp::exact::ScrField_IsFloatSet_00190540(ctx); }
namespace decomp::exact {
static void ScrField_IsIntSet_00190610(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 00190610 push esi
    c.esi = R32(c.esp + 0xCu);  // 00190611 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 00190615 push esi
    CallAt(c, R32(0x922214u), 0x0019061C);  // 00190616 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0019061C add esp, 0x04
    if (c.eax != 0) {  // 00190621 jz 0x00190630
        Push(c, c.esi);  // 00190623 push esi
        CallAt(c, 0x0011DB20, 0x00190629);  // 00190624 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00190629 add esp, 0x04
        if (c.eax != 0) goto loc_00190639;  // 0019062E jnz 0x00190639
    }
    c.eax = R32(c.esp + 0x8u);  // 00190630 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 00190634 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 00190637 pop esi
    return Ret(c);  // 00190638 ret
loc_00190639:
    Push(c, 0xFEDDBEAu);  // 00190639 push 0xFEDDBEA
    c.ecx = c.eax;  // 0019063E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x00190645);  // 00190640 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 00190647 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 0019064D jz 0x0019065E
        c.eax = R32(c.eax);  // 0019064F mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 00190653 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 00190657 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0019065A mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0019065C pop esi
        return Ret(c);  // 0019065D ret
    }
    c.eax = c.ecx;  // 0019065E mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 00190662 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 00190666 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00190669 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0019066B pop esi
    return Ret(c);  // 0019066C ret
}
}  // namespace decomp::exact
DECOMP_FUNC(00190610) { decomp::exact::ScrField_IsIntSet_00190610(ctx); }
DECOMP_FUNC(00192DC0) { ScrField_IsStringSet(ctx, 0x00192DC0, 0x9E8B61C4); }
DECOMP_FUNC(001930F0) { ScrField_IsFloatSet(ctx, 0x001930F0, 0x2D4A70B5); }
DECOMP_FUNC(00193360) { ScrField_IsFloatSet(ctx, 0x00193360, 0xC8B639CE); }
DECOMP_FUNC(001935D0) { ScrField_InitByte(ctx, 0x001935D0, 0xC0BB2676); }
DECOMP_FUNC(001937B0) { ScrField_InitInt(ctx, 0x001937B0, 0xFD6181BD, kUndefinedInt); }
DECOMP_FUNC(00193AD0) { ScrField_IsStringSet(ctx, 0x00193AD0, 0x81EA0DD3); }
DECOMP_FUNC(00193B70) { ScrField_IsIntSet(ctx, 0x00193B70, 0xB61A7388, kUndefinedInt); }
DECOMP_FUNC(00193E30) { ScrField_InitInt(ctx, 0x00193E30, 0x4A3B5A6C, kUndefinedInt); }
DECOMP_FUNC(00193E70) { ScrField_IsIntSet(ctx, 0x00193E70, 0x4A3B5A6C, kUndefinedInt); }
namespace decomp::exact {
static void ScrField_IsIntSet_00194180(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 00194180 push esi
    c.esi = R32(c.esp + 0xCu);  // 00194181 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 00194185 push esi
    CallAt(c, R32(0x922214u), 0x0019418C);  // 00194186 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0019418C add esp, 0x04
    if (c.eax != 0) {  // 00194191 jz 0x001941A0
        Push(c, c.esi);  // 00194193 push esi
        CallAt(c, 0x0011DB20, 0x00194199);  // 00194194 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00194199 add esp, 0x04
        if (c.eax != 0) goto loc_001941A9;  // 0019419E jnz 0x001941A9
    }
    c.eax = R32(c.esp + 0x8u);  // 001941A0 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 001941A4 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 001941A7 pop esi
    return Ret(c);  // 001941A8 ret
loc_001941A9:
    Push(c, 0x60A41C54u);  // 001941A9 push 0x60A41C54
    c.ecx = c.eax;  // 001941AE mov ecx, eax
    CallAt(c, 0x0011DB70, 0x001941B5);  // 001941B0 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 001941B7 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 001941BD jz 0x001941CE
        c.eax = R32(c.eax);  // 001941BF mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 001941C3 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 001941C7 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 001941CA mov byte ptr [eax], cl
        c.esi = Pop(c);  // 001941CC pop esi
        return Ret(c);  // 001941CD ret
    }
    c.eax = c.ecx;  // 001941CE mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 001941D2 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 001941D6 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 001941D9 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 001941DB pop esi
    return Ret(c);  // 001941DC ret
}
}  // namespace decomp::exact
DECOMP_FUNC(00194180) { decomp::exact::ScrField_IsIntSet_00194180(ctx); }
namespace decomp::exact {
static void ScrField_IsIntSet_00194220(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 00194220 push esi
    c.esi = R32(c.esp + 0xCu);  // 00194221 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 00194225 push esi
    CallAt(c, R32(0x922214u), 0x0019422C);  // 00194226 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0019422C add esp, 0x04
    if (c.eax != 0) {  // 00194231 jz 0x00194240
        Push(c, c.esi);  // 00194233 push esi
        CallAt(c, 0x0011DB20, 0x00194239);  // 00194234 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00194239 add esp, 0x04
        if (c.eax != 0) goto loc_00194249;  // 0019423E jnz 0x00194249
    }
    c.eax = R32(c.esp + 0x8u);  // 00194240 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 00194244 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 00194247 pop esi
    return Ret(c);  // 00194248 ret
loc_00194249:
    Push(c, 0xE5F891D2u);  // 00194249 push 0xE5F891D2
    c.ecx = c.eax;  // 0019424E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x00194255);  // 00194250 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 00194257 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 0019425D jz 0x0019426E
        c.eax = R32(c.eax);  // 0019425F mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 00194263 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 00194267 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0019426A mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0019426C pop esi
        return Ret(c);  // 0019426D ret
    }
    c.eax = c.ecx;  // 0019426E mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 00194272 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 00194276 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00194279 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0019427B pop esi
    return Ret(c);  // 0019427C ret
}
}  // namespace decomp::exact
DECOMP_FUNC(00194220) { decomp::exact::ScrField_IsIntSet_00194220(ctx); }
namespace decomp::exact {
static void ScrField_InitInt_00194280(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00194280 mov eax, [esp+0x04]
    Push(c, c.esi);  // 00194284 push esi
    Push(c, c.eax);  // 00194285 push eax
    CallAt(c, 0x0011DB20, 0x0019428B);  // 00194286 call 0x0011DB20
    c.esi = c.eax;  // 0019428B mov esi, eax
    c.esp = c.esp + 0x4u;  // 0019428D add esp, 0x04
    if (c.esi == 0) {  // 00194292 jnz 0x00194299
        c.esi = 0x922E94u;  // 00194294 mov esi, 0x922E94
    }
    Push(c, 0x810BB259u);  // 00194299 push 0x810BB259
    c.ecx = c.esi;  // 0019429E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001942A5);  // 001942A0 call 0x0011DB70
    if (c.eax == 0) {  // 001942A7 jnz 0x001942BB
        c.eax = R32(0x922EC0u);  // 001942A9 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 001942AE push eax
        Push(c, 0x810BB259u);  // 001942AF push 0x810BB259
        c.ecx = c.esi;  // 001942B4 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x001942BB);  // 001942B6 call 0x0011EA10
    }
    c.esi = Pop(c);  // 001942BB pop esi
    return Ret(c);  // 001942BC ret
}
}  // namespace decomp::exact
DECOMP_FUNC(00194280) { decomp::exact::ScrField_InitInt_00194280(ctx); }
namespace decomp::exact {
static void ScrField_IsIntSet_001942C0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 001942C0 push esi
    c.esi = R32(c.esp + 0xCu);  // 001942C1 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 001942C5 push esi
    CallAt(c, R32(0x922214u), 0x001942CC);  // 001942C6 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 001942CC add esp, 0x04
    if (c.eax != 0) {  // 001942D1 jz 0x001942E0
        Push(c, c.esi);  // 001942D3 push esi
        CallAt(c, 0x0011DB20, 0x001942D9);  // 001942D4 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 001942D9 add esp, 0x04
        if (c.eax != 0) goto loc_001942E9;  // 001942DE jnz 0x001942E9
    }
    c.eax = R32(c.esp + 0x8u);  // 001942E0 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 001942E4 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 001942E7 pop esi
    return Ret(c);  // 001942E8 ret
loc_001942E9:
    Push(c, 0x810BB259u);  // 001942E9 push 0x810BB259
    c.ecx = c.eax;  // 001942EE mov ecx, eax
    CallAt(c, 0x0011DB70, 0x001942F5);  // 001942F0 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 001942F7 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 001942FD jz 0x0019430E
        c.eax = R32(c.eax);  // 001942FF mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 00194303 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 00194307 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0019430A mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0019430C pop esi
        return Ret(c);  // 0019430D ret
    }
    c.eax = c.ecx;  // 0019430E mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 00194312 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 00194316 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00194319 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0019431B pop esi
    return Ret(c);  // 0019431C ret
}
}  // namespace decomp::exact
DECOMP_FUNC(001942C0) { decomp::exact::ScrField_IsIntSet_001942C0(ctx); }
namespace decomp::exact {
static void ScrField_IsStringSet_00194490(X86Context& c) {
    Push(c, c.ecx);  // 00194490 push ecx
    Push(c, c.esi);  // 00194491 push esi
    c.esi = R32(c.esp + 0x10u);  // 00194492 mov esi, [esp+0x10]
    Push(c, c.esi);  // 00194496 push esi
    CallAt(c, R32(0x922214u), 0x0019449D);  // 00194497 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0019449D add esp, 0x04
    if (c.eax != 0) {  // 001944A2 jz 0x001944B1
        Push(c, c.esi);  // 001944A4 push esi
        CallAt(c, 0x0011DB20, 0x001944AA);  // 001944A5 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 001944AA add esp, 0x04
        if (c.eax != 0) goto loc_001944BB;  // 001944AF jnz 0x001944BB
    }
    c.eax = R32(c.esp + 0xCu);  // 001944B1 mov eax, [esp+0x0C]
    W8(c.eax, uint8_t(0x0u));  // 001944B5 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 001944B8 pop esi
    c.ecx = Pop(c);  // 001944B9 pop ecx
    return Ret(c);  // 001944BA ret
loc_001944BB:
    Push(c, 0xBF1ECAAAu);  // 001944BB push 0xBF1ECAAA
    c.ecx = c.esp + 0x8u;  // 001944C0 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 001944C4 push ecx
    c.ecx = c.eax;  // 001944C5 mov ecx, eax
    CallAt(c, 0x0052BD10, 0x001944CC);  // 001944C7 call 0x0052BD10
    c.ecx = R32(c.eax);  // 001944CC mov ecx, [eax]
    c.esi = R32(c.esp + 0xCu);  // 001944CE mov esi, [esp+0x0C]
    SetLow8(c.edx, (c.ecx != 0) ? 1u : 0u);  // 001944D4 setnz dl
    c.ecx = c.esp + 0x4u;  // 001944D7 lea ecx, [esp+0x04]
    W8(c.esi, uint8_t((c.edx & 0xFF)));  // 001944DB mov byte ptr [esi], dl
    CallAt(c, 0x0011D640, 0x001944E2);  // 001944DD call 0x0011D640
    c.eax = c.esi;  // 001944E2 mov eax, esi
    c.esi = Pop(c);  // 001944E4 pop esi
    c.ecx = Pop(c);  // 001944E5 pop ecx
    return Ret(c);  // 001944E6 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(00194490) { decomp::exact::ScrField_IsStringSet_00194490(ctx); }
namespace decomp::exact {
static void ScrField_IsIntSet_00194530(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 00194530 push esi
    c.esi = R32(c.esp + 0xCu);  // 00194531 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 00194535 push esi
    CallAt(c, R32(0x922214u), 0x0019453C);  // 00194536 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0019453C add esp, 0x04
    if (c.eax != 0) {  // 00194541 jz 0x00194550
        Push(c, c.esi);  // 00194543 push esi
        CallAt(c, 0x0011DB20, 0x00194549);  // 00194544 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00194549 add esp, 0x04
        if (c.eax != 0) goto loc_00194559;  // 0019454E jnz 0x00194559
    }
    c.eax = R32(c.esp + 0x8u);  // 00194550 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 00194554 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 00194557 pop esi
    return Ret(c);  // 00194558 ret
loc_00194559:
    Push(c, 0x629AFC27u);  // 00194559 push 0x629AFC27
    c.ecx = c.eax;  // 0019455E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x00194565);  // 00194560 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 00194567 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 0019456D jz 0x0019457E
        c.eax = R32(c.eax);  // 0019456F mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 00194573 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 00194577 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0019457A mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0019457C pop esi
        return Ret(c);  // 0019457D ret
    }
    c.eax = c.ecx;  // 0019457E mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 00194582 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 00194586 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00194589 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0019458B pop esi
    return Ret(c);  // 0019458C ret
}
}  // namespace decomp::exact
DECOMP_FUNC(00194530) { decomp::exact::ScrField_IsIntSet_00194530(ctx); }
namespace decomp::exact {
static void ScrField_IsFloatSet_00194680(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ecx);  // 00194680 push ecx
    Push(c, c.esi);  // 00194681 push esi
    c.esi = R32(c.esp + 0x10u);  // 00194682 mov esi, [esp+0x10]
    Push(c, c.esi);  // 00194686 push esi
    CallAt(c, R32(0x922214u), 0x0019468D);  // 00194687 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0019468D add esp, 0x04
    if (c.eax != 0) {  // 00194692 jz 0x001946A1
        Push(c, c.esi);  // 00194694 push esi
        CallAt(c, 0x0011DB20, 0x0019469A);  // 00194695 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0019469A add esp, 0x04
        if (c.eax != 0) goto loc_001946AB;  // 0019469F jnz 0x001946AB
    }
    c.eax = R32(c.esp + 0xCu);  // 001946A1 mov eax, [esp+0x0C]
    W8(c.eax, uint8_t(0x0u));  // 001946A5 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 001946A8 pop esi
    c.ecx = Pop(c);  // 001946A9 pop ecx
    return Ret(c);  // 001946AA ret
loc_001946AB:
    Push(c, 0xC8B638D8u);  // 001946AB push 0xC8B638D8
    c.ecx = c.eax;  // 001946B0 mov ecx, eax
    CallAt(c, 0x0011DB70, 0x001946B7);  // 001946B2 call 0x0011DB70
    ua = c.eax;
    LoadSS(c, 0, R32(0x922EACu));  // 001946B9 movss xmm0, dword ptr [0x00922EAC]
    if (ua != 0) {  // 001946C1 jz 0x001946C7
        c.eax = R32(c.eax);  // 001946C3 mov eax, [eax]
        goto loc_001946D1;  // 001946C5 jmp 0x001946D1
    }
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 001946C7 movss [esp+0x04], xmm0
    c.eax = R32(c.esp + 0x4u);  // 001946CD mov eax, [esp+0x04]
loc_001946D1:
    W32(c.esp + 0x4u, c.eax);  // 001946D1 mov [esp+0x04], eax
    LoadSS(c, 1, R32(c.esp + 0x4u));  // 001946D5 movss xmm1, dword ptr [esp+0x04]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 001946DE lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 001946E2 jnp 0x001946F7
        c.eax = 0x1u;  // 001946E4 mov eax, 0x01
        ua = (c.eax & 0xFF);
        c.eax = R32(c.esp + 0xCu);  // 001946EB mov eax, [esp+0x0C]
        SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 001946EF setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 001946F2 mov byte ptr [eax], cl
        c.esi = Pop(c);  // 001946F4 pop esi
        c.ecx = Pop(c);  // 001946F5 pop ecx
        return Ret(c);  // 001946F6 ret
    }
    c.eax = 0u;  // 001946F7 xor eax, eax
    ua = (c.eax & 0xFF);
    c.eax = R32(c.esp + 0xCu);  // 001946FB mov eax, [esp+0x0C]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 001946FF setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00194702 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 00194704 pop esi
    c.ecx = Pop(c);  // 00194705 pop ecx
    return Ret(c);  // 00194706 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(00194680) { decomp::exact::ScrField_IsFloatSet_00194680(ctx); }
namespace decomp::exact {
static void ScrField_IsIntSet_00194750(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 00194750 push esi
    c.esi = R32(c.esp + 0xCu);  // 00194751 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 00194755 push esi
    CallAt(c, R32(0x922214u), 0x0019475C);  // 00194756 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0019475C add esp, 0x04
    if (c.eax != 0) {  // 00194761 jz 0x00194770
        Push(c, c.esi);  // 00194763 push esi
        CallAt(c, 0x0011DB20, 0x00194769);  // 00194764 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00194769 add esp, 0x04
        if (c.eax != 0) goto loc_00194779;  // 0019476E jnz 0x00194779
    }
    c.eax = R32(c.esp + 0x8u);  // 00194770 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 00194774 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 00194777 pop esi
    return Ret(c);  // 00194778 ret
loc_00194779:
    Push(c, 0x227464A0u);  // 00194779 push 0x227464A0
    c.ecx = c.eax;  // 0019477E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x00194785);  // 00194780 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 00194787 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 0019478D jz 0x0019479E
        c.eax = R32(c.eax);  // 0019478F mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 00194793 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 00194797 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0019479A mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0019479C pop esi
        return Ret(c);  // 0019479D ret
    }
    c.eax = c.ecx;  // 0019479E mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 001947A2 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 001947A6 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 001947A9 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 001947AB pop esi
    return Ret(c);  // 001947AC ret
}
}  // namespace decomp::exact
DECOMP_FUNC(00194750) { decomp::exact::ScrField_IsIntSet_00194750(ctx); }
namespace decomp::exact {
static void ScrField_InitInt_001947B0(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 001947B0 mov eax, [esp+0x04]
    Push(c, c.esi);  // 001947B4 push esi
    Push(c, c.eax);  // 001947B5 push eax
    CallAt(c, 0x0011DB20, 0x001947BB);  // 001947B6 call 0x0011DB20
    c.esi = c.eax;  // 001947BB mov esi, eax
    c.esp = c.esp + 0x4u;  // 001947BD add esp, 0x04
    if (c.esi == 0) {  // 001947C2 jnz 0x001947C9
        c.esi = 0x922E94u;  // 001947C4 mov esi, 0x922E94
    }
    Push(c, 0xAA35A0B5u);  // 001947C9 push 0xAA35A0B5
    c.ecx = c.esi;  // 001947CE mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001947D5);  // 001947D0 call 0x0011DB70
    if (c.eax == 0) {  // 001947D7 jnz 0x001947EB
        c.eax = R32(0x922EC0u);  // 001947D9 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 001947DE push eax
        Push(c, 0xAA35A0B5u);  // 001947DF push 0xAA35A0B5
        c.ecx = c.esi;  // 001947E4 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x001947EB);  // 001947E6 call 0x0011EA10
    }
    c.esi = Pop(c);  // 001947EB pop esi
    return Ret(c);  // 001947EC ret
}
}  // namespace decomp::exact
DECOMP_FUNC(001947B0) { decomp::exact::ScrField_InitInt_001947B0(ctx); }
namespace decomp::exact {
static void ScrField_IsIntSet_00194930(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 00194930 push esi
    c.esi = R32(c.esp + 0xCu);  // 00194931 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 00194935 push esi
    CallAt(c, R32(0x922214u), 0x0019493C);  // 00194936 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0019493C add esp, 0x04
    if (c.eax != 0) {  // 00194941 jz 0x00194950
        Push(c, c.esi);  // 00194943 push esi
        CallAt(c, 0x0011DB20, 0x00194949);  // 00194944 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00194949 add esp, 0x04
        if (c.eax != 0) goto loc_00194959;  // 0019494E jnz 0x00194959
    }
    c.eax = R32(c.esp + 0x8u);  // 00194950 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 00194954 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 00194957 pop esi
    return Ret(c);  // 00194958 ret
loc_00194959:
    Push(c, 0xE22C955u);  // 00194959 push 0xE22C955
    c.ecx = c.eax;  // 0019495E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x00194965);  // 00194960 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 00194967 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 0019496D jz 0x0019497E
        c.eax = R32(c.eax);  // 0019496F mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 00194973 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 00194977 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0019497A mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0019497C pop esi
        return Ret(c);  // 0019497D ret
    }
    c.eax = c.ecx;  // 0019497E mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 00194982 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 00194986 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00194989 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0019498B pop esi
    return Ret(c);  // 0019498C ret
}
}  // namespace decomp::exact
DECOMP_FUNC(00194930) { decomp::exact::ScrField_IsIntSet_00194930(ctx); }
namespace decomp::exact {
static void ScrField_IsIntSet_00194C50(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 00194C50 push esi
    c.esi = R32(c.esp + 0xCu);  // 00194C51 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 00194C55 push esi
    CallAt(c, R32(0x922214u), 0x00194C5C);  // 00194C56 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00194C5C add esp, 0x04
    if (c.eax != 0) {  // 00194C61 jz 0x00194C70
        Push(c, c.esi);  // 00194C63 push esi
        CallAt(c, 0x0011DB20, 0x00194C69);  // 00194C64 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00194C69 add esp, 0x04
        if (c.eax != 0) goto loc_00194C79;  // 00194C6E jnz 0x00194C79
    }
    c.eax = R32(c.esp + 0x8u);  // 00194C70 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 00194C74 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 00194C77 pop esi
    return Ret(c);  // 00194C78 ret
loc_00194C79:
    Push(c, 0x95B9EDC3u);  // 00194C79 push 0x95B9EDC3
    c.ecx = c.eax;  // 00194C7E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x00194C85);  // 00194C80 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 00194C87 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 00194C8D jz 0x00194C9E
        c.eax = R32(c.eax);  // 00194C8F mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 00194C93 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 00194C97 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00194C9A mov byte ptr [eax], cl
        c.esi = Pop(c);  // 00194C9C pop esi
        return Ret(c);  // 00194C9D ret
    }
    c.eax = c.ecx;  // 00194C9E mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 00194CA2 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 00194CA6 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00194CA9 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 00194CAB pop esi
    return Ret(c);  // 00194CAC ret
}
}  // namespace decomp::exact
DECOMP_FUNC(00194C50) { decomp::exact::ScrField_IsIntSet_00194C50(ctx); }
namespace decomp::exact {
static void ScrField_IsIntSet_00194E20(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 00194E20 push esi
    c.esi = R32(c.esp + 0xCu);  // 00194E21 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 00194E25 push esi
    CallAt(c, R32(0x922214u), 0x00194E2C);  // 00194E26 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00194E2C add esp, 0x04
    if (c.eax != 0) {  // 00194E31 jz 0x00194E40
        Push(c, c.esi);  // 00194E33 push esi
        CallAt(c, 0x0011DB20, 0x00194E39);  // 00194E34 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00194E39 add esp, 0x04
        if (c.eax != 0) goto loc_00194E49;  // 00194E3E jnz 0x00194E49
    }
    c.eax = R32(c.esp + 0x8u);  // 00194E40 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 00194E44 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 00194E47 pop esi
    return Ret(c);  // 00194E48 ret
loc_00194E49:
    Push(c, 0x77123C0Fu);  // 00194E49 push 0x77123C0F
    c.ecx = c.eax;  // 00194E4E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x00194E55);  // 00194E50 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 00194E57 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 00194E5D jz 0x00194E6E
        c.eax = R32(c.eax);  // 00194E5F mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 00194E63 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 00194E67 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00194E6A mov byte ptr [eax], cl
        c.esi = Pop(c);  // 00194E6C pop esi
        return Ret(c);  // 00194E6D ret
    }
    c.eax = c.ecx;  // 00194E6E mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 00194E72 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 00194E76 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00194E79 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 00194E7B pop esi
    return Ret(c);  // 00194E7C ret
}
}  // namespace decomp::exact
DECOMP_FUNC(00194E20) { decomp::exact::ScrField_IsIntSet_00194E20(ctx); }
namespace decomp::exact {
static void ScrField_IsFloatSet_00194ED0(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ecx);  // 00194ED0 push ecx
    Push(c, c.esi);  // 00194ED1 push esi
    c.esi = R32(c.esp + 0x10u);  // 00194ED2 mov esi, [esp+0x10]
    Push(c, c.esi);  // 00194ED6 push esi
    CallAt(c, R32(0x922214u), 0x00194EDD);  // 00194ED7 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00194EDD add esp, 0x04
    if (c.eax != 0) {  // 00194EE2 jz 0x00194EF1
        Push(c, c.esi);  // 00194EE4 push esi
        CallAt(c, 0x0011DB20, 0x00194EEA);  // 00194EE5 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00194EEA add esp, 0x04
        if (c.eax != 0) goto loc_00194EFB;  // 00194EEF jnz 0x00194EFB
    }
    c.eax = R32(c.esp + 0xCu);  // 00194EF1 mov eax, [esp+0x0C]
    W8(c.eax, uint8_t(0x0u));  // 00194EF5 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 00194EF8 pop esi
    c.ecx = Pop(c);  // 00194EF9 pop ecx
    return Ret(c);  // 00194EFA ret
loc_00194EFB:
    Push(c, 0x6A80EC39u);  // 00194EFB push 0x6A80EC39
    c.ecx = c.eax;  // 00194F00 mov ecx, eax
    CallAt(c, 0x0011DB70, 0x00194F07);  // 00194F02 call 0x0011DB70
    ua = c.eax;
    LoadSS(c, 0, R32(0x922EACu));  // 00194F09 movss xmm0, dword ptr [0x00922EAC]
    if (ua != 0) {  // 00194F11 jz 0x00194F17
        c.eax = R32(c.eax);  // 00194F13 mov eax, [eax]
        goto loc_00194F21;  // 00194F15 jmp 0x00194F21
    }
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 00194F17 movss [esp+0x04], xmm0
    c.eax = R32(c.esp + 0x4u);  // 00194F1D mov eax, [esp+0x04]
loc_00194F21:
    W32(c.esp + 0x4u, c.eax);  // 00194F21 mov [esp+0x04], eax
    LoadSS(c, 1, R32(c.esp + 0x4u));  // 00194F25 movss xmm1, dword ptr [esp+0x04]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 00194F2E lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 00194F32 jnp 0x00194F47
        c.eax = 0x1u;  // 00194F34 mov eax, 0x01
        ua = (c.eax & 0xFF);
        c.eax = R32(c.esp + 0xCu);  // 00194F3B mov eax, [esp+0x0C]
        SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 00194F3F setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00194F42 mov byte ptr [eax], cl
        c.esi = Pop(c);  // 00194F44 pop esi
        c.ecx = Pop(c);  // 00194F45 pop ecx
        return Ret(c);  // 00194F46 ret
    }
    c.eax = 0u;  // 00194F47 xor eax, eax
    ua = (c.eax & 0xFF);
    c.eax = R32(c.esp + 0xCu);  // 00194F4B mov eax, [esp+0x0C]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 00194F4F setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00194F52 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 00194F54 pop esi
    c.ecx = Pop(c);  // 00194F55 pop ecx
    return Ret(c);  // 00194F56 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(00194ED0) { decomp::exact::ScrField_IsFloatSet_00194ED0(ctx); }
namespace decomp::exact {
static void ScrField_IsIntSet_00195040(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 00195040 push esi
    c.esi = R32(c.esp + 0xCu);  // 00195041 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 00195045 push esi
    CallAt(c, R32(0x922214u), 0x0019504C);  // 00195046 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0019504C add esp, 0x04
    if (c.eax != 0) {  // 00195051 jz 0x00195060
        Push(c, c.esi);  // 00195053 push esi
        CallAt(c, 0x0011DB20, 0x00195059);  // 00195054 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00195059 add esp, 0x04
        if (c.eax != 0) goto loc_00195069;  // 0019505E jnz 0x00195069
    }
    c.eax = R32(c.esp + 0x8u);  // 00195060 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 00195064 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 00195067 pop esi
    return Ret(c);  // 00195068 ret
loc_00195069:
    Push(c, 0xD4133AF2u);  // 00195069 push 0xD4133AF2
    c.ecx = c.eax;  // 0019506E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x00195075);  // 00195070 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 00195077 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 0019507D jz 0x0019508E
        c.eax = R32(c.eax);  // 0019507F mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 00195083 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 00195087 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0019508A mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0019508C pop esi
        return Ret(c);  // 0019508D ret
    }
    c.eax = c.ecx;  // 0019508E mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 00195092 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 00195096 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00195099 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0019509B pop esi
    return Ret(c);  // 0019509C ret
}
}  // namespace decomp::exact
DECOMP_FUNC(00195040) { decomp::exact::ScrField_IsIntSet_00195040(ctx); }
namespace decomp::exact {
static void ScrField_InitByte_001950A0(X86Context& c) {
    Push(c, c.ecx);  // 001950A0 push ecx
    c.eax = R32(c.esp + 0x8u);  // 001950A1 mov eax, [esp+0x08]
    Push(c, c.esi);  // 001950A5 push esi
    Push(c, c.eax);  // 001950A6 push eax
    CallAt(c, 0x0011DB20, 0x001950AC);  // 001950A7 call 0x0011DB20
    c.esi = c.eax;  // 001950AC mov esi, eax
    c.esp = c.esp + 0x4u;  // 001950AE add esp, 0x04
    if (c.esi == 0) {  // 001950B3 jnz 0x001950BA
        c.esi = 0x922E94u;  // 001950B5 mov esi, 0x922E94
    }
    Push(c, 0xBE944753u);  // 001950BA push 0xBE944753
    c.ecx = c.esi;  // 001950BF mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001950C6);  // 001950C1 call 0x0011DB70
    if (c.eax == 0) {  // 001950C8 jnz 0x001950E5
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 001950CA mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x4u, uint8_t((c.ecx & 0xFF)));  // 001950D0 mov byte ptr [esp+0x04], cl
        c.edx = R32(c.esp + 0x4u);  // 001950D4 mov edx, [esp+0x04]
        Push(c, c.edx);  // 001950D8 push edx
        Push(c, 0xBE944753u);  // 001950D9 push 0xBE944753
        c.ecx = c.esi;  // 001950DE mov ecx, esi
        CallAt(c, 0x0011EA10, 0x001950E5);  // 001950E0 call 0x0011EA10
    }
    c.esi = Pop(c);  // 001950E5 pop esi
    c.ecx = Pop(c);  // 001950E6 pop ecx
    return Ret(c);  // 001950E7 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(001950A0) { decomp::exact::ScrField_InitByte_001950A0(ctx); }
namespace decomp::exact {
static void ScrField_InitInt_001951F0(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 001951F0 mov eax, [esp+0x04]
    Push(c, c.esi);  // 001951F4 push esi
    Push(c, c.eax);  // 001951F5 push eax
    CallAt(c, 0x0011DB20, 0x001951FB);  // 001951F6 call 0x0011DB20
    c.esi = c.eax;  // 001951FB mov esi, eax
    c.esp = c.esp + 0x4u;  // 001951FD add esp, 0x04
    if (c.esi == 0) {  // 00195202 jnz 0x00195209
        c.esi = 0x922E94u;  // 00195204 mov esi, 0x922E94
    }
    Push(c, 0x2861269Au);  // 00195209 push 0x2861269A
    c.ecx = c.esi;  // 0019520E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00195215);  // 00195210 call 0x0011DB70
    if (c.eax == 0) {  // 00195217 jnz 0x0019522B
        c.eax = R32(0x922EC0u);  // 00195219 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0019521E push eax
        Push(c, 0x2861269Au);  // 0019521F push 0x2861269A
        c.ecx = c.esi;  // 00195224 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0019522B);  // 00195226 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0019522B pop esi
    return Ret(c);  // 0019522C ret
}
}  // namespace decomp::exact
DECOMP_FUNC(001951F0) { decomp::exact::ScrField_InitInt_001951F0(ctx); }
namespace decomp::exact {
static void ScrField_IsIntSet_00195230(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 00195230 push esi
    c.esi = R32(c.esp + 0xCu);  // 00195231 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 00195235 push esi
    CallAt(c, R32(0x922214u), 0x0019523C);  // 00195236 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0019523C add esp, 0x04
    if (c.eax != 0) {  // 00195241 jz 0x00195250
        Push(c, c.esi);  // 00195243 push esi
        CallAt(c, 0x0011DB20, 0x00195249);  // 00195244 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00195249 add esp, 0x04
        if (c.eax != 0) goto loc_00195259;  // 0019524E jnz 0x00195259
    }
    c.eax = R32(c.esp + 0x8u);  // 00195250 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 00195254 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 00195257 pop esi
    return Ret(c);  // 00195258 ret
loc_00195259:
    Push(c, 0x2861269Au);  // 00195259 push 0x2861269A
    c.ecx = c.eax;  // 0019525E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x00195265);  // 00195260 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 00195267 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 0019526D jz 0x0019527E
        c.eax = R32(c.eax);  // 0019526F mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 00195273 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 00195277 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0019527A mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0019527C pop esi
        return Ret(c);  // 0019527D ret
    }
    c.eax = c.ecx;  // 0019527E mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 00195282 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 00195286 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00195289 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0019528B pop esi
    return Ret(c);  // 0019528C ret
}
}  // namespace decomp::exact
DECOMP_FUNC(00195230) { decomp::exact::ScrField_IsIntSet_00195230(ctx); }
DECOMP_FUNC(00197D00) { ScrField_IsFloatSet(ctx, 0x00197D00, 0x3DBA7DEA); }
DECOMP_FUNC(00197EF0) { ScrField_IsStringSet(ctx, 0x00197EF0, 0x7A6BF1DD); }
DECOMP_FUNC(00197F50) { ScrField_InitInt(ctx, 0x00197F50, 0x32292CF8, kUndefinedInt); }
DECOMP_FUNC(00198570) { ScrField_IsIntSet(ctx, 0x00198570, 0xEC070BE6, kUndefinedInt); }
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


namespace {
constexpr uint32_t kHeapSetCurrent = 0x00042CA0;
constexpr uint32_t kHeapMallocTagged = 0x00042C50;  // (tag, size) from the current heap
constexpr uint32_t kHeapFreeIn = 0x00042710;        // (heap, block)

}  // namespace

}  // namespace

// the memory context in ecx; the tag and the size on the stack (removed by the function)
namespace decomp::exact {
// MemContext_Alloc_r: size bytes (-1: 0x400) under a tag from the first of a memory context's heaps (count +0x8c,
// heaps +0x90) with room (each made current for the try), else from its children (count +0xc0, +0xc4) in turn; 0
// when none has room. The game counts its heaps in the size argument's slot
static void MemContext_Alloc_r(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 0028C0F0 push ecx
    Push(c, c.ebx);  // 0028C0F1 push ebx
    c.ebx = R32(c.esp + 0x10u);  // 0028C0F2 mov ebx, [esp+0x10]
    ua = c.ebx; ub = 0xFFFFFFFFu;
    Push(c, c.ebp);  // 0028C0F9 push ebp
    Push(c, c.esi);  // 0028C0FA push esi
    Push(c, c.edi);  // 0028C0FB push edi
    W32(c.esp + 0x10u, c.ecx);  // 0028C0FC mov [esp+0x10], ecx
    if (ua == ub) {  // 0028C100 jnz 0x0028C107
        c.ebx = 0x400u;  // 0028C102 mov ebx, 0x400
    }
    c.eax = R32(c.ecx + 0x8Cu);  // 0028C107 mov eax, [ecx+0x8C]
    ua = c.eax;
    W32(c.esp + 0x1Cu, 0x0u);  // 0028C10F mov dword ptr [esp+0x1C], 0x00
    if (int32_t(ua) <= 0) goto loc_0028C176;  // 0028C117 jle 0x0028C176
    c.ebp = c.ecx + 0x90u;  // 0028C119 lea ebp, [ecx+0x90]
loc_0028C120:
    c.eax = R32(c.ebp);  // 0028C120 mov eax, [ebp]
    c.edx = R32(c.eax + 0x488u);  // 0028C123 mov edx, [eax+0x488]
    c.ecx = R32(c.eax + 0x484u);  // 0028C129 mov ecx, [eax+0x484]
    c.esi = c.edx + c.ebx * 1;  // 0028C12F lea esi, [edx+ebx*1]
    if (c.esi >= c.ecx) goto loc_0028C15C;  // 0028C134 jnb 0x0028C15C
    ua = c.ecx; ub = c.edx;
    c.ecx = c.ecx - c.edx;  // 0028C136 sub ecx, edx
    if (ua == ub) goto loc_0028C15C;  // 0028C138 jz 0x0028C15C
    Push(c, c.eax);  // 0028C13A push eax
    CallAt(c, 0x00042CA0, 0x0028C140);  // 0028C13B call 0x00042CA0
    c.edi = c.eax;  // 0028C140 mov edi, eax
    c.eax = R32(c.esp + 0x1Cu);  // 0028C142 mov eax, [esp+0x1C]
    Push(c, c.ebx);  // 0028C146 push ebx
    Push(c, c.eax);  // 0028C147 push eax
    CallAt(c, 0x00042C50, 0x0028C14D);  // 0028C148 call 0x00042C50
    Push(c, c.edi);  // 0028C14D push edi
    c.esi = c.eax;  // 0028C14E mov esi, eax
    CallAt(c, 0x00042CA0, 0x0028C155);  // 0028C150 call 0x00042CA0
    c.esp = c.esp + 0x10u;  // 0028C155 add esp, 0x10
    if (c.esi != 0) goto loc_0028C1B5;  // 0028C15A jnz 0x0028C1B5
loc_0028C15C:
    c.eax = R32(c.esp + 0x1Cu);  // 0028C15C mov eax, [esp+0x1C]
    c.ecx = R32(c.esp + 0x10u);  // 0028C160 mov ecx, [esp+0x10]
    c.edx = R32(c.ecx + 0x8Cu);  // 0028C164 mov edx, [ecx+0x8C]
    c.eax = c.eax + 1u;  // 0028C16A inc eax
    c.ebp = c.ebp + 0x4u;  // 0028C16B add ebp, 0x04
    ua = c.eax; ub = c.edx;
    W32(c.esp + 0x1Cu, c.eax);  // 0028C170 mov [esp+0x1C], eax
    if (int32_t(ua) < int32_t(ub)) goto loc_0028C120;  // 0028C174 jl 0x0028C120
loc_0028C176:
    c.eax = R32(c.ecx + 0xC0u);  // 0028C176 mov eax, [ecx+0xC0]
    c.edi = 0u;  // 0028C17C xor edi, edi
    if (int32_t(c.eax) <= 0) goto loc_0028C1AB;  // 0028C180 jle 0x0028C1AB
    c.esi = c.ecx + 0xC4u;  // 0028C182 lea esi, [ecx+0xC4]
loc_0028C188:
    c.edx = R32(c.esp + 0x18u);  // 0028C188 mov edx, [esp+0x18]
    c.ecx = R32(c.esi);  // 0028C18C mov ecx, [esi]
    Push(c, c.ebx);  // 0028C18E push ebx
    Push(c, c.edx);  // 0028C18F push edx
    CallAt(c, 0x0028C0F0, 0x0028C195);  // 0028C190 call 0x0028C0F0
    if (c.eax != 0) goto loc_0028C1AD;  // 0028C197 jnz 0x0028C1AD
    c.eax = R32(c.esp + 0x10u);  // 0028C199 mov eax, [esp+0x10]
    c.ecx = R32(c.eax + 0xC0u);  // 0028C19D mov ecx, [eax+0xC0]
    c.edi = c.edi + 1u;  // 0028C1A3 inc edi
    c.esi = c.esi + 0x4u;  // 0028C1A4 add esi, 0x04
    if (int32_t(c.edi) < int32_t(c.ecx)) goto loc_0028C188;  // 0028C1A9 jl 0x0028C188
loc_0028C1AB:
    c.eax = 0u;  // 0028C1AB xor eax, eax
loc_0028C1AD:
    c.edi = Pop(c);  // 0028C1AD pop edi
    c.esi = Pop(c);  // 0028C1AE pop esi
    c.ebp = Pop(c);  // 0028C1AF pop ebp
    c.ebx = Pop(c);  // 0028C1B0 pop ebx
    c.ecx = Pop(c);  // 0028C1B1 pop ecx
    return Ret(c, 0x8);  // 0028C1B2 ret 0x08
loc_0028C1B5:
    c.edi = Pop(c);  // 0028C1B5 pop edi
    c.eax = c.esi;  // 0028C1B6 mov eax, esi
    c.esi = Pop(c);  // 0028C1B8 pop esi
    c.ebp = Pop(c);  // 0028C1B9 pop ebp
    c.ebx = Pop(c);  // 0028C1BA pop ebx
    c.ecx = Pop(c);  // 0028C1BB pop ecx
    return Ret(c, 0x8);  // 0028C1BC ret 0x08
}
}  // namespace decomp::exact
DECOMP_FUNC(0028C0F0) { decomp::exact::MemContext_Alloc_r(ctx); }

// the memory context in ecx, the block on the stack (removed by the function)
namespace decomp::exact {
// MemContext_Free_r: a block freed into the memory context's heap that holds it, else asked of each child in turn;
// al 1 when freed (or the block is 0), else 0
static void MemContext_Free_r(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebx);  // 0028BFC0 push ebx
    Push(c, c.ebp);  // 0028BFC1 push ebp
    c.ebp = R32(c.esp + 0xCu);  // 0028BFC2 mov ebp, [esp+0x0C]
    ua = c.ebp;
    c.ebx = c.ecx;  // 0028BFC8 mov ebx, ecx
    if (ua == 0) {  // 0028BFCA jnz 0x0028BFD3
        c.ebp = Pop(c);  // 0028BFCC pop ebp
        SetLow8(c.eax, 0x1u);  // 0028BFCD mov al, 0x01
        c.ebx = Pop(c);  // 0028BFCF pop ebx
        return Ret(c, 0x4);  // 0028BFD0 ret 0x04
    }
    Push(c, c.esi);  // 0028BFD3 push esi
    c.esi = R32(c.ebx + 0x8Cu);  // 0028BFD4 mov esi, [ebx+0x8C]
    c.ecx = 0u;  // 0028BFDA xor ecx, ecx
    ua = c.esi;
    Push(c, c.edi);  // 0028BFDE push edi
    if (int32_t(ua) <= 0) goto loc_0028C005;  // 0028BFDF jle 0x0028C005
    c.edx = c.ebx + 0x90u;  // 0028BFE1 lea edx, [ebx+0x90]
loc_0028BFE7:
    c.eax = R32(c.edx);  // 0028BFE7 mov eax, [edx]
    if (c.eax == 0) goto loc_0028BFFD;  // 0028BFEB jz 0x0028BFFD
    if (c.ebp < R32(c.eax + 0x474u)) goto loc_0028BFFD;  // 0028BFF3 jb 0x0028BFFD
    if (c.ebp < R32(c.eax + 0x478u)) goto loc_0028C03A;  // 0028BFFB jb 0x0028C03A
loc_0028BFFD:
    c.ecx = c.ecx + 1u;  // 0028BFFD inc ecx
    c.edx = c.edx + 0x4u;  // 0028BFFE add edx, 0x04
    if (int32_t(c.ecx) < int32_t(c.esi)) goto loc_0028BFE7;  // 0028C003 jl 0x0028BFE7
loc_0028C005:
    c.eax = R32(c.ebx + 0xC0u);  // 0028C005 mov eax, [ebx+0xC0]
    c.esi = 0u;  // 0028C00B xor esi, esi
    if (int32_t(c.eax) <= 0) goto loc_0028C031;  // 0028C00F jle 0x0028C031
    c.edi = c.ebx + 0xC4u;  // 0028C011 lea edi, [ebx+0xC4]
loc_0028C017:
    c.ecx = R32(c.edi);  // 0028C017 mov ecx, [edi]
    Push(c, c.ebp);  // 0028C019 push ebp
    CallAt(c, 0x0028BFC0, 0x0028C01F);  // 0028C01A call 0x0028BFC0
    if ((c.eax & 0xFF) != 0) goto loc_0028C044;  // 0028C021 jnz 0x0028C044
    c.eax = R32(c.ebx + 0xC0u);  // 0028C023 mov eax, [ebx+0xC0]
    c.esi = c.esi + 1u;  // 0028C029 inc esi
    c.edi = c.edi + 0x4u;  // 0028C02A add edi, 0x04
    if (int32_t(c.esi) < int32_t(c.eax)) goto loc_0028C017;  // 0028C02F jl 0x0028C017
loc_0028C031:
    c.edi = Pop(c);  // 0028C031 pop edi
    c.esi = Pop(c);  // 0028C032 pop esi
    c.ebp = Pop(c);  // 0028C033 pop ebp
    SetLow8(c.eax, 0u);  // 0028C034 xor al, al
    c.ebx = Pop(c);  // 0028C036 pop ebx
    return Ret(c, 0x4);  // 0028C037 ret 0x04
loc_0028C03A:
    Push(c, c.ebp);  // 0028C03A push ebp
    Push(c, c.eax);  // 0028C03B push eax
    CallAt(c, 0x00042710, 0x0028C041);  // 0028C03C call 0x00042710
    c.esp = c.esp + 0x8u;  // 0028C041 add esp, 0x08
loc_0028C044:
    c.edi = Pop(c);  // 0028C044 pop edi
    c.esi = Pop(c);  // 0028C045 pop esi
    c.ebp = Pop(c);  // 0028C046 pop ebp
    SetLow8(c.eax, 0x1u);  // 0028C047 mov al, 0x01
    c.ebx = Pop(c);  // 0028C049 pop ebx
    return Ret(c, 0x4);  // 0028C04A ret 0x04
}
}  // namespace decomp::exact
DECOMP_FUNC(0028BFC0) { decomp::exact::MemContext_Free_r(ctx); }

using decomp::Arg;

namespace decomp {

}  // namespace

// ---- from stream_misc.cpp ----
// The streaming system's smaller pieces: loaders of a zone's sprite groups, skeletons, animations, meshes, textures
// and fonts (each made in its zone), anim trees, decal groups, tree nodes and path data relocated, model parts
// resolved, a zone's records relocated and turned back into offsets, a stream memory context's free blocks, a fixed
// string's base name, a sound bank slot's copy, and zone ids given by name.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
namespace decomp {


}  // namespace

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

}  // namespace
}  // namespace
DECOMP_FUNC(002AE1B0) { decomp::Spg_GetRandomVariant(ctx); }
// ---- from a1_r26.cpp ----
// Agent 1, round 26: small front end functions (0x30BE60-0x338960): menu and dialog callbacks, save and profile
// storage checks, bonus image loaders, UI text, picture and HUD element methods, pause screen unpausing and the
// launch loading screen.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0) where
// it names them; the others are named from what the code does. The code is rebuilt from the game's own code.
//
// Written instruction for instruction from drafts of tools/decomp/draft.py (each line has the instruction it comes
// from): every register the game's code sets is set the same way, pushes land where the game's do, calls are made
// with the game's return addresses, and the branches are the game's. Methods take their object in ecx (thiscall)
// unless a comment says otherwise; menu objects hang off the screens at [0x95F8F8]+4 (+0x3C, +0x40) and
// [0x95F8FC]+4 (+0x1C), and the dialog manager is [0x95F900].
//
namespace decomp {
namespace {
using namespace regs;
}  // namespace

// ProfileDlg_ConfirmReboot (00312580): records whether the dialog state is 4 and runs the "reboot" command
void ProfileDlg_ConfirmReboot(X86Context& c) {
    c.eax = R32(0x95F8FCu);  // 00312580 mov eax, [0x0095F8FC]
    c.ecx = R32(c.eax + 0x4u);  // 00312585 mov ecx, [eax+0x04]
    c.edx = R32(c.ecx + 0x1Cu);  // 00312588 mov edx, [ecx+0x1C]
    SetLow8(c.eax, (R32(c.edx + 0x48u) == 0x4u) ? 1u : 0u);  // 0031258F setz al
    W8(0x95EE08u, uint8_t((c.eax & 0xFF)));  // 00312592 mov byte ptr [0x0095EE08], al
    c.eax = 0x82C894u;  // 00312597 mov eax, 0x82C894
    CallAt(c, 0x002B1EB0, 0x003125A1);  // 0031259C call 0x002B1EB0
    SetLow8(c.eax, 0x1u);  // 003125A1 mov al, 0x01
    return Ret(c);  // 003125A3 ret
}
}  // namespace
DECOMP_FUNC(00312580) { decomp::ProfileDlg_ConfirmReboot(ctx); }

// ---- from a1_r27.cpp ----
// Agent 1, round 27: small functions from 0x2F4550 to 0x302210: the game interface entries the tables at
// [0x95F49C] and 0x8D20EC..0x8D2170 point at (setters of globals, script field accessors, empty and constant entries),
// checkpoint values, HUD message and meter calls, script waits and threads, objectives, turrets, teams, hints,
// weapon slots and ammo, actor angles, and the load command.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0) where
// it names them; the others are named from what the code does. The code is rebuilt from the game's own code.
//
// Written instruction for instruction from drafts of tools/decomp/draft.py (each line has the instruction it comes
// from): every register the game's code sets is set the same way, pushes land where the game's do, calls are made
// with the game's return addresses, and the branches are the game's. Entity handles hold the entity's index in the
// low 12 bits (below 0x540) and the slot's serial above, checked against the table at 0x97a968 (entity, serial).
// Script strings hold a pointer to their rep, whose text starts at +6.
//
namespace decomp {
namespace {
using namespace regs;
}  // namespace

// ScrWaitInt_Construct (002F63D0): constructs an int wait (vtable 0x831808, state 2, value)
void ScrWaitInt_Construct(X86Context& c) {
    c.ecx = 0u;  // 002F63D0 xor ecx, ecx
    W32(c.eax + 0x4u, c.ecx);  // 002F63D2 mov [eax+0x04], ecx
    W32(c.eax + 0x8u, c.ecx);  // 002F63D5 mov [eax+0x08], ecx
    W8(c.eax + 0xCu, uint8_t((c.ecx & 0xFF)));  // 002F63D8 mov byte ptr [eax+0x0C], cl
    c.ecx = R32(c.esp + 0x4u);  // 002F63DB mov ecx, [esp+0x04]
    W32(c.eax + 0x10u, 0x2u);  // 002F63DF mov dword ptr [eax+0x10], 0x02
    W32(c.eax, 0x831808u);  // 002F63E6 mov dword ptr [eax], 0x831808
    W32(c.eax + 0x14u, c.ecx);  // 002F63EC mov [eax+0x14], ecx
    return Ret(c, 0x4);  // 002F63EF ret 0x04
}

// ScrWaitFloat_Construct (002F6430): constructs a float wait (vtable 0x831824, state 2, xmm0 value)
void ScrWaitFloat_Construct(X86Context& c) {
    c.ecx = 0u;  // 002F6430 xor ecx, ecx
    W32(c.eax + 0x4u, c.ecx);  // 002F6432 mov [eax+0x04], ecx
    W32(c.eax + 0x8u, c.ecx);  // 002F6435 mov [eax+0x08], ecx
    W8(c.eax + 0xCu, uint8_t((c.ecx & 0xFF)));  // 002F6438 mov byte ptr [eax+0x0C], cl
    W32(c.eax + 0x10u, 0x2u);  // 002F643B mov dword ptr [eax+0x10], 0x02
    W32(c.eax, 0x831824u);  // 002F6442 mov dword ptr [eax], 0x831824
    W32(c.eax + 0x14u, c.xmm[0].u[0]);  // 002F6448 movss [eax+0x14], xmm0
    return Ret(c);  // 002F644D ret
}

// ScrList_AppendNode (002F6550): links a node at the list's tail and raises its count
void ScrList_AppendNode(X86Context& c) {
    c.edx = c.eax + 0x8u;  // 002F6550 lea edx, [eax+0x08]
    W32(c.ecx, c.edx);  // 002F6553 mov [ecx], edx
    c.edx = R32(c.eax + 0xCu);  // 002F6555 mov edx, [eax+0x0C]
    W32(c.ecx + 0x4u, c.edx);  // 002F6558 mov [ecx+0x04], edx
    W32(c.edx, c.ecx);  // 002F655B mov [edx], ecx
    W32(c.eax + 0xCu, c.ecx);  // 002F655D mov [eax+0x0C], ecx
    W32(c.eax, R32(c.eax) + 1u);  // 002F6560 inc [eax]
    return Ret(c);  // 002F6562 ret
}
}  // namespace
DECOMP_FUNC(002F63D0) { decomp::ScrWaitInt_Construct(ctx); }
DECOMP_FUNC(002F6430) { decomp::ScrWaitFloat_Construct(ctx); }
DECOMP_FUNC(002F6550) { decomp::ScrList_AppendNode(ctx); }

// ---- from a1_r32.cpp ----
// Agent 1, round 32: small functions from 0x140090 to 0x15FEF0, more of the first missions' script code: script
// field slot getters and setters, vehicle set ups (the class name, health by skill, functor threads), script thread
// starts, and small callbacks that find an entity by name or forward undefined values to a callee.
// Named from what the code does.
//
// Written instruction for instruction from drafts of tools/decomp/draft.py (each line has the instruction it comes
// from): every register the game's code sets is set the same way, pushes land where the game's do, calls are made
// with the game's return addresses, and the branches are the game's. Calls through the script interface (the
// function pointers at 0x922150..0x922F00) are indirect calls, as in the game.
//
namespace decomp {
namespace {
using namespace regs;
}  // namespace

// Mission_SetKeyCall151370 (00156A60): sets key 0xD952B5CF of the entity's script table to the argument and calls 0x151370
void Mission_SetKeyCall151370(X86Context& c) {
    Push(c, c.esi);  // 00156A60 push esi
    Push(c, c.edi);  // 00156A61 push edi
    c.edi = R32(c.esp + 0xCu);  // 00156A62 mov edi, [esp+0x0C]
    Push(c, c.edi);  // 00156A66 push edi
    CallAt(c, 0x0011DB20, 0x00156A6C);  // 00156A67 call 0x0011DB20
    c.esi = c.eax;  // 00156A6C mov esi, eax
    c.esp = c.esp + 0x4u;  // 00156A6E add esp, 0x04
    if (c.esi == 0) {  // 00156A73 jnz 0x00156A7A
        c.esi = 0x922E94u;  // 00156A75 mov esi, 0x922E94
    }
    Push(c, 0xD952B5CFu);  // 00156A7A push 0xD952B5CF
    c.ecx = c.esi;  // 00156A7F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00156A86);  // 00156A81 call 0x0011DB70
    if (c.eax == 0) {  // 00156A88 jnz 0x00156A9F
        W32(c.esp + 0xCu, c.eax);  // 00156A8A mov [esp+0x0C], eax
        c.eax = c.esp + 0xCu;  // 00156A8E lea eax, [esp+0x0C]
        Push(c, c.eax);  // 00156A92 push eax
        Push(c, 0xD952B5CFu);  // 00156A93 push 0xD952B5CF
        c.ecx = c.esi;  // 00156A98 mov ecx, esi
        CallAt(c, 0x00458E10, 0x00156A9F);  // 00156A9A call 0x00458E10
    }
    c.edx = R32(c.esp + 0x10u);  // 00156A9F mov edx, [esp+0x10]
    c.ecx = R32(c.esp + 0x14u);  // 00156AA3 mov ecx, [esp+0x14]
    Push(c, c.edx);  // 00156AA7 push edx
    W32(c.eax, c.ecx);  // 00156AA8 mov [eax], ecx
    Push(c, c.ecx);  // 00156AAA push ecx
    c.eax = c.esp;  // 00156AAB mov eax, esp
    W32(c.eax, c.edi);  // 00156AAD mov [eax], edi
    CallAt(c, 0x00151370, 0x00156AB4);  // 00156AAF call 0x00151370
    c.esp = c.esp + 0x8u;  // 00156AB4 add esp, 0x08
    c.edi = Pop(c);  // 00156AB7 pop edi
    c.esi = Pop(c);  // 00156AB8 pop esi
    return Ret(c);  // 00156AB9 ret
}

// Mission_Call1529C0_Undef (00159CC0): calls 0x1529C0 with the undefined int twice and the flag 1
void Mission_Call1529C0_Undef(X86Context& c) {
    c.eax = R32(0x922EC0u);  // 00159CC0 mov eax, [0x00922EC0]
    c.ecx = c.eax;  // 00159CC5 mov ecx, eax
    Push(c, c.ecx);  // 00159CC7 push ecx
    c.edx = c.esp;  // 00159CC8 mov edx, esp
    Push(c, c.ecx);  // 00159CCA push ecx
    Push(c, c.eax);  // 00159CCB push eax
    Push(c, c.ecx);  // 00159CCC push ecx
    c.ecx = R32(c.esp + 0x14u);  // 00159CCD mov ecx, [esp+0x14]
    c.eax = c.esp;  // 00159CD1 mov eax, esp
    W8(c.edx, uint8_t(0x1u));  // 00159CD3 mov byte ptr [edx], 0x01
    W32(c.eax, c.ecx);  // 00159CD6 mov [eax], ecx
    CallAt(c, 0x001529C0, 0x00159CDD);  // 00159CD8 call 0x001529C0
    c.esp = c.esp + 0x10u;  // 00159CDD add esp, 0x10
    return Ret(c);  // 00159CE0 ret
}

// Mission_Call157B40 (00159D30): calls 0x157B40 with its argument and the undefined handle (0x922EBC)
void Mission_Call157B40(X86Context& c) {
    c.eax = R32(0x922EBCu);  // 00159D30 mov eax, [0x00922EBC]
    c.ecx = R32(c.esp + 0x4u);  // 00159D35 mov ecx, [esp+0x04]
    Push(c, c.eax);  // 00159D39 push eax
    Push(c, c.ecx);  // 00159D3A push ecx
    CallAt(c, 0x00157B40, 0x00159D40);  // 00159D3B call 0x00157B40
    c.esp = c.esp + 0x8u;  // 00159D40 add esp, 0x08
    return Ret(c);  // 00159D43 ret
}

// Mission_StartThread15BDE0_D (0015FEA0): starts 0x15BDE0 as a thread (0x17B0C0) with its arguments
void Mission_StartThread15BDE0_D(X86Context& c) {
    c.eax = c.esp + 0x24u;  // 0015FEA0 lea eax, [esp+0x24]
    Push(c, c.eax);  // 0015FEA4 push eax
    c.ecx = c.esp + 0x24u;  // 0015FEA5 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0015FEA9 push ecx
    c.edx = c.esp + 0x24u;  // 0015FEAA lea edx, [esp+0x24]
    Push(c, c.edx);  // 0015FEAE push edx
    c.eax = c.esp + 0x24u;  // 0015FEAF lea eax, [esp+0x24]
    Push(c, c.eax);  // 0015FEB3 push eax
    c.ecx = c.esp + 0x24u;  // 0015FEB4 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0015FEB8 push ecx
    c.edx = c.esp + 0x24u;  // 0015FEB9 lea edx, [esp+0x24]
    Push(c, c.edx);  // 0015FEBD push edx
    c.edx = R32(c.esp + 0x1Cu);  // 0015FEBE mov edx, [esp+0x1C]
    c.eax = c.esp + 0x24u;  // 0015FEC2 lea eax, [esp+0x24]
    Push(c, c.eax);  // 0015FEC6 push eax
    c.ecx = c.esp + 0x24u;  // 0015FEC7 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0015FECB push ecx
    Push(c, c.ecx);  // 0015FECC push ecx
    c.eax = c.esp;  // 0015FECD mov eax, esp
    Push(c, 0x15BDE0u);  // 0015FECF push 0x15BDE0
    Push(c, 0x0u);  // 0015FED4 push 0x00
    Push(c, 0x0u);  // 0015FED6 push 0x00
    Push(c, 0x0u);  // 0015FED8 push 0x00
    Push(c, 0x0u);  // 0015FEDA push 0x00
    W32(c.eax, c.edx);  // 0015FEDC mov [eax], edx
    CallAt(c, 0x0017B0C0, 0x0015FEE3);  // 0015FEDE call 0x0017B0C0
    c.esp = c.esp + 0x38u;  // 0015FEE3 add esp, 0x38
    return Ret(c);  // 0015FEE6 ret
}
}  // namespace
DECOMP_FUNC(00156A60) { decomp::Mission_SetKeyCall151370(ctx); }
DECOMP_FUNC(00159CC0) { decomp::Mission_Call1529C0_Undef(ctx); }
DECOMP_FUNC(00159D30) { decomp::Mission_Call157B40(ctx); }
DECOMP_FUNC(0015FEA0) { decomp::Mission_StartThread15BDE0_D(ctx); }

// ---- from a1_r33.cpp ----
// Agent 1, round 33: small functions from 0x160010 to 0x17A440, more of the first missions' script code: calls
// that fill a callee's missing arguments with the undefined values (0x922EA4..0x922EC0) or the level's values,
// effect origins ("script_origin" named "_fx_creation"), vehicle set ups, level checks and thread starts, and the
// script functor's constructor and run.
// Named from what the code does; a wrapper is named after the callee it fills in for.
//
// Written instruction for instruction from drafts of tools/decomp/draft.py (each line has the instruction it comes
// from): every register the game's code sets is set the same way, pushes land where the game's do, calls are made
// with the game's return addresses, and the branches are the game's. Calls through the script interface (the
// function pointers at 0x922150..0x922F00) are indirect calls, as in the game.
//
namespace decomp {
namespace {
using namespace regs;
}  // namespace

// Call174D40_Args_175460 (00175460): calls 0x174D40 with its arguments and the undefined float
void Call174D40_Args_175460(X86Context& c) {
    c.esp = c.esp - 0x8u;  // 00175460 sub esp, 0x08
    LoadSS(c, 0, R32(0x922EACu));  // 00175463 movss xmm0, dword ptr [0x00922EAC]
    c.edx = R32(c.esp + 0x20u);  // 0017546B mov edx, [esp+0x20]
    W32(c.esp, c.xmm[0].u[0]);  // 0017546F movss [esp], xmm0
    c.eax = R32(c.esp);  // 00175474 mov eax, [esp]
    Push(c, c.eax);  // 00175477 push eax
    c.eax = R32(c.esp + 0x20u);  // 00175478 mov eax, [esp+0x20]
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 0017547C movss [esp+0x08], xmm0
    c.ecx = R32(c.esp + 0x8u);  // 00175482 mov ecx, [esp+0x08]
    Push(c, c.ecx);  // 00175486 push ecx
    c.ecx = R32(c.esp + 0x20u);  // 00175487 mov ecx, [esp+0x20]
    Push(c, c.edx);  // 0017548B push edx
    c.edx = R32(c.esp + 0x20u);  // 0017548C mov edx, [esp+0x20]
    Push(c, c.eax);  // 00175490 push eax
    Push(c, c.ecx);  // 00175491 push ecx
    Push(c, c.edx);  // 00175492 push edx
    c.edx = R32(c.esp + 0x24u);  // 00175493 mov edx, [esp+0x24]
    Push(c, c.ecx);  // 00175497 push ecx
    c.ecx = R32(c.esp + 0x2Cu);  // 00175498 mov ecx, [esp+0x2C]
    c.eax = c.esp;  // 0017549C mov eax, esp
    W32(c.eax, c.ecx);  // 0017549E mov [eax], ecx
    Push(c, c.ecx);  // 001754A0 push ecx
    c.eax = c.esp;  // 001754A1 mov eax, esp
    W32(c.eax, c.edx);  // 001754A3 mov [eax], edx
    CallAt(c, 0x00174D40, 0x001754AA);  // 001754A5 call 0x00174D40
    c.esp = c.esp + 0x28u;  // 001754AA add esp, 0x28
    return Ret(c);  // 001754AD ret
}

// ScrFunctor_Construct (0017A3C0): builds a script functor (vtable 0x824440): the function, two words, a script value and a vector
void ScrFunctor_Construct(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0017A3C0 push 0xFFFFFFFF
    Push(c, 0x36F4F8u);  // 0017A3C2 push 0x36F4F8
    c.eax = R32(c.fs_base);  // 0017A3C7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0017A3CD push eax
    W32(c.fs_base, c.esp);  // 0017A3CE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0017A3D5 push ecx
    Push(c, c.esi);  // 0017A3D6 push esi
    c.esi = c.ecx;  // 0017A3D7 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 0017A3D9 mov [esp+0x04], esi
    c.eax = R32(c.esp + 0x18u);  // 0017A3DD mov eax, [esp+0x18]
    c.ecx = R32(c.esp + 0x1Cu);  // 0017A3E1 mov ecx, [esp+0x1C]
    W32(c.esi + 0x4u, c.eax);  // 0017A3E5 mov [esi+0x04], eax
    c.eax = R32(c.esp + 0x20u);  // 0017A3E8 mov eax, [esp+0x20]
    W32(c.esi, 0x824440u);  // 0017A3EC mov dword ptr [esi], 0x824440
    c.edx = R32(c.ecx);  // 0017A3F2 mov edx, [ecx]
    W32(c.esi + 0x8u, c.edx);  // 0017A3F4 mov [esi+0x08], edx
    c.ecx = R32(c.eax);  // 0017A3F7 mov ecx, [eax]
    c.edx = R32(c.esp + 0x24u);  // 0017A3F9 mov edx, [esp+0x24]
    W32(c.esi + 0xCu, c.ecx);  // 0017A3FD mov [esi+0x0C], ecx
    Push(c, c.edx);  // 0017A400 push edx
    c.ecx = c.esi + 0x10u;  // 0017A401 lea ecx, [esi+0x10]
    W32(c.esp + 0x14u, 0x0u);  // 0017A404 mov dword ptr [esp+0x14], 0x00
    CallAt(c, 0x0011D5E0, 0x0017A411);  // 0017A40C call 0x0011D5E0
    c.ecx = R32(c.esp + 0x28u);  // 0017A411 mov ecx, [esp+0x28]
    c.edx = R32(c.ecx);  // 0017A415 mov edx, [ecx]
    c.eax = c.esi + 0x14u;  // 0017A417 lea eax, [esi+0x14]
    W32(c.eax, c.edx);  // 0017A41A mov [eax], edx
    c.edx = R32(c.ecx + 0x4u);  // 0017A41C mov edx, [ecx+0x04]
    W32(c.eax + 0x4u, c.edx);  // 0017A41F mov [eax+0x04], edx
    c.ecx = R32(c.ecx + 0x8u);  // 0017A422 mov ecx, [ecx+0x08]
    W32(c.eax + 0x8u, c.ecx);  // 0017A425 mov [eax+0x08], ecx
    c.ecx = R32(c.esp + 0x8u);  // 0017A428 mov ecx, [esp+0x08]
    c.eax = c.esi;  // 0017A42C mov eax, esi
    c.esi = Pop(c);  // 0017A42E pop esi
    W32(c.fs_base, c.ecx);  // 0017A42F mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0017A436 add esp, 0x10
    return Ret(c, 0x14);  // 0017A439 ret 0x14
}

// ScrFunctor_Run (0017A440): calls the functor's function (+4) with its words (+8, +0xC), its script value (+0x10) and its vector (+0x14)
void ScrFunctor_Run(X86Context& c) {
    Push(c, c.ecx);  // 0017A440 push ecx
    Push(c, c.esi);  // 0017A441 push esi
    c.esi = c.ecx;  // 0017A442 mov esi, ecx
    c.esp = c.esp - 0xCu;  // 0017A444 sub esp, 0x0C
    c.eax = c.esi + 0x14u;  // 0017A447 lea eax, [esi+0x14]
    c.edx = R32(c.eax);  // 0017A44A mov edx, [eax]
    c.ecx = c.esp;  // 0017A44C mov ecx, esp
    W32(c.ecx, c.edx);  // 0017A44E mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 0017A450 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0017A453 mov eax, [eax+0x08]
    W32(c.ecx + 0x4u, c.edx);  // 0017A456 mov [ecx+0x04], edx
    Push(c, c.ecx);  // 0017A459 push ecx
    W32(c.ecx + 0x8u, c.eax);  // 0017A45A mov [ecx+0x08], eax
    c.edx = c.esi + 0x10u;  // 0017A45D lea edx, [esi+0x10]
    c.ecx = c.esp;  // 0017A460 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 0017A462 mov [esp+0x14], esp
    Push(c, c.edx);  // 0017A466 push edx
    CallAt(c, 0x0011D5E0, 0x0017A46C);  // 0017A467 call 0x0011D5E0
    Push(c, c.ecx);  // 0017A46C push ecx
    c.ecx = R32(c.esi + 0xCu);  // 0017A46D mov ecx, [esi+0x0C]
    c.eax = c.esp;  // 0017A470 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0017A472 mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 0017A476 mov [eax], ecx
    c.edx = R32(c.esi + 0x8u);  // 0017A478 mov edx, [esi+0x08]
    Push(c, c.ecx);  // 0017A47B push ecx
    c.eax = c.esp;  // 0017A47C mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0017A47E mov [esp+0x1C], esp
    W32(c.eax, c.edx);  // 0017A482 mov [eax], edx
    CallAt(c, R32(c.esi + 0x4u), 0x0017A487);  // 0017A484 call [esi+0x04]
    c.esp = c.esp + 0x18u;  // 0017A487 add esp, 0x18
    c.esi = Pop(c);  // 0017A48A pop esi
    c.ecx = Pop(c);  // 0017A48B pop ecx
    return Ret(c);  // 0017A48C ret
}
}  // namespace
DECOMP_FUNC(00175460) { decomp::Call174D40_Args_175460(ctx); }
DECOMP_FUNC(0017A3C0) { decomp::ScrFunctor_Construct(ctx); }
DECOMP_FUNC(0017A440) { decomp::ScrFunctor_Run(ctx); }

// ---- from a1_r34.cpp ----
// Agent 1, round 34: small functions from 0x17A550 to 0x17F490, the script runtime's containers: the script
// functors (each a vtable with a constructor that stores the function and its arguments, a run that calls the
// function with copies of them and a destructor that releases them), argument slot sets, script arrays' element
// access, the typed script tables' find-or-add and find-and-copy, and list node erases.
// Named from what the code does; a functor class is named after its vtable.
//
// Written instruction for instruction from drafts of tools/decomp/draft.py (each line has the instruction it comes
// from): every register the game's code sets is set the same way, pushes land where the game's do, calls are made
// with the game's return addresses, and the branches are the game's. Calls through the script interface (the
// function pointers at 0x922150..0x922F00) and through a functor's function pointer are indirect calls, as in the
// game.
//
namespace decomp {
namespace {
using namespace regs;

// st(i) of the x87 stack
inline double& ST(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }
// fstp dword [a]: st0 stored as a float and popped
inline void FstpF(X86Context& c, uint32_t a) {
    kernel::G<float>(a) = float(ST(c, 0));
    x87_pop(c);
}
}  // namespace

// ScrFunctor824458_Construct (0017A550): builds a script functor (vtable 0x824458): the function, two words, a vector and four more words
void ScrFunctor824458_Construct(X86Context& c) {
    c.edx = R32(c.esp + 0x8u);  // 0017A550 mov edx, [esp+0x08]
    c.eax = c.ecx;  // 0017A554 mov eax, ecx
    c.ecx = R32(c.esp + 0x4u);  // 0017A556 mov ecx, [esp+0x04]
    W32(c.eax + 0x4u, c.ecx);  // 0017A55A mov [eax+0x04], ecx
    W32(c.eax, 0x824458u);  // 0017A55D mov dword ptr [eax], 0x824458
    c.ecx = R32(c.edx);  // 0017A563 mov ecx, [edx]
    c.edx = R32(c.esp + 0xCu);  // 0017A565 mov edx, [esp+0x0C]
    W32(c.eax + 0x8u, c.ecx);  // 0017A569 mov [eax+0x08], ecx
    c.ecx = R32(c.edx);  // 0017A56C mov ecx, [edx]
    W32(c.eax + 0xCu, c.ecx);  // 0017A56E mov [eax+0x0C], ecx
    c.ecx = R32(c.esp + 0x10u);  // 0017A571 mov ecx, [esp+0x10]
    Push(c, c.esi);  // 0017A575 push esi
    c.esi = R32(c.ecx);  // 0017A576 mov esi, [ecx]
    c.edx = c.eax + 0x10u;  // 0017A578 lea edx, [eax+0x10]
    W32(c.edx, c.esi);  // 0017A57B mov [edx], esi
    c.esi = R32(c.ecx + 0x4u);  // 0017A57D mov esi, [ecx+0x04]
    W32(c.edx + 0x4u, c.esi);  // 0017A580 mov [edx+0x04], esi
    c.ecx = R32(c.ecx + 0x8u);  // 0017A583 mov ecx, [ecx+0x08]
    W32(c.edx + 0x8u, c.ecx);  // 0017A586 mov [edx+0x08], ecx
    c.edx = R32(c.esp + 0x18u);  // 0017A589 mov edx, [esp+0x18]
    c.ecx = R32(c.edx);  // 0017A58D mov ecx, [edx]
    c.edx = R32(c.esp + 0x1Cu);  // 0017A58F mov edx, [esp+0x1C]
    W32(c.eax + 0x1Cu, c.ecx);  // 0017A593 mov [eax+0x1C], ecx
    c.ecx = R32(c.edx);  // 0017A596 mov ecx, [edx]
    c.edx = R32(c.esp + 0x20u);  // 0017A598 mov edx, [esp+0x20]
    W32(c.eax + 0x20u, c.ecx);  // 0017A59C mov [eax+0x20], ecx
    c.ecx = R32(c.edx);  // 0017A59F mov ecx, [edx]
    c.edx = R32(c.esp + 0x24u);  // 0017A5A1 mov edx, [esp+0x24]
    W32(c.eax + 0x24u, c.ecx);  // 0017A5A5 mov [eax+0x24], ecx
    c.ecx = R32(c.edx);  // 0017A5A8 mov ecx, [edx]
    W32(c.eax + 0x28u, c.ecx);  // 0017A5AA mov [eax+0x28], ecx
    c.esi = Pop(c);  // 0017A5AD pop esi
    return Ret(c, 0x20);  // 0017A5AE ret 0x20
}

// ScrFunctor824458_Run (0017A5C0): calls the functor's function (+4) with its words (+8, +0xC), its vector (+0x10) and four more words (+0x1C..+0x28)
void ScrFunctor824458_Run(X86Context& c) {
    c.eax = R32(c.ecx + 0x28u);  // 0017A5C0 mov eax, [ecx+0x28]
    c.edx = R32(c.ecx + 0x24u);  // 0017A5C3 mov edx, [ecx+0x24]
    Push(c, c.esi);  // 0017A5C6 push esi
    Push(c, c.eax);  // 0017A5C7 push eax
    c.eax = R32(c.ecx + 0x20u);  // 0017A5C8 mov eax, [ecx+0x20]
    Push(c, c.edx);  // 0017A5CB push edx
    c.edx = R32(c.ecx + 0x1Cu);  // 0017A5CC mov edx, [ecx+0x1C]
    Push(c, c.eax);  // 0017A5CF push eax
    Push(c, c.edx);  // 0017A5D0 push edx
    c.eax = c.ecx + 0x10u;  // 0017A5D1 lea eax, [ecx+0x10]
    c.esi = R32(c.eax);  // 0017A5D4 mov esi, [eax]
    c.esp = c.esp - 0xCu;  // 0017A5D6 sub esp, 0x0C
    c.edx = c.esp;  // 0017A5D9 mov edx, esp
    W32(c.edx, c.esi);  // 0017A5DB mov [edx], esi
    c.esi = R32(c.eax + 0x4u);  // 0017A5DD mov esi, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0017A5E0 mov eax, [eax+0x08]
    W32(c.edx + 0x4u, c.esi);  // 0017A5E3 mov [edx+0x04], esi
    W32(c.edx + 0x8u, c.eax);  // 0017A5E6 mov [edx+0x08], eax
    c.edx = R32(c.ecx + 0xCu);  // 0017A5E9 mov edx, [ecx+0x0C]
    Push(c, c.edx);  // 0017A5EC push edx
    c.edx = R32(c.ecx + 0x8u);  // 0017A5ED mov edx, [ecx+0x08]
    Push(c, c.ecx);  // 0017A5F0 push ecx
    c.eax = c.esp;  // 0017A5F1 mov eax, esp
    W32(c.eax, c.edx);  // 0017A5F3 mov [eax], edx
    CallAt(c, R32(c.ecx + 0x4u), 0x0017A5F8);  // 0017A5F5 call [ecx+0x04]
    c.esp = c.esp + 0x24u;  // 0017A5F8 add esp, 0x24
    c.esi = Pop(c);  // 0017A5FB pop esi
    return Ret(c);  // 0017A5FC ret
}

// ScrFunctor3_Run (0017A600): calls the functor's function (+4) with its three words (+8, +0xC, +0x10)
void ScrFunctor3_Run(X86Context& c) {
    c.eax = R32(c.ecx + 0x10u);  // 0017A600 mov eax, [ecx+0x10]
    c.edx = R32(c.ecx + 0xCu);  // 0017A603 mov edx, [ecx+0x0C]
    Push(c, c.eax);  // 0017A606 push eax
    Push(c, c.edx);  // 0017A607 push edx
    c.edx = R32(c.ecx + 0x8u);  // 0017A608 mov edx, [ecx+0x08]
    Push(c, c.ecx);  // 0017A60B push ecx
    c.eax = c.esp;  // 0017A60C mov eax, esp
    W32(c.eax, c.edx);  // 0017A60E mov [eax], edx
    CallAt(c, R32(c.ecx + 0x4u), 0x0017A613);  // 0017A610 call [ecx+0x04]
    c.esp = c.esp + 0xCu;  // 0017A613 add esp, 0x0C
    return Ret(c);  // 0017A616 ret
}

// ScrFunctor5_Run (0017A720): calls the functor's function (+4) with its five words (+8..+0x18)
void ScrFunctor5_Run(X86Context& c) {
    c.eax = R32(c.ecx + 0x18u);  // 0017A720 mov eax, [ecx+0x18]
    c.edx = R32(c.ecx + 0x14u);  // 0017A723 mov edx, [ecx+0x14]
    Push(c, c.eax);  // 0017A726 push eax
    c.eax = R32(c.ecx + 0x10u);  // 0017A727 mov eax, [ecx+0x10]
    Push(c, c.edx);  // 0017A72A push edx
    c.edx = R32(c.ecx + 0xCu);  // 0017A72B mov edx, [ecx+0x0C]
    Push(c, c.eax);  // 0017A72E push eax
    Push(c, c.edx);  // 0017A72F push edx
    c.edx = R32(c.ecx + 0x8u);  // 0017A730 mov edx, [ecx+0x08]
    Push(c, c.ecx);  // 0017A733 push ecx
    c.eax = c.esp;  // 0017A734 mov eax, esp
    W32(c.eax, c.edx);  // 0017A736 mov [eax], edx
    CallAt(c, R32(c.ecx + 0x4u), 0x0017A73B);  // 0017A738 call [ecx+0x04]
    c.esp = c.esp + 0x14u;  // 0017A73B add esp, 0x14
    return Ret(c);  // 0017A73E ret
}

// ScrFunctor824494_Construct (0017A740): builds a script functor (vtable 0x824494): the function, a word, a vector, a script value (0x11D5E0) and a vector
void ScrFunctor824494_Construct(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0017A740 push 0xFFFFFFFF
    Push(c, 0x36F4F8u);  // 0017A742 push 0x36F4F8
    c.eax = R32(c.fs_base);  // 0017A747 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0017A74D push eax
    W32(c.fs_base, c.esp);  // 0017A74E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0017A755 push ecx
    Push(c, c.esi);  // 0017A756 push esi
    c.esi = c.ecx;  // 0017A757 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 0017A759 mov [esp+0x04], esi
    c.eax = R32(c.esp + 0x18u);  // 0017A75D mov eax, [esp+0x18]
    c.ecx = R32(c.esp + 0x1Cu);  // 0017A761 mov ecx, [esp+0x1C]
    W32(c.esi + 0x4u, c.eax);  // 0017A765 mov [esi+0x04], eax
    W32(c.esi, 0x824494u);  // 0017A768 mov dword ptr [esi], 0x824494
    c.edx = R32(c.ecx);  // 0017A76E mov edx, [ecx]
    c.ecx = R32(c.esp + 0x20u);  // 0017A770 mov ecx, [esp+0x20]
    W32(c.esi + 0x8u, c.edx);  // 0017A774 mov [esi+0x08], edx
    c.edx = R32(c.ecx);  // 0017A777 mov edx, [ecx]
    c.eax = c.esi + 0xCu;  // 0017A779 lea eax, [esi+0x0C]
    W32(c.eax, c.edx);  // 0017A77C mov [eax], edx
    c.edx = R32(c.ecx + 0x4u);  // 0017A77E mov edx, [ecx+0x04]
    W32(c.eax + 0x4u, c.edx);  // 0017A781 mov [eax+0x04], edx
    c.ecx = R32(c.ecx + 0x8u);  // 0017A784 mov ecx, [ecx+0x08]
    c.edx = R32(c.esp + 0x24u);  // 0017A787 mov edx, [esp+0x24]
    W32(c.eax + 0x8u, c.ecx);  // 0017A78B mov [eax+0x08], ecx
    Push(c, c.edx);  // 0017A78E push edx
    c.ecx = c.esi + 0x18u;  // 0017A78F lea ecx, [esi+0x18]
    W32(c.esp + 0x14u, 0x0u);  // 0017A792 mov dword ptr [esp+0x14], 0x00
    CallAt(c, 0x0011D5E0, 0x0017A79F);  // 0017A79A call 0x0011D5E0
    c.ecx = R32(c.esp + 0x28u);  // 0017A79F mov ecx, [esp+0x28]
    c.edx = R32(c.ecx);  // 0017A7A3 mov edx, [ecx]
    c.eax = c.esi + 0x1Cu;  // 0017A7A5 lea eax, [esi+0x1C]
    W32(c.eax, c.edx);  // 0017A7A8 mov [eax], edx
    c.edx = R32(c.ecx + 0x4u);  // 0017A7AA mov edx, [ecx+0x04]
    W32(c.eax + 0x4u, c.edx);  // 0017A7AD mov [eax+0x04], edx
    c.ecx = R32(c.ecx + 0x8u);  // 0017A7B0 mov ecx, [ecx+0x08]
    c.edx = R32(c.esp + 0x2Cu);  // 0017A7B3 mov edx, [esp+0x2C]
    W32(c.eax + 0x8u, c.ecx);  // 0017A7B7 mov [eax+0x08], ecx
    c.eax = R32(c.edx);  // 0017A7BA mov eax, [edx]
    c.ecx = R32(c.esp + 0x8u);  // 0017A7BC mov ecx, [esp+0x08]
    W32(c.esi + 0x28u, c.eax);  // 0017A7C0 mov [esi+0x28], eax
    c.eax = c.esi;  // 0017A7C3 mov eax, esi
    c.esi = Pop(c);  // 0017A7C5 pop esi
    W32(c.fs_base, c.ecx);  // 0017A7C6 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0017A7CD add esp, 0x10
    return Ret(c, 0x18);  // 0017A7D0 ret 0x18
}

// ScrFunctor824494_Run (0017A7E0): calls the functor's function (+4) with its word, vector, script value (copied, 0x11D5E0), vector and last word
void ScrFunctor824494_Run(X86Context& c) {
    Push(c, c.ecx);  // 0017A7E0 push ecx
    Push(c, c.esi);  // 0017A7E1 push esi
    c.esi = c.ecx;  // 0017A7E2 mov esi, ecx
    c.eax = R32(c.esi + 0x28u);  // 0017A7E4 mov eax, [esi+0x28]
    Push(c, c.eax);  // 0017A7E7 push eax
    c.esp = c.esp - 0xCu;  // 0017A7E8 sub esp, 0x0C
    c.ecx = c.esi + 0x1Cu;  // 0017A7EB lea ecx, [esi+0x1C]
    c.eax = R32(c.ecx);  // 0017A7EE mov eax, [ecx]
    c.edx = c.esp;  // 0017A7F0 mov edx, esp
    W32(c.edx, c.eax);  // 0017A7F2 mov [edx], eax
    c.eax = R32(c.ecx + 0x4u);  // 0017A7F4 mov eax, [ecx+0x04]
    c.ecx = R32(c.ecx + 0x8u);  // 0017A7F7 mov ecx, [ecx+0x08]
    W32(c.edx + 0x4u, c.eax);  // 0017A7FA mov [edx+0x04], eax
    Push(c, c.ecx);  // 0017A7FD push ecx
    W32(c.edx + 0x8u, c.ecx);  // 0017A7FE mov [edx+0x08], ecx
    c.edx = c.esi + 0x18u;  // 0017A801 lea edx, [esi+0x18]
    c.ecx = c.esp;  // 0017A804 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 0017A806 mov [esp+0x18], esp
    Push(c, c.edx);  // 0017A80A push edx
    CallAt(c, 0x0011D5E0, 0x0017A810);  // 0017A80B call 0x0011D5E0
    c.eax = c.esi + 0xCu;  // 0017A810 lea eax, [esi+0x0C]
    c.edx = R32(c.eax);  // 0017A813 mov edx, [eax]
    c.esp = c.esp - 0xCu;  // 0017A815 sub esp, 0x0C
    c.ecx = c.esp;  // 0017A818 mov ecx, esp
    W32(c.ecx, c.edx);  // 0017A81A mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 0017A81C mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0017A81F mov eax, [eax+0x08]
    W32(c.ecx + 0x4u, c.edx);  // 0017A822 mov [ecx+0x04], edx
    Push(c, c.ecx);  // 0017A825 push ecx
    W32(c.ecx + 0x8u, c.eax);  // 0017A826 mov [ecx+0x08], eax
    c.ecx = R32(c.esi + 0x8u);  // 0017A829 mov ecx, [esi+0x08]
    c.eax = c.esp;  // 0017A82C mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 0017A82E mov [esp+0x28], esp
    W32(c.eax, c.ecx);  // 0017A832 mov [eax], ecx
    CallAt(c, R32(c.esi + 0x4u), 0x0017A837);  // 0017A834 call [esi+0x04]
    c.esp = c.esp + 0x24u;  // 0017A837 add esp, 0x24
    c.esi = Pop(c);  // 0017A83A pop esi
    c.ecx = Pop(c);  // 0017A83B pop ecx
    return Ret(c);  // 0017A83C ret
}

// ScrFunctor8244B8_Construct (0017A870): builds a script functor (vtable 0x8244B8): the function, two words, a 0xE0-byte argument block (0x52BA50) and more
void ScrFunctor8244B8_Construct(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0017A870 push 0xFFFFFFFF
    Push(c, 0x36F3E3u);  // 0017A872 push 0x36F3E3
    c.eax = R32(c.fs_base);  // 0017A877 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0017A87D push eax
    W32(c.fs_base, c.esp);  // 0017A87E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0017A885 push ecx
    Push(c, c.esi);  // 0017A886 push esi
    c.esi = c.ecx;  // 0017A887 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 0017A889 mov [esp+0x04], esi
    c.eax = R32(c.esp + 0x18u);  // 0017A88D mov eax, [esp+0x18]
    c.ecx = R32(c.esp + 0x1Cu);  // 0017A891 mov ecx, [esp+0x1C]
    W32(c.esi + 0x4u, c.eax);  // 0017A895 mov [esi+0x04], eax
    c.eax = R32(c.esp + 0x20u);  // 0017A898 mov eax, [esp+0x20]
    W32(c.esi, 0x8244B8u);  // 0017A89C mov dword ptr [esi], 0x8244B8
    c.edx = R32(c.ecx);  // 0017A8A2 mov edx, [ecx]
    W32(c.esi + 0x8u, c.edx);  // 0017A8A4 mov [esi+0x08], edx
    c.ecx = R32(c.eax);  // 0017A8A7 mov ecx, [eax]
    c.edx = R32(c.esp + 0x24u);  // 0017A8A9 mov edx, [esp+0x24]
    W32(c.esi + 0xCu, c.ecx);  // 0017A8AD mov [esi+0x0C], ecx
    Push(c, c.edx);  // 0017A8B0 push edx
    c.ecx = c.esi + 0x10u;  // 0017A8B1 lea ecx, [esi+0x10]
    W32(c.esp + 0x14u, 0x0u);  // 0017A8B4 mov dword ptr [esp+0x14], 0x00
    CallAt(c, 0x0052BA50, 0x0017A8C1);  // 0017A8BC call 0x0052BA50
    c.eax = R32(c.esp + 0x28u);  // 0017A8C1 mov eax, [esp+0x28]
    c.ecx = R32(c.eax);  // 0017A8C5 mov ecx, [eax]
    c.edx = R32(c.esp + 0x2Cu);  // 0017A8C7 mov edx, [esp+0x2C]
    W32(c.esi + 0xF0u, c.ecx);  // 0017A8CB mov [esi+0xF0], ecx
    Push(c, c.edx);  // 0017A8D1 push edx
    c.ecx = c.esi + 0xF4u;  // 0017A8D2 lea ecx, [esi+0xF4]
    W8(c.esp + 0x14u, uint8_t(0x1u));  // 0017A8D8 mov byte ptr [esp+0x14], 0x01
    CallAt(c, 0x0011D5E0, 0x0017A8E2);  // 0017A8DD call 0x0011D5E0
    c.ecx = R32(c.esp + 0x8u);  // 0017A8E2 mov ecx, [esp+0x08]
    c.eax = c.esi;  // 0017A8E6 mov eax, esi
    c.esi = Pop(c);  // 0017A8E8 pop esi
    W32(c.fs_base, c.ecx);  // 0017A8E9 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0017A8F0 add esp, 0x10
    return Ret(c, 0x18);  // 0017A8F3 ret 0x18
}

// ScrFunctor8244B8_Run (0017A900): calls the functor's function (+4) with its words, its argument block (copied, 0x52BA50) and its script value (+0xF4)
void ScrFunctor8244B8_Run(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0017A900 push 0xFFFFFFFF
    Push(c, 0x36F3B8u);  // 0017A902 push 0x36F3B8
    c.eax = R32(c.fs_base);  // 0017A907 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0017A90D push eax
    W32(c.fs_base, c.esp);  // 0017A90E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 0017A915 sub esp, 0x08
    Push(c, c.esi);  // 0017A918 push esi
    c.esi = c.ecx;  // 0017A919 mov esi, ecx
    Push(c, c.ecx);  // 0017A91B push ecx
    c.eax = c.esi + 0xF4u;  // 0017A91C lea eax, [esi+0xF4]
    c.ecx = c.esp;  // 0017A922 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 0017A924 mov [esp+0x08], esp
    Push(c, c.eax);  // 0017A928 push eax
    CallAt(c, 0x0011D5E0, 0x0017A92E);  // 0017A929 call 0x0011D5E0
    c.ecx = R32(c.esi + 0xF0u);  // 0017A92E mov ecx, [esi+0xF0]
    Push(c, c.ecx);  // 0017A934 push ecx
    c.esp = c.esp - 0xE0u;  // 0017A935 sub esp, 0xE0
    c.edx = c.esi + 0x10u;  // 0017A93B lea edx, [esi+0x10]
    c.ecx = c.esp;  // 0017A93E mov ecx, esp
    W32(c.esp + 0xF0u, c.esp);  // 0017A940 mov [esp+0xF0], esp
    Push(c, c.edx);  // 0017A947 push edx
    W32(c.esp + 0x100u, 0x0u);  // 0017A948 mov dword ptr [esp+0x100], 0x00
    CallAt(c, 0x0052BA50, 0x0017A958);  // 0017A953 call 0x0052BA50
    Push(c, c.ecx);  // 0017A958 push ecx
    c.ecx = R32(c.esi + 0xCu);  // 0017A959 mov ecx, [esi+0x0C]
    c.eax = c.esp;  // 0017A95C mov eax, esp
    W32(c.esp + 0xF4u, c.esp);  // 0017A95E mov [esp+0xF4], esp
    W32(c.eax, c.ecx);  // 0017A965 mov [eax], ecx
    c.edx = R32(c.esi + 0x8u);  // 0017A967 mov edx, [esi+0x08]
    Push(c, c.ecx);  // 0017A96A push ecx
    c.eax = c.esp;  // 0017A96B mov eax, esp
    W32(c.esp + 0xF8u, c.esp);  // 0017A96D mov [esp+0xF8], esp
    W32(c.eax, c.edx);  // 0017A974 mov [eax], edx
    W32(c.esp + 0x104u, 0xFFFFFFFFu);  // 0017A976 mov dword ptr [esp+0x104], 0xFFFFFFFF
    CallAt(c, R32(c.esi + 0x4u), 0x0017A984);  // 0017A981 call [esi+0x04]
    c.ecx = R32(c.esp + 0xFCu);  // 0017A984 mov ecx, [esp+0xFC]
    c.esp = c.esp + 0xF0u;  // 0017A98B add esp, 0xF0
    W32(c.fs_base, c.ecx);  // 0017A991 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0017A998 pop esi
    c.esp = c.esp + 0x14u;  // 0017A999 add esp, 0x14
    return Ret(c);  // 0017A99C ret
}

// ScrFunctor8244C4_Construct (0017A9A0): builds a script functor (vtable 0x8244C4): the function, a word and a 0xE0-byte argument block (0x52BA50)
void ScrFunctor8244C4_Construct(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0017A9A0 push 0xFFFFFFFF
    Push(c, 0x36F4F8u);  // 0017A9A2 push 0x36F4F8
    c.eax = R32(c.fs_base);  // 0017A9A7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0017A9AD push eax
    W32(c.fs_base, c.esp);  // 0017A9AE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0017A9B5 push ecx
    Push(c, c.esi);  // 0017A9B6 push esi
    c.esi = c.ecx;  // 0017A9B7 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 0017A9B9 mov [esp+0x04], esi
    c.eax = R32(c.esp + 0x18u);  // 0017A9BD mov eax, [esp+0x18]
    c.ecx = R32(c.esp + 0x1Cu);  // 0017A9C1 mov ecx, [esp+0x1C]
    W32(c.esi + 0x4u, c.eax);  // 0017A9C5 mov [esi+0x04], eax
    c.eax = R32(c.esp + 0x20u);  // 0017A9C8 mov eax, [esp+0x20]
    W32(c.esi, 0x8244C4u);  // 0017A9CC mov dword ptr [esi], 0x8244C4
    c.edx = R32(c.ecx);  // 0017A9D2 mov edx, [ecx]
    Push(c, c.eax);  // 0017A9D4 push eax
    c.ecx = c.esi + 0xCu;  // 0017A9D5 lea ecx, [esi+0x0C]
    W32(c.esp + 0x14u, 0x0u);  // 0017A9D8 mov dword ptr [esp+0x14], 0x00
    W32(c.esi + 0x8u, c.edx);  // 0017A9E0 mov [esi+0x08], edx
    CallAt(c, 0x0052BA50, 0x0017A9E8);  // 0017A9E3 call 0x0052BA50
    c.ecx = R32(c.esp + 0x8u);  // 0017A9E8 mov ecx, [esp+0x08]
    c.eax = c.esi;  // 0017A9EC mov eax, esi
    c.esi = Pop(c);  // 0017A9EE pop esi
    W32(c.fs_base, c.ecx);  // 0017A9EF mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0017A9F6 add esp, 0x10
    return Ret(c, 0xC);  // 0017A9F9 ret 0x0C
}

// ScrFunctor8244C4_Run (0017AA00): calls the functor's function (+4) with its word and its argument block (copied, 0x52BA50)
void ScrFunctor8244C4_Run(X86Context& c) {
    Push(c, c.ecx);  // 0017AA00 push ecx
    Push(c, c.esi);  // 0017AA01 push esi
    c.esi = c.ecx;  // 0017AA02 mov esi, ecx
    c.esp = c.esp - 0xE0u;  // 0017AA04 sub esp, 0xE0
    c.eax = c.esi + 0xCu;  // 0017AA0A lea eax, [esi+0x0C]
    c.ecx = c.esp;  // 0017AA0D mov ecx, esp
    W32(c.esp + 0xE4u, c.esp);  // 0017AA0F mov [esp+0xE4], esp
    Push(c, c.eax);  // 0017AA16 push eax
    CallAt(c, 0x0052BA50, 0x0017AA1C);  // 0017AA17 call 0x0052BA50
    Push(c, c.ecx);  // 0017AA1C push ecx
    c.ecx = R32(c.esi + 0x8u);  // 0017AA1D mov ecx, [esi+0x08]
    c.eax = c.esp;  // 0017AA20 mov eax, esp
    W32(c.esp + 0xE8u, c.esp);  // 0017AA22 mov [esp+0xE8], esp
    W32(c.eax, c.ecx);  // 0017AA29 mov [eax], ecx
    CallAt(c, R32(c.esi + 0x4u), 0x0017AA2E);  // 0017AA2B call [esi+0x04]
    c.esp = c.esp + 0xE4u;  // 0017AA2E add esp, 0xE4
    c.esi = Pop(c);  // 0017AA34 pop esi
    c.ecx = Pop(c);  // 0017AA35 pop ecx
    return Ret(c);  // 0017AA36 ret
}

// ScrFunctor8244D0_Construct (0017AA40): builds a script functor (vtable 0x8244D0): the function, a word and two script values (0x11D5E0)
void ScrFunctor8244D0_Construct(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0017AA40 push 0xFFFFFFFF
    Push(c, 0x36F403u);  // 0017AA42 push 0x36F403
    c.eax = R32(c.fs_base);  // 0017AA47 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0017AA4D push eax
    W32(c.fs_base, c.esp);  // 0017AA4E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0017AA55 push ecx
    Push(c, c.esi);  // 0017AA56 push esi
    c.esi = c.ecx;  // 0017AA57 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 0017AA59 mov [esp+0x04], esi
    c.eax = R32(c.esp + 0x18u);  // 0017AA5D mov eax, [esp+0x18]
    c.ecx = R32(c.esp + 0x1Cu);  // 0017AA61 mov ecx, [esp+0x1C]
    W32(c.esi + 0x4u, c.eax);  // 0017AA65 mov [esi+0x04], eax
    c.eax = R32(c.esp + 0x20u);  // 0017AA68 mov eax, [esp+0x20]
    W32(c.esi, 0x8244D0u);  // 0017AA6C mov dword ptr [esi], 0x8244D0
    c.edx = R32(c.ecx);  // 0017AA72 mov edx, [ecx]
    Push(c, c.eax);  // 0017AA74 push eax
    c.ecx = c.esi + 0xCu;  // 0017AA75 lea ecx, [esi+0x0C]
    W32(c.esp + 0x14u, 0x0u);  // 0017AA78 mov dword ptr [esp+0x14], 0x00
    W32(c.esi + 0x8u, c.edx);  // 0017AA80 mov [esi+0x08], edx
    CallAt(c, 0x0011D5E0, 0x0017AA88);  // 0017AA83 call 0x0011D5E0
    c.ecx = R32(c.esp + 0x24u);  // 0017AA88 mov ecx, [esp+0x24]
    c.edx = R32(c.ecx);  // 0017AA8C mov edx, [ecx]
    c.eax = R32(c.esp + 0x28u);  // 0017AA8E mov eax, [esp+0x28]
    Push(c, c.eax);  // 0017AA92 push eax
    c.ecx = c.esi + 0x14u;  // 0017AA93 lea ecx, [esi+0x14]
    W8(c.esp + 0x14u, uint8_t(0x1u));  // 0017AA96 mov byte ptr [esp+0x14], 0x01
    W32(c.esi + 0x10u, c.edx);  // 0017AA9B mov [esi+0x10], edx
    CallAt(c, 0x0011D5E0, 0x0017AAA3);  // 0017AA9E call 0x0011D5E0
    c.ecx = R32(c.esp + 0x8u);  // 0017AAA3 mov ecx, [esp+0x08]
    c.eax = c.esi;  // 0017AAA7 mov eax, esi
    c.esi = Pop(c);  // 0017AAA9 pop esi
    W32(c.fs_base, c.ecx);  // 0017AAAA mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0017AAB1 add esp, 0x10
    return Ret(c, 0x14);  // 0017AAB4 ret 0x14
}

// ScrFunctor8244D0_Run (0017AAC0): calls the functor's function (+4) with its word and its two script values (copied, 0x11D5E0)
void ScrFunctor8244D0_Run(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0017AAC0 push 0xFFFFFFFF
    Push(c, 0x36F3B8u);  // 0017AAC2 push 0x36F3B8
    c.eax = R32(c.fs_base);  // 0017AAC7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0017AACD push eax
    W32(c.fs_base, c.esp);  // 0017AACE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 0017AAD5 sub esp, 0x08
    Push(c, c.esi);  // 0017AAD8 push esi
    c.esi = c.ecx;  // 0017AAD9 mov esi, ecx
    Push(c, c.ecx);  // 0017AADB push ecx
    c.eax = c.esi + 0x14u;  // 0017AADC lea eax, [esi+0x14]
    c.ecx = c.esp;  // 0017AADF mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 0017AAE1 mov [esp+0x08], esp
    Push(c, c.eax);  // 0017AAE5 push eax
    CallAt(c, 0x0011D5E0, 0x0017AAEB);  // 0017AAE6 call 0x0011D5E0
    c.ecx = R32(c.esi + 0x10u);  // 0017AAEB mov ecx, [esi+0x10]
    Push(c, c.ecx);  // 0017AAEE push ecx
    Push(c, c.ecx);  // 0017AAEF push ecx
    c.edx = c.esi + 0xCu;  // 0017AAF0 lea edx, [esi+0x0C]
    c.ecx = c.esp;  // 0017AAF3 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 0017AAF5 mov [esp+0x14], esp
    Push(c, c.edx);  // 0017AAF9 push edx
    W32(c.esp + 0x24u, 0x0u);  // 0017AAFA mov dword ptr [esp+0x24], 0x00
    CallAt(c, 0x0011D5E0, 0x0017AB07);  // 0017AB02 call 0x0011D5E0
    Push(c, c.ecx);  // 0017AB07 push ecx
    c.ecx = R32(c.esi + 0x8u);  // 0017AB08 mov ecx, [esi+0x08]
    c.eax = c.esp;  // 0017AB0B mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0017AB0D mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 0017AB11 mov [eax], ecx
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 0017AB13 mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, R32(c.esi + 0x4u), 0x0017AB1E);  // 0017AB1B call [esi+0x04]
    c.ecx = R32(c.esp + 0x1Cu);  // 0017AB1E mov ecx, [esp+0x1C]
    c.esp = c.esp + 0x10u;  // 0017AB22 add esp, 0x10
    W32(c.fs_base, c.ecx);  // 0017AB25 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0017AB2C pop esi
    c.esp = c.esp + 0x14u;  // 0017AB2D add esp, 0x14
    return Ret(c);  // 0017AB30 ret
}

// ScrArgs5_Init (0017AC70): fills five argument slots of 0x14 bytes with 0 and the undefined int and float
void ScrArgs5_Init(X86Context& c) {
    c.eax = c.ecx;  // 0017AC70 mov eax, ecx
    W32(c.eax, 0x0u);  // 0017AC72 mov dword ptr [eax], 0x00
    W32(c.eax + 0x4u, 0x0u);  // 0017AC78 mov dword ptr [eax+0x04], 0x00
    c.ecx = R32(0x922EC0u);  // 0017AC7F mov ecx, [0x00922EC0]
    W32(c.eax + 0x8u, c.ecx);  // 0017AC85 mov [eax+0x08], ecx
    c.ecx = R32(0x922EC0u);  // 0017AC88 mov ecx, [0x00922EC0]
    W32(c.eax + 0xCu, c.ecx);  // 0017AC8E mov [eax+0x0C], ecx
    c.ecx = R32(0x922EC0u);  // 0017AC91 mov ecx, [0x00922EC0]
    W32(c.eax + 0x10u, c.ecx);  // 0017AC97 mov [eax+0x10], ecx
    LoadSS(c, 0, R32(0x922EACu));  // 0017AC9A movss xmm0, dword ptr [0x00922EAC]
    W32(c.eax + 0x14u, c.xmm[0].u[0]);  // 0017ACA2 movss [eax+0x14], xmm0
    c.edx = c.eax + 0x4u;  // 0017ACA7 lea edx, [eax+0x04]
    W32(c.edx + 0x14u, 0x0u);  // 0017ACAA mov dword ptr [edx+0x14], 0x00
    c.ecx = R32(0x922EC0u);  // 0017ACB1 mov ecx, [0x00922EC0]
    W32(c.edx + 0x18u, c.ecx);  // 0017ACB7 mov [edx+0x18], ecx
    c.ecx = R32(0x922EC0u);  // 0017ACBA mov ecx, [0x00922EC0]
    W32(c.edx + 0x1Cu, c.ecx);  // 0017ACC0 mov [edx+0x1C], ecx
    c.ecx = R32(0x922EC0u);  // 0017ACC3 mov ecx, [0x00922EC0]
    W32(c.edx + 0x20u, c.ecx);  // 0017ACC9 mov [edx+0x20], ecx
    LoadSS(c, 0, R32(0x922EACu));  // 0017ACCC movss xmm0, dword ptr [0x00922EAC]
    c.edx = c.edx + 0x14u;  // 0017ACD4 add edx, 0x14
    W32(c.edx + 0x10u, c.xmm[0].u[0]);  // 0017ACD7 movss [edx+0x10], xmm0
    W32(c.edx + 0x14u, 0x0u);  // 0017ACDC mov dword ptr [edx+0x14], 0x00
    c.ecx = R32(0x922EC0u);  // 0017ACE3 mov ecx, [0x00922EC0]
    W32(c.edx + 0x18u, c.ecx);  // 0017ACE9 mov [edx+0x18], ecx
    c.ecx = R32(0x922EC0u);  // 0017ACEC mov ecx, [0x00922EC0]
    c.edx = c.edx + 0x14u;  // 0017ACF2 add edx, 0x14
    W32(c.edx + 0x8u, c.ecx);  // 0017ACF5 mov [edx+0x08], ecx
    c.ecx = R32(0x922EC0u);  // 0017ACF8 mov ecx, [0x00922EC0]
    W32(c.edx + 0xCu, c.ecx);  // 0017ACFE mov [edx+0x0C], ecx
    LoadSS(c, 0, R32(0x922EACu));  // 0017AD01 movss xmm0, dword ptr [0x00922EAC]
    W32(c.edx + 0x10u, c.xmm[0].u[0]);  // 0017AD09 movss [edx+0x10], xmm0
    W32(c.edx + 0x14u, 0x0u);  // 0017AD0E mov dword ptr [edx+0x14], 0x00
    c.ecx = R32(0x922EC0u);  // 0017AD15 mov ecx, [0x00922EC0]
    c.edx = c.edx + 0x14u;  // 0017AD1B add edx, 0x14
    W32(c.edx + 0x4u, c.ecx);  // 0017AD1E mov [edx+0x04], ecx
    c.ecx = R32(0x922EC0u);  // 0017AD21 mov ecx, [0x00922EC0]
    W32(c.edx + 0x8u, c.ecx);  // 0017AD27 mov [edx+0x08], ecx
    c.ecx = R32(0x922EC0u);  // 0017AD2A mov ecx, [0x00922EC0]
    W32(c.edx + 0xCu, c.ecx);  // 0017AD30 mov [edx+0x0C], ecx
    LoadSS(c, 0, R32(0x922EACu));  // 0017AD33 movss xmm0, dword ptr [0x00922EAC]
    W32(c.edx + 0x10u, c.xmm[0].u[0]);  // 0017AD3B movss [edx+0x10], xmm0
    return Ret(c);  // 0017AD40 ret
}

// ScrArgs5_Copy (0017AD50): copies the five argument slots of 0x14 bytes and the leading word from another set
void ScrArgs5_Copy(X86Context& c) {
    Push(c, c.ebx);  // 0017AD50 push ebx
    c.eax = c.ecx;  // 0017AD51 mov eax, ecx
    Push(c, c.esi);  // 0017AD53 push esi
    Push(c, c.edi);  // 0017AD54 push edi
    c.edi = R32(c.esp + 0x10u);  // 0017AD55 mov edi, [esp+0x10]
    c.ecx = R32(c.edi);  // 0017AD59 mov ecx, [edi]
    c.esi = c.eax + 0x4u;  // 0017AD5B lea esi, [eax+0x04]
    W32(c.eax, c.ecx);  // 0017AD5E mov [eax], ecx
    c.edx = c.esi;  // 0017AD60 mov edx, esi
    c.edx = c.edx - c.eax;  // 0017AD62 sub edx, eax
    c.ecx = c.eax;  // 0017AD64 mov ecx, eax
    c.edx = c.edx + c.edi * 1 + 0x8u;  // 0017AD66 lea edx, [edx+edi*1+0x08]
    c.ecx = c.ecx - c.edi;  // 0017AD6A sub ecx, edi
    c.edi = 0x4u;  // 0017AD6C mov edi, 0x04
loc_0017AD71:
    c.ebx = R32(c.edx - 0x8u);  // 0017AD71 mov ebx, [edx-0x08]
    W32(c.esi, c.ebx);  // 0017AD74 mov [esi], ebx
    c.ebx = R32(c.edx - 0x4u);  // 0017AD76 mov ebx, [edx-0x04]
    W32(c.esi + 0x4u, c.ebx);  // 0017AD79 mov [esi+0x04], ebx
    c.ebx = R32(c.edx);  // 0017AD7C mov ebx, [edx]
    W32(c.ecx + c.edx * 1, c.ebx);  // 0017AD7E mov [ecx+edx*1], ebx
    c.ebx = R32(c.edx + 0x4u);  // 0017AD81 mov ebx, [edx+0x04]
    W32(c.esi + 0xCu, c.ebx);  // 0017AD84 mov [esi+0x0C], ebx
    c.ebx = R32(c.edx + 0x8u);  // 0017AD87 mov ebx, [edx+0x08]
    W32(c.esi + 0x10u, c.ebx);  // 0017AD8A mov [esi+0x10], ebx
    c.esi = c.esi + 0x14u;  // 0017AD8D add esi, 0x14
    c.edx = c.edx + 0x14u;  // 0017AD90 add edx, 0x14
    c.edi = c.edi - 1u;  // 0017AD93 dec edi
    if (c.edi != 0) goto loc_0017AD71;  // 0017AD94 jnz 0x0017AD71
    c.edi = Pop(c);  // 0017AD96 pop edi
    c.esi = Pop(c);  // 0017AD97 pop esi
    c.ebx = Pop(c);  // 0017AD98 pop ebx
    return Ret(c, 0x4);  // 0017AD99 ret 0x04
}

// ScrFunctor_Destroy_Str10 (0017B6A0): destroys a script functor: releases the script value at +0x10 and resets the vtable to the base (0x7F48D4)
void ScrFunctor_Destroy_Str10(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0017B6A0 push 0xFFFFFFFF
    Push(c, 0x36F4F8u);  // 0017B6A2 push 0x36F4F8
    c.eax = R32(c.fs_base);  // 0017B6A7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0017B6AD push eax
    W32(c.fs_base, c.esp);  // 0017B6AE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0017B6B5 push ecx
    Push(c, c.esi);  // 0017B6B6 push esi
    c.esi = c.ecx;  // 0017B6B7 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 0017B6B9 mov [esp+0x04], esi
    c.ecx = c.esi + 0x10u;  // 0017B6BD lea ecx, [esi+0x10]
    W32(c.esp + 0x10u, 0x0u);  // 0017B6C0 mov dword ptr [esp+0x10], 0x00
    CallAt(c, 0x0011D640, 0x0017B6CD);  // 0017B6C8 call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 0017B6CD mov ecx, [esp+0x08]
    W32(c.esi, 0x7F48D4u);  // 0017B6D1 mov dword ptr [esi], 0x7F48D4
    c.esi = Pop(c);  // 0017B6D7 pop esi
    W32(c.fs_base, c.ecx);  // 0017B6D8 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0017B6DF add esp, 0x10
    return Ret(c);  // 0017B6E2 ret
}

// ScrFunctor_Destroy_Str14 (0017B710): destroys a script functor: releases the script value at +0x14 and resets the vtable to the base (0x7F48D4)
void ScrFunctor_Destroy_Str14(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0017B710 push 0xFFFFFFFF
    Push(c, 0x36F4F8u);  // 0017B712 push 0x36F4F8
    c.eax = R32(c.fs_base);  // 0017B717 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0017B71D push eax
    W32(c.fs_base, c.esp);  // 0017B71E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0017B725 push ecx
    Push(c, c.esi);  // 0017B726 push esi
    c.esi = c.ecx;  // 0017B727 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 0017B729 mov [esp+0x04], esi
    c.ecx = c.esi + 0x14u;  // 0017B72D lea ecx, [esi+0x14]
    W32(c.esp + 0x10u, 0x0u);  // 0017B730 mov dword ptr [esp+0x10], 0x00
    CallAt(c, 0x0011D640, 0x0017B73D);  // 0017B738 call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 0017B73D mov ecx, [esp+0x08]
    W32(c.esi, 0x7F48D4u);  // 0017B741 mov dword ptr [esi], 0x7F48D4
    c.esi = Pop(c);  // 0017B747 pop esi
    W32(c.fs_base, c.ecx);  // 0017B748 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0017B74F add esp, 0x10
    return Ret(c);  // 0017B752 ret
}

// ScrFunctor_Destroy_Str18 (0017B7F0): destroys a script functor: releases the script value at +0x18 and resets the vtable to the base (0x7F48D4)
void ScrFunctor_Destroy_Str18(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0017B7F0 push 0xFFFFFFFF
    Push(c, 0x36F4F8u);  // 0017B7F2 push 0x36F4F8
    c.eax = R32(c.fs_base);  // 0017B7F7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0017B7FD push eax
    W32(c.fs_base, c.esp);  // 0017B7FE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0017B805 push ecx
    Push(c, c.esi);  // 0017B806 push esi
    c.esi = c.ecx;  // 0017B807 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 0017B809 mov [esp+0x04], esi
    c.ecx = c.esi + 0x18u;  // 0017B80D lea ecx, [esi+0x18]
    W32(c.esp + 0x10u, 0x0u);  // 0017B810 mov dword ptr [esp+0x10], 0x00
    CallAt(c, 0x0011D640, 0x0017B81D);  // 0017B818 call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 0017B81D mov ecx, [esp+0x08]
    W32(c.esi, 0x7F48D4u);  // 0017B821 mov dword ptr [esi], 0x7F48D4
    c.esi = Pop(c);  // 0017B827 pop esi
    W32(c.fs_base, c.ecx);  // 0017B828 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0017B82F add esp, 0x10
    return Ret(c);  // 0017B832 ret
}

// ScrFunctor_Destroy_StrF4Args10 (0017B860): destroys a script functor: releases the script value at +0xF4 and the argument block at +0x10 (0x52B970), resets the vtable
void ScrFunctor_Destroy_StrF4Args10(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0017B860 push 0xFFFFFFFF
    Push(c, 0x36F3E3u);  // 0017B862 push 0x36F3E3
    c.eax = R32(c.fs_base);  // 0017B867 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0017B86D push eax
    W32(c.fs_base, c.esp);  // 0017B86E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0017B875 push ecx
    Push(c, c.esi);  // 0017B876 push esi
    c.esi = c.ecx;  // 0017B877 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 0017B879 mov [esp+0x04], esi
    c.ecx = c.esi + 0xF4u;  // 0017B87D lea ecx, [esi+0xF4]
    W32(c.esp + 0x10u, 0x1u);  // 0017B883 mov dword ptr [esp+0x10], 0x01
    CallAt(c, 0x0011D640, 0x0017B890);  // 0017B88B call 0x0011D640
    c.ecx = c.esi + 0x10u;  // 0017B890 lea ecx, [esi+0x10]
    W8(c.esp + 0x10u, uint8_t(0x0u));  // 0017B893 mov byte ptr [esp+0x10], 0x00
    CallAt(c, 0x0052B970, 0x0017B89D);  // 0017B898 call 0x0052B970
    c.ecx = R32(c.esp + 0x8u);  // 0017B89D mov ecx, [esp+0x08]
    W32(c.esi, 0x7F48D4u);  // 0017B8A1 mov dword ptr [esi], 0x7F48D4
    c.esi = Pop(c);  // 0017B8A7 pop esi
    W32(c.fs_base, c.ecx);  // 0017B8A8 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0017B8AF add esp, 0x10
    return Ret(c);  // 0017B8B2 ret
}

// ScrFunctor_Destroy_ArgsC (0017B8E0): destroys a script functor: releases the argument block at +0xC (0x52B970) and resets the vtable to the base (0x7F48D4)
void ScrFunctor_Destroy_ArgsC(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0017B8E0 push 0xFFFFFFFF
    Push(c, 0x36F4F8u);  // 0017B8E2 push 0x36F4F8
    c.eax = R32(c.fs_base);  // 0017B8E7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0017B8ED push eax
    W32(c.fs_base, c.esp);  // 0017B8EE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0017B8F5 push ecx
    Push(c, c.esi);  // 0017B8F6 push esi
    c.esi = c.ecx;  // 0017B8F7 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 0017B8F9 mov [esp+0x04], esi
    c.ecx = c.esi + 0xCu;  // 0017B8FD lea ecx, [esi+0x0C]
    W32(c.esp + 0x10u, 0x0u);  // 0017B900 mov dword ptr [esp+0x10], 0x00
    CallAt(c, 0x0052B970, 0x0017B90D);  // 0017B908 call 0x0052B970
    c.ecx = R32(c.esp + 0x8u);  // 0017B90D mov ecx, [esp+0x08]
    W32(c.esi, 0x7F48D4u);  // 0017B911 mov dword ptr [esi], 0x7F48D4
    c.esi = Pop(c);  // 0017B917 pop esi
    W32(c.fs_base, c.ecx);  // 0017B918 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0017B91F add esp, 0x10
    return Ret(c);  // 0017B922 ret
}

// ScrFunctor_Destroy_Str14StrC (0017B950): destroys a script functor: releases the script values at +0x14 and +0xC and resets the vtable to the base (0x7F48D4)
void ScrFunctor_Destroy_Str14StrC(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0017B950 push 0xFFFFFFFF
    Push(c, 0x36F403u);  // 0017B952 push 0x36F403
    c.eax = R32(c.fs_base);  // 0017B957 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0017B95D push eax
    W32(c.fs_base, c.esp);  // 0017B95E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0017B965 push ecx
    Push(c, c.esi);  // 0017B966 push esi
    c.esi = c.ecx;  // 0017B967 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 0017B969 mov [esp+0x04], esi
    c.ecx = c.esi + 0x14u;  // 0017B96D lea ecx, [esi+0x14]
    W32(c.esp + 0x10u, 0x1u);  // 0017B970 mov dword ptr [esp+0x10], 0x01
    CallAt(c, 0x0011D640, 0x0017B97D);  // 0017B978 call 0x0011D640
    c.ecx = c.esi + 0xCu;  // 0017B97D lea ecx, [esi+0x0C]
    W8(c.esp + 0x10u, uint8_t(0x0u));  // 0017B980 mov byte ptr [esp+0x10], 0x00
    CallAt(c, 0x0011D640, 0x0017B98A);  // 0017B985 call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 0017B98A mov ecx, [esp+0x08]
    W32(c.esi, 0x7F48D4u);  // 0017B98E mov dword ptr [esi], 0x7F48D4
    c.esi = Pop(c);  // 0017B994 pop esi
    W32(c.fs_base, c.ecx);  // 0017B995 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0017B99C add esp, 0x10
    return Ret(c);  // 0017B99F ret
}

// ScrFunctorArgs5_Run (0017BBE0): calls the functor's function (+4) with its five argument slots (copied, 0x17AD50) and its words and vectors
void ScrFunctorArgs5_Run(X86Context& c) {
    Push(c, c.esi);  // 0017BBE0 push esi
    c.esi = c.ecx;  // 0017BBE1 mov esi, ecx
    c.esp = c.esp - 0xCu;  // 0017BBE3 sub esp, 0x0C
    c.ecx = c.esp;  // 0017BBE6 mov ecx, esp
    c.eax = c.esi + 0x74u;  // 0017BBE8 lea eax, [esi+0x74]
    c.edx = R32(c.eax);  // 0017BBEB mov edx, [eax]
    W32(c.ecx, c.edx);  // 0017BBED mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 0017BBEF mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0017BBF2 mov eax, [eax+0x08]
    W32(c.ecx + 0x4u, c.edx);  // 0017BBF5 mov [ecx+0x04], edx
    W32(c.ecx + 0x8u, c.eax);  // 0017BBF8 mov [ecx+0x08], eax
    c.esp = c.esp - 0xCu;  // 0017BBFB sub esp, 0x0C
    c.edx = c.esp;  // 0017BBFE mov edx, esp
    c.ecx = c.esi + 0x68u;  // 0017BC00 lea ecx, [esi+0x68]
    c.eax = R32(c.ecx);  // 0017BC03 mov eax, [ecx]
    W32(c.edx, c.eax);  // 0017BC05 mov [edx], eax
    c.eax = R32(c.ecx + 0x4u);  // 0017BC07 mov eax, [ecx+0x04]
    c.ecx = R32(c.ecx + 0x8u);  // 0017BC0A mov ecx, [ecx+0x08]
    W32(c.edx + 0x4u, c.eax);  // 0017BC0D mov [edx+0x04], eax
    Push(c, c.ecx);  // 0017BC10 push ecx
    c.eax = c.esp;  // 0017BC11 mov eax, esp
    W32(c.edx + 0x8u, c.ecx);  // 0017BC13 mov [edx+0x08], ecx
    c.edx = R32(c.esi + 0x64u);  // 0017BC16 mov edx, [esi+0x64]
    W32(c.eax, c.edx);  // 0017BC19 mov [eax], edx
    c.eax = R32(c.esi + 0x60u);  // 0017BC1B mov eax, [esi+0x60]
    Push(c, c.eax);  // 0017BC1E push eax
    c.esp = c.esp - 0x54u;  // 0017BC1F sub esp, 0x54
    c.edx = c.esi + 0xCu;  // 0017BC22 lea edx, [esi+0x0C]
    c.ecx = c.esp;  // 0017BC25 mov ecx, esp
    Push(c, c.edx);  // 0017BC27 push edx
    CallAt(c, 0x0017AD50, 0x0017BC2D);  // 0017BC28 call 0x0017AD50
    Push(c, c.ecx);  // 0017BC2D push ecx
    c.ecx = R32(c.esi + 0x8u);  // 0017BC2E mov ecx, [esi+0x08]
    c.eax = c.esp;  // 0017BC31 mov eax, esp
    W32(c.eax, c.ecx);  // 0017BC33 mov [eax], ecx
    CallAt(c, R32(c.esi + 0x4u), 0x0017BC38);  // 0017BC35 call [esi+0x04]
    c.esp = c.esp + 0x78u;  // 0017BC38 add esp, 0x78
    c.esi = Pop(c);  // 0017BC3B pop esi
    return Ret(c);  // 0017BC3C ret
}

// ScrArray24_At (0017BE40): the address of element n (0x18 bytes each) of a script array, grown (0x17BD20) when n is past its size
void ScrArray24_At(X86Context& c) {
    Push(c, c.esi);  // 0017BE40 push esi
    c.esi = R32(c.esp + 0x8u);  // 0017BE41 mov esi, [esp+0x08]
    Push(c, c.edi);  // 0017BE45 push edi
    c.edi = c.ecx;  // 0017BE46 mov edi, ecx
    if (c.esi < R32(c.edi + 0x8u)) {  // 0017BE4B jnb 0x0017BE5A
        c.ecx = R32(c.edi);  // 0017BE4D mov ecx, [edi]
        c.eax = c.esi + c.esi * 2;  // 0017BE4F lea eax, [esi+esi*2]
        c.edi = Pop(c);  // 0017BE52 pop edi
        c.eax = c.ecx + c.eax * 8;  // 0017BE53 lea eax, [ecx+eax*8]
        c.esi = Pop(c);  // 0017BE56 pop esi
        return Ret(c, 0x4);  // 0017BE57 ret 0x04
    }
    c.edx = c.esi + 0x4u;  // 0017BE5A lea edx, [esi+0x04]
    Push(c, c.edx);  // 0017BE5D push edx
    c.eax = c.esi + 0x1u;  // 0017BE5E lea eax, [esi+0x01]
    Push(c, c.eax);  // 0017BE61 push eax
    c.ecx = c.edi;  // 0017BE62 mov ecx, edi
    CallAt(c, 0x0017BD20, 0x0017BE69);  // 0017BE64 call 0x0017BD20
    c.edx = R32(c.edi);  // 0017BE69 mov edx, [edi]
    c.ecx = c.esi + c.esi * 2;  // 0017BE6B lea ecx, [esi+esi*2]
    c.edi = Pop(c);  // 0017BE6E pop edi
    c.eax = c.edx + c.ecx * 8;  // 0017BE6F lea eax, [edx+ecx*8]
    c.esi = Pop(c);  // 0017BE72 pop esi
    return Ret(c, 0x4);  // 0017BE73 ret 0x04
}

// ScrArray8_At (0017C050): the address of element n (8 bytes each) of a script array, grown (0x17BFB0) when n is past its capacity
void ScrArray8_At(X86Context& c) {
    Push(c, c.esi);  // 0017C050 push esi
    c.esi = c.ecx;  // 0017C051 mov esi, ecx
    c.eax = R32(c.esi + 0x8u);  // 0017C053 mov eax, [esi+0x08]
    Push(c, c.edi);  // 0017C056 push edi
    c.edi = R32(c.esp + 0xCu);  // 0017C057 mov edi, [esp+0x0C]
    if (c.edi >= c.eax) {  // 0017C05D jb 0x0017C06E
        c.ecx = c.edi + 0x4u;  // 0017C05F lea ecx, [edi+0x04]
        Push(c, c.ecx);  // 0017C062 push ecx
        c.edx = c.edi + 0x1u;  // 0017C063 lea edx, [edi+0x01]
        Push(c, c.edx);  // 0017C066 push edx
        c.ecx = c.esi;  // 0017C067 mov ecx, esi
        CallAt(c, 0x0017BFB0, 0x0017C06E);  // 0017C069 call 0x0017BFB0
    }
    c.eax = R32(c.esi);  // 0017C06E mov eax, [esi]
    c.eax = c.eax + c.edi * 8;  // 0017C070 lea eax, [eax+edi*8]
    c.edi = Pop(c);  // 0017C073 pop edi
    c.esi = Pop(c);  // 0017C074 pop esi
    return Ret(c, 0x4);  // 0017C075 ret 0x04
}

// ScrFunctorVec_Run (0017C1B0): calls the functor's function (+4) with its words (+8, +0xC), a vector made from +0x10 (0x52D600) and its last word (+0x1C)
void ScrFunctorVec_Run(X86Context& c) {
    Push(c, c.ecx);  // 0017C1B0 push ecx
    Push(c, c.esi);  // 0017C1B1 push esi
    c.esi = c.ecx;  // 0017C1B2 mov esi, ecx
    c.eax = R32(c.esi + 0x1Cu);  // 0017C1B4 mov eax, [esi+0x1C]
    Push(c, c.eax);  // 0017C1B7 push eax
    c.esp = c.esp - 0xCu;  // 0017C1B8 sub esp, 0x0C
    c.ecx = c.esp;  // 0017C1BB mov ecx, esp
    c.eax = 0u;  // 0017C1BD xor eax, eax
    c.edx = c.esi + 0x10u;  // 0017C1BF lea edx, [esi+0x10]
    W32(c.esp + 0x14u, c.esp);  // 0017C1C2 mov [esp+0x14], esp
    Push(c, c.edx);  // 0017C1C6 push edx
    W32(c.ecx, c.eax);  // 0017C1C7 mov [ecx], eax
    W32(c.ecx + 0x4u, c.eax);  // 0017C1C9 mov [ecx+0x04], eax
    W32(c.ecx + 0x8u, c.eax);  // 0017C1CC mov [ecx+0x08], eax
    CallAt(c, 0x0052D600, 0x0017C1D4);  // 0017C1CF call 0x0052D600
    Push(c, c.ecx);  // 0017C1D4 push ecx
    c.ecx = R32(c.esi + 0xCu);  // 0017C1D5 mov ecx, [esi+0x0C]
    c.eax = c.esp;  // 0017C1D8 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0017C1DA mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 0017C1DE mov [eax], ecx
    c.edx = R32(c.esi + 0x8u);  // 0017C1E0 mov edx, [esi+0x08]
    Push(c, c.ecx);  // 0017C1E3 push ecx
    c.eax = c.esp;  // 0017C1E4 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0017C1E6 mov [esp+0x1C], esp
    W32(c.eax, c.edx);  // 0017C1EA mov [eax], edx
    CallAt(c, R32(c.esi + 0x4u), 0x0017C1EF);  // 0017C1EC call [esi+0x04]
    c.esp = c.esp + 0x18u;  // 0017C1EF add esp, 0x18
    c.esi = Pop(c);  // 0017C1F2 pop esi
    c.ecx = Pop(c);  // 0017C1F3 pop ecx
    return Ret(c);  // 0017C1F4 ret
}

// ScrFunctor82494C_Construct (0017C770): builds a script functor (vtable 0x82494C): the function, two words and two arrays (0x45C270)
void ScrFunctor82494C_Construct(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0017C770 push 0xFFFFFFFF
    Push(c, 0x36F4E3u);  // 0017C772 push 0x36F4E3
    c.eax = R32(c.fs_base);  // 0017C777 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0017C77D push eax
    W32(c.fs_base, c.esp);  // 0017C77E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0017C785 push ecx
    Push(c, c.esi);  // 0017C786 push esi
    c.esi = c.ecx;  // 0017C787 mov esi, ecx
    Push(c, c.edi);  // 0017C789 push edi
    W32(c.esp + 0x8u, c.esi);  // 0017C78A mov [esp+0x08], esi
    c.eax = R32(c.esp + 0x1Cu);  // 0017C78E mov eax, [esp+0x1C]
    c.ecx = R32(c.esp + 0x20u);  // 0017C792 mov ecx, [esp+0x20]
    W32(c.esi + 0x4u, c.eax);  // 0017C796 mov [esi+0x04], eax
    c.eax = R32(c.esp + 0x24u);  // 0017C799 mov eax, [esp+0x24]
    W32(c.esi, 0x82494Cu);  // 0017C79D mov dword ptr [esi], 0x82494C
    c.edx = R32(c.ecx);  // 0017C7A3 mov edx, [ecx]
    W32(c.esi + 0x8u, c.edx);  // 0017C7A5 mov [esi+0x08], edx
    c.ecx = R32(c.eax);  // 0017C7A8 mov ecx, [eax]
    c.edx = R32(c.esp + 0x28u);  // 0017C7AA mov edx, [esp+0x28]
    W32(c.esi + 0xCu, c.ecx);  // 0017C7AE mov [esi+0x0C], ecx
    c.edi = 0u;  // 0017C7B1 xor edi, edi
    c.ecx = c.esi + 0x10u;  // 0017C7B3 lea ecx, [esi+0x10]
    Push(c, c.edx);  // 0017C7B6 push edx
    W32(c.esp + 0x18u, c.edi);  // 0017C7B7 mov [esp+0x18], edi
    W32(c.ecx, c.edi);  // 0017C7BB mov [ecx], edi
    W32(c.ecx + 0x4u, c.edi);  // 0017C7BD mov [ecx+0x04], edi
    W32(c.ecx + 0x8u, c.edi);  // 0017C7C0 mov [ecx+0x08], edi
    CallAt(c, 0x0045C270, 0x0017C7C8);  // 0017C7C3 call 0x0045C270
    c.eax = R32(c.esp + 0x2Cu);  // 0017C7C8 mov eax, [esp+0x2C]
    c.ecx = R32(c.eax);  // 0017C7CC mov ecx, [eax]
    c.edx = R32(c.esp + 0x30u);  // 0017C7CE mov edx, [esp+0x30]
    W32(c.esi + 0x1Cu, c.ecx);  // 0017C7D2 mov [esi+0x1C], ecx
    c.eax = R32(c.edx);  // 0017C7D5 mov eax, [edx]
    c.ecx = R32(c.esp + 0x34u);  // 0017C7D7 mov ecx, [esp+0x34]
    W32(c.esi + 0x20u, c.eax);  // 0017C7DB mov [esi+0x20], eax
    c.edx = R32(c.ecx);  // 0017C7DE mov edx, [ecx]
    c.eax = R32(c.esp + 0x38u);  // 0017C7E0 mov eax, [esp+0x38]
    W32(c.esi + 0x24u, c.edx);  // 0017C7E4 mov [esi+0x24], edx
    c.ecx = R32(c.eax);  // 0017C7E7 mov ecx, [eax]
    c.edx = R32(c.esp + 0x3Cu);  // 0017C7E9 mov edx, [esp+0x3C]
    W32(c.esi + 0x28u, c.ecx);  // 0017C7ED mov [esi+0x28], ecx
    c.eax = R32(c.edx);  // 0017C7F0 mov eax, [edx]
    c.edx = R32(c.esp + 0x40u);  // 0017C7F2 mov edx, [esp+0x40]
    c.ecx = c.esi + 0x30u;  // 0017C7F6 lea ecx, [esi+0x30]
    W32(c.esi + 0x2Cu, c.eax);  // 0017C7F9 mov [esi+0x2C], eax
    Push(c, c.edx);  // 0017C7FC push edx
    W8(c.esp + 0x18u, uint8_t(0x1u));  // 0017C7FD mov byte ptr [esp+0x18], 0x01
    W32(c.ecx, c.edi);  // 0017C802 mov [ecx], edi
    W32(c.ecx + 0x4u, c.edi);  // 0017C804 mov [ecx+0x04], edi
    W32(c.ecx + 0x8u, c.edi);  // 0017C807 mov [ecx+0x08], edi
    CallAt(c, 0x0045C270, 0x0017C80F);  // 0017C80A call 0x0045C270
    c.ecx = R32(c.esp + 0xCu);  // 0017C80F mov ecx, [esp+0x0C]
    c.edi = Pop(c);  // 0017C813 pop edi
    c.eax = c.esi;  // 0017C814 mov eax, esi
    c.esi = Pop(c);  // 0017C816 pop esi
    W32(c.fs_base, c.ecx);  // 0017C817 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0017C81E add esp, 0x10
    return Ret(c, 0x28);  // 0017C821 ret 0x28
}

// ScrFunctor824958_Construct (0017C830): builds a script functor (vtable 0x824958): the function, four words and an array (0x45C270)
void ScrFunctor824958_Construct(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0017C830 push 0xFFFFFFFF
    Push(c, 0x36F4F8u);  // 0017C832 push 0x36F4F8
    c.eax = R32(c.fs_base);  // 0017C837 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0017C83D push eax
    W32(c.fs_base, c.esp);  // 0017C83E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0017C845 push ecx
    Push(c, c.esi);  // 0017C846 push esi
    c.esi = c.ecx;  // 0017C847 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 0017C849 mov [esp+0x04], esi
    c.ecx = R32(c.esp + 0x18u);  // 0017C84D mov ecx, [esp+0x18]
    c.edx = R32(c.esp + 0x1Cu);  // 0017C851 mov edx, [esp+0x1C]
    W32(c.esi + 0x4u, c.ecx);  // 0017C855 mov [esi+0x04], ecx
    W32(c.esi, 0x824958u);  // 0017C858 mov dword ptr [esi], 0x824958
    c.ecx = R32(c.edx);  // 0017C85E mov ecx, [edx]
    c.edx = R32(c.esp + 0x20u);  // 0017C860 mov edx, [esp+0x20]
    W32(c.esi + 0x8u, c.ecx);  // 0017C864 mov [esi+0x08], ecx
    c.ecx = R32(c.edx);  // 0017C867 mov ecx, [edx]
    c.edx = R32(c.esp + 0x24u);  // 0017C869 mov edx, [esp+0x24]
    W32(c.esi + 0xCu, c.ecx);  // 0017C86D mov [esi+0x0C], ecx
    c.ecx = R32(c.edx);  // 0017C870 mov ecx, [edx]
    c.edx = R32(c.esp + 0x28u);  // 0017C872 mov edx, [esp+0x28]
    W32(c.esi + 0x10u, c.ecx);  // 0017C876 mov [esi+0x10], ecx
    c.eax = 0u;  // 0017C879 xor eax, eax
    c.ecx = c.esi + 0x14u;  // 0017C87B lea ecx, [esi+0x14]
    Push(c, c.edx);  // 0017C87E push edx
    W32(c.esp + 0x14u, c.eax);  // 0017C87F mov [esp+0x14], eax
    W32(c.ecx, c.eax);  // 0017C883 mov [ecx], eax
    W32(c.ecx + 0x4u, c.eax);  // 0017C885 mov [ecx+0x04], eax
    W32(c.ecx + 0x8u, c.eax);  // 0017C888 mov [ecx+0x08], eax
    CallAt(c, 0x0045C270, 0x0017C890);  // 0017C88B call 0x0045C270
    c.ecx = R32(c.esp + 0x8u);  // 0017C890 mov ecx, [esp+0x08]
    c.eax = c.esi;  // 0017C894 mov eax, esi
    c.esi = Pop(c);  // 0017C896 pop esi
    W32(c.fs_base, c.ecx);  // 0017C897 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0017C89E add esp, 0x10
    return Ret(c, 0x14);  // 0017C8A1 ret 0x14
}

// ScrTable_GetCopy_E337F297 (0017CA10): copies the entry of key 0xE337F297 of the table 0x10 bytes back to the result (ScrTable_GetCopy_45C860)
void ScrTable_GetCopy_E337F297(X86Context& c) {
    Push(c, c.ecx);  // 0017CA10 push ecx
    Push(c, c.esi);  // 0017CA11 push esi
    c.esi = R32(c.esp + 0xCu);  // 0017CA12 mov esi, [esp+0x0C]
    Push(c, 0xE337F297u);  // 0017CA16 push 0xE337F297
    Push(c, c.esi);  // 0017CA1B push esi
    c.ecx = c.ecx + 0xFFFFFFF0u;  // 0017CA1C add ecx, 0xFFFFFFF0
    W32(c.esp + 0xCu, 0x0u);  // 0017CA1F mov dword ptr [esp+0x0C], 0x00
    CallAt(c, 0x0017C4E0, 0x0017CA2C);  // 0017CA27 call 0x0017C4E0
    c.eax = c.esi;  // 0017CA2C mov eax, esi
    c.esi = Pop(c);  // 0017CA2E pop esi
    c.ecx = Pop(c);  // 0017CA2F pop ecx
    return Ret(c, 0x4);  // 0017CA30 ret 0x04
}

// ScrFunctor82494C_Run (0017CA40): calls the functor's function (+4) with its words and its arrays (copied, 0x45C270)
void ScrFunctor82494C_Run(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0017CA40 push 0xFFFFFFFF
    Push(c, 0x36F518u);  // 0017CA42 push 0x36F518
    c.eax = R32(c.fs_base);  // 0017CA47 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0017CA4D push eax
    W32(c.fs_base, c.esp);  // 0017CA4E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 0017CA55 sub esp, 0x08
    Push(c, c.esi);  // 0017CA58 push esi
    Push(c, c.edi);  // 0017CA59 push edi
    c.esi = c.ecx;  // 0017CA5A mov esi, ecx
    c.esp = c.esp - 0xCu;  // 0017CA5C sub esp, 0x0C
    c.ecx = c.esp;  // 0017CA5F mov ecx, esp
    c.edi = 0u;  // 0017CA61 xor edi, edi
    c.eax = c.esi + 0x30u;  // 0017CA63 lea eax, [esi+0x30]
    W32(c.esp + 0x14u, c.esp);  // 0017CA66 mov [esp+0x14], esp
    Push(c, c.eax);  // 0017CA6A push eax
    W32(c.ecx, c.edi);  // 0017CA6B mov [ecx], edi
    W32(c.ecx + 0x4u, c.edi);  // 0017CA6D mov [ecx+0x04], edi
    W32(c.ecx + 0x8u, c.edi);  // 0017CA70 mov [ecx+0x08], edi
    CallAt(c, 0x0045C270, 0x0017CA78);  // 0017CA73 call 0x0045C270
    c.ecx = R32(c.esi + 0x2Cu);  // 0017CA78 mov ecx, [esi+0x2C]
    c.edx = R32(c.esi + 0x28u);  // 0017CA7B mov edx, [esi+0x28]
    c.eax = R32(c.esi + 0x24u);  // 0017CA7E mov eax, [esi+0x24]
    Push(c, c.ecx);  // 0017CA81 push ecx
    c.ecx = R32(c.esi + 0x20u);  // 0017CA82 mov ecx, [esi+0x20]
    Push(c, c.edx);  // 0017CA85 push edx
    c.edx = R32(c.esi + 0x1Cu);  // 0017CA86 mov edx, [esi+0x1C]
    Push(c, c.eax);  // 0017CA89 push eax
    Push(c, c.ecx);  // 0017CA8A push ecx
    Push(c, c.edx);  // 0017CA8B push edx
    c.esp = c.esp - 0xCu;  // 0017CA8C sub esp, 0x0C
    c.ecx = c.esp;  // 0017CA8F mov ecx, esp
    c.eax = c.esi + 0x10u;  // 0017CA91 lea eax, [esi+0x10]
    W32(c.esp + 0x38u, c.esp);  // 0017CA94 mov [esp+0x38], esp
    Push(c, c.eax);  // 0017CA98 push eax
    W32(c.esp + 0x48u, c.edi);  // 0017CA99 mov [esp+0x48], edi
    W32(c.ecx, c.edi);  // 0017CA9D mov [ecx], edi
    W32(c.ecx + 0x4u, c.edi);  // 0017CA9F mov [ecx+0x04], edi
    W32(c.ecx + 0x8u, c.edi);  // 0017CAA2 mov [ecx+0x08], edi
    CallAt(c, 0x0045C270, 0x0017CAAA);  // 0017CAA5 call 0x0045C270
    Push(c, c.ecx);  // 0017CAAA push ecx
    c.ecx = R32(c.esi + 0xCu);  // 0017CAAB mov ecx, [esi+0x0C]
    c.eax = c.esp;  // 0017CAAE mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 0017CAB0 mov [esp+0x3C], esp
    W32(c.eax, c.ecx);  // 0017CAB4 mov [eax], ecx
    c.edx = R32(c.esi + 0x8u);  // 0017CAB6 mov edx, [esi+0x08]
    Push(c, c.ecx);  // 0017CAB9 push ecx
    c.eax = c.esp;  // 0017CABA mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 0017CABC mov [esp+0x40], esp
    W32(c.eax, c.edx);  // 0017CAC0 mov [eax], edx
    W32(c.esp + 0x4Cu, 0xFFFFFFFFu);  // 0017CAC2 mov dword ptr [esp+0x4C], 0xFFFFFFFF
    CallAt(c, R32(c.esi + 0x4u), 0x0017CACD);  // 0017CACA call [esi+0x04]
    c.ecx = R32(c.esp + 0x44u);  // 0017CACD mov ecx, [esp+0x44]
    c.esp = c.esp + 0x34u;  // 0017CAD1 add esp, 0x34
    c.edi = Pop(c);  // 0017CAD4 pop edi
    W32(c.fs_base, c.ecx);  // 0017CAD5 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0017CADC pop esi
    c.esp = c.esp + 0x14u;  // 0017CADD add esp, 0x14
    return Ret(c);  // 0017CAE0 ret
}

// ScrFunctor824958_Run (0017CAF0): calls the functor's function (+4) with its four words and its array (copied, 0x45C270)
void ScrFunctor824958_Run(X86Context& c) {
    Push(c, c.ecx);  // 0017CAF0 push ecx
    Push(c, c.esi);  // 0017CAF1 push esi
    c.esp = c.esp - 0xCu;  // 0017CAF2 sub esp, 0x0C
    c.eax = 0u;  // 0017CAF5 xor eax, eax
    c.esi = c.ecx;  // 0017CAF7 mov esi, ecx
    c.ecx = c.esp;  // 0017CAF9 mov ecx, esp
    W32(c.ecx, c.eax);  // 0017CAFB mov [ecx], eax
    W32(c.ecx + 0x4u, c.eax);  // 0017CAFD mov [ecx+0x04], eax
    W32(c.ecx + 0x8u, c.eax);  // 0017CB00 mov [ecx+0x08], eax
    c.eax = c.esi + 0x14u;  // 0017CB03 lea eax, [esi+0x14]
    W32(c.esp + 0x10u, c.esp);  // 0017CB06 mov [esp+0x10], esp
    Push(c, c.eax);  // 0017CB0A push eax
    CallAt(c, 0x0045C270, 0x0017CB10);  // 0017CB0B call 0x0045C270
    Push(c, c.ecx);  // 0017CB10 push ecx
    c.ecx = R32(c.esi + 0x10u);  // 0017CB11 mov ecx, [esi+0x10]
    c.eax = c.esp;  // 0017CB14 mov eax, esp
    W32(c.eax, c.ecx);  // 0017CB16 mov [eax], ecx
    c.edx = R32(c.esi + 0xCu);  // 0017CB18 mov edx, [esi+0x0C]
    W32(c.esp + 0x14u, c.esp);  // 0017CB1B mov [esp+0x14], esp
    Push(c, c.ecx);  // 0017CB1F push ecx
    c.eax = c.esp;  // 0017CB20 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0017CB22 mov [esp+0x18], esp
    Push(c, c.ecx);  // 0017CB26 push ecx
    W32(c.eax, c.edx);  // 0017CB27 mov [eax], edx
    c.ecx = R32(c.esi + 0x8u);  // 0017CB29 mov ecx, [esi+0x08]
    c.eax = c.esp;  // 0017CB2C mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0017CB2E mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 0017CB32 mov [eax], ecx
    CallAt(c, R32(c.esi + 0x4u), 0x0017CB37);  // 0017CB34 call [esi+0x04]
    c.esp = c.esp + 0x18u;  // 0017CB37 add esp, 0x18
    c.esi = Pop(c);  // 0017CB3A pop esi
    c.ecx = Pop(c);  // 0017CB3B pop ecx
    return Ret(c);  // 0017CB3C ret
}

// ScrList_Erase_45E770 (0017CEA0): unlinks a node from a script list, destroys it (0x45E770), frees it (0x2F5E10), counts it out and returns the next
void ScrList_Erase_45E770(X86Context& c) {
    Push(c, c.ebx);  // 0017CEA0 push ebx
    Push(c, c.esi);  // 0017CEA1 push esi
    c.esi = R32(c.esp + 0x10u);  // 0017CEA2 mov esi, [esp+0x10]
    c.ebx = R32(c.esi);  // 0017CEA6 mov ebx, [esi]
    Push(c, c.edi);  // 0017CEA8 push edi
    c.edi = c.ecx;  // 0017CEA9 mov edi, ecx
    if (c.esi != R32(c.edi + 0x4u)) {  // 0017CEAE jz 0x0017CED6
        c.eax = R32(c.esi + 0x4u);  // 0017CEB0 mov eax, [esi+0x04]
        c.ecx = R32(c.esi);  // 0017CEB3 mov ecx, [esi]
        W32(c.eax, c.ecx);  // 0017CEB5 mov [eax], ecx
        c.edx = R32(c.esi);  // 0017CEB7 mov edx, [esi]
        c.eax = R32(c.esi + 0x4u);  // 0017CEB9 mov eax, [esi+0x04]
        c.ecx = c.esi;  // 0017CEBC mov ecx, esi
        W32(c.edx + 0x4u, c.eax);  // 0017CEBE mov [edx+0x04], eax
        CallAt(c, 0x0045E770, 0x0017CEC6);  // 0017CEC1 call 0x0045E770
        Push(c, c.esi);  // 0017CEC6 push esi
        CallAt(c, 0x002F5E10, 0x0017CECC);  // 0017CEC7 call 0x002F5E10
        c.eax = R32(c.edi + 0x8u);  // 0017CECC mov eax, [edi+0x08]
        c.esp = c.esp + 0x4u;  // 0017CECF add esp, 0x04
        c.eax = c.eax - 1u;  // 0017CED2 dec eax
        W32(c.edi + 0x8u, c.eax);  // 0017CED3 mov [edi+0x08], eax
    }
    c.eax = R32(c.esp + 0x10u);  // 0017CED6 mov eax, [esp+0x10]
    c.edi = Pop(c);  // 0017CEDA pop edi
    c.esi = Pop(c);  // 0017CEDB pop esi
    W32(c.eax, c.ebx);  // 0017CEDC mov [eax], ebx
    c.ebx = Pop(c);  // 0017CEDE pop ebx
    return Ret(c, 0x8);  // 0017CEDF ret 0x08
}

// ScrList_Erase_45F600 (0017EC00): unlinks a node from a script list, destroys it (0x45F600), frees it (0x2F5E10), counts it out and returns the next
void ScrList_Erase_45F600(X86Context& c) {
    Push(c, c.ebx);  // 0017EC00 push ebx
    Push(c, c.esi);  // 0017EC01 push esi
    c.esi = R32(c.esp + 0x10u);  // 0017EC02 mov esi, [esp+0x10]
    c.ebx = R32(c.esi);  // 0017EC06 mov ebx, [esi]
    Push(c, c.edi);  // 0017EC08 push edi
    c.edi = c.ecx;  // 0017EC09 mov edi, ecx
    if (c.esi != R32(c.edi + 0x4u)) {  // 0017EC0E jz 0x0017EC36
        c.eax = R32(c.esi + 0x4u);  // 0017EC10 mov eax, [esi+0x04]
        c.ecx = R32(c.esi);  // 0017EC13 mov ecx, [esi]
        W32(c.eax, c.ecx);  // 0017EC15 mov [eax], ecx
        c.edx = R32(c.esi);  // 0017EC17 mov edx, [esi]
        c.eax = R32(c.esi + 0x4u);  // 0017EC19 mov eax, [esi+0x04]
        c.ecx = c.esi;  // 0017EC1C mov ecx, esi
        W32(c.edx + 0x4u, c.eax);  // 0017EC1E mov [edx+0x04], eax
        CallAt(c, 0x0045F600, 0x0017EC26);  // 0017EC21 call 0x0045F600
        Push(c, c.esi);  // 0017EC26 push esi
        CallAt(c, 0x002F5E10, 0x0017EC2C);  // 0017EC27 call 0x002F5E10
        c.eax = R32(c.edi + 0x8u);  // 0017EC2C mov eax, [edi+0x08]
        c.esp = c.esp + 0x4u;  // 0017EC2F add esp, 0x04
        c.eax = c.eax - 1u;  // 0017EC32 dec eax
        W32(c.edi + 0x8u, c.eax);  // 0017EC33 mov [edi+0x08], eax
    }
    c.eax = R32(c.esp + 0x10u);  // 0017EC36 mov eax, [esp+0x10]
    c.edi = Pop(c);  // 0017EC3A pop edi
    c.esi = Pop(c);  // 0017EC3B pop esi
    W32(c.eax, c.ebx);  // 0017EC3C mov [eax], ebx
    c.ebx = Pop(c);  // 0017EC3E pop ebx
    return Ret(c, 0x8);  // 0017EC3F ret 0x08
}

// ScrArray40_At (0017F2E0): the address of element n (0x28 bytes each) of a script array, grown (0x17EEC0) when n is past its size
void ScrArray40_At(X86Context& c) {
    Push(c, c.esi);  // 0017F2E0 push esi
    c.esi = R32(c.esp + 0x8u);  // 0017F2E1 mov esi, [esp+0x08]
    Push(c, c.edi);  // 0017F2E5 push edi
    c.edi = c.ecx;  // 0017F2E6 mov edi, ecx
    if (c.esi < R32(c.edi + 0x8u)) {  // 0017F2EB jnb 0x0017F2FA
        c.ecx = R32(c.edi);  // 0017F2ED mov ecx, [edi]
        c.eax = c.esi + c.esi * 4;  // 0017F2EF lea eax, [esi+esi*4]
        c.edi = Pop(c);  // 0017F2F2 pop edi
        c.eax = c.ecx + c.eax * 8;  // 0017F2F3 lea eax, [ecx+eax*8]
        c.esi = Pop(c);  // 0017F2F6 pop esi
        return Ret(c, 0x4);  // 0017F2F7 ret 0x04
    }
    c.edx = c.esi + 0x4u;  // 0017F2FA lea edx, [esi+0x04]
    Push(c, c.edx);  // 0017F2FD push edx
    c.eax = c.esi + 0x1u;  // 0017F2FE lea eax, [esi+0x01]
    Push(c, c.eax);  // 0017F301 push eax
    c.ecx = c.edi;  // 0017F302 mov ecx, edi
    CallAt(c, 0x0017EEC0, 0x0017F309);  // 0017F304 call 0x0017EEC0
    c.edx = R32(c.edi);  // 0017F309 mov edx, [edi]
    c.ecx = c.esi + c.esi * 4;  // 0017F30B lea ecx, [esi+esi*4]
    c.edi = Pop(c);  // 0017F30E pop edi
    c.eax = c.edx + c.ecx * 8;  // 0017F30F lea eax, [edx+ecx*8]
    c.esi = Pop(c);  // 0017F312 pop esi
    return Ret(c, 0x4);  // 0017F313 ret 0x04
}

// ScrList_Erase_4610D0 (0017F440): unlinks a node from a script list, destroys it (0x4610D0), frees it (0x2F5E10), counts it out and returns the next
void ScrList_Erase_4610D0(X86Context& c) {
    Push(c, c.ebx);  // 0017F440 push ebx
    Push(c, c.esi);  // 0017F441 push esi
    c.esi = R32(c.esp + 0x10u);  // 0017F442 mov esi, [esp+0x10]
    c.ebx = R32(c.esi);  // 0017F446 mov ebx, [esi]
    Push(c, c.edi);  // 0017F448 push edi
    c.edi = c.ecx;  // 0017F449 mov edi, ecx
    if (c.esi != R32(c.edi + 0x4u)) {  // 0017F44E jz 0x0017F476
        c.eax = R32(c.esi + 0x4u);  // 0017F450 mov eax, [esi+0x04]
        c.ecx = R32(c.esi);  // 0017F453 mov ecx, [esi]
        W32(c.eax, c.ecx);  // 0017F455 mov [eax], ecx
        c.edx = R32(c.esi);  // 0017F457 mov edx, [esi]
        c.eax = R32(c.esi + 0x4u);  // 0017F459 mov eax, [esi+0x04]
        c.ecx = c.esi;  // 0017F45C mov ecx, esi
        W32(c.edx + 0x4u, c.eax);  // 0017F45E mov [edx+0x04], eax
        CallAt(c, 0x004610D0, 0x0017F466);  // 0017F461 call 0x004610D0
        Push(c, c.esi);  // 0017F466 push esi
        CallAt(c, 0x002F5E10, 0x0017F46C);  // 0017F467 call 0x002F5E10
        c.eax = R32(c.edi + 0x8u);  // 0017F46C mov eax, [edi+0x08]
        c.esp = c.esp + 0x4u;  // 0017F46F add esp, 0x04
        c.eax = c.eax - 1u;  // 0017F472 dec eax
        W32(c.edi + 0x8u, c.eax);  // 0017F473 mov [edi+0x08], eax
    }
    c.eax = R32(c.esp + 0x10u);  // 0017F476 mov eax, [esp+0x10]
    c.edi = Pop(c);  // 0017F47A pop edi
    c.esi = Pop(c);  // 0017F47B pop esi
    W32(c.eax, c.ebx);  // 0017F47C mov [eax], ebx
    c.ebx = Pop(c);  // 0017F47E pop ebx
    return Ret(c, 0x8);  // 0017F47F ret 0x08
}

// ScrList_Erase_4614D0 (0017F490): unlinks a node from a script list, destroys it (0x4614D0), frees it (0x2F5E10), counts it out and returns the next
void ScrList_Erase_4614D0(X86Context& c) {
    Push(c, c.ebx);  // 0017F490 push ebx
    Push(c, c.esi);  // 0017F491 push esi
    c.esi = R32(c.esp + 0x10u);  // 0017F492 mov esi, [esp+0x10]
    c.ebx = R32(c.esi);  // 0017F496 mov ebx, [esi]
    Push(c, c.edi);  // 0017F498 push edi
    c.edi = c.ecx;  // 0017F499 mov edi, ecx
    if (c.esi != R32(c.edi + 0x4u)) {  // 0017F49E jz 0x0017F4C6
        c.eax = R32(c.esi + 0x4u);  // 0017F4A0 mov eax, [esi+0x04]
        c.ecx = R32(c.esi);  // 0017F4A3 mov ecx, [esi]
        W32(c.eax, c.ecx);  // 0017F4A5 mov [eax], ecx
        c.edx = R32(c.esi);  // 0017F4A7 mov edx, [esi]
        c.eax = R32(c.esi + 0x4u);  // 0017F4A9 mov eax, [esi+0x04]
        c.ecx = c.esi;  // 0017F4AC mov ecx, esi
        W32(c.edx + 0x4u, c.eax);  // 0017F4AE mov [edx+0x04], eax
        CallAt(c, 0x004614D0, 0x0017F4B6);  // 0017F4B1 call 0x004614D0
        Push(c, c.esi);  // 0017F4B6 push esi
        CallAt(c, 0x002F5E10, 0x0017F4BC);  // 0017F4B7 call 0x002F5E10
        c.eax = R32(c.edi + 0x8u);  // 0017F4BC mov eax, [edi+0x08]
        c.esp = c.esp + 0x4u;  // 0017F4BF add esp, 0x04
        c.eax = c.eax - 1u;  // 0017F4C2 dec eax
        W32(c.edi + 0x8u, c.eax);  // 0017F4C3 mov [edi+0x08], eax
    }
    c.eax = R32(c.esp + 0x10u);  // 0017F4C6 mov eax, [esp+0x10]
    c.edi = Pop(c);  // 0017F4CA pop edi
    c.esi = Pop(c);  // 0017F4CB pop esi
    W32(c.eax, c.ebx);  // 0017F4CC mov [eax], ebx
    c.ebx = Pop(c);  // 0017F4CE pop ebx
    return Ret(c, 0x8);  // 0017F4CF ret 0x08
}
}  // namespace

DECOMP_FUNC(0017A550) { decomp::ScrFunctor824458_Construct(ctx); }
DECOMP_FUNC(0017A5C0) { decomp::ScrFunctor824458_Run(ctx); }
DECOMP_FUNC(0017A600) { decomp::ScrFunctor3_Run(ctx); }
DECOMP_FUNC(0017A720) { decomp::ScrFunctor5_Run(ctx); }
DECOMP_FUNC(0017A740) { decomp::ScrFunctor824494_Construct(ctx); }
DECOMP_FUNC(0017A7E0) { decomp::ScrFunctor824494_Run(ctx); }
DECOMP_FUNC(0017A870) { decomp::ScrFunctor8244B8_Construct(ctx); }
DECOMP_FUNC(0017A900) { decomp::ScrFunctor8244B8_Run(ctx); }
DECOMP_FUNC(0017A9A0) { decomp::ScrFunctor8244C4_Construct(ctx); }
DECOMP_FUNC(0017AA00) { decomp::ScrFunctor8244C4_Run(ctx); }
DECOMP_FUNC(0017AA40) { decomp::ScrFunctor8244D0_Construct(ctx); }
DECOMP_FUNC(0017AAC0) { decomp::ScrFunctor8244D0_Run(ctx); }
DECOMP_FUNC(0017AC70) { decomp::ScrArgs5_Init(ctx); }
DECOMP_FUNC(0017AD50) { decomp::ScrArgs5_Copy(ctx); }
DECOMP_FUNC(0017B6A0) { decomp::ScrFunctor_Destroy_Str10(ctx); }
DECOMP_FUNC(0017B710) { decomp::ScrFunctor_Destroy_Str14(ctx); }
DECOMP_FUNC(0017B7F0) { decomp::ScrFunctor_Destroy_Str18(ctx); }
DECOMP_FUNC(0017B860) { decomp::ScrFunctor_Destroy_StrF4Args10(ctx); }
DECOMP_FUNC(0017B8E0) { decomp::ScrFunctor_Destroy_ArgsC(ctx); }
DECOMP_FUNC(0017B950) { decomp::ScrFunctor_Destroy_Str14StrC(ctx); }
DECOMP_FUNC(0017BBE0) { decomp::ScrFunctorArgs5_Run(ctx); }
DECOMP_FUNC(0017BE40) { decomp::ScrArray24_At(ctx); }
DECOMP_FUNC(0017C050) { decomp::ScrArray8_At(ctx); }
DECOMP_FUNC(0017C1B0) { decomp::ScrFunctorVec_Run(ctx); }
DECOMP_FUNC(0017C770) { decomp::ScrFunctor82494C_Construct(ctx); }
DECOMP_FUNC(0017C830) { decomp::ScrFunctor824958_Construct(ctx); }
DECOMP_FUNC(0017CA10) { decomp::ScrTable_GetCopy_E337F297(ctx); }
DECOMP_FUNC(0017CA40) { decomp::ScrFunctor82494C_Run(ctx); }
DECOMP_FUNC(0017CAF0) { decomp::ScrFunctor824958_Run(ctx); }
DECOMP_FUNC(0017CEA0) { decomp::ScrList_Erase_45E770(ctx); }
DECOMP_FUNC(0017EC00) { decomp::ScrList_Erase_45F600(ctx); }
DECOMP_FUNC(0017F2E0) { decomp::ScrArray40_At(ctx); }
DECOMP_FUNC(0017F440) { decomp::ScrList_Erase_4610D0(ctx); }
DECOMP_FUNC(0017F490) { decomp::ScrList_Erase_4614D0(ctx); }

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

}  // namespace
}  // namespace
namespace decomp::exact {
// Msg_EmptyUnused_2AA840 (002AA840)
static void Msg_EmptyUnused_2AA840(X86Context& c) {
    return Ret(c);  // 002AA840 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002AA840) { decomp::exact::Msg_EmptyUnused_2AA840(ctx); }
namespace decomp::exact {
// Msg_EmptyUnused_2AA850 (002AA850)
static void Msg_EmptyUnused_2AA850(X86Context& c) {
    return Ret(c);  // 002AA850 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002AA850) { decomp::exact::Msg_EmptyUnused_2AA850(ctx); }
namespace decomp::exact {
// Msg_EmptyUnused_2AA860 (002AA860)
static void Msg_EmptyUnused_2AA860(X86Context& c) {
    return Ret(c);  // 002AA860 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002AA860) { decomp::exact::Msg_EmptyUnused_2AA860(ctx); }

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

// Com_GetRealEvent (00299890): the next event (into ebx) from the journal file (com_journal 2) or the system
// (Sys_GetEvent, written to the journal when com_journal is 1); ebx returned (in: EBX)
void Com_GetRealEvent(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x30u;
    Push(c, c.esi);
    c.esi = R32(0x940A00u);
    ua = R32(c.esi + 0x20u); ub = 0x2u;
    Push(c, c.edi);
    if (ua == ub) {
        c.eax = R32(0x93FCE0u);
        Push(c, c.eax);
        c.ecx = c.esp + 0xCu;
        Push(c, 0x18u);
        Push(c, c.ecx);
        CallAt(c, 0x00297AF0, 0x002998B3);
        c.esp = c.esp + 0xCu;
        if (c.eax != 0x18u) {
            Push(c, 0x837F34u);
            Push(c, 0x0u);
            CallAt(c, 0x002938F0, 0x002998C7);
            c.esp = c.esp + 0x8u;
        }
        c.ecx = R32(c.esp + 0x18u);
        if (c.ecx == 0) goto loc_002999B1;
        Push(c, c.ecx);
        c.edi = c.ecx;
        CallAt(c, 0x00042C10, 0x002998DE);
        Push(c, c.edi);
        c.esi = c.eax;
        Push(c, 0x0u);
        Push(c, c.esi);
        CallAt(c, 0x002971A0, 0x002998E9);
        c.edx = R32(0x93FCE0u);
        c.eax = R32(c.esp + 0x28u);
        Push(c, c.edx);
        Push(c, c.eax);
        Push(c, c.esi);
        W32(c.esp + 0x38u, c.esi);
        CallAt(c, 0x00297AF0, 0x002998FF);
        c.ecx = R32(c.esp + 0x34u);
        c.esp = c.esp + 0x1Cu;
        if (c.eax == c.ecx) goto loc_002999B1;
        Push(c, 0x837F34u);
        goto loc_002999A3;
    }
    c.edi = c.esp + 0x20u;
    CallAt(c, 0x00222F20, 0x00299921);
    c.ecx = R32(c.eax);
    W32(c.esp + 0x8u, c.ecx);
    c.edx = R32(c.eax + 0x4u);
    W32(c.esp + 0xCu, c.edx);
    c.ecx = R32(c.eax + 0x8u);
    W32(c.esp + 0x10u, c.ecx);
    c.edx = R32(c.eax + 0xCu);
    W32(c.esp + 0x14u, c.edx);
    c.ecx = R32(c.eax + 0x10u);
    W32(c.esp + 0x18u, c.ecx);
    c.eax = R32(c.eax + 0x14u);
    W32(c.esp + 0x1Cu, c.eax);
    if (R32(c.esi + 0x20u) != 0x1u) goto loc_002999B1;
    c.ecx = R32(0x93FCE0u);
    Push(c, c.ecx);
    c.edx = c.esp + 0xCu;
    Push(c, 0x18u);
    Push(c, c.edx);
    CallAt(c, 0x00297A60, 0x00299963);
    c.esp = c.esp + 0xCu;
    if (c.eax != 0x18u) {
        Push(c, 0x837D40u);
        Push(c, 0x0u);
        CallAt(c, 0x002938F0, 0x00299977);
        c.esp = c.esp + 0x8u;
    }
    c.ecx = R32(c.esp + 0x18u);
    if (c.ecx == 0) goto loc_002999B1;
    c.eax = R32(0x93FCE0u);
    Push(c, c.eax);
    Push(c, c.ecx);
    c.ecx = R32(c.esp + 0x24u);
    Push(c, c.ecx);
    CallAt(c, 0x00297A60, 0x00299993);
    c.ecx = R32(c.esp + 0x24u);
    c.esp = c.esp + 0xCu;
    if (c.eax == c.ecx) goto loc_002999B1;
    Push(c, 0x837D40u);
loc_002999A3:
    Push(c, 0x0u);
    CallAt(c, 0x002938F0, 0x002999AA);
    c.ecx = R32(c.esp + 0x20u);
    c.esp = c.esp + 0x8u;
loc_002999B1:
    c.eax = R32(c.esp + 0x8u);
    c.edx = c.ebx;
    W32(c.edx, c.eax);
    c.eax = R32(c.esp + 0xCu);
    W32(c.edx + 0x4u, c.eax);
    c.eax = R32(c.esp + 0x10u);
    W32(c.edx + 0x8u, c.eax);
    c.eax = R32(c.esp + 0x14u);
    W32(c.edx + 0xCu, c.eax);
    W32(c.edx + 0x10u, c.ecx);
    c.ecx = R32(c.esp + 0x1Cu);
    c.edi = Pop(c);
    W32(c.edx + 0x14u, c.ecx);
    c.eax = c.ebx;
    c.esi = Pop(c);
    c.esp = c.esp + 0x30u;
    return Ret(c);
}

}  // namespace
}  // namespace
namespace decomp::exact {
// BoxOnPlaneSide_Signbits0 (00293EF8): a case of BoxOnPlaneSide (0x293E70, the jump table at 0x98AD78): the two
// distances of a box (ebx, ecx) from a plane (edx) whose normal has sign bits 0, on x87, compared with its distance:
// 1 front, 2 back, 3 both (in: EBX, EDX, ECX, EAX)
static void BoxOnPlaneSide_Signbits0(X86Context& c) {
    { uint32_t ea = (uint32_t)(c.ebx); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00293EF8 fmul [ebx]
    x87_push(c, double(F(c.edx + 0x4u)));  // 00293EFA fld [edx+0x04]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 2); ST(c, 2) = t; }  // 00293EFD fxch st2
    { uint32_t ea = (uint32_t)(c.ecx); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00293EFF fmul [ecx]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 2); ST(c, 2) = t; }  // 00293F01 fxch st2
    { double v = ST(c, 0); x87_push(c, v); }  // 00293F03 fld st0
    { uint32_t ea = (uint32_t)(c.ebx + 0x4u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00293F05 fmul [ebx+0x04]
    x87_push(c, double(F(c.edx + 0x8u)));  // 00293F08 fld [edx+0x08]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 2); ST(c, 2) = t; }  // 00293F0B fxch st2
    { uint32_t ea = (uint32_t)(c.ecx + 0x4u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00293F0D fmul [ecx+0x04]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 2); ST(c, 2) = t; }  // 00293F10 fxch st2
    { double v = ST(c, 0); x87_push(c, v); }  // 00293F12 fld st0
    { uint32_t ea = (uint32_t)(c.ebx + 0x8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00293F14 fmul [ebx+0x08]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 5); ST(c, 5) = t; }  // 00293F17 fxch st5
    { double s = ST(c, 0); double d = ST(c, 3); ST(c, 3) = x87_prec(c, X87Add(d, s)); x87_pop(c); }  // 00293F19 faddp st3, st0
    { uint32_t ea = (uint32_t)(c.ecx + 0x8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00293F1B fmul [ecx+0x08]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 00293F1E fxch st1
    { double s = ST(c, 0); double d = ST(c, 3); ST(c, 3) = x87_prec(c, X87Add(d, s)); x87_pop(c); }  // 00293F20 faddp st3, st0
    { double t = ST(c, 0); ST(c, 0) = ST(c, 3); ST(c, 3) = t; }  // 00293F22 fxch st3
    { double s = ST(c, 0); double d = ST(c, 2); ST(c, 2) = x87_prec(c, X87Add(d, s)); x87_pop(c); }  // 00293F24 faddp st2, st0
    goto loc_00294085;  // 00293F26 jmp 0x00294085
loc_00294085:
    { double s = ST(c, 0); double d = ST(c, 2); ST(c, 2) = x87_prec(c, X87Add(d, s)); x87_pop(c); }  // 00294085 faddp st2, st0
    { uint32_t ea = (uint32_t)(c.edx + 0xCu); x87_compare(c, ST(c, 0), (double)kernel::G<float>(ea)); x87_pop(c); }  // 00294087 fcomp [edx+0x0C]
    c.ecx = 0u;  // 0029408A xor ecx, ecx
    { c.eax = (c.eax & 0xFFFF0000u) | x87_status(c); }  // 0029408C fnstsw ax
    { uint32_t ea = (uint32_t)(c.edx + 0xCu); x87_compare(c, ST(c, 0), (double)kernel::G<float>(ea)); x87_pop(c); }  // 0029408E fcomp [edx+0x0C]
    SetHigh8(c.eax, ((c.eax >> 8) & 0xFF) & 0x1u);  // 00294091 and ah, 0x01
    SetHigh8(c.eax, ((c.eax >> 8) & 0xFF) ^ 0x1u);  // 00294094 xor ah, 0x01
    SetLow8(c.ecx, (c.ecx & 0xFF) + ((c.eax >> 8) & 0xFF));  // 00294097 add cl, ah
    { c.eax = (c.eax & 0xFFFF0000u) | x87_status(c); }  // 00294099 fnstsw ax
    SetHigh8(c.eax, ((c.eax >> 8) & 0xFF) & 0x1u);  // 0029409B and ah, 0x01
    SetHigh8(c.eax, ((c.eax >> 8) & 0xFF) + ((c.eax >> 8) & 0xFF));  // 0029409E add ah, ah
    SetLow8(c.ecx, (c.ecx & 0xFF) + ((c.eax >> 8) & 0xFF));  // 002940A0 add cl, ah
    c.ebx = Pop(c);  // 002940A2 pop ebx
    c.eax = c.ecx;  // 002940A3 mov eax, ecx
    return Ret(c);  // 002940A5 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(00293EF8) { decomp::exact::BoxOnPlaneSide_Signbits0(ctx); }
namespace decomp::exact {
// BoxOnPlaneSide_Signbits1 (00293F2B): the same for sign bits 1 (x negative) (in: ECX, EDX, EBX, EAX)
static void BoxOnPlaneSide_Signbits1(X86Context& c) {
    { uint32_t ea = (uint32_t)(c.ecx); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00293F2B fmul [ecx]
    x87_push(c, double(F(c.edx + 0x4u)));  // 00293F2D fld [edx+0x04]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 2); ST(c, 2) = t; }  // 00293F30 fxch st2
    { uint32_t ea = (uint32_t)(c.ebx); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00293F32 fmul [ebx]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 2); ST(c, 2) = t; }  // 00293F34 fxch st2
    { double v = ST(c, 0); x87_push(c, v); }  // 00293F36 fld st0
    { uint32_t ea = (uint32_t)(c.ebx + 0x4u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00293F38 fmul [ebx+0x04]
    x87_push(c, double(F(c.edx + 0x8u)));  // 00293F3B fld [edx+0x08]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 2); ST(c, 2) = t; }  // 00293F3E fxch st2
    { uint32_t ea = (uint32_t)(c.ecx + 0x4u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00293F40 fmul [ecx+0x04]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 2); ST(c, 2) = t; }  // 00293F43 fxch st2
    { double v = ST(c, 0); x87_push(c, v); }  // 00293F45 fld st0
    { uint32_t ea = (uint32_t)(c.ebx + 0x8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00293F47 fmul [ebx+0x08]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 5); ST(c, 5) = t; }  // 00293F4A fxch st5
    { double s = ST(c, 0); double d = ST(c, 3); ST(c, 3) = x87_prec(c, X87Add(d, s)); x87_pop(c); }  // 00293F4C faddp st3, st0
    { uint32_t ea = (uint32_t)(c.ecx + 0x8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00293F4E fmul [ecx+0x08]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 00293F51 fxch st1
    { double s = ST(c, 0); double d = ST(c, 3); ST(c, 3) = x87_prec(c, X87Add(d, s)); x87_pop(c); }  // 00293F53 faddp st3, st0
    { double t = ST(c, 0); ST(c, 0) = ST(c, 3); ST(c, 3) = t; }  // 00293F55 fxch st3
    { double s = ST(c, 0); double d = ST(c, 2); ST(c, 2) = x87_prec(c, X87Add(d, s)); x87_pop(c); }  // 00293F57 faddp st2, st0
    goto loc_00294085;  // 00293F59 jmp 0x00294085
loc_00294085:
    { double s = ST(c, 0); double d = ST(c, 2); ST(c, 2) = x87_prec(c, X87Add(d, s)); x87_pop(c); }  // 00294085 faddp st2, st0
    { uint32_t ea = (uint32_t)(c.edx + 0xCu); x87_compare(c, ST(c, 0), (double)kernel::G<float>(ea)); x87_pop(c); }  // 00294087 fcomp [edx+0x0C]
    c.ecx = 0u;  // 0029408A xor ecx, ecx
    { c.eax = (c.eax & 0xFFFF0000u) | x87_status(c); }  // 0029408C fnstsw ax
    { uint32_t ea = (uint32_t)(c.edx + 0xCu); x87_compare(c, ST(c, 0), (double)kernel::G<float>(ea)); x87_pop(c); }  // 0029408E fcomp [edx+0x0C]
    SetHigh8(c.eax, ((c.eax >> 8) & 0xFF) & 0x1u);  // 00294091 and ah, 0x01
    SetHigh8(c.eax, ((c.eax >> 8) & 0xFF) ^ 0x1u);  // 00294094 xor ah, 0x01
    SetLow8(c.ecx, (c.ecx & 0xFF) + ((c.eax >> 8) & 0xFF));  // 00294097 add cl, ah
    { c.eax = (c.eax & 0xFFFF0000u) | x87_status(c); }  // 00294099 fnstsw ax
    SetHigh8(c.eax, ((c.eax >> 8) & 0xFF) & 0x1u);  // 0029409B and ah, 0x01
    SetHigh8(c.eax, ((c.eax >> 8) & 0xFF) + ((c.eax >> 8) & 0xFF));  // 0029409E add ah, ah
    SetLow8(c.ecx, (c.ecx & 0xFF) + ((c.eax >> 8) & 0xFF));  // 002940A0 add cl, ah
    c.ebx = Pop(c);  // 002940A2 pop ebx
    c.eax = c.ecx;  // 002940A3 mov eax, ecx
    return Ret(c);  // 002940A5 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(00293F2B) { decomp::exact::BoxOnPlaneSide_Signbits1(ctx); }
namespace decomp::exact {
// BoxOnPlaneSide_Signbits2 (00293F5E): the same for sign bits 2 (y negative) (in: EBX, EDX, ECX, EAX)
static void BoxOnPlaneSide_Signbits2(X86Context& c) {
    { uint32_t ea = (uint32_t)(c.ebx); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00293F5E fmul [ebx]
    x87_push(c, double(F(c.edx + 0x4u)));  // 00293F60 fld [edx+0x04]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 2); ST(c, 2) = t; }  // 00293F63 fxch st2
    { uint32_t ea = (uint32_t)(c.ecx); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00293F65 fmul [ecx]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 2); ST(c, 2) = t; }  // 00293F67 fxch st2
    { double v = ST(c, 0); x87_push(c, v); }  // 00293F69 fld st0
    { uint32_t ea = (uint32_t)(c.ecx + 0x4u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00293F6B fmul [ecx+0x04]
    x87_push(c, double(F(c.edx + 0x8u)));  // 00293F6E fld [edx+0x08]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 2); ST(c, 2) = t; }  // 00293F71 fxch st2
    { uint32_t ea = (uint32_t)(c.ebx + 0x4u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00293F73 fmul [ebx+0x04]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 2); ST(c, 2) = t; }  // 00293F76 fxch st2
    { double v = ST(c, 0); x87_push(c, v); }  // 00293F78 fld st0
    { uint32_t ea = (uint32_t)(c.ebx + 0x8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00293F7A fmul [ebx+0x08]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 5); ST(c, 5) = t; }  // 00293F7D fxch st5
    { double s = ST(c, 0); double d = ST(c, 3); ST(c, 3) = x87_prec(c, X87Add(d, s)); x87_pop(c); }  // 00293F7F faddp st3, st0
    { uint32_t ea = (uint32_t)(c.ecx + 0x8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00293F81 fmul [ecx+0x08]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 00293F84 fxch st1
    { double s = ST(c, 0); double d = ST(c, 3); ST(c, 3) = x87_prec(c, X87Add(d, s)); x87_pop(c); }  // 00293F86 faddp st3, st0
    { double t = ST(c, 0); ST(c, 0) = ST(c, 3); ST(c, 3) = t; }  // 00293F88 fxch st3
    { double s = ST(c, 0); double d = ST(c, 2); ST(c, 2) = x87_prec(c, X87Add(d, s)); x87_pop(c); }  // 00293F8A faddp st2, st0
    goto loc_00294085;  // 00293F8C jmp 0x00294085
loc_00294085:
    { double s = ST(c, 0); double d = ST(c, 2); ST(c, 2) = x87_prec(c, X87Add(d, s)); x87_pop(c); }  // 00294085 faddp st2, st0
    { uint32_t ea = (uint32_t)(c.edx + 0xCu); x87_compare(c, ST(c, 0), (double)kernel::G<float>(ea)); x87_pop(c); }  // 00294087 fcomp [edx+0x0C]
    c.ecx = 0u;  // 0029408A xor ecx, ecx
    { c.eax = (c.eax & 0xFFFF0000u) | x87_status(c); }  // 0029408C fnstsw ax
    { uint32_t ea = (uint32_t)(c.edx + 0xCu); x87_compare(c, ST(c, 0), (double)kernel::G<float>(ea)); x87_pop(c); }  // 0029408E fcomp [edx+0x0C]
    SetHigh8(c.eax, ((c.eax >> 8) & 0xFF) & 0x1u);  // 00294091 and ah, 0x01
    SetHigh8(c.eax, ((c.eax >> 8) & 0xFF) ^ 0x1u);  // 00294094 xor ah, 0x01
    SetLow8(c.ecx, (c.ecx & 0xFF) + ((c.eax >> 8) & 0xFF));  // 00294097 add cl, ah
    { c.eax = (c.eax & 0xFFFF0000u) | x87_status(c); }  // 00294099 fnstsw ax
    SetHigh8(c.eax, ((c.eax >> 8) & 0xFF) & 0x1u);  // 0029409B and ah, 0x01
    SetHigh8(c.eax, ((c.eax >> 8) & 0xFF) + ((c.eax >> 8) & 0xFF));  // 0029409E add ah, ah
    SetLow8(c.ecx, (c.ecx & 0xFF) + ((c.eax >> 8) & 0xFF));  // 002940A0 add cl, ah
    c.ebx = Pop(c);  // 002940A2 pop ebx
    c.eax = c.ecx;  // 002940A3 mov eax, ecx
    return Ret(c);  // 002940A5 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(00293F5E) { decomp::exact::BoxOnPlaneSide_Signbits2(ctx); }
namespace decomp::exact {
// BoxOnPlaneSide_Signbits3 (00293F91): the same for sign bits 3 (x and y negative) (in: ECX, EDX, EBX, EAX)
static void BoxOnPlaneSide_Signbits3(X86Context& c) {
    { uint32_t ea = (uint32_t)(c.ecx); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00293F91 fmul [ecx]
    x87_push(c, double(F(c.edx + 0x4u)));  // 00293F93 fld [edx+0x04]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 2); ST(c, 2) = t; }  // 00293F96 fxch st2
    { uint32_t ea = (uint32_t)(c.ebx); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00293F98 fmul [ebx]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 2); ST(c, 2) = t; }  // 00293F9A fxch st2
    { double v = ST(c, 0); x87_push(c, v); }  // 00293F9C fld st0
    { uint32_t ea = (uint32_t)(c.ecx + 0x4u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00293F9E fmul [ecx+0x04]
    x87_push(c, double(F(c.edx + 0x8u)));  // 00293FA1 fld [edx+0x08]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 2); ST(c, 2) = t; }  // 00293FA4 fxch st2
    { uint32_t ea = (uint32_t)(c.ebx + 0x4u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00293FA6 fmul [ebx+0x04]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 2); ST(c, 2) = t; }  // 00293FA9 fxch st2
    { double v = ST(c, 0); x87_push(c, v); }  // 00293FAB fld st0
    { uint32_t ea = (uint32_t)(c.ebx + 0x8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00293FAD fmul [ebx+0x08]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 5); ST(c, 5) = t; }  // 00293FB0 fxch st5
    { double s = ST(c, 0); double d = ST(c, 3); ST(c, 3) = x87_prec(c, X87Add(d, s)); x87_pop(c); }  // 00293FB2 faddp st3, st0
    { uint32_t ea = (uint32_t)(c.ecx + 0x8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00293FB4 fmul [ecx+0x08]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 00293FB7 fxch st1
    { double s = ST(c, 0); double d = ST(c, 3); ST(c, 3) = x87_prec(c, X87Add(d, s)); x87_pop(c); }  // 00293FB9 faddp st3, st0
    { double t = ST(c, 0); ST(c, 0) = ST(c, 3); ST(c, 3) = t; }  // 00293FBB fxch st3
    { double s = ST(c, 0); double d = ST(c, 2); ST(c, 2) = x87_prec(c, X87Add(d, s)); x87_pop(c); }  // 00293FBD faddp st2, st0
    goto loc_00294085;  // 00293FBF jmp 0x00294085
loc_00294085:
    { double s = ST(c, 0); double d = ST(c, 2); ST(c, 2) = x87_prec(c, X87Add(d, s)); x87_pop(c); }  // 00294085 faddp st2, st0
    { uint32_t ea = (uint32_t)(c.edx + 0xCu); x87_compare(c, ST(c, 0), (double)kernel::G<float>(ea)); x87_pop(c); }  // 00294087 fcomp [edx+0x0C]
    c.ecx = 0u;  // 0029408A xor ecx, ecx
    { c.eax = (c.eax & 0xFFFF0000u) | x87_status(c); }  // 0029408C fnstsw ax
    { uint32_t ea = (uint32_t)(c.edx + 0xCu); x87_compare(c, ST(c, 0), (double)kernel::G<float>(ea)); x87_pop(c); }  // 0029408E fcomp [edx+0x0C]
    SetHigh8(c.eax, ((c.eax >> 8) & 0xFF) & 0x1u);  // 00294091 and ah, 0x01
    SetHigh8(c.eax, ((c.eax >> 8) & 0xFF) ^ 0x1u);  // 00294094 xor ah, 0x01
    SetLow8(c.ecx, (c.ecx & 0xFF) + ((c.eax >> 8) & 0xFF));  // 00294097 add cl, ah
    { c.eax = (c.eax & 0xFFFF0000u) | x87_status(c); }  // 00294099 fnstsw ax
    SetHigh8(c.eax, ((c.eax >> 8) & 0xFF) & 0x1u);  // 0029409B and ah, 0x01
    SetHigh8(c.eax, ((c.eax >> 8) & 0xFF) + ((c.eax >> 8) & 0xFF));  // 0029409E add ah, ah
    SetLow8(c.ecx, (c.ecx & 0xFF) + ((c.eax >> 8) & 0xFF));  // 002940A0 add cl, ah
    c.ebx = Pop(c);  // 002940A2 pop ebx
    c.eax = c.ecx;  // 002940A3 mov eax, ecx
    return Ret(c);  // 002940A5 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(00293F91) { decomp::exact::BoxOnPlaneSide_Signbits3(ctx); }
namespace decomp::exact {
// BoxOnPlaneSide_Signbits4 (00293FC4): the same for sign bits 4 (z negative) (in: EBX, EDX, ECX, EAX)
static void BoxOnPlaneSide_Signbits4(X86Context& c) {
    { uint32_t ea = (uint32_t)(c.ebx); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00293FC4 fmul [ebx]
    x87_push(c, double(F(c.edx + 0x4u)));  // 00293FC6 fld [edx+0x04]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 2); ST(c, 2) = t; }  // 00293FC9 fxch st2
    { uint32_t ea = (uint32_t)(c.ecx); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00293FCB fmul [ecx]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 2); ST(c, 2) = t; }  // 00293FCD fxch st2
    { double v = ST(c, 0); x87_push(c, v); }  // 00293FCF fld st0
    { uint32_t ea = (uint32_t)(c.ebx + 0x4u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00293FD1 fmul [ebx+0x04]
    x87_push(c, double(F(c.edx + 0x8u)));  // 00293FD4 fld [edx+0x08]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 2); ST(c, 2) = t; }  // 00293FD7 fxch st2
    { uint32_t ea = (uint32_t)(c.ecx + 0x4u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00293FD9 fmul [ecx+0x04]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 2); ST(c, 2) = t; }  // 00293FDC fxch st2
    { double v = ST(c, 0); x87_push(c, v); }  // 00293FDE fld st0
    { uint32_t ea = (uint32_t)(c.ecx + 0x8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00293FE0 fmul [ecx+0x08]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 5); ST(c, 5) = t; }  // 00293FE3 fxch st5
    { double s = ST(c, 0); double d = ST(c, 3); ST(c, 3) = x87_prec(c, X87Add(d, s)); x87_pop(c); }  // 00293FE5 faddp st3, st0
    { uint32_t ea = (uint32_t)(c.ebx + 0x8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00293FE7 fmul [ebx+0x08]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 00293FEA fxch st1
    { double s = ST(c, 0); double d = ST(c, 3); ST(c, 3) = x87_prec(c, X87Add(d, s)); x87_pop(c); }  // 00293FEC faddp st3, st0
    { double t = ST(c, 0); ST(c, 0) = ST(c, 3); ST(c, 3) = t; }  // 00293FEE fxch st3
    { double s = ST(c, 0); double d = ST(c, 2); ST(c, 2) = x87_prec(c, X87Add(d, s)); x87_pop(c); }  // 00293FF0 faddp st2, st0
    goto loc_00294085;  // 00293FF2 jmp 0x00294085
loc_00294085:
    { double s = ST(c, 0); double d = ST(c, 2); ST(c, 2) = x87_prec(c, X87Add(d, s)); x87_pop(c); }  // 00294085 faddp st2, st0
    { uint32_t ea = (uint32_t)(c.edx + 0xCu); x87_compare(c, ST(c, 0), (double)kernel::G<float>(ea)); x87_pop(c); }  // 00294087 fcomp [edx+0x0C]
    c.ecx = 0u;  // 0029408A xor ecx, ecx
    { c.eax = (c.eax & 0xFFFF0000u) | x87_status(c); }  // 0029408C fnstsw ax
    { uint32_t ea = (uint32_t)(c.edx + 0xCu); x87_compare(c, ST(c, 0), (double)kernel::G<float>(ea)); x87_pop(c); }  // 0029408E fcomp [edx+0x0C]
    SetHigh8(c.eax, ((c.eax >> 8) & 0xFF) & 0x1u);  // 00294091 and ah, 0x01
    SetHigh8(c.eax, ((c.eax >> 8) & 0xFF) ^ 0x1u);  // 00294094 xor ah, 0x01
    SetLow8(c.ecx, (c.ecx & 0xFF) + ((c.eax >> 8) & 0xFF));  // 00294097 add cl, ah
    { c.eax = (c.eax & 0xFFFF0000u) | x87_status(c); }  // 00294099 fnstsw ax
    SetHigh8(c.eax, ((c.eax >> 8) & 0xFF) & 0x1u);  // 0029409B and ah, 0x01
    SetHigh8(c.eax, ((c.eax >> 8) & 0xFF) + ((c.eax >> 8) & 0xFF));  // 0029409E add ah, ah
    SetLow8(c.ecx, (c.ecx & 0xFF) + ((c.eax >> 8) & 0xFF));  // 002940A0 add cl, ah
    c.ebx = Pop(c);  // 002940A2 pop ebx
    c.eax = c.ecx;  // 002940A3 mov eax, ecx
    return Ret(c);  // 002940A5 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(00293FC4) { decomp::exact::BoxOnPlaneSide_Signbits4(ctx); }
namespace decomp::exact {
// BoxOnPlaneSide_Signbits5 (00293FF7): the same for sign bits 5 (x and z negative) (in: ECX, EDX, EBX, EAX)
static void BoxOnPlaneSide_Signbits5(X86Context& c) {
    { uint32_t ea = (uint32_t)(c.ecx); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00293FF7 fmul [ecx]
    x87_push(c, double(F(c.edx + 0x4u)));  // 00293FF9 fld [edx+0x04]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 2); ST(c, 2) = t; }  // 00293FFC fxch st2
    { uint32_t ea = (uint32_t)(c.ebx); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00293FFE fmul [ebx]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 2); ST(c, 2) = t; }  // 00294000 fxch st2
    { double v = ST(c, 0); x87_push(c, v); }  // 00294002 fld st0
    { uint32_t ea = (uint32_t)(c.ebx + 0x4u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00294004 fmul [ebx+0x04]
    x87_push(c, double(F(c.edx + 0x8u)));  // 00294007 fld [edx+0x08]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 2); ST(c, 2) = t; }  // 0029400A fxch st2
    { uint32_t ea = (uint32_t)(c.ecx + 0x4u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0029400C fmul [ecx+0x04]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 2); ST(c, 2) = t; }  // 0029400F fxch st2
    { double v = ST(c, 0); x87_push(c, v); }  // 00294011 fld st0
    { uint32_t ea = (uint32_t)(c.ecx + 0x8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00294013 fmul [ecx+0x08]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 5); ST(c, 5) = t; }  // 00294016 fxch st5
    { double s = ST(c, 0); double d = ST(c, 3); ST(c, 3) = x87_prec(c, X87Add(d, s)); x87_pop(c); }  // 00294018 faddp st3, st0
    { uint32_t ea = (uint32_t)(c.ebx + 0x8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0029401A fmul [ebx+0x08]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 0029401D fxch st1
    { double s = ST(c, 0); double d = ST(c, 3); ST(c, 3) = x87_prec(c, X87Add(d, s)); x87_pop(c); }  // 0029401F faddp st3, st0
    { double t = ST(c, 0); ST(c, 0) = ST(c, 3); ST(c, 3) = t; }  // 00294021 fxch st3
    { double s = ST(c, 0); double d = ST(c, 2); ST(c, 2) = x87_prec(c, X87Add(d, s)); x87_pop(c); }  // 00294023 faddp st2, st0
    goto loc_00294085;  // 00294025 jmp 0x00294085
loc_00294085:
    { double s = ST(c, 0); double d = ST(c, 2); ST(c, 2) = x87_prec(c, X87Add(d, s)); x87_pop(c); }  // 00294085 faddp st2, st0
    { uint32_t ea = (uint32_t)(c.edx + 0xCu); x87_compare(c, ST(c, 0), (double)kernel::G<float>(ea)); x87_pop(c); }  // 00294087 fcomp [edx+0x0C]
    c.ecx = 0u;  // 0029408A xor ecx, ecx
    { c.eax = (c.eax & 0xFFFF0000u) | x87_status(c); }  // 0029408C fnstsw ax
    { uint32_t ea = (uint32_t)(c.edx + 0xCu); x87_compare(c, ST(c, 0), (double)kernel::G<float>(ea)); x87_pop(c); }  // 0029408E fcomp [edx+0x0C]
    SetHigh8(c.eax, ((c.eax >> 8) & 0xFF) & 0x1u);  // 00294091 and ah, 0x01
    SetHigh8(c.eax, ((c.eax >> 8) & 0xFF) ^ 0x1u);  // 00294094 xor ah, 0x01
    SetLow8(c.ecx, (c.ecx & 0xFF) + ((c.eax >> 8) & 0xFF));  // 00294097 add cl, ah
    { c.eax = (c.eax & 0xFFFF0000u) | x87_status(c); }  // 00294099 fnstsw ax
    SetHigh8(c.eax, ((c.eax >> 8) & 0xFF) & 0x1u);  // 0029409B and ah, 0x01
    SetHigh8(c.eax, ((c.eax >> 8) & 0xFF) + ((c.eax >> 8) & 0xFF));  // 0029409E add ah, ah
    SetLow8(c.ecx, (c.ecx & 0xFF) + ((c.eax >> 8) & 0xFF));  // 002940A0 add cl, ah
    c.ebx = Pop(c);  // 002940A2 pop ebx
    c.eax = c.ecx;  // 002940A3 mov eax, ecx
    return Ret(c);  // 002940A5 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(00293FF7) { decomp::exact::BoxOnPlaneSide_Signbits5(ctx); }
namespace decomp::exact {
// BoxOnPlaneSide_Signbits6 (00294027): the same for sign bits 6 (y and z negative) (in: EBX, EDX, ECX, EAX)
static void BoxOnPlaneSide_Signbits6(X86Context& c) {
    { uint32_t ea = (uint32_t)(c.ebx); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00294027 fmul [ebx]
    x87_push(c, double(F(c.edx + 0x4u)));  // 00294029 fld [edx+0x04]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 2); ST(c, 2) = t; }  // 0029402C fxch st2
    { uint32_t ea = (uint32_t)(c.ecx); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0029402E fmul [ecx]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 2); ST(c, 2) = t; }  // 00294030 fxch st2
    { double v = ST(c, 0); x87_push(c, v); }  // 00294032 fld st0
    { uint32_t ea = (uint32_t)(c.ecx + 0x4u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00294034 fmul [ecx+0x04]
    x87_push(c, double(F(c.edx + 0x8u)));  // 00294037 fld [edx+0x08]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 2); ST(c, 2) = t; }  // 0029403A fxch st2
    { uint32_t ea = (uint32_t)(c.ebx + 0x4u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0029403C fmul [ebx+0x04]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 2); ST(c, 2) = t; }  // 0029403F fxch st2
    { double v = ST(c, 0); x87_push(c, v); }  // 00294041 fld st0
    { uint32_t ea = (uint32_t)(c.ecx + 0x8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00294043 fmul [ecx+0x08]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 5); ST(c, 5) = t; }  // 00294046 fxch st5
    { double s = ST(c, 0); double d = ST(c, 3); ST(c, 3) = x87_prec(c, X87Add(d, s)); x87_pop(c); }  // 00294048 faddp st3, st0
    { uint32_t ea = (uint32_t)(c.ebx + 0x8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0029404A fmul [ebx+0x08]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 0029404D fxch st1
    { double s = ST(c, 0); double d = ST(c, 3); ST(c, 3) = x87_prec(c, X87Add(d, s)); x87_pop(c); }  // 0029404F faddp st3, st0
    { double t = ST(c, 0); ST(c, 0) = ST(c, 3); ST(c, 3) = t; }  // 00294051 fxch st3
    { double s = ST(c, 0); double d = ST(c, 2); ST(c, 2) = x87_prec(c, X87Add(d, s)); x87_pop(c); }  // 00294053 faddp st2, st0
    goto loc_00294085;  // 00294055 jmp 0x00294085
loc_00294085:
    { double s = ST(c, 0); double d = ST(c, 2); ST(c, 2) = x87_prec(c, X87Add(d, s)); x87_pop(c); }  // 00294085 faddp st2, st0
    { uint32_t ea = (uint32_t)(c.edx + 0xCu); x87_compare(c, ST(c, 0), (double)kernel::G<float>(ea)); x87_pop(c); }  // 00294087 fcomp [edx+0x0C]
    c.ecx = 0u;  // 0029408A xor ecx, ecx
    { c.eax = (c.eax & 0xFFFF0000u) | x87_status(c); }  // 0029408C fnstsw ax
    { uint32_t ea = (uint32_t)(c.edx + 0xCu); x87_compare(c, ST(c, 0), (double)kernel::G<float>(ea)); x87_pop(c); }  // 0029408E fcomp [edx+0x0C]
    SetHigh8(c.eax, ((c.eax >> 8) & 0xFF) & 0x1u);  // 00294091 and ah, 0x01
    SetHigh8(c.eax, ((c.eax >> 8) & 0xFF) ^ 0x1u);  // 00294094 xor ah, 0x01
    SetLow8(c.ecx, (c.ecx & 0xFF) + ((c.eax >> 8) & 0xFF));  // 00294097 add cl, ah
    { c.eax = (c.eax & 0xFFFF0000u) | x87_status(c); }  // 00294099 fnstsw ax
    SetHigh8(c.eax, ((c.eax >> 8) & 0xFF) & 0x1u);  // 0029409B and ah, 0x01
    SetHigh8(c.eax, ((c.eax >> 8) & 0xFF) + ((c.eax >> 8) & 0xFF));  // 0029409E add ah, ah
    SetLow8(c.ecx, (c.ecx & 0xFF) + ((c.eax >> 8) & 0xFF));  // 002940A0 add cl, ah
    c.ebx = Pop(c);  // 002940A2 pop ebx
    c.eax = c.ecx;  // 002940A3 mov eax, ecx
    return Ret(c);  // 002940A5 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(00294027) { decomp::exact::BoxOnPlaneSide_Signbits6(ctx); }
namespace decomp::exact {
// BoxOnPlaneSide_Signbits7 (00294057): the same for sign bits 7 (all negative) (in: ECX, EDX, EBX, EAX)
static void BoxOnPlaneSide_Signbits7(X86Context& c) {
    { uint32_t ea = (uint32_t)(c.ecx); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00294057 fmul [ecx]
    x87_push(c, double(F(c.edx + 0x4u)));  // 00294059 fld [edx+0x04]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 2); ST(c, 2) = t; }  // 0029405C fxch st2
    { uint32_t ea = (uint32_t)(c.ebx); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0029405E fmul [ebx]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 2); ST(c, 2) = t; }  // 00294060 fxch st2
    { double v = ST(c, 0); x87_push(c, v); }  // 00294062 fld st0
    { uint32_t ea = (uint32_t)(c.ecx + 0x4u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00294064 fmul [ecx+0x04]
    x87_push(c, double(F(c.edx + 0x8u)));  // 00294067 fld [edx+0x08]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 2); ST(c, 2) = t; }  // 0029406A fxch st2
    { uint32_t ea = (uint32_t)(c.ebx + 0x4u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0029406C fmul [ebx+0x04]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 2); ST(c, 2) = t; }  // 0029406F fxch st2
    { double v = ST(c, 0); x87_push(c, v); }  // 00294071 fld st0
    { uint32_t ea = (uint32_t)(c.ecx + 0x8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00294073 fmul [ecx+0x08]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 5); ST(c, 5) = t; }  // 00294076 fxch st5
    { double s = ST(c, 0); double d = ST(c, 3); ST(c, 3) = x87_prec(c, X87Add(d, s)); x87_pop(c); }  // 00294078 faddp st3, st0
    { uint32_t ea = (uint32_t)(c.ebx + 0x8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0029407A fmul [ebx+0x08]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 0029407D fxch st1
    { double s = ST(c, 0); double d = ST(c, 3); ST(c, 3) = x87_prec(c, X87Add(d, s)); x87_pop(c); }  // 0029407F faddp st3, st0
    { double t = ST(c, 0); ST(c, 0) = ST(c, 3); ST(c, 3) = t; }  // 00294081 fxch st3
    { double s = ST(c, 0); double d = ST(c, 2); ST(c, 2) = x87_prec(c, X87Add(d, s)); x87_pop(c); }  // 00294083 faddp st2, st0
    { double s = ST(c, 0); double d = ST(c, 2); ST(c, 2) = x87_prec(c, X87Add(d, s)); x87_pop(c); }  // 00294085 faddp st2, st0
    { uint32_t ea = (uint32_t)(c.edx + 0xCu); x87_compare(c, ST(c, 0), (double)kernel::G<float>(ea)); x87_pop(c); }  // 00294087 fcomp [edx+0x0C]
    c.ecx = 0u;  // 0029408A xor ecx, ecx
    { c.eax = (c.eax & 0xFFFF0000u) | x87_status(c); }  // 0029408C fnstsw ax
    { uint32_t ea = (uint32_t)(c.edx + 0xCu); x87_compare(c, ST(c, 0), (double)kernel::G<float>(ea)); x87_pop(c); }  // 0029408E fcomp [edx+0x0C]
    SetHigh8(c.eax, ((c.eax >> 8) & 0xFF) & 0x1u);  // 00294091 and ah, 0x01
    SetHigh8(c.eax, ((c.eax >> 8) & 0xFF) ^ 0x1u);  // 00294094 xor ah, 0x01
    SetLow8(c.ecx, (c.ecx & 0xFF) + ((c.eax >> 8) & 0xFF));  // 00294097 add cl, ah
    { c.eax = (c.eax & 0xFFFF0000u) | x87_status(c); }  // 00294099 fnstsw ax
    SetHigh8(c.eax, ((c.eax >> 8) & 0xFF) & 0x1u);  // 0029409B and ah, 0x01
    SetHigh8(c.eax, ((c.eax >> 8) & 0xFF) + ((c.eax >> 8) & 0xFF));  // 0029409E add ah, ah
    SetLow8(c.ecx, (c.ecx & 0xFF) + ((c.eax >> 8) & 0xFF));  // 002940A0 add cl, ah
    c.ebx = Pop(c);  // 002940A2 pop ebx
    c.eax = c.ecx;  // 002940A3 mov eax, ecx
    return Ret(c);  // 002940A5 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(00294057) { decomp::exact::BoxOnPlaneSide_Signbits7(ctx); }
DECOMP_FUNC(00299890) { decomp::Com_GetRealEvent(ctx); }
namespace decomp::exact {
// Netchan_Transmit (002B1480): a packet sent on a loopback channel (eax): its sequence (+0x24, then raised), qport 0
// on a client channel, the data copied into the other side's loopback (0x928590 + side * 0x93C: data, size +0x930,
// count +0x938); that loopback returned (in: EAX)
static void Netchan_Transmit(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 002B1480 push ebp
    c.ebp = c.esp;  // 002B1481 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF8u;  // 002B1483 and esp, 0xFFFFFFF8
    c.esp = c.esp - 0x94Cu;  // 002B1486 sub esp, 0x94C
    Push(c, c.ebx);  // 002B148C push ebx
    Push(c, c.esi);  // 002B148D push esi
    c.esi = R32(c.ebp + 0x8u);  // 002B148E mov esi, [ebp+0x08]
    ua = c.esi; ub = 0x800u;
    Push(c, c.edi);  // 002B1497 push edi
    c.ebx = c.eax;  // 002B1498 mov ebx, eax
    if (int32_t(ua) > int32_t(ub)) {  // 002B149A jle 0x002B14AC
        Push(c, c.esi);  // 002B149C push esi
        Push(c, 0x833C30u);  // 002B149D push 0x833C30
        Push(c, 0x1u);  // 002B14A2 push 0x01
        CallAt(c, 0x002938F0, 0x002B14A9);  // 002B14A4 call 0x002938F0
        c.esp = c.esp + 0xCu;  // 002B14A9 add esp, 0x0C
    }
    if (int32_t(c.esi) >= int32_t(0x8CAu)) {  // 002B14B2 jl 0x002B14C3
        Push(c, 0x833C0Cu);  // 002B14B4 push 0x833C0C
        Push(c, 0x1u);  // 002B14B9 push 0x01
        CallAt(c, 0x002938F0, 0x002B14C0);  // 002B14BB call 0x002938F0
        c.esp = c.esp + 0x8u;  // 002B14C0 add esp, 0x08
    }
    c.eax = 0u;  // 002B14C3 xor eax, eax
    W32(c.esp + 0x14u, c.eax);  // 002B14C5 mov [esp+0x14], eax
    W32(c.esp + 0x18u, c.eax);  // 002B14C9 mov [esp+0x18], eax
    W32(c.esp + 0x1Cu, c.eax);  // 002B14CD mov [esp+0x1C], eax
    c.edx = c.eax;  // 002B14D1 mov edx, eax
    W32(c.esp + 0x24u, c.eax);  // 002B14D3 mov [esp+0x24], eax
    c.ecx = 0x24Bu;  // 002B14D7 mov ecx, 0x24B
    c.edi = c.esp + 0x28u;  // 002B14DC lea edi, [esp+0x28]
    x86_rep_stos(c, kernel::g_base, 4);  // 002B14E0 rep stosd
    { int32_t d = c.df ? -2 : 2; kernel::G<uint16_t>(c.edi) = (uint16_t)c.eax; c.edi += d; }  // 002B14E2 stosw
    c.eax = R32(c.ebx + 0x24u);  // 002B14E4 mov eax, [ebx+0x24]
    W8(c.esp + c.edx * 1 + 0x28u, uint8_t((c.eax & 0xFF)));  // 002B14E7 mov byte ptr [esp+edx*1+0x28], al
    W8(c.esp + c.edx * 1 + 0x29u, uint8_t(((c.eax >> 8) & 0xFF)));  // 002B14EB mov byte ptr [esp+edx*1+0x29], ah
    c.edx = c.edx + 1u;  // 002B14EF inc edx
    c.edx = c.edx + 1u;  // 002B14F0 inc edx
    W32(c.esp + 0xCu, c.eax);  // 002B14F1 mov [esp+0x0C], eax
    c.eax = c.eax >> 16u;  // 002B14F5 shr eax, 0x10
    W8(c.esp + c.edx * 1 + 0x28u, uint8_t((c.eax & 0xFF)));  // 002B14F8 mov byte ptr [esp+edx*1+0x28], al
    c.edx = c.edx + 1u;  // 002B14FC inc edx
    W8(c.esp + c.edx * 1 + 0x28u, uint8_t(((c.eax >> 8) & 0xFF)));  // 002B14FD mov byte ptr [esp+edx*1+0x28], ah
    c.edi = R32(c.ebx + 0x24u);  // 002B1501 mov edi, [ebx+0x24]
    c.ecx = R32(c.ebx);  // 002B1504 mov ecx, [ebx]
    c.edx = c.edx + 1u;  // 002B1506 inc edx
    c.edi = c.edi + 1u;  // 002B1507 inc edi
    c.eax = 0u;  // 002B1508 xor eax, eax
    ua = c.ecx; ub = c.eax;
    W32(c.ebx + 0x24u, c.edi);  // 002B150C mov [ebx+0x24], edi
    if (ua == ub) {  // 002B150F jnz 0x002B151B
        W8(c.esp + c.edx * 1 + 0x28u, uint8_t((c.eax & 0xFF)));  // 002B1511 mov byte ptr [esp+edx*1+0x28], al
        c.edx = c.edx + 1u;  // 002B1515 inc edx
        W8(c.esp + c.edx * 1 + 0x28u, uint8_t((c.eax & 0xFF)));  // 002B1516 mov byte ptr [esp+edx*1+0x28], al
        c.edx = c.edx + 1u;  // 002B151A inc edx
    }
    c.ecx = c.esi;  // 002B151B mov ecx, esi
    c.esi = R32(c.ebp + 0xCu);  // 002B151D mov esi, [ebp+0x0C]
    c.eax = c.ecx;  // 002B1520 mov eax, ecx
    c.ecx = c.ecx >> 2u;  // 002B1522 shr ecx, 0x02
    c.edi = c.esp + c.edx * 1 + 0x28u;  // 002B1525 lea edi, [esp+edx*1+0x28]
    x86_rep_movs(c, kernel::g_base, 4);  // 002B1529 rep movsd
    c.ecx = c.eax;  // 002B152B mov ecx, eax
    c.ecx = c.ecx & 0x3u;  // 002B152D and ecx, 0x03
    x86_rep_movs(c, kernel::g_base, 1);  // 002B1530 rep movsb
    c.eax = R32(c.ebx);  // 002B1532 mov eax, [ebx]
    c.ecx = R32(c.ebp + 0x8u);  // 002B1534 mov ecx, [ebp+0x08]
    c.eax = c.eax ^ 0x1u;  // 002B1537 xor eax, 0x01
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x93Cu));  // 002B153A imul eax, eax, 0x93C
    c.edx = c.edx + c.ecx;  // 002B1540 add edx, ecx
    c.eax = c.eax + 0x928590u;  // 002B1542 add eax, 0x928590
    W32(c.eax + 0x938u, R32(c.eax + 0x938u) + 1u);  // 002B1547 inc [eax+0x938]
    c.ecx = c.edx;  // 002B154D mov ecx, edx
    c.ebx = c.ecx;  // 002B154F mov ebx, ecx
    c.ecx = c.ecx >> 2u;  // 002B1551 shr ecx, 0x02
    c.esi = c.esp + 0x28u;  // 002B1554 lea esi, [esp+0x28]
    c.edi = c.eax;  // 002B1558 mov edi, eax
    x86_rep_movs(c, kernel::g_base, 4);  // 002B155A rep movsd
    c.ecx = c.ebx;  // 002B155C mov ecx, ebx
    c.ecx = c.ecx & 0x3u;  // 002B155E and ecx, 0x03
    x86_rep_movs(c, kernel::g_base, 1);  // 002B1561 rep movsb
    c.edi = Pop(c);  // 002B1563 pop edi
    c.esi = Pop(c);  // 002B1564 pop esi
    W32(c.eax + 0x930u, c.edx);  // 002B1565 mov [eax+0x930], edx
    c.ebx = Pop(c);  // 002B156B pop ebx
    c.esp = c.ebp;  // 002B156C mov esp, ebp
    c.ebp = Pop(c);  // 002B156E pop ebp
    return Ret(c);  // 002B156F ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002B1480) { decomp::exact::Netchan_Transmit(ctx); }

// ---- from a3_r13.cpp ----
// AI path and sight, spawn, vehicle, math, file and console functions (batch r13),
// decompiled from drafts of tools/decomp/draft.py.
// Checked against the original with made-up cases (tools/decomp/tests/a3_r13.h, autotest.py) and in play where reached.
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

// FS_AddGameDirectories (0029EA50): FS_AddGameDirectory(path edi, dir ebx, 1, i) for i 13 down to 0, then (path,
// dir, 0, 0) (in: EDI)
void FS_AddGameDirectories(X86Context& c) {
    Push(c, c.esi);
    c.esi = 0xDu;
loc_0029EA56:
    Push(c, c.esi);
    Push(c, 0x1u);
    Push(c, c.ebx);
    c.ecx = c.edi;
    CallAt(c, 0x0029CB60, 0x0029EA61);
    c.esp = c.esp + 0xCu;
    c.esi = c.esi - 1u;
    if (int32_t(c.esi) >= 0) goto loc_0029EA56;
    Push(c, 0x0u);
    Push(c, 0x0u);
    Push(c, c.ebx);
    c.ecx = c.edi;
    CallAt(c, 0x0029CB60, 0x0029EA73);
    c.esp = c.esp + 0xCu;
    c.esi = Pop(c);
    return Ret(c);
}
}  // namespace
}  // namespace
DECOMP_FUNC(0029EA50) { decomp::FS_AddGameDirectories(ctx); }

// ---- from a3_r15.cpp ----
// File system, cvar, command buffer, game spawn and asset loading functions with loops (batch r15),
// decompiled from drafts of tools/decomp/draft.py.
// Checked against the original with made-up cases (tools/decomp/tests/a3_r15.h, autotest.py) and in play where reached.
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

// FS_Shutdown (0029A5C0): Q3's FS_Shutdown: every open file handle closed, the search paths freed (all of them when
// the argument is set, else those past the saved ones) and the path, fullpath, dir, fdir and touchFile commands
// removed
void FS_Shutdown(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebx);
    Push(c, c.esi);
    Push(c, c.edi);
    c.edi = 0x1u;
    c.esi = 0x9478D0u;
    c.ebx = 0u;
loc_0029A5D0:
    if (R32(c.esi) != c.ebx) {
        Push(c, c.edi);
        CallAt(c, 0x00297D70, 0x0029A5DA);
        c.esp = c.esp + 0x4u;
    }
    c.esi = c.esi + 0x120u;
    c.edi = c.edi + 1u;
    if (int32_t(c.esi) < int32_t(0x947B10u)) goto loc_0029A5D0;
    ua = R32(c.esp + 0x10u); ub = c.ebx;
    c.eax = R32(0x95F578u);
    if (ua != ub) {
        CallAt(c, 0x00297990, 0x0029A5FC);
        c.eax = R32(0x95F57Cu);
        CallAt(c, 0x00297950, 0x0029A606);
        W32(0x95F580u, c.ebx);
        W32(0x95F584u, c.ebx);
        goto loc_0029A633;
    }
    if (R32(0x95F580u) != c.eax) {
        CallAt(c, 0x00297990, 0x0029A621);
    }
    c.eax = R32(0x95F57Cu);
    if (R32(0x95F584u) == c.eax) goto loc_0029A633;
    CallAt(c, 0x00297950, 0x0029A633);
loc_0029A633:
    Push(c, 0x837F00u);
    W32(0x95F578u, c.ebx);
    W32(0x95F57Cu, c.ebx);
    CallAt(c, 0x002B1DC0, 0x0029A649);
    Push(c, 0x837EF4u);
    CallAt(c, 0x002B1DC0, 0x0029A653);
    Push(c, 0x837EF0u);
    CallAt(c, 0x002B1DC0, 0x0029A65D);
    Push(c, 0x837EE8u);
    CallAt(c, 0x002B1DC0, 0x0029A667);
    c.esp = c.esp + 0x10u;
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebx = Pop(c);
    W32(c.esp + 0x4u, 0x837EDCu);
    return Jump(c, 0x002B1DC0);
}

}  // namespace
}  // namespace

DECOMP_FUNC(0029A5C0) { decomp::FS_Shutdown(ctx); }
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

// FS_FindFileInSearchPaths (0029A6C0): best name from what it does (called from Com_FindValue): the name built as
// "%s/%s%s" looked up in each pak of the search paths (0x95F580, pure paks only when sv_pure is on) by its hash
// table (FS_HashFileName, FS_FilenameCompare), returns the pak entry + 4; else "%s%s" looked up in the second list
// (0x95F584) whose names match the first argument; returns that entry, 0 when none
void FS_FindFileInSearchPaths(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);
    c.esp = c.esp - 0x400u;
    Push(c, c.ebp);
    c.ebp = R32(c.esp + 0x40Cu);
    Push(c, c.esi);
    Push(c, c.edi);
    Push(c, c.ebx);
    Push(c, c.ebp);
    Push(c, c.eax);
    c.ecx = c.esp + 0x18u;
    Push(c, 0x837F08u);
    Push(c, c.ecx);
    CallAt(c, 0x001EE901, 0x0029A6E6);
    c.edi = R32(0x95F580u);
    c.esp = c.esp + 0x14u;
    if (c.edi == 0) goto loc_0029A764;
loc_0029A6F3:
    c.eax = R32(c.edi + 0xCu);
    if (c.eax == 0) goto loc_0029A719;
    c.edx = R32(0x940A04u);
    c.ecx = R32(c.edx + 0x20u);
    if (c.ecx != 0) goto loc_0029A75E;
    if (c.eax == 0) goto loc_0029A719;
    c.ecx = R32(0x93F7FCu);
    c.eax = R32(c.edi + 0x10u);
    if (c.eax != R32(c.ecx + 0x20u)) goto loc_0029A75E;
loc_0029A719:
    c.eax = R32(c.edi + 0x4u);
    if (c.eax == 0) goto loc_0029A75E;
    c.edx = R32(c.eax + 0x194u);
    Push(c, c.edx);
    c.eax = c.esp + 0x10u;
    CallAt(c, 0x00295F90, 0x0029A730);
    c.ecx = R32(c.edi + 0x4u);
    c.edx = R32(c.ecx + 0x198u);
    c.esi = R32(c.edx + c.eax * 4);
    c.esp = c.esp + 0x4u;
    if (c.esi == 0) goto loc_0029A75E;
loc_0029A743:
    c.edx = R32(c.esi + 0x10u);
    c.eax = c.esp + 0xCu;
    CallAt(c, 0x00297D10, 0x0029A74F);
    if (c.eax == 0) goto loc_0029A7EC;
    c.esi = R32(c.esi + 0x14u);
    if (c.esi != 0) goto loc_0029A743;
loc_0029A75E:
    c.edi = R32(c.edi);
    if (c.edi != 0) goto loc_0029A6F3;
loc_0029A764:
    Push(c, c.ebx);
    Push(c, c.ebp);
    c.eax = c.esp + 0x14u;
    Push(c, 0x82D800u);
    Push(c, c.eax);
    CallAt(c, 0x001EE901, 0x0029A775);
    c.edi = R32(0x95F584u);
    c.esp = c.esp + 0x10u;
    if (c.edi == 0) goto loc_0029A7E0;
loc_0029A782:
    c.ecx = R32(c.esp + 0x410u);
    Push(c, c.ecx);
    Push(c, c.edi);
    CallAt(c, 0x001F1443, 0x0029A790);
    c.esp = c.esp + 0x8u;
    if (c.eax != 0) goto loc_0029A7D6;
    c.edx = R32(c.edi + 0x84u);
    Push(c, c.edx);
    c.eax = c.esp + 0x10u;
    CallAt(c, 0x00295F90, 0x0029A7A7);
    c.ecx = R32(c.edi + 0x88u);
    c.esi = R32(c.ecx + c.eax * 4);
    c.esp = c.esp + 0x4u;
    if (c.esi == 0) goto loc_0029A7D6;
    goto loc_0029A7C0;
loc_0029A7C0:
    c.edx = R32(c.esi);
    c.eax = c.esp + 0xCu;
    CallAt(c, 0x00297D10, 0x0029A7CB);
    if (c.eax == 0) goto loc_0029A7F9;
    c.esi = R32(c.esi + 0xCu);
    if (c.esi != 0) goto loc_0029A7C0;
loc_0029A7D6:
    c.edi = R32(c.edi + 0x90u);
    if (c.edi != 0) goto loc_0029A782;
loc_0029A7E0:
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.eax = 0u;
    c.ebp = Pop(c);
    c.esp = c.esp + 0x400u;
    return Ret(c);
loc_0029A7EC:
    c.edi = Pop(c);
    c.eax = c.esi + 0x4u;
    c.esi = Pop(c);
    c.ebp = Pop(c);
    c.esp = c.esp + 0x400u;
    return Ret(c);
loc_0029A7F9:
    c.edi = Pop(c);
    c.eax = c.esi;
    c.esi = Pop(c);
    c.ebp = Pop(c);
    c.esp = c.esp + 0x400u;
    return Ret(c);
}

}  // namespace
}  // namespace
DECOMP_FUNC(0029A6C0) { decomp::FS_FindFileInSearchPaths(ctx); }
// ---- from a3_r7.cpp ----
// Small actor, game and online helpers in 0x200000-0x22FFFF (batch r7),
// decompiled from drafts of tools/decomp/draft.py.
// Checked against the original with made-up cases (tools/decomp/tests/a3_r7.h, autotest.py) and in play where reached.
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
// ---- from a3_r8.cpp ----
// Small renderer, physics, game and client game helpers in 0x220000-0x29FFFF (batch r8),
// decompiled from drafts of tools/decomp/draft.py.
// Checked against the original with made-up cases (tools/decomp/tests/a3_r8.h, autotest.py) and in play where reached.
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
// ---- from a3_r9.cpp ----
// Small common, file system, shake and effects command helpers in 0x290000-0x2AFFFF (batch r9),
// decompiled from drafts of tools/decomp/draft.py.
// Checked against the original with made-up cases (tools/decomp/tests/a3_r9.h, autotest.py) and in play where reached.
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
// Com_GetEvent (0029C700): Q3's Com_GetEvent: the next pushed event (64 at 0x940400, 0x18 bytes) copied to esi, else
// the next real one (0x299890); esi returned (in: ESI)
static void Com_GetEvent(X86Context& c) {
    c.eax = R32(0x95F58Cu);  // 0029C700 mov eax, [0x0095F58C]
    c.ecx = R32(0x95F588u);  // 0029C705 mov ecx, [0x0095F588]
    c.esp = c.esp - 0x18u;  // 0029C70B sub esp, 0x18
    if (int32_t(c.ecx) > int32_t(c.eax)) {  // 0029C710 jle 0x0029C750
        c.eax = c.eax + 1u;  // 0029C712 inc eax
        W32(0x95F58Cu, c.eax);  // 0029C713 mov [0x0095F58C], eax
        c.eax = c.eax - 1u;  // 0029C718 dec eax
        c.eax = c.eax & 0x3Fu;  // 0029C719 and eax, 0x3F
        c.eax = c.eax + c.eax * 2;  // 0029C71C lea eax, [eax+eax*2]
        c.ecx = c.eax * 8 + 0x940400u;  // 0029C71F lea ecx, [eax*8+0x940400]
        c.eax = R32(c.ecx);  // 0029C726 mov eax, [ecx]
        c.edx = c.esi;  // 0029C728 mov edx, esi
        W32(c.edx, c.eax);  // 0029C72A mov [edx], eax
        c.eax = R32(c.ecx + 0x4u);  // 0029C72C mov eax, [ecx+0x04]
        W32(c.edx + 0x4u, c.eax);  // 0029C72F mov [edx+0x04], eax
        c.eax = R32(c.ecx + 0x8u);  // 0029C732 mov eax, [ecx+0x08]
        W32(c.edx + 0x8u, c.eax);  // 0029C735 mov [edx+0x08], eax
        c.eax = R32(c.ecx + 0xCu);  // 0029C738 mov eax, [ecx+0x0C]
        W32(c.edx + 0xCu, c.eax);  // 0029C73B mov [edx+0x0C], eax
        c.eax = R32(c.ecx + 0x10u);  // 0029C73E mov eax, [ecx+0x10]
        W32(c.edx + 0x10u, c.eax);  // 0029C741 mov [edx+0x10], eax
        c.ecx = R32(c.ecx + 0x14u);  // 0029C744 mov ecx, [ecx+0x14]
        W32(c.edx + 0x14u, c.ecx);  // 0029C747 mov [edx+0x14], ecx
        c.eax = c.esi;  // 0029C74A mov eax, esi
        c.esp = c.esp + 0x18u;  // 0029C74C add esp, 0x18
        return Ret(c);  // 0029C74F ret
    }
    Push(c, c.ebx);  // 0029C750 push ebx
    c.ebx = c.esp + 0x4u;  // 0029C751 lea ebx, [esp+0x04]
    CallAt(c, 0x00299890, 0x0029C75A);  // 0029C755 call 0x00299890
    c.ecx = R32(c.eax);  // 0029C75A mov ecx, [eax]
    c.edx = c.esi;  // 0029C75C mov edx, esi
    W32(c.edx, c.ecx);  // 0029C75E mov [edx], ecx
    c.ecx = R32(c.eax + 0x4u);  // 0029C760 mov ecx, [eax+0x04]
    W32(c.edx + 0x4u, c.ecx);  // 0029C763 mov [edx+0x04], ecx
    c.ecx = R32(c.eax + 0x8u);  // 0029C766 mov ecx, [eax+0x08]
    W32(c.edx + 0x8u, c.ecx);  // 0029C769 mov [edx+0x08], ecx
    c.ecx = R32(c.eax + 0xCu);  // 0029C76C mov ecx, [eax+0x0C]
    W32(c.edx + 0xCu, c.ecx);  // 0029C76F mov [edx+0x0C], ecx
    c.ecx = R32(c.eax + 0x10u);  // 0029C772 mov ecx, [eax+0x10]
    W32(c.edx + 0x10u, c.ecx);  // 0029C775 mov [edx+0x10], ecx
    c.eax = R32(c.eax + 0x14u);  // 0029C778 mov eax, [eax+0x14]
    W32(c.edx + 0x14u, c.eax);  // 0029C77B mov [edx+0x14], eax
    c.ebx = Pop(c);  // 0029C77E pop ebx
    c.eax = c.esi;  // 0029C77F mov eax, esi
    c.esp = c.esp + 0x18u;  // 0029C781 add esp, 0x18
    return Ret(c);  // 0029C784 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0029C700) { decomp::exact::Com_GetEvent(ctx); }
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

// Noise_Perlin1D (002AE280): 1D gradient noise of the argument (the tables at 0x93E758 and 0x93EFF0, set up first
// when 0x95F560 is 0)
void Noise_Perlin1D(X86Context& c) {
    c.eax = R32(0x95F560u);
    if (c.eax == 0) {
        CallAt(c, 0x002A7DA0, 0x002AE28E);
    }
    LoadSS(c, 0, R32(c.esp + 0x8u));
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83ED4Cu));
    LoadSS(c, 4, R32(0x83EC9Cu));
    c.ecx = uint32_t(sse_cvtt(c.xmm[0].f[0]));
    c.eax = c.ecx;
    c.eax = c.eax & 0xFFu;
    c.xmm[1].f[0] = float(int32_t(c.ecx));
    c.ecx = R32(c.eax * 4 + 0x93E758u);
    LoadSS(c, 2, R32(c.ecx * 4 + 0x93EFF0u));
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];
    c.xmm[1] = c.xmm[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EB20u);
    c.eax = c.eax + 1u;
    c.eax = c.eax & 0xFFu;
    c.edx = R32(c.eax * 4 + 0x93E758u);
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.edx * 4 + 0x93EFF0u));
    c.xmm[3] = c.xmm[1];
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], F(0x83EBA8u));
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[3].f[0];
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[2].f[0];
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[1].f[0]);
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[1].f[0]);
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[4].f[0]);
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);
    return Ret(c, 0x8);
}

// FS_FreeCounted (002AF7F0): eax freed (Z_Free) when set, the count at 0x940A0C lowered (in: EAX)
void FS_FreeCounted(X86Context& c) {
    if (c.eax != 0) {
        c.edx = R32(0x940A0Cu);
        c.edx = c.edx - 1u;
        Push(c, c.eax);
        W32(0x940A0Cu, c.edx);
        CallAt(c, 0x000428D0, 0x002AF807);
        c.ecx = Pop(c);
    }
    return Ret(c);
}

}  // namespace
}  // namespace

namespace decomp::exact {
// FS_FileOpens (002A2290): whether a file opens (0x29CDE0 for reading, the flag at 0x940280 set); it is closed again
// (FS_FCloseFile)
static void FS_FileOpens(X86Context& c) {
    Push(c, c.ecx);  // 002A2290 push ecx
    Push(c, 0x0u);  // 002A2291 push 0x00
    Push(c, 0x0u);  // 002A2293 push 0x00
    c.eax = c.esp + 0x8u;  // 002A2295 lea eax, [esp+0x08]
    Push(c, c.eax);  // 002A2299 push eax
    Push(c, c.ecx);  // 002A229A push ecx
    W32(0x940280u, 0x1u);  // 002A229B mov dword ptr [0x00940280], 0x01
    CallAt(c, 0x0029CDE0, 0x002A22AA);  // 002A22A5 call 0x0029CDE0
    c.eax = R32(c.esp + 0x10u);  // 002A22AA mov eax, [esp+0x10]
    c.esp = c.esp + 0x10u;  // 002A22AE add esp, 0x10
    if (c.eax == 0) {  // 002A22B3 jnz 0x002A22B7
        c.ecx = Pop(c);  // 002A22B5 pop ecx
        return Ret(c);  // 002A22B6 ret
    }
    Push(c, c.eax);  // 002A22B7 push eax
    CallAt(c, 0x00297D70, 0x002A22BD);  // 002A22B8 call 0x00297D70
    c.esp = c.esp + 0x4u;  // 002A22BD add esp, 0x04
    c.eax = 0x1u;  // 002A22C0 mov eax, 0x01
    c.ecx = Pop(c);  // 002A22C5 pop ecx
    return Ret(c);  // 002A22C6 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002A2290) { decomp::exact::FS_FileOpens(ctx); }
namespace decomp::exact {
// Netchan_Setup (002AA430): a channel (edx) cleared (0x20C words), its socket, address (five words) and port set,
// +0x20 0 and +0x24 1 (in: EDX)
static void Netchan_Setup(X86Context& c) {
    c.eax = 0u;  // 002AA430 xor eax, eax
    Push(c, c.edi);  // 002AA432 push edi
    c.ecx = 0x20Cu;  // 002AA433 mov ecx, 0x20C
    c.edi = c.edx;  // 002AA438 mov edi, edx
    x86_rep_stos(c, kernel::g_base, 4);  // 002AA43A rep stosd
    c.eax = R32(c.esp + 0x8u);  // 002AA43C mov eax, [esp+0x08]
    W32(c.edx, c.eax);  // 002AA440 mov [edx], eax
    c.eax = R32(c.esp + 0xCu);  // 002AA442 mov eax, [esp+0x0C]
    c.ecx = c.edx + 0x8u;  // 002AA446 lea ecx, [edx+0x08]
    W32(c.ecx, c.eax);  // 002AA449 mov [ecx], eax
    c.eax = R32(c.esp + 0x10u);  // 002AA44B mov eax, [esp+0x10]
    W32(c.ecx + 0x4u, c.eax);  // 002AA44F mov [ecx+0x04], eax
    c.eax = R32(c.esp + 0x14u);  // 002AA452 mov eax, [esp+0x14]
    W32(c.ecx + 0x8u, c.eax);  // 002AA456 mov [ecx+0x08], eax
    c.eax = R32(c.esp + 0x18u);  // 002AA459 mov eax, [esp+0x18]
    W32(c.ecx + 0xCu, c.eax);  // 002AA45D mov [ecx+0x0C], eax
    c.eax = R32(c.esp + 0x1Cu);  // 002AA460 mov eax, [esp+0x1C]
    W32(c.ecx + 0x10u, c.eax);  // 002AA464 mov [ecx+0x10], eax
    c.ecx = R32(c.esp + 0x20u);  // 002AA467 mov ecx, [esp+0x20]
    W32(c.edx + 0x1Cu, c.ecx);  // 002AA46B mov [edx+0x1C], ecx
    W32(c.edx + 0x20u, 0x0u);  // 002AA46E mov dword ptr [edx+0x20], 0x00
    W32(c.edx + 0x24u, 0x1u);  // 002AA475 mov dword ptr [edx+0x24], 0x01
    c.edi = Pop(c);  // 002AA47C pop edi
    return Ret(c);  // 002AA47D ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002AA430) { decomp::exact::Netchan_Setup(ctx); }
namespace decomp::exact {
// Msg_ClearField10 (002AA7F0): the word at eax+0x10 cleared (in: EAX)
static void Msg_ClearField10(X86Context& c) {
    W32(c.eax + 0x10u, 0x0u);  // 002AA7F0 mov dword ptr [eax+0x10], 0x00
    return Ret(c);  // 002AA7F7 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002AA7F0) { decomp::exact::Msg_ClearField10(ctx); }
namespace decomp::exact {
// Msg_Init (002AA810): a message (eax) cleared, given the buffer edi and the size ecx, and the buffer zeroed (in:
// EDX, EAX, ECX)
static void Msg_Init(X86Context& c) {
    Push(c, c.esi);  // 002AA810 push esi
    Push(c, c.edi);  // 002AA811 push edi
    c.edi = c.edx;  // 002AA812 mov edi, edx
    c.edx = 0u;  // 002AA814 xor edx, edx
    c.esi = c.eax;  // 002AA816 mov esi, eax
    W32(c.esi, c.edx);  // 002AA818 mov [esi], edx
    W32(c.esi + 0x4u, c.edx);  // 002AA81A mov [esi+0x04], edx
    W32(c.esi + 0x8u, c.edx);  // 002AA81D mov [esi+0x08], edx
    W32(c.esi + 0xCu, c.edx);  // 002AA820 mov [esi+0x0C], edx
    W32(c.esi + 0x10u, c.edx);  // 002AA823 mov [esi+0x10], edx
    W32(c.eax + 0x8u, c.ecx);  // 002AA826 mov [eax+0x08], ecx
    c.edx = c.ecx;  // 002AA829 mov edx, ecx
    W32(c.eax + 0x4u, c.edi);  // 002AA82B mov [eax+0x04], edi
    c.ecx = c.ecx >> 2u;  // 002AA82E shr ecx, 0x02
    c.eax = 0u;  // 002AA831 xor eax, eax
    x86_rep_stos(c, kernel::g_base, 4);  // 002AA833 rep stosd
    c.ecx = c.edx;  // 002AA835 mov ecx, edx
    c.ecx = c.ecx & 0x3u;  // 002AA837 and ecx, 0x03
    x86_rep_stos(c, kernel::g_base, 1);  // 002AA83A rep stosb
    c.edi = Pop(c);  // 002AA83C pop edi
    c.esi = Pop(c);  // 002AA83D pop esi
    return Ret(c);  // 002AA83E ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002AA810) { decomp::exact::Msg_Init(ctx); }
DECOMP_FUNC(002AE280) { decomp::Noise_Perlin1D(ctx); }
DECOMP_FUNC(002AF7F0) { decomp::FS_FreeCounted(ctx); }
namespace decomp::exact {
// Net_StoreLoopbackPacket2 (002B1330): a packet (the argument, edx bytes) copied into the other side's loopback
// buffer (0x928590, 0x93C each), its count raised and its size kept (in: EAX, EDX)
static void Net_StoreLoopbackPacket2(X86Context& c) {
    c.eax = c.eax ^ 0x1u;  // 002B1330 xor eax, 0x01
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x93Cu));  // 002B1333 imul eax, eax, 0x93C
    c.eax = c.eax + 0x928590u;  // 002B1339 add eax, 0x928590
    W32(c.eax + 0x938u, R32(c.eax + 0x938u) + 1u);  // 002B133E inc [eax+0x938]
    Push(c, c.ebx);  // 002B1344 push ebx
    Push(c, c.esi);  // 002B1345 push esi
    c.esi = R32(c.esp + 0xCu);  // 002B1346 mov esi, [esp+0x0C]
    Push(c, c.edi);  // 002B134A push edi
    c.ecx = c.edx;  // 002B134B mov ecx, edx
    c.ebx = c.ecx;  // 002B134D mov ebx, ecx
    c.ecx = c.ecx >> 2u;  // 002B134F shr ecx, 0x02
    c.edi = c.eax;  // 002B1352 mov edi, eax
    x86_rep_movs(c, kernel::g_base, 4);  // 002B1354 rep movsd
    c.ecx = c.ebx;  // 002B1356 mov ecx, ebx
    c.ecx = c.ecx & 0x3u;  // 002B1358 and ecx, 0x03
    x86_rep_movs(c, kernel::g_base, 1);  // 002B135B rep movsb
    c.edi = Pop(c);  // 002B135D pop edi
    c.esi = Pop(c);  // 002B135E pop esi
    W32(c.eax + 0x930u, c.edx);  // 002B135F mov [eax+0x930], edx
    c.ebx = Pop(c);  // 002B1365 pop ebx
    return Ret(c);  // 002B1366 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(002B1330) { decomp::exact::Net_StoreLoopbackPacket2(ctx); }

// ---- from g_small6.cpp ----
// Small actor, physics, vehicle, renderer, effects and game entity helpers in 0x200000-0x26FFFF,
// decompiled from drafts of tools/decomp/draft.py.
// Checked against the original with made-up cases (tools/decomp/tests/g_small6.h, autotest.py) and in play.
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

// FS_CallWithArg (002237F0): 0x29A8B0 called with eax, ecx and the argument
void FS_CallWithArg(X86Context& c) {
    Push(c, c.eax);
    Push(c, c.ecx);
    c.ecx = R32(c.esp + 0xCu);
    CallAt(c, 0x0029A8B0, 0x002237FB);
    c.esp = c.esp + 0x8u;
    return Ret(c);
}
}  // namespace
}  // namespace
DECOMP_FUNC(002237F0) { decomp::FS_CallWithArg(ctx); }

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

// FS_RestoreSearchPaths (0029A680): the search paths (0x95F580) and the pack list (0x95F584) freed back to their
// saved marks (0x95F578, 0x95F57C) when they moved
void FS_RestoreSearchPaths(X86Context& c) {
    c.eax = R32(0x95F580u);
    if (c.eax != R32(0x95F578u)) {
        CallAt(c, 0x00297990, 0x0029A692);
        c.eax = R32(0x95F578u);
        W32(0x95F580u, c.eax);
    }
    c.eax = R32(0x95F584u);
    if (c.eax != R32(0x95F57Cu)) {
        CallAt(c, 0x00297950, 0x0029A6AE);
        c.ecx = R32(0x95F57Cu);
        W32(0x95F584u, c.ecx);
    }
    return Ret(c);
}

}  // namespace
}  // namespace
DECOMP_FUNC(0029A680) { decomp::FS_RestoreSearchPaths(ctx); }
namespace decomp::exact {
// FS_ReadFileMarked (0029ECD0): the flag at 0x940280 set and the file read (0x29CDE0, mode 0)
static void FS_ReadFileMarked(X86Context& c) {
    Push(c, 0x0u);  // 0029ECD0 push 0x00
    Push(c, c.eax);  // 0029ECD2 push eax
    Push(c, c.ecx);  // 0029ECD3 push ecx
    Push(c, c.edx);  // 0029ECD4 push edx
    W32(0x940280u, 0x1u);  // 0029ECD5 mov dword ptr [0x00940280], 0x01
    CallAt(c, 0x0029CDE0, 0x0029ECE4);  // 0029ECDF call 0x0029CDE0
    c.esp = c.esp + 0x10u;  // 0029ECE4 add esp, 0x10
    return Ret(c);  // 0029ECE7 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0029ECD0) { decomp::exact::FS_ReadFileMarked(ctx); }
namespace decomp::exact {
// FS_ReadFileMode1 (0029ECF0): a file read (0x29CDE0, mode 1)
static void FS_ReadFileMode1(X86Context& c) {
    Push(c, 0x1u);  // 0029ECF0 push 0x01
    Push(c, c.eax);  // 0029ECF2 push eax
    Push(c, c.ecx);  // 0029ECF3 push ecx
    Push(c, c.edx);  // 0029ECF4 push edx
    CallAt(c, 0x0029CDE0, 0x0029ECFA);  // 0029ECF5 call 0x0029CDE0
    c.esp = c.esp + 0x10u;  // 0029ECFA add esp, 0x10
    return Ret(c);  // 0029ECFD ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0029ECF0) { decomp::exact::FS_ReadFileMode1(ctx); }

// ---- from scr_misc_api.cpp ----
// Game script interface functions (agent 1, round 24): weapons by name, level changes, client names, queued
// script events and waits on entities, objectives, noclip, players' ammo and teleport, shakes and rumbles, hud
// timers, key bindings, hint strings, tracers, game messages, sounds, entity anims (goal weights, knobs, blends),
// models, bounds, contents and links, from the table the game's script interface fills at 0x302xxx-0x30bxxx (after
// those of scr_game_api.cpp and scr_ent_api.cpp).
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written instruction for instruction from drafts of tools/decomp/draft.py (each line has the instruction it comes
// from): every register the game's code sets is set the same way, pushes land where the game's do, calls are made
// with the game's return addresses, and the branches are the game's. Entity handles hold the entity's index in the
// low 12 bits (below 0x540) and the slot's serial above, checked against the table at 0x97a968 (entity, serial).
// Script strings hold a pointer to their rep, whose text starts at +6.
namespace decomp {
namespace {
using namespace regs;
}  // namespace

// ScrNotifyMap_EraseName (002FDEF0): a name's key (String_HashNoCaseSigned) erased from the int map 0x95fe00; al 1 when it was there
void ScrNotifyMap_EraseName(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x8u;  // 002FDEF0 sub esp, 0x08
    Push(c, c.esi);  // 002FDEF3 push esi
    Push(c, c.eax);  // 002FDEF4 push eax
    CallAt(c, 0x002F5470, 0x002FDEFA);  // 002FDEF5 call 0x002F5470
    W32(c.esp + 0x8u, c.eax);  // 002FDEFA mov [esp+0x08], eax
    c.esp = c.esp + 0x4u;  // 002FDEFE add esp, 0x04
    c.ecx = c.esp + 0x4u;  // 002FDF01 lea ecx, [esp+0x04]
    c.eax = c.esp + 0x8u;  // 002FDF05 lea eax, [esp+0x08]
    c.esi = 0x95FE00u;  // 002FDF09 mov esi, 0x95FE00
    CallAt(c, 0x00014E40, 0x002FDF13);  // 002FDF0E call 0x00014E40
    c.eax = R32(c.esp + 0x8u);  // 002FDF13 mov eax, [esp+0x08]
    ua = c.eax; ub = R32(0x95FE08u);
    c.esi = Pop(c);  // 002FDF1D pop esi
    if (ua != ub) {  // 002FDF1E jz 0x002FDF39
        Push(c, c.ebx);  // 002FDF20 push ebx
        Push(c, c.edi);  // 002FDF21 push edi
        Push(c, c.eax);  // 002FDF22 push eax
        c.ebx = c.esp + 0x10u;  // 002FDF23 lea ebx, [esp+0x10]
        c.edi = 0x95FE00u;  // 002FDF27 mov edi, 0x95FE00
        CallAt(c, 0x00014AF0, 0x002FDF31);  // 002FDF2C call 0x00014AF0
        c.edi = Pop(c);  // 002FDF31 pop edi
        SetLow8(c.eax, 0x1u);  // 002FDF32 mov al, 0x01
        c.ebx = Pop(c);  // 002FDF34 pop ebx
        c.esp = c.esp + 0x8u;  // 002FDF35 add esp, 0x08
        return Ret(c);  // 002FDF38 ret
    }
    SetLow8(c.eax, 0u);  // 002FDF39 xor al, al
    c.esp = c.esp + 0x8u;  // 002FDF3B add esp, 0x08
    return Ret(c);  // 002FDF3E ret
}
}  // namespace
DECOMP_FUNC(002FDEF0) { decomp::ScrNotifyMap_EraseName(ctx); }

// ---- a2 round 2 ----
// agent 2, round 2: more copies of the script object's field functions (the "scr_fields" part above): each copy's
// listing in generated/game was compared with the copy each helper was written from, instruction for instruction
// and offset for offset, its constants differing only in the name hash, the undefined value (0x922ec0 or 0x922eb4)
// or the string default setter, so each is one line naming its helper. Names follow Ghidra's list of the game:
// ScrField_<field> gives the field its undefined value when missing, ScrField_<field>_IsDefined tells whether it is
// set. Checked with made-up cases (tools/decomp/tests/a2_r2.h) and autotest.py.
// ScrField_h2ebdbc24
DECOMP_FUNC(0018E3C0) { ScrField_InitInt(ctx, 0x0018E3C0, 0x2EBDBC24, kUndefinedInt); }
// ScrField_player_target
DECOMP_FUNC(0018E460) { ScrField_InitByte(ctx, 0x0018E460, 0x19A3D654); }
// ScrField_h18cd6af8
DECOMP_FUNC(0018E510) { ScrField_InitInt(ctx, 0x0018E510, 0x18CD6AF8, kUndefinedInt); }
// ScrField_h18cd6af8_IsDefined
DECOMP_FUNC(0018E550) { ScrField_IsIntSet(ctx, 0x0018E550, 0x18CD6AF8, kUndefinedInt); }
// ScrField_hf8cb7452
DECOMP_FUNC(0018E5B0) { ScrField_InitString(ctx, 0x0018E5B0, 0xF8CB7452, 0x00458DA0); }
// ScrField_hf8cb7452_IsDefined
DECOMP_FUNC(0018E5E0) { ScrField_IsStringSet(ctx, 0x0018E5E0, 0xF8CB7452); }
// ScrField_h521b4bf0
DECOMP_FUNC(0018E6F0) { ScrField_InitInt(ctx, 0x0018E6F0, 0x521B4BF0, kUndefinedInt); }
// ScrField_h521b4bf0_IsDefined
DECOMP_FUNC(0018E730) { ScrField_IsIntSet(ctx, 0x0018E730, 0x521B4BF0, kUndefinedInt); }
// ScrField_script_uniquename
DECOMP_FUNC(0018E790) { ScrField_InitString(ctx, 0x0018E790, 0x976440C4, 0x00458DA0); }
// ScrField_script_uniquename_IsDefined
DECOMP_FUNC(0018E7C0) { ScrField_IsStringSet(ctx, 0x0018E7C0, 0x976440C4); }
// ScrField_h8ef2ad7c_IsDefined
DECOMP_FUNC(0018E860) { ScrField_IsIntSet(ctx, 0x0018E860, 0x8EF2AD7C, kUndefinedInt); }
// ScrField_hfbac8485
DECOMP_FUNC(0018E8C0) { ScrField_InitInt(ctx, 0x0018E8C0, 0xFBAC8485, kUndefinedInt); }
// ScrField_hfbac8485_IsDefined
DECOMP_FUNC(0018E900) { ScrField_IsIntSet(ctx, 0x0018E900, 0xFBAC8485, kUndefinedInt); }
// ScrField_used_an_mg42
DECOMP_FUNC(0018E960) { ScrField_InitByte(ctx, 0x0018E960, 0xA287DC52); }
// ScrField_h6d482943
DECOMP_FUNC(0018EA10) { ScrField_InitString(ctx, 0x0018EA10, 0x6D482943, 0x00458DA0); }
// ScrField_h6d482943_IsDefined
DECOMP_FUNC(0018EA40) { ScrField_IsStringSet(ctx, 0x0018EA40, 0x6D482943); }
// ScrField_h81f1fdcb
DECOMP_FUNC(0018EAA0) { ScrField_InitInt(ctx, 0x0018EAA0, 0x81F1FDCB, kUndefinedInt2); }
// ScrField_h81f1fdcb_IsDefined
DECOMP_FUNC(0018EAE0) { ScrField_IsIntSet(ctx, 0x0018EAE0, 0x81F1FDCB, kUndefinedInt2); }
// ScrField_haee61f94
DECOMP_FUNC(0018EB40) { ScrField_InitString(ctx, 0x0018EB40, 0xAEE61F94, 0x00458DA0); }
// ScrField_haee61f94_IsDefined
DECOMP_FUNC(0018EB70) { ScrField_IsStringSet(ctx, 0x0018EB70, 0xAEE61F94); }
// ScrField_hc07c63aa
DECOMP_FUNC(0018ED10) { ScrField_InitInt(ctx, 0x0018ED10, 0xC07C63AA, kUndefinedInt); }
// ScrField_script_pacifist
DECOMP_FUNC(0018EDB0) { ScrField_InitInt(ctx, 0x0018EDB0, 0x95EC6A8D, kUndefinedInt); }
// ScrField_h142a3d9e
DECOMP_FUNC(0018EE50) { ScrField_InitString(ctx, 0x0018EE50, 0x142A3D9E, 0x00458DA0); }
// ScrField_h142a3d9e_IsDefined
DECOMP_FUNC(0018EE80) { ScrField_IsStringSet(ctx, 0x0018EE80, 0x142A3D9E); }
// ScrField_h602384d4
DECOMP_FUNC(0018EEE0) { ScrField_InitByte(ctx, 0x0018EEE0, 0x602384D4); }
// ScrField_turret_use_time
DECOMP_FUNC(0018EF90) { ScrField_InitInt(ctx, 0x0018EF90, 0x1751689C, kUndefinedInt); }
// ScrField_turret_use_time_IsDefined
DECOMP_FUNC(0018EFD0) { ScrField_IsIntSet(ctx, 0x0018EFD0, 0x1751689C, kUndefinedInt); }
// ScrField_he33cb884
DECOMP_FUNC(0018F030) { ScrField_InitString(ctx, 0x0018F030, 0xE33CB884, 0x00458DA0); }
// ScrField_he33cb884_IsDefined
DECOMP_FUNC(0018F060) { ScrField_IsStringSet(ctx, 0x0018F060, 0xE33CB884); }
// ScrField_script_panzer
DECOMP_FUNC(0018F0C0) { ScrField_InitInt(ctx, 0x0018F0C0, 0x2663B762, kUndefinedInt); }
// ScrField_script_panzer_IsDefined
DECOMP_FUNC(0018F100) { ScrField_IsIntSet(ctx, 0x0018F100, 0x2663B762, kUndefinedInt); }
// ScrField_hfa9a8384
DECOMP_FUNC(0018F160) { ScrField_InitInt(ctx, 0x0018F160, 0xFA9A8384, kUndefinedInt); }
// ScrField_hfa9a8384_IsDefined
DECOMP_FUNC(0018F1A0) { ScrField_IsIntSet(ctx, 0x0018F1A0, 0xFA9A8384, kUndefinedInt); }
// ScrField_script_autosave
DECOMP_FUNC(0018F200) { ScrField_InitInt(ctx, 0x0018F200, 0xBB86CAB1, kUndefinedInt); }
// ScrField_script_autosave_IsDefined
DECOMP_FUNC(0018F240) { ScrField_IsIntSet(ctx, 0x0018F240, 0xBB86CAB1, kUndefinedInt); }
// ScrField_script_waittill
DECOMP_FUNC(0018F2A0) { ScrField_InitString(ctx, 0x0018F2A0, 0x8035694D, 0x00458DA0); }
// ScrField_script_waittill_IsDefined
DECOMP_FUNC(0018F2D0) { ScrField_IsStringSet(ctx, 0x0018F2D0, 0x8035694D); }
// ScrField_h41a569d7
namespace decomp::exact {
static void ScrField_InitFloat(X86Context& c) {
    Push(c, c.ecx);  // 0018F330 push ecx
    c.eax = R32(c.esp + 0x8u);  // 0018F331 mov eax, [esp+0x08]
    Push(c, c.esi);  // 0018F335 push esi
    Push(c, c.eax);  // 0018F336 push eax
    CallAt(c, 0x0011DB20, 0x0018F33C);  // 0018F337 call 0x0011DB20
    c.esi = c.eax;  // 0018F33C mov esi, eax
    c.esp = c.esp + 0x4u;  // 0018F33E add esp, 0x04
    if (c.esi == 0) {  // 0018F343 jnz 0x0018F34A
        c.esi = 0x922E94u;  // 0018F345 mov esi, 0x922E94
    }
    Push(c, 0x41A569D7u);  // 0018F34A push 0x41A569D7
    c.ecx = c.esi;  // 0018F34F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0018F356);  // 0018F351 call 0x0011DB70
    if (c.eax == 0) {  // 0018F358 jnz 0x0018F379
        LoadSS(c, 0, R32(0x922EACu));  // 0018F35A movss xmm0, dword ptr [0x00922EAC]
        W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 0018F362 movss [esp+0x04], xmm0
        c.ecx = R32(c.esp + 0x4u);  // 0018F368 mov ecx, [esp+0x04]
        Push(c, c.ecx);  // 0018F36C push ecx
        Push(c, 0x41A569D7u);  // 0018F36D push 0x41A569D7
        c.ecx = c.esi;  // 0018F372 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0018F379);  // 0018F374 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0018F379 pop esi
    c.ecx = Pop(c);  // 0018F37A pop ecx
    return Ret(c);  // 0018F37B ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0018F330) { decomp::exact::ScrField_InitFloat(ctx); }
// ScrField_h41a569d7_IsDefined
namespace decomp::exact {
static void ScrField_IsFloatSet(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ecx);  // 0018F380 push ecx
    Push(c, c.esi);  // 0018F381 push esi
    c.esi = R32(c.esp + 0x10u);  // 0018F382 mov esi, [esp+0x10]
    Push(c, c.esi);  // 0018F386 push esi
    CallAt(c, R32(0x922214u), 0x0018F38D);  // 0018F387 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0018F38D add esp, 0x04
    if (c.eax != 0) {  // 0018F392 jz 0x0018F3A1
        Push(c, c.esi);  // 0018F394 push esi
        CallAt(c, 0x0011DB20, 0x0018F39A);  // 0018F395 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0018F39A add esp, 0x04
        if (c.eax != 0) goto loc_0018F3AB;  // 0018F39F jnz 0x0018F3AB
    }
    c.eax = R32(c.esp + 0xCu);  // 0018F3A1 mov eax, [esp+0x0C]
    W8(c.eax, uint8_t(0x0u));  // 0018F3A5 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0018F3A8 pop esi
    c.ecx = Pop(c);  // 0018F3A9 pop ecx
    return Ret(c);  // 0018F3AA ret
loc_0018F3AB:
    Push(c, 0x41A569D7u);  // 0018F3AB push 0x41A569D7
    c.ecx = c.eax;  // 0018F3B0 mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0018F3B7);  // 0018F3B2 call 0x0011DB70
    ua = c.eax;
    LoadSS(c, 0, R32(0x922EACu));  // 0018F3B9 movss xmm0, dword ptr [0x00922EAC]
    if (ua != 0) {  // 0018F3C1 jz 0x0018F3C7
        c.eax = R32(c.eax);  // 0018F3C3 mov eax, [eax]
        goto loc_0018F3D1;  // 0018F3C5 jmp 0x0018F3D1
    }
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 0018F3C7 movss [esp+0x04], xmm0
    c.eax = R32(c.esp + 0x4u);  // 0018F3CD mov eax, [esp+0x04]
loc_0018F3D1:
    W32(c.esp + 0x4u, c.eax);  // 0018F3D1 mov [esp+0x04], eax
    LoadSS(c, 1, R32(c.esp + 0x4u));  // 0018F3D5 movss xmm1, dword ptr [esp+0x04]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 0018F3DE lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0018F3E2 jnp 0x0018F3F7
        c.eax = 0x1u;  // 0018F3E4 mov eax, 0x01
        ua = (c.eax & 0xFF);
        c.eax = R32(c.esp + 0xCu);  // 0018F3EB mov eax, [esp+0x0C]
        SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 0018F3EF setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0018F3F2 mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0018F3F4 pop esi
        c.ecx = Pop(c);  // 0018F3F5 pop ecx
        return Ret(c);  // 0018F3F6 ret
    }
    c.eax = 0u;  // 0018F3F7 xor eax, eax
    ua = (c.eax & 0xFF);
    c.eax = R32(c.esp + 0xCu);  // 0018F3FB mov eax, [esp+0x0C]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 0018F3FF setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0018F402 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0018F404 pop esi
    c.ecx = Pop(c);  // 0018F405 pop ecx
    return Ret(c);  // 0018F406 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0018F380) { decomp::exact::ScrField_IsFloatSet(ctx); }
// ScrField_script_start
namespace decomp::exact {
static void ScrField_InitInt_0018F4B0(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0018F4B0 mov eax, [esp+0x04]
    Push(c, c.esi);  // 0018F4B4 push esi
    Push(c, c.eax);  // 0018F4B5 push eax
    CallAt(c, 0x0011DB20, 0x0018F4BB);  // 0018F4B6 call 0x0011DB20
    c.esi = c.eax;  // 0018F4BB mov esi, eax
    c.esp = c.esp + 0x4u;  // 0018F4BD add esp, 0x04
    if (c.esi == 0) {  // 0018F4C2 jnz 0x0018F4C9
        c.esi = 0x922E94u;  // 0018F4C4 mov esi, 0x922E94
    }
    Push(c, 0x8109A0A9u);  // 0018F4C9 push 0x8109A0A9
    c.ecx = c.esi;  // 0018F4CE mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0018F4D5);  // 0018F4D0 call 0x0011DB70
    if (c.eax == 0) {  // 0018F4D7 jnz 0x0018F4EB
        c.eax = R32(0x922EC0u);  // 0018F4D9 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0018F4DE push eax
        Push(c, 0x8109A0A9u);  // 0018F4DF push 0x8109A0A9
        c.ecx = c.esi;  // 0018F4E4 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0018F4EB);  // 0018F4E6 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0018F4EB pop esi
    return Ret(c);  // 0018F4EC ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0018F4B0) { decomp::exact::ScrField_InitInt_0018F4B0(ctx); }
// ScrField_script_start_IsDefined
namespace decomp::exact {
static void ScrField_IsIntSet_0018F4F0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0018F4F0 push esi
    c.esi = R32(c.esp + 0xCu);  // 0018F4F1 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0018F4F5 push esi
    CallAt(c, R32(0x922214u), 0x0018F4FC);  // 0018F4F6 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0018F4FC add esp, 0x04
    if (c.eax != 0) {  // 0018F501 jz 0x0018F510
        Push(c, c.esi);  // 0018F503 push esi
        CallAt(c, 0x0011DB20, 0x0018F509);  // 0018F504 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0018F509 add esp, 0x04
        if (c.eax != 0) goto loc_0018F519;  // 0018F50E jnz 0x0018F519
    }
    c.eax = R32(c.esp + 0x8u);  // 0018F510 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0018F514 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0018F517 pop esi
    return Ret(c);  // 0018F518 ret
loc_0018F519:
    Push(c, 0x8109A0A9u);  // 0018F519 push 0x8109A0A9
    c.ecx = c.eax;  // 0018F51E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0018F525);  // 0018F520 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 0018F527 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 0018F52D jz 0x0018F53E
        c.eax = R32(c.eax);  // 0018F52F mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 0018F533 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0018F537 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0018F53A mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0018F53C pop esi
        return Ret(c);  // 0018F53D ret
    }
    c.eax = c.ecx;  // 0018F53E mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 0018F542 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0018F546 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0018F549 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0018F54B pop esi
    return Ret(c);  // 0018F54C ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0018F4F0) { decomp::exact::ScrField_IsIntSet_0018F4F0(ctx); }
// ScrField_h552cfcab
namespace decomp::exact {
static void ScrField_InitByte(X86Context& c) {
    Push(c, c.ecx);  // 0018F550 push ecx
    c.eax = R32(c.esp + 0x8u);  // 0018F551 mov eax, [esp+0x08]
    Push(c, c.esi);  // 0018F555 push esi
    Push(c, c.eax);  // 0018F556 push eax
    CallAt(c, 0x0011DB20, 0x0018F55C);  // 0018F557 call 0x0011DB20
    c.esi = c.eax;  // 0018F55C mov esi, eax
    c.esp = c.esp + 0x4u;  // 0018F55E add esp, 0x04
    if (c.esi == 0) {  // 0018F563 jnz 0x0018F56A
        c.esi = 0x922E94u;  // 0018F565 mov esi, 0x922E94
    }
    Push(c, 0x552CFCABu);  // 0018F56A push 0x552CFCAB
    c.ecx = c.esi;  // 0018F56F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0018F576);  // 0018F571 call 0x0011DB70
    if (c.eax == 0) {  // 0018F578 jnz 0x0018F595
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0018F57A mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x4u, uint8_t((c.ecx & 0xFF)));  // 0018F580 mov byte ptr [esp+0x04], cl
        c.edx = R32(c.esp + 0x4u);  // 0018F584 mov edx, [esp+0x04]
        Push(c, c.edx);  // 0018F588 push edx
        Push(c, 0x552CFCABu);  // 0018F589 push 0x552CFCAB
        c.ecx = c.esi;  // 0018F58E mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0018F595);  // 0018F590 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0018F595 pop esi
    c.ecx = Pop(c);  // 0018F596 pop ecx
    return Ret(c);  // 0018F597 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0018F550) { decomp::exact::ScrField_InitByte(ctx); }
// ScrField_h7bc62f6e
namespace decomp::exact {
static void ScrField_InitInt_0018F6B0(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0018F6B0 mov eax, [esp+0x04]
    Push(c, c.esi);  // 0018F6B4 push esi
    Push(c, c.eax);  // 0018F6B5 push eax
    CallAt(c, 0x0011DB20, 0x0018F6BB);  // 0018F6B6 call 0x0011DB20
    c.esi = c.eax;  // 0018F6BB mov esi, eax
    c.esp = c.esp + 0x4u;  // 0018F6BD add esp, 0x04
    if (c.esi == 0) {  // 0018F6C2 jnz 0x0018F6C9
        c.esi = 0x922E94u;  // 0018F6C4 mov esi, 0x922E94
    }
    Push(c, 0x7BC62F6Eu);  // 0018F6C9 push 0x7BC62F6E
    c.ecx = c.esi;  // 0018F6CE mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0018F6D5);  // 0018F6D0 call 0x0011DB70
    if (c.eax == 0) {  // 0018F6D7 jnz 0x0018F6EB
        c.eax = R32(0x922EB4u);  // 0018F6D9 mov eax, [0x00922EB4]
        Push(c, c.eax);  // 0018F6DE push eax
        Push(c, 0x7BC62F6Eu);  // 0018F6DF push 0x7BC62F6E
        c.ecx = c.esi;  // 0018F6E4 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0018F6EB);  // 0018F6E6 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0018F6EB pop esi
    return Ret(c);  // 0018F6EC ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0018F6B0) { decomp::exact::ScrField_InitInt_0018F6B0(ctx); }
// ScrField_h7bc62f6e_IsDefined
namespace decomp::exact {
static void ScrField_IsIntSet_0018F6F0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0018F6F0 push esi
    c.esi = R32(c.esp + 0xCu);  // 0018F6F1 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0018F6F5 push esi
    CallAt(c, R32(0x922214u), 0x0018F6FC);  // 0018F6F6 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0018F6FC add esp, 0x04
    if (c.eax != 0) {  // 0018F701 jz 0x0018F710
        Push(c, c.esi);  // 0018F703 push esi
        CallAt(c, 0x0011DB20, 0x0018F709);  // 0018F704 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0018F709 add esp, 0x04
        if (c.eax != 0) goto loc_0018F719;  // 0018F70E jnz 0x0018F719
    }
    c.eax = R32(c.esp + 0x8u);  // 0018F710 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0018F714 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0018F717 pop esi
    return Ret(c);  // 0018F718 ret
loc_0018F719:
    Push(c, 0x7BC62F6Eu);  // 0018F719 push 0x7BC62F6E
    c.ecx = c.eax;  // 0018F71E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0018F725);  // 0018F720 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EB4u);  // 0018F727 mov ecx, [0x00922EB4]
    if (ua != 0) {  // 0018F72D jz 0x0018F73E
        c.eax = R32(c.eax);  // 0018F72F mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 0018F733 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0018F737 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0018F73A mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0018F73C pop esi
        return Ret(c);  // 0018F73D ret
    }
    c.eax = c.ecx;  // 0018F73E mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 0018F742 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0018F746 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0018F749 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0018F74B pop esi
    return Ret(c);  // 0018F74C ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0018F6F0) { decomp::exact::ScrField_IsIntSet_0018F6F0(ctx); }
// ScrField_script_vehiclegroup
namespace decomp::exact {
static void ScrField_InitInt_0018F750(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0018F750 mov eax, [esp+0x04]
    Push(c, c.esi);  // 0018F754 push esi
    Push(c, c.eax);  // 0018F755 push eax
    CallAt(c, 0x0011DB20, 0x0018F75B);  // 0018F756 call 0x0011DB20
    c.esi = c.eax;  // 0018F75B mov esi, eax
    c.esp = c.esp + 0x4u;  // 0018F75D add esp, 0x04
    if (c.esi == 0) {  // 0018F762 jnz 0x0018F769
        c.esi = 0x922E94u;  // 0018F764 mov esi, 0x922E94
    }
    Push(c, 0xC6C08C3Fu);  // 0018F769 push 0xC6C08C3F
    c.ecx = c.esi;  // 0018F76E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0018F775);  // 0018F770 call 0x0011DB70
    if (c.eax == 0) {  // 0018F777 jnz 0x0018F78B
        c.eax = R32(0x922EC0u);  // 0018F779 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0018F77E push eax
        Push(c, 0xC6C08C3Fu);  // 0018F77F push 0xC6C08C3F
        c.ecx = c.esi;  // 0018F784 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0018F78B);  // 0018F786 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0018F78B pop esi
    return Ret(c);  // 0018F78C ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0018F750) { decomp::exact::ScrField_InitInt_0018F750(ctx); }
// ScrField_script_vehiclegroup_IsDefined
namespace decomp::exact {
static void ScrField_IsIntSet_0018F790(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0018F790 push esi
    c.esi = R32(c.esp + 0xCu);  // 0018F791 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0018F795 push esi
    CallAt(c, R32(0x922214u), 0x0018F79C);  // 0018F796 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0018F79C add esp, 0x04
    if (c.eax != 0) {  // 0018F7A1 jz 0x0018F7B0
        Push(c, c.esi);  // 0018F7A3 push esi
        CallAt(c, 0x0011DB20, 0x0018F7A9);  // 0018F7A4 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0018F7A9 add esp, 0x04
        if (c.eax != 0) goto loc_0018F7B9;  // 0018F7AE jnz 0x0018F7B9
    }
    c.eax = R32(c.esp + 0x8u);  // 0018F7B0 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0018F7B4 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0018F7B7 pop esi
    return Ret(c);  // 0018F7B8 ret
loc_0018F7B9:
    Push(c, 0xC6C08C3Fu);  // 0018F7B9 push 0xC6C08C3F
    c.ecx = c.eax;  // 0018F7BE mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0018F7C5);  // 0018F7C0 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 0018F7C7 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 0018F7CD jz 0x0018F7DE
        c.eax = R32(c.eax);  // 0018F7CF mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 0018F7D3 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0018F7D7 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0018F7DA mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0018F7DC pop esi
        return Ret(c);  // 0018F7DD ret
    }
    c.eax = c.ecx;  // 0018F7DE mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 0018F7E2 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0018F7E6 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0018F7E9 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0018F7EB pop esi
    return Ret(c);  // 0018F7EC ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0018F790) { decomp::exact::ScrField_IsIntSet_0018F790(ctx); }
// ScrField_chain_pos
namespace decomp::exact {
static void ScrField_InitInt_0018F7F0(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0018F7F0 mov eax, [esp+0x04]
    Push(c, c.esi);  // 0018F7F4 push esi
    Push(c, c.eax);  // 0018F7F5 push eax
    CallAt(c, 0x0011DB20, 0x0018F7FB);  // 0018F7F6 call 0x0011DB20
    c.esi = c.eax;  // 0018F7FB mov esi, eax
    c.esp = c.esp + 0x4u;  // 0018F7FD add esp, 0x04
    if (c.esi == 0) {  // 0018F802 jnz 0x0018F809
        c.esi = 0x922E94u;  // 0018F804 mov esi, 0x922E94
    }
    Push(c, 0x94CE2DCBu);  // 0018F809 push 0x94CE2DCB
    c.ecx = c.esi;  // 0018F80E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0018F815);  // 0018F810 call 0x0011DB70
    if (c.eax == 0) {  // 0018F817 jnz 0x0018F82B
        c.eax = R32(0x922EC0u);  // 0018F819 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0018F81E push eax
        Push(c, 0x94CE2DCBu);  // 0018F81F push 0x94CE2DCB
        c.ecx = c.esi;  // 0018F824 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0018F82B);  // 0018F826 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0018F82B pop esi
    return Ret(c);  // 0018F82C ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0018F7F0) { decomp::exact::ScrField_InitInt_0018F7F0(ctx); }
// ScrField_chain_pos_IsDefined
namespace decomp::exact {
static void ScrField_IsIntSet_0018F830(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0018F830 push esi
    c.esi = R32(c.esp + 0xCu);  // 0018F831 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0018F835 push esi
    CallAt(c, R32(0x922214u), 0x0018F83C);  // 0018F836 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0018F83C add esp, 0x04
    if (c.eax != 0) {  // 0018F841 jz 0x0018F850
        Push(c, c.esi);  // 0018F843 push esi
        CallAt(c, 0x0011DB20, 0x0018F849);  // 0018F844 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0018F849 add esp, 0x04
        if (c.eax != 0) goto loc_0018F859;  // 0018F84E jnz 0x0018F859
    }
    c.eax = R32(c.esp + 0x8u);  // 0018F850 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0018F854 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0018F857 pop esi
    return Ret(c);  // 0018F858 ret
loc_0018F859:
    Push(c, 0x94CE2DCBu);  // 0018F859 push 0x94CE2DCB
    c.ecx = c.eax;  // 0018F85E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0018F865);  // 0018F860 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 0018F867 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 0018F86D jz 0x0018F87E
        c.eax = R32(c.eax);  // 0018F86F mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 0018F873 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0018F877 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0018F87A mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0018F87C pop esi
        return Ret(c);  // 0018F87D ret
    }
    c.eax = c.ecx;  // 0018F87E mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 0018F882 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0018F886 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0018F889 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0018F88B pop esi
    return Ret(c);  // 0018F88C ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0018F830) { decomp::exact::ScrField_IsIntSet_0018F830(ctx); }
// ScrField_drophealth
namespace decomp::exact {
static void ScrField_InitInt_0018F930(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0018F930 mov eax, [esp+0x04]
    Push(c, c.esi);  // 0018F934 push esi
    Push(c, c.eax);  // 0018F935 push eax
    CallAt(c, 0x0011DB20, 0x0018F93B);  // 0018F936 call 0x0011DB20
    c.esi = c.eax;  // 0018F93B mov esi, eax
    c.esp = c.esp + 0x4u;  // 0018F93D add esp, 0x04
    if (c.esi == 0) {  // 0018F942 jnz 0x0018F949
        c.esi = 0x922E94u;  // 0018F944 mov esi, 0x922E94
    }
    Push(c, 0xD66DCF8Cu);  // 0018F949 push 0xD66DCF8C
    c.ecx = c.esi;  // 0018F94E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0018F955);  // 0018F950 call 0x0011DB70
    if (c.eax == 0) {  // 0018F957 jnz 0x0018F96B
        c.eax = R32(0x922EC0u);  // 0018F959 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0018F95E push eax
        Push(c, 0xD66DCF8Cu);  // 0018F95F push 0xD66DCF8C
        c.ecx = c.esi;  // 0018F964 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0018F96B);  // 0018F966 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0018F96B pop esi
    return Ret(c);  // 0018F96C ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0018F930) { decomp::exact::ScrField_InitInt_0018F930(ctx); }
// ScrField_h60d7df22
namespace decomp::exact {
static void ScrField_InitInt_0018F9D0(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0018F9D0 mov eax, [esp+0x04]
    Push(c, c.esi);  // 0018F9D4 push esi
    Push(c, c.eax);  // 0018F9D5 push eax
    CallAt(c, 0x0011DB20, 0x0018F9DB);  // 0018F9D6 call 0x0011DB20
    c.esi = c.eax;  // 0018F9DB mov esi, eax
    c.esp = c.esp + 0x4u;  // 0018F9DD add esp, 0x04
    if (c.esi == 0) {  // 0018F9E2 jnz 0x0018F9E9
        c.esi = 0x922E94u;  // 0018F9E4 mov esi, 0x922E94
    }
    Push(c, 0x60D7DF22u);  // 0018F9E9 push 0x60D7DF22
    c.ecx = c.esi;  // 0018F9EE mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0018F9F5);  // 0018F9F0 call 0x0011DB70
    if (c.eax == 0) {  // 0018F9F7 jnz 0x0018FA0B
        c.eax = R32(0x922EC0u);  // 0018F9F9 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0018F9FE push eax
        Push(c, 0x60D7DF22u);  // 0018F9FF push 0x60D7DF22
        c.ecx = c.esi;  // 0018FA04 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0018FA0B);  // 0018FA06 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0018FA0B pop esi
    return Ret(c);  // 0018FA0C ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0018F9D0) { decomp::exact::ScrField_InitInt_0018F9D0(ctx); }
// ScrField_h60d7df22_IsDefined
namespace decomp::exact {
static void ScrField_IsIntSet_0018FA10(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0018FA10 push esi
    c.esi = R32(c.esp + 0xCu);  // 0018FA11 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0018FA15 push esi
    CallAt(c, R32(0x922214u), 0x0018FA1C);  // 0018FA16 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0018FA1C add esp, 0x04
    if (c.eax != 0) {  // 0018FA21 jz 0x0018FA30
        Push(c, c.esi);  // 0018FA23 push esi
        CallAt(c, 0x0011DB20, 0x0018FA29);  // 0018FA24 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0018FA29 add esp, 0x04
        if (c.eax != 0) goto loc_0018FA39;  // 0018FA2E jnz 0x0018FA39
    }
    c.eax = R32(c.esp + 0x8u);  // 0018FA30 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0018FA34 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0018FA37 pop esi
    return Ret(c);  // 0018FA38 ret
loc_0018FA39:
    Push(c, 0x60D7DF22u);  // 0018FA39 push 0x60D7DF22
    c.ecx = c.eax;  // 0018FA3E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0018FA45);  // 0018FA40 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 0018FA47 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 0018FA4D jz 0x0018FA5E
        c.eax = R32(c.eax);  // 0018FA4F mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 0018FA53 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0018FA57 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0018FA5A mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0018FA5C pop esi
        return Ret(c);  // 0018FA5D ret
    }
    c.eax = c.ecx;  // 0018FA5E mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 0018FA62 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0018FA66 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0018FA69 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0018FA6B pop esi
    return Ret(c);  // 0018FA6C ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0018FA10) { decomp::exact::ScrField_IsIntSet_0018FA10(ctx); }
// ScrField_script_delay_max
namespace decomp::exact {
static void ScrField_InitFloat_0018FB10(X86Context& c) {
    Push(c, c.ecx);  // 0018FB10 push ecx
    c.eax = R32(c.esp + 0x8u);  // 0018FB11 mov eax, [esp+0x08]
    Push(c, c.esi);  // 0018FB15 push esi
    Push(c, c.eax);  // 0018FB16 push eax
    CallAt(c, 0x0011DB20, 0x0018FB1C);  // 0018FB17 call 0x0011DB20
    c.esi = c.eax;  // 0018FB1C mov esi, eax
    c.esp = c.esp + 0x4u;  // 0018FB1E add esp, 0x04
    if (c.esi == 0) {  // 0018FB23 jnz 0x0018FB2A
        c.esi = 0x922E94u;  // 0018FB25 mov esi, 0x922E94
    }
    Push(c, 0x6C663F49u);  // 0018FB2A push 0x6C663F49
    c.ecx = c.esi;  // 0018FB2F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0018FB36);  // 0018FB31 call 0x0011DB70
    if (c.eax == 0) {  // 0018FB38 jnz 0x0018FB59
        LoadSS(c, 0, R32(0x922EACu));  // 0018FB3A movss xmm0, dword ptr [0x00922EAC]
        W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 0018FB42 movss [esp+0x04], xmm0
        c.ecx = R32(c.esp + 0x4u);  // 0018FB48 mov ecx, [esp+0x04]
        Push(c, c.ecx);  // 0018FB4C push ecx
        Push(c, 0x6C663F49u);  // 0018FB4D push 0x6C663F49
        c.ecx = c.esi;  // 0018FB52 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0018FB59);  // 0018FB54 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0018FB59 pop esi
    c.ecx = Pop(c);  // 0018FB5A pop ecx
    return Ret(c);  // 0018FB5B ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0018FB10) { decomp::exact::ScrField_InitFloat_0018FB10(ctx); }
// ScrField_hb5ef42c3
namespace decomp::exact {
static void ScrField_InitInt_0018FBF0(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0018FBF0 mov eax, [esp+0x04]
    Push(c, c.esi);  // 0018FBF4 push esi
    Push(c, c.eax);  // 0018FBF5 push eax
    CallAt(c, 0x0011DB20, 0x0018FBFB);  // 0018FBF6 call 0x0011DB20
    c.esi = c.eax;  // 0018FBFB mov esi, eax
    c.esp = c.esp + 0x4u;  // 0018FBFD add esp, 0x04
    if (c.esi == 0) {  // 0018FC02 jnz 0x0018FC09
        c.esi = 0x922E94u;  // 0018FC04 mov esi, 0x922E94
    }
    Push(c, 0xB5EF42C3u);  // 0018FC09 push 0xB5EF42C3
    c.ecx = c.esi;  // 0018FC0E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0018FC15);  // 0018FC10 call 0x0011DB70
    if (c.eax == 0) {  // 0018FC17 jnz 0x0018FC2B
        c.eax = R32(0x922EC0u);  // 0018FC19 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0018FC1E push eax
        Push(c, 0xB5EF42C3u);  // 0018FC1F push 0xB5EF42C3
        c.ecx = c.esi;  // 0018FC24 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0018FC2B);  // 0018FC26 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0018FC2B pop esi
    return Ret(c);  // 0018FC2C ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0018FBF0) { decomp::exact::ScrField_InitInt_0018FBF0(ctx); }
// ScrField_hb5ef42c3_IsDefined
namespace decomp::exact {
static void ScrField_IsIntSet_0018FC30(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0018FC30 push esi
    c.esi = R32(c.esp + 0xCu);  // 0018FC31 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0018FC35 push esi
    CallAt(c, R32(0x922214u), 0x0018FC3C);  // 0018FC36 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0018FC3C add esp, 0x04
    if (c.eax != 0) {  // 0018FC41 jz 0x0018FC50
        Push(c, c.esi);  // 0018FC43 push esi
        CallAt(c, 0x0011DB20, 0x0018FC49);  // 0018FC44 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0018FC49 add esp, 0x04
        if (c.eax != 0) goto loc_0018FC59;  // 0018FC4E jnz 0x0018FC59
    }
    c.eax = R32(c.esp + 0x8u);  // 0018FC50 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0018FC54 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0018FC57 pop esi
    return Ret(c);  // 0018FC58 ret
loc_0018FC59:
    Push(c, 0xB5EF42C3u);  // 0018FC59 push 0xB5EF42C3
    c.ecx = c.eax;  // 0018FC5E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0018FC65);  // 0018FC60 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 0018FC67 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 0018FC6D jz 0x0018FC7E
        c.eax = R32(c.eax);  // 0018FC6F mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 0018FC73 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0018FC77 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0018FC7A mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0018FC7C pop esi
        return Ret(c);  // 0018FC7D ret
    }
    c.eax = c.ecx;  // 0018FC7E mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 0018FC82 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0018FC86 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0018FC89 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0018FC8B pop esi
    return Ret(c);  // 0018FC8C ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0018FC30) { decomp::exact::ScrField_IsIntSet_0018FC30(ctx); }
// ScrField_script_battle
namespace decomp::exact {
static void ScrField_InitInt_0018FC90(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0018FC90 mov eax, [esp+0x04]
    Push(c, c.esi);  // 0018FC94 push esi
    Push(c, c.eax);  // 0018FC95 push eax
    CallAt(c, 0x0011DB20, 0x0018FC9B);  // 0018FC96 call 0x0011DB20
    c.esi = c.eax;  // 0018FC9B mov esi, eax
    c.esp = c.esp + 0x4u;  // 0018FC9D add esp, 0x04
    if (c.esi == 0) {  // 0018FCA2 jnz 0x0018FCA9
        c.esi = 0x922E94u;  // 0018FCA4 mov esi, 0x922E94
    }
    Push(c, 0x26E8E55u);  // 0018FCA9 push 0x26E8E55
    c.ecx = c.esi;  // 0018FCAE mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0018FCB5);  // 0018FCB0 call 0x0011DB70
    if (c.eax == 0) {  // 0018FCB7 jnz 0x0018FCCB
        c.eax = R32(0x922EC0u);  // 0018FCB9 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0018FCBE push eax
        Push(c, 0x26E8E55u);  // 0018FCBF push 0x26E8E55
        c.ecx = c.esi;  // 0018FCC4 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0018FCCB);  // 0018FCC6 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0018FCCB pop esi
    return Ret(c);  // 0018FCCC ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0018FC90) { decomp::exact::ScrField_InitInt_0018FC90(ctx); }
// ScrField_script_animname
namespace decomp::exact {
static void ScrField_InitString(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0018FD30 mov eax, [esp+0x04]
    Push(c, c.eax);  // 0018FD34 push eax
    CallAt(c, 0x0011DB20, 0x0018FD3A);  // 0018FD35 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0018FD3A add esp, 0x04
    if (c.eax == 0) {  // 0018FD3F jnz 0x0018FD46
        c.eax = 0x922E94u;  // 0018FD41 mov eax, 0x922E94
    }
    Push(c, 0x41A849D7u);  // 0018FD46 push 0x41A849D7
    c.ecx = c.eax;  // 0018FD4B mov ecx, eax
    CallAt(c, 0x00458DA0, 0x0018FD52);  // 0018FD4D call 0x00458DA0
    return Ret(c);  // 0018FD52 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0018FD30) { decomp::exact::ScrField_InitString(ctx); }
// ScrField_script_animname_IsDefined
namespace decomp::exact {
static void ScrField_IsStringSet(X86Context& c) {
    Push(c, c.ecx);  // 0018FD60 push ecx
    Push(c, c.esi);  // 0018FD61 push esi
    c.esi = R32(c.esp + 0x10u);  // 0018FD62 mov esi, [esp+0x10]
    Push(c, c.esi);  // 0018FD66 push esi
    CallAt(c, R32(0x922214u), 0x0018FD6D);  // 0018FD67 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0018FD6D add esp, 0x04
    if (c.eax != 0) {  // 0018FD72 jz 0x0018FD81
        Push(c, c.esi);  // 0018FD74 push esi
        CallAt(c, 0x0011DB20, 0x0018FD7A);  // 0018FD75 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0018FD7A add esp, 0x04
        if (c.eax != 0) goto loc_0018FD8B;  // 0018FD7F jnz 0x0018FD8B
    }
    c.eax = R32(c.esp + 0xCu);  // 0018FD81 mov eax, [esp+0x0C]
    W8(c.eax, uint8_t(0x0u));  // 0018FD85 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0018FD88 pop esi
    c.ecx = Pop(c);  // 0018FD89 pop ecx
    return Ret(c);  // 0018FD8A ret
loc_0018FD8B:
    Push(c, 0x41A849D7u);  // 0018FD8B push 0x41A849D7
    c.ecx = c.esp + 0x8u;  // 0018FD90 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0018FD94 push ecx
    c.ecx = c.eax;  // 0018FD95 mov ecx, eax
    CallAt(c, 0x0052BD10, 0x0018FD9C);  // 0018FD97 call 0x0052BD10
    c.ecx = R32(c.eax);  // 0018FD9C mov ecx, [eax]
    c.esi = R32(c.esp + 0xCu);  // 0018FD9E mov esi, [esp+0x0C]
    SetLow8(c.edx, (c.ecx != 0) ? 1u : 0u);  // 0018FDA4 setnz dl
    c.ecx = c.esp + 0x4u;  // 0018FDA7 lea ecx, [esp+0x04]
    W8(c.esi, uint8_t((c.edx & 0xFF)));  // 0018FDAB mov byte ptr [esi], dl
    CallAt(c, 0x0011D640, 0x0018FDB2);  // 0018FDAD call 0x0011D640
    c.eax = c.esi;  // 0018FDB2 mov eax, esi
    c.esi = Pop(c);  // 0018FDB4 pop esi
    c.ecx = Pop(c);  // 0018FDB5 pop ecx
    return Ret(c);  // 0018FDB6 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0018FD60) { decomp::exact::ScrField_IsStringSet(ctx); }
// ScrField_script_fallback
namespace decomp::exact {
static void ScrField_InitInt_0018FDC0(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0018FDC0 mov eax, [esp+0x04]
    Push(c, c.esi);  // 0018FDC4 push esi
    Push(c, c.eax);  // 0018FDC5 push eax
    CallAt(c, 0x0011DB20, 0x0018FDCB);  // 0018FDC6 call 0x0011DB20
    c.esi = c.eax;  // 0018FDCB mov esi, eax
    c.esp = c.esp + 0x4u;  // 0018FDCD add esp, 0x04
    if (c.esi == 0) {  // 0018FDD2 jnz 0x0018FDD9
        c.esi = 0x922E94u;  // 0018FDD4 mov esi, 0x922E94
    }
    Push(c, 0x8BBE4822u);  // 0018FDD9 push 0x8BBE4822
    c.ecx = c.esi;  // 0018FDDE mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0018FDE5);  // 0018FDE0 call 0x0011DB70
    if (c.eax == 0) {  // 0018FDE7 jnz 0x0018FDFB
        c.eax = R32(0x922EC0u);  // 0018FDE9 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0018FDEE push eax
        Push(c, 0x8BBE4822u);  // 0018FDEF push 0x8BBE4822
        c.ecx = c.esi;  // 0018FDF4 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0018FDFB);  // 0018FDF6 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0018FDFB pop esi
    return Ret(c);  // 0018FDFC ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0018FDC0) { decomp::exact::ScrField_InitInt_0018FDC0(ctx); }
// ScrField_h0bfd0e20
namespace decomp::exact {
static void ScrField_InitInt_0018FF40(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0018FF40 mov eax, [esp+0x04]
    Push(c, c.esi);  // 0018FF44 push esi
    Push(c, c.eax);  // 0018FF45 push eax
    CallAt(c, 0x0011DB20, 0x0018FF4B);  // 0018FF46 call 0x0011DB20
    c.esi = c.eax;  // 0018FF4B mov esi, eax
    c.esp = c.esp + 0x4u;  // 0018FF4D add esp, 0x04
    if (c.esi == 0) {  // 0018FF52 jnz 0x0018FF59
        c.esi = 0x922E94u;  // 0018FF54 mov esi, 0x922E94
    }
    Push(c, 0xBFD0E20u);  // 0018FF59 push 0xBFD0E20
    c.ecx = c.esi;  // 0018FF5E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0018FF65);  // 0018FF60 call 0x0011DB70
    if (c.eax == 0) {  // 0018FF67 jnz 0x0018FF7B
        c.eax = R32(0x922EC0u);  // 0018FF69 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0018FF6E push eax
        Push(c, 0xBFD0E20u);  // 0018FF6F push 0xBFD0E20
        c.ecx = c.esi;  // 0018FF74 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0018FF7B);  // 0018FF76 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0018FF7B pop esi
    return Ret(c);  // 0018FF7C ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0018FF40) { decomp::exact::ScrField_InitInt_0018FF40(ctx); }
// ScrField_h17138232
namespace decomp::exact {
static void ScrField_InitString_0018FFE0(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0018FFE0 mov eax, [esp+0x04]
    Push(c, c.eax);  // 0018FFE4 push eax
    CallAt(c, 0x0011DB20, 0x0018FFEA);  // 0018FFE5 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0018FFEA add esp, 0x04
    if (c.eax == 0) {  // 0018FFEF jnz 0x0018FFF6
        c.eax = 0x922E94u;  // 0018FFF1 mov eax, 0x922E94
    }
    Push(c, 0x17138232u);  // 0018FFF6 push 0x17138232
    c.ecx = c.eax;  // 0018FFFB mov ecx, eax
    CallAt(c, 0x00458DA0, 0x00190002);  // 0018FFFD call 0x00458DA0
    return Ret(c);  // 00190002 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(0018FFE0) { decomp::exact::ScrField_InitString_0018FFE0(ctx); }
// ScrField_h17138232_IsDefined
namespace decomp::exact {
static void ScrField_IsStringSet_00190010(X86Context& c) {
    Push(c, c.ecx);  // 00190010 push ecx
    Push(c, c.esi);  // 00190011 push esi
    c.esi = R32(c.esp + 0x10u);  // 00190012 mov esi, [esp+0x10]
    Push(c, c.esi);  // 00190016 push esi
    CallAt(c, R32(0x922214u), 0x0019001D);  // 00190017 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0019001D add esp, 0x04
    if (c.eax != 0) {  // 00190022 jz 0x00190031
        Push(c, c.esi);  // 00190024 push esi
        CallAt(c, 0x0011DB20, 0x0019002A);  // 00190025 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0019002A add esp, 0x04
        if (c.eax != 0) goto loc_0019003B;  // 0019002F jnz 0x0019003B
    }
    c.eax = R32(c.esp + 0xCu);  // 00190031 mov eax, [esp+0x0C]
    W8(c.eax, uint8_t(0x0u));  // 00190035 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 00190038 pop esi
    c.ecx = Pop(c);  // 00190039 pop ecx
    return Ret(c);  // 0019003A ret
loc_0019003B:
    Push(c, 0x17138232u);  // 0019003B push 0x17138232
    c.ecx = c.esp + 0x8u;  // 00190040 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 00190044 push ecx
    c.ecx = c.eax;  // 00190045 mov ecx, eax
    CallAt(c, 0x0052BD10, 0x0019004C);  // 00190047 call 0x0052BD10
    c.ecx = R32(c.eax);  // 0019004C mov ecx, [eax]
    c.esi = R32(c.esp + 0xCu);  // 0019004E mov esi, [esp+0x0C]
    SetLow8(c.edx, (c.ecx != 0) ? 1u : 0u);  // 00190054 setnz dl
    c.ecx = c.esp + 0x4u;  // 00190057 lea ecx, [esp+0x04]
    W8(c.esi, uint8_t((c.edx & 0xFF)));  // 0019005B mov byte ptr [esi], dl
    CallAt(c, 0x0011D640, 0x00190062);  // 0019005D call 0x0011D640
    c.eax = c.esi;  // 00190062 mov eax, esi
    c.esi = Pop(c);  // 00190064 pop esi
    c.ecx = Pop(c);  // 00190065 pop ecx
    return Ret(c);  // 00190066 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(00190010) { decomp::exact::ScrField_IsStringSet_00190010(ctx); }
// ScrField_anim_alertness_IsDefined
namespace decomp::exact {
static void ScrField_IsIntSet_001900B0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 001900B0 push esi
    c.esi = R32(c.esp + 0xCu);  // 001900B1 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 001900B5 push esi
    CallAt(c, R32(0x922214u), 0x001900BC);  // 001900B6 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 001900BC add esp, 0x04
    if (c.eax != 0) {  // 001900C1 jz 0x001900D0
        Push(c, c.esi);  // 001900C3 push esi
        CallAt(c, 0x0011DB20, 0x001900C9);  // 001900C4 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 001900C9 add esp, 0x04
        if (c.eax != 0) goto loc_001900D9;  // 001900CE jnz 0x001900D9
    }
    c.eax = R32(c.esp + 0x8u);  // 001900D0 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 001900D4 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 001900D7 pop esi
    return Ret(c);  // 001900D8 ret
loc_001900D9:
    Push(c, 0x764918AEu);  // 001900D9 push 0x764918AE
    c.ecx = c.eax;  // 001900DE mov ecx, eax
    CallAt(c, 0x0011DB70, 0x001900E5);  // 001900E0 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EB4u);  // 001900E7 mov ecx, [0x00922EB4]
    if (ua != 0) {  // 001900ED jz 0x001900FE
        c.eax = R32(c.eax);  // 001900EF mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 001900F3 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 001900F7 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 001900FA mov byte ptr [eax], cl
        c.esi = Pop(c);  // 001900FC pop esi
        return Ret(c);  // 001900FD ret
    }
    c.eax = c.ecx;  // 001900FE mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 00190102 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 00190106 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00190109 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0019010B pop esi
    return Ret(c);  // 0019010C ret
}
}  // namespace decomp::exact
DECOMP_FUNC(001900B0) { decomp::exact::ScrField_IsIntSet_001900B0(ctx); }
// ScrField_he057503b
namespace decomp::exact {
static void ScrField_InitZero(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00190110 mov eax, [esp+0x04]
    Push(c, c.esi);  // 00190114 push esi
    Push(c, c.eax);  // 00190115 push eax
    CallAt(c, 0x0011DB20, 0x0019011B);  // 00190116 call 0x0011DB20
    c.esi = c.eax;  // 0019011B mov esi, eax
    c.esp = c.esp + 0x4u;  // 0019011D add esp, 0x04
    if (c.esi == 0) {  // 00190122 jnz 0x00190129
        c.esi = 0x922E94u;  // 00190124 mov esi, 0x922E94
    }
    Push(c, 0xE057503Bu);  // 00190129 push 0xE057503B
    c.ecx = c.esi;  // 0019012E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00190135);  // 00190130 call 0x0011DB70
    if (c.eax == 0) {  // 00190137 jnz 0x00190146
        Push(c, c.eax);  // 00190139 push eax
        Push(c, 0xE057503Bu);  // 0019013A push 0xE057503B
        c.ecx = c.esi;  // 0019013F mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00190146);  // 00190141 call 0x0011EA10
    }
    c.esi = Pop(c);  // 00190146 pop esi
    return Ret(c);  // 00190147 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(00190110) { decomp::exact::ScrField_InitZero(ctx); }
// ScrField_ha066a2f6
namespace decomp::exact {
static void ScrField_InitString_00190150(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00190150 mov eax, [esp+0x04]
    Push(c, c.eax);  // 00190154 push eax
    CallAt(c, 0x0011DB20, 0x0019015A);  // 00190155 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0019015A add esp, 0x04
    if (c.eax == 0) {  // 0019015F jnz 0x00190166
        c.eax = 0x922E94u;  // 00190161 mov eax, 0x922E94
    }
    Push(c, 0xA066A2F6u);  // 00190166 push 0xA066A2F6
    c.ecx = c.eax;  // 0019016B mov ecx, eax
    CallAt(c, 0x00458DA0, 0x00190172);  // 0019016D call 0x00458DA0
    return Ret(c);  // 00190172 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(00190150) { decomp::exact::ScrField_InitString_00190150(ctx); }
// ScrField_ha066a2f6_IsDefined
namespace decomp::exact {
static void ScrField_IsStringSet_00190180(X86Context& c) {
    Push(c, c.ecx);  // 00190180 push ecx
    Push(c, c.esi);  // 00190181 push esi
    c.esi = R32(c.esp + 0x10u);  // 00190182 mov esi, [esp+0x10]
    Push(c, c.esi);  // 00190186 push esi
    CallAt(c, R32(0x922214u), 0x0019018D);  // 00190187 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0019018D add esp, 0x04
    if (c.eax != 0) {  // 00190192 jz 0x001901A1
        Push(c, c.esi);  // 00190194 push esi
        CallAt(c, 0x0011DB20, 0x0019019A);  // 00190195 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0019019A add esp, 0x04
        if (c.eax != 0) goto loc_001901AB;  // 0019019F jnz 0x001901AB
    }
    c.eax = R32(c.esp + 0xCu);  // 001901A1 mov eax, [esp+0x0C]
    W8(c.eax, uint8_t(0x0u));  // 001901A5 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 001901A8 pop esi
    c.ecx = Pop(c);  // 001901A9 pop ecx
    return Ret(c);  // 001901AA ret
loc_001901AB:
    Push(c, 0xA066A2F6u);  // 001901AB push 0xA066A2F6
    c.ecx = c.esp + 0x8u;  // 001901B0 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 001901B4 push ecx
    c.ecx = c.eax;  // 001901B5 mov ecx, eax
    CallAt(c, 0x0052BD10, 0x001901BC);  // 001901B7 call 0x0052BD10
    c.ecx = R32(c.eax);  // 001901BC mov ecx, [eax]
    c.esi = R32(c.esp + 0xCu);  // 001901BE mov esi, [esp+0x0C]
    SetLow8(c.edx, (c.ecx != 0) ? 1u : 0u);  // 001901C4 setnz dl
    c.ecx = c.esp + 0x4u;  // 001901C7 lea ecx, [esp+0x04]
    W8(c.esi, uint8_t((c.edx & 0xFF)));  // 001901CB mov byte ptr [esi], dl
    CallAt(c, 0x0011D640, 0x001901D2);  // 001901CD call 0x0011D640
    c.eax = c.esi;  // 001901D2 mov eax, esi
    c.esi = Pop(c);  // 001901D4 pop esi
    c.ecx = Pop(c);  // 001901D5 pop ecx
    return Ret(c);  // 001901D6 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(00190180) { decomp::exact::ScrField_IsStringSet_00190180(ctx); }
// ScrField_script_chain
namespace decomp::exact {
static void ScrField_InitString_001901E0(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 001901E0 mov eax, [esp+0x04]
    Push(c, c.eax);  // 001901E4 push eax
    CallAt(c, 0x0011DB20, 0x001901EA);  // 001901E5 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 001901EA add esp, 0x04
    if (c.eax == 0) {  // 001901EF jnz 0x001901F6
        c.eax = 0x922E94u;  // 001901F1 mov eax, 0x922E94
    }
    Push(c, 0x8007A3D3u);  // 001901F6 push 0x8007A3D3
    c.ecx = c.eax;  // 001901FB mov ecx, eax
    CallAt(c, 0x00458DA0, 0x00190202);  // 001901FD call 0x00458DA0
    return Ret(c);  // 00190202 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(001901E0) { decomp::exact::ScrField_InitString_001901E0(ctx); }
// ScrField_script_chain_IsDefined
namespace decomp::exact {
static void ScrField_IsStringSet_00190210(X86Context& c) {
    Push(c, c.ecx);  // 00190210 push ecx
    Push(c, c.esi);  // 00190211 push esi
    c.esi = R32(c.esp + 0x10u);  // 00190212 mov esi, [esp+0x10]
    Push(c, c.esi);  // 00190216 push esi
    CallAt(c, R32(0x922214u), 0x0019021D);  // 00190217 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0019021D add esp, 0x04
    if (c.eax != 0) {  // 00190222 jz 0x00190231
        Push(c, c.esi);  // 00190224 push esi
        CallAt(c, 0x0011DB20, 0x0019022A);  // 00190225 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0019022A add esp, 0x04
        if (c.eax != 0) goto loc_0019023B;  // 0019022F jnz 0x0019023B
    }
    c.eax = R32(c.esp + 0xCu);  // 00190231 mov eax, [esp+0x0C]
    W8(c.eax, uint8_t(0x0u));  // 00190235 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 00190238 pop esi
    c.ecx = Pop(c);  // 00190239 pop ecx
    return Ret(c);  // 0019023A ret
loc_0019023B:
    Push(c, 0x8007A3D3u);  // 0019023B push 0x8007A3D3
    c.ecx = c.esp + 0x8u;  // 00190240 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 00190244 push ecx
    c.ecx = c.eax;  // 00190245 mov ecx, eax
    CallAt(c, 0x0052BD10, 0x0019024C);  // 00190247 call 0x0052BD10
    c.ecx = R32(c.eax);  // 0019024C mov ecx, [eax]
    c.esi = R32(c.esp + 0xCu);  // 0019024E mov esi, [esp+0x0C]
    SetLow8(c.edx, (c.ecx != 0) ? 1u : 0u);  // 00190254 setnz dl
    c.ecx = c.esp + 0x4u;  // 00190257 lea ecx, [esp+0x04]
    W8(c.esi, uint8_t((c.edx & 0xFF)));  // 0019025B mov byte ptr [esi], dl
    CallAt(c, 0x0011D640, 0x00190262);  // 0019025D call 0x0011D640
    c.eax = c.esi;  // 00190262 mov eax, esi
    c.esi = Pop(c);  // 00190264 pop esi
    c.ecx = Pop(c);  // 00190265 pop ecx
    return Ret(c);  // 00190266 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(00190210) { decomp::exact::ScrField_IsStringSet_00190210(ctx); }
// ScrField_anim_special_IsDefined
namespace decomp::exact {
static void ScrField_IsIntSet_001902B0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 001902B0 push esi
    c.esi = R32(c.esp + 0xCu);  // 001902B1 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 001902B5 push esi
    CallAt(c, R32(0x922214u), 0x001902BC);  // 001902B6 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 001902BC add esp, 0x04
    if (c.eax != 0) {  // 001902C1 jz 0x001902D0
        Push(c, c.esi);  // 001902C3 push esi
        CallAt(c, 0x0011DB20, 0x001902C9);  // 001902C4 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 001902C9 add esp, 0x04
        if (c.eax != 0) goto loc_001902D9;  // 001902CE jnz 0x001902D9
    }
    c.eax = R32(c.esp + 0x8u);  // 001902D0 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 001902D4 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 001902D7 pop esi
    return Ret(c);  // 001902D8 ret
loc_001902D9:
    Push(c, 0x175567A8u);  // 001902D9 push 0x175567A8
    c.ecx = c.eax;  // 001902DE mov ecx, eax
    CallAt(c, 0x0011DB70, 0x001902E5);  // 001902E0 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EB4u);  // 001902E7 mov ecx, [0x00922EB4]
    if (ua != 0) {  // 001902ED jz 0x001902FE
        c.eax = R32(c.eax);  // 001902EF mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 001902F3 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 001902F7 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 001902FA mov byte ptr [eax], cl
        c.esi = Pop(c);  // 001902FC pop esi
        return Ret(c);  // 001902FD ret
    }
    c.eax = c.ecx;  // 001902FE mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 00190302 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 00190306 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00190309 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0019030B pop esi
    return Ret(c);  // 0019030C ret
}
}  // namespace decomp::exact
DECOMP_FUNC(001902B0) { decomp::exact::ScrField_IsIntSet_001902B0(ctx); }
// ScrField_hac91e5fb
namespace decomp::exact {
static void ScrField_InitInt_00190310(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00190310 mov eax, [esp+0x04]
    Push(c, c.esi);  // 00190314 push esi
    Push(c, c.eax);  // 00190315 push eax
    CallAt(c, 0x0011DB20, 0x0019031B);  // 00190316 call 0x0011DB20
    c.esi = c.eax;  // 0019031B mov esi, eax
    c.esp = c.esp + 0x4u;  // 0019031D add esp, 0x04
    if (c.esi == 0) {  // 00190322 jnz 0x00190329
        c.esi = 0x922E94u;  // 00190324 mov esi, 0x922E94
    }
    Push(c, 0xAC91E5FBu);  // 00190329 push 0xAC91E5FB
    c.ecx = c.esi;  // 0019032E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00190335);  // 00190330 call 0x0011DB70
    if (c.eax == 0) {  // 00190337 jnz 0x0019034B
        c.eax = R32(0x922EC0u);  // 00190339 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0019033E push eax
        Push(c, 0xAC91E5FBu);  // 0019033F push 0xAC91E5FB
        c.ecx = c.esi;  // 00190344 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0019034B);  // 00190346 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0019034B pop esi
    return Ret(c);  // 0019034C ret
}
}  // namespace decomp::exact
DECOMP_FUNC(00190310) { decomp::exact::ScrField_InitInt_00190310(ctx); }
// ScrField_hac91e5fb_IsDefined
namespace decomp::exact {
static void ScrField_IsIntSet_00190350(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 00190350 push esi
    c.esi = R32(c.esp + 0xCu);  // 00190351 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 00190355 push esi
    CallAt(c, R32(0x922214u), 0x0019035C);  // 00190356 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0019035C add esp, 0x04
    if (c.eax != 0) {  // 00190361 jz 0x00190370
        Push(c, c.esi);  // 00190363 push esi
        CallAt(c, 0x0011DB20, 0x00190369);  // 00190364 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00190369 add esp, 0x04
        if (c.eax != 0) goto loc_00190379;  // 0019036E jnz 0x00190379
    }
    c.eax = R32(c.esp + 0x8u);  // 00190370 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 00190374 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 00190377 pop esi
    return Ret(c);  // 00190378 ret
loc_00190379:
    Push(c, 0xAC91E5FBu);  // 00190379 push 0xAC91E5FB
    c.ecx = c.eax;  // 0019037E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x00190385);  // 00190380 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 00190387 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 0019038D jz 0x0019039E
        c.eax = R32(c.eax);  // 0019038F mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 00190393 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 00190397 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0019039A mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0019039C pop esi
        return Ret(c);  // 0019039D ret
    }
    c.eax = c.ecx;  // 0019039E mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 001903A2 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 001903A6 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 001903A9 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 001903AB pop esi
    return Ret(c);  // 001903AC ret
}
}  // namespace decomp::exact
DECOMP_FUNC(00190350) { decomp::exact::ScrField_IsIntSet_00190350(ctx); }
// ScrField_hb5ea7cdf
namespace decomp::exact {
static void ScrField_InitInt_001903B0(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 001903B0 mov eax, [esp+0x04]
    Push(c, c.esi);  // 001903B4 push esi
    Push(c, c.eax);  // 001903B5 push eax
    CallAt(c, 0x0011DB20, 0x001903BB);  // 001903B6 call 0x0011DB20
    c.esi = c.eax;  // 001903BB mov esi, eax
    c.esp = c.esp + 0x4u;  // 001903BD add esp, 0x04
    if (c.esi == 0) {  // 001903C2 jnz 0x001903C9
        c.esi = 0x922E94u;  // 001903C4 mov esi, 0x922E94
    }
    Push(c, 0xB5EA7CDFu);  // 001903C9 push 0xB5EA7CDF
    c.ecx = c.esi;  // 001903CE mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001903D5);  // 001903D0 call 0x0011DB70
    if (c.eax == 0) {  // 001903D7 jnz 0x001903EB
        c.eax = R32(0x922EC0u);  // 001903D9 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 001903DE push eax
        Push(c, 0xB5EA7CDFu);  // 001903DF push 0xB5EA7CDF
        c.ecx = c.esi;  // 001903E4 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x001903EB);  // 001903E6 call 0x0011EA10
    }
    c.esi = Pop(c);  // 001903EB pop esi
    return Ret(c);  // 001903EC ret
}
}  // namespace decomp::exact
DECOMP_FUNC(001903B0) { decomp::exact::ScrField_InitInt_001903B0(ctx); }
// ScrField_hb5ea7cdf_IsDefined
namespace decomp::exact {
static void ScrField_IsIntSet_001903F0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 001903F0 push esi
    c.esi = R32(c.esp + 0xCu);  // 001903F1 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 001903F5 push esi
    CallAt(c, R32(0x922214u), 0x001903FC);  // 001903F6 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 001903FC add esp, 0x04
    if (c.eax != 0) {  // 00190401 jz 0x00190410
        Push(c, c.esi);  // 00190403 push esi
        CallAt(c, 0x0011DB20, 0x00190409);  // 00190404 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00190409 add esp, 0x04
        if (c.eax != 0) goto loc_00190419;  // 0019040E jnz 0x00190419
    }
    c.eax = R32(c.esp + 0x8u);  // 00190410 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 00190414 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 00190417 pop esi
    return Ret(c);  // 00190418 ret
loc_00190419:
    Push(c, 0xB5EA7CDFu);  // 00190419 push 0xB5EA7CDF
    c.ecx = c.eax;  // 0019041E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x00190425);  // 00190420 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 00190427 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 0019042D jz 0x0019043E
        c.eax = R32(c.eax);  // 0019042F mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 00190433 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 00190437 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0019043A mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0019043C pop esi
        return Ret(c);  // 0019043D ret
    }
    c.eax = c.ecx;  // 0019043E mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 00190442 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 00190446 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00190449 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0019044B pop esi
    return Ret(c);  // 0019044C ret
}
}  // namespace decomp::exact
DECOMP_FUNC(001903F0) { decomp::exact::ScrField_IsIntSet_001903F0(ctx); }
// ScrField_script_delay_min
namespace decomp::exact {
static void ScrField_InitFloat_001904F0(X86Context& c) {
    Push(c, c.ecx);  // 001904F0 push ecx
    c.eax = R32(c.esp + 0x8u);  // 001904F1 mov eax, [esp+0x08]
    Push(c, c.esi);  // 001904F5 push esi
    Push(c, c.eax);  // 001904F6 push eax
    CallAt(c, 0x0011DB20, 0x001904FC);  // 001904F7 call 0x0011DB20
    c.esi = c.eax;  // 001904FC mov esi, eax
    c.esp = c.esp + 0x4u;  // 001904FE add esp, 0x04
    if (c.esi == 0) {  // 00190503 jnz 0x0019050A
        c.esi = 0x922E94u;  // 00190505 mov esi, 0x922E94
    }
    Push(c, 0x6C663E5Fu);  // 0019050A push 0x6C663E5F
    c.ecx = c.esi;  // 0019050F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00190516);  // 00190511 call 0x0011DB70
    if (c.eax == 0) {  // 00190518 jnz 0x00190539
        LoadSS(c, 0, R32(0x922EACu));  // 0019051A movss xmm0, dword ptr [0x00922EAC]
        W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 00190522 movss [esp+0x04], xmm0
        c.ecx = R32(c.esp + 0x4u);  // 00190528 mov ecx, [esp+0x04]
        Push(c, c.ecx);  // 0019052C push ecx
        Push(c, 0x6C663E5Fu);  // 0019052D push 0x6C663E5F
        c.ecx = c.esi;  // 00190532 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00190539);  // 00190534 call 0x0011EA10
    }
    c.esi = Pop(c);  // 00190539 pop esi
    c.ecx = Pop(c);  // 0019053A pop ecx
    return Ret(c);  // 0019053B ret
}
}  // namespace decomp::exact
DECOMP_FUNC(001904F0) { decomp::exact::ScrField_InitFloat_001904F0(ctx); }
// ScrField_h0feddbea
namespace decomp::exact {
static void ScrField_InitInt_001905D0(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 001905D0 mov eax, [esp+0x04]
    Push(c, c.esi);  // 001905D4 push esi
    Push(c, c.eax);  // 001905D5 push eax
    CallAt(c, 0x0011DB20, 0x001905DB);  // 001905D6 call 0x0011DB20
    c.esi = c.eax;  // 001905DB mov esi, eax
    c.esp = c.esp + 0x4u;  // 001905DD add esp, 0x04
    if (c.esi == 0) {  // 001905E2 jnz 0x001905E9
        c.esi = 0x922E94u;  // 001905E4 mov esi, 0x922E94
    }
    Push(c, 0xFEDDBEAu);  // 001905E9 push 0xFEDDBEA
    c.ecx = c.esi;  // 001905EE mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001905F5);  // 001905F0 call 0x0011DB70
    if (c.eax == 0) {  // 001905F7 jnz 0x0019060B
        c.eax = R32(0x922EC0u);  // 001905F9 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 001905FE push eax
        Push(c, 0xFEDDBEAu);  // 001905FF push 0xFEDDBEA
        c.ecx = c.esi;  // 00190604 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0019060B);  // 00190606 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0019060B pop esi
    return Ret(c);  // 0019060C ret
}
}  // namespace decomp::exact
DECOMP_FUNC(001905D0) { decomp::exact::ScrField_InitInt_001905D0(ctx); }
// ScrField_script_tree
namespace decomp::exact {
static void ScrField_InitString_00190670(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00190670 mov eax, [esp+0x04]
    Push(c, c.eax);  // 00190674 push eax
    CallAt(c, 0x0011DB20, 0x0019067A);  // 00190675 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0019067A add esp, 0x04
    if (c.eax == 0) {  // 0019067F jnz 0x00190686
        c.eax = 0x922E94u;  // 00190681 mov eax, 0x922E94
    }
    Push(c, 0xEC0BD591u);  // 00190686 push 0xEC0BD591
    c.ecx = c.eax;  // 0019068B mov ecx, eax
    CallAt(c, 0x00458DA0, 0x00190692);  // 0019068D call 0x00458DA0
    return Ret(c);  // 00190692 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(00190670) { decomp::exact::ScrField_InitString_00190670(ctx); }
// ---- a2 round 3 ----
// ScrField_ha0a79061
DECOMP_FUNC(00192E20) { ScrField_InitInt(ctx, 0x00192E20, 0xA0A79061, kUndefinedInt); }
// ScrField_ha0a79061_IsDefined
DECOMP_FUNC(00192E60) { ScrField_IsIntSet(ctx, 0x00192E60, 0xA0A79061, kUndefinedInt); }
// ScrField_h60046515
DECOMP_FUNC(00192EC0) { ScrField_InitInt(ctx, 0x00192EC0, 0x60046515, kUndefinedInt); }
// ScrField_h60046515_IsDefined
DECOMP_FUNC(00192F00) { ScrField_IsIntSet(ctx, 0x00192F00, 0x60046515, kUndefinedInt); }
// ScrField_h32222d6e
DECOMP_FUNC(00192F60) { ScrField_InitInt(ctx, 0x00192F60, 0x32222D6E, kUndefinedInt); }
// ScrField_h32222d6e_IsDefined
DECOMP_FUNC(00192FA0) { ScrField_IsIntSet(ctx, 0x00192FA0, 0x32222D6E, kUndefinedInt); }
// ScrField_hf8b8e073
DECOMP_FUNC(00193000) { ScrField_InitZero(ctx, 0x00193000, 0xF8B8E073); }
// ScrField_script_suppression
DECOMP_FUNC(001930A0) { ScrField_InitFloat(ctx, 0x001930A0, 0x2D4A70B5); }
// ScrField_is_firing
DECOMP_FUNC(00193180) { ScrField_InitByte(ctx, 0x00193180, 0x0AA8C328); }
// ScrField_h6e62eedd
DECOMP_FUNC(00193230) { ScrField_InitFloat(ctx, 0x00193230, 0x6E62EEDD); }
// ScrField_h6e62eedd_IsDefined
DECOMP_FUNC(00193280) { ScrField_IsFloatSet(ctx, 0x00193280, 0x6E62EEDD); }
// ScrField_script_burst_max
DECOMP_FUNC(00193310) { ScrField_InitFloat(ctx, 0x00193310, 0xC8B639CE); }
// ScrField_script_offradius
DECOMP_FUNC(001933F0) { ScrField_InitInt(ctx, 0x001933F0, 0xCBFBA6D8, kUndefinedInt); }
// ScrField_script_offradius_IsDefined
DECOMP_FUNC(00193430) { ScrField_IsIntSet(ctx, 0x00193430, 0xCBFBA6D8, kUndefinedInt); }
// ScrField_h358ad77b
DECOMP_FUNC(00193490) { ScrField_InitInt(ctx, 0x00193490, 0x358AD77B, kUndefinedInt2); }
// ScrField_h358ad77b_IsDefined
DECOMP_FUNC(001934D0) { ScrField_IsIntSet(ctx, 0x001934D0, 0x358AD77B, kUndefinedInt2); }
// ScrField_script_random
DECOMP_FUNC(00193530) { ScrField_InitInt(ctx, 0x00193530, 0x2263CE3D, kUndefinedInt); }
// ScrField_script_random_IsDefined
DECOMP_FUNC(00193570) { ScrField_IsIntSet(ctx, 0x00193570, 0x2263CE3D, kUndefinedInt); }
// ScrField_hd1c52a4f
DECOMP_FUNC(00193680) { ScrField_InitString(ctx, 0x00193680, 0xD1C52A4F, 0x00458DA0); }
// ScrField_hd1c52a4f_IsDefined
DECOMP_FUNC(001936B0) { ScrField_IsStringSet(ctx, 0x001936B0, 0xD1C52A4F); }
// ScrField_noshadow
DECOMP_FUNC(00193710) { ScrField_InitInt(ctx, 0x00193710, 0x20B11EFC, kUndefinedInt); }
// ScrField_noshadow_IsDefined
DECOMP_FUNC(00193750) { ScrField_IsIntSet(ctx, 0x00193750, 0x20B11EFC, kUndefinedInt); }
// ScrField_hfd6181bd_IsDefined
DECOMP_FUNC(001937F0) { ScrField_IsIntSet(ctx, 0x001937F0, 0xFD6181BD, kUndefinedInt); }
// ScrField_script_mantle_type
DECOMP_FUNC(00193850) { ScrField_InitString(ctx, 0x00193850, 0xAFF32D79, 0x00458DA0); }
// ScrField_script_mantle_type_IsDefined
DECOMP_FUNC(00193880) { ScrField_IsStringSet(ctx, 0x00193880, 0xAFF32D79); }
// ScrField_h5e1a2a0c
DECOMP_FUNC(00193A00) { ScrField_InitInt(ctx, 0x00193A00, 0x5E1A2A0C, kUndefinedInt); }
// ScrField_h5e1a2a0c_IsDefined
DECOMP_FUNC(00193A40) { ScrField_IsIntSet(ctx, 0x00193A40, 0x5E1A2A0C, kUndefinedInt); }
// ScrField_h81ea0dd3
DECOMP_FUNC(00193AA0) { ScrField_InitString(ctx, 0x00193AA0, 0x81EA0DD3, 0x00458DA0); }
// ScrField_hb61a7388
DECOMP_FUNC(00193B30) { ScrField_InitInt(ctx, 0x00193B30, 0xB61A7388, kUndefinedInt); }
// ScrField_hbad1ef6d
DECOMP_FUNC(00193BD0) { ScrField_InitInt(ctx, 0x00193BD0, 0xBAD1EF6D, kUndefinedInt2); }
// ScrField_hbad1ef6d_IsDefined
DECOMP_FUNC(00193C10) { ScrField_IsIntSet(ctx, 0x00193C10, 0xBAD1EF6D, kUndefinedInt2); }
// ScrField_ai_mode
DECOMP_FUNC(00193C70) { ScrField_InitInt(ctx, 0x00193C70, 0x97C730FD, kUndefinedInt2); }
// ScrField_ai_mode_IsDefined
DECOMP_FUNC(00193CB0) { ScrField_IsIntSet(ctx, 0x00193CB0, 0x97C730FD, kUndefinedInt2); }
// ScrField_ha264fbf5
DECOMP_FUNC(00193D10) { ScrField_InitString(ctx, 0x00193D10, 0xA264FBF5, 0x00458DA0); }
// ScrField_ha264fbf5_IsDefined
DECOMP_FUNC(00193D40) { ScrField_IsStringSet(ctx, 0x00193D40, 0xA264FBF5); }
// ScrField_script_objective
DECOMP_FUNC(00193DA0) { ScrField_InitString(ctx, 0x00193DA0, 0xE5D3A68D, 0x00458DA0); }
// ScrField_script_objective_IsDefined
DECOMP_FUNC(00193DD0) { ScrField_IsStringSet(ctx, 0x00193DD0, 0xE5D3A68D); }
// ScrField_pause_update
DECOMP_FUNC(00193ED0) { ScrField_InitByte(ctx, 0x00193ED0, 0x14B95ADA); }
// ScrField_h2dae9972
DECOMP_FUNC(00193F80) { ScrField_InitString(ctx, 0x00193F80, 0x2DAE9972, 0x00458DA0); }
// ScrField_h2dae9972_IsDefined
DECOMP_FUNC(00193FB0) { ScrField_IsStringSet(ctx, 0x00193FB0, 0x2DAE9972); }
// ScrField_h75545f54
DECOMP_FUNC(00194010) { ScrField_InitString(ctx, 0x00194010, 0x75545F54, 0x00458DA0); }
// ScrField_h75545f54_IsDefined
DECOMP_FUNC(00194040) { ScrField_IsStringSet(ctx, 0x00194040, 0x75545F54); }
// ScrField_start
DECOMP_FUNC(001940A0) { ScrField_InitInt(ctx, 0x001940A0, 0x070B8A34, kUndefinedInt); }
// ScrField_start_IsDefined
DECOMP_FUNC(001940E0) { ScrField_IsIntSet(ctx, 0x001940E0, 0x070B8A34, kUndefinedInt); }
// ScrField_h60a41c54
DECOMP_FUNC(00194140) { ScrField_InitInt(ctx, 0x00194140, 0x60A41C54, kUndefinedInt); }
// ScrField_he5f891d2
namespace decomp::exact {
static void ScrField_InitInt_001941E0(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 001941E0 mov eax, [esp+0x04]
    Push(c, c.esi);  // 001941E4 push esi
    Push(c, c.eax);  // 001941E5 push eax
    CallAt(c, 0x0011DB20, 0x001941EB);  // 001941E6 call 0x0011DB20
    c.esi = c.eax;  // 001941EB mov esi, eax
    c.esp = c.esp + 0x4u;  // 001941ED add esp, 0x04
    if (c.esi == 0) {  // 001941F2 jnz 0x001941F9
        c.esi = 0x922E94u;  // 001941F4 mov esi, 0x922E94
    }
    Push(c, 0xE5F891D2u);  // 001941F9 push 0xE5F891D2
    c.ecx = c.esi;  // 001941FE mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00194205);  // 00194200 call 0x0011DB70
    if (c.eax == 0) {  // 00194207 jnz 0x0019421B
        c.eax = R32(0x922EC0u);  // 00194209 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0019420E push eax
        Push(c, 0xE5F891D2u);  // 0019420F push 0xE5F891D2
        c.ecx = c.esi;  // 00194214 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0019421B);  // 00194216 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0019421B pop esi
    return Ret(c);  // 0019421C ret
}
}  // namespace decomp::exact
DECOMP_FUNC(001941E0) { decomp::exact::ScrField_InitInt_001941E0(ctx); }
// ScrField_he0e46b1d
namespace decomp::exact {
static void ScrField_InitString_00194320(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00194320 mov eax, [esp+0x04]
    Push(c, c.eax);  // 00194324 push eax
    CallAt(c, 0x0011DB20, 0x0019432A);  // 00194325 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0019432A add esp, 0x04
    if (c.eax == 0) {  // 0019432F jnz 0x00194336
        c.eax = 0x922E94u;  // 00194331 mov eax, 0x922E94
    }
    Push(c, 0xE0E46B1Du);  // 00194336 push 0xE0E46B1D
    c.ecx = c.eax;  // 0019433B mov ecx, eax
    CallAt(c, 0x00458DA0, 0x00194342);  // 0019433D call 0x00458DA0
    return Ret(c);  // 00194342 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(00194320) { decomp::exact::ScrField_InitString_00194320(ctx); }
// ScrField_he0e46b1d_IsDefined
namespace decomp::exact {
static void ScrField_IsStringSet_00194350(X86Context& c) {
    Push(c, c.ecx);  // 00194350 push ecx
    Push(c, c.esi);  // 00194351 push esi
    c.esi = R32(c.esp + 0x10u);  // 00194352 mov esi, [esp+0x10]
    Push(c, c.esi);  // 00194356 push esi
    CallAt(c, R32(0x922214u), 0x0019435D);  // 00194357 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0019435D add esp, 0x04
    if (c.eax != 0) {  // 00194362 jz 0x00194371
        Push(c, c.esi);  // 00194364 push esi
        CallAt(c, 0x0011DB20, 0x0019436A);  // 00194365 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0019436A add esp, 0x04
        if (c.eax != 0) goto loc_0019437B;  // 0019436F jnz 0x0019437B
    }
    c.eax = R32(c.esp + 0xCu);  // 00194371 mov eax, [esp+0x0C]
    W8(c.eax, uint8_t(0x0u));  // 00194375 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 00194378 pop esi
    c.ecx = Pop(c);  // 00194379 pop ecx
    return Ret(c);  // 0019437A ret
loc_0019437B:
    Push(c, 0xE0E46B1Du);  // 0019437B push 0xE0E46B1D
    c.ecx = c.esp + 0x8u;  // 00194380 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 00194384 push ecx
    c.ecx = c.eax;  // 00194385 mov ecx, eax
    CallAt(c, 0x0052BD10, 0x0019438C);  // 00194387 call 0x0052BD10
    c.ecx = R32(c.eax);  // 0019438C mov ecx, [eax]
    c.esi = R32(c.esp + 0xCu);  // 0019438E mov esi, [esp+0x0C]
    SetLow8(c.edx, (c.ecx != 0) ? 1u : 0u);  // 00194394 setnz dl
    c.ecx = c.esp + 0x4u;  // 00194397 lea ecx, [esp+0x04]
    W8(c.esi, uint8_t((c.edx & 0xFF)));  // 0019439B mov byte ptr [esi], dl
    CallAt(c, 0x0011D640, 0x001943A2);  // 0019439D call 0x0011D640
    c.eax = c.esi;  // 001943A2 mov eax, esi
    c.esi = Pop(c);  // 001943A4 pop esi
    c.ecx = Pop(c);  // 001943A5 pop ecx
    return Ret(c);  // 001943A6 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(00194350) { decomp::exact::ScrField_IsStringSet_00194350(ctx); }
// ScrField_scripted_dialogue
namespace decomp::exact {
static void ScrField_InitString_00194460(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00194460 mov eax, [esp+0x04]
    Push(c, c.eax);  // 00194464 push eax
    CallAt(c, 0x0011DB20, 0x0019446A);  // 00194465 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0019446A add esp, 0x04
    if (c.eax == 0) {  // 0019446F jnz 0x00194476
        c.eax = 0x922E94u;  // 00194471 mov eax, 0x922E94
    }
    Push(c, 0xBF1ECAAAu);  // 00194476 push 0xBF1ECAAA
    c.ecx = c.eax;  // 0019447B mov ecx, eax
    CallAt(c, 0x00458DA0, 0x00194482);  // 0019447D call 0x00458DA0
    return Ret(c);  // 00194482 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(00194460) { decomp::exact::ScrField_InitString_00194460(ctx); }
// ScrField_h629afc27
namespace decomp::exact {
static void ScrField_InitInt_001944F0(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 001944F0 mov eax, [esp+0x04]
    Push(c, c.esi);  // 001944F4 push esi
    Push(c, c.eax);  // 001944F5 push eax
    CallAt(c, 0x0011DB20, 0x001944FB);  // 001944F6 call 0x0011DB20
    c.esi = c.eax;  // 001944FB mov esi, eax
    c.esp = c.esp + 0x4u;  // 001944FD add esp, 0x04
    if (c.esi == 0) {  // 00194502 jnz 0x00194509
        c.esi = 0x922E94u;  // 00194504 mov esi, 0x922E94
    }
    Push(c, 0x629AFC27u);  // 00194509 push 0x629AFC27
    c.ecx = c.esi;  // 0019450E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00194515);  // 00194510 call 0x0011DB70
    if (c.eax == 0) {  // 00194517 jnz 0x0019452B
        c.eax = R32(0x922EC0u);  // 00194519 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0019451E push eax
        Push(c, 0x629AFC27u);  // 0019451F push 0x629AFC27
        c.ecx = c.esi;  // 00194524 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0019452B);  // 00194526 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0019452B pop esi
    return Ret(c);  // 0019452C ret
}
}  // namespace decomp::exact
DECOMP_FUNC(001944F0) { decomp::exact::ScrField_InitInt_001944F0(ctx); }
// ScrField_h7b74ea2f
namespace decomp::exact {
static void ScrField_InitInt_00194590(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00194590 mov eax, [esp+0x04]
    Push(c, c.esi);  // 00194594 push esi
    Push(c, c.eax);  // 00194595 push eax
    CallAt(c, 0x0011DB20, 0x0019459B);  // 00194596 call 0x0011DB20
    c.esi = c.eax;  // 0019459B mov esi, eax
    c.esp = c.esp + 0x4u;  // 0019459D add esp, 0x04
    if (c.esi == 0) {  // 001945A2 jnz 0x001945A9
        c.esi = 0x922E94u;  // 001945A4 mov esi, 0x922E94
    }
    Push(c, 0x7B74EA2Fu);  // 001945A9 push 0x7B74EA2F
    c.ecx = c.esi;  // 001945AE mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001945B5);  // 001945B0 call 0x0011DB70
    if (c.eax == 0) {  // 001945B7 jnz 0x001945CB
        c.eax = R32(0x922EC0u);  // 001945B9 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 001945BE push eax
        Push(c, 0x7B74EA2Fu);  // 001945BF push 0x7B74EA2F
        c.ecx = c.esi;  // 001945C4 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x001945CB);  // 001945C6 call 0x0011EA10
    }
    c.esi = Pop(c);  // 001945CB pop esi
    return Ret(c);  // 001945CC ret
}
}  // namespace decomp::exact
DECOMP_FUNC(00194590) { decomp::exact::ScrField_InitInt_00194590(ctx); }
// ScrField_h7b74ea2f_IsDefined
namespace decomp::exact {
static void ScrField_IsIntSet_001945D0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 001945D0 push esi
    c.esi = R32(c.esp + 0xCu);  // 001945D1 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 001945D5 push esi
    CallAt(c, R32(0x922214u), 0x001945DC);  // 001945D6 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 001945DC add esp, 0x04
    if (c.eax != 0) {  // 001945E1 jz 0x001945F0
        Push(c, c.esi);  // 001945E3 push esi
        CallAt(c, 0x0011DB20, 0x001945E9);  // 001945E4 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 001945E9 add esp, 0x04
        if (c.eax != 0) goto loc_001945F9;  // 001945EE jnz 0x001945F9
    }
    c.eax = R32(c.esp + 0x8u);  // 001945F0 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 001945F4 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 001945F7 pop esi
    return Ret(c);  // 001945F8 ret
loc_001945F9:
    Push(c, 0x7B74EA2Fu);  // 001945F9 push 0x7B74EA2F
    c.ecx = c.eax;  // 001945FE mov ecx, eax
    CallAt(c, 0x0011DB70, 0x00194605);  // 00194600 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 00194607 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 0019460D jz 0x0019461E
        c.eax = R32(c.eax);  // 0019460F mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 00194613 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 00194617 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0019461A mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0019461C pop esi
        return Ret(c);  // 0019461D ret
    }
    c.eax = c.ecx;  // 0019461E mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 00194622 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 00194626 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00194629 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0019462B pop esi
    return Ret(c);  // 0019462C ret
}
}  // namespace decomp::exact
DECOMP_FUNC(001945D0) { decomp::exact::ScrField_IsIntSet_001945D0(ctx); }
// ScrField_script_burst_min
namespace decomp::exact {
static void ScrField_InitFloat_00194630(X86Context& c) {
    Push(c, c.ecx);  // 00194630 push ecx
    c.eax = R32(c.esp + 0x8u);  // 00194631 mov eax, [esp+0x08]
    Push(c, c.esi);  // 00194635 push esi
    Push(c, c.eax);  // 00194636 push eax
    CallAt(c, 0x0011DB20, 0x0019463C);  // 00194637 call 0x0011DB20
    c.esi = c.eax;  // 0019463C mov esi, eax
    c.esp = c.esp + 0x4u;  // 0019463E add esp, 0x04
    if (c.esi == 0) {  // 00194643 jnz 0x0019464A
        c.esi = 0x922E94u;  // 00194645 mov esi, 0x922E94
    }
    Push(c, 0xC8B638D8u);  // 0019464A push 0xC8B638D8
    c.ecx = c.esi;  // 0019464F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00194656);  // 00194651 call 0x0011DB70
    if (c.eax == 0) {  // 00194658 jnz 0x00194679
        LoadSS(c, 0, R32(0x922EACu));  // 0019465A movss xmm0, dword ptr [0x00922EAC]
        W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 00194662 movss [esp+0x04], xmm0
        c.ecx = R32(c.esp + 0x4u);  // 00194668 mov ecx, [esp+0x04]
        Push(c, c.ecx);  // 0019466C push ecx
        Push(c, 0xC8B638D8u);  // 0019466D push 0xC8B638D8
        c.ecx = c.esi;  // 00194672 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00194679);  // 00194674 call 0x0011EA10
    }
    c.esi = Pop(c);  // 00194679 pop esi
    c.ecx = Pop(c);  // 0019467A pop ecx
    return Ret(c);  // 0019467B ret
}
}  // namespace decomp::exact
DECOMP_FUNC(00194630) { decomp::exact::ScrField_InitFloat_00194630(ctx); }
// ScrField_h227464a0
namespace decomp::exact {
static void ScrField_InitInt_00194710(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00194710 mov eax, [esp+0x04]
    Push(c, c.esi);  // 00194714 push esi
    Push(c, c.eax);  // 00194715 push eax
    CallAt(c, 0x0011DB20, 0x0019471B);  // 00194716 call 0x0011DB20
    c.esi = c.eax;  // 0019471B mov esi, eax
    c.esp = c.esp + 0x4u;  // 0019471D add esp, 0x04
    if (c.esi == 0) {  // 00194722 jnz 0x00194729
        c.esi = 0x922E94u;  // 00194724 mov esi, 0x922E94
    }
    Push(c, 0x227464A0u);  // 00194729 push 0x227464A0
    c.ecx = c.esi;  // 0019472E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00194735);  // 00194730 call 0x0011DB70
    if (c.eax == 0) {  // 00194737 jnz 0x0019474B
        c.eax = R32(0x922EC0u);  // 00194739 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0019473E push eax
        Push(c, 0x227464A0u);  // 0019473F push 0x227464A0
        c.ecx = c.esi;  // 00194744 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0019474B);  // 00194746 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0019474B pop esi
    return Ret(c);  // 0019474C ret
}
}  // namespace decomp::exact
DECOMP_FUNC(00194710) { decomp::exact::ScrField_InitInt_00194710(ctx); }
// ScrField_haa35a0b5_IsDefined
namespace decomp::exact {
static void ScrField_IsIntSet_001947F0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 001947F0 push esi
    c.esi = R32(c.esp + 0xCu);  // 001947F1 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 001947F5 push esi
    CallAt(c, R32(0x922214u), 0x001947FC);  // 001947F6 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 001947FC add esp, 0x04
    if (c.eax != 0) {  // 00194801 jz 0x00194810
        Push(c, c.esi);  // 00194803 push esi
        CallAt(c, 0x0011DB20, 0x00194809);  // 00194804 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00194809 add esp, 0x04
        if (c.eax != 0) goto loc_00194819;  // 0019480E jnz 0x00194819
    }
    c.eax = R32(c.esp + 0x8u);  // 00194810 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 00194814 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 00194817 pop esi
    return Ret(c);  // 00194818 ret
loc_00194819:
    Push(c, 0xAA35A0B5u);  // 00194819 push 0xAA35A0B5
    c.ecx = c.eax;  // 0019481E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x00194825);  // 00194820 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 00194827 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 0019482D jz 0x0019483E
        c.eax = R32(c.eax);  // 0019482F mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 00194833 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 00194837 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0019483A mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0019483C pop esi
        return Ret(c);  // 0019483D ret
    }
    c.eax = c.ecx;  // 0019483E mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 00194842 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 00194846 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00194849 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0019484B pop esi
    return Ret(c);  // 0019484C ret
}
}  // namespace decomp::exact
DECOMP_FUNC(001947F0) { decomp::exact::ScrField_IsIntSet_001947F0(ctx); }
// ScrField_h2df5ba35
namespace decomp::exact {
static void ScrField_InitInt_00194850(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00194850 mov eax, [esp+0x04]
    Push(c, c.esi);  // 00194854 push esi
    Push(c, c.eax);  // 00194855 push eax
    CallAt(c, 0x0011DB20, 0x0019485B);  // 00194856 call 0x0011DB20
    c.esi = c.eax;  // 0019485B mov esi, eax
    c.esp = c.esp + 0x4u;  // 0019485D add esp, 0x04
    if (c.esi == 0) {  // 00194862 jnz 0x00194869
        c.esi = 0x922E94u;  // 00194864 mov esi, 0x922E94
    }
    Push(c, 0x2DF5BA35u);  // 00194869 push 0x2DF5BA35
    c.ecx = c.esi;  // 0019486E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00194875);  // 00194870 call 0x0011DB70
    if (c.eax == 0) {  // 00194877 jnz 0x0019488B
        c.eax = R32(0x922EC0u);  // 00194879 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0019487E push eax
        Push(c, 0x2DF5BA35u);  // 0019487F push 0x2DF5BA35
        c.ecx = c.esi;  // 00194884 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0019488B);  // 00194886 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0019488B pop esi
    return Ret(c);  // 0019488C ret
}
}  // namespace decomp::exact
DECOMP_FUNC(00194850) { decomp::exact::ScrField_InitInt_00194850(ctx); }
// ScrField_h2df5ba35_IsDefined
namespace decomp::exact {
static void ScrField_IsIntSet_00194890(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 00194890 push esi
    c.esi = R32(c.esp + 0xCu);  // 00194891 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 00194895 push esi
    CallAt(c, R32(0x922214u), 0x0019489C);  // 00194896 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0019489C add esp, 0x04
    if (c.eax != 0) {  // 001948A1 jz 0x001948B0
        Push(c, c.esi);  // 001948A3 push esi
        CallAt(c, 0x0011DB20, 0x001948A9);  // 001948A4 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 001948A9 add esp, 0x04
        if (c.eax != 0) goto loc_001948B9;  // 001948AE jnz 0x001948B9
    }
    c.eax = R32(c.esp + 0x8u);  // 001948B0 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 001948B4 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 001948B7 pop esi
    return Ret(c);  // 001948B8 ret
loc_001948B9:
    Push(c, 0x2DF5BA35u);  // 001948B9 push 0x2DF5BA35
    c.ecx = c.eax;  // 001948BE mov ecx, eax
    CallAt(c, 0x0011DB70, 0x001948C5);  // 001948C0 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 001948C7 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 001948CD jz 0x001948DE
        c.eax = R32(c.eax);  // 001948CF mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 001948D3 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 001948D7 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 001948DA mov byte ptr [eax], cl
        c.esi = Pop(c);  // 001948DC pop esi
        return Ret(c);  // 001948DD ret
    }
    c.eax = c.ecx;  // 001948DE mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 001948E2 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 001948E6 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 001948E9 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 001948EB pop esi
    return Ret(c);  // 001948EC ret
}
}  // namespace decomp::exact
DECOMP_FUNC(00194890) { decomp::exact::ScrField_IsIntSet_00194890(ctx); }
// ScrField_script_delete
namespace decomp::exact {
static void ScrField_InitInt_001948F0(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 001948F0 mov eax, [esp+0x04]
    Push(c, c.esi);  // 001948F4 push esi
    Push(c, c.eax);  // 001948F5 push eax
    CallAt(c, 0x0011DB20, 0x001948FB);  // 001948F6 call 0x0011DB20
    c.esi = c.eax;  // 001948FB mov esi, eax
    c.esp = c.esp + 0x4u;  // 001948FD add esp, 0x04
    if (c.esi == 0) {  // 00194902 jnz 0x00194909
        c.esi = 0x922E94u;  // 00194904 mov esi, 0x922E94
    }
    Push(c, 0xE22C955u);  // 00194909 push 0xE22C955
    c.ecx = c.esi;  // 0019490E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00194915);  // 00194910 call 0x0011DB70
    if (c.eax == 0) {  // 00194917 jnz 0x0019492B
        c.eax = R32(0x922EC0u);  // 00194919 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0019491E push eax
        Push(c, 0xE22C955u);  // 0019491F push 0xE22C955
        c.ecx = c.esi;  // 00194924 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0019492B);  // 00194926 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0019492B pop esi
    return Ret(c);  // 0019492C ret
}
}  // namespace decomp::exact
DECOMP_FUNC(001948F0) { decomp::exact::ScrField_InitInt_001948F0(ctx); }
// ScrField_ha78b2c24
namespace decomp::exact {
static void ScrField_InitZero_00194990(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00194990 mov eax, [esp+0x04]
    Push(c, c.esi);  // 00194994 push esi
    Push(c, c.eax);  // 00194995 push eax
    CallAt(c, 0x0011DB20, 0x0019499B);  // 00194996 call 0x0011DB20
    c.esi = c.eax;  // 0019499B mov esi, eax
    c.esp = c.esp + 0x4u;  // 0019499D add esp, 0x04
    if (c.esi == 0) {  // 001949A2 jnz 0x001949A9
        c.esi = 0x922E94u;  // 001949A4 mov esi, 0x922E94
    }
    Push(c, 0xA78B2C24u);  // 001949A9 push 0xA78B2C24
    c.ecx = c.esi;  // 001949AE mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001949B5);  // 001949B0 call 0x0011DB70
    if (c.eax == 0) {  // 001949B7 jnz 0x001949C6
        Push(c, c.eax);  // 001949B9 push eax
        Push(c, 0xA78B2C24u);  // 001949BA push 0xA78B2C24
        c.ecx = c.esi;  // 001949BF mov ecx, esi
        CallAt(c, 0x0011EA10, 0x001949C6);  // 001949C1 call 0x0011EA10
    }
    c.esi = Pop(c);  // 001949C6 pop esi
    return Ret(c);  // 001949C7 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(00194990) { decomp::exact::ScrField_InitZero_00194990(ctx); }
// ScrField_h99ccf0cc
namespace decomp::exact {
static void ScrField_InitInt_00194A30(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00194A30 mov eax, [esp+0x04]
    Push(c, c.esi);  // 00194A34 push esi
    Push(c, c.eax);  // 00194A35 push eax
    CallAt(c, 0x0011DB20, 0x00194A3B);  // 00194A36 call 0x0011DB20
    c.esi = c.eax;  // 00194A3B mov esi, eax
    c.esp = c.esp + 0x4u;  // 00194A3D add esp, 0x04
    if (c.esi == 0) {  // 00194A42 jnz 0x00194A49
        c.esi = 0x922E94u;  // 00194A44 mov esi, 0x922E94
    }
    Push(c, 0x99CCF0CCu);  // 00194A49 push 0x99CCF0CC
    c.ecx = c.esi;  // 00194A4E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00194A55);  // 00194A50 call 0x0011DB70
    if (c.eax == 0) {  // 00194A57 jnz 0x00194A6B
        c.eax = R32(0x922EC0u);  // 00194A59 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00194A5E push eax
        Push(c, 0x99CCF0CCu);  // 00194A5F push 0x99CCF0CC
        c.ecx = c.esi;  // 00194A64 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00194A6B);  // 00194A66 call 0x0011EA10
    }
    c.esi = Pop(c);  // 00194A6B pop esi
    return Ret(c);  // 00194A6C ret
}
}  // namespace decomp::exact
DECOMP_FUNC(00194A30) { decomp::exact::ScrField_InitInt_00194A30(ctx); }
// ScrField_h99ccf0cc_IsDefined
namespace decomp::exact {
static void ScrField_IsIntSet_00194A70(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 00194A70 push esi
    c.esi = R32(c.esp + 0xCu);  // 00194A71 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 00194A75 push esi
    CallAt(c, R32(0x922214u), 0x00194A7C);  // 00194A76 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00194A7C add esp, 0x04
    if (c.eax != 0) {  // 00194A81 jz 0x00194A90
        Push(c, c.esi);  // 00194A83 push esi
        CallAt(c, 0x0011DB20, 0x00194A89);  // 00194A84 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00194A89 add esp, 0x04
        if (c.eax != 0) goto loc_00194A99;  // 00194A8E jnz 0x00194A99
    }
    c.eax = R32(c.esp + 0x8u);  // 00194A90 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 00194A94 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 00194A97 pop esi
    return Ret(c);  // 00194A98 ret
loc_00194A99:
    Push(c, 0x99CCF0CCu);  // 00194A99 push 0x99CCF0CC
    c.ecx = c.eax;  // 00194A9E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x00194AA5);  // 00194AA0 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 00194AA7 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 00194AAD jz 0x00194ABE
        c.eax = R32(c.eax);  // 00194AAF mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 00194AB3 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 00194AB7 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00194ABA mov byte ptr [eax], cl
        c.esi = Pop(c);  // 00194ABC pop esi
        return Ret(c);  // 00194ABD ret
    }
    c.eax = c.ecx;  // 00194ABE mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 00194AC2 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 00194AC6 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00194AC9 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 00194ACB pop esi
    return Ret(c);  // 00194ACC ret
}
}  // namespace decomp::exact
DECOMP_FUNC(00194A70) { decomp::exact::ScrField_IsIntSet_00194A70(ctx); }
// ScrField_h257acba4
namespace decomp::exact {
static void ScrField_InitInt_00194AD0(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00194AD0 mov eax, [esp+0x04]
    Push(c, c.esi);  // 00194AD4 push esi
    Push(c, c.eax);  // 00194AD5 push eax
    CallAt(c, 0x0011DB20, 0x00194ADB);  // 00194AD6 call 0x0011DB20
    c.esi = c.eax;  // 00194ADB mov esi, eax
    c.esp = c.esp + 0x4u;  // 00194ADD add esp, 0x04
    if (c.esi == 0) {  // 00194AE2 jnz 0x00194AE9
        c.esi = 0x922E94u;  // 00194AE4 mov esi, 0x922E94
    }
    Push(c, 0x257ACBA4u);  // 00194AE9 push 0x257ACBA4
    c.ecx = c.esi;  // 00194AEE mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00194AF5);  // 00194AF0 call 0x0011DB70
    if (c.eax == 0) {  // 00194AF7 jnz 0x00194B0B
        c.eax = R32(0x922EC0u);  // 00194AF9 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00194AFE push eax
        Push(c, 0x257ACBA4u);  // 00194AFF push 0x257ACBA4
        c.ecx = c.esi;  // 00194B04 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00194B0B);  // 00194B06 call 0x0011EA10
    }
    c.esi = Pop(c);  // 00194B0B pop esi
    return Ret(c);  // 00194B0C ret
}
}  // namespace decomp::exact
DECOMP_FUNC(00194AD0) { decomp::exact::ScrField_InitInt_00194AD0(ctx); }
// ScrField_h257acba4_IsDefined
namespace decomp::exact {
static void ScrField_IsIntSet_00194B10(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 00194B10 push esi
    c.esi = R32(c.esp + 0xCu);  // 00194B11 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 00194B15 push esi
    CallAt(c, R32(0x922214u), 0x00194B1C);  // 00194B16 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00194B1C add esp, 0x04
    if (c.eax != 0) {  // 00194B21 jz 0x00194B30
        Push(c, c.esi);  // 00194B23 push esi
        CallAt(c, 0x0011DB20, 0x00194B29);  // 00194B24 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00194B29 add esp, 0x04
        if (c.eax != 0) goto loc_00194B39;  // 00194B2E jnz 0x00194B39
    }
    c.eax = R32(c.esp + 0x8u);  // 00194B30 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 00194B34 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 00194B37 pop esi
    return Ret(c);  // 00194B38 ret
loc_00194B39:
    Push(c, 0x257ACBA4u);  // 00194B39 push 0x257ACBA4
    c.ecx = c.eax;  // 00194B3E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x00194B45);  // 00194B40 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 00194B47 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 00194B4D jz 0x00194B5E
        c.eax = R32(c.eax);  // 00194B4F mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 00194B53 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 00194B57 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00194B5A mov byte ptr [eax], cl
        c.esi = Pop(c);  // 00194B5C pop esi
        return Ret(c);  // 00194B5D ret
    }
    c.eax = c.ecx;  // 00194B5E mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 00194B62 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 00194B66 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00194B69 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 00194B6B pop esi
    return Ret(c);  // 00194B6C ret
}
}  // namespace decomp::exact
DECOMP_FUNC(00194B10) { decomp::exact::ScrField_IsIntSet_00194B10(ctx); }
// ScrField_h73623f0d
namespace decomp::exact {
static void ScrField_InitInt_00194B70(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00194B70 mov eax, [esp+0x04]
    Push(c, c.esi);  // 00194B74 push esi
    Push(c, c.eax);  // 00194B75 push eax
    CallAt(c, 0x0011DB20, 0x00194B7B);  // 00194B76 call 0x0011DB20
    c.esi = c.eax;  // 00194B7B mov esi, eax
    c.esp = c.esp + 0x4u;  // 00194B7D add esp, 0x04
    if (c.esi == 0) {  // 00194B82 jnz 0x00194B89
        c.esi = 0x922E94u;  // 00194B84 mov esi, 0x922E94
    }
    Push(c, 0x73623F0Du);  // 00194B89 push 0x73623F0D
    c.ecx = c.esi;  // 00194B8E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00194B95);  // 00194B90 call 0x0011DB70
    if (c.eax == 0) {  // 00194B97 jnz 0x00194BAB
        c.eax = R32(0x922EC0u);  // 00194B99 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00194B9E push eax
        Push(c, 0x73623F0Du);  // 00194B9F push 0x73623F0D
        c.ecx = c.esi;  // 00194BA4 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00194BAB);  // 00194BA6 call 0x0011EA10
    }
    c.esi = Pop(c);  // 00194BAB pop esi
    return Ret(c);  // 00194BAC ret
}
}  // namespace decomp::exact
DECOMP_FUNC(00194B70) { decomp::exact::ScrField_InitInt_00194B70(ctx); }
// ScrField_h73623f0d_IsDefined
namespace decomp::exact {
static void ScrField_IsIntSet_00194BB0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 00194BB0 push esi
    c.esi = R32(c.esp + 0xCu);  // 00194BB1 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 00194BB5 push esi
    CallAt(c, R32(0x922214u), 0x00194BBC);  // 00194BB6 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00194BBC add esp, 0x04
    if (c.eax != 0) {  // 00194BC1 jz 0x00194BD0
        Push(c, c.esi);  // 00194BC3 push esi
        CallAt(c, 0x0011DB20, 0x00194BC9);  // 00194BC4 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00194BC9 add esp, 0x04
        if (c.eax != 0) goto loc_00194BD9;  // 00194BCE jnz 0x00194BD9
    }
    c.eax = R32(c.esp + 0x8u);  // 00194BD0 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 00194BD4 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 00194BD7 pop esi
    return Ret(c);  // 00194BD8 ret
loc_00194BD9:
    Push(c, 0x73623F0Du);  // 00194BD9 push 0x73623F0D
    c.ecx = c.eax;  // 00194BDE mov ecx, eax
    CallAt(c, 0x0011DB70, 0x00194BE5);  // 00194BE0 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 00194BE7 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 00194BED jz 0x00194BFE
        c.eax = R32(c.eax);  // 00194BEF mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 00194BF3 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 00194BF7 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00194BFA mov byte ptr [eax], cl
        c.esi = Pop(c);  // 00194BFC pop esi
        return Ret(c);  // 00194BFD ret
    }
    c.eax = c.ecx;  // 00194BFE mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 00194C02 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 00194C06 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00194C09 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 00194C0B pop esi
    return Ret(c);  // 00194C0C ret
}
}  // namespace decomp::exact
DECOMP_FUNC(00194BB0) { decomp::exact::ScrField_IsIntSet_00194BB0(ctx); }
// ScrField_h95b9edc3
namespace decomp::exact {
static void ScrField_InitInt_00194C10(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00194C10 mov eax, [esp+0x04]
    Push(c, c.esi);  // 00194C14 push esi
    Push(c, c.eax);  // 00194C15 push eax
    CallAt(c, 0x0011DB20, 0x00194C1B);  // 00194C16 call 0x0011DB20
    c.esi = c.eax;  // 00194C1B mov esi, eax
    c.esp = c.esp + 0x4u;  // 00194C1D add esp, 0x04
    if (c.esi == 0) {  // 00194C22 jnz 0x00194C29
        c.esi = 0x922E94u;  // 00194C24 mov esi, 0x922E94
    }
    Push(c, 0x95B9EDC3u);  // 00194C29 push 0x95B9EDC3
    c.ecx = c.esi;  // 00194C2E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00194C35);  // 00194C30 call 0x0011DB70
    if (c.eax == 0) {  // 00194C37 jnz 0x00194C4B
        c.eax = R32(0x922EC0u);  // 00194C39 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00194C3E push eax
        Push(c, 0x95B9EDC3u);  // 00194C3F push 0x95B9EDC3
        c.ecx = c.esi;  // 00194C44 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00194C4B);  // 00194C46 call 0x0011EA10
    }
    c.esi = Pop(c);  // 00194C4B pop esi
    return Ret(c);  // 00194C4C ret
}
}  // namespace decomp::exact
DECOMP_FUNC(00194C10) { decomp::exact::ScrField_InitInt_00194C10(ctx); }
// ScrField_h93572ac3
namespace decomp::exact {
static void ScrField_InitString_00194CB0(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00194CB0 mov eax, [esp+0x04]
    Push(c, c.eax);  // 00194CB4 push eax
    CallAt(c, 0x0011DB20, 0x00194CBA);  // 00194CB5 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00194CBA add esp, 0x04
    if (c.eax == 0) {  // 00194CBF jnz 0x00194CC6
        c.eax = 0x922E94u;  // 00194CC1 mov eax, 0x922E94
    }
    Push(c, 0x93572AC3u);  // 00194CC6 push 0x93572AC3
    c.ecx = c.eax;  // 00194CCB mov ecx, eax
    CallAt(c, 0x00458DA0, 0x00194CD2);  // 00194CCD call 0x00458DA0
    return Ret(c);  // 00194CD2 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(00194CB0) { decomp::exact::ScrField_InitString_00194CB0(ctx); }
// ScrField_h93572ac3_IsDefined
namespace decomp::exact {
static void ScrField_IsStringSet_00194CE0(X86Context& c) {
    Push(c, c.ecx);  // 00194CE0 push ecx
    Push(c, c.esi);  // 00194CE1 push esi
    c.esi = R32(c.esp + 0x10u);  // 00194CE2 mov esi, [esp+0x10]
    Push(c, c.esi);  // 00194CE6 push esi
    CallAt(c, R32(0x922214u), 0x00194CED);  // 00194CE7 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00194CED add esp, 0x04
    if (c.eax != 0) {  // 00194CF2 jz 0x00194D01
        Push(c, c.esi);  // 00194CF4 push esi
        CallAt(c, 0x0011DB20, 0x00194CFA);  // 00194CF5 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00194CFA add esp, 0x04
        if (c.eax != 0) goto loc_00194D0B;  // 00194CFF jnz 0x00194D0B
    }
    c.eax = R32(c.esp + 0xCu);  // 00194D01 mov eax, [esp+0x0C]
    W8(c.eax, uint8_t(0x0u));  // 00194D05 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 00194D08 pop esi
    c.ecx = Pop(c);  // 00194D09 pop ecx
    return Ret(c);  // 00194D0A ret
loc_00194D0B:
    Push(c, 0x93572AC3u);  // 00194D0B push 0x93572AC3
    c.ecx = c.esp + 0x8u;  // 00194D10 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 00194D14 push ecx
    c.ecx = c.eax;  // 00194D15 mov ecx, eax
    CallAt(c, 0x0052BD10, 0x00194D1C);  // 00194D17 call 0x0052BD10
    c.ecx = R32(c.eax);  // 00194D1C mov ecx, [eax]
    c.esi = R32(c.esp + 0xCu);  // 00194D1E mov esi, [esp+0x0C]
    SetLow8(c.edx, (c.ecx != 0) ? 1u : 0u);  // 00194D24 setnz dl
    c.ecx = c.esp + 0x4u;  // 00194D27 lea ecx, [esp+0x04]
    W8(c.esi, uint8_t((c.edx & 0xFF)));  // 00194D2B mov byte ptr [esi], dl
    CallAt(c, 0x0011D640, 0x00194D32);  // 00194D2D call 0x0011D640
    c.eax = c.esi;  // 00194D32 mov eax, esi
    c.esi = Pop(c);  // 00194D34 pop esi
    c.ecx = Pop(c);  // 00194D35 pop ecx
    return Ret(c);  // 00194D36 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(00194CE0) { decomp::exact::ScrField_IsStringSet_00194CE0(ctx); }
// ScrField_ha7ad4a18
namespace decomp::exact {
static void ScrField_InitInt_00194D40(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00194D40 mov eax, [esp+0x04]
    Push(c, c.esi);  // 00194D44 push esi
    Push(c, c.eax);  // 00194D45 push eax
    CallAt(c, 0x0011DB20, 0x00194D4B);  // 00194D46 call 0x0011DB20
    c.esi = c.eax;  // 00194D4B mov esi, eax
    c.esp = c.esp + 0x4u;  // 00194D4D add esp, 0x04
    if (c.esi == 0) {  // 00194D52 jnz 0x00194D59
        c.esi = 0x922E94u;  // 00194D54 mov esi, 0x922E94
    }
    Push(c, 0xA7AD4A18u);  // 00194D59 push 0xA7AD4A18
    c.ecx = c.esi;  // 00194D5E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00194D65);  // 00194D60 call 0x0011DB70
    if (c.eax == 0) {  // 00194D67 jnz 0x00194D7B
        c.eax = R32(0x922EC0u);  // 00194D69 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00194D6E push eax
        Push(c, 0xA7AD4A18u);  // 00194D6F push 0xA7AD4A18
        c.ecx = c.esi;  // 00194D74 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00194D7B);  // 00194D76 call 0x0011EA10
    }
    c.esi = Pop(c);  // 00194D7B pop esi
    return Ret(c);  // 00194D7C ret
}
}  // namespace decomp::exact
DECOMP_FUNC(00194D40) { decomp::exact::ScrField_InitInt_00194D40(ctx); }
// ScrField_ha7ad4a18_IsDefined
namespace decomp::exact {
static void ScrField_IsIntSet_00194D80(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 00194D80 push esi
    c.esi = R32(c.esp + 0xCu);  // 00194D81 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 00194D85 push esi
    CallAt(c, R32(0x922214u), 0x00194D8C);  // 00194D86 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00194D8C add esp, 0x04
    if (c.eax != 0) {  // 00194D91 jz 0x00194DA0
        Push(c, c.esi);  // 00194D93 push esi
        CallAt(c, 0x0011DB20, 0x00194D99);  // 00194D94 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00194D99 add esp, 0x04
        if (c.eax != 0) goto loc_00194DA9;  // 00194D9E jnz 0x00194DA9
    }
    c.eax = R32(c.esp + 0x8u);  // 00194DA0 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 00194DA4 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 00194DA7 pop esi
    return Ret(c);  // 00194DA8 ret
loc_00194DA9:
    Push(c, 0xA7AD4A18u);  // 00194DA9 push 0xA7AD4A18
    c.ecx = c.eax;  // 00194DAE mov ecx, eax
    CallAt(c, 0x0011DB70, 0x00194DB5);  // 00194DB0 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 00194DB7 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 00194DBD jz 0x00194DCE
        c.eax = R32(c.eax);  // 00194DBF mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 00194DC3 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 00194DC7 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00194DCA mov byte ptr [eax], cl
        c.esi = Pop(c);  // 00194DCC pop esi
        return Ret(c);  // 00194DCD ret
    }
    c.eax = c.ecx;  // 00194DCE mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 00194DD2 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 00194DD6 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00194DD9 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 00194DDB pop esi
    return Ret(c);  // 00194DDC ret
}
}  // namespace decomp::exact
DECOMP_FUNC(00194D80) { decomp::exact::ScrField_IsIntSet_00194D80(ctx); }
// ScrField_h77123c0f
namespace decomp::exact {
static void ScrField_InitInt_00194DE0(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00194DE0 mov eax, [esp+0x04]
    Push(c, c.esi);  // 00194DE4 push esi
    Push(c, c.eax);  // 00194DE5 push eax
    CallAt(c, 0x0011DB20, 0x00194DEB);  // 00194DE6 call 0x0011DB20
    c.esi = c.eax;  // 00194DEB mov esi, eax
    c.esp = c.esp + 0x4u;  // 00194DED add esp, 0x04
    if (c.esi == 0) {  // 00194DF2 jnz 0x00194DF9
        c.esi = 0x922E94u;  // 00194DF4 mov esi, 0x922E94
    }
    Push(c, 0x77123C0Fu);  // 00194DF9 push 0x77123C0F
    c.ecx = c.esi;  // 00194DFE mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00194E05);  // 00194E00 call 0x0011DB70
    if (c.eax == 0) {  // 00194E07 jnz 0x00194E1B
        c.eax = R32(0x922EC0u);  // 00194E09 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00194E0E push eax
        Push(c, 0x77123C0Fu);  // 00194E0F push 0x77123C0F
        c.ecx = c.esi;  // 00194E14 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00194E1B);  // 00194E16 call 0x0011EA10
    }
    c.esi = Pop(c);  // 00194E1B pop esi
    return Ret(c);  // 00194E1C ret
}
}  // namespace decomp::exact
DECOMP_FUNC(00194DE0) { decomp::exact::ScrField_InitInt_00194DE0(ctx); }
// ScrField_h6a80ec39
namespace decomp::exact {
static void ScrField_InitFloat_00194E80(X86Context& c) {
    Push(c, c.ecx);  // 00194E80 push ecx
    c.eax = R32(c.esp + 0x8u);  // 00194E81 mov eax, [esp+0x08]
    Push(c, c.esi);  // 00194E85 push esi
    Push(c, c.eax);  // 00194E86 push eax
    CallAt(c, 0x0011DB20, 0x00194E8C);  // 00194E87 call 0x0011DB20
    c.esi = c.eax;  // 00194E8C mov esi, eax
    c.esp = c.esp + 0x4u;  // 00194E8E add esp, 0x04
    if (c.esi == 0) {  // 00194E93 jnz 0x00194E9A
        c.esi = 0x922E94u;  // 00194E95 mov esi, 0x922E94
    }
    Push(c, 0x6A80EC39u);  // 00194E9A push 0x6A80EC39
    c.ecx = c.esi;  // 00194E9F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00194EA6);  // 00194EA1 call 0x0011DB70
    if (c.eax == 0) {  // 00194EA8 jnz 0x00194EC9
        LoadSS(c, 0, R32(0x922EACu));  // 00194EAA movss xmm0, dword ptr [0x00922EAC]
        W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 00194EB2 movss [esp+0x04], xmm0
        c.ecx = R32(c.esp + 0x4u);  // 00194EB8 mov ecx, [esp+0x04]
        Push(c, c.ecx);  // 00194EBC push ecx
        Push(c, 0x6A80EC39u);  // 00194EBD push 0x6A80EC39
        c.ecx = c.esi;  // 00194EC2 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00194EC9);  // 00194EC4 call 0x0011EA10
    }
    c.esi = Pop(c);  // 00194EC9 pop esi
    c.ecx = Pop(c);  // 00194ECA pop ecx
    return Ret(c);  // 00194ECB ret
}
}  // namespace decomp::exact
DECOMP_FUNC(00194E80) { decomp::exact::ScrField_InitFloat_00194E80(ctx); }
// ScrField_h6f631b0e
namespace decomp::exact {
static void ScrField_InitInt_00194F60(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00194F60 mov eax, [esp+0x04]
    Push(c, c.esi);  // 00194F64 push esi
    Push(c, c.eax);  // 00194F65 push eax
    CallAt(c, 0x0011DB20, 0x00194F6B);  // 00194F66 call 0x0011DB20
    c.esi = c.eax;  // 00194F6B mov esi, eax
    c.esp = c.esp + 0x4u;  // 00194F6D add esp, 0x04
    if (c.esi == 0) {  // 00194F72 jnz 0x00194F79
        c.esi = 0x922E94u;  // 00194F74 mov esi, 0x922E94
    }
    Push(c, 0x6F631B0Eu);  // 00194F79 push 0x6F631B0E
    c.ecx = c.esi;  // 00194F7E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00194F85);  // 00194F80 call 0x0011DB70
    if (c.eax == 0) {  // 00194F87 jnz 0x00194F9B
        c.eax = R32(0x922EB4u);  // 00194F89 mov eax, [0x00922EB4]
        Push(c, c.eax);  // 00194F8E push eax
        Push(c, 0x6F631B0Eu);  // 00194F8F push 0x6F631B0E
        c.ecx = c.esi;  // 00194F94 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00194F9B);  // 00194F96 call 0x0011EA10
    }
    c.esi = Pop(c);  // 00194F9B pop esi
    return Ret(c);  // 00194F9C ret
}
}  // namespace decomp::exact
DECOMP_FUNC(00194F60) { decomp::exact::ScrField_InitInt_00194F60(ctx); }
// ScrField_h6f631b0e_IsDefined
namespace decomp::exact {
static void ScrField_IsIntSet_00194FA0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 00194FA0 push esi
    c.esi = R32(c.esp + 0xCu);  // 00194FA1 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 00194FA5 push esi
    CallAt(c, R32(0x922214u), 0x00194FAC);  // 00194FA6 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00194FAC add esp, 0x04
    if (c.eax != 0) {  // 00194FB1 jz 0x00194FC0
        Push(c, c.esi);  // 00194FB3 push esi
        CallAt(c, 0x0011DB20, 0x00194FB9);  // 00194FB4 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00194FB9 add esp, 0x04
        if (c.eax != 0) goto loc_00194FC9;  // 00194FBE jnz 0x00194FC9
    }
    c.eax = R32(c.esp + 0x8u);  // 00194FC0 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 00194FC4 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 00194FC7 pop esi
    return Ret(c);  // 00194FC8 ret
loc_00194FC9:
    Push(c, 0x6F631B0Eu);  // 00194FC9 push 0x6F631B0E
    c.ecx = c.eax;  // 00194FCE mov ecx, eax
    CallAt(c, 0x0011DB70, 0x00194FD5);  // 00194FD0 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EB4u);  // 00194FD7 mov ecx, [0x00922EB4]
    if (ua != 0) {  // 00194FDD jz 0x00194FEE
        c.eax = R32(c.eax);  // 00194FDF mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 00194FE3 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 00194FE7 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00194FEA mov byte ptr [eax], cl
        c.esi = Pop(c);  // 00194FEC pop esi
        return Ret(c);  // 00194FED ret
    }
    c.eax = c.ecx;  // 00194FEE mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 00194FF2 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 00194FF6 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00194FF9 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 00194FFB pop esi
    return Ret(c);  // 00194FFC ret
}
}  // namespace decomp::exact
DECOMP_FUNC(00194FA0) { decomp::exact::ScrField_IsIntSet_00194FA0(ctx); }
// ScrField_script_sightrange
namespace decomp::exact {
static void ScrField_InitInt_00195000(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00195000 mov eax, [esp+0x04]
    Push(c, c.esi);  // 00195004 push esi
    Push(c, c.eax);  // 00195005 push eax
    CallAt(c, 0x0011DB20, 0x0019500B);  // 00195006 call 0x0011DB20
    c.esi = c.eax;  // 0019500B mov esi, eax
    c.esp = c.esp + 0x4u;  // 0019500D add esp, 0x04
    if (c.esi == 0) {  // 00195012 jnz 0x00195019
        c.esi = 0x922E94u;  // 00195014 mov esi, 0x922E94
    }
    Push(c, 0xD4133AF2u);  // 00195019 push 0xD4133AF2
    c.ecx = c.esi;  // 0019501E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00195025);  // 00195020 call 0x0011DB70
    if (c.eax == 0) {  // 00195027 jnz 0x0019503B
        c.eax = R32(0x922EC0u);  // 00195029 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0019502E push eax
        Push(c, 0xD4133AF2u);  // 0019502F push 0xD4133AF2
        c.ecx = c.esi;  // 00195034 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0019503B);  // 00195036 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0019503B pop esi
    return Ret(c);  // 0019503C ret
}
}  // namespace decomp::exact
DECOMP_FUNC(00195000) { decomp::exact::ScrField_InitInt_00195000(ctx); }
// ScrField_had6d6fd5
namespace decomp::exact {
static void ScrField_InitInt_00195150(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00195150 mov eax, [esp+0x04]
    Push(c, c.esi);  // 00195154 push esi
    Push(c, c.eax);  // 00195155 push eax
    CallAt(c, 0x0011DB20, 0x0019515B);  // 00195156 call 0x0011DB20
    c.esi = c.eax;  // 0019515B mov esi, eax
    c.esp = c.esp + 0x4u;  // 0019515D add esp, 0x04
    if (c.esi == 0) {  // 00195162 jnz 0x00195169
        c.esi = 0x922E94u;  // 00195164 mov esi, 0x922E94
    }
    Push(c, 0xAD6D6FD5u);  // 00195169 push 0xAD6D6FD5
    c.ecx = c.esi;  // 0019516E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00195175);  // 00195170 call 0x0011DB70
    if (c.eax == 0) {  // 00195177 jnz 0x0019518B
        c.eax = R32(0x922EC0u);  // 00195179 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0019517E push eax
        Push(c, 0xAD6D6FD5u);  // 0019517F push 0xAD6D6FD5
        c.ecx = c.esi;  // 00195184 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0019518B);  // 00195186 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0019518B pop esi
    return Ret(c);  // 0019518C ret
}
}  // namespace decomp::exact
DECOMP_FUNC(00195150) { decomp::exact::ScrField_InitInt_00195150(ctx); }
// ScrField_had6d6fd5_IsDefined
namespace decomp::exact {
static void ScrField_IsIntSet_00195190(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 00195190 push esi
    c.esi = R32(c.esp + 0xCu);  // 00195191 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 00195195 push esi
    CallAt(c, R32(0x922214u), 0x0019519C);  // 00195196 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0019519C add esp, 0x04
    if (c.eax != 0) {  // 001951A1 jz 0x001951B0
        Push(c, c.esi);  // 001951A3 push esi
        CallAt(c, 0x0011DB20, 0x001951A9);  // 001951A4 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 001951A9 add esp, 0x04
        if (c.eax != 0) goto loc_001951B9;  // 001951AE jnz 0x001951B9
    }
    c.eax = R32(c.esp + 0x8u);  // 001951B0 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 001951B4 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 001951B7 pop esi
    return Ret(c);  // 001951B8 ret
loc_001951B9:
    Push(c, 0xAD6D6FD5u);  // 001951B9 push 0xAD6D6FD5
    c.ecx = c.eax;  // 001951BE mov ecx, eax
    CallAt(c, 0x0011DB70, 0x001951C5);  // 001951C0 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 001951C7 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 001951CD jz 0x001951DE
        c.eax = R32(c.eax);  // 001951CF mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 001951D3 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 001951D7 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 001951DA mov byte ptr [eax], cl
        c.esi = Pop(c);  // 001951DC pop esi
        return Ret(c);  // 001951DD ret
    }
    c.eax = c.ecx;  // 001951DE mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 001951E2 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 001951E6 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 001951E9 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 001951EB pop esi
    return Ret(c);  // 001951EC ret
}
}  // namespace decomp::exact
DECOMP_FUNC(00195190) { decomp::exact::ScrField_IsIntSet_00195190(ctx); }
// ScrField_h28ce30a6
namespace decomp::exact {
static void ScrField_InitString_00195290(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00195290 mov eax, [esp+0x04]
    Push(c, c.eax);  // 00195294 push eax
    CallAt(c, 0x0011DB20, 0x0019529A);  // 00195295 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0019529A add esp, 0x04
    if (c.eax == 0) {  // 0019529F jnz 0x001952A6
        c.eax = 0x922E94u;  // 001952A1 mov eax, 0x922E94
    }
    Push(c, 0x28CE30A6u);  // 001952A6 push 0x28CE30A6
    c.ecx = c.eax;  // 001952AB mov ecx, eax
    CallAt(c, 0x00458DA0, 0x001952B2);  // 001952AD call 0x00458DA0
    return Ret(c);  // 001952B2 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(00195290) { decomp::exact::ScrField_InitString_00195290(ctx); }
// ScrField_h28ce30a6_IsDefined
namespace decomp::exact {
static void ScrField_IsStringSet_001952C0(X86Context& c) {
    Push(c, c.ecx);  // 001952C0 push ecx
    Push(c, c.esi);  // 001952C1 push esi
    c.esi = R32(c.esp + 0x10u);  // 001952C2 mov esi, [esp+0x10]
    Push(c, c.esi);  // 001952C6 push esi
    CallAt(c, R32(0x922214u), 0x001952CD);  // 001952C7 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 001952CD add esp, 0x04
    if (c.eax != 0) {  // 001952D2 jz 0x001952E1
        Push(c, c.esi);  // 001952D4 push esi
        CallAt(c, 0x0011DB20, 0x001952DA);  // 001952D5 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 001952DA add esp, 0x04
        if (c.eax != 0) goto loc_001952EB;  // 001952DF jnz 0x001952EB
    }
    c.eax = R32(c.esp + 0xCu);  // 001952E1 mov eax, [esp+0x0C]
    W8(c.eax, uint8_t(0x0u));  // 001952E5 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 001952E8 pop esi
    c.ecx = Pop(c);  // 001952E9 pop ecx
    return Ret(c);  // 001952EA ret
loc_001952EB:
    Push(c, 0x28CE30A6u);  // 001952EB push 0x28CE30A6
    c.ecx = c.esp + 0x8u;  // 001952F0 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 001952F4 push ecx
    c.ecx = c.eax;  // 001952F5 mov ecx, eax
    CallAt(c, 0x0052BD10, 0x001952FC);  // 001952F7 call 0x0052BD10
    c.ecx = R32(c.eax);  // 001952FC mov ecx, [eax]
    c.esi = R32(c.esp + 0xCu);  // 001952FE mov esi, [esp+0x0C]
    SetLow8(c.edx, (c.ecx != 0) ? 1u : 0u);  // 00195304 setnz dl
    c.ecx = c.esp + 0x4u;  // 00195307 lea ecx, [esp+0x04]
    W8(c.esi, uint8_t((c.edx & 0xFF)));  // 0019530B mov byte ptr [esi], dl
    CallAt(c, 0x0011D640, 0x00195312);  // 0019530D call 0x0011D640
    c.eax = c.esi;  // 00195312 mov eax, esi
    c.esi = Pop(c);  // 00195314 pop esi
    c.ecx = Pop(c);  // 00195315 pop ecx
    return Ret(c);  // 00195316 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(001952C0) { decomp::exact::ScrField_IsStringSet_001952C0(ctx); }
// ScrField_h0ca29c7f
namespace decomp::exact {
static void ScrField_InitInt_00195320(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00195320 mov eax, [esp+0x04]
    Push(c, c.esi);  // 00195324 push esi
    Push(c, c.eax);  // 00195325 push eax
    CallAt(c, 0x0011DB20, 0x0019532B);  // 00195326 call 0x0011DB20
    c.esi = c.eax;  // 0019532B mov esi, eax
    c.esp = c.esp + 0x4u;  // 0019532D add esp, 0x04
    if (c.esi == 0) {  // 00195332 jnz 0x00195339
        c.esi = 0x922E94u;  // 00195334 mov esi, 0x922E94
    }
    Push(c, 0xCA29C7Fu);  // 00195339 push 0xCA29C7F
    c.ecx = c.esi;  // 0019533E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00195345);  // 00195340 call 0x0011DB70
    if (c.eax == 0) {  // 00195347 jnz 0x0019535B
        c.eax = R32(0x922EB4u);  // 00195349 mov eax, [0x00922EB4]
        Push(c, c.eax);  // 0019534E push eax
        Push(c, 0xCA29C7Fu);  // 0019534F push 0xCA29C7F
        c.ecx = c.esi;  // 00195354 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0019535B);  // 00195356 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0019535B pop esi
    return Ret(c);  // 0019535C ret
}
}  // namespace decomp::exact
DECOMP_FUNC(00195320) { decomp::exact::ScrField_InitInt_00195320(ctx); }
// ScrField_h0ca29c7f_IsDefined
namespace decomp::exact {
static void ScrField_IsIntSet_00195360(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 00195360 push esi
    c.esi = R32(c.esp + 0xCu);  // 00195361 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 00195365 push esi
    CallAt(c, R32(0x922214u), 0x0019536C);  // 00195366 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0019536C add esp, 0x04
    if (c.eax != 0) {  // 00195371 jz 0x00195380
        Push(c, c.esi);  // 00195373 push esi
        CallAt(c, 0x0011DB20, 0x00195379);  // 00195374 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00195379 add esp, 0x04
        if (c.eax != 0) goto loc_00195389;  // 0019537E jnz 0x00195389
    }
    c.eax = R32(c.esp + 0x8u);  // 00195380 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 00195384 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 00195387 pop esi
    return Ret(c);  // 00195388 ret
loc_00195389:
    Push(c, 0xCA29C7Fu);  // 00195389 push 0xCA29C7F
    c.ecx = c.eax;  // 0019538E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x00195395);  // 00195390 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EB4u);  // 00195397 mov ecx, [0x00922EB4]
    if (ua != 0) {  // 0019539D jz 0x001953AE
        c.eax = R32(c.eax);  // 0019539F mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 001953A3 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 001953A7 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 001953AA mov byte ptr [eax], cl
        c.esi = Pop(c);  // 001953AC pop esi
        return Ret(c);  // 001953AD ret
    }
    c.eax = c.ecx;  // 001953AE mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 001953B2 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 001953B6 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 001953B9 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 001953BB pop esi
    return Ret(c);  // 001953BC ret
}
}  // namespace decomp::exact
DECOMP_FUNC(00195360) { decomp::exact::ScrField_IsIntSet_00195360(ctx); }
// ScrField_hdce273fb
namespace decomp::exact {
static void ScrField_InitInt_001953C0(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 001953C0 mov eax, [esp+0x04]
    Push(c, c.esi);  // 001953C4 push esi
    Push(c, c.eax);  // 001953C5 push eax
    CallAt(c, 0x0011DB20, 0x001953CB);  // 001953C6 call 0x0011DB20
    c.esi = c.eax;  // 001953CB mov esi, eax
    c.esp = c.esp + 0x4u;  // 001953CD add esp, 0x04
    if (c.esi == 0) {  // 001953D2 jnz 0x001953D9
        c.esi = 0x922E94u;  // 001953D4 mov esi, 0x922E94
    }
    Push(c, 0xDCE273FBu);  // 001953D9 push 0xDCE273FB
    c.ecx = c.esi;  // 001953DE mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001953E5);  // 001953E0 call 0x0011DB70
    if (c.eax == 0) {  // 001953E7 jnz 0x001953FB
        c.eax = R32(0x922EB4u);  // 001953E9 mov eax, [0x00922EB4]
        Push(c, c.eax);  // 001953EE push eax
        Push(c, 0xDCE273FBu);  // 001953EF push 0xDCE273FB
        c.ecx = c.esi;  // 001953F4 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x001953FB);  // 001953F6 call 0x0011EA10
    }
    c.esi = Pop(c);  // 001953FB pop esi
    return Ret(c);  // 001953FC ret
}
}  // namespace decomp::exact
DECOMP_FUNC(001953C0) { decomp::exact::ScrField_InitInt_001953C0(ctx); }
// ScrField_hdce273fb_IsDefined
namespace decomp::exact {
static void ScrField_IsIntSet_00195400(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 00195400 push esi
    c.esi = R32(c.esp + 0xCu);  // 00195401 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 00195405 push esi
    CallAt(c, R32(0x922214u), 0x0019540C);  // 00195406 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0019540C add esp, 0x04
    if (c.eax != 0) {  // 00195411 jz 0x00195420
        Push(c, c.esi);  // 00195413 push esi
        CallAt(c, 0x0011DB20, 0x00195419);  // 00195414 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00195419 add esp, 0x04
        if (c.eax != 0) goto loc_00195429;  // 0019541E jnz 0x00195429
    }
    c.eax = R32(c.esp + 0x8u);  // 00195420 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 00195424 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 00195427 pop esi
    return Ret(c);  // 00195428 ret
loc_00195429:
    Push(c, 0xDCE273FBu);  // 00195429 push 0xDCE273FB
    c.ecx = c.eax;  // 0019542E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x00195435);  // 00195430 call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EB4u);  // 00195437 mov ecx, [0x00922EB4]
    if (ua != 0) {  // 0019543D jz 0x0019544E
        c.eax = R32(c.eax);  // 0019543F mov eax, [eax]
        ua = c.eax; ub = c.ecx;
        c.eax = R32(c.esp + 0x8u);  // 00195443 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 00195447 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0019544A mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0019544C pop esi
        return Ret(c);  // 0019544D ret
    }
    c.eax = c.ecx;  // 0019544E mov eax, ecx
    ua = c.eax; ub = c.ecx;
    c.eax = R32(c.esp + 0x8u);  // 00195452 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 00195456 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00195459 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0019545B pop esi
    return Ret(c);  // 0019545C ret
}
}  // namespace decomp::exact
DECOMP_FUNC(00195400) { decomp::exact::ScrField_IsIntSet_00195400(ctx); }
// ScrField_h77f1e6fa
namespace decomp::exact {
static void ScrField_InitInt_00195460(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00195460 mov eax, [esp+0x04]
    Push(c, c.esi);  // 00195464 push esi
    Push(c, c.eax);  // 00195465 push eax
    CallAt(c, 0x0011DB20, 0x0019546B);  // 00195466 call 0x0011DB20
    c.esi = c.eax;  // 0019546B mov esi, eax
    c.esp = c.esp + 0x4u;  // 0019546D add esp, 0x04
    if (c.esi == 0) {  // 00195472 jnz 0x00195479
        c.esi = 0x922E94u;  // 00195474 mov esi, 0x922E94
    }
    Push(c, 0x77F1E6FAu);  // 00195479 push 0x77F1E6FA
    c.ecx = c.esi;  // 0019547E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00195485);  // 00195480 call 0x0011DB70
    if (c.eax == 0) {  // 00195487 jnz 0x0019549B
        c.eax = R32(0x922EC0u);  // 00195489 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0019548E push eax
        Push(c, 0x77F1E6FAu);  // 0019548F push 0x77F1E6FA
        c.ecx = c.esi;  // 00195494 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0019549B);  // 00195496 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0019549B pop esi
    return Ret(c);  // 0019549C ret
}
}  // namespace decomp::exact
DECOMP_FUNC(00195460) { decomp::exact::ScrField_InitInt_00195460(ctx); }
// ---- a2 round 4 ----
// ScrField_hff7c2a57
DECOMP_FUNC(00197D90) { ScrField_InitString(ctx, 0x00197D90, 0xFF7C2A57, 0x00458DA0); }
// ScrField_hff7c2a57_IsDefined
DECOMP_FUNC(00197DC0) { ScrField_IsStringSet(ctx, 0x00197DC0, 0xFF7C2A57); }
// ScrField_ha31c116e
DECOMP_FUNC(00197E20) { ScrField_InitInt(ctx, 0x00197E20, 0xA31C116E, kUndefinedInt); }
// ScrField_ha31c116e_IsDefined
DECOMP_FUNC(00197E60) { ScrField_IsIntSet(ctx, 0x00197E60, 0xA31C116E, kUndefinedInt); }
// ScrField_h7a6bf1dd
DECOMP_FUNC(00197EC0) { ScrField_InitString(ctx, 0x00197EC0, 0x7A6BF1DD, 0x00458DA0); }
// ScrField_anim_woundedtime_IsDefined
DECOMP_FUNC(00197F90) { ScrField_IsIntSet(ctx, 0x00197F90, 0x32292CF8, kUndefinedInt); }
// ScrField_balcony_node
DECOMP_FUNC(00197FF0) { ScrField_InitZero(ctx, 0x00197FF0, 0x474F5086); }
// ScrField_hb13f0c5e
DECOMP_FUNC(001980A0) { ScrField_InitString(ctx, 0x001980A0, 0xB13F0C5E, 0x00458DA0); }
// ScrField_hb13f0c5e_IsDefined
DECOMP_FUNC(001980D0) { ScrField_IsStringSet(ctx, 0x001980D0, 0xB13F0C5E); }
// ScrField_h900ed884
DECOMP_FUNC(00198130) { ScrField_InitInt(ctx, 0x00198130, 0x900ED884, kUndefinedInt); }
// ScrField_h900ed884_IsDefined
DECOMP_FUNC(00198170) { ScrField_IsIntSet(ctx, 0x00198170, 0x900ED884, kUndefinedInt); }
// ScrField_script_min_friendlies
DECOMP_FUNC(001981D0) { ScrField_InitInt(ctx, 0x001981D0, 0x7954A99E, kUndefinedInt); }
// ScrField_script_min_friendlies_IsDefined
DECOMP_FUNC(00198210) { ScrField_IsIntSet(ctx, 0x00198210, 0x7954A99E, kUndefinedInt); }
// ScrField_h27ed5a85
DECOMP_FUNC(00198270) { ScrField_InitInt(ctx, 0x00198270, 0x27ED5A85, kUndefinedInt); }
// ScrField_h27ed5a85_IsDefined
DECOMP_FUNC(001982B0) { ScrField_IsIntSet(ctx, 0x001982B0, 0x27ED5A85, kUndefinedInt); }
// ScrField_script_wait
DECOMP_FUNC(00198310) { ScrField_InitFloat(ctx, 0x00198310, 0xEC0A1800); }
// ScrField_script_wait_IsDefined
DECOMP_FUNC(00198360) { ScrField_IsFloatSet(ctx, 0x00198360, 0xEC0A1800); }
// ScrField_hcbffac0d
DECOMP_FUNC(001983F0) { ScrField_InitInt(ctx, 0x001983F0, 0xCBFFAC0D, kUndefinedInt2); }
// ScrField_hcbffac0d_IsDefined
DECOMP_FUNC(00198430) { ScrField_IsIntSet(ctx, 0x00198430, 0xCBFFAC0D, kUndefinedInt2); }
// ScrField_h9cad0b77
DECOMP_FUNC(00198490) { ScrField_InitInt(ctx, 0x00198490, 0x9CAD0B77, kUndefinedInt); }
// ScrField_h9cad0b77_IsDefined
DECOMP_FUNC(001984D0) { ScrField_IsIntSet(ctx, 0x001984D0, 0x9CAD0B77, kUndefinedInt); }
// ScrField_script_mg42
DECOMP_FUNC(00198530) { ScrField_InitInt(ctx, 0x00198530, 0xEC070BE6, kUndefinedInt); }
// ScrField_transparent
DECOMP_FUNC(001985D0) { ScrField_InitInt(ctx, 0x001985D0, 0x27F6BBD8, kUndefinedInt); }
// ScrField_transparent_IsDefined
DECOMP_FUNC(00198610) { ScrField_IsIntSet(ctx, 0x00198610, 0x27F6BBD8, kUndefinedInt); }
// ScrField_h62271501
DECOMP_FUNC(00198720) { ScrField_InitInt(ctx, 0x00198720, 0x62271501, kUndefinedInt); }
// ScrField_h62271501_IsDefined
DECOMP_FUNC(00198760) { ScrField_IsIntSet(ctx, 0x00198760, 0x62271501, kUndefinedInt); }
// ScrField_script_path
DECOMP_FUNC(001987C0) { ScrField_InitString(ctx, 0x001987C0, 0xEC099BBC, 0x00458DA0); }
// ScrField_script_path_IsDefined
DECOMP_FUNC(001987F0) { ScrField_IsStringSet(ctx, 0x001987F0, 0xEC099BBC); }
// ScrField_h88c31fb5
DECOMP_FUNC(00198850) { ScrField_InitInt(ctx, 0x00198850, 0x88C31FB5, kUndefinedInt); }
// ScrField_h88c31fb5_IsDefined
DECOMP_FUNC(00198890) { ScrField_IsIntSet(ctx, 0x00198890, 0x88C31FB5, kUndefinedInt); }
// ScrField_h72e59ffd
DECOMP_FUNC(001988F0) { ScrField_InitInt(ctx, 0x001988F0, 0x72E59FFD, kUndefinedInt2); }
// ScrField_h72e59ffd_IsDefined
DECOMP_FUNC(00198930) { ScrField_IsIntSet(ctx, 0x00198930, 0x72E59FFD, kUndefinedInt2); }
// ScrField_ha33a251d
DECOMP_FUNC(00198990) { ScrField_InitZero(ctx, 0x00198990, 0xA33A251D); }
// ScrField_h8969d6d6
DECOMP_FUNC(001B3060) { ScrField_InitString(ctx, 0x001B3060, 0x8969D6D6, 0x0045CD50); }
// ScrField_chain
DECOMP_FUNC(001B3100) { ScrField_InitString(ctx, 0x001B3100, 0x0605894E, 0x0045CD50); }
// ---- a3 round 3 ----
// Agent 3, round 3: game functions of 0x1E0000 and above: Live talker muting and feature start.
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

// Voice_UpdateTalkerMuting (002229D0): for each of the 15 remote talkers with an id: whether it is in the pad's mute list; on a change stores it and tells the voice engine (vtable +0x44), then refreshes the playback priorities
void Voice_UpdateTalkerMuting(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0xCu;  // 002229D0 sub esp, 0x0C
    Push(c, c.ebx);  // 002229D3 push ebx
    c.ebx = R32(c.esp + 0x14u);  // 002229D4 mov ebx, [esp+0x14]
    ua = R32(c.ebx + 0x4470u); ub = 0x1u;
    Push(c, c.ebp);  // 002229DF push ebp
    c.ebp = R32(c.esp + 0x1Cu);  // 002229E0 mov ebp, [esp+0x1C]
    if (ua == ub) {  // 002229E4 jnz 0x002229EC
        c.ebp = 0u;  // 002229E6 xor ebp, ebp
        W32(c.esp + 0x1Cu, c.ebp);  // 002229E8 mov [esp+0x1C], ebp
    }
    Push(c, c.esi);  // 002229EC push esi
    Push(c, c.edi);  // 002229ED push edi
    W8(c.esp + 0x13u, uint8_t(0x0u));  // 002229EE mov byte ptr [esp+0x13], 0x00
    c.esi = c.ebx + 0x3FD4u;  // 002229F3 lea esi, [ebx+0x3FD4]
    W32(c.esp + 0x18u, 0xFu);  // 002229F9 mov dword ptr [esp+0x18], 0x0F
loc_00222A01:
    c.eax = R32(c.esi);  // 00222A01 mov eax, [esi]
    c.ecx = R32(c.esi + 0x4u);  // 00222A03 mov ecx, [esi+0x04]
    c.eax = c.eax | c.ecx;  // 00222A06 or eax, ecx
    if (c.eax == 0) goto loc_00222A68;  // 00222A08 jz 0x00222A68
    c.eax = c.ebp;  // 00222A0A mov eax, ebp
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0xFE8u));  // 00222A0C imul eax, eax, 0xFE8
    c.edx = R32(c.eax + c.ebx * 1 + 0x74u);  // 00222A12 mov edx, [eax+ebx*1+0x74]
    c.edi = c.eax + c.ebx * 1;  // 00222A16 lea edi, [eax+ebx*1]
    c.ecx = 0u;  // 00222A19 xor ecx, ecx
    if (int32_t(c.edx) == 0) goto loc_00222A40;  // 00222A1D jbe 0x00222A40
    c.eax = c.edi + 0x78u;  // 00222A1F lea eax, [edi+0x78]
loc_00222A22:
    c.ebx = R32(c.eax);  // 00222A22 mov ebx, [eax]
    if (c.ebx == R32(c.esi)) {  // 00222A26 jnz 0x00222A30
        c.ebx = R32(c.eax + 0x4u);  // 00222A28 mov ebx, [eax+0x04]
        if (c.ebx == R32(c.esi + 0x4u)) goto loc_00222A8D;  // 00222A2E jz 0x00222A8D
    }
    c.ecx = c.ecx + 1u;  // 00222A30 inc ecx
    c.eax = c.eax + 0x10u;  // 00222A31 add eax, 0x10
    if (c.ecx < c.edx) goto loc_00222A22;  // 00222A36 jb 0x00222A22
    c.ebp = R32(c.esp + 0x24u);  // 00222A38 mov ebp, [esp+0x24]
    c.ebx = R32(c.esp + 0x20u);  // 00222A3C mov ebx, [esp+0x20]
loc_00222A40:
    SetLow8(c.eax, 0u);  // 00222A40 xor al, al
loc_00222A42:
    ua = uint32_t(R8(c.esi + c.ebp * 1 + 0x40u)); ub = (c.eax & 0xFF);
    W8(c.esp + 0x14u, uint8_t((c.eax & 0xFF)));  // 00222A46 mov byte ptr [esp+0x14], al
    if (ua == ub) goto loc_00222A68;  // 00222A4A jz 0x00222A68
    W8(c.esi + c.ebp * 1 + 0x40u, uint8_t((c.eax & 0xFF)));  // 00222A4C mov byte ptr [esi+ebp*1+0x40], al
    c.eax = R32(c.esp + 0x14u);  // 00222A50 mov eax, [esp+0x14]
    c.edx = R32(c.ebx);  // 00222A54 mov edx, [ebx]
    Push(c, c.eax);  // 00222A56 push eax
    c.ecx = c.esi;  // 00222A57 mov ecx, esi
    Push(c, c.ecx);  // 00222A59 push ecx
    c.edi = c.edi + 0x34u;  // 00222A5A add edi, 0x34
    Push(c, c.edi);  // 00222A5D push edi
    c.ecx = c.ebx;  // 00222A5E mov ecx, ebx
    CallAt(c, R32(c.edx + 0x44u), 0x00222A63);  // 00222A60 call [edx+0x44]
    W8(c.esp + 0x13u, uint8_t(0x1u));  // 00222A63 mov byte ptr [esp+0x13], 0x01
loc_00222A68:
    c.eax = R32(c.esp + 0x18u);  // 00222A68 mov eax, [esp+0x18]
    c.esi = c.esi + 0x48u;  // 00222A6C add esi, 0x48
    c.eax = c.eax - 1u;  // 00222A6F dec eax
    ua = c.eax;
    W32(c.esp + 0x18u, c.eax);  // 00222A70 mov [esp+0x18], eax
    if (ua != 0) goto loc_00222A01;  // 00222A74 jnz 0x00222A01
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x13u)));  // 00222A76 mov al, byte ptr [esp+0x13]
    ua = (c.eax & 0xFF);
    c.edi = Pop(c);  // 00222A7C pop edi
    c.esi = Pop(c);  // 00222A7D pop esi
    if (ua != 0) {  // 00222A7E jz 0x00222A85
        CallAt(c, 0x002214B0, 0x00222A85);  // 00222A80 call 0x002214B0
    }
    c.ebp = Pop(c);  // 00222A85 pop ebp
    c.ebx = Pop(c);  // 00222A86 pop ebx
    c.esp = c.esp + 0xCu;  // 00222A87 add esp, 0x0C
    return Ret(c, 0x8);  // 00222A8A ret 0x08
loc_00222A8D:
    c.ebp = R32(c.esp + 0x24u);  // 00222A8D mov ebp, [esp+0x24]
    c.ebx = R32(c.esp + 0x20u);  // 00222A91 mov ebx, [esp+0x20]
    SetLow8(c.eax, 0x1u);  // 00222A95 mov al, 0x01
    goto loc_00222A42;  // 00222A97 jmp 0x00222A42
}

// LiveMgr_StartFeatureOrPadMask (00222D20): starts the Live feature: without a session (+0x4470) for the pad mask (LiveMgr_StartFeatureForPadMaskEx), else with a feature block of the pads up to the count (CLiveEngine_StartFeature)
void LiveMgr_StartFeatureOrPadMask(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x54u;  // 00222D20 sub esp, 0x54
    Push(c, c.ebx);  // 00222D23 push ebx
    Push(c, c.esi);  // 00222D24 push esi
    c.esi = c.ecx;  // 00222D25 mov esi, ecx
    c.ebx = c.eax;  // 00222D27 mov ebx, eax
    c.eax = R32(c.esi + 0x4470u);  // 00222D29 mov eax, [esi+0x4470]
    c.edx = 0u;  // 00222D2F xor edx, edx
    ua = c.eax; ub = 0x1u;
    W32(c.esi + 0x446Cu, c.edx);  // 00222D34 mov [esi+0x446C], edx
    if (ua == ub) {  // 00222D3A jnz 0x00222D49
        CallAt(c, 0x00221FC0, 0x00222D41);  // 00222D3C call 0x00221FC0
        c.esi = Pop(c);  // 00222D41 pop esi
        c.ebx = Pop(c);  // 00222D42 pop ebx
        c.esp = c.esp + 0x54u;  // 00222D43 add esp, 0x54
        return Ret(c, 0x4);  // 00222D46 ret 0x04
    }
    c.eax = R32(c.esp + 0x60u);  // 00222D49 mov eax, [esp+0x60]
    W32(c.esp + 0x54u, c.eax);  // 00222D4D mov [esp+0x54], eax
    c.eax = 0u;  // 00222D51 xor eax, eax
    W32(c.esp + 0xCu, 0x2u);  // 00222D53 mov dword ptr [esp+0x0C], 0x02
    W32(c.esp + 0x10u, 0x4u);  // 00222D5B mov dword ptr [esp+0x10], 0x04
    W32(c.esp + 0x8u, 0x54u);  // 00222D63 mov dword ptr [esp+0x08], 0x54
    W32(c.esp + 0x58u, c.edx);  // 00222D6B mov [esp+0x58], edx
    c.ecx = 0u;  // 00222D6F xor ecx, ecx
    Push(c, c.ebp);  // 00222D71 push ebp
loc_00222D72:
    c.ebp = 0x1u;  // 00222D72 mov ebp, 0x01
    c.ebp = c.ebp << (c.ecx & 31);  // 00222D77 shl ebp, cl
    if ((c.ebx & c.ebp) != 0) {  // 00222D7B jz 0x00222D85
        c.ebp = uint32_t(int32_t(int16_t((c.eax & 0xFFFF))));  // 00222D7D movsx ebp, ax
        W32(c.esp + c.ebp * 4 + 0x18u, c.ecx);  // 00222D80 mov [esp+ebp*4+0x18], ecx
        c.eax = c.eax + 1u;  // 00222D84 inc eax
    }
    c.ecx = c.ecx + 1u;  // 00222D85 inc ecx
    if (c.ecx < 0x10u) goto loc_00222D72;  // 00222D89 jb 0x00222D72
    c.ecx = uint32_t(int32_t(int16_t((c.eax & 0xFFFF))));  // 00222D8B movsx ecx, ax
    c.eax = R32(0x7D0018u);  // 00222D8E mov eax, [0x007D0018]
    W32(c.esp + c.ecx * 4 + 0x18u, c.edx);  // 00222D93 mov [esp+ecx*4+0x18], edx
    c.ecx = R32(c.esi + 0x14u);  // 00222D97 mov ecx, [esi+0x14]
    c.edx = c.esp + 0xCu;  // 00222D9A lea edx, [esp+0x0C]
    Push(c, c.edx);  // 00222D9E push edx
    Push(c, c.eax);  // 00222D9F push eax
    Push(c, c.ecx);  // 00222DA0 push ecx
    CallAt(c, 0x000D4D25, 0x00222DA6);  // 00222DA1 call 0x000D4D25
    c.ebp = Pop(c);  // 00222DA6 pop ebp
    W32(c.esi + 0x4u, 0x1u);  // 00222DA7 mov dword ptr [esi+0x04], 0x01
    c.esi = Pop(c);  // 00222DAE pop esi
    c.ebx = Pop(c);  // 00222DAF pop ebx
    c.esp = c.esp + 0x54u;  // 00222DB0 add esp, 0x54
    return Ret(c, 0x4);  // 00222DB3 ret 0x04
}
}  // namespace decomp

DECOMP_FUNC(002229D0) { decomp::Voice_UpdateTalkerMuting(ctx); }
DECOMP_FUNC(00222D20) { decomp::LiveMgr_StartFeatureOrPadMask(ctx); }

// ---- a3 round 5 ----
// Agent 3, round 5: game functions of 0x1E0000 and above: point rotation.
// Names are Ghidra's where it has one; the others are named from what the code does (callers, callees, globals).
//
// Written instruction for instruction from drafts of tools/decomp/draft.py (each line has the instruction it comes
// from) and reviewed against the generated listing: every register the game's code sets is set the same way, pushes
// land where the game's do, calls are made with the game's return addresses and the branches are the game's.
// Checked against the original in play where reached and with made-up cases (tools/decomp/tests/a3_r5.h, autotest.py).
namespace decomp {
namespace {
using namespace regs;
}  // namespace

// RotatePointAroundVector (002A2C80): rotates a point around a direction by an angle
void RotatePointAroundVector(X86Context& c) {
    c.esp = c.esp - 0x94u;  // 002A2C80 sub esp, 0x94
    LoadSS(c, 0, R32(c.eax));  // 002A2C86 movss xmm0, dword ptr [eax]
    Push(c, c.ebp);  // 002A2C8A push ebp
    c.ebp = R32(c.esp + 0x9Cu);  // 002A2C8B mov ebp, [esp+0x9C]
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 002A2C92 movss [esp+0x04], xmm0
    LoadSS(c, 0, R32(c.eax + 0x4u));  // 002A2C98 movss xmm0, dword ptr [eax+0x04]
    Push(c, c.esi);  // 002A2C9D push esi
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 002A2C9E movss [esp+0x0C], xmm0
    LoadSS(c, 0, R32(c.eax + 0x8u));  // 002A2CA4 movss xmm0, dword ptr [eax+0x08]
    Push(c, c.edi);  // 002A2CA9 push edi
    c.esi = c.esp + 0x18u;  // 002A2CAA lea esi, [esp+0x18]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 002A2CAE movss [esp+0x14], xmm0
    CallAt(c, 0x0029A230, 0x002A2CB9);  // 002A2CB4 call 0x0029A230
    x87_push(c, double(F(c.esp + 0xA8u)));  // 002A2CB9 fld [esp+0xA8]
    { uint32_t ea = (uint32_t)(0x83ED00u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002A2CC0 fmul [0x0083ED00]
    LoadSS(c, 6, R32(c.esp + 0x1Cu));  // 002A2CC6 movss xmm6, dword ptr [esp+0x1C]
    LoadSS(c, 5, R32(c.esp + 0x14u));  // 002A2CCC movss xmm5, dword ptr [esp+0x14]
    LoadSS(c, 1, R32(c.esp + 0x20u));  // 002A2CD2 movss xmm1, dword ptr [esp+0x20]
    LoadSS(c, 4, R32(c.esp + 0x10u));  // 002A2CD8 movss xmm4, dword ptr [esp+0x10]
    LoadSS(c, 3, R32(c.esp + 0xCu));  // 002A2CDE movss xmm3, dword ptr [esp+0x0C]
    { uint32_t ea = (uint32_t)(0x83EB60u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Div(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002A2CE4 fdiv [0x0083EB60]
    c.eax = 0u;  // 002A2CEA xor eax, eax
    W32(c.esp + 0x28u, c.eax);  // 002A2CEC mov [esp+0x28], eax
    W32(c.esp + 0x2Cu, c.eax);  // 002A2CF0 mov [esp+0x2C], eax
    c.xmm[2] = c.xmm[1];  // 002A2CF4 movaps xmm2, xmm1
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[4].f[0]);  // 002A2CF7 mulss xmm2, xmm4
    W32(c.esp + 0x30u, c.eax);  // 002A2CFB mov [esp+0x30], eax
    c.xmm[0] = c.xmm[6];  // 002A2CFF movaps xmm0, xmm6
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[5].f[0]);  // 002A2D02 mulss xmm0, xmm5
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[2].f[0];  // 002A2D06 subss xmm0, xmm2
    LoadSS(c, 2, R32(c.esp + 0x18u));  // 002A2D0A movss xmm2, dword ptr [esp+0x18]
    W32(c.esp + 0x34u, c.eax);  // 002A2D10 mov [esp+0x34], eax
    c.xmm[7] = c.xmm[2];  // 002A2D14 movaps xmm7, xmm2
    c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], c.xmm[5].f[0]);  // 002A2D17 mulss xmm7, xmm5
    W32(c.esp + 0x38u, c.eax);  // 002A2D1B mov [esp+0x38], eax
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 002A2D1F mulss xmm1, xmm3
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[7].f[0];  // 002A2D23 subss xmm1, xmm7
    c.xmm[7] = c.xmm[6];  // 002A2D27 movaps xmm7, xmm6
    c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], c.xmm[3].f[0]);  // 002A2D2A mulss xmm7, xmm3
    W32(c.esp + 0x3Cu, c.eax);  // 002A2D2E mov [esp+0x3C], eax
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[4].f[0]);  // 002A2D32 mulss xmm2, xmm4
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[7].f[0];  // 002A2D36 subss xmm2, xmm7
    LoadSS(c, 7, R32(c.esp + 0x18u));  // 002A2D3A movss xmm7, dword ptr [esp+0x18]
    W32(c.esp + 0x64u, c.xmm[6].u[0]);  // 002A2D40 movss [esp+0x64], xmm6
    LoadSS(c, 6, R32(c.esp + 0x20u));  // 002A2D46 movss xmm6, dword ptr [esp+0x20]
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 002A2D4C movss [esp+0x5C], xmm0
    W32(c.esp + 0x40u, c.eax);  // 002A2D52 mov [esp+0x40], eax
    W32(c.esp + 0x58u, c.xmm[7].u[0]);  // 002A2D56 movss [esp+0x58], xmm7
    W32(c.esp + 0x70u, c.xmm[6].u[0]);  // 002A2D5C movss [esp+0x70], xmm6
    W32(c.esp + 0x68u, c.xmm[1].u[0]);  // 002A2D62 movss [esp+0x68], xmm1
    W32(c.esp + 0x74u, c.xmm[2].u[0]);  // 002A2D68 movss [esp+0x74], xmm2
    W32(c.esp + 0x60u, c.xmm[3].u[0]);  // 002A2D6E movss [esp+0x60], xmm3
    W32(c.esp + 0x6Cu, c.xmm[4].u[0]);  // 002A2D74 movss [esp+0x6C], xmm4
    W32(c.esp + 0x78u, c.xmm[5].u[0]);  // 002A2D7A movss [esp+0x78], xmm5
    c.ecx = 0x9u;  // 002A2D80 mov ecx, 0x09
    c.esi = c.esp + 0x58u;  // 002A2D85 lea esi, [esp+0x58]
    c.edi = c.esp + 0x7Cu;  // 002A2D89 lea edi, [esp+0x7C]
    x86_rep_movs(c, kernel::g_base, 4);  // 002A2D8D rep movsd
    W32(c.esp + 0x44u, c.eax);  // 002A2D8F mov [esp+0x44], eax
    FstpF(c, c.esp + 0x24u);  // 002A2D93 fstp [esp+0x24]
    c.ecx = R32(c.esp + 0x24u);  // 002A2D97 mov ecx, [esp+0x24]
    W32(c.esp + 0x48u, c.eax);  // 002A2D9B mov [esp+0x48], eax
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 002A2D9F movss [esp+0x4C], xmm0
    LoadSS(c, 0, R32(0x83EB20u));  // 002A2DA5 movss xmm0, dword ptr [0x0083EB20]
    Push(c, c.ecx);  // 002A2DAD push ecx
    c.ecx = c.esp + 0x2Cu;  // 002A2DAE lea ecx, [esp+0x2C]
    c.eax = c.esp + 0x30u;  // 002A2DB2 lea eax, [esp+0x30]
    W32(c.esp + 0x54u, c.xmm[1].u[0]);  // 002A2DB6 movss [esp+0x54], xmm1
    W32(c.esp + 0x58u, c.xmm[2].u[0]);  // 002A2DBC movss [esp+0x58], xmm2
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 002A2DC2 movss [esp+0x4C], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 002A2DC8 movss [esp+0x2C], xmm0
    CallAt(c, 0x000110F0, 0x002A2DD3);  // 002A2DCE call 0x000110F0
    c.xmm[0] = X86Xmm{};  // 002A2DD3 xorps xmm0, xmm0
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x30u);  // 002A2DD6 subss xmm0, [esp+0x30]
    LoadSS(c, 5, R32(c.esp + 0x50u));  // 002A2DDC movss xmm5, dword ptr [esp+0x50]
    LoadSS(c, 1, R32(c.esp + 0x44u));  // 002A2DE2 movss xmm1, dword ptr [esp+0x44]
    LoadSS(c, 6, R32(c.esp + 0x10u));  // 002A2DE8 movss xmm6, dword ptr [esp+0x10]
    c.xmm[2] = c.xmm[0];  // 002A2DEE movaps xmm2, xmm0
    c.esp = c.esp + 0x4u;  // 002A2DF1 add esp, 0x04
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[5].f[0]);  // 002A2DF4 mulss xmm2, xmm5
    LoadSS(c, 7, R32(c.esp + 0x18u));  // 002A2DF8 movss xmm7, dword ptr [esp+0x18]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[6].f[0]);  // 002A2DFE mulss xmm1, xmm6
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 002A2E02 addss xmm2, xmm1
    LoadSS(c, 1, R32(c.esp + 0x28u));  // 002A2E06 movss xmm1, dword ptr [esp+0x28]
    c.xmm[3] = c.xmm[1];  // 002A2E0C movaps xmm3, xmm1
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[7].f[0]);  // 002A2E0F mulss xmm3, xmm7
    c.xmm[4] = c.xmm[1];  // 002A2E13 movaps xmm4, xmm1
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[5].f[0]);  // 002A2E16 mulss xmm4, xmm5
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[3].f[0]);  // 002A2E1A addss xmm2, xmm3
    LoadSS(c, 3, R32(c.esp + 0x44u));  // 002A2E1E movss xmm3, dword ptr [esp+0x44]
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[6].f[0]);  // 002A2E24 mulss xmm3, xmm6
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[4].f[0]);  // 002A2E28 addss xmm3, xmm4
    LoadSS(c, 4, R32(c.esp + 0x2Cu));  // 002A2E2C movss xmm4, dword ptr [esp+0x2C]
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[7].f[0]);  // 002A2E32 mulss xmm4, xmm7
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[4].f[0]);  // 002A2E36 addss xmm3, xmm4
    LoadSS(c, 4, R32(c.esp + 0x3Cu));  // 002A2E3A movss xmm4, dword ptr [esp+0x3C]
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[5].f[0]);  // 002A2E40 mulss xmm4, xmm5
    LoadSS(c, 5, R32(c.esp + 0x30u));  // 002A2E44 movss xmm5, dword ptr [esp+0x30]
    c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], c.xmm[7].f[0]);  // 002A2E4A mulss xmm5, xmm7
    LoadSS(c, 7, R32(c.esp + 0x50u));  // 002A2E4E movss xmm7, dword ptr [esp+0x50]
    c.xmm[4].f[0] = AddSS(c.xmm[4].f[0], c.xmm[5].f[0]);  // 002A2E54 addss xmm4, xmm5
    LoadSS(c, 5, R32(c.esp + 0x48u));  // 002A2E58 movss xmm5, dword ptr [esp+0x48]
    c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], c.xmm[6].f[0]);  // 002A2E5E mulss xmm5, xmm6
    LoadSS(c, 6, R32(c.esp + 0x10u));  // 002A2E62 movss xmm6, dword ptr [esp+0x10]
    c.xmm[4].f[0] = AddSS(c.xmm[4].f[0], c.xmm[5].f[0]);  // 002A2E68 addss xmm4, xmm5
    LoadSS(c, 5, R32(c.esp + 0x40u));  // 002A2E6C movss xmm5, dword ptr [esp+0x40]
    c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], c.xmm[6].f[0]);  // 002A2E72 mulss xmm5, xmm6
    W32(c.esp + 0x60u, c.xmm[4].u[0]);  // 002A2E76 movss [esp+0x60], xmm4
    c.xmm[4] = c.xmm[0];  // 002A2E7C movaps xmm4, xmm0
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x54u));  // 002A2E7F mulss xmm0, [esp+0x54]
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[7].f[0]);  // 002A2E85 mulss xmm4, xmm7
    c.xmm[4].f[0] = AddSS(c.xmm[4].f[0], c.xmm[5].f[0]);  // 002A2E89 addss xmm4, xmm5
    c.xmm[5] = c.xmm[1];  // 002A2E8D movaps xmm5, xmm1
    c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], F(c.esp + 0x1Cu));  // 002A2E90 mulss xmm5, [esp+0x1C]
    c.xmm[4].f[0] = AddSS(c.xmm[4].f[0], c.xmm[5].f[0]);  // 002A2E96 addss xmm4, xmm5
    LoadSS(c, 5, R32(c.esp + 0x44u));  // 002A2E9A movss xmm5, dword ptr [esp+0x44]
    c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], c.xmm[6].f[0]);  // 002A2EA0 mulss xmm5, xmm6
    c.xmm[6] = c.xmm[1];  // 002A2EA4 movaps xmm6, xmm1
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], c.xmm[7].f[0]);  // 002A2EA7 mulss xmm6, xmm7
    c.xmm[5].f[0] = AddSS(c.xmm[5].f[0], c.xmm[6].f[0]);  // 002A2EAB addss xmm5, xmm6
    LoadSS(c, 6, R32(c.esp + 0x2Cu));  // 002A2EAF movss xmm6, dword ptr [esp+0x2C]
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], F(c.esp + 0x1Cu));  // 002A2EB5 mulss xmm6, [esp+0x1C]
    c.xmm[5].f[0] = AddSS(c.xmm[5].f[0], c.xmm[6].f[0]);  // 002A2EBB addss xmm5, xmm6
    LoadSS(c, 6, R32(c.esp + 0x3Cu));  // 002A2EBF movss xmm6, dword ptr [esp+0x3C]
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], c.xmm[7].f[0]);  // 002A2EC5 mulss xmm6, xmm7
    W32(c.esp + 0x24u, c.xmm[6].u[0]);  // 002A2EC9 movss [esp+0x24], xmm6
    LoadSS(c, 6, R32(c.esp + 0x30u));  // 002A2ECF movss xmm6, dword ptr [esp+0x30]
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], F(c.esp + 0x1Cu));  // 002A2ED5 mulss xmm6, [esp+0x1C]
    LoadSS(c, 7, R32(c.esp + 0x24u));  // 002A2EDB movss xmm7, dword ptr [esp+0x24]
    c.xmm[7].f[0] = AddSS(c.xmm[7].f[0], c.xmm[6].f[0]);  // 002A2EE1 addss xmm7, xmm6
    LoadSS(c, 6, R32(c.esp + 0x48u));  // 002A2EE5 movss xmm6, dword ptr [esp+0x48]
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], F(c.esp + 0x10u));  // 002A2EEB mulss xmm6, [esp+0x10]
    W32(c.esp + 0x24u, c.xmm[7].u[0]);  // 002A2EF1 movss [esp+0x24], xmm7
    c.xmm[7].f[0] = AddSS(c.xmm[7].f[0], c.xmm[6].f[0]);  // 002A2EF7 addss xmm7, xmm6
    LoadSS(c, 6, R32(c.esp + 0x40u));  // 002A2EFB movss xmm6, dword ptr [esp+0x40]
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], F(c.esp + 0x14u));  // 002A2F01 mulss xmm6, [esp+0x14]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[6].f[0]);  // 002A2F07 addss xmm0, xmm6
    c.xmm[6] = c.xmm[1];  // 002A2F0B movaps xmm6, xmm1
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], F(c.esp + 0x20u));  // 002A2F0E mulss xmm6, [esp+0x20]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[6].f[0]);  // 002A2F14 addss xmm0, xmm6
    LoadSS(c, 6, R32(c.esp + 0x54u));  // 002A2F18 movss xmm6, dword ptr [esp+0x54]
    W32(c.esp + 0x70u, c.xmm[0].u[0]);  // 002A2F1E movss [esp+0x70], xmm0
    LoadSS(c, 0, R32(c.esp + 0x44u));  // 002A2F24 movss xmm0, dword ptr [esp+0x44]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x14u));  // 002A2F2A mulss xmm0, [esp+0x14]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[6].f[0]);  // 002A2F30 mulss xmm1, xmm6
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002A2F34 addss xmm1, xmm0
    LoadSS(c, 0, R32(c.esp + 0x2Cu));  // 002A2F38 movss xmm0, dword ptr [esp+0x2C]
    W32(c.esp + 0x6Cu, c.xmm[7].u[0]);  // 002A2F3E movss [esp+0x6C], xmm7
    LoadSS(c, 7, R32(c.esp + 0x20u));  // 002A2F44 movss xmm7, dword ptr [esp+0x20]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[7].f[0]);  // 002A2F4A mulss xmm0, xmm7
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002A2F4E addss xmm1, xmm0
    LoadSS(c, 0, R32(c.esp + 0x3Cu));  // 002A2F52 movss xmm0, dword ptr [esp+0x3C]
    W32(c.esp + 0x74u, c.xmm[1].u[0]);  // 002A2F58 movss [esp+0x74], xmm1
    LoadSS(c, 1, R32(c.esp + 0x30u));  // 002A2F5E movss xmm1, dword ptr [esp+0x30]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[7].f[0]);  // 002A2F64 mulss xmm1, xmm7
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[6].f[0]);  // 002A2F68 mulss xmm0, xmm6
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002A2F6C addss xmm0, xmm1
    LoadSS(c, 1, R32(c.esp + 0x48u));  // 002A2F70 movss xmm1, dword ptr [esp+0x48]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esp + 0x14u));  // 002A2F76 mulss xmm1, [esp+0x14]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002A2F7C addss xmm0, xmm1
    W32(c.esp + 0x78u, c.xmm[0].u[0]);  // 002A2F80 movss [esp+0x78], xmm0
    LoadSS(c, 7, R32(c.esp + 0x60u));  // 002A2F86 movss xmm7, dword ptr [esp+0x60]
    LoadSS(c, 0, R32(c.esp + 0x7Cu));  // 002A2F8C movss xmm0, dword ptr [esp+0x7C]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 002A2F92 mulss xmm0, xmm2
    c.xmm[1] = c.xmm[7];  // 002A2F96 movaps xmm1, xmm7
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esp + 0xCu));  // 002A2F99 mulss xmm1, [esp+0x0C]
    c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], F(c.esp + 0x10u));  // 002A2F9F mulss xmm7, [esp+0x10]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002A2FA5 addss xmm0, xmm1
    c.xmm[1] = c.xmm[3];  // 002A2FA9 movaps xmm1, xmm3
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esp + 0x4Cu));  // 002A2FAC mulss xmm1, [esp+0x4C]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002A2FB2 addss xmm0, xmm1
    LoadSS(c, 1, R32(c.esp + 0x8Cu));  // 002A2FB6 movss xmm1, dword ptr [esp+0x8C]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 002A2FBF mulss xmm1, xmm3
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 002A2FC3 movss [esp+0x28], xmm0
    c.xmm[0] = c.xmm[2];  // 002A2FC9 movaps xmm0, xmm2
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x1Cu));  // 002A2FCC mulss xmm0, [esp+0x1C]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(c.esp + 0x20u));  // 002A2FD2 mulss xmm2, [esp+0x20]
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[6].f[0]);  // 002A2FD8 mulss xmm3, xmm6
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[7].f[0]);  // 002A2FDC addss xmm1, xmm7
    LoadSS(c, 7, R32(c.esp + 0x6Cu));  // 002A2FE0 movss xmm7, dword ptr [esp+0x6C]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002A2FE6 addss xmm1, xmm0
    LoadSS(c, 0, R32(c.esp + 0x9Cu));  // 002A2FEA movss xmm0, dword ptr [esp+0x9C]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x60u));  // 002A2FF3 mulss xmm0, [esp+0x60]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 002A2FF9 addss xmm0, xmm3
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 002A2FFD addss xmm0, xmm2
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 002A3001 movss [esp+0x30], xmm0
    c.xmm[0] = c.xmm[4];  // 002A3007 movaps xmm0, xmm4
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x7Cu));  // 002A300A mulss xmm0, [esp+0x7C]
    c.xmm[2] = c.xmm[5];  // 002A3010 movaps xmm2, xmm5
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(c.esp + 0x4Cu));  // 002A3013 mulss xmm2, [esp+0x4C]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 002A3019 addss xmm0, xmm2
    c.xmm[2] = c.xmm[7];  // 002A301D movaps xmm2, xmm7
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(c.esp + 0xCu));  // 002A3020 mulss xmm2, [esp+0x0C]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 002A3026 addss xmm0, xmm2
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.ebx + 0x4u));  // 002A302A mulss xmm1, [ebx+0x04]
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 002A302F movss [esp+0x34], xmm0
    LoadSS(c, 0, R32(c.esp + 0x8Cu));  // 002A3035 movss xmm0, dword ptr [esp+0x8C]
    c.xmm[3] = c.xmm[4];  // 002A303E movaps xmm3, xmm4
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], F(c.esp + 0x1Cu));  // 002A3041 mulss xmm3, [esp+0x1C]
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], F(c.esp + 0x20u));  // 002A3047 mulss xmm4, [esp+0x20]
    c.xmm[2] = c.xmm[0];  // 002A304D movaps xmm2, xmm0
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[5].f[0]);  // 002A3050 mulss xmm2, xmm5
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[3].f[0]);  // 002A3054 addss xmm2, xmm3
    c.xmm[3] = c.xmm[7];  // 002A3058 movaps xmm3, xmm7
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], F(c.esp + 0x10u));  // 002A305B mulss xmm3, [esp+0x10]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[3].f[0]);  // 002A3061 addss xmm2, xmm3
    W32(c.esp + 0x38u, c.xmm[2].u[0]);  // 002A3065 movss [esp+0x38], xmm2
    LoadSS(c, 2, R32(c.esp + 0x9Cu));  // 002A306B movss xmm2, dword ptr [esp+0x9C]
    c.xmm[3] = c.xmm[2];  // 002A3074 movaps xmm3, xmm2
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(c.esp + 0x78u));  // 002A3077 mulss xmm2, [esp+0x78]
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[7].f[0]);  // 002A307D mulss xmm3, xmm7
    c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], c.xmm[6].f[0]);  // 002A3081 mulss xmm5, xmm6
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[5].f[0]);  // 002A3085 addss xmm3, xmm5
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[4].f[0]);  // 002A3089 addss xmm3, xmm4
    LoadSS(c, 4, R32(c.esp + 0x74u));  // 002A308D movss xmm4, dword ptr [esp+0x74]
    W32(c.esp + 0x3Cu, c.xmm[3].u[0]);  // 002A3093 movss [esp+0x3C], xmm3
    LoadSS(c, 3, R32(c.esp + 0x70u));  // 002A3099 movss xmm3, dword ptr [esp+0x70]
    c.xmm[5] = c.xmm[3];  // 002A309F movaps xmm5, xmm3
    c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], F(c.esp + 0x7Cu));  // 002A30A2 mulss xmm5, [esp+0x7C]
    c.xmm[7] = c.xmm[4];  // 002A30A8 movaps xmm7, xmm4
    c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], F(c.esp + 0x4Cu));  // 002A30AB mulss xmm7, [esp+0x4C]
    c.xmm[5].f[0] = AddSS(c.xmm[5].f[0], c.xmm[7].f[0]);  // 002A30B1 addss xmm5, xmm7
    LoadSS(c, 7, R32(c.esp + 0x78u));  // 002A30B5 movss xmm7, dword ptr [esp+0x78]
    c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], F(c.esp + 0xCu));  // 002A30BB mulss xmm7, [esp+0x0C]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 002A30C1 mulss xmm0, xmm4
    c.xmm[5].f[0] = AddSS(c.xmm[5].f[0], c.xmm[7].f[0]);  // 002A30C5 addss xmm5, xmm7
    c.xmm[7] = c.xmm[3];  // 002A30C9 movaps xmm7, xmm3
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], F(c.esp + 0x20u));  // 002A30CC mulss xmm3, [esp+0x20]
    c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], F(c.esp + 0x1Cu));  // 002A30D2 mulss xmm7, [esp+0x1C]
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[6].f[0]);  // 002A30D8 mulss xmm4, xmm6
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[4].f[0]);  // 002A30DC addss xmm2, xmm4
    LoadSS(c, 4, R32(c.ebx));  // 002A30E0 movss xmm4, dword ptr [ebx]
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], F(c.esp + 0x28u));  // 002A30E4 mulss xmm4, [esp+0x28]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[3].f[0]);  // 002A30EA addss xmm2, xmm3
    LoadSS(c, 3, R32(c.ebx + 0x8u));  // 002A30EE movss xmm3, dword ptr [ebx+0x08]
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], F(c.esp + 0x30u));  // 002A30F3 mulss xmm3, [esp+0x30]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[7].f[0]);  // 002A30F9 addss xmm0, xmm7
    LoadSS(c, 7, R32(c.esp + 0x78u));  // 002A30FD movss xmm7, dword ptr [esp+0x78]
    c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], F(c.esp + 0x10u));  // 002A3103 mulss xmm7, [esp+0x10]
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[4].f[0]);  // 002A3109 addss xmm3, xmm4
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[7].f[0]);  // 002A310D addss xmm0, xmm7
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[1].f[0]);  // 002A3111 addss xmm3, xmm1
    W32(c.ebp, c.xmm[3].u[0]);  // 002A3115 movss [ebp], xmm3
    LoadSS(c, 3, R32(c.ebx + 0x8u));  // 002A311A movss xmm3, dword ptr [ebx+0x08]
    LoadSS(c, 1, R32(c.ebx));  // 002A311F movss xmm1, dword ptr [ebx]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esp + 0x34u));  // 002A3123 mulss xmm1, [esp+0x34]
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], F(c.esp + 0x3Cu));  // 002A3129 mulss xmm3, [esp+0x3C]
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[1].f[0]);  // 002A312F addss xmm3, xmm1
    LoadSS(c, 1, R32(c.esp + 0x38u));  // 002A3133 movss xmm1, dword ptr [esp+0x38]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.ebx + 0x4u));  // 002A3139 mulss xmm1, [ebx+0x04]
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[1].f[0]);  // 002A313E addss xmm3, xmm1
    W32(c.ebp + 0x4u, c.xmm[3].u[0]);  // 002A3142 movss [ebp+0x04], xmm3
    LoadSS(c, 1, R32(c.ebx + 0x8u));  // 002A3147 movss xmm1, dword ptr [ebx+0x08]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.ebx + 0x4u));  // 002A314C mulss xmm0, [ebx+0x04]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 002A3151 mulss xmm1, xmm2
    LoadSS(c, 2, R32(c.ebx));  // 002A3155 movss xmm2, dword ptr [ebx]
    c.edi = Pop(c);  // 002A3159 pop edi
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[5].f[0]);  // 002A315A mulss xmm2, xmm5
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 002A315E addss xmm1, xmm2
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002A3162 addss xmm1, xmm0
    c.esi = Pop(c);  // 002A3166 pop esi
    W32(c.ebp + 0x8u, c.xmm[1].u[0]);  // 002A3167 movss [ebp+0x08], xmm1
    c.ebp = Pop(c);  // 002A316C pop ebp
    c.esp = c.esp + 0x94u;  // 002A316D add esp, 0x94
    return Ret(c);  // 002A3173 ret
}
}  // namespace decomp

DECOMP_FUNC(002A2C80) { decomp::RotatePointAroundVector(ctx); }

// ---- a2 round 11 ----
// agent 2, round 11: drafted by tools/decomp/draft.py and reviewed against the game's listing, written register
// for register (src/decomp/regs.h); checked with made-up cases (tools/decomp/tests/a2_r11.h), autotest.py and in
// play where reached.
namespace decomp {
namespace {

using namespace decomp::regs;

// std_list_BuyNodeKeyArray (0017CD90): (ecx list, next, prev, value): a new list node (key and array value) linked between next and prev
void std_list_BuyNodeKeyArray(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 0017CD90 push ebp
    c.ebp = c.esp;  // 0017CD91 mov ebp, esp
    Push(c, 0xFFFFFFFFu);  // 0017CD93 push 0xFFFFFFFF
    Push(c, 0x36F561u);  // 0017CD95 push 0x36F561
    c.eax = R32(c.fs_base);  // 0017CD9A mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0017CDA0 push eax
    W32(c.fs_base, c.esp);  // 0017CDA1 mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 0017CDA8 sub esp, 0x0C
    Push(c, c.ebx);  // 0017CDAB push ebx
    Push(c, c.esi);  // 0017CDAC push esi
    Push(c, c.edi);  // 0017CDAD push edi
    W32(c.ebp - 0x10u, c.esp);  // 0017CDAE mov [ebp-0x10], esp
    Push(c, 0x4u);  // 0017CDB1 push 0x04
    Push(c, 0x18u);  // 0017CDB3 push 0x18
    CallAt(c, 0x002FB3D0, 0x0017CDBA);  // 0017CDB5 call 0x002FB3D0
    c.esi = c.eax;  // 0017CDBA mov esi, eax
    c.edx = 0u;  // 0017CDBC xor edx, edx
    c.esp = c.esp + 0x8u;  // 0017CDBE add esp, 0x08
    W32(c.ebp - 0x14u, c.esi);  // 0017CDC1 mov [ebp-0x14], esi
    W32(c.ebp - 0x4u, c.edx);  // 0017CDC4 mov [ebp-0x04], edx
    W32(c.ebp - 0x18u, c.esi);  // 0017CDC7 mov [ebp-0x18], esi
    ua = c.esi; ub = c.edx;
    W8(c.ebp - 0x4u, uint8_t(0x1u));  // 0017CDCC mov byte ptr [ebp-0x04], 0x01
    if (ua != ub) {  // 0017CDD0 jz 0x0017CDF9
        c.eax = R32(c.ebp + 0x8u);  // 0017CDD2 mov eax, [ebp+0x08]
        c.ecx = R32(c.ebp + 0xCu);  // 0017CDD5 mov ecx, [ebp+0x0C]
        W32(c.esi, c.eax);  // 0017CDD8 mov [esi], eax
        c.eax = R32(c.ebp + 0x10u);  // 0017CDDA mov eax, [ebp+0x10]
        W32(c.esi + 0x4u, c.ecx);  // 0017CDDD mov [esi+0x04], ecx
        c.ecx = R32(c.eax);  // 0017CDE0 mov ecx, [eax]
        W32(c.esi + 0x8u, c.ecx);  // 0017CDE2 mov [esi+0x08], ecx
        c.ecx = c.esi + 0xCu;  // 0017CDE5 lea ecx, [esi+0x0C]
        c.eax = c.eax + 0x4u;  // 0017CDE8 add eax, 0x04
        Push(c, c.eax);  // 0017CDEB push eax
        W32(c.ecx, c.edx);  // 0017CDEC mov [ecx], edx
        W32(c.ecx + 0x4u, c.edx);  // 0017CDEE mov [ecx+0x04], edx
        W32(c.ecx + 0x8u, c.edx);  // 0017CDF1 mov [ecx+0x08], edx
        CallAt(c, 0x0017BA30, 0x0017CDF9);  // 0017CDF4 call 0x0017BA30
    }
    c.ecx = R32(c.ebp - 0xCu);  // 0017CDF9 mov ecx, [ebp-0x0C]
    c.edi = Pop(c);  // 0017CDFC pop edi
    c.eax = c.esi;  // 0017CDFD mov eax, esi
    c.esi = Pop(c);  // 0017CDFF pop esi
    W32(c.fs_base, c.ecx);  // 0017CE00 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0017CE07 pop ebx
    c.esp = c.ebp;  // 0017CE08 mov esp, ebp
    c.ebp = Pop(c);  // 0017CE0A pop ebp
    return Ret(c, 0xC);  // 0017CE0B ret 0x0C
}

// std_vector_Xlen (0017CE30): throws std::length_error "vector<T> too long" (0x831834)
void std_vector_Xlen(X86Context& c) {
    const uint32_t x86_frame = c.esp;
    try {
    Push(c, 0xFFFFFFFFu);  // 0017CE30 push 0xFFFFFFFF
    Push(c, 0x36F5C8u);  // 0017CE32 push 0x36F5C8
    c.eax = R32(c.fs_base);  // 0017CE37 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0017CE3D push eax
    W32(c.fs_base, c.esp);  // 0017CE3E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x44u;  // 0017CE45 sub esp, 0x44
    Push(c, 0x12u);  // 0017CE48 push 0x12
    Push(c, 0x831834u);  // 0017CE4A push 0x831834
    c.ecx = c.esp + 0x8u;  // 0017CE4F lea ecx, [esp+0x08]
    W32(c.esp + 0x20u, 0xFu);  // 0017CE53 mov dword ptr [esp+0x20], 0x0F
    W32(c.esp + 0x1Cu, 0x0u);  // 0017CE5B mov dword ptr [esp+0x1C], 0x00
    W8(c.esp + 0xCu, uint8_t(0x0u));  // 0017CE63 mov byte ptr [esp+0x0C], 0x00
    CallAt(c, 0x00015920, 0x0017CE6D);  // 0017CE68 call 0x00015920
    c.eax = c.esp;  // 0017CE6D lea eax, [esp]
    Push(c, c.eax);  // 0017CE70 push eax
    c.ecx = c.esp + 0x20u;  // 0017CE71 lea ecx, [esp+0x20]
    W32(c.esp + 0x50u, 0x0u);  // 0017CE75 mov dword ptr [esp+0x50], 0x00
    CallAt(c, 0x00013D90, 0x0017CE82);  // 0017CE7D call 0x00013D90
    Push(c, 0x895AF4u);  // 0017CE82 push 0x895AF4
    c.ecx = c.esp + 0x20u;  // 0017CE87 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0017CE8B push ecx
    W32(c.esp + 0x24u, 0x7F7784u);  // 0017CE8C mov dword ptr [esp+0x24], 0x7F7784
    CallAt(c, 0x001F2302, 0x0017CE99);  // 0017CE94 call 0x001F2302
    x86_trap(c, 0x17CE99, "int3"); } catch (const X86Resume& r) { if (r.esp >= x86_frame) throw; x86_resume(c, kernel::g_base, r); }  // 0017CE99 int3
}

// std_vector_InsertN4 (0017CEF0): (ecx vector, where, count, value): inserts count copies of a 4-byte value, growing the store when needed
void std_vector_InsertN4(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 0017CEF0 push ebp
    c.ebp = c.esp;  // 0017CEF1 mov ebp, esp
    Push(c, 0xFFFFFFFFu);  // 0017CEF3 push 0xFFFFFFFF
    Push(c, 0x36F570u);  // 0017CEF5 push 0x36F570
    c.eax = R32(c.fs_base);  // 0017CEFA mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0017CF00 push eax
    W32(c.fs_base, c.esp);  // 0017CF01 mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 0017CF08 sub esp, 0x0C
    c.eax = R32(c.ebp + 0x10u);  // 0017CF0B mov eax, [ebp+0x10]
    Push(c, c.ebx);  // 0017CF0E push ebx
    Push(c, c.esi);  // 0017CF0F push esi
    c.esi = c.ecx;  // 0017CF10 mov esi, ecx
    c.edx = R32(c.esi + 0x4u);  // 0017CF12 mov edx, [esi+0x04]
    ua = c.edx;
    c.ecx = R32(c.eax);  // 0017CF17 mov ecx, [eax]
    Push(c, c.edi);  // 0017CF19 push edi
    W32(c.ebp - 0x10u, c.esp);  // 0017CF1A mov [ebp-0x10], esp
    W32(c.ebp + 0x10u, c.ecx);  // 0017CF1D mov [ebp+0x10], ecx
    if (ua == 0) {  // 0017CF20 jnz 0x0017CF26
        c.eax = 0u;  // 0017CF22 xor eax, eax
        goto loc_0017CF2E;  // 0017CF24 jmp 0x0017CF2E
    }
    c.eax = R32(c.esi + 0xCu);  // 0017CF26 mov eax, [esi+0x0C]
    c.eax = c.eax - c.edx;  // 0017CF29 sub eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 0017CF2B sar eax, 0x02
loc_0017CF2E:
    c.ebx = R32(c.ebp + 0xCu);  // 0017CF2E mov ebx, [ebp+0x0C]
    if (c.ebx == 0) goto loc_0017D123;  // 0017CF33 jz 0x0017D123
    if (c.edx == 0) {  // 0017CF3B jnz 0x0017CF41
        c.ecx = 0u;  // 0017CF3D xor ecx, ecx
        goto loc_0017CF49;  // 0017CF3F jmp 0x0017CF49
    }
    c.ecx = R32(c.esi + 0x8u);  // 0017CF41 mov ecx, [esi+0x08]
    c.ecx = c.ecx - c.edx;  // 0017CF44 sub ecx, edx
    c.ecx = uint32_t(int32_t(c.ecx) >> 2u);  // 0017CF46 sar ecx, 0x02
loc_0017CF49:
    c.edi = 0x3FFFFFFFu;  // 0017CF49 mov edi, 0x3FFFFFFF
    c.edi = c.edi - c.ecx;  // 0017CF4E sub edi, ecx
    if (c.edi < c.ebx) {  // 0017CF52 jnb 0x0017CF5B
        c.ecx = c.esi;  // 0017CF54 mov ecx, esi
        CallAt(c, 0x0045EB70, 0x0017CF5B);  // 0017CF56 call 0x0045EB70
    }
    if (c.edx == 0) {  // 0017CF5D jnz 0x0017CF63
        c.ecx = 0u;  // 0017CF5F xor ecx, ecx
        goto loc_0017CF6B;  // 0017CF61 jmp 0x0017CF6B
    }
    c.ecx = R32(c.esi + 0x8u);  // 0017CF63 mov ecx, [esi+0x08]
    c.ecx = c.ecx - c.edx;  // 0017CF66 sub ecx, edx
    c.ecx = uint32_t(int32_t(c.ecx) >> 2u);  // 0017CF68 sar ecx, 0x02
loc_0017CF6B:
    c.ecx = c.ecx + c.ebx;  // 0017CF6B add ecx, ebx
    if (c.eax >= c.ecx) goto loc_0017D076;  // 0017CF6F jnb 0x0017D076
    c.ecx = c.eax;  // 0017CF75 mov ecx, eax
    c.ecx = c.ecx >> 1u;  // 0017CF77 shr ecx, 0x01
    c.edi = 0x3FFFFFFFu;  // 0017CF79 mov edi, 0x3FFFFFFF
    c.edi = c.edi - c.ecx;  // 0017CF7E sub edi, ecx
    if (c.edi < c.eax) {  // 0017CF82 jnb 0x0017CF88
        c.eax = 0u;  // 0017CF84 xor eax, eax
        goto loc_0017CF8A;  // 0017CF86 jmp 0x0017CF8A
    }
    c.eax = c.eax + c.ecx;  // 0017CF88 add eax, ecx
loc_0017CF8A:
    if (c.edx == 0) {  // 0017CF8C jnz 0x0017CF92
        c.ecx = 0u;  // 0017CF8E xor ecx, ecx
        goto loc_0017CF9A;  // 0017CF90 jmp 0x0017CF9A
    }
    c.ecx = R32(c.esi + 0x8u);  // 0017CF92 mov ecx, [esi+0x08]
    c.ecx = c.ecx - c.edx;  // 0017CF95 sub ecx, edx
    c.ecx = uint32_t(int32_t(c.ecx) >> 2u);  // 0017CF97 sar ecx, 0x02
loc_0017CF9A:
    c.ecx = c.ecx + c.ebx;  // 0017CF9A add ecx, ebx
    if (c.eax >= c.ecx) goto loc_0017CFB2;  // 0017CF9E jnb 0x0017CFB2
    if (c.edx == 0) {  // 0017CFA2 jnz 0x0017CFA8
        c.eax = 0u;  // 0017CFA4 xor eax, eax
        goto loc_0017CFB0;  // 0017CFA6 jmp 0x0017CFB0
    }
    c.eax = R32(c.esi + 0x8u);  // 0017CFA8 mov eax, [esi+0x08]
    c.eax = c.eax - c.edx;  // 0017CFAB sub eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 0017CFAD sar eax, 0x02
loc_0017CFB0:
    c.eax = c.eax + c.ebx;  // 0017CFB0 add eax, ebx
loc_0017CFB2:
    c.eax = c.eax << 2u;  // 0017CFB2 shl eax, 0x02
    Push(c, 0x4u);  // 0017CFB5 push 0x04
    Push(c, c.eax);  // 0017CFB7 push eax
    W32(c.ebp - 0x14u, c.eax);  // 0017CFB8 mov [ebp-0x14], eax
    CallAt(c, 0x002FB3D0, 0x0017CFC0);  // 0017CFBB call 0x002FB3D0
    c.edx = R32(c.ebp + 0x8u);  // 0017CFC0 mov edx, [ebp+0x08]
    c.ecx = R32(c.ebp + 0x8u);  // 0017CFC3 mov ecx, [ebp+0x08]
    Push(c, c.edx);  // 0017CFC6 push edx
    c.edi = c.eax;  // 0017CFC7 mov edi, eax
    c.eax = R32(c.esi + 0x4u);  // 0017CFC9 mov eax, [esi+0x04]
    Push(c, c.esi);  // 0017CFCC push esi
    Push(c, c.edi);  // 0017CFCD push edi
    Push(c, c.ecx);  // 0017CFCE push ecx
    Push(c, c.eax);  // 0017CFCF push eax
    W32(c.ebp - 0x18u, c.edi);  // 0017CFD0 mov [ebp-0x18], edi
    W32(c.ebp - 0x4u, 0x0u);  // 0017CFD3 mov dword ptr [ebp-0x04], 0x00
    CallAt(c, 0x0017BBB0, 0x0017CFDF);  // 0017CFDA call 0x0017BBB0
    c.edx = R32(c.ebp + 0x8u);  // 0017CFDF mov edx, [ebp+0x08]
    c.esp = c.esp + 0x1Cu;  // 0017CFE2 add esp, 0x1C
    Push(c, c.edx);  // 0017CFE5 push edx
    Push(c, c.esi);  // 0017CFE6 push esi
    c.ecx = c.ebp + 0x10u;  // 0017CFE7 lea ecx, [ebp+0x10]
    Push(c, c.ecx);  // 0017CFEA push ecx
    Push(c, c.ebx);  // 0017CFEB push ebx
    Push(c, c.eax);  // 0017CFEC push eax
    W32(c.ebp + 0xCu, c.eax);  // 0017CFED mov [ebp+0x0C], eax
    CallAt(c, 0x0045D6E0, 0x0017CFF5);  // 0017CFF0 call 0x0045D6E0
    c.edx = R32(c.ebp + 0xCu);  // 0017CFF5 mov edx, [ebp+0x0C]
    c.ecx = R32(c.esi + 0x8u);  // 0017CFF8 mov ecx, [esi+0x08]
    c.esp = c.esp + 0x14u;  // 0017CFFB add esp, 0x14
    c.eax = c.edx + c.ebx * 4;  // 0017CFFE lea eax, [edx+ebx*4]
    c.edx = R32(c.ebp + 0x8u);  // 0017D001 mov edx, [ebp+0x08]
    Push(c, c.edx);  // 0017D004 push edx
    Push(c, c.esi);  // 0017D005 push esi
    Push(c, c.eax);  // 0017D006 push eax
    c.eax = R32(c.ebp + 0x8u);  // 0017D007 mov eax, [ebp+0x08]
    Push(c, c.ecx);  // 0017D00A push ecx
    Push(c, c.eax);  // 0017D00B push eax
    CallAt(c, 0x0017BBB0, 0x0017D011);  // 0017D00C call 0x0017BBB0
    c.ecx = R32(c.esi + 0x4u);  // 0017D011 mov ecx, [esi+0x04]
    c.esp = c.esp + 0x14u;  // 0017D014 add esp, 0x14
    ua = c.ecx;
    W32(c.ebp - 0x4u, 0xFFFFFFFFu);  // 0017D019 mov dword ptr [ebp-0x04], 0xFFFFFFFF
    if (ua == 0) {  // 0017D020 jnz 0x0017D026
        c.eax = 0u;  // 0017D022 xor eax, eax
        goto loc_0017D02E;  // 0017D024 jmp 0x0017D02E
    }
    c.eax = R32(c.esi + 0x8u);  // 0017D026 mov eax, [esi+0x08]
    c.eax = c.eax - c.ecx;  // 0017D029 sub eax, ecx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 0017D02B sar eax, 0x02
loc_0017D02E:
    c.ebx = c.ebx + c.eax;  // 0017D02E add ebx, eax
    if (c.ecx != 0) {  // 0017D032 jz 0x0017D03D
        Push(c, c.ecx);  // 0017D034 push ecx
        CallAt(c, 0x002F5E10, 0x0017D03A);  // 0017D035 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0017D03A add esp, 0x04
    }
    c.ecx = R32(c.ebp - 0x14u);  // 0017D03D mov ecx, [ebp-0x14]
    c.ecx = c.ecx + c.edi;  // 0017D040 add ecx, edi
    c.edx = c.edi + c.ebx * 4;  // 0017D042 lea edx, [edi+ebx*4]
    W32(c.esi + 0xCu, c.ecx);  // 0017D045 mov [esi+0x0C], ecx
    W32(c.esi + 0x8u, c.edx);  // 0017D048 mov [esi+0x08], edx
    W32(c.esi + 0x4u, c.edi);  // 0017D04B mov [esi+0x04], edi
    c.ecx = R32(c.ebp - 0xCu);  // 0017D04E mov ecx, [ebp-0x0C]
    W32(c.fs_base, c.ecx);  // 0017D051 mov fs:[0x00000000], ecx
    c.edi = Pop(c);  // 0017D058 pop edi
    c.esi = Pop(c);  // 0017D059 pop esi
    c.ebx = Pop(c);  // 0017D05A pop ebx
    c.esp = c.ebp;  // 0017D05B mov esp, ebp
    c.ebp = Pop(c);  // 0017D05D pop ebp
    return Ret(c, 0xC);  // 0017D05E ret 0x0C
loc_0017D076:
    c.eax = R32(c.esi + 0x8u);  // 0017D076 mov eax, [esi+0x08]
    c.edi = R32(c.ebp + 0x8u);  // 0017D079 mov edi, [ebp+0x08]
    c.ecx = c.eax;  // 0017D07C mov ecx, eax
    c.ecx = c.ecx - c.edi;  // 0017D07E sub ecx, edi
    c.ecx = uint32_t(int32_t(c.ecx) >> 2u);  // 0017D080 sar ecx, 0x02
    ua = c.ecx; ub = c.ebx;
    c.ecx = c.ebx * 4;  // 0017D085 lea ecx, [ebx*4]
    W32(c.ebp + 0x8u, c.ecx);  // 0017D08C mov [ebp+0x08], ecx
    c.edx = R32(c.ebp + 0x8u);  // 0017D08F mov edx, [ebp+0x08]
    Push(c, c.edx);  // 0017D092 push edx
    W32(c.ebp + 0xCu, c.eax);  // 0017D093 mov [ebp+0x0C], eax
    Push(c, c.esi);  // 0017D096 push esi
    if (ua < ub) {  // 0017D097 jnb 0x0017D0F6
        c.ecx = c.ecx + c.edi;  // 0017D099 add ecx, edi
        Push(c, c.ecx);  // 0017D09B push ecx
        Push(c, c.eax);  // 0017D09C push eax
        Push(c, c.edi);  // 0017D09D push edi
        CallAt(c, 0x0017BBB0, 0x0017D0A3);  // 0017D09E call 0x0017BBB0
        c.eax = R32(c.esi + 0x8u);  // 0017D0A3 mov eax, [esi+0x08]
        c.edx = c.eax;  // 0017D0A6 mov edx, eax
        c.esp = c.esp + 0x14u;  // 0017D0A8 add esp, 0x14
        c.edx = c.edx - c.edi;  // 0017D0AB sub edx, edi
        c.ecx = c.ebp + 0x10u;  // 0017D0AD lea ecx, [ebp+0x10]
        Push(c, c.ecx);  // 0017D0B0 push ecx
        c.edx = uint32_t(int32_t(c.edx) >> 2u);  // 0017D0B1 sar edx, 0x02
        c.ebx = c.ebx - c.edx;  // 0017D0B4 sub ebx, edx
        Push(c, c.ebx);  // 0017D0B6 push ebx
        Push(c, c.eax);  // 0017D0B7 push eax
        c.ecx = c.esi;  // 0017D0B8 mov ecx, esi
        W32(c.ebp - 0x4u, 0x2u);  // 0017D0BA mov dword ptr [ebp-0x04], 0x02
        CallAt(c, 0x0045E5D0, 0x0017D0C6);  // 0017D0C1 call 0x0045E5D0
        c.ebx = R32(c.esi + 0x8u);  // 0017D0C6 mov ebx, [esi+0x08]
        c.eax = R32(c.ebp + 0x8u);  // 0017D0C9 mov eax, [ebp+0x08]
        c.ebx = c.ebx + c.eax;  // 0017D0CC add ebx, eax
        W32(c.esi + 0x8u, c.ebx);  // 0017D0CE mov [esi+0x08], ebx
        c.ecx = c.ebp + 0x10u;  // 0017D0D1 lea ecx, [ebp+0x10]
        c.esi = c.ebx;  // 0017D0D4 mov esi, ebx
        Push(c, c.ecx);  // 0017D0D6 push ecx
        c.esi = c.esi - c.eax;  // 0017D0D7 sub esi, eax
        Push(c, c.esi);  // 0017D0D9 push esi
        Push(c, c.edi);  // 0017D0DA push edi
        CallAt(c, 0x0017B630, 0x0017D0E0);  // 0017D0DB call 0x0017B630
        c.esp = c.esp + 0xCu;  // 0017D0E0 add esp, 0x0C
        c.ecx = R32(c.ebp - 0xCu);  // 0017D0E3 mov ecx, [ebp-0x0C]
        W32(c.fs_base, c.ecx);  // 0017D0E6 mov fs:[0x00000000], ecx
        c.edi = Pop(c);  // 0017D0ED pop edi
        c.esi = Pop(c);  // 0017D0EE pop esi
        c.ebx = Pop(c);  // 0017D0EF pop ebx
        c.esp = c.ebp;  // 0017D0F0 mov esp, ebp
        c.ebp = Pop(c);  // 0017D0F2 pop ebp
        return Ret(c, 0xC);  // 0017D0F3 ret 0x0C
    }
    Push(c, c.eax);  // 0017D0F6 push eax
    c.ebx = c.eax;  // 0017D0F7 mov ebx, eax
    c.ebx = c.ebx - c.ecx;  // 0017D0F9 sub ebx, ecx
    Push(c, c.eax);  // 0017D0FB push eax
    Push(c, c.ebx);  // 0017D0FC push ebx
    CallAt(c, 0x0017BBB0, 0x0017D102);  // 0017D0FD call 0x0017BBB0
    W32(c.esi + 0x8u, c.eax);  // 0017D102 mov [esi+0x08], eax
    c.eax = R32(c.ebp + 0xCu);  // 0017D105 mov eax, [ebp+0x0C]
    Push(c, c.eax);  // 0017D108 push eax
    Push(c, c.ebx);  // 0017D109 push ebx
    Push(c, c.edi);  // 0017D10A push edi
    CallAt(c, 0x0017B650, 0x0017D110);  // 0017D10B call 0x0017B650
    c.edx = R32(c.ebp + 0x8u);  // 0017D110 mov edx, [ebp+0x08]
    c.ecx = c.ebp + 0x10u;  // 0017D113 lea ecx, [ebp+0x10]
    Push(c, c.ecx);  // 0017D116 push ecx
    c.edx = c.edx + c.edi;  // 0017D117 add edx, edi
    Push(c, c.edx);  // 0017D119 push edx
    Push(c, c.edi);  // 0017D11A push edi
    CallAt(c, 0x0017B630, 0x0017D120);  // 0017D11B call 0x0017B630
    c.esp = c.esp + 0x2Cu;  // 0017D120 add esp, 0x2C
loc_0017D123:
    c.ecx = R32(c.ebp - 0xCu);  // 0017D123 mov ecx, [ebp-0x0C]
    c.edi = Pop(c);  // 0017D126 pop edi
    c.esi = Pop(c);  // 0017D127 pop esi
    W32(c.fs_base, c.ecx);  // 0017D128 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0017D12F pop ebx
    c.esp = c.ebp;  // 0017D130 mov esp, ebp
    c.ebp = Pop(c);  // 0017D132 pop ebp
    return Ret(c, 0xC);  // 0017D133 ret 0x0C
}

// std_vector_InsertN4_2 (0017D140): as std_vector_InsertN4 for a second element type
void std_vector_InsertN4_2(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 0017D140 push ebp
    c.ebp = c.esp;  // 0017D141 mov ebp, esp
    Push(c, 0xFFFFFFFFu);  // 0017D143 push 0xFFFFFFFF
    Push(c, 0x36F580u);  // 0017D145 push 0x36F580
    c.eax = R32(c.fs_base);  // 0017D14A mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0017D150 push eax
    W32(c.fs_base, c.esp);  // 0017D151 mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 0017D158 sub esp, 0x0C
    c.eax = R32(c.ebp + 0x10u);  // 0017D15B mov eax, [ebp+0x10]
    Push(c, c.ebx);  // 0017D15E push ebx
    Push(c, c.esi);  // 0017D15F push esi
    c.esi = c.ecx;  // 0017D160 mov esi, ecx
    c.edx = R32(c.esi + 0x4u);  // 0017D162 mov edx, [esi+0x04]
    ua = c.edx;
    c.ecx = R32(c.eax);  // 0017D167 mov ecx, [eax]
    Push(c, c.edi);  // 0017D169 push edi
    W32(c.ebp - 0x10u, c.esp);  // 0017D16A mov [ebp-0x10], esp
    W32(c.ebp + 0x10u, c.ecx);  // 0017D16D mov [ebp+0x10], ecx
    if (ua == 0) {  // 0017D170 jnz 0x0017D176
        c.eax = 0u;  // 0017D172 xor eax, eax
        goto loc_0017D17E;  // 0017D174 jmp 0x0017D17E
    }
    c.eax = R32(c.esi + 0xCu);  // 0017D176 mov eax, [esi+0x0C]
    c.eax = c.eax - c.edx;  // 0017D179 sub eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 0017D17B sar eax, 0x02
loc_0017D17E:
    c.ebx = R32(c.ebp + 0xCu);  // 0017D17E mov ebx, [ebp+0x0C]
    if (c.ebx == 0) goto loc_0017D373;  // 0017D183 jz 0x0017D373
    if (c.edx == 0) {  // 0017D18B jnz 0x0017D191
        c.ecx = 0u;  // 0017D18D xor ecx, ecx
        goto loc_0017D199;  // 0017D18F jmp 0x0017D199
    }
    c.ecx = R32(c.esi + 0x8u);  // 0017D191 mov ecx, [esi+0x08]
    c.ecx = c.ecx - c.edx;  // 0017D194 sub ecx, edx
    c.ecx = uint32_t(int32_t(c.ecx) >> 2u);  // 0017D196 sar ecx, 0x02
loc_0017D199:
    c.edi = 0x3FFFFFFFu;  // 0017D199 mov edi, 0x3FFFFFFF
    c.edi = c.edi - c.ecx;  // 0017D19E sub edi, ecx
    if (c.edi < c.ebx) {  // 0017D1A2 jnb 0x0017D1AB
        c.ecx = c.esi;  // 0017D1A4 mov ecx, esi
        CallAt(c, 0x0045EB70, 0x0017D1AB);  // 0017D1A6 call 0x0045EB70
    }
    if (c.edx == 0) {  // 0017D1AD jnz 0x0017D1B3
        c.ecx = 0u;  // 0017D1AF xor ecx, ecx
        goto loc_0017D1BB;  // 0017D1B1 jmp 0x0017D1BB
    }
    c.ecx = R32(c.esi + 0x8u);  // 0017D1B3 mov ecx, [esi+0x08]
    c.ecx = c.ecx - c.edx;  // 0017D1B6 sub ecx, edx
    c.ecx = uint32_t(int32_t(c.ecx) >> 2u);  // 0017D1B8 sar ecx, 0x02
loc_0017D1BB:
    c.ecx = c.ecx + c.ebx;  // 0017D1BB add ecx, ebx
    if (c.eax >= c.ecx) goto loc_0017D2C6;  // 0017D1BF jnb 0x0017D2C6
    c.ecx = c.eax;  // 0017D1C5 mov ecx, eax
    c.ecx = c.ecx >> 1u;  // 0017D1C7 shr ecx, 0x01
    c.edi = 0x3FFFFFFFu;  // 0017D1C9 mov edi, 0x3FFFFFFF
    c.edi = c.edi - c.ecx;  // 0017D1CE sub edi, ecx
    if (c.edi < c.eax) {  // 0017D1D2 jnb 0x0017D1D8
        c.eax = 0u;  // 0017D1D4 xor eax, eax
        goto loc_0017D1DA;  // 0017D1D6 jmp 0x0017D1DA
    }
    c.eax = c.eax + c.ecx;  // 0017D1D8 add eax, ecx
loc_0017D1DA:
    if (c.edx == 0) {  // 0017D1DC jnz 0x0017D1E2
        c.ecx = 0u;  // 0017D1DE xor ecx, ecx
        goto loc_0017D1EA;  // 0017D1E0 jmp 0x0017D1EA
    }
    c.ecx = R32(c.esi + 0x8u);  // 0017D1E2 mov ecx, [esi+0x08]
    c.ecx = c.ecx - c.edx;  // 0017D1E5 sub ecx, edx
    c.ecx = uint32_t(int32_t(c.ecx) >> 2u);  // 0017D1E7 sar ecx, 0x02
loc_0017D1EA:
    c.ecx = c.ecx + c.ebx;  // 0017D1EA add ecx, ebx
    if (c.eax >= c.ecx) goto loc_0017D202;  // 0017D1EE jnb 0x0017D202
    if (c.edx == 0) {  // 0017D1F2 jnz 0x0017D1F8
        c.eax = 0u;  // 0017D1F4 xor eax, eax
        goto loc_0017D200;  // 0017D1F6 jmp 0x0017D200
    }
    c.eax = R32(c.esi + 0x8u);  // 0017D1F8 mov eax, [esi+0x08]
    c.eax = c.eax - c.edx;  // 0017D1FB sub eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 0017D1FD sar eax, 0x02
loc_0017D200:
    c.eax = c.eax + c.ebx;  // 0017D200 add eax, ebx
loc_0017D202:
    c.eax = c.eax << 2u;  // 0017D202 shl eax, 0x02
    Push(c, 0x4u);  // 0017D205 push 0x04
    Push(c, c.eax);  // 0017D207 push eax
    W32(c.ebp - 0x14u, c.eax);  // 0017D208 mov [ebp-0x14], eax
    CallAt(c, 0x002FB3D0, 0x0017D210);  // 0017D20B call 0x002FB3D0
    c.edx = R32(c.ebp + 0x8u);  // 0017D210 mov edx, [ebp+0x08]
    c.ecx = R32(c.ebp + 0x8u);  // 0017D213 mov ecx, [ebp+0x08]
    Push(c, c.edx);  // 0017D216 push edx
    c.edi = c.eax;  // 0017D217 mov edi, eax
    c.eax = R32(c.esi + 0x4u);  // 0017D219 mov eax, [esi+0x04]
    Push(c, c.esi);  // 0017D21C push esi
    Push(c, c.edi);  // 0017D21D push edi
    Push(c, c.ecx);  // 0017D21E push ecx
    Push(c, c.eax);  // 0017D21F push eax
    W32(c.ebp - 0x18u, c.edi);  // 0017D220 mov [ebp-0x18], edi
    W32(c.ebp - 0x4u, 0x0u);  // 0017D223 mov dword ptr [ebp-0x04], 0x00
    CallAt(c, 0x0017BBB0, 0x0017D22F);  // 0017D22A call 0x0017BBB0
    c.edx = R32(c.ebp + 0x8u);  // 0017D22F mov edx, [ebp+0x08]
    c.esp = c.esp + 0x1Cu;  // 0017D232 add esp, 0x1C
    Push(c, c.edx);  // 0017D235 push edx
    Push(c, c.esi);  // 0017D236 push esi
    c.ecx = c.ebp + 0x10u;  // 0017D237 lea ecx, [ebp+0x10]
    Push(c, c.ecx);  // 0017D23A push ecx
    Push(c, c.ebx);  // 0017D23B push ebx
    Push(c, c.eax);  // 0017D23C push eax
    W32(c.ebp + 0xCu, c.eax);  // 0017D23D mov [ebp+0x0C], eax
    CallAt(c, 0x0045D6E0, 0x0017D245);  // 0017D240 call 0x0045D6E0
    c.edx = R32(c.ebp + 0xCu);  // 0017D245 mov edx, [ebp+0x0C]
    c.ecx = R32(c.esi + 0x8u);  // 0017D248 mov ecx, [esi+0x08]
    c.esp = c.esp + 0x14u;  // 0017D24B add esp, 0x14
    c.eax = c.edx + c.ebx * 4;  // 0017D24E lea eax, [edx+ebx*4]
    c.edx = R32(c.ebp + 0x8u);  // 0017D251 mov edx, [ebp+0x08]
    Push(c, c.edx);  // 0017D254 push edx
    Push(c, c.esi);  // 0017D255 push esi
    Push(c, c.eax);  // 0017D256 push eax
    c.eax = R32(c.ebp + 0x8u);  // 0017D257 mov eax, [ebp+0x08]
    Push(c, c.ecx);  // 0017D25A push ecx
    Push(c, c.eax);  // 0017D25B push eax
    CallAt(c, 0x0017BBB0, 0x0017D261);  // 0017D25C call 0x0017BBB0
    c.ecx = R32(c.esi + 0x4u);  // 0017D261 mov ecx, [esi+0x04]
    c.esp = c.esp + 0x14u;  // 0017D264 add esp, 0x14
    ua = c.ecx;
    W32(c.ebp - 0x4u, 0xFFFFFFFFu);  // 0017D269 mov dword ptr [ebp-0x04], 0xFFFFFFFF
    if (ua == 0) {  // 0017D270 jnz 0x0017D276
        c.eax = 0u;  // 0017D272 xor eax, eax
        goto loc_0017D27E;  // 0017D274 jmp 0x0017D27E
    }
    c.eax = R32(c.esi + 0x8u);  // 0017D276 mov eax, [esi+0x08]
    c.eax = c.eax - c.ecx;  // 0017D279 sub eax, ecx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 0017D27B sar eax, 0x02
loc_0017D27E:
    c.ebx = c.ebx + c.eax;  // 0017D27E add ebx, eax
    if (c.ecx != 0) {  // 0017D282 jz 0x0017D28D
        Push(c, c.ecx);  // 0017D284 push ecx
        CallAt(c, 0x002F5E10, 0x0017D28A);  // 0017D285 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0017D28A add esp, 0x04
    }
    c.ecx = R32(c.ebp - 0x14u);  // 0017D28D mov ecx, [ebp-0x14]
    c.ecx = c.ecx + c.edi;  // 0017D290 add ecx, edi
    c.edx = c.edi + c.ebx * 4;  // 0017D292 lea edx, [edi+ebx*4]
    W32(c.esi + 0xCu, c.ecx);  // 0017D295 mov [esi+0x0C], ecx
    W32(c.esi + 0x8u, c.edx);  // 0017D298 mov [esi+0x08], edx
    W32(c.esi + 0x4u, c.edi);  // 0017D29B mov [esi+0x04], edi
    c.ecx = R32(c.ebp - 0xCu);  // 0017D29E mov ecx, [ebp-0x0C]
    W32(c.fs_base, c.ecx);  // 0017D2A1 mov fs:[0x00000000], ecx
    c.edi = Pop(c);  // 0017D2A8 pop edi
    c.esi = Pop(c);  // 0017D2A9 pop esi
    c.ebx = Pop(c);  // 0017D2AA pop ebx
    c.esp = c.ebp;  // 0017D2AB mov esp, ebp
    c.ebp = Pop(c);  // 0017D2AD pop ebp
    return Ret(c, 0xC);  // 0017D2AE ret 0x0C
loc_0017D2C6:
    c.eax = R32(c.esi + 0x8u);  // 0017D2C6 mov eax, [esi+0x08]
    c.edi = R32(c.ebp + 0x8u);  // 0017D2C9 mov edi, [ebp+0x08]
    c.ecx = c.eax;  // 0017D2CC mov ecx, eax
    c.ecx = c.ecx - c.edi;  // 0017D2CE sub ecx, edi
    c.ecx = uint32_t(int32_t(c.ecx) >> 2u);  // 0017D2D0 sar ecx, 0x02
    ua = c.ecx; ub = c.ebx;
    c.ecx = c.ebx * 4;  // 0017D2D5 lea ecx, [ebx*4]
    W32(c.ebp + 0x8u, c.ecx);  // 0017D2DC mov [ebp+0x08], ecx
    c.edx = R32(c.ebp + 0x8u);  // 0017D2DF mov edx, [ebp+0x08]
    Push(c, c.edx);  // 0017D2E2 push edx
    W32(c.ebp + 0xCu, c.eax);  // 0017D2E3 mov [ebp+0x0C], eax
    Push(c, c.esi);  // 0017D2E6 push esi
    if (ua < ub) {  // 0017D2E7 jnb 0x0017D346
        c.ecx = c.ecx + c.edi;  // 0017D2E9 add ecx, edi
        Push(c, c.ecx);  // 0017D2EB push ecx
        Push(c, c.eax);  // 0017D2EC push eax
        Push(c, c.edi);  // 0017D2ED push edi
        CallAt(c, 0x0017BBB0, 0x0017D2F3);  // 0017D2EE call 0x0017BBB0
        c.eax = R32(c.esi + 0x8u);  // 0017D2F3 mov eax, [esi+0x08]
        c.edx = c.eax;  // 0017D2F6 mov edx, eax
        c.esp = c.esp + 0x14u;  // 0017D2F8 add esp, 0x14
        c.edx = c.edx - c.edi;  // 0017D2FB sub edx, edi
        c.ecx = c.ebp + 0x10u;  // 0017D2FD lea ecx, [ebp+0x10]
        Push(c, c.ecx);  // 0017D300 push ecx
        c.edx = uint32_t(int32_t(c.edx) >> 2u);  // 0017D301 sar edx, 0x02
        c.ebx = c.ebx - c.edx;  // 0017D304 sub ebx, edx
        Push(c, c.ebx);  // 0017D306 push ebx
        Push(c, c.eax);  // 0017D307 push eax
        c.ecx = c.esi;  // 0017D308 mov ecx, esi
        W32(c.ebp - 0x4u, 0x2u);  // 0017D30A mov dword ptr [ebp-0x04], 0x02
        CallAt(c, 0x0045E5D0, 0x0017D316);  // 0017D311 call 0x0045E5D0
        c.ebx = R32(c.esi + 0x8u);  // 0017D316 mov ebx, [esi+0x08]
        c.eax = R32(c.ebp + 0x8u);  // 0017D319 mov eax, [ebp+0x08]
        c.ebx = c.ebx + c.eax;  // 0017D31C add ebx, eax
        W32(c.esi + 0x8u, c.ebx);  // 0017D31E mov [esi+0x08], ebx
        c.ecx = c.ebp + 0x10u;  // 0017D321 lea ecx, [ebp+0x10]
        c.esi = c.ebx;  // 0017D324 mov esi, ebx
        Push(c, c.ecx);  // 0017D326 push ecx
        c.esi = c.esi - c.eax;  // 0017D327 sub esi, eax
        Push(c, c.esi);  // 0017D329 push esi
        Push(c, c.edi);  // 0017D32A push edi
        CallAt(c, 0x0017B630, 0x0017D330);  // 0017D32B call 0x0017B630
        c.esp = c.esp + 0xCu;  // 0017D330 add esp, 0x0C
        c.ecx = R32(c.ebp - 0xCu);  // 0017D333 mov ecx, [ebp-0x0C]
        W32(c.fs_base, c.ecx);  // 0017D336 mov fs:[0x00000000], ecx
        c.edi = Pop(c);  // 0017D33D pop edi
        c.esi = Pop(c);  // 0017D33E pop esi
        c.ebx = Pop(c);  // 0017D33F pop ebx
        c.esp = c.ebp;  // 0017D340 mov esp, ebp
        c.ebp = Pop(c);  // 0017D342 pop ebp
        return Ret(c, 0xC);  // 0017D343 ret 0x0C
    }
    Push(c, c.eax);  // 0017D346 push eax
    c.ebx = c.eax;  // 0017D347 mov ebx, eax
    c.ebx = c.ebx - c.ecx;  // 0017D349 sub ebx, ecx
    Push(c, c.eax);  // 0017D34B push eax
    Push(c, c.ebx);  // 0017D34C push ebx
    CallAt(c, 0x0017BBB0, 0x0017D352);  // 0017D34D call 0x0017BBB0
    W32(c.esi + 0x8u, c.eax);  // 0017D352 mov [esi+0x08], eax
    c.eax = R32(c.ebp + 0xCu);  // 0017D355 mov eax, [ebp+0x0C]
    Push(c, c.eax);  // 0017D358 push eax
    Push(c, c.ebx);  // 0017D359 push ebx
    Push(c, c.edi);  // 0017D35A push edi
    CallAt(c, 0x0017B650, 0x0017D360);  // 0017D35B call 0x0017B650
    c.edx = R32(c.ebp + 0x8u);  // 0017D360 mov edx, [ebp+0x08]
    c.ecx = c.ebp + 0x10u;  // 0017D363 lea ecx, [ebp+0x10]
    Push(c, c.ecx);  // 0017D366 push ecx
    c.edx = c.edx + c.edi;  // 0017D367 add edx, edi
    Push(c, c.edx);  // 0017D369 push edx
    Push(c, c.edi);  // 0017D36A push edi
    CallAt(c, 0x0017B630, 0x0017D370);  // 0017D36B call 0x0017B630
    c.esp = c.esp + 0x2Cu;  // 0017D370 add esp, 0x2C
loc_0017D373:
    c.ecx = R32(c.ebp - 0xCu);  // 0017D373 mov ecx, [ebp-0x0C]
    c.edi = Pop(c);  // 0017D376 pop edi
    c.esi = Pop(c);  // 0017D377 pop esi
    W32(c.fs_base, c.ecx);  // 0017D378 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0017D37F pop ebx
    c.esp = c.ebp;  // 0017D380 mov esp, ebp
    c.ebp = Pop(c);  // 0017D382 pop ebp
    return Ret(c, 0xC);  // 0017D383 ret 0x0C
}

// std_vector_InsertN4_3 (0017D390): as std_vector_InsertN4 for a third element type
void std_vector_InsertN4_3(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 0017D390 push ebp
    c.ebp = c.esp;  // 0017D391 mov ebp, esp
    Push(c, 0xFFFFFFFFu);  // 0017D393 push 0xFFFFFFFF
    Push(c, 0x36F590u);  // 0017D395 push 0x36F590
    c.eax = R32(c.fs_base);  // 0017D39A mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0017D3A0 push eax
    W32(c.fs_base, c.esp);  // 0017D3A1 mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 0017D3A8 sub esp, 0x0C
    c.eax = R32(c.ebp + 0x10u);  // 0017D3AB mov eax, [ebp+0x10]
    Push(c, c.ebx);  // 0017D3AE push ebx
    Push(c, c.esi);  // 0017D3AF push esi
    c.esi = c.ecx;  // 0017D3B0 mov esi, ecx
    c.edx = R32(c.esi + 0x4u);  // 0017D3B2 mov edx, [esi+0x04]
    ua = c.edx;
    c.ecx = R32(c.eax);  // 0017D3B7 mov ecx, [eax]
    Push(c, c.edi);  // 0017D3B9 push edi
    W32(c.ebp - 0x10u, c.esp);  // 0017D3BA mov [ebp-0x10], esp
    W32(c.ebp + 0x10u, c.ecx);  // 0017D3BD mov [ebp+0x10], ecx
    if (ua == 0) {  // 0017D3C0 jnz 0x0017D3C6
        c.eax = 0u;  // 0017D3C2 xor eax, eax
        goto loc_0017D3CE;  // 0017D3C4 jmp 0x0017D3CE
    }
    c.eax = R32(c.esi + 0xCu);  // 0017D3C6 mov eax, [esi+0x0C]
    c.eax = c.eax - c.edx;  // 0017D3C9 sub eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 0017D3CB sar eax, 0x02
loc_0017D3CE:
    c.ebx = R32(c.ebp + 0xCu);  // 0017D3CE mov ebx, [ebp+0x0C]
    if (c.ebx == 0) goto loc_0017D5C3;  // 0017D3D3 jz 0x0017D5C3
    if (c.edx == 0) {  // 0017D3DB jnz 0x0017D3E1
        c.ecx = 0u;  // 0017D3DD xor ecx, ecx
        goto loc_0017D3E9;  // 0017D3DF jmp 0x0017D3E9
    }
    c.ecx = R32(c.esi + 0x8u);  // 0017D3E1 mov ecx, [esi+0x08]
    c.ecx = c.ecx - c.edx;  // 0017D3E4 sub ecx, edx
    c.ecx = uint32_t(int32_t(c.ecx) >> 2u);  // 0017D3E6 sar ecx, 0x02
loc_0017D3E9:
    c.edi = 0x3FFFFFFFu;  // 0017D3E9 mov edi, 0x3FFFFFFF
    c.edi = c.edi - c.ecx;  // 0017D3EE sub edi, ecx
    if (c.edi < c.ebx) {  // 0017D3F2 jnb 0x0017D3FB
        c.ecx = c.esi;  // 0017D3F4 mov ecx, esi
        CallAt(c, 0x0045EB70, 0x0017D3FB);  // 0017D3F6 call 0x0045EB70
    }
    if (c.edx == 0) {  // 0017D3FD jnz 0x0017D403
        c.ecx = 0u;  // 0017D3FF xor ecx, ecx
        goto loc_0017D40B;  // 0017D401 jmp 0x0017D40B
    }
    c.ecx = R32(c.esi + 0x8u);  // 0017D403 mov ecx, [esi+0x08]
    c.ecx = c.ecx - c.edx;  // 0017D406 sub ecx, edx
    c.ecx = uint32_t(int32_t(c.ecx) >> 2u);  // 0017D408 sar ecx, 0x02
loc_0017D40B:
    c.ecx = c.ecx + c.ebx;  // 0017D40B add ecx, ebx
    if (c.eax >= c.ecx) goto loc_0017D516;  // 0017D40F jnb 0x0017D516
    c.ecx = c.eax;  // 0017D415 mov ecx, eax
    c.ecx = c.ecx >> 1u;  // 0017D417 shr ecx, 0x01
    c.edi = 0x3FFFFFFFu;  // 0017D419 mov edi, 0x3FFFFFFF
    c.edi = c.edi - c.ecx;  // 0017D41E sub edi, ecx
    if (c.edi < c.eax) {  // 0017D422 jnb 0x0017D428
        c.eax = 0u;  // 0017D424 xor eax, eax
        goto loc_0017D42A;  // 0017D426 jmp 0x0017D42A
    }
    c.eax = c.eax + c.ecx;  // 0017D428 add eax, ecx
loc_0017D42A:
    if (c.edx == 0) {  // 0017D42C jnz 0x0017D432
        c.ecx = 0u;  // 0017D42E xor ecx, ecx
        goto loc_0017D43A;  // 0017D430 jmp 0x0017D43A
    }
    c.ecx = R32(c.esi + 0x8u);  // 0017D432 mov ecx, [esi+0x08]
    c.ecx = c.ecx - c.edx;  // 0017D435 sub ecx, edx
    c.ecx = uint32_t(int32_t(c.ecx) >> 2u);  // 0017D437 sar ecx, 0x02
loc_0017D43A:
    c.ecx = c.ecx + c.ebx;  // 0017D43A add ecx, ebx
    if (c.eax >= c.ecx) goto loc_0017D452;  // 0017D43E jnb 0x0017D452
    if (c.edx == 0) {  // 0017D442 jnz 0x0017D448
        c.eax = 0u;  // 0017D444 xor eax, eax
        goto loc_0017D450;  // 0017D446 jmp 0x0017D450
    }
    c.eax = R32(c.esi + 0x8u);  // 0017D448 mov eax, [esi+0x08]
    c.eax = c.eax - c.edx;  // 0017D44B sub eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 0017D44D sar eax, 0x02
loc_0017D450:
    c.eax = c.eax + c.ebx;  // 0017D450 add eax, ebx
loc_0017D452:
    c.eax = c.eax << 2u;  // 0017D452 shl eax, 0x02
    Push(c, 0x4u);  // 0017D455 push 0x04
    Push(c, c.eax);  // 0017D457 push eax
    W32(c.ebp - 0x14u, c.eax);  // 0017D458 mov [ebp-0x14], eax
    CallAt(c, 0x002FB3D0, 0x0017D460);  // 0017D45B call 0x002FB3D0
    c.edx = R32(c.ebp + 0x8u);  // 0017D460 mov edx, [ebp+0x08]
    c.ecx = R32(c.ebp + 0x8u);  // 0017D463 mov ecx, [ebp+0x08]
    Push(c, c.edx);  // 0017D466 push edx
    c.edi = c.eax;  // 0017D467 mov edi, eax
    c.eax = R32(c.esi + 0x4u);  // 0017D469 mov eax, [esi+0x04]
    Push(c, c.esi);  // 0017D46C push esi
    Push(c, c.edi);  // 0017D46D push edi
    Push(c, c.ecx);  // 0017D46E push ecx
    Push(c, c.eax);  // 0017D46F push eax
    W32(c.ebp - 0x18u, c.edi);  // 0017D470 mov [ebp-0x18], edi
    W32(c.ebp - 0x4u, 0x0u);  // 0017D473 mov dword ptr [ebp-0x04], 0x00
    CallAt(c, 0x0017BBB0, 0x0017D47F);  // 0017D47A call 0x0017BBB0
    c.edx = R32(c.ebp + 0x8u);  // 0017D47F mov edx, [ebp+0x08]
    c.esp = c.esp + 0x1Cu;  // 0017D482 add esp, 0x1C
    Push(c, c.edx);  // 0017D485 push edx
    Push(c, c.esi);  // 0017D486 push esi
    c.ecx = c.ebp + 0x10u;  // 0017D487 lea ecx, [ebp+0x10]
    Push(c, c.ecx);  // 0017D48A push ecx
    Push(c, c.ebx);  // 0017D48B push ebx
    Push(c, c.eax);  // 0017D48C push eax
    W32(c.ebp + 0xCu, c.eax);  // 0017D48D mov [ebp+0x0C], eax
    CallAt(c, 0x0045D6E0, 0x0017D495);  // 0017D490 call 0x0045D6E0
    c.edx = R32(c.ebp + 0xCu);  // 0017D495 mov edx, [ebp+0x0C]
    c.ecx = R32(c.esi + 0x8u);  // 0017D498 mov ecx, [esi+0x08]
    c.esp = c.esp + 0x14u;  // 0017D49B add esp, 0x14
    c.eax = c.edx + c.ebx * 4;  // 0017D49E lea eax, [edx+ebx*4]
    c.edx = R32(c.ebp + 0x8u);  // 0017D4A1 mov edx, [ebp+0x08]
    Push(c, c.edx);  // 0017D4A4 push edx
    Push(c, c.esi);  // 0017D4A5 push esi
    Push(c, c.eax);  // 0017D4A6 push eax
    c.eax = R32(c.ebp + 0x8u);  // 0017D4A7 mov eax, [ebp+0x08]
    Push(c, c.ecx);  // 0017D4AA push ecx
    Push(c, c.eax);  // 0017D4AB push eax
    CallAt(c, 0x0017BBB0, 0x0017D4B1);  // 0017D4AC call 0x0017BBB0
    c.ecx = R32(c.esi + 0x4u);  // 0017D4B1 mov ecx, [esi+0x04]
    c.esp = c.esp + 0x14u;  // 0017D4B4 add esp, 0x14
    ua = c.ecx;
    W32(c.ebp - 0x4u, 0xFFFFFFFFu);  // 0017D4B9 mov dword ptr [ebp-0x04], 0xFFFFFFFF
    if (ua == 0) {  // 0017D4C0 jnz 0x0017D4C6
        c.eax = 0u;  // 0017D4C2 xor eax, eax
        goto loc_0017D4CE;  // 0017D4C4 jmp 0x0017D4CE
    }
    c.eax = R32(c.esi + 0x8u);  // 0017D4C6 mov eax, [esi+0x08]
    c.eax = c.eax - c.ecx;  // 0017D4C9 sub eax, ecx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 0017D4CB sar eax, 0x02
loc_0017D4CE:
    c.ebx = c.ebx + c.eax;  // 0017D4CE add ebx, eax
    if (c.ecx != 0) {  // 0017D4D2 jz 0x0017D4DD
        Push(c, c.ecx);  // 0017D4D4 push ecx
        CallAt(c, 0x002F5E10, 0x0017D4DA);  // 0017D4D5 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0017D4DA add esp, 0x04
    }
    c.ecx = R32(c.ebp - 0x14u);  // 0017D4DD mov ecx, [ebp-0x14]
    c.ecx = c.ecx + c.edi;  // 0017D4E0 add ecx, edi
    c.edx = c.edi + c.ebx * 4;  // 0017D4E2 lea edx, [edi+ebx*4]
    W32(c.esi + 0xCu, c.ecx);  // 0017D4E5 mov [esi+0x0C], ecx
    W32(c.esi + 0x8u, c.edx);  // 0017D4E8 mov [esi+0x08], edx
    W32(c.esi + 0x4u, c.edi);  // 0017D4EB mov [esi+0x04], edi
    c.ecx = R32(c.ebp - 0xCu);  // 0017D4EE mov ecx, [ebp-0x0C]
    W32(c.fs_base, c.ecx);  // 0017D4F1 mov fs:[0x00000000], ecx
    c.edi = Pop(c);  // 0017D4F8 pop edi
    c.esi = Pop(c);  // 0017D4F9 pop esi
    c.ebx = Pop(c);  // 0017D4FA pop ebx
    c.esp = c.ebp;  // 0017D4FB mov esp, ebp
    c.ebp = Pop(c);  // 0017D4FD pop ebp
    return Ret(c, 0xC);  // 0017D4FE ret 0x0C
loc_0017D516:
    c.eax = R32(c.esi + 0x8u);  // 0017D516 mov eax, [esi+0x08]
    c.edi = R32(c.ebp + 0x8u);  // 0017D519 mov edi, [ebp+0x08]
    c.ecx = c.eax;  // 0017D51C mov ecx, eax
    c.ecx = c.ecx - c.edi;  // 0017D51E sub ecx, edi
    c.ecx = uint32_t(int32_t(c.ecx) >> 2u);  // 0017D520 sar ecx, 0x02
    ua = c.ecx; ub = c.ebx;
    c.ecx = c.ebx * 4;  // 0017D525 lea ecx, [ebx*4]
    W32(c.ebp + 0x8u, c.ecx);  // 0017D52C mov [ebp+0x08], ecx
    c.edx = R32(c.ebp + 0x8u);  // 0017D52F mov edx, [ebp+0x08]
    Push(c, c.edx);  // 0017D532 push edx
    W32(c.ebp + 0xCu, c.eax);  // 0017D533 mov [ebp+0x0C], eax
    Push(c, c.esi);  // 0017D536 push esi
    if (ua < ub) {  // 0017D537 jnb 0x0017D596
        c.ecx = c.ecx + c.edi;  // 0017D539 add ecx, edi
        Push(c, c.ecx);  // 0017D53B push ecx
        Push(c, c.eax);  // 0017D53C push eax
        Push(c, c.edi);  // 0017D53D push edi
        CallAt(c, 0x0017BBB0, 0x0017D543);  // 0017D53E call 0x0017BBB0
        c.eax = R32(c.esi + 0x8u);  // 0017D543 mov eax, [esi+0x08]
        c.edx = c.eax;  // 0017D546 mov edx, eax
        c.esp = c.esp + 0x14u;  // 0017D548 add esp, 0x14
        c.edx = c.edx - c.edi;  // 0017D54B sub edx, edi
        c.ecx = c.ebp + 0x10u;  // 0017D54D lea ecx, [ebp+0x10]
        Push(c, c.ecx);  // 0017D550 push ecx
        c.edx = uint32_t(int32_t(c.edx) >> 2u);  // 0017D551 sar edx, 0x02
        c.ebx = c.ebx - c.edx;  // 0017D554 sub ebx, edx
        Push(c, c.ebx);  // 0017D556 push ebx
        Push(c, c.eax);  // 0017D557 push eax
        c.ecx = c.esi;  // 0017D558 mov ecx, esi
        W32(c.ebp - 0x4u, 0x2u);  // 0017D55A mov dword ptr [ebp-0x04], 0x02
        CallAt(c, 0x0045E5D0, 0x0017D566);  // 0017D561 call 0x0045E5D0
        c.ebx = R32(c.esi + 0x8u);  // 0017D566 mov ebx, [esi+0x08]
        c.eax = R32(c.ebp + 0x8u);  // 0017D569 mov eax, [ebp+0x08]
        c.ebx = c.ebx + c.eax;  // 0017D56C add ebx, eax
        W32(c.esi + 0x8u, c.ebx);  // 0017D56E mov [esi+0x08], ebx
        c.ecx = c.ebp + 0x10u;  // 0017D571 lea ecx, [ebp+0x10]
        c.esi = c.ebx;  // 0017D574 mov esi, ebx
        Push(c, c.ecx);  // 0017D576 push ecx
        c.esi = c.esi - c.eax;  // 0017D577 sub esi, eax
        Push(c, c.esi);  // 0017D579 push esi
        Push(c, c.edi);  // 0017D57A push edi
        CallAt(c, 0x0017B630, 0x0017D580);  // 0017D57B call 0x0017B630
        c.esp = c.esp + 0xCu;  // 0017D580 add esp, 0x0C
        c.ecx = R32(c.ebp - 0xCu);  // 0017D583 mov ecx, [ebp-0x0C]
        W32(c.fs_base, c.ecx);  // 0017D586 mov fs:[0x00000000], ecx
        c.edi = Pop(c);  // 0017D58D pop edi
        c.esi = Pop(c);  // 0017D58E pop esi
        c.ebx = Pop(c);  // 0017D58F pop ebx
        c.esp = c.ebp;  // 0017D590 mov esp, ebp
        c.ebp = Pop(c);  // 0017D592 pop ebp
        return Ret(c, 0xC);  // 0017D593 ret 0x0C
    }
    Push(c, c.eax);  // 0017D596 push eax
    c.ebx = c.eax;  // 0017D597 mov ebx, eax
    c.ebx = c.ebx - c.ecx;  // 0017D599 sub ebx, ecx
    Push(c, c.eax);  // 0017D59B push eax
    Push(c, c.ebx);  // 0017D59C push ebx
    CallAt(c, 0x0017BBB0, 0x0017D5A2);  // 0017D59D call 0x0017BBB0
    W32(c.esi + 0x8u, c.eax);  // 0017D5A2 mov [esi+0x08], eax
    c.eax = R32(c.ebp + 0xCu);  // 0017D5A5 mov eax, [ebp+0x0C]
    Push(c, c.eax);  // 0017D5A8 push eax
    Push(c, c.ebx);  // 0017D5A9 push ebx
    Push(c, c.edi);  // 0017D5AA push edi
    CallAt(c, 0x0017B650, 0x0017D5B0);  // 0017D5AB call 0x0017B650
    c.edx = R32(c.ebp + 0x8u);  // 0017D5B0 mov edx, [ebp+0x08]
    c.ecx = c.ebp + 0x10u;  // 0017D5B3 lea ecx, [ebp+0x10]
    Push(c, c.ecx);  // 0017D5B6 push ecx
    c.edx = c.edx + c.edi;  // 0017D5B7 add edx, edi
    Push(c, c.edx);  // 0017D5B9 push edx
    Push(c, c.edi);  // 0017D5BA push edi
    CallAt(c, 0x0017B630, 0x0017D5C0);  // 0017D5BB call 0x0017B630
    c.esp = c.esp + 0x2Cu;  // 0017D5C0 add esp, 0x2C
loc_0017D5C3:
    c.ecx = R32(c.ebp - 0xCu);  // 0017D5C3 mov ecx, [ebp-0x0C]
    c.edi = Pop(c);  // 0017D5C6 pop edi
    c.esi = Pop(c);  // 0017D5C7 pop esi
    W32(c.fs_base, c.ecx);  // 0017D5C8 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0017D5CF pop ebx
    c.esp = c.ebp;  // 0017D5D0 mov esp, ebp
    c.ebp = Pop(c);  // 0017D5D2 pop ebp
    return Ret(c, 0xC);  // 0017D5D3 ret 0x0C
}

// std_list_IncSize (0017D5E0): (ecx list, n): grows the list size by n; throws std::length_error "list<T> too long" when it would pass 0x5D1745D
void std_list_IncSize(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 0017D5E0 mov eax, fs:[0x00000000]
    c.edx = R32(c.esp + 0x4u);  // 0017D5E6 mov edx, [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 0017D5EA push 0xFFFFFFFF
    Push(c, 0x36F5C8u);  // 0017D5EC push 0x36F5C8
    Push(c, c.eax);  // 0017D5F1 push eax
    W32(c.fs_base, c.esp);  // 0017D5F2 mov fs:[0x00000000], esp
    c.eax = R32(c.ecx + 0x8u);  // 0017D5F9 mov eax, [ecx+0x08]
    c.esp = c.esp - 0x44u;  // 0017D5FC sub esp, 0x44
    Push(c, c.esi);  // 0017D5FF push esi
    c.esi = 0x5D1745Du;  // 0017D600 mov esi, 0x5D1745D
    c.esi = c.esi - c.eax;  // 0017D605 sub esi, eax
    ua = c.esi; ub = c.edx;
    c.esi = Pop(c);  // 0017D609 pop esi
    if (ua < ub) {  // 0017D60A jnb 0x0017D65D
        Push(c, 0x10u);  // 0017D60C push 0x10
        Push(c, 0x831848u);  // 0017D60E push 0x831848
        c.ecx = c.esp + 0x8u;  // 0017D613 lea ecx, [esp+0x08]
        W32(c.esp + 0x20u, 0xFu);  // 0017D617 mov dword ptr [esp+0x20], 0x0F
        W32(c.esp + 0x1Cu, 0x0u);  // 0017D61F mov dword ptr [esp+0x1C], 0x00
        W8(c.esp + 0xCu, uint8_t(0x0u));  // 0017D627 mov byte ptr [esp+0x0C], 0x00
        CallAt(c, 0x00015920, 0x0017D631);  // 0017D62C call 0x00015920
        c.eax = c.esp;  // 0017D631 lea eax, [esp]
        Push(c, c.eax);  // 0017D634 push eax
        c.ecx = c.esp + 0x20u;  // 0017D635 lea ecx, [esp+0x20]
        W32(c.esp + 0x50u, 0x0u);  // 0017D639 mov dword ptr [esp+0x50], 0x00
        CallAt(c, 0x00013D90, 0x0017D646);  // 0017D641 call 0x00013D90
        Push(c, 0x895AF4u);  // 0017D646 push 0x895AF4
        c.ecx = c.esp + 0x20u;  // 0017D64B lea ecx, [esp+0x20]
        Push(c, c.ecx);  // 0017D64F push ecx
        W32(c.esp + 0x24u, 0x7F7784u);  // 0017D650 mov dword ptr [esp+0x24], 0x7F7784
        CallAt(c, 0x001F2302, 0x0017D65D);  // 0017D658 call 0x001F2302
    }
    c.eax = c.eax + c.edx;  // 0017D65D add eax, edx
    W32(c.ecx + 0x8u, c.eax);  // 0017D65F mov [ecx+0x08], eax
    c.ecx = R32(c.esp + 0x44u);  // 0017D662 mov ecx, [esp+0x44]
    W32(c.fs_base, c.ecx);  // 0017D666 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x50u;  // 0017D66D add esp, 0x50
    return Ret(c, 0x4);  // 0017D670 ret 0x04
}

// std_vector_InsertN4_4 (0017D680): as std_vector_InsertN4 for a fourth element type
void std_vector_InsertN4_4(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 0017D680 push ebp
    c.ebp = c.esp;  // 0017D681 mov ebp, esp
    Push(c, 0xFFFFFFFFu);  // 0017D683 push 0xFFFFFFFF
    Push(c, 0x36F5A0u);  // 0017D685 push 0x36F5A0
    c.eax = R32(c.fs_base);  // 0017D68A mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0017D690 push eax
    W32(c.fs_base, c.esp);  // 0017D691 mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 0017D698 sub esp, 0x0C
    c.eax = R32(c.ebp + 0x10u);  // 0017D69B mov eax, [ebp+0x10]
    Push(c, c.ebx);  // 0017D69E push ebx
    Push(c, c.esi);  // 0017D69F push esi
    c.esi = c.ecx;  // 0017D6A0 mov esi, ecx
    c.edx = R32(c.esi + 0x4u);  // 0017D6A2 mov edx, [esi+0x04]
    ua = c.edx;
    c.ecx = R32(c.eax);  // 0017D6A7 mov ecx, [eax]
    Push(c, c.edi);  // 0017D6A9 push edi
    W32(c.ebp - 0x10u, c.esp);  // 0017D6AA mov [ebp-0x10], esp
    W32(c.ebp + 0x10u, c.ecx);  // 0017D6AD mov [ebp+0x10], ecx
    if (ua == 0) {  // 0017D6B0 jnz 0x0017D6B6
        c.eax = 0u;  // 0017D6B2 xor eax, eax
        goto loc_0017D6BE;  // 0017D6B4 jmp 0x0017D6BE
    }
    c.eax = R32(c.esi + 0xCu);  // 0017D6B6 mov eax, [esi+0x0C]
    c.eax = c.eax - c.edx;  // 0017D6B9 sub eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 0017D6BB sar eax, 0x02
loc_0017D6BE:
    c.ebx = R32(c.ebp + 0xCu);  // 0017D6BE mov ebx, [ebp+0x0C]
    if (c.ebx == 0) goto loc_0017D8B3;  // 0017D6C3 jz 0x0017D8B3
    if (c.edx == 0) {  // 0017D6CB jnz 0x0017D6D1
        c.ecx = 0u;  // 0017D6CD xor ecx, ecx
        goto loc_0017D6D9;  // 0017D6CF jmp 0x0017D6D9
    }
    c.ecx = R32(c.esi + 0x8u);  // 0017D6D1 mov ecx, [esi+0x08]
    c.ecx = c.ecx - c.edx;  // 0017D6D4 sub ecx, edx
    c.ecx = uint32_t(int32_t(c.ecx) >> 2u);  // 0017D6D6 sar ecx, 0x02
loc_0017D6D9:
    c.edi = 0x3FFFFFFFu;  // 0017D6D9 mov edi, 0x3FFFFFFF
    c.edi = c.edi - c.ecx;  // 0017D6DE sub edi, ecx
    if (c.edi < c.ebx) {  // 0017D6E2 jnb 0x0017D6EB
        c.ecx = c.esi;  // 0017D6E4 mov ecx, esi
        CallAt(c, 0x0045EB70, 0x0017D6EB);  // 0017D6E6 call 0x0045EB70
    }
    if (c.edx == 0) {  // 0017D6ED jnz 0x0017D6F3
        c.ecx = 0u;  // 0017D6EF xor ecx, ecx
        goto loc_0017D6FB;  // 0017D6F1 jmp 0x0017D6FB
    }
    c.ecx = R32(c.esi + 0x8u);  // 0017D6F3 mov ecx, [esi+0x08]
    c.ecx = c.ecx - c.edx;  // 0017D6F6 sub ecx, edx
    c.ecx = uint32_t(int32_t(c.ecx) >> 2u);  // 0017D6F8 sar ecx, 0x02
loc_0017D6FB:
    c.ecx = c.ecx + c.ebx;  // 0017D6FB add ecx, ebx
    if (c.eax >= c.ecx) goto loc_0017D806;  // 0017D6FF jnb 0x0017D806
    c.ecx = c.eax;  // 0017D705 mov ecx, eax
    c.ecx = c.ecx >> 1u;  // 0017D707 shr ecx, 0x01
    c.edi = 0x3FFFFFFFu;  // 0017D709 mov edi, 0x3FFFFFFF
    c.edi = c.edi - c.ecx;  // 0017D70E sub edi, ecx
    if (c.edi < c.eax) {  // 0017D712 jnb 0x0017D718
        c.eax = 0u;  // 0017D714 xor eax, eax
        goto loc_0017D71A;  // 0017D716 jmp 0x0017D71A
    }
    c.eax = c.eax + c.ecx;  // 0017D718 add eax, ecx
loc_0017D71A:
    if (c.edx == 0) {  // 0017D71C jnz 0x0017D722
        c.ecx = 0u;  // 0017D71E xor ecx, ecx
        goto loc_0017D72A;  // 0017D720 jmp 0x0017D72A
    }
    c.ecx = R32(c.esi + 0x8u);  // 0017D722 mov ecx, [esi+0x08]
    c.ecx = c.ecx - c.edx;  // 0017D725 sub ecx, edx
    c.ecx = uint32_t(int32_t(c.ecx) >> 2u);  // 0017D727 sar ecx, 0x02
loc_0017D72A:
    c.ecx = c.ecx + c.ebx;  // 0017D72A add ecx, ebx
    if (c.eax >= c.ecx) goto loc_0017D742;  // 0017D72E jnb 0x0017D742
    if (c.edx == 0) {  // 0017D732 jnz 0x0017D738
        c.eax = 0u;  // 0017D734 xor eax, eax
        goto loc_0017D740;  // 0017D736 jmp 0x0017D740
    }
    c.eax = R32(c.esi + 0x8u);  // 0017D738 mov eax, [esi+0x08]
    c.eax = c.eax - c.edx;  // 0017D73B sub eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 0017D73D sar eax, 0x02
loc_0017D740:
    c.eax = c.eax + c.ebx;  // 0017D740 add eax, ebx
loc_0017D742:
    c.eax = c.eax << 2u;  // 0017D742 shl eax, 0x02
    Push(c, 0x4u);  // 0017D745 push 0x04
    Push(c, c.eax);  // 0017D747 push eax
    W32(c.ebp - 0x14u, c.eax);  // 0017D748 mov [ebp-0x14], eax
    CallAt(c, 0x002FB3D0, 0x0017D750);  // 0017D74B call 0x002FB3D0
    c.edx = R32(c.ebp + 0x8u);  // 0017D750 mov edx, [ebp+0x08]
    c.ecx = R32(c.ebp + 0x8u);  // 0017D753 mov ecx, [ebp+0x08]
    Push(c, c.edx);  // 0017D756 push edx
    c.edi = c.eax;  // 0017D757 mov edi, eax
    c.eax = R32(c.esi + 0x4u);  // 0017D759 mov eax, [esi+0x04]
    Push(c, c.esi);  // 0017D75C push esi
    Push(c, c.edi);  // 0017D75D push edi
    Push(c, c.ecx);  // 0017D75E push ecx
    Push(c, c.eax);  // 0017D75F push eax
    W32(c.ebp - 0x18u, c.edi);  // 0017D760 mov [ebp-0x18], edi
    W32(c.ebp - 0x4u, 0x0u);  // 0017D763 mov dword ptr [ebp-0x04], 0x00
    CallAt(c, 0x0017BBB0, 0x0017D76F);  // 0017D76A call 0x0017BBB0
    c.edx = R32(c.ebp + 0x8u);  // 0017D76F mov edx, [ebp+0x08]
    c.esp = c.esp + 0x1Cu;  // 0017D772 add esp, 0x1C
    Push(c, c.edx);  // 0017D775 push edx
    Push(c, c.esi);  // 0017D776 push esi
    c.ecx = c.ebp + 0x10u;  // 0017D777 lea ecx, [ebp+0x10]
    Push(c, c.ecx);  // 0017D77A push ecx
    Push(c, c.ebx);  // 0017D77B push ebx
    Push(c, c.eax);  // 0017D77C push eax
    W32(c.ebp + 0xCu, c.eax);  // 0017D77D mov [ebp+0x0C], eax
    CallAt(c, 0x0045D6E0, 0x0017D785);  // 0017D780 call 0x0045D6E0
    c.edx = R32(c.ebp + 0xCu);  // 0017D785 mov edx, [ebp+0x0C]
    c.ecx = R32(c.esi + 0x8u);  // 0017D788 mov ecx, [esi+0x08]
    c.esp = c.esp + 0x14u;  // 0017D78B add esp, 0x14
    c.eax = c.edx + c.ebx * 4;  // 0017D78E lea eax, [edx+ebx*4]
    c.edx = R32(c.ebp + 0x8u);  // 0017D791 mov edx, [ebp+0x08]
    Push(c, c.edx);  // 0017D794 push edx
    Push(c, c.esi);  // 0017D795 push esi
    Push(c, c.eax);  // 0017D796 push eax
    c.eax = R32(c.ebp + 0x8u);  // 0017D797 mov eax, [ebp+0x08]
    Push(c, c.ecx);  // 0017D79A push ecx
    Push(c, c.eax);  // 0017D79B push eax
    CallAt(c, 0x0017BBB0, 0x0017D7A1);  // 0017D79C call 0x0017BBB0
    c.ecx = R32(c.esi + 0x4u);  // 0017D7A1 mov ecx, [esi+0x04]
    c.esp = c.esp + 0x14u;  // 0017D7A4 add esp, 0x14
    ua = c.ecx;
    W32(c.ebp - 0x4u, 0xFFFFFFFFu);  // 0017D7A9 mov dword ptr [ebp-0x04], 0xFFFFFFFF
    if (ua == 0) {  // 0017D7B0 jnz 0x0017D7B6
        c.eax = 0u;  // 0017D7B2 xor eax, eax
        goto loc_0017D7BE;  // 0017D7B4 jmp 0x0017D7BE
    }
    c.eax = R32(c.esi + 0x8u);  // 0017D7B6 mov eax, [esi+0x08]
    c.eax = c.eax - c.ecx;  // 0017D7B9 sub eax, ecx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 0017D7BB sar eax, 0x02
loc_0017D7BE:
    c.ebx = c.ebx + c.eax;  // 0017D7BE add ebx, eax
    if (c.ecx != 0) {  // 0017D7C2 jz 0x0017D7CD
        Push(c, c.ecx);  // 0017D7C4 push ecx
        CallAt(c, 0x002F5E10, 0x0017D7CA);  // 0017D7C5 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0017D7CA add esp, 0x04
    }
    c.ecx = R32(c.ebp - 0x14u);  // 0017D7CD mov ecx, [ebp-0x14]
    c.ecx = c.ecx + c.edi;  // 0017D7D0 add ecx, edi
    c.edx = c.edi + c.ebx * 4;  // 0017D7D2 lea edx, [edi+ebx*4]
    W32(c.esi + 0xCu, c.ecx);  // 0017D7D5 mov [esi+0x0C], ecx
    W32(c.esi + 0x8u, c.edx);  // 0017D7D8 mov [esi+0x08], edx
    W32(c.esi + 0x4u, c.edi);  // 0017D7DB mov [esi+0x04], edi
    c.ecx = R32(c.ebp - 0xCu);  // 0017D7DE mov ecx, [ebp-0x0C]
    W32(c.fs_base, c.ecx);  // 0017D7E1 mov fs:[0x00000000], ecx
    c.edi = Pop(c);  // 0017D7E8 pop edi
    c.esi = Pop(c);  // 0017D7E9 pop esi
    c.ebx = Pop(c);  // 0017D7EA pop ebx
    c.esp = c.ebp;  // 0017D7EB mov esp, ebp
    c.ebp = Pop(c);  // 0017D7ED pop ebp
    return Ret(c, 0xC);  // 0017D7EE ret 0x0C
loc_0017D806:
    c.eax = R32(c.esi + 0x8u);  // 0017D806 mov eax, [esi+0x08]
    c.edi = R32(c.ebp + 0x8u);  // 0017D809 mov edi, [ebp+0x08]
    c.ecx = c.eax;  // 0017D80C mov ecx, eax
    c.ecx = c.ecx - c.edi;  // 0017D80E sub ecx, edi
    c.ecx = uint32_t(int32_t(c.ecx) >> 2u);  // 0017D810 sar ecx, 0x02
    ua = c.ecx; ub = c.ebx;
    c.ecx = c.ebx * 4;  // 0017D815 lea ecx, [ebx*4]
    W32(c.ebp + 0x8u, c.ecx);  // 0017D81C mov [ebp+0x08], ecx
    c.edx = R32(c.ebp + 0x8u);  // 0017D81F mov edx, [ebp+0x08]
    Push(c, c.edx);  // 0017D822 push edx
    W32(c.ebp + 0xCu, c.eax);  // 0017D823 mov [ebp+0x0C], eax
    Push(c, c.esi);  // 0017D826 push esi
    if (ua < ub) {  // 0017D827 jnb 0x0017D886
        c.ecx = c.ecx + c.edi;  // 0017D829 add ecx, edi
        Push(c, c.ecx);  // 0017D82B push ecx
        Push(c, c.eax);  // 0017D82C push eax
        Push(c, c.edi);  // 0017D82D push edi
        CallAt(c, 0x0017BBB0, 0x0017D833);  // 0017D82E call 0x0017BBB0
        c.eax = R32(c.esi + 0x8u);  // 0017D833 mov eax, [esi+0x08]
        c.edx = c.eax;  // 0017D836 mov edx, eax
        c.esp = c.esp + 0x14u;  // 0017D838 add esp, 0x14
        c.edx = c.edx - c.edi;  // 0017D83B sub edx, edi
        c.ecx = c.ebp + 0x10u;  // 0017D83D lea ecx, [ebp+0x10]
        Push(c, c.ecx);  // 0017D840 push ecx
        c.edx = uint32_t(int32_t(c.edx) >> 2u);  // 0017D841 sar edx, 0x02
        c.ebx = c.ebx - c.edx;  // 0017D844 sub ebx, edx
        Push(c, c.ebx);  // 0017D846 push ebx
        Push(c, c.eax);  // 0017D847 push eax
        c.ecx = c.esi;  // 0017D848 mov ecx, esi
        W32(c.ebp - 0x4u, 0x2u);  // 0017D84A mov dword ptr [ebp-0x04], 0x02
        CallAt(c, 0x0045E5D0, 0x0017D856);  // 0017D851 call 0x0045E5D0
        c.ebx = R32(c.esi + 0x8u);  // 0017D856 mov ebx, [esi+0x08]
        c.eax = R32(c.ebp + 0x8u);  // 0017D859 mov eax, [ebp+0x08]
        c.ebx = c.ebx + c.eax;  // 0017D85C add ebx, eax
        W32(c.esi + 0x8u, c.ebx);  // 0017D85E mov [esi+0x08], ebx
        c.ecx = c.ebp + 0x10u;  // 0017D861 lea ecx, [ebp+0x10]
        c.esi = c.ebx;  // 0017D864 mov esi, ebx
        Push(c, c.ecx);  // 0017D866 push ecx
        c.esi = c.esi - c.eax;  // 0017D867 sub esi, eax
        Push(c, c.esi);  // 0017D869 push esi
        Push(c, c.edi);  // 0017D86A push edi
        CallAt(c, 0x0017B630, 0x0017D870);  // 0017D86B call 0x0017B630
        c.esp = c.esp + 0xCu;  // 0017D870 add esp, 0x0C
        c.ecx = R32(c.ebp - 0xCu);  // 0017D873 mov ecx, [ebp-0x0C]
        W32(c.fs_base, c.ecx);  // 0017D876 mov fs:[0x00000000], ecx
        c.edi = Pop(c);  // 0017D87D pop edi
        c.esi = Pop(c);  // 0017D87E pop esi
        c.ebx = Pop(c);  // 0017D87F pop ebx
        c.esp = c.ebp;  // 0017D880 mov esp, ebp
        c.ebp = Pop(c);  // 0017D882 pop ebp
        return Ret(c, 0xC);  // 0017D883 ret 0x0C
    }
    Push(c, c.eax);  // 0017D886 push eax
    c.ebx = c.eax;  // 0017D887 mov ebx, eax
    c.ebx = c.ebx - c.ecx;  // 0017D889 sub ebx, ecx
    Push(c, c.eax);  // 0017D88B push eax
    Push(c, c.ebx);  // 0017D88C push ebx
    CallAt(c, 0x0017BBB0, 0x0017D892);  // 0017D88D call 0x0017BBB0
    W32(c.esi + 0x8u, c.eax);  // 0017D892 mov [esi+0x08], eax
    c.eax = R32(c.ebp + 0xCu);  // 0017D895 mov eax, [ebp+0x0C]
    Push(c, c.eax);  // 0017D898 push eax
    Push(c, c.ebx);  // 0017D899 push ebx
    Push(c, c.edi);  // 0017D89A push edi
    CallAt(c, 0x0017B650, 0x0017D8A0);  // 0017D89B call 0x0017B650
    c.edx = R32(c.ebp + 0x8u);  // 0017D8A0 mov edx, [ebp+0x08]
    c.ecx = c.ebp + 0x10u;  // 0017D8A3 lea ecx, [ebp+0x10]
    Push(c, c.ecx);  // 0017D8A6 push ecx
    c.edx = c.edx + c.edi;  // 0017D8A7 add edx, edi
    Push(c, c.edx);  // 0017D8A9 push edx
    Push(c, c.edi);  // 0017D8AA push edi
    CallAt(c, 0x0017B630, 0x0017D8B0);  // 0017D8AB call 0x0017B630
    c.esp = c.esp + 0x2Cu;  // 0017D8B0 add esp, 0x2C
loc_0017D8B3:
    c.ecx = R32(c.ebp - 0xCu);  // 0017D8B3 mov ecx, [ebp-0x0C]
    c.edi = Pop(c);  // 0017D8B6 pop edi
    c.esi = Pop(c);  // 0017D8B7 pop esi
    W32(c.fs_base, c.ecx);  // 0017D8B8 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0017D8BF pop ebx
    c.esp = c.ebp;  // 0017D8C0 mov esp, ebp
    c.ebp = Pop(c);  // 0017D8C2 pop ebp
    return Ret(c, 0xC);  // 0017D8C3 ret 0x0C
}

// std_list_IncSize_2 (0017D8D0): as std_list_IncSize for a second list type
void std_list_IncSize_2(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 0017D8D0 mov eax, fs:[0x00000000]
    c.edx = R32(c.esp + 0x4u);  // 0017D8D6 mov edx, [esp+0x04]
    Push(c, 0xFFFFFFFFu);  // 0017D8DA push 0xFFFFFFFF
    Push(c, 0x36F5C8u);  // 0017D8DC push 0x36F5C8
    Push(c, c.eax);  // 0017D8E1 push eax
    W32(c.fs_base, c.esp);  // 0017D8E2 mov fs:[0x00000000], esp
    c.eax = R32(c.ecx + 0x8u);  // 0017D8E9 mov eax, [ecx+0x08]
    c.esp = c.esp - 0x44u;  // 0017D8EC sub esp, 0x44
    Push(c, c.esi);  // 0017D8EF push esi
    c.esi = 0xFFFFFFFu;  // 0017D8F0 mov esi, 0xFFFFFFF
    c.esi = c.esi - c.eax;  // 0017D8F5 sub esi, eax
    ua = c.esi; ub = c.edx;
    c.esi = Pop(c);  // 0017D8F9 pop esi
    if (ua < ub) {  // 0017D8FA jnb 0x0017D94D
        Push(c, 0x10u);  // 0017D8FC push 0x10
        Push(c, 0x831848u);  // 0017D8FE push 0x831848
        c.ecx = c.esp + 0x8u;  // 0017D903 lea ecx, [esp+0x08]
        W32(c.esp + 0x20u, 0xFu);  // 0017D907 mov dword ptr [esp+0x20], 0x0F
        W32(c.esp + 0x1Cu, 0x0u);  // 0017D90F mov dword ptr [esp+0x1C], 0x00
        W8(c.esp + 0xCu, uint8_t(0x0u));  // 0017D917 mov byte ptr [esp+0x0C], 0x00
        CallAt(c, 0x00015920, 0x0017D921);  // 0017D91C call 0x00015920
        c.eax = c.esp;  // 0017D921 lea eax, [esp]
        Push(c, c.eax);  // 0017D924 push eax
        c.ecx = c.esp + 0x20u;  // 0017D925 lea ecx, [esp+0x20]
        W32(c.esp + 0x50u, 0x0u);  // 0017D929 mov dword ptr [esp+0x50], 0x00
        CallAt(c, 0x00013D90, 0x0017D936);  // 0017D931 call 0x00013D90
        Push(c, 0x895AF4u);  // 0017D936 push 0x895AF4
        c.ecx = c.esp + 0x20u;  // 0017D93B lea ecx, [esp+0x20]
        Push(c, c.ecx);  // 0017D93F push ecx
        W32(c.esp + 0x24u, 0x7F7784u);  // 0017D940 mov dword ptr [esp+0x24], 0x7F7784
        CallAt(c, 0x001F2302, 0x0017D94D);  // 0017D948 call 0x001F2302
    }
    c.eax = c.eax + c.edx;  // 0017D94D add eax, edx
    W32(c.ecx + 0x8u, c.eax);  // 0017D94F mov [ecx+0x08], eax
    c.ecx = R32(c.esp + 0x44u);  // 0017D952 mov ecx, [esp+0x44]
    W32(c.fs_base, c.ecx);  // 0017D956 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x50u;  // 0017D95D add esp, 0x50
    return Ret(c, 0x4);  // 0017D960 ret 0x04
}

// std_vector_InsertN4_5 (0017D970): as std_vector_InsertN4 for a fifth element type
void std_vector_InsertN4_5(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 0017D970 push ebp
    c.ebp = c.esp;  // 0017D971 mov ebp, esp
    Push(c, 0xFFFFFFFFu);  // 0017D973 push 0xFFFFFFFF
    Push(c, 0x36F5B0u);  // 0017D975 push 0x36F5B0
    c.eax = R32(c.fs_base);  // 0017D97A mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0017D980 push eax
    W32(c.fs_base, c.esp);  // 0017D981 mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 0017D988 sub esp, 0x0C
    c.eax = R32(c.ebp + 0x10u);  // 0017D98B mov eax, [ebp+0x10]
    Push(c, c.ebx);  // 0017D98E push ebx
    Push(c, c.esi);  // 0017D98F push esi
    c.esi = c.ecx;  // 0017D990 mov esi, ecx
    c.edx = R32(c.esi + 0x4u);  // 0017D992 mov edx, [esi+0x04]
    ua = c.edx;
    c.ecx = R32(c.eax);  // 0017D997 mov ecx, [eax]
    Push(c, c.edi);  // 0017D999 push edi
    W32(c.ebp - 0x10u, c.esp);  // 0017D99A mov [ebp-0x10], esp
    W32(c.ebp + 0x10u, c.ecx);  // 0017D99D mov [ebp+0x10], ecx
    if (ua == 0) {  // 0017D9A0 jnz 0x0017D9A6
        c.eax = 0u;  // 0017D9A2 xor eax, eax
        goto loc_0017D9AE;  // 0017D9A4 jmp 0x0017D9AE
    }
    c.eax = R32(c.esi + 0xCu);  // 0017D9A6 mov eax, [esi+0x0C]
    c.eax = c.eax - c.edx;  // 0017D9A9 sub eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 0017D9AB sar eax, 0x02
loc_0017D9AE:
    c.ebx = R32(c.ebp + 0xCu);  // 0017D9AE mov ebx, [ebp+0x0C]
    if (c.ebx == 0) goto loc_0017DBA3;  // 0017D9B3 jz 0x0017DBA3
    if (c.edx == 0) {  // 0017D9BB jnz 0x0017D9C1
        c.ecx = 0u;  // 0017D9BD xor ecx, ecx
        goto loc_0017D9C9;  // 0017D9BF jmp 0x0017D9C9
    }
    c.ecx = R32(c.esi + 0x8u);  // 0017D9C1 mov ecx, [esi+0x08]
    c.ecx = c.ecx - c.edx;  // 0017D9C4 sub ecx, edx
    c.ecx = uint32_t(int32_t(c.ecx) >> 2u);  // 0017D9C6 sar ecx, 0x02
loc_0017D9C9:
    c.edi = 0x3FFFFFFFu;  // 0017D9C9 mov edi, 0x3FFFFFFF
    c.edi = c.edi - c.ecx;  // 0017D9CE sub edi, ecx
    if (c.edi < c.ebx) {  // 0017D9D2 jnb 0x0017D9DB
        c.ecx = c.esi;  // 0017D9D4 mov ecx, esi
        CallAt(c, 0x0017CE30, 0x0017D9DB);  // 0017D9D6 call 0x0017CE30
    }
    if (c.edx == 0) {  // 0017D9DD jnz 0x0017D9E3
        c.ecx = 0u;  // 0017D9DF xor ecx, ecx
        goto loc_0017D9EB;  // 0017D9E1 jmp 0x0017D9EB
    }
    c.ecx = R32(c.esi + 0x8u);  // 0017D9E3 mov ecx, [esi+0x08]
    c.ecx = c.ecx - c.edx;  // 0017D9E6 sub ecx, edx
    c.ecx = uint32_t(int32_t(c.ecx) >> 2u);  // 0017D9E8 sar ecx, 0x02
loc_0017D9EB:
    c.ecx = c.ecx + c.ebx;  // 0017D9EB add ecx, ebx
    if (c.eax >= c.ecx) goto loc_0017DAF6;  // 0017D9EF jnb 0x0017DAF6
    c.ecx = c.eax;  // 0017D9F5 mov ecx, eax
    c.ecx = c.ecx >> 1u;  // 0017D9F7 shr ecx, 0x01
    c.edi = 0x3FFFFFFFu;  // 0017D9F9 mov edi, 0x3FFFFFFF
    c.edi = c.edi - c.ecx;  // 0017D9FE sub edi, ecx
    if (c.edi < c.eax) {  // 0017DA02 jnb 0x0017DA08
        c.eax = 0u;  // 0017DA04 xor eax, eax
        goto loc_0017DA0A;  // 0017DA06 jmp 0x0017DA0A
    }
    c.eax = c.eax + c.ecx;  // 0017DA08 add eax, ecx
loc_0017DA0A:
    if (c.edx == 0) {  // 0017DA0C jnz 0x0017DA12
        c.ecx = 0u;  // 0017DA0E xor ecx, ecx
        goto loc_0017DA1A;  // 0017DA10 jmp 0x0017DA1A
    }
    c.ecx = R32(c.esi + 0x8u);  // 0017DA12 mov ecx, [esi+0x08]
    c.ecx = c.ecx - c.edx;  // 0017DA15 sub ecx, edx
    c.ecx = uint32_t(int32_t(c.ecx) >> 2u);  // 0017DA17 sar ecx, 0x02
loc_0017DA1A:
    c.ecx = c.ecx + c.ebx;  // 0017DA1A add ecx, ebx
    if (c.eax >= c.ecx) goto loc_0017DA32;  // 0017DA1E jnb 0x0017DA32
    if (c.edx == 0) {  // 0017DA22 jnz 0x0017DA28
        c.eax = 0u;  // 0017DA24 xor eax, eax
        goto loc_0017DA30;  // 0017DA26 jmp 0x0017DA30
    }
    c.eax = R32(c.esi + 0x8u);  // 0017DA28 mov eax, [esi+0x08]
    c.eax = c.eax - c.edx;  // 0017DA2B sub eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 0017DA2D sar eax, 0x02
loc_0017DA30:
    c.eax = c.eax + c.ebx;  // 0017DA30 add eax, ebx
loc_0017DA32:
    c.eax = c.eax << 2u;  // 0017DA32 shl eax, 0x02
    Push(c, 0x4u);  // 0017DA35 push 0x04
    Push(c, c.eax);  // 0017DA37 push eax
    W32(c.ebp - 0x14u, c.eax);  // 0017DA38 mov [ebp-0x14], eax
    CallAt(c, 0x002FB3D0, 0x0017DA40);  // 0017DA3B call 0x002FB3D0
    c.edx = R32(c.ebp + 0x8u);  // 0017DA40 mov edx, [ebp+0x08]
    c.ecx = R32(c.ebp + 0x8u);  // 0017DA43 mov ecx, [ebp+0x08]
    Push(c, c.edx);  // 0017DA46 push edx
    c.edi = c.eax;  // 0017DA47 mov edi, eax
    c.eax = R32(c.esi + 0x4u);  // 0017DA49 mov eax, [esi+0x04]
    Push(c, c.esi);  // 0017DA4C push esi
    Push(c, c.edi);  // 0017DA4D push edi
    Push(c, c.ecx);  // 0017DA4E push ecx
    Push(c, c.eax);  // 0017DA4F push eax
    W32(c.ebp - 0x18u, c.edi);  // 0017DA50 mov [ebp-0x18], edi
    W32(c.ebp - 0x4u, 0x0u);  // 0017DA53 mov dword ptr [ebp-0x04], 0x00
    CallAt(c, 0x0017BBB0, 0x0017DA5F);  // 0017DA5A call 0x0017BBB0
    c.edx = R32(c.ebp + 0x8u);  // 0017DA5F mov edx, [ebp+0x08]
    c.esp = c.esp + 0x1Cu;  // 0017DA62 add esp, 0x1C
    Push(c, c.edx);  // 0017DA65 push edx
    Push(c, c.esi);  // 0017DA66 push esi
    c.ecx = c.ebp + 0x10u;  // 0017DA67 lea ecx, [ebp+0x10]
    Push(c, c.ecx);  // 0017DA6A push ecx
    Push(c, c.ebx);  // 0017DA6B push ebx
    Push(c, c.eax);  // 0017DA6C push eax
    W32(c.ebp + 0xCu, c.eax);  // 0017DA6D mov [ebp+0x0C], eax
    CallAt(c, 0x0017C180, 0x0017DA75);  // 0017DA70 call 0x0017C180
    c.edx = R32(c.ebp + 0xCu);  // 0017DA75 mov edx, [ebp+0x0C]
    c.ecx = R32(c.esi + 0x8u);  // 0017DA78 mov ecx, [esi+0x08]
    c.esp = c.esp + 0x14u;  // 0017DA7B add esp, 0x14
    c.eax = c.edx + c.ebx * 4;  // 0017DA7E lea eax, [edx+ebx*4]
    c.edx = R32(c.ebp + 0x8u);  // 0017DA81 mov edx, [ebp+0x08]
    Push(c, c.edx);  // 0017DA84 push edx
    Push(c, c.esi);  // 0017DA85 push esi
    Push(c, c.eax);  // 0017DA86 push eax
    c.eax = R32(c.ebp + 0x8u);  // 0017DA87 mov eax, [ebp+0x08]
    Push(c, c.ecx);  // 0017DA8A push ecx
    Push(c, c.eax);  // 0017DA8B push eax
    CallAt(c, 0x0017BBB0, 0x0017DA91);  // 0017DA8C call 0x0017BBB0
    c.ecx = R32(c.esi + 0x4u);  // 0017DA91 mov ecx, [esi+0x04]
    c.esp = c.esp + 0x14u;  // 0017DA94 add esp, 0x14
    ua = c.ecx;
    W32(c.ebp - 0x4u, 0xFFFFFFFFu);  // 0017DA99 mov dword ptr [ebp-0x04], 0xFFFFFFFF
    if (ua == 0) {  // 0017DAA0 jnz 0x0017DAA6
        c.eax = 0u;  // 0017DAA2 xor eax, eax
        goto loc_0017DAAE;  // 0017DAA4 jmp 0x0017DAAE
    }
    c.eax = R32(c.esi + 0x8u);  // 0017DAA6 mov eax, [esi+0x08]
    c.eax = c.eax - c.ecx;  // 0017DAA9 sub eax, ecx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 0017DAAB sar eax, 0x02
loc_0017DAAE:
    c.ebx = c.ebx + c.eax;  // 0017DAAE add ebx, eax
    if (c.ecx != 0) {  // 0017DAB2 jz 0x0017DABD
        Push(c, c.ecx);  // 0017DAB4 push ecx
        CallAt(c, 0x002F5E10, 0x0017DABA);  // 0017DAB5 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0017DABA add esp, 0x04
    }
    c.ecx = R32(c.ebp - 0x14u);  // 0017DABD mov ecx, [ebp-0x14]
    c.ecx = c.ecx + c.edi;  // 0017DAC0 add ecx, edi
    c.edx = c.edi + c.ebx * 4;  // 0017DAC2 lea edx, [edi+ebx*4]
    W32(c.esi + 0xCu, c.ecx);  // 0017DAC5 mov [esi+0x0C], ecx
    W32(c.esi + 0x8u, c.edx);  // 0017DAC8 mov [esi+0x08], edx
    W32(c.esi + 0x4u, c.edi);  // 0017DACB mov [esi+0x04], edi
    c.ecx = R32(c.ebp - 0xCu);  // 0017DACE mov ecx, [ebp-0x0C]
    W32(c.fs_base, c.ecx);  // 0017DAD1 mov fs:[0x00000000], ecx
    c.edi = Pop(c);  // 0017DAD8 pop edi
    c.esi = Pop(c);  // 0017DAD9 pop esi
    c.ebx = Pop(c);  // 0017DADA pop ebx
    c.esp = c.ebp;  // 0017DADB mov esp, ebp
    c.ebp = Pop(c);  // 0017DADD pop ebp
    return Ret(c, 0xC);  // 0017DADE ret 0x0C
loc_0017DAF6:
    c.eax = R32(c.esi + 0x8u);  // 0017DAF6 mov eax, [esi+0x08]
    c.edi = R32(c.ebp + 0x8u);  // 0017DAF9 mov edi, [ebp+0x08]
    c.ecx = c.eax;  // 0017DAFC mov ecx, eax
    c.ecx = c.ecx - c.edi;  // 0017DAFE sub ecx, edi
    c.ecx = uint32_t(int32_t(c.ecx) >> 2u);  // 0017DB00 sar ecx, 0x02
    ua = c.ecx; ub = c.ebx;
    c.ecx = c.ebx * 4;  // 0017DB05 lea ecx, [ebx*4]
    W32(c.ebp + 0x8u, c.ecx);  // 0017DB0C mov [ebp+0x08], ecx
    c.edx = R32(c.ebp + 0x8u);  // 0017DB0F mov edx, [ebp+0x08]
    Push(c, c.edx);  // 0017DB12 push edx
    W32(c.ebp + 0xCu, c.eax);  // 0017DB13 mov [ebp+0x0C], eax
    Push(c, c.esi);  // 0017DB16 push esi
    if (ua < ub) {  // 0017DB17 jnb 0x0017DB76
        c.ecx = c.ecx + c.edi;  // 0017DB19 add ecx, edi
        Push(c, c.ecx);  // 0017DB1B push ecx
        Push(c, c.eax);  // 0017DB1C push eax
        Push(c, c.edi);  // 0017DB1D push edi
        CallAt(c, 0x0017BBB0, 0x0017DB23);  // 0017DB1E call 0x0017BBB0
        c.eax = R32(c.esi + 0x8u);  // 0017DB23 mov eax, [esi+0x08]
        c.edx = c.eax;  // 0017DB26 mov edx, eax
        c.esp = c.esp + 0x14u;  // 0017DB28 add esp, 0x14
        c.edx = c.edx - c.edi;  // 0017DB2B sub edx, edi
        c.ecx = c.ebp + 0x10u;  // 0017DB2D lea ecx, [ebp+0x10]
        Push(c, c.ecx);  // 0017DB30 push ecx
        c.edx = uint32_t(int32_t(c.edx) >> 2u);  // 0017DB31 sar edx, 0x02
        c.ebx = c.ebx - c.edx;  // 0017DB34 sub ebx, edx
        Push(c, c.ebx);  // 0017DB36 push ebx
        Push(c, c.eax);  // 0017DB37 push eax
        c.ecx = c.esi;  // 0017DB38 mov ecx, esi
        W32(c.ebp - 0x4u, 0x2u);  // 0017DB3A mov dword ptr [ebp-0x04], 0x02
        CallAt(c, 0x0017CBE0, 0x0017DB46);  // 0017DB41 call 0x0017CBE0
        c.ebx = R32(c.esi + 0x8u);  // 0017DB46 mov ebx, [esi+0x08]
        c.eax = R32(c.ebp + 0x8u);  // 0017DB49 mov eax, [ebp+0x08]
        c.ebx = c.ebx + c.eax;  // 0017DB4C add ebx, eax
        W32(c.esi + 0x8u, c.ebx);  // 0017DB4E mov [esi+0x08], ebx
        c.ecx = c.ebp + 0x10u;  // 0017DB51 lea ecx, [ebp+0x10]
        c.esi = c.ebx;  // 0017DB54 mov esi, ebx
        Push(c, c.ecx);  // 0017DB56 push ecx
        c.esi = c.esi - c.eax;  // 0017DB57 sub esi, eax
        Push(c, c.esi);  // 0017DB59 push esi
        Push(c, c.edi);  // 0017DB5A push edi
        CallAt(c, 0x0017B630, 0x0017DB60);  // 0017DB5B call 0x0017B630
        c.esp = c.esp + 0xCu;  // 0017DB60 add esp, 0x0C
        c.ecx = R32(c.ebp - 0xCu);  // 0017DB63 mov ecx, [ebp-0x0C]
        W32(c.fs_base, c.ecx);  // 0017DB66 mov fs:[0x00000000], ecx
        c.edi = Pop(c);  // 0017DB6D pop edi
        c.esi = Pop(c);  // 0017DB6E pop esi
        c.ebx = Pop(c);  // 0017DB6F pop ebx
        c.esp = c.ebp;  // 0017DB70 mov esp, ebp
        c.ebp = Pop(c);  // 0017DB72 pop ebp
        return Ret(c, 0xC);  // 0017DB73 ret 0x0C
    }
    Push(c, c.eax);  // 0017DB76 push eax
    c.ebx = c.eax;  // 0017DB77 mov ebx, eax
    c.ebx = c.ebx - c.ecx;  // 0017DB79 sub ebx, ecx
    Push(c, c.eax);  // 0017DB7B push eax
    Push(c, c.ebx);  // 0017DB7C push ebx
    CallAt(c, 0x0017BBB0, 0x0017DB82);  // 0017DB7D call 0x0017BBB0
    W32(c.esi + 0x8u, c.eax);  // 0017DB82 mov [esi+0x08], eax
    c.eax = R32(c.ebp + 0xCu);  // 0017DB85 mov eax, [ebp+0x0C]
    Push(c, c.eax);  // 0017DB88 push eax
    Push(c, c.ebx);  // 0017DB89 push ebx
    Push(c, c.edi);  // 0017DB8A push edi
    CallAt(c, 0x0017B650, 0x0017DB90);  // 0017DB8B call 0x0017B650
    c.edx = R32(c.ebp + 0x8u);  // 0017DB90 mov edx, [ebp+0x08]
    c.ecx = c.ebp + 0x10u;  // 0017DB93 lea ecx, [ebp+0x10]
    Push(c, c.ecx);  // 0017DB96 push ecx
    c.edx = c.edx + c.edi;  // 0017DB97 add edx, edi
    Push(c, c.edx);  // 0017DB99 push edx
    Push(c, c.edi);  // 0017DB9A push edi
    CallAt(c, 0x0017B630, 0x0017DBA0);  // 0017DB9B call 0x0017B630
    c.esp = c.esp + 0x2Cu;  // 0017DBA0 add esp, 0x2C
loc_0017DBA3:
    c.ecx = R32(c.ebp - 0xCu);  // 0017DBA3 mov ecx, [ebp-0x0C]
    c.edi = Pop(c);  // 0017DBA6 pop edi
    c.esi = Pop(c);  // 0017DBA7 pop esi
    W32(c.fs_base, c.ecx);  // 0017DBA8 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0017DBAF pop ebx
    c.esp = c.ebp;  // 0017DBB0 mov esp, ebp
    c.ebp = Pop(c);  // 0017DBB2 pop ebp
    return Ret(c, 0xC);  // 0017DBB3 ret 0x0C
}

// std_vector_Resize4 (0017DBC0): (ecx vector, n, value): resizes a vector of 4-byte elements: inserts copies at the end or erases the tail
void std_vector_Resize4(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.edx = R32(c.ecx + 0x4u);  // 0017DBC0 mov edx, [ecx+0x04]
    if (c.edx == 0) {  // 0017DBC5 jnz 0x0017DBCB
        c.eax = 0u;  // 0017DBC7 xor eax, eax
        goto loc_0017DBD3;  // 0017DBC9 jmp 0x0017DBD3
    }
    c.eax = R32(c.ecx + 0x8u);  // 0017DBCB mov eax, [ecx+0x08]
    c.eax = c.eax - c.edx;  // 0017DBCE sub eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 0017DBD0 sar eax, 0x02
loc_0017DBD3:
    Push(c, c.esi);  // 0017DBD3 push esi
    c.esi = R32(c.esp + 0x8u);  // 0017DBD4 mov esi, [esp+0x08]
    ua = c.eax; ub = c.esi;
    Push(c, c.edi);  // 0017DBDA push edi
    if (ua >= ub) goto loc_0017DC03;  // 0017DBDB jnb 0x0017DC03
    if (c.edx == 0) {  // 0017DBDF jnz 0x0017DBE5
        c.eax = 0u;  // 0017DBE1 xor eax, eax
        goto loc_0017DBED;  // 0017DBE3 jmp 0x0017DBED
    }
    c.eax = R32(c.ecx + 0x8u);  // 0017DBE5 mov eax, [ecx+0x08]
    c.eax = c.eax - c.edx;  // 0017DBE8 sub eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 0017DBEA sar eax, 0x02
loc_0017DBED:
    c.edx = R32(c.ecx + 0x8u);  // 0017DBED mov edx, [ecx+0x08]
    c.edi = c.esp + 0x10u;  // 0017DBF0 lea edi, [esp+0x10]
    Push(c, c.edi);  // 0017DBF4 push edi
    c.esi = c.esi - c.eax;  // 0017DBF5 sub esi, eax
    Push(c, c.esi);  // 0017DBF7 push esi
    Push(c, c.edx);  // 0017DBF8 push edx
    CallAt(c, 0x0017CEF0, 0x0017DBFE);  // 0017DBF9 call 0x0017CEF0
    c.edi = Pop(c);  // 0017DBFE pop edi
    c.esi = Pop(c);  // 0017DBFF pop esi
    return Ret(c, 0x8);  // 0017DC00 ret 0x08
loc_0017DC03:
    if (c.edx == 0) goto loc_0017DC24;  // 0017DC05 jz 0x0017DC24
    c.edi = R32(c.ecx + 0x8u);  // 0017DC07 mov edi, [ecx+0x08]
    c.eax = c.edi;  // 0017DC0A mov eax, edi
    c.eax = c.eax - c.edx;  // 0017DC0C sub eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 0017DC0E sar eax, 0x02
    if (c.esi >= c.eax) goto loc_0017DC24;  // 0017DC13 jnb 0x0017DC24
    c.eax = c.edx + c.esi * 4;  // 0017DC15 lea eax, [edx+esi*4]
    Push(c, c.edi);  // 0017DC18 push edi
    Push(c, c.eax);  // 0017DC19 push eax
    c.eax = c.esp + 0x14u;  // 0017DC1A lea eax, [esp+0x14]
    Push(c, c.eax);  // 0017DC1E push eax
    CallAt(c, 0x0017CD50, 0x0017DC24);  // 0017DC1F call 0x0017CD50
loc_0017DC24:
    c.edi = Pop(c);  // 0017DC24 pop edi
    c.esi = Pop(c);  // 0017DC25 pop esi
    return Ret(c, 0x8);  // 0017DC26 ret 0x08
}

// std_vector_Resize4_2 (0017DC30): as std_vector_Resize4 for a second element type
void std_vector_Resize4_2(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.edx = R32(c.ecx + 0x4u);  // 0017DC30 mov edx, [ecx+0x04]
    if (c.edx == 0) {  // 0017DC35 jnz 0x0017DC3B
        c.eax = 0u;  // 0017DC37 xor eax, eax
        goto loc_0017DC43;  // 0017DC39 jmp 0x0017DC43
    }
    c.eax = R32(c.ecx + 0x8u);  // 0017DC3B mov eax, [ecx+0x08]
    c.eax = c.eax - c.edx;  // 0017DC3E sub eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 0017DC40 sar eax, 0x02
loc_0017DC43:
    Push(c, c.esi);  // 0017DC43 push esi
    c.esi = R32(c.esp + 0x8u);  // 0017DC44 mov esi, [esp+0x08]
    ua = c.eax; ub = c.esi;
    Push(c, c.edi);  // 0017DC4A push edi
    if (ua >= ub) goto loc_0017DC73;  // 0017DC4B jnb 0x0017DC73
    if (c.edx == 0) {  // 0017DC4F jnz 0x0017DC55
        c.eax = 0u;  // 0017DC51 xor eax, eax
        goto loc_0017DC5D;  // 0017DC53 jmp 0x0017DC5D
    }
    c.eax = R32(c.ecx + 0x8u);  // 0017DC55 mov eax, [ecx+0x08]
    c.eax = c.eax - c.edx;  // 0017DC58 sub eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 0017DC5A sar eax, 0x02
loc_0017DC5D:
    c.edx = R32(c.ecx + 0x8u);  // 0017DC5D mov edx, [ecx+0x08]
    c.edi = c.esp + 0x10u;  // 0017DC60 lea edi, [esp+0x10]
    Push(c, c.edi);  // 0017DC64 push edi
    c.esi = c.esi - c.eax;  // 0017DC65 sub esi, eax
    Push(c, c.esi);  // 0017DC67 push esi
    Push(c, c.edx);  // 0017DC68 push edx
    CallAt(c, 0x0017D140, 0x0017DC6E);  // 0017DC69 call 0x0017D140
    c.edi = Pop(c);  // 0017DC6E pop edi
    c.esi = Pop(c);  // 0017DC6F pop esi
    return Ret(c, 0x8);  // 0017DC70 ret 0x08
loc_0017DC73:
    if (c.edx == 0) goto loc_0017DC94;  // 0017DC75 jz 0x0017DC94
    c.edi = R32(c.ecx + 0x8u);  // 0017DC77 mov edi, [ecx+0x08]
    c.eax = c.edi;  // 0017DC7A mov eax, edi
    c.eax = c.eax - c.edx;  // 0017DC7C sub eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 0017DC7E sar eax, 0x02
    if (c.esi >= c.eax) goto loc_0017DC94;  // 0017DC83 jnb 0x0017DC94
    c.eax = c.edx + c.esi * 4;  // 0017DC85 lea eax, [edx+esi*4]
    Push(c, c.edi);  // 0017DC88 push edi
    Push(c, c.eax);  // 0017DC89 push eax
    c.eax = c.esp + 0x14u;  // 0017DC8A lea eax, [esp+0x14]
    Push(c, c.eax);  // 0017DC8E push eax
    CallAt(c, 0x0017CD50, 0x0017DC94);  // 0017DC8F call 0x0017CD50
loc_0017DC94:
    c.edi = Pop(c);  // 0017DC94 pop edi
    c.esi = Pop(c);  // 0017DC95 pop esi
    return Ret(c, 0x8);  // 0017DC96 ret 0x08
}

// std_vector_Resize4_3 (0017DCA0): as std_vector_Resize4 for a third element type
void std_vector_Resize4_3(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.edx = R32(c.ecx + 0x4u);  // 0017DCA0 mov edx, [ecx+0x04]
    if (c.edx == 0) {  // 0017DCA5 jnz 0x0017DCAB
        c.eax = 0u;  // 0017DCA7 xor eax, eax
        goto loc_0017DCB3;  // 0017DCA9 jmp 0x0017DCB3
    }
    c.eax = R32(c.ecx + 0x8u);  // 0017DCAB mov eax, [ecx+0x08]
    c.eax = c.eax - c.edx;  // 0017DCAE sub eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 0017DCB0 sar eax, 0x02
loc_0017DCB3:
    Push(c, c.esi);  // 0017DCB3 push esi
    c.esi = R32(c.esp + 0x8u);  // 0017DCB4 mov esi, [esp+0x08]
    ua = c.eax; ub = c.esi;
    Push(c, c.edi);  // 0017DCBA push edi
    if (ua >= ub) goto loc_0017DCE3;  // 0017DCBB jnb 0x0017DCE3
    if (c.edx == 0) {  // 0017DCBF jnz 0x0017DCC5
        c.eax = 0u;  // 0017DCC1 xor eax, eax
        goto loc_0017DCCD;  // 0017DCC3 jmp 0x0017DCCD
    }
    c.eax = R32(c.ecx + 0x8u);  // 0017DCC5 mov eax, [ecx+0x08]
    c.eax = c.eax - c.edx;  // 0017DCC8 sub eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 0017DCCA sar eax, 0x02
loc_0017DCCD:
    c.edx = R32(c.ecx + 0x8u);  // 0017DCCD mov edx, [ecx+0x08]
    c.edi = c.esp + 0x10u;  // 0017DCD0 lea edi, [esp+0x10]
    Push(c, c.edi);  // 0017DCD4 push edi
    c.esi = c.esi - c.eax;  // 0017DCD5 sub esi, eax
    Push(c, c.esi);  // 0017DCD7 push esi
    Push(c, c.edx);  // 0017DCD8 push edx
    CallAt(c, 0x0017D390, 0x0017DCDE);  // 0017DCD9 call 0x0017D390
    c.edi = Pop(c);  // 0017DCDE pop edi
    c.esi = Pop(c);  // 0017DCDF pop esi
    return Ret(c, 0x8);  // 0017DCE0 ret 0x08
loc_0017DCE3:
    if (c.edx == 0) goto loc_0017DD04;  // 0017DCE5 jz 0x0017DD04
    c.edi = R32(c.ecx + 0x8u);  // 0017DCE7 mov edi, [ecx+0x08]
    c.eax = c.edi;  // 0017DCEA mov eax, edi
    c.eax = c.eax - c.edx;  // 0017DCEC sub eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 0017DCEE sar eax, 0x02
    if (c.esi >= c.eax) goto loc_0017DD04;  // 0017DCF3 jnb 0x0017DD04
    c.eax = c.edx + c.esi * 4;  // 0017DCF5 lea eax, [edx+esi*4]
    Push(c, c.edi);  // 0017DCF8 push edi
    Push(c, c.eax);  // 0017DCF9 push eax
    c.eax = c.esp + 0x14u;  // 0017DCFA lea eax, [esp+0x14]
    Push(c, c.eax);  // 0017DCFE push eax
    CallAt(c, 0x0017CD50, 0x0017DD04);  // 0017DCFF call 0x0017CD50
loc_0017DD04:
    c.edi = Pop(c);  // 0017DD04 pop edi
    c.esi = Pop(c);  // 0017DD05 pop esi
    return Ret(c, 0x8);  // 0017DD06 ret 0x08
}

// std_vector_Resize4_4 (0017DD10): as std_vector_Resize4 for a fourth element type
void std_vector_Resize4_4(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.edx = R32(c.ecx + 0x4u);  // 0017DD10 mov edx, [ecx+0x04]
    if (c.edx == 0) {  // 0017DD15 jnz 0x0017DD1B
        c.eax = 0u;  // 0017DD17 xor eax, eax
        goto loc_0017DD23;  // 0017DD19 jmp 0x0017DD23
    }
    c.eax = R32(c.ecx + 0x8u);  // 0017DD1B mov eax, [ecx+0x08]
    c.eax = c.eax - c.edx;  // 0017DD1E sub eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 0017DD20 sar eax, 0x02
loc_0017DD23:
    Push(c, c.esi);  // 0017DD23 push esi
    c.esi = R32(c.esp + 0x8u);  // 0017DD24 mov esi, [esp+0x08]
    ua = c.eax; ub = c.esi;
    Push(c, c.edi);  // 0017DD2A push edi
    if (ua >= ub) goto loc_0017DD53;  // 0017DD2B jnb 0x0017DD53
    if (c.edx == 0) {  // 0017DD2F jnz 0x0017DD35
        c.eax = 0u;  // 0017DD31 xor eax, eax
        goto loc_0017DD3D;  // 0017DD33 jmp 0x0017DD3D
    }
    c.eax = R32(c.ecx + 0x8u);  // 0017DD35 mov eax, [ecx+0x08]
    c.eax = c.eax - c.edx;  // 0017DD38 sub eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 0017DD3A sar eax, 0x02
loc_0017DD3D:
    c.edx = R32(c.ecx + 0x8u);  // 0017DD3D mov edx, [ecx+0x08]
    c.edi = c.esp + 0x10u;  // 0017DD40 lea edi, [esp+0x10]
    Push(c, c.edi);  // 0017DD44 push edi
    c.esi = c.esi - c.eax;  // 0017DD45 sub esi, eax
    Push(c, c.esi);  // 0017DD47 push esi
    Push(c, c.edx);  // 0017DD48 push edx
    CallAt(c, 0x0017D680, 0x0017DD4E);  // 0017DD49 call 0x0017D680
    c.edi = Pop(c);  // 0017DD4E pop edi
    c.esi = Pop(c);  // 0017DD4F pop esi
    return Ret(c, 0x8);  // 0017DD50 ret 0x08
loc_0017DD53:
    if (c.edx == 0) goto loc_0017DD74;  // 0017DD55 jz 0x0017DD74
    c.edi = R32(c.ecx + 0x8u);  // 0017DD57 mov edi, [ecx+0x08]
    c.eax = c.edi;  // 0017DD5A mov eax, edi
    c.eax = c.eax - c.edx;  // 0017DD5C sub eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 0017DD5E sar eax, 0x02
    if (c.esi >= c.eax) goto loc_0017DD74;  // 0017DD63 jnb 0x0017DD74
    c.eax = c.edx + c.esi * 4;  // 0017DD65 lea eax, [edx+esi*4]
    Push(c, c.edi);  // 0017DD68 push edi
    Push(c, c.eax);  // 0017DD69 push eax
    c.eax = c.esp + 0x14u;  // 0017DD6A lea eax, [esp+0x14]
    Push(c, c.eax);  // 0017DD6E push eax
    CallAt(c, 0x0017CD50, 0x0017DD74);  // 0017DD6F call 0x0017CD50
loc_0017DD74:
    c.edi = Pop(c);  // 0017DD74 pop edi
    c.esi = Pop(c);  // 0017DD75 pop esi
    return Ret(c, 0x8);  // 0017DD76 ret 0x08
}

// std_vector_ConstructN4_2 (0017E110): (ecx vector, n, value): constructs a vector of n copies of a 4-byte value (storage 0x17DD80, fill 0x17C180)
void std_vector_ConstructN4_2(X86Context& c) {
    Push(c, c.ebp);  // 0017E110 push ebp
    c.ebp = c.esp;  // 0017E111 mov ebp, esp
    Push(c, 0xFFFFFFFFu);  // 0017E113 push 0xFFFFFFFF
    Push(c, 0x36F600u);  // 0017E115 push 0x36F600
    c.eax = R32(c.fs_base);  // 0017E11A mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0017E120 push eax
    W32(c.fs_base, c.esp);  // 0017E121 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 0017E128 sub esp, 0x08
    Push(c, c.ebx);  // 0017E12B push ebx
    c.ebx = R32(c.ebp + 0x8u);  // 0017E12C mov ebx, [ebp+0x08]
    Push(c, c.esi);  // 0017E12F push esi
    Push(c, c.edi);  // 0017E130 push edi
    W32(c.ebp - 0x10u, c.esp);  // 0017E131 mov [ebp-0x10], esp
    c.esi = c.ecx;  // 0017E134 mov esi, ecx
    Push(c, c.ebx);  // 0017E136 push ebx
    W32(c.ebp - 0x14u, c.esi);  // 0017E137 mov [ebp-0x14], esi
    CallAt(c, 0x0017DD80, 0x0017E13F);  // 0017E13A call 0x0017DD80
    if ((c.eax & 0xFF) != 0) {  // 0017E141 jz 0x0017E166
        c.eax = R32(c.ebp + 0x8u);  // 0017E143 mov eax, [ebp+0x08]
        c.ecx = R32(c.ebp + 0xCu);  // 0017E146 mov ecx, [ebp+0x0C]
        c.edi = R32(c.esi + 0x4u);  // 0017E149 mov edi, [esi+0x04]
        Push(c, c.eax);  // 0017E14C push eax
        Push(c, c.esi);  // 0017E14D push esi
        Push(c, c.ecx);  // 0017E14E push ecx
        Push(c, c.ebx);  // 0017E14F push ebx
        Push(c, c.edi);  // 0017E150 push edi
        W32(c.ebp - 0x4u, 0x0u);  // 0017E151 mov dword ptr [ebp-0x04], 0x00
        CallAt(c, 0x0017C180, 0x0017E15D);  // 0017E158 call 0x0017C180
        c.edx = c.edi + c.ebx * 4;  // 0017E15D lea edx, [edi+ebx*4]
        c.esp = c.esp + 0x14u;  // 0017E160 add esp, 0x14
        W32(c.esi + 0x8u, c.edx);  // 0017E163 mov [esi+0x08], edx
    }
    c.ecx = R32(c.ebp - 0xCu);  // 0017E166 mov ecx, [ebp-0x0C]
    c.edi = Pop(c);  // 0017E169 pop edi
    c.esi = Pop(c);  // 0017E16A pop esi
    W32(c.fs_base, c.ecx);  // 0017E16B mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0017E172 pop ebx
    c.esp = c.ebp;  // 0017E173 mov esp, ebp
    c.ebp = Pop(c);  // 0017E175 pop ebp
    return Ret(c, 0x8);  // 0017E176 ret 0x08
}

// std_vector_ConstructN4_3 (0017E190): as std_vector_ConstructN4_2 for another element type
void std_vector_ConstructN4_3(X86Context& c) {
    Push(c, c.ebp);  // 0017E190 push ebp
    c.ebp = c.esp;  // 0017E191 mov ebp, esp
    Push(c, 0xFFFFFFFFu);  // 0017E193 push 0xFFFFFFFF
    Push(c, 0x36F610u);  // 0017E195 push 0x36F610
    c.eax = R32(c.fs_base);  // 0017E19A mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0017E1A0 push eax
    W32(c.fs_base, c.esp);  // 0017E1A1 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 0017E1A8 sub esp, 0x08
    Push(c, c.ebx);  // 0017E1AB push ebx
    c.ebx = R32(c.ebp + 0x8u);  // 0017E1AC mov ebx, [ebp+0x08]
    Push(c, c.esi);  // 0017E1AF push esi
    Push(c, c.edi);  // 0017E1B0 push edi
    W32(c.ebp - 0x10u, c.esp);  // 0017E1B1 mov [ebp-0x10], esp
    c.esi = c.ecx;  // 0017E1B4 mov esi, ecx
    Push(c, c.ebx);  // 0017E1B6 push ebx
    W32(c.ebp - 0x14u, c.esi);  // 0017E1B7 mov [ebp-0x14], esi
    CallAt(c, 0x0017DD80, 0x0017E1BF);  // 0017E1BA call 0x0017DD80
    if ((c.eax & 0xFF) != 0) {  // 0017E1C1 jz 0x0017E1E6
        c.eax = R32(c.ebp + 0x8u);  // 0017E1C3 mov eax, [ebp+0x08]
        c.ecx = R32(c.ebp + 0xCu);  // 0017E1C6 mov ecx, [ebp+0x0C]
        c.edi = R32(c.esi + 0x4u);  // 0017E1C9 mov edi, [esi+0x04]
        Push(c, c.eax);  // 0017E1CC push eax
        Push(c, c.esi);  // 0017E1CD push esi
        Push(c, c.ecx);  // 0017E1CE push ecx
        Push(c, c.ebx);  // 0017E1CF push ebx
        Push(c, c.edi);  // 0017E1D0 push edi
        W32(c.ebp - 0x4u, 0x0u);  // 0017E1D1 mov dword ptr [ebp-0x04], 0x00
        CallAt(c, 0x0017C180, 0x0017E1DD);  // 0017E1D8 call 0x0017C180
        c.edx = c.edi + c.ebx * 4;  // 0017E1DD lea edx, [edi+ebx*4]
        c.esp = c.esp + 0x14u;  // 0017E1E0 add esp, 0x14
        W32(c.esi + 0x8u, c.edx);  // 0017E1E3 mov [esi+0x08], edx
    }
    c.ecx = R32(c.ebp - 0xCu);  // 0017E1E6 mov ecx, [ebp-0x0C]
    c.edi = Pop(c);  // 0017E1E9 pop edi
    c.esi = Pop(c);  // 0017E1EA pop esi
    W32(c.fs_base, c.ecx);  // 0017E1EB mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0017E1F2 pop ebx
    c.esp = c.ebp;  // 0017E1F3 mov esp, ebp
    c.ebp = Pop(c);  // 0017E1F5 pop ebp
    return Ret(c, 0x8);  // 0017E1F6 ret 0x08
}

// std_list_BuyNodeHashMap (0017F320): (ecx list, next, prev, value): a new hash map list node linked between next and prev
void std_list_BuyNodeHashMap(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebp);  // 0017F320 push ebp
    c.ebp = c.esp;  // 0017F321 mov ebp, esp
    Push(c, 0xFFFFFFFFu);  // 0017F323 push 0xFFFFFFFF
    Push(c, 0x36F731u);  // 0017F325 push 0x36F731
    c.eax = R32(c.fs_base);  // 0017F32A mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0017F330 push eax
    W32(c.fs_base, c.esp);  // 0017F331 mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 0017F338 sub esp, 0x0C
    Push(c, c.ebx);  // 0017F33B push ebx
    Push(c, c.esi);  // 0017F33C push esi
    Push(c, c.edi);  // 0017F33D push edi
    W32(c.ebp - 0x10u, c.esp);  // 0017F33E mov [ebp-0x10], esp
    Push(c, 0x4u);  // 0017F341 push 0x04
    Push(c, 0x34u);  // 0017F343 push 0x34
    CallAt(c, 0x002FB3D0, 0x0017F34A);  // 0017F345 call 0x002FB3D0
    c.esi = c.eax;  // 0017F34A mov esi, eax
    c.esp = c.esp + 0x8u;  // 0017F34C add esp, 0x08
    W32(c.ebp - 0x14u, c.esi);  // 0017F34F mov [ebp-0x14], esi
    W32(c.ebp - 0x4u, 0x0u);  // 0017F352 mov dword ptr [ebp-0x04], 0x00
    W32(c.ebp - 0x18u, c.esi);  // 0017F359 mov [ebp-0x18], esi
    ua = c.esi;
    W8(c.ebp - 0x4u, uint8_t(0x1u));  // 0017F35E mov byte ptr [ebp-0x04], 0x01
    if (ua != 0) {  // 0017F362 jz 0x0017F383
        c.eax = R32(c.ebp + 0x8u);  // 0017F364 mov eax, [ebp+0x08]
        c.ecx = R32(c.ebp + 0xCu);  // 0017F367 mov ecx, [ebp+0x0C]
        W32(c.esi, c.eax);  // 0017F36A mov [esi], eax
        c.eax = R32(c.ebp + 0x10u);  // 0017F36C mov eax, [ebp+0x10]
        W32(c.esi + 0x4u, c.ecx);  // 0017F36F mov [esi+0x04], ecx
        c.edx = R32(c.eax);  // 0017F372 mov edx, [eax]
        c.eax = c.eax + 0x4u;  // 0017F374 add eax, 0x04
        c.ecx = c.esi + 0xCu;  // 0017F377 lea ecx, [esi+0x0C]
        Push(c, c.eax);  // 0017F37A push eax
        W32(c.esi + 0x8u, c.edx);  // 0017F37B mov [esi+0x08], edx
        CallAt(c, 0x0017EB90, 0x0017F383);  // 0017F37E call 0x0017EB90
    }
    c.ecx = R32(c.ebp - 0xCu);  // 0017F383 mov ecx, [ebp-0x0C]
    c.edi = Pop(c);  // 0017F386 pop edi
    c.eax = c.esi;  // 0017F387 mov eax, esi
    c.esi = Pop(c);  // 0017F389 pop esi
    W32(c.fs_base, c.ecx);  // 0017F38A mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0017F391 pop ebx
    c.esp = c.ebp;  // 0017F392 mov esp, ebp
    c.ebp = Pop(c);  // 0017F394 pop ebp
    return Ret(c, 0xC);  // 0017F395 ret 0x0C
}

// std_list_BuyNodeHashMap_2 (0017F3B0): as std_list_BuyNodeHashMap for a second map type
void std_list_BuyNodeHashMap_2(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebp);  // 0017F3B0 push ebp
    c.ebp = c.esp;  // 0017F3B1 mov ebp, esp
    Push(c, 0xFFFFFFFFu);  // 0017F3B3 push 0xFFFFFFFF
    Push(c, 0x36F751u);  // 0017F3B5 push 0x36F751
    c.eax = R32(c.fs_base);  // 0017F3BA mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0017F3C0 push eax
    W32(c.fs_base, c.esp);  // 0017F3C1 mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 0017F3C8 sub esp, 0x0C
    Push(c, c.ebx);  // 0017F3CB push ebx
    Push(c, c.esi);  // 0017F3CC push esi
    Push(c, c.edi);  // 0017F3CD push edi
    W32(c.ebp - 0x10u, c.esp);  // 0017F3CE mov [ebp-0x10], esp
    Push(c, 0x4u);  // 0017F3D1 push 0x04
    Push(c, 0x34u);  // 0017F3D3 push 0x34
    CallAt(c, 0x002FB3D0, 0x0017F3DA);  // 0017F3D5 call 0x002FB3D0
    c.esi = c.eax;  // 0017F3DA mov esi, eax
    c.esp = c.esp + 0x8u;  // 0017F3DC add esp, 0x08
    W32(c.ebp - 0x14u, c.esi);  // 0017F3DF mov [ebp-0x14], esi
    W32(c.ebp - 0x4u, 0x0u);  // 0017F3E2 mov dword ptr [ebp-0x04], 0x00
    W32(c.ebp - 0x18u, c.esi);  // 0017F3E9 mov [ebp-0x18], esi
    ua = c.esi;
    W8(c.ebp - 0x4u, uint8_t(0x1u));  // 0017F3EE mov byte ptr [ebp-0x04], 0x01
    if (ua != 0) {  // 0017F3F2 jz 0x0017F413
        c.eax = R32(c.ebp + 0x8u);  // 0017F3F4 mov eax, [ebp+0x08]
        c.ecx = R32(c.ebp + 0xCu);  // 0017F3F7 mov ecx, [ebp+0x0C]
        W32(c.esi, c.eax);  // 0017F3FA mov [esi], eax
        c.eax = R32(c.ebp + 0x10u);  // 0017F3FC mov eax, [ebp+0x10]
        W32(c.esi + 0x4u, c.ecx);  // 0017F3FF mov [esi+0x04], ecx
        c.edx = R32(c.eax);  // 0017F402 mov edx, [eax]
        c.eax = c.eax + 0x4u;  // 0017F404 add eax, 0x04
        c.ecx = c.esi + 0xCu;  // 0017F407 lea ecx, [esi+0x0C]
        Push(c, c.eax);  // 0017F40A push eax
        W32(c.esi + 0x8u, c.edx);  // 0017F40B mov [esi+0x08], edx
        CallAt(c, 0x0017EB20, 0x0017F413);  // 0017F40E call 0x0017EB20
    }
    c.ecx = R32(c.ebp - 0xCu);  // 0017F413 mov ecx, [ebp-0x0C]
    c.edi = Pop(c);  // 0017F416 pop edi
    c.eax = c.esi;  // 0017F417 mov eax, esi
    c.esi = Pop(c);  // 0017F419 pop esi
    W32(c.fs_base, c.ecx);  // 0017F41A mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0017F421 pop ebx
    c.esp = c.ebp;  // 0017F422 mov esp, ebp
    c.ebp = Pop(c);  // 0017F424 pop ebp
    return Ret(c, 0xC);  // 0017F425 ret 0x0C
}

// std_list_BuyNodeKeyArray_2 (0017F610): as std_list_BuyNodeKeyArray for a second list type
void std_list_BuyNodeKeyArray_2(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 0017F610 push ebp
    c.ebp = c.esp;  // 0017F611 mov ebp, esp
    Push(c, 0xFFFFFFFFu);  // 0017F613 push 0xFFFFFFFF
    Push(c, 0x36F7A1u);  // 0017F615 push 0x36F7A1
    c.eax = R32(c.fs_base);  // 0017F61A mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0017F620 push eax
    W32(c.fs_base, c.esp);  // 0017F621 mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 0017F628 sub esp, 0x0C
    Push(c, c.ebx);  // 0017F62B push ebx
    Push(c, c.esi);  // 0017F62C push esi
    Push(c, c.edi);  // 0017F62D push edi
    W32(c.ebp - 0x10u, c.esp);  // 0017F62E mov [ebp-0x10], esp
    Push(c, 0x4u);  // 0017F631 push 0x04
    Push(c, 0x18u);  // 0017F633 push 0x18
    CallAt(c, 0x002FB3D0, 0x0017F63A);  // 0017F635 call 0x002FB3D0
    c.esi = c.eax;  // 0017F63A mov esi, eax
    c.edx = 0u;  // 0017F63C xor edx, edx
    c.esp = c.esp + 0x8u;  // 0017F63E add esp, 0x08
    W32(c.ebp - 0x14u, c.esi);  // 0017F641 mov [ebp-0x14], esi
    W32(c.ebp - 0x4u, c.edx);  // 0017F644 mov [ebp-0x04], edx
    W32(c.ebp - 0x18u, c.esi);  // 0017F647 mov [ebp-0x18], esi
    ua = c.esi; ub = c.edx;
    W8(c.ebp - 0x4u, uint8_t(0x1u));  // 0017F64C mov byte ptr [ebp-0x04], 0x01
    if (ua != ub) {  // 0017F650 jz 0x0017F679
        c.eax = R32(c.ebp + 0x8u);  // 0017F652 mov eax, [ebp+0x08]
        c.ecx = R32(c.ebp + 0xCu);  // 0017F655 mov ecx, [ebp+0x0C]
        W32(c.esi, c.eax);  // 0017F658 mov [esi], eax
        c.eax = R32(c.ebp + 0x10u);  // 0017F65A mov eax, [ebp+0x10]
        W32(c.esi + 0x4u, c.ecx);  // 0017F65D mov [esi+0x04], ecx
        c.ecx = R32(c.eax);  // 0017F660 mov ecx, [eax]
        W32(c.esi + 0x8u, c.ecx);  // 0017F662 mov [esi+0x08], ecx
        c.ecx = c.esi + 0xCu;  // 0017F665 lea ecx, [esi+0x0C]
        c.eax = c.eax + 0x4u;  // 0017F668 add eax, 0x04
        Push(c, c.eax);  // 0017F66B push eax
        W32(c.ecx, c.edx);  // 0017F66C mov [ecx], edx
        W32(c.ecx + 0x4u, c.edx);  // 0017F66E mov [ecx+0x04], edx
        W32(c.ecx + 0x8u, c.edx);  // 0017F671 mov [ecx+0x08], edx
        CallAt(c, 0x0017F020, 0x0017F679);  // 0017F674 call 0x0017F020
    }
    c.ecx = R32(c.ebp - 0xCu);  // 0017F679 mov ecx, [ebp-0x0C]
    c.edi = Pop(c);  // 0017F67C pop edi
    c.eax = c.esi;  // 0017F67D mov eax, esi
    c.esi = Pop(c);  // 0017F67F pop esi
    W32(c.fs_base, c.ecx);  // 0017F680 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0017F687 pop ebx
    c.esp = c.ebp;  // 0017F688 mov esp, ebp
    c.ebp = Pop(c);  // 0017F68A pop ebp
    return Ret(c, 0xC);  // 0017F68B ret 0x0C
}

// std_list_BuyNodeKeyArray_3 (0017F6B0): as std_list_BuyNodeKeyArray for a third list type
void std_list_BuyNodeKeyArray_3(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 0017F6B0 push ebp
    c.ebp = c.esp;  // 0017F6B1 mov ebp, esp
    Push(c, 0xFFFFFFFFu);  // 0017F6B3 push 0xFFFFFFFF
    Push(c, 0x36F7C1u);  // 0017F6B5 push 0x36F7C1
    c.eax = R32(c.fs_base);  // 0017F6BA mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0017F6C0 push eax
    W32(c.fs_base, c.esp);  // 0017F6C1 mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 0017F6C8 sub esp, 0x0C
    Push(c, c.ebx);  // 0017F6CB push ebx
    Push(c, c.esi);  // 0017F6CC push esi
    Push(c, c.edi);  // 0017F6CD push edi
    W32(c.ebp - 0x10u, c.esp);  // 0017F6CE mov [ebp-0x10], esp
    Push(c, 0x4u);  // 0017F6D1 push 0x04
    Push(c, 0x18u);  // 0017F6D3 push 0x18
    CallAt(c, 0x002FB3D0, 0x0017F6DA);  // 0017F6D5 call 0x002FB3D0
    c.esi = c.eax;  // 0017F6DA mov esi, eax
    c.edx = 0u;  // 0017F6DC xor edx, edx
    c.esp = c.esp + 0x8u;  // 0017F6DE add esp, 0x08
    W32(c.ebp - 0x14u, c.esi);  // 0017F6E1 mov [ebp-0x14], esi
    W32(c.ebp - 0x4u, c.edx);  // 0017F6E4 mov [ebp-0x04], edx
    W32(c.ebp - 0x18u, c.esi);  // 0017F6E7 mov [ebp-0x18], esi
    ua = c.esi; ub = c.edx;
    W8(c.ebp - 0x4u, uint8_t(0x1u));  // 0017F6EC mov byte ptr [ebp-0x04], 0x01
    if (ua != ub) {  // 0017F6F0 jz 0x0017F719
        c.eax = R32(c.ebp + 0x8u);  // 0017F6F2 mov eax, [ebp+0x08]
        c.ecx = R32(c.ebp + 0xCu);  // 0017F6F5 mov ecx, [ebp+0x0C]
        W32(c.esi, c.eax);  // 0017F6F8 mov [esi], eax
        c.eax = R32(c.ebp + 0x10u);  // 0017F6FA mov eax, [ebp+0x10]
        W32(c.esi + 0x4u, c.ecx);  // 0017F6FD mov [esi+0x04], ecx
        c.ecx = R32(c.eax);  // 0017F700 mov ecx, [eax]
        W32(c.esi + 0x8u, c.ecx);  // 0017F702 mov [esi+0x08], ecx
        c.ecx = c.esi + 0xCu;  // 0017F705 lea ecx, [esi+0x0C]
        c.eax = c.eax + 0x4u;  // 0017F708 add eax, 0x04
        Push(c, c.eax);  // 0017F70B push eax
        W32(c.ecx, c.edx);  // 0017F70C mov [ecx], edx
        W32(c.ecx + 0x4u, c.edx);  // 0017F70E mov [ecx+0x04], edx
        W32(c.ecx + 0x8u, c.edx);  // 0017F711 mov [ecx+0x08], edx
        CallAt(c, 0x0017F230, 0x0017F719);  // 0017F714 call 0x0017F230
    }
    c.ecx = R32(c.ebp - 0xCu);  // 0017F719 mov ecx, [ebp-0x0C]
    c.edi = Pop(c);  // 0017F71C pop edi
    c.eax = c.esi;  // 0017F71D mov eax, esi
    c.esi = Pop(c);  // 0017F71F pop esi
    W32(c.fs_base, c.ecx);  // 0017F720 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0017F727 pop ebx
    c.esp = c.ebp;  // 0017F728 mov esp, ebp
    c.ebp = Pop(c);  // 0017F72A pop ebp
    return Ret(c, 0xC);  // 0017F72B ret 0x0C
}

}  // namespace
}  // namespace
DECOMP_FUNC(0017CD90) { decomp::std_list_BuyNodeKeyArray(ctx); }
DECOMP_FUNC(0017CE30) { decomp::std_vector_Xlen(ctx); }
DECOMP_FUNC(0017CEF0) { decomp::std_vector_InsertN4(ctx); }
DECOMP_FUNC(0017D140) { decomp::std_vector_InsertN4_2(ctx); }
DECOMP_FUNC(0017D390) { decomp::std_vector_InsertN4_3(ctx); }
DECOMP_FUNC(0017D5E0) { decomp::std_list_IncSize(ctx); }
DECOMP_FUNC(0017D680) { decomp::std_vector_InsertN4_4(ctx); }
DECOMP_FUNC(0017D8D0) { decomp::std_list_IncSize_2(ctx); }
DECOMP_FUNC(0017D970) { decomp::std_vector_InsertN4_5(ctx); }
DECOMP_FUNC(0017DBC0) { decomp::std_vector_Resize4(ctx); }
DECOMP_FUNC(0017DC30) { decomp::std_vector_Resize4_2(ctx); }
DECOMP_FUNC(0017DCA0) { decomp::std_vector_Resize4_3(ctx); }
DECOMP_FUNC(0017DD10) { decomp::std_vector_Resize4_4(ctx); }
DECOMP_FUNC(0017E110) { decomp::std_vector_ConstructN4_2(ctx); }
DECOMP_FUNC(0017E190) { decomp::std_vector_ConstructN4_3(ctx); }
DECOMP_FUNC(0017F320) { decomp::std_list_BuyNodeHashMap(ctx); }
DECOMP_FUNC(0017F3B0) { decomp::std_list_BuyNodeHashMap_2(ctx); }
DECOMP_FUNC(0017F610) { decomp::std_list_BuyNodeKeyArray_2(ctx); }
DECOMP_FUNC(0017F6B0) { decomp::std_list_BuyNodeKeyArray_3(ctx); }

// ---- a2 round 12 ----
// agent 2, round 12: drafted by tools/decomp/draft.py and reviewed against the game's listing, written register
// for register (src/decomp/regs.h); checked with made-up cases (tools/decomp/tests/a2_r12.h), autotest.py and in
// play where reached.
namespace decomp {
namespace {

using namespace decomp::regs;

// DynArray_Resize24 (0017BD20): (ecx array, n): resizes a dynamic array of 24-byte elements: grows the store (0x45A2A0) and constructs or destroys the elements past the old end
void DynArray_Resize24(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebx);  // 0017BD20 push ebx
    c.ebx = R32(c.esp + 0x8u);  // 0017BD21 mov ebx, [esp+0x08]
    Push(c, c.esi);  // 0017BD25 push esi
    c.esi = c.ecx;  // 0017BD26 mov esi, ecx
    if (c.ebx > R32(c.esi + 0x4u)) goto loc_0017BDB7;  // 0017BD2B jnbe 0x0017BDB7
    c.eax = R32(c.esi + 0x8u);  // 0017BD31 mov eax, [esi+0x08]
    if (c.ebx <= c.eax) goto loc_0017BE29;  // 0017BD36 jbe 0x0017BE29
    c.ecx = R32(c.esi);  // 0017BD3C mov ecx, [esi]
    c.eax = c.eax + c.eax * 2;  // 0017BD3E lea eax, [eax+eax*2]
    c.edx = c.ebx + c.ebx * 2;  // 0017BD41 lea edx, [ebx+ebx*2]
    c.eax = c.ecx + c.eax * 8;  // 0017BD44 lea eax, [ecx+eax*8]
    c.edx = c.ecx + c.edx * 8;  // 0017BD47 lea edx, [ecx+edx*8]
    if (c.eax == c.edx) goto loc_0017BE29;  // 0017BD4C jz 0x0017BE29
    c.ecx = c.eax + 0x14u;  // 0017BD52 lea ecx, [eax+0x14]
loc_0017BD55:
    if (c.eax != 0) {  // 0017BD57 jz 0x0017BDA5
        LoadSS(c, 0, R32(0x922EB8u));  // 0017BD59 movss xmm0, dword ptr [0x00922EB8]
        W32(c.eax, c.xmm[0].u[0]);  // 0017BD61 movss [eax], xmm0
        LoadSS(c, 0, R32(0x922EB8u));  // 0017BD65 movss xmm0, dword ptr [0x00922EB8]
        W32(c.ecx - 0x10u, c.xmm[0].u[0]);  // 0017BD6D movss [ecx-0x10], xmm0
        LoadSS(c, 0, R32(0x922EB8u));  // 0017BD72 movss xmm0, dword ptr [0x00922EB8]
        W32(c.ecx - 0xCu, c.xmm[0].u[0]);  // 0017BD7A movss [ecx-0x0C], xmm0
        LoadSS(c, 0, R32(0x922EB8u));  // 0017BD7F movss xmm0, dword ptr [0x00922EB8]
        W32(c.ecx - 0x8u, c.xmm[0].u[0]);  // 0017BD87 movss [ecx-0x08], xmm0
        LoadSS(c, 0, R32(0x922EB8u));  // 0017BD8C movss xmm0, dword ptr [0x00922EB8]
        W32(c.ecx - 0x4u, c.xmm[0].u[0]);  // 0017BD94 movss [ecx-0x04], xmm0
        LoadSS(c, 0, R32(0x922EB8u));  // 0017BD99 movss xmm0, dword ptr [0x00922EB8]
        W32(c.ecx, c.xmm[0].u[0]);  // 0017BDA1 movss [ecx], xmm0
    }
    c.eax = c.eax + 0x18u;  // 0017BDA5 add eax, 0x18
    c.ecx = c.ecx + 0x18u;  // 0017BDA8 add ecx, 0x18
    if (c.eax != c.edx) goto loc_0017BD55;  // 0017BDAD jnz 0x0017BD55
    W32(c.esi + 0x8u, c.ebx);  // 0017BDAF mov [esi+0x08], ebx
    c.esi = Pop(c);  // 0017BDB2 pop esi
    c.ebx = Pop(c);  // 0017BDB3 pop ebx
    return Ret(c, 0x8);  // 0017BDB4 ret 0x08
loc_0017BDB7:
    c.eax = R32(c.esp + 0x10u);  // 0017BDB7 mov eax, [esp+0x10]
    Push(c, c.edi);  // 0017BDBB push edi
    Push(c, c.eax);  // 0017BDBC push eax
    c.ecx = c.esi;  // 0017BDBD mov ecx, esi
    CallAt(c, 0x0045A2A0, 0x0017BDC4);  // 0017BDBF call 0x0045A2A0
    c.edi = c.eax;  // 0017BDC4 mov edi, eax
    c.edx = 0u;  // 0017BDC6 xor edx, edx
    c.eax = 0u;  // 0017BDC8 xor eax, eax
    Push(c, c.ebp);  // 0017BDCA push ebp
    goto loc_0017BDD0;  // 0017BDCB jmp 0x0017BDD0
loc_0017BDD0:
    c.ecx = R32(c.esi + 0x8u);  // 0017BDD0 mov ecx, [esi+0x08]
    if (c.ecx >= c.ebx) c.ecx = c.ebx;  // 0017BDD3 cmp ecx, ebx; 0017BDD5 cmovnb ecx, ebx
    if (c.edx < c.ecx) {  // 0017BDDA jnb 0x0017BE0F
        c.ecx = R32(c.esi);  // 0017BDDC mov ecx, [esi]
        c.ecx = c.ecx + c.eax;  // 0017BDDE add ecx, eax
        c.ebp = R32(c.ecx);  // 0017BDE0 mov ebp, [ecx]
        c.ebx = c.eax + c.edi * 1;  // 0017BDE2 lea ebx, [eax+edi*1]
        W32(c.ebx, c.ebp);  // 0017BDE5 mov [ebx], ebp
        c.ebp = R32(c.ecx + 0x4u);  // 0017BDE7 mov ebp, [ecx+0x04]
        W32(c.ebx + 0x4u, c.ebp);  // 0017BDEA mov [ebx+0x04], ebp
        c.ebp = R32(c.ecx + 0x8u);  // 0017BDED mov ebp, [ecx+0x08]
        W32(c.ebx + 0x8u, c.ebp);  // 0017BDF0 mov [ebx+0x08], ebp
        c.ebp = R32(c.ecx + 0xCu);  // 0017BDF3 mov ebp, [ecx+0x0C]
        W32(c.ebx + 0xCu, c.ebp);  // 0017BDF6 mov [ebx+0x0C], ebp
        c.ebp = R32(c.ecx + 0x10u);  // 0017BDF9 mov ebp, [ecx+0x10]
        W32(c.ebx + 0x10u, c.ebp);  // 0017BDFC mov [ebx+0x10], ebp
        c.ecx = R32(c.ecx + 0x14u);  // 0017BDFF mov ecx, [ecx+0x14]
        W32(c.ebx + 0x14u, c.ecx);  // 0017BE02 mov [ebx+0x14], ecx
        c.ebx = R32(c.esp + 0x14u);  // 0017BE05 mov ebx, [esp+0x14]
        c.edx = c.edx + 1u;  // 0017BE09 inc edx
        c.eax = c.eax + 0x18u;  // 0017BE0A add eax, 0x18
        goto loc_0017BDD0;  // 0017BE0D jmp 0x0017BDD0
    }
    c.eax = R32(c.esi);  // 0017BE0F mov eax, [esi]
    ua = c.eax;
    c.ebp = Pop(c);  // 0017BE13 pop ebp
    if (ua != 0) {  // 0017BE14 jz 0x0017BE1F
        Push(c, c.eax);  // 0017BE16 push eax
        CallAt(c, 0x002F5E10, 0x0017BE1C);  // 0017BE17 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0017BE1C add esp, 0x04
    }
    c.edx = R32(c.esp + 0x14u);  // 0017BE1F mov edx, [esp+0x14]
    W32(c.esi, c.edi);  // 0017BE23 mov [esi], edi
    W32(c.esi + 0x4u, c.edx);  // 0017BE25 mov [esi+0x04], edx
    c.edi = Pop(c);  // 0017BE28 pop edi
loc_0017BE29:
    W32(c.esi + 0x8u, c.ebx);  // 0017BE29 mov [esi+0x08], ebx
    c.esi = Pop(c);  // 0017BE2C pop esi
    c.ebx = Pop(c);  // 0017BE2D pop ebx
    return Ret(c, 0x8);  // 0017BE2E ret 0x08
}

// DynArray_Resize8 (0017BFB0): (ecx array, n): resizes a dynamic array of 8-byte elements (0x45A330)
void DynArray_Resize8(X86Context& c) {
    Push(c, c.ebp);  // 0017BFB0 push ebp
    c.ebp = R32(c.esp + 0x8u);  // 0017BFB1 mov ebp, [esp+0x08]
    Push(c, c.esi);  // 0017BFB5 push esi
    c.esi = c.ecx;  // 0017BFB6 mov esi, ecx
    if (c.ebp > R32(c.esi + 0x4u)) goto loc_0017BFF2;  // 0017BFBB jnbe 0x0017BFF2
    c.eax = R32(c.esi + 0x8u);  // 0017BFBD mov eax, [esi+0x08]
    if (c.ebp <= c.eax) goto loc_0017C039;  // 0017BFC2 jbe 0x0017C039
    c.ecx = R32(c.esi);  // 0017BFC4 mov ecx, [esi]
    c.eax = c.ecx + c.eax * 8;  // 0017BFC6 lea eax, [ecx+eax*8]
    c.ecx = c.ecx + c.ebp * 8;  // 0017BFC9 lea ecx, [ecx+ebp*8]
    if (c.eax == c.ecx) goto loc_0017C039;  // 0017BFCE jz 0x0017C039
loc_0017BFD0:
    if (c.eax != 0) {  // 0017BFD2 jz 0x0017BFE3
        W32(c.eax, 0x0u);  // 0017BFD4 mov dword ptr [eax], 0x00
        SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 0017BFDA mov dl, byte ptr [0x00922ED0]
        W8(c.eax + 0x4u, uint8_t((c.edx & 0xFF)));  // 0017BFE0 mov byte ptr [eax+0x04], dl
    }
    c.eax = c.eax + 0x8u;  // 0017BFE3 add eax, 0x08
    if (c.eax != c.ecx) goto loc_0017BFD0;  // 0017BFE8 jnz 0x0017BFD0
    W32(c.esi + 0x8u, c.ebp);  // 0017BFEA mov [esi+0x08], ebp
    c.esi = Pop(c);  // 0017BFED pop esi
    c.ebp = Pop(c);  // 0017BFEE pop ebp
    return Ret(c, 0x8);  // 0017BFEF ret 0x08
loc_0017BFF2:
    Push(c, c.ebx);  // 0017BFF2 push ebx
    c.ebx = R32(c.esp + 0x14u);  // 0017BFF3 mov ebx, [esp+0x14]
    Push(c, c.edi);  // 0017BFF7 push edi
    Push(c, c.ebx);  // 0017BFF8 push ebx
    c.ecx = c.esi;  // 0017BFF9 mov ecx, esi
    CallAt(c, 0x0045A330, 0x0017C000);  // 0017BFFB call 0x0045A330
    c.edi = c.eax;  // 0017C000 mov edi, eax
    c.eax = 0u;  // 0017C002 xor eax, eax
loc_0017C004:
    c.ecx = R32(c.esi + 0x8u);  // 0017C004 mov ecx, [esi+0x08]
    if (c.ecx >= c.ebp) c.ecx = c.ebp;  // 0017C007 cmp ecx, ebp; 0017C009 cmovnb ecx, ebp
    if (c.eax < c.ecx) {  // 0017C00E jnb 0x0017C023
        c.ecx = R32(c.esi);  // 0017C010 mov ecx, [esi]
        c.edx = R32(c.ecx + c.eax * 8);  // 0017C012 mov edx, [ecx+eax*8]
        W32(c.edi + c.eax * 8, c.edx);  // 0017C015 mov [edi+eax*8], edx
        c.ecx = R32(c.ecx + c.eax * 8 + 0x4u);  // 0017C018 mov ecx, [ecx+eax*8+0x04]
        W32(c.edi + c.eax * 8 + 0x4u, c.ecx);  // 0017C01C mov [edi+eax*8+0x04], ecx
        c.eax = c.eax + 1u;  // 0017C020 inc eax
        goto loc_0017C004;  // 0017C021 jmp 0x0017C004
    }
    c.eax = R32(c.esi);  // 0017C023 mov eax, [esi]
    if (c.eax != 0) {  // 0017C027 jz 0x0017C032
        Push(c, c.eax);  // 0017C029 push eax
        CallAt(c, 0x002F5E10, 0x0017C02F);  // 0017C02A call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0017C02F add esp, 0x04
    }
    W32(c.esi, c.edi);  // 0017C032 mov [esi], edi
    c.edi = Pop(c);  // 0017C034 pop edi
    W32(c.esi + 0x4u, c.ebx);  // 0017C035 mov [esi+0x04], ebx
    c.ebx = Pop(c);  // 0017C038 pop ebx
loc_0017C039:
    W32(c.esi + 0x8u, c.ebp);  // 0017C039 mov [esi+0x08], ebp
    c.esi = Pop(c);  // 0017C03C pop esi
    c.ebp = Pop(c);  // 0017C03D pop ebp
    return Ret(c, 0x8);  // 0017C03E ret 0x08
}

// DynArray_ResizeHashMap (0017EEC0): (ecx array, n): resizes a dynamic array of hash maps: the store grown, maps constructed (0x17EC50) or destroyed (0x45EBE0)
void DynArray_ResizeHashMap(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0017EEC0 push 0xFFFFFFFF
    Push(c, 0x36F711u);  // 0017EEC2 push 0x36F711
    c.eax = R32(c.fs_base);  // 0017EEC7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0017EECD push eax
    W32(c.fs_base, c.esp);  // 0017EECE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0017EED5 push ecx
    Push(c, c.ebx);  // 0017EED6 push ebx
    Push(c, c.ebp);  // 0017EED7 push ebp
    c.ebp = R32(c.esp + 0x1Cu);  // 0017EED8 mov ebp, [esp+0x1C]
    Push(c, c.esi);  // 0017EEDC push esi
    Push(c, c.edi);  // 0017EEDD push edi
    c.edi = c.ecx;  // 0017EEDE mov edi, ecx
    if (c.ebp > R32(c.edi + 0x4u)) goto loc_0017EF79;  // 0017EEE3 jnbe 0x0017EF79
    c.eax = R32(c.edi + 0x8u);  // 0017EEE9 mov eax, [edi+0x08]
    if (c.ebp <= c.eax) goto loc_0017EF49;  // 0017EEEE jbe 0x0017EF49
    c.ecx = R32(c.edi);  // 0017EEF0 mov ecx, [edi]
    c.eax = c.eax + c.eax * 4;  // 0017EEF2 lea eax, [eax+eax*4]
    c.edx = c.ebp + c.ebp * 4;  // 0017EEF5 lea edx, [ebp+ebp*4]
    c.esi = c.ecx + c.eax * 8;  // 0017EEF9 lea esi, [ecx+eax*8]
    c.ebx = c.ecx + c.edx * 8;  // 0017EEFC lea ebx, [ecx+edx*8]
    ua = c.esi; ub = c.ebx;
    W32(c.esp + 0x28u, c.esi);  // 0017EF01 mov [esp+0x28], esi
    if (ua == ub) goto loc_0017EFFB;  // 0017EF05 jz 0x0017EFFB
    goto loc_0017EF10;  // 0017EF0B jmp 0x0017EF10
loc_0017EF10:
    W32(c.esp + 0x24u, c.esi);  // 0017EF10 mov [esp+0x24], esi
    ua = c.esi;
    W32(c.esp + 0x1Cu, 0x0u);  // 0017EF16 mov dword ptr [esp+0x1C], 0x00
    if (ua != 0) {  // 0017EF1E jz 0x0017EF31
        c.eax = c.esp + 0x28u;  // 0017EF20 lea eax, [esp+0x28]
        Push(c, c.eax);  // 0017EF24 push eax
        c.ecx = c.esp + 0x2Cu;  // 0017EF25 lea ecx, [esp+0x2C]
        Push(c, c.ecx);  // 0017EF29 push ecx
        c.ecx = c.esi;  // 0017EF2A mov ecx, esi
        CallAt(c, 0x0045F8B0, 0x0017EF31);  // 0017EF2C call 0x0045F8B0
    }
    c.esi = c.esi + 0x28u;  // 0017EF31 add esi, 0x28
    ua = c.esi; ub = c.ebx;
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 0017EF36 mov dword ptr [esp+0x1C], 0xFFFFFFFF
    W32(c.esp + 0x28u, c.esi);  // 0017EF3E mov [esp+0x28], esi
    if (ua != ub) goto loc_0017EF10;  // 0017EF42 jnz 0x0017EF10
    goto loc_0017EFFB;  // 0017EF44 jmp 0x0017EFFB
loc_0017EF49:
    if (c.ebp >= c.eax) goto loc_0017EFFB;  // 0017EF49 jnb 0x0017EFFB (the flags of the compare before the jbe at 0017EEEE: equal)
    c.ecx = R32(c.edi);  // 0017EF4F mov ecx, [edi]
    c.edx = c.ebp + c.ebp * 4;  // 0017EF51 lea edx, [ebp+ebp*4]
    c.eax = c.eax + c.eax * 4;  // 0017EF55 lea eax, [eax+eax*4]
    c.esi = c.ecx + c.edx * 8;  // 0017EF58 lea esi, [ecx+edx*8]
    c.ebx = c.ecx + c.eax * 8;  // 0017EF5B lea ebx, [ecx+eax*8]
    if (c.esi == c.ebx) goto loc_0017EFFB;  // 0017EF60 jz 0x0017EFFB
loc_0017EF66:
    c.ecx = c.esi;  // 0017EF66 mov ecx, esi
    CallAt(c, 0x0045EBE0, 0x0017EF6D);  // 0017EF68 call 0x0045EBE0
    c.esi = c.esi + 0x28u;  // 0017EF6D add esi, 0x28
    if (c.esi != c.ebx) goto loc_0017EF66;  // 0017EF72 jnz 0x0017EF66
    goto loc_0017EFFB;  // 0017EF74 jmp 0x0017EFFB
loc_0017EF79:
    c.ecx = R32(c.esp + 0x28u);  // 0017EF79 mov ecx, [esp+0x28]
    Push(c, c.ecx);  // 0017EF7D push ecx
    c.ecx = c.edi;  // 0017EF7E mov ecx, edi
    CallAt(c, 0x0017EC50, 0x0017EF85);  // 0017EF80 call 0x0017EC50
    c.ebx = 0u;  // 0017EF85 xor ebx, ebx
    W32(c.esp + 0x10u, c.eax);  // 0017EF87 mov [esp+0x10], eax
    W32(c.esp + 0x24u, c.ebx);  // 0017EF8B mov [esp+0x24], ebx
    c.esi = c.eax;  // 0017EF8F mov esi, eax
loc_0017EF91:
    c.eax = R32(c.edi + 0x8u);  // 0017EF91 mov eax, [edi+0x08]
    c.ecx = R32(c.esp + 0x24u);  // 0017EF94 mov ecx, [esp+0x24]
    if (c.eax >= c.ebp) c.eax = c.ebp;  // cmp eax, ebp; cmovnb eax, ebp
    if (c.ecx < c.eax) {  // 0017EF9F jnb 0x0017EFC2
        c.eax = R32(c.edi);  // 0017EFA1 mov eax, [edi]
        c.eax = c.eax + c.ebx;  // 0017EFA3 add eax, ebx
        if (c.esi != c.eax) {  // 0017EFA7 jz 0x0017EFB1
            Push(c, c.eax);  // 0017EFA9 push eax
            c.ecx = c.esi;  // 0017EFAA mov ecx, esi
            CallAt(c, 0x0045F650, 0x0017EFB1);  // 0017EFAC call 0x0045F650
        }
        c.edx = R32(c.esp + 0x24u);  // 0017EFB1 mov edx, [esp+0x24]
        c.edx = c.edx + 1u;  // 0017EFB5 inc edx
        c.ebx = c.ebx + 0x28u;  // 0017EFB6 add ebx, 0x28
        W32(c.esp + 0x24u, c.edx);  // 0017EFB9 mov [esp+0x24], edx
        c.esi = c.esi + 0x28u;  // 0017EFBD add esi, 0x28
        goto loc_0017EF91;  // 0017EFC0 jmp 0x0017EF91
    }
    c.esi = R32(c.edi);  // 0017EFC2 mov esi, [edi]
    if (c.esi == 0) goto loc_0017EFEE;  // 0017EFC6 jz 0x0017EFEE
    c.eax = R32(c.edi + 0x8u);  // 0017EFC8 mov eax, [edi+0x08]
    c.edx = c.eax + c.eax * 4;  // 0017EFCB lea edx, [eax+eax*4]
    c.ebx = c.esi + c.edx * 8;  // 0017EFCE lea ebx, [esi+edx*8]
    if (c.esi == c.ebx) goto loc_0017EFE3;  // 0017EFD3 jz 0x0017EFE3
loc_0017EFD5:
    c.ecx = c.esi;  // 0017EFD5 mov ecx, esi
    CallAt(c, 0x0045EBE0, 0x0017EFDC);  // 0017EFD7 call 0x0045EBE0
    c.esi = c.esi + 0x28u;  // 0017EFDC add esi, 0x28
    if (c.esi != c.ebx) goto loc_0017EFD5;  // 0017EFE1 jnz 0x0017EFD5
loc_0017EFE3:
    c.eax = R32(c.edi);  // 0017EFE3 mov eax, [edi]
    Push(c, c.eax);  // 0017EFE5 push eax
    CallAt(c, 0x002F5E10, 0x0017EFEB);  // 0017EFE6 call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 0017EFEB add esp, 0x04
loc_0017EFEE:
    c.ecx = R32(c.esp + 0x10u);  // 0017EFEE mov ecx, [esp+0x10]
    c.edx = R32(c.esp + 0x28u);  // 0017EFF2 mov edx, [esp+0x28]
    W32(c.edi, c.ecx);  // 0017EFF6 mov [edi], ecx
    W32(c.edi + 0x4u, c.edx);  // 0017EFF8 mov [edi+0x04], edx
loc_0017EFFB:
    c.ecx = R32(c.esp + 0x14u);  // 0017EFFB mov ecx, [esp+0x14]
    W32(c.edi + 0x8u, c.ebp);  // 0017EFFF mov [edi+0x08], ebp
    c.edi = Pop(c);  // 0017F002 pop edi
    c.esi = Pop(c);  // 0017F003 pop esi
    c.ebp = Pop(c);  // 0017F004 pop ebp
    c.ebx = Pop(c);  // 0017F005 pop ebx
    W32(c.fs_base, c.ecx);  // 0017F006 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0017F00D add esp, 0x10
    return Ret(c, 0x8);  // 0017F010 ret 0x08
}

// DynArray_ResizeHashMap_2 (0017F0D0): as DynArray_ResizeHashMap for a second map type
void DynArray_ResizeHashMap_2(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0017F0D0 push 0xFFFFFFFF
    Push(c, 0x36F711u);  // 0017F0D2 push 0x36F711
    c.eax = R32(c.fs_base);  // 0017F0D7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0017F0DD push eax
    W32(c.fs_base, c.esp);  // 0017F0DE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0017F0E5 push ecx
    Push(c, c.ebx);  // 0017F0E6 push ebx
    Push(c, c.ebp);  // 0017F0E7 push ebp
    c.ebp = R32(c.esp + 0x1Cu);  // 0017F0E8 mov ebp, [esp+0x1C]
    Push(c, c.esi);  // 0017F0EC push esi
    Push(c, c.edi);  // 0017F0ED push edi
    c.edi = c.ecx;  // 0017F0EE mov edi, ecx
    if (c.ebp > R32(c.edi + 0x4u)) goto loc_0017F189;  // 0017F0F3 jnbe 0x0017F189
    c.eax = R32(c.edi + 0x8u);  // 0017F0F9 mov eax, [edi+0x08]
    if (c.ebp <= c.eax) goto loc_0017F159;  // 0017F0FE jbe 0x0017F159
    c.ecx = R32(c.edi);  // 0017F100 mov ecx, [edi]
    c.eax = c.eax + c.eax * 4;  // 0017F102 lea eax, [eax+eax*4]
    c.edx = c.ebp + c.ebp * 4;  // 0017F105 lea edx, [ebp+ebp*4]
    c.esi = c.ecx + c.eax * 8;  // 0017F109 lea esi, [ecx+eax*8]
    c.ebx = c.ecx + c.edx * 8;  // 0017F10C lea ebx, [ecx+edx*8]
    ua = c.esi; ub = c.ebx;
    W32(c.esp + 0x28u, c.esi);  // 0017F111 mov [esp+0x28], esi
    if (ua == ub) goto loc_0017F20B;  // 0017F115 jz 0x0017F20B
    goto loc_0017F120;  // 0017F11B jmp 0x0017F120
loc_0017F120:
    W32(c.esp + 0x24u, c.esi);  // 0017F120 mov [esp+0x24], esi
    ua = c.esi;
    W32(c.esp + 0x1Cu, 0x0u);  // 0017F126 mov dword ptr [esp+0x1C], 0x00
    if (ua != 0) {  // 0017F12E jz 0x0017F141
        c.eax = c.esp + 0x28u;  // 0017F130 lea eax, [esp+0x28]
        Push(c, c.eax);  // 0017F134 push eax
        c.ecx = c.esp + 0x2Cu;  // 0017F135 lea ecx, [esp+0x2C]
        Push(c, c.ecx);  // 0017F139 push ecx
        c.ecx = c.esi;  // 0017F13A mov ecx, esi
        CallAt(c, 0x0045FC30, 0x0017F141);  // 0017F13C call 0x0045FC30
    }
    c.esi = c.esi + 0x28u;  // 0017F141 add esi, 0x28
    ua = c.esi; ub = c.ebx;
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 0017F146 mov dword ptr [esp+0x1C], 0xFFFFFFFF
    W32(c.esp + 0x28u, c.esi);  // 0017F14E mov [esp+0x28], esi
    if (ua != ub) goto loc_0017F120;  // 0017F152 jnz 0x0017F120
    goto loc_0017F20B;  // 0017F154 jmp 0x0017F20B
loc_0017F159:
    if (c.ebp >= c.eax) goto loc_0017F20B;  // 0017F159 jnb 0x0017F20B (the flags of the compare before the jbe at 0017F0FE: equal)
    c.ecx = R32(c.edi);  // 0017F15F mov ecx, [edi]
    c.edx = c.ebp + c.ebp * 4;  // 0017F161 lea edx, [ebp+ebp*4]
    c.eax = c.eax + c.eax * 4;  // 0017F165 lea eax, [eax+eax*4]
    c.esi = c.ecx + c.edx * 8;  // 0017F168 lea esi, [ecx+edx*8]
    c.ebx = c.ecx + c.eax * 8;  // 0017F16B lea ebx, [ecx+eax*8]
    if (c.esi == c.ebx) goto loc_0017F20B;  // 0017F170 jz 0x0017F20B
loc_0017F176:
    c.ecx = c.esi;  // 0017F176 mov ecx, esi
    CallAt(c, 0x0045EC50, 0x0017F17D);  // 0017F178 call 0x0045EC50
    c.esi = c.esi + 0x28u;  // 0017F17D add esi, 0x28
    if (c.esi != c.ebx) goto loc_0017F176;  // 0017F182 jnz 0x0017F176
    goto loc_0017F20B;  // 0017F184 jmp 0x0017F20B
loc_0017F189:
    c.ecx = R32(c.esp + 0x28u);  // 0017F189 mov ecx, [esp+0x28]
    Push(c, c.ecx);  // 0017F18D push ecx
    c.ecx = c.edi;  // 0017F18E mov ecx, edi
    CallAt(c, 0x0017ECE0, 0x0017F195);  // 0017F190 call 0x0017ECE0
    c.ebx = 0u;  // 0017F195 xor ebx, ebx
    W32(c.esp + 0x10u, c.eax);  // 0017F197 mov [esp+0x10], eax
    W32(c.esp + 0x24u, c.ebx);  // 0017F19B mov [esp+0x24], ebx
    c.esi = c.eax;  // 0017F19F mov esi, eax
loc_0017F1A1:
    c.eax = R32(c.edi + 0x8u);  // 0017F1A1 mov eax, [edi+0x08]
    c.ecx = R32(c.esp + 0x24u);  // 0017F1A4 mov ecx, [esp+0x24]
    if (c.eax >= c.ebp) c.eax = c.ebp;  // cmp eax, ebp; cmovnb eax, ebp
    if (c.ecx < c.eax) {  // 0017F1AF jnb 0x0017F1D2
        c.eax = R32(c.edi);  // 0017F1B1 mov eax, [edi]
        c.eax = c.eax + c.ebx;  // 0017F1B3 add eax, ebx
        if (c.esi != c.eax) {  // 0017F1B7 jz 0x0017F1C1
            Push(c, c.eax);  // 0017F1B9 push eax
            c.ecx = c.esi;  // 0017F1BA mov ecx, esi
            CallAt(c, 0x0045F760, 0x0017F1C1);  // 0017F1BC call 0x0045F760
        }
        c.edx = R32(c.esp + 0x24u);  // 0017F1C1 mov edx, [esp+0x24]
        c.edx = c.edx + 1u;  // 0017F1C5 inc edx
        c.ebx = c.ebx + 0x28u;  // 0017F1C6 add ebx, 0x28
        W32(c.esp + 0x24u, c.edx);  // 0017F1C9 mov [esp+0x24], edx
        c.esi = c.esi + 0x28u;  // 0017F1CD add esi, 0x28
        goto loc_0017F1A1;  // 0017F1D0 jmp 0x0017F1A1
    }
    c.esi = R32(c.edi);  // 0017F1D2 mov esi, [edi]
    if (c.esi == 0) goto loc_0017F1FE;  // 0017F1D6 jz 0x0017F1FE
    c.eax = R32(c.edi + 0x8u);  // 0017F1D8 mov eax, [edi+0x08]
    c.edx = c.eax + c.eax * 4;  // 0017F1DB lea edx, [eax+eax*4]
    c.ebx = c.esi + c.edx * 8;  // 0017F1DE lea ebx, [esi+edx*8]
    if (c.esi == c.ebx) goto loc_0017F1F3;  // 0017F1E3 jz 0x0017F1F3
loc_0017F1E5:
    c.ecx = c.esi;  // 0017F1E5 mov ecx, esi
    CallAt(c, 0x0045EC50, 0x0017F1EC);  // 0017F1E7 call 0x0045EC50
    c.esi = c.esi + 0x28u;  // 0017F1EC add esi, 0x28
    if (c.esi != c.ebx) goto loc_0017F1E5;  // 0017F1F1 jnz 0x0017F1E5
loc_0017F1F3:
    c.eax = R32(c.edi);  // 0017F1F3 mov eax, [edi]
    Push(c, c.eax);  // 0017F1F5 push eax
    CallAt(c, 0x002F5E10, 0x0017F1FB);  // 0017F1F6 call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 0017F1FB add esp, 0x04
loc_0017F1FE:
    c.ecx = R32(c.esp + 0x10u);  // 0017F1FE mov ecx, [esp+0x10]
    c.edx = R32(c.esp + 0x28u);  // 0017F202 mov edx, [esp+0x28]
    W32(c.edi, c.ecx);  // 0017F206 mov [edi], ecx
    W32(c.edi + 0x4u, c.edx);  // 0017F208 mov [edi+0x04], edx
loc_0017F20B:
    c.ecx = R32(c.esp + 0x14u);  // 0017F20B mov ecx, [esp+0x14]
    W32(c.edi + 0x8u, c.ebp);  // 0017F20F mov [edi+0x08], ebp
    c.edi = Pop(c);  // 0017F212 pop edi
    c.esi = Pop(c);  // 0017F213 pop esi
    c.ebp = Pop(c);  // 0017F214 pop ebp
    c.ebx = Pop(c);  // 0017F215 pop ebx
    W32(c.fs_base, c.ecx);  // 0017F216 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0017F21D add esp, 0x10
    return Ret(c, 0x8);  // 0017F220 ret 0x08
}

}  // namespace
}  // namespace
DECOMP_FUNC(0017BD20) { decomp::DynArray_Resize24(ctx); }
DECOMP_FUNC(0017BFB0) { decomp::DynArray_Resize8(ctx); }
DECOMP_FUNC(0017EEC0) { decomp::DynArray_ResizeHashMap(ctx); }
DECOMP_FUNC(0017F0D0) { decomp::DynArray_ResizeHashMap_2(ctx); }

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

// FS_InitPackBuffers (0028C490): the file system's buffers: the config (1 KB blocks, 32, 3) sized (File_SetConfig) and allocated (Z_Malloc, 0x95f63c), the file system started (File_InitSystem), the device of 0x95f6f4 asked for its sector sizes (File_GetDeviceInfoForBit) and the largest of the three kept at 0x8d9d44
void FS_InitPackBuffers(X86Context& c) {
    c.esp = c.esp - 0x20u;  // 0028C490 sub esp, 0x20
    c.eax = 0x400u;  // 0028C493 mov eax, 0x400
    W32(c.esp + 0xCu, c.eax);  // 0028C498 mov [esp+0x0C], eax
    W32(c.esp + 0x14u, c.eax);  // 0028C49C mov [esp+0x14], eax
    c.eax = c.esp + 0xCu;  // 0028C4A0 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 0028C4A4 push eax
    W32(c.esp + 0x14u, 0x20u);  // 0028C4A5 mov dword ptr [esp+0x14], 0x20
    W32(c.esp + 0x1Cu, 0x3u);  // 0028C4AD mov dword ptr [esp+0x1C], 0x03
    W32(c.esp + 0x20u, 0x0u);  // 0028C4B5 mov dword ptr [esp+0x20], 0x00
    CallAt(c, 0x000C9880, 0x0028C4C2);  // 0028C4BD call 0x000C9880
    Push(c, c.eax);  // 0028C4C2 push eax
    CallAt(c, 0x00042C10, 0x0028C4C8);  // 0028C4C3 call 0x00042C10
    Push(c, c.eax);  // 0028C4C8 push eax
    W32(0x95F63Cu, c.eax);  // 0028C4C9 mov [0x0095F63C], eax
    CallAt(c, 0x000CAD40, 0x0028C4D3);  // 0028C4CE call 0x000CAD40
    c.edx = R32(0x95F6F4u);  // 0028C4D3 mov edx, [0x0095F6F4]
    c.ecx = c.esp + 0xCu;  // 0028C4D9 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0028C4DD push ecx
    Push(c, c.edx);  // 0028C4DE push edx
    CallAt(c, 0x000C9940, 0x0028C4E4);  // 0028C4DF call 0x000C9940
    c.eax = R32(c.esp + 0x14u);  // 0028C4E4 mov eax, [esp+0x14]
    c.ecx = R32(c.esp + 0x18u);  // 0028C4E8 mov ecx, [esp+0x18]
    c.esp = c.esp + 0x14u;  // 0028C4EC add esp, 0x14
    Push(c, c.esi);  // 0028C4F1 push esi
    c.esi = R32(c.esp + 0xCu);  // 0028C4F2 mov esi, [esp+0x0C]
    c.edx = c.eax;  // 0028C4F6 mov edx, eax
    if (c.eax <= c.ecx) c.edx = c.ecx;  // 0028C4EF cmp eax, ecx; 0028C4F8 cmovbe edx, ecx
    if (c.edx > c.esi) {  // 0028C4FD jbe 0x0028C518
        if (c.eax > c.ecx) {  // 0028C501 jbe 0x0028C50D
            W32(0x8D9D44u, c.eax);  // 0028C503 mov [0x008D9D44], eax
            c.esi = Pop(c);  // 0028C508 pop esi
            c.esp = c.esp + 0x20u;  // 0028C509 add esp, 0x20
            return Ret(c);  // 0028C50C ret
        }
        W32(0x8D9D44u, c.ecx);  // 0028C50D mov [0x008D9D44], ecx
        c.esi = Pop(c);  // 0028C513 pop esi
        c.esp = c.esp + 0x20u;  // 0028C514 add esp, 0x20
        return Ret(c);  // 0028C517 ret
    }
    W32(0x8D9D44u, c.esi);  // 0028C518 mov [0x008D9D44], esi
    c.esi = Pop(c);  // 0028C51E pop esi
    c.esp = c.esp + 0x20u;  // 0028C51F add esp, 0x20
    return Ret(c);  // 0028C522 ret
}

// FS_Printf (0029AAC0): (f, fmt, ...): the arguments formatted (_vsprintf) into a 4 KB frame buffer (_chkstk) and written to the file f (FS_Write) by its length
void FS_Printf(X86Context& c) {
    c.eax = 0x1000u;  // 0029AAC0 mov eax, 0x1000
    CallAt(c, 0x001F0FB0, 0x0029AACA);  // 0029AAC5 call 0x001F0FB0
    c.ecx = R32(c.esp + 0x1008u);  // 0029AACA mov ecx, [esp+0x1008]
    c.eax = c.esp + 0x100Cu;  // 0029AAD1 lea eax, [esp+0x100C]
    Push(c, c.eax);  // 0029AAD8 push eax
    Push(c, c.ecx);  // 0029AAD9 push ecx
    c.edx = c.esp + 0x8u;  // 0029AADA lea edx, [esp+0x08]
    Push(c, c.edx);  // 0029AADE push edx
    CallAt(c, 0x001EEA95, 0x0029AAE4);  // 0029AADF call 0x001EEA95
    c.eax = c.esp + 0xCu;  // 0029AAE4 lea eax, [esp+0x0C]
    c.esp = c.esp + 0xCu;  // 0029AAE8 add esp, 0x0C
    c.edx = c.eax + 0x1u;  // 0029AAEB lea edx, [eax+0x01]
    c.edi = c.edi;  // 0029AAEE mov edi, edi
loc_0029AAF0:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0029AAF0 mov cl, byte ptr [eax]
    c.eax = c.eax + 1u;  // 0029AAF2 inc eax
    if ((c.ecx & 0xFF) != 0) goto loc_0029AAF0;  // 0029AAF5 jnz 0x0029AAF0
    c.ecx = R32(c.esp + 0x1004u);  // 0029AAF7 mov ecx, [esp+0x1004]
    c.eax = c.eax - c.edx;  // 0029AAFE sub eax, edx
    Push(c, c.ecx);  // 0029AB00 push ecx
    Push(c, c.eax);  // 0029AB01 push eax
    c.edx = c.esp + 0x8u;  // 0029AB02 lea edx, [esp+0x08]
    Push(c, c.edx);  // 0029AB06 push edx
    CallAt(c, 0x00297A60, 0x0029AB0C);  // 0029AB07 call 0x00297A60
    c.esp = c.esp + 0x100Cu;  // 0029AB0C add esp, 0x100C
    return Ret(c);  // 0029AB12 ret
}

// Com_PushAllRealEvents (0029C620): every pending real event (Com_GetRealEvent, 24 bytes into a frame copy) pushed to the event queue (Com_PushEvent) until one of type 0
void Com_PushAllRealEvents(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0x30u;  // 0029C620 sub esp, 0x30
    Push(c, c.ebx);  // 0029C623 push ebx
    c.ebx = c.esp + 0x1Cu;  // 0029C624 lea ebx, [esp+0x1C]
    CallAt(c, 0x00299890, 0x0029C62D);  // 0029C628 call 0x00299890
    c.edx = R32(c.eax + 0x8u);  // 0029C62D mov edx, [eax+0x08]
    c.ecx = R32(c.eax);  // 0029C630 mov ecx, [eax]
    W32(c.esp + 0xCu, c.edx);  // 0029C632 mov [esp+0x0C], edx
    c.edx = R32(c.eax + 0xCu);  // 0029C636 mov edx, [eax+0x0C]
    W32(c.esp + 0x4u, c.ecx);  // 0029C639 mov [esp+0x04], ecx
    c.ecx = R32(c.eax + 0x4u);  // 0029C63D mov ecx, [eax+0x04]
    ua = c.ecx;
    W32(c.esp + 0x10u, c.edx);  // 0029C642 mov [esp+0x10], edx
    c.edx = R32(c.eax + 0x10u);  // 0029C646 mov edx, [eax+0x10]
    c.eax = R32(c.eax + 0x14u);  // 0029C649 mov eax, [eax+0x14]
    W32(c.esp + 0x8u, c.ecx);  // 0029C64C mov [esp+0x08], ecx
    W32(c.esp + 0x14u, c.edx);  // 0029C650 mov [esp+0x14], edx
    W32(c.esp + 0x18u, c.eax);  // 0029C654 mov [esp+0x18], eax
    if (ua == 0) goto loc_0029C6A0;  // 0029C658 jz 0x0029C6A0
    Push(c, c.edi);  // 0029C65A push edi
    goto loc_0029C660;  // 0029C65B jmp 0x0029C660
loc_0029C660:
    c.edi = c.esp + 0x8u;  // 0029C660 lea edi, [esp+0x08]
    CallAt(c, 0x00299800, 0x0029C669);  // 0029C664 call 0x00299800
    c.ebx = c.esp + 0x20u;  // 0029C669 lea ebx, [esp+0x20]
    CallAt(c, 0x00299890, 0x0029C672);  // 0029C66D call 0x00299890
    c.edx = R32(c.eax + 0x8u);  // 0029C672 mov edx, [eax+0x08]
    c.ecx = R32(c.eax);  // 0029C675 mov ecx, [eax]
    W32(c.esp + 0x10u, c.edx);  // 0029C677 mov [esp+0x10], edx
    c.edx = R32(c.eax + 0xCu);  // 0029C67B mov edx, [eax+0x0C]
    W32(c.esp + 0x8u, c.ecx);  // 0029C67E mov [esp+0x08], ecx
    c.ecx = R32(c.eax + 0x4u);  // 0029C682 mov ecx, [eax+0x04]
    ua = c.ecx;
    W32(c.esp + 0x14u, c.edx);  // 0029C687 mov [esp+0x14], edx
    c.edx = R32(c.eax + 0x10u);  // 0029C68B mov edx, [eax+0x10]
    c.eax = R32(c.eax + 0x14u);  // 0029C68E mov eax, [eax+0x14]
    W32(c.esp + 0xCu, c.ecx);  // 0029C691 mov [esp+0x0C], ecx
    W32(c.esp + 0x18u, c.edx);  // 0029C695 mov [esp+0x18], edx
    W32(c.esp + 0x1Cu, c.eax);  // 0029C699 mov [esp+0x1C], eax
    if (ua != 0) goto loc_0029C660;  // 0029C69D jnz 0x0029C660
    c.edi = Pop(c);  // 0029C69F pop edi
loc_0029C6A0:
    c.ebx = Pop(c);  // 0029C6A0 pop ebx
    c.esp = c.esp + 0x30u;  // 0029C6A1 add esp, 0x30
    return Ret(c);  // 0029C6A4 ret
}

// Save_ProfilesDirExists (0030C300): whether the save games enumerated (0xd19e0 into a 0x1db0-byte frame buffer, 0x4c-byte entries) include one named Profiles; al 1 or 0
void Save_ProfilesDirExists(X86Context& c) {
    uint32_t ua = 0;
    c.eax = 0x1DB0u;  // 0030C300 mov eax, 0x1DB0
    CallAt(c, 0x001F0FB0, 0x0030C30A);  // 0030C305 call 0x001F0FB0
    c.eax = c.esp;  // 0030C30A lea eax, [esp]
    Push(c, c.eax);  // 0030C30D push eax
    CallAt(c, 0x000D19E0, 0x0030C313);  // 0030C30E call 0x000D19E0
    c.esp = c.esp + 0x4u;  // 0030C313 add esp, 0x04
    if (int32_t(c.eax) < 0) {  // 0030C318 jnl 0x0030C323
        SetLow8(c.eax, 0u);  // 0030C31A xor al, al
        c.esp = c.esp + 0x1DB0u;  // 0030C31C add esp, 0x1DB0
        return Ret(c);  // 0030C322 ret
    }
    Push(c, c.ebx);  // 0030C323 push ebx
    Push(c, c.ebp);  // 0030C324 push ebp
    Push(c, c.esi);  // 0030C325 push esi
    c.edx = 0u;  // 0030C326 xor edx, edx
    ua = c.eax;
    Push(c, c.edi);  // 0030C32A push edi
    if (int32_t(ua) <= 0) goto loc_0030C34B;  // 0030C32B jle 0x0030C34B
    c.ebx = c.esp + 0x10u;  // 0030C32D lea ebx, [esp+0x10]
loc_0030C331:
    c.edi = c.ebx;  // 0030C331 mov edi, ebx
    c.esi = 0x82AAECu;  // 0030C333 mov esi, 0x82AAEC
    c.ecx = 0x9u;  // 0030C338 mov ecx, 0x09
    c.ebp = 0u;  // 0030C33D xor ebp, ebp
    // 0030C33F repe cmpsb: the entry's name against the 9 bytes at 0x82aaec (ecx the bytes left, as the game leaves it)
    ua = 0u;
    while (c.ecx != 0) {
        const uint8_t a = R8(c.esi), b = R8(c.edi);
        c.esi = c.esi + (c.df ? 0xFFFFFFFFu : 1u);
        c.edi = c.edi + (c.df ? 0xFFFFFFFFu : 1u);
        c.ecx = c.ecx - 1u;
        ua = (a != b) ? 1u : 0u;
        if (ua != 0) break;
    }
    if (ua == 0) goto loc_0030C358;  // 0030C341 jz 0x0030C358
    c.edx = c.edx + 1u;  // 0030C343 inc edx
    c.ebx = c.ebx + 0x4Cu;  // 0030C344 add ebx, 0x4C
    if (int32_t(c.edx) < int32_t(c.eax)) goto loc_0030C331;  // 0030C349 jl 0x0030C331
loc_0030C34B:
    c.edi = Pop(c);  // 0030C34B pop edi
    c.esi = Pop(c);  // 0030C34C pop esi
    c.ebp = Pop(c);  // 0030C34D pop ebp
    SetLow8(c.eax, 0u);  // 0030C34E xor al, al
    c.ebx = Pop(c);  // 0030C350 pop ebx
    c.esp = c.esp + 0x1DB0u;  // 0030C351 add esp, 0x1DB0
    return Ret(c);  // 0030C357 ret
loc_0030C358:
    c.edi = Pop(c);  // 0030C358 pop edi
    c.esi = Pop(c);  // 0030C359 pop esi
    c.ebp = Pop(c);  // 0030C35A pop ebp
    SetLow8(c.eax, 0x1u);  // 0030C35B mov al, 0x01
    c.ebx = Pop(c);  // 0030C35D pop ebx
    c.esp = c.esp + 0x1DB0u;  // 0030C35E add esp, 0x1DB0
    return Ret(c);  // 0030C364 ret
}

// SaveSlotMenu_IsSlotEmpty (003123C0): whether the save slot of the menu in eax (+0x11e0) initialises empty: 1 when SaveSlot_Init (0x30c4d0, slot, 0) returns 0, else 0
void SaveSlotMenu_IsSlotEmpty(X86Context& c) {
    Push(c, c.ebx);  // 003123C0 push ebx
    c.ebx = c.eax;  // 003123C1 mov ebx, eax
    c.eax = R32(c.ebx + 0x11E0u);  // 003123C3 mov eax, [ebx+0x11E0]
    Push(c, 0x0u);  // 003123C9 push 0x00
    Push(c, c.eax);  // 003123CB push eax
    CallAt(c, 0x0030C4D0, 0x003123D1);  // 003123CC call 0x0030C4D0
    // 003123D1 neg eax; 003123D3 sbb eax, eax (-1 when eax was not 0); 003123D5 inc eax
    c.eax = (c.eax == 0) ? 1u : 0u;
    c.ebx = Pop(c);  // 003123D6 pop ebx
    return Ret(c);  // 003123D7 ret
}
}  // namespace decomp

DECOMP_FUNC(0028C490) { decomp::FS_InitPackBuffers(ctx); }
DECOMP_FUNC(0029AAC0) { decomp::FS_Printf(ctx); }
DECOMP_FUNC(0029C620) { decomp::Com_PushAllRealEvents(ctx); }
DECOMP_FUNC(0030C300) { decomp::Save_ProfilesDirExists(ctx); }
DECOMP_FUNC(003123C0) { decomp::SaveSlotMenu_IsSlotEmpty(ctx); }

// ---- a3 round 8 ----
// Agent 3, round 8: game, client, Live, stream, front end and file functions.
// Names are Ghidra's where it has one; the others are named from what the code does (callers, callees, strings,
// globals). Written instruction for instruction from drafts of tools/decomp/draft.py (each line has the instruction
// it comes from) and reviewed against the generated listing: registers, pushes, calls with the game's return
// addresses and branches as the game's. Checked against the original in play where reached and with made-up
// cases (tools/decomp/tests/a3_n8.h, autotest.py).
namespace decomp {
namespace {
using namespace regs;
}  // namespace

// LiveMgr_SetVoiceEnabled (00222C20): turns voice chat on or off and updates the talker state
void LiveMgr_SetVoiceEnabled(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebx);  // 00222C20 push ebx
    Push(c, c.ebp);  // 00222C21 push ebp
    Push(c, c.esi);  // 00222C22 push esi
    c.esi = R32(c.esp + 0x10u);  // 00222C23 mov esi, [esp+0x10]
    c.eax = R32(c.esi + 0x4470u);  // 00222C27 mov eax, [esi+0x4470]
    c.ebx = 0u;  // 00222C2D xor ebx, ebx
    c.ebp = 0x1u;  // 00222C2F mov ebp, 0x01
    c.ecx = c.ebx;  // 00222C36 mov ecx, ebx
    if (c.eax != c.ebp) c.ecx = R32(c.esp + 0x14u);  // 00222C34 cmp eax, ebp; 00222C38 cmovnz ecx, [esp+0x14]
    c.eax = c.ecx;  // 00222C3D mov eax, ecx
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0xFE8u));  // 00222C3F imul eax, eax, 0xFE8
    Push(c, c.edi);  // 00222C45 push edi
    c.edi = c.eax + c.esi * 1;  // 00222C46 lea edi, [eax+esi*1]
    if ((R32(c.edi + 0x3Cu) & 0x10003u) != 0) goto loc_00222D15;  // 00222C50 jnz 0x00222D15
    if (R32(c.esp + 0x1Cu) == c.ebx) {  // 00222C5A jnz 0x00222CA3
        W32(c.edi + 0x64u, c.ebx);  // 00222C5C mov [edi+0x64], ebx
        if (R32(c.esi + 0x4470u) == c.ebp) c.ecx = c.ebx;  // 00222C5F cmp [esi+0x4470], ebp; 00222C65 cmovz ecx, ebx
        c.edx = c.ecx;  // 00222C68 mov edx, ecx
        c.edx = uint32_t(uint32_t(c.edx) * uint32_t(0xFE8u));  // 00222C6A imul edx, edx, 0xFE8
        c.eax = R32(c.edx + c.esi * 1 + 0x6Cu);  // 00222C70 mov eax, [edx+esi*1+0x6C]
        ua = (c.eax & 0xFF); ub = 0x8u;
        c.edx = c.edx + c.esi * 1 + 0x6Cu;  // 00222C76 lea edx, [edx+esi*1+0x6C]
        if ((ua & ub) == 0) {  // 00222C7A jnz 0x00222C9C
            Push(c, c.ebx);  // 00222C7C push ebx
            c.eax = c.eax | 0x8u;  // 00222C7D or eax, 0x08
            Push(c, c.ebx);  // 00222C80 push ebx
            W32(c.edx, c.eax);  // 00222C81 mov [edx], eax
            c.edx = R32(c.esi + 0x4414u);  // 00222C83 mov edx, [esi+0x4414]
            Push(c, c.edx);  // 00222C89 push edx
            c.edx = R32(c.esi + 0x4410u);  // 00222C8A mov edx, [esi+0x4410]
            Push(c, c.edx);  // 00222C90 push edx
            Push(c, c.eax);  // 00222C91 push eax
            c.eax = R32(c.esi + 0x14u);  // 00222C92 mov eax, [esi+0x14]
            Push(c, c.ecx);  // 00222C95 push ecx
            Push(c, c.eax);  // 00222C96 push eax
            CallAt(c, 0x000D3EE3, 0x00222C9C);  // 00222C97 call 0x000D3EE3
        }
        W8(c.edi + 0x70u, uint8_t(0x1u));  // 00222C9C mov byte ptr [edi+0x70], 0x01
        Push(c, c.ebx);  // 00222CA0 push ebx
        goto loc_00222CF8;  // 00222CA1 jmp 0x00222CF8
    }
    if (uint32_t(R8(c.esi + 0x4438u)) != (c.ebx & 0xFF)) {  // 00222CA9 jz 0x00222CB4
        W32(c.edi + 0x64u, 0x2u);  // 00222CAB mov dword ptr [edi+0x64], 0x02
        goto loc_00222CB7;  // 00222CB2 jmp 0x00222CB7
    }
    W32(c.edi + 0x64u, c.ebp);  // 00222CB4 mov [edi+0x64], ebp
loc_00222CB7:
    W8(c.edi + 0x70u, uint8_t((c.ebx & 0xFF)));  // 00222CB7 mov byte ptr [edi+0x70], bl
    if (R32(c.esi + 0x4470u) == c.ebp) c.ecx = c.ebx;  // 00222CBA cmp [esi+0x4470], ebp; 00222CC0 cmovz ecx, ebx
    c.edx = c.ecx;  // 00222CC3 mov edx, ecx
    c.edx = uint32_t(uint32_t(c.edx) * uint32_t(0xFE8u));  // 00222CC5 imul edx, edx, 0xFE8
    c.eax = R32(c.edx + c.esi * 1 + 0x6Cu);  // 00222CCB mov eax, [edx+esi*1+0x6C]
    ua = (c.eax & 0xFF); ub = 0x8u;
    c.edx = c.edx + c.esi * 1 + 0x6Cu;  // 00222CD1 lea edx, [edx+esi*1+0x6C]
    if ((ua & ub) != 0) {  // 00222CD5 jz 0x00222CF7
        Push(c, c.ebx);  // 00222CD7 push ebx
        c.eax = c.eax & 0xFFFFFFF7u;  // 00222CD8 and eax, 0xFFFFFFF7
        Push(c, c.ebx);  // 00222CDB push ebx
        W32(c.edx, c.eax);  // 00222CDC mov [edx], eax
        c.edx = R32(c.esi + 0x4414u);  // 00222CDE mov edx, [esi+0x4414]
        Push(c, c.edx);  // 00222CE4 push edx
        c.edx = R32(c.esi + 0x4410u);  // 00222CE5 mov edx, [esi+0x4410]
        Push(c, c.edx);  // 00222CEB push edx
        Push(c, c.eax);  // 00222CEC push eax
        c.eax = R32(c.esi + 0x14u);  // 00222CED mov eax, [esi+0x14]
        Push(c, c.ecx);  // 00222CF0 push ecx
        Push(c, c.eax);  // 00222CF1 push eax
        CallAt(c, 0x000D3EE3, 0x00222CF7);  // 00222CF2 call 0x000D3EE3
    }
    Push(c, c.ebp);  // 00222CF7 push ebp
loc_00222CF8:
    c.ecx = R32(c.esi + 0x14u);  // 00222CF8 mov ecx, [esi+0x14]
    Push(c, 0x5u);  // 00222CFB push 0x05
    Push(c, c.ecx);  // 00222CFD push ecx
    CallAt(c, 0x000D4ACA, 0x00222D03);  // 00222CFE call 0x000D4ACA
    c.eax = R32(c.edi + 0x64u);  // 00222D03 mov eax, [edi+0x64]
    c.edx = R32(c.esi);  // 00222D06 mov edx, [esi]
    Push(c, c.eax);  // 00222D08 push eax
    c.ecx = c.esi;  // 00222D09 mov ecx, esi
    CallAt(c, R32(c.edx + 0x40u), 0x00222D0E);  // 00222D0B call [edx+0x40]
    c.ebx = c.esi;  // 00222D0E mov ebx, esi
    CallAt(c, 0x002214B0, 0x00222D15);  // 00222D10 call 0x002214B0
loc_00222D15:
    c.edi = Pop(c);  // 00222D15 pop edi
    c.esi = Pop(c);  // 00222D16 pop esi
    c.ebp = Pop(c);  // 00222D17 pop ebp
    c.eax = 0u;  // 00222D18 xor eax, eax
    c.ebx = Pop(c);  // 00222D1A pop ebx
    return Ret(c, 0xC);  // 00222D1B ret 0x0C
}

// LiveMgrBase_Construct (00222DF0): base constructor for the Live manager, registers it at 0x95F6FC
void LiveMgrBase_Construct(X86Context& c) {
    Push(c, c.ebx);  // 00222DF0 push ebx
    c.ebx = 0u;  // 00222DF1 xor ebx, ebx
    Push(c, c.ebp);  // 00222DF3 push ebp
    Push(c, c.edi);  // 00222DF4 push edi
    W32(c.esi, 0x83C738u);  // 00222DF5 mov dword ptr [esi], 0x83C738
    W32(c.esi + 0x4u, c.ebx);  // 00222DFB mov [esi+0x04], ebx
    W32(c.esi + 0x8u, c.ebx);  // 00222DFE mov [esi+0x08], ebx
    W32(c.esi + 0xCu, c.ebx);  // 00222E01 mov [esi+0x0C], ebx
    W32(c.esi + 0x10u, c.ebx);  // 00222E04 mov [esi+0x10], ebx
    W32(c.esi + 0x14u, c.ebx);  // 00222E07 mov [esi+0x14], ebx
    W32(c.esi + 0x18u, c.ebx);  // 00222E0A mov [esi+0x18], ebx
    W32(c.esi + 0x1Cu, c.ebx);  // 00222E0D mov [esi+0x1C], ebx
    W32(c.esi + 0x20u, c.ebx);  // 00222E10 mov [esi+0x20], ebx
    c.eax = c.esi + 0x30u;  // 00222E13 lea eax, [esi+0x30]
    c.ecx = 0x4u;  // 00222E16 mov ecx, 0x04
    c.edx = 0x2u;  // 00222E1B mov edx, 0x02
loc_00222E20:
    c.edi = 0u;  // 00222E20 xor edi, edi
    c.ebp = c.eax + 0x4u;  // 00222E22 lea ebp, [eax+0x04]
    W32(c.ebp, c.edi);  // 00222E25 mov [ebp], edi
    W32(c.ebp + 0x4u, c.edi);  // 00222E28 mov [ebp+0x04], edi
    W32(c.ebp + 0x8u, c.edi);  // 00222E2B mov [ebp+0x08], edi
    c.ebp = c.eax + 0x10u;  // 00222E2E lea ebp, [eax+0x10]
    W32(c.ebp, c.edi);  // 00222E31 mov [ebp], edi
    W32(c.ebp + 0x4u, c.edi);  // 00222E34 mov [ebp+0x04], edi
    W32(c.ebp + 0x8u, c.edi);  // 00222E37 mov [ebp+0x08], edi
    W32(c.ebp + 0xCu, c.edi);  // 00222E3A mov [ebp+0x0C], edi
    W32(c.ebp + 0x10u, c.edi);  // 00222E3D mov [ebp+0x10], edi
    W32(c.ebp + 0x14u, c.edi);  // 00222E40 mov [ebp+0x14], edi
    W32(c.ebp + 0x18u, c.edi);  // 00222E43 mov [ebp+0x18], edi
    W32(c.ebp + 0x1Cu, c.edi);  // 00222E46 mov [ebp+0x1C], edi
    W8(c.eax + 0x30u, uint8_t((c.ebx & 0xFF)));  // 00222E49 mov byte ptr [eax+0x30], bl
    W32(c.eax + 0x34u, c.edx);  // 00222E4C mov [eax+0x34], edx
    W32(c.eax + 0x3Cu, c.ebx);  // 00222E4F mov [eax+0x3C], ebx
    W32(c.eax + 0x38u, c.ebx);  // 00222E52 mov [eax+0x38], ebx
    W32(c.eax, 0x83C8A4u);  // 00222E55 mov dword ptr [eax], 0x83C8A4
    W8(c.eax + 0x40u, uint8_t((c.ebx & 0xFF)));  // 00222E5B mov byte ptr [eax+0x40], bl
    W32(c.eax + 0x44u, c.ebx);  // 00222E5E mov [eax+0x44], ebx
    c.eax = c.eax + 0xFE8u;  // 00222E61 add eax, 0xFE8
    c.ecx = c.ecx - 1u;  // 00222E66 dec ecx
    if (c.ecx != 0) goto loc_00222E20;  // 00222E67 jnz 0x00222E20
    c.edi = c.esi + 0x3FD0u;  // 00222E69 lea edi, [esi+0x3FD0]
    c.ebp = 0xFu;  // 00222E6F mov ebp, 0x0F
loc_00222E74:
    c.ecx = c.edi;  // 00222E74 mov ecx, edi
    CallAt(c, 0x0002BA90, 0x00222E7B);  // 00222E76 call 0x0002BA90
    c.edi = c.edi + 0x48u;  // 00222E7B add edi, 0x48
    c.ebp = c.ebp - 1u;  // 00222E7E dec ebp
    if (c.ebp != 0) goto loc_00222E74;  // 00222E7F jnz 0x00222E74
    W16(c.esi + 0x4408u, uint16_t((c.ebx & 0xFFFF)));  // 00222E81 mov word ptr [esi+0x4408], bx
    W8(c.esi + 0x4428u, uint8_t((c.ebx & 0xFF)));  // 00222E88 mov byte ptr [esi+0x4428], bl
    W32(c.esi + 0x442Cu, c.ebx);  // 00222E8E mov [esi+0x442C], ebx
    W32(c.esi + 0x4434u, c.ebx);  // 00222E94 mov [esi+0x4434], ebx
    W8(c.esi + 0x4438u, uint8_t((c.ebx & 0xFF)));  // 00222E9A mov byte ptr [esi+0x4438], bl
    W8(c.esi + 0x443Cu, uint8_t((c.ebx & 0xFF)));  // 00222EA0 mov byte ptr [esi+0x443C], bl
    W32(c.esi + 0x4440u, c.ebx);  // 00222EA6 mov [esi+0x4440], ebx
    c.eax = c.esi + 0x443Cu;  // 00222EAC lea eax, [esi+0x443C]
    W8(c.eax + 0xCu, uint8_t((c.ebx & 0xFF)));  // 00222EB2 mov byte ptr [eax+0x0C], bl
    W32(c.eax + 0x10u, c.ebx);  // 00222EB5 mov [eax+0x10], ebx
    c.eax = c.eax + 0xCu;  // 00222EB8 add eax, 0x0C
    W8(c.eax + 0xCu, uint8_t((c.ebx & 0xFF)));  // 00222EBB mov byte ptr [eax+0x0C], bl
    W32(c.eax + 0x10u, c.ebx);  // 00222EBE mov [eax+0x10], ebx
    c.eax = c.eax + 0xCu;  // 00222EC1 add eax, 0x0C
    W8(c.eax + 0xCu, uint8_t((c.ebx & 0xFF)));  // 00222EC4 mov byte ptr [eax+0x0C], bl
    W32(c.eax + 0x10u, c.ebx);  // 00222EC7 mov [eax+0x10], ebx
    c.eax = c.eax + 0xCu;  // 00222ECA add eax, 0x0C
    W32(c.esi + 0x446Cu, c.ebx);  // 00222ECD mov [esi+0x446C], ebx
    W8(c.esi + 0x4474u, uint8_t((c.ebx & 0xFF)));  // 00222ED3 mov byte ptr [esi+0x4474], bl
    W32(c.esi + 0x4470u, 0x7FFFFFFFu);  // 00222ED9 mov dword ptr [esi+0x4470], 0x7FFFFFFF
    W8(c.esi + 0x44CBu, uint8_t(0x1u));  // 00222EE3 mov byte ptr [esi+0x44CB], 0x01
    c.eax = 0u;  // 00222EEA xor eax, eax
    W32(0x95F6FCu, c.esi);  // 00222EEC mov [0x0095F6FC], esi
    c.ecx = c.esi + 0x4410u;  // 00222EF2 lea ecx, [esi+0x4410]
    W32(c.ecx, c.eax);  // 00222EF8 mov [ecx], eax
    W32(c.ecx + 0x4u, c.eax);  // 00222EFA mov [ecx+0x04], eax
    c.edx = 0u;  // 00222EFD xor edx, edx
    c.eax = c.esi + 0x4418u;  // 00222EFF lea eax, [esi+0x4418]
    W32(c.eax, c.edx);  // 00222F05 mov [eax], edx
    W32(c.eax + 0x4u, c.edx);  // 00222F07 mov [eax+0x04], edx
    c.edi = Pop(c);  // 00222F0A pop edi
    W32(c.eax + 0x8u, c.edx);  // 00222F0B mov [eax+0x08], edx
    c.ebp = Pop(c);  // 00222F0E pop ebp
    W32(c.eax + 0xCu, c.edx);  // 00222F0F mov [eax+0x0C], edx
    c.eax = c.esi;  // 00222F12 mov eax, esi
    c.ebx = Pop(c);  // 00222F14 pop ebx
    return Ret(c);  // 00222F15 ret
}

// Pak_ParseFli (0028CBD0): a pack's file list eax taken by the pack ecx (+0x18): its table relocated (Pack_RelocateTable); with no language yet (0x95f5dc), the language set by the pack's name (de 1, eu 3 for Spanish dashboards else 4 or 2 by language 6, else 0); ck or ce sets 0x95e7f8, ck or uk sets 0x95ee00; then the language suffix added and the zone ids assigned by name
void Pak_ParseFli(X86Context& c) {
    Push(c, c.esi);  // 0028CBD0 push esi
    Push(c, c.edi);  // 0028CBD1 push edi
    c.edi = c.ecx;  // 0028CBD2 mov edi, ecx
    W32(c.edi + 0x18u, c.eax);  // 0028CBD4 mov [edi+0x18], eax
    c.esi = R32(c.eax + 0x18u);  // 0028CBD7 mov esi, [eax+0x18]
    c.esi = c.esi + c.eax;  // 0028CBDA add esi, eax
    Push(c, c.eax);  // 0028CBDC push eax
    c.ecx = c.esi;  // 0028CBDD mov ecx, esi
    W32(c.eax + 0x18u, c.esi);  // 0028CBDF mov [eax+0x18], esi
    CallAt(c, 0x00055B00, 0x0028CBE7);  // 0028CBE2 call 0x00055B00
    c.esi = R32(c.edi + 0x18u);  // 0028CBE7 mov esi, [edi+0x18]
    c.eax = R32(0x95F5DCu);  // 0028CBEA mov eax, [0x0095F5DC]
    c.esi = c.esi + 0x1Cu;  // 0028CBEF add esi, 0x1C
    if (c.eax != 0) goto loc_0028CC5F;  // 0028CBF4 jnz 0x0028CC5F
    Push(c, 0x82D010u);  // 0028CBF6 push 0x82D010
    Push(c, c.esi);  // 0028CBFB push esi
    CallAt(c, 0x001EFB10, 0x0028CC01);  // 0028CBFC call 0x001EFB10
    c.esp = c.esp + 0x8u;  // 0028CC01 add esp, 0x08
    if (c.eax != 0) {  // 0028CC06 jz 0x0028CC14
        W32(0x95F5DCu, 0x1u);  // 0028CC08 mov dword ptr [0x0095F5DC], 0x01
        goto loc_0028CC5F;  // 0028CC12 jmp 0x0028CC5F
    }
    Push(c, 0x838378u);  // 0028CC14 push 0x838378
    Push(c, c.esi);  // 0028CC19 push esi
    CallAt(c, 0x001EFB10, 0x0028CC1F);  // 0028CC1A call 0x001EFB10
    c.esp = c.esp + 0x8u;  // 0028CC1F add esp, 0x08
    if (c.eax != 0) {  // 0028CC24 jz 0x0028CC55
        CallAt(c, 0x001E6F2A, 0x0028CC2B);  // 0028CC26 call 0x001E6F2A
        if (c.eax == 0x5u) {  // 0028CC2E jnz 0x0028CC3C
            W32(0x95F5DCu, 0x3u);  // 0028CC30 mov dword ptr [0x0095F5DC], 0x03
            goto loc_0028CC5F;  // 0028CC3A jmp 0x0028CC5F
        }
        CallAt(c, 0x001E6F2A, 0x0028CC41);  // 0028CC3C call 0x001E6F2A
        c.eax = c.eax - 0x6u;  // 0028CC41 sub eax, 0x06
        c.eax = (c.eax != 0) ? 0xFFFFFFFFu : 0u;  // 0028CC44 neg eax; 0028CC46 sbb eax, eax (-1 when eax was not 0)
        c.eax = c.eax & 0xFFFFFFFEu;  // 0028CC48 and eax, 0xFFFFFFFE
        c.eax = c.eax + 0x4u;  // 0028CC4B add eax, 0x04
        W32(0x95F5DCu, c.eax);  // 0028CC4E mov [0x0095F5DC], eax
        goto loc_0028CC5F;  // 0028CC53 jmp 0x0028CC5F
    }
    W32(0x95F5DCu, 0x0u);  // 0028CC55 mov dword ptr [0x0095F5DC], 0x00
loc_0028CC5F:
    Push(c, 0x838374u);  // 0028CC5F push 0x838374
    Push(c, c.esi);  // 0028CC64 push esi
    CallAt(c, 0x001EFB10, 0x0028CC6A);  // 0028CC65 call 0x001EFB10
    c.esp = c.esp + 0x8u;  // 0028CC6A add esp, 0x08
    if (c.eax == 0) {  // 0028CC6F jnz 0x0028CC83
        Push(c, 0x838370u);  // 0028CC71 push 0x838370
        Push(c, c.esi);  // 0028CC76 push esi
        CallAt(c, 0x001EFB10, 0x0028CC7C);  // 0028CC77 call 0x001EFB10
        c.esp = c.esp + 0x8u;  // 0028CC7C add esp, 0x08
        if (c.eax == 0) goto loc_0028CC8A;  // 0028CC81 jz 0x0028CC8A
    }
    W8(0x95E7F8u, uint8_t(0x1u));  // 0028CC83 mov byte ptr [0x0095E7F8], 0x01
loc_0028CC8A:
    Push(c, 0x838374u);  // 0028CC8A push 0x838374
    Push(c, c.esi);  // 0028CC8F push esi
    CallAt(c, 0x001EFB10, 0x0028CC95);  // 0028CC90 call 0x001EFB10
    c.esp = c.esp + 0x8u;  // 0028CC95 add esp, 0x08
    if (c.eax == 0) {  // 0028CC9A jnz 0x0028CCAE
        Push(c, 0x83836Cu);  // 0028CC9C push 0x83836C
        Push(c, c.esi);  // 0028CCA1 push esi
        CallAt(c, 0x001EFB10, 0x0028CCA7);  // 0028CCA2 call 0x001EFB10
        c.esp = c.esp + 0x8u;  // 0028CCA7 add esp, 0x08
        if (c.eax == 0) goto loc_0028CCB5;  // 0028CCAC jz 0x0028CCB5
    }
    W8(0x95EE00u, uint8_t(0x1u));  // 0028CCAE mov byte ptr [0x0095EE00], 0x01
loc_0028CCB5:
    CallAt(c, 0x0030F3F0, 0x0028CCBA);  // 0028CCB5 call 0x0030F3F0
    CallAt(c, 0x0028CB00, 0x0028CCBF);  // 0028CCBA call 0x0028CB00
    c.edi = Pop(c);  // 0028CCBF pop edi
    c.esi = Pop(c);  // 0028CCC0 pop esi
    return Ret(c);  // 0028CCC1 ret
}

// FS_Read (00297AF0): (buffer, len, f): len bytes read from the file f: from a zip entry (+0x18 of its 288-byte slot 0x9477a0) with unzReadCurrentFile, else by fread in a loop (an error on -1, stop at the second 0); returns the bytes read
void FS_Read(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.esp + 0xCu);  // 00297AF0 mov eax, [esp+0x0C]
    if (c.eax == 0) {  // 00297AF6 jnz 0x00297AF9
        return Ret(c);  // 00297AF8 ret
    }
    Push(c, c.ebx);  // 00297AF9 push ebx
    c.ebx = R32(c.esp + 0x8u);  // 00297AFA mov ebx, [esp+0x08]
    Push(c, c.edi);  // 00297AFE push edi
    c.edi = c.eax + c.eax * 8;  // 00297AFF lea edi, [eax+eax*8]
    c.edi = c.edi << 5u;  // 00297B02 shl edi, 0x05
    c.eax = R32(c.edi + 0x9477B8u);  // 00297B05 mov eax, [edi+0x9477B8]
    if (c.eax != 0) goto loc_00297B72;  // 00297B0D jnz 0x00297B72
    c.eax = R32(c.esp + 0x10u);  // 00297B0F mov eax, [esp+0x10]
    Push(c, c.ebp);  // 00297B13 push ebp
    c.ebp = 0u;  // 00297B14 xor ebp, ebp
    ua = c.eax;
    Push(c, c.esi);  // 00297B18 push esi
    c.esi = c.eax;  // 00297B19 mov esi, eax
    if (ua == 0) goto loc_00297B62;  // 00297B1B jz 0x00297B62
    c.ecx = c.ecx;  // 00297B1D lea ecx, [ecx]
loc_00297B20:
    c.eax = R32(c.edi + 0x9477A0u);  // 00297B20 mov eax, [edi+0x9477A0]
    Push(c, c.eax);  // 00297B26 push eax
    Push(c, c.esi);  // 00297B27 push esi
    Push(c, 0x1u);  // 00297B28 push 0x01
    Push(c, c.ebx);  // 00297B2A push ebx
    CallAt(c, 0x001F019A, 0x00297B30);  // 00297B2B call 0x001F019A
    c.esp = c.esp + 0x10u;  // 00297B30 add esp, 0x10
    if (c.eax == 0) {  // 00297B35 jnz 0x00297B42
        if (c.ebp != 0) goto loc_00297B67;  // 00297B39 jnz 0x00297B67
        c.ebp = 0x1u;  // 00297B3B mov ebp, 0x01
        goto loc_00297B56;  // 00297B40 jmp 0x00297B56
    }
    if (c.eax != 0xFFFFFFFFu) goto loc_00297B56;  // 00297B45 jnz 0x00297B56
    Push(c, 0x837F94u);  // 00297B47 push 0x837F94
    Push(c, 0x0u);  // 00297B4C push 0x00
    CallAt(c, 0x002938F0, 0x00297B53);  // 00297B4E call 0x002938F0
    c.esp = c.esp + 0x8u;  // 00297B53 add esp, 0x08
loc_00297B56:
    c.esi = c.esi - c.eax;  // 00297B56 sub esi, eax
    c.ebx = c.ebx + c.eax;  // 00297B58 add ebx, eax
    if (c.esi != 0) goto loc_00297B20;  // 00297B5C jnz 0x00297B20
    c.eax = R32(c.esp + 0x18u);  // 00297B5E mov eax, [esp+0x18]
loc_00297B62:
    c.esi = Pop(c);  // 00297B62 pop esi
    c.ebp = Pop(c);  // 00297B63 pop ebp
    c.edi = Pop(c);  // 00297B64 pop edi
    c.ebx = Pop(c);  // 00297B65 pop ebx
    return Ret(c);  // 00297B66 ret
loc_00297B67:
    c.eax = R32(c.esp + 0x18u);  // 00297B67 mov eax, [esp+0x18]
    c.eax = c.eax - c.esi;  // 00297B6B sub eax, esi
    c.esi = Pop(c);  // 00297B6D pop esi
    c.ebp = Pop(c);  // 00297B6E pop ebp
    c.edi = Pop(c);  // 00297B6F pop edi
    c.ebx = Pop(c);  // 00297B70 pop ebx
    return Ret(c);  // 00297B71 ret
loc_00297B72:
    c.ecx = R32(c.esp + 0x10u);  // 00297B72 mov ecx, [esp+0x10]
    c.edx = R32(c.edi + 0x9477A0u);  // 00297B76 mov edx, [edi+0x9477A0]
    Push(c, c.ecx);  // 00297B7C push ecx
    Push(c, c.ebx);  // 00297B7D push ebx
    Push(c, c.edx);  // 00297B7E push edx
    CallAt(c, 0x00057620, 0x00297B84);  // 00297B7F call 0x00057620
    c.esp = c.esp + 0xCu;  // 00297B84 add esp, 0x0C
    c.edi = Pop(c);  // 00297B87 pop edi
    c.ebx = Pop(c);  // 00297B88 pop ebx
    return Ret(c);  // 00297B89 ret
}

// Scr_UnlinkEntityWaitList (0029D500): a wait node esi unlinked from its list (the count 0x8dda88 lowered), its own sub list (+0x10 .. +0x14) erased (NodeList_EraseRange) and emptied, and the entity its handle (+8: index 12 bits, serial above) names, when still valid in 0x97a968, given a cleared +0x230
void Scr_UnlinkEntityWaitList(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 0029D500 push ecx
    Push(c, c.ebx);  // 0029D501 push ebx
    Push(c, c.ebp);  // 0029D502 push ebp
    Push(c, c.esi);  // 0029D503 push esi
    c.esi = c.eax;  // 0029D504 mov esi, eax
    c.eax = R32(c.esi);  // 0029D506 mov eax, [esi]
    c.ecx = R32(c.esi + 0x4u);  // 0029D508 mov ecx, [esi+0x04]
    W32(c.eax + 0x4u, c.ecx);  // 0029D50B mov [eax+0x04], ecx
    c.edx = R32(c.esi + 0x4u);  // 0029D50E mov edx, [esi+0x04]
    c.eax = R32(c.esi);  // 0029D511 mov eax, [esi]
    W32(c.edx, c.eax);  // 0029D513 mov [edx], eax
    c.edx = R32(0x8DDA88u);  // 0029D515 mov edx, [0x008DDA88]
    c.edx = c.edx - 1u;  // 0029D51B dec edx
    Push(c, c.edi);  // 0029D51C push edi
    W32(0x8DDA88u, c.edx);  // 0029D51D mov [0x008DDA88], edx
    c.eax = R32(c.esi + 0x10u);  // 0029D523 mov eax, [esi+0x10]
    c.edi = c.esi + 0x10u;  // 0029D526 lea edi, [esi+0x10]
    c.edx = 0u;  // 0029D529 xor edx, edx
    ua = c.eax; ub = c.edx;
    W8(c.esp + 0x10u, uint8_t((c.edx & 0xFF)));  // 0029D52D mov byte ptr [esp+0x10], dl
    c.ebp = c.esi + 0x14u;  // 0029D531 lea ebp, [esi+0x14]
    if (ua != ub) {  // 0029D534 jz 0x0029D53A
        c.ecx = R32(c.eax);  // 0029D536 mov ecx, [eax]
        goto loc_0029D53C;  // 0029D538 jmp 0x0029D53C
    }
    c.ecx = 0u;  // 0029D53A xor ecx, ecx
loc_0029D53C:
    c.ebx = R32(c.esp + 0x10u);  // 0029D53C mov ebx, [esp+0x10]
    Push(c, c.ebx);  // 0029D540 push ebx
    Push(c, c.edx);  // 0029D541 push edx
    ua = c.eax; ub = c.ebp;  // 0029D542 cmp eax, ebp
    Push(c, c.ebp);  // 0029D544 push ebp
    if (ua == ub) c.ecx = c.edx;  // 0029D545 cmovz ecx, edx
    Push(c, c.ecx);  // 0029D548 push ecx
    if (ua == ub) c.eax = c.edx;  // 0029D549 cmovz eax, edx
    Push(c, c.eax);  // 0029D54C push eax
    CallAt(c, 0x0001B5C0, 0x0029D552);  // 0029D54D call 0x0001B5C0
    c.edx = 0u;  // 0029D552 xor edx, edx
    W32(c.edi, c.ebp);  // 0029D554 mov [edi], ebp
    W32(c.esi + 0x18u, c.edi);  // 0029D556 mov [esi+0x18], edi
    W32(c.esi + 0xCu, c.edx);  // 0029D559 mov [esi+0x0C], edx
    c.esi = R32(c.esi + 0x8u);  // 0029D55C mov esi, [esi+0x08]
    c.eax = c.esi;  // 0029D55F mov eax, esi
    c.eax = c.eax & 0xFFFu;  // 0029D561 and eax, 0xFFF
    c.esp = c.esp + 0x14u;  // 0029D566 add esp, 0x14
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_0029D5B4;  // 0029D56E jnl 0x0029D5B4
    c.edi = R32(c.eax * 8 + 0x97A96Cu);  // 0029D570 mov edi, [eax*8+0x97A96C]
    c.ecx = c.esi;  // 0029D577 mov ecx, esi
    c.ecx = c.ecx >> 12u;  // 0029D579 shr ecx, 0x0C
    if (c.ecx != c.edi) goto loc_0029D5B4;  // 0029D57E jnz 0x0029D5B4
    if (R32(c.eax * 8 + 0x97A968u) == c.edx) goto loc_0029D5B4;  // 0029D587 jz 0x0029D5B4
    c.eax = c.esi;  // 0029D589 mov eax, esi
    c.eax = c.eax & 0xFFFu;  // 0029D58B and eax, 0xFFF
    c.ecx = 0u;  // 0029D590 xor ecx, ecx
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_0029D5AE;  // 0029D597 jnl 0x0029D5AE
    c.edi = R32(c.eax * 8 + 0x97A96Cu);  // 0029D599 mov edi, [eax*8+0x97A96C]
    c.esi = c.esi >> 12u;  // 0029D5A0 shr esi, 0x0C
    if (c.esi != c.edi) goto loc_0029D5AE;  // 0029D5A5 jnz 0x0029D5AE
    c.ecx = R32(c.eax * 8 + 0x97A968u);  // 0029D5A7 mov ecx, [eax*8+0x97A968]
loc_0029D5AE:
    W32(c.ecx + 0x230u, c.edx);  // 0029D5AE mov [ecx+0x230], edx
loc_0029D5B4:
    c.edi = Pop(c);  // 0029D5B4 pop edi
    c.esi = Pop(c);  // 0029D5B5 pop esi
    c.ebp = Pop(c);  // 0029D5B6 pop ebp
    c.ebx = Pop(c);  // 0029D5B7 pop ebx
    c.ecx = Pop(c);  // 0029D5B8 pop ecx
    return Ret(c);  // 0029D5B9 ret
}

// FS_FOpenFileByMode (002A1B30): opens a file for read, write or append, erroring on a bad mode
void FS_FOpenFileByMode(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.esp + 0xCu);  // 002A1B30 mov eax, [esp+0x0C]
    Push(c, c.ebx);  // 002A1B34 push ebx
    Push(c, c.ebp);  // 002A1B35 push ebp
    Push(c, c.esi);  // 002A1B36 push esi
    c.esi = R32(c.esp + 0x14u);  // 002A1B37 mov esi, [esp+0x14]
    c.ebp = 0u;  // 002A1B3B xor ebp, ebp
    ua = c.eax; ub = 0x3u;
    Push(c, c.edi);  // 002A1B40 push edi
    c.edi = 0x1B39u;  // 002A1B41 mov edi, 0x1B39
    if (ua > ub) goto loc_002A1BA0;  // 002A1B46 jnbe 0x002A1BA0
    switch (R32(c.eax * 4 + 0x2A1C40u)) {  // 002A1B48 jmp [eax*4+0x2A1C40]
    case 0x2A1B4Fu: goto loc_002A1B4F;
    case 0x2A1B6Fu: goto loc_002A1B6F;
    case 0x2A1B8Au: goto loc_002A1B8A;
    case 0x2A1B85u: goto loc_002A1B85;
    default: return Jump(c, R32(c.eax * 4 + 0x2A1C40u));
    }
loc_002A1B4F:
    c.eax = R32(c.esp + 0x14u);  // 002A1B4F mov eax, [esp+0x14]
    Push(c, 0x0u);  // 002A1B53 push 0x00
    Push(c, 0x1u);  // 002A1B55 push 0x01
    Push(c, c.esi);  // 002A1B57 push esi
    Push(c, c.eax);  // 002A1B58 push eax
    W32(0x940280u, 0x1u);  // 002A1B59 mov dword ptr [0x00940280], 0x01
    CallAt(c, 0x0029CDE0, 0x002A1B68);  // 002A1B63 call 0x0029CDE0
    c.esp = c.esp + 0x10u;  // 002A1B68 add esp, 0x10
    c.edi = c.eax;  // 002A1B6B mov edi, eax
    goto loc_002A1BAF;  // 002A1B6D jmp 0x002A1BAF
loc_002A1B6F:
    c.ebx = R32(c.esp + 0x14u);  // 002A1B6F mov ebx, [esp+0x14]
    CallAt(c, 0x0029D3C0, 0x002A1B78);  // 002A1B73 call 0x0029D3C0
    c.edi = 0u;  // 002A1B78 xor edi, edi
    ua = c.eax;
    W32(c.esi, c.eax);  // 002A1B7C mov [esi], eax
    if (ua != 0) goto loc_002A1BAF;  // 002A1B7E jnz 0x002A1BAF
    c.edi = c.edi | 0xFFFFFFFFu;  // 002A1B80 or edi, 0xFFFFFFFF
    goto loc_002A1BAF;  // 002A1B83 jmp 0x002A1BAF
loc_002A1B85:
    c.ebp = 0x1u;  // 002A1B85 mov ebp, 0x01
loc_002A1B8A:
    c.ebx = R32(c.esp + 0x14u);  // 002A1B8A mov ebx, [esp+0x14]
    CallAt(c, 0x0029D1F0, 0x002A1B93);  // 002A1B8E call 0x0029D1F0
    c.edi = 0u;  // 002A1B93 xor edi, edi
    ua = c.eax;
    W32(c.esi, c.eax);  // 002A1B97 mov [esi], eax
    if (ua != 0) goto loc_002A1BAF;  // 002A1B99 jnz 0x002A1BAF
    c.edi = c.edi | 0xFFFFFFFFu;  // 002A1B9B or edi, 0xFFFFFFFF
    goto loc_002A1BAF;  // 002A1B9E jmp 0x002A1BAF
loc_002A1BA0:
    Push(c, 0x837DB8u);  // 002A1BA0 push 0x837DB8
    Push(c, 0x0u);  // 002A1BA5 push 0x00
    CallAt(c, 0x002938F0, 0x002A1BAC);  // 002A1BA7 call 0x002938F0
    c.esp = c.esp + 0x8u;  // 002A1BAC add esp, 0x08
loc_002A1BAF:
    if (c.esi == 0) goto loc_002A1C37;  // 002A1BB1 jz 0x002A1C37
    c.eax = R32(c.esi);  // 002A1BB7 mov eax, [esi]
    if (c.eax == 0) goto loc_002A1C29;  // 002A1BBB jz 0x002A1C29
    c.eax = c.eax + c.eax * 8;  // 002A1BBD lea eax, [eax+eax*8]
    c.eax = c.eax << 5u;  // 002A1BC0 shl eax, 0x05
    c.ecx = R32(c.eax + 0x9477B8u);  // 002A1BC3 mov ecx, [eax+0x9477B8]
    if (c.ecx != 0) {  // 002A1BCB jz 0x002A1BEC
        c.ecx = R32(c.eax + 0x9477A0u);  // 002A1BCD mov ecx, [eax+0x9477A0]
        Push(c, c.ecx);  // 002A1BD3 push ecx
        CallAt(c, 0x00057810, 0x002A1BD9);  // 002A1BD4 call 0x00057810
        c.ecx = R32(c.esi);  // 002A1BD9 mov ecx, [esi]
        c.edx = c.ecx + c.ecx * 8;  // 002A1BDB lea edx, [ecx+ecx*8]
        c.esp = c.esp + 0x4u;  // 002A1BDE add esp, 0x04
        c.edx = c.edx << 5u;  // 002A1BE1 shl edx, 0x05
        W32(c.edx + 0x9477ACu, c.eax);  // 002A1BE4 mov [edx+0x9477AC], eax
        goto loc_002A1C09;  // 002A1BEA jmp 0x002A1C09
    }
    c.eax = R32(c.eax + 0x9477A0u);  // 002A1BEC mov eax, [eax+0x9477A0]
    Push(c, c.eax);  // 002A1BF2 push eax
    CallAt(c, 0x001F062B, 0x002A1BF8);  // 002A1BF3 call 0x001F062B
    c.ecx = R32(c.esi);  // 002A1BF8 mov ecx, [esi]
    c.ecx = c.ecx + c.ecx * 8;  // 002A1BFA lea ecx, [ecx+ecx*8]
    c.esp = c.esp + 0x4u;  // 002A1BFD add esp, 0x04
    c.ecx = c.ecx << 5u;  // 002A1C00 shl ecx, 0x05
    W32(c.ecx + 0x9477ACu, c.eax);  // 002A1C03 mov [ecx+0x9477AC], eax
loc_002A1C09:
    c.eax = R32(c.esi);  // 002A1C09 mov eax, [esi]
    c.edx = c.eax + c.eax * 8;  // 002A1C0B lea edx, [eax+eax*8]
    c.edx = c.edx << 5u;  // 002A1C0E shl edx, 0x05
    W32(c.edx + 0x9477B0u, c.edi);  // 002A1C11 mov [edx+0x9477B0], edi
    c.eax = R32(c.esi);  // 002A1C17 mov eax, [esi]
    c.eax = c.eax + c.eax * 8;  // 002A1C19 lea eax, [eax+eax*8]
    c.eax = c.eax << 5u;  // 002A1C1C shl eax, 0x05
    W32(c.eax + 0x9477BCu, 0x0u);  // 002A1C1F mov dword ptr [eax+0x9477BC], 0x00
loc_002A1C29:
    c.esi = R32(c.esi);  // 002A1C29 mov esi, [esi]
    c.ecx = c.esi + c.esi * 8;  // 002A1C2B lea ecx, [esi+esi*8]
    c.ecx = c.ecx << 5u;  // 002A1C2E shl ecx, 0x05
    W32(c.ecx + 0x9477A8u, c.ebp);  // 002A1C31 mov [ecx+0x9477A8], ebp
loc_002A1C37:
    c.eax = c.edi;  // 002A1C37 mov eax, edi
    c.edi = Pop(c);  // 002A1C39 pop edi
    c.esi = Pop(c);  // 002A1C3A pop esi
    c.ebp = Pop(c);  // 002A1C3B pop ebp
    c.ebx = Pop(c);  // 002A1C3C pop ebx
    return Ret(c);  // 002A1C3D ret
}

// FS_Restart (002A3370): the file system restarted for the checksum feed in the argument: shut down and started again (FS_Startup); without default.cfg, back to the last good game folder (fs_basepath, fs_gamedirvar, fs_restrict reset, a restart and an error) or a fatal error; bro.cfg executed when the game folder changed and not in safe mode; the last good folders kept (0x940360, 0x947718)
void FS_Restart(X86Context& c) {
    Push(c, c.ebx);  // 002A3370 push ebx
    Push(c, c.esi);  // 002A3371 push esi
    c.ebx = 0u;  // 002A3372 xor ebx, ebx
    Push(c, c.ebx);  // 002A3374 push ebx
    CallAt(c, 0x0029A5C0, 0x002A337A);  // 002A3375 call 0x0029A5C0
    c.esi = R32(c.esp + 0x10u);  // 002A337A mov esi, [esp+0x10]
    Push(c, 0x82DFEBu);  // 002A337E push 0x82DFEB
    W32(0x93FCDCu, c.esi);  // 002A3383 mov [0x0093FCDC], esi
    CallAt(c, 0x002A1C50, 0x002A338E);  // 002A3389 call 0x002A1C50
    Push(c, c.ebx);  // 002A338E push ebx
    Push(c, 0x837E5Cu);  // 002A338F push 0x837E5C
    CallAt(c, 0x002A1FD0, 0x002A3399);  // 002A3394 call 0x002A1FD0
    c.esp = c.esp + 0x10u;  // 002A3399 add esp, 0x10
    if (int32_t(c.eax) <= 0) {  // 002A339E jnle 0x002A340F
        if (uint32_t(R8(0x940360u)) != (c.ebx & 0xFF)) {  // 002A33A6 jz 0x002A33FC
            Push(c, 0x1u);  // 002A33A8 push 0x01
            Push(c, 0x940360u);  // 002A33AA push 0x940360
            Push(c, 0x837EB4u);  // 002A33AF push 0x837EB4
            CallAt(c, 0x0029C030, 0x002A33B9);  // 002A33B4 call 0x0029C030
            Push(c, 0x1u);  // 002A33B9 push 0x01
            Push(c, 0x947718u);  // 002A33BB push 0x947718
            Push(c, 0x837E00u);  // 002A33C0 push 0x837E00
            CallAt(c, 0x0029C030, 0x002A33CA);  // 002A33C5 call 0x0029C030
            Push(c, 0x1u);  // 002A33CA push 0x01
            Push(c, 0x82E098u);  // 002A33CC push 0x82E098
            Push(c, 0x837E88u);  // 002A33D1 push 0x837E88
            W8(0x940360u, uint8_t((c.ebx & 0xFF)));  // 002A33D6 mov byte ptr [0x00940360], bl
            W8(0x947718u, uint8_t((c.ebx & 0xFF)));  // 002A33DC mov byte ptr [0x00947718], bl
            CallAt(c, 0x0029C030, 0x002A33E7);  // 002A33E2 call 0x0029C030
            Push(c, c.esi);  // 002A33E7 push esi
            CallAt(c, 0x002A3370, 0x002A33ED);  // 002A33E8 call 0x002A3370
            Push(c, 0x837DE8u);  // 002A33ED push 0x837DE8
            Push(c, 0x1u);  // 002A33F2 push 0x01
            CallAt(c, 0x002938F0, 0x002A33F9);  // 002A33F4 call 0x002938F0
            c.esp = c.esp + 0x30u;  // 002A33F9 add esp, 0x30
        }
        Push(c, 0x837E5Cu);  // 002A33FC push 0x837E5C
        Push(c, 0x837E10u);  // 002A3401 push 0x837E10
        Push(c, c.ebx);  // 002A3406 push ebx
        CallAt(c, 0x002938F0, 0x002A340C);  // 002A3407 call 0x002938F0
        c.esp = c.esp + 0xCu;  // 002A340C add esp, 0x0C
    }
    c.eax = R32(0x940A08u);  // 002A340F mov eax, [0x00940A08]
    c.eax = R32(c.eax + 0x4u);  // 002A3414 mov eax, [eax+0x04]
    if (c.eax != c.ebx) {  // 002A3419 jz 0x002A3432
        Push(c, 0x1869Fu);  // 002A341B push 0x1869F
        Push(c, 0x947718u);  // 002A3420 push 0x947718
        Push(c, c.eax);  // 002A3425 push eax
        CallAt(c, 0x000441C0, 0x002A342B);  // 002A3426 call 0x000441C0
        c.esp = c.esp + 0xCu;  // 002A342B add esp, 0x0C
        if (c.eax == c.ebx) goto loc_002A3452;  // 002A3430 jz 0x002A3452
    }
    CallAt(c, 0x002999E0, 0x002A3437);  // 002A3432 call 0x002999E0
    if (c.eax != 0) goto loc_002A3452;  // 002A3439 jnz 0x002A3452
    Push(c, 0x837DE0u);  // 002A343B push 0x837DE0
    Push(c, 0x837DD4u);  // 002A3440 push 0x837DD4
    CallAt(c, 0x002A93D0, 0x002A344A);  // 002A3445 call 0x002A93D0
    c.esp = c.esp + 0x8u;  // 002A344A add esp, 0x08
    CallAt(c, 0x002AABB0, 0x002A3452);  // 002A344D call 0x002AABB0
loc_002A3452:
    c.ecx = R32(0x9403E4u);  // 002A3452 mov ecx, [0x009403E4]
    c.edx = R32(c.ecx + 0x4u);  // 002A3458 mov edx, [ecx+0x04]
    Push(c, 0x7Fu);  // 002A345B push 0x7F
    Push(c, c.edx);  // 002A345D push edx
    Push(c, 0x940360u);  // 002A345E push 0x940360
    CallAt(c, 0x001EED80, 0x002A3468);  // 002A3463 call 0x001EED80
    c.eax = R32(0x940A08u);  // 002A3468 mov eax, [0x00940A08]
    W8(0x9403DFu, uint8_t((c.ebx & 0xFF)));  // 002A346D mov byte ptr [0x009403DF], bl
    c.ecx = R32(c.eax + 0x4u);  // 002A3473 mov ecx, [eax+0x04]
    Push(c, 0x7Fu);  // 002A3476 push 0x7F
    Push(c, c.ecx);  // 002A3478 push ecx
    Push(c, 0x947718u);  // 002A3479 push 0x947718
    CallAt(c, 0x001EED80, 0x002A3483);  // 002A347E call 0x001EED80
    c.esp = c.esp + 0x18u;  // 002A3483 add esp, 0x18
    c.esi = Pop(c);  // 002A3486 pop esi
    W8(0x947797u, uint8_t((c.ebx & 0xFF)));  // 002A3487 mov byte ptr [0x00947797], bl
    c.ebx = Pop(c);  // 002A348D pop ebx
    return Ret(c);  // 002A348E ret
}
}  // namespace decomp

DECOMP_FUNC(00222C20) { decomp::LiveMgr_SetVoiceEnabled(ctx); }
DECOMP_FUNC(00222DF0) { decomp::LiveMgrBase_Construct(ctx); }
DECOMP_HOOKED_FUNC(0028CBD0) { decomp::Pak_ParseFli(ctx); }
DECOMP_FUNC(00297AF0) { decomp::FS_Read(ctx); }
DECOMP_FUNC(0029D500) { decomp::Scr_UnlinkEntityWaitList(ctx); }
DECOMP_FUNC(002A1B30) { decomp::FS_FOpenFileByMode(ctx); }
DECOMP_FUNC(002A3370) { decomp::FS_Restart(ctx); }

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
}  // namespace

// Voice_RegisterLocalTalkers (00222AA0): registers each local controller with a headset as a voice talker
void Voice_RegisterLocalTalkers(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 00222AA0 push ebp
    Push(c, c.esi);  // 00222AA1 push esi
    Push(c, c.edi);  // 00222AA2 push edi
    c.edi = c.eax;  // 00222AA3 mov edi, eax
    CallAt(c, 0x00379EB0, 0x00222AAA);  // 00222AA5 call 0x00379EB0
    c.ebp = 0u;  // 00222AAA xor ebp, ebp
    ua = c.eax; ub = c.ebp;
    W32(c.edi + 0x440Cu, c.eax);  // 00222AAE mov [edi+0x440C], eax
    if (ua == ub) goto loc_00222BF5;  // 00222AB4 jz 0x00222BF5
    Push(c, c.ebx);  // 00222ABA push ebx
    c.ebx = 0u;  // 00222ABB xor ebx, ebx
    c.esi = c.edi + 0x3Cu;  // 00222ABD lea esi, [edi+0x3C]
loc_00222AC0:
    c.eax = R32(c.edi + 0x4434u);  // 00222AC0 mov eax, [edi+0x4434]
    Push(c, c.ebx);  // 00222AC6 push ebx
    Push(c, c.eax);  // 00222AC7 push eax
    CallAt(c, 0x000E0735, 0x00222ACD);  // 00222AC8 call 0x000E0735
    c.eax = R32(c.edi + 0x440Cu);  // 00222ACD mov eax, [edi+0x440C]
    c.ecx = R32(c.eax + c.ebp * 1);  // 00222AD3 mov ecx, [eax+ebp*1]
    if (c.ecx == R32(c.esi - 0x8u)) {  // 00222AD9 jnz 0x00222AE8
        c.edx = R32(c.eax + c.ebp * 1 + 0x4u);  // 00222ADB mov edx, [eax+ebp*1+0x04]
        if (c.edx == R32(c.esi - 0x4u)) goto loc_00222BDA;  // 00222AE2 jz 0x00222BDA
    }
    if (R32(c.edi + 0x8u) != 0x2u) goto loc_00222B03;  // 00222AEC jnz 0x00222B03
    c.eax = R32(c.esi - 0x8u);  // 00222AEE mov eax, [esi-0x08]
    c.eax = c.eax | R32(c.esi - 0x4u);  // 00222AF1 or eax, [esi-0x04]
    if (c.eax == 0) goto loc_00222B03;  // 00222AF4 jz 0x00222B03
    c.eax = R32(c.edi + 0x24u);  // 00222AF6 mov eax, [edi+0x24]
    c.ecx = R32(c.eax);  // 00222AF9 mov ecx, [eax]
    c.edx = c.esi - 0xCu;  // 00222AFB lea edx, [esi-0x0C]
    Push(c, c.edx);  // 00222AFE push edx
    Push(c, c.eax);  // 00222AFF push eax
    CallAt(c, R32(c.ecx + 0x4u), 0x00222B03);  // 00222B00 call [ecx+0x04]
loc_00222B03:
    c.eax = R32(c.esi - 0xCu);  // 00222B03 mov eax, [esi-0x0C]
    c.ecx = c.esi - 0xCu;  // 00222B06 lea ecx, [esi-0x0C]
    CallAt(c, R32(c.eax + 0x18u), 0x00222B0C);  // 00222B09 call [eax+0x18]
    c.ecx = R32(c.edi + 0x440Cu);  // 00222B0C mov ecx, [edi+0x440C]
    c.edx = R32(c.ecx + c.ebp * 1);  // 00222B12 mov edx, [ecx+ebp*1]
    c.eax = c.ecx + c.ebp * 1;  // 00222B15 lea eax, [ecx+ebp*1]
    c.edx = c.edx | R32(c.eax + 0x4u);  // 00222B18 or edx, [eax+0x04]
    if (c.edx == 0) goto loc_00222BDA;  // 00222B1B jz 0x00222BDA
    c.ecx = R32(c.eax);  // 00222B21 mov ecx, [eax]
    W32(c.esi - 0x8u, c.ecx);  // 00222B23 mov [esi-0x08], ecx
    c.edx = R32(c.eax + 0x4u);  // 00222B26 mov edx, [eax+0x04]
    W32(c.esi - 0x4u, c.edx);  // 00222B29 mov [esi-0x04], edx
    c.eax = R32(c.eax + 0x8u);  // 00222B2C mov eax, [eax+0x08]
    ua = (c.eax & 0xFF); ub = 0x3u;
    W32(c.esi, c.eax);  // 00222B31 mov [esi], eax
    if ((ua & ub) != 0) {  // 00222B33 jz 0x00222B3E
        W32(c.esi + 0x28u, 0x2u);  // 00222B35 mov dword ptr [esi+0x28], 0x02
        goto loc_00222B5C;  // 00222B3C jmp 0x00222B5C
    }
    if ((c.eax & 0x10000u) != 0) {  // 00222B43 jz 0x00222B55
        W32(c.esi + 0x28u, 0x2u);  // 00222B45 mov dword ptr [esi+0x28], 0x02
        W8(c.edi + 0x4438u, uint8_t(0x1u));  // 00222B4C mov byte ptr [edi+0x4438], 0x01
        goto loc_00222B5C;  // 00222B53 jmp 0x00222B5C
    }
    W32(c.esi + 0x28u, 0x1u);  // 00222B55 mov dword ptr [esi+0x28], 0x01
loc_00222B5C:
    c.ecx = R32(c.edi + 0x440Cu);  // 00222B5C mov ecx, [edi+0x440C]
    c.edx = c.ecx + c.ebp * 1 + 0xCu;  // 00222B62 lea edx, [ecx+ebp*1+0x0C]
    Push(c, c.edx);  // 00222B66 push edx
    c.eax = c.esi + 0x4u;  // 00222B67 lea eax, [esi+0x04]
    Push(c, 0x83CA94u);  // 00222B6A push 0x83CA94
    Push(c, c.eax);  // 00222B6F push eax
    CallAt(c, 0x001F0A56, 0x00222B75);  // 00222B70 call 0x001F0A56
    c.eax = R32(c.edi + 0x4470u);  // 00222B75 mov eax, [edi+0x4470]
    c.esp = c.esp + 0xCu;  // 00222B7B add esp, 0x0C
    ua = c.eax; ub = 0x1u;
    c.ecx = c.ebx;  // 00222B81 mov ecx, ebx
    if (ua == ub) {  // 00222B83 jnz 0x00222B87
        c.ecx = 0u;  // 00222B85 xor ecx, ecx
    }
    c.edx = c.ecx;  // 00222B87 mov edx, ecx
    c.edx = uint32_t(uint32_t(c.edx) * uint32_t(0xFE8u));  // 00222B89 imul edx, edx, 0xFE8
    c.eax = R32(c.edx + c.edi * 1 + 0x6Cu);  // 00222B8F mov eax, [edx+edi*1+0x6C]
    ua = (c.eax & 0xFF); ub = 0x1u;
    c.edx = c.edx + c.edi * 1 + 0x6Cu;  // 00222B95 lea edx, [edx+edi*1+0x6C]
    if ((ua & ub) == 0) {  // 00222B99 jnz 0x00222BBD
        Push(c, 0x0u);  // 00222B9B push 0x00
        c.eax = c.eax | 0x1u;  // 00222B9D or eax, 0x01
        Push(c, 0x0u);  // 00222BA0 push 0x00
        W32(c.edx, c.eax);  // 00222BA2 mov [edx], eax
        c.edx = R32(c.edi + 0x4414u);  // 00222BA4 mov edx, [edi+0x4414]
        Push(c, c.edx);  // 00222BAA push edx
        c.edx = R32(c.edi + 0x4410u);  // 00222BAB mov edx, [edi+0x4410]
        Push(c, c.edx);  // 00222BB1 push edx
        Push(c, c.eax);  // 00222BB2 push eax
        c.eax = R32(c.edi + 0x14u);  // 00222BB3 mov eax, [edi+0x14]
        Push(c, c.ecx);  // 00222BB6 push ecx
        Push(c, c.eax);  // 00222BB7 push eax
        CallAt(c, 0x000D3EE3, 0x00222BBD);  // 00222BB8 call 0x000D3EE3
    }
    if (R32(c.edi + 0x8u) != 0x2u) goto loc_00222BD3;  // 00222BC1 jnz 0x00222BD3
    c.eax = R32(c.edi + 0x24u);  // 00222BC3 mov eax, [edi+0x24]
    if (c.eax == 0) goto loc_00222BD3;  // 00222BC8 jz 0x00222BD3
    c.edx = R32(c.eax);  // 00222BCA mov edx, [eax]
    c.ecx = c.esi - 0xCu;  // 00222BCC lea ecx, [esi-0x0C]
    Push(c, c.ecx);  // 00222BCF push ecx
    Push(c, c.eax);  // 00222BD0 push eax
    CallAt(c, R32(c.edx), 0x00222BD3);  // 00222BD1 call [edx]
loc_00222BD3:
    c.eax = c.ebx;  // 00222BD3 mov eax, ebx
    CallAt(c, 0x00221090, 0x00222BDA);  // 00222BD5 call 0x00221090
loc_00222BDA:
    c.ebp = c.ebp + 0x70u;  // 00222BDA add ebp, 0x70
    c.ebx = c.ebx + 1u;  // 00222BDD inc ebx
    c.esi = c.esi + 0xFE8u;  // 00222BDE add esi, 0xFE8
    if (int32_t(c.ebp) < int32_t(0x1C0u)) goto loc_00222AC0;  // 00222BEA jl 0x00222AC0
    c.ebx = Pop(c);  // 00222BF0 pop ebx
    c.edi = Pop(c);  // 00222BF1 pop edi
    c.esi = Pop(c);  // 00222BF2 pop esi
    c.ebp = Pop(c);  // 00222BF3 pop ebp
    return Ret(c);  // 00222BF4 ret
loc_00222BF5:
    W32(c.edi + 0x4u, c.ebp);  // 00222BF5 mov [edi+0x04], ebp
    c.esi = c.edi + 0x30u;  // 00222BF8 lea esi, [edi+0x30]
    c.edi = 0x4u;  // 00222BFB mov edi, 0x04
loc_00222C00:
    c.eax = R32(c.esi);  // 00222C00 mov eax, [esi]
    c.ecx = c.esi;  // 00222C02 mov ecx, esi
    CallAt(c, R32(c.eax + 0x18u), 0x00222C07);  // 00222C04 call [eax+0x18]
    c.esi = c.esi + 0xFE8u;  // 00222C07 add esi, 0xFE8
    c.edi = c.edi - 1u;  // 00222C0D dec edi
    if (c.edi != 0) goto loc_00222C00;  // 00222C0E jnz 0x00222C00
    c.edi = Pop(c);  // 00222C10 pop edi
    c.esi = Pop(c);  // 00222C11 pop esi
    c.ebp = Pop(c);  // 00222C12 pop ebp
    return Ret(c);  // 00222C13 ret
}

// Sys_ListFilteredFiles (00223800): lists the files under a directory that match a filter, recursing into subdirectories
void Sys_ListFilteredFiles(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x244u;  // 00223800 sub esp, 0x244
    Push(c, c.ebp);  // 00223806 push ebp
    c.ebp = R32(c.esp + 0x258u);  // 00223807 mov ebp, [esp+0x258]
    Push(c, c.esi);  // 0022380E push esi
    c.esi = c.eax;  // 0022380F mov esi, eax
    if (int32_t(R32(c.ebp)) >= int32_t(0xFFFu)) goto loc_002239A6;  // 00223818 jnl 0x002239A6
    Push(c, c.ebx);  // 0022381E push ebx
    c.ebx = R32(c.esp + 0x254u);  // 0022381F mov ebx, [esp+0x254]
    c.eax = c.ebx;  // 00223826 mov eax, ebx
    c.edx = c.eax + 0x1u;  // 00223828 lea edx, [eax+0x01]
    goto loc_00223830;  // 0022382B jmp 0x00223830
loc_00223830:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00223830 mov cl, byte ptr [eax]
    c.eax = c.eax + 1u;  // 00223832 inc eax
    if ((c.ecx & 0xFF) != 0) goto loc_00223830;  // 00223835 jnz 0x00223830
    ua = c.eax; ub = c.edx;
    c.eax = c.eax - c.edx;  // 00223837 sub eax, edx
    Push(c, c.edi);  // 00223839 push edi
    W32(c.esp + 0x10u, c.eax);  // 0022383A mov [esp+0x10], eax
    c.edi = c.esp + 0x1D4u;  // 0022383E lea edi, [esp+0x1D4]
    if (ua != ub) {  // 00223845 jz 0x0022385D
        Push(c, c.ebx);  // 00223847 push ebx
        Push(c, c.esi);  // 00223848 push esi
        Push(c, 0x83CAD0u);  // 00223849 push 0x83CAD0
        c.esi = 0x80u;  // 0022384E mov esi, 0x80
        CallAt(c, 0x002A9460, 0x00223858);  // 00223853 call 0x002A9460
        c.esp = c.esp + 0xCu;  // 00223858 add esp, 0x0C
        goto loc_00223870;  // 0022385B jmp 0x00223870
    }
    Push(c, c.esi);  // 0022385D push esi
    Push(c, 0x83CAC8u);  // 0022385E push 0x83CAC8
    c.esi = 0x80u;  // 00223863 mov esi, 0x80
    CallAt(c, 0x002A9460, 0x0022386D);  // 00223868 call 0x002A9460
    c.esp = c.esp + 0x8u;  // 0022386D add esp, 0x08
loc_00223870:
    c.eax = c.esp + 0x94u;  // 00223870 lea eax, [esp+0x94]
    Push(c, c.eax);  // 00223877 push eax
    c.ecx = c.esp + 0x1D8u;  // 00223878 lea ecx, [esp+0x1D8]
    Push(c, c.ecx);  // 0022387F push ecx
    CallAt(c, 0x001E79AD, 0x00223885);  // 00223880 call 0x001E79AD
    c.esi = c.eax;  // 00223885 mov esi, eax
    ua = c.esi; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x10u, c.esi);  // 0022388A mov [esp+0x10], esi
    if (ua == ub) goto loc_002239A4;  // 0022388E jz 0x002239A4
loc_00223894:
    if ((uint32_t(R8(c.esp + 0x94u)) & 0x10u) != 0) {  // 0022389C jz 0x00223904
        Push(c, 0x1869Fu);  // 0022389E push 0x1869F
        c.edx = c.esp + 0xC4u;  // 002238A3 lea edx, [esp+0xC4]
        Push(c, 0x82D700u);  // 002238AA push 0x82D700
        Push(c, c.edx);  // 002238AF push edx
        CallAt(c, 0x000441C0, 0x002238B5);  // 002238B0 call 0x000441C0
        c.esp = c.esp + 0xCu;  // 002238B5 add esp, 0x0C
        if (c.eax == 0) goto loc_00223984;  // 002238BA jz 0x00223984
        Push(c, 0x1869Fu);  // 002238C0 push 0x1869F
        c.eax = c.esp + 0xC4u;  // 002238C5 lea eax, [esp+0xC4]
        Push(c, 0x8380A4u);  // 002238CC push 0x8380A4
        Push(c, c.eax);  // 002238D1 push eax
        CallAt(c, 0x000441C0, 0x002238D7);  // 002238D2 call 0x000441C0
        c.esp = c.esp + 0xCu;  // 002238D7 add esp, 0x0C
        if (c.eax == 0) goto loc_00223984;  // 002238DC jz 0x00223984
        Push(c, 0x1869Fu);  // 002238E2 push 0x1869F
        c.ecx = c.esp + 0xC4u;  // 002238E7 lea ecx, [esp+0xC4]
        Push(c, 0x83CAC4u);  // 002238EE push 0x83CAC4
        Push(c, c.ecx);  // 002238F3 push ecx
        CallAt(c, 0x000441C0, 0x002238F9);  // 002238F4 call 0x000441C0
        c.esp = c.esp + 0xCu;  // 002238F9 add esp, 0x0C
        if (c.eax == 0) goto loc_00223984;  // 002238FE jz 0x00223984
    }
    if (int32_t(R32(c.ebp)) >= int32_t(0xFFFu)) goto loc_0022399E;  // 0022390B jnl 0x0022399E
    ua = c.ebx;
    c.edi = c.esp + 0x14u;  // 00223913 lea edi, [esp+0x14]
    c.esi = 0x80u;  // 00223917 mov esi, 0x80
    if (ua != 0) {  // 0022391C jz 0x00223936
        c.edx = c.esp + 0xC0u;  // 0022391E lea edx, [esp+0xC0]
        Push(c, c.edx);  // 00223925 push edx
        Push(c, c.ebx);  // 00223926 push ebx
        Push(c, 0x83CABCu);  // 00223927 push 0x83CABC
        CallAt(c, 0x002A9460, 0x00223931);  // 0022392C call 0x002A9460
        c.esp = c.esp + 0xCu;  // 00223931 add esp, 0x0C
        goto loc_0022394B;  // 00223934 jmp 0x0022394B
    }
    c.eax = c.esp + 0xC0u;  // 00223936 lea eax, [esp+0xC0]
    Push(c, c.eax);  // 0022393D push eax
    Push(c, 0x82DDD4u);  // 0022393E push 0x82DDD4
    CallAt(c, 0x002A9460, 0x00223948);  // 00223943 call 0x002A9460
    c.esp = c.esp + 0x8u;  // 00223948 add esp, 0x08
loc_0022394B:
    c.edx = R32(c.esp + 0x25Cu);  // 0022394B mov edx, [esp+0x25C]
    Push(c, 0x0u);  // 00223952 push 0x00
    c.eax = c.esp + 0x18u;  // 00223954 lea eax, [esp+0x18]
    CallAt(c, 0x00299CC0, 0x0022395D);  // 00223958 call 0x00299CC0
    c.esp = c.esp + 0x4u;  // 0022395D add esp, 0x04
    if (c.eax == 0) goto loc_00223984;  // 00223962 jz 0x00223984
    c.ebx = c.esp + 0x14u;  // 00223964 lea ebx, [esp+0x14]
    CallAt(c, 0x00299C80, 0x0022396D);  // 00223968 call 0x00299C80
    c.ecx = R32(c.ebp);  // 0022396D mov ecx, [ebp]
    c.edx = R32(c.esp + 0x260u);  // 00223970 mov edx, [esp+0x260]
    c.ebx = R32(c.esp + 0x258u);  // 00223977 mov ebx, [esp+0x258]
    W32(c.edx + c.ecx * 4, c.eax);  // 0022397E mov [edx+ecx*4], eax
    W32(c.ebp, R32(c.ebp) + 1u);  // 00223981 inc [ebp]
loc_00223984:
    c.esi = R32(c.esp + 0x10u);  // 00223984 mov esi, [esp+0x10]
    c.eax = c.esp + 0x94u;  // 00223988 lea eax, [esp+0x94]
    Push(c, c.eax);  // 0022398F push eax
    Push(c, c.esi);  // 00223990 push esi
    CallAt(c, 0x001E7ABA, 0x00223996);  // 00223991 call 0x001E7ABA
    if (c.eax != 0) goto loc_00223894;  // 00223998 jnz 0x00223894
loc_0022399E:
    Push(c, c.esi);  // 0022399E push esi
    CallAt(c, 0x001E7B0B, 0x002239A4);  // 0022399F call 0x001E7B0B
loc_002239A4:
    c.edi = Pop(c);  // 002239A4 pop edi
    c.ebx = Pop(c);  // 002239A5 pop ebx
loc_002239A6:
    c.esi = Pop(c);  // 002239A6 pop esi
    c.ebp = Pop(c);  // 002239A7 pop ebp
    c.esp = c.esp + 0x244u;  // 002239A8 add esp, 0x244
    return Ret(c);  // 002239AE ret
}

// Com_InitSmallHeap (00299AF0): sets up the small block heap
void Com_InitSmallHeap(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0xC4u;  // 00299AF0 sub esp, 0xC4
    W32(c.esp, 0x0u);  // 00299AF6 mov dword ptr [esp], 0x00
    c.eax = c.esp + 0xCu;  // 00299AFD lea eax, [esp+0x0C]
    c.ecx = 0x10u;  // 00299B01 mov ecx, 0x10
    c.edx = 0x4u;  // 00299B06 mov edx, 0x04
    goto loc_00299B10;  // 00299B0B jmp 0x00299B10
loc_00299B10:
    W32(c.eax - 0x8u, 0x0u);  // 00299B10 mov dword ptr [eax-0x08], 0x00
    W32(c.eax - 0x4u, c.edx);  // 00299B17 mov [eax-0x04], edx
    W32(c.eax, 0x0u);  // 00299B1A mov dword ptr [eax], 0x00
    c.eax = c.eax + 0xCu;  // 00299B20 add eax, 0x0C
    c.ecx = c.ecx - 1u;  // 00299B23 dec ecx
    if (c.ecx != 0) goto loc_00299B10;  // 00299B24 jnz 0x00299B10
    c.eax = R32(c.esp);  // 00299B26 mov eax, [esp]
    ua = c.eax; ub = 0x10u;
    Push(c, c.esi);  // 00299B2C push esi
    c.ecx = 0x14u;  // 00299B2D mov ecx, 0x14
    c.esi = 0x1000u;  // 00299B32 mov esi, 0x1000
    if (int32_t(ua) < int32_t(ub)) {  // 00299B37 jnl 0x00299B51
        c.eax = c.eax + c.eax * 2;  // 00299B39 lea eax, [eax+eax*2]
        c.eax = c.esp + c.eax * 4 + 0x8u;  // 00299B3C lea eax, [esp+eax*4+0x08]
        W32(c.eax, c.ecx);  // 00299B40 mov [eax], ecx
        W32(c.eax + 0x4u, c.edx);  // 00299B42 mov [eax+0x04], edx
        W32(c.eax + 0x8u, c.esi);  // 00299B45 mov [eax+0x08], esi
        c.eax = R32(c.esp + 0x4u);  // 00299B48 mov eax, [esp+0x04]
        c.eax = c.eax + 1u;  // 00299B4C inc eax
        W32(c.esp + 0x4u, c.eax);  // 00299B4D mov [esp+0x04], eax
    }
    c.edx = 0x10u;  // 00299B51 mov edx, 0x10
    ua = c.eax; ub = c.edx;
    c.ecx = 0x20u;  // 00299B58 mov ecx, 0x20
    c.esi = 0x800u;  // 00299B5D mov esi, 0x800
    if (int32_t(ua) < int32_t(ub)) {  // 00299B62 jnl 0x00299B7C
        c.eax = c.eax + c.eax * 2;  // 00299B64 lea eax, [eax+eax*2]
        c.eax = c.esp + c.eax * 4 + 0x8u;  // 00299B67 lea eax, [esp+eax*4+0x08]
        W32(c.eax, c.ecx);  // 00299B6B mov [eax], ecx
        W32(c.eax + 0x4u, c.edx);  // 00299B6D mov [eax+0x04], edx
        W32(c.eax + 0x8u, c.esi);  // 00299B70 mov [eax+0x08], esi
        c.eax = R32(c.esp + 0x4u);  // 00299B73 mov eax, [esp+0x04]
        c.eax = c.eax + 1u;  // 00299B77 inc eax
        W32(c.esp + 0x4u, c.eax);  // 00299B78 mov [esp+0x04], eax
    }
    c.edx = 0x10u;  // 00299B7C mov edx, 0x10
    ua = c.eax; ub = c.edx;
    c.ecx = 0x40u;  // 00299B83 mov ecx, 0x40
    c.esi = 0x800u;  // 00299B88 mov esi, 0x800
    if (int32_t(ua) < int32_t(ub)) {  // 00299B8D jnl 0x00299BA7
        c.eax = c.eax + c.eax * 2;  // 00299B8F lea eax, [eax+eax*2]
        c.eax = c.esp + c.eax * 4 + 0x8u;  // 00299B92 lea eax, [esp+eax*4+0x08]
        W32(c.eax, c.ecx);  // 00299B96 mov [eax], ecx
        W32(c.eax + 0x4u, c.edx);  // 00299B98 mov [eax+0x04], edx
        W32(c.eax + 0x8u, c.esi);  // 00299B9B mov [eax+0x08], esi
        c.eax = R32(c.esp + 0x4u);  // 00299B9E mov eax, [esp+0x04]
        c.eax = c.eax + 1u;  // 00299BA2 inc eax
        W32(c.esp + 0x4u, c.eax);  // 00299BA3 mov [esp+0x04], eax
    }
    c.edx = 0x10u;  // 00299BA7 mov edx, 0x10
    ua = c.eax; ub = c.edx;
    c.ecx = 0x80u;  // 00299BAE mov ecx, 0x80
    c.esi = 0x400u;  // 00299BB3 mov esi, 0x400
    if (int32_t(ua) < int32_t(ub)) {  // 00299BB8 jnl 0x00299BD2
        c.eax = c.eax + c.eax * 2;  // 00299BBA lea eax, [eax+eax*2]
        c.eax = c.esp + c.eax * 4 + 0x8u;  // 00299BBD lea eax, [esp+eax*4+0x08]
        W32(c.eax, c.ecx);  // 00299BC1 mov [eax], ecx
        W32(c.eax + 0x4u, c.edx);  // 00299BC3 mov [eax+0x04], edx
        W32(c.eax + 0x8u, c.esi);  // 00299BC6 mov [eax+0x08], esi
        c.eax = R32(c.esp + 0x4u);  // 00299BC9 mov eax, [esp+0x04]
        c.eax = c.eax + 1u;  // 00299BCD inc eax
        W32(c.esp + 0x4u, c.eax);  // 00299BCE mov [esp+0x04], eax
    }
    c.edx = 0x10u;  // 00299BD2 mov edx, 0x10
    ua = c.eax; ub = c.edx;
    c.ecx = 0x100u;  // 00299BD9 mov ecx, 0x100
    c.esi = 0x1C2u;  // 00299BDE mov esi, 0x1C2
    if (int32_t(ua) < int32_t(ub)) {  // 00299BE3 jnl 0x00299BF8
        c.eax = c.eax + c.eax * 2;  // 00299BE5 lea eax, [eax+eax*2]
        c.eax = c.esp + c.eax * 4 + 0x8u;  // 00299BE8 lea eax, [esp+eax*4+0x08]
        W32(c.eax, c.ecx);  // 00299BEC mov [eax], ecx
        W32(c.eax + 0x4u, c.edx);  // 00299BEE mov [eax+0x04], edx
        W32(c.eax + 0x8u, c.esi);  // 00299BF1 mov [eax+0x08], esi
        W32(c.esp + 0x4u, R32(c.esp + 0x4u) + 1u);  // 00299BF4 inc [esp+0x04]
    }
    Push(c, 0x3Cu);  // 00299BF8 push 0x3C
    CallAt(c, 0x00042C10, 0x00299BFF);  // 00299BFA call 0x00042C10
    c.esp = c.esp + 0x4u;  // 00299BFF add esp, 0x04
    ua = c.eax;
    c.esi = Pop(c);  // 00299C04 pop esi
    if (ua != 0) {  // 00299C05 jz 0x00299C19
        Push(c, 0x0u);  // 00299C07 push 0x00
        Push(c, 0x0u);  // 00299C09 push 0x00
        c.ecx = c.esp + 0x8u;  // 00299C0B lea ecx, [esp+0x08]
        Push(c, c.ecx);  // 00299C0F push ecx
        c.ecx = c.eax;  // 00299C10 mov ecx, eax
        CallAt(c, 0x00044770, 0x00299C17);  // 00299C12 call 0x00044770
        goto loc_00299C1B;  // 00299C17 jmp 0x00299C1B
    }
    c.eax = 0u;  // 00299C19 xor eax, eax
loc_00299C1B:
    W32(0x947700u, c.eax);  // 00299C1B mov [0x00947700], eax
    W32(0x95F570u, c.eax);  // 00299C20 mov [0x0095F570], eax
    W32(0x95F568u, c.eax);  // 00299C25 mov [0x0095F568], eax
    W32(0x95F574u, c.eax);  // 00299C2A mov [0x0095F574], eax
    W32(0x95F56Cu, c.eax);  // 00299C2F mov [0x0095F56C], eax
    W32(0x95F5CCu, c.eax);  // 00299C34 mov [0x0095F5CC], eax
    W32(0x95F494u, c.eax);  // 00299C39 mov [0x0095F494], eax
    W32(0x95F488u, c.eax);  // 00299C3E mov [0x0095F488], eax
    W32(0x95F48Cu, c.eax);  // 00299C43 mov [0x0095F48C], eax
    W32(0x95F6D4u, c.eax);  // 00299C48 mov [0x0095F6D4], eax
    W32(0x95F598u, c.eax);  // 00299C4D mov [0x0095F598], eax
    W32(0x95F5BCu, c.eax);  // 00299C52 mov [0x0095F5BC], eax
    W32(0x95F5C8u, c.eax);  // 00299C57 mov [0x0095F5C8], eax
    W32(0x95F520u, c.eax);  // 00299C5C mov [0x0095F520], eax
    W32(0x95F498u, c.eax);  // 00299C61 mov [0x0095F498], eax
    CallAt(c, 0x0028F4B0, 0x00299C6B);  // 00299C66 call 0x0028F4B0
    CallAt(c, 0x002F67A0, 0x00299C70);  // 00299C6B call 0x002F67A0
    c.esp = c.esp + 0xC4u;  // 00299C70 add esp, 0xC4
    return Ret(c);  // 00299C76 ret
}
}  // namespace decomp

DECOMP_FUNC(00222AA0) { decomp::Voice_RegisterLocalTalkers(ctx); }
DECOMP_FUNC(00223800) { decomp::Sys_ListFilteredFiles(ctx); }
DECOMP_FUNC(00299AF0) { decomp::Com_InitSmallHeap(ctx); }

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
}  // namespace

// R_Register (0023C4E0): registers the renderer cvars
void R_Register(X86Context& c) {
    Push(c, c.esi);  // 0023C4E0 push esi
    Push(c, 0x48u);  // 0023C4E1 push 0x48
    Push(c, 0x82E098u);  // 0023C4E3 push 0x82E098
    Push(c, 0x8340D0u);  // 0023C4E8 push 0x8340D0
    CallAt(c, 0x0029C2D0, 0x0023C4F2);  // 0023C4ED call 0x0029C2D0
    Push(c, 0x21u);  // 0023C4F2 push 0x21
    Push(c, 0x82E098u);  // 0023C4F4 push 0x82E098
    Push(c, 0x83C3C8u);  // 0023C4F9 push 0x83C3C8
    W32(0x95E704u, c.eax);  // 0023C4FE mov [0x0095E704], eax
    CallAt(c, R32(0x95E650u), 0x0023C509);  // 0023C503 call [0x0095E650]
    Push(c, 0x21u);  // 0023C509 push 0x21
    Push(c, 0x8398E0u);  // 0023C50B push 0x8398E0
    Push(c, 0x83C3C0u);  // 0023C510 push 0x83C3C0
    W32(0x95E718u, c.eax);  // 0023C515 mov [0x0095E718], eax
    CallAt(c, R32(0x95E650u), 0x0023C520);  // 0023C51A call [0x0095E650]
    Push(c, 0x21u);  // 0023C520 push 0x21
    Push(c, 0x82E058u);  // 0023C522 push 0x82E058
    Push(c, 0x83C3B0u);  // 0023C527 push 0x83C3B0
    W32(0x95E610u, c.eax);  // 0023C52C mov [0x0095E610], eax
    CallAt(c, R32(0x95E650u), 0x0023C537);  // 0023C531 call [0x0095E650]
    Push(c, 0x20u);  // 0023C537 push 0x20
    Push(c, 0x82E098u);  // 0023C539 push 0x82E098
    Push(c, 0x83C3A0u);  // 0023C53E push 0x83C3A0
    W32(0x95E368u, c.eax);  // 0023C543 mov [0x0095E368], eax
    CallAt(c, R32(0x95E650u), 0x0023C54E);  // 0023C548 call [0x0095E650]
    Push(c, 0x0u);  // 0023C54E push 0x00
    Push(c, 0x82E098u);  // 0023C550 push 0x82E098
    Push(c, 0x83C390u);  // 0023C555 push 0x83C390
    W32(0x95E6DCu, c.eax);  // 0023C55A mov [0x0095E6DC], eax
    CallAt(c, R32(0x95E650u), 0x0023C565);  // 0023C55F call [0x0095E650]
    c.esp = c.esp + 0x48u;  // 0023C565 add esp, 0x48
    Push(c, 0x220u);  // 0023C568 push 0x220
    Push(c, 0x82E098u);  // 0023C56D push 0x82E098
    Push(c, 0x83C380u);  // 0023C572 push 0x83C380
    W32(0x95E6C0u, c.eax);  // 0023C577 mov [0x0095E6C0], eax
    CallAt(c, R32(0x95E650u), 0x0023C582);  // 0023C57C call [0x0095E650]
    Push(c, 0x1u);  // 0023C582 push 0x01
    Push(c, 0x82E098u);  // 0023C584 push 0x82E098
    Push(c, 0x83C374u);  // 0023C589 push 0x83C374
    W32(0x95E624u, c.eax);  // 0023C58E mov [0x0095E624], eax
    CallAt(c, R32(0x95E650u), 0x0023C599);  // 0023C593 call [0x0095E650]
    Push(c, 0x1u);  // 0023C599 push 0x01
    Push(c, 0x82E058u);  // 0023C59B push 0x82E058
    Push(c, 0x83C368u);  // 0023C5A0 push 0x83C368
    W32(0x95E384u, c.eax);  // 0023C5A5 mov [0x0095E384], eax
    CallAt(c, R32(0x95E650u), 0x0023C5B0);  // 0023C5AA call [0x0095E650]
    Push(c, 0x100u);  // 0023C5B0 push 0x100
    Push(c, 0x83C364u);  // 0023C5B5 push 0x83C364
    Push(c, 0x83C35Cu);  // 0023C5BA push 0x83C35C
    W32(0x95E35Cu, c.eax);  // 0023C5BF mov [0x0095E35C], eax
    CallAt(c, R32(0x95E650u), 0x0023C5CA);  // 0023C5C4 call [0x0095E650]
    c.esi = c.eax;  // 0023C5CA mov esi, eax
    Push(c, 0x43480000u);  // 0023C5CC push 0x43480000
    Push(c, 0x3A83126Fu);  // 0023C5D1 push 0x3A83126F
    c.eax = 0x1u;  // 0023C5D6 mov eax, 0x01
    W32(0x95E7E0u, c.esi);  // 0023C5DB mov [0x0095E7E0], esi
    CallAt(c, 0x002374A0, 0x0023C5E6);  // 0023C5E1 call 0x002374A0
    Push(c, 0x200u);  // 0023C5E6 push 0x200
    Push(c, 0x83C354u);  // 0023C5EB push 0x83C354
    Push(c, 0x83C34Cu);  // 0023C5F0 push 0x83C34C
    CallAt(c, R32(0x95E650u), 0x0023C5FB);  // 0023C5F5 call [0x0095E650]
    c.esp = c.esp + 0x44u;  // 0023C5FB add esp, 0x44
    Push(c, 0x1u);  // 0023C5FE push 0x01
    Push(c, 0x82E058u);  // 0023C600 push 0x82E058
    Push(c, 0x83C33Cu);  // 0023C605 push 0x83C33C
    W32(0x95E378u, c.eax);  // 0023C60A mov [0x0095E378], eax
    CallAt(c, R32(0x95E650u), 0x0023C615);  // 0023C60F call [0x0095E650]
    Push(c, 0x1u);  // 0023C615 push 0x01
    Push(c, 0x82E098u);  // 0023C617 push 0x82E098
    Push(c, 0x83C330u);  // 0023C61C push 0x83C330
    W32(0x95E6ECu, c.eax);  // 0023C621 mov [0x0095E6EC], eax
    CallAt(c, R32(0x95E650u), 0x0023C62C);  // 0023C626 call [0x0095E650]
    Push(c, 0x1u);  // 0023C62C push 0x01
    Push(c, 0x83C314u);  // 0023C62E push 0x83C314
    Push(c, 0x83C304u);  // 0023C633 push 0x83C304
    W32(0x95E714u, c.eax);  // 0023C638 mov [0x0095E714], eax
    CallAt(c, R32(0x95E650u), 0x0023C643);  // 0023C63D call [0x0095E650]
    Push(c, 0x1u);  // 0023C643 push 0x01
    Push(c, 0x82E098u);  // 0023C645 push 0x82E098
    W32(0x95E380u, c.eax);  // 0023C64A mov [0x0095E380], eax
    Push(c, 0x83C2F8u);  // 0023C64F push 0x83C2F8
    CallAt(c, R32(0x95E650u), 0x0023C65A);  // 0023C654 call [0x0095E650]
    Push(c, 0x100u);  // 0023C65A push 0x100
    Push(c, 0x839850u);  // 0023C65F push 0x839850
    Push(c, 0x83C2E8u);  // 0023C664 push 0x83C2E8
    W32(0x95E734u, c.eax);  // 0023C669 mov [0x0095E734], eax
    CallAt(c, R32(0x95E650u), 0x0023C674);  // 0023C66E call [0x0095E650]
    Push(c, 0x1u);  // 0023C674 push 0x01
    Push(c, 0x839454u);  // 0023C676 push 0x839454
    Push(c, 0x83C2D8u);  // 0023C67B push 0x83C2D8
    W32(0x95E388u, c.eax);  // 0023C680 mov [0x0095E388], eax
    CallAt(c, R32(0x95E650u), 0x0023C68B);  // 0023C685 call [0x0095E650]
    c.esp = c.esp + 0x48u;  // 0023C68B add esp, 0x48
    Push(c, 0x201u);  // 0023C68E push 0x201
    Push(c, 0x832818u);  // 0023C693 push 0x832818
    Push(c, 0x83C2C0u);  // 0023C698 push 0x83C2C0
    W32(0x95E61Cu, c.eax);  // 0023C69D mov [0x0095E61C], eax
    CallAt(c, R32(0x95E650u), 0x0023C6A8);  // 0023C6A2 call [0x0095E650]
    Push(c, 0x20u);  // 0023C6A8 push 0x20
    Push(c, 0x82E098u);  // 0023C6AA push 0x82E098
    Push(c, 0x83C2B0u);  // 0023C6AF push 0x83C2B0
    W32(0x95E6FCu, c.eax);  // 0023C6B4 mov [0x0095E6FC], eax
    CallAt(c, R32(0x95E650u), 0x0023C6BF);  // 0023C6B9 call [0x0095E650]
    Push(c, 0x0u);  // 0023C6BF push 0x00
    Push(c, 0x82E098u);  // 0023C6C1 push 0x82E098
    Push(c, 0x83C2A0u);  // 0023C6C6 push 0x83C2A0
    W32(0x95E6B8u, c.eax);  // 0023C6CB mov [0x0095E6B8], eax
    CallAt(c, R32(0x95E650u), 0x0023C6D6);  // 0023C6D0 call [0x0095E650]
    Push(c, 0x20u);  // 0023C6D6 push 0x20
    Push(c, 0x82E098u);  // 0023C6D8 push 0x82E098
    Push(c, 0x83C290u);  // 0023C6DD push 0x83C290
    W32(0x95E728u, c.eax);  // 0023C6E2 mov [0x0095E728], eax
    CallAt(c, R32(0x95E650u), 0x0023C6ED);  // 0023C6E7 call [0x0095E650]
    Push(c, 0x200u);  // 0023C6ED push 0x200
    Push(c, 0x82E058u);  // 0023C6F2 push 0x82E058
    Push(c, 0x83C288u);  // 0023C6F7 push 0x83C288
    W32(0x95E6F8u, c.eax);  // 0023C6FC mov [0x0095E6F8], eax
    CallAt(c, R32(0x95E650u), 0x0023C707);  // 0023C701 call [0x0095E650]
    Push(c, 0x200u);  // 0023C707 push 0x200
    Push(c, 0x82E098u);  // 0023C70C push 0x82E098
    Push(c, 0x83C278u);  // 0023C711 push 0x83C278
    W32(0x95E7ECu, c.eax);  // 0023C716 mov [0x0095E7EC], eax
    CallAt(c, R32(0x95E650u), 0x0023C721);  // 0023C71B call [0x0095E650]
    c.esp = c.esp + 0x48u;  // 0023C721 add esp, 0x48
    Push(c, 0x1u);  // 0023C724 push 0x01
    Push(c, 0x82E058u);  // 0023C726 push 0x82E058
    Push(c, 0x83C26Cu);  // 0023C72B push 0x83C26C
    W32(0x95E37Cu, c.eax);  // 0023C730 mov [0x0095E37C], eax
    CallAt(c, R32(0x95E650u), 0x0023C73B);  // 0023C735 call [0x0095E650]
    Push(c, 0x200u);  // 0023C73B push 0x200
    Push(c, 0x82E098u);  // 0023C740 push 0x82E098
    Push(c, 0x83C260u);  // 0023C745 push 0x83C260
    W32(0x95E620u, c.eax);  // 0023C74A mov [0x0095E620], eax
    CallAt(c, R32(0x95E650u), 0x0023C755);  // 0023C74F call [0x0095E650]
    Push(c, 0x200u);  // 0023C755 push 0x200
    Push(c, 0x82E058u);  // 0023C75A push 0x82E058
    Push(c, 0x83C250u);  // 0023C75F push 0x83C250
    W32(0x95E238u, c.eax);  // 0023C764 mov [0x0095E238], eax
    CallAt(c, R32(0x95E650u), 0x0023C76F);  // 0023C769 call [0x0095E650]
    Push(c, 0x200u);  // 0023C76F push 0x200
    Push(c, 0x82E098u);  // 0023C774 push 0x82E098
    Push(c, 0x83C244u);  // 0023C779 push 0x83C244
    W32(0x95E36Cu, c.eax);  // 0023C77E mov [0x0095E36C], eax
    CallAt(c, R32(0x95E650u), 0x0023C789);  // 0023C783 call [0x0095E650]
    Push(c, 0x200u);  // 0023C789 push 0x200
    Push(c, 0x82E098u);  // 0023C78E push 0x82E098
    Push(c, 0x83C234u);  // 0023C793 push 0x83C234
    W32(0x95E6C8u, c.eax);  // 0023C798 mov [0x0095E6C8], eax
    CallAt(c, R32(0x95E650u), 0x0023C7A3);  // 0023C79D call [0x0095E650]
    Push(c, 0x200u);  // 0023C7A3 push 0x200
    Push(c, 0x82E098u);  // 0023C7A8 push 0x82E098
    Push(c, 0x83C228u);  // 0023C7AD push 0x83C228
    W32(0x95E720u, c.eax);  // 0023C7B2 mov [0x0095E720], eax
    CallAt(c, R32(0x95E650u), 0x0023C7BD);  // 0023C7B7 call [0x0095E650]
    c.esp = c.esp + 0x48u;  // 0023C7BD add esp, 0x48
    Push(c, 0x0u);  // 0023C7C0 push 0x00
    Push(c, 0x82E098u);  // 0023C7C2 push 0x82E098
    Push(c, 0x83C21Cu);  // 0023C7C7 push 0x83C21C
    W32(0x95E724u, c.eax);  // 0023C7CC mov [0x0095E724], eax
    CallAt(c, R32(0x95E650u), 0x0023C7D7);  // 0023C7D1 call [0x0095E650]
    W32(0x95E230u, c.eax);  // 0023C7D7 mov [0x0095E230], eax
    Push(c, 0x0u);  // 0023C7DC push 0x00
    Push(c, 0x82E098u);  // 0023C7DE push 0x82E098
    Push(c, 0x83C210u);  // 0023C7E3 push 0x83C210
    CallAt(c, R32(0x95E650u), 0x0023C7EE);  // 0023C7E8 call [0x0095E650]
    Push(c, 0x200u);  // 0023C7EE push 0x200
    Push(c, 0x82E098u);  // 0023C7F3 push 0x82E098
    Push(c, 0x83C1F8u);  // 0023C7F8 push 0x83C1F8
    W32(0x95E72Cu, c.eax);  // 0023C7FD mov [0x0095E72C], eax
    CallAt(c, R32(0x95E650u), 0x0023C808);  // 0023C802 call [0x0095E650]
    Push(c, 0x200u);  // 0023C808 push 0x200
    Push(c, 0x82E098u);  // 0023C80D push 0x82E098
    Push(c, 0x83C1ECu);  // 0023C812 push 0x83C1EC
    W32(0x95E370u, c.eax);  // 0023C817 mov [0x0095E370], eax
    CallAt(c, R32(0x95E650u), 0x0023C822);  // 0023C81C call [0x0095E650]
    Push(c, 0x200u);  // 0023C822 push 0x200
    Push(c, 0x82E098u);  // 0023C827 push 0x82E098
    Push(c, 0x83C1DCu);  // 0023C82C push 0x83C1DC
    W32(0x95E374u, c.eax);  // 0023C831 mov [0x0095E374], eax
    CallAt(c, R32(0x95E650u), 0x0023C83C);  // 0023C836 call [0x0095E650]
    Push(c, 0x200u);  // 0023C83C push 0x200
    Push(c, 0x82E098u);  // 0023C841 push 0x82E098
    Push(c, 0x83C1C8u);  // 0023C846 push 0x83C1C8
    W32(0x95E614u, c.eax);  // 0023C84B mov [0x0095E614], eax
    CallAt(c, R32(0x95E650u), 0x0023C856);  // 0023C850 call [0x0095E650]
    c.esp = c.esp + 0x48u;  // 0023C856 add esp, 0x48
    Push(c, 0x200u);  // 0023C859 push 0x200
    Push(c, 0x82E098u);  // 0023C85E push 0x82E098
    Push(c, 0x83C1C0u);  // 0023C863 push 0x83C1C0
    W32(0x95E360u, c.eax);  // 0023C868 mov [0x0095E360], eax
    CallAt(c, R32(0x95E650u), 0x0023C873);  // 0023C86D call [0x0095E650]
    Push(c, 0x200u);  // 0023C873 push 0x200
    Push(c, 0x832C8Cu);  // 0023C878 push 0x832C8C
    Push(c, 0x83C1B0u);  // 0023C87D push 0x83C1B0
    W32(0x95E6C4u, c.eax);  // 0023C882 mov [0x0095E6C4], eax
    CallAt(c, R32(0x95E650u), 0x0023C88D);  // 0023C887 call [0x0095E650]
    Push(c, 0x200u);  // 0023C88D push 0x200
    Push(c, 0x83C1ACu);  // 0023C892 push 0x83C1AC
    Push(c, 0x83C19Cu);  // 0023C897 push 0x83C19C
    W32(0x95E618u, c.eax);  // 0023C89C mov [0x0095E618], eax
    CallAt(c, R32(0x95E650u), 0x0023C8A7);  // 0023C8A1 call [0x0095E650]
    Push(c, 0x200u);  // 0023C8A7 push 0x200
    Push(c, 0x82E098u);  // 0023C8AC push 0x82E098
    Push(c, 0x83C190u);  // 0023C8B1 push 0x83C190
    W32(0x95E6E4u, c.eax);  // 0023C8B6 mov [0x0095E6E4], eax
    CallAt(c, R32(0x95E650u), 0x0023C8C1);  // 0023C8BB call [0x0095E650]
    Push(c, 0x200u);  // 0023C8C1 push 0x200
    Push(c, 0x82E098u);  // 0023C8C6 push 0x82E098
    Push(c, 0x83C184u);  // 0023C8CB push 0x83C184
    W32(0x95E6CCu, c.eax);  // 0023C8D0 mov [0x0095E6CC], eax
    CallAt(c, R32(0x95E650u), 0x0023C8DB);  // 0023C8D5 call [0x0095E650]
    Push(c, 0x0u);  // 0023C8DB push 0x00
    Push(c, 0x82E058u);  // 0023C8DD push 0x82E058
    Push(c, 0x8393C0u);  // 0023C8E2 push 0x8393C0
    W32(0x95E6D8u, c.eax);  // 0023C8E7 mov [0x0095E6D8], eax
    CallAt(c, R32(0x95E650u), 0x0023C8F2);  // 0023C8EC call [0x0095E650]
    c.esp = c.esp + 0x48u;  // 0023C8F2 add esp, 0x48
    Push(c, 0x200u);  // 0023C8F5 push 0x200
    Push(c, 0x82E098u);  // 0023C8FA push 0x82E098
    Push(c, 0x83C174u);  // 0023C8FF push 0x83C174
    W32(0x95E70Cu, c.eax);  // 0023C904 mov [0x0095E70C], eax
    CallAt(c, R32(0x95E650u), 0x0023C90F);  // 0023C909 call [0x0095E650]
    Push(c, 0x0u);  // 0023C90F push 0x00
    Push(c, 0x82E058u);  // 0023C911 push 0x82E058
    Push(c, 0x83C164u);  // 0023C916 push 0x83C164
    W32(0x95E38Cu, c.eax);  // 0023C91B mov [0x0095E38C], eax
    CallAt(c, R32(0x95E650u), 0x0023C926);  // 0023C920 call [0x0095E650]
    Push(c, 0x0u);  // 0023C926 push 0x00
    Push(c, 0x82E058u);  // 0023C928 push 0x82E058
    Push(c, 0x83C154u);  // 0023C92D push 0x83C154
    W32(0x95E730u, c.eax);  // 0023C932 mov [0x0095E730], eax
    CallAt(c, R32(0x95E650u), 0x0023C93D);  // 0023C937 call [0x0095E650]
    Push(c, 0x200u);  // 0023C93D push 0x200
    Push(c, 0x82E098u);  // 0023C942 push 0x82E098
    Push(c, 0x83C144u);  // 0023C947 push 0x83C144
    W32(0x95E234u, c.eax);  // 0023C94C mov [0x0095E234], eax
    CallAt(c, R32(0x95E650u), 0x0023C957);  // 0023C951 call [0x0095E650]
    Push(c, 0x200u);  // 0023C957 push 0x200
    Push(c, 0x82E098u);  // 0023C95C push 0x82E098
    Push(c, 0x83C134u);  // 0023C961 push 0x83C134
    W32(0x95E7F0u, c.eax);  // 0023C966 mov [0x0095E7F0], eax
    CallAt(c, R32(0x95E650u), 0x0023C971);  // 0023C96B call [0x0095E650]
    W32(0x95E6D4u, c.eax);  // 0023C971 mov [0x0095E6D4], eax
    Push(c, 0x1u);  // 0023C976 push 0x01
    Push(c, 0x8342CCu);  // 0023C978 push 0x8342CC
    Push(c, 0x83C124u);  // 0023C97D push 0x83C124
    CallAt(c, R32(0x95E650u), 0x0023C988);  // 0023C982 call [0x0095E650]
    c.esp = c.esp + 0x48u;  // 0023C988 add esp, 0x48
    Push(c, 0x2373F0u);  // 0023C98B push 0x2373F0
    Push(c, 0x83C118u);  // 0023C990 push 0x83C118
    W32(0x95E6E0u, c.eax);  // 0023C995 mov [0x0095E6E0], eax
    CallAt(c, R32(0x95E65Cu), 0x0023C9A0);  // 0023C99A call [0x0095E65C]
    Push(c, 0x235C20u);  // 0023C9A0 push 0x235C20
    Push(c, 0x83C108u);  // 0023C9A5 push 0x83C108
    CallAt(c, R32(0x95E65Cu), 0x0023C9B0);  // 0023C9AA call [0x0095E65C]
    Push(c, 0x100u);  // 0023C9B0 push 0x100
    Push(c, 0x82E058u);  // 0023C9B5 push 0x82E058
    Push(c, 0x83C0F8u);  // 0023C9BA push 0x83C0F8
    CallAt(c, R32(0x95E650u), 0x0023C9C5);  // 0023C9BF call [0x0095E650]
    c.esp = c.esp + 0x1Cu;  // 0023C9C5 add esp, 0x1C
    W32(0x95E700u, c.eax);  // 0023C9C8 mov [0x0095E700], eax
    c.esi = Pop(c);  // 0023C9CD pop esi
    return Ret(c);  // 0023C9CE ret
}

// FS_FilesAreEqual (00297B90): tells whether two files have the same content
void FS_FilesAreEqual(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ecx);  // 00297B90 push ecx
    Push(c, c.esi);  // 00297B91 push esi
    Push(c, c.edi);  // 00297B92 push edi
    c.edi = c.eax;  // 00297B93 mov edi, eax
    Push(c, 0x838080u);  // 00297B95 push 0x838080
    Push(c, c.edi);  // 00297B9A push edi
    CallAt(c, 0x001EFFB3, 0x00297BA0);  // 00297B9B call 0x001EFFB3
    c.esi = c.eax;  // 00297BA0 mov esi, eax
    c.esp = c.esp + 0x8u;  // 00297BA2 add esp, 0x08
    if (c.esi == 0) {  // 00297BA7 jnz 0x00297BB8
        Push(c, c.edi);  // 00297BA9 push edi
        Push(c, 0x837FE8u);  // 00297BAA push 0x837FE8
        Push(c, c.eax);  // 00297BAF push eax
        CallAt(c, 0x002938F0, 0x00297BB5);  // 00297BB0 call 0x002938F0
        c.esp = c.esp + 0xCu;  // 00297BB5 add esp, 0x0C
    }
    c.eax = R32(c.esp + 0x10u);  // 00297BB8 mov eax, [esp+0x10]
    Push(c, 0x838080u);  // 00297BBC push 0x838080
    Push(c, c.eax);  // 00297BC1 push eax
    CallAt(c, 0x001EFFB3, 0x00297BC7);  // 00297BC2 call 0x001EFFB3
    c.edi = c.eax;  // 00297BC7 mov edi, eax
    c.esp = c.esp + 0x8u;  // 00297BC9 add esp, 0x08
    if (c.edi == 0) {  // 00297BCE jnz 0x00297BDF
        Push(c, c.esi);  // 00297BD0 push esi
        CallAt(c, 0x001F0790, 0x00297BD6);  // 00297BD1 call 0x001F0790
        c.esp = c.esp + 0x4u;  // 00297BD6 add esp, 0x04
        c.edi = Pop(c);  // 00297BD9 pop edi
        c.eax = 0u;  // 00297BDA xor eax, eax
        c.esi = Pop(c);  // 00297BDC pop esi
        c.ecx = Pop(c);  // 00297BDD pop ecx
        return Ret(c);  // 00297BDE ret
    }
    Push(c, c.ebx);  // 00297BDF push ebx
    Push(c, c.ebp);  // 00297BE0 push ebp
    Push(c, c.esi);  // 00297BE1 push esi
    CallAt(c, 0x001F062B, 0x00297BE7);  // 00297BE2 call 0x001F062B
    Push(c, 0x2u);  // 00297BE7 push 0x02
    Push(c, 0x0u);  // 00297BE9 push 0x00
    Push(c, c.esi);  // 00297BEB push esi
    c.ebp = c.eax;  // 00297BEC mov ebp, eax
    CallAt(c, 0x001F06FB, 0x00297BF3);  // 00297BEE call 0x001F06FB
    Push(c, c.esi);  // 00297BF3 push esi
    CallAt(c, 0x001F062B, 0x00297BF9);  // 00297BF4 call 0x001F062B
    Push(c, 0x0u);  // 00297BF9 push 0x00
    Push(c, c.ebp);  // 00297BFB push ebp
    Push(c, c.esi);  // 00297BFC push esi
    c.ebx = c.eax;  // 00297BFD mov ebx, eax
    CallAt(c, 0x001F06FB, 0x00297C04);  // 00297BFF call 0x001F06FB
    Push(c, c.edi);  // 00297C04 push edi
    CallAt(c, 0x001F062B, 0x00297C0A);  // 00297C05 call 0x001F062B
    Push(c, 0x2u);  // 00297C0A push 0x02
    Push(c, 0x0u);  // 00297C0C push 0x00
    Push(c, c.edi);  // 00297C0E push edi
    W32(c.esp + 0x40u, c.eax);  // 00297C0F mov [esp+0x40], eax
    CallAt(c, 0x001F06FB, 0x00297C18);  // 00297C13 call 0x001F06FB
    Push(c, c.edi);  // 00297C18 push edi
    CallAt(c, 0x001F062B, 0x00297C1E);  // 00297C19 call 0x001F062B
    c.ecx = R32(c.esp + 0x44u);  // 00297C1E mov ecx, [esp+0x44]
    Push(c, 0x0u);  // 00297C22 push 0x00
    Push(c, c.ecx);  // 00297C24 push ecx
    Push(c, c.edi);  // 00297C25 push edi
    c.ebp = c.eax;  // 00297C26 mov ebp, eax
    CallAt(c, 0x001F06FB, 0x00297C2D);  // 00297C28 call 0x001F06FB
    c.esp = c.esp + 0x40u;  // 00297C2D add esp, 0x40
    if (c.ebx != c.ebp) {  // 00297C32 jz 0x00297C4B
        Push(c, c.esi);  // 00297C34 push esi
        CallAt(c, 0x001F0790, 0x00297C3A);  // 00297C35 call 0x001F0790
        Push(c, c.edi);  // 00297C3A push edi
        CallAt(c, 0x001F0790, 0x00297C40);  // 00297C3B call 0x001F0790
        c.esp = c.esp + 0x8u;  // 00297C40 add esp, 0x08
        c.ebp = Pop(c);  // 00297C43 pop ebp
        c.ebx = Pop(c);  // 00297C44 pop ebx
        c.edi = Pop(c);  // 00297C45 pop edi
        c.eax = 0u;  // 00297C46 xor eax, eax
        c.esi = Pop(c);  // 00297C48 pop esi
        c.ecx = Pop(c);  // 00297C49 pop ecx
        return Ret(c);  // 00297C4A ret
    }
    Push(c, c.ebx);  // 00297C4B push ebx
    CallAt(c, 0x00042C10, 0x00297C51);  // 00297C4C call 0x00042C10
    Push(c, c.ebx);  // 00297C51 push ebx
    Push(c, 0x0u);  // 00297C52 push 0x00
    Push(c, c.eax);  // 00297C54 push eax
    W32(c.esp + 0x20u, c.eax);  // 00297C55 mov [esp+0x20], eax
    CallAt(c, 0x002971A0, 0x00297C5E);  // 00297C59 call 0x002971A0
    c.edx = R32(c.esp + 0x20u);  // 00297C5E mov edx, [esp+0x20]
    Push(c, c.esi);  // 00297C62 push esi
    Push(c, c.ebx);  // 00297C63 push ebx
    Push(c, 0x1u);  // 00297C64 push 0x01
    Push(c, c.edx);  // 00297C66 push edx
    CallAt(c, 0x001F019A, 0x00297C6C);  // 00297C67 call 0x001F019A
    c.esp = c.esp + 0x20u;  // 00297C6C add esp, 0x20
    if (c.eax != c.ebx) {  // 00297C71 jz 0x00297C82
        Push(c, 0x837FC4u);  // 00297C73 push 0x837FC4
        Push(c, 0x0u);  // 00297C78 push 0x00
        CallAt(c, 0x002938F0, 0x00297C7F);  // 00297C7A call 0x002938F0
        c.esp = c.esp + 0x8u;  // 00297C7F add esp, 0x08
    }
    Push(c, c.esi);  // 00297C82 push esi
    CallAt(c, 0x001F0790, 0x00297C88);  // 00297C83 call 0x001F0790
    Push(c, c.ebp);  // 00297C88 push ebp
    CallAt(c, 0x00042C10, 0x00297C8E);  // 00297C89 call 0x00042C10
    Push(c, c.ebp);  // 00297C8E push ebp
    c.esi = c.eax;  // 00297C8F mov esi, eax
    Push(c, 0x0u);  // 00297C91 push 0x00
    Push(c, c.esi);  // 00297C93 push esi
    CallAt(c, 0x002971A0, 0x00297C99);  // 00297C94 call 0x002971A0
    Push(c, c.edi);  // 00297C99 push edi
    Push(c, c.ebp);  // 00297C9A push ebp
    Push(c, 0x1u);  // 00297C9B push 0x01
    Push(c, c.esi);  // 00297C9D push esi
    CallAt(c, 0x001F019A, 0x00297CA3);  // 00297C9E call 0x001F019A
    c.esp = c.esp + 0x24u;  // 00297CA3 add esp, 0x24
    if (c.eax != c.ebp) {  // 00297CA8 jz 0x00297CB9
        Push(c, 0x837FC4u);  // 00297CAA push 0x837FC4
        Push(c, 0x0u);  // 00297CAF push 0x00
        CallAt(c, 0x002938F0, 0x00297CB6);  // 00297CB1 call 0x002938F0
        c.esp = c.esp + 0x8u;  // 00297CB6 add esp, 0x08
    }
    Push(c, c.edi);  // 00297CB9 push edi
    CallAt(c, 0x001F0790, 0x00297CBF);  // 00297CBA call 0x001F0790
    c.ebp = R32(c.esp + 0x14u);  // 00297CBF mov ebp, [esp+0x14]
    c.esp = c.esp + 0x4u;  // 00297CC3 add esp, 0x04
    c.edi = 0u;  // 00297CC6 xor edi, edi
    ua = c.ebx;
    c.eax = c.ebp;  // 00297CCA mov eax, ebp
    if (int32_t(ua) <= 0) goto loc_00297CDF;  // 00297CCC jle 0x00297CDF
    c.ecx = c.esi;  // 00297CCE mov ecx, esi
    c.ecx = c.ecx - c.ebp;  // 00297CD0 sub ecx, ebp
loc_00297CD2:
    SetLow8(c.edx, uint32_t(R8(c.eax)));  // 00297CD2 mov dl, byte ptr [eax]
    if ((c.edx & 0xFF) != uint32_t(R8(c.ecx + c.eax * 1))) goto loc_00297CF9;  // 00297CD7 jnz 0x00297CF9
    c.edi = c.edi + 1u;  // 00297CD9 inc edi
    c.eax = c.eax + 1u;  // 00297CDA inc eax
    if (int32_t(c.edi) < int32_t(c.ebx)) goto loc_00297CD2;  // 00297CDD jl 0x00297CD2
loc_00297CDF:
    Push(c, c.ebp);  // 00297CDF push ebp
    CallAt(c, 0x000428D0, 0x00297CE5);  // 00297CE0 call 0x000428D0
    Push(c, c.esi);  // 00297CE5 push esi
    CallAt(c, 0x000428D0, 0x00297CEB);  // 00297CE6 call 0x000428D0
    c.esp = c.esp + 0x8u;  // 00297CEB add esp, 0x08
    c.ebp = Pop(c);  // 00297CEE pop ebp
    c.ebx = Pop(c);  // 00297CEF pop ebx
    c.edi = Pop(c);  // 00297CF0 pop edi
    c.eax = 0x1u;  // 00297CF1 mov eax, 0x01
    c.esi = Pop(c);  // 00297CF6 pop esi
    c.ecx = Pop(c);  // 00297CF7 pop ecx
    return Ret(c);  // 00297CF8 ret
loc_00297CF9:
    Push(c, c.ebp);  // 00297CF9 push ebp
    CallAt(c, 0x000428D0, 0x00297CFF);  // 00297CFA call 0x000428D0
    Push(c, c.esi);  // 00297CFF push esi
    CallAt(c, 0x000428D0, 0x00297D05);  // 00297D00 call 0x000428D0
    c.esp = c.esp + 0x8u;  // 00297D05 add esp, 0x08
    c.ebp = Pop(c);  // 00297D08 pop ebp
    c.ebx = Pop(c);  // 00297D09 pop ebx
    c.edi = Pop(c);  // 00297D0A pop edi
    c.eax = 0u;  // 00297D0B xor eax, eax
    c.esi = Pop(c);  // 00297D0D pop esi
    c.ecx = Pop(c);  // 00297D0E pop ecx
    return Ret(c);  // 00297D0F ret
}

// FS_ListFilteredFiles (0029EA80): lists the files that match a filter
void FS_ListFilteredFiles(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = 0x4110u;  // 0029EA80 mov eax, 0x4110
    CallAt(c, 0x001F0FB0, 0x0029EA8A);  // 0029EA85 call 0x001F0FB0
    Push(c, c.ebx);  // 0029EA8A push ebx
    c.ebx = R32(c.esp + 0x4118u);  // 0029EA8B mov ebx, [esp+0x4118]
    if (c.ebx == 0) {  // 0029EA94 jnz 0x0029EAA9
        c.eax = R32(c.esp + 0x4124u);  // 0029EA96 mov eax, [esp+0x4124]
        W32(c.eax, c.ebx);  // 0029EA9D mov [eax], ebx
        c.eax = 0u;  // 0029EA9F xor eax, eax
        c.ebx = Pop(c);  // 0029EAA1 pop ebx
        c.esp = c.esp + 0x4110u;  // 0029EAA2 add esp, 0x4110
        return Ret(c);  // 0029EAA8 ret
    }
    Push(c, c.edi);  // 0029EAA9 push edi
    c.edi = R32(c.esp + 0x4120u);  // 0029EAAA mov edi, [esp+0x4120]
    if (c.edi == 0) {  // 0029EAB3 jnz 0x0029EAC7
        W32(c.esp + 0x4120u, 0x82DFEBu);  // 0029EAB5 mov dword ptr [esp+0x4120], 0x82DFEB
        c.edi = R32(c.esp + 0x4120u);  // 0029EAC0 mov edi, [esp+0x4120]
    }
    SetLow8(c.eax, uint32_t(R8(c.ebx)));  // 0029EAC7 mov al, byte ptr [ebx]
    if ((c.eax & 0xFF) != 0x2Fu) {  // 0029EACB jz 0x0029EAD1
        if ((c.eax & 0xFF) != 0x5Cu) goto loc_0029EAD9;  // 0029EACF jnz 0x0029EAD9
    }
    c.ebx = c.ebx + 1u;  // 0029EAD1 inc ebx
    W32(c.esp + 0x411Cu, c.ebx);  // 0029EAD2 mov [esp+0x411C], ebx
loc_0029EAD9:
    if (c.edi != 0) {  // 0029EADB jz 0x0029EAF2
        Push(c, 0x1869Fu);  // 0029EADD push 0x1869F
        Push(c, 0x82D70Cu);  // 0029EAE2 push 0x82D70C
        Push(c, c.edi);  // 0029EAE7 push edi
        CallAt(c, 0x000441C0, 0x0029EAED);  // 0029EAE8 call 0x000441C0
        c.esp = c.esp + 0xCu;  // 0029EAED add esp, 0x0C
        goto loc_0029EAF5;  // 0029EAF0 jmp 0x0029EAF5
    }
    c.eax = c.eax | 0xFFFFFFFFu;  // 0029EAF2 or eax, 0xFFFFFFFF
loc_0029EAF5:
    c.ecx = 0u;  // 0029EAF5 xor ecx, ecx
    SetLow8(c.ecx, (c.eax == 0) ? 1u : 0u);  // 0029EAF9 setz cl
    Push(c, c.ebp);  // 0029EAFC push ebp
    Push(c, c.esi);  // 0029EAFD push esi
    c.edx = c.esp + 0x18u;  // 0029EAFE lea edx, [esp+0x18]
    Push(c, c.edx);  // 0029EB02 push edx
    c.eax = c.esp + 0x24u;  // 0029EB03 lea eax, [esp+0x24]
    c.ebp = 0u;  // 0029EB07 xor ebp, ebp
    W32(c.esp + 0x20u, c.ecx);  // 0029EB09 mov [esp+0x20], ecx
    Push(c, c.eax);  // 0029EB0D push eax
    c.ecx = c.ebx;  // 0029EB0E mov ecx, ebx
    W32(c.esp + 0x1Cu, c.ebp);  // 0029EB10 mov [esp+0x1C], ebp
    CallAt(c, 0x00295D90, 0x0029EB19);  // 0029EB14 call 0x00295D90
    c.esi = R32(0x95F578u);  // 0029EB19 mov esi, [0x0095F578]
    c.esp = c.esp + 0x8u;  // 0029EB1F add esp, 0x08
    ua = c.esi;
    W32(c.esp + 0x10u, c.esi);  // 0029EB24 mov [esp+0x10], esi
    if (ua == 0) goto loc_0029EC6A;  // 0029EB28 jz 0x0029EC6A
    goto loc_0029EB40;  // 0029EB2E jmp 0x0029EB40
loc_0029EB30:
    c.esi = R32(c.esp + 0x10u);  // 0029EB30 mov esi, [esp+0x10]
    c.ebx = R32(c.esp + 0x4124u);  // 0029EB34 mov ebx, [esp+0x4124]
    goto loc_0029EB40;  // 0029EB3B jmp 0x0029EB40
loc_0029EB40:
    c.eax = R32(c.esi + 0xCu);  // 0029EB40 mov eax, [esi+0x0C]
    if (c.eax == 0) goto loc_0029EB6D;  // 0029EB45 jz 0x0029EB6D
    c.ecx = R32(0x940A04u);  // 0029EB47 mov ecx, [0x00940A04]
    c.edx = R32(c.ecx + 0x20u);  // 0029EB4D mov edx, [ecx+0x20]
    if (c.edx != 0) goto loc_0029EC5C;  // 0029EB52 jnz 0x0029EC5C
    if (c.eax == 0) goto loc_0029EB6D;  // 0029EB5A jz 0x0029EB6D
    c.eax = R32(0x93F7FCu);  // 0029EB5C mov eax, [0x0093F7FC]
    c.edx = R32(c.esi + 0x10u);  // 0029EB61 mov edx, [esi+0x10]
    if (c.edx != R32(c.eax + 0x20u)) goto loc_0029EC5C;  // 0029EB67 jnz 0x0029EC5C
loc_0029EB6D:
    c.eax = R32(c.esi + 0x4u);  // 0029EB6D mov eax, [esi+0x04]
    if (c.eax != 0) goto loc_0029EC5C;  // 0029EB72 jnz 0x0029EC5C
    c.eax = R32(c.esi + 0x8u);  // 0029EB78 mov eax, [esi+0x08]
    if (c.eax == 0) goto loc_0029EC5C;  // 0029EB7D jz 0x0029EC5C
    c.ecx = R32(0x93FCC4u);  // 0029EB83 mov ecx, [0x0093FCC4]
    c.eax = R32(c.ecx + 0x20u);  // 0029EB89 mov eax, [ecx+0x20]
    if (c.eax == 0) {  // 0029EB8E jnz 0x0029EB99
        c.eax = R32(0x93FCC8u);  // 0029EB90 mov eax, [0x0093FCC8]
        if (c.eax == 0) goto loc_0029EBBC;  // 0029EB97 jz 0x0029EBBC
    }
    if (c.edi == 0) goto loc_0029EC5C;  // 0029EB9B jz 0x0029EC5C
    Push(c, 0x1869Fu);  // 0029EBA1 push 0x1869F
    Push(c, 0x832F64u);  // 0029EBA6 push 0x832F64
    Push(c, c.edi);  // 0029EBAB push edi
    CallAt(c, 0x000441C0, 0x0029EBB1);  // 0029EBAC call 0x000441C0
    c.esp = c.esp + 0xCu;  // 0029EBB1 add esp, 0x0C
    if (c.eax != 0) goto loc_0029EC5C;  // 0029EBB6 jnz 0x0029EC5C
loc_0029EBBC:
    c.ecx = R32(c.esi + 0x8u);  // 0029EBBC mov ecx, [esi+0x08]
    Push(c, 0x0u);  // 0029EBBF push 0x00
    c.edx = c.esp + 0x24u;  // 0029EBC1 lea edx, [esp+0x24]
    Push(c, c.edx);  // 0029EBC5 push edx
    Push(c, c.ebx);  // 0029EBC6 push ebx
    c.eax = c.ecx + 0x80u;  // 0029EBC7 lea eax, [ecx+0x80]
    CallAt(c, 0x00297EF0, 0x0029EBD2);  // 0029EBCD call 0x00297EF0
    c.eax = R32(c.esp + 0x28u);  // 0029EBD2 mov eax, [esp+0x28]
    Push(c, c.eax);  // 0029EBD6 push eax
    c.ecx = c.esp + 0x28u;  // 0029EBD7 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 0029EBDB push ecx
    c.edx = c.esp + 0x34u;  // 0029EBDC lea edx, [esp+0x34]
    Push(c, c.edx);  // 0029EBE0 push edx
    c.edx = R32(c.esp + 0x4144u);  // 0029EBE1 mov edx, [esp+0x4144]
    c.ecx = c.edi;  // 0029EBE8 mov ecx, edi
    CallAt(c, 0x00223BF0, 0x0029EBEF);  // 0029EBEA call 0x00223BF0
    c.ebp = R32(c.esp + 0x30u);  // 0029EBEF mov ebp, [esp+0x30]
    c.esp = c.esp + 0x18u;  // 0029EBF3 add esp, 0x18
    c.edi = 0u;  // 0029EBF6 xor edi, edi
    ua = c.ebp;
    c.ebx = c.eax;  // 0029EBFA mov ebx, eax
    if (int32_t(ua) <= 0) goto loc_0029EC25;  // 0029EBFC jle 0x0029EC25
    c.edi = c.edi;  // 0029EBFE mov edi, edi
loc_0029EC00:
    c.eax = R32(c.esp + 0x14u);  // 0029EC00 mov eax, [esp+0x14]
    c.esi = R32(c.ebx + c.edi * 4);  // 0029EC04 mov esi, [ebx+edi*4]
    Push(c, c.eax);  // 0029EC07 push eax
    c.ecx = c.esp + 0x124u;  // 0029EC08 lea ecx, [esp+0x124]
    Push(c, c.ecx);  // 0029EC0F push ecx
    CallAt(c, 0x0029A810, 0x0029EC15);  // 0029EC10 call 0x0029A810
    c.esp = c.esp + 0x8u;  // 0029EC15 add esp, 0x08
    c.edi = c.edi + 1u;  // 0029EC18 inc edi
    ua = c.edi; ub = c.ebp;
    W32(c.esp + 0x14u, c.eax);  // 0029EC1B mov [esp+0x14], eax
    if (int32_t(ua) < int32_t(ub)) goto loc_0029EC00;  // 0029EC1F jl 0x0029EC00
    c.esi = R32(c.esp + 0x10u);  // 0029EC21 mov esi, [esp+0x10]
loc_0029EC25:
    if (c.ebx == 0) goto loc_0029EC51;  // 0029EC27 jz 0x0029EC51
    c.eax = R32(c.ebx);  // 0029EC29 mov eax, [ebx]
    if (c.eax == 0) goto loc_0029EC48;  // 0029EC2D jz 0x0029EC48
    c.esi = c.ebx;  // 0029EC2F mov esi, ebx
loc_0029EC31:
    Push(c, c.eax);  // 0029EC31 push eax
    CallAt(c, 0x000428D0, 0x0029EC37);  // 0029EC32 call 0x000428D0
    c.eax = R32(c.esi + 0x4u);  // 0029EC37 mov eax, [esi+0x04]
    c.esi = c.esi + 0x4u;  // 0029EC3A add esi, 0x04
    c.esp = c.esp + 0x4u;  // 0029EC3D add esp, 0x04
    if (c.eax != 0) goto loc_0029EC31;  // 0029EC42 jnz 0x0029EC31
    c.esi = R32(c.esp + 0x10u);  // 0029EC44 mov esi, [esp+0x10]
loc_0029EC48:
    Push(c, c.ebx);  // 0029EC48 push ebx
    CallAt(c, 0x000428D0, 0x0029EC4E);  // 0029EC49 call 0x000428D0
    c.esp = c.esp + 0x4u;  // 0029EC4E add esp, 0x04
loc_0029EC51:
    c.ebp = R32(c.esp + 0x14u);  // 0029EC51 mov ebp, [esp+0x14]
    c.edi = R32(c.esp + 0x4128u);  // 0029EC55 mov edi, [esp+0x4128]
loc_0029EC5C:
    c.esi = R32(c.esi);  // 0029EC5C mov esi, [esi]
    ua = c.esi;
    W32(c.esp + 0x10u, c.esi);  // 0029EC60 mov [esp+0x10], esi
    if (ua != 0) goto loc_0029EB30;  // 0029EC64 jnz 0x0029EB30
loc_0029EC6A:
    ua = c.ebp;
    c.edx = R32(c.esp + 0x4130u);  // 0029EC6C mov edx, [esp+0x4130]
    W32(c.edx, c.ebp);  // 0029EC73 mov [edx], ebp
    if (ua == 0) {  // 0029EC75 jnz 0x0029EC84
        c.esi = Pop(c);  // 0029EC77 pop esi
        c.ebp = Pop(c);  // 0029EC78 pop ebp
        c.edi = Pop(c);  // 0029EC79 pop edi
        c.eax = 0u;  // 0029EC7A xor eax, eax
        c.ebx = Pop(c);  // 0029EC7C pop ebx
        c.esp = c.esp + 0x4110u;  // 0029EC7D add esp, 0x4110
        return Ret(c);  // 0029EC83 ret
    }
    c.esi = c.ebp * 4 + 0x4u;  // 0029EC84 lea esi, [ebp*4+0x04]
    Push(c, c.esi);  // 0029EC8B push esi
    CallAt(c, 0x00042C10, 0x0029EC91);  // 0029EC8C call 0x00042C10
    Push(c, c.esi);  // 0029EC91 push esi
    c.ebx = c.eax;  // 0029EC92 mov ebx, eax
    Push(c, 0x0u);  // 0029EC94 push 0x00
    Push(c, c.ebx);  // 0029EC96 push ebx
    CallAt(c, 0x002971A0, 0x0029EC9C);  // 0029EC97 call 0x002971A0
    c.esp = c.esp + 0x10u;  // 0029EC9C add esp, 0x10
    c.eax = 0u;  // 0029EC9F xor eax, eax
    if (int32_t(c.ebp) > 0) {  // 0029ECA3 jle 0x0029ECB4
        c.ecx = c.ebp;  // 0029ECA5 mov ecx, ebp
        c.esi = c.esp + 0x120u;  // 0029ECA7 lea esi, [esp+0x120]
        c.edi = c.ebx;  // 0029ECAE mov edi, ebx
        x86_rep_movs(c, kernel::g_base, 4);  // 0029ECB0 rep movsd
        c.eax = c.ebp;  // 0029ECB2 mov eax, ebp
    }
    c.esi = Pop(c);  // 0029ECB4 pop esi
    c.ebp = Pop(c);  // 0029ECB5 pop ebp
    W32(c.ebx + c.eax * 4, 0x0u);  // 0029ECB6 mov dword ptr [ebx+eax*4], 0x00
    c.edi = Pop(c);  // 0029ECBD pop edi
    c.eax = c.ebx;  // 0029ECBE mov eax, ebx
    c.ebx = Pop(c);  // 0029ECC0 pop ebx
    c.esp = c.esp + 0x4110u;  // 0029ECC1 add esp, 0x4110
    return Ret(c);  // 0029ECC7 ret
}

// FS_Startup (002A1C50): starts the file system and its cvars
void FS_Startup(X86Context& c) {
    Push(c, c.ebx);  // 002A1C50 push ebx
    Push(c, c.ebp);  // 002A1C51 push ebp
    c.ebp = R32(c.esp + 0xCu);  // 002A1C52 mov ebp, [esp+0x0C]
    Push(c, c.esi);  // 002A1C56 push esi
    Push(c, c.edi);  // 002A1C57 push edi
    Push(c, 0x0u);  // 002A1C58 push 0x00
    Push(c, 0x82E098u);  // 002A1C5A push 0x82E098
    Push(c, 0x832C80u);  // 002A1C5F push 0x832C80
    CallAt(c, 0x0029C2D0, 0x002A1C69);  // 002A1C64 call 0x0029C2D0
    Push(c, 0x10u);  // 002A1C69 push 0x10
    Push(c, 0x82E098u);  // 002A1C6B push 0x82E098
    Push(c, 0x837ECCu);  // 002A1C70 push 0x837ECC
    W32(0x940284u, c.eax);  // 002A1C75 mov [0x00940284], eax
    CallAt(c, 0x0029C2D0, 0x002A1C7F);  // 002A1C7A call 0x0029C2D0
    Push(c, 0x10u);  // 002A1C7F push 0x10
    Push(c, 0x83CAD8u);  // 002A1C81 push 0x83CAD8
    Push(c, 0x837EC0u);  // 002A1C86 push 0x837EC0
    W32(0x93F80Cu, c.eax);  // 002A1C8B mov [0x0093F80C], eax
    CallAt(c, 0x0029C2D0, 0x002A1C95);  // 002A1C90 call 0x0029C2D0
    Push(c, 0x10u);  // 002A1C95 push 0x10
    Push(c, 0x82DFEBu);  // 002A1C97 push 0x82DFEB
    Push(c, 0x837EB4u);  // 002A1C9C push 0x837EB4
    W32(0x93F810u, c.eax);  // 002A1CA1 mov [0x0093F810], eax
    CallAt(c, 0x0029C2D0, 0x002A1CAB);  // 002A1CA6 call 0x0029C2D0
    Push(c, 0x10u);  // 002A1CAB push 0x10
    Push(c, 0x82DFEBu);  // 002A1CAD push 0x82DFEB
    Push(c, 0x837EA8u);  // 002A1CB2 push 0x837EA8
    W32(0x9403E4u, c.eax);  // 002A1CB7 mov [0x009403E4], eax
    CallAt(c, 0x0029C2D0, 0x002A1CC1);  // 002A1CBC call 0x0029C2D0
    W32(0x93FC24u, c.eax);  // 002A1CC1 mov [0x0093FC24], eax
    c.eax = R32(0x9403E4u);  // 002A1CC6 mov eax, [0x009403E4]
    c.eax = R32(c.eax + 0x4u);  // 002A1CCB mov eax, [eax+0x04]
    Push(c, 0x10u);  // 002A1CCE push 0x10
    Push(c, c.eax);  // 002A1CD0 push eax
    Push(c, 0x837E9Cu);  // 002A1CD1 push 0x837E9C
    CallAt(c, 0x0029C2D0, 0x002A1CDB);  // 002A1CD6 call 0x0029C2D0
    c.esp = c.esp + 0x48u;  // 002A1CDB add esp, 0x48
    Push(c, 0x18u);  // 002A1CDE push 0x18
    Push(c, 0x82DFEBu);  // 002A1CE0 push 0x82DFEB
    Push(c, 0x837E94u);  // 002A1CE5 push 0x837E94
    W32(0x947798u, c.eax);  // 002A1CEA mov [0x00947798], eax
    CallAt(c, 0x0029C2D0, 0x002A1CF4);  // 002A1CEF call 0x0029C2D0
    Push(c, 0x10u);  // 002A1CF4 push 0x10
    Push(c, 0x82DFEBu);  // 002A1CF6 push 0x82DFEB
    Push(c, 0x837E88u);  // 002A1CFB push 0x837E88
    W32(0x940A08u, c.eax);  // 002A1D00 mov [0x00940A08], eax
    CallAt(c, 0x0029C2D0, 0x002A1D0A);  // 002A1D05 call 0x0029C2D0
    Push(c, 0x220u);  // 002A1D0A push 0x220
    Push(c, 0x82E098u);  // 002A1D0F push 0x82E098
    Push(c, 0x837E74u);  // 002A1D14 push 0x837E74
    W32(0x93FCC4u, c.eax);  // 002A1D19 mov [0x0093FCC4], eax
    CallAt(c, 0x0029C2D0, 0x002A1D23);  // 002A1D1E call 0x0029C2D0
    c.ecx = R32(0x93F810u);  // 002A1D23 mov ecx, [0x0093F810]
    c.esi = R32(c.ecx + 0x4u);  // 002A1D29 mov esi, [ecx+0x04]
    W32(0x940A04u, c.eax);  // 002A1D2C mov [0x00940A04], eax
    SetLow8(c.eax, uint32_t(R8(c.esi)));  // 002A1D31 mov al, byte ptr [esi]
    c.esp = c.esp + 0x24u;  // 002A1D33 add esp, 0x24
    if ((c.eax & 0xFF) == 0) goto loc_002A1D60;  // 002A1D38 jz 0x002A1D60
    c.edi = 0xDu;  // 002A1D3A mov edi, 0x0D
loc_002A1D40:
    Push(c, c.edi);  // 002A1D40 push edi
    Push(c, 0x1u);  // 002A1D41 push 0x01
    Push(c, c.esi);  // 002A1D43 push esi
    c.ecx = c.ebp;  // 002A1D44 mov ecx, ebp
    CallAt(c, 0x0029CB60, 0x002A1D4B);  // 002A1D46 call 0x0029CB60
    c.esp = c.esp + 0xCu;  // 002A1D4B add esp, 0x0C
    c.edi = c.edi - 1u;  // 002A1D4E dec edi
    if (int32_t(c.edi) >= 0) goto loc_002A1D40;  // 002A1D4F jns 0x002A1D40
    Push(c, 0x0u);  // 002A1D51 push 0x00
    Push(c, 0x0u);  // 002A1D53 push 0x00
    Push(c, c.esi);  // 002A1D55 push esi
    c.ecx = c.ebp;  // 002A1D56 mov ecx, ebp
    CallAt(c, 0x0029CB60, 0x002A1D5D);  // 002A1D58 call 0x0029CB60
    c.esp = c.esp + 0xCu;  // 002A1D5D add esp, 0x0C
loc_002A1D60:
    c.edx = R32(0x9403E4u);  // 002A1D60 mov edx, [0x009403E4]
    c.edi = R32(c.edx + 0x4u);  // 002A1D66 mov edi, [edx+0x04]
    if (uint32_t(R8(c.edi)) == 0x0u) goto loc_002A1D93;  // 002A1D6C jz 0x002A1D93
    c.esi = 0xDu;  // 002A1D6E mov esi, 0x0D
loc_002A1D73:
    Push(c, c.esi);  // 002A1D73 push esi
    Push(c, 0x1u);  // 002A1D74 push 0x01
    Push(c, c.edi);  // 002A1D76 push edi
    c.ecx = c.ebp;  // 002A1D77 mov ecx, ebp
    CallAt(c, 0x0029CB60, 0x002A1D7E);  // 002A1D79 call 0x0029CB60
    c.esp = c.esp + 0xCu;  // 002A1D7E add esp, 0x0C
    c.esi = c.esi - 1u;  // 002A1D81 dec esi
    if (int32_t(c.esi) >= 0) goto loc_002A1D73;  // 002A1D82 jns 0x002A1D73
    Push(c, 0x0u);  // 002A1D84 push 0x00
    Push(c, 0x0u);  // 002A1D86 push 0x00
    Push(c, c.edi);  // 002A1D88 push edi
    c.ecx = c.ebp;  // 002A1D89 mov ecx, ebp
    CallAt(c, 0x0029CB60, 0x002A1D90);  // 002A1D8B call 0x0029CB60
    c.esp = c.esp + 0xCu;  // 002A1D90 add esp, 0x0C
loc_002A1D93:
    c.eax = R32(0x9403E4u);  // 002A1D93 mov eax, [0x009403E4]
    c.eax = R32(c.eax + 0x4u);  // 002A1D98 mov eax, [eax+0x04]
    if (uint32_t(R8(c.eax)) == 0x0u) goto loc_002A1DD4;  // 002A1D9E jz 0x002A1DD4
    c.ecx = R32(0x947798u);  // 002A1DA0 mov ecx, [0x00947798]
    c.ecx = R32(c.ecx + 0x4u);  // 002A1DA6 mov ecx, [ecx+0x04]
    if (c.ecx == 0) goto loc_002A1DC4;  // 002A1DAB jz 0x002A1DC4
    if (c.eax == 0) goto loc_002A1DC4;  // 002A1DAF jz 0x002A1DC4
    Push(c, 0x1869Fu);  // 002A1DB1 push 0x1869F
    Push(c, c.eax);  // 002A1DB6 push eax
    Push(c, c.ecx);  // 002A1DB7 push ecx
    CallAt(c, 0x000441C0, 0x002A1DBD);  // 002A1DB8 call 0x000441C0
    c.esp = c.esp + 0xCu;  // 002A1DBD add esp, 0x0C
    if (c.eax == 0) goto loc_002A1DD4;  // 002A1DC2 jz 0x002A1DD4
loc_002A1DC4:
    c.edx = R32(0x947798u);  // 002A1DC4 mov edx, [0x00947798]
    c.ebx = R32(c.edx + 0x4u);  // 002A1DCA mov ebx, [edx+0x04]
    c.edi = c.ebp;  // 002A1DCD mov edi, ebp
    CallAt(c, 0x0029EA50, 0x002A1DD4);  // 002A1DCF call 0x0029EA50
loc_002A1DD4:
    c.eax = R32(0x93FC24u);  // 002A1DD4 mov eax, [0x0093FC24]
    c.ecx = R32(c.eax + 0x4u);  // 002A1DD9 mov ecx, [eax+0x04]
    if (uint32_t(R8(c.ecx)) == 0x0u) goto loc_002A1E94;  // 002A1DDF jz 0x002A1E94
    if (c.ebp == 0) goto loc_002A1E94;  // 002A1DE7 jz 0x002A1E94
    Push(c, 0x1869Fu);  // 002A1DED push 0x1869F
    Push(c, 0x82DFEBu);  // 002A1DF2 push 0x82DFEB
    Push(c, c.ebp);  // 002A1DF7 push ebp
    CallAt(c, 0x000441C0, 0x002A1DFD);  // 002A1DF8 call 0x000441C0
    c.esp = c.esp + 0xCu;  // 002A1DFD add esp, 0x0C
    if (c.eax != 0) goto loc_002A1E94;  // 002A1E02 jnz 0x002A1E94
    c.edx = R32(0x93FC24u);  // 002A1E08 mov edx, [0x0093FC24]
    c.eax = R32(c.edx + 0x4u);  // 002A1E0E mov eax, [edx+0x04]
    if (c.eax != 0) {  // 002A1E13 jz 0x002A1E28
        Push(c, 0x1869Fu);  // 002A1E15 push 0x1869F
        Push(c, c.ebp);  // 002A1E1A push ebp
        Push(c, c.eax);  // 002A1E1B push eax
        CallAt(c, 0x000441C0, 0x002A1E21);  // 002A1E1C call 0x000441C0
        c.esp = c.esp + 0xCu;  // 002A1E21 add esp, 0x0C
        if (c.eax == 0) goto loc_002A1E94;  // 002A1E26 jz 0x002A1E94
    }
    c.eax = R32(0x93F810u);  // 002A1E28 mov eax, [0x0093F810]
    c.ebx = R32(c.eax + 0x4u);  // 002A1E2D mov ebx, [eax+0x04]
    if (uint32_t(R8(c.ebx)) != 0x0u) {  // 002A1E33 jz 0x002A1E43
        c.ecx = R32(0x93FC24u);  // 002A1E35 mov ecx, [0x0093FC24]
        c.edi = R32(c.ecx + 0x4u);  // 002A1E3B mov edi, [ecx+0x04]
        CallAt(c, 0x0029EA50, 0x002A1E43);  // 002A1E3E call 0x0029EA50
    }
    c.edx = R32(0x9403E4u);  // 002A1E43 mov edx, [0x009403E4]
    c.ebx = R32(c.edx + 0x4u);  // 002A1E49 mov ebx, [edx+0x04]
    if (uint32_t(R8(c.ebx)) != 0x0u) {  // 002A1E4F jz 0x002A1E5E
        c.eax = R32(0x93FC24u);  // 002A1E51 mov eax, [0x0093FC24]
        c.edi = R32(c.eax + 0x4u);  // 002A1E56 mov edi, [eax+0x04]
        CallAt(c, 0x0029EA50, 0x002A1E5E);  // 002A1E59 call 0x0029EA50
    }
    c.ecx = R32(0x947798u);  // 002A1E5E mov ecx, [0x00947798]
    c.ecx = R32(c.ecx + 0x4u);  // 002A1E64 mov ecx, [ecx+0x04]
    if (uint32_t(R8(c.ecx)) == 0x0u) goto loc_002A1E94;  // 002A1E6A jz 0x002A1E94
    c.edx = R32(0x9403E4u);  // 002A1E6C mov edx, [0x009403E4]
    c.eax = R32(c.edx + 0x4u);  // 002A1E72 mov eax, [edx+0x04]
    CallAt(c, 0x002B00F0, 0x002A1E7A);  // 002A1E75 call 0x002B00F0
    if (c.eax == 0) goto loc_002A1E94;  // 002A1E7C jz 0x002A1E94
    c.eax = R32(0x93FC24u);  // 002A1E7E mov eax, [0x0093FC24]
    c.ecx = R32(0x947798u);  // 002A1E83 mov ecx, [0x00947798]
    c.edi = R32(c.eax + 0x4u);  // 002A1E89 mov edi, [eax+0x04]
    c.ebx = R32(c.ecx + 0x4u);  // 002A1E8C mov ebx, [ecx+0x04]
    CallAt(c, 0x0029EA50, 0x002A1E94);  // 002A1E8F call 0x0029EA50
loc_002A1E94:
    c.eax = R32(0x940A08u);  // 002A1E94 mov eax, [0x00940A08]
    c.edx = R32(c.eax + 0x4u);  // 002A1E99 mov edx, [eax+0x04]
    if (uint32_t(R8(c.edx)) != 0x0u) {  // 002A1E9F jz 0x002A1F5F
        c.esi = 0u;  // 002A1EA5 xor esi, esi
        if (c.ebp == c.esi) goto loc_002A1F94;  // 002A1EA9 jz 0x002A1F94
        Push(c, 0x1869Fu);  // 002A1EAF push 0x1869F
        Push(c, 0x82DFEBu);  // 002A1EB4 push 0x82DFEB
        Push(c, c.ebp);  // 002A1EB9 push ebp
        CallAt(c, 0x000441C0, 0x002A1EBF);  // 002A1EBA call 0x000441C0
        c.esp = c.esp + 0xCu;  // 002A1EBF add esp, 0x0C
        if (c.eax != c.esi) goto loc_002A1F9C;  // 002A1EC4 jnz 0x002A1F9C
        c.eax = R32(0x940A08u);  // 002A1ECA mov eax, [0x00940A08]
        c.eax = R32(c.eax + 0x4u);  // 002A1ECF mov eax, [eax+0x04]
        if (c.eax != c.esi) {  // 002A1ED4 jz 0x002A1EED
            Push(c, 0x1869Fu);  // 002A1ED6 push 0x1869F
            Push(c, c.ebp);  // 002A1EDB push ebp
            Push(c, c.eax);  // 002A1EDC push eax
            CallAt(c, 0x000441C0, 0x002A1EE2);  // 002A1EDD call 0x000441C0
            c.esp = c.esp + 0xCu;  // 002A1EE2 add esp, 0x0C
            if (c.eax == c.esi) goto loc_002A1F8F;  // 002A1EE7 jz 0x002A1F8F
        }
        c.ecx = R32(0x93F810u);  // 002A1EED mov ecx, [0x0093F810]
        c.ebx = R32(c.ecx + 0x4u);  // 002A1EF3 mov ebx, [ecx+0x04]
        if (uint32_t(R8(c.ebx)) != 0x0u) {  // 002A1EF9 jz 0x002A1F09
            c.edx = R32(0x940A08u);  // 002A1EFB mov edx, [0x00940A08]
            c.edi = R32(c.edx + 0x4u);  // 002A1F01 mov edi, [edx+0x04]
            CallAt(c, 0x0029EA50, 0x002A1F09);  // 002A1F04 call 0x0029EA50
        }
        c.eax = R32(0x9403E4u);  // 002A1F09 mov eax, [0x009403E4]
        c.ebx = R32(c.eax + 0x4u);  // 002A1F0E mov ebx, [eax+0x04]
        if (uint32_t(R8(c.ebx)) != 0x0u) {  // 002A1F14 jz 0x002A1F24
            c.ecx = R32(0x940A08u);  // 002A1F16 mov ecx, [0x00940A08]
            c.edi = R32(c.ecx + 0x4u);  // 002A1F1C mov edi, [ecx+0x04]
            CallAt(c, 0x0029EA50, 0x002A1F24);  // 002A1F1F call 0x0029EA50
        }
        c.edx = R32(0x947798u);  // 002A1F24 mov edx, [0x00947798]
        c.ecx = R32(c.edx + 0x4u);  // 002A1F2A mov ecx, [edx+0x04]
        if (uint32_t(R8(c.ecx)) == 0x0u) goto loc_002A1F6B;  // 002A1F30 jz 0x002A1F6B
        c.eax = R32(0x9403E4u);  // 002A1F32 mov eax, [0x009403E4]
        c.eax = R32(c.eax + 0x4u);  // 002A1F37 mov eax, [eax+0x04]
        CallAt(c, 0x002B00F0, 0x002A1F3F);  // 002A1F3A call 0x002B00F0
        if (c.eax == 0) goto loc_002A1F7D;  // 002A1F41 jz 0x002A1F7D
        c.ecx = R32(0x940A08u);  // 002A1F43 mov ecx, [0x00940A08]
        c.edx = R32(0x947798u);  // 002A1F49 mov edx, [0x00947798]
        c.edi = R32(c.ecx + 0x4u);  // 002A1F4F mov edi, [ecx+0x04]
        c.ebx = R32(c.edx + 0x4u);  // 002A1F52 mov ebx, [edx+0x04]
        CallAt(c, 0x0029EA50, 0x002A1F5A);  // 002A1F55 call 0x0029EA50
        c.eax = R32(0x940A08u);  // 002A1F5A mov eax, [0x00940A08]
    }
    c.edi = Pop(c);  // 002A1F5F pop edi
    c.esi = Pop(c);  // 002A1F60 pop esi
    c.ebp = Pop(c);  // 002A1F61 pop ebp
    W32(c.eax + 0x14u, 0x0u);  // 002A1F62 mov dword ptr [eax+0x14], 0x00
    c.ebx = Pop(c);  // 002A1F69 pop ebx
    return Ret(c);  // 002A1F6A ret
loc_002A1F6B:
    c.ecx = R32(0x940A08u);  // 002A1F6B mov ecx, [0x00940A08]
    c.edi = Pop(c);  // 002A1F71 pop edi
    c.esi = Pop(c);  // 002A1F72 pop esi
    c.ebp = Pop(c);  // 002A1F73 pop ebp
    W32(c.ecx + 0x14u, 0x0u);  // 002A1F74 mov dword ptr [ecx+0x14], 0x00
    c.ebx = Pop(c);  // 002A1F7B pop ebx
    return Ret(c);  // 002A1F7C ret
loc_002A1F7D:
    c.edx = R32(0x940A08u);  // 002A1F7D mov edx, [0x00940A08]
    c.edi = Pop(c);  // 002A1F83 pop edi
    c.esi = Pop(c);  // 002A1F84 pop esi
    c.ebp = Pop(c);  // 002A1F85 pop ebp
    W32(c.edx + 0x14u, 0x0u);  // 002A1F86 mov dword ptr [edx+0x14], 0x00
    c.ebx = Pop(c);  // 002A1F8D pop ebx
    return Ret(c);  // 002A1F8E ret
loc_002A1F8F:
    c.eax = R32(0x940A08u);  // 002A1F8F mov eax, [0x00940A08]
loc_002A1F94:
    c.edi = Pop(c);  // 002A1F94 pop edi
    W32(c.eax + 0x14u, c.esi);  // 002A1F95 mov [eax+0x14], esi
    c.esi = Pop(c);  // 002A1F98 pop esi
    c.ebp = Pop(c);  // 002A1F99 pop ebp
    c.ebx = Pop(c);  // 002A1F9A pop ebx
    return Ret(c);  // 002A1F9B ret
loc_002A1F9C:
    c.ecx = R32(0x940A08u);  // 002A1F9C mov ecx, [0x00940A08]
    c.edi = Pop(c);  // 002A1FA2 pop edi
    W32(c.ecx + 0x14u, c.esi);  // 002A1FA3 mov [ecx+0x14], esi
    c.esi = Pop(c);  // 002A1FA6 pop esi
    c.ebp = Pop(c);  // 002A1FA7 pop ebp
    c.ebx = Pop(c);  // 002A1FA8 pop ebx
    return Ret(c);  // 002A1FA9 ret
}

// G_ApplySpawnFields (002D8A90): applies the spawn fields to an entity
void G_ApplySpawnFields(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0x23Cu;  // 002D8A90 sub esp, 0x23C
    c.eax = 0x4u;  // 002D8A96 mov eax, 0x04
    Push(c, c.ebx);  // 002D8A9B push ebx
    Push(c, c.ebp);  // 002D8A9C push ebp
    c.ebp = 0x2u;  // 002D8A9D mov ebp, 0x02
    Push(c, c.esi);  // 002D8AA2 push esi
    c.ebx = 0u;  // 002D8AA3 xor ebx, ebx
    c.edx = 0x3u;  // 002D8AA5 mov edx, 0x03
    c.ecx = 0xEu;  // 002D8AAA mov ecx, 0x0E
    c.esi = 0xCu;  // 002D8AAF mov esi, 0x0C
    Push(c, c.edi);  // 002D8AB4 push edi
    c.edi = 0x5u;  // 002D8AB5 mov edi, 0x05
    W32(c.esp + 0x50u, c.ebp);  // 002D8ABA mov [esp+0x50], ebp
    W32(c.esp + 0xC0u, c.ebp);  // 002D8ABE mov [esp+0xC0], ebp
    c.ebp = 0x370u;  // 002D8AC5 mov ebp, 0x370
    W32(c.esp + 0x18u, c.eax);  // 002D8ACA mov [esp+0x18], eax
    W32(c.esp + 0x1Cu, 0x25Cu);  // 002D8ACE mov dword ptr [esp+0x1C], 0x25C
    W32(c.esp + 0x20u, c.eax);  // 002D8AD6 mov [esp+0x20], eax
    W32(c.esp + 0x24u, c.ecx);  // 002D8ADA mov [esp+0x24], ecx
    W32(c.esp + 0x28u, c.ebx);  // 002D8ADE mov [esp+0x28], ebx
    W32(c.esp + 0x2Cu, 0x8u);  // 002D8AE2 mov dword ptr [esp+0x2C], 0x08
    W32(c.esp + 0x30u, 0x140u);  // 002D8AEA mov dword ptr [esp+0x30], 0x140
    W32(c.esp + 0x34u, c.esi);  // 002D8AF2 mov [esp+0x34], esi
    W32(c.esp + 0x38u, c.edi);  // 002D8AF6 mov [esp+0x38], edi
    W32(c.esp + 0x3Cu, 0x1u);  // 002D8AFA mov dword ptr [esp+0x3C], 0x01
    W32(c.esp + 0x40u, 0x14u);  // 002D8B02 mov dword ptr [esp+0x40], 0x14
    W32(c.esp + 0x44u, 0x258u);  // 002D8B0A mov dword ptr [esp+0x44], 0x258
    W32(c.esp + 0x48u, c.eax);  // 002D8B12 mov [esp+0x48], eax
    W32(c.esp + 0x4Cu, c.esi);  // 002D8B16 mov [esp+0x4C], esi
    W32(c.esp + 0x54u, 0x18u);  // 002D8B1A mov dword ptr [esp+0x54], 0x18
    W32(c.esp + 0x58u, 0x2A0u);  // 002D8B22 mov dword ptr [esp+0x58], 0x2A0
    W32(c.esp + 0x5Cu, c.eax);  // 002D8B2A mov [esp+0x5C], eax
    W32(c.esp + 0x60u, c.ebx);  // 002D8B2E mov [esp+0x60], ebx
    W32(c.esp + 0x64u, c.edx);  // 002D8B32 mov [esp+0x64], edx
    W32(c.esp + 0x68u, 0x1Cu);  // 002D8B36 mov dword ptr [esp+0x68], 0x1C
    W32(c.esp + 0x6Cu, 0x2FCu);  // 002D8B3E mov dword ptr [esp+0x6C], 0x2FC
    W32(c.esp + 0x70u, c.eax);  // 002D8B46 mov [esp+0x70], eax
    W32(c.esp + 0x74u, c.edx);  // 002D8B4A mov [esp+0x74], edx
    W32(c.esp + 0x78u, c.eax);  // 002D8B4E mov [esp+0x78], eax
    W32(c.esp + 0x7Cu, 0x20u);  // 002D8B52 mov dword ptr [esp+0x7C], 0x20
    W32(c.esp + 0x80u, 0x300u);  // 002D8B5A mov dword ptr [esp+0x80], 0x300
    W32(c.esp + 0x84u, c.eax);  // 002D8B65 mov [esp+0x84], eax
    W32(c.esp + 0x88u, c.edx);  // 002D8B6C mov [esp+0x88], edx
    W32(c.esp + 0x8Cu, c.edi);  // 002D8B73 mov [esp+0x8C], edi
    W32(c.esp + 0x90u, 0x24u);  // 002D8B7A mov dword ptr [esp+0x90], 0x24
    W32(c.esp + 0x94u, 0x26Cu);  // 002D8B85 mov dword ptr [esp+0x94], 0x26C
    W32(c.esp + 0x98u, c.eax);  // 002D8B90 mov [esp+0x98], eax
    W32(c.esp + 0x9Cu, c.ecx);  // 002D8B97 mov [esp+0x9C], ecx
    W32(c.esp + 0xA0u, 0x6u);  // 002D8B9E mov dword ptr [esp+0xA0], 0x06
    W32(c.esp + 0xA4u, 0x28u);  // 002D8BA9 mov dword ptr [esp+0xA4], 0x28
    W32(c.esp + 0xA8u, 0x264u);  // 002D8BB4 mov dword ptr [esp+0xA8], 0x264
    W32(c.esp + 0xACu, c.eax);  // 002D8BBF mov [esp+0xAC], eax
    W32(c.esp + 0xB0u, c.ecx);  // 002D8BC6 mov [esp+0xB0], ecx
    W32(c.esp + 0xB4u, 0x7u);  // 002D8BCD mov dword ptr [esp+0xB4], 0x07
    W32(c.esp + 0xB8u, 0x38u);  // 002D8BD8 mov dword ptr [esp+0xB8], 0x38
    W32(c.esp + 0xBCu, 0x2F8u);  // 002D8BE3 mov dword ptr [esp+0xBC], 0x2F8
    W32(c.esp + 0xC4u, c.eax);  // 002D8BEE mov [esp+0xC4], eax
    W32(c.esp + 0xC8u, 0x8u);  // 002D8BF5 mov dword ptr [esp+0xC8], 0x08
    W32(c.esp + 0xCCu, 0x3Cu);  // 002D8C00 mov dword ptr [esp+0xCC], 0x3C
    W32(c.esp + 0xD0u, 0x384u);  // 002D8C0B mov dword ptr [esp+0xD0], 0x384
    W32(c.esp + 0xD4u, c.eax);  // 002D8C16 mov [esp+0xD4], eax
    W32(c.esp + 0xD8u, c.edx);  // 002D8C1D mov [esp+0xD8], edx
    W32(c.esp + 0xDCu, 0x9u);  // 002D8C24 mov dword ptr [esp+0xDC], 0x09
    W32(c.esp + 0xE0u, 0x40u);  // 002D8C2F mov dword ptr [esp+0xE0], 0x40
    W32(c.esp + 0xE4u, 0x388u);  // 002D8C3A mov dword ptr [esp+0xE4], 0x388
    W32(c.esp + 0xE8u, c.eax);  // 002D8C45 mov [esp+0xE8], eax
    W32(c.esp + 0xECu, c.edx);  // 002D8C4C mov [esp+0xEC], edx
    W32(c.esp + 0xF0u, 0xAu);  // 002D8C53 mov dword ptr [esp+0xF0], 0x0A
    W32(c.esp + 0xF4u, 0x44u);  // 002D8C5E mov dword ptr [esp+0xF4], 0x44
    W32(c.esp + 0xF8u, c.ebp);  // 002D8C69 mov [esp+0xF8], ebp
    W32(c.esp + 0xFCu, c.eax);  // 002D8C70 mov [esp+0xFC], eax
    W32(c.esp + 0x100u, c.ebx);  // 002D8C77 mov [esp+0x100], ebx
    W32(c.esp + 0x104u, 0xBu);  // 002D8C7E mov dword ptr [esp+0x104], 0x0B
    W32(c.esp + 0x108u, 0x48u);  // 002D8C89 mov dword ptr [esp+0x108], 0x48
    W32(c.esp + 0x10Cu, 0x350u);  // 002D8C94 mov dword ptr [esp+0x10C], 0x350
    W32(c.esp + 0x110u, c.eax);  // 002D8C9F mov [esp+0x110], eax
    W32(c.esp + 0x114u, c.ebx);  // 002D8CA6 mov [esp+0x114], ebx
    W32(c.esp + 0x118u, c.esi);  // 002D8CAD mov [esp+0x118], esi
    W32(c.esp + 0x11Cu, 0x4Cu);  // 002D8CB4 mov dword ptr [esp+0x11C], 0x4C
    W32(c.esp + 0x120u, 0x358u);  // 002D8CBF mov dword ptr [esp+0x120], 0x358
    W32(c.esp + 0x124u, c.eax);  // 002D8CCA mov [esp+0x124], eax
    W32(c.esp + 0x128u, c.ebx);  // 002D8CD1 mov [esp+0x128], ebx
    W32(c.esp + 0x1ACu, c.ebp);  // 002D8CD8 mov [esp+0x1AC], ebp
    W32(c.esp + 0x12Cu, 0xDu);  // 002D8CDF mov dword ptr [esp+0x12C], 0x0D
    W32(c.esp + 0x130u, 0x50u);  // 002D8CEA mov dword ptr [esp+0x130], 0x50
    W32(c.esp + 0x134u, 0x150u);  // 002D8CF5 mov dword ptr [esp+0x134], 0x150
    W32(c.esp + 0x138u, c.esi);  // 002D8D00 mov [esp+0x138], esi
    W32(c.esp + 0x13Cu, c.edi);  // 002D8D07 mov [esp+0x13C], edi
    W32(c.esp + 0x140u, c.ecx);  // 002D8D0E mov [esp+0x140], ecx
    W32(c.esp + 0x144u, 0x60u);  // 002D8D15 mov dword ptr [esp+0x144], 0x60
    W32(c.esp + 0x148u, 0x390u);  // 002D8D20 mov dword ptr [esp+0x148], 0x390
    W32(c.esp + 0x14Cu, c.esi);  // 002D8D2B mov [esp+0x14C], esi
    W32(c.esp + 0x150u, c.edi);  // 002D8D32 mov [esp+0x150], edi
    W32(c.esp + 0x154u, 0xFu);  // 002D8D39 mov dword ptr [esp+0x154], 0x0F
    W32(c.esp + 0x158u, 0x6Cu);  // 002D8D44 mov dword ptr [esp+0x158], 0x6C
    W32(c.esp + 0x15Cu, 0x2F4u);  // 002D8D4F mov dword ptr [esp+0x15C], 0x2F4
    W32(c.esp + 0x160u, c.eax);  // 002D8D5A mov [esp+0x160], eax
    W32(c.esp + 0x164u, c.edx);  // 002D8D61 mov [esp+0x164], edx
    W32(c.esp + 0x168u, 0x10u);  // 002D8D68 mov dword ptr [esp+0x168], 0x10
    W32(c.esp + 0x16Cu, 0x70u);  // 002D8D73 mov dword ptr [esp+0x16C], 0x70
    W32(c.esp + 0x170u, 0x2FCu);  // 002D8D7E mov dword ptr [esp+0x170], 0x2FC
    W32(c.esp + 0x174u, c.eax);  // 002D8D89 mov [esp+0x174], eax
    W32(c.esp + 0x178u, c.edx);  // 002D8D90 mov [esp+0x178], edx
    W32(c.esp + 0x17Cu, 0x11u);  // 002D8D97 mov dword ptr [esp+0x17C], 0x11
    W32(c.esp + 0x180u, 0x8Cu);  // 002D8DA2 mov dword ptr [esp+0x180], 0x8C
    W32(c.esp + 0x184u, 0x3B4u);  // 002D8DAD mov dword ptr [esp+0x184], 0x3B4
    W32(c.esp + 0x188u, c.eax);  // 002D8DB8 mov [esp+0x188], eax
    W32(c.esp + 0x18Cu, c.ebx);  // 002D8DBF mov [esp+0x18C], ebx
    W32(c.esp + 0x190u, 0x12u);  // 002D8DC6 mov dword ptr [esp+0x190], 0x12
    W32(c.esp + 0x194u, 0x90u);  // 002D8DD1 mov dword ptr [esp+0x194], 0x90
    W32(c.esp + 0x198u, 0x38Cu);  // 002D8DDC mov dword ptr [esp+0x198], 0x38C
    W32(c.esp + 0x19Cu, c.eax);  // 002D8DE7 mov [esp+0x19C], eax
    W32(c.esp + 0x1A0u, c.edx);  // 002D8DEE mov [esp+0x1A0], edx
    W32(c.esp + 0x1A4u, 0x13u);  // 002D8DF5 mov dword ptr [esp+0x1A4], 0x13
    W32(c.esp + 0x1A8u, 0xA0u);  // 002D8E00 mov dword ptr [esp+0x1A8], 0xA0
    W32(c.esp + 0x1B0u, c.eax);  // 002D8E0B mov [esp+0x1B0], eax
    W32(c.esp + 0x1B4u, c.ebx);  // 002D8E12 mov [esp+0x1B4], ebx
    W32(c.esp + 0x1B8u, 0x14u);  // 002D8E19 mov dword ptr [esp+0x1B8], 0x14
    W32(c.esp + 0x1BCu, 0xA4u);  // 002D8E24 mov dword ptr [esp+0x1BC], 0xA4
    W32(c.esp + 0x1C0u, 0x3B8u);  // 002D8E2F mov dword ptr [esp+0x1C0], 0x3B8
    W32(c.esp + 0x1C4u, c.eax);  // 002D8E3A mov [esp+0x1C4], eax
    W32(c.esp + 0x1C8u, c.ecx);  // 002D8E41 mov [esp+0x1C8], ecx
    W32(c.esp + 0x1CCu, 0x15u);  // 002D8E48 mov dword ptr [esp+0x1CC], 0x15
    W32(c.esp + 0x1D0u, 0xACu);  // 002D8E53 mov dword ptr [esp+0x1D0], 0xAC
    W32(c.esp + 0x1D4u, 0x274u);  // 002D8E5E mov dword ptr [esp+0x1D4], 0x274
    W32(c.esp + 0x1D8u, c.eax);  // 002D8E69 mov [esp+0x1D8], eax
    W32(c.esp + 0x1DCu, c.ecx);  // 002D8E70 mov [esp+0x1DC], ecx
    W32(c.esp + 0x1E0u, 0x16u);  // 002D8E77 mov dword ptr [esp+0x1E0], 0x16
    W32(c.esp + 0x1E4u, 0xB4u);  // 002D8E82 mov dword ptr [esp+0x1E4], 0xB4
    W32(c.esp + 0x1E8u, 0x27Cu);  // 002D8E8D mov dword ptr [esp+0x1E8], 0x27C
    W32(c.esp + 0x1ECu, c.eax);  // 002D8E98 mov [esp+0x1EC], eax
    W32(c.esp + 0x1F0u, c.ecx);  // 002D8E9F mov [esp+0x1F0], ecx
    W32(c.esp + 0x1F4u, 0x17u);  // 002D8EA6 mov dword ptr [esp+0x1F4], 0x17
    W32(c.esp + 0x1F8u, 0xB8u);  // 002D8EB1 mov dword ptr [esp+0x1F8], 0xB8
    W32(c.esp + 0x1FCu, 0x354u);  // 002D8EBC mov dword ptr [esp+0x1FC], 0x354
    W32(c.esp + 0x200u, c.eax);  // 002D8EC7 mov [esp+0x200], eax
    W32(c.esp + 0x204u, c.ebx);  // 002D8ECE mov [esp+0x204], ebx
    W32(c.esp + 0x208u, 0x18u);  // 002D8ED5 mov dword ptr [esp+0x208], 0x18
    W32(c.esp + 0x20Cu, 0xC0u);  // 002D8EE0 mov dword ptr [esp+0x20C], 0xC0
    W32(c.esp + 0x210u, 0x284u);  // 002D8EEB mov dword ptr [esp+0x210], 0x284
    W32(c.esp + 0x214u, c.eax);  // 002D8EF6 mov [esp+0x214], eax
    W32(c.esp + 0x218u, c.ecx);  // 002D8EFD mov [esp+0x218], ecx
    W32(c.esp + 0x21Cu, 0x19u);  // 002D8F04 mov dword ptr [esp+0x21C], 0x19
    W32(c.esp + 0x220u, 0xC8u);  // 002D8F0F mov dword ptr [esp+0x220], 0xC8
    W32(c.esp + 0x224u, 0x290u);  // 002D8F1A mov dword ptr [esp+0x224], 0x290
    W32(c.esp + 0x228u, c.eax);  // 002D8F25 mov [esp+0x228], eax
    W32(c.esp + 0x22Cu, c.ebx);  // 002D8F2C mov [esp+0x22C], ebx
    W32(c.esp + 0x230u, 0x1Au);  // 002D8F33 mov dword ptr [esp+0x230], 0x1A
    W32(c.esp + 0x234u, 0xC4u);  // 002D8F3E mov dword ptr [esp+0x234], 0xC4
    W32(c.esp + 0x238u, 0x29Cu);  // 002D8F49 mov dword ptr [esp+0x238], 0x29C
    W32(c.esp + 0x23Cu, c.eax);  // 002D8F54 mov [esp+0x23C], eax
    W32(c.esp + 0x240u, c.ebx);  // 002D8F5B mov [esp+0x240], ebx
    W32(c.esp + 0x244u, 0x1Bu);  // 002D8F62 mov dword ptr [esp+0x244], 0x1B
    c.ebp = c.esp + 0x1Cu;  // 002D8F6D lea ebp, [esp+0x1C]
    W32(c.esp + 0x10u, 0x1Cu);  // 002D8F71 mov dword ptr [esp+0x10], 0x1C
    c.esp = c.esp;  // 002D8F79 lea esp, [esp]
loc_002D8F80:
    c.eax = R32(c.ebp + 0xCu);  // 002D8F80 mov eax, [ebp+0x0C]
    c.edx = R32(c.esp + 0x250u);  // 002D8F83 mov edx, [esp+0x250]
    c.ecx = c.eax;  // 002D8F8A mov ecx, eax
    c.ecx = c.ecx & 0x1Fu;  // 002D8F8C and ecx, 0x1F
    c.esi = 0x1u;  // 002D8F8F mov esi, 0x01
    c.esi = c.esi << (c.ecx & 31);  // 002D8F94 shl esi, cl
    c.eax = uint32_t(int32_t(c.eax) >> 5u);  // 002D8F96 sar eax, 0x05
    if ((R32(c.edx + c.eax * 4 + 0xCCu) & c.esi) == 0) goto loc_002D9099;  // 002D8FA0 jz 0x002D9099
    c.eax = R32(c.ebp + 0x8u);  // 002D8FA6 mov eax, [ebp+0x08]
    if (c.eax > 0xFu) goto loc_002D9099;  // 002D8FAC jnbe 0x002D9099
    c.eax = uint32_t(R8(c.eax + 0x2D90D8u));  // 002D8FB2 movzx eax, byte ptr [eax+0x2D90D8]
    switch (R32(c.eax * 4 + 0x2D90C4u)) {  // 002D8FB9 jmp [eax*4+0x2D90C4]
    case 0x2D9001u: goto loc_002D9001;
    case 0x2D8FC0u: goto loc_002D8FC0;
    case 0x2D9023u: goto loc_002D9023;
    case 0x2D8FD3u: goto loc_002D8FD3;
    case 0x2D9099u: goto loc_002D9099;
    default: return Jump(c, R32(c.eax * 4 + 0x2D90C4u));
    }
loc_002D8FC0:
    c.ecx = R32(c.ebp);  // 002D8FC0 mov ecx, [ebp]
    c.edx = R32(c.esp + 0x254u);  // 002D8FC3 mov edx, [esp+0x254]
    W16(c.edx + c.ecx * 1, uint16_t((c.ebx & 0xFFFF)));  // 002D8FCA mov word ptr [edx+ecx*1], bx
    goto loc_002D9099;  // 002D8FCE jmp 0x002D9099
loc_002D8FD3:
    c.eax = R32(c.ebp - 0x4u);  // 002D8FD3 mov eax, [ebp-0x04]
    c.edx = R32(c.edx + c.eax * 1);  // 002D8FD6 mov edx, [edx+eax*1]
    Push(c, c.edx);  // 002D8FD9 push edx
    c.ecx = c.esp + 0x18u;  // 002D8FDA lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x002D8FE3);  // 002D8FDE call 0x0011EB50
    c.ecx = R32(c.ebp);  // 002D8FE3 mov ecx, [ebp]
    Push(c, c.eax);  // 002D8FE6 push eax
    c.ecx = c.ecx + R32(c.esp + 0x258u);  // 002D8FE7 add ecx, [esp+0x258]
    CallAt(c, 0x0011D600, 0x002D8FF3);  // 002D8FEE call 0x0011D600
    c.ecx = c.esp + 0x14u;  // 002D8FF3 lea ecx, [esp+0x14]
    CallAt(c, 0x0011D640, 0x002D8FFC);  // 002D8FF7 call 0x0011D640
    goto loc_002D9099;  // 002D8FFC jmp 0x002D9099
loc_002D9001:
    c.esi = R32(c.ebp - 0x4u);  // 002D9001 mov esi, [ebp-0x04]
    c.edi = R32(c.ebp);  // 002D9004 mov edi, [ebp]
    c.ecx = R32(c.ebp + 0x4u);  // 002D9007 mov ecx, [ebp+0x04]
    c.esi = c.esi + c.edx;  // 002D900A add esi, edx
    c.edi = c.edi + R32(c.esp + 0x254u);  // 002D900C add edi, [esp+0x254]
    c.edx = c.ecx;  // 002D9013 mov edx, ecx
    c.ecx = c.ecx >> 2u;  // 002D9015 shr ecx, 0x02
    x86_rep_movs(c, kernel::g_base, 4);  // 002D9018 rep movsd
    c.ecx = c.edx;  // 002D901A mov ecx, edx
    c.ecx = c.ecx & 0x3u;  // 002D901C and ecx, 0x03
    x86_rep_movs(c, kernel::g_base, 1);  // 002D901F rep movsb
    goto loc_002D9099;  // 002D9021 jmp 0x002D9099
loc_002D9023:
    c.eax = R32(c.ebp - 0x4u);  // 002D9023 mov eax, [ebp-0x04]
    c.esi = R32(c.edx + c.eax * 1);  // 002D9026 mov esi, [edx+eax*1]
    if (c.esi == c.ebx) goto loc_002D9099;  // 002D902B jz 0x002D9099
    if (uint32_t(R8(c.esi)) == 0x2Au) {  // 002D9030 jnz 0x002D9046
        c.esi = c.esi + 1u;  // 002D9032 inc esi
        Push(c, c.esi);  // 002D9033 push esi
        CallAt(c, 0x001EEB81, 0x002D9039);  // 002D9034 call 0x001EEB81
        c.ecx = R32(c.esp + 0x258u);  // 002D9039 mov ecx, [esp+0x258]
        W16(c.ecx + 0x6u, uint16_t((c.eax & 0xFFFF)));  // 002D9040 mov word ptr [ecx+0x06], ax
        goto loc_002D9096;  // 002D9044 jmp 0x002D9096
    }
    c.edx = R32(c.esi);  // 002D9046 mov edx, [esi]
    c.edi = R32(c.esp + 0x254u);  // 002D9048 mov edi, [esp+0x254]
    SetLow8(c.eax, (c.edx == 0x6F636273u) ? 1u : 0u);  // 002D9055 setz al
    if ((c.eax & 0xFF) != (c.ebx & 0xFF)) goto loc_002D90B8;  // 002D905A jnz 0x002D90B8
    c.eax = c.edi;  // 002D905C mov eax, edi
    CallAt(c, 0x000142A0, 0x002D9063);  // 002D905E call 0x000142A0
    Push(c, c.eax);  // 002D9063 push eax
    c.eax = R32(0x95F6ACu);  // 002D9064 mov eax, [0x0095F6AC]
    c.edx = c.esp + 0x24Cu;  // 002D9069 lea edx, [esp+0x24C]
    Push(c, c.edx);  // 002D9070 push edx
    Push(c, c.eax);  // 002D9071 push eax
    c.eax = c.esi;  // 002D9072 mov eax, esi
    CallAt(c, 0x00241F40, 0x002D9079);  // 002D9074 call 0x00241F40
    c.ecx = R32(c.eax);  // 002D9079 mov ecx, [eax]
    W32(c.edi + 0x258u, c.ecx);  // 002D907B mov [edi+0x258], ecx
    if (R32(c.esi) != 0x6F6D6273u) goto loc_002D9099;  // 002D9087 jnz 0x002D9099
loc_002D9089:
    c.esi = c.esi + 0x7u;  // 002D9089 add esi, 0x07
    Push(c, c.esi);  // 002D908C push esi
    CallAt(c, 0x001EEB81, 0x002D9092);  // 002D908D call 0x001EEB81
    W16(c.edi + 0x6u, uint16_t((c.eax & 0xFFFF)));  // 002D9092 mov word ptr [edi+0x06], ax
loc_002D9096:
    c.esp = c.esp + 0x4u;  // 002D9096 add esp, 0x04
loc_002D9099:
    c.eax = R32(c.esp + 0x10u);  // 002D9099 mov eax, [esp+0x10]
    c.ebp = c.ebp + 0x14u;  // 002D909D add ebp, 0x14
    c.eax = c.eax - 1u;  // 002D90A0 dec eax
    ua = c.eax;
    W32(c.esp + 0x10u, c.eax);  // 002D90A1 mov [esp+0x10], eax
    if (ua != 0) goto loc_002D8F80;  // 002D90A5 jnz 0x002D8F80
    c.edi = Pop(c);  // 002D90AB pop edi
    c.esi = Pop(c);  // 002D90AC pop esi
    c.ebp = Pop(c);  // 002D90AD pop ebp
    c.ebx = Pop(c);  // 002D90AE pop ebx
    c.esp = c.esp + 0x23Cu;  // 002D90AF add esp, 0x23C
    return Ret(c, 0x8);  // 002D90B5 ret 0x08
loc_002D90B8:
    W32(c.edi + 0x2A4u, R32(c.edi + 0x2A4u) | 0x400u);  // 002D90B8 or dword ptr [edi+0x2A4], 0x400
    goto loc_002D9089;  // 002D90C2 jmp 0x002D9089
}

// Scn_AddStaticModel (002D9970): adds a static model to the scene
void Scn_AddStaticModel(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebp);  // 002D9970 push ebp
    c.ebp = c.esp;  // 002D9971 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 002D9973 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x38u;  // 002D9976 sub esp, 0x38
    c.eax = R32(c.ebx + 0x68u);  // 002D9979 mov eax, [ebx+0x68]
    ua = c.eax;
    Push(c, c.esi);  // 002D997E push esi
    Push(c, c.edi);  // 002D997F push edi
    W32(c.ebx + 0xE0u, c.ecx);  // 002D9980 mov [ebx+0xE0], ecx
    if (ua == 0) goto loc_002D9CB9;  // 002D9986 jz 0x002D9CB9
    c.edx = R32(c.eax + 0x4u);  // 002D998C mov edx, [eax+0x04]
    if (c.edx == 0) {  // 002D9991 jnz 0x002D99B1
        c.edx = R32(0x95F6ACu);  // 002D9993 mov edx, [0x0095F6AC]
        c.eax = R32(c.eax);  // 002D9999 mov eax, [eax]
        Push(c, c.ecx);  // 002D999B push ecx
        c.ecx = c.esp + 0x10u;  // 002D999C lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 002D99A0 push ecx
        Push(c, c.edx);  // 002D99A1 push edx
        CallAt(c, 0x00241F40, 0x002D99A7);  // 002D99A2 call 0x00241F40
        c.eax = R32(c.ebx + 0x68u);  // 002D99A7 mov eax, [ebx+0x68]
        c.ecx = R32(c.esp + 0xCu);  // 002D99AA mov ecx, [esp+0x0C]
        W32(c.eax + 0x4u, c.ecx);  // 002D99AE mov [eax+0x04], ecx
    }
    c.edx = R32(c.ebx + 0x68u);  // 002D99B1 mov edx, [ebx+0x68]
    c.eax = R32(c.ebx + 0xE8u);  // 002D99B4 mov eax, [ebx+0xE8]
    ua = c.eax;
    c.edi = R32(c.edx + 0x4u);  // 002D99BC mov edi, [edx+0x04]
    W32(c.ebx + 0x68u, c.edi);  // 002D99BF mov [ebx+0x68], edi
    if (ua == 0) {  // 002D99C2 jnz 0x002D9AE6
        LoadSS(c, 0, R32(0x82EED0u));  // 002D99C8 movss xmm0, dword ptr [0x0082EED0]
        W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 002D99D0 movss [esp+0x1C], xmm0
        W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 002D99D6 movss [esp+0x18], xmm0
        W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 002D99DC movss [esp+0x14], xmm0
        W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 002D99E2 movss [esp+0x10], xmm0
        { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002D99E8 movaps xmm0, [esp+0x10]
        { uint32_t ea = (uint32_t)(c.esp + 0x20u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 002D99ED movaps [esp+0x20], xmm0
        LoadSS(c, 0, R32(0x83EF2Cu));  // 002D99F2 movss xmm0, dword ptr [0x0083EF2C]
        c.eax = c.esp + 0x20u;  // 002D99FA lea eax, [esp+0x20]
        W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 002D99FE movss [esp+0x1C], xmm0
        W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 002D9A04 movss [esp+0x18], xmm0
        W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 002D9A0A movss [esp+0x14], xmm0
        W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 002D9A10 movss [esp+0x10], xmm0
        { uint32_t ea = (uint32_t)(c.esp + 0x10u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002D9A16 movaps xmm0, [esp+0x10]
        Push(c, c.eax);  // 002D9A1B push eax
        c.esi = c.ebx + 0x6Cu;  // 002D9A1C lea esi, [ebx+0x6C]
        { uint32_t ea = (uint32_t)(c.esp + 0x34u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 002D9A1F movaps [esp+0x34], xmm0
        CallAt(c, 0x0023C400, 0x002D9A29);  // 002D9A24 call 0x0023C400
        LoadSS(c, 1, R32(c.ebx + 0x98u));  // 002D9A29 movss xmm1, dword ptr [ebx+0x98]
        LoadSS(c, 0, R32(c.ebx + 0x90u));  // 002D9A31 movss xmm0, dword ptr [ebx+0x90]
        c.ecx = R32(0x95E608u);  // 002D9A39 mov ecx, [0x0095E608]
        c.edx = R32(0x95F6B8u);  // 002D9A3F mov edx, [0x0095F6B8]
        W32(c.esp + 0x1Cu, c.xmm[1].u[0]);  // 002D9A45 movss [esp+0x1C], xmm1
        LoadSS(c, 1, R32(c.ebx + 0x94u));  // 002D9A4B movss xmm1, dword ptr [ebx+0x94]
        W32(c.esp + 0x18u, c.xmm[1].u[0]);  // 002D9A53 movss [esp+0x18], xmm1
        { uint32_t ea = (uint32_t)(c.esp + 0x24u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 002D9A59 movaps xmm1, [esp+0x24]
        W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 002D9A5E movss [esp+0x20], xmm0
        W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 002D9A64 movss [esp+0x14], xmm0
        { uint32_t ea = (uint32_t)(c.esp + 0x14u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002D9A6A movaps xmm0, [esp+0x14]
        AddPS(c.xmm[1], c.xmm[0]);  // 002D9A6F addps xmm1, xmm0
        LoadSS(c, 0, R32(c.ebx + 0x90u));  // 002D9A72 movss xmm0, dword ptr [ebx+0x90]
        { uint32_t ea = (uint32_t)(c.esp + 0x24u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 002D9A7A movaps [esp+0x24], xmm1
        LoadSS(c, 1, R32(c.ebx + 0x98u));  // 002D9A7F movss xmm1, dword ptr [ebx+0x98]
        W32(c.esp + 0x1Cu, c.xmm[1].u[0]);  // 002D9A87 movss [esp+0x1C], xmm1
        LoadSS(c, 1, R32(c.ebx + 0x94u));  // 002D9A8D movss xmm1, dword ptr [ebx+0x94]
        W32(c.esp + 0x18u, c.xmm[1].u[0]);  // 002D9A95 movss [esp+0x18], xmm1
        { uint32_t ea = (uint32_t)(c.esp + 0x34u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 002D9A9B movaps xmm1, [esp+0x34]
        W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 002D9AA0 movss [esp+0x20], xmm0
        W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 002D9AA6 movss [esp+0x14], xmm0
        { uint32_t ea = (uint32_t)(c.esp + 0x14u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002D9AAC movaps xmm0, [esp+0x14]
        AddPS(c.xmm[1], c.xmm[0]);  // 002D9AB1 addps xmm1, xmm0
        { uint32_t ea = (uint32_t)(c.esp + 0x34u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 002D9AB4 movaps [esp+0x34], xmm1
        W32(c.ecx + 0x100u, c.edx);  // 002D9AB9 mov [ecx+0x100], edx
        c.ecx = R32(0x95E608u);  // 002D9ABF mov ecx, [0x0095E608]
        c.eax = R32(c.ecx + 0x100u);  // 002D9AC5 mov eax, [ecx+0x100]
        c.edx = c.esp + 0x34u;  // 002D9ACB lea edx, [esp+0x34]
        Push(c, c.edx);  // 002D9ACF push edx
        c.edx = c.esp + 0x28u;  // 002D9AD0 lea edx, [esp+0x28]
        Push(c, c.edx);  // 002D9AD4 push edx
        c.eax = c.eax + 0x8u;  // 002D9AD5 add eax, 0x08
        c.eax = R32(c.eax + 0x4u);  // 002D9AD8 mov eax, [eax+0x04]
        Push(c, c.ebx);  // 002D9ADB push ebx
        Push(c, c.eax);  // 002D9ADC push eax
        Push(c, c.ecx);  // 002D9ADD push ecx
        CallAt(c, 0x0023D690, 0x002D9AE3);  // 002D9ADE call 0x0023D690
        c.esp = c.esp + 0x18u;  // 002D9AE3 add esp, 0x18
    }
    c.edi = R32(c.ebx + 0x68u);  // 002D9AE6 mov edi, [ebx+0x68]
    c.esi = R32(c.edi + 0x24u);  // 002D9AE9 mov esi, [edi+0x24]
    c.eax = c.edi + 0x24u;  // 002D9AEC lea eax, [edi+0x24]
    c.edx = 0u;  // 002D9AEF xor edx, edx
    if (c.esi != 0) goto loc_002D9B00;  // 002D9AF3 jnz 0x002D9B00
    c.ecx = c.eax;  // 002D9AF5 mov ecx, eax
loc_002D9AF7:
    c.ecx = c.ecx + 0x4u;  // 002D9AF7 add ecx, 0x04
    c.edx = c.edx + 1u;  // 002D9AFA inc edx
    if (R32(c.ecx) == 0x0u) goto loc_002D9AF7;  // 002D9AFE jz 0x002D9AF7
loc_002D9B00:
    c.ecx = R32(c.edi + c.edx * 4 + 0x24u);  // 002D9B00 mov ecx, [edi+edx*4+0x24]
    c.edx = R32(c.ecx + 0x8u);  // 002D9B04 mov edx, [ecx+0x08]
    if (c.edx == 0) goto loc_002D9B28;  // 002D9B09 jz 0x002D9B28
    c.ecx = 0u;  // 002D9B0B xor ecx, ecx
    if (c.esi != 0) goto loc_002D9B1C;  // 002D9B0F jnz 0x002D9B1C
loc_002D9B11:
    c.edx = R32(c.eax + 0x4u);  // 002D9B11 mov edx, [eax+0x04]
    c.eax = c.eax + 0x4u;  // 002D9B14 add eax, 0x04
    c.ecx = c.ecx + 1u;  // 002D9B17 inc ecx
    if (c.edx == 0) goto loc_002D9B11;  // 002D9B1A jz 0x002D9B11
loc_002D9B1C:
    c.edx = R32(c.edi + c.ecx * 4 + 0x24u);  // 002D9B1C mov edx, [edi+ecx*4+0x24]
    c.eax = R32(c.edx + 0x8u);  // 002D9B20 mov eax, [edx+0x08]
    c.esi = R32(c.eax + 0x10u);  // 002D9B23 mov esi, [eax+0x10]
    goto loc_002D9B2A;  // 002D9B26 jmp 0x002D9B2A
loc_002D9B28:
    c.esi = 0u;  // 002D9B28 xor esi, esi
loc_002D9B2A:
    SetLow8(c.ecx, uint32_t(R8(0x98DBD0u)));  // 002D9B2A mov cl, byte ptr [0x0098DBD0]
    c.eax = 0x1u;  // 002D9B30 mov eax, 0x01
    if (((c.eax & 0xFF) & (c.ecx & 0xFF)) == 0) {  // 002D9B37 jnz 0x002D9B5A
        c.ecx = R32(0x98DBD0u);  // 002D9B39 mov ecx, [0x0098DBD0]
        Push(c, 0x1B920u);  // 002D9B3F push 0x1B920
        Push(c, 0x40u);  // 002D9B44 push 0x40
        Push(c, 0x40u);  // 002D9B46 push 0x40
        c.ecx = c.ecx | c.eax;  // 002D9B48 or ecx, eax
        Push(c, 0x98CBD0u);  // 002D9B4A push 0x98CBD0
        W32(0x98DBD0u, c.ecx);  // 002D9B4F mov [0x0098DBD0], ecx
        CallAt(c, 0x00011240, 0x002D9B5A);  // 002D9B55 call 0x00011240
    }
    if (int32_t(c.esi) > int32_t(0x40u)) goto loc_002D9CB9;  // 002D9B5D jnle 0x002D9CB9
    c.esi = R32(c.ebx + 0x68u);  // 002D9B63 mov esi, [ebx+0x68]
    Push(c, 0x98CBD0u);  // 002D9B66 push 0x98CBD0
    Push(c, c.esi);  // 002D9B6B push esi
    CallAt(c, 0x00241FF0, 0x002D9B71);  // 002D9B6C call 0x00241FF0
    Push(c, 0x98CBD0u);  // 002D9B71 push 0x98CBD0
    c.ecx = c.esp + 0x2Cu;  // 002D9B76 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 002D9B7A push ecx
    c.edx = c.esp + 0x20u;  // 002D9B7B lea edx, [esp+0x20]
    Push(c, c.edx);  // 002D9B7F push edx
    c.ecx = c.ebx + 0x6Cu;  // 002D9B80 lea ecx, [ebx+0x6C]
    Push(c, c.esi);  // 002D9B83 push esi
    CallAt(c, 0x00240F70, 0x002D9B89);  // 002D9B84 call 0x00240F70
    c.esp = c.esp + 0x18u;  // 002D9B89 add esp, 0x18
    if (c.eax == 0) goto loc_002D9CB9;  // 002D9B8E jz 0x002D9CB9
    LoadSS(c, 0, R32(c.ebx + 0x9Cu));  // 002D9B94 movss xmm0, dword ptr [ebx+0x9C]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x10u));  // 002D9B9C mulss xmm0, [esp+0x10]
    W32(c.ebx + 0xA0u, c.xmm[0].u[0]);  // 002D9BA2 movss [ebx+0xA0], xmm0
    LoadSS(c, 0, R32(c.ebx + 0x9Cu));  // 002D9BAA movss xmm0, dword ptr [ebx+0x9C]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x14u));  // 002D9BB2 mulss xmm0, [esp+0x14]
    W32(c.ebx + 0xA4u, c.xmm[0].u[0]);  // 002D9BB8 movss [ebx+0xA4], xmm0
    LoadSS(c, 0, R32(c.ebx + 0x9Cu));  // 002D9BC0 movss xmm0, dword ptr [ebx+0x9C]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x18u));  // 002D9BC8 mulss xmm0, [esp+0x18]
    W32(c.ebx + 0xA8u, c.xmm[0].u[0]);  // 002D9BCE movss [ebx+0xA8], xmm0
    LoadSS(c, 0, R32(c.ebx + 0x9Cu));  // 002D9BD6 movss xmm0, dword ptr [ebx+0x9C]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x20u));  // 002D9BDE mulss xmm0, [esp+0x20]
    W32(c.ebx + 0xACu, c.xmm[0].u[0]);  // 002D9BE4 movss [ebx+0xAC], xmm0
    LoadSS(c, 0, R32(c.ebx + 0x9Cu));  // 002D9BEC movss xmm0, dword ptr [ebx+0x9C]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x24u));  // 002D9BF4 mulss xmm0, [esp+0x24]
    W32(c.ebx + 0xB0u, c.xmm[0].u[0]);  // 002D9BFA movss [ebx+0xB0], xmm0
    LoadSS(c, 0, R32(c.ebx + 0x9Cu));  // 002D9C02 movss xmm0, dword ptr [ebx+0x9C]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x28u));  // 002D9C0A mulss xmm0, [esp+0x28]
    W32(c.ebx + 0xB4u, c.xmm[0].u[0]);  // 002D9C10 movss [ebx+0xB4], xmm0
    LoadSS(c, 0, R32(c.ebx + 0x90u));  // 002D9C18 movss xmm0, dword ptr [ebx+0x90]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.ebx + 0xA0u));  // 002D9C20 addss xmm0, [ebx+0xA0]
    W32(c.ebx + 0xA0u, c.xmm[0].u[0]);  // 002D9C28 movss [ebx+0xA0], xmm0
    LoadSS(c, 0, R32(c.ebx + 0x94u));  // 002D9C30 movss xmm0, dword ptr [ebx+0x94]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.ebx + 0xA4u));  // 002D9C38 addss xmm0, [ebx+0xA4]
    W32(c.ebx + 0xA4u, c.xmm[0].u[0]);  // 002D9C40 movss [ebx+0xA4], xmm0
    LoadSS(c, 0, R32(c.ebx + 0xA8u));  // 002D9C48 movss xmm0, dword ptr [ebx+0xA8]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.ebx + 0x98u));  // 002D9C50 addss xmm0, [ebx+0x98]
    W32(c.ebx + 0xA8u, c.xmm[0].u[0]);  // 002D9C58 movss [ebx+0xA8], xmm0
    LoadSS(c, 0, R32(c.ebx + 0x90u));  // 002D9C60 movss xmm0, dword ptr [ebx+0x90]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.ebx + 0xACu));  // 002D9C68 addss xmm0, [ebx+0xAC]
    W32(c.ebx + 0xACu, c.xmm[0].u[0]);  // 002D9C70 movss [ebx+0xAC], xmm0
    LoadSS(c, 0, R32(c.ebx + 0x94u));  // 002D9C78 movss xmm0, dword ptr [ebx+0x94]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.ebx + 0xB0u));  // 002D9C80 addss xmm0, [ebx+0xB0]
    W32(c.ebx + 0xB0u, c.xmm[0].u[0]);  // 002D9C88 movss [ebx+0xB0], xmm0
    LoadSS(c, 0, R32(c.ebx + 0xB4u));  // 002D9C90 movss xmm0, dword ptr [ebx+0xB4]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.ebx + 0x98u));  // 002D9C98 addss xmm0, [ebx+0x98]
    W32(c.ebx + 0xB4u, c.xmm[0].u[0]);  // 002D9CA0 movss [ebx+0xB4], xmm0
    c.eax = R32(c.ebx + 0x68u);  // 002D9CA8 mov eax, [ebx+0x68]
    c.ecx = R32(c.eax + 0x40u);  // 002D9CAB mov ecx, [eax+0x40]
    if (c.ecx == 0) goto loc_002D9CB9;  // 002D9CB0 jz 0x002D9CB9
    c.ecx = c.ebx;  // 002D9CB2 mov ecx, ebx
    CallAt(c, 0x002BA910, 0x002D9CB9);  // 002D9CB4 call 0x002BA910
loc_002D9CB9:
    c.edi = Pop(c);  // 002D9CB9 pop edi
    c.esi = Pop(c);  // 002D9CBA pop esi
    c.esp = c.ebp;  // 002D9CBB mov esp, ebp
    c.ebp = Pop(c);  // 002D9CBD pop ebp
    return Ret(c);  // 002D9CBE ret
}
}  // namespace decomp

DECOMP_FUNC(0023C4E0) { decomp::R_Register(ctx); }
DECOMP_FUNC(00297B90) { decomp::FS_FilesAreEqual(ctx); }
DECOMP_FUNC(0029EA80) { decomp::FS_ListFilteredFiles(ctx); }
DECOMP_FUNC(002A1C50) { decomp::FS_Startup(ctx); }
DECOMP_FUNC(002D8A90) { decomp::G_ApplySpawnFields(ctx); }
DECOMP_FUNC(002D9970) { decomp::Scn_AddStaticModel(ctx); }

// ---- a1 round 14 ----
// Agent 1, round 14: small functions of this module, drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes and
// return addresses as the game. Named by Ghidra where it names them, else from what the code does.
namespace decomp {
namespace {
using namespace regs;

// HashMap_CopyFrom (0017E460): a hash map copied from another (the argument): its bucket vector sized like the other's (resize), its traits copied, the other's list of entries copied in (list copy), then each bucket pointed at this map's node in the place of the other's bucket node, walking both lists in step
void HashMap_CopyFrom(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebp);  // 0017E460 push ebp
    c.ebp = c.esp;  // 0017E461 mov ebp, esp
    Push(c, 0xFFFFFFFFu);  // 0017E463 push 0xFFFFFFFF
    Push(c, 0x36F660u);  // 0017E465 push 0x36F660
    c.eax = R32(c.fs_base);  // 0017E46A mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0017E470 push eax
    W32(c.fs_base, c.esp);  // 0017E471 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 0017E478 sub esp, 0x08
    Push(c, c.ebx);  // 0017E47B push ebx
    Push(c, c.esi);  // 0017E47C push esi
    Push(c, c.edi);  // 0017E47D push edi
    c.edi = R32(c.ebp + 0x8u);  // 0017E47E mov edi, [ebp+0x08]
    c.esi = c.ecx;  // 0017E481 mov esi, ecx
    c.ecx = R32(c.edi + 0x14u);  // 0017E483 mov ecx, [edi+0x14]
    ua = c.ecx;
    c.edx = R32(c.esi + 0x8u);  // 0017E488 mov edx, [esi+0x08]
    W32(c.ebp - 0x10u, c.esp);  // 0017E48B mov [ebp-0x10], esp
    W32(c.ebp - 0x14u, c.esi);  // 0017E48E mov [ebp-0x14], esi
    if (ua == 0) {  // 0017E491 jnz 0x0017E497
        c.eax = 0u;  // 0017E493 xor eax, eax
        goto loc_0017E49F;  // 0017E495 jmp 0x0017E49F
    }
    c.eax = R32(c.edi + 0x18u);  // 0017E497 mov eax, [edi+0x18]
    c.eax = c.eax - c.ecx;  // 0017E49A sub eax, ecx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 0017E49C sar eax, 0x02
loc_0017E49F:
    Push(c, c.edx);  // 0017E49F push edx
    c.ecx = c.esi + 0x10u;  // 0017E4A0 lea ecx, [esi+0x10]
    Push(c, c.eax);  // 0017E4A3 push eax
    CallAt(c, 0x0017DDD0, 0x0017E4A9);  // 0017E4A4 call 0x0017DDD0
    c.eax = R32(c.edi + 0x20u);  // 0017E4A9 mov eax, [edi+0x20]
    W32(c.esi + 0x20u, c.eax);  // 0017E4AC mov [esi+0x20], eax
    c.ecx = R32(c.edi + 0x24u);  // 0017E4AF mov ecx, [edi+0x24]
    W32(c.esi + 0x24u, c.ecx);  // 0017E4B2 mov [esi+0x24], ecx
    c.ebx = c.esi + 0x4u;  // 0017E4B5 lea ebx, [esi+0x04]
    c.ecx = c.ebx;  // 0017E4B8 mov ecx, ebx
    CallAt(c, 0x0045F3A0, 0x0017E4BF);  // 0017E4BA call 0x0045F3A0
    c.eax = R32(c.edi + 0x8u);  // 0017E4BF mov eax, [edi+0x08]
    c.edx = R32(c.ebp + 0x8u);  // 0017E4C2 mov edx, [ebp+0x08]
    c.ecx = R32(c.eax);  // 0017E4C5 mov ecx, [eax]
    Push(c, c.edx);  // 0017E4C7 push edx
    Push(c, c.eax);  // 0017E4C8 push eax
    c.eax = R32(c.esi + 0x8u);  // 0017E4C9 mov eax, [esi+0x08]
    Push(c, c.ecx);  // 0017E4CC push ecx
    Push(c, c.eax);  // 0017E4CD push eax
    c.ecx = c.ebx;  // 0017E4CE mov ecx, ebx
    W32(c.ebp - 0x4u, 0x0u);  // 0017E4D0 mov dword ptr [ebp-0x04], 0x00
    CallAt(c, 0x0017E210, 0x0017E4DC);  // 0017E4D7 call 0x0017E210
    SetLow8(c.eax, uint32_t(R8(c.edi)));  // 0017E4DC mov al, byte ptr [edi]
    c.ecx = R32(c.esi + 0x8u);  // 0017E4DE mov ecx, [esi+0x08]
    W8(c.esi, uint8_t((c.eax & 0xFF)));  // 0017E4E1 mov byte ptr [esi], al
    c.edx = R32(c.ecx);  // 0017E4E3 mov edx, [ecx]
    c.eax = R32(c.edi + 0x8u);  // 0017E4E5 mov eax, [edi+0x08]
    c.ebx = R32(c.eax);  // 0017E4E8 mov ebx, [eax]
    W32(c.ebp + 0x8u, c.edx);  // 0017E4EA mov [ebp+0x08], edx
    c.edx = 0u;  // 0017E4ED xor edx, edx
loc_0017E4F0:
    c.ecx = R32(c.esi + 0x14u);  // 0017E4F0 mov ecx, [esi+0x14]
    if (c.ecx == 0) goto loc_0017E55A;  // 0017E4F5 jz 0x0017E55A
    c.eax = R32(c.esi + 0x18u);  // 0017E4F7 mov eax, [esi+0x18]
    c.eax = c.eax - c.ecx;  // 0017E4FA sub eax, ecx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 0017E4FC sar eax, 0x02
    if (c.edx >= c.eax) goto loc_0017E55A;  // 0017E501 jnb 0x0017E55A
    c.eax = R32(c.edi + 0x14u);  // 0017E503 mov eax, [edi+0x14]
    c.ecx = c.edx * 4;  // 0017E506 lea ecx, [edx*4]
    c.eax = c.eax + c.ecx;  // 0017E50D add eax, ecx
    if (c.ebx == R32(c.eax)) {  // 0017E511 jnz 0x0017E520
        c.eax = R32(c.esi + 0x14u);  // 0017E513 mov eax, [esi+0x14]
        c.eax = c.eax + c.ecx;  // 0017E516 add eax, ecx
        c.ecx = R32(c.ebp + 0x8u);  // 0017E518 mov ecx, [ebp+0x08]
        W32(c.eax, c.ecx);  // 0017E51B mov [eax], ecx
        c.edx = c.edx + 1u;  // 0017E51D inc edx
        goto loc_0017E4F0;  // 0017E51E jmp 0x0017E4F0
    }
    c.eax = R32(c.ebp + 0x8u);  // 0017E520 mov eax, [ebp+0x08]
    c.ecx = R32(c.eax);  // 0017E523 mov ecx, [eax]
    c.ebx = R32(c.ebx);  // 0017E525 mov ebx, [ebx]
    W32(c.ebp + 0x8u, c.ecx);  // 0017E527 mov [ebp+0x08], ecx
    goto loc_0017E4F0;  // 0017E52A jmp 0x0017E4F0
loc_0017E55A:
    c.ecx = R32(c.ebp - 0xCu);  // 0017E55A mov ecx, [ebp-0x0C]
    c.edi = Pop(c);  // 0017E55D pop edi
    c.esi = Pop(c);  // 0017E55E pop esi
    W32(c.fs_base, c.ecx);  // 0017E55F mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0017E566 pop ebx
    c.esp = c.ebp;  // 0017E567 mov esp, ebp
    c.ebp = Pop(c);  // 0017E569 pop ebp
    return Ret(c, 0x4);  // 0017E56A ret 0x04
}

// HashMap_CopyFrom_2 (0017E570): a hash map copied from another (the argument): its bucket vector sized like the other's (resize), its traits copied, the other's list of entries copied in (list copy), then each bucket pointed at this map's node in the place of the other's bucket node, walking both lists in step
void HashMap_CopyFrom_2(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebp);  // 0017E570 push ebp
    c.ebp = c.esp;  // 0017E571 mov ebp, esp
    Push(c, 0xFFFFFFFFu);  // 0017E573 push 0xFFFFFFFF
    Push(c, 0x36F670u);  // 0017E575 push 0x36F670
    c.eax = R32(c.fs_base);  // 0017E57A mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0017E580 push eax
    W32(c.fs_base, c.esp);  // 0017E581 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 0017E588 sub esp, 0x08
    Push(c, c.ebx);  // 0017E58B push ebx
    Push(c, c.esi);  // 0017E58C push esi
    Push(c, c.edi);  // 0017E58D push edi
    c.edi = R32(c.ebp + 0x8u);  // 0017E58E mov edi, [ebp+0x08]
    c.esi = c.ecx;  // 0017E591 mov esi, ecx
    c.ecx = R32(c.edi + 0x14u);  // 0017E593 mov ecx, [edi+0x14]
    ua = c.ecx;
    c.edx = R32(c.esi + 0x8u);  // 0017E598 mov edx, [esi+0x08]
    W32(c.ebp - 0x10u, c.esp);  // 0017E59B mov [ebp-0x10], esp
    W32(c.ebp - 0x14u, c.esi);  // 0017E59E mov [ebp-0x14], esi
    if (ua == 0) {  // 0017E5A1 jnz 0x0017E5A7
        c.eax = 0u;  // 0017E5A3 xor eax, eax
        goto loc_0017E5AF;  // 0017E5A5 jmp 0x0017E5AF
    }
    c.eax = R32(c.edi + 0x18u);  // 0017E5A7 mov eax, [edi+0x18]
    c.eax = c.eax - c.ecx;  // 0017E5AA sub eax, ecx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 0017E5AC sar eax, 0x02
loc_0017E5AF:
    Push(c, c.edx);  // 0017E5AF push edx
    c.ecx = c.esi + 0x10u;  // 0017E5B0 lea ecx, [esi+0x10]
    Push(c, c.eax);  // 0017E5B3 push eax
    CallAt(c, 0x0078C630, 0x0017E5B9);  // 0017E5B4 call 0x0078C630
    c.eax = R32(c.edi + 0x20u);  // 0017E5B9 mov eax, [edi+0x20]
    W32(c.esi + 0x20u, c.eax);  // 0017E5BC mov [esi+0x20], eax
    c.ecx = R32(c.edi + 0x24u);  // 0017E5BF mov ecx, [edi+0x24]
    W32(c.esi + 0x24u, c.ecx);  // 0017E5C2 mov [esi+0x24], ecx
    c.ebx = c.esi + 0x4u;  // 0017E5C5 lea ebx, [esi+0x04]
    c.ecx = c.ebx;  // 0017E5C8 mov ecx, ebx
    CallAt(c, 0x0045CA00, 0x0017E5CF);  // 0017E5CA call 0x0045CA00
    c.eax = R32(c.edi + 0x8u);  // 0017E5CF mov eax, [edi+0x08]
    c.edx = R32(c.ebp + 0x8u);  // 0017E5D2 mov edx, [ebp+0x08]
    c.ecx = R32(c.eax);  // 0017E5D5 mov ecx, [eax]
    Push(c, c.edx);  // 0017E5D7 push edx
    Push(c, c.eax);  // 0017E5D8 push eax
    c.eax = R32(c.esi + 0x8u);  // 0017E5D9 mov eax, [esi+0x08]
    Push(c, c.ecx);  // 0017E5DC push ecx
    Push(c, c.eax);  // 0017E5DD push eax
    c.ecx = c.ebx;  // 0017E5DE mov ecx, ebx
    W32(c.ebp - 0x4u, 0x0u);  // 0017E5E0 mov dword ptr [ebp-0x04], 0x00
    CallAt(c, 0x0017E2C0, 0x0017E5EC);  // 0017E5E7 call 0x0017E2C0
    SetLow8(c.eax, uint32_t(R8(c.edi)));  // 0017E5EC mov al, byte ptr [edi]
    c.ecx = R32(c.esi + 0x8u);  // 0017E5EE mov ecx, [esi+0x08]
    W8(c.esi, uint8_t((c.eax & 0xFF)));  // 0017E5F1 mov byte ptr [esi], al
    c.edx = R32(c.ecx);  // 0017E5F3 mov edx, [ecx]
    c.eax = R32(c.edi + 0x8u);  // 0017E5F5 mov eax, [edi+0x08]
    c.ebx = R32(c.eax);  // 0017E5F8 mov ebx, [eax]
    W32(c.ebp + 0x8u, c.edx);  // 0017E5FA mov [ebp+0x08], edx
    c.edx = 0u;  // 0017E5FD xor edx, edx
loc_0017E600:
    c.ecx = R32(c.esi + 0x14u);  // 0017E600 mov ecx, [esi+0x14]
    if (c.ecx == 0) goto loc_0017E66A;  // 0017E605 jz 0x0017E66A
    c.eax = R32(c.esi + 0x18u);  // 0017E607 mov eax, [esi+0x18]
    c.eax = c.eax - c.ecx;  // 0017E60A sub eax, ecx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 0017E60C sar eax, 0x02
    if (c.edx >= c.eax) goto loc_0017E66A;  // 0017E611 jnb 0x0017E66A
    c.eax = R32(c.edi + 0x14u);  // 0017E613 mov eax, [edi+0x14]
    c.ecx = c.edx * 4;  // 0017E616 lea ecx, [edx*4]
    c.eax = c.eax + c.ecx;  // 0017E61D add eax, ecx
    if (c.ebx == R32(c.eax)) {  // 0017E621 jnz 0x0017E630
        c.eax = R32(c.esi + 0x14u);  // 0017E623 mov eax, [esi+0x14]
        c.eax = c.eax + c.ecx;  // 0017E626 add eax, ecx
        c.ecx = R32(c.ebp + 0x8u);  // 0017E628 mov ecx, [ebp+0x08]
        W32(c.eax, c.ecx);  // 0017E62B mov [eax], ecx
        c.edx = c.edx + 1u;  // 0017E62D inc edx
        goto loc_0017E600;  // 0017E62E jmp 0x0017E600
    }
    c.eax = R32(c.ebp + 0x8u);  // 0017E630 mov eax, [ebp+0x08]
    c.ecx = R32(c.eax);  // 0017E633 mov ecx, [eax]
    c.ebx = R32(c.ebx);  // 0017E635 mov ebx, [ebx]
    W32(c.ebp + 0x8u, c.ecx);  // 0017E637 mov [ebp+0x08], ecx
    goto loc_0017E600;  // 0017E63A jmp 0x0017E600
loc_0017E66A:
    c.ecx = R32(c.ebp - 0xCu);  // 0017E66A mov ecx, [ebp-0x0C]
    c.edi = Pop(c);  // 0017E66D pop edi
    c.esi = Pop(c);  // 0017E66E pop esi
    W32(c.fs_base, c.ecx);  // 0017E66F mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0017E676 pop ebx
    c.esp = c.ebp;  // 0017E677 mov esp, ebp
    c.ebp = Pop(c);  // 0017E679 pop ebp
    return Ret(c, 0x4);  // 0017E67A ret 0x04
}

// HashMap_CopyFrom_3 (0017F750): a hash map copied from another (the argument): its bucket vector sized like the other's (resize), its traits copied, the other's list of entries copied in (list copy), then each bucket pointed at this map's node in the place of the other's bucket node, walking both lists in step
void HashMap_CopyFrom_3(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebp);  // 0017F750 push ebp
    c.ebp = c.esp;  // 0017F751 mov ebp, esp
    Push(c, 0xFFFFFFFFu);  // 0017F753 push 0xFFFFFFFF
    Push(c, 0x36F7D0u);  // 0017F755 push 0x36F7D0
    c.eax = R32(c.fs_base);  // 0017F75A mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0017F760 push eax
    W32(c.fs_base, c.esp);  // 0017F761 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 0017F768 sub esp, 0x08
    Push(c, c.ebx);  // 0017F76B push ebx
    Push(c, c.esi);  // 0017F76C push esi
    Push(c, c.edi);  // 0017F76D push edi
    c.edi = R32(c.ebp + 0x8u);  // 0017F76E mov edi, [ebp+0x08]
    c.esi = c.ecx;  // 0017F771 mov esi, ecx
    c.ecx = R32(c.edi + 0x14u);  // 0017F773 mov ecx, [edi+0x14]
    ua = c.ecx;
    c.edx = R32(c.esi + 0x8u);  // 0017F778 mov edx, [esi+0x08]
    W32(c.ebp - 0x10u, c.esp);  // 0017F77B mov [ebp-0x10], esp
    W32(c.ebp - 0x14u, c.esi);  // 0017F77E mov [ebp-0x14], esi
    if (ua == 0) {  // 0017F781 jnz 0x0017F787
        c.eax = 0u;  // 0017F783 xor eax, eax
        goto loc_0017F78F;  // 0017F785 jmp 0x0017F78F
    }
    c.eax = R32(c.edi + 0x18u);  // 0017F787 mov eax, [edi+0x18]
    c.eax = c.eax - c.ecx;  // 0017F78A sub eax, ecx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 0017F78C sar eax, 0x02
loc_0017F78F:
    Push(c, c.edx);  // 0017F78F push edx
    c.ecx = c.esi + 0x10u;  // 0017F790 lea ecx, [esi+0x10]
    Push(c, c.eax);  // 0017F793 push eax
    CallAt(c, 0x0017E370, 0x0017F799);  // 0017F794 call 0x0017E370
    c.eax = R32(c.edi + 0x20u);  // 0017F799 mov eax, [edi+0x20]
    W32(c.esi + 0x20u, c.eax);  // 0017F79C mov [esi+0x20], eax
    c.ecx = R32(c.edi + 0x24u);  // 0017F79F mov ecx, [edi+0x24]
    W32(c.esi + 0x24u, c.ecx);  // 0017F7A2 mov [esi+0x24], ecx
    c.ebx = c.esi + 0x4u;  // 0017F7A5 lea ebx, [esi+0x04]
    c.ecx = c.ebx;  // 0017F7A8 mov ecx, ebx
    CallAt(c, 0x00461490, 0x0017F7AF);  // 0017F7AA call 0x00461490
    c.eax = R32(c.edi + 0x8u);  // 0017F7AF mov eax, [edi+0x08]
    c.edx = R32(c.ebp + 0x8u);  // 0017F7B2 mov edx, [ebp+0x08]
    c.ecx = R32(c.eax);  // 0017F7B5 mov ecx, [eax]
    Push(c, c.edx);  // 0017F7B7 push edx
    Push(c, c.eax);  // 0017F7B8 push eax
    c.eax = R32(c.esi + 0x8u);  // 0017F7B9 mov eax, [esi+0x08]
    Push(c, c.ecx);  // 0017F7BC push ecx
    Push(c, c.eax);  // 0017F7BD push eax
    c.ecx = c.ebx;  // 0017F7BE mov ecx, ebx
    W32(c.ebp - 0x4u, 0x0u);  // 0017F7C0 mov dword ptr [ebp-0x04], 0x00
    CallAt(c, 0x0017F4E0, 0x0017F7CC);  // 0017F7C7 call 0x0017F4E0
    SetLow8(c.eax, uint32_t(R8(c.edi)));  // 0017F7CC mov al, byte ptr [edi]
    c.ecx = R32(c.esi + 0x8u);  // 0017F7CE mov ecx, [esi+0x08]
    W8(c.esi, uint8_t((c.eax & 0xFF)));  // 0017F7D1 mov byte ptr [esi], al
    c.edx = R32(c.ecx);  // 0017F7D3 mov edx, [ecx]
    c.eax = R32(c.edi + 0x8u);  // 0017F7D5 mov eax, [edi+0x08]
    c.ebx = R32(c.eax);  // 0017F7D8 mov ebx, [eax]
    W32(c.ebp + 0x8u, c.edx);  // 0017F7DA mov [ebp+0x08], edx
    c.edx = 0u;  // 0017F7DD xor edx, edx
loc_0017F7E0:
    c.ecx = R32(c.esi + 0x14u);  // 0017F7E0 mov ecx, [esi+0x14]
    if (c.ecx == 0) goto loc_0017F84A;  // 0017F7E5 jz 0x0017F84A
    c.eax = R32(c.esi + 0x18u);  // 0017F7E7 mov eax, [esi+0x18]
    c.eax = c.eax - c.ecx;  // 0017F7EA sub eax, ecx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 0017F7EC sar eax, 0x02
    if (c.edx >= c.eax) goto loc_0017F84A;  // 0017F7F1 jnb 0x0017F84A
    c.eax = R32(c.edi + 0x14u);  // 0017F7F3 mov eax, [edi+0x14]
    c.ecx = c.edx * 4;  // 0017F7F6 lea ecx, [edx*4]
    c.eax = c.eax + c.ecx;  // 0017F7FD add eax, ecx
    if (c.ebx == R32(c.eax)) {  // 0017F801 jnz 0x0017F810
        c.eax = R32(c.esi + 0x14u);  // 0017F803 mov eax, [esi+0x14]
        c.eax = c.eax + c.ecx;  // 0017F806 add eax, ecx
        c.ecx = R32(c.ebp + 0x8u);  // 0017F808 mov ecx, [ebp+0x08]
        W32(c.eax, c.ecx);  // 0017F80B mov [eax], ecx
        c.edx = c.edx + 1u;  // 0017F80D inc edx
        goto loc_0017F7E0;  // 0017F80E jmp 0x0017F7E0
    }
    c.eax = R32(c.ebp + 0x8u);  // 0017F810 mov eax, [ebp+0x08]
    c.ecx = R32(c.eax);  // 0017F813 mov ecx, [eax]
    c.ebx = R32(c.ebx);  // 0017F815 mov ebx, [ebx]
    W32(c.ebp + 0x8u, c.ecx);  // 0017F817 mov [ebp+0x08], ecx
    goto loc_0017F7E0;  // 0017F81A jmp 0x0017F7E0
loc_0017F84A:
    c.ecx = R32(c.ebp - 0xCu);  // 0017F84A mov ecx, [ebp-0x0C]
    c.edi = Pop(c);  // 0017F84D pop edi
    c.esi = Pop(c);  // 0017F84E pop esi
    W32(c.fs_base, c.ecx);  // 0017F84F mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0017F856 pop ebx
    c.esp = c.ebp;  // 0017F857 mov esp, ebp
    c.ebp = Pop(c);  // 0017F859 pop ebp
    return Ret(c, 0x4);  // 0017F85A ret 0x04
}

// HashMap_CopyFrom_4 (001800F0): a hash map copied from another (the argument): its bucket vector sized like the other's (resize), its traits copied, the other's list of entries copied in (list copy), then each bucket pointed at this map's node in the place of the other's bucket node, walking both lists in step
void HashMap_CopyFrom_4(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebp);  // 001800F0 push ebp
    c.ebp = c.esp;  // 001800F1 mov ebp, esp
    Push(c, 0xFFFFFFFFu);  // 001800F3 push 0xFFFFFFFF
    Push(c, 0x36F880u);  // 001800F5 push 0x36F880
    c.eax = R32(c.fs_base);  // 001800FA mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00180100 push eax
    W32(c.fs_base, c.esp);  // 00180101 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00180108 sub esp, 0x08
    Push(c, c.ebx);  // 0018010B push ebx
    Push(c, c.esi);  // 0018010C push esi
    Push(c, c.edi);  // 0018010D push edi
    c.edi = R32(c.ebp + 0x8u);  // 0018010E mov edi, [ebp+0x08]
    c.esi = c.ecx;  // 00180111 mov esi, ecx
    c.ecx = R32(c.edi + 0x14u);  // 00180113 mov ecx, [edi+0x14]
    ua = c.ecx;
    c.edx = R32(c.esi + 0x8u);  // 00180118 mov edx, [esi+0x08]
    W32(c.ebp - 0x10u, c.esp);  // 0018011B mov [ebp-0x10], esp
    W32(c.ebp - 0x14u, c.esi);  // 0018011E mov [ebp-0x14], esi
    if (ua == 0) {  // 00180121 jnz 0x00180127
        c.eax = 0u;  // 00180123 xor eax, eax
        goto loc_0018012F;  // 00180125 jmp 0x0018012F
    }
    c.eax = R32(c.edi + 0x18u);  // 00180127 mov eax, [edi+0x18]
    c.eax = c.eax - c.ecx;  // 0018012A sub eax, ecx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 0018012C sar eax, 0x02
loc_0018012F:
    Push(c, c.edx);  // 0018012F push edx
    c.ecx = c.esi + 0x10u;  // 00180130 lea ecx, [esi+0x10]
    Push(c, c.eax);  // 00180133 push eax
    CallAt(c, 0x0017DDD0, 0x00180139);  // 00180134 call 0x0017DDD0
    c.eax = R32(c.edi + 0x20u);  // 00180139 mov eax, [edi+0x20]
    W32(c.esi + 0x20u, c.eax);  // 0018013C mov [esi+0x20], eax
    c.ecx = R32(c.edi + 0x24u);  // 0018013F mov ecx, [edi+0x24]
    W32(c.esi + 0x24u, c.ecx);  // 00180142 mov [esi+0x24], ecx
    c.ebx = c.esi + 0x4u;  // 00180145 lea ebx, [esi+0x04]
    c.ecx = c.ebx;  // 00180148 mov ecx, ebx
    CallAt(c, 0x00462260, 0x0018014F);  // 0018014A call 0x00462260
    c.eax = R32(c.edi + 0x8u);  // 0018014F mov eax, [edi+0x08]
    c.edx = R32(c.ebp + 0x8u);  // 00180152 mov edx, [ebp+0x08]
    c.ecx = R32(c.eax);  // 00180155 mov ecx, [eax]
    Push(c, c.edx);  // 00180157 push edx
    Push(c, c.eax);  // 00180158 push eax
    c.eax = R32(c.esi + 0x8u);  // 00180159 mov eax, [esi+0x08]
    Push(c, c.ecx);  // 0018015C push ecx
    Push(c, c.eax);  // 0018015D push eax
    c.ecx = c.ebx;  // 0018015E mov ecx, ebx
    W32(c.ebp - 0x4u, 0x0u);  // 00180160 mov dword ptr [ebp-0x04], 0x00
    CallAt(c, 0x0017F860, 0x0018016C);  // 00180167 call 0x0017F860
    SetLow8(c.eax, uint32_t(R8(c.edi)));  // 0018016C mov al, byte ptr [edi]
    c.ecx = R32(c.esi + 0x8u);  // 0018016E mov ecx, [esi+0x08]
    W8(c.esi, uint8_t((c.eax & 0xFF)));  // 00180171 mov byte ptr [esi], al
    c.edx = R32(c.ecx);  // 00180173 mov edx, [ecx]
    c.eax = R32(c.edi + 0x8u);  // 00180175 mov eax, [edi+0x08]
    c.ebx = R32(c.eax);  // 00180178 mov ebx, [eax]
    W32(c.ebp + 0x8u, c.edx);  // 0018017A mov [ebp+0x08], edx
    c.edx = 0u;  // 0018017D xor edx, edx
loc_00180180:
    c.ecx = R32(c.esi + 0x14u);  // 00180180 mov ecx, [esi+0x14]
    if (c.ecx == 0) goto loc_001801EA;  // 00180185 jz 0x001801EA
    c.eax = R32(c.esi + 0x18u);  // 00180187 mov eax, [esi+0x18]
    c.eax = c.eax - c.ecx;  // 0018018A sub eax, ecx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 0018018C sar eax, 0x02
    if (c.edx >= c.eax) goto loc_001801EA;  // 00180191 jnb 0x001801EA
    c.eax = R32(c.edi + 0x14u);  // 00180193 mov eax, [edi+0x14]
    c.ecx = c.edx * 4;  // 00180196 lea ecx, [edx*4]
    c.eax = c.eax + c.ecx;  // 0018019D add eax, ecx
    if (c.ebx == R32(c.eax)) {  // 001801A1 jnz 0x001801B0
        c.eax = R32(c.esi + 0x14u);  // 001801A3 mov eax, [esi+0x14]
        c.eax = c.eax + c.ecx;  // 001801A6 add eax, ecx
        c.ecx = R32(c.ebp + 0x8u);  // 001801A8 mov ecx, [ebp+0x08]
        W32(c.eax, c.ecx);  // 001801AB mov [eax], ecx
        c.edx = c.edx + 1u;  // 001801AD inc edx
        goto loc_00180180;  // 001801AE jmp 0x00180180
    }
    c.eax = R32(c.ebp + 0x8u);  // 001801B0 mov eax, [ebp+0x08]
    c.ecx = R32(c.eax);  // 001801B3 mov ecx, [eax]
    c.ebx = R32(c.ebx);  // 001801B5 mov ebx, [ebx]
    W32(c.ebp + 0x8u, c.ecx);  // 001801B7 mov [ebp+0x08], ecx
    goto loc_00180180;  // 001801BA jmp 0x00180180
loc_001801EA:
    c.ecx = R32(c.ebp - 0xCu);  // 001801EA mov ecx, [ebp-0x0C]
    c.edi = Pop(c);  // 001801ED pop edi
    c.esi = Pop(c);  // 001801EE pop esi
    W32(c.fs_base, c.ecx);  // 001801EF mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 001801F6 pop ebx
    c.esp = c.ebp;  // 001801F7 mov esp, ebp
    c.ebp = Pop(c);  // 001801F9 pop ebp
    return Ret(c, 0x4);  // 001801FA ret 0x04
}

// HashMap_CopyFrom_5 (00180200): a hash map copied from another (the argument): its bucket vector sized like the other's (resize), its traits copied, the other's list of entries copied in (list copy), then each bucket pointed at this map's node in the place of the other's bucket node, walking both lists in step
void HashMap_CopyFrom_5(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebp);  // 00180200 push ebp
    c.ebp = c.esp;  // 00180201 mov ebp, esp
    Push(c, 0xFFFFFFFFu);  // 00180203 push 0xFFFFFFFF
    Push(c, 0x36F890u);  // 00180205 push 0x36F890
    c.eax = R32(c.fs_base);  // 0018020A mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00180210 push eax
    W32(c.fs_base, c.esp);  // 00180211 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00180218 sub esp, 0x08
    Push(c, c.ebx);  // 0018021B push ebx
    Push(c, c.esi);  // 0018021C push esi
    Push(c, c.edi);  // 0018021D push edi
    c.edi = R32(c.ebp + 0x8u);  // 0018021E mov edi, [ebp+0x08]
    c.esi = c.ecx;  // 00180221 mov esi, ecx
    c.ecx = R32(c.edi + 0x14u);  // 00180223 mov ecx, [edi+0x14]
    ua = c.ecx;
    c.edx = R32(c.esi + 0x8u);  // 00180228 mov edx, [esi+0x08]
    W32(c.ebp - 0x10u, c.esp);  // 0018022B mov [ebp-0x10], esp
    W32(c.ebp - 0x14u, c.esi);  // 0018022E mov [ebp-0x14], esi
    if (ua == 0) {  // 00180231 jnz 0x00180237
        c.eax = 0u;  // 00180233 xor eax, eax
        goto loc_0018023F;  // 00180235 jmp 0x0018023F
    }
    c.eax = R32(c.edi + 0x18u);  // 00180237 mov eax, [edi+0x18]
    c.eax = c.eax - c.ecx;  // 0018023A sub eax, ecx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 0018023C sar eax, 0x02
loc_0018023F:
    Push(c, c.edx);  // 0018023F push edx
    c.ecx = c.esi + 0x10u;  // 00180240 lea ecx, [esi+0x10]
    Push(c, c.eax);  // 00180243 push eax
    CallAt(c, 0x0017DDD0, 0x00180249);  // 00180244 call 0x0017DDD0
    c.eax = R32(c.edi + 0x20u);  // 00180249 mov eax, [edi+0x20]
    W32(c.esi + 0x20u, c.eax);  // 0018024C mov [esi+0x20], eax
    c.ecx = R32(c.edi + 0x24u);  // 0018024F mov ecx, [edi+0x24]
    W32(c.esi + 0x24u, c.ecx);  // 00180252 mov [esi+0x24], ecx
    c.ebx = c.esi + 0x4u;  // 00180255 lea ebx, [esi+0x04]
    c.ecx = c.ebx;  // 00180258 mov ecx, ebx
    CallAt(c, 0x004622E0, 0x0018025F);  // 0018025A call 0x004622E0
    c.eax = R32(c.edi + 0x8u);  // 0018025F mov eax, [edi+0x08]
    c.edx = R32(c.ebp + 0x8u);  // 00180262 mov edx, [ebp+0x08]
    c.ecx = R32(c.eax);  // 00180265 mov ecx, [eax]
    Push(c, c.edx);  // 00180267 push edx
    Push(c, c.eax);  // 00180268 push eax
    c.eax = R32(c.esi + 0x8u);  // 00180269 mov eax, [esi+0x08]
    Push(c, c.ecx);  // 0018026C push ecx
    Push(c, c.eax);  // 0018026D push eax
    c.ecx = c.ebx;  // 0018026E mov ecx, ebx
    W32(c.ebp - 0x4u, 0x0u);  // 00180270 mov dword ptr [ebp-0x04], 0x00
    CallAt(c, 0x0017F910, 0x0018027C);  // 00180277 call 0x0017F910
    SetLow8(c.eax, uint32_t(R8(c.edi)));  // 0018027C mov al, byte ptr [edi]
    c.ecx = R32(c.esi + 0x8u);  // 0018027E mov ecx, [esi+0x08]
    W8(c.esi, uint8_t((c.eax & 0xFF)));  // 00180281 mov byte ptr [esi], al
    c.edx = R32(c.ecx);  // 00180283 mov edx, [ecx]
    c.eax = R32(c.edi + 0x8u);  // 00180285 mov eax, [edi+0x08]
    c.ebx = R32(c.eax);  // 00180288 mov ebx, [eax]
    W32(c.ebp + 0x8u, c.edx);  // 0018028A mov [ebp+0x08], edx
    c.edx = 0u;  // 0018028D xor edx, edx
loc_00180290:
    c.ecx = R32(c.esi + 0x14u);  // 00180290 mov ecx, [esi+0x14]
    if (c.ecx == 0) goto loc_001802FA;  // 00180295 jz 0x001802FA
    c.eax = R32(c.esi + 0x18u);  // 00180297 mov eax, [esi+0x18]
    c.eax = c.eax - c.ecx;  // 0018029A sub eax, ecx
    c.eax = uint32_t(int32_t(c.eax) >> 2u);  // 0018029C sar eax, 0x02
    if (c.edx >= c.eax) goto loc_001802FA;  // 001802A1 jnb 0x001802FA
    c.eax = R32(c.edi + 0x14u);  // 001802A3 mov eax, [edi+0x14]
    c.ecx = c.edx * 4;  // 001802A6 lea ecx, [edx*4]
    c.eax = c.eax + c.ecx;  // 001802AD add eax, ecx
    if (c.ebx == R32(c.eax)) {  // 001802B1 jnz 0x001802C0
        c.eax = R32(c.esi + 0x14u);  // 001802B3 mov eax, [esi+0x14]
        c.eax = c.eax + c.ecx;  // 001802B6 add eax, ecx
        c.ecx = R32(c.ebp + 0x8u);  // 001802B8 mov ecx, [ebp+0x08]
        W32(c.eax, c.ecx);  // 001802BB mov [eax], ecx
        c.edx = c.edx + 1u;  // 001802BD inc edx
        goto loc_00180290;  // 001802BE jmp 0x00180290
    }
    c.eax = R32(c.ebp + 0x8u);  // 001802C0 mov eax, [ebp+0x08]
    c.ecx = R32(c.eax);  // 001802C3 mov ecx, [eax]
    c.ebx = R32(c.ebx);  // 001802C5 mov ebx, [ebx]
    W32(c.ebp + 0x8u, c.ecx);  // 001802C7 mov [ebp+0x08], ecx
    goto loc_00180290;  // 001802CA jmp 0x00180290
loc_001802FA:
    c.ecx = R32(c.ebp - 0xCu);  // 001802FA mov ecx, [ebp-0x0C]
    c.edi = Pop(c);  // 001802FD pop edi
    c.esi = Pop(c);  // 001802FE pop esi
    W32(c.fs_base, c.ecx);  // 001802FF mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00180306 pop ebx
    c.esp = c.ebp;  // 00180307 mov esp, ebp
    c.ebp = Pop(c);  // 00180309 pop ebp
    return Ret(c, 0x4);  // 0018030A ret 0x04
}

}  // namespace
}  // namespace
DECOMP_FUNC(0017E460) { decomp::HashMap_CopyFrom(ctx); }
DECOMP_FUNC(0017E570) { decomp::HashMap_CopyFrom_2(ctx); }
DECOMP_FUNC(0017F750) { decomp::HashMap_CopyFrom_3(ctx); }
DECOMP_FUNC(001800F0) { decomp::HashMap_CopyFrom_4(ctx); }
DECOMP_FUNC(00180200) { decomp::HashMap_CopyFrom_5(ctx); }
