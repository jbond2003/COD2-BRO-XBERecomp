// script / ORAN mission section, agent 1 round 73: oran level script functions (one per code shape; the functions of
// the same shape elsewhere are generated from these), drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes, SEH frames
// and return addresses as the game.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// BroLvl_oran_Wait_466360 (00466360): a piece of FUN_00466240 (+0x120); the texts BG_ORAN_EXT_1; calls Scr_Wait, ScriptString_FromText, BroScr_MusicStopThenPlay, ScriptString_Release; an SEH frame
void BroLvl_oran_Wait_466360(X86Context& c) {
    const uint32_t x86_frame = c.esp;
    try {
    Push(c, 0xFFFFFFFFu);  // 00466360 push 0xFFFFFFFF
    Push(c, 0x33F1D8u);  // 00466362 push 0x33F1D8
    c.eax = R32(c.fs_base);  // 00466367 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0046636D push eax
    W32(c.fs_base, c.esp);  // 0046636E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00466375 push ecx
    Push(c, 0x43410000u);  // 00466376 push 0x43410000
    CallAt(c, 0x0011E4F0, 0x00466380);  // 0046637B call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00466380 add esp, 0x04
    Push(c, 0x7F8C84u);  // 00466383 push 0x7F8C84
    c.ecx = c.esp + 0x4u;  // 00466388 lea ecx, [esp+0x04]
    CallAt(c, 0x0011EB50, 0x00466391);  // 0046638C call 0x0011EB50
    c.eax = c.esp;  // 00466391 lea eax, [esp]
    Push(c, c.eax);  // 00466394 push eax
    W32(c.esp + 0x10u, 0x0u);  // 00466395 mov dword ptr [esp+0x10], 0x00
    CallAt(c, 0x00182650, 0x004663A2);  // 0046639D call 0x00182650
    c.esp = c.esp + 0x4u;  // 004663A2 add esp, 0x04
    c.ecx = c.esp;  // 004663A5 lea ecx, [esp]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 004663A8 mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004663B5);  // 004663B0 call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 004663B5 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 004663B9 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 004663C0 add esp, 0x10
    return Ret(c);  // 004663C3 ret
    } catch (const X86Resume& r) { if (r.esp >= x86_frame) throw; x86_resume(c, kernel::g_base, r); }  // the generated function's resume block
}

// BroLvl_oran_WaitFramesLoop_466998 (00466998): a piece of FUN_00466960 (+0x38); calls Scr_WaitFrames; the script interface's 0x922800, 0x9227FC; a loop; no return of its own (runs on or jumps on)
void BroLvl_oran_WaitFramesLoop_466998(X86Context& c) {
    float fa = 0, fb = 0;
    c.esp = c.esp;  // 00466998 lea esp, [esp]
loc_004669A0:
    c.ecx = R32(0x921D04u);  // 004669A0 mov ecx, [0x00921D04]
    c.eax = R32(c.ecx + 0x7F8u);  // 004669A6 mov eax, [ecx+0x7F8]
    Push(c, c.eax);  // 004669AC push eax
    c.edx = c.esp + 0x10u;  // 004669AD lea edx, [esp+0x10]
    Push(c, c.edx);  // 004669B1 push edx
    CallAt(c, R32(0x922800u), 0x004669B8);  // 004669B2 call [0x00922800]
    c.ecx = R32(c.eax);  // 004669B8 mov ecx, [eax]
    LoadSS(c, 0, R32(0x83F184u));  // 004669BA movss xmm0, dword ptr [0x0083F184]
    W32(c.esp + 0x8u, c.ecx);  // 004669C2 mov [esp+0x08], ecx
    c.edx = R32(c.eax + 0x4u);  // 004669C6 mov edx, [eax+0x04]
    LoadSS(c, 1, R32(c.esp + 0x8u));  // 004669C9 movss xmm1, dword ptr [esp+0x08]
    W32(c.esp + 0xCu, c.edx);  // 004669CF mov [esp+0x0C], edx
    c.eax = R32(c.eax + 0x8u);  // 004669D3 mov eax, [eax+0x08]
    c.esp = c.esp + 0x8u;  // 004669D6 add esp, 0x08
    fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
    W32(c.esp + 0x8u, c.eax);  // 004669DC mov [esp+0x08], eax
    if (fa > fb) {  // 004669E0 jbe 0x00466A01
        c.edx = R32(0x921D04u);  // 004669E2 mov edx, [0x00921D04]
        c.ecx = c.esp;  // 004669E8 lea ecx, [esp]
        W32(c.esp, c.xmm[0].u[0]);  // 004669EB movss [esp], xmm0
        c.eax = R32(c.edx + 0x7F8u);  // 004669F0 mov eax, [edx+0x7F8]
        Push(c, c.ecx);  // 004669F6 push ecx
        Push(c, c.eax);  // 004669F7 push eax
        CallAt(c, R32(0x9227FCu), 0x004669FE);  // 004669F8 call [0x009227FC]
        c.esp = c.esp + 0x8u;  // 004669FE add esp, 0x08
    }
    Push(c, 0x0u);  // 00466A01 push 0x00
    CallAt(c, 0x0011E540, 0x00466A08);  // 00466A03 call 0x0011E540
    c.esp = c.esp + 0x4u;  // 00466A08 add esp, 0x04
    goto loc_004669A0;  // 00466A0B jmp 0x004669A0
}

// BroLvl_oran_WaitLoop_466B80 (00466B80): calls Scr_Wait; the script interface's 0x922188, 0x9221A4; a loop; no return of its own (runs on or jumps on)
void BroLvl_oran_WaitLoop_466B80(X86Context& c) {
    Push(c, c.esi);  // 00466B80 push esi
    c.esi = R32(c.esp + 0x8u);  // 00466B81 mov esi, [esp+0x08]
    Push(c, 0x6730AE8u);  // 00466B85 push 0x6730AE8
    Push(c, c.esi);  // 00466B8A push esi
    CallAt(c, R32(0x922188u), 0x00466B91);  // 00466B8B call [0x00922188]
    Push(c, 0xD379F522u);  // 00466B91 push 0xD379F522
    Push(c, c.esi);  // 00466B96 push esi
    CallAt(c, R32(0x922188u), 0x00466B9D);  // 00466B97 call [0x00922188]
    Push(c, 0xB8155170u);  // 00466B9D push 0xB8155170
    Push(c, c.esi);  // 00466BA2 push esi
    CallAt(c, R32(0x922188u), 0x00466BA9);  // 00466BA3 call [0x00922188]
    c.esp = c.esp + 0x18u;  // 00466BA9 add esp, 0x18
    c.esp = c.esp;  // 00466BAC lea esp, [esp]
loc_00466BB0:
    Push(c, 0xAC1C7BACu);  // 00466BB0 push 0xAC1C7BAC
    Push(c, c.esi);  // 00466BB5 push esi
    CallAt(c, R32(0x9221A4u), 0x00466BBC);  // 00466BB6 call [0x009221A4]
    Push(c, 0x3DCCCCCDu);  // 00466BBC push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x00466BC6);  // 00466BC1 call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 00466BC6 add esp, 0x0C
    goto loc_00466BB0;  // 00466BC9 jmp 0x00466BB0
}

// BroLvl_oran_WaitTill_46ACA0 (0046ACA0): calls Scr_WaitTill; the script interface's 0x9223A0, 0x922688, 0x9221A4
void BroLvl_oran_WaitTill_46ACA0(X86Context& c) {
    Push(c, c.esi);  // 0046ACA0 push esi
    c.esi = R32(c.esp + 0x8u);  // 0046ACA1 mov esi, [esp+0x08]
    Push(c, 0x0u);  // 0046ACA5 push 0x00
    Push(c, 0x1u);  // 0046ACA7 push 0x01
    Push(c, 0x1u);  // 0046ACA9 push 0x01
    Push(c, c.esi);  // 0046ACAB push esi
    CallAt(c, R32(0x9223A0u), 0x0046ACB2);  // 0046ACAC call [0x009223A0]
    c.eax = c.esp + 0x1Cu;  // 0046ACB2 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0046ACB6 push eax
    Push(c, c.esi);  // 0046ACB7 push esi
    CallAt(c, R32(0x922688u), 0x0046ACBE);  // 0046ACB8 call [0x00922688]
    c.esp = c.esp + 0x18u;  // 0046ACBE add esp, 0x18
    c.eax = 0x32304Cu;  // 0046ACC1 mov eax, 0x32304C
    Push(c, c.eax);  // 0046ACC6 push eax
    Push(c, c.ecx);  // 0046ACC7 push ecx
    c.eax = c.esp;  // 0046ACC8 mov eax, esp
    W32(c.eax, c.esi);  // 0046ACCA mov [eax], esi
    CallAt(c, 0x0011E570, 0x0046ACD1);  // 0046ACCC call 0x0011E570
    Push(c, 0x0u);  // 0046ACD1 push 0x00
    Push(c, 0x0u);  // 0046ACD3 push 0x00
    Push(c, 0x0u);  // 0046ACD5 push 0x00
    Push(c, c.esi);  // 0046ACD7 push esi
    CallAt(c, R32(0x9223A0u), 0x0046ACDE);  // 0046ACD8 call [0x009223A0]
    Push(c, 0xE42D32Cu);  // 0046ACDE push 0xE42D32C
    Push(c, c.esi);  // 0046ACE3 push esi
    CallAt(c, R32(0x9221A4u), 0x0046ACEA);  // 0046ACE4 call [0x009221A4]
    c.esp = c.esp + 0x20u;  // 0046ACEA add esp, 0x20
    c.esi = Pop(c);  // 0046ACED pop esi
    return Ret(c);  // 0046ACEE ret
}

// BroLvl_oran_GetFlakGuns_WaitTill_46B110 (0046B110): a piece of BroLvl_oran_GetFlakGuns (+0x3D0); calls Scr_WaitTill; the script interface's 0x9221A4
void BroLvl_oran_GetFlakGuns_WaitTill_46B110(X86Context& c) {
    c.eax = R32(0x921D04u);  // 0046B110 mov eax, [0x00921D04]
    if (c.eax != 0) {  // 0046B117 jz 0x0046B11E
        c.ecx = c.eax + 0x4u;  // 0046B119 lea ecx, [eax+0x04]
        goto loc_0046B120;  // 0046B11C jmp 0x0046B120
    }
    c.ecx = 0u;  // 0046B11E xor ecx, ecx
loc_0046B120:
    c.eax = 0x65F03996u;  // 0046B120 mov eax, 0x65F03996
    Push(c, c.eax);  // 0046B125 push eax
    Push(c, c.ecx);  // 0046B126 push ecx
    c.ecx = R32(c.ecx);  // 0046B127 mov ecx, [ecx]
    c.eax = c.esp;  // 0046B129 mov eax, esp
    W32(c.eax, c.ecx);  // 0046B12B mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0046B132);  // 0046B12D call 0x0011E570
    c.eax = R32(0x921D04u);  // 0046B132 mov eax, [0x00921D04]
    c.esp = c.esp + 0x8u;  // 0046B137 add esp, 0x08
    if (c.eax != 0) {  // 0046B13C jz 0x0046B154
        c.edx = R32(c.eax + 0x4u);  // 0046B13E mov edx, [eax+0x04]
        c.eax = c.eax + 0x4u;  // 0046B141 add eax, 0x04
        Push(c, 0x1700B3A9u);  // 0046B144 push 0x1700B3A9
        Push(c, c.edx);  // 0046B149 push edx
        CallAt(c, R32(0x9221A4u), 0x0046B150);  // 0046B14A call [0x009221A4]
        c.esp = c.esp + 0x8u;  // 0046B150 add esp, 0x08
        return Ret(c);  // 0046B153 ret
    }
    c.eax = 0u;  // 0046B154 xor eax, eax
    c.edx = R32(c.eax);  // 0046B156 mov edx, [eax]
    Push(c, 0x1700B3A9u);  // 0046B158 push 0x1700B3A9
    Push(c, c.edx);  // 0046B15D push edx
    CallAt(c, R32(0x9221A4u), 0x0046B164);  // 0046B15E call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 0046B164 add esp, 0x08
    return Ret(c);  // 0046B167 ret
}

// BroLvl_oran_airshow_DeleteSelfAtEndNode_Wait_46BC10 (0046BC10): a piece of Bro_oran_airshow__DeleteSelfAtEndNode (+0x180); calls Scr_Wait, ScriptString_Release; the script interface's 0x922188, 0x9221DC; an SEH frame
void BroLvl_oran_airshow_DeleteSelfAtEndNode_Wait_46BC10(X86Context& c) {
    const uint32_t x86_frame = c.esp;
    try {
    c.eax = R32(c.fs_base);  // 0046BC10 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0046BC16 push 0xFFFFFFFF
    Push(c, 0x33F5C9u);  // 0046BC18 push 0x33F5C9
    Push(c, c.eax);  // 0046BC1D push eax
    W32(c.fs_base, c.esp);  // 0046BC1E mov fs:[0x00000000], esp
    Push(c, c.esi);  // 0046BC25 push esi
    c.esi = R32(c.esp + 0x14u);  // 0046BC26 mov esi, [esp+0x14]
    Push(c, 0x6730AE8u);  // 0046BC2A push 0x6730AE8
    Push(c, c.esi);  // 0046BC2F push esi
    W32(c.esp + 0x14u, 0x0u);  // 0046BC30 mov dword ptr [esp+0x14], 0x00
    CallAt(c, R32(0x922188u), 0x0046BC3E);  // 0046BC38 call [0x00922188]
    c.eax = R32(c.esp + 0x24u);  // 0046BC3E mov eax, [esp+0x24]
    Push(c, c.eax);  // 0046BC42 push eax
    CallAt(c, 0x0011E4F0, 0x0046BC48);  // 0046BC43 call 0x0011E4F0
    Push(c, 0x0u);  // 0046BC48 push 0x00
    Push(c, 0x0u);  // 0046BC4A push 0x00
    Push(c, 0x0u);  // 0046BC4C push 0x00
    c.ecx = c.esp + 0x30u;  // 0046BC4E lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 0046BC52 push ecx
    Push(c, c.esi);  // 0046BC53 push esi
    CallAt(c, R32(0x9221DCu), 0x0046BC5A);  // 0046BC54 call [0x009221DC]
    c.esp = c.esp + 0x20u;  // 0046BC5A add esp, 0x20
    c.ecx = c.esp + 0x18u;  // 0046BC5D lea ecx, [esp+0x18]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 0046BC61 mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0046BC6E);  // 0046BC69 call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 0046BC6E mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 0046BC72 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0046BC79 pop esi
    c.esp = c.esp + 0xCu;  // 0046BC7A add esp, 0x0C
    return Ret(c);  // 0046BC7D ret
    } catch (const X86Resume& r) { if (r.esp >= x86_frame) throw; x86_resume(c, kernel::g_base, r); }  // the generated function's resume block
}

// BroLvl_oran_SpitfireLandingGear_Wait_46BFC0 (0046BFC0): a piece of BroLvl_oran_SpitfireLandingGear (+0x170); calls Scr_Wait, ScriptString_Release; the script interface's 0x9221DC; an SEH frame
void BroLvl_oran_SpitfireLandingGear_Wait_46BFC0(X86Context& c) {
    const uint32_t x86_frame = c.esp;
    try {
    c.eax = R32(c.fs_base);  // 0046BFC0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0046BFC6 push 0xFFFFFFFF
    Push(c, 0x33F617u);  // 0046BFC8 push 0x33F617
    Push(c, c.eax);  // 0046BFCD push eax
    W32(c.fs_base, c.esp);  // 0046BFCE mov fs:[0x00000000], esp
    c.eax = R32(c.esp + 0x18u);  // 0046BFD5 mov eax, [esp+0x18]
    Push(c, c.eax);  // 0046BFD9 push eax
    W32(c.esp + 0xCu, 0x0u);  // 0046BFDA mov dword ptr [esp+0x0C], 0x00
    CallAt(c, 0x0011E4F0, 0x0046BFE7);  // 0046BFE2 call 0x0011E4F0
    c.edx = R32(c.esp + 0x14u);  // 0046BFE7 mov edx, [esp+0x14]
    Push(c, 0x0u);  // 0046BFEB push 0x00
    Push(c, 0x0u);  // 0046BFED push 0x00
    Push(c, 0x0u);  // 0046BFEF push 0x00
    c.ecx = c.esp + 0x24u;  // 0046BFF1 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0046BFF5 push ecx
    Push(c, c.edx);  // 0046BFF6 push edx
    CallAt(c, R32(0x9221DCu), 0x0046BFFD);  // 0046BFF7 call [0x009221DC]
    c.esp = c.esp + 0x18u;  // 0046BFFD add esp, 0x18
    c.ecx = c.esp + 0x14u;  // 0046C000 lea ecx, [esp+0x14]
    W32(c.esp + 0x8u, 0xFFFFFFFFu);  // 0046C004 mov dword ptr [esp+0x08], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0046C011);  // 0046C00C call 0x0011D640
    c.ecx = R32(c.esp);  // 0046C011 mov ecx, [esp]
    W32(c.fs_base, c.ecx);  // 0046C014 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0xCu;  // 0046C01B add esp, 0x0C
    return Ret(c);  // 0046C01E ret
    } catch (const X86Resume& r) { if (r.esp >= x86_frame) throw; x86_resume(c, kernel::g_base, r); }  // the generated function's resume block
}

// BroLvl_oran_RunOn_470F70 (00470F70): calls ScriptString_Copy, FUN_0046b170, ScriptString_Release; an SEH frame
void BroLvl_oran_RunOn_470F70(X86Context& c) {
    const uint32_t x86_frame = c.esp;
    try {
    c.eax = R32(c.fs_base);  // 00470F70 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00470F76 push 0xFFFFFFFF
    Push(c, 0x33FC67u);  // 00470F78 push 0x33FC67
    Push(c, c.eax);  // 00470F7D push eax
    W32(c.fs_base, c.esp);  // 00470F7E mov fs:[0x00000000], esp
    c.eax = R32(0x922EA4u);  // 00470F85 mov eax, [0x00922EA4]
    c.ecx = R32(c.esp + 0x18u);  // 00470F8A mov ecx, [esp+0x18]
    Push(c, c.eax);  // 00470F8E push eax
    Push(c, c.ecx);  // 00470F8F push ecx
    Push(c, c.ecx);  // 00470F90 push ecx
    c.edx = c.esp + 0x20u;  // 00470F91 lea edx, [esp+0x20]
    c.ecx = c.esp;  // 00470F95 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 00470F97 mov [esp+0x24], esp
    Push(c, c.edx);  // 00470F9B push edx
    W32(c.esp + 0x18u, 0x0u);  // 00470F9C mov dword ptr [esp+0x18], 0x00
    CallAt(c, 0x0011D5E0, 0x00470FA9);  // 00470FA4 call 0x0011D5E0
    Push(c, c.ecx);  // 00470FA9 push ecx
    c.ecx = R32(c.esp + 0x20u);  // 00470FAA mov ecx, [esp+0x20]
    c.eax = c.esp;  // 00470FAE mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 00470FB0 mov [esp+0x28], esp
    W32(c.eax, c.ecx);  // 00470FB4 mov [eax], ecx
    CallAt(c, 0x0046B170, 0x00470FBB);  // 00470FB6 call 0x0046B170
    c.esp = c.esp + 0x10u;  // 00470FBB add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 00470FBE lea ecx, [esp+0x14]
    W32(c.esp + 0x8u, 0xFFFFFFFFu);  // 00470FC2 mov dword ptr [esp+0x08], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00470FCF);  // 00470FCA call 0x0011D640
    c.ecx = R32(c.esp);  // 00470FCF mov ecx, [esp]
    W32(c.fs_base, c.ecx);  // 00470FD2 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0xCu;  // 00470FD9 add esp, 0x0C
    return Ret(c);  // 00470FDC ret
    } catch (const X86Resume& r) { if (r.esp >= x86_frame) throw; x86_resume(c, kernel::g_base, r); }  // the generated function's resume block
}

// BroLvl_oran_WaitLoop_472640 (00472640): a piece of FUN_004724c0 (+0x180); calls Scr_Wait, BroLvl_oran_SpitfireLanding; a loop; no return of its own (runs on or jumps on)
void BroLvl_oran_WaitLoop_472640(X86Context& c) {
loc_00472640:
    Push(c, 0x40000000u);  // 00472640 push 0x40000000
    CallAt(c, 0x0011E4F0, 0x0047264A);  // 00472645 call 0x0011E4F0
    c.eax = R32(0x921D04u);  // 0047264A mov eax, [0x00921D04]
    c.esp = c.esp + 0x4u;  // 0047264F add esp, 0x04
    if (c.eax != 0) {  // 00472654 jz 0x0047266A
        c.eax = c.eax + 0x4u;  // 00472656 add eax, 0x04
        c.eax = R32(c.eax);  // 00472659 mov eax, [eax]
        Push(c, c.ecx);  // 0047265B push ecx
        c.ecx = c.esp;  // 0047265C mov ecx, esp
        W32(c.ecx, c.eax);  // 0047265E mov [ecx], eax
        CallAt(c, 0x004714D0, 0x00472665);  // 00472660 call 0x004714D0
        c.esp = c.esp + 0x4u;  // 00472665 add esp, 0x04
        goto loc_00472640;  // 00472668 jmp 0x00472640
    }
    c.eax = 0u;  // 0047266A xor eax, eax
    c.eax = R32(c.eax);  // 0047266C mov eax, [eax]
    Push(c, c.ecx);  // 0047266E push ecx
    c.ecx = c.esp;  // 0047266F mov ecx, esp
    W32(c.ecx, c.eax);  // 00472671 mov [ecx], eax
    CallAt(c, 0x004714D0, 0x00472678);  // 00472673 call 0x004714D0
    c.esp = c.esp + 0x4u;  // 00472678 add esp, 0x04
    goto loc_00472640;  // 0047267B jmp 0x00472640
}

// BroLvl_oran_Event1Axis_WaitLoop_47E00D (0047E00D): a piece of BroLvl_oran_Event1Axis (+0x13D); calls Scr_Wait; the script interface's 0x922B20, 0x9222CC; a loop; no return of its own (runs on or jumps on)
void BroLvl_oran_Event1Axis_WaitLoop_47E00D(X86Context& c) {
    c.ecx = c.ecx;  // 0047E00D lea ecx, [ecx]
loc_0047E010:
    c.ecx = c.esp + 0x18u;  // 0047E010 lea ecx, [esp+0x18]
    Push(c, c.edi);  // 0047E014 push edi
    Push(c, c.ecx);  // 0047E015 push ecx
    CallAt(c, R32(0x922B20u), 0x0047E01C);  // 0047E016 call [0x00922B20]
    c.edx = R32(c.eax);  // 0047E01C mov edx, [eax]
    W32(c.esp + 0x14u, c.edx);  // 0047E01E mov [esp+0x14], edx
    c.ecx = R32(c.eax + 0x4u);  // 0047E022 mov ecx, [eax+0x04]
    W32(c.esp + 0x18u, c.ecx);  // 0047E025 mov [esp+0x18], ecx
    c.edx = R32(c.eax + 0x8u);  // 0047E029 mov edx, [eax+0x08]
    c.eax = c.esp + 0x14u;  // 0047E02C lea eax, [esp+0x14]
    Push(c, c.eax);  // 0047E030 push eax
    Push(c, c.esi);  // 0047E031 push esi
    W32(c.esp + 0x24u, c.edx);  // 0047E032 mov [esp+0x24], edx
    CallAt(c, R32(0x9222CCu), 0x0047E03C);  // 0047E036 call [0x009222CC]
    Push(c, 0x3D4CCCCDu);  // 0047E03C push 0x3D4CCCCD
    CallAt(c, 0x0011E4F0, 0x0047E046);  // 0047E041 call 0x0011E4F0
    c.esp = c.esp + 0x14u;  // 0047E046 add esp, 0x14
    goto loc_0047E010;  // 0047E049 jmp 0x0047E010
}

// BroLvl_oran_RunOn_492360 (00492360): calls BroLvl_oran_SoldierOpenDoor
void BroLvl_oran_RunOn_492360(X86Context& c) {
    c.eax = R32(0x922EB4u);  // 00492360 mov eax, [0x00922EB4]
    LoadSS(c, 0, R32(0x83EDA4u));  // 00492365 movss xmm0, dword ptr [0x0083EDA4]
    c.edx = R32(c.esp + 0xCu);  // 0049236D mov edx, [esp+0x0C]
    Push(c, c.eax);  // 00492371 push eax
    Push(c, c.ecx);  // 00492372 push ecx
    c.eax = c.esp;  // 00492373 mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 00492375 movss [eax], xmm0
    LoadSS(c, 0, R32(0x83EB68u));  // 00492379 movss xmm0, dword ptr [0x0083EB68]
    Push(c, c.ecx);  // 00492381 push ecx
    c.ecx = R32(c.esp + 0x1Cu);  // 00492382 mov ecx, [esp+0x1C]
    c.eax = c.esp;  // 00492386 mov eax, esp
    W32(c.eax, c.ecx);  // 00492388 mov [eax], ecx
    Push(c, c.ecx);  // 0049238A push ecx
    c.eax = c.esp;  // 0049238B mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 0049238D movss [eax], xmm0
    Push(c, c.ecx);  // 00492391 push ecx
    c.eax = c.esp;  // 00492392 mov eax, esp
    W32(c.eax, c.edx);  // 00492394 mov [eax], edx
    c.eax = R32(c.esp + 0x1Cu);  // 00492396 mov eax, [esp+0x1C]
    Push(c, c.eax);  // 0049239A push eax
    Push(c, c.ecx);  // 0049239B push ecx
    c.ecx = R32(c.esp + 0x20u);  // 0049239C mov ecx, [esp+0x20]
    c.eax = c.esp;  // 004923A0 mov eax, esp
    W32(c.eax, c.ecx);  // 004923A2 mov [eax], ecx
    CallAt(c, 0x004906C0, 0x004923A9);  // 004923A4 call 0x004906C0
    c.esp = c.esp + 0x1Cu;  // 004923A9 add esp, 0x1C
    return Ret(c);  // 004923AC ret
}

// BroLvl_oran_HandleSkipto_RunOn_4AD940 (004AD940): a piece of BroLvl_oran_HandleSkipto (+0x440); calls BroLvl_oran_IntroCutscene, BroLvl_oran_Event1Convoy
void BroLvl_oran_HandleSkipto_RunOn_4AD940(X86Context& c) {
    CallAt(c, 0x004ACE50, 0x004AD945);  // 004AD940 call 0x004ACE50
    c.eax = R32(0x921D04u);  // 004AD945 mov eax, [0x00921D04]
    if (c.eax != 0) {  // 004AD94C jz 0x004AD95F
        c.eax = c.eax + 0x4u;  // 004AD94E add eax, 0x04
        c.eax = R32(c.eax);  // 004AD951 mov eax, [eax]
        Push(c, c.ecx);  // 004AD953 push ecx
        c.ecx = c.esp;  // 004AD954 mov ecx, esp
        W32(c.ecx, c.eax);  // 004AD956 mov [ecx], eax
        CallAt(c, 0x004A3490, 0x004AD95D);  // 004AD958 call 0x004A3490
        c.ecx = Pop(c);  // 004AD95D pop ecx
        return Ret(c);  // 004AD95E ret
    }
    c.eax = 0u;  // 004AD95F xor eax, eax
    c.eax = R32(c.eax);  // 004AD961 mov eax, [eax]
    Push(c, c.ecx);  // 004AD963 push ecx
    c.ecx = c.esp;  // 004AD964 mov ecx, esp
    W32(c.ecx, c.eax);  // 004AD966 mov [ecx], eax
    CallAt(c, 0x004A3490, 0x004AD96D);  // 004AD968 call 0x004A3490
    c.ecx = Pop(c);  // 004AD96D pop ecx
    return Ret(c);  // 004AD96E ret
}

// BroLvl_oran_RunOn_4923B0 (004923B0): calls BroLvl_oran_SoldierOpenDoor (the same code as BroLvl_oran_RunOn_492360, 0x00492360, of ORAN)
void BroLvl_oran_RunOn_4923B0(X86Context& c) {
    c.eax = R32(0x922EB4u);  // 004923B0 mov eax, [0x00922EB4]
    LoadSS(c, 0, R32(0x83EDA4u));  // 004923B5 movss xmm0, dword ptr [0x0083EDA4]
    c.edx = R32(c.esp + 0xCu);  // 004923BD mov edx, [esp+0x0C]
    Push(c, c.eax);  // 004923C1 push eax
    Push(c, c.ecx);  // 004923C2 push ecx
    c.eax = c.esp;  // 004923C3 mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 004923C5 movss [eax], xmm0
    LoadSS(c, 0, R32(0x83EB68u));  // 004923C9 movss xmm0, dword ptr [0x0083EB68]
    Push(c, c.ecx);  // 004923D1 push ecx
    c.ecx = R32(c.esp + 0x1Cu);  // 004923D2 mov ecx, [esp+0x1C]
    c.eax = c.esp;  // 004923D6 mov eax, esp
    W32(c.eax, c.ecx);  // 004923D8 mov [eax], ecx
    Push(c, c.ecx);  // 004923DA push ecx
    c.eax = c.esp;  // 004923DB mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 004923DD movss [eax], xmm0
    Push(c, c.ecx);  // 004923E1 push ecx
    c.eax = c.esp;  // 004923E2 mov eax, esp
    W32(c.eax, c.edx);  // 004923E4 mov [eax], edx
    c.eax = R32(c.esp + 0x1Cu);  // 004923E6 mov eax, [esp+0x1C]
    Push(c, c.eax);  // 004923EA push eax
    Push(c, c.ecx);  // 004923EB push ecx
    c.ecx = R32(c.esp + 0x20u);  // 004923EC mov ecx, [esp+0x20]
    c.eax = c.esp;  // 004923F0 mov eax, esp
    W32(c.eax, c.ecx);  // 004923F2 mov [eax], ecx
    CallAt(c, 0x004906C0, 0x004923F9);  // 004923F4 call 0x004906C0
    c.esp = c.esp + 0x1Cu;  // 004923F9 add esp, 0x1C
    return Ret(c);  // 004923FC ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00466360) { decomp::BroLvl_oran_Wait_466360(ctx); }
DECOMP_FUNC(00466998) { decomp::BroLvl_oran_WaitFramesLoop_466998(ctx); }
DECOMP_FUNC(00466B80) { decomp::BroLvl_oran_WaitLoop_466B80(ctx); }
DECOMP_FUNC(0046ACA0) { decomp::BroLvl_oran_WaitTill_46ACA0(ctx); }
DECOMP_FUNC(0046B110) { decomp::BroLvl_oran_GetFlakGuns_WaitTill_46B110(ctx); }
DECOMP_FUNC(0046BC10) { decomp::BroLvl_oran_airshow_DeleteSelfAtEndNode_Wait_46BC10(ctx); }
DECOMP_FUNC(0046BFC0) { decomp::BroLvl_oran_SpitfireLandingGear_Wait_46BFC0(ctx); }
DECOMP_FUNC(00470F70) { decomp::BroLvl_oran_RunOn_470F70(ctx); }
DECOMP_FUNC(00472640) { decomp::BroLvl_oran_WaitLoop_472640(ctx); }
DECOMP_FUNC(0047E00D) { decomp::BroLvl_oran_Event1Axis_WaitLoop_47E00D(ctx); }
DECOMP_FUNC(00492360) { decomp::BroLvl_oran_RunOn_492360(ctx); }
DECOMP_FUNC(004AD940) { decomp::BroLvl_oran_HandleSkipto_RunOn_4AD940(ctx); }
DECOMP_FUNC(004923B0) { decomp::BroLvl_oran_RunOn_4923B0(ctx); }
