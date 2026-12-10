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
#include "decomp/regs.h"

namespace decomp {
namespace {

using namespace decomp::regs;

// Hunk_AllocShared (00296FF0): the one shared hunk block (0x95F59C) handed to a new user (the argument, kept at
// 0x95F5A0, the old user stored at ebx): made the first time (Z_Malloc of eax bytes, "hunk", common.cpp line 0xCF4)
// and zeroed; 0 for a size not above 0 (in: EAX, EBX)
void Hunk_AllocShared(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebp);
    c.ebp = R32(c.esp + 0x8u);
    Push(c, c.esi);
    c.esi = c.eax;
    if (int32_t(c.esi) <= 0) {
        c.esi = Pop(c);
        c.eax = 0u;
        c.ebp = Pop(c);
        return Ret(c);
    }
    c.edx = R32(0x95F59Cu);
    if (c.edx != 0) {
        c.eax = R32(0x95F5A0u);
        ua = c.eax;
        W32(c.ebx, c.eax);
        if (ua != 0) goto loc_00297061;
        c.esi = Pop(c);
        W32(0x95F5A0u, c.ebp);
        c.eax = c.edx;
        c.ebp = Pop(c);
        return Ret(c);
    }
    Push(c, c.edi);
    Push(c, 0xCF4u);
    Push(c, 0x837B7Cu);
    Push(c, 0x83534Cu);
    Push(c, c.esi);
    CallAt(c, 0x00042C20, 0x00297037);
    c.edx = c.eax;
    c.ecx = c.esi;
    c.ecx = c.ecx >> 2u;
    c.eax = 0u;
    c.edi = c.edx;
    x86_rep_stos(c, kernel::g_base, 4);
    c.esp = c.esp + 0x10u;
    c.ecx = c.esi;
    c.ecx = c.ecx & 0x3u;
    x86_rep_stos(c, kernel::g_base, 1);
    W32(0x95F59Cu, c.edx);
    W32(c.ebx, 0x0u);
    c.edi = Pop(c);
    W32(0x95F5A0u, c.ebp);
loc_00297061:
    c.esi = Pop(c);
    c.eax = c.edx;
    c.ebp = Pop(c);
    return Ret(c);
}

// Com_GetEvent (0029C700): Q3's Com_GetEvent: the next pushed event (64 at 0x940400, 0x18 bytes) copied to esi, else
// the next real one (0x299890); esi returned (in: ESI)
void Com_GetEvent(X86Context& c) {
    c.eax = R32(0x95F58Cu);
    c.ecx = R32(0x95F588u);
    c.esp = c.esp - 0x18u;
    if (int32_t(c.ecx) > int32_t(c.eax)) {
        c.eax = c.eax + 1u;
        W32(0x95F58Cu, c.eax);
        c.eax = c.eax - 1u;
        c.eax = c.eax & 0x3Fu;
        c.eax = c.eax + c.eax * 2;
        c.ecx = c.eax * 8 + 0x940400u;
        c.eax = R32(c.ecx);
        c.edx = c.esi;
        W32(c.edx, c.eax);
        c.eax = R32(c.ecx + 0x4u);
        W32(c.edx + 0x4u, c.eax);
        c.eax = R32(c.ecx + 0x8u);
        W32(c.edx + 0x8u, c.eax);
        c.eax = R32(c.ecx + 0xCu);
        W32(c.edx + 0xCu, c.eax);
        c.eax = R32(c.ecx + 0x10u);
        W32(c.edx + 0x10u, c.eax);
        c.ecx = R32(c.ecx + 0x14u);
        W32(c.edx + 0x14u, c.ecx);
        c.eax = c.esi;
        c.esp = c.esp + 0x18u;
        return Ret(c);
    }
    Push(c, c.ebx);
    c.ebx = c.esp + 0x4u;
    CallAt(c, 0x00299890, 0x0029C75A);
    c.ecx = R32(c.eax);
    c.edx = c.esi;
    W32(c.edx, c.ecx);
    c.ecx = R32(c.eax + 0x4u);
    W32(c.edx + 0x4u, c.ecx);
    c.ecx = R32(c.eax + 0x8u);
    W32(c.edx + 0x8u, c.ecx);
    c.ecx = R32(c.eax + 0xCu);
    W32(c.edx + 0xCu, c.ecx);
    c.ecx = R32(c.eax + 0x10u);
    W32(c.edx + 0x10u, c.ecx);
    c.eax = R32(c.eax + 0x14u);
    W32(c.edx + 0x14u, c.eax);
    c.ebx = Pop(c);
    c.eax = c.esi;
    c.esp = c.esp + 0x18u;
    return Ret(c);
}

// Com_InitJournal (0029FE70): Q3's Com_InitJournaling: the journal cvar made (Cvar_Get "journal"); 1 opens
// journal.dat and journaldata.dat for writing (0x29D3C0), 2 for reading (0x29CDE0); when either failed both cleared
// and com_journal set to 0
void Com_InitJournal(X86Context& c) {
    Push(c, 0x837D68u);
    CallAt(c, 0x0029E930, 0x0029FE7A);
    Push(c, 0x10u);
    Push(c, 0x82E098u);
    Push(c, 0x837D68u);
    CallAt(c, 0x0029C2D0, 0x0029FE8B);
    W32(0x940A00u, c.eax);
    c.eax = R32(c.eax + 0x20u);
    c.esp = c.esp + 0x10u;
    if (c.eax == 0) goto loc_0029FF41;
    if (c.eax == 0x1u) {
        Push(c, c.ebx);
        c.ebx = 0x838094u;
        CallAt(c, 0x0029D3C0, 0x0029FEAE);
        c.ebx = 0x838084u;
        W32(0x93FCE0u, c.eax);
        CallAt(c, 0x0029D3C0, 0x0029FEBD);
        W32(0x93FCD4u, c.eax);
        c.ebx = Pop(c);
        goto loc_0029FF07;
    }
    if (c.eax != 0x2u) goto loc_0029FF07;
    Push(c, 0x0u);
    Push(c, 0x1u);
    Push(c, 0x93FCE0u);
    Push(c, 0x838094u);
    W32(0x940280u, 0x1u);
    CallAt(c, 0x0029CDE0, 0x0029FEE7);
    Push(c, 0x0u);
    Push(c, 0x1u);
    Push(c, 0x93FCD4u);
    Push(c, 0x838084u);
    W32(0x940280u, 0x1u);
    CallAt(c, 0x0029CDE0, 0x0029FF04);
    c.esp = c.esp + 0x20u;
loc_0029FF07:
    c.eax = R32(0x93FCE0u);
    if (c.eax != 0) {
        c.eax = R32(0x93FCD4u);
        if (c.eax != 0) goto loc_0029FF41;
    }
    Push(c, 0x1u);
    Push(c, 0x82E098u);
    Push(c, 0x837D5Cu);
    CallAt(c, 0x0029C030, 0x0029FF2A);
    c.esp = c.esp + 0xCu;
    W32(0x93FCE0u, 0x0u);
    W32(0x93FCD4u, 0x0u);
loc_0029FF41:
    return Ret(c);
}

// FS_InitFilesystem (002A3490): Q3's FS_InitFilesystem: the startup variables fs_cdpath, fs_basepath, fs_homepath,
// fs_game, fs_copyfiles, fs_restrict, fs_usewolf and cl_language taken, the localisation cvars made (Loc_InitCvars),
// the file system started (0x2A1C50), default.cfg checked (an error when missing), and the last valid base and game
// paths kept (0x940360, 0x947718)
void FS_InitFilesystem(X86Context& c) {
    Push(c, 0x837EC0u);
    CallAt(c, 0x0029E930, 0x002A349A);
    Push(c, 0x837EB4u);
    CallAt(c, 0x0029E930, 0x002A34A4);
    Push(c, 0x837E9Cu);
    CallAt(c, 0x0029E930, 0x002A34AE);
    Push(c, 0x837E94u);
    CallAt(c, 0x0029E930, 0x002A34B8);
    Push(c, 0x837ECCu);
    CallAt(c, 0x0029E930, 0x002A34C2);
    Push(c, 0x837E88u);
    CallAt(c, 0x0029E930, 0x002A34CC);
    Push(c, 0x837E68u);
    CallAt(c, 0x0029E930, 0x002A34D6);
    Push(c, 0x83349Cu);
    CallAt(c, 0x0029E930, 0x002A34E0);
    CallAt(c, 0x002C5BB0, 0x002A34E5);
    Push(c, 0x82DFEBu);
    CallAt(c, 0x002A1C50, 0x002A34EF);
    Push(c, 0x0u);
    Push(c, 0x837E5Cu);
    CallAt(c, 0x002A1FD0, 0x002A34FB);
    c.esp = c.esp + 0x2Cu;
    if (int32_t(c.eax) <= 0) {
        Push(c, 0x837E5Cu);
        Push(c, 0x837E10u);
        Push(c, 0x0u);
        CallAt(c, 0x002938F0, 0x002A3513);
        c.esp = c.esp + 0xCu;
    }
    c.eax = R32(0x9403E4u);
    c.ecx = R32(c.eax + 0x4u);
    Push(c, c.edi);
    Push(c, 0x7Fu);
    Push(c, c.ecx);
    Push(c, 0x940360u);
    CallAt(c, 0x001EED80, 0x002A352C);
    c.edx = R32(0x940A08u);
    W8(0x9403DFu, uint8_t(0x0u));
    c.eax = R32(c.edx + 0x4u);
    Push(c, 0x7Fu);
    Push(c, c.eax);
    Push(c, 0x947718u);
    CallAt(c, 0x001EED80, 0x002A3549);
    c.ecx = 0x20u;
    c.eax = 0u;
    c.edi = 0x940200u;
    c.esp = c.esp + 0x18u;
    x86_rep_stos(c, kernel::g_base, 4);
    W8(0x947797u, uint8_t(0x0u));
    c.edi = Pop(c);
    return Ret(c);
}

// Shake_Construct (002A3730): a shake or rumble component (esi, vtable 0x8376D0) filled from its many arguments
// (delay, times, scales, the squared radii and flags) and its first update run (0x2A3570) (ret 0x40) (in: ESI, XMM0,
// ECX)
void Shake_Construct(X86Context& c) {
    c.edx = R32(c.esp + 0x4u);
    c.eax = 0u;
    W32(c.esi + 0xCu, c.eax);
    W16(c.esi + 0x2Au, uint16_t((c.eax & 0xFFFF)));
    W32(c.esi + 0x20u, c.xmm[0].u[0]);
    c.xmm[0] = X86Xmm{};
    W32(c.esi + 0x24u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.esp + 0xCu));
    W32(c.esi + 0x2Cu, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.esp + 0x10u));
    W32(c.esi + 0x30u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.esp + 0x14u));
    W32(c.esi + 0x34u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.esp + 0x18u));
    W32(c.esi + 0x38u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.esp + 0x1Cu));
    W32(c.esi + 0x3Cu, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.esp + 0x20u));
    W32(c.esi + 0x40u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.esp + 0x24u));
    c.xmm[1] = c.xmm[0];
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];
    LoadSS(c, 0, R32(c.esp + 0x28u));
    W32(c.esi + 0x44u, c.xmm[1].u[0]);
    c.xmm[1] = c.xmm[0];
    W32(c.esi + 0x8u, c.ecx);
    c.ecx = R32(c.esp + 0x8u);
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];
    LoadSS(c, 0, R32(c.esp + 0x2Cu));
    W32(c.esi + 0xCu, c.edx);
    SetLow8(c.edx, uint32_t(R8(c.esp + 0x38u)));
    W32(c.esi + 0x4Cu, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.esp + 0x30u));
    W32(c.esi + 0x10u, c.ecx);
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x3Cu)));
    W8(c.esi + 0x58u, uint8_t((c.edx & 0xFF)));
    c.edx = R32(c.esp + 0x40u);
    W32(c.esi + 0x50u, c.xmm[0].u[0]);
    LoadSS(c, 0, R32(c.esp + 0x34u));
    W8(c.esi + 0x59u, uint8_t((c.ecx & 0xFF)));
    W32(c.esi + 0x14u, c.eax);
    W16(c.esi + 0x28u, uint16_t((c.eax & 0xFFFF)));
    W32(c.esi + 0x4u, c.eax);
    W16(c.esi + 0x2Au, uint16_t((c.eax & 0xFFFF)));
    W32(c.esi, 0x8376D0u);
    W32(c.esi + 0x48u, c.xmm[1].u[0]);
    W32(c.esi + 0x54u, c.xmm[0].u[0]);
    W32(c.esi + 0x5Cu, c.edx);
    W32(c.esi + 0x60u, c.eax);
    Push(c, c.eax);
    c.ecx = c.esi;
    W32(c.esi + 0x64u, c.eax);
    CallAt(c, 0x002A3570, 0x002A3815);
    c.eax = c.esi;
    return Ret(c, 0x40);
}

// FXCmd_Type8 (002A5EE0): an effects command of kind 8 made (FXCmd_Alloc): its name (+0xA8, up to 0x7F) and value
// (+0x128) set, the script string at 0x971908 copied to +0x1FC, no entity (+0x208 -1), then queued (0x298E90)
void FXCmd_Type8(X86Context& c) {
    c.esp = c.esp - 0x84u;
    Push(c, c.ebx);
    c.ebx = R32(0x95F5B4u);
    Push(c, c.esi);
    Push(c, c.edi);
    Push(c, 0xFFFFFFFFu);
    Push(c, c.eax);
    c.esi = c.ebx;
    CallAt(c, 0x002A5A40, 0x002A5EF9);
    c.eax = R32(c.ebx + 0x8D20u);
    c.esi = R32(c.eax);
    c.ecx = R32(c.esp + 0x94u);
    c.esi = c.esi | 0x1u;
    W32(c.eax, c.esi);
    W32(c.eax + 0xCu, R32(c.eax + 0xCu) & 0xFFFFFFFEu);
    Push(c, 0x7Fu);
    Push(c, c.ecx);
    c.edx = c.esp + 0x18u;
    Push(c, c.edx);
    W32(c.eax + 0x1B4u, 0x8u);
    CallAt(c, 0x001EED80, 0x002A5F28);
    c.eax = R32(c.ebx + 0x8D20u);
    W8(c.esp + 0x9Bu, uint8_t(0x0u));
    W32(c.eax, R32(c.eax) | 0x100u);
    W32(c.eax + 0xCu, R32(c.eax + 0xCu) & 0xFFFFFEFFu);
    c.edi = c.eax + 0xA8u;
    c.ecx = 0x20u;
    c.esi = c.esp + 0x1Cu;
    x86_rep_movs(c, kernel::g_base, 4);
    c.eax = R32(c.ebx + 0x8D20u);
    c.edi = R32(c.eax);
    c.ecx = R32(c.esp + 0xA4u);
    c.edi = c.edi | 0x200u;
    W32(c.eax, c.edi);
    c.esi = R32(c.eax + 0xCu);
    c.esi = c.esi & 0xFFFFFDFFu;
    c.esp = c.esp + 0xCu;
    W32(c.eax + 0xCu, c.esi);
    W32(c.eax + 0x128u, c.ecx);
    Push(c, 0x971908u);
    c.ecx = c.esp + 0x10u;
    CallAt(c, 0x0011D5E0, 0x002A5F8E);
    c.ecx = R32(c.ebx + 0x8D20u);
    c.edx = c.esp + 0xCu;
    Push(c, c.edx);
    c.ecx = c.ecx + 0x1FCu;
    CallAt(c, 0x0011D600, 0x002A5FA4);
    c.ecx = c.esp + 0xCu;
    CallAt(c, 0x0011D640, 0x002A5FAD);
    c.eax = R32(c.ebx + 0x8D20u);
    c.esi = c.ebx;
    W32(c.eax + 0x208u, 0xFFFFFFFFu);
    CallAt(c, 0x00298E90, 0x002A5FC4);
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebx = Pop(c);
    c.esp = c.esp + 0x84u;
    return Ret(c);
}

// FXCmd_Type5AtTransform (002A61F0): an effects command of kind 5 made (FXCmd_Alloc): its value (+0x12C) set, the
// script string at 0x971908 copied to +0x1FC, entity 0, the 12-word transform (the second argument) copied to +0x1C0
// and its +0x20 kept at +0x1B8, then queued (0x298E90)
void FXCmd_Type5AtTransform(X86Context& c) {
    Push(c, c.ebx);
    c.ebx = R32(0x95F5B4u);
    Push(c, c.ebp);
    c.ebp = R32(c.esp + 0x10u);
    Push(c, c.esi);
    Push(c, c.edi);
    Push(c, 0xFFFFFFFFu);
    Push(c, c.eax);
    c.esi = c.ebx;
    CallAt(c, 0x002A5A40, 0x002A6208);
    c.eax = R32(c.ebx + 0x8D20u);
    W32(c.eax, R32(c.eax) | 0x1u);
    W32(c.eax + 0xCu, R32(c.eax + 0xCu) & 0xFFFFFFFEu);
    W32(c.eax + 0x1B4u, 0x5u);
    c.eax = R32(c.ebx + 0x8D20u);
    W32(c.eax, R32(c.eax) | 0x400u);
    W32(c.eax + 0xCu, R32(c.eax + 0xCu) & 0xFFFFFBFFu);
    c.ecx = R32(c.esp + 0x14u);
    W32(c.eax + 0x12Cu, c.ecx);
    Push(c, 0x971908u);
    c.ecx = c.esp + 0x1Cu;
    CallAt(c, 0x0011D5E0, 0x002A624A);
    c.ecx = R32(c.ebx + 0x8D20u);
    c.edx = c.esp + 0x18u;
    Push(c, c.edx);
    c.ecx = c.ecx + 0x1FCu;
    CallAt(c, 0x0011D600, 0x002A6260);
    c.ecx = c.esp + 0x18u;
    CallAt(c, 0x0011D640, 0x002A6269);
    c.eax = R32(c.ebx + 0x8D20u);
    W32(c.eax + 0x208u, 0x0u);
    c.eax = R32(c.ebx + 0x8D20u);
    W8(c.eax + 0x20Cu, uint8_t(uint32_t(R8(c.eax + 0x20Cu)) | 0x4u));
    c.edi = R32(c.ebx + 0x8D20u);
    c.eax = c.eax + 0x20Cu;
    c.esi = c.ebp;
    c.edi = c.edi + 0x1C0u;
    c.ecx = 0xCu;
    x86_rep_movs(c, kernel::g_base, 4);
    c.eax = R32(c.ebx + 0x8D20u);
    c.edx = R32(c.eax);
    c.ebp = R32(c.ebp + 0x20u);
    c.edx = c.edx | 0x8u;
    W32(c.eax, c.edx);
    W32(c.eax + 0xCu, R32(c.eax + 0xCu) | 0x8u);
    c.esi = c.ebx;
    W32(c.eax + 0x1B8u, c.ebp);
    CallAt(c, 0x00298E90, 0x002A62C1);
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebp = Pop(c);
    c.ebx = Pop(c);
    return Ret(c);
}

// FXCmd_PlayWeaponSound (002A62D0): an effects command of kind 4 (a weapon sound) made (FXCmd_Alloc): its sound name
// (+0x18, up to 0x7F) and value (+0x128) set, the script string at 0x971908 copied to +0x1FC, no tag (+0x20E -1) and
// no entity (+0x208 -1), then queued (0x298E90)
void FXCmd_PlayWeaponSound(X86Context& c) {
    c.esp = c.esp - 0x84u;
    Push(c, c.ebx);
    c.ebx = R32(0x95F5B4u);
    Push(c, c.esi);
    Push(c, c.edi);
    Push(c, 0xFFFFFFFFu);
    Push(c, c.eax);
    c.esi = c.ebx;
    CallAt(c, 0x002A5A40, 0x002A62E9);
    c.eax = R32(c.ebx + 0x8D20u);
    c.esi = R32(c.eax);
    c.ecx = R32(c.esp + 0x94u);
    c.esi = c.esi | 0x1u;
    W32(c.eax, c.esi);
    W32(c.eax + 0xCu, R32(c.eax + 0xCu) & 0xFFFFFFFEu);
    Push(c, 0x7Fu);
    Push(c, c.ecx);
    c.edx = c.esp + 0x18u;
    Push(c, c.edx);
    W32(c.eax + 0x1B4u, 0x4u);
    CallAt(c, 0x001EED80, 0x002A6318);
    c.eax = R32(c.ebx + 0x8D20u);
    W8(c.esp + 0x9Bu, uint8_t(0x0u));
    W32(c.eax, R32(c.eax) | 0x80u);
    W32(c.eax + 0xCu, R32(c.eax + 0xCu) & 0xFFFFFF7Fu);
    c.edi = c.eax + 0x18u;
    c.ecx = 0x20u;
    c.esi = c.esp + 0x1Cu;
    x86_rep_movs(c, kernel::g_base, 4);
    c.eax = R32(c.ebx + 0x8D20u);
    c.edi = R32(c.eax);
    c.ecx = R32(c.esp + 0xA4u);
    c.edi = c.edi | 0x200u;
    W32(c.eax, c.edi);
    c.esi = R32(c.eax + 0xCu);
    c.esi = c.esi & 0xFFFFFDFFu;
    c.esp = c.esp + 0xCu;
    W32(c.eax + 0xCu, c.esi);
    W32(c.eax + 0x128u, c.ecx);
    Push(c, 0x971908u);
    c.ecx = c.esp + 0x10u;
    CallAt(c, 0x0011D5E0, 0x002A637B);
    c.ecx = R32(c.ebx + 0x8D20u);
    c.edx = c.esp + 0xCu;
    Push(c, c.edx);
    c.ecx = c.ecx + 0x1FCu;
    CallAt(c, 0x0011D600, 0x002A6391);
    c.ecx = c.esp + 0xCu;
    CallAt(c, 0x0011D640, 0x002A639A);
    c.eax = R32(c.ebx + 0x8D20u);
    W16(c.eax + 0x20Eu, uint16_t(0xFFFFu));
    c.ecx = R32(c.ebx + 0x8D20u);
    c.esi = c.ebx;
    W32(c.ecx + 0x208u, 0xFFFFFFFFu);
    CallAt(c, 0x00298E90, 0x002A63C0);
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebx = Pop(c);
    c.esp = c.esp + 0x84u;
    return Ret(c);
}

// FXCmd_Type2AtTransform (002A6AB0): an effects command of kind 2 made (FXCmd_Alloc): the script string at 0x971908
// copied to +0x1FC, the 12-word transform (the argument) copied to +0x1C0 and its +0x20 kept at +0x1B8, entity 3,
// then queued (0x298E90)
void FXCmd_Type2AtTransform(X86Context& c) {
    Push(c, c.ebx);
    c.ebx = R32(0x95F5B4u);
    Push(c, c.ebp);
    c.ebp = R32(c.esp + 0xCu);
    Push(c, c.esi);
    Push(c, c.edi);
    Push(c, 0xFFFFFFFFu);
    Push(c, c.eax);
    c.esi = c.ebx;
    CallAt(c, 0x002A5A40, 0x002A6AC8);
    c.eax = R32(c.ebx + 0x8D20u);
    W32(c.eax, R32(c.eax) | 0x1u);
    W32(c.eax + 0xCu, R32(c.eax + 0xCu) & 0xFFFFFFFEu);
    Push(c, 0x971908u);
    c.ecx = c.esp + 0x18u;
    W32(c.eax + 0x1B4u, 0x2u);
    CallAt(c, 0x0011D5E0, 0x002A6AED);
    c.ecx = c.esp + 0x14u;
    Push(c, c.ecx);
    c.ecx = R32(c.ebx + 0x8D20u);
    c.ecx = c.ecx + 0x1FCu;
    CallAt(c, 0x0011D600, 0x002A6B03);
    c.ecx = c.esp + 0x14u;
    CallAt(c, 0x0011D640, 0x002A6B0C);
    c.eax = R32(c.ebx + 0x8D20u);
    W8(c.eax + 0x20Cu, uint8_t(uint32_t(R8(c.eax + 0x20Cu)) | 0x4u));
    c.edi = R32(c.ebx + 0x8D20u);
    c.eax = c.eax + 0x20Cu;
    c.esi = c.ebp;
    c.edi = c.edi + 0x1C0u;
    c.ecx = 0xCu;
    x86_rep_movs(c, kernel::g_base, 4);
    c.eax = R32(c.ebx + 0x8D20u);
    c.edx = R32(c.eax);
    c.ebp = R32(c.ebp + 0x20u);
    c.edx = c.edx | 0x8u;
    W32(c.eax, c.edx);
    W32(c.eax + 0xCu, R32(c.eax + 0xCu) | 0x8u);
    W32(c.eax + 0x1B8u, c.ebp);
    c.edx = R32(c.ebx + 0x8D20u);
    c.esi = c.ebx;
    W32(c.edx + 0x208u, 0x3u);
    CallAt(c, 0x00298E90, 0x002A6B64);
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebp = Pop(c);
    c.ebx = Pop(c);
    return Ret(c);
}

// FXCmd_Type1AtTransform (002A6B70): unless the entity (eax) has a client (+0x23C) with +0x58C set: an effects
// command of kind 1 made (FXCmd_Alloc) with its value (+0xA4), the script string at 0x971908 copied to +0x1FC, the
// 12-word transform (the second argument) copied to +0x1C0, entity 2, then queued (0x298E90); else 0 (in: EAX)
void FXCmd_Type1AtTransform(X86Context& c) {
    Push(c, c.ecx);
    c.ecx = R32(c.eax + 0x23Cu);
    if (c.ecx == 0) goto loc_002A6B89;
    c.edx = R32(c.ecx + 0x58Cu);
    if (c.edx == 0) goto loc_002A6B89;
    c.eax = 0u;
    c.ecx = Pop(c);
    return Ret(c);
loc_002A6B89:
    Push(c, c.ebx);
    c.ebx = R32(0x95F5B4u);
    Push(c, c.esi);
    Push(c, c.edi);
    Push(c, 0xFFFFFFFFu);
    Push(c, c.eax);
    c.esi = c.ebx;
    CallAt(c, 0x002A5A40, 0x002A6B9C);
    c.eax = R32(c.ebx + 0x8D20u);
    W32(c.eax, R32(c.eax) | 0x1u);
    W32(c.eax + 0xCu, R32(c.eax + 0xCu) & 0xFFFFFFFEu);
    W32(c.eax + 0x1B4u, 0x1u);
    c.eax = R32(c.ebx + 0x8D20u);
    W32(c.eax, R32(c.eax) | 0x4u);
    W32(c.eax + 0xCu, R32(c.eax + 0xCu) & 0xFFFFFFFBu);
    c.ecx = R32(c.esp + 0x14u);
    W32(c.eax + 0xA4u, c.ecx);
    Push(c, 0x971908u);
    c.ecx = c.esp + 0x10u;
    CallAt(c, 0x0011D5E0, 0x002A6BD8);
    c.ecx = R32(c.ebx + 0x8D20u);
    c.edx = c.esp + 0xCu;
    Push(c, c.edx);
    c.ecx = c.ecx + 0x1FCu;
    CallAt(c, 0x0011D600, 0x002A6BEE);
    c.ecx = c.esp + 0xCu;
    CallAt(c, 0x0011D640, 0x002A6BF7);
    c.eax = R32(c.ebx + 0x8D20u);
    W8(c.eax + 0x20Cu, uint8_t(uint32_t(R8(c.eax + 0x20Cu)) | 0x4u));
    c.edi = R32(c.ebx + 0x8D20u);
    c.esi = R32(c.esp + 0x18u);
    c.eax = c.eax + 0x20Cu;
    c.edi = c.edi + 0x1C0u;
    c.ecx = 0xCu;
    x86_rep_movs(c, kernel::g_base, 4);
    c.eax = R32(c.ebx + 0x8D20u);
    c.esi = c.ebx;
    W32(c.eax + 0x208u, 0x2u);
    CallAt(c, 0x00298E90, 0x002A6C37);
    c.edi = Pop(c);
    c.esi = Pop(c);
    c.ebx = Pop(c);
    c.ecx = Pop(c);
    return Ret(c);
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00296FF0) { decomp::Hunk_AllocShared(ctx); }
DECOMP_FUNC(0029C700) { decomp::Com_GetEvent(ctx); }
DECOMP_FUNC(0029FE70) { decomp::Com_InitJournal(ctx); }
DECOMP_FUNC(002A3490) { decomp::FS_InitFilesystem(ctx); }
DECOMP_FUNC(002A3730) { decomp::Shake_Construct(ctx); }
DECOMP_FUNC(002A5EE0) { decomp::FXCmd_Type8(ctx); }
DECOMP_FUNC(002A61F0) { decomp::FXCmd_Type5AtTransform(ctx); }
DECOMP_FUNC(002A62D0) { decomp::FXCmd_PlayWeaponSound(ctx); }
DECOMP_FUNC(002A6AB0) { decomp::FXCmd_Type2AtTransform(ctx); }
DECOMP_FUNC(002A6B70) { decomp::FXCmd_Type1AtTransform(ctx); }
