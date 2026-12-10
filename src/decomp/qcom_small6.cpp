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
#include "decomp/regs.h"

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

// StreamRequest_GetProgress (0028C2D0): a request's progress on the x87 stack: its done count (+0xD4) over the
// file's size when loading (+0xDC 1, +0xE0 2), 0 while waiting, 1 otherwise (in: EAX)
void StreamRequest_GetProgress(X86Context& c) {
    Push(c, c.ecx);
    if (R32(c.eax + 0xDCu) == 0x1u) {
        if (R32(c.eax + 0xE0u) == 0x2u) {
            c.ecx = R32(c.eax + 0xD4u);
            { uint32_t ea = (uint32_t)(c.eax + 0xD4u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }
            if (int32_t(c.ecx) < 0) {
                { uint32_t ea = (uint32_t)(0x83EB2Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }
            }
            c.ecx = R32(c.eax + 0x80u);
            c.eax = R32(c.eax + 0x7Cu);
            c.edx = c.ecx + c.ecx * 2;
            c.ecx = R32(c.eax + 0x8u);
            c.edx = uint32_t(R16(c.ecx + c.edx * 8 + 0xEu));
            W32(c.esp, c.edx);
            { uint32_t ea = (uint32_t)(c.esp); double s = (double)(int32_t)kernel::G<uint32_t>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d / s)); }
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
        FstpF(c, c.esi + 0x194u);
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

// MemContext_FreeInSlot (0028C530): a block (esi) freed in the memory context of slot eax (MemContext_Free_r), or
// with Z_Free when none takes it (in: EAX, ECX)
void MemContext_FreeInSlot(X86Context& c) {
    if (c.eax == 0xFFFFFFFFu) goto loc_0028C552;
    if (int32_t(c.eax) < 0) goto loc_0028C544;
    if (int32_t(c.eax) >= int32_t(0x63u)) goto loc_0028C544;
    c.eax = R32(c.ecx + c.eax * 4 + 0x38u);
    goto loc_0028C546;
loc_0028C544:
    c.eax = 0u;
loc_0028C546:
    Push(c, c.esi);
    c.ecx = c.eax;
    CallAt(c, 0x0028BFC0, 0x0028C54E);
    if ((c.eax & 0xFF) != 0) goto loc_0028C559;
loc_0028C552:
    Push(c, c.esi);
    CallAt(c, 0x000428D0, 0x0028C558);
    c.ecx = Pop(c);
loc_0028C559:
    return Ret(c);
}

// MemContext_AllocInSlot (0028C590): esi bytes allocated 16-aligned in the memory context of slot eax
// (MemContext_Alloc_r), or from the heap (0x42C50) when it has no room (in: EAX, ECX)
void MemContext_AllocInSlot(X86Context& c) {
    if (c.eax == 0xFFFFFFFFu) goto loc_0028C5B2;
    if (int32_t(c.eax) < 0) goto loc_0028C5A4;
    if (int32_t(c.eax) >= int32_t(0x63u)) goto loc_0028C5A4;
    c.ecx = R32(c.ecx + c.eax * 4 + 0x38u);
    goto loc_0028C5A6;
loc_0028C5A4:
    c.ecx = 0u;
loc_0028C5A6:
    Push(c, c.esi);
    Push(c, 0x10u);
    CallAt(c, 0x0028C0F0, 0x0028C5AE);
    if (c.eax != 0) goto loc_0028C5BD;
loc_0028C5B2:
    Push(c, c.esi);
    Push(c, 0x10u);
    CallAt(c, 0x00042C50, 0x0028C5BA);
    c.esp = c.esp + 0x8u;
loc_0028C5BD:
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

// Z_FreeIfSet_28D7C0 (0028D7C0): Z_Free of eax when it is set (in: EAX)
void Z_FreeIfSet_28D7C0(X86Context& c) {
    if (c.eax != 0) {
        Push(c, c.eax);
        CallAt(c, 0x000428D0, 0x0028D7CA);
        c.ecx = Pop(c);
    }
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

// Com_ClearGlobal95F604 (00292ED0): the word at 0x95F604 cleared
void Com_ClearGlobal95F604(X86Context& c) {
    W32(0x95F604u, 0x0u);
    return Ret(c);
}

// Com_GetLanguageName (00292FC0): the name of language eax (the table at 0x8D5A80) (in: EAX)
void Com_GetLanguageName(X86Context& c) {
    c.eax = R32(c.eax * 4 + 0x8D5A80u);
    return Ret(c);
}

// Com_GetTable8DDAAC (00292FD0): the word at 0x8DDAAC + eax*8 (in: EAX)
void Com_GetTable8DDAAC(X86Context& c) {
    c.eax = R32(c.eax * 8 + 0x8DDAACu);
    return Ret(c);
}

// FX_ScaleEmitterParam (002930C0): when the effect (ecx+0x2C) has a system, the named emitter's parameter
// (FxSystem_FindEmitterByName, FxSystem_GetEmitterParam) multiplied by the second argument and set back (ret 8) (in:
// ECX)
void FX_ScaleEmitterParam(X86Context& c) {
    Push(c, c.edi);
    c.edi = c.ecx;
    c.eax = R32(c.edi + 0x2Cu);
    if (c.eax == 0) goto loc_0029310B;
    c.ecx = R32(c.eax + 0x4u);
    if (c.ecx == 0) goto loc_0029310B;
    c.eax = R32(c.esp + 0x8u);
    Push(c, c.esi);
    Push(c, c.eax);
    CallAt(c, 0x00094810, 0x002930DC);
    c.esi = c.eax;
    if (int32_t(c.esi) >= 0) {
        c.ecx = R32(c.edi + 0x2Cu);
        c.ecx = R32(c.ecx + 0x4u);
        Push(c, c.esi);
        CallAt(c, 0x00094960, 0x002930EE);
        FstpF(c, c.esp + 0xCu);
        x87_push(c, double(F(c.esp + 0xCu)));
        c.edx = R32(c.edi + 0x2Cu);
        { uint32_t ea = (uint32_t)(c.esp + 0x10u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d * s)); }
        Push(c, c.ecx);
        c.ecx = R32(c.edx + 0x4u);
        FstpF(c, c.esp);
        Push(c, c.esi);
        CallAt(c, 0x00094920, 0x0029310A);
    }
    c.esi = Pop(c);
loc_0029310B:
    c.edi = Pop(c);
    return Ret(c, 0x8);
}

// Com_PickRandom104 (00293560): a random entry (Q_rand mod count) of the list at edi+0x108 with its count at
// edi+0x104, or 0 when empty (in: EDI)
void Com_PickRandom104(X86Context& c) {
    Push(c, c.esi);
    c.esi = R32(c.edi + 0x104u);
    if (c.esi == 0) {
        c.eax = 0u;
        c.esi = Pop(c);
        return Ret(c);
    }
    CallAt(c, 0x001EFCC0, 0x00293574);
    c.edx = 0u;
    { uint64_t n = ((uint64_t)c.edx << 32) | c.eax; uint32_t d = (uint32_t)c.esi; if (!d) x86_trap(c, 0x293576, "divide error"); uint64_t q = n / d; if (q > 0xFFFFFFFFull) x86_trap(c, 0x293576, "divide error"); c.eax = (uint32_t)q; c.edx = (uint32_t)(n % d); }
    c.esi = Pop(c);
    c.eax = R32(c.edi + c.edx * 4 + 0x108u);
    return Ret(c);
}

// Com_PickRandom0 (00293590): a random entry (Q_rand mod count) of the list at edi+4 with its count at edi, or 0
// when empty (in: EDI)
void Com_PickRandom0(X86Context& c) {
    Push(c, c.esi);
    c.esi = R32(c.edi);
    if (c.esi == 0) {
        c.eax = 0u;
        c.esi = Pop(c);
        return Ret(c);
    }
    CallAt(c, 0x001EFCC0, 0x002935A0);
    c.edx = 0u;
    { uint64_t n = ((uint64_t)c.edx << 32) | c.eax; uint32_t d = (uint32_t)c.esi; if (!d) x86_trap(c, 0x2935A2, "divide error"); uint64_t q = n / d; if (q > 0xFFFFFFFFull) x86_trap(c, 0x2935A2, "divide error"); c.eax = (uint32_t)q; c.edx = (uint32_t)(n % d); }
    c.esi = Pop(c);
    c.eax = R32(c.edi + c.edx * 4 + 0x4u);
    return Ret(c);
}

// IN_PadConnected (00293680): while the flag at 0x95F538 is clear, whether the argument's pad is connected
// (IN_PadCreate, IN_PadIsConnected); else false (in: EAX)
void IN_PadConnected(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(0x95F538u)));
    if ((c.eax & 0xFF) != 0) {
        SetLow8(c.eax, 0u);
        return Ret(c);
    }
    c.eax = R32(c.esp + 0x4u);
    Push(c, c.eax);
    CallAt(c, 0x00055E40, 0x00293696);
    c.ecx = c.eax;
    CallAt(c, 0x000560E0, 0x0029369D);
    SetLow8(c.eax, ((c.eax & 0xFF) != 0) ? 1u : 0u);
    return Ret(c);
}

// Com_SetGlobal95F590 (002936F0): 0x95F590 set to 1
void Com_SetGlobal95F590(X86Context& c) {
    W32(0x95F590u, 0x1u);
    return Ret(c);
}

// Com_InitTable100 (00293700): a table (edx) cleared: its 0x40 words at +0x1C and its first two, the size +8 set to
// 0x100 (in: EDX)
void Com_InitTable100(X86Context& c) {
    Push(c, c.edi);
    c.eax = 0u;
    c.ecx = 0x40u;
    c.edi = c.edx + 0x1Cu;
    x86_rep_stos(c, kernel::g_base, 4);
    W32(c.edx, c.eax);
    W32(c.edx + 0x4u, c.eax);
    W32(c.edx + 0x8u, 0x100u);
    c.edi = Pop(c);
    return Ret(c);
}

// Com_ClearEventQueue (00293860): the event queue cleared: its 64 entries of 0x18 bytes (0x940400) and its head and
// tail (0x95F588, 0x95F58C)
void Com_ClearEventQueue(X86Context& c) {
    Push(c, c.edi);
    c.eax = 0u;
    c.ecx = 0x180u;
    c.edi = 0x940400u;
    x86_rep_stos(c, kernel::g_base, 4);
    W32(0x95F588u, c.eax);
    W32(0x95F58Cu, c.eax);
    c.edi = Pop(c);
    return Ret(c);
}

// Com_SetGlobal95F594 (00293890): 0x95F594 set to 1
void Com_SetGlobal95F594(X86Context& c) {
    W32(0x95F594u, 0x1u);
    return Ret(c);
}

// Com_GetLocalTime (00293C80): when esi is set, the current time (0x1F01E6 of a time word) broken down, its nine
// words copied to esi; returns that time word (in: ESI)
void Com_GetLocalTime(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ecx);
    ua = c.esi;
    c.eax = R32(c.esp);
    W32(c.esp, c.eax);
    if (ua != 0) {
        c.eax = c.esp;
        Push(c, c.eax);
        CallAt(c, 0x001F01E6, 0x00293C94);
        c.esp = c.esp + 0x4u;
        if (c.eax != 0) {
            c.ecx = R32(c.eax);
            W32(c.esi, c.ecx);
            c.edx = R32(c.eax + 0x4u);
            W32(c.esi + 0x4u, c.edx);
            c.ecx = R32(c.eax + 0x8u);
            W32(c.esi + 0x8u, c.ecx);
            c.edx = R32(c.eax + 0xCu);
            W32(c.esi + 0xCu, c.edx);
            c.ecx = R32(c.eax + 0x10u);
            W32(c.esi + 0x10u, c.ecx);
            c.edx = R32(c.eax + 0x14u);
            W32(c.esi + 0x14u, c.edx);
            c.ecx = R32(c.eax + 0x18u);
            W32(c.esi + 0x18u, c.ecx);
            c.edx = R32(c.eax + 0x1Cu);
            W32(c.esi + 0x1Cu, c.edx);
            c.eax = R32(c.eax + 0x20u);
            W32(c.esi + 0x20u, c.eax);
        }
        c.eax = R32(c.esp);
    }
    c.ecx = Pop(c);
    return Ret(c);
}

// Com_SetGlobal8D5A70 (00293E60): eax stored at 0x8D5A70 (in: EAX)
void Com_SetGlobal8D5A70(X86Context& c) {
    W32(0x8D5A70u, c.eax);
    return Ret(c);
}

// FS_Tell (00295C10): the position of file eax: unztell in a pak file, else 0x1F062B on its handle (in: EAX)
void FS_Tell(X86Context& c) {
    c.eax = c.eax + c.eax * 8;
    c.eax = c.eax << 5u;
    c.ecx = R32(c.eax + 0x9477B8u);
    if (c.ecx != 0) {
        c.eax = R32(c.eax + 0x9477A0u);
        Push(c, c.eax);
        CallAt(c, 0x00057810, 0x00295C2C);
        c.esp = c.esp + 0x4u;
        return Ret(c);
    }
    c.ecx = R32(c.eax + 0x9477A0u);
    Push(c, c.ecx);
    CallAt(c, 0x001F062B, 0x00295C3C);
    c.esp = c.esp + 0x4u;
    return Ret(c);
}

// FS_ClearLoadStack (00295DF0): the open file load count (fs_loadStack, 0x940A0C) cleared
void FS_ClearLoadStack(X86Context& c) {
    W32(0x940A0Cu, 0x0u);
    return Ret(c);
}

// FS_GetLoadStack (00296020): the open file load count (fs_loadStack, 0x940A0C)
void FS_GetLoadStack(X86Context& c) {
    c.eax = R32(0x940A0Cu);
    return Ret(c);
}

// Res_Destruct_296650 (00296650): the vtable set to 0x83765C, then on to ResourceManager_Destruct (in: ECX)
void Res_Destruct_296650(X86Context& c) {
    W32(c.ecx, 0x83765Cu);
    return Jump(c, 0x0028D7D0);
}

// Res_Construct_296660 (00296660): a resource (edx) registered in the list at 0x9719F8 when it has room (20), its
// 0x63 words cleared and its vtable set to 0x837668; returned (in: EDX)
void Res_Construct_296660(X86Context& c) {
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
    x86_rep_stos(c, kernel::g_base, 4);
    W32(c.edx, 0x837668u);
    c.eax = c.edx;
    c.edi = Pop(c);
    return Ret(c);
}

// Res_Destruct_2966C0 (002966C0): the vtable set to 0x837618, then on to ResourceManager_Destruct (in: ECX)
void Res_Destruct_2966C0(X86Context& c) {
    W32(c.ecx, 0x837618u);
    return Jump(c, 0x0028D7D0);
}

// Res_Construct_2966D0 (002966D0): a resource (edx) registered in the list at 0x9719F8 when it has room (20), its
// 0x63 words cleared and its vtable set to 0x837650; returned (in: EDX)
void Res_Construct_2966D0(X86Context& c) {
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
    x86_rep_stos(c, kernel::g_base, 4);
    W32(c.edx, 0x837650u);
    c.eax = c.edx;
    c.edi = Pop(c);
    return Ret(c);
}

// HeapRes_Destruct (00296710): the block of a heap resource (+4) freed, vtables 0x8376C4 then 0x83760C set (in: ECX)
void HeapRes_Destruct(X86Context& c) {
    Push(c, c.esi);
    c.esi = c.ecx;
    c.eax = R32(c.esi + 0x4u);
    Push(c, c.eax);
    W32(c.esi, 0x8376C4u);
    CallAt(c, 0x000428D0, 0x00296722);
    c.esp = c.esp + 0x4u;
    W32(c.esi, 0x83760Cu);
    c.esi = Pop(c);
    return Ret(c);
}

// HeapRes_Construct (00296730): a heap resource (esi, vtable 0x8376C4) given a 1 MB block (0x42C10) and its heap set
// up over it (Heap_Init); returned (in: ESI)
void HeapRes_Construct(X86Context& c) {
    Push(c, 0x100000u);
    W32(c.esi, 0x8376C4u);
    CallAt(c, 0x00042C10, 0x00296740);
    Push(c, 0x0u);
    c.ecx = c.eax + 0x100000u;
    Push(c, c.ecx);
    Push(c, c.eax);
    c.edx = c.esi + 0x8u;
    Push(c, c.edx);
    W32(c.esi + 0x4u, c.eax);
    CallAt(c, 0x00042470, 0x00296756);
    c.esp = c.esp + 0x14u;
    c.eax = c.esi;
    return Ret(c);
}

// Com_SetBit0Field50 (00296CE0): bit 0 of the word at eax+0x50 set (in: EAX)
void Com_SetBit0Field50(X86Context& c) {
    W32(c.eax + 0x50u, R32(c.eax + 0x50u) | 0x1u);
    return Ret(c);
}

// Res_Destruct_296DE0 (00296DE0): the vtable set to 0x837728, then on to ResourceManager_Destruct (in: ECX)
void Res_Destruct_296DE0(X86Context& c) {
    W32(c.ecx, 0x837728u);
    return Jump(c, 0x0028D7D0);
}

// Res_Construct_296DF0 (00296DF0): a resource (edx) registered in the list at 0x9719F8 when it has room (20), its
// vtable set to 0x837728 and its 0x63 words cleared; returned (in: EDX)
void Res_Construct_296DF0(X86Context& c) {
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
    W32(c.edx, 0x837728u);
    x86_rep_stos(c, kernel::g_base, 4);
    c.eax = c.edx;
    c.edi = Pop(c);
    return Ret(c);
}

// Com_FreeOwnedBuffer (00296FB0): when eax owns the buffer (0x95F5A0) and the argument is 0, the buffer at 0x95F59C
// freed and both cleared (in: EAX)
void Com_FreeOwnedBuffer(X86Context& c) {
    if (c.eax == R32(0x95F5A0u)) {
        c.eax = R32(c.esp + 0x4u);
        if (c.eax == 0) {
            c.ecx = R32(0x95F59Cu);
            Push(c, c.ecx);
            CallAt(c, 0x000428D0, 0x00296FCC);
            c.esp = c.esp + 0x4u;
            W32(0x95F59Cu, 0x0u);
        }
        W32(0x95F5A0u, 0x0u);
    }
    return Ret(c);
}

// Z_MallocDebug_297070 (00297070): Z_MallocDebug of eax bytes (line 0xCC5)
void Z_MallocDebug_297070(X86Context& c) {
    Push(c, 0xCC5u);
    Push(c, 0x837B7Cu);
    Push(c, 0x83534Cu);
    Push(c, c.eax);
    CallAt(c, 0x00042C20, 0x00297085);
    c.esp = c.esp + 0x10u;
    return Ret(c);
}

// Mem_AllocZeroed_297250 (00297250): edi bytes allocated (0x42C10) and zeroed (Com_Memset); returned
void Mem_AllocZeroed_297250(X86Context& c) {
    Push(c, c.esi);
    Push(c, c.edi);
    CallAt(c, 0x00042C10, 0x00297257);
    Push(c, c.edi);
    c.esi = c.eax;
    Push(c, 0x0u);
    Push(c, c.esi);
    CallAt(c, 0x002971A0, 0x00297262);
    c.esp = c.esp + 0x10u;
    c.eax = c.esi;
    c.esi = Pop(c);
    return Ret(c);
}

// Z_FreeThunk_297270 (00297270): Z_Free of eax
void Z_FreeThunk_297270(X86Context& c) {
    Push(c, c.eax);
    CallAt(c, 0x000428D0, 0x00297276);
    c.ecx = Pop(c);
    return Ret(c);
}

// Vec3_Length (00297890): the length of the vector at eax: the sum of squares (SSE) through 0x33ACF4 (sqrt), on the
// x87 stack (in: EAX)
void Vec3_Length(X86Context& c) {
    Push(c, c.ecx);
    LoadSS(c, 2, R32(c.eax));
    LoadSS(c, 1, R32(c.eax + 0x4u));
    LoadSS(c, 0, R32(c.eax + 0x8u));
    c.xmm[3] = c.xmm[2];
    c.xmm[3].f[0] = c.xmm[3].f[0] * c.xmm[2].f[0];
    c.xmm[2] = c.xmm[1];
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[1].f[0];
    c.xmm[1] = c.xmm[0];
    c.xmm[3].f[0] = c.xmm[3].f[0] + c.xmm[2].f[0];
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];
    c.xmm[3].f[0] = c.xmm[3].f[0] + c.xmm[1].f[0];
    W32(c.esp, c.xmm[3].u[0]);
    x87_push(c, double(F(c.esp)));
    CallAt(c, 0x0033ACF4, 0x002978C9);
    FstpF(c, c.esp);
    x87_push(c, double(F(c.esp)));
    c.ecx = Pop(c);
    return Ret(c);
}

// Math_AcosClamped (002978E0): the arc cosine (_CIacos, 0x1F0FF4, x87) of the argument, returned in xmm0; pi
// (0x83ED00) when above pi or below -pi (0x83ED48)
void Math_AcosClamped(X86Context& c) {
    double da = 0, db = 0;
    x87_push(c, double(F(c.esp + 0x4u)));
    CallAt(c, 0x001F0FF4, 0x002978E9);
    FstpF(c, c.esp + 0x4u);
    x87_push(c, double(F(c.esp + 0x4u)));
    FstpF(c, c.esp + 0x4u);
    x87_push(c, double(F(0x83ED00u)));
    x87_push(c, double(F(c.esp + 0x4u)));
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);
    { ST(c, 0) = ST(c, 0); x87_pop(c); }
    if (!(da > db)) {
        LoadSS(c, 1, R32(0x83ED48u));
        LoadSS(c, 0, R32(c.esp + 0x4u));
        if (!(c.xmm[1].f[0] > c.xmm[0].f[0])) goto loc_00297920;
    }
    LoadSS(c, 0, R32(0x83ED00u));
loc_00297920:
    return Ret(c);
}

// FS_FCloseFile (00297D70): a file handle closed: its pak file (unzCloseCurrentFile and, when it owns the pak,
// unzClose) or its host handle (0x1F0790), and its 0x120-byte record cleared
void FS_FCloseFile(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.esp + 0x4u);
    Push(c, c.esi);
    c.esi = c.eax + c.eax * 8;
    c.esi = c.esi << 5u;
    c.eax = R32(c.esi + 0x9477B8u);
    if (c.eax != 0) {
        c.eax = R32(c.esi + 0x9477A0u);
        Push(c, c.edi);
        c.edi = c.esi + 0x9477A0u;
        Push(c, c.eax);
        CallAt(c, 0x000578F0, 0x00297D98);
        c.eax = R32(c.esi + 0x9477A4u);
        c.esp = c.esp + 0x4u;
        if (c.eax != 0) {
            c.ecx = R32(c.edi);
            Push(c, c.ecx);
            CallAt(c, 0x00057B90, 0x00297DAD);
            c.esp = c.esp + 0x4u;
        }
        Push(c, 0x120u);
        Push(c, 0x0u);
        Push(c, c.edi);
        CallAt(c, 0x002971A0, 0x00297DBD);
        c.esp = c.esp + 0xCu;
        c.edi = Pop(c);
        c.esi = Pop(c);
        return Ret(c);
    }
    c.eax = R32(c.esi + 0x9477A0u);
    ua = c.eax;
    c.esi = c.esi + 0x9477A0u;
    if (ua != 0) {
        Push(c, c.eax);
        CallAt(c, 0x001F0790, 0x00297DD9);
        c.esp = c.esp + 0x4u;
    }
    Push(c, 0x120u);
    Push(c, 0x0u);
    Push(c, c.esi);
    CallAt(c, 0x002971A0, 0x00297DE9);
    c.esp = c.esp + 0xCu;
    c.esi = Pop(c);
    return Ret(c);
}

// FS_SeekEnd (00298050): the host handle of file eax seeked to its end (0x1EFFC6, origin 4 from 0) (in: EAX)
void FS_SeekEnd(X86Context& c) {
    Push(c, 0x0u);
    c.eax = c.eax + c.eax * 8;
    Push(c, 0x4u);
    c.eax = c.eax << 5u;
    c.ecx = R32(c.eax + 0x9477A0u);
    Push(c, 0x0u);
    Push(c, c.ecx);
    CallAt(c, 0x001EFFC6, 0x00298068);
    c.esp = c.esp + 0x10u;
    return Ret(c);
}

// FX_StopEffectById_95F5B4 (00298DA0): FX_StopEffectById of the effects at 0x95F5B4
void FX_StopEffectById_95F5B4(X86Context& c) {
    c.ecx = R32(0x95F5B4u);
    return Jump(c, 0x00296AB0);
}

// FXCmd_SetTransform (00298DF0): the command's (edx+0x8D20) flag 4 set and 12 words of ebx copied to its +0x1C0;
// with the argument set, its flags 8 set and ebx+0x20 kept at +0x1B8 (ret 4) (in: EDX, EBX)
void FXCmd_SetTransform(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.edx + 0x8D20u);
    W8(c.eax + 0x20Cu, uint8_t(uint32_t(R8(c.eax + 0x20Cu)) | 0x4u));
    Push(c, c.esi);
    c.eax = c.eax + 0x20Cu;
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x8u)));
    Push(c, c.edi);
    c.edi = R32(c.edx + 0x8D20u);
    c.edi = c.edi + 0x1C0u;
    ua = (c.eax & 0xFF);
    c.ecx = 0xCu;
    c.esi = c.ebx;
    x86_rep_movs(c, kernel::g_base, 4);
    if (ua != 0) {
        c.eax = R32(c.edx + 0x8D20u);
        c.esi = R32(c.eax);
        c.ecx = R32(c.ebx + 0x20u);
        c.esi = c.esi | 0x8u;
        W32(c.eax, c.esi);
        W32(c.eax + 0xCu, R32(c.eax + 0xCu) | 0x8u);
        W32(c.eax + 0x1B8u, c.ecx);
    }
    c.edi = Pop(c);
    c.esi = Pop(c);
    return Ret(c, 0x4);
}

// AnimTree_FreeThunk1 (00299760): a jump to AnimTree_Free
void AnimTree_FreeThunk1(X86Context& c) {
    return Jump(c, 0x002AF200);
}

// AnimTree_FreeThunk2 (00299770): a jump to AnimTree_Free
void AnimTree_FreeThunk2(X86Context& c) {
    return Jump(c, 0x002AF200);
}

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

// Scr_AddWaitEntry (0029AD00): a 0x14-byte entry allocated from the small heap (0x95F56C) with the two arguments,
// and linked at the tail of the list at esi+0x14, its count raised (ret 8) (in: ESI)
void Scr_AddWaitEntry(X86Context& c) {
    c.ecx = R32(0x95F56Cu);
    Push(c, 0x0u);
    Push(c, 0x14u);
    CallAt(c, 0x00044850, 0x0029AD0F);
    if (c.eax != 0) {
        c.ecx = R32(c.esp + 0x4u);
        c.ecx = R32(c.ecx);
        c.edx = R32(c.esp + 0x8u);
        W32(c.eax, 0x0u);
        W32(c.eax + 0x4u, 0x0u);
        W32(c.eax + 0x8u, c.ecx);
        W32(c.eax + 0xCu, c.edx);
        W32(c.eax + 0x10u, 0x0u);
        goto loc_0029AD3B;
    }
    c.eax = 0u;
loc_0029AD3B:
    c.ecx = c.esi + 0x14u;
    W32(c.eax, c.ecx);
    c.ecx = R32(c.esi + 0x18u);
    W32(c.eax + 0x4u, c.ecx);
    W32(c.ecx, c.eax);
    W32(c.esi + 0x18u, c.eax);
    W32(c.esi + 0xCu, R32(c.esi + 0xCu) + 1u);
    return Ret(c, 0x8);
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

// Rumble_Destruct (0029AF80): a rumble's (esi) effect stopped (Rumble_Stop) and its links cleared, vtables 0x8376D0
// then 0x837624 set (in: ESI)
void Rumble_Destruct(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.esi + 0x60u);
    Push(c, c.edi);
    c.edi = 0u;
    ua = c.eax; ub = c.edi;
    W32(c.esi, 0x8376D0u);
    if (ua != ub) {
        Push(c, c.eax);
        c.eax = R32(0x95F5C4u);
        CallAt(c, 0x00298CA0, 0x0029AF9B);
        W32(c.esi + 0x60u, c.edi);
    }
    c.eax = R32(c.esi + 0x64u);
    if (c.eax != c.edi) {
        W32(c.eax + 0x3Cu, c.edi);
        W32(c.esi + 0x64u, c.edi);
    }
    W32(c.esi + 0x4u, c.edi);
    W32(c.esi, 0x837624u);
    c.edi = Pop(c);
    return Ret(c);
}

// Rumble_SetScaleByRange (0029B190): the scale for xmm1 in the range xmm2..xmm0: 1 at or past the low end, 0 past
// the high end, else 1 - the fraction (Rumble_SetScale) (ret 8) (in: XMM2, XMM1)
void Rumble_SetScaleByRange(X86Context& c) {
    if (c.xmm[2].f[0] >= c.xmm[1].f[0]) {
        c.eax = R32(c.esp + 0x4u);
        LoadSS(c, 0, R32(0x83EB20u));
        Push(c, c.eax);
        CallAt(c, 0x00298BA0, 0x0029B1A7);
        return Ret(c, 0x8);
    }
    LoadSS(c, 0, R32(c.esp + 0x8u));
    if (c.xmm[1].f[0] >= c.xmm[0].f[0]) {
        c.eax = R32(c.esp + 0x4u);
        c.xmm[0] = X86Xmm{};
        Push(c, c.eax);
        CallAt(c, 0x00298BA0, 0x0029B1C2);
        return Ret(c, 0x8);
    }
    c.eax = R32(c.esp + 0x4u);
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[2].f[0];
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[2].f[0];
    c.xmm[1].f[0] = c.xmm[1].f[0] / c.xmm[0].f[0];
    LoadSS(c, 0, R32(0x83EB20u));
    Push(c, c.eax);
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];
    CallAt(c, 0x00298BA0, 0x0029B1E7);
    return Ret(c, 0x8);
}

// ShakeRumble_StartByRange (0029E120): a rumble started (ShakeRumble_Start) with a scale for xmm2 in the range
// xmm1..xmm0: 1, 0 or 1 - the fraction; esi returned (ret 4) (in: XMM2, XMM0, ESI)
void ShakeRumble_StartByRange(X86Context& c) {
    Push(c, c.ecx);
    if (c.xmm[2].f[0] >= c.xmm[0].f[0]) {
        LoadSS(c, 0, R32(0x83EB20u));
        W32(c.esp, c.xmm[0].u[0]);
        c.eax = R32(c.esp);
        Push(c, c.eax);
        Push(c, c.esi);
        Push(c, c.ecx);
        c.ecx = R32(c.esp + 0x14u);
        CallAt(c, 0x0029B1F0, 0x0029E142);
        c.eax = c.esi;
        c.ecx = Pop(c);
        return Ret(c, 0x4);
    }
    if (c.xmm[0].f[0] >= c.xmm[1].f[0]) {
        c.xmm[0] = X86Xmm{};
        W32(c.esp, c.xmm[0].u[0]);
        c.eax = R32(c.esp);
        Push(c, c.eax);
        Push(c, c.esi);
        Push(c, c.ecx);
        c.ecx = R32(c.esp + 0x14u);
        CallAt(c, 0x0029B1F0, 0x0029E164);
        c.eax = c.esi;
        c.ecx = Pop(c);
        return Ret(c, 0x4);
    }
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[2].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[2].f[0];
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[1].f[0];
    LoadSS(c, 1, R32(0x83EB20u));
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];
    W32(c.esp, c.xmm[1].u[0]);
    c.eax = R32(c.esp);
    Push(c, c.eax);
    Push(c, c.esi);
    Push(c, c.ecx);
    c.ecx = R32(c.esp + 0x14u);
    CallAt(c, 0x0029B1F0, 0x0029E196);
    c.eax = c.esi;
    c.ecx = Pop(c);
    return Ret(c, 0x4);
}

// Cvar_ResetFromString (0029E630): the cvar named by 0x92DF90 (when more than one client) found and set (Cvar_Set2)
// to 0x92DF94 or the empty string; 1 when found
void Cvar_ResetFromString(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(0x934248u);
    ua = c.eax;
    c.eax = 0x82DFEBu;
    if (int32_t(ua) != 0) {
        c.eax = R32(0x92DF90u);
    }
    Push(c, c.eax);
    CallAt(c, 0x00299710, 0x0029E649);
    c.esp = c.esp + 0x4u;
    if (c.eax == 0) {
        return Ret(c);
    }
    c.ecx = R32(0x934248u);
    ua = c.ecx; ub = 0x1u;
    if (c.ecx != 0x1u) {
        c.ecx = 0x82DFEBu;
        if (ua > ub) {
            c.ecx = R32(0x92DF94u);
        }
        c.eax = R32(c.eax);
        Push(c, 0x0u);
        Push(c, c.ecx);
        Push(c, c.eax);
        CallAt(c, 0x0029C030, 0x0029E674);
        c.esp = c.esp + 0xCu;
    }
    c.eax = 0x1u;
    return Ret(c);
}

// Cvar_GetIndexed (0029E680): a cvar made (Cvar_Get) and, when ebx is set, its index in the table (0x940A10, 0x2C
// bytes each) and -1 stored there and the cvars updated (Cvar_Update)
void Cvar_GetIndexed(X86Context& c) {
    Push(c, c.ebx);
    c.ebx = R32(c.esp + 0x8u);
    Push(c, c.eax);
    Push(c, c.ecx);
    Push(c, c.edx);
    CallAt(c, 0x0029C2D0, 0x0029E68D);
    c.esp = c.esp + 0xCu;
    if (c.ebx != 0) {
        c.eax = c.eax - 0x940A10u;
        c.ecx = c.eax;
        c.eax = 0x2E8BA2E9u;
        { const int64_t p = int64_t(int32_t(c.eax)) * int32_t(c.ecx); c.eax = uint32_t(p); c.edx = uint32_t(uint64_t(p) >> 32); }
        c.edx = uint32_t(int32_t(c.edx) >> 3u);
        c.eax = c.edx;
        c.eax = c.eax >> 31u;
        c.eax = c.eax + c.edx;
        W32(c.ebx, c.eax);
        W32(c.ebx + 0x4u, 0xFFFFFFFFu);
        CallAt(c, 0x00296EC0, 0x0029E6BA);
    }
    c.ebx = Pop(c);
    return Ret(c);
}

// Cvar_SetEmpty (0029E6C0): Cvar_Set2 of the cvar eax to null
void Cvar_SetEmpty(X86Context& c) {
    Push(c, 0x0u);
    Push(c, 0x0u);
    Push(c, c.eax);
    CallAt(c, 0x0029C030, 0x0029E6CA);
    c.esp = c.esp + 0xCu;
    return Ret(c);
}

// Cvar_SetString (0029E6D0): Cvar_Set2 of the cvar ecx to eax
void Cvar_SetString(X86Context& c) {
    Push(c, 0x0u);
    Push(c, c.eax);
    Push(c, c.ecx);
    CallAt(c, 0x0029C030, 0x0029E6D9);
    c.esp = c.esp + 0xCu;
    return Ret(c);
}

// Cvar_WriteConfig (0029E8A0): a config file opened (0x29D3C0) and, when open, a header written (0x29AAC0), the
// cvars written (0x29BE80) and the file closed (FS_FCloseFile)
void Cvar_WriteConfig(X86Context& c) {
    Push(c, c.esi);
    CallAt(c, 0x0029D3C0, 0x0029E8A6);
    c.esi = c.eax;
    if (c.esi != 0) {
        Push(c, 0x837B98u);
        Push(c, c.esi);
        CallAt(c, 0x0029AAC0, 0x0029E8B7);
        Push(c, c.esi);
        CallAt(c, 0x0029BE80, 0x0029E8BD);
        Push(c, c.esi);
        CallAt(c, 0x00297D70, 0x0029E8C3);
        c.esp = c.esp + 0x10u;
    }
    c.esi = Pop(c);
    return Ret(c);
}

// FS_ReadFileMarked (0029ECD0): the flag at 0x940280 set and the file read (0x29CDE0, mode 0)
void FS_ReadFileMarked(X86Context& c) {
    Push(c, 0x0u);
    Push(c, c.eax);
    Push(c, c.ecx);
    Push(c, c.edx);
    W32(0x940280u, 0x1u);
    CallAt(c, 0x0029CDE0, 0x0029ECE4);
    c.esp = c.esp + 0x10u;
    return Ret(c);
}

// FS_ReadFileMode1 (0029ECF0): a file read (0x29CDE0, mode 1)
void FS_ReadFileMode1(X86Context& c) {
    Push(c, 0x1u);
    Push(c, c.eax);
    Push(c, c.ecx);
    Push(c, c.edx);
    CallAt(c, 0x0029CDE0, 0x0029ECFA);
    c.esp = c.esp + 0x10u;
    return Ret(c);
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0028C2D0) { decomp::StreamRequest_GetProgress(ctx); }
DECOMP_FUNC(0028C430) { decomp::Stream_SetLoadPercent(ctx); }
DECOMP_FUNC(0028C530) { decomp::MemContext_FreeInSlot(ctx); }
DECOMP_FUNC(0028C590) { decomp::MemContext_AllocInSlot(ctx); }
DECOMP_FUNC(0028D020) { decomp::Stream_ReleaseEffectsThunk(ctx); }
DECOMP_FUNC(0028D030) { decomp::Stream_ReleaseZoneSkeletonsThunk(ctx); }
DECOMP_FUNC(0028D050) { decomp::Stream_ReleaseMeshFilesThunk(ctx); }
DECOMP_FUNC(0028D060) { decomp::Stream_ReleaseFontsThunk(ctx); }
DECOMP_FUNC(0028D070) { decomp::Stream_ReleaseTexturesThunk(ctx); }
DECOMP_FUNC(0028D7C0) { decomp::Z_FreeIfSet_28D7C0(ctx); }
DECOMP_FUNC(0028D8D0) { decomp::Stream_MoveZoneToHeap(ctx); }
DECOMP_FUNC(0028E010) { decomp::Res_DestructWithCommand_28E010(ctx); }
DECOMP_FUNC(0028E5E0) { decomp::Stream_ShutdownList(ctx); }
DECOMP_FUNC(0028F480) { decomp::StreamRequest_Abort(ctx); }
DECOMP_FUNC(0028FC80) { decomp::Stream_CreateResourceManager(ctx); }
DECOMP_FUNC(00290DE0) { decomp::Stream_ReleaseAnimsThunk(ctx); }
DECOMP_FUNC(00291240) { decomp::StreamRequest_AbortCellMeshes(ctx); }
DECOMP_FUNC(00291940) { decomp::Stream_OnEvent3(ctx); }
DECOMP_FUNC(00291F40) { decomp::StreamRequest_Start(ctx); }
DECOMP_FUNC(00292ED0) { decomp::Com_ClearGlobal95F604(ctx); }
DECOMP_FUNC(00292FC0) { decomp::Com_GetLanguageName(ctx); }
DECOMP_FUNC(00292FD0) { decomp::Com_GetTable8DDAAC(ctx); }
DECOMP_FUNC(002930C0) { decomp::FX_ScaleEmitterParam(ctx); }
DECOMP_FUNC(00293560) { decomp::Com_PickRandom104(ctx); }
DECOMP_FUNC(00293590) { decomp::Com_PickRandom0(ctx); }
DECOMP_FUNC(00293680) { decomp::IN_PadConnected(ctx); }
DECOMP_FUNC(002936F0) { decomp::Com_SetGlobal95F590(ctx); }
DECOMP_FUNC(00293700) { decomp::Com_InitTable100(ctx); }
DECOMP_FUNC(00293860) { decomp::Com_ClearEventQueue(ctx); }
DECOMP_FUNC(00293890) { decomp::Com_SetGlobal95F594(ctx); }
DECOMP_FUNC(00293C80) { decomp::Com_GetLocalTime(ctx); }
DECOMP_FUNC(00293E60) { decomp::Com_SetGlobal8D5A70(ctx); }
DECOMP_FUNC(00295C10) { decomp::FS_Tell(ctx); }
DECOMP_FUNC(00295DF0) { decomp::FS_ClearLoadStack(ctx); }
DECOMP_FUNC(00296020) { decomp::FS_GetLoadStack(ctx); }
DECOMP_FUNC(00296650) { decomp::Res_Destruct_296650(ctx); }
DECOMP_FUNC(00296660) { decomp::Res_Construct_296660(ctx); }
DECOMP_FUNC(002966C0) { decomp::Res_Destruct_2966C0(ctx); }
DECOMP_FUNC(002966D0) { decomp::Res_Construct_2966D0(ctx); }
DECOMP_FUNC(00296710) { decomp::HeapRes_Destruct(ctx); }
DECOMP_FUNC(00296730) { decomp::HeapRes_Construct(ctx); }
DECOMP_FUNC(00296CE0) { decomp::Com_SetBit0Field50(ctx); }
DECOMP_FUNC(00296DE0) { decomp::Res_Destruct_296DE0(ctx); }
DECOMP_FUNC(00296DF0) { decomp::Res_Construct_296DF0(ctx); }
DECOMP_FUNC(00296FB0) { decomp::Com_FreeOwnedBuffer(ctx); }
DECOMP_FUNC(00297070) { decomp::Z_MallocDebug_297070(ctx); }
DECOMP_FUNC(00297250) { decomp::Mem_AllocZeroed_297250(ctx); }
DECOMP_FUNC(00297270) { decomp::Z_FreeThunk_297270(ctx); }
DECOMP_FUNC(00297890) { decomp::Vec3_Length(ctx); }
DECOMP_FUNC(002978E0) { decomp::Math_AcosClamped(ctx); }
DECOMP_FUNC(00297D70) { decomp::FS_FCloseFile(ctx); }
DECOMP_FUNC(00298050) { decomp::FS_SeekEnd(ctx); }
DECOMP_FUNC(00298DA0) { decomp::FX_StopEffectById_95F5B4(ctx); }
DECOMP_FUNC(00298DF0) { decomp::FXCmd_SetTransform(ctx); }
DECOMP_FUNC(00299760) { decomp::AnimTree_FreeThunk1(ctx); }
DECOMP_FUNC(00299770) { decomp::AnimTree_FreeThunk2(ctx); }
DECOMP_FUNC(0029A680) { decomp::FS_RestoreSearchPaths(ctx); }
DECOMP_FUNC(0029AD00) { decomp::Scr_AddWaitEntry(ctx); }
DECOMP_FUNC(0029AD60) { decomp::Zone_FindValueByHash(ctx); }
DECOMP_FUNC(0029ADB0) { decomp::Zone_FindByNameIn(ctx); }
DECOMP_FUNC(0029AF80) { decomp::Rumble_Destruct(ctx); }
DECOMP_FUNC(0029B190) { decomp::Rumble_SetScaleByRange(ctx); }
DECOMP_FUNC(0029E120) { decomp::ShakeRumble_StartByRange(ctx); }
DECOMP_FUNC(0029E630) { decomp::Cvar_ResetFromString(ctx); }
DECOMP_FUNC(0029E680) { decomp::Cvar_GetIndexed(ctx); }
DECOMP_FUNC(0029E6C0) { decomp::Cvar_SetEmpty(ctx); }
DECOMP_FUNC(0029E6D0) { decomp::Cvar_SetString(ctx); }
DECOMP_FUNC(0029E8A0) { decomp::Cvar_WriteConfig(ctx); }
DECOMP_FUNC(0029ECD0) { decomp::FS_ReadFileMarked(ctx); }
DECOMP_FUNC(0029ECF0) { decomp::FS_ReadFileMode1(ctx); }
