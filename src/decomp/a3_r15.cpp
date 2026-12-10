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
// lahf after ucomiss a, b (or fucomip with st0 a, st(i) b): ah from the compare's flags (zf 0x40, pf 4, cf 1;
// bit 1 is always set, sf and af clear)
inline uint32_t LahfOf(double a, double b) {
    const bool un = a != a || b != b;
    return ((un || a == b) ? 0x40u : 0u) | (un ? 0x4u : 0u) | 0x2u | ((un || a < b) ? 0x1u : 0u);
}
// the parity flag: set when the low byte of a result has an even number of bits set
inline bool EvenParity(uint32_t v) {
    v &= 0xFF;
    v ^= v >> 4;
    v ^= v >> 2;
    v ^= v >> 1;
    return !(v & 1);
}

// FS_DirectoryHasFiles (00223040): 1 when the directory (path in eax, "%s\*") holds a file or a subdirectory other
// than ".", ".." and "CVS" (FindFirstFile, FindNextFile); that early return leaves the find handle open; 0 after
// FindClose otherwise
void FS_DirectoryHasFiles(X86Context& c) {
    c.esp = c.esp - 0x1C0u;
    Push(c, c.esi);
    Push(c, c.edi);
    Push(c, c.eax);
    Push(c, 0x83CAC8u);
    c.esi = 0x80u;
    c.edi = c.esp + 0x150u;
    CallAt(c, 0x002A9460, 0x0022305F);
    c.esp = c.esp + 0x8u;
    c.ecx = c.esp + 0x8u;
    Push(c, c.ecx);
    c.edx = c.edi;
    Push(c, c.edx);
    CallAt(c, 0x001E79AD, 0x0022306F);
    c.esi = c.eax;
    if (c.esi == 0xFFFFFFFFu) goto loc_002230E3;
loc_00223076:
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x10u) == 0) goto loc_002230EE;
    Push(c, 0x1869Fu);
    c.eax = c.esp + 0x38u;
    Push(c, 0x82D700u);
    Push(c, c.eax);
    CallAt(c, 0x000441C0, 0x00223091);
    c.esp = c.esp + 0xCu;
    if (c.eax == 0) goto loc_002230CE;
    Push(c, 0x1869Fu);
    c.ecx = c.esp + 0x38u;
    Push(c, 0x8380A4u);
    Push(c, c.ecx);
    CallAt(c, 0x000441C0, 0x002230AC);
    c.esp = c.esp + 0xCu;
    if (c.eax == 0) goto loc_002230CE;
    Push(c, 0x1869Fu);
    c.edx = c.esp + 0x38u;
    Push(c, 0x83CAC4u);
    Push(c, c.edx);
    CallAt(c, 0x000441C0, 0x002230C7);
    c.esp = c.esp + 0xCu;
    if (c.eax != 0) goto loc_002230EE;
loc_002230CE:
    c.eax = c.esp + 0x8u;
    Push(c, c.eax);
    Push(c, c.esi);
    CallAt(c, 0x001E7ABA, 0x002230D9);
    if (c.eax != 0) goto loc_00223076;
    Push(c, c.esi);
    CallAt(c, 0x001E7B0B, 0x002230E3);
loc_002230E3:
    c.edi = Pop(c);
    c.eax = 0u;
    c.esi = Pop(c);
    c.esp = c.esp + 0x1C0u;
    return Ret(c);
loc_002230EE:
    c.edi = Pop(c);
    c.eax = 0x1u;
    c.esi = Pop(c);
    c.esp = c.esp + 0x1C0u;
    return Ret(c);
}

// G_LoadVehicleFiles (0024F590): the vehicle count (0x95E228) cleared and every VEHICLEFILE asset of the current
// zone run through the vehicle file parser (0x24DF70) by the asset walker (0x24820) (in: ECX)
void G_LoadVehicleFiles(X86Context& c) {
    Push(c, c.ecx);
    Push(c, c.esi);
    c.edx = 0x83A00Cu;
    c.eax = c.edx;
    Push(c, c.edi);
    W16(0x95E228u, uint16_t(0x0u));
    W8(c.esp + 0x8u, uint8_t(0x0u));
    c.esi = 0x24DF70u;
    c.edi = c.eax + 0x1u;
loc_0024F5B0:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));
    c.eax = c.eax + 1u;
    if ((c.ecx & 0xFF) != 0) goto loc_0024F5B0;
    c.ecx = R32(c.esp + 0x8u);
    Push(c, c.ecx);
    c.esp = c.esp - 0xCu;
    c.ecx = c.esp;
    W32(c.ecx, c.edx);
    c.eax = c.eax - c.edi;
    W32(c.ecx + 0x4u, c.eax);
    c.eax = R32(0x95F5D4u);
    c.edx = c.esp + 0x18u;
    W32(c.ecx + 0x8u, c.esi);
    c.ecx = R32(0x95F638u);
    Push(c, c.edx);
    c.edx = R32(c.ecx + 0x34u);
    Push(c, c.eax);
    CallAt(c, 0x00024820, 0x0024F5E4);
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ecx = Pop(c);
    return Ret(c);
}

// G_LoadLocDmgTables (00250780): every LOCDMGTABLE asset of the current zone run through the location damage table
// parser (0x24E980) by the asset walker (0x24820) (in: ECX)
void G_LoadLocDmgTables(X86Context& c) {
    Push(c, c.ecx);
    Push(c, c.esi);
    c.edx = 0x83B9ACu;
    c.eax = c.edx;
    Push(c, c.edi);
    W8(c.esp + 0x8u, uint8_t(0x0u));
    c.esi = 0x24E980u;
    c.edi = c.eax + 0x1u;
loc_00250797:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));
    c.eax = c.eax + 1u;
    if ((c.ecx & 0xFF) != 0) goto loc_00250797;
    c.ecx = R32(c.esp + 0x8u);
    Push(c, c.ecx);
    c.esp = c.esp - 0xCu;
    c.ecx = c.esp;
    W32(c.ecx, c.edx);
    c.eax = c.eax - c.edi;
    W32(c.ecx + 0x4u, c.eax);
    c.eax = R32(0x95F5D4u);
    c.edx = c.esp + 0x18u;
    W32(c.ecx + 0x8u, c.esi);
    c.ecx = R32(0x95F638u);
    Push(c, c.edx);
    c.edx = R32(c.ecx + 0x34u);
    Push(c, c.eax);
    CallAt(c, 0x00024820, 0x002507CB);
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ecx = Pop(c);
    return Ret(c);
}

// RespawnItem (00258CE0): Q3's RespawnItem: for an item with a team ("RespawnItem: bad teammaster" without a
// master), a random member of the team chain (+0x37C) chosen with the title's rand; that item made solid again
// (contents +0x134 0x407C0008, flags +0x2A4 0x400 and +0xD4 1 cleared), linked (SV_LinkEntity) and its next think
// (+0x328) cleared
void RespawnItem(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.edi);
    c.edi = R32(c.esp + 0x8u);
    c.eax = R32(c.edi + 0x2F8u);
    if (c.eax == 0) goto loc_00258D49;
    c.eax = c.eax + 0x6u;
    if (c.eax == 0) goto loc_00258D49;
    if (uint32_t(R8(c.eax)) == 0x0u) goto loc_00258D49;
    c.eax = R32(c.edi + 0x380u);
    if (c.eax == 0) {
        Push(c, 0x83B6F0u);
        CallAt(c, 0x00248AF0, 0x00258D0D);
        c.esp = c.esp + 0x4u;
    }
    c.edi = R32(c.edi + 0x380u);
    Push(c, c.esi);
    c.esi = 0u;
    ua = c.edi;
    c.eax = c.edi;
    if (ua == 0) goto loc_00258D2B;
loc_00258D20:
    c.eax = R32(c.eax + 0x37Cu);
    c.esi = c.esi + 1u;
    if (c.eax != 0) goto loc_00258D20;
loc_00258D2B:
    CallAt(c, 0x001EFCC0, 0x00258D30);
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;
    { int64_t n = (int64_t)(((uint64_t)c.edx << 32) | c.eax); int32_t d = (int32_t)c.esi; if (!d) x86_trap(c, 0x258D31, "divide error"); if (n == INT64_MIN && d == -1) x86_trap(c, 0x258D31, "divide error"); int64_t q = n / d; if (q != (int32_t)q) x86_trap(c, 0x258D31, "divide error"); c.eax = (uint32_t)q; c.edx = (uint32_t)(n % d); }
    c.esi = Pop(c);
    if (int32_t(c.edx) <= 0) goto loc_00258D49;
    goto loc_00258D40;
loc_00258D40:
    c.edx = c.edx - 1u;
    ua = c.edx;
    c.edi = R32(c.edi + 0x37Cu);
    if (ua != 0) goto loc_00258D40;
loc_00258D49:
    c.ecx = R32(c.edi + 0x2A4u);
    c.eax = R32(c.edi + 0xD4u);
    c.ecx = c.ecx & 0xFFFFFBFFu;
    c.eax = c.eax & 0xFFFFFFFEu;
    W32(c.edi + 0x134u, 0x407C0008u);
    W32(c.edi + 0x2A4u, c.ecx);
    W32(c.edi + 0xD4u, c.eax);
    CallAt(c, 0x002D7FE0, 0x00258D79);
    W32(c.edi + 0x328u, 0x0u);
    c.edi = Pop(c);
    return Ret(c);
}

// Cmd_SetViewpos_f (00258EB0): the setviewpos command: "GAME_CHEATSNOTENABLED" unless cheats are on (0x954F34), the
// usage unless there are four arguments (x y z yaw); else the player teleported there (TeleportPlayer), its view
// angles set to the yaw (0x24EBF0) and linked
void Cmd_SetViewpos_f(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(0x954F34u);
    c.esp = c.esp - 0x98u;
    if (c.eax == 0) {
        c.eax = R32(c.esp + 0x9Cu);
        c.eax = R32(c.eax + 0x224u);
        Push(c, c.eax);
        c.eax = 0x83BD78u;
        CallAt(c, 0x002BFFD0, 0x00258ED7);
        c.esp = c.esp + 0x4u;
        c.esp = c.esp + 0x98u;
        return Ret(c);
    }
    if (R32(0x934248u) != 0x5u) {
        c.ecx = R32(c.esp + 0x9Cu);
        c.eax = R32(c.ecx + 0x224u);
        Push(c, c.eax);
        c.eax = 0x83BC90u;
        CallAt(c, 0x002BFFD0, 0x00258F02);
        c.esp = c.esp + 0x4u;
        c.esp = c.esp + 0x98u;
        return Ret(c);
    }
    c.xmm[0] = X86Xmm{};
    Push(c, c.esi);
    Push(c, c.edi);
    c.edi = 0u;
    W32(c.esp + 0x10u, c.xmm[0].u[0]);
    W32(c.esp + 0x8u, c.xmm[0].u[0]);
    c.esi = 0u;
loc_00258F21:
    c.eax = R32(0x934248u);
    c.edi = c.edi + 1u;
    ua = c.edi; ub = c.eax;
    c.eax = 0x82DFEBu;
    if (ua < ub) {
        c.eax = R32(c.esi + 0x92DF94u);
    }
    Push(c, 0x7Fu);
    Push(c, c.eax);
    c.edx = c.esp + 0x28u;
    Push(c, c.edx);
    CallAt(c, 0x001EED80, 0x00258F43);
    c.eax = c.esp + 0x2Cu;
    Push(c, c.eax);
    W8(c.esp + 0xAFu, uint8_t(0x0u));
    CallAt(c, 0x001EF056, 0x00258F55);
    FstpF(c, c.esp + c.esi + 0x24u);
    c.esi = c.esi + 0x4u;
    c.esp = c.esp + 0x10u;
    if (int32_t(c.esi) < int32_t(0xCu)) goto loc_00258F21;
    ua = R32(0x934248u); ub = 0x4u;
    c.eax = 0x82DFEBu;
    if (ua > ub) {
        c.eax = R32(0x92DFA0u);
    }
    Push(c, 0x7Fu);
    Push(c, c.eax);
    c.ecx = c.esp + 0x28u;
    Push(c, c.ecx);
    CallAt(c, 0x001EED80, 0x00258F84);
    c.edx = c.esp + 0x2Cu;
    Push(c, c.edx);
    W8(c.esp + 0xAFu, uint8_t(0x0u));
    CallAt(c, 0x001EF056, 0x00258F96);
    FstpF(c, c.esp + 0x1Cu);
    c.edi = R32(c.esp + 0xB4u);
    c.esp = c.esp + 0x10u;
    c.ecx = c.esp + 0x14u;
    c.eax = c.edi;
    CallAt(c, 0x0024EEC0, 0x00258FAF);
    c.eax = c.esp + 0x8u;
    c.edx = c.edi;
    CallAt(c, 0x0024EBF0, 0x00258FBA);
    CallAt(c, 0x002D7FE0, 0x00258FBF);
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.esp = c.esp + 0x98u;
    return Ret(c);
}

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

// Cvar_WriteSetCommands (0029BE80): a "set name "value"" line written to the file (argument) for every cvar other
// than cl_cdkey without the flags 0x12C0 (best name from what it writes: it is the non-archived counterpart of
// Cvar_WriteVariables)
void Cvar_WriteSetCommands(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0x400u;
    Push(c, c.ebx);
    c.ebx = R32(0x93FCECu);
    ua = c.ebx;
    Push(c, c.ebp);
    c.ebp = R32(c.esp + 0x40Cu);
    if (ua == 0) goto loc_0029BEFA;
    Push(c, c.esi);
    Push(c, c.edi);
    goto loc_0029BEA0;
loc_0029BEA0:
    c.eax = R32(c.ebx);
    if (c.eax != 0) {
        Push(c, 0x1869Fu);
        Push(c, 0x837A8Cu);
        Push(c, c.eax);
        CallAt(c, 0x000441C0, 0x0029BEB6);
        c.esp = c.esp + 0xCu;
        if (c.eax == 0) goto loc_0029BEF1;
    }
    if ((R32(c.ebx + 0x10u) & 0x12C0u) != 0) goto loc_0029BEF1;
    c.eax = R32(c.ebx + 0x8u);
    c.ecx = R32(c.ebx);
    Push(c, c.eax);
    Push(c, c.ecx);
    Push(c, 0x837A6Cu);
    c.esi = 0x400u;
    c.edi = c.esp + 0x1Cu;
    CallAt(c, 0x002A9460, 0x0029BEE0);
    c.edx = c.edi;
    Push(c, c.edx);
    Push(c, 0x82DDD4u);
    Push(c, c.ebp);
    CallAt(c, 0x0029AAC0, 0x0029BEEE);
    c.esp = c.esp + 0x18u;
loc_0029BEF1:
    c.ebx = R32(c.ebx + 0x24u);
    if (c.ebx != 0) goto loc_0029BEA0;
    c.edi = Pop(c);
    c.esi = Pop(c);
loc_0029BEFA:
    c.ebp = Pop(c);
    c.ebx = Pop(c);
    c.esp = c.esp + 0x400u;
    return Ret(c);
}

// Cvar_WriteVariables (0029BF10): Q3's Cvar_WriteVariables: a "seta name "value"" line (the latched string when
// there is one) written to the file for every archived cvar (flag 1) other than cl_cdkey
void Cvar_WriteVariables(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0x400u;
    Push(c, c.ebp);
    c.ebp = R32(0x93FCECu);
    if (c.ebp == 0) goto loc_0029BF96;
    Push(c, c.esi);
    Push(c, c.edi);
loc_0029BF23:
    c.eax = R32(c.ebp);
    if (c.eax != 0) {
        Push(c, 0x1869Fu);
        Push(c, 0x837A8Cu);
        Push(c, c.eax);
        CallAt(c, 0x000441C0, 0x0029BF3A);
        c.esp = c.esp + 0xCu;
        if (c.eax == 0) goto loc_0029BF8D;
    }
    if ((uint32_t(R8(c.ebp + 0x10u)) & 0x1u) == 0) goto loc_0029BF8D;
    c.eax = R32(c.ebp + 0xCu);
    ua = c.eax;
    c.edi = c.esp + 0xCu;
    c.esi = 0x400u;
    if (ua != 0) {
        Push(c, c.eax);
        c.eax = R32(c.ebp);
        Push(c, c.eax);
        goto loc_0029BF66;
    }
    c.ecx = R32(c.ebp + 0x4u);
    c.edx = R32(c.ebp);
    Push(c, c.ecx);
    Push(c, c.edx);
loc_0029BF66:
    Push(c, 0x837A7Cu);
    CallAt(c, 0x002A9460, 0x0029BF70);
    c.ecx = R32(c.esp + 0x41Cu);
    c.esp = c.esp + 0xCu;
    c.eax = c.esp + 0xCu;
    Push(c, c.eax);
    Push(c, 0x82DDD4u);
    Push(c, c.ecx);
    CallAt(c, 0x0029AAC0, 0x0029BF8A);
    c.esp = c.esp + 0xCu;
loc_0029BF8D:
    c.ebp = R32(c.ebp + 0x24u);
    if (c.ebp != 0) goto loc_0029BF23;
    c.edi = Pop(c);
    c.esi = Pop(c);
loc_0029BF96:
    c.ebp = Pop(c);
    c.esp = c.esp + 0x400u;
    return Ret(c);
}

// FS_FOpenFileAppend (0029D1F0): Q3's FS_FOpenFileAppend: a free handle ("FS_HandleForFile: none free" when none),
// its name copied, the path built (0x297EF0) and created (0x295EB0), the file opened "ab"; returns the handle, 0 on
// failure
void FS_FOpenFileAppend(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0x80u;
    Push(c, c.ebp);
    c.ecx = 0u;
    c.eax = 0x9478C0u;
    Push(c, c.edi);
loc_0029D200:
    if (R32(c.eax) == 0x0u) goto loc_0029D28A;
    c.eax = c.eax + 0x120u;
    c.ecx = c.ecx + 1u;
    if (int32_t(c.eax) < int32_t(0x947B00u)) goto loc_0029D200;
    Push(c, 0x8380D4u);
    Push(c, 0x1u);
    CallAt(c, 0x002938F0, 0x0029D222);
    c.esp = c.esp + 0x8u;
    c.ebp = c.ebp | 0xFFFFFFFFu;
loc_0029D228:
    Push(c, c.esi);
    c.edi = c.ebp + c.ebp * 8;
    c.edi = c.edi << 5u;
    Push(c, 0xFFu);
    c.esi = c.edi + 0x9477C0u;
    Push(c, c.ebx);
    Push(c, c.esi);
    W32(c.edi + 0x9477B8u, 0x0u);
    CallAt(c, 0x001EED80, 0x0029D24C);
    c.ecx = R32(0x947798u);
    Push(c, 0x0u);
    c.eax = c.esp + 0x1Cu;
    Push(c, c.eax);
    W8(c.esi + 0xFFu, uint8_t(0x0u));
    c.ecx = R32(c.ecx + 0x4u);
    Push(c, c.ebx);
    c.eax = 0x93FC30u;
    CallAt(c, 0x00297EF0, 0x0029D26E);
    c.esp = c.esp + 0x18u;
    c.esi = c.esp + 0xCu;
    CallAt(c, 0x00295EB0, 0x0029D27A);
    ua = c.eax;
    c.esi = Pop(c);
    if (ua == 0) goto loc_0029D28F;
    c.edi = Pop(c);
    c.eax = 0u;
    c.ebp = Pop(c);
    c.esp = c.esp + 0x80u;
    return Ret(c);
loc_0029D28A:
    c.ebp = c.ecx + 0x1u;
    goto loc_0029D228;
loc_0029D28F:
    c.edx = c.esp + 0x8u;
    Push(c, 0x83800Cu);
    Push(c, c.edx);
    CallAt(c, 0x001EFFB3, 0x0029D29E);
    c.esp = c.esp + 0x8u;
    ua = c.eax;
    W32(c.edi + 0x9477A0u, c.eax);
    W32(c.edi + 0x9477A8u, 0x0u);
    if (ua == 0) {
        c.ebp = 0u;
    }
    c.edi = Pop(c);
    c.eax = c.ebp;
    c.ebp = Pop(c);
    c.esp = c.esp + 0x80u;
    return Ret(c);
}

// FS_FOpenFileWrite (0029D3C0): Q3's FS_FOpenFileWrite: a free handle ("FS_HandleForFile: none free" when none), the
// path built (0x297EF0) and created (0x295EB0), the file opened "wb" and its name copied; returns the handle, 0 on
// failure
void FS_FOpenFileWrite(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0x80u;
    Push(c, c.ebp);
    Push(c, c.esi);
    c.ecx = 0u;
    c.eax = 0x9478C0u;
    Push(c, c.edi);
loc_0029D3D0:
    if (R32(c.eax) == 0x0u) goto loc_0029D43C;
    c.eax = c.eax + 0x120u;
    c.ecx = c.ecx + 1u;
    if (int32_t(c.eax) < int32_t(0x947B00u)) goto loc_0029D3D0;
    Push(c, 0x8380D4u);
    Push(c, 0x1u);
    CallAt(c, 0x002938F0, 0x0029D3EE);
    c.esp = c.esp + 0x8u;
    c.ebp = c.ebp | 0xFFFFFFFFu;
loc_0029D3F4:
    c.ecx = R32(0x947798u);
    c.edi = c.ebp + c.ebp * 8;
    Push(c, 0x0u);
    c.eax = c.esp + 0x10u;
    Push(c, c.eax);
    c.edi = c.edi << 5u;
    W32(c.edi + 0x9477B8u, 0x0u);
    c.ecx = R32(c.ecx + 0x4u);
    Push(c, c.ebx);
    c.eax = 0x93FC30u;
    CallAt(c, 0x00297EF0, 0x0029D420);
    c.esp = c.esp + 0xCu;
    c.esi = c.esp + 0xCu;
    CallAt(c, 0x00295EB0, 0x0029D42C);
    if (c.eax == 0) goto loc_0029D441;
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.eax = 0u;
    c.ebp = Pop(c);
    c.esp = c.esp + 0x80u;
    return Ret(c);
loc_0029D43C:
    c.ebp = c.ecx + 0x1u;
    goto loc_0029D3F4;
loc_0029D441:
    c.edx = c.esp + 0xCu;
    Push(c, 0x83805Cu);
    Push(c, c.edx);
    CallAt(c, 0x001EFFB3, 0x0029D450);
    Push(c, 0xFFu);
    c.esi = c.edi + 0x9477C0u;
    Push(c, c.ebx);
    Push(c, c.esi);
    W32(c.edi + 0x9477A0u, c.eax);
    CallAt(c, 0x001EED80, 0x0029D468);
    W8(c.esi + 0xFFu, uint8_t(0x0u));
    c.eax = R32(c.edi + 0x9477A0u);
    c.esp = c.esp + 0x14u;
    ua = c.eax;
    W32(c.edi + 0x9477A8u, 0x0u);
    if (ua == 0) {
        c.ebp = 0u;
    }
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.eax = c.ebp;
    c.ebp = Pop(c);
    c.esp = c.esp + 0x80u;
    return Ret(c);
}

// Winding_Print (002AB290): Q3's pw: every point of a winding (ebx, count at +0) printed as "(%5.1f, %5.1f, %5.1f)"
// (in: EBX, ECX)
void Winding_Print(X86Context& c) {
    c.eax = R32(c.ebx);
    Push(c, c.edi);
    c.edi = 0u;
    if (int32_t(c.eax) <= 0) goto loc_002AB2CE;
    Push(c, c.esi);
    c.esi = c.ebx + 0x8u;
    c.ecx = c.ecx;
loc_002AB2A0:
    x87_push(c, double(F(c.esi + 0x4u)));
    c.esp = c.esp - 0x18u;
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<double>(ea) = ST(c, 0); x87_pop(c); }
    x87_push(c, double(F(c.esi)));
    { uint32_t ea = (uint32_t)(c.esp + 0x8u); kernel::G<double>(ea) = ST(c, 0); x87_pop(c); }
    x87_push(c, double(F(c.esi + 0xFFFFFFFCu)));
    { uint32_t ea = (uint32_t)(c.esp); kernel::G<double>(ea) = ST(c, 0); x87_pop(c); }
    Push(c, 0x833EF4u);
    CallAt(c, 0x001EFC4D, 0x002AB2C0);
    c.eax = R32(c.ebx);
    c.esp = c.esp + 0x1Cu;
    c.edi = c.edi + 1u;
    c.esi = c.esi + 0xCu;
    if (int32_t(c.edi) < int32_t(c.eax)) goto loc_002AB2A0;
    c.esi = Pop(c);
loc_002AB2CE:
    c.edi = Pop(c);
    return Ret(c);
}

// Path_InitAfterLoad (002C0B80): the path data (esi) relocated after its load (0x2B9870) with the path loading flags
// set; 0 when g_connectpaths is set or the node table (+0x194) is missing or not version 9; else each of its entries
// rebased onto its data (+0x18 pointers, +0x1C base), 1 (in: ESI, EDI)
void Path_InitAfterLoad(X86Context& c) {
    c.ecx = c.esi;
    CallAt(c, 0x002B9870, 0x002C0B87);
    Push(c, 0x0u);
    Push(c, 0x82E098u);
    Push(c, 0x833A4Cu);
    W8(0x986015u, uint8_t(0x0u));
    W8(0x986014u, uint8_t(0x1u));
    W8(0x986016u, uint8_t(0x0u));
    CallAt(c, 0x0029C2D0, 0x002C0BAD);
    LoadSS(c, 0, R32(c.eax + 0x1Cu));
    c.esp = c.esp + 0xCu;
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_002C0BD1;
    c.ecx = R32(c.esi + 0x194u);
    if (c.ecx == 0) goto loc_002C0BD1;
    if (R32(c.ecx) == 0x9u) goto loc_002C0BD4;
loc_002C0BD1:
    SetLow8(c.eax, 0u);
    return Ret(c);
loc_002C0BD4:
    c.edx = R32(c.ecx + 0xCu);
    c.eax = 0u;
    if (int32_t(c.edx) <= 0) goto loc_002C0C05;
    Push(c, c.edi);
    c.edi = c.edi;
loc_002C0BE0:
    c.ecx = R32(c.esi + 0x194u);
    c.edx = R32(c.ecx + 0x18u);
    c.ecx = R32(c.ecx + 0x1Cu);
    c.edi = R32(c.edx + c.eax * 4);
    c.edx = c.edx + c.eax * 4;
    c.edi = c.edi + c.ecx;
    W32(c.edx, c.edi);
    c.edx = R32(c.esi + 0x194u);
    c.ecx = R32(c.edx + 0xCu);
    c.eax = c.eax + 1u;
    if (int32_t(c.eax) < int32_t(c.ecx)) goto loc_002C0BE0;
    c.edi = Pop(c);
loc_002C0C05:
    W8(0x986014u, uint8_t(0x0u));
    SetLow8(c.eax, 0x1u);
    return Ret(c);
}

// Cbuf_ExecuteText (002C63A0): Q3's Cbuf_ExecuteText: when 0 the text run now (its length set and 0x2C6140 called,
// else Cbuf_Execute), 1 inserted (0x2AAB40), 2 appended (Cbuf_AddText), else "Cbuf_ExecuteText: bad exec_when" (in:
// ECX)
void Cbuf_ExecuteText(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.esp + 0x4u);
    ua = c.eax; ub = 0x0u;
    c.eax = c.eax - 0x0u;
    if (ua != ub) {
        c.eax = c.eax - 1u;
        if (c.eax != 0) {
            c.eax = c.eax - 1u;
            if (c.eax != 0) {
                W32(c.esp + 0x8u, 0x833CF4u);
                W32(c.esp + 0x4u, 0x0u);
                return Jump(c, 0x002938F0);
            }
            c.eax = R32(c.esp + 0x8u);
            return Jump(c, 0x002AABB0);
        }
        c.eax = R32(c.esp + 0x8u);
        return Jump(c, 0x002AAB40);
    }
    Push(c, c.ebx);
    c.ebx = R32(c.esp + 0xCu);
    if (c.ebx == 0) goto loc_002C63FA;
    c.eax = c.ebx;
    c.edx = c.eax + 0x1u;
loc_002C63E4:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));
    c.eax = c.eax + 1u;
    if ((c.ecx & 0xFF) != 0) goto loc_002C63E4;
    ua = c.eax; ub = c.edx;
    c.eax = c.eax - c.edx;
    W32(c.esp + 0x8u, c.eax);
    if (ua == ub) goto loc_002C63FA;
    CallAt(c, 0x002C6140, 0x002C63F8);
    c.ebx = Pop(c);
    return Ret(c);
loc_002C63FA:
    c.ebx = Pop(c);
    return Jump(c, 0x002C62B0);
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00223040) { decomp::FS_DirectoryHasFiles(ctx); }
DECOMP_FUNC(0024F590) { decomp::G_LoadVehicleFiles(ctx); }
DECOMP_FUNC(00250780) { decomp::G_LoadLocDmgTables(ctx); }
DECOMP_FUNC(00258CE0) { decomp::RespawnItem(ctx); }
DECOMP_FUNC(00258EB0) { decomp::Cmd_SetViewpos_f(ctx); }
DECOMP_FUNC(0029A5C0) { decomp::FS_Shutdown(ctx); }
DECOMP_FUNC(0029BE80) { decomp::Cvar_WriteSetCommands(ctx); }
DECOMP_FUNC(0029BF10) { decomp::Cvar_WriteVariables(ctx); }
DECOMP_FUNC(0029D1F0) { decomp::FS_FOpenFileAppend(ctx); }
DECOMP_FUNC(0029D3C0) { decomp::FS_FOpenFileWrite(ctx); }
DECOMP_FUNC(002AB290) { decomp::Winding_Print(ctx); }
DECOMP_FUNC(002C0B80) { decomp::Path_InitAfterLoad(ctx); }
DECOMP_FUNC(002C63A0) { decomp::Cbuf_ExecuteText(ctx); }
