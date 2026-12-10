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

// G_VehicleSpawnRecord (00260330): best name from what it does (the vehicle spawn's record set up, called from
// SP_script_vehicle): the entity's vehicle record (+0x248), else the first free one of the pool (0x95F694, 0x340
// bytes each, count 0x986000; "Hit max vehicles: Tell MikeA" when none) cleared and set up (vehicle def by name
// 0x2487D0, 0x25DAF0, Vehicle_InitRecord); unless the argument is set its collision map's model (0x24C2C0) taken and
// SV_SetBrushModel run, contents 0x800000 (0xA00000 with spawn flag 1); a vehicle whose def is type 3 flagged
// 0x200000 once and listed (0x960070, at most 32) (in: EAX)
void G_VehicleSpawnRecord(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebx);
    Push(c, c.esi);
    c.esi = c.eax;
    c.ebx = R32(c.esi + 0x248u);
    ua = c.ebx;
    Push(c, c.edi);
    if (ua != 0) goto loc_00260386;
    c.edx = uint32_t(R16(0x986000u));
    c.ecx = 0u;
    if (int32_t(c.edx) <= 0) goto loc_00260370;
    c.edi = R32(0x95F694u);
    c.eax = 0u;
loc_00260354:
    c.eax = uint32_t(int32_t(c.eax) * int32_t(0x340u));
    c.eax = c.eax + c.edi;
    c.ebx = c.eax;
    c.eax = R32(c.ebx + 0x170u);
    if (c.eax == 0) goto loc_00260370;
    c.ecx = c.ecx + 1u;
    c.eax = uint32_t(int32_t(int16_t((c.ecx & 0xFFFF))));
    if (int32_t(c.eax) < int32_t(c.edx)) goto loc_00260354;
loc_00260370:
    c.eax = uint32_t(int32_t(int16_t((c.ecx & 0xFFFF))));
    if (c.eax != c.edx) goto loc_00260386;
    Push(c, 0x839FECu);
    Push(c, 0x1u);
    CallAt(c, 0x002938F0, 0x00260383);
    c.esp = c.esp + 0x8u;
loc_00260386:
    c.eax = 0u;
    c.ecx = 0xD0u;
    c.edi = c.ebx;
    x86_rep_stos(c, kernel::g_base, 4);
    c.edi = R32(c.esp + 0x10u);
    W32(c.ebx + 0x1CCu, c.eax);
    W32(c.ebx + 0x204u, c.eax);
    W32(c.ebx + 0x208u, c.eax);
    W32(c.ebx + 0x200u, 0x1u);
    CallAt(c, 0x002487D0, 0x002603B6);
    c.ecx = c.esi;
    c.edi = c.eax;
    CallAt(c, 0x0025DAF0, 0x002603BF);
    Push(c, c.edi);
    c.eax = c.ebx;
    c.ecx = c.esi;
    CallAt(c, 0x0025A600, 0x002603C9);
    c.eax = R32(c.esp + 0x18u);
    c.esp = c.esp + 0x4u;
    if (c.eax != 0) goto loc_0026041B;
    c.ecx = R32(c.esi + 0x258u);
    c.eax = R32(c.ecx + 0x48u);
    Push(c, c.eax);
    CallAt(c, 0x0024C2C0, 0x002603E3);
    c.esp = c.esp + 0x4u;
    if (c.eax == 0) goto loc_0026041B;
    SetLow16(c.eax, uint32_t(R16(c.eax + 0x6u)));
    if ((c.eax & 0xFFFF) == 0) goto loc_0026041B;
    W16(c.esi + 0x6u, uint16_t((c.eax & 0xFFFF)));
    c.eax = c.esi;
    CallAt(c, 0x002D87A0, 0x002603FE);
    ua = uint32_t(R8(c.esi + 0x2A0u)); ub = 0x1u;
    W32(c.esi + 0x134u, 0x800000u);
    if ((ua & ub) == 0) goto loc_0026041B;
    W32(c.esi + 0x134u, 0xA00000u);
loc_0026041B:
    c.eax = R32(c.esi + 0x248u);
    if (c.eax == 0) goto loc_00260473;
    c.edx = uint32_t(int32_t(int16_t(uint32_t(R16(c.eax + 0x178u)))));
    c.eax = R32(c.edx * 4 + 0x950A28u);
    if (c.eax == 0) goto loc_00260473;
    if (uint32_t(R16(c.eax + 0x20u)) != 0x3u) goto loc_00260473;
    c.eax = R32(c.esi + 0x2A4u);
    if ((c.eax & 0x200000u) != 0) goto loc_00260473;
    c.eax = c.eax | 0x200000u;
    W32(c.esi + 0x2A4u, c.eax);
    c.eax = R32(0x960070u);
    ua = c.eax; ub = 0x20u;
    c.esi = R32(c.esi + 0x224u);
    if (int32_t(ua) >= int32_t(ub)) goto loc_00260473;
    W32(c.eax * 4 + 0x960074u, c.esi);
    W32(0x960070u, R32(0x960070u) + 1u);
loc_00260473:
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebx = Pop(c);
    return Ret(c);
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

// FS_FindOsPathForFile (0029CD40): best name from what it does: the file (ebx) looked for in each directory of the
// search paths (0x95F578, pure ones only when sv_pure is on) by opening its OS path "rb" (0x297EF0, fopen); on the
// first one found the file is closed and va("%s/%s", directory, file) returned; 0 when none
void FS_FindOsPathForFile(X86Context& c) {
    c.esp = c.esp - 0x80u;
    Push(c, c.esi);
    Push(c, c.edi);
    c.edi = R32(0x95F578u);
    if (c.edi == 0) goto loc_0029CDAF;
loc_0029CD52:
    c.eax = R32(c.edi + 0xCu);
    if (c.eax == 0) goto loc_0029CD77;
    c.ecx = R32(0x940A04u);
    c.edx = R32(c.ecx + 0x20u);
    if (c.edx != 0) goto loc_0029CDA9;
    if (c.eax == 0) goto loc_0029CD77;
    c.eax = R32(0x93F7FCu);
    c.edx = R32(c.edi + 0x10u);
    if (c.edx != R32(c.eax + 0x20u)) goto loc_0029CDA9;
loc_0029CD77:
    c.esi = R32(c.edi + 0x8u);
    if (c.esi == 0) goto loc_0029CDA9;
    Push(c, 0x0u);
    c.ecx = c.esp + 0xCu;
    Push(c, c.ecx);
    Push(c, c.ebx);
    c.eax = c.esi + 0x80u;
    c.ecx = c.esi;
    CallAt(c, 0x00297EF0, 0x0029CD93);
    c.edx = c.esp + 0x14u;
    Push(c, 0x838080u);
    Push(c, c.edx);
    CallAt(c, 0x001EFFB3, 0x0029CDA2);
    c.esp = c.esp + 0x14u;
    if (c.eax != 0) goto loc_0029CDBA;
loc_0029CDA9:
    c.edi = R32(c.edi);
    if (c.edi != 0) goto loc_0029CD52;
loc_0029CDAF:
    c.edi = Pop(c);
    c.eax = 0u;
    c.esi = Pop(c);
    c.esp = c.esp + 0x80u;
    return Ret(c);
loc_0029CDBA:
    Push(c, c.eax);
    CallAt(c, 0x001F0790, 0x0029CDC0);
    Push(c, c.ebx);
    c.esi = c.esi + 0x80u;
    Push(c, c.esi);
    Push(c, 0x833208u);
    CallAt(c, 0x002A93D0, 0x0029CDD2);
    c.esp = c.esp + 0x10u;
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.esp = c.esp + 0x80u;
    return Ret(c);
}

// Snd_RegisterSurfaceSounds (002B6B20): best name from what it does: for each of the 22 surface types (table
// 0x8D4D08: "bark" to "opaqueglass", "default" for the first) the sound named "prefix_surface" (prefix the argument,
// Com_sprintf "%s_%s") looked up (0xC5810) and its handle stored in the array (edi) (in: EAX)
void Snd_RegisterSurfaceSounds(X86Context& c) {
    c.esp = c.esp - 0x100u;
    Push(c, c.ebx);
    Push(c, c.ebp);
    c.ebp = R32(c.esp + 0x10Cu);
    Push(c, c.esi);
    c.esi = 0x8D4D18u;
    Push(c, c.edi);
    c.edi = c.eax;
    c.esi = c.esi - 0x10u;
    c.ebx = 0x8D4D18u;
loc_002B6B40:
    if (int32_t(c.ebx) <= int32_t(0x8D4D18u)) goto loc_002B6B54;
    if (int32_t(c.esi) >= int32_t(0x8D4E78u)) goto loc_002B6B54;
    c.eax = R32(c.esi);
    goto loc_002B6B59;
loc_002B6B54:
    c.eax = 0x831F70u;
loc_002B6B59:
    Push(c, c.eax);
    Push(c, c.ebp);
    c.eax = c.esp + 0x18u;
    Push(c, 0x82D7D0u);
    Push(c, c.eax);
    CallAt(c, 0x001EE901, 0x002B6B6A);
    c.ecx = c.esp + 0x20u;
    Push(c, c.ecx);
    CallAt(c, 0x000C5810, 0x002B6B74);
    W32(c.edi, c.eax);
    c.esi = c.esi + 0x10u;
    c.esp = c.esp + 0x14u;
    c.ebx = c.ebx + 0x10u;
    c.edi = c.edi + 0x4u;
    if (int32_t(c.esi) < int32_t(0x8D4E78u)) goto loc_002B6B40;
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebp = Pop(c);
    c.ebx = Pop(c);
    c.esp = c.esp + 0x100u;
    return Ret(c);
}

// Scr_FindBroFunc (002BA440): best name from what it does: the script node's (edi) name (+0x3C, text at +6) hashed
// (Com_HashKeyNoCase) and looked up in the 52 "BroFunc" entries (0x927170: hash, function); the function stored at
// +0x40, else "BroFunc: %s, NOT FOUND" formatted (into a buffer nothing reads), 0 stored there and 0 written to *ebx
// when ebx is set (in: EDI, EBX)
void Scr_FindBroFunc(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.edi + 0x3Cu);
    c.esp = c.esp - 0x80u;
    if (c.eax == 0) goto loc_002BA491;
    ua = c.eax;
    Push(c, c.esi);
    if (ua != 0) {
        c.esi = c.eax + 0x6u;
        goto loc_002BA459;
    }
    c.esi = 0u;
loc_002BA459:
    c.edx = c.esi;
    CallAt(c, 0x00292FE0, 0x002BA460);
    c.edx = 0x927170u;
    c.ecx = 0u;
loc_002BA467:
    if (c.eax == R32(c.edx)) goto loc_002BA4A2;
    c.ecx = c.ecx + 1u;
    c.edx = c.edx + 0x8u;
    if (int32_t(c.ecx) < int32_t(0x34u)) goto loc_002BA467;
    Push(c, c.esi);
    c.eax = c.esp + 0x8u;
    Push(c, 0x832320u);
    Push(c, c.eax);
    CallAt(c, 0x001EE901, 0x002BA484);
    c.esp = c.esp + 0xCu;
    c.edx = 0u;
loc_002BA489:
    ua = c.edx;
    c.esi = Pop(c);
    W32(c.edi + 0x40u, c.edx);
    if (ua != 0) goto loc_002BA49B;
loc_002BA491:
    if (c.ebx == 0) goto loc_002BA49B;
    W32(c.ebx, 0x0u);
loc_002BA49B:
    c.esp = c.esp + 0x80u;
    return Ret(c);
loc_002BA4A2:
    c.edx = R32(c.edx + 0x4u);
    goto loc_002BA489;
}

// CheckReloadStatus (002F3DE0): the name in SmokeDoggy's notes: with a server whose map (+0x28) is not the loaded
// one, the reload name (0x93EF68) and pending flag (0x929C00) cleared, 0; a pending restart runs SV_MapRestart(0),
// 1; a reload name runs the save it names (0x2A1FD0 twice, the save's map name, 0x2C8D60, Z_Free), then the restart
// (SV_MapRestart(1)) or, failing that, "spdevmap %s" with sv_cheats on else "spmap %s" queued
void CheckReloadStatus(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);
    c.ebp = c.esp;
    c.esp = c.esp & 0xFFFFFFF8u;
    c.esp = c.esp - 0x108u;
    c.eax = R32(0x927E8Cu);
    Push(c, c.ebx);
    Push(c, c.ebp);
    c.ebx = 0u;
    ua = c.eax; ub = c.ebx;
    Push(c, c.esi);
    Push(c, c.edi);
    if (ua == ub) goto loc_002F3E1C;
    c.eax = R32(c.eax + 0x28u);
    if (c.eax == R32(0x964CD8u)) goto loc_002F3E1C;
    W8(0x93EF68u, uint8_t((c.ebx & 0xFF)));
    W32(0x929C00u, c.ebx);
loc_002F3E12:
    c.eax = 0u;
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebp = Pop(c);
    c.ebx = Pop(c);
    c.esp = c.ebp;
    c.ebp = Pop(c);
    return Ret(c);
loc_002F3E1C:
    if (R32(0x929C00u) != c.ebx) {
        Push(c, c.ebx);
        CallAt(c, 0x002F2F50, 0x002F3E2A);
        c.esp = c.esp + 0x4u;
        c.eax = 0x1u;
        c.edi = Pop(c);
        c.esi = Pop(c);
        c.ebp = Pop(c);
        c.ebx = Pop(c);
        c.esp = c.ebp;
        c.ebp = Pop(c);
        return Ret(c);
    }
    if (uint32_t(R8(0x93EF68u)) == (c.ebx & 0xFF)) goto loc_002F3E12;
    c.eax = 0u;
loc_002F3E44:
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x93EF68u)));
    W8(c.esp + c.eax * 1 + 0x18u, uint8_t((c.ecx & 0xFF)));
    c.eax = c.eax + 1u;
    if ((c.ecx & 0xFF) != (c.ebx & 0xFF)) goto loc_002F3E44;
    c.ecx = c.esp + 0x18u;
    Push(c, c.ebx);
    Push(c, c.ecx);
    W8(0x93EF68u, uint8_t((c.ebx & 0xFF)));
    CallAt(c, 0x002A1FD0, 0x002F3E64);
    c.esp = c.esp + 0x8u;
    if (int32_t(c.eax) < 0) goto loc_002F3E12;
    c.edx = c.esp + 0x14u;
    Push(c, c.edx);
    c.eax = c.esp + 0x1Cu;
    Push(c, c.eax);
    CallAt(c, 0x002A1FD0, 0x002F3E7A);
    c.ebp = R32(c.esp + 0x1Cu);
    c.ecx = uint32_t(R8(c.ebp + 0x4u));
    c.edx = c.ecx;
    c.ecx = c.ecx >> 2u;
    c.esi = c.ebp + 0x5u;
    c.edi = c.esp + 0xA0u;
    x86_rep_movs(c, kernel::g_base, 4);
    c.ecx = c.edx;
    c.ecx = c.ecx & 0x3u;
    x86_rep_movs(c, kernel::g_base, 1);
    c.eax = uint32_t(R8(c.ebp + 0x4u));
    W8(c.esp + c.eax * 1 + 0xA0u, uint8_t((c.ebx & 0xFF)));
    c.ebx = R32(0x95F4C4u);
    c.esp = c.esp + 0x8u;
    CallAt(c, 0x002C8D60, 0x002F3EB3);
    Push(c, c.ebp);
    CallAt(c, 0x000428D0, 0x002F3EB9);
    c.ecx = R32(0x93FCF0u);
    c.eax = R32(c.ecx + 0x20u);
    c.esp = c.esp + 0x4u;
    if (c.eax == 0) goto loc_002F3EF0;
    c.edx = R32(0x929C08u);
    c.eax = R32(c.edx + 0x4u);
    c.ecx = c.esp + 0x98u;
    CallAt(c, 0x002B00F0, 0x002F3EDE);
    if (c.eax != 0) goto loc_002F3EF0;
    Push(c, 0x1u);
    CallAt(c, 0x002F2F50, 0x002F3EE9);
    c.esp = c.esp + 0x4u;
    if (c.eax != 0) goto loc_002F3F2B;
loc_002F3EF0:
    Push(c, 0x8340D0u);
    CallAt(c, 0x00299710, 0x002F3EFA);
    c.esp = c.esp + 0x4u;
    if (c.eax == 0) goto loc_002F3F14;
    c.ecx = R32(c.eax + 0x20u);
    if (c.ecx == 0) goto loc_002F3F14;
    c.eax = c.esp + 0x18u;
    Push(c, c.eax);
    Push(c, 0x832F98u);
    goto loc_002F3F1E;
loc_002F3F14:
    c.ecx = c.esp + 0x18u;
    Push(c, c.ecx);
    Push(c, 0x832F8Cu);
loc_002F3F1E:
    CallAt(c, 0x002A93D0, 0x002F3F23);
    c.esp = c.esp + 0x8u;
    CallAt(c, 0x002AABB0, 0x002F3F2B);
loc_002F3F2B:
    c.edi = Pop(c);
    c.eax = 0x1u;
    c.esi = Pop(c);
    c.ebp = Pop(c);
    c.ebx = Pop(c);
    c.esp = c.ebp;
    c.ebp = Pop(c);
    return Ret(c);
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00260330) { decomp::G_VehicleSpawnRecord(ctx); }
DECOMP_FUNC(0028C910) { decomp::Stream_PrintSlotMap(ctx); }
DECOMP_FUNC(0029A6C0) { decomp::FS_FindFileInSearchPaths(ctx); }
DECOMP_FUNC(0029CD40) { decomp::FS_FindOsPathForFile(ctx); }
DECOMP_FUNC(002B6B20) { decomp::Snd_RegisterSurfaceSounds(ctx); }
DECOMP_FUNC(002BA440) { decomp::Scr_FindBroFunc(ctx); }
DECOMP_FUNC(002F3DE0) { decomp::CheckReloadStatus(ctx); }
