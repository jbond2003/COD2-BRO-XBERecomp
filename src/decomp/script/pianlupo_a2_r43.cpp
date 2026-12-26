// script / PIANLUPO mission section, agent 2 round 43: pianlupo level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
// and have no twin decompiled before (one per shape; the identical copies are generated from these in the same round),
// drafted by tools/decomp/draft.py and reviewed line by line against the game's listing (each line keeps the
// instruction it comes from): the same registers, pushes, SEH frames and return addresses as the game. The script
// interface's slots (0x922xxx) are named by the engine function the running game holds in each.
#include "decomp/fpu.h"
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;
// st(i) of the x87 stack
inline double& ST(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }

// BroLvl_pianlupo_MusicStopThenPlay_SetCvar_r_zfar (00612960): calls BroScr_MusicStopThenPlay, the script interface's GScr_SetCvar ("r_zfar"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's Scr_QueueNotify, Scr_WaitFrames, the script interface's Scr_QueueNotify, Scr_WaitFrames, the script interface's Scr_QueueNotify, Scr_WaitFrames, the script interface's Scr_QueueNotify, Scr_WaitFrames, the script interface's Scr_QueueNotify, Scr_WaitFrames, the script interface's Scr_QueueNotify, Scr_WaitFrames, the script interface's Scr_QueueNotify, the script interface's GScr_GetEntArray ("ev5_river_skipto_playerstart"), the script interface's ScrEnt_GetOrigin, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_WaitTill, Scr_WaitFrames, the script interface's GScr_Unlink, the script interface's GScr_GetEntArray ("ev5_river_skipto_start1"), the script interface's GScr_SetGoalEntity, the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_GetOrigin, the script interface's GScr_ActorTryTeleport, the script interface's GScr_Unlink, the script interface's GScr_GetEntArray ("ev5_river_skipto_start2"), the script interface's GScr_SetGoalEntity, the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_GetOrigin, the script interface's GScr_ActorTryTeleport, the script interface's GScr_Unlink, the script interface's GScr_GetEntArray ("ev5_river_skipto_start3"), the script interface's GScr_SetGoalEntity, the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_GetOrigin, the script interface's GScr_ActorTryTeleport, the script interface's GScr_Unlink, the script interface's GScr_GetEntArray ("ev5_river_skipto_start4"), the script interface's GScr_SetGoalEntity, the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_GetOrigin, the script interface's GScr_ActorTryTeleport (notify hashes 0xFFFFFFFF, 0x1955BF52, 0xD52CC6B7, 0x5DC0477D); sets to 1 the byte +0x260 of an object it holds (the level object for a notify); threads of BroScr_LetterboxFadeOn; in an SEH frame, its script strings released
void BroLvl_pianlupo_MusicStopThenPlay_SetCvar_r_zfar(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00612960 push 0xFFFFFFFF
    Push(c, 0x354002u);  // 00612962 push 0x354002
    c.eax = R32(c.fs_base);  // 00612967 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0061296D push eax
    W32(c.fs_base, c.esp);  // 0061296E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x64u;  // 00612975 sub esp, 0x64
    c.eax = R32(0x921F04u);  // 00612978 mov eax, [0x00921F04]
    Push(c, c.ebx);  // 0061297D push ebx
    Push(c, c.ebp);  // 0061297E push ebp
    Push(c, c.esi);  // 0061297F push esi
    Push(c, c.edi);  // 00612980 push edi
    Push(c, 0x80DE50u);  // 00612981 push 0x80DE50
    c.ecx = c.esp + 0x14u;  // 00612986 lea ecx, [esp+0x14]
    W8(c.eax + 0x260u, uint8_t(0x1u));  // 0061298A mov byte ptr [eax+0x260], 0x01
    CallAt(c, 0x0011EB50, 0x00612996);  // 00612991 call 0x0011EB50
    c.ecx = c.esp + 0x10u;  // 00612996 lea ecx, [esp+0x10]
    c.ebx = 0u;  // 0061299A xor ebx, ebx
    Push(c, c.ecx);  // 0061299C push ecx
    W32(c.esp + 0x80u, c.ebx);  // 0061299D mov [esp+0x80], ebx
    CallAt(c, 0x00182650, 0x006129A9);  // 006129A4 call 0x00182650
    c.edi = c.edi | 0xFFFFFFFFu;  // 006129A9 or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x4u;  // 006129AC add esp, 0x04
    c.ecx = c.esp + 0x10u;  // 006129AF lea ecx, [esp+0x10]
    W32(c.esp + 0x7Cu, c.edi);  // 006129B3 mov [esp+0x7C], edi
    CallAt(c, 0x0011D640, 0x006129BC);  // 006129B7 call 0x0011D640
    c.edx = R32(0x921F04u);  // 006129BC mov edx, [0x00921F04]
    W8(c.edx + 0x8F0u, uint8_t((c.ebx & 0xFF)));  // 006129C2 mov byte ptr [edx+0x8F0], bl
    c.eax = R32(0x921F04u);  // 006129C8 mov eax, [0x00921F04]
    W32(c.eax + 0x864u, 0x4u);  // 006129CD mov dword ptr [eax+0x864], 0x04
    c.ecx = R32(0x921F04u);  // 006129D7 mov ecx, [0x00921F04]
    W32(c.ecx + 0x938u, c.ebx);  // 006129DD mov [ecx+0x938], ebx
    c.edx = R32(0x921F04u);  // 006129E3 mov edx, [0x00921F04]
    W32(c.edx + 0x85Cu, c.ebx);  // 006129E9 mov [edx+0x85C], ebx
    c.eax = R32(0x921F04u);  // 006129EF mov eax, [0x00921F04]
    Push(c, 0x83C354u);  // 006129F4 push 0x83C354
    Push(c, 0x83C34Cu);  // 006129F9 push 0x83C34C
    W32(c.eax + 0x91Cu, c.ebx);  // 006129FE mov [eax+0x91C], ebx
    CallAt(c, R32(0x9222E4u), 0x00612A0A);  // 00612A04 call [0x009222E4]
    c.eax = R32(0x921F04u);  // 00612A0A mov eax, [0x00921F04]
    c.esp = c.esp + 0x8u;  // 00612A0F add esp, 0x08
    if (c.eax != c.ebx) {  // 00612A14 jz 0x00612A1B
        c.eax = c.eax + 0x4u;  // 00612A16 add eax, 0x04
        goto loc_00612A1D;  // 00612A19 jmp 0x00612A1D
    }
    c.eax = 0u;  // 00612A1B xor eax, eax
loc_00612A1D:
    LoadSS(c, 0, R32(0x83EB20u));  // 00612A1D movss xmm0, dword ptr [0x0083EB20]
    c.esi = R32(c.eax);  // 00612A25 mov esi, [eax]
    Push(c, 0x14u);  // 00612A27 push 0x14
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00612A29 movss [esp+0x14], xmm0
    CallAt(c, R32(0x922928u), 0x00612A35);  // 00612A2F call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00612A35 add esp, 0x04
    if (c.eax != c.ebx) {  // 00612A3A jz 0x00612A58
        c.ecx = R32(c.esp + 0x10u);  // 00612A3C mov ecx, [esp+0x10]
        W32(c.eax, 0x7F4BE4u);  // 00612A40 mov dword ptr [eax], 0x7F4BE4
        W32(c.eax + 0x4u, 0x148CE0u);  // 00612A46 mov dword ptr [eax+0x04], 0x148CE0
        W32(c.eax + 0x8u, c.esi);  // 00612A4D mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ecx);  // 00612A50 mov [eax+0x0C], ecx
        W8(c.eax + 0x10u, uint8_t((c.ebx & 0xFF)));  // 00612A53 mov byte ptr [eax+0x10], bl
        goto loc_00612A5A;  // 00612A56 jmp 0x00612A5A
    }
    c.eax = 0u;  // 00612A58 xor eax, eax
loc_00612A5A:
    Push(c, c.ebx);  // 00612A5A push ebx
    Push(c, c.eax);  // 00612A5B push eax
    Push(c, c.esi);  // 00612A5C push esi
    Push(c, c.ebx);  // 00612A5D push ebx
    Push(c, c.ebx);  // 00612A5E push ebx
    Push(c, c.ebx);  // 00612A5F push ebx
    CallAt(c, R32(0x92216Cu), 0x00612A66);  // 00612A60 call [0x0092216C]
    c.eax = R32(0x921F04u);  // 00612A66 mov eax, [0x00921F04]
    c.esp = c.esp + 0x18u;  // 00612A6B add esp, 0x18
    if (c.eax != c.ebx) {  // 00612A70 jz 0x00612A77
        c.eax = c.eax + 0x4u;  // 00612A72 add eax, 0x04
        goto loc_00612A79;  // 00612A75 jmp 0x00612A79
    }
    c.eax = 0u;  // 00612A77 xor eax, eax
loc_00612A79:
    c.eax = R32(c.eax);  // 00612A79 mov eax, [eax]
    Push(c, 0x1955BF52u);  // 00612A7B push 0x1955BF52
    Push(c, c.eax);  // 00612A80 push eax
    CallAt(c, R32(0x9221A4u), 0x00612A87);  // 00612A81 call [0x009221A4]
    Push(c, c.ebx);  // 00612A87 push ebx
    CallAt(c, 0x0011E540, 0x00612A8D);  // 00612A88 call 0x0011E540
    c.eax = R32(0x921F04u);  // 00612A8D mov eax, [0x00921F04]
    c.esp = c.esp + 0xCu;  // 00612A92 add esp, 0x0C
    if (c.eax != c.ebx) {  // 00612A97 jz 0x00612A9E
        c.eax = c.eax + 0x4u;  // 00612A99 add eax, 0x04
        goto loc_00612AA0;  // 00612A9C jmp 0x00612AA0
    }
    c.eax = 0u;  // 00612A9E xor eax, eax
loc_00612AA0:
    c.eax = R32(c.eax);  // 00612AA0 mov eax, [eax]
    Push(c, 0xD52CC6B7u);  // 00612AA2 push 0xD52CC6B7
    Push(c, c.eax);  // 00612AA7 push eax
    CallAt(c, R32(0x9221A4u), 0x00612AAE);  // 00612AA8 call [0x009221A4]
    Push(c, c.ebx);  // 00612AAE push ebx
    CallAt(c, 0x0011E540, 0x00612AB4);  // 00612AAF call 0x0011E540
    c.eax = R32(0x921F04u);  // 00612AB4 mov eax, [0x00921F04]
    c.esp = c.esp + 0xCu;  // 00612AB9 add esp, 0x0C
    if (c.eax != c.ebx) {  // 00612ABE jz 0x00612AC5
        c.eax = c.eax + 0x4u;  // 00612AC0 add eax, 0x04
        goto loc_00612AC7;  // 00612AC3 jmp 0x00612AC7
    }
    c.eax = 0u;  // 00612AC5 xor eax, eax
loc_00612AC7:
    c.eax = R32(c.eax);  // 00612AC7 mov eax, [eax]
    Push(c, 0xD52CC6B7u);  // 00612AC9 push 0xD52CC6B7
    Push(c, c.eax);  // 00612ACE push eax
    CallAt(c, R32(0x9221A4u), 0x00612AD5);  // 00612ACF call [0x009221A4]
    Push(c, c.ebx);  // 00612AD5 push ebx
    CallAt(c, 0x0011E540, 0x00612ADB);  // 00612AD6 call 0x0011E540
    c.eax = R32(0x921F04u);  // 00612ADB mov eax, [0x00921F04]
    c.esp = c.esp + 0xCu;  // 00612AE0 add esp, 0x0C
    if (c.eax != c.ebx) {  // 00612AE5 jz 0x00612AEC
        c.eax = c.eax + 0x4u;  // 00612AE7 add eax, 0x04
        goto loc_00612AEE;  // 00612AEA jmp 0x00612AEE
    }
    c.eax = 0u;  // 00612AEC xor eax, eax
loc_00612AEE:
    c.eax = R32(c.eax);  // 00612AEE mov eax, [eax]
    Push(c, 0xD52CC6B7u);  // 00612AF0 push 0xD52CC6B7
    Push(c, c.eax);  // 00612AF5 push eax
    CallAt(c, R32(0x9221A4u), 0x00612AFC);  // 00612AF6 call [0x009221A4]
    Push(c, c.ebx);  // 00612AFC push ebx
    CallAt(c, 0x0011E540, 0x00612B02);  // 00612AFD call 0x0011E540
    c.eax = R32(0x921F04u);  // 00612B02 mov eax, [0x00921F04]
    c.esp = c.esp + 0xCu;  // 00612B07 add esp, 0x0C
    if (c.eax != c.ebx) {  // 00612B0C jz 0x00612B13
        c.eax = c.eax + 0x4u;  // 00612B0E add eax, 0x04
        goto loc_00612B15;  // 00612B11 jmp 0x00612B15
    }
    c.eax = 0u;  // 00612B13 xor eax, eax
loc_00612B15:
    c.eax = R32(c.eax);  // 00612B15 mov eax, [eax]
    Push(c, 0xD52CC6B7u);  // 00612B17 push 0xD52CC6B7
    Push(c, c.eax);  // 00612B1C push eax
    CallAt(c, R32(0x9221A4u), 0x00612B23);  // 00612B1D call [0x009221A4]
    Push(c, c.ebx);  // 00612B23 push ebx
    CallAt(c, 0x0011E540, 0x00612B29);  // 00612B24 call 0x0011E540
    c.eax = R32(0x921F04u);  // 00612B29 mov eax, [0x00921F04]
    c.esp = c.esp + 0xCu;  // 00612B2E add esp, 0x0C
    if (c.eax != c.ebx) {  // 00612B33 jz 0x00612B3A
        c.eax = c.eax + 0x4u;  // 00612B35 add eax, 0x04
        goto loc_00612B3C;  // 00612B38 jmp 0x00612B3C
    }
    c.eax = 0u;  // 00612B3A xor eax, eax
loc_00612B3C:
    c.eax = R32(c.eax);  // 00612B3C mov eax, [eax]
    Push(c, 0x5DC0477Du);  // 00612B3E push 0x5DC0477D
    Push(c, c.eax);  // 00612B43 push eax
    CallAt(c, R32(0x9221A4u), 0x00612B4A);  // 00612B44 call [0x009221A4]
    Push(c, c.ebx);  // 00612B4A push ebx
    CallAt(c, 0x0011E540, 0x00612B50);  // 00612B4B call 0x0011E540
    c.eax = R32(0x921F04u);  // 00612B50 mov eax, [0x00921F04]
    c.esp = c.esp + 0xCu;  // 00612B55 add esp, 0x0C
    if (c.eax != c.ebx) {  // 00612B5A jz 0x00612B61
        c.eax = c.eax + 0x4u;  // 00612B5C add eax, 0x04
        goto loc_00612B63;  // 00612B5F jmp 0x00612B63
    }
    c.eax = 0u;  // 00612B61 xor eax, eax
loc_00612B63:
    c.eax = R32(c.eax);  // 00612B63 mov eax, [eax]
    Push(c, 0xD52CC6B7u);  // 00612B65 push 0xD52CC6B7
    Push(c, c.eax);  // 00612B6A push eax
    CallAt(c, R32(0x9221A4u), 0x00612B71);  // 00612B6B call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 00612B71 add esp, 0x08
    Push(c, 0x80F078u);  // 00612B74 push 0x80F078
    c.ecx = c.esp + 0x14u;  // 00612B79 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00612B82);  // 00612B7D call 0x0011EB50
    Push(c, c.ebx);  // 00612B82 push ebx
    Push(c, c.ebx);  // 00612B83 push ebx
    Push(c, c.ebx);  // 00612B84 push ebx
    c.edx = c.esp + 0x1Cu;  // 00612B85 lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00612B89 push 0xD786B4C
    Push(c, c.edx);  // 00612B8E push edx
    W32(c.esp + 0x90u, 0x1u);  // 00612B8F mov dword ptr [esp+0x90], 0x01
    CallAt(c, R32(0x9221C4u), 0x00612BA0);  // 00612B9A call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00612BA0 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00612BA3 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 00612BA7 mov esi, eax
    W32(c.esp + 0x7Cu, c.edi);  // 00612BA9 mov [esp+0x7C], edi
    CallAt(c, 0x0011D640, 0x00612BB2);  // 00612BAD call 0x0011D640
    c.eax = c.esp + 0x20u;  // 00612BB2 lea eax, [esp+0x20]
    Push(c, c.esi);  // 00612BB6 push esi
    Push(c, c.eax);  // 00612BB7 push eax
    CallAt(c, R32(0x922B20u), 0x00612BBE);  // 00612BB8 call [0x00922B20]
    c.ecx = R32(c.eax + 0x4u);  // 00612BBE mov ecx, [eax+0x04]
    c.edx = R32(c.eax + 0x8u);  // 00612BC1 mov edx, [eax+0x08]
    c.ebp = R32(c.eax);  // 00612BC4 mov ebp, [eax]
    c.eax = R32(0x921F04u);  // 00612BC6 mov eax, [0x00921F04]
    c.esi = R32(c.eax + 0x7F8u);  // 00612BCB mov esi, [eax+0x7F8]
    Push(c, 0x18u);  // 00612BD1 push 0x18
    W32(c.esp + 0x24u, c.ecx);  // 00612BD3 mov [esp+0x24], ecx
    W32(c.esp + 0x28u, c.edx);  // 00612BD7 mov [esp+0x28], edx
    CallAt(c, R32(0x922928u), 0x00612BE1);  // 00612BDB call [0x00922928]
    c.esp = c.esp + 0xCu;  // 00612BE1 add esp, 0x0C
    if (c.eax != c.ebx) {  // 00612BE6 jz 0x00612C0D
        c.edx = R32(c.esp + 0x18u);  // 00612BE8 mov edx, [esp+0x18]
        c.ecx = c.eax + 0xCu;  // 00612BEC lea ecx, [eax+0x0C]
        W32(c.eax, 0x7F49E0u);  // 00612BEF mov dword ptr [eax], 0x7F49E0
        W32(c.eax + 0x4u, 0x606710u);  // 00612BF5 mov dword ptr [eax+0x04], 0x606710
        W32(c.eax + 0x8u, c.esi);  // 00612BFC mov [eax+0x08], esi
        W32(c.ecx, c.ebp);  // 00612BFF mov [ecx], ebp
        W32(c.ecx + 0x4u, c.edx);  // 00612C01 mov [ecx+0x04], edx
        c.edx = R32(c.esp + 0x1Cu);  // 00612C04 mov edx, [esp+0x1C]
        W32(c.ecx + 0x8u, c.edx);  // 00612C08 mov [ecx+0x08], edx
        goto loc_00612C0F;  // 00612C0B jmp 0x00612C0F
    }
    c.eax = 0u;  // 00612C0D xor eax, eax
loc_00612C0F:
    Push(c, c.ebx);  // 00612C0F push ebx
    Push(c, c.eax);  // 00612C10 push eax
    Push(c, c.esi);  // 00612C11 push esi
    Push(c, c.ebx);  // 00612C12 push ebx
    Push(c, c.ebx);  // 00612C13 push ebx
    Push(c, c.ebx);  // 00612C14 push ebx
    CallAt(c, R32(0x92216Cu), 0x00612C1B);  // 00612C15 call [0x0092216C]
    c.ecx = R32(0x921F04u);  // 00612C1B mov ecx, [0x00921F04]
    c.esp = c.esp + 0x18u;  // 00612C21 add esp, 0x18
    if (c.ecx != c.ebx) {  // 00612C26 jz 0x00612C2D
        c.ecx = c.ecx + 0x4u;  // 00612C28 add ecx, 0x04
        goto loc_00612C2F;  // 00612C2B jmp 0x00612C2F
    }
    c.ecx = 0u;  // 00612C2D xor ecx, ecx
loc_00612C2F:
    c.eax = 0x15A0EF0u;  // 00612C2F mov eax, 0x15A0EF0
    Push(c, c.eax);  // 00612C34 push eax
    Push(c, c.ecx);  // 00612C35 push ecx
    c.ecx = R32(c.ecx);  // 00612C36 mov ecx, [ecx]
    c.eax = c.esp;  // 00612C38 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00612C3A mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 00612C3E mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00612C45);  // 00612C40 call 0x0011E570
    Push(c, c.ebx);  // 00612C45 push ebx
    CallAt(c, 0x0011E540, 0x00612C4B);  // 00612C46 call 0x0011E540
    c.edx = R32(0x921F04u);  // 00612C4B mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x880u);  // 00612C51 mov eax, [edx+0x880]
    Push(c, c.eax);  // 00612C57 push eax
    CallAt(c, R32(0x92250Cu), 0x00612C5E);  // 00612C58 call [0x0092250C]
    c.esp = c.esp + 0x10u;  // 00612C5E add esp, 0x10
    Push(c, 0x80F060u);  // 00612C61 push 0x80F060
    c.ecx = c.esp + 0x14u;  // 00612C66 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00612C6F);  // 00612C6A call 0x0011EB50
    Push(c, c.ebx);  // 00612C6F push ebx
    Push(c, c.ebx);  // 00612C70 push ebx
    Push(c, c.ebx);  // 00612C71 push ebx
    c.eax = c.esp + 0x1Cu;  // 00612C72 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00612C76 push 0xD786B4C
    Push(c, c.eax);  // 00612C7B push eax
    W32(c.esp + 0x90u, 0x2u);  // 00612C7C mov dword ptr [esp+0x90], 0x02
    CallAt(c, R32(0x9221C4u), 0x00612C8D);  // 00612C87 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00612C8D add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00612C90 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 00612C94 mov esi, eax
    W32(c.esp + 0x7Cu, c.edi);  // 00612C96 mov [esp+0x7C], edi
    CallAt(c, 0x0011D640, 0x00612C9F);  // 00612C9A call 0x0011D640
    c.eax = R32(0x921F04u);  // 00612C9F mov eax, [0x00921F04]
    c.ecx = R32(c.eax + 0x7F8u);  // 00612CA4 mov ecx, [eax+0x7F8]
    c.eax = R32(c.eax + 0x880u);  // 00612CAA mov eax, [eax+0x880]
    Push(c, c.ecx);  // 00612CB0 push ecx
    Push(c, c.eax);  // 00612CB1 push eax
    CallAt(c, R32(0x92268Cu), 0x00612CB8);  // 00612CB2 call [0x0092268C]
    c.ecx = c.esp + 0x4Cu;  // 00612CB8 lea ecx, [esp+0x4C]
    Push(c, c.esi);  // 00612CBC push esi
    Push(c, c.ecx);  // 00612CBD push ecx
    CallAt(c, R32(0x922BA0u), 0x00612CC4);  // 00612CBE call [0x00922BA0]
    c.edx = R32(c.eax);  // 00612CC4 mov edx, [eax]
    W32(c.esp + 0x24u, c.edx);  // 00612CC6 mov [esp+0x24], edx
    c.ecx = R32(c.eax + 0x4u);  // 00612CCA mov ecx, [eax+0x04]
    W32(c.esp + 0x28u, c.ecx);  // 00612CCD mov [esp+0x28], ecx
    c.edx = R32(c.eax + 0x8u);  // 00612CD1 mov edx, [eax+0x08]
    c.eax = c.esp + 0x60u;  // 00612CD4 lea eax, [esp+0x60]
    Push(c, c.esi);  // 00612CD8 push esi
    Push(c, c.eax);  // 00612CD9 push eax
    W32(c.esp + 0x34u, c.edx);  // 00612CDA mov [esp+0x34], edx
    CallAt(c, R32(0x922B20u), 0x00612CE4);  // 00612CDE call [0x00922B20]
    c.ecx = R32(c.eax);  // 00612CE4 mov ecx, [eax]
    W32(c.esp + 0x38u, c.ecx);  // 00612CE6 mov [esp+0x38], ecx
    c.edx = R32(c.eax + 0x4u);  // 00612CEA mov edx, [eax+0x04]
    c.ecx = R32(0x921F04u);  // 00612CED mov ecx, [0x00921F04]
    W32(c.esp + 0x3Cu, c.edx);  // 00612CF3 mov [esp+0x3C], edx
    c.eax = R32(c.eax + 0x8u);  // 00612CF7 mov eax, [eax+0x08]
    Push(c, 0x1u);  // 00612CFA push 0x01
    W32(c.esp + 0x44u, c.eax);  // 00612CFC mov [esp+0x44], eax
    c.eax = R32(c.ecx + 0x880u);  // 00612D00 mov eax, [ecx+0x880]
    c.edx = c.esp + 0x30u;  // 00612D06 lea edx, [esp+0x30]
    Push(c, c.edx);  // 00612D0A push edx
    c.ecx = c.esp + 0x40u;  // 00612D0B lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 00612D0F push ecx
    Push(c, c.eax);  // 00612D10 push eax
    CallAt(c, R32(0x9226F8u), 0x00612D17);  // 00612D11 call [0x009226F8]
    c.edx = R32(0x921F04u);  // 00612D17 mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x854u);  // 00612D1D mov eax, [edx+0x854]
    Push(c, c.eax);  // 00612D23 push eax
    CallAt(c, R32(0x92250Cu), 0x00612D2A);  // 00612D24 call [0x0092250C]
    c.esp = c.esp + 0x2Cu;  // 00612D2A add esp, 0x2C
    Push(c, 0x80F048u);  // 00612D2D push 0x80F048
    c.ecx = c.esp + 0x14u;  // 00612D32 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00612D3B);  // 00612D36 call 0x0011EB50
    Push(c, c.ebx);  // 00612D3B push ebx
    Push(c, c.ebx);  // 00612D3C push ebx
    Push(c, c.ebx);  // 00612D3D push ebx
    W32(c.esp + 0x88u, 0x3u);  // 00612D3E mov dword ptr [esp+0x88], 0x03
    Push(c, 0xD786B4Cu);  // 00612D49 push 0xD786B4C
    c.eax = c.esp + 0x20u;  // 00612D4E lea eax, [esp+0x20]
    Push(c, c.eax);  // 00612D52 push eax
    CallAt(c, R32(0x9221C4u), 0x00612D59);  // 00612D53 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00612D59 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00612D5C lea ecx, [esp+0x10]
    c.esi = c.eax;  // 00612D60 mov esi, eax
    W32(c.esp + 0x7Cu, c.edi);  // 00612D62 mov [esp+0x7C], edi
    CallAt(c, 0x0011D640, 0x00612D6B);  // 00612D66 call 0x0011D640
    c.eax = R32(0x921F04u);  // 00612D6B mov eax, [0x00921F04]
    c.ecx = R32(c.eax + 0x7F8u);  // 00612D70 mov ecx, [eax+0x7F8]
    c.eax = R32(c.eax + 0x854u);  // 00612D76 mov eax, [eax+0x854]
    Push(c, c.ecx);  // 00612D7C push ecx
    Push(c, c.eax);  // 00612D7D push eax
    CallAt(c, R32(0x92268Cu), 0x00612D84);  // 00612D7E call [0x0092268C]
    c.ecx = c.esp + 0x58u;  // 00612D84 lea ecx, [esp+0x58]
    Push(c, c.esi);  // 00612D88 push esi
    Push(c, c.ecx);  // 00612D89 push ecx
    CallAt(c, R32(0x922BA0u), 0x00612D90);  // 00612D8A call [0x00922BA0]
    c.edx = R32(c.eax);  // 00612D90 mov edx, [eax]
    W32(c.esp + 0x30u, c.edx);  // 00612D92 mov [esp+0x30], edx
    c.ecx = R32(c.eax + 0x4u);  // 00612D96 mov ecx, [eax+0x04]
    W32(c.esp + 0x34u, c.ecx);  // 00612D99 mov [esp+0x34], ecx
    c.edx = R32(c.eax + 0x8u);  // 00612D9D mov edx, [eax+0x08]
    c.eax = c.esp + 0x54u;  // 00612DA0 lea eax, [esp+0x54]
    Push(c, c.esi);  // 00612DA4 push esi
    Push(c, c.eax);  // 00612DA5 push eax
    W32(c.esp + 0x40u, c.edx);  // 00612DA6 mov [esp+0x40], edx
    CallAt(c, R32(0x922B20u), 0x00612DB0);  // 00612DAA call [0x00922B20]
    c.ecx = R32(c.eax);  // 00612DB0 mov ecx, [eax]
    W32(c.esp + 0x2Cu, c.ecx);  // 00612DB2 mov [esp+0x2C], ecx
    c.edx = R32(c.eax + 0x4u);  // 00612DB6 mov edx, [eax+0x04]
    c.ecx = R32(0x921F04u);  // 00612DB9 mov ecx, [0x00921F04]
    W32(c.esp + 0x30u, c.edx);  // 00612DBF mov [esp+0x30], edx
    c.eax = R32(c.eax + 0x8u);  // 00612DC3 mov eax, [eax+0x08]
    Push(c, 0x1u);  // 00612DC6 push 0x01
    W32(c.esp + 0x38u, c.eax);  // 00612DC8 mov [esp+0x38], eax
    c.eax = R32(c.ecx + 0x854u);  // 00612DCC mov eax, [ecx+0x854]
    c.edx = c.esp + 0x3Cu;  // 00612DD2 lea edx, [esp+0x3C]
    Push(c, c.edx);  // 00612DD6 push edx
    c.ecx = c.esp + 0x34u;  // 00612DD7 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 00612DDB push ecx
    Push(c, c.eax);  // 00612DDC push eax
    CallAt(c, R32(0x9226F8u), 0x00612DE3);  // 00612DDD call [0x009226F8]
    c.edx = R32(0x921F04u);  // 00612DE3 mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x960u);  // 00612DE9 mov eax, [edx+0x960]
    Push(c, c.eax);  // 00612DEF push eax
    CallAt(c, R32(0x92250Cu), 0x00612DF6);  // 00612DF0 call [0x0092250C]
    c.esp = c.esp + 0x2Cu;  // 00612DF6 add esp, 0x2C
    Push(c, 0x80F030u);  // 00612DF9 push 0x80F030
    c.ecx = c.esp + 0x14u;  // 00612DFE lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00612E07);  // 00612E02 call 0x0011EB50
    Push(c, c.ebx);  // 00612E07 push ebx
    Push(c, c.ebx);  // 00612E08 push ebx
    Push(c, c.ebx);  // 00612E09 push ebx
    c.eax = c.esp + 0x1Cu;  // 00612E0A lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00612E0E push 0xD786B4C
    Push(c, c.eax);  // 00612E13 push eax
    W32(c.esp + 0x90u, 0x4u);  // 00612E14 mov dword ptr [esp+0x90], 0x04
    CallAt(c, R32(0x9221C4u), 0x00612E25);  // 00612E1F call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00612E25 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00612E28 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 00612E2C mov esi, eax
    W32(c.esp + 0x7Cu, c.edi);  // 00612E2E mov [esp+0x7C], edi
    CallAt(c, 0x0011D640, 0x00612E37);  // 00612E32 call 0x0011D640
    c.eax = R32(0x921F04u);  // 00612E37 mov eax, [0x00921F04]
    c.ecx = R32(c.eax + 0x7F8u);  // 00612E3C mov ecx, [eax+0x7F8]
    c.eax = R32(c.eax + 0x960u);  // 00612E42 mov eax, [eax+0x960]
    Push(c, c.ecx);  // 00612E48 push ecx
    Push(c, c.eax);  // 00612E49 push eax
    CallAt(c, R32(0x92268Cu), 0x00612E50);  // 00612E4A call [0x0092268C]
    c.ecx = c.esp + 0x58u;  // 00612E50 lea ecx, [esp+0x58]
    Push(c, c.esi);  // 00612E54 push esi
    Push(c, c.ecx);  // 00612E55 push ecx
    CallAt(c, R32(0x922BA0u), 0x00612E5C);  // 00612E56 call [0x00922BA0]
    c.edx = R32(c.eax);  // 00612E5C mov edx, [eax]
    W32(c.esp + 0x30u, c.edx);  // 00612E5E mov [esp+0x30], edx
    c.ecx = R32(c.eax + 0x4u);  // 00612E62 mov ecx, [eax+0x04]
    W32(c.esp + 0x34u, c.ecx);  // 00612E65 mov [esp+0x34], ecx
    c.edx = R32(c.eax + 0x8u);  // 00612E69 mov edx, [eax+0x08]
    W32(c.esp + 0x38u, c.edx);  // 00612E6C mov [esp+0x38], edx
    c.eax = c.esp + 0x54u;  // 00612E70 lea eax, [esp+0x54]
    Push(c, c.esi);  // 00612E74 push esi
    Push(c, c.eax);  // 00612E75 push eax
    CallAt(c, R32(0x922B20u), 0x00612E7C);  // 00612E76 call [0x00922B20]
    c.ecx = R32(c.eax);  // 00612E7C mov ecx, [eax]
    W32(c.esp + 0x2Cu, c.ecx);  // 00612E7E mov [esp+0x2C], ecx
    c.edx = R32(c.eax + 0x4u);  // 00612E82 mov edx, [eax+0x04]
    c.ecx = R32(0x921F04u);  // 00612E85 mov ecx, [0x00921F04]
    W32(c.esp + 0x30u, c.edx);  // 00612E8B mov [esp+0x30], edx
    c.eax = R32(c.eax + 0x8u);  // 00612E8F mov eax, [eax+0x08]
    Push(c, 0x1u);  // 00612E92 push 0x01
    W32(c.esp + 0x38u, c.eax);  // 00612E94 mov [esp+0x38], eax
    c.eax = R32(c.ecx + 0x960u);  // 00612E98 mov eax, [ecx+0x960]
    c.edx = c.esp + 0x3Cu;  // 00612E9E lea edx, [esp+0x3C]
    Push(c, c.edx);  // 00612EA2 push edx
    c.ecx = c.esp + 0x34u;  // 00612EA3 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 00612EA7 push ecx
    Push(c, c.eax);  // 00612EA8 push eax
    CallAt(c, R32(0x9226F8u), 0x00612EAF);  // 00612EA9 call [0x009226F8]
    c.edx = R32(0x921F04u);  // 00612EAF mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x8B8u);  // 00612EB5 mov eax, [edx+0x8B8]
    Push(c, c.eax);  // 00612EBB push eax
    CallAt(c, R32(0x92250Cu), 0x00612EC2);  // 00612EBC call [0x0092250C]
    c.esp = c.esp + 0x2Cu;  // 00612EC2 add esp, 0x2C
    Push(c, 0x80F018u);  // 00612EC5 push 0x80F018
    c.ecx = c.esp + 0x14u;  // 00612ECA lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00612ED3);  // 00612ECE call 0x0011EB50
    Push(c, c.ebx);  // 00612ED3 push ebx
    Push(c, c.ebx);  // 00612ED4 push ebx
    Push(c, c.ebx);  // 00612ED5 push ebx
    c.eax = c.esp + 0x1Cu;  // 00612ED6 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00612EDA push 0xD786B4C
    Push(c, c.eax);  // 00612EDF push eax
    W32(c.esp + 0x90u, 0x5u);  // 00612EE0 mov dword ptr [esp+0x90], 0x05
    CallAt(c, R32(0x9221C4u), 0x00612EF1);  // 00612EEB call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00612EF1 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00612EF4 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 00612EF8 mov esi, eax
    W32(c.esp + 0x7Cu, c.edi);  // 00612EFA mov [esp+0x7C], edi
    CallAt(c, 0x0011D640, 0x00612F03);  // 00612EFE call 0x0011D640
    c.eax = R32(0x921F04u);  // 00612F03 mov eax, [0x00921F04]
    c.ecx = R32(c.eax + 0x7F8u);  // 00612F08 mov ecx, [eax+0x7F8]
    c.edx = R32(c.eax + 0x8B8u);  // 00612F0E mov edx, [eax+0x8B8]
    Push(c, c.ecx);  // 00612F14 push ecx
    Push(c, c.edx);  // 00612F15 push edx
    CallAt(c, R32(0x92268Cu), 0x00612F1C);  // 00612F16 call [0x0092268C]
    c.eax = c.esp + 0x64u;  // 00612F1C lea eax, [esp+0x64]
    Push(c, c.esi);  // 00612F20 push esi
    Push(c, c.eax);  // 00612F21 push eax
    CallAt(c, R32(0x922BA0u), 0x00612F28);  // 00612F22 call [0x00922BA0]
    c.ecx = R32(c.eax);  // 00612F28 mov ecx, [eax]
    W32(c.esp + 0x3Cu, c.ecx);  // 00612F2A mov [esp+0x3C], ecx
    c.edx = R32(c.eax + 0x4u);  // 00612F2E mov edx, [eax+0x04]
    W32(c.esp + 0x40u, c.edx);  // 00612F31 mov [esp+0x40], edx
    c.eax = R32(c.eax + 0x8u);  // 00612F35 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x78u;  // 00612F38 lea ecx, [esp+0x78]
    Push(c, c.esi);  // 00612F3C push esi
    Push(c, c.ecx);  // 00612F3D push ecx
    W32(c.esp + 0x4Cu, c.eax);  // 00612F3E mov [esp+0x4C], eax
    CallAt(c, R32(0x922B20u), 0x00612F48);  // 00612F42 call [0x00922B20]
    c.edx = R32(c.eax);  // 00612F48 mov edx, [eax]
    W32(c.esp + 0x50u, c.edx);  // 00612F4A mov [esp+0x50], edx
    c.ecx = R32(c.eax + 0x4u);  // 00612F4E mov ecx, [eax+0x04]
    W32(c.esp + 0x54u, c.ecx);  // 00612F51 mov [esp+0x54], ecx
    c.edx = R32(c.eax + 0x8u);  // 00612F55 mov edx, [eax+0x08]
    Push(c, 0x1u);  // 00612F58 push 0x01
    W32(c.esp + 0x5Cu, c.edx);  // 00612F5A mov [esp+0x5C], edx
    c.edx = R32(0x921F04u);  // 00612F5E mov edx, [0x00921F04]
    c.eax = c.esp + 0x48u;  // 00612F64 lea eax, [esp+0x48]
    Push(c, c.eax);  // 00612F68 push eax
    c.eax = R32(c.edx + 0x8B8u);  // 00612F69 mov eax, [edx+0x8B8]
    c.ecx = c.esp + 0x58u;  // 00612F6F lea ecx, [esp+0x58]
    Push(c, c.ecx);  // 00612F73 push ecx
    Push(c, c.eax);  // 00612F74 push eax
    CallAt(c, R32(0x9226F8u), 0x00612F7B);  // 00612F75 call [0x009226F8]
    c.ecx = R32(0x921F04u);  // 00612F7B mov ecx, [0x00921F04]
    W8(c.ecx + 0x260u, uint8_t((c.ebx & 0xFF)));  // 00612F81 mov byte ptr [ecx+0x260], bl
    c.ecx = R32(c.esp + 0x9Cu);  // 00612F87 mov ecx, [esp+0x9C]
    c.esp = c.esp + 0x28u;  // 00612F8E add esp, 0x28
    W32(c.fs_base, c.ecx);  // 00612F91 mov fs:[0x00000000], ecx
    c.edi = Pop(c);  // 00612F98 pop edi
    c.esi = Pop(c);  // 00612F99 pop esi
    c.ebp = Pop(c);  // 00612F9A pop ebp
    c.ebx = Pop(c);  // 00612F9B pop ebx
    c.esp = c.esp + 0x70u;  // 00612F9C add esp, 0x70
    return Ret(c);  // 00612F9F ret
}

// BroLvl_pianlupo_TruckKillerWaves (00623BE0): calls ScrWait_NotifyName ("reached_end_node"), Scr_WaitTill, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's Ent_UseBy, the script interface's Scr_QueueNotify, the script interface's Vehicle_MakeUnusable, the script interface's GScr_SetEntFlag400, the script interface's Ent_SetFlag100000, the script interface's ScrEnt_GetOrigin ("script_model"), the script interface's GScr_Spawn, the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_SetAngles, the script interface's GScr_SetModel ("v_m3a1_halftrack_qd50_door"), ScrField_fire_sound_IsDefined_PIANLUPO, ScrIface_Jump9E8 ("truck_killer"), ScriptKeyTable_GetString, the script interface's GScr_Delete, ScrIface_Jump9E8 ("wave2"), ScriptKeyTable_GetString, the script interface's Scr_QueueNotify, the script interface's GScr_Delete, ScrIface_Jump9E8 ("wave3"), ScriptKeyTable_GetString, BroLvl_pianlupo_GetEntKey8DC89B75 ("wave_on_the_way"), BroLvl_pianlupo_GetEntKey8DC89B75 ("PanzerIV"), BroLvl_pianlupo_GetEntKey8DC89B75 ("ev6b_plane"), BroLvl_pianlupo_GetEntKey8DC89B75 ("stuka_hill_bomber"), BroLvl_pianlupo_GetEntKey8DC89B75 ("stuka_ruins_bomber"), BroLvl_pianlupo_GetEntKey8DC89B75 ("hanomag_bridge"), BroLvl_pianlupo_GetEntKey8DC89B75 ("ev6_hano1"), BroLvl_pianlupo_GetEntKey8DC89B75 ("ev6_hano2"), BroLvl_pianlupo_GetEntKey8DC89B75 ("ev6_hano3"), BroLvl_pianlupo_GetEntKey8DC89B75 ("jeep_crash"), BroLvl_pianlupo_GetEntKey8DC89B75 ("ev6_tank"), BroLvl_pianlupo_GetEntKey8DC89B75 ("intro_truck1"), BroLvl_pianlupo_GetEntKey8DC89B75 ("intro_truck2"), the script interface's Scr_QueueNotify (notify hashes 0xFFFFFFFF, 0x4CEAB38D, 0x8DC89B75, 0x13667E49, 0xB805AC3C, 0xB5AF25D3); in an SEH frame, its script strings released
void BroLvl_pianlupo_TruckKillerWaves(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00623BE0 push 0xFFFFFFFF
    Push(c, 0x355106u);  // 00623BE2 push 0x355106
    c.eax = R32(c.fs_base);  // 00623BE7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00623BED push eax
    W32(c.fs_base, c.esp);  // 00623BEE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x1Cu;  // 00623BF5 sub esp, 0x1C
    Push(c, c.esi);  // 00623BF8 push esi
    Push(c, c.edi);  // 00623BF9 push edi
    c.edi = R32(c.esp + 0x34u);  // 00623BFA mov edi, [esp+0x34]
    Push(c, 0x83ABFCu);  // 00623BFE push 0x83ABFC
    Push(c, c.ecx);  // 00623C03 push ecx
    c.eax = c.esp;  // 00623C04 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 00623C06 mov [esp+0x10], esp
    W32(c.eax, c.edi);  // 00623C0A mov [eax], edi
    CallAt(c, 0x0011E750, 0x00623C11);  // 00623C0C call 0x0011E750
    c.ecx = R32(0x921F04u);  // 00623C11 mov ecx, [0x00921F04]
    c.eax = R32(c.ecx + 0x990u);  // 00623C17 mov eax, [ecx+0x990]
    c.esp = c.esp + 0x8u;  // 00623C1D add esp, 0x08
    if (c.edi != c.eax) goto loc_00623E01;  // 00623C22 jnz 0x00623E01
    c.eax = 0x96276247u;  // 00623C28 mov eax, 0x96276247
    Push(c, c.eax);  // 00623C2D push eax
    Push(c, c.ecx);  // 00623C2E push ecx
    c.ecx = R32(c.ecx + 0x4u);  // 00623C2F mov ecx, [ecx+0x04]
    c.eax = c.esp;  // 00623C32 mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 00623C34 mov [esp+0x3C], esp
    W32(c.eax, c.ecx);  // 00623C38 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00623C3F);  // 00623C3A call 0x0011E570
    c.eax = R32(0x921F04u);  // 00623C3F mov eax, [0x00921F04]
    c.esp = c.esp + 0x8u;  // 00623C44 add esp, 0x08
    if (c.eax != 0) {  // 00623C49 jz 0x00623C50
        c.eax = c.eax + 0x4u;  // 00623C4B add eax, 0x04
        goto loc_00623C52;  // 00623C4E jmp 0x00623C52
    }
    c.eax = 0u;  // 00623C50 xor eax, eax
loc_00623C52:
    c.esi = R32(c.eax);  // 00623C52 mov esi, [eax]
    Push(c, 0xCu);  // 00623C54 push 0x0C
    CallAt(c, R32(0x922928u), 0x00623C5C);  // 00623C56 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00623C5C add esp, 0x04
    if (c.eax != 0) {  // 00623C61 jz 0x00623C75
        W32(c.eax, 0x7F5BA0u);  // 00623C63 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x61CC10u);  // 00623C69 mov dword ptr [eax+0x04], 0x61CC10
        W32(c.eax + 0x8u, c.esi);  // 00623C70 mov [eax+0x08], esi
        goto loc_00623C77;  // 00623C73 jmp 0x00623C77
    }
    c.eax = 0u;  // 00623C75 xor eax, eax
loc_00623C77:
    Push(c, 0x0u);  // 00623C77 push 0x00
    Push(c, c.eax);  // 00623C79 push eax
    Push(c, c.esi);  // 00623C7A push esi
    Push(c, 0x0u);  // 00623C7B push 0x00
    Push(c, 0x0u);  // 00623C7D push 0x00
    Push(c, 0x0u);  // 00623C7F push 0x00
    CallAt(c, R32(0x92216Cu), 0x00623C87);  // 00623C81 call [0x0092216C]
    c.eax = R32(0x921F04u);  // 00623C87 mov eax, [0x00921F04]
    c.ecx = R32(c.eax + 0x7F8u);  // 00623C8C mov ecx, [eax+0x7F8]
    c.eax = R32(c.eax + 0x990u);  // 00623C92 mov eax, [eax+0x990]
    Push(c, c.ecx);  // 00623C98 push ecx
    Push(c, c.eax);  // 00623C99 push eax
    CallAt(c, R32(0x92252Cu), 0x00623CA0);  // 00623C9A call [0x0092252C]
    c.eax = R32(0x921F04u);  // 00623CA0 mov eax, [0x00921F04]
    c.esp = c.esp + 0x20u;  // 00623CA5 add esp, 0x20
    if (c.eax != 0) {  // 00623CAA jz 0x00623CB1
        c.eax = c.eax + 0x4u;  // 00623CAC add eax, 0x04
        goto loc_00623CB3;  // 00623CAF jmp 0x00623CB3
    }
    c.eax = 0u;  // 00623CB1 xor eax, eax
loc_00623CB3:
    c.eax = R32(c.eax);  // 00623CB3 mov eax, [eax]
    Push(c, 0x4CEAB38Du);  // 00623CB5 push 0x4CEAB38D
    Push(c, c.eax);  // 00623CBA push eax
    CallAt(c, R32(0x9221A4u), 0x00623CC1);  // 00623CBB call [0x009221A4]
    c.edx = R32(0x921F04u);  // 00623CC1 mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x990u);  // 00623CC7 mov eax, [edx+0x990]
    Push(c, c.eax);  // 00623CCD push eax
    CallAt(c, R32(0x9228B8u), 0x00623CD4);  // 00623CCE call [0x009228B8]
    c.eax = R32(0x921F04u);  // 00623CD4 mov eax, [0x00921F04]
    c.eax = R32(c.eax + 0x990u);  // 00623CD9 mov eax, [eax+0x990]
    Push(c, c.eax);  // 00623CDF push eax
    CallAt(c, R32(0x922568u), 0x00623CE6);  // 00623CE0 call [0x00922568]
    c.eax = R32(0x921F04u);  // 00623CE6 mov eax, [0x00921F04]
    W32(c.eax + 0x83Cu, R32(c.eax + 0x83Cu) | 0x4u);  // 00623CEB or dword ptr [eax+0x83C], 0x04
    c.ecx = R32(0x921F04u);  // 00623CF2 mov ecx, [0x00921F04]
    c.eax = R32(c.ecx + 0x7F8u);  // 00623CF8 mov eax, [ecx+0x7F8]
    Push(c, 0x1u);  // 00623CFE push 0x01
    Push(c, c.eax);  // 00623D00 push eax
    CallAt(c, R32(0x92281Cu), 0x00623D07);  // 00623D01 call [0x0092281C]
    c.esp = c.esp + 0x18u;  // 00623D07 add esp, 0x18
    Push(c, 0x83AB98u);  // 00623D0A push 0x83AB98
    c.ecx = c.esp + 0x38u;  // 00623D0F lea ecx, [esp+0x38]
    CallAt(c, 0x0011EB50, 0x00623D18);  // 00623D13 call 0x0011EB50
    c.edx = R32(0x921F04u);  // 00623D18 mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x990u);  // 00623D1E mov eax, [edx+0x990]
    Push(c, c.eax);  // 00623D24 push eax
    c.ecx = c.esp + 0x1Cu;  // 00623D25 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00623D29 push ecx
    W32(c.esp + 0x34u, 0x0u);  // 00623D2A mov dword ptr [esp+0x34], 0x00
    CallAt(c, R32(0x922B20u), 0x00623D38);  // 00623D32 call [0x00922B20]
    c.edx = R32(c.eax);  // 00623D38 mov edx, [eax]
    W32(c.esp + 0x14u, c.edx);  // 00623D3A mov [esp+0x14], edx
    c.ecx = R32(c.eax + 0x4u);  // 00623D3E mov ecx, [eax+0x04]
    W32(c.esp + 0x18u, c.ecx);  // 00623D41 mov [esp+0x18], ecx
    c.edx = R32(c.eax + 0x8u);  // 00623D45 mov edx, [eax+0x08]
    Push(c, 0x0u);  // 00623D48 push 0x00
    c.eax = c.esp + 0x18u;  // 00623D4A lea eax, [esp+0x18]
    Push(c, c.eax);  // 00623D4E push eax
    c.ecx = c.esp + 0x44u;  // 00623D4F lea ecx, [esp+0x44]
    Push(c, c.ecx);  // 00623D53 push ecx
    W32(c.esp + 0x28u, c.edx);  // 00623D54 mov [esp+0x28], edx
    CallAt(c, R32(0x9222F0u), 0x00623D5E);  // 00623D58 call [0x009222F0]
    c.edx = R32(0x921F04u);  // 00623D5E mov edx, [0x00921F04]
    c.esi = c.esi | 0xFFFFFFFFu;  // 00623D64 or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 00623D67 add esp, 0x14
    c.ecx = c.esp + 0x34u;  // 00623D6A lea ecx, [esp+0x34]
    W32(c.edx + 0x988u, c.eax);  // 00623D6E mov [edx+0x988], eax
    W32(c.esp + 0x2Cu, c.esi);  // 00623D74 mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x00623D7D);  // 00623D78 call 0x0011D640
    c.eax = R32(0x921F04u);  // 00623D7D mov eax, [0x00921F04]
    c.ecx = R32(c.eax + 0x990u);  // 00623D82 mov ecx, [eax+0x990]
    Push(c, c.ecx);  // 00623D88 push ecx
    c.edx = c.esp + 0x1Cu;  // 00623D89 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00623D8D push edx
    CallAt(c, R32(0x922BA0u), 0x00623D94);  // 00623D8E call [0x00922BA0]
    c.edx = R32(c.eax);  // 00623D94 mov edx, [eax]
    Push(c, c.ecx);  // 00623D96 push ecx
    c.ecx = c.esp;  // 00623D97 mov ecx, esp
    W32(c.ecx, c.edx);  // 00623D99 mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 00623D9B mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00623D9E mov eax, [eax+0x08]
    W32(c.ecx + 0x4u, c.edx);  // 00623DA1 mov [ecx+0x04], edx
    W32(c.ecx + 0x8u, c.eax);  // 00623DA4 mov [ecx+0x08], eax
    c.ecx = R32(0x921F04u);  // 00623DA7 mov ecx, [0x00921F04]
    c.edx = R32(c.ecx + 0x988u);  // 00623DAD mov edx, [ecx+0x988]
    Push(c, c.edx);  // 00623DB3 push edx
    CallAt(c, R32(0x922BA4u), 0x00623DBA);  // 00623DB4 call [0x00922BA4]
    c.esp = c.esp + 0x10u;  // 00623DBA add esp, 0x10
    Push(c, 0x810840u);  // 00623DBD push 0x810840
    c.ecx = c.esp + 0x38u;  // 00623DC2 lea ecx, [esp+0x38]
    CallAt(c, 0x0011EB50, 0x00623DCB);  // 00623DC6 call 0x0011EB50
    c.eax = R32(0x921F04u);  // 00623DCB mov eax, [0x00921F04]
    c.ecx = R32(c.eax + 0x844u);  // 00623DD0 mov ecx, [eax+0x844]
    c.eax = R32(c.eax + 0x988u);  // 00623DD6 mov eax, [eax+0x988]
    Push(c, c.ecx);  // 00623DDC push ecx
    W32(c.esp + 0x30u, 0x1u);  // 00623DDD mov dword ptr [esp+0x30], 0x01
    c.ecx = c.esp + 0x38u;  // 00623DE5 lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 00623DE9 push ecx
    Push(c, c.eax);  // 00623DEA push eax
    CallAt(c, R32(0x922548u), 0x00623DF1);  // 00623DEB call [0x00922548]
    c.esp = c.esp + 0xCu;  // 00623DF1 add esp, 0x0C
    c.ecx = c.esp + 0x34u;  // 00623DF4 lea ecx, [esp+0x34]
    W32(c.esp + 0x2Cu, c.esi);  // 00623DF8 mov [esp+0x2C], esi
    CallAt(c, 0x0011D640, 0x00623E01);  // 00623DFC call 0x0011D640
loc_00623E01:
    Push(c, c.ecx);  // 00623E01 push ecx
    c.eax = c.esp;  // 00623E02 mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 00623E04 mov [esp+0x38], esp
    c.esi = c.esp + 0x38u;  // 00623E08 lea esi, [esp+0x38]
    W32(c.eax, c.edi);  // 00623E0C mov [eax], edi
    CallAt(c, 0x00612230, 0x00623E13);  // 00623E0E call 0x00612230
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00623E13 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 00623E15 add esp, 0x04
    if ((c.ecx & 0xFF) == 0) goto loc_00624182;  // 00623E1A jz 0x00624182
    Push(c, 0x810830u);  // 00623E20 push 0x810830
    Push(c, c.edi);  // 00623E25 push edi
    CallAt(c, 0x0011DB20, 0x00623E2B);  // 00623E26 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00623E2B add esp, 0x04
    if (c.eax == 0) {  // 00623E30 jnz 0x00623E37
        c.eax = 0x922E94u;  // 00623E32 mov eax, 0x922E94
    }
    Push(c, 0x8DC89B75u);  // 00623E37 push 0x8DC89B75
    c.ecx = c.eax;  // 00623E3C mov ecx, eax
    CallAt(c, 0x00458DA0, 0x00623E43);  // 00623E3E call 0x00458DA0
    Push(c, c.eax);  // 00623E43 push eax
    CallAt(c, 0x0011D7C0, 0x00623E49);  // 00623E44 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 00623E49 add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_00623E6B;  // 00623E4E jz 0x00623E6B
loc_00623E50:
    Push(c, c.edi);  // 00623E50 push edi
    CallAt(c, R32(0x922540u), 0x00623E57);  // 00623E51 call [0x00922540]
    c.esp = c.esp + 0x4u;  // 00623E57 add esp, 0x04
    c.ecx = R32(c.esp + 0x24u);  // 00623E5A mov ecx, [esp+0x24]
    W32(c.fs_base, c.ecx);  // 00623E5E mov fs:[0x00000000], ecx
    c.edi = Pop(c);  // 00623E65 pop edi
    c.esi = Pop(c);  // 00623E66 pop esi
    c.esp = c.esp + 0x28u;  // 00623E67 add esp, 0x28
    return Ret(c);  // 00623E6A ret
loc_00623E6B:
    Push(c, 0x810828u);  // 00623E6B push 0x810828
    Push(c, c.edi);  // 00623E70 push edi
    CallAt(c, 0x0011DB20, 0x00623E76);  // 00623E71 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00623E76 add esp, 0x04
    if (c.eax == 0) {  // 00623E7B jnz 0x00623E82
        c.eax = 0x922E94u;  // 00623E7D mov eax, 0x922E94
    }
    Push(c, 0x8DC89B75u);  // 00623E82 push 0x8DC89B75
    c.ecx = c.eax;  // 00623E87 mov ecx, eax
    CallAt(c, 0x00458DA0, 0x00623E8E);  // 00623E89 call 0x00458DA0
    Push(c, c.eax);  // 00623E8E push eax
    CallAt(c, 0x0011D7C0, 0x00623E94);  // 00623E8F call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 00623E94 add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_00623EC2;  // 00623E99 jz 0x00623EC2
loc_00623E9B:
    Push(c, 0x6730AE8u);  // 00623E9B push 0x6730AE8
    Push(c, c.edi);  // 00623EA0 push edi
    CallAt(c, R32(0x9221A4u), 0x00623EA7);  // 00623EA1 call [0x009221A4]
    Push(c, c.edi);  // 00623EA7 push edi
    CallAt(c, R32(0x922540u), 0x00623EAE);  // 00623EA8 call [0x00922540]
    c.esp = c.esp + 0xCu;  // 00623EAE add esp, 0x0C
    c.ecx = R32(c.esp + 0x24u);  // 00623EB1 mov ecx, [esp+0x24]
    W32(c.fs_base, c.ecx);  // 00623EB5 mov fs:[0x00000000], ecx
    c.edi = Pop(c);  // 00623EBC pop edi
    c.esi = Pop(c);  // 00623EBD pop esi
    c.esp = c.esp + 0x28u;  // 00623EBE add esp, 0x28
    return Ret(c);  // 00623EC1 ret
loc_00623EC2:
    Push(c, 0x810820u);  // 00623EC2 push 0x810820
    Push(c, c.edi);  // 00623EC7 push edi
    CallAt(c, 0x0011DB20, 0x00623ECD);  // 00623EC8 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00623ECD add esp, 0x04
    if (c.eax == 0) {  // 00623ED2 jnz 0x00623ED9
        c.eax = 0x922E94u;  // 00623ED4 mov eax, 0x922E94
    }
    Push(c, 0x8DC89B75u);  // 00623ED9 push 0x8DC89B75
    c.ecx = c.eax;  // 00623EDE mov ecx, eax
    CallAt(c, 0x00458DA0, 0x00623EE5);  // 00623EE0 call 0x00458DA0
    Push(c, c.eax);  // 00623EE5 push eax
    CallAt(c, 0x0011D7C0, 0x00623EEB);  // 00623EE6 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 00623EEB add esp, 0x08
    if ((c.eax & 0xFF) != 0) goto loc_00623E9B;  // 00623EF0 jnz 0x00623E9B
    Push(c, 0x80E6CCu);  // 00623EF2 push 0x80E6CC
    Push(c, c.ecx);  // 00623EF7 push ecx
    c.eax = c.esp;  // 00623EF8 mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 00623EFA mov [esp+0x3C], esp
    W32(c.eax, c.edi);  // 00623EFE mov [eax], edi
    CallAt(c, 0x00612200, 0x00623F05);  // 00623F00 call 0x00612200
    c.esp = c.esp + 0x4u;  // 00623F05 add esp, 0x04
    Push(c, c.eax);  // 00623F08 push eax
    CallAt(c, 0x0011D7C0, 0x00623F0E);  // 00623F09 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 00623F0E add esp, 0x08
    if ((c.eax & 0xFF) != 0) goto loc_00623E9B;  // 00623F13 jnz 0x00623E9B
    Push(c, 0x7F6638u);  // 00623F15 push 0x7F6638
    Push(c, c.ecx);  // 00623F1A push ecx
    c.eax = c.esp;  // 00623F1B mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 00623F1D mov [esp+0x3C], esp
    W32(c.eax, c.edi);  // 00623F21 mov [eax], edi
    CallAt(c, 0x00612200, 0x00623F28);  // 00623F23 call 0x00612200
    c.esp = c.esp + 0x4u;  // 00623F28 add esp, 0x04
    Push(c, c.eax);  // 00623F2B push eax
    CallAt(c, 0x0011D7C0, 0x00623F31);  // 00623F2C call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 00623F31 add esp, 0x08
    if ((c.eax & 0xFF) != 0) goto loc_00623E50;  // 00623F36 jnz 0x00623E50
    Push(c, 0x810814u);  // 00623F3C push 0x810814
    Push(c, c.ecx);  // 00623F41 push ecx
    c.eax = c.esp;  // 00623F42 mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 00623F44 mov [esp+0x3C], esp
    W32(c.eax, c.edi);  // 00623F48 mov [eax], edi
    CallAt(c, 0x00612200, 0x00623F4F);  // 00623F4A call 0x00612200
    c.esp = c.esp + 0x4u;  // 00623F4F add esp, 0x04
    Push(c, c.eax);  // 00623F52 push eax
    CallAt(c, 0x0011D7C0, 0x00623F58);  // 00623F53 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 00623F58 add esp, 0x08
    if ((c.eax & 0xFF) != 0) goto loc_00623E50;  // 00623F5D jnz 0x00623E50
    Push(c, 0x810800u);  // 00623F63 push 0x810800
    Push(c, c.ecx);  // 00623F68 push ecx
    c.eax = c.esp;  // 00623F69 mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 00623F6B mov [esp+0x3C], esp
    W32(c.eax, c.edi);  // 00623F6F mov [eax], edi
    CallAt(c, 0x00612200, 0x00623F76);  // 00623F71 call 0x00612200
    c.esp = c.esp + 0x4u;  // 00623F76 add esp, 0x04
    Push(c, c.eax);  // 00623F79 push eax
    CallAt(c, 0x0011D7C0, 0x00623F7F);  // 00623F7A call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 00623F7F add esp, 0x08
    if ((c.eax & 0xFF) != 0) goto loc_00623E9B;  // 00623F84 jnz 0x00623E9B
    Push(c, 0x8107ECu);  // 00623F8A push 0x8107EC
    Push(c, c.ecx);  // 00623F8F push ecx
    c.eax = c.esp;  // 00623F90 mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 00623F92 mov [esp+0x3C], esp
    W32(c.eax, c.edi);  // 00623F96 mov [eax], edi
    CallAt(c, 0x00612200, 0x00623F9D);  // 00623F98 call 0x00612200
    c.esp = c.esp + 0x4u;  // 00623F9D add esp, 0x04
    Push(c, c.eax);  // 00623FA0 push eax
    CallAt(c, 0x0011D7C0, 0x00623FA6);  // 00623FA1 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 00623FA6 add esp, 0x08
    if ((c.eax & 0xFF) != 0) goto loc_00623E9B;  // 00623FAB jnz 0x00623E9B
    Push(c, 0x8107DCu);  // 00623FB1 push 0x8107DC
    Push(c, c.ecx);  // 00623FB6 push ecx
    c.eax = c.esp;  // 00623FB7 mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 00623FB9 mov [esp+0x3C], esp
    W32(c.eax, c.edi);  // 00623FBD mov [eax], edi
    CallAt(c, 0x00612200, 0x00623FC4);  // 00623FBF call 0x00612200
    c.esp = c.esp + 0x4u;  // 00623FC4 add esp, 0x04
    Push(c, c.eax);  // 00623FC7 push eax
    CallAt(c, 0x0011D7C0, 0x00623FCD);  // 00623FC8 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 00623FCD add esp, 0x08
    if ((c.eax & 0xFF) == 0) {  // 00623FD2 jnz 0x00624092
        Push(c, 0x8107D0u);  // 00623FD8 push 0x8107D0
        Push(c, c.ecx);  // 00623FDD push ecx
        c.eax = c.esp;  // 00623FDE mov eax, esp
        W32(c.esp + 0x3Cu, c.esp);  // 00623FE0 mov [esp+0x3C], esp
        W32(c.eax, c.edi);  // 00623FE4 mov [eax], edi
        CallAt(c, 0x00612200, 0x00623FEB);  // 00623FE6 call 0x00612200
        c.esp = c.esp + 0x4u;  // 00623FEB add esp, 0x04
        Push(c, c.eax);  // 00623FEE push eax
        CallAt(c, 0x0011D7C0, 0x00623FF4);  // 00623FEF call 0x0011D7C0
        c.esp = c.esp + 0x8u;  // 00623FF4 add esp, 0x08
        if ((c.eax & 0xFF) != 0) {  // 00623FF9 jz 0x00624023
            c.eax = R32(0x921F04u);  // 00623FFB mov eax, [0x00921F04]
            if (c.eax != 0) {  // 00624002 jz 0x00624014
                c.eax = c.eax + 0x4u;  // 00624004 add eax, 0x04
                c.eax = R32(c.eax);  // 00624007 mov eax, [eax]
                Push(c, 0x13667E49u);  // 00624009 push 0x13667E49
                Push(c, c.eax);  // 0062400E push eax
                goto loc_00624179;  // 0062400F jmp 0x00624179
            }
            c.eax = 0u;  // 00624014 xor eax, eax
            c.eax = R32(c.eax);  // 00624016 mov eax, [eax]
            Push(c, 0x13667E49u);  // 00624018 push 0x13667E49
            Push(c, c.eax);  // 0062401D push eax
            goto loc_00624179;  // 0062401E jmp 0x00624179
        }
        Push(c, 0x8107C4u);  // 00624023 push 0x8107C4
        Push(c, c.ecx);  // 00624028 push ecx
        c.eax = c.esp;  // 00624029 mov eax, esp
        W32(c.esp + 0x3Cu, c.esp);  // 0062402B mov [esp+0x3C], esp
        W32(c.eax, c.edi);  // 0062402F mov [eax], edi
        CallAt(c, 0x00612200, 0x00624036);  // 00624031 call 0x00612200
        c.esp = c.esp + 0x4u;  // 00624036 add esp, 0x04
        Push(c, c.eax);  // 00624039 push eax
        CallAt(c, 0x0011D7C0, 0x0062403F);  // 0062403A call 0x0011D7C0
        c.esp = c.esp + 0x8u;  // 0062403F add esp, 0x08
        if ((c.eax & 0xFF) != 0) {  // 00624044 jz 0x0062406F
            c.eax = R32(0x921F04u);  // 00624046 mov eax, [0x00921F04]
            if (c.eax != 0) {  // 0062404D jz 0x00624060
                c.ecx = R32(c.eax + 0x4u);  // 0062404F mov ecx, [eax+0x04]
                c.eax = c.eax + 0x4u;  // 00624052 add eax, 0x04
                Push(c, 0x13667E49u);  // 00624055 push 0x13667E49
                Push(c, c.ecx);  // 0062405A push ecx
                goto loc_00624179;  // 0062405B jmp 0x00624179
            }
            c.eax = 0u;  // 00624060 xor eax, eax
            c.ecx = R32(c.eax);  // 00624062 mov ecx, [eax]
            Push(c, 0x13667E49u);  // 00624064 push 0x13667E49
            Push(c, c.ecx);  // 00624069 push ecx
            goto loc_00624179;  // 0062406A jmp 0x00624179
        }
        Push(c, 0x8107B8u);  // 0062406F push 0x8107B8
        Push(c, c.ecx);  // 00624074 push ecx
        c.eax = c.esp;  // 00624075 mov eax, esp
        W32(c.esp + 0x3Cu, c.esp);  // 00624077 mov [esp+0x3C], esp
        W32(c.eax, c.edi);  // 0062407B mov [eax], edi
        CallAt(c, 0x00612200, 0x00624082);  // 0062407D call 0x00612200
        c.esp = c.esp + 0x4u;  // 00624082 add esp, 0x04
        Push(c, c.eax);  // 00624085 push eax
        CallAt(c, 0x0011D7C0, 0x0062408B);  // 00624086 call 0x0011D7C0
        c.esp = c.esp + 0x8u;  // 0062408B add esp, 0x08
        if ((c.eax & 0xFF) == 0) goto loc_006240BB;  // 00624090 jz 0x006240BB
    }
    c.eax = R32(0x921F04u);  // 00624092 mov eax, [0x00921F04]
    if (c.eax != 0) {  // 00624099 jz 0x006240AC
        c.edx = R32(c.eax + 0x4u);  // 0062409B mov edx, [eax+0x04]
        c.eax = c.eax + 0x4u;  // 0062409E add eax, 0x04
        Push(c, 0x13667E49u);  // 006240A1 push 0x13667E49
        Push(c, c.edx);  // 006240A6 push edx
        goto loc_00624179;  // 006240A7 jmp 0x00624179
    }
    c.eax = 0u;  // 006240AC xor eax, eax
    c.edx = R32(c.eax);  // 006240AE mov edx, [eax]
    Push(c, 0x13667E49u);  // 006240B0 push 0x13667E49
    Push(c, c.edx);  // 006240B5 push edx
    goto loc_00624179;  // 006240B6 jmp 0x00624179
loc_006240BB:
    Push(c, 0x8107ACu);  // 006240BB push 0x8107AC
    Push(c, c.ecx);  // 006240C0 push ecx
    c.eax = c.esp;  // 006240C1 mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 006240C3 mov [esp+0x3C], esp
    W32(c.eax, c.edi);  // 006240C7 mov [eax], edi
    CallAt(c, 0x00612200, 0x006240CE);  // 006240C9 call 0x00612200
    c.esp = c.esp + 0x4u;  // 006240CE add esp, 0x04
    Push(c, c.eax);  // 006240D1 push eax
    CallAt(c, 0x0011D7C0, 0x006240D7);  // 006240D2 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 006240D7 add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 006240DC jz 0x00624103
        c.eax = R32(0x921F04u);  // 006240DE mov eax, [0x00921F04]
        if (c.eax != 0) {  // 006240E5 jz 0x006240F7
            c.eax = c.eax + 0x4u;  // 006240E7 add eax, 0x04
            c.eax = R32(c.eax);  // 006240EA mov eax, [eax]
            Push(c, 0xB805AC3Cu);  // 006240EC push 0xB805AC3C
            Push(c, c.eax);  // 006240F1 push eax
            goto loc_00624179;  // 006240F2 jmp 0x00624179
        }
        c.eax = 0u;  // 006240F7 xor eax, eax
        c.eax = R32(c.eax);  // 006240F9 mov eax, [eax]
        Push(c, 0xB805AC3Cu);  // 006240FB push 0xB805AC3C
        Push(c, c.eax);  // 00624100 push eax
        goto loc_00624179;  // 00624101 jmp 0x00624179
    }
    Push(c, 0x8107A0u);  // 00624103 push 0x8107A0
    Push(c, c.ecx);  // 00624108 push ecx
    c.eax = c.esp;  // 00624109 mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 0062410B mov [esp+0x3C], esp
    W32(c.eax, c.edi);  // 0062410F mov [eax], edi
    CallAt(c, 0x00612200, 0x00624116);  // 00624111 call 0x00612200
    c.esp = c.esp + 0x4u;  // 00624116 add esp, 0x04
    Push(c, c.eax);  // 00624119 push eax
    CallAt(c, 0x0011D7C0, 0x0062411F);  // 0062411A call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0062411F add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 00624124 jz 0x0062412D
        Push(c, 0x8502C0Bu);  // 00624126 push 0x8502C0B
        goto loc_00624178;  // 0062412B jmp 0x00624178
    }
    Push(c, 0x810790u);  // 0062412D push 0x810790
    Push(c, c.ecx);  // 00624132 push ecx
    c.eax = c.esp;  // 00624133 mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 00624135 mov [esp+0x3C], esp
    W32(c.eax, c.edi);  // 00624139 mov [eax], edi
    CallAt(c, 0x00612200, 0x00624140);  // 0062413B call 0x00612200
    c.esp = c.esp + 0x4u;  // 00624140 add esp, 0x04
    Push(c, c.eax);  // 00624143 push eax
    CallAt(c, 0x0011D7C0, 0x00624149);  // 00624144 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 00624149 add esp, 0x08
    if ((c.eax & 0xFF) == 0) {  // 0062414E jnz 0x00624173
        Push(c, 0x810780u);  // 00624150 push 0x810780
        Push(c, c.ecx);  // 00624155 push ecx
        c.eax = c.esp;  // 00624156 mov eax, esp
        W32(c.esp + 0x3Cu, c.esp);  // 00624158 mov [esp+0x3C], esp
        W32(c.eax, c.edi);  // 0062415C mov [eax], edi
        CallAt(c, 0x00612200, 0x00624163);  // 0062415E call 0x00612200
        c.esp = c.esp + 0x4u;  // 00624163 add esp, 0x04
        Push(c, c.eax);  // 00624166 push eax
        CallAt(c, 0x0011D7C0, 0x0062416C);  // 00624167 call 0x0011D7C0
        c.esp = c.esp + 0x8u;  // 0062416C add esp, 0x08
        if ((c.eax & 0xFF) == 0) goto loc_00624182;  // 00624171 jz 0x00624182
    }
    Push(c, 0xB5AF25D3u);  // 00624173 push 0xB5AF25D3
loc_00624178:
    Push(c, c.edi);  // 00624178 push edi
loc_00624179:
    CallAt(c, R32(0x9221A4u), 0x0062417F);  // 00624179 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 0062417F add esp, 0x08
loc_00624182:
    c.ecx = R32(c.esp + 0x24u);  // 00624182 mov ecx, [esp+0x24]
    c.edi = Pop(c);  // 00624186 pop edi
    W32(c.fs_base, c.ecx);  // 00624187 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0062418E pop esi
    c.esp = c.esp + 0x28u;  // 0062418F add esp, 0x28
    return Ret(c);  // 00624192 ret
}

// BroLvl_pianlupo_PrintScriptMessage (00627360): calls Scr_EndOnString ("death"), ScrCall_ScrEnt_GetTargetname ("event", "dialogue"), ScrCall_ScrEnt_GetTargetname, BroLvl_pianlupo_SendGameMessageBold, BroLvl_pianlupo_SendGameMessageBold ("hint", "^3Hint: ", "todo"), ScrCall_ScrActor_GetString_ec ("No-Namer( "), BroLvl_pianlupo_SendGameMessageBold, the script interface's GScr_GetTime, _ftol (5 times), DynArray_ReserveString_PROLOGUE, the script interface's GScr_GetTime, the script interface's ScrEnt_GetOrigin, Scr_Wait, the script interface's GScr_GetTime, Scr_Free; sets to 1 the byte +0x64 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_pianlupo_PrintScriptMessage(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00627360 push 0xFFFFFFFF
    Push(c, 0x355537u);  // 00627362 push 0x355537
    c.eax = R32(c.fs_base);  // 00627367 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0062736D push eax
    W32(c.fs_base, c.esp);  // 0062736E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x4Cu;  // 00627375 sub esp, 0x4C
    Push(c, c.ebx);  // 00627378 push ebx
    Push(c, c.ebp);  // 00627379 push ebp
    Push(c, c.esi);  // 0062737A push esi
    Push(c, c.edi);  // 0062737B push edi
    c.esi = R32(c.esp + 0x78u);  // 0062737C mov esi, [esp+0x78]
    c.edi = R32(c.esp + 0x6Cu);  // 00627380 mov edi, [esp+0x6C]
    Push(c, 0x831F60u);  // 00627384 push 0x831F60
    Push(c, c.ecx);  // 00627389 push ecx
    c.eax = c.esp;  // 0062738A mov eax, esp
    W32(c.esp + 0x80u, c.esp);  // 0062738C mov [esp+0x80], esp
    W32(c.esp + 0x6Cu, 0x1u);  // 00627393 mov dword ptr [esp+0x6C], 0x01
    W32(c.eax, c.edi);  // 0062739B mov [eax], edi
    CallAt(c, 0x0011D930, 0x006273A2);  // 0062739D call 0x0011D930
    c.eax = R32(c.esp + 0x78u);  // 006273A2 mov eax, [esp+0x78]
    c.ebp = 0u;  // 006273A6 xor ebp, ebp
    c.esp = c.esp + 0x8u;  // 006273A8 add esp, 0x08
    if (c.eax == c.ebp) goto loc_00627598;  // 006273AD jz 0x00627598
    Push(c, c.ebp);  // 006273B3 push ebp
    c.ecx = c.esp + 0x7Cu;  // 006273B4 lea ecx, [esp+0x7C]
    CallAt(c, 0x0011D5D0, 0x006273BD);  // 006273B8 call 0x0011D5D0
    c.eax = c.esp + 0x70u;  // 006273BD lea eax, [esp+0x70]
    Push(c, 0x81094Cu);  // 006273C1 push 0x81094C
    Push(c, c.eax);  // 006273C6 push eax
    W8(c.esp + 0x6Cu, uint8_t(0x2u));  // 006273C7 mov byte ptr [esp+0x6C], 0x02
    CallAt(c, 0x0011D7C0, 0x006273D1);  // 006273CC call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 006273D1 add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 006273D6 jz 0x0062740D
        Push(c, 0x810948u);  // 006273D8 push 0x810948
        c.ecx = c.esp + 0x70u;  // 006273DD lea ecx, [esp+0x70]
        CallAt(c, 0x0011EB50, 0x006273E6);  // 006273E1 call 0x0011EB50
        c.ecx = c.esp + 0x74u;  // 006273E6 lea ecx, [esp+0x74]
        Push(c, c.ecx);  // 006273EA push ecx
        c.edx = c.esp + 0x70u;  // 006273EB lea edx, [esp+0x70]
        Push(c, c.edx);  // 006273EF push edx
        c.eax = c.esp + 0x34u;  // 006273F0 lea eax, [esp+0x34]
        SetLow8(c.ebx, 0x3u);  // 006273F4 mov bl, 0x03
        Push(c, c.eax);  // 006273F6 push eax
        W8(c.esp + 0x70u, uint8_t((c.ebx & 0xFF)));  // 006273F7 mov byte ptr [esp+0x70], bl
        CallAt(c, 0x0011E340, 0x00627400);  // 006273FB call 0x0011E340
        c.esp = c.esp + 0xCu;  // 00627400 add esp, 0x0C
        W8(c.esp + 0x64u, uint8_t(0x4u));  // 00627403 mov byte ptr [esp+0x64], 0x04
        goto loc_00627558;  // 00627408 jmp 0x00627558
    }
    c.ecx = c.esp + 0x70u;  // 0062740D lea ecx, [esp+0x70]
    Push(c, 0x81093Cu);  // 00627411 push 0x81093C
    Push(c, c.ecx);  // 00627416 push ecx
    CallAt(c, 0x0011D7C0, 0x0062741C);  // 00627417 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0062741C add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 00627421 jz 0x006274CA
        c.edx = c.esp + 0x74u;  // 00627427 lea edx, [esp+0x74]
        Push(c, c.edx);  // 0062742B push edx
        c.ecx = c.esp + 0x7Cu;  // 0062742C lea ecx, [esp+0x7C]
        CallAt(c, 0x0011D600, 0x00627435);  // 00627430 call 0x0011D600
        c.edx = c.esp + 0x2Cu;  // 00627435 lea edx, [esp+0x2C]
        Push(c, c.edx);  // 00627439 push edx
        c.ecx = c.esp + 0x70u;  // 0062743A lea ecx, [esp+0x70]
        CallAt(c, 0x00119EF0, 0x00627443);  // 0062743E call 0x00119EF0
        ua = R32(c.eax); ub = c.ebp;
        c.ecx = c.esp + 0x2Cu;  // 00627445 lea ecx, [esp+0x2C]
        SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 00627449 setnz bl
        CallAt(c, 0x0011D640, 0x00627451);  // 0062744C call 0x0011D640
        if ((c.ebx & 0xFF) == 0) goto loc_006275CA;  // 00627453 jz 0x006275CA
        c.eax = c.esp + 0x24u;  // 00627459 lea eax, [esp+0x24]
        Push(c, c.eax);  // 0062745D push eax
        c.ecx = c.esp + 0x70u;  // 0062745E lea ecx, [esp+0x70]
        CallAt(c, 0x00119EF0, 0x00627467);  // 00627462 call 0x00119EF0
        Push(c, 0x810938u);  // 00627467 push 0x810938
        Push(c, c.eax);  // 0062746C push eax
        c.ecx = c.esp + 0x30u;  // 0062746D lea ecx, [esp+0x30]
        Push(c, c.ecx);  // 00627471 push ecx
        W8(c.esp + 0x70u, uint8_t(0x9u));  // 00627472 mov byte ptr [esp+0x70], 0x09
        CallAt(c, 0x0011EEC0, 0x0062747C);  // 00627477 call 0x0011EEC0
        c.edx = c.esp + 0x84u;  // 0062747C lea edx, [esp+0x84]
        Push(c, c.edx);  // 00627483 push edx
        Push(c, c.eax);  // 00627484 push eax
        c.eax = c.esp + 0x40u;  // 00627485 lea eax, [esp+0x40]
        SetLow8(c.ebx, 0xAu);  // 00627489 mov bl, 0x0A
        Push(c, c.eax);  // 0062748B push eax
        W8(c.esp + 0x7Cu, uint8_t((c.ebx & 0xFF)));  // 0062748C mov byte ptr [esp+0x7C], bl
        CallAt(c, 0x0011E340, 0x00627495);  // 00627490 call 0x0011E340
        Push(c, c.eax);  // 00627495 push eax
        W8(c.esp + 0x80u, uint8_t(0xBu));  // 00627496 mov byte ptr [esp+0x80], 0x0B
        CallAt(c, 0x00660590, 0x006274A3);  // 0062749E call 0x00660590
        c.esp = c.esp + 0x1Cu;  // 006274A3 add esp, 0x1C
        c.ecx = c.esp + 0x2Cu;  // 006274A6 lea ecx, [esp+0x2C]
        W8(c.esp + 0x64u, uint8_t((c.ebx & 0xFF)));  // 006274AA mov byte ptr [esp+0x64], bl
        CallAt(c, 0x0011D640, 0x006274B3);  // 006274AE call 0x0011D640
        c.ecx = c.esp + 0x28u;  // 006274B3 lea ecx, [esp+0x28]
        W8(c.esp + 0x64u, uint8_t(0x9u));  // 006274B7 mov byte ptr [esp+0x64], 0x09
        CallAt(c, 0x0011D640, 0x006274C1);  // 006274BC call 0x0011D640
        c.ecx = c.esp + 0x24u;  // 006274C1 lea ecx, [esp+0x24]
        goto loc_00627698;  // 006274C5 jmp 0x00627698
    }
    c.eax = c.esp + 0x70u;  // 006274CA lea eax, [esp+0x70]
    Push(c, 0x833094u);  // 006274CE push 0x833094
    Push(c, c.eax);  // 006274D3 push eax
    CallAt(c, 0x0011D7C0, 0x006274D9);  // 006274D4 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 006274D9 add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 006274DE jz 0x00627512
        Push(c, 0x81092Cu);  // 006274E0 push 0x81092C
        c.ecx = c.esp + 0x70u;  // 006274E5 lea ecx, [esp+0x70]
        CallAt(c, 0x0011EB50, 0x006274EE);  // 006274E9 call 0x0011EB50
        c.ecx = c.esp + 0x74u;  // 006274EE lea ecx, [esp+0x74]
        Push(c, c.ecx);  // 006274F2 push ecx
        c.edx = c.esp + 0x70u;  // 006274F3 lea edx, [esp+0x70]
        Push(c, c.edx);  // 006274F7 push edx
        c.eax = c.esp + 0x34u;  // 006274F8 lea eax, [esp+0x34]
        SetLow8(c.ebx, 0x5u);  // 006274FC mov bl, 0x05
        Push(c, c.eax);  // 006274FE push eax
        W8(c.esp + 0x70u, uint8_t((c.ebx & 0xFF)));  // 006274FF mov byte ptr [esp+0x70], bl
        CallAt(c, 0x0011E340, 0x00627508);  // 00627503 call 0x0011E340
        c.esp = c.esp + 0xCu;  // 00627508 add esp, 0x0C
        W8(c.esp + 0x64u, uint8_t(0x6u));  // 0062750B mov byte ptr [esp+0x64], 0x06
        goto loc_00627558;  // 00627510 jmp 0x00627558
    }
    c.ecx = c.esp + 0x70u;  // 00627512 lea ecx, [esp+0x70]
    Push(c, 0x810924u);  // 00627516 push 0x810924
    Push(c, c.ecx);  // 0062751B push ecx
    CallAt(c, 0x0011D7C0, 0x00627521);  // 0062751C call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 00627521 add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_0062758A;  // 00627526 jz 0x0062758A
    Push(c, 0x810918u);  // 00627528 push 0x810918
    c.ecx = c.esp + 0x70u;  // 0062752D lea ecx, [esp+0x70]
    CallAt(c, 0x0011EB50, 0x00627536);  // 00627531 call 0x0011EB50
    c.edx = c.esp + 0x74u;  // 00627536 lea edx, [esp+0x74]
    Push(c, c.edx);  // 0062753A push edx
    c.eax = c.esp + 0x70u;  // 0062753B lea eax, [esp+0x70]
    Push(c, c.eax);  // 0062753F push eax
    c.ecx = c.esp + 0x34u;  // 00627540 lea ecx, [esp+0x34]
    SetLow8(c.ebx, 0x7u);  // 00627544 mov bl, 0x07
    Push(c, c.ecx);  // 00627546 push ecx
    W8(c.esp + 0x70u, uint8_t((c.ebx & 0xFF)));  // 00627547 mov byte ptr [esp+0x70], bl
    CallAt(c, 0x0011E340, 0x00627550);  // 0062754B call 0x0011E340
    c.esp = c.esp + 0xCu;  // 00627550 add esp, 0x0C
    W8(c.esp + 0x64u, uint8_t(0x8u));  // 00627553 mov byte ptr [esp+0x64], 0x08
loc_00627558:
    Push(c, c.eax);  // 00627558 push eax
    c.ecx = c.esp + 0x7Cu;  // 00627559 lea ecx, [esp+0x7C]
    CallAt(c, 0x0011D600, 0x00627562);  // 0062755D call 0x0011D600
    c.ecx = c.esp + 0x2Cu;  // 00627562 lea ecx, [esp+0x2C]
    W8(c.esp + 0x64u, uint8_t((c.ebx & 0xFF)));  // 00627566 mov byte ptr [esp+0x64], bl
    CallAt(c, 0x0011D640, 0x0062756F);  // 0062756A call 0x0011D640
    c.ecx = c.esp + 0x6Cu;  // 0062756F lea ecx, [esp+0x6C]
    W8(c.esp + 0x64u, uint8_t(0x2u));  // 00627573 mov byte ptr [esp+0x64], 0x02
    CallAt(c, 0x0011D640, 0x0062757D);  // 00627578 call 0x0011D640
    c.edx = c.esp + 0x78u;  // 0062757D lea edx, [esp+0x78]
    Push(c, c.edx);  // 00627581 push edx
loc_00627582:
    CallAt(c, 0x00660590, 0x00627587);  // 00627582 call 0x00660590
loc_00627587:
    c.esp = c.esp + 0x4u;  // 00627587 add esp, 0x04
loc_0062758A:
    c.ecx = c.esp + 0x78u;  // 0062758A lea ecx, [esp+0x78]
    W8(c.esp + 0x64u, uint8_t(0x1u));  // 0062758E mov byte ptr [esp+0x64], 0x01
    CallAt(c, 0x0011D640, 0x00627598);  // 00627593 call 0x0011D640
loc_00627598:
    c.ecx = c.esp + 0x70u;  // 00627598 lea ecx, [esp+0x70]
    W8(c.esp + 0x64u, uint8_t(0x0u));  // 0062759C mov byte ptr [esp+0x64], 0x00
    CallAt(c, 0x0011D640, 0x006275A6);  // 006275A1 call 0x0011D640
    c.ecx = c.esp + 0x74u;  // 006275A6 lea ecx, [esp+0x74]
    W32(c.esp + 0x64u, 0xFFFFFFFFu);  // 006275AA mov dword ptr [esp+0x64], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006275B7);  // 006275B2 call 0x0011D640
    c.ecx = R32(c.esp + 0x5Cu);  // 006275B7 mov ecx, [esp+0x5C]
    c.edi = Pop(c);  // 006275BB pop edi
    c.esi = Pop(c);  // 006275BC pop esi
    c.ebp = Pop(c);  // 006275BD pop ebp
    W32(c.fs_base, c.ecx);  // 006275BE mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006275C5 pop ebx
    c.esp = c.esp + 0x58u;  // 006275C6 add esp, 0x58
    return Ret(c);  // 006275C9 ret
loc_006275CA:
    c.eax = R32(0x921F04u);  // 006275CA mov eax, [0x00921F04]
    if (c.eax != c.ebp) {  // 006275D1 jz 0x006275D8
        c.eax = c.eax + 0x4u;  // 006275D3 add eax, 0x04
        goto loc_006275DA;  // 006275D6 jmp 0x006275DA
    }
    c.eax = 0u;  // 006275D8 xor eax, eax
loc_006275DA:
    if (c.edi == R32(c.eax)) {  // 006275DC jnz 0x006275E5
        c.ecx = c.esp + 0x74u;  // 006275DE lea ecx, [esp+0x74]
        Push(c, c.ecx);  // 006275E2 push ecx
        goto loc_00627582;  // 006275E3 jmp 0x00627582
    }
    Push(c, 0x81090Cu);  // 006275E5 push 0x81090C
    c.ecx = c.esp + 0x20u;  // 006275EA lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x006275F3);  // 006275EE call 0x0011EB50
    c.edx = c.esp + 0x20u;  // 006275F3 lea edx, [esp+0x20]
    Push(c, c.edx);  // 006275F7 push edx
    c.ecx = c.esp + 0x70u;  // 006275F8 lea ecx, [esp+0x70]
    W8(c.esp + 0x68u, uint8_t(0xCu));  // 006275FC mov byte ptr [esp+0x68], 0x0C
    CallAt(c, 0x0011CAE0, 0x00627606);  // 00627601 call 0x0011CAE0
    Push(c, c.eax);  // 00627606 push eax
    c.eax = c.esp + 0x20u;  // 00627607 lea eax, [esp+0x20]
    Push(c, c.eax);  // 0062760B push eax
    c.ecx = c.esp + 0x2Cu;  // 0062760C lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 00627610 push ecx
    W8(c.esp + 0x70u, uint8_t(0xDu));  // 00627611 mov byte ptr [esp+0x70], 0x0D
    CallAt(c, 0x0011E340, 0x0062761B);  // 00627616 call 0x0011E340
    Push(c, 0x810904u);  // 0062761B push 0x810904
    Push(c, c.eax);  // 00627620 push eax
    c.edx = c.esp + 0x3Cu;  // 00627621 lea edx, [esp+0x3C]
    Push(c, c.edx);  // 00627625 push edx
    W8(c.esp + 0x7Cu, uint8_t(0xEu));  // 00627626 mov byte ptr [esp+0x7C], 0x0E
    CallAt(c, 0x0011EEC0, 0x00627630);  // 0062762B call 0x0011EEC0
    c.ecx = c.esp + 0x90u;  // 00627630 lea ecx, [esp+0x90]
    Push(c, c.ecx);  // 00627637 push ecx
    Push(c, c.eax);  // 00627638 push eax
    c.edx = c.esp + 0x4Cu;  // 00627639 lea edx, [esp+0x4C]
    SetLow8(c.ebx, 0xFu);  // 0062763D mov bl, 0x0F
    Push(c, c.edx);  // 0062763F push edx
    W8(c.esp + 0x88u, uint8_t((c.ebx & 0xFF)));  // 00627640 mov byte ptr [esp+0x88], bl
    CallAt(c, 0x0011E340, 0x0062764C);  // 00627647 call 0x0011E340
    Push(c, c.eax);  // 0062764C push eax
    W8(c.esp + 0x8Cu, uint8_t(0x10u));  // 0062764D mov byte ptr [esp+0x8C], 0x10
    CallAt(c, 0x00660590, 0x0062765A);  // 00627655 call 0x00660590
    c.esp = c.esp + 0x28u;  // 0062765A add esp, 0x28
    c.ecx = c.esp + 0x2Cu;  // 0062765D lea ecx, [esp+0x2C]
    W8(c.esp + 0x64u, uint8_t((c.ebx & 0xFF)));  // 00627661 mov byte ptr [esp+0x64], bl
    CallAt(c, 0x0011D640, 0x0062766A);  // 00627665 call 0x0011D640
    c.ecx = c.esp + 0x28u;  // 0062766A lea ecx, [esp+0x28]
    W8(c.esp + 0x64u, uint8_t(0xEu));  // 0062766E mov byte ptr [esp+0x64], 0x0E
    CallAt(c, 0x0011D640, 0x00627678);  // 00627673 call 0x0011D640
    c.ecx = c.esp + 0x24u;  // 00627678 lea ecx, [esp+0x24]
    W8(c.esp + 0x64u, uint8_t(0xDu));  // 0062767C mov byte ptr [esp+0x64], 0x0D
    CallAt(c, 0x0011D640, 0x00627686);  // 00627681 call 0x0011D640
    c.ecx = c.esp + 0x20u;  // 00627686 lea ecx, [esp+0x20]
    W8(c.esp + 0x64u, uint8_t(0xCu));  // 0062768A mov byte ptr [esp+0x64], 0x0C
    CallAt(c, 0x0011D640, 0x00627694);  // 0062768F call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 00627694 lea ecx, [esp+0x1C]
loc_00627698:
    W8(c.esp + 0x64u, uint8_t(0x2u));  // 00627698 mov byte ptr [esp+0x64], 0x02
    CallAt(c, 0x0011D640, 0x006276A2);  // 0062769D call 0x0011D640
    if (c.esi != 0xFEFEFEFEu) goto loc_006276C6;  // 006276A8 jnz 0x006276C6
    c.eax = R32(c.esp + 0x74u);  // 006276AA mov eax, [esp+0x74]
    if (c.eax != c.ebp) {  // 006276B0 jz 0x006276B8
        c.ecx = uint32_t(R16(c.eax + 0x2u));  // 006276B2 movzx ecx, word ptr [eax+0x02]
        goto loc_006276BA;  // 006276B6 jmp 0x006276BA
    }
    c.ecx = 0u;  // 006276B8 xor ecx, ecx
loc_006276BA:
    c.eax = 0xCCCCCCCDu;  // 006276BA mov eax, 0xCCCCCCCD
    { const uint64_t p = uint64_t(c.eax) * c.ecx; c.eax = uint32_t(p); c.edx = uint32_t(p >> 32); }  // 006276BF mul ecx
    c.esi = c.edx;  // 006276C1 mov esi, edx
    c.esi = c.esi >> 3u;  // 006276C3 shr esi, 0x03
loc_006276C6:
    if (c.esi < 0x2u) {  // 006276C9 jnb 0x006276D0
        c.esi = 0x2u;  // 006276CB mov esi, 0x02
    }
    CallAt(c, R32(0x9223C4u), 0x006276D6);  // 006276D0 call [0x009223C4]
    c.esi = uint32_t(uint32_t(c.esi) * uint32_t(0x3E8u));  // 006276D6 imul esi, esi, 0x3E8
    c.esi = c.esi + c.eax;  // 006276DC add esi, eax
    c.eax = R32(0x922EC0u);  // 006276DE mov eax, [0x00922EC0]
    W32(c.esp + 0x2Cu, c.esi);  // 006276E3 mov [esp+0x2C], esi
    c.esi = R32(c.esp + 0x7Cu);  // 006276E7 mov esi, [esp+0x7C]
    if (c.esi == c.eax) {  // 006276ED jnz 0x006276F8
        c.esi = 0x1Eu;  // 006276EF mov esi, 0x1E
        W32(c.esp + 0x7Cu, c.esi);  // 006276F4 mov [esp+0x7C], esi
    }
    c.ecx = R32(c.esp + 0x74u);  // 006276F8 mov ecx, [esp+0x74]
    if (c.ecx != c.ebp) {  // 006276FE jz 0x00627706
        c.eax = uint32_t(R16(c.ecx + 0x2u));  // 00627700 movzx eax, word ptr [ecx+0x02]
        goto loc_00627708;  // 00627704 jmp 0x00627708
    }
    c.eax = 0u;  // 00627706 xor eax, eax
loc_00627708:
    c.edx = 0u;  // 00627708 xor edx, edx
    { uint64_t n = ((uint64_t)c.edx << 32) | c.eax; uint32_t d = (uint32_t)c.esi; if (!d) x86_trap(c, 0x62770A, "divide error"); uint64_t q = n / d; if (q > 0xFFFFFFFFull) x86_trap(c, 0x62770A, "divide error"); c.eax = (uint32_t)q; c.edx = (uint32_t)(n % d); }  // 0062770A div esi
    ua = c.ecx; ub = c.ebp;
    c.edi = c.eax;  // 0062770E mov edi, eax
    W32(c.esp + 0x28u, c.edi);  // 00627710 mov [esp+0x28], edi
    if (ua != ub) {  // 00627714 jz 0x0062771C
        c.eax = uint32_t(R16(c.ecx + 0x2u));  // 00627716 movzx eax, word ptr [ecx+0x02]
        goto loc_0062771E;  // 0062771A jmp 0x0062771E
    }
    c.eax = 0u;  // 0062771C xor eax, eax
loc_0062771E:
    c.edx = 0u;  // 0062771E xor edx, edx
    { uint64_t n = ((uint64_t)c.edx << 32) | c.eax; uint32_t d = (uint32_t)c.esi; if (!d) x86_trap(c, 0x627720, "divide error"); uint64_t q = n / d; if (q > 0xFFFFFFFFull) x86_trap(c, 0x627720, "divide error"); c.eax = (uint32_t)q; c.edx = (uint32_t)(n % d); }  // 00627720 div esi
    c.eax = 0u;  // 00627722 xor eax, eax
    SetLow8(c.eax, (int32_t(c.edx) > int32_t(c.ebp)) ? 1u : 0u);  // 00627726 setnle al
    if (c.eax != c.ebp) {  // 0062772B jz 0x00627732
        c.edi = c.edi + 1u;  // 0062772D inc edi
        W32(c.esp + 0x28u, c.edi);  // 0062772E mov [esp+0x28], edi
    }
    c.xmm[0] = X86Xmm{};  // 00627732 xorps xmm0, xmm0
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00627735 movss [esp+0x18], xmm0
    W32(c.esp + 0x44u, c.ebp);  // 0062773B mov [esp+0x44], ebp
    W32(c.esp + 0x48u, c.ebp);  // 0062773F mov [esp+0x48], ebp
    W32(c.esp + 0x4Cu, c.ebp);  // 00627743 mov [esp+0x4C], ebp
    c.eax = 0u;  // 00627747 xor eax, eax
    SetLow8(c.eax, (int32_t(c.edi) > int32_t(c.ebp)) ? 1u : 0u);  // 0062774B setnle al
    W8(c.esp + 0x64u, uint8_t(0x11u));  // 0062774E mov byte ptr [esp+0x64], 0x11
    if (c.eax == c.ebp) goto loc_006279A3;  // 00627755 jz 0x006279A3
    c.ecx = R32(c.esp + 0x7Cu);  // 0062775B mov ecx, [esp+0x7C]
    c.eax = 0u;  // 0062775F xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > 0) ? 1u : 0u);  // 00627763 setnle al
    W32(c.esp + 0x1Cu, 0x0u);  // 00627766 mov dword ptr [esp+0x1C], 0x00
    W32(c.esp + 0x34u, c.eax);  // 0062776E mov [esp+0x34], eax
loc_00627772:
    Push(c, 0x82DFEBu);  // 00627772 push 0x82DFEB
    c.ecx = c.esp + 0x18u;  // 00627777 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00627780);  // 0062777B call 0x0011EB50
    c.ecx = R32(c.esp + 0x18u);  // 00627780 mov ecx, [esp+0x18]
    c.eax = R32(c.esp + 0x34u);  // 00627784 mov eax, [esp+0x34]
    c.xmm[0].f[0] = float(int32_t(R32(c.esp + 0x1Cu)));  // 00627788 cvtsi2ss xmm0, [esp+0x1C]
    W32(c.esp + 0x30u, c.ecx);  // 0062778E mov [esp+0x30], ecx
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x30u));  // 00627792 addss xmm0, [esp+0x30]
    c.ebx = 0u;  // 00627798 xor ebx, ebx
    ua = c.eax;
    W8(c.esp + 0x64u, uint8_t(0x12u));  // 0062779C mov byte ptr [esp+0x64], 0x12
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 006277A1 movss [esp+0x38], xmm0
    if (ua == 0) goto loc_00627942;  // 006277A7 jz 0x00627942
    c.edi = R32(c.esp + 0x38u);  // 006277AD mov edi, [esp+0x38]
    c.esi = R32(c.esp + 0x74u);  // 006277B1 mov esi, [esp+0x74]
    c.ecx = R32(c.esp + 0x7Cu);  // 006277B5 mov ecx, [esp+0x7C]
    W32(c.esp + 0x30u, c.edi);  // 006277B9 mov [esp+0x30], edi
    c.ecx = c.ecx;  // 006277BD lea ecx, [ecx]
loc_006277C0:
    ua = c.esi;
    LoadSS(c, 0, R32(c.esp + 0x30u));  // 006277C2 movss xmm0, dword ptr [esp+0x30]
    c.xmm[1].f[0] = float(int32_t(c.ebx));  // 006277C8 cvtsi2ss xmm1, ebx
    W32(c.esp + 0x10u, c.xmm[1].u[0]);  // 006277CC movss [esp+0x10], xmm1
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 006277D2 addss xmm0, xmm1
    if (ua != 0) {  // 006277D6 jz 0x006277DE
        c.eax = uint32_t(R16(c.esi + 0x2u));  // 006277D8 movzx eax, word ptr [esi+0x02]
        goto loc_006277E0;  // 006277DC jmp 0x006277E0
    }
    c.eax = 0u;  // 006277DE xor eax, eax
loc_006277E0:
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 006277E0 cvtsi2ss xmm1, eax
    if (c.xmm[0].f[0] >= c.xmm[1].f[0]) goto loc_0062792E;  // 006277E7 jnb 0x0062792E
    c.ecx = c.ecx - 1u;  // 006277ED dec ecx
    if (c.ebx != c.ecx) goto loc_006278CC;  // 006277F0 jnz 0x006278CC
    W32(c.esp + 0x3Cu, c.edi);  // 006277F6 mov [esp+0x3C], edi
    x87_push(c, double(F(c.esp + 0x3Cu)));  // 006277FA fld [esp+0x3C]
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 006277FE fadd [esp+0x10]
    CallAt(c, 0x001F0BF4, 0x00627807);  // 00627802 call 0x001F0BF4
    if (c.esi == 0) goto loc_0062781E;  // 00627809 jz 0x0062781E
    c.edx = uint32_t(R16(c.esi + 0x2u));  // 0062780B movzx edx, word ptr [esi+0x02]
    if (c.eax >= c.edx) goto loc_0062781E;  // 00627811 jnb 0x0062781E
    if (uint32_t(R8(c.eax + c.esi * 1 + 0x6u)) == 0x20u) goto loc_006278CC;  // 00627818 jz 0x006278CC
loc_0062781E:
    W32(c.esp + 0x3Cu, c.edi);  // 0062781E mov [esp+0x3C], edi
loc_00627822:
    x87_push(c, double(F(c.esp + 0x3Cu)));  // 00627822 fld [esp+0x3C]
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00627826 fadd [esp+0x10]
    CallAt(c, 0x001F0BF4, 0x0062782F);  // 0062782A call 0x001F0BF4
    if (c.esi == 0) goto loc_00627846;  // 00627831 jz 0x00627846
    c.ecx = uint32_t(R16(c.esi + 0x2u));  // 00627833 movzx ecx, word ptr [esi+0x02]
    if (c.eax >= c.ecx) goto loc_00627846;  // 00627839 jnb 0x00627846
    if (uint32_t(R8(c.eax + c.esi * 1 + 0x6u)) == 0x20u) goto loc_0062792E;  // 00627840 jz 0x0062792E
loc_00627846:
    W32(c.esp + 0x40u, c.edi);  // 00627846 mov [esp+0x40], edi
    x87_push(c, double(F(c.esp + 0x40u)));  // 0062784A fld [esp+0x40]
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0062784E fadd [esp+0x10]
    CallAt(c, 0x001F0BF4, 0x00627857);  // 00627852 call 0x001F0BF4
    if (c.esi == 0) goto loc_0062786D;  // 00627859 jz 0x0062786D
    c.edx = uint32_t(R16(c.esi + 0x2u));  // 0062785B movzx edx, word ptr [esi+0x02]
    if (c.eax >= c.edx) goto loc_0062786D;  // 00627861 jnb 0x0062786D
    SetLow8(c.eax, uint32_t(R8(c.eax + c.esi * 1 + 0x6u)));  // 00627863 mov al, byte ptr [eax+esi*1+0x06]
    W8(c.esp + 0x20u, uint8_t((c.eax & 0xFF)));  // 00627867 mov byte ptr [esp+0x20], al
    goto loc_00627872;  // 0062786B jmp 0x00627872
loc_0062786D:
    W8(c.esp + 0x20u, uint8_t(0x0u));  // 0062786D mov byte ptr [esp+0x20], 0x00
loc_00627872:
    c.ecx = R32(c.esp + 0x20u);  // 00627872 mov ecx, [esp+0x20]
    Push(c, c.ecx);  // 00627876 push ecx
    c.ecx = c.esp + 0x18u;  // 00627877 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB90, 0x00627880);  // 0062787B call 0x0011EB90
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 00627880 movss xmm0, dword ptr [esp+0x18]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EB20u));  // 00627886 addss xmm0, [0x0083EB20]
    c.esi = R32(c.esp + 0x74u);  // 0062788E mov esi, [esp+0x74]
    c.ebx = c.ebx + 1u;  // 00627892 inc ebx
    ua = c.esi;
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00627895 movss [esp+0x18], xmm0
    W32(c.esp + 0x40u, c.edi);  // 0062789B mov [esp+0x40], edi
    LoadSS(c, 0, R32(c.esp + 0x40u));  // 0062789F movss xmm0, dword ptr [esp+0x40]
    c.xmm[1].f[0] = float(int32_t(c.ebx));  // 006278A5 cvtsi2ss xmm1, ebx
    W32(c.esp + 0x10u, c.xmm[1].u[0]);  // 006278A9 movss [esp+0x10], xmm1
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 006278AF addss xmm0, xmm1
    if (ua != 0) {  // 006278B3 jz 0x006278BB
        c.eax = uint32_t(R16(c.esi + 0x2u));  // 006278B5 movzx eax, word ptr [esi+0x02]
        goto loc_006278BD;  // 006278B9 jmp 0x006278BD
    }
    c.eax = 0u;  // 006278BB xor eax, eax
loc_006278BD:
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 006278BD cvtsi2ss xmm1, eax
    if (!(c.xmm[0].f[0] >= c.xmm[1].f[0])) goto loc_00627822;  // 006278C4 jb 0x00627822
    goto loc_0062792E;  // 006278CA jmp 0x0062792E
loc_006278CC:
    W32(c.esp + 0x40u, c.edi);  // 006278CC mov [esp+0x40], edi
    x87_push(c, double(F(c.esp + 0x40u)));  // 006278D0 fld [esp+0x40]
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 006278D4 fadd [esp+0x10]
    CallAt(c, 0x001F0BF4, 0x006278DD);  // 006278D8 call 0x001F0BF4
    if (c.esi == 0) goto loc_006278F0;  // 006278DF jz 0x006278F0
    c.edx = uint32_t(R16(c.esi + 0x2u));  // 006278E1 movzx edx, word ptr [esi+0x02]
    if (c.eax >= c.edx) goto loc_006278F0;  // 006278E7 jnb 0x006278F0
    if (uint32_t(R8(c.eax + c.esi * 1 + 0x6u)) == 0x20u) goto loc_0062792E;  // 006278EE jz 0x0062792E
loc_006278F0:
    W32(c.esp + 0x40u, c.edi);  // 006278F0 mov [esp+0x40], edi
    x87_push(c, double(F(c.esp + 0x40u)));  // 006278F4 fld [esp+0x40]
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 006278F8 fadd [esp+0x10]
    CallAt(c, 0x001F0BF4, 0x00627901);  // 006278FC call 0x001F0BF4
    if (c.esi == 0) goto loc_00627917;  // 00627903 jz 0x00627917
    c.ecx = uint32_t(R16(c.esi + 0x2u));  // 00627905 movzx ecx, word ptr [esi+0x02]
    if (c.eax >= c.ecx) goto loc_00627917;  // 0062790B jnb 0x00627917
    SetLow8(c.edx, uint32_t(R8(c.eax + c.esi * 1 + 0x6u)));  // 0062790D mov dl, byte ptr [eax+esi*1+0x06]
    W8(c.esp + 0x24u, uint8_t((c.edx & 0xFF)));  // 00627911 mov byte ptr [esp+0x24], dl
    goto loc_0062791C;  // 00627915 jmp 0x0062791C
loc_00627917:
    W8(c.esp + 0x24u, uint8_t(0x0u));  // 00627917 mov byte ptr [esp+0x24], 0x00
loc_0062791C:
    c.eax = R32(c.esp + 0x24u);  // 0062791C mov eax, [esp+0x24]
    Push(c, c.eax);  // 00627920 push eax
    c.ecx = c.esp + 0x18u;  // 00627921 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB90, 0x0062792A);  // 00627925 call 0x0011EB90
    c.esi = R32(c.esp + 0x74u);  // 0062792A mov esi, [esp+0x74]
loc_0062792E:
    c.ecx = R32(c.esp + 0x7Cu);  // 0062792E mov ecx, [esp+0x7C]
    c.ebx = c.ebx + 1u;  // 00627932 inc ebx
    c.eax = 0u;  // 00627933 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ebx) < int32_t(c.ecx)) ? 1u : 0u);  // 00627937 setl al
    if (c.eax != 0) goto loc_006277C0;  // 0062793C jnz 0x006277C0
loc_00627942:
    if (c.ebp < R32(c.esp + 0x4Cu)) {  // 00627946 jnb 0x00627951
        c.ecx = R32(c.esp + 0x44u);  // 00627948 mov ecx, [esp+0x44]
        c.ecx = c.ecx + c.ebp * 4;  // 0062794C lea ecx, [ecx+ebp*4]
        goto loc_00627969;  // 0062794F jmp 0x00627969
    }
    c.eax = c.ebp + 0x1u;  // 00627951 lea eax, [ebp+0x01]
    c.edx = c.eax + 0x3u;  // 00627954 lea edx, [eax+0x03]
    Push(c, c.edx);  // 00627957 push edx
    Push(c, c.eax);  // 00627958 push eax
    c.ecx = c.esp + 0x4Cu;  // 00627959 lea ecx, [esp+0x4C]
    CallAt(c, 0x0045C2E0, 0x00627962);  // 0062795D call 0x0045C2E0
    c.eax = R32(c.esp + 0x44u);  // 00627962 mov eax, [esp+0x44]
    c.ecx = c.eax + c.ebp * 4;  // 00627966 lea ecx, [eax+ebp*4]
loc_00627969:
    c.edx = c.esp + 0x14u;  // 00627969 lea edx, [esp+0x14]
    Push(c, c.edx);  // 0062796D push edx
    CallAt(c, 0x0011D600, 0x00627973);  // 0062796E call 0x0011D600
    c.ecx = c.esp + 0x14u;  // 00627973 lea ecx, [esp+0x14]
    W8(c.esp + 0x64u, uint8_t(0x11u));  // 00627977 mov byte ptr [esp+0x64], 0x11
    CallAt(c, 0x0011D640, 0x00627981);  // 0062797C call 0x0011D640
    c.eax = R32(c.esp + 0x7Cu);  // 00627981 mov eax, [esp+0x7C]
    c.esi = R32(c.esp + 0x1Cu);  // 00627985 mov esi, [esp+0x1C]
    c.edx = R32(c.esp + 0x28u);  // 00627989 mov edx, [esp+0x28]
    c.esi = c.esi + c.eax;  // 0062798D add esi, eax
    c.ebp = c.ebp + 1u;  // 0062798F inc ebp
    c.eax = 0u;  // 00627990 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ebp) < int32_t(c.edx)) ? 1u : 0u);  // 00627994 setl al
    W32(c.esp + 0x1Cu, c.esi);  // 00627997 mov [esp+0x1C], esi
    if (c.eax != 0) goto loc_00627772;  // 0062799D jnz 0x00627772
loc_006279A3:
    CallAt(c, R32(0x9223C4u), 0x006279A9);  // 006279A3 call [0x009223C4]
    c.edx = R32(c.esp + 0x2Cu);  // 006279A9 mov edx, [esp+0x2C]
    c.ebx = R32(c.esp + 0x4Cu);  // 006279AD mov ebx, [esp+0x4C]
    c.ecx = 0u;  // 006279B1 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(c.edx)) ? 1u : 0u);  // 006279B5 setl cl
    c.eax = c.ecx;  // 006279B8 mov eax, ecx
    if (c.eax == 0) goto loc_00627A15;  // 006279BC jz 0x00627A15
    c.ebp = R32(c.esp + 0x6Cu);  // 006279BE mov ebp, [esp+0x6C]
    c.edx = 0u;  // 006279C2 xor edx, edx
    SetLow8(c.edx, (int32_t(c.ebx) > 0) ? 1u : 0u);  // 006279C6 setnle dl
    c.edi = c.edx;  // 006279C9 mov edi, edx
    goto loc_006279D0;  // 006279CB jmp 0x006279D0
loc_006279D0:
    c.esi = 0u;  // 006279D0 xor esi, esi
    if (c.edi == 0) goto loc_006279F1;  // 006279D4 jz 0x006279F1
loc_006279D6:
    c.eax = c.esp + 0x50u;  // 006279D6 lea eax, [esp+0x50]
    Push(c, c.ebp);  // 006279DA push ebp
    Push(c, c.eax);  // 006279DB push eax
    CallAt(c, R32(0x922B20u), 0x006279E2);  // 006279DC call [0x00922B20]
    c.esp = c.esp + 0x8u;  // 006279E2 add esp, 0x08
    c.esi = c.esi + 1u;  // 006279E5 inc esi
    c.eax = 0u;  // 006279E6 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ebx)) ? 1u : 0u);  // 006279EA setl al
    if (c.eax != 0) goto loc_006279D6;  // 006279EF jnz 0x006279D6
loc_006279F1:
    Push(c, 0x3D4CCCCDu);  // 006279F1 push 0x3D4CCCCD
    CallAt(c, 0x0011E4F0, 0x006279FB);  // 006279F6 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 006279FB add esp, 0x04
    CallAt(c, R32(0x9223C4u), 0x00627A04);  // 006279FE call [0x009223C4]
    c.edx = R32(c.esp + 0x2Cu);  // 00627A04 mov edx, [esp+0x2C]
    c.ecx = 0u;  // 00627A08 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(c.edx)) ? 1u : 0u);  // 00627A0C setl cl
    c.eax = c.ecx;  // 00627A0F mov eax, ecx
    if (c.eax != 0) goto loc_006279D0;  // 00627A13 jnz 0x006279D0
loc_00627A15:
    c.ebp = R32(c.esp + 0x44u);  // 00627A15 mov ebp, [esp+0x44]
    ua = c.ebp;
    W8(c.esp + 0x64u, uint8_t(0x2u));  // 00627A1B mov byte ptr [esp+0x64], 0x02
    if (ua == 0) goto loc_0062758A;  // 00627A20 jz 0x0062758A
    c.edi = c.ebp + c.ebx * 4;  // 00627A26 lea edi, [ebp+ebx*4]
    ua = c.ebp; ub = c.edi;
    c.esi = c.ebp;  // 00627A2C mov esi, ebp
    if (ua == ub) goto loc_00627A3E;  // 00627A2E jz 0x00627A3E
loc_00627A30:
    c.ecx = c.esi;  // 00627A30 mov ecx, esi
    CallAt(c, 0x0011D640, 0x00627A37);  // 00627A32 call 0x0011D640
    c.esi = c.esi + 0x4u;  // 00627A37 add esi, 0x04
    if (c.esi != c.edi) goto loc_00627A30;  // 00627A3C jnz 0x00627A30
loc_00627A3E:
    Push(c, c.ebp);  // 00627A3E push ebp
    CallAt(c, 0x002F5E10, 0x00627A44);  // 00627A3F call 0x002F5E10
    goto loc_00627587;  // 00627A44 jmp 0x00627587
}

// Bro_pianlupo__event3_wave1 (00628200): calls the script interface's GScr_GetEntArray ("event3_wave1_spawn"), Scr_HashName ("piano_lupo::event3_wave1"), the script interface's GScr_GetEntVar, the script interface's GScr_GetEntArray ("jesse346"), the script interface's GScr_Delete, the script interface's GScr_PlaySoundWithNotify ("PIA_E02L09_HAW_AllOfYouOn"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_WaitTill, the script interface's GScr_PlaySoundWithNotify ("PIA_E02L10_HAW_LooksLikeW"), Scr_WaitTill, the script interface's Scr_QueueNotify, BroScr_GetFriendlyChainNode, the script interface's GScr_SetGoalNode, the script interface's Scr_QueueNotify, Scr_Wait, the script interface's GScr_PlaySoundWithNotify ("SQD_HAW_MVT_05_MoveIn"), the script interface's GScr_GetEntArray ("ev3_fence1"), the script interface's GScr_DisconnectPaths, Scr_StartThread_ent_ent_hash_str_ent_ent_b_PIANLUPO ("event3_wave1 end", "event3_wave1"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Wait, the script interface's GScr_PlaySoundWithNotify ("SQD_DEN_SIT_03_BehindTheW"), Scr_Wait, the script interface's GScr_PlaySoundWithNotify ("BAN_HAW_BLO_Getdown"), Scr_Wait, the script interface's GScr_PlaySoundWithNotify ("BAN_BLO_DEN_HaDidjasee"), Scr_Wait, the script interface's GScr_PlaySoundWithNotify ("PIA_E03L02_BLO_ToTheLeftT"), Scr_Wait, the script interface's GScr_PlaySoundWithNotify ("BAN_BLO_CanIgetalittleh"), Scr_Wait, the script interface's GScr_PlaySoundWithNotify ("BAN_BLO_Imafrigginonema"), Scr_Wait, the script interface's Scr_QueueNotify, Scr_StartThread_ent_str_f_PROLOGUE ("SQD_BLO_ALC_01_AllClearSa"), Scr_StartThread_ent_str_f_PROLOGUE ("SQD_DEN_ALC_06_Clear"), Scr_Wait, Scr_HashName ("event3_wave1 end"), the script interface's Scr_QueueNotify, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetEntArray ("event3_wave1_spawn"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread (notify hashes 0xFFFFFFFF, 0xE2A210CF, 0xEE2890D4, 0x87C3B29F, 0xD52CC6B7, 0x3F800000, 0x40A00000, 0x41200000, 0x246530C2); threads of BroScr_SquadManagerSpawnSquad, BroLvl_piano_lupo_Ev3FenceKick_2; in an SEH frame, its script strings released
void Bro_pianlupo__event3_wave1(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00628200 push 0xFFFFFFFF
    Push(c, 0x35562Du);  // 00628202 push 0x35562D
    c.eax = R32(c.fs_base);  // 00628207 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0062820D push eax
    W32(c.fs_base, c.esp);  // 0062820E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x1Cu;  // 00628215 sub esp, 0x1C
    Push(c, c.ebx);  // 00628218 push ebx
    Push(c, c.esi);  // 00628219 push esi
    Push(c, c.edi);  // 0062821A push edi
    Push(c, 0x810A94u);  // 0062821B push 0x810A94
    c.ecx = c.esp + 0x10u;  // 00628220 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00628229);  // 00628224 call 0x0011EB50
    Push(c, 0x0u);  // 00628229 push 0x00
    Push(c, 0x0u);  // 0062822B push 0x00
    Push(c, 0x0u);  // 0062822D push 0x00
    c.eax = c.esp + 0x18u;  // 0062822F lea eax, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 00628233 push 0xD786B4C
    Push(c, c.eax);  // 00628238 push eax
    W32(c.esp + 0x44u, 0x0u);  // 00628239 mov dword ptr [esp+0x44], 0x00
    CallAt(c, R32(0x9221C4u), 0x00628247);  // 00628241 call [0x009221C4]
    c.ecx = c.esp + 0x34u;  // 00628247 lea ecx, [esp+0x34]
    Push(c, 0x810A78u);  // 0062824B push 0x810A78
    Push(c, c.ecx);  // 00628250 push ecx
    c.esi = c.eax;  // 00628251 mov esi, eax
    CallAt(c, 0x0011D890, 0x00628258);  // 00628253 call 0x0011D890
    c.eax = R32(c.eax);  // 00628258 mov eax, [eax]
    Push(c, c.eax);  // 0062825A push eax
    Push(c, 0xE2A210CFu);  // 0062825B push 0xE2A210CF
    Push(c, c.esi);  // 00628260 push esi
    CallAt(c, R32(0x9221C0u), 0x00628267);  // 00628261 call [0x009221C0]
    c.esi = c.esi | 0xFFFFFFFFu;  // 00628267 or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x28u;  // 0062826A add esp, 0x28
    c.ecx = c.esp + 0xCu;  // 0062826D lea ecx, [esp+0x0C]
    W32(c.esp + 0x30u, c.esi);  // 00628271 mov [esp+0x30], esi
    CallAt(c, 0x0011D640, 0x0062827A);  // 00628275 call 0x0011D640
    Push(c, 0x810A6Cu);  // 0062827A push 0x810A6C
    c.ecx = c.esp + 0x10u;  // 0062827F lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00628288);  // 00628283 call 0x0011EB50
    Push(c, 0x0u);  // 00628288 push 0x00
    Push(c, 0x0u);  // 0062828A push 0x00
    Push(c, 0x0u);  // 0062828C push 0x00
    c.edx = c.esp + 0x18u;  // 0062828E lea edx, [esp+0x18]
    Push(c, 0xEE2890D4u);  // 00628292 push 0xEE2890D4
    Push(c, c.edx);  // 00628297 push edx
    W32(c.esp + 0x44u, 0x1u);  // 00628298 mov dword ptr [esp+0x44], 0x01
    CallAt(c, R32(0x9221C4u), 0x006282A6);  // 006282A0 call [0x009221C4]
    Push(c, c.eax);  // 006282A6 push eax
    CallAt(c, R32(0x922540u), 0x006282AD);  // 006282A7 call [0x00922540]
    c.esp = c.esp + 0x18u;  // 006282AD add esp, 0x18
    c.ecx = c.esp + 0xCu;  // 006282B0 lea ecx, [esp+0x0C]
    W32(c.esp + 0x30u, c.esi);  // 006282B4 mov [esp+0x30], esi
    CallAt(c, 0x0011D640, 0x006282BD);  // 006282B8 call 0x0011D640
    Push(c, 0x810A50u);  // 006282BD push 0x810A50
    c.ecx = c.esp + 0x10u;  // 006282C2 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x006282CB);  // 006282C6 call 0x0011EB50
    c.eax = R32(0x921F04u);  // 006282CB mov eax, [0x00921F04]
    c.eax = R32(c.eax + 0x880u);  // 006282D0 mov eax, [eax+0x880]
    Push(c, 0x0u);  // 006282D6 push 0x00
    Push(c, 0x87C3B29Fu);  // 006282D8 push 0x87C3B29F
    c.ecx = c.esp + 0x14u;  // 006282DD lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 006282E1 push ecx
    Push(c, c.eax);  // 006282E2 push eax
    W32(c.esp + 0x40u, 0x2u);  // 006282E3 mov dword ptr [esp+0x40], 0x02
    CallAt(c, R32(0x92220Cu), 0x006282F1);  // 006282EB call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 006282F1 add esp, 0x10
    ua = c.eax; ub = c.esi;
    c.ecx = c.esp + 0xCu;  // 006282F6 lea ecx, [esp+0x0C]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 006282FA setnz bl
    W32(c.esp + 0x30u, c.esi);  // 006282FD mov [esp+0x30], esi
    CallAt(c, 0x0011D640, 0x00628306);  // 00628301 call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_0062836F;  // 00628308 jz 0x0062836F
    c.edx = R32(0x921F04u);  // 0062830A mov edx, [0x00921F04]
    c.edi = R32(c.edx + 0x880u);  // 00628310 mov edi, [edx+0x880]
    Push(c, 0xCu);  // 00628316 push 0x0C
    CallAt(c, R32(0x922928u), 0x0062831E);  // 00628318 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0062831E add esp, 0x04
    if (c.eax != 0) {  // 00628323 jz 0x00628337
        W32(c.eax, 0x7F5BA0u);  // 00628325 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x608470u);  // 0062832B mov dword ptr [eax+0x04], 0x608470
        W32(c.eax + 0x8u, c.edi);  // 00628332 mov [eax+0x08], edi
        goto loc_00628339;  // 00628335 jmp 0x00628339
    }
    c.eax = 0u;  // 00628337 xor eax, eax
loc_00628339:
    Push(c, 0x0u);  // 00628339 push 0x00
    Push(c, c.eax);  // 0062833B push eax
    Push(c, c.edi);  // 0062833C push edi
    Push(c, 0x0u);  // 0062833D push 0x00
    Push(c, 0x0u);  // 0062833F push 0x00
    Push(c, 0x0u);  // 00628341 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00628349);  // 00628343 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00628349 add esp, 0x18
    c.eax = 0x87C3B29Fu;  // 0062834C mov eax, 0x87C3B29F
    Push(c, c.eax);  // 00628351 push eax
    Push(c, c.ecx);  // 00628352 push ecx
    c.ecx = R32(0x921F04u);  // 00628353 mov ecx, [0x00921F04]
    c.edx = R32(c.ecx + 0x880u);  // 00628359 mov edx, [ecx+0x880]
    c.eax = c.esp;  // 0062835F mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 00628361 mov [esp+0x28], esp
    W32(c.eax, c.edx);  // 00628365 mov [eax], edx
    CallAt(c, 0x0011E570, 0x0062836C);  // 00628367 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0062836C add esp, 0x08
loc_0062836F:
    Push(c, 0x810A34u);  // 0062836F push 0x810A34
    c.ecx = c.esp + 0x10u;  // 00628374 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0062837D);  // 00628378 call 0x0011EB50
    c.eax = R32(0x921F04u);  // 0062837D mov eax, [0x00921F04]
    c.eax = R32(c.eax + 0x880u);  // 00628382 mov eax, [eax+0x880]
    Push(c, 0x0u);  // 00628388 push 0x00
    Push(c, 0x87C3B29Fu);  // 0062838A push 0x87C3B29F
    c.ecx = c.esp + 0x14u;  // 0062838F lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00628393 push ecx
    Push(c, c.eax);  // 00628394 push eax
    W32(c.esp + 0x40u, 0x3u);  // 00628395 mov dword ptr [esp+0x40], 0x03
    CallAt(c, R32(0x92220Cu), 0x006283A3);  // 0062839D call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 006283A3 add esp, 0x10
    ua = c.eax; ub = c.esi;
    c.ecx = c.esp + 0xCu;  // 006283A8 lea ecx, [esp+0x0C]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 006283AC setnz bl
    W32(c.esp + 0x30u, c.esi);  // 006283AF mov [esp+0x30], esi
    CallAt(c, 0x0011D640, 0x006283B8);  // 006283B3 call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_00628400;  // 006283BA jz 0x00628400
    c.edx = R32(0x921F04u);  // 006283BC mov edx, [0x00921F04]
    c.eax = 0x87C3B29Fu;  // 006283C2 mov eax, 0x87C3B29F
    Push(c, c.eax);  // 006283C7 push eax
    Push(c, c.ecx);  // 006283C8 push ecx
    c.ecx = R32(c.edx + 0x880u);  // 006283C9 mov ecx, [edx+0x880]
    c.eax = c.esp;  // 006283CF mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 006283D1 mov [esp+0x28], esp
    W32(c.eax, c.ecx);  // 006283D5 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x006283DC);  // 006283D7 call 0x0011E570
    c.eax = R32(0x921F04u);  // 006283DC mov eax, [0x00921F04]
    c.esp = c.esp + 0x8u;  // 006283E1 add esp, 0x08
    if (c.eax != 0) {  // 006283E6 jz 0x006283ED
        c.eax = c.eax + 0x4u;  // 006283E8 add eax, 0x04
        goto loc_006283EF;  // 006283EB jmp 0x006283EF
    }
    c.eax = 0u;  // 006283ED xor eax, eax
loc_006283EF:
    c.eax = R32(c.eax);  // 006283EF mov eax, [eax]
    Push(c, 0xA2CE57Bu);  // 006283F1 push 0xA2CE57B
    Push(c, c.eax);  // 006283F6 push eax
    CallAt(c, R32(0x9221A4u), 0x006283FD);  // 006283F7 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 006283FD add esp, 0x08
loc_00628400:
    Push(c, c.ecx);  // 00628400 push ecx
    c.ecx = c.esp;  // 00628401 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 00628403 mov [esp+0x24], esp
    Push(c, 0x839724u);  // 00628407 push 0x839724
    CallAt(c, 0x0011EB50, 0x00628411);  // 0062840C call 0x0011EB50
    c.edx = c.esp + 0x24u;  // 00628411 lea edx, [esp+0x24]
    Push(c, c.edx);  // 00628415 push edx
    CallAt(c, 0x001AA3B0, 0x0062841B);  // 00628416 call 0x001AA3B0
    c.ecx = R32(0x921F04u);  // 0062841B mov ecx, [0x00921F04]
    c.ecx = R32(c.ecx + 0x7F8u);  // 00628421 mov ecx, [ecx+0x7F8]
    Push(c, c.eax);  // 00628427 push eax
    Push(c, c.ecx);  // 00628428 push ecx
    CallAt(c, R32(0x922618u), 0x0062842F);  // 00628429 call [0x00922618]
    c.eax = R32(0x921F04u);  // 0062842F mov eax, [0x00921F04]
    c.esp = c.esp + 0x10u;  // 00628434 add esp, 0x10
    if (c.eax != 0) {  // 00628439 jz 0x00628440
        c.eax = c.eax + 0x4u;  // 0062843B add eax, 0x04
        goto loc_00628442;  // 0062843E jmp 0x00628442
    }
    c.eax = 0u;  // 00628440 xor eax, eax
loc_00628442:
    c.eax = R32(c.eax);  // 00628442 mov eax, [eax]
    Push(c, 0xD52CC6B7u);  // 00628444 push 0xD52CC6B7
    Push(c, c.eax);  // 00628449 push eax
    CallAt(c, R32(0x9221A4u), 0x00628450);  // 0062844A call [0x009221A4]
    Push(c, 0x3F800000u);  // 00628450 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x0062845A);  // 00628455 call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 0062845A add esp, 0x0C
    Push(c, 0x810A1Cu);  // 0062845D push 0x810A1C
    c.ecx = c.esp + 0x10u;  // 00628462 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0062846B);  // 00628466 call 0x0011EB50
    c.edx = R32(0x921F04u);  // 0062846B mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x880u);  // 00628471 mov eax, [edx+0x880]
    Push(c, 0x0u);  // 00628477 push 0x00
    Push(c, 0x0u);  // 00628479 push 0x00
    c.ecx = c.esp + 0x14u;  // 0062847B lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0062847F push ecx
    Push(c, c.eax);  // 00628480 push eax
    W32(c.esp + 0x40u, 0x4u);  // 00628481 mov dword ptr [esp+0x40], 0x04
    CallAt(c, R32(0x92220Cu), 0x0062848F);  // 00628489 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0062848F add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 00628492 lea ecx, [esp+0x0C]
    W32(c.esp + 0x30u, c.esi);  // 00628496 mov [esp+0x30], esi
    CallAt(c, 0x0011D640, 0x0062849F);  // 0062849A call 0x0011D640
    Push(c, 0x80E6FCu);  // 0062849F push 0x80E6FC
    c.ecx = c.esp + 0x10u;  // 006284A4 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x006284AD);  // 006284A8 call 0x0011EB50
    Push(c, 0x0u);  // 006284AD push 0x00
    Push(c, 0x0u);  // 006284AF push 0x00
    Push(c, 0x0u);  // 006284B1 push 0x00
    c.edx = c.esp + 0x18u;  // 006284B3 lea edx, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 006284B7 push 0xD786B4C
    Push(c, c.edx);  // 006284BC push edx
    W32(c.esp + 0x44u, 0x5u);  // 006284BD mov dword ptr [esp+0x44], 0x05
    CallAt(c, R32(0x9221C4u), 0x006284CB);  // 006284C5 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006284CB add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 006284CE lea ecx, [esp+0x0C]
    c.edi = c.eax;  // 006284D2 mov edi, eax
    W32(c.esp + 0x30u, c.esi);  // 006284D4 mov [esp+0x30], esi
    CallAt(c, 0x0011D640, 0x006284DD);  // 006284D8 call 0x0011D640
    Push(c, c.edi);  // 006284DD push edi
    CallAt(c, R32(0x922570u), 0x006284E4);  // 006284DE call [0x00922570]
    c.eax = R32(0x921F04u);  // 006284E4 mov eax, [0x00921F04]
    c.esp = c.esp + 0x4u;  // 006284E9 add esp, 0x04
    ua = c.eax;
    W32(c.esp + 0x10u, 0x60B760u);  // 006284EE mov dword ptr [esp+0x10], 0x60B760
    if (ua != 0) {  // 006284F6 jz 0x006284FD
        c.ebx = c.eax + 0x4u;  // 006284F8 lea ebx, [eax+0x04]
        goto loc_006284FF;  // 006284FB jmp 0x006284FF
    }
    c.ebx = 0u;  // 006284FD xor ebx, ebx
loc_006284FF:
    Push(c, 0x810A08u);  // 006284FF push 0x810A08
    c.ecx = c.esp + 0x24u;  // 00628504 lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x0062850D);  // 00628508 call 0x0011EB50
    c.edi = c.eax;  // 0062850D mov edi, eax
    Push(c, 0x8109F8u);  // 0062850F push 0x8109F8
    c.ecx = c.esp + 0x20u;  // 00628514 lea ecx, [esp+0x20]
    W32(c.esp + 0x34u, 0x6u);  // 00628518 mov dword ptr [esp+0x34], 0x06
    CallAt(c, 0x0011EB50, 0x00628525);  // 00628520 call 0x0011EB50
    LoadSS(c, 0, R32(0x83EB24u));  // 00628525 movss xmm0, dword ptr [0x0083EB24]
    c.ecx = c.esp + 0x10u;  // 0062852D lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00628531 push ecx
    c.edx = c.esp + 0x10u;  // 00628532 lea edx, [esp+0x10]
    Push(c, c.edx);  // 00628536 push edx
    Push(c, c.edi);  // 00628537 push edi
    c.ecx = c.esp + 0x20u;  // 00628538 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0062853C push ecx
    c.edx = c.esp + 0x28u;  // 0062853D lea edx, [esp+0x28]
    Push(c, c.edx);  // 00628541 push edx
    Push(c, c.eax);  // 00628542 push eax
    Push(c, c.ecx);  // 00628543 push ecx
    c.ecx = R32(c.ebx);  // 00628544 mov ecx, [ebx]
    c.eax = c.esp;  // 00628546 mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 00628548 mov [esp+0x40], esp
    Push(c, 0x14C5A0u);  // 0062854C push 0x14C5A0
    Push(c, 0x0u);  // 00628551 push 0x00
    Push(c, 0x0u);  // 00628553 push 0x00
    Push(c, 0x0u);  // 00628555 push 0x00
    Push(c, 0x0u);  // 00628557 push 0x00
    W8(c.esp + 0x60u, uint8_t(0x7u));  // 00628559 mov byte ptr [esp+0x60], 0x07
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0062855E movss [esp+0x3C], xmm0
    W32(c.esp + 0x44u, 0x4u);  // 00628564 mov dword ptr [esp+0x44], 0x04
    W32(c.esp + 0x48u, 0x3u);  // 0062856C mov dword ptr [esp+0x48], 0x03
    W32(c.eax, c.ecx);  // 00628574 mov [eax], ecx
    CallAt(c, 0x00660320, 0x0062857B);  // 00628576 call 0x00660320
    c.esp = c.esp + 0x30u;  // 0062857B add esp, 0x30
    c.ecx = c.esp + 0x1Cu;  // 0062857E lea ecx, [esp+0x1C]
    W8(c.esp + 0x30u, uint8_t(0x6u));  // 00628582 mov byte ptr [esp+0x30], 0x06
    CallAt(c, 0x0011D640, 0x0062858C);  // 00628587 call 0x0011D640
    c.ecx = c.esp + 0x20u;  // 0062858C lea ecx, [esp+0x20]
    W32(c.esp + 0x30u, c.esi);  // 00628590 mov [esp+0x30], esi
    CallAt(c, 0x0011D640, 0x00628599);  // 00628594 call 0x0011D640
    c.eax = R32(0x921F04u);  // 00628599 mov eax, [0x00921F04]
    if (c.eax != 0) {  // 006285A0 jz 0x006285A7
        c.eax = c.eax + 0x4u;  // 006285A2 add eax, 0x04
        goto loc_006285A9;  // 006285A5 jmp 0x006285A9
    }
    c.eax = 0u;  // 006285A7 xor eax, eax
loc_006285A9:
    c.edi = R32(c.eax);  // 006285A9 mov edi, [eax]
    Push(c, 0xCu);  // 006285AB push 0x0C
    CallAt(c, R32(0x922928u), 0x006285B3);  // 006285AD call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006285B3 add esp, 0x04
    if (c.eax != 0) {  // 006285B8 jz 0x006285CC
        W32(c.eax, 0x7F5BA0u);  // 006285BA mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x60BB20u);  // 006285C0 mov dword ptr [eax+0x04], 0x60BB20
        W32(c.eax + 0x8u, c.edi);  // 006285C7 mov [eax+0x08], edi
        goto loc_006285CE;  // 006285CA jmp 0x006285CE
    }
    c.eax = 0u;  // 006285CC xor eax, eax
loc_006285CE:
    Push(c, 0x0u);  // 006285CE push 0x00
    Push(c, c.eax);  // 006285D0 push eax
    Push(c, c.edi);  // 006285D1 push edi
    Push(c, 0x0u);  // 006285D2 push 0x00
    Push(c, 0x0u);  // 006285D4 push 0x00
    Push(c, 0x0u);  // 006285D6 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006285DE);  // 006285D8 call [0x0092216C]
    Push(c, 0x40A00000u);  // 006285DE push 0x40A00000
    CallAt(c, 0x0011E4F0, 0x006285E8);  // 006285E3 call 0x0011E4F0
    c.esp = c.esp + 0x1Cu;  // 006285E8 add esp, 0x1C
    Push(c, 0x800854u);  // 006285EB push 0x800854
    c.ecx = c.esp + 0x10u;  // 006285F0 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x006285F9);  // 006285F4 call 0x0011EB50
    c.edx = R32(0x921F04u);  // 006285F9 mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x960u);  // 006285FF mov eax, [edx+0x960]
    Push(c, 0x0u);  // 00628605 push 0x00
    Push(c, 0x0u);  // 00628607 push 0x00
    c.ecx = c.esp + 0x14u;  // 00628609 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0062860D push ecx
    Push(c, c.eax);  // 0062860E push eax
    W32(c.esp + 0x40u, 0x8u);  // 0062860F mov dword ptr [esp+0x40], 0x08
    CallAt(c, R32(0x92220Cu), 0x0062861D);  // 00628617 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0062861D add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 00628620 lea ecx, [esp+0x0C]
    W32(c.esp + 0x30u, c.esi);  // 00628624 mov [esp+0x30], esi
    CallAt(c, 0x0011D640, 0x0062862D);  // 00628628 call 0x0011D640
    Push(c, 0x41200000u);  // 0062862D push 0x41200000
    CallAt(c, 0x0011E4F0, 0x00628637);  // 00628632 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00628637 add esp, 0x04
    Push(c, 0x8109E4u);  // 0062863A push 0x8109E4
    c.ecx = c.esp + 0x10u;  // 0062863F lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00628648);  // 00628643 call 0x0011EB50
    c.edx = R32(0x921F04u);  // 00628648 mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x880u);  // 0062864E mov eax, [edx+0x880]
    Push(c, 0x0u);  // 00628654 push 0x00
    Push(c, 0x0u);  // 00628656 push 0x00
    c.ecx = c.esp + 0x14u;  // 00628658 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0062865C push ecx
    Push(c, c.eax);  // 0062865D push eax
    W32(c.esp + 0x40u, 0x9u);  // 0062865E mov dword ptr [esp+0x40], 0x09
    CallAt(c, R32(0x92220Cu), 0x0062866C);  // 00628666 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0062866C add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 0062866F lea ecx, [esp+0x0C]
    W32(c.esp + 0x30u, c.esi);  // 00628673 mov [esp+0x30], esi
    CallAt(c, 0x0011D640, 0x0062867C);  // 00628677 call 0x0011D640
    Push(c, 0x40A00000u);  // 0062867C push 0x40A00000
    CallAt(c, 0x0011E4F0, 0x00628686);  // 00628681 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00628686 add esp, 0x04
    Push(c, 0x80A6F0u);  // 00628689 push 0x80A6F0
    c.ecx = c.esp + 0x10u;  // 0062868E lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00628697);  // 00628692 call 0x0011EB50
    c.edx = R32(0x921F04u);  // 00628697 mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x854u);  // 0062869D mov eax, [edx+0x854]
    Push(c, 0x0u);  // 006286A3 push 0x00
    Push(c, 0x0u);  // 006286A5 push 0x00
    c.ecx = c.esp + 0x14u;  // 006286A7 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 006286AB push ecx
    Push(c, c.eax);  // 006286AC push eax
    W32(c.esp + 0x40u, 0xAu);  // 006286AD mov dword ptr [esp+0x40], 0x0A
    CallAt(c, R32(0x92220Cu), 0x006286BB);  // 006286B5 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 006286BB add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 006286BE lea ecx, [esp+0x0C]
    W32(c.esp + 0x30u, c.esi);  // 006286C2 mov [esp+0x30], esi
    CallAt(c, 0x0011D640, 0x006286CB);  // 006286C6 call 0x0011D640
    Push(c, 0x40A00000u);  // 006286CB push 0x40A00000
    CallAt(c, 0x0011E4F0, 0x006286D5);  // 006286D0 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 006286D5 add esp, 0x04
    Push(c, 0x8109C8u);  // 006286D8 push 0x8109C8
    c.ecx = c.esp + 0x10u;  // 006286DD lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x006286E6);  // 006286E1 call 0x0011EB50
    c.edx = R32(0x921F04u);  // 006286E6 mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x854u);  // 006286EC mov eax, [edx+0x854]
    Push(c, 0x0u);  // 006286F2 push 0x00
    Push(c, 0x0u);  // 006286F4 push 0x00
    c.ecx = c.esp + 0x14u;  // 006286F6 lea ecx, [esp+0x14]
    W32(c.esp + 0x38u, 0xBu);  // 006286FA mov dword ptr [esp+0x38], 0x0B
    Push(c, c.ecx);  // 00628702 push ecx
    Push(c, c.eax);  // 00628703 push eax
    CallAt(c, R32(0x92220Cu), 0x0062870A);  // 00628704 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0062870A add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 0062870D lea ecx, [esp+0x0C]
    W32(c.esp + 0x30u, c.esi);  // 00628711 mov [esp+0x30], esi
    CallAt(c, 0x0011D640, 0x0062871A);  // 00628715 call 0x0011D640
    Push(c, 0x41200000u);  // 0062871A push 0x41200000
    CallAt(c, 0x0011E4F0, 0x00628724);  // 0062871F call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00628724 add esp, 0x04
    Push(c, 0x8109B0u);  // 00628727 push 0x8109B0
    c.ecx = c.esp + 0x10u;  // 0062872C lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00628735);  // 00628730 call 0x0011EB50
    c.edx = R32(0x921F04u);  // 00628735 mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x854u);  // 0062873B mov eax, [edx+0x854]
    Push(c, 0x0u);  // 00628741 push 0x00
    Push(c, 0x0u);  // 00628743 push 0x00
    c.ecx = c.esp + 0x14u;  // 00628745 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00628749 push ecx
    Push(c, c.eax);  // 0062874A push eax
    W32(c.esp + 0x40u, 0xCu);  // 0062874B mov dword ptr [esp+0x40], 0x0C
    CallAt(c, R32(0x92220Cu), 0x00628759);  // 00628753 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 00628759 add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 0062875C lea ecx, [esp+0x0C]
    W32(c.esp + 0x30u, c.esi);  // 00628760 mov [esp+0x30], esi
    CallAt(c, 0x0011D640, 0x00628769);  // 00628764 call 0x0011D640
    Push(c, 0x40A00000u);  // 00628769 push 0x40A00000
    CallAt(c, 0x0011E4F0, 0x00628773);  // 0062876E call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00628773 add esp, 0x04
    Push(c, 0x810998u);  // 00628776 push 0x810998
    c.ecx = c.esp + 0x10u;  // 0062877B lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00628784);  // 0062877F call 0x0011EB50
    c.edx = R32(0x921F04u);  // 00628784 mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x854u);  // 0062878A mov eax, [edx+0x854]
    Push(c, 0x0u);  // 00628790 push 0x00
    Push(c, 0x0u);  // 00628792 push 0x00
    c.ecx = c.esp + 0x14u;  // 00628794 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00628798 push ecx
    Push(c, c.eax);  // 00628799 push eax
    W32(c.esp + 0x40u, 0xDu);  // 0062879A mov dword ptr [esp+0x40], 0x0D
    CallAt(c, R32(0x92220Cu), 0x006287A8);  // 006287A2 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 006287A8 add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 006287AB lea ecx, [esp+0x0C]
    W32(c.esp + 0x30u, c.esi);  // 006287AF mov [esp+0x30], esi
    CallAt(c, 0x0011D640, 0x006287B8);  // 006287B3 call 0x0011D640
    Push(c, 0x40A00000u);  // 006287B8 push 0x40A00000
    CallAt(c, 0x0011E4F0, 0x006287C2);  // 006287BD call 0x0011E4F0
    c.eax = R32(0x921F04u);  // 006287C2 mov eax, [0x00921F04]
    c.esp = c.esp + 0x4u;  // 006287C7 add esp, 0x04
    if (c.eax != 0) {  // 006287CC jz 0x006287D3
        c.eax = c.eax + 0x4u;  // 006287CE add eax, 0x04
        goto loc_006287D5;  // 006287D1 jmp 0x006287D5
    }
    c.eax = 0u;  // 006287D3 xor eax, eax
loc_006287D5:
    c.eax = R32(c.eax);  // 006287D5 mov eax, [eax]
    Push(c, 0x246530C2u);  // 006287D7 push 0x246530C2
    Push(c, c.eax);  // 006287DC push eax
    CallAt(c, R32(0x9221A4u), 0x006287E3);  // 006287DD call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 006287E3 add esp, 0x08
    Push(c, 0x7F5A88u);  // 006287E6 push 0x7F5A88
    c.ecx = c.esp + 0x20u;  // 006287EB lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x006287F4);  // 006287EF call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 006287F4 xorps xmm0, xmm0
    c.edx = c.esp + 0x20u;  // 006287F7 lea edx, [esp+0x20]
    Push(c, c.edx);  // 006287FB push edx
    Push(c, c.eax);  // 006287FC push eax
    Push(c, c.ecx);  // 006287FD push ecx
    c.ecx = R32(0x921F04u);  // 006287FE mov ecx, [0x00921F04]
    c.edx = R32(c.ecx + 0x854u);  // 00628804 mov edx, [ecx+0x854]
    c.eax = c.esp;  // 0062880A mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 0062880C mov [esp+0x30], esp
    Push(c, 0x625AD0u);  // 00628810 push 0x625AD0
    Push(c, 0x0u);  // 00628815 push 0x00
    Push(c, 0x0u);  // 00628817 push 0x00
    Push(c, 0x0u);  // 00628819 push 0x00
    Push(c, 0x0u);  // 0062881B push 0x00
    W32(c.esp + 0x50u, 0xEu);  // 0062881D mov dword ptr [esp+0x50], 0x0E
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00628825 movss [esp+0x40], xmm0
    W32(c.eax, c.edx);  // 0062882B mov [eax], edx
    CallAt(c, 0x0045AC20, 0x00628832);  // 0062882D call 0x0045AC20
    c.esp = c.esp + 0x20u;  // 00628832 add esp, 0x20
    c.ecx = c.esp + 0x1Cu;  // 00628835 lea ecx, [esp+0x1C]
    W32(c.esp + 0x30u, c.esi);  // 00628839 mov [esp+0x30], esi
    CallAt(c, 0x0011D640, 0x00628842);  // 0062883D call 0x0011D640
    Push(c, 0x801E8Cu);  // 00628842 push 0x801E8C
    c.ecx = c.esp + 0x20u;  // 00628847 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x00628850);  // 0062884B call 0x0011EB50
    c.edx = R32(0x921F04u);  // 00628850 mov edx, [0x00921F04]
    LoadSS(c, 0, R32(0x83EAF4u));  // 00628856 movss xmm0, dword ptr [0x0083EAF4]
    c.ecx = c.esp + 0x20u;  // 0062885E lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00628862 push ecx
    Push(c, c.eax);  // 00628863 push eax
    Push(c, c.ecx);  // 00628864 push ecx
    c.ecx = R32(c.edx + 0x960u);  // 00628865 mov ecx, [edx+0x960]
    c.eax = c.esp;  // 0062886B mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 0062886D mov [esp+0x30], esp
    Push(c, 0x625AD0u);  // 00628871 push 0x625AD0
    Push(c, 0x0u);  // 00628876 push 0x00
    Push(c, 0x0u);  // 00628878 push 0x00
    Push(c, 0x0u);  // 0062887A push 0x00
    Push(c, 0x0u);  // 0062887C push 0x00
    W32(c.esp + 0x50u, 0xFu);  // 0062887E mov dword ptr [esp+0x50], 0x0F
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00628886 movss [esp+0x40], xmm0
    W32(c.eax, c.ecx);  // 0062888C mov [eax], ecx
    CallAt(c, 0x0045AC20, 0x00628893);  // 0062888E call 0x0045AC20
    c.esp = c.esp + 0x20u;  // 00628893 add esp, 0x20
    c.ecx = c.esp + 0x1Cu;  // 00628896 lea ecx, [esp+0x1C]
    W32(c.esp + 0x30u, c.esi);  // 0062889A mov [esp+0x30], esi
    CallAt(c, 0x0011D640, 0x006288A3);  // 0062889E call 0x0011D640
    Push(c, 0x41200000u);  // 006288A3 push 0x41200000
    CallAt(c, 0x0011E4F0, 0x006288AD);  // 006288A8 call 0x0011E4F0
    c.eax = R32(0x921F04u);  // 006288AD mov eax, [0x00921F04]
    c.esp = c.esp + 0x4u;  // 006288B2 add esp, 0x04
    if (c.eax != 0) {  // 006288B7 jz 0x006288BE
        c.edi = c.eax + 0x4u;  // 006288B9 lea edi, [eax+0x04]
        goto loc_006288C0;  // 006288BC jmp 0x006288C0
    }
    c.edi = 0u;  // 006288BE xor edi, edi
loc_006288C0:
    c.edx = c.esp + 0x24u;  // 006288C0 lea edx, [esp+0x24]
    Push(c, 0x810A08u);  // 006288C4 push 0x810A08
    Push(c, c.edx);  // 006288C9 push edx
    CallAt(c, 0x0011D890, 0x006288CF);  // 006288CA call 0x0011D890
    c.eax = R32(c.eax);  // 006288CF mov eax, [eax]
    c.ecx = R32(c.edi);  // 006288D1 mov ecx, [edi]
    Push(c, c.eax);  // 006288D3 push eax
    Push(c, c.ecx);  // 006288D4 push ecx
    CallAt(c, R32(0x9221A4u), 0x006288DB);  // 006288D5 call [0x009221A4]
    c.eax = R32(0x921F04u);  // 006288DB mov eax, [0x00921F04]
    c.esp = c.esp + 0x10u;  // 006288E0 add esp, 0x10
    if (c.eax != 0) {  // 006288E5 jz 0x006288EC
        c.eax = c.eax + 0x4u;  // 006288E7 add eax, 0x04
        goto loc_006288EE;  // 006288EA jmp 0x006288EE
    }
    c.eax = 0u;  // 006288EC xor eax, eax
loc_006288EE:
    c.edi = R32(c.eax);  // 006288EE mov edi, [eax]
    Push(c, 0xCu);  // 006288F0 push 0x0C
    CallAt(c, R32(0x922928u), 0x006288F8);  // 006288F2 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006288F8 add esp, 0x04
    if (c.eax != 0) {  // 006288FD jz 0x00628911
        W32(c.eax, 0x7F5BA0u);  // 006288FF mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x61D170u);  // 00628905 mov dword ptr [eax+0x04], 0x61D170
        W32(c.eax + 0x8u, c.edi);  // 0062890C mov [eax+0x08], edi
        goto loc_00628913;  // 0062890F jmp 0x00628913
    }
    c.eax = 0u;  // 00628911 xor eax, eax
loc_00628913:
    Push(c, 0x0u);  // 00628913 push 0x00
    Push(c, c.eax);  // 00628915 push eax
    Push(c, c.edi);  // 00628916 push edi
    Push(c, 0x0u);  // 00628917 push 0x00
    Push(c, 0x0u);  // 00628919 push 0x00
    Push(c, 0x0u);  // 0062891B push 0x00
    CallAt(c, R32(0x92216Cu), 0x00628923);  // 0062891D call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00628923 add esp, 0x18
    Push(c, 0x810A94u);  // 00628926 push 0x810A94
    c.ecx = c.esp + 0x14u;  // 0062892B lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00628934);  // 0062892F call 0x0011EB50
    Push(c, 0x0u);  // 00628934 push 0x00
    Push(c, 0x0u);  // 00628936 push 0x00
    Push(c, 0x0u);  // 00628938 push 0x00
    c.eax = c.esp + 0x1Cu;  // 0062893A lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0062893E push 0xD786B4C
    Push(c, c.eax);  // 00628943 push eax
    W32(c.esp + 0x44u, 0x10u);  // 00628944 mov dword ptr [esp+0x44], 0x10
    CallAt(c, R32(0x9221C4u), 0x00628952);  // 0062894C call [0x009221C4]
    Push(c, 0xCu);  // 00628952 push 0x0C
    c.edi = c.eax;  // 00628954 mov edi, eax
    CallAt(c, R32(0x922928u), 0x0062895C);  // 00628956 call [0x00922928]
    c.esp = c.esp + 0x18u;  // 0062895C add esp, 0x18
    if (c.eax != 0) {  // 00628961 jz 0x00628975
        W32(c.eax, 0x7F5BA0u);  // 00628963 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x608450u);  // 00628969 mov dword ptr [eax+0x04], 0x608450
        W32(c.eax + 0x8u, c.edi);  // 00628970 mov [eax+0x08], edi
        goto loc_00628977;  // 00628973 jmp 0x00628977
    }
    c.eax = 0u;  // 00628975 xor eax, eax
loc_00628977:
    Push(c, 0x0u);  // 00628977 push 0x00
    Push(c, c.eax);  // 00628979 push eax
    Push(c, c.edi);  // 0062897A push edi
    Push(c, 0x0u);  // 0062897B push 0x00
    Push(c, 0x0u);  // 0062897D push 0x00
    Push(c, 0x0u);  // 0062897F push 0x00
    CallAt(c, R32(0x92216Cu), 0x00628987);  // 00628981 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00628987 add esp, 0x18
    c.ecx = c.esp + 0x10u;  // 0062898A lea ecx, [esp+0x10]
    W32(c.esp + 0x30u, c.esi);  // 0062898E mov [esp+0x30], esi
    CallAt(c, 0x0011D640, 0x00628997);  // 00628992 call 0x0011D640
    c.ecx = R32(c.esp + 0x28u);  // 00628997 mov ecx, [esp+0x28]
    c.edi = Pop(c);  // 0062899B pop edi
    c.esi = Pop(c);  // 0062899C pop esi
    W32(c.fs_base, c.ecx);  // 0062899D mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006289A4 pop ebx
    c.esp = c.esp + 0x28u;  // 006289A5 add esp, 0x28
    return Ret(c);  // 006289A8 ret
}

// BroLvl_pianlupo_GetOrigin_Spawn_script_model (006332F9): calls the script interface's ScrEnt_GetOrigin ("script_model"), the script interface's GScr_Spawn, the script interface's GScr_SetModel ("c_1stInfsic_01"), the script interface's GScr_UseAnimTree ("piano_lupo_howitzer"), the script interface's 0x17710, the script interface's 0x176B0, Scr_Alloc, Scr_Free, ScrString_CopyAppendInt ("howitzer", "guy"), the script interface's ScrEnt_SetTargetname, the script interface's ScrEnt_SetGroupname, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_SetArray, DynArray_PushBack, the script interface's 0x17710, DynArray_Resize, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, DynArray_Resize, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, DynArray_Resize, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, DynArray_Resize (3 times), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_WaitTill, DynArray_Resize, the script interface's GScr_Delete, DynArray_Resize, the script interface's GScr_Delete, DynArray_Resize, the script interface's GScr_Delete, Scr_Free; sets to 1 the bytes +0x70, +0x70, +0x70, +0x70, +0x70 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_pianlupo_GetOrigin_Spawn_script_model(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp;  // 006332F9 lea esp, [esp]
loc_00633300:
    Push(c, 0x83AB98u);  // 00633300 push 0x83AB98
    c.ecx = c.esp + 0x18u;  // 00633305 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0063330E);  // 00633309 call 0x0011EB50
    c.eax = c.esp + 0x5Cu;  // 0063330E lea eax, [esp+0x5C]
    Push(c, c.ebx);  // 00633312 push ebx
    Push(c, c.eax);  // 00633313 push eax
    W8(c.esp + 0x78u, uint8_t(0x3u));  // 00633314 mov byte ptr [esp+0x78], 0x03
    CallAt(c, R32(0x922B20u), 0x0063331F);  // 00633319 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0063331F mov ecx, [eax]
    W32(c.esp + 0x4Cu, c.ecx);  // 00633321 mov [esp+0x4C], ecx
    c.edx = R32(c.eax + 0x4u);  // 00633325 mov edx, [eax+0x04]
    W32(c.esp + 0x50u, c.edx);  // 00633328 mov [esp+0x50], edx
    c.eax = R32(c.eax + 0x8u);  // 0063332C mov eax, [eax+0x08]
    Push(c, 0x0u);  // 0063332F push 0x00
    c.ecx = c.esp + 0x50u;  // 00633331 lea ecx, [esp+0x50]
    Push(c, c.ecx);  // 00633335 push ecx
    c.edx = c.esp + 0x24u;  // 00633336 lea edx, [esp+0x24]
    Push(c, c.edx);  // 0063333A push edx
    W32(c.esp + 0x60u, c.eax);  // 0063333B mov [esp+0x60], eax
    CallAt(c, R32(0x9222F0u), 0x00633345);  // 0063333F call [0x009222F0]
    c.esi = c.eax;  // 00633345 mov esi, eax
    c.esp = c.esp + 0x14u;  // 00633347 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 0063334A lea ecx, [esp+0x14]
    W32(c.esp + 0x34u, c.esi);  // 0063334E mov [esp+0x34], esi
    W8(c.esp + 0x70u, uint8_t(0x1u));  // 00633352 mov byte ptr [esp+0x70], 0x01
    CallAt(c, 0x0011D640, 0x0063335C);  // 00633357 call 0x0011D640
    Push(c, 0x80CFF4u);  // 0063335C push 0x80CFF4
    c.ecx = c.esp + 0x1Cu;  // 00633361 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0063336A);  // 00633365 call 0x0011EB50
    Push(c, 0x0u);  // 0063336A push 0x00
    c.eax = c.esp + 0x1Cu;  // 0063336C lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00633370 push eax
    Push(c, c.esi);  // 00633371 push esi
    W8(c.esp + 0x7Cu, uint8_t(0x4u));  // 00633372 mov byte ptr [esp+0x7C], 0x04
    CallAt(c, R32(0x922548u), 0x0063337D);  // 00633377 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 0063337D add esp, 0x0C
    c.ecx = c.esp + 0x18u;  // 00633380 lea ecx, [esp+0x18]
    W8(c.esp + 0x70u, uint8_t(0x1u));  // 00633384 mov byte ptr [esp+0x70], 0x01
    CallAt(c, 0x0011D640, 0x0063338E);  // 00633389 call 0x0011D640
    Push(c, 0x80E4BCu);  // 0063338E push 0x80E4BC
    c.ecx = c.esp + 0x20u;  // 00633393 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0063339C);  // 00633397 call 0x0011EB50
    c.ecx = c.esp + 0x1Cu;  // 0063339C lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 006333A0 push ecx
    Push(c, c.esi);  // 006333A1 push esi
    W8(c.esp + 0x78u, uint8_t(0x5u));  // 006333A2 mov byte ptr [esp+0x78], 0x05
    CallAt(c, R32(0x9225F0u), 0x006333AD);  // 006333A7 call [0x009225F0]
    c.esp = c.esp + 0x8u;  // 006333AD add esp, 0x08
    c.ecx = c.esp + 0x1Cu;  // 006333B0 lea ecx, [esp+0x1C]
    W8(c.esp + 0x70u, uint8_t(0x1u));  // 006333B4 mov byte ptr [esp+0x70], 0x01
    CallAt(c, 0x0011D640, 0x006333BE);  // 006333B9 call 0x0011D640
    Push(c, c.ebx);  // 006333BE push ebx
    CallAt(c, R32(0x922B88u), 0x006333C5);  // 006333BF call [0x00922B88]
    c.eax = c.eax - 1u;  // 006333C5 dec eax
    Push(c, c.eax);  // 006333C6 push eax
    Push(c, c.ebx);  // 006333C7 push ebx
    CallAt(c, R32(0x922B8Cu), 0x006333CE);  // 006333C8 call [0x00922B8C]
    c.eax = R32(c.esp + 0x48u);  // 006333CE mov eax, [esp+0x48]
    c.esp = c.esp + 0xCu;  // 006333D2 add esp, 0x0C
    if (c.edi < c.eax) goto loc_00633454;  // 006333D7 jb 0x00633454
    c.eax = c.edi + 0x4u;  // 006333D9 lea eax, [edi+0x04]
    c.eax = c.eax << 2u;  // 006333DC shl eax, 0x02
    Push(c, 0x4u);  // 006333DF push 0x04
    Push(c, c.eax);  // 006333E1 push eax
    W32(c.esp + 0x28u, c.eax);  // 006333E2 mov [esp+0x28], eax
    CallAt(c, 0x002FB3D0, 0x006333EB);  // 006333E6 call 0x002FB3D0
    c.edx = R32(c.esp + 0x28u);  // 006333EB mov edx, [esp+0x28]
    c.ebp = c.eax;  // 006333EF mov ebp, eax
    c.ecx = c.edx + c.ebp * 1;  // 006333F1 lea ecx, [edx+ebp*1]
    c.esp = c.esp + 0x8u;  // 006333F4 add esp, 0x08
    if (c.ebp == c.ecx) goto loc_00633411;  // 006333F9 jz 0x00633411
    goto loc_00633400;  // 006333FB jmp 0x00633400
loc_00633400:
    if (c.eax != 0) {  // 00633402 jz 0x0063340A
        W32(c.eax, 0x0u);  // 00633404 mov dword ptr [eax], 0x00
    }
    c.eax = c.eax + 0x4u;  // 0063340A add eax, 0x04
    if (c.eax != c.ecx) goto loc_00633400;  // 0063340F jnz 0x00633400
loc_00633411:
    if (int32_t(c.edi) == 0) goto loc_00633434;  // 00633413 jbe 0x00633434
    c.ecx = R32(c.esp + 0x38u);  // 00633415 mov ecx, [esp+0x38]
    c.eax = c.ebp;  // 00633419 mov eax, ebp
    c.ecx = c.ecx - c.ebp;  // 0063341B sub ecx, ebp
    W32(c.esp + 0x20u, c.edi);  // 0063341D mov [esp+0x20], edi
loc_00633421:
    c.edx = R32(c.ecx + c.eax * 1);  // 00633421 mov edx, [ecx+eax*1]
    W32(c.eax, c.edx);  // 00633424 mov [eax], edx
    c.edx = R32(c.esp + 0x20u);  // 00633426 mov edx, [esp+0x20]
    c.eax = c.eax + 0x4u;  // 0063342A add eax, 0x04
    c.edx = c.edx - 1u;  // 0063342D dec edx
    ua = c.edx;
    W32(c.esp + 0x20u, c.edx);  // 0063342E mov [esp+0x20], edx
    if (ua != 0) goto loc_00633421;  // 00633432 jnz 0x00633421
loc_00633434:
    c.eax = R32(c.esp + 0x38u);  // 00633434 mov eax, [esp+0x38]
    if (c.eax != 0) {  // 0063343A jz 0x00633445
        Push(c, c.eax);  // 0063343C push eax
        CallAt(c, 0x002F5E10, 0x00633442);  // 0063343D call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00633442 add esp, 0x04
    }
    c.eax = c.edi + 0x4u;  // 00633445 lea eax, [edi+0x04]
    W32(c.esp + 0x38u, c.ebp);  // 00633448 mov [esp+0x38], ebp
    c.ebp = R32(c.esp + 0x7Cu);  // 0063344C mov ebp, [esp+0x7C]
    W32(c.esp + 0x3Cu, c.eax);  // 00633450 mov [esp+0x3C], eax
loc_00633454:
    c.eax = R32(c.esp + 0x38u);  // 00633454 mov eax, [esp+0x38]
    Push(c, c.ebp);  // 00633458 push ebp
    W32(c.eax + c.edi * 4, c.esi);  // 00633459 mov [eax+edi*4], esi
    c.ecx = c.esp + 0x34u;  // 0063345C lea ecx, [esp+0x34]
    Push(c, 0x801908u);  // 00633460 push 0x801908
    c.edi = c.edi + 1u;  // 00633465 inc edi
    Push(c, c.ecx);  // 00633466 push ecx
    W32(c.esp + 0x4Cu, c.edi);  // 00633467 mov [esp+0x4C], edi
    CallAt(c, 0x0011A7D0, 0x00633470);  // 0063346B call 0x0011A7D0
    Push(c, 0x801904u);  // 00633470 push 0x801904
    Push(c, c.eax);  // 00633475 push eax
    c.edx = c.esp + 0x40u;  // 00633476 lea edx, [esp+0x40]
    Push(c, c.edx);  // 0063347A push edx
    W8(c.esp + 0x88u, uint8_t(0x6u));  // 0063347B mov byte ptr [esp+0x88], 0x06
    CallAt(c, 0x0011EEC0, 0x00633488);  // 00633483 call 0x0011EEC0
    c.ecx = R32(c.esp + 0x28u);  // 00633488 mov ecx, [esp+0x28]
    Push(c, c.ecx);  // 0063348C push ecx
    Push(c, c.eax);  // 0063348D push eax
    c.edx = c.esp + 0x48u;  // 0063348E lea edx, [esp+0x48]
    Push(c, c.edx);  // 00633492 push edx
    W8(c.esp + 0x94u, uint8_t(0x7u));  // 00633493 mov byte ptr [esp+0x94], 0x07
    CallAt(c, 0x0011B1C0, 0x006334A0);  // 0063349B call 0x0011B1C0
    c.esp = c.esp + 0x20u;  // 006334A0 add esp, 0x20
    c.ecx = c.esp;  // 006334A3 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 006334A5 mov [esp+0x24], esp
    Push(c, c.eax);  // 006334A9 push eax
    W8(c.esp + 0x78u, uint8_t(0x8u));  // 006334AA mov byte ptr [esp+0x78], 0x08
    CallAt(c, 0x0011D5E0, 0x006334B4);  // 006334AF call 0x0011D5E0
    Push(c, c.esi);  // 006334B4 push esi
    CallAt(c, R32(0x922B54u), 0x006334BB);  // 006334B5 call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 006334BB add esp, 0x08
    c.ecx = c.esp + 0x28u;  // 006334BE lea ecx, [esp+0x28]
    W8(c.esp + 0x70u, uint8_t(0x7u));  // 006334C2 mov byte ptr [esp+0x70], 0x07
    CallAt(c, 0x0011D640, 0x006334CC);  // 006334C7 call 0x0011D640
    c.ecx = c.esp + 0x2Cu;  // 006334CC lea ecx, [esp+0x2C]
    W8(c.esp + 0x70u, uint8_t(0x6u));  // 006334D0 mov byte ptr [esp+0x70], 0x06
    CallAt(c, 0x0011D640, 0x006334DA);  // 006334D5 call 0x0011D640
    c.ecx = c.esp + 0x30u;  // 006334DA lea ecx, [esp+0x30]
    W8(c.esp + 0x70u, uint8_t(0x1u));  // 006334DE mov byte ptr [esp+0x70], 0x01
    CallAt(c, 0x0011D640, 0x006334E8);  // 006334E3 call 0x0011D640
    Push(c, c.ecx);  // 006334E8 push ecx
    c.eax = c.esp + 0x28u;  // 006334E9 lea eax, [esp+0x28]
    c.ecx = c.esp;  // 006334ED mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 006334EF mov [esp+0x24], esp
    Push(c, c.eax);  // 006334F3 push eax
    CallAt(c, 0x0011D5E0, 0x006334F9);  // 006334F4 call 0x0011D5E0
    Push(c, c.esi);  // 006334F9 push esi
    CallAt(c, R32(0x922C1Cu), 0x00633500);  // 006334FA call [0x00922C1C]
    c.ecx = R32(c.esp + 0x80u);  // 00633500 mov ecx, [esp+0x80]
    Push(c, c.ecx);  // 00633507 push ecx
    CallAt(c, 0x0011DB20, 0x0063350D);  // 00633508 call 0x0011DB20
    c.esi = c.eax;  // 0063350D mov esi, eax
    c.esp = c.esp + 0xCu;  // 0063350F add esp, 0x0C
    if (c.esi == 0) {  // 00633514 jnz 0x0063351B
        c.esi = 0x922E94u;  // 00633516 mov esi, 0x922E94
    }
    Push(c, 0x17930C9Cu);  // 0063351B push 0x17930C9C
    c.ecx = c.esi;  // 00633520 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00633527);  // 00633522 call 0x0011DB70
    c.ecx = 0u;  // 00633527 xor ecx, ecx
    if (c.eax == c.ecx) {  // 0063352B jnz 0x00633554
        W32(c.esp + 0x50u, c.ecx);  // 0063352D mov [esp+0x50], ecx
        W32(c.esp + 0x54u, c.ecx);  // 00633531 mov [esp+0x54], ecx
        W32(c.esp + 0x58u, c.ecx);  // 00633535 mov [esp+0x58], ecx
        c.edx = c.esp + 0x50u;  // 00633539 lea edx, [esp+0x50]
        Push(c, c.edx);  // 0063353D push edx
        Push(c, 0x17930C9Cu);  // 0063353E push 0x17930C9C
        c.ecx = c.esi;  // 00633543 mov ecx, esi
        W8(c.esp + 0x78u, uint8_t(0x9u));  // 00633545 mov byte ptr [esp+0x78], 0x09
        CallAt(c, 0x0045CC80, 0x0063354F);  // 0063354A call 0x0045CC80
        W8(c.esp + 0x70u, uint8_t(0x1u));  // 0063354F mov byte ptr [esp+0x70], 0x01
    }
    c.eax = R32(c.eax);  // 00633554 mov eax, [eax]
    c.ecx = c.esp + 0x34u;  // 00633556 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 0063355A push ecx
    c.ecx = c.eax;  // 0063355B mov ecx, eax
    CallAt(c, 0x00015B50, 0x00633562);  // 0063355D call 0x00015B50
    c.esi = R32(c.esp + 0x10u);  // 00633562 mov esi, [esp+0x10]
    c.esi = c.esi + 1u;  // 00633566 inc esi
    Push(c, c.ebx);  // 00633567 push ebx
    W32(c.esp + 0x14u, c.esi);  // 00633568 mov [esp+0x14], esi
    CallAt(c, R32(0x922B88u), 0x00633572);  // 0063356C call [0x00922B88]
    c.edx = 0u;  // 00633572 xor edx, edx
    c.esp = c.esp + 0x4u;  // 00633574 add esp, 0x04
    SetLow8(c.edx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 00633579 setnle dl
    c.eax = c.edx;  // 0063357C mov eax, edx
    if (c.eax != 0) goto loc_00633300;  // 00633580 jnz 0x00633300
    if (int32_t(c.edi) == 0) {  // 00633588 jnbe 0x0063359B
        Push(c, 0x4u);  // 0063358A push 0x04
        Push(c, 0x1u);  // 0063358C push 0x01
        c.ecx = c.esp + 0x40u;  // 0063358E lea ecx, [esp+0x40]
        CallAt(c, 0x00015A90, 0x00633597);  // 00633592 call 0x00015A90
        c.edi = R32(c.esp + 0x40u);  // 00633597 mov edi, [esp+0x40]
    }
    Push(c, 0x14u);  // 0063359B push 0x14
    CallAt(c, R32(0x922928u), 0x006335A3);  // 0063359D call [0x00922928]
    c.esi = R32(c.esp + 0x7Cu);  // 006335A3 mov esi, [esp+0x7C]
    c.esp = c.esp + 0x4u;  // 006335A7 add esp, 0x04
    ua = c.eax;
    c.ebp = 0x62EE70u;  // 006335AC mov ebp, 0x62EE70
    if (ua != 0) {  // 006335B1 jz 0x006335D1
        c.ecx = R32(c.esp + 0x38u);  // 006335B3 mov ecx, [esp+0x38]
        W32(c.eax, 0x7F4AF4u);  // 006335B7 mov dword ptr [eax], 0x7F4AF4
        W32(c.eax + 0x4u, c.ebp);  // 006335BD mov [eax+0x04], ebp
        W32(c.eax + 0x8u, c.esi);  // 006335C0 mov [eax+0x08], esi
        c.edx = R32(c.ecx);  // 006335C3 mov edx, [ecx]
        W32(c.eax + 0xCu, c.edx);  // 006335C5 mov [eax+0x0C], edx
        W32(c.eax + 0x10u, 0x1u);  // 006335C8 mov dword ptr [eax+0x10], 0x01
        goto loc_006335D3;  // 006335CF jmp 0x006335D3
    }
    c.eax = 0u;  // 006335D1 xor eax, eax
loc_006335D3:
    Push(c, 0x0u);  // 006335D3 push 0x00
    Push(c, c.eax);  // 006335D5 push eax
    Push(c, c.esi);  // 006335D6 push esi
    Push(c, 0x0u);  // 006335D7 push 0x00
    Push(c, 0x0u);  // 006335D9 push 0x00
    Push(c, 0x0u);  // 006335DB push 0x00
    CallAt(c, R32(0x92216Cu), 0x006335E3);  // 006335DD call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 006335E3 add esp, 0x18
    if (c.edi <= 0x1u) {  // 006335E9 jnbe 0x006335FC
        Push(c, 0x5u);  // 006335EB push 0x05
        Push(c, 0x2u);  // 006335ED push 0x02
        c.ecx = c.esp + 0x40u;  // 006335EF lea ecx, [esp+0x40]
        CallAt(c, 0x00015A90, 0x006335F8);  // 006335F3 call 0x00015A90
        c.edi = R32(c.esp + 0x40u);  // 006335F8 mov edi, [esp+0x40]
    }
    c.ebx = R32(c.esp + 0x38u);  // 006335FC mov ebx, [esp+0x38]
    Push(c, 0x14u);  // 00633600 push 0x14
    c.ebx = c.ebx + 0x4u;  // 00633602 add ebx, 0x04
    CallAt(c, R32(0x922928u), 0x0063360B);  // 00633605 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0063360B add esp, 0x04
    if (c.eax != 0) {  // 00633610 jz 0x0063362C
        W32(c.eax, 0x7F4AF4u);  // 00633612 mov dword ptr [eax], 0x7F4AF4
        W32(c.eax + 0x4u, c.ebp);  // 00633618 mov [eax+0x04], ebp
        W32(c.eax + 0x8u, c.esi);  // 0063361B mov [eax+0x08], esi
        c.ecx = R32(c.ebx);  // 0063361E mov ecx, [ebx]
        W32(c.eax + 0xCu, c.ecx);  // 00633620 mov [eax+0x0C], ecx
        W32(c.eax + 0x10u, 0x2u);  // 00633623 mov dword ptr [eax+0x10], 0x02
        goto loc_0063362E;  // 0063362A jmp 0x0063362E
    }
    c.eax = 0u;  // 0063362C xor eax, eax
loc_0063362E:
    Push(c, 0x0u);  // 0063362E push 0x00
    Push(c, c.eax);  // 00633630 push eax
    Push(c, c.esi);  // 00633631 push esi
    Push(c, 0x0u);  // 00633632 push 0x00
    Push(c, 0x0u);  // 00633634 push 0x00
    Push(c, 0x0u);  // 00633636 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0063363E);  // 00633638 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0063363E add esp, 0x18
    if (c.edi <= 0x2u) {  // 00633644 jnbe 0x00633657
        Push(c, 0x6u);  // 00633646 push 0x06
        Push(c, 0x3u);  // 00633648 push 0x03
        c.ecx = c.esp + 0x40u;  // 0063364A lea ecx, [esp+0x40]
        CallAt(c, 0x00015A90, 0x00633653);  // 0063364E call 0x00015A90
        c.edi = R32(c.esp + 0x40u);  // 00633653 mov edi, [esp+0x40]
    }
    c.ebx = R32(c.esp + 0x38u);  // 00633657 mov ebx, [esp+0x38]
    Push(c, 0x14u);  // 0063365B push 0x14
    c.ebx = c.ebx + 0x8u;  // 0063365D add ebx, 0x08
    CallAt(c, R32(0x922928u), 0x00633666);  // 00633660 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00633666 add esp, 0x04
    if (c.eax != 0) {  // 0063366B jz 0x0063368B
        W32(c.eax, 0x7F4AF4u);  // 0063366D mov dword ptr [eax], 0x7F4AF4
        W32(c.eax + 0x4u, 0x62EE70u);  // 00633673 mov dword ptr [eax+0x04], 0x62EE70
        W32(c.eax + 0x8u, c.esi);  // 0063367A mov [eax+0x08], esi
        c.edx = R32(c.ebx);  // 0063367D mov edx, [ebx]
        W32(c.eax + 0xCu, c.edx);  // 0063367F mov [eax+0x0C], edx
        W32(c.eax + 0x10u, 0x3u);  // 00633682 mov dword ptr [eax+0x10], 0x03
        goto loc_0063368D;  // 00633689 jmp 0x0063368D
    }
    c.eax = 0u;  // 0063368B xor eax, eax
loc_0063368D:
    Push(c, 0x0u);  // 0063368D push 0x00
    Push(c, c.eax);  // 0063368F push eax
    Push(c, c.esi);  // 00633690 push esi
    Push(c, 0x0u);  // 00633691 push 0x00
    Push(c, 0x0u);  // 00633693 push 0x00
    Push(c, 0x0u);  // 00633695 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0063369D);  // 00633697 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0063369D add esp, 0x18
    if (c.edi <= 0x2u) {  // 006336A3 jnbe 0x006336BD
        Push(c, 0x6u);  // 006336A5 push 0x06
        Push(c, 0x3u);  // 006336A7 push 0x03
        c.ecx = c.esp + 0x40u;  // 006336A9 lea ecx, [esp+0x40]
        CallAt(c, 0x00015A90, 0x006336B2);  // 006336AD call 0x00015A90
        c.ebx = R32(c.esp + 0x38u);  // 006336B2 mov ebx, [esp+0x38]
        c.edi = R32(c.esp + 0x40u);  // 006336B6 mov edi, [esp+0x40]
        c.ebx = c.ebx + 0x8u;  // 006336BA add ebx, 0x08
    }
    if (c.edi <= 0x1u) {  // 006336C0 jnbe 0x006336D3
        Push(c, 0x5u);  // 006336C2 push 0x05
        Push(c, 0x2u);  // 006336C4 push 0x02
        c.ecx = c.esp + 0x40u;  // 006336C6 lea ecx, [esp+0x40]
        CallAt(c, 0x00015A90, 0x006336CF);  // 006336CA call 0x00015A90
        c.edi = R32(c.esp + 0x40u);  // 006336CF mov edi, [esp+0x40]
    }
    c.ebp = R32(c.esp + 0x38u);  // 006336D3 mov ebp, [esp+0x38]
    c.ebp = c.ebp + 0x4u;  // 006336D7 add ebp, 0x04
    if (int32_t(c.edi) == 0) {  // 006336DC jnbe 0x006336EF
        Push(c, 0x4u);  // 006336DE push 0x04
        Push(c, 0x1u);  // 006336E0 push 0x01
        c.ecx = c.esp + 0x40u;  // 006336E2 lea ecx, [esp+0x40]
        CallAt(c, 0x00015A90, 0x006336EB);  // 006336E6 call 0x00015A90
        c.edi = R32(c.esp + 0x40u);  // 006336EB mov edi, [esp+0x40]
    }
    Push(c, 0x18u);  // 006336EF push 0x18
    CallAt(c, R32(0x922928u), 0x006336F7);  // 006336F1 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006336F7 add esp, 0x04
    if (c.eax != 0) {  // 006336FC jz 0x00633724
        c.ecx = R32(c.esp + 0x38u);  // 006336FE mov ecx, [esp+0x38]
        W32(c.eax, 0x7FFB6Cu);  // 00633702 mov dword ptr [eax], 0x7FFB6C
        W32(c.eax + 0x4u, 0x619210u);  // 00633708 mov dword ptr [eax+0x04], 0x619210
        W32(c.eax + 0x8u, c.esi);  // 0063370F mov [eax+0x08], esi
        c.edx = R32(c.ecx);  // 00633712 mov edx, [ecx]
        W32(c.eax + 0xCu, c.edx);  // 00633714 mov [eax+0x0C], edx
        c.ecx = R32(c.ebp);  // 00633717 mov ecx, [ebp]
        W32(c.eax + 0x10u, c.ecx);  // 0063371A mov [eax+0x10], ecx
        c.edx = R32(c.ebx);  // 0063371D mov edx, [ebx]
        W32(c.eax + 0x14u, c.edx);  // 0063371F mov [eax+0x14], edx
        goto loc_00633726;  // 00633722 jmp 0x00633726
    }
    c.eax = 0u;  // 00633724 xor eax, eax
loc_00633726:
    Push(c, 0x0u);  // 00633726 push 0x00
    Push(c, c.eax);  // 00633728 push eax
    Push(c, c.esi);  // 00633729 push esi
    Push(c, 0x0u);  // 0063372A push 0x00
    Push(c, 0x0u);  // 0063372C push 0x00
    Push(c, 0x0u);  // 0063372E push 0x00
    CallAt(c, R32(0x92216Cu), 0x00633736);  // 00633730 call [0x0092216C]
    c.ecx = R32(0x921F04u);  // 00633736 mov ecx, [0x00921F04]
    c.esp = c.esp + 0x18u;  // 0063373C add esp, 0x18
    if (c.ecx != 0) {  // 00633741 jz 0x00633748
        c.ecx = c.ecx + 0x4u;  // 00633743 add ecx, 0x04
        goto loc_0063374A;  // 00633746 jmp 0x0063374A
    }
    c.ecx = 0u;  // 00633748 xor ecx, ecx
loc_0063374A:
    c.eax = 0xB2C71186u;  // 0063374A mov eax, 0xB2C71186
    Push(c, c.eax);  // 0063374F push eax
    Push(c, c.ecx);  // 00633750 push ecx
    c.ecx = R32(c.ecx);  // 00633751 mov ecx, [ecx]
    c.eax = c.esp;  // 00633753 mov eax, esp
    W32(c.esp + 0x80u, c.esp);  // 00633755 mov [esp+0x80], esp
    W32(c.eax, c.ecx);  // 0063375C mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00633763);  // 0063375E call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00633763 add esp, 0x08
    if (int32_t(c.edi) == 0) {  // 00633768 jnbe 0x0063377B
        Push(c, 0x4u);  // 0063376A push 0x04
        Push(c, 0x1u);  // 0063376C push 0x01
        c.ecx = c.esp + 0x40u;  // 0063376E lea ecx, [esp+0x40]
        CallAt(c, 0x00015A90, 0x00633777);  // 00633772 call 0x00015A90
        c.edi = R32(c.esp + 0x40u);  // 00633777 mov edi, [esp+0x40]
    }
    c.esi = R32(c.esp + 0x38u);  // 0063377B mov esi, [esp+0x38]
    c.eax = R32(c.esi);  // 0063377F mov eax, [esi]
    Push(c, c.eax);  // 00633781 push eax
    CallAt(c, R32(0x922540u), 0x00633788);  // 00633782 call [0x00922540]
    c.esp = c.esp + 0x4u;  // 00633788 add esp, 0x04
    if (c.edi > 0x1u) {  // 0063378E jbe 0x00633795
        c.eax = c.esi + 0x4u;  // 00633790 lea eax, [esi+0x04]
        goto loc_006337B1;  // 00633793 jmp 0x006337B1
    }
    Push(c, 0x5u);  // 00633795 push 0x05
    Push(c, 0x2u);  // 00633797 push 0x02
    c.ecx = c.esp + 0x40u;  // 00633799 lea ecx, [esp+0x40]
    CallAt(c, 0x00015A90, 0x006337A2);  // 0063379D call 0x00015A90
    c.eax = R32(c.esp + 0x38u);  // 006337A2 mov eax, [esp+0x38]
    c.edi = R32(c.esp + 0x40u);  // 006337A6 mov edi, [esp+0x40]
    c.esi = R32(c.esp + 0x38u);  // 006337AA mov esi, [esp+0x38]
    c.eax = c.eax + 0x4u;  // 006337AE add eax, 0x04
loc_006337B1:
    c.eax = R32(c.eax);  // 006337B1 mov eax, [eax]
    Push(c, c.eax);  // 006337B3 push eax
    CallAt(c, R32(0x922540u), 0x006337BA);  // 006337B4 call [0x00922540]
    c.esp = c.esp + 0x4u;  // 006337BA add esp, 0x04
    if (c.edi > 0x2u) {  // 006337C0 jbe 0x006337C7
        c.eax = c.esi + 0x8u;  // 006337C2 lea eax, [esi+0x08]
        goto loc_006337DF;  // 006337C5 jmp 0x006337DF
    }
    Push(c, 0x6u);  // 006337C7 push 0x06
    Push(c, 0x3u);  // 006337C9 push 0x03
    c.ecx = c.esp + 0x40u;  // 006337CB lea ecx, [esp+0x40]
    CallAt(c, 0x00015A90, 0x006337D4);  // 006337CF call 0x00015A90
    c.eax = R32(c.esp + 0x38u);  // 006337D4 mov eax, [esp+0x38]
    c.esi = R32(c.esp + 0x38u);  // 006337D8 mov esi, [esp+0x38]
    c.eax = c.eax + 0x8u;  // 006337DC add eax, 0x08
loc_006337DF:
    c.eax = R32(c.eax);  // 006337DF mov eax, [eax]
    Push(c, c.eax);  // 006337E1 push eax
    CallAt(c, R32(0x922540u), 0x006337E8);  // 006337E2 call [0x00922540]
    c.esp = c.esp + 0x4u;  // 006337E8 add esp, 0x04
    c.ecx = c.esp + 0x24u;  // 006337EB lea ecx, [esp+0x24]
    W8(c.esp + 0x70u, uint8_t(0x0u));  // 006337EF mov byte ptr [esp+0x70], 0x00
    CallAt(c, 0x0011D640, 0x006337F9);  // 006337F4 call 0x0011D640
    ua = c.esi;
    W32(c.esp + 0x70u, 0xFFFFFFFFu);  // 006337FB mov dword ptr [esp+0x70], 0xFFFFFFFF
    if (ua != 0) {  // 00633803 jz 0x0063380E
        Push(c, c.esi);  // 00633805 push esi
        CallAt(c, 0x002F5E10, 0x0063380B);  // 00633806 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0063380B add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x68u);  // 0063380E mov ecx, [esp+0x68]
    c.edi = Pop(c);  // 00633812 pop edi
    c.esi = Pop(c);  // 00633813 pop esi
    c.ebp = Pop(c);  // 00633814 pop ebp
    W32(c.fs_base, c.ecx);  // 00633815 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0063381C pop ebx
    c.esp = c.esp + 0x64u;  // 0063381D add esp, 0x64
    return Ret(c);  // 00633820 ret
}

// BroLvl_pianlupo_SkipToMusicZfar (00645B80): calls BroScr_MusicStopThenPlay, the script interface's GScr_SetCvar ("r_zfar"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_Spawn ("script_origin"), the script interface's ScrEnt_GetOrigin, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_WaitTill, the script interface's Scr_QueueNotify, Scr_WaitFrames, the script interface's Scr_QueueNotify, Scr_WaitFrames, the script interface's Scr_QueueNotify, Scr_WaitFrames, the script interface's Scr_QueueNotify, Scr_WaitFrames, the script interface's Scr_QueueNotify, the script interface's GScr_Delete, BroScr_GetFriendlyChainNode, the script interface's GScr_SetGoalNode, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_WaitFrames, the script interface's GScr_Unlink, the script interface's GScr_Spawn ("script_origin"), the script interface's GScr_SetGoalEntity, the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_GetOrigin, the script interface's GScr_ActorTryTeleport, the script interface's GScr_Delete, Scr_WaitFrames, the script interface's GScr_Unlink, the script interface's GScr_Spawn ("script_origin"), the script interface's GScr_SetGoalEntity, the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_GetOrigin, the script interface's GScr_ActorTryTeleport, the script interface's GScr_Delete, Scr_WaitFrames, the script interface's GScr_Unlink, the script interface's GScr_Spawn ("script_origin"), the script interface's GScr_SetGoalEntity, the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_GetOrigin, the script interface's GScr_ActorTryTeleport, the script interface's GScr_Delete, Scr_WaitFrames, the script interface's GScr_Unlink, the script interface's GScr_Spawn ("script_origin"), the script interface's GScr_SetGoalEntity, the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_GetOrigin, the script interface's GScr_ActorTryTeleport, the script interface's GScr_Delete, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread (notify hashes 0xFFFFFFFF, 0x1955BF52, 0xD52CC6B7); sets to 1 the byte +0x260 of an object it holds (the level object for a notify); threads of BroScr_LetterboxFadeOn, BroScr_MagicBulletShield; in an SEH frame, its script strings released
void BroLvl_pianlupo_SkipToMusicZfar(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00645B80 push 0xFFFFFFFF
    Push(c, 0x357493u);  // 00645B82 push 0x357493
    c.eax = R32(c.fs_base);  // 00645B87 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00645B8D push eax
    W32(c.fs_base, c.esp);  // 00645B8E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x38u;  // 00645B95 sub esp, 0x38
    c.eax = R32(0x921F04u);  // 00645B98 mov eax, [0x00921F04]
    Push(c, c.ebx);  // 00645B9D push ebx
    Push(c, c.ebp);  // 00645B9E push ebp
    Push(c, c.esi);  // 00645B9F push esi
    Push(c, c.edi);  // 00645BA0 push edi
    Push(c, 0x80DE50u);  // 00645BA1 push 0x80DE50
    c.ecx = c.esp + 0x14u;  // 00645BA6 lea ecx, [esp+0x14]
    W8(c.eax + 0x260u, uint8_t(0x1u));  // 00645BAA mov byte ptr [eax+0x260], 0x01
    CallAt(c, 0x0011EB50, 0x00645BB6);  // 00645BB1 call 0x0011EB50
    c.ecx = c.esp + 0x10u;  // 00645BB6 lea ecx, [esp+0x10]
    c.ebx = 0u;  // 00645BBA xor ebx, ebx
    Push(c, c.ecx);  // 00645BBC push ecx
    W32(c.esp + 0x54u, c.ebx);  // 00645BBD mov [esp+0x54], ebx
    CallAt(c, 0x00182650, 0x00645BC6);  // 00645BC1 call 0x00182650
    c.edi = c.edi | 0xFFFFFFFFu;  // 00645BC6 or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x4u;  // 00645BC9 add esp, 0x04
    c.ecx = c.esp + 0x10u;  // 00645BCC lea ecx, [esp+0x10]
    W32(c.esp + 0x50u, c.edi);  // 00645BD0 mov [esp+0x50], edi
    CallAt(c, 0x0011D640, 0x00645BD9);  // 00645BD4 call 0x0011D640
    c.edx = R32(0x921F04u);  // 00645BD9 mov edx, [0x00921F04]
    W8(c.edx + 0x8F0u, uint8_t((c.ebx & 0xFF)));  // 00645BDF mov byte ptr [edx+0x8F0], bl
    c.eax = R32(0x921F04u);  // 00645BE5 mov eax, [0x00921F04]
    W32(c.eax + 0x864u, 0x3u);  // 00645BEA mov dword ptr [eax+0x864], 0x03
    c.ecx = R32(0x921F04u);  // 00645BF4 mov ecx, [0x00921F04]
    W32(c.ecx + 0x938u, c.ebx);  // 00645BFA mov [ecx+0x938], ebx
    c.edx = R32(0x921F04u);  // 00645C00 mov edx, [0x00921F04]
    W32(c.edx + 0x85Cu, c.ebx);  // 00645C06 mov [edx+0x85C], ebx
    c.eax = R32(0x921F04u);  // 00645C0C mov eax, [0x00921F04]
    Push(c, 0x83C354u);  // 00645C11 push 0x83C354
    Push(c, 0x83C34Cu);  // 00645C16 push 0x83C34C
    W32(c.eax + 0x91Cu, c.ebx);  // 00645C1B mov [eax+0x91C], ebx
    CallAt(c, R32(0x9222E4u), 0x00645C27);  // 00645C21 call [0x009222E4]
    c.eax = R32(0x921F04u);  // 00645C27 mov eax, [0x00921F04]
    c.esp = c.esp + 0x8u;  // 00645C2C add esp, 0x08
    if (c.eax != c.ebx) {  // 00645C31 jz 0x00645C38
        c.eax = c.eax + 0x4u;  // 00645C33 add eax, 0x04
        goto loc_00645C3A;  // 00645C36 jmp 0x00645C3A
    }
    c.eax = 0u;  // 00645C38 xor eax, eax
loc_00645C3A:
    LoadSS(c, 0, R32(0x83EB20u));  // 00645C3A movss xmm0, dword ptr [0x0083EB20]
    c.esi = R32(c.eax);  // 00645C42 mov esi, [eax]
    Push(c, 0x14u);  // 00645C44 push 0x14
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00645C46 movss [esp+0x14], xmm0
    CallAt(c, R32(0x922928u), 0x00645C52);  // 00645C4C call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00645C52 add esp, 0x04
    if (c.eax != c.ebx) {  // 00645C57 jz 0x00645C76
        c.ecx = R32(c.esp + 0x10u);  // 00645C59 mov ecx, [esp+0x10]
        W32(c.eax, 0x7F4BE4u);  // 00645C5D mov dword ptr [eax], 0x7F4BE4
        W32(c.eax + 0x4u, 0x148CE0u);  // 00645C63 mov dword ptr [eax+0x04], 0x148CE0
        W32(c.eax + 0x8u, c.esi);  // 00645C6A mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ecx);  // 00645C6D mov [eax+0x0C], ecx
        W8(c.eax + 0x10u, uint8_t(0x0u));  // 00645C70 mov byte ptr [eax+0x10], 0x00
        goto loc_00645C78;  // 00645C74 jmp 0x00645C78
    }
    c.eax = 0u;  // 00645C76 xor eax, eax
loc_00645C78:
    Push(c, c.ebx);  // 00645C78 push ebx
    Push(c, c.eax);  // 00645C79 push eax
    Push(c, c.esi);  // 00645C7A push esi
    Push(c, c.ebx);  // 00645C7B push ebx
    Push(c, c.ebx);  // 00645C7C push ebx
    Push(c, c.ebx);  // 00645C7D push ebx
    CallAt(c, R32(0x92216Cu), 0x00645C84);  // 00645C7E call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00645C84 add esp, 0x18
    Push(c, 0x83AB88u);  // 00645C87 push 0x83AB88
    c.ecx = c.esp + 0x14u;  // 00645C8C lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00645C95);  // 00645C90 call 0x0011EB50
    LoadSS(c, 0, R32(0x8126C8u));  // 00645C95 movss xmm0, dword ptr [0x008126C8]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00645C9D movss [esp+0x18], xmm0
    LoadSS(c, 0, R32(0x8126C4u));  // 00645CA3 movss xmm0, dword ptr [0x008126C4]
    Push(c, c.ebx);  // 00645CAB push ebx
    c.edx = c.esp + 0x1Cu;  // 00645CAC lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00645CB0 push edx
    c.eax = c.esp + 0x18u;  // 00645CB1 lea eax, [esp+0x18]
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00645CB5 movss [esp+0x24], xmm0
    LoadSS(c, 0, R32(0x8126C0u));  // 00645CBB movss xmm0, dword ptr [0x008126C0]
    Push(c, c.eax);  // 00645CC3 push eax
    W32(c.esp + 0x5Cu, 0x1u);  // 00645CC4 mov dword ptr [esp+0x5C], 0x01
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00645CCC movss [esp+0x2C], xmm0
    CallAt(c, R32(0x9222F0u), 0x00645CD8);  // 00645CD2 call [0x009222F0]
    c.esi = c.eax;  // 00645CD8 mov esi, eax
    c.esp = c.esp + 0xCu;  // 00645CDA add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 00645CDD lea ecx, [esp+0x10]
    W32(c.esp + 0x14u, c.esi);  // 00645CE1 mov [esp+0x14], esi
    W32(c.esp + 0x50u, c.edi);  // 00645CE5 mov [esp+0x50], edi
    CallAt(c, 0x0011D640, 0x00645CEE);  // 00645CE9 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 00645CEE lea ecx, [esp+0x18]
    Push(c, c.esi);  // 00645CF2 push esi
    Push(c, c.ecx);  // 00645CF3 push ecx
    CallAt(c, R32(0x922B20u), 0x00645CFA);  // 00645CF4 call [0x00922B20]
    c.edx = R32(c.eax + 0x8u);  // 00645CFA mov edx, [eax+0x08]
    c.ebp = R32(c.eax);  // 00645CFD mov ebp, [eax]
    c.ebx = R32(c.eax + 0x4u);  // 00645CFF mov ebx, [eax+0x04]
    c.eax = R32(0x921F04u);  // 00645D02 mov eax, [0x00921F04]
    c.esi = R32(c.eax + 0x7F8u);  // 00645D07 mov esi, [eax+0x7F8]
    Push(c, 0x18u);  // 00645D0D push 0x18
    W32(c.esp + 0x38u, c.edx);  // 00645D0F mov [esp+0x38], edx
    CallAt(c, R32(0x922928u), 0x00645D19);  // 00645D13 call [0x00922928]
    c.esp = c.esp + 0xCu;  // 00645D19 add esp, 0x0C
    if (c.eax != 0) {  // 00645D1E jz 0x00645D41
        c.edx = R32(c.esp + 0x2Cu);  // 00645D20 mov edx, [esp+0x2C]
        c.ecx = c.eax + 0xCu;  // 00645D24 lea ecx, [eax+0x0C]
        W32(c.eax, 0x7F49E0u);  // 00645D27 mov dword ptr [eax], 0x7F49E0
        W32(c.eax + 0x4u, 0x606710u);  // 00645D2D mov dword ptr [eax+0x04], 0x606710
        W32(c.eax + 0x8u, c.esi);  // 00645D34 mov [eax+0x08], esi
        W32(c.ecx, c.ebp);  // 00645D37 mov [ecx], ebp
        W32(c.ecx + 0x4u, c.ebx);  // 00645D39 mov [ecx+0x04], ebx
        W32(c.ecx + 0x8u, c.edx);  // 00645D3C mov [ecx+0x08], edx
        goto loc_00645D43;  // 00645D3F jmp 0x00645D43
    }
    c.eax = 0u;  // 00645D41 xor eax, eax
loc_00645D43:
    Push(c, 0x0u);  // 00645D43 push 0x00
    Push(c, c.eax);  // 00645D45 push eax
    Push(c, c.esi);  // 00645D46 push esi
    Push(c, 0x0u);  // 00645D47 push 0x00
    Push(c, 0x0u);  // 00645D49 push 0x00
    Push(c, 0x0u);  // 00645D4B push 0x00
    CallAt(c, R32(0x92216Cu), 0x00645D53);  // 00645D4D call [0x0092216C]
    c.eax = R32(0x921F04u);  // 00645D53 mov eax, [0x00921F04]
    c.esp = c.esp + 0x18u;  // 00645D58 add esp, 0x18
    if (c.eax != 0) {  // 00645D5D jz 0x00645D64
        c.ecx = c.eax + 0x4u;  // 00645D5F lea ecx, [eax+0x04]
        goto loc_00645D66;  // 00645D62 jmp 0x00645D66
    }
    c.ecx = 0u;  // 00645D64 xor ecx, ecx
loc_00645D66:
    c.eax = 0x15A0EF0u;  // 00645D66 mov eax, 0x15A0EF0
    Push(c, c.eax);  // 00645D6B push eax
    Push(c, c.ecx);  // 00645D6C push ecx
    c.ecx = R32(c.ecx);  // 00645D6D mov ecx, [ecx]
    c.eax = c.esp;  // 00645D6F mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00645D71 mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 00645D75 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00645D7C);  // 00645D77 call 0x0011E570
    c.eax = R32(0x921F04u);  // 00645D7C mov eax, [0x00921F04]
    c.esp = c.esp + 0x8u;  // 00645D81 add esp, 0x08
    if (c.eax != 0) {  // 00645D86 jz 0x00645D8D
        c.eax = c.eax + 0x4u;  // 00645D88 add eax, 0x04
        goto loc_00645D8F;  // 00645D8B jmp 0x00645D8F
    }
    c.eax = 0u;  // 00645D8D xor eax, eax
loc_00645D8F:
    c.eax = R32(c.eax);  // 00645D8F mov eax, [eax]
    Push(c, 0x1955BF52u);  // 00645D91 push 0x1955BF52
    Push(c, c.eax);  // 00645D96 push eax
    CallAt(c, R32(0x9221A4u), 0x00645D9D);  // 00645D97 call [0x009221A4]
    Push(c, 0x0u);  // 00645D9D push 0x00
    CallAt(c, 0x0011E540, 0x00645DA4);  // 00645D9F call 0x0011E540
    c.eax = R32(0x921F04u);  // 00645DA4 mov eax, [0x00921F04]
    c.esp = c.esp + 0xCu;  // 00645DA9 add esp, 0x0C
    if (c.eax != 0) {  // 00645DAE jz 0x00645DB5
        c.eax = c.eax + 0x4u;  // 00645DB0 add eax, 0x04
        goto loc_00645DB7;  // 00645DB3 jmp 0x00645DB7
    }
    c.eax = 0u;  // 00645DB5 xor eax, eax
loc_00645DB7:
    c.eax = R32(c.eax);  // 00645DB7 mov eax, [eax]
    Push(c, 0xD52CC6B7u);  // 00645DB9 push 0xD52CC6B7
    Push(c, c.eax);  // 00645DBE push eax
    CallAt(c, R32(0x9221A4u), 0x00645DC5);  // 00645DBF call [0x009221A4]
    Push(c, 0x0u);  // 00645DC5 push 0x00
    CallAt(c, 0x0011E540, 0x00645DCC);  // 00645DC7 call 0x0011E540
    c.eax = R32(0x921F04u);  // 00645DCC mov eax, [0x00921F04]
    c.esp = c.esp + 0xCu;  // 00645DD1 add esp, 0x0C
    if (c.eax != 0) {  // 00645DD6 jz 0x00645DDD
        c.eax = c.eax + 0x4u;  // 00645DD8 add eax, 0x04
        goto loc_00645DDF;  // 00645DDB jmp 0x00645DDF
    }
    c.eax = 0u;  // 00645DDD xor eax, eax
loc_00645DDF:
    c.eax = R32(c.eax);  // 00645DDF mov eax, [eax]
    Push(c, 0xD52CC6B7u);  // 00645DE1 push 0xD52CC6B7
    Push(c, c.eax);  // 00645DE6 push eax
    CallAt(c, R32(0x9221A4u), 0x00645DED);  // 00645DE7 call [0x009221A4]
    Push(c, 0x0u);  // 00645DED push 0x00
    CallAt(c, 0x0011E540, 0x00645DF4);  // 00645DEF call 0x0011E540
    c.eax = R32(0x921F04u);  // 00645DF4 mov eax, [0x00921F04]
    c.esp = c.esp + 0xCu;  // 00645DF9 add esp, 0x0C
    if (c.eax != 0) {  // 00645DFE jz 0x00645E05
        c.eax = c.eax + 0x4u;  // 00645E00 add eax, 0x04
        goto loc_00645E07;  // 00645E03 jmp 0x00645E07
    }
    c.eax = 0u;  // 00645E05 xor eax, eax
loc_00645E07:
    c.eax = R32(c.eax);  // 00645E07 mov eax, [eax]
    Push(c, 0xD52CC6B7u);  // 00645E09 push 0xD52CC6B7
    Push(c, c.eax);  // 00645E0E push eax
    CallAt(c, R32(0x9221A4u), 0x00645E15);  // 00645E0F call [0x009221A4]
    Push(c, 0x0u);  // 00645E15 push 0x00
    CallAt(c, 0x0011E540, 0x00645E1C);  // 00645E17 call 0x0011E540
    c.eax = R32(0x921F04u);  // 00645E1C mov eax, [0x00921F04]
    c.esp = c.esp + 0xCu;  // 00645E21 add esp, 0x0C
    if (c.eax != 0) {  // 00645E26 jz 0x00645E2D
        c.eax = c.eax + 0x4u;  // 00645E28 add eax, 0x04
        goto loc_00645E2F;  // 00645E2B jmp 0x00645E2F
    }
    c.eax = 0u;  // 00645E2D xor eax, eax
loc_00645E2F:
    c.eax = R32(c.eax);  // 00645E2F mov eax, [eax]
    Push(c, 0xD52CC6B7u);  // 00645E31 push 0xD52CC6B7
    Push(c, c.eax);  // 00645E36 push eax
    CallAt(c, R32(0x9221A4u), 0x00645E3D);  // 00645E37 call [0x009221A4]
    c.edx = R32(c.esp + 0x1Cu);  // 00645E3D mov edx, [esp+0x1C]
    Push(c, c.edx);  // 00645E41 push edx
    CallAt(c, R32(0x922540u), 0x00645E48);  // 00645E42 call [0x00922540]
    c.esp = c.esp + 0x8u;  // 00645E48 add esp, 0x08
    c.ecx = c.esp;  // 00645E4B mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 00645E4D mov [esp+0x18], esp
    Push(c, 0x80E70Cu);  // 00645E51 push 0x80E70C
    CallAt(c, 0x0011EB50, 0x00645E5B);  // 00645E56 call 0x0011EB50
    c.eax = c.esp + 0x18u;  // 00645E5B lea eax, [esp+0x18]
    Push(c, c.eax);  // 00645E5F push eax
    CallAt(c, 0x001AA3B0, 0x00645E65);  // 00645E60 call 0x001AA3B0
    c.ecx = R32(0x921F04u);  // 00645E65 mov ecx, [0x00921F04]
    c.ecx = R32(c.ecx + 0x7F8u);  // 00645E6B mov ecx, [ecx+0x7F8]
    Push(c, c.eax);  // 00645E71 push eax
    Push(c, c.ecx);  // 00645E72 push ecx
    CallAt(c, R32(0x922618u), 0x00645E79);  // 00645E73 call [0x00922618]
    c.eax = R32(0x921F04u);  // 00645E79 mov eax, [0x00921F04]
    c.esp = c.esp + 0x10u;  // 00645E7E add esp, 0x10
    if (c.eax != 0) {  // 00645E83 jz 0x00645E8A
        c.eax = c.eax + 0x4u;  // 00645E85 add eax, 0x04
        goto loc_00645E8C;  // 00645E88 jmp 0x00645E8C
    }
    c.eax = 0u;  // 00645E8A xor eax, eax
loc_00645E8C:
    c.esi = R32(c.eax);  // 00645E8C mov esi, [eax]
    Push(c, 0xCu);  // 00645E8E push 0x0C
    CallAt(c, R32(0x922928u), 0x00645E96);  // 00645E90 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00645E96 add esp, 0x04
    if (c.eax != 0) {  // 00645E9B jz 0x00645EAF
        W32(c.eax, 0x7F5BA0u);  // 00645E9D mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6443D0u);  // 00645EA3 mov dword ptr [eax+0x04], 0x6443D0
        W32(c.eax + 0x8u, c.esi);  // 00645EAA mov [eax+0x08], esi
        goto loc_00645EB1;  // 00645EAD jmp 0x00645EB1
    }
    c.eax = 0u;  // 00645EAF xor eax, eax
loc_00645EB1:
    Push(c, 0x0u);  // 00645EB1 push 0x00
    Push(c, c.eax);  // 00645EB3 push eax
    Push(c, c.esi);  // 00645EB4 push esi
    Push(c, 0x0u);  // 00645EB5 push 0x00
    Push(c, 0x0u);  // 00645EB7 push 0x00
    Push(c, 0x0u);  // 00645EB9 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00645EC1);  // 00645EBB call [0x0092216C]
    Push(c, 0x0u);  // 00645EC1 push 0x00
    CallAt(c, 0x0011E540, 0x00645EC8);  // 00645EC3 call 0x0011E540
    c.edx = R32(0x921F04u);  // 00645EC8 mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x880u);  // 00645ECE mov eax, [edx+0x880]
    Push(c, c.eax);  // 00645ED4 push eax
    CallAt(c, R32(0x92250Cu), 0x00645EDB);  // 00645ED5 call [0x0092250C]
    c.esp = c.esp + 0x20u;  // 00645EDB add esp, 0x20
    Push(c, 0x83AB88u);  // 00645EDE push 0x83AB88
    c.ecx = c.esp + 0x14u;  // 00645EE3 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00645EEC);  // 00645EE7 call 0x0011EB50
    LoadSS(c, 0, R32(0x8126BCu));  // 00645EEC movss xmm0, dword ptr [0x008126BC]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00645EF4 movss [esp+0x18], xmm0
    LoadSS(c, 0, R32(0x8126B8u));  // 00645EFA movss xmm0, dword ptr [0x008126B8]
    Push(c, 0x0u);  // 00645F02 push 0x00
    c.eax = c.esp + 0x1Cu;  // 00645F04 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00645F08 push eax
    c.ecx = c.esp + 0x18u;  // 00645F09 lea ecx, [esp+0x18]
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00645F0D movss [esp+0x24], xmm0
    LoadSS(c, 0, R32(0x80E7E0u));  // 00645F13 movss xmm0, dword ptr [0x0080E7E0]
    Push(c, c.ecx);  // 00645F1B push ecx
    W32(c.esp + 0x5Cu, 0x2u);  // 00645F1C mov dword ptr [esp+0x5C], 0x02
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00645F24 movss [esp+0x2C], xmm0
    CallAt(c, R32(0x9222F0u), 0x00645F30);  // 00645F2A call [0x009222F0]
    c.esp = c.esp + 0xCu;  // 00645F30 add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 00645F33 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 00645F37 mov esi, eax
    W32(c.esp + 0x50u, c.edi);  // 00645F39 mov [esp+0x50], edi
    CallAt(c, 0x0011D640, 0x00645F42);  // 00645F3D call 0x0011D640
    c.eax = R32(0x921F04u);  // 00645F42 mov eax, [0x00921F04]
    c.ecx = R32(c.eax + 0x7F8u);  // 00645F47 mov ecx, [eax+0x7F8]
    c.eax = R32(c.eax + 0x880u);  // 00645F4D mov eax, [eax+0x880]
    Push(c, c.ecx);  // 00645F53 push ecx
    Push(c, c.eax);  // 00645F54 push eax
    CallAt(c, R32(0x92268Cu), 0x00645F5B);  // 00645F55 call [0x0092268C]
    c.edx = c.esp + 0x38u;  // 00645F5B lea edx, [esp+0x38]
    Push(c, c.esi);  // 00645F5F push esi
    Push(c, c.edx);  // 00645F60 push edx
    CallAt(c, R32(0x922BA0u), 0x00645F67);  // 00645F61 call [0x00922BA0]
    c.ecx = R32(c.eax);  // 00645F67 mov ecx, [eax]
    W32(c.esp + 0x28u, c.ecx);  // 00645F69 mov [esp+0x28], ecx
    c.edx = R32(c.eax + 0x4u);  // 00645F6D mov edx, [eax+0x04]
    W32(c.esp + 0x2Cu, c.edx);  // 00645F70 mov [esp+0x2C], edx
    c.eax = R32(c.eax + 0x8u);  // 00645F74 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x4Cu;  // 00645F77 lea ecx, [esp+0x4C]
    Push(c, c.esi);  // 00645F7B push esi
    Push(c, c.ecx);  // 00645F7C push ecx
    W32(c.esp + 0x38u, c.eax);  // 00645F7D mov [esp+0x38], eax
    CallAt(c, R32(0x922B20u), 0x00645F87);  // 00645F81 call [0x00922B20]
    c.edx = R32(c.eax);  // 00645F87 mov edx, [eax]
    W32(c.esp + 0x3Cu, c.edx);  // 00645F89 mov [esp+0x3C], edx
    c.ecx = R32(c.eax + 0x4u);  // 00645F8D mov ecx, [eax+0x04]
    W32(c.esp + 0x40u, c.ecx);  // 00645F90 mov [esp+0x40], ecx
    c.edx = R32(c.eax + 0x8u);  // 00645F94 mov edx, [eax+0x08]
    c.eax = R32(0x921F04u);  // 00645F97 mov eax, [0x00921F04]
    Push(c, 0x1u);  // 00645F9C push 0x01
    W32(c.esp + 0x48u, c.edx);  // 00645F9E mov [esp+0x48], edx
    c.eax = R32(c.eax + 0x880u);  // 00645FA2 mov eax, [eax+0x880]
    c.ecx = c.esp + 0x34u;  // 00645FA8 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 00645FAC push ecx
    c.edx = c.esp + 0x44u;  // 00645FAD lea edx, [esp+0x44]
    Push(c, c.edx);  // 00645FB1 push edx
    Push(c, c.eax);  // 00645FB2 push eax
    CallAt(c, R32(0x9226F8u), 0x00645FB9);  // 00645FB3 call [0x009226F8]
    Push(c, c.esi);  // 00645FB9 push esi
    CallAt(c, R32(0x922540u), 0x00645FC0);  // 00645FBA call [0x00922540]
    Push(c, 0x0u);  // 00645FC0 push 0x00
    CallAt(c, 0x0011E540, 0x00645FC7);  // 00645FC2 call 0x0011E540
    c.eax = R32(0x921F04u);  // 00645FC7 mov eax, [0x00921F04]
    c.eax = R32(c.eax + 0x854u);  // 00645FCC mov eax, [eax+0x854]
    Push(c, c.eax);  // 00645FD2 push eax
    CallAt(c, R32(0x92250Cu), 0x00645FD9);  // 00645FD3 call [0x0092250C]
    c.esp = c.esp + 0x34u;  // 00645FD9 add esp, 0x34
    Push(c, 0x83AB88u);  // 00645FDC push 0x83AB88
    c.ecx = c.esp + 0x14u;  // 00645FE1 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00645FEA);  // 00645FE5 call 0x0011EB50
    LoadSS(c, 0, R32(0x8126B4u));  // 00645FEA movss xmm0, dword ptr [0x008126B4]
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00645FF2 movss [esp+0x24], xmm0
    LoadSS(c, 0, R32(0x8126B0u));  // 00645FF8 movss xmm0, dword ptr [0x008126B0]
    Push(c, 0x0u);  // 00646000 push 0x00
    c.ecx = c.esp + 0x28u;  // 00646002 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 00646006 push ecx
    c.edx = c.esp + 0x18u;  // 00646007 lea edx, [esp+0x18]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0064600B movss [esp+0x30], xmm0
    LoadSS(c, 0, R32(0x80CF48u));  // 00646011 movss xmm0, dword ptr [0x0080CF48]
    Push(c, c.edx);  // 00646019 push edx
    W32(c.esp + 0x5Cu, 0x3u);  // 0064601A mov dword ptr [esp+0x5C], 0x03
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00646022 movss [esp+0x38], xmm0
    CallAt(c, R32(0x9222F0u), 0x0064602E);  // 00646028 call [0x009222F0]
    c.esp = c.esp + 0xCu;  // 0064602E add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 00646031 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 00646035 mov esi, eax
    W32(c.esp + 0x50u, c.edi);  // 00646037 mov [esp+0x50], edi
    CallAt(c, 0x0011D640, 0x00646040);  // 0064603B call 0x0011D640
    c.eax = R32(0x921F04u);  // 00646040 mov eax, [0x00921F04]
    c.ecx = R32(c.eax + 0x7F8u);  // 00646045 mov ecx, [eax+0x7F8]
    c.eax = R32(c.eax + 0x854u);  // 0064604B mov eax, [eax+0x854]
    Push(c, c.ecx);  // 00646051 push ecx
    Push(c, c.eax);  // 00646052 push eax
    CallAt(c, R32(0x92268Cu), 0x00646059);  // 00646053 call [0x0092268C]
    c.eax = c.esp + 0x44u;  // 00646059 lea eax, [esp+0x44]
    Push(c, c.esi);  // 0064605D push esi
    Push(c, c.eax);  // 0064605E push eax
    CallAt(c, R32(0x922BA0u), 0x00646065);  // 0064605F call [0x00922BA0]
    c.ecx = R32(c.eax);  // 00646065 mov ecx, [eax]
    W32(c.esp + 0x34u, c.ecx);  // 00646067 mov [esp+0x34], ecx
    c.edx = R32(c.eax + 0x4u);  // 0064606B mov edx, [eax+0x04]
    W32(c.esp + 0x38u, c.edx);  // 0064606E mov [esp+0x38], edx
    c.eax = R32(c.eax + 0x8u);  // 00646072 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x40u;  // 00646075 lea ecx, [esp+0x40]
    Push(c, c.esi);  // 00646079 push esi
    Push(c, c.ecx);  // 0064607A push ecx
    W32(c.esp + 0x44u, c.eax);  // 0064607B mov [esp+0x44], eax
    CallAt(c, R32(0x922B20u), 0x00646085);  // 0064607F call [0x00922B20]
    c.edx = R32(c.eax);  // 00646085 mov edx, [eax]
    W32(c.esp + 0x30u, c.edx);  // 00646087 mov [esp+0x30], edx
    c.ecx = R32(c.eax + 0x4u);  // 0064608B mov ecx, [eax+0x04]
    W32(c.esp + 0x34u, c.ecx);  // 0064608E mov [esp+0x34], ecx
    c.edx = R32(c.eax + 0x8u);  // 00646092 mov edx, [eax+0x08]
    c.eax = R32(0x921F04u);  // 00646095 mov eax, [0x00921F04]
    Push(c, 0x1u);  // 0064609A push 0x01
    W32(c.esp + 0x3Cu, c.edx);  // 0064609C mov [esp+0x3C], edx
    c.eax = R32(c.eax + 0x854u);  // 006460A0 mov eax, [eax+0x854]
    c.ecx = c.esp + 0x40u;  // 006460A6 lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 006460AA push ecx
    c.edx = c.esp + 0x38u;  // 006460AB lea edx, [esp+0x38]
    Push(c, c.edx);  // 006460AF push edx
    Push(c, c.eax);  // 006460B0 push eax
    CallAt(c, R32(0x9226F8u), 0x006460B7);  // 006460B1 call [0x009226F8]
    Push(c, c.esi);  // 006460B7 push esi
    CallAt(c, R32(0x922540u), 0x006460BE);  // 006460B8 call [0x00922540]
    Push(c, 0x0u);  // 006460BE push 0x00
    CallAt(c, 0x0011E540, 0x006460C5);  // 006460C0 call 0x0011E540
    c.eax = R32(0x921F04u);  // 006460C5 mov eax, [0x00921F04]
    c.eax = R32(c.eax + 0x960u);  // 006460CA mov eax, [eax+0x960]
    Push(c, c.eax);  // 006460D0 push eax
    CallAt(c, R32(0x92250Cu), 0x006460D7);  // 006460D1 call [0x0092250C]
    c.esp = c.esp + 0x34u;  // 006460D7 add esp, 0x34
    Push(c, 0x83AB88u);  // 006460DA push 0x83AB88
    c.ecx = c.esp + 0x14u;  // 006460DF lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006460E8);  // 006460E3 call 0x0011EB50
    LoadSS(c, 0, R32(0x8126ACu));  // 006460E8 movss xmm0, dword ptr [0x008126AC]
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 006460F0 movss [esp+0x24], xmm0
    LoadSS(c, 0, R32(0x8126A8u));  // 006460F6 movss xmm0, dword ptr [0x008126A8]
    Push(c, 0x0u);  // 006460FE push 0x00
    c.ecx = c.esp + 0x28u;  // 00646100 lea ecx, [esp+0x28]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00646104 movss [esp+0x2C], xmm0
    LoadSS(c, 0, R32(0x80E7E0u));  // 0064610A movss xmm0, dword ptr [0x0080E7E0]
    Push(c, c.ecx);  // 00646112 push ecx
    c.edx = c.esp + 0x18u;  // 00646113 lea edx, [esp+0x18]
    W32(c.esp + 0x58u, 0x4u);  // 00646117 mov dword ptr [esp+0x58], 0x04
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0064611F movss [esp+0x34], xmm0
    Push(c, c.edx);  // 00646125 push edx
    CallAt(c, R32(0x9222F0u), 0x0064612C);  // 00646126 call [0x009222F0]
    c.esp = c.esp + 0xCu;  // 0064612C add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 0064612F lea ecx, [esp+0x10]
    c.esi = c.eax;  // 00646133 mov esi, eax
    W32(c.esp + 0x50u, c.edi);  // 00646135 mov [esp+0x50], edi
    CallAt(c, 0x0011D640, 0x0064613E);  // 00646139 call 0x0011D640
    c.eax = R32(0x921F04u);  // 0064613E mov eax, [0x00921F04]
    c.ecx = R32(c.eax + 0x7F8u);  // 00646143 mov ecx, [eax+0x7F8]
    c.eax = R32(c.eax + 0x960u);  // 00646149 mov eax, [eax+0x960]
    Push(c, c.ecx);  // 0064614F push ecx
    Push(c, c.eax);  // 00646150 push eax
    CallAt(c, R32(0x92268Cu), 0x00646157);  // 00646151 call [0x0092268C]
    c.eax = c.esp + 0x44u;  // 00646157 lea eax, [esp+0x44]
    Push(c, c.esi);  // 0064615B push esi
    Push(c, c.eax);  // 0064615C push eax
    CallAt(c, R32(0x922BA0u), 0x00646163);  // 0064615D call [0x00922BA0]
    c.ecx = R32(c.eax);  // 00646163 mov ecx, [eax]
    W32(c.esp + 0x34u, c.ecx);  // 00646165 mov [esp+0x34], ecx
    c.edx = R32(c.eax + 0x4u);  // 00646169 mov edx, [eax+0x04]
    W32(c.esp + 0x38u, c.edx);  // 0064616C mov [esp+0x38], edx
    c.eax = R32(c.eax + 0x8u);  // 00646170 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x40u;  // 00646173 lea ecx, [esp+0x40]
    Push(c, c.esi);  // 00646177 push esi
    Push(c, c.ecx);  // 00646178 push ecx
    W32(c.esp + 0x44u, c.eax);  // 00646179 mov [esp+0x44], eax
    CallAt(c, R32(0x922B20u), 0x00646183);  // 0064617D call [0x00922B20]
    c.edx = R32(c.eax);  // 00646183 mov edx, [eax]
    W32(c.esp + 0x30u, c.edx);  // 00646185 mov [esp+0x30], edx
    c.ecx = R32(c.eax + 0x4u);  // 00646189 mov ecx, [eax+0x04]
    W32(c.esp + 0x34u, c.ecx);  // 0064618C mov [esp+0x34], ecx
    c.edx = R32(c.eax + 0x8u);  // 00646190 mov edx, [eax+0x08]
    c.eax = R32(0x921F04u);  // 00646193 mov eax, [0x00921F04]
    Push(c, 0x1u);  // 00646198 push 0x01
    W32(c.esp + 0x3Cu, c.edx);  // 0064619A mov [esp+0x3C], edx
    c.eax = R32(c.eax + 0x960u);  // 0064619E mov eax, [eax+0x960]
    c.ecx = c.esp + 0x40u;  // 006461A4 lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 006461A8 push ecx
    c.edx = c.esp + 0x38u;  // 006461A9 lea edx, [esp+0x38]
    Push(c, c.edx);  // 006461AD push edx
    Push(c, c.eax);  // 006461AE push eax
    CallAt(c, R32(0x9226F8u), 0x006461B5);  // 006461AF call [0x009226F8]
    Push(c, c.esi);  // 006461B5 push esi
    CallAt(c, R32(0x922540u), 0x006461BC);  // 006461B6 call [0x00922540]
    Push(c, 0x0u);  // 006461BC push 0x00
    CallAt(c, 0x0011E540, 0x006461C3);  // 006461BE call 0x0011E540
    c.eax = R32(0x921F04u);  // 006461C3 mov eax, [0x00921F04]
    c.eax = R32(c.eax + 0x8B8u);  // 006461C8 mov eax, [eax+0x8B8]
    Push(c, c.eax);  // 006461CE push eax
    CallAt(c, R32(0x92250Cu), 0x006461D5);  // 006461CF call [0x0092250C]
    c.esp = c.esp + 0x34u;  // 006461D5 add esp, 0x34
    Push(c, 0x83AB88u);  // 006461D8 push 0x83AB88
    c.ecx = c.esp + 0x14u;  // 006461DD lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006461E6);  // 006461E1 call 0x0011EB50
    LoadSS(c, 0, R32(0x8126A4u));  // 006461E6 movss xmm0, dword ptr [0x008126A4]
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 006461EE movss [esp+0x24], xmm0
    LoadSS(c, 0, R32(0x8126A0u));  // 006461F4 movss xmm0, dword ptr [0x008126A0]
    Push(c, 0x0u);  // 006461FC push 0x00
    c.ecx = c.esp + 0x28u;  // 006461FE lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 00646202 push ecx
    c.edx = c.esp + 0x18u;  // 00646203 lea edx, [esp+0x18]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00646207 movss [esp+0x30], xmm0
    LoadSS(c, 0, R32(0x81269Cu));  // 0064620D movss xmm0, dword ptr [0x0081269C]
    Push(c, c.edx);  // 00646215 push edx
    W32(c.esp + 0x5Cu, 0x5u);  // 00646216 mov dword ptr [esp+0x5C], 0x05
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0064621E movss [esp+0x38], xmm0
    CallAt(c, R32(0x9222F0u), 0x0064622A);  // 00646224 call [0x009222F0]
    c.esp = c.esp + 0xCu;  // 0064622A add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 0064622D lea ecx, [esp+0x10]
    c.esi = c.eax;  // 00646231 mov esi, eax
    W32(c.esp + 0x50u, c.edi);  // 00646233 mov [esp+0x50], edi
    CallAt(c, 0x0011D640, 0x0064623C);  // 00646237 call 0x0011D640
    c.eax = R32(0x921F04u);  // 0064623C mov eax, [0x00921F04]
    c.ecx = R32(c.eax + 0x7F8u);  // 00646241 mov ecx, [eax+0x7F8]
    c.edx = R32(c.eax + 0x8B8u);  // 00646247 mov edx, [eax+0x8B8]
    Push(c, c.ecx);  // 0064624D push ecx
    Push(c, c.edx);  // 0064624E push edx
    CallAt(c, R32(0x92268Cu), 0x00646255);  // 0064624F call [0x0092268C]
    Push(c, c.esi);  // 00646255 push esi
    c.eax = c.esp + 0x48u;  // 00646256 lea eax, [esp+0x48]
    Push(c, c.eax);  // 0064625A push eax
    CallAt(c, R32(0x922BA0u), 0x00646261);  // 0064625B call [0x00922BA0]
    c.ecx = R32(c.eax);  // 00646261 mov ecx, [eax]
    W32(c.esp + 0x34u, c.ecx);  // 00646263 mov [esp+0x34], ecx
    c.edx = R32(c.eax + 0x4u);  // 00646267 mov edx, [eax+0x04]
    W32(c.esp + 0x38u, c.edx);  // 0064626A mov [esp+0x38], edx
    c.eax = R32(c.eax + 0x8u);  // 0064626E mov eax, [eax+0x08]
    c.ecx = c.esp + 0x40u;  // 00646271 lea ecx, [esp+0x40]
    Push(c, c.esi);  // 00646275 push esi
    Push(c, c.ecx);  // 00646276 push ecx
    W32(c.esp + 0x44u, c.eax);  // 00646277 mov [esp+0x44], eax
    CallAt(c, R32(0x922B20u), 0x00646281);  // 0064627B call [0x00922B20]
    c.edx = R32(c.eax);  // 00646281 mov edx, [eax]
    W32(c.esp + 0x30u, c.edx);  // 00646283 mov [esp+0x30], edx
    c.ecx = R32(c.eax + 0x4u);  // 00646287 mov ecx, [eax+0x04]
    W32(c.esp + 0x34u, c.ecx);  // 0064628A mov [esp+0x34], ecx
    c.edx = R32(c.eax + 0x8u);  // 0064628E mov edx, [eax+0x08]
    Push(c, 0x1u);  // 00646291 push 0x01
    W32(c.esp + 0x3Cu, c.edx);  // 00646293 mov [esp+0x3C], edx
    c.edx = R32(0x921F04u);  // 00646297 mov edx, [0x00921F04]
    c.eax = c.esp + 0x40u;  // 0064629D lea eax, [esp+0x40]
    Push(c, c.eax);  // 006462A1 push eax
    c.eax = R32(c.edx + 0x8B8u);  // 006462A2 mov eax, [edx+0x8B8]
    c.ecx = c.esp + 0x38u;  // 006462A8 lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 006462AC push ecx
    Push(c, c.eax);  // 006462AD push eax
    CallAt(c, R32(0x9226F8u), 0x006462B4);  // 006462AE call [0x009226F8]
    Push(c, c.esi);  // 006462B4 push esi
    CallAt(c, R32(0x922540u), 0x006462BB);  // 006462B5 call [0x00922540]
    c.eax = R32(0x922EC0u);  // 006462BB mov eax, [0x00922EC0]
    c.ecx = R32(0x921F04u);  // 006462C0 mov ecx, [0x00921F04]
    LoadSS(c, 0, R32(0x922EACu));  // 006462C6 movss xmm0, dword ptr [0x00922EAC]
    c.esi = R32(c.ecx + 0x8B8u);  // 006462CE mov esi, [ecx+0x8B8]
    Push(c, 0x1Cu);  // 006462D4 push 0x1C
    c.edi = c.eax;  // 006462D6 mov edi, eax
    c.ebp = c.eax;  // 006462D8 mov ebp, eax
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 006462DA movss [esp+0x44], xmm0
    c.ebx = c.eax;  // 006462E0 mov ebx, eax
    CallAt(c, R32(0x922928u), 0x006462E8);  // 006462E2 call [0x00922928]
    c.esp = c.esp + 0x30u;  // 006462E8 add esp, 0x30
    if (c.eax != 0) {  // 006462ED jz 0x00646311
        c.edx = R32(c.esp + 0x14u);  // 006462EF mov edx, [esp+0x14]
        W32(c.eax, 0x7F49F8u);  // 006462F3 mov dword ptr [eax], 0x7F49F8
        W32(c.eax + 0x4u, 0x19BBF0u);  // 006462F9 mov dword ptr [eax+0x04], 0x19BBF0
        W32(c.eax + 0x8u, c.esi);  // 00646300 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ebx);  // 00646303 mov [eax+0x0C], ebx
        W32(c.eax + 0x10u, c.edx);  // 00646306 mov [eax+0x10], edx
        W32(c.eax + 0x14u, c.ebp);  // 00646309 mov [eax+0x14], ebp
        W32(c.eax + 0x18u, c.edi);  // 0064630C mov [eax+0x18], edi
        goto loc_00646313;  // 0064630F jmp 0x00646313
    }
    c.eax = 0u;  // 00646311 xor eax, eax
loc_00646313:
    Push(c, 0x0u);  // 00646313 push 0x00
    Push(c, c.eax);  // 00646315 push eax
    Push(c, c.esi);  // 00646316 push esi
    Push(c, 0x0u);  // 00646317 push 0x00
    Push(c, 0x0u);  // 00646319 push 0x00
    Push(c, 0x0u);  // 0064631B push 0x00
    CallAt(c, R32(0x92216Cu), 0x00646323);  // 0064631D call [0x0092216C]
    c.eax = R32(0x921F04u);  // 00646323 mov eax, [0x00921F04]
    c.ecx = R32(c.esp + 0x60u);  // 00646328 mov ecx, [esp+0x60]
    c.esp = c.esp + 0x18u;  // 0064632C add esp, 0x18
    c.edi = Pop(c);  // 0064632F pop edi
    c.esi = Pop(c);  // 00646330 pop esi
    c.ebp = Pop(c);  // 00646331 pop ebp
    W8(c.eax + 0x260u, uint8_t(0x0u));  // 00646332 mov byte ptr [eax+0x260], 0x00
    W32(c.fs_base, c.ecx);  // 00646339 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00646340 pop ebx
    c.esp = c.esp + 0x44u;  // 00646341 add esp, 0x44
    return Ret(c);  // 00646344 ret
}

// BroLvl_pianlupo_SkipToZone11 (00646B10): calls BroScr_MusicStopThenPlay, the script interface's GScr_SetCvar ("r_zfar"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_Spawn ("script_origin"), the script interface's ScrEnt_GetOrigin, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_WaitTill, the script interface's GScr_FindZone ("piano_lupo_zone11"), Scr_WaitOnObject, the script interface's GScr_Delete, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, BroScr_GetFriendlyChainNode, the script interface's GScr_SetGoalNode, Scr_Wait, the script interface's GScr_Unlink, the script interface's GScr_Spawn ("script_origin"), the script interface's GScr_SetGoalEntity, the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_GetOrigin, the script interface's GScr_ActorTryTeleport, the script interface's GScr_Delete, the script interface's GScr_Unlink, the script interface's GScr_Spawn ("script_origin"), the script interface's GScr_SetGoalEntity, the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_GetOrigin, the script interface's GScr_ActorTryTeleport, the script interface's GScr_Delete, the script interface's GScr_Unlink, the script interface's GScr_Spawn ("script_origin"), the script interface's GScr_SetGoalEntity, the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_GetOrigin, the script interface's GScr_ActorTryTeleport, the script interface's GScr_Delete, the script interface's GScr_Unlink, the script interface's GScr_Spawn ("script_origin"), the script interface's GScr_SetGoalEntity, the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_GetOrigin, the script interface's GScr_ActorTryTeleport, the script interface's GScr_Delete; threads of BroScr_LetterboxFadeOn; in an SEH frame, its script strings released
void BroLvl_pianlupo_SkipToZone11(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00646B10 push 0xFFFFFFFF
    Push(c, 0x357517u);  // 00646B12 push 0x357517
    c.eax = R32(c.fs_base);  // 00646B17 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00646B1D push eax
    W32(c.fs_base, c.esp);  // 00646B1E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x64u;  // 00646B25 sub esp, 0x64
    Push(c, c.ebx);  // 00646B28 push ebx
    Push(c, c.ebp);  // 00646B29 push ebp
    Push(c, c.esi);  // 00646B2A push esi
    Push(c, c.edi);  // 00646B2B push edi
    Push(c, 0x80DE50u);  // 00646B2C push 0x80DE50
    c.ecx = c.esp + 0x14u;  // 00646B31 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00646B3A);  // 00646B35 call 0x0011EB50
    c.eax = c.esp + 0x10u;  // 00646B3A lea eax, [esp+0x10]
    Push(c, c.eax);  // 00646B3E push eax
    W32(c.esp + 0x80u, 0x0u);  // 00646B3F mov dword ptr [esp+0x80], 0x00
    CallAt(c, 0x00182650, 0x00646B4F);  // 00646B4A call 0x00182650
    c.edi = c.edi | 0xFFFFFFFFu;  // 00646B4F or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x4u;  // 00646B52 add esp, 0x04
    c.ecx = c.esp + 0x10u;  // 00646B55 lea ecx, [esp+0x10]
    W32(c.esp + 0x7Cu, c.edi);  // 00646B59 mov [esp+0x7C], edi
    CallAt(c, 0x0011D640, 0x00646B62);  // 00646B5D call 0x0011D640
    Push(c, 0x83C354u);  // 00646B62 push 0x83C354
    Push(c, 0x83C34Cu);  // 00646B67 push 0x83C34C
    CallAt(c, R32(0x9222E4u), 0x00646B72);  // 00646B6C call [0x009222E4]
    c.eax = R32(0x921F04u);  // 00646B72 mov eax, [0x00921F04]
    c.esp = c.esp + 0x8u;  // 00646B77 add esp, 0x08
    if (c.eax != 0) {  // 00646B7C jz 0x00646B83
        c.eax = c.eax + 0x4u;  // 00646B7E add eax, 0x04
        goto loc_00646B85;  // 00646B81 jmp 0x00646B85
    }
    c.eax = 0u;  // 00646B83 xor eax, eax
loc_00646B85:
    LoadSS(c, 0, R32(0x83EB20u));  // 00646B85 movss xmm0, dword ptr [0x0083EB20]
    c.esi = R32(c.eax);  // 00646B8D mov esi, [eax]
    Push(c, 0x14u);  // 00646B8F push 0x14
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00646B91 movss [esp+0x14], xmm0
    CallAt(c, R32(0x922928u), 0x00646B9D);  // 00646B97 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00646B9D add esp, 0x04
    if (c.eax != 0) {  // 00646BA2 jz 0x00646BC1
        c.ecx = R32(c.esp + 0x10u);  // 00646BA4 mov ecx, [esp+0x10]
        W32(c.eax, 0x7F4BE4u);  // 00646BA8 mov dword ptr [eax], 0x7F4BE4
        W32(c.eax + 0x4u, 0x148CE0u);  // 00646BAE mov dword ptr [eax+0x04], 0x148CE0
        W32(c.eax + 0x8u, c.esi);  // 00646BB5 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ecx);  // 00646BB8 mov [eax+0x0C], ecx
        W8(c.eax + 0x10u, uint8_t(0x0u));  // 00646BBB mov byte ptr [eax+0x10], 0x00
        goto loc_00646BC3;  // 00646BBF jmp 0x00646BC3
    }
    c.eax = 0u;  // 00646BC1 xor eax, eax
loc_00646BC3:
    Push(c, 0x0u);  // 00646BC3 push 0x00
    Push(c, c.eax);  // 00646BC5 push eax
    Push(c, c.esi);  // 00646BC6 push esi
    Push(c, 0x0u);  // 00646BC7 push 0x00
    Push(c, 0x0u);  // 00646BC9 push 0x00
    Push(c, 0x0u);  // 00646BCB push 0x00
    CallAt(c, R32(0x92216Cu), 0x00646BD3);  // 00646BCD call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00646BD3 add esp, 0x18
    Push(c, 0x83AB88u);  // 00646BD6 push 0x83AB88
    c.ecx = c.esp + 0x14u;  // 00646BDB lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00646BE4);  // 00646BDF call 0x0011EB50
    LoadSS(c, 0, R32(0x812780u));  // 00646BE4 movss xmm0, dword ptr [0x00812780]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00646BEC movss [esp+0x14], xmm0
    LoadSS(c, 0, R32(0x81277Cu));  // 00646BF2 movss xmm0, dword ptr [0x0081277C]
    Push(c, 0x0u);  // 00646BFA push 0x00
    c.edx = c.esp + 0x18u;  // 00646BFC lea edx, [esp+0x18]
    Push(c, c.edx);  // 00646C00 push edx
    c.eax = c.esp + 0x18u;  // 00646C01 lea eax, [esp+0x18]
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00646C05 movss [esp+0x20], xmm0
    LoadSS(c, 0, R32(0x812778u));  // 00646C0B movss xmm0, dword ptr [0x00812778]
    Push(c, c.eax);  // 00646C13 push eax
    W32(c.esp + 0x88u, 0x1u);  // 00646C14 mov dword ptr [esp+0x88], 0x01
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00646C1F movss [esp+0x28], xmm0
    CallAt(c, R32(0x9222F0u), 0x00646C2B);  // 00646C25 call [0x009222F0]
    c.esp = c.esp + 0xCu;  // 00646C2B add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 00646C2E lea ecx, [esp+0x10]
    c.esi = c.eax;  // 00646C32 mov esi, eax
    W32(c.esp + 0x7Cu, c.edi);  // 00646C34 mov [esp+0x7C], edi
    CallAt(c, 0x0011D640, 0x00646C3D);  // 00646C38 call 0x0011D640
    c.ecx = c.esp + 0x20u;  // 00646C3D lea ecx, [esp+0x20]
    Push(c, c.esi);  // 00646C41 push esi
    Push(c, c.ecx);  // 00646C42 push ecx
    CallAt(c, R32(0x922B20u), 0x00646C49);  // 00646C43 call [0x00922B20]
    c.edx = R32(c.eax + 0x4u);  // 00646C49 mov edx, [eax+0x04]
    c.ebx = R32(c.eax);  // 00646C4C mov ebx, [eax]
    c.eax = R32(c.eax + 0x8u);  // 00646C4E mov eax, [eax+0x08]
    c.ecx = R32(0x921F04u);  // 00646C51 mov ecx, [0x00921F04]
    c.ebp = R32(c.ecx + 0x7F8u);  // 00646C57 mov ebp, [ecx+0x7F8]
    Push(c, 0x18u);  // 00646C5D push 0x18
    W32(c.esp + 0x24u, c.edx);  // 00646C5F mov [esp+0x24], edx
    W32(c.esp + 0x28u, c.eax);  // 00646C63 mov [esp+0x28], eax
    CallAt(c, R32(0x922928u), 0x00646C6D);  // 00646C67 call [0x00922928]
    c.esp = c.esp + 0xCu;  // 00646C6D add esp, 0x0C
    if (c.eax != 0) {  // 00646C72 jz 0x00646C99
        c.ecx = R32(c.esp + 0x18u);  // 00646C74 mov ecx, [esp+0x18]
        c.edx = c.eax + 0xCu;  // 00646C78 lea edx, [eax+0x0C]
        W32(c.eax, 0x7F49E0u);  // 00646C7B mov dword ptr [eax], 0x7F49E0
        W32(c.eax + 0x4u, 0x606710u);  // 00646C81 mov dword ptr [eax+0x04], 0x606710
        W32(c.eax + 0x8u, c.ebp);  // 00646C88 mov [eax+0x08], ebp
        W32(c.edx, c.ebx);  // 00646C8B mov [edx], ebx
        W32(c.edx + 0x4u, c.ecx);  // 00646C8D mov [edx+0x04], ecx
        c.ecx = R32(c.esp + 0x1Cu);  // 00646C90 mov ecx, [esp+0x1C]
        W32(c.edx + 0x8u, c.ecx);  // 00646C94 mov [edx+0x08], ecx
        goto loc_00646C9B;  // 00646C97 jmp 0x00646C9B
    }
    c.eax = 0u;  // 00646C99 xor eax, eax
loc_00646C9B:
    Push(c, 0x0u);  // 00646C9B push 0x00
    Push(c, c.eax);  // 00646C9D push eax
    Push(c, c.ebp);  // 00646C9E push ebp
    Push(c, 0x0u);  // 00646C9F push 0x00
    Push(c, 0x0u);  // 00646CA1 push 0x00
    Push(c, 0x0u);  // 00646CA3 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00646CAB);  // 00646CA5 call [0x0092216C]
    c.eax = R32(0x921F04u);  // 00646CAB mov eax, [0x00921F04]
    c.esp = c.esp + 0x18u;  // 00646CB0 add esp, 0x18
    if (c.eax != 0) {  // 00646CB5 jz 0x00646CBC
        c.ecx = c.eax + 0x4u;  // 00646CB7 lea ecx, [eax+0x04]
        goto loc_00646CBE;  // 00646CBA jmp 0x00646CBE
    }
    c.ecx = 0u;  // 00646CBC xor ecx, ecx
loc_00646CBE:
    c.edx = R32(c.ecx);  // 00646CBE mov edx, [ecx]
    c.eax = 0x15A0EF0u;  // 00646CC0 mov eax, 0x15A0EF0
    Push(c, c.eax);  // 00646CC5 push eax
    Push(c, c.ecx);  // 00646CC6 push ecx
    c.eax = c.esp;  // 00646CC7 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00646CC9 mov [esp+0x18], esp
    W32(c.eax, c.edx);  // 00646CCD mov [eax], edx
    CallAt(c, 0x0011E570, 0x00646CD4);  // 00646CCF call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00646CD4 add esp, 0x08
    Push(c, 0x812764u);  // 00646CD7 push 0x812764
    c.ecx = c.esp + 0x14u;  // 00646CDC lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00646CE5);  // 00646CE0 call 0x0011EB50
    c.eax = c.esp + 0x10u;  // 00646CE5 lea eax, [esp+0x10]
    Push(c, c.eax);  // 00646CE9 push eax
    W32(c.esp + 0x80u, 0x2u);  // 00646CEA mov dword ptr [esp+0x80], 0x02
    CallAt(c, R32(0x922494u), 0x00646CFB);  // 00646CF5 call [0x00922494]
    Push(c, c.eax);  // 00646CFB push eax
    CallAt(c, 0x0011E780, 0x00646D01);  // 00646CFC call 0x0011E780
    c.esp = c.esp + 0x8u;  // 00646D01 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 00646D04 lea ecx, [esp+0x10]
    W32(c.esp + 0x7Cu, c.edi);  // 00646D08 mov [esp+0x7C], edi
    CallAt(c, 0x0011D640, 0x00646D11);  // 00646D0C call 0x0011D640
    Push(c, c.esi);  // 00646D11 push esi
    CallAt(c, R32(0x922540u), 0x00646D18);  // 00646D12 call [0x00922540]
    c.eax = R32(0x921F04u);  // 00646D18 mov eax, [0x00921F04]
    c.esp = c.esp + 0x4u;  // 00646D1D add esp, 0x04
    if (c.eax != 0) {  // 00646D22 jz 0x00646D29
        c.eax = c.eax + 0x4u;  // 00646D24 add eax, 0x04
        goto loc_00646D2B;  // 00646D27 jmp 0x00646D2B
    }
    c.eax = 0u;  // 00646D29 xor eax, eax
loc_00646D2B:
    c.esi = R32(c.eax);  // 00646D2B mov esi, [eax]
    Push(c, 0xCu);  // 00646D2D push 0x0C
    CallAt(c, R32(0x922928u), 0x00646D35);  // 00646D2F call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00646D35 add esp, 0x04
    if (c.eax != 0) {  // 00646D3A jz 0x00646D4E
        W32(c.eax, 0x7F5BA0u);  // 00646D3C mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x643240u);  // 00646D42 mov dword ptr [eax+0x04], 0x643240
        W32(c.eax + 0x8u, c.esi);  // 00646D49 mov [eax+0x08], esi
        goto loc_00646D50;  // 00646D4C jmp 0x00646D50
    }
    c.eax = 0u;  // 00646D4E xor eax, eax
loc_00646D50:
    Push(c, 0x0u);  // 00646D50 push 0x00
    Push(c, c.eax);  // 00646D52 push eax
    Push(c, c.esi);  // 00646D53 push esi
    Push(c, 0x0u);  // 00646D54 push 0x00
    Push(c, 0x0u);  // 00646D56 push 0x00
    Push(c, 0x0u);  // 00646D58 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00646D60);  // 00646D5A call [0x0092216C]
    c.eax = R32(0x921F04u);  // 00646D60 mov eax, [0x00921F04]
    c.esp = c.esp + 0x18u;  // 00646D65 add esp, 0x18
    if (c.eax != 0) {  // 00646D6A jz 0x00646D71
        c.eax = c.eax + 0x4u;  // 00646D6C add eax, 0x04
        goto loc_00646D73;  // 00646D6F jmp 0x00646D73
    }
    c.eax = 0u;  // 00646D71 xor eax, eax
loc_00646D73:
    c.esi = R32(c.eax);  // 00646D73 mov esi, [eax]
    Push(c, 0xCu);  // 00646D75 push 0x0C
    CallAt(c, R32(0x922928u), 0x00646D7D);  // 00646D77 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00646D7D add esp, 0x04
    if (c.eax != 0) {  // 00646D82 jz 0x00646D96
        W32(c.eax, 0x7F5BA0u);  // 00646D84 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x644400u);  // 00646D8A mov dword ptr [eax+0x04], 0x644400
        W32(c.eax + 0x8u, c.esi);  // 00646D91 mov [eax+0x08], esi
        goto loc_00646D98;  // 00646D94 jmp 0x00646D98
    }
    c.eax = 0u;  // 00646D96 xor eax, eax
loc_00646D98:
    Push(c, 0x0u);  // 00646D98 push 0x00
    Push(c, c.eax);  // 00646D9A push eax
    Push(c, c.esi);  // 00646D9B push esi
    Push(c, 0x0u);  // 00646D9C push 0x00
    Push(c, 0x0u);  // 00646D9E push 0x00
    Push(c, 0x0u);  // 00646DA0 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00646DA8);  // 00646DA2 call [0x0092216C]
    c.eax = R32(0x921F04u);  // 00646DA8 mov eax, [0x00921F04]
    c.esp = c.esp + 0x18u;  // 00646DAD add esp, 0x18
    if (c.eax != 0) {  // 00646DB2 jz 0x00646DB9
        c.eax = c.eax + 0x4u;  // 00646DB4 add eax, 0x04
        goto loc_00646DBB;  // 00646DB7 jmp 0x00646DBB
    }
    c.eax = 0u;  // 00646DB9 xor eax, eax
loc_00646DBB:
    c.esi = R32(c.eax);  // 00646DBB mov esi, [eax]
    Push(c, 0xCu);  // 00646DBD push 0x0C
    CallAt(c, R32(0x922928u), 0x00646DC5);  // 00646DBF call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00646DC5 add esp, 0x04
    if (c.eax != 0) {  // 00646DCA jz 0x00646DDE
        W32(c.eax, 0x7F5BA0u);  // 00646DCC mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x60E4B0u);  // 00646DD2 mov dword ptr [eax+0x04], 0x60E4B0
        W32(c.eax + 0x8u, c.esi);  // 00646DD9 mov [eax+0x08], esi
        goto loc_00646DE0;  // 00646DDC jmp 0x00646DE0
    }
    c.eax = 0u;  // 00646DDE xor eax, eax
loc_00646DE0:
    Push(c, 0x0u);  // 00646DE0 push 0x00
    Push(c, c.eax);  // 00646DE2 push eax
    Push(c, c.esi);  // 00646DE3 push esi
    Push(c, 0x0u);  // 00646DE4 push 0x00
    Push(c, 0x0u);  // 00646DE6 push 0x00
    Push(c, 0x0u);  // 00646DE8 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00646DF0);  // 00646DEA call [0x0092216C]
    c.eax = R32(0x921F04u);  // 00646DF0 mov eax, [0x00921F04]
    c.esp = c.esp + 0x18u;  // 00646DF5 add esp, 0x18
    if (c.eax != 0) {  // 00646DFA jz 0x00646E01
        c.eax = c.eax + 0x4u;  // 00646DFC add eax, 0x04
        goto loc_00646E03;  // 00646DFF jmp 0x00646E03
    }
    c.eax = 0u;  // 00646E01 xor eax, eax
loc_00646E03:
    c.esi = R32(c.eax);  // 00646E03 mov esi, [eax]
    Push(c, 0xCu);  // 00646E05 push 0x0C
    CallAt(c, R32(0x922928u), 0x00646E0D);  // 00646E07 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00646E0D add esp, 0x04
    if (c.eax != 0) {  // 00646E12 jz 0x00646E26
        W32(c.eax, 0x7F5BA0u);  // 00646E14 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x61FF80u);  // 00646E1A mov dword ptr [eax+0x04], 0x61FF80
        W32(c.eax + 0x8u, c.esi);  // 00646E21 mov [eax+0x08], esi
        goto loc_00646E28;  // 00646E24 jmp 0x00646E28
    }
    c.eax = 0u;  // 00646E26 xor eax, eax
loc_00646E28:
    Push(c, 0x0u);  // 00646E28 push 0x00
    Push(c, c.eax);  // 00646E2A push eax
    Push(c, c.esi);  // 00646E2B push esi
    Push(c, 0x0u);  // 00646E2C push 0x00
    Push(c, 0x0u);  // 00646E2E push 0x00
    Push(c, 0x0u);  // 00646E30 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00646E38);  // 00646E32 call [0x0092216C]
    c.esp = c.esp + 0x14u;  // 00646E38 add esp, 0x14
    c.ecx = c.esp;  // 00646E3B mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 00646E3D mov [esp+0x14], esp
    Push(c, 0x812760u);  // 00646E41 push 0x812760
    CallAt(c, 0x0011EB50, 0x00646E4B);  // 00646E46 call 0x0011EB50
    c.ecx = c.esp + 0x14u;  // 00646E4B lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00646E4F push ecx
    CallAt(c, 0x001AA3B0, 0x00646E55);  // 00646E50 call 0x001AA3B0
    c.edx = R32(0x921F04u);  // 00646E55 mov edx, [0x00921F04]
    c.ecx = R32(c.edx + 0x7F8u);  // 00646E5B mov ecx, [edx+0x7F8]
    Push(c, c.eax);  // 00646E61 push eax
    Push(c, c.ecx);  // 00646E62 push ecx
    CallAt(c, R32(0x922618u), 0x00646E69);  // 00646E63 call [0x00922618]
    Push(c, 0x3F800000u);  // 00646E69 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x00646E73);  // 00646E6E call 0x0011E4F0
    c.eax = R32(0x921F04u);  // 00646E73 mov eax, [0x00921F04]
    c.eax = R32(c.eax + 0x880u);  // 00646E78 mov eax, [eax+0x880]
    Push(c, c.eax);  // 00646E7E push eax
    CallAt(c, R32(0x92250Cu), 0x00646E85);  // 00646E7F call [0x0092250C]
    c.esp = c.esp + 0x18u;  // 00646E85 add esp, 0x18
    Push(c, 0x83AB88u);  // 00646E88 push 0x83AB88
    c.ecx = c.esp + 0x14u;  // 00646E8D lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00646E96);  // 00646E91 call 0x0011EB50
    LoadSS(c, 0, R32(0x81275Cu));  // 00646E96 movss xmm0, dword ptr [0x0081275C]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00646E9E movss [esp+0x14], xmm0
    LoadSS(c, 0, R32(0x812758u));  // 00646EA4 movss xmm0, dword ptr [0x00812758]
    Push(c, 0x0u);  // 00646EAC push 0x00
    c.ecx = c.esp + 0x18u;  // 00646EAE lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00646EB2 push ecx
    c.edx = c.esp + 0x18u;  // 00646EB3 lea edx, [esp+0x18]
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00646EB7 movss [esp+0x20], xmm0
    LoadSS(c, 0, R32(0x812754u));  // 00646EBD movss xmm0, dword ptr [0x00812754]
    Push(c, c.edx);  // 00646EC5 push edx
    W32(c.esp + 0x88u, 0x3u);  // 00646EC6 mov dword ptr [esp+0x88], 0x03
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00646ED1 movss [esp+0x28], xmm0
    CallAt(c, R32(0x9222F0u), 0x00646EDD);  // 00646ED7 call [0x009222F0]
    c.esp = c.esp + 0xCu;  // 00646EDD add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 00646EE0 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 00646EE4 mov esi, eax
    W32(c.esp + 0x7Cu, c.edi);  // 00646EE6 mov [esp+0x7C], edi
    CallAt(c, 0x0011D640, 0x00646EEF);  // 00646EEA call 0x0011D640
    c.eax = R32(0x921F04u);  // 00646EEF mov eax, [0x00921F04]
    c.ecx = R32(c.eax + 0x7F8u);  // 00646EF4 mov ecx, [eax+0x7F8]
    c.eax = R32(c.eax + 0x880u);  // 00646EFA mov eax, [eax+0x880]
    Push(c, c.ecx);  // 00646F00 push ecx
    Push(c, c.eax);  // 00646F01 push eax
    CallAt(c, R32(0x92268Cu), 0x00646F08);  // 00646F02 call [0x0092268C]
    c.eax = c.esp + 0x4Cu;  // 00646F08 lea eax, [esp+0x4C]
    Push(c, c.esi);  // 00646F0C push esi
    Push(c, c.eax);  // 00646F0D push eax
    CallAt(c, R32(0x922BA0u), 0x00646F14);  // 00646F0E call [0x00922BA0]
    c.ecx = R32(c.eax);  // 00646F14 mov ecx, [eax]
    W32(c.esp + 0x24u, c.ecx);  // 00646F16 mov [esp+0x24], ecx
    c.edx = R32(c.eax + 0x4u);  // 00646F1A mov edx, [eax+0x04]
    W32(c.esp + 0x28u, c.edx);  // 00646F1D mov [esp+0x28], edx
    c.eax = R32(c.eax + 0x8u);  // 00646F21 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x60u;  // 00646F24 lea ecx, [esp+0x60]
    Push(c, c.esi);  // 00646F28 push esi
    Push(c, c.ecx);  // 00646F29 push ecx
    W32(c.esp + 0x34u, c.eax);  // 00646F2A mov [esp+0x34], eax
    CallAt(c, R32(0x922B20u), 0x00646F34);  // 00646F2E call [0x00922B20]
    c.edx = R32(c.eax);  // 00646F34 mov edx, [eax]
    W32(c.esp + 0x38u, c.edx);  // 00646F36 mov [esp+0x38], edx
    c.ecx = R32(c.eax + 0x4u);  // 00646F3A mov ecx, [eax+0x04]
    W32(c.esp + 0x3Cu, c.ecx);  // 00646F3D mov [esp+0x3C], ecx
    c.edx = R32(c.eax + 0x8u);  // 00646F41 mov edx, [eax+0x08]
    c.eax = R32(0x921F04u);  // 00646F44 mov eax, [0x00921F04]
    W32(c.esp + 0x40u, c.edx);  // 00646F49 mov [esp+0x40], edx
    c.eax = R32(c.eax + 0x880u);  // 00646F4D mov eax, [eax+0x880]
    Push(c, 0x1u);  // 00646F53 push 0x01
    c.ecx = c.esp + 0x30u;  // 00646F55 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 00646F59 push ecx
    c.edx = c.esp + 0x40u;  // 00646F5A lea edx, [esp+0x40]
    Push(c, c.edx);  // 00646F5E push edx
    Push(c, c.eax);  // 00646F5F push eax
    CallAt(c, R32(0x9226F8u), 0x00646F66);  // 00646F60 call [0x009226F8]
    Push(c, c.esi);  // 00646F66 push esi
    CallAt(c, R32(0x922540u), 0x00646F6D);  // 00646F67 call [0x00922540]
    c.eax = R32(0x921F04u);  // 00646F6D mov eax, [0x00921F04]
    c.eax = R32(c.eax + 0x854u);  // 00646F72 mov eax, [eax+0x854]
    Push(c, c.eax);  // 00646F78 push eax
    CallAt(c, R32(0x92250Cu), 0x00646F7F);  // 00646F79 call [0x0092250C]
    c.esp = c.esp + 0x30u;  // 00646F7F add esp, 0x30
    Push(c, 0x83AB88u);  // 00646F82 push 0x83AB88
    c.ecx = c.esp + 0x14u;  // 00646F87 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00646F90);  // 00646F8B call 0x0011EB50
    LoadSS(c, 0, R32(0x812750u));  // 00646F90 movss xmm0, dword ptr [0x00812750]
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00646F98 movss [esp+0x20], xmm0
    LoadSS(c, 0, R32(0x81274Cu));  // 00646F9E movss xmm0, dword ptr [0x0081274C]
    Push(c, 0x0u);  // 00646FA6 push 0x00
    c.ecx = c.esp + 0x24u;  // 00646FA8 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 00646FAC push ecx
    c.edx = c.esp + 0x18u;  // 00646FAD lea edx, [esp+0x18]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00646FB1 movss [esp+0x2C], xmm0
    LoadSS(c, 0, R32(0x8123C8u));  // 00646FB7 movss xmm0, dword ptr [0x008123C8]
    Push(c, c.edx);  // 00646FBF push edx
    W32(c.esp + 0x88u, 0x4u);  // 00646FC0 mov dword ptr [esp+0x88], 0x04
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00646FCB movss [esp+0x34], xmm0
    CallAt(c, R32(0x9222F0u), 0x00646FD7);  // 00646FD1 call [0x009222F0]
    c.esp = c.esp + 0xCu;  // 00646FD7 add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 00646FDA lea ecx, [esp+0x10]
    c.esi = c.eax;  // 00646FDE mov esi, eax
    W32(c.esp + 0x7Cu, c.edi);  // 00646FE0 mov [esp+0x7C], edi
    CallAt(c, 0x0011D640, 0x00646FE9);  // 00646FE4 call 0x0011D640
    c.eax = R32(0x921F04u);  // 00646FE9 mov eax, [0x00921F04]
    c.ecx = R32(c.eax + 0x7F8u);  // 00646FEE mov ecx, [eax+0x7F8]
    c.eax = R32(c.eax + 0x854u);  // 00646FF4 mov eax, [eax+0x854]
    Push(c, c.ecx);  // 00646FFA push ecx
    Push(c, c.eax);  // 00646FFB push eax
    CallAt(c, R32(0x92268Cu), 0x00647002);  // 00646FFC call [0x0092268C]
    c.eax = c.esp + 0x58u;  // 00647002 lea eax, [esp+0x58]
    Push(c, c.esi);  // 00647006 push esi
    Push(c, c.eax);  // 00647007 push eax
    CallAt(c, R32(0x922BA0u), 0x0064700E);  // 00647008 call [0x00922BA0]
    c.ecx = R32(c.eax);  // 0064700E mov ecx, [eax]
    W32(c.esp + 0x30u, c.ecx);  // 00647010 mov [esp+0x30], ecx
    c.edx = R32(c.eax + 0x4u);  // 00647014 mov edx, [eax+0x04]
    W32(c.esp + 0x34u, c.edx);  // 00647017 mov [esp+0x34], edx
    c.eax = R32(c.eax + 0x8u);  // 0064701B mov eax, [eax+0x08]
    c.ecx = c.esp + 0x54u;  // 0064701E lea ecx, [esp+0x54]
    Push(c, c.esi);  // 00647022 push esi
    Push(c, c.ecx);  // 00647023 push ecx
    W32(c.esp + 0x40u, c.eax);  // 00647024 mov [esp+0x40], eax
    CallAt(c, R32(0x922B20u), 0x0064702E);  // 00647028 call [0x00922B20]
    c.edx = R32(c.eax);  // 0064702E mov edx, [eax]
    W32(c.esp + 0x2Cu, c.edx);  // 00647030 mov [esp+0x2C], edx
    c.ecx = R32(c.eax + 0x4u);  // 00647034 mov ecx, [eax+0x04]
    W32(c.esp + 0x30u, c.ecx);  // 00647037 mov [esp+0x30], ecx
    c.edx = R32(c.eax + 0x8u);  // 0064703B mov edx, [eax+0x08]
    c.eax = R32(0x921F04u);  // 0064703E mov eax, [0x00921F04]
    Push(c, 0x1u);  // 00647043 push 0x01
    W32(c.esp + 0x38u, c.edx);  // 00647045 mov [esp+0x38], edx
    c.eax = R32(c.eax + 0x854u);  // 00647049 mov eax, [eax+0x854]
    c.ecx = c.esp + 0x3Cu;  // 0064704F lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 00647053 push ecx
    c.edx = c.esp + 0x34u;  // 00647054 lea edx, [esp+0x34]
    Push(c, c.edx);  // 00647058 push edx
    Push(c, c.eax);  // 00647059 push eax
    CallAt(c, R32(0x9226F8u), 0x00647060);  // 0064705A call [0x009226F8]
    Push(c, c.esi);  // 00647060 push esi
    CallAt(c, R32(0x922540u), 0x00647067);  // 00647061 call [0x00922540]
    c.eax = R32(0x921F04u);  // 00647067 mov eax, [0x00921F04]
    c.eax = R32(c.eax + 0x960u);  // 0064706C mov eax, [eax+0x960]
    Push(c, c.eax);  // 00647072 push eax
    CallAt(c, R32(0x92250Cu), 0x00647079);  // 00647073 call [0x0092250C]
    c.esp = c.esp + 0x30u;  // 00647079 add esp, 0x30
    Push(c, 0x83AB88u);  // 0064707C push 0x83AB88
    c.ecx = c.esp + 0x14u;  // 00647081 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0064708A);  // 00647085 call 0x0011EB50
    LoadSS(c, 0, R32(0x812748u));  // 0064708A movss xmm0, dword ptr [0x00812748]
    W32(c.esp + 0x7Cu, 0x5u);  // 00647092 mov dword ptr [esp+0x7C], 0x05
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0064709A movss [esp+0x20], xmm0
    LoadSS(c, 0, R32(0x812744u));  // 006470A0 movss xmm0, dword ptr [0x00812744]
    Push(c, 0x0u);  // 006470A8 push 0x00
    c.ecx = c.esp + 0x24u;  // 006470AA lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 006470AE push ecx
    c.edx = c.esp + 0x18u;  // 006470AF lea edx, [esp+0x18]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 006470B3 movss [esp+0x2C], xmm0
    LoadSS(c, 0, R32(0x812740u));  // 006470B9 movss xmm0, dword ptr [0x00812740]
    Push(c, c.edx);  // 006470C1 push edx
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 006470C2 movss [esp+0x34], xmm0
    CallAt(c, R32(0x9222F0u), 0x006470CE);  // 006470C8 call [0x009222F0]
    c.esp = c.esp + 0xCu;  // 006470CE add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 006470D1 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 006470D5 mov esi, eax
    W32(c.esp + 0x7Cu, c.edi);  // 006470D7 mov [esp+0x7C], edi
    CallAt(c, 0x0011D640, 0x006470E0);  // 006470DB call 0x0011D640
    c.eax = R32(0x921F04u);  // 006470E0 mov eax, [0x00921F04]
    c.ecx = R32(c.eax + 0x7F8u);  // 006470E5 mov ecx, [eax+0x7F8]
    c.eax = R32(c.eax + 0x960u);  // 006470EB mov eax, [eax+0x960]
    Push(c, c.ecx);  // 006470F1 push ecx
    Push(c, c.eax);  // 006470F2 push eax
    CallAt(c, R32(0x92268Cu), 0x006470F9);  // 006470F3 call [0x0092268C]
    c.eax = c.esp + 0x58u;  // 006470F9 lea eax, [esp+0x58]
    Push(c, c.esi);  // 006470FD push esi
    Push(c, c.eax);  // 006470FE push eax
    CallAt(c, R32(0x922BA0u), 0x00647105);  // 006470FF call [0x00922BA0]
    c.ecx = R32(c.eax);  // 00647105 mov ecx, [eax]
    W32(c.esp + 0x30u, c.ecx);  // 00647107 mov [esp+0x30], ecx
    c.edx = R32(c.eax + 0x4u);  // 0064710B mov edx, [eax+0x04]
    W32(c.esp + 0x34u, c.edx);  // 0064710E mov [esp+0x34], edx
    c.eax = R32(c.eax + 0x8u);  // 00647112 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x54u;  // 00647115 lea ecx, [esp+0x54]
    Push(c, c.esi);  // 00647119 push esi
    Push(c, c.ecx);  // 0064711A push ecx
    W32(c.esp + 0x40u, c.eax);  // 0064711B mov [esp+0x40], eax
    CallAt(c, R32(0x922B20u), 0x00647125);  // 0064711F call [0x00922B20]
    c.edx = R32(c.eax);  // 00647125 mov edx, [eax]
    W32(c.esp + 0x2Cu, c.edx);  // 00647127 mov [esp+0x2C], edx
    c.ecx = R32(c.eax + 0x4u);  // 0064712B mov ecx, [eax+0x04]
    W32(c.esp + 0x30u, c.ecx);  // 0064712E mov [esp+0x30], ecx
    c.edx = R32(c.eax + 0x8u);  // 00647132 mov edx, [eax+0x08]
    c.eax = R32(0x921F04u);  // 00647135 mov eax, [0x00921F04]
    Push(c, 0x1u);  // 0064713A push 0x01
    W32(c.esp + 0x38u, c.edx);  // 0064713C mov [esp+0x38], edx
    c.eax = R32(c.eax + 0x960u);  // 00647140 mov eax, [eax+0x960]
    c.ecx = c.esp + 0x3Cu;  // 00647146 lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 0064714A push ecx
    c.edx = c.esp + 0x34u;  // 0064714B lea edx, [esp+0x34]
    Push(c, c.edx);  // 0064714F push edx
    Push(c, c.eax);  // 00647150 push eax
    CallAt(c, R32(0x9226F8u), 0x00647157);  // 00647151 call [0x009226F8]
    Push(c, c.esi);  // 00647157 push esi
    CallAt(c, R32(0x922540u), 0x0064715E);  // 00647158 call [0x00922540]
    c.eax = R32(0x921F04u);  // 0064715E mov eax, [0x00921F04]
    c.eax = R32(c.eax + 0x8B8u);  // 00647163 mov eax, [eax+0x8B8]
    Push(c, c.eax);  // 00647169 push eax
    CallAt(c, R32(0x92250Cu), 0x00647170);  // 0064716A call [0x0092250C]
    c.esp = c.esp + 0x30u;  // 00647170 add esp, 0x30
    Push(c, 0x83AB88u);  // 00647173 push 0x83AB88
    c.ecx = c.esp + 0x14u;  // 00647178 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00647181);  // 0064717C call 0x0011EB50
    LoadSS(c, 0, R32(0x81273Cu));  // 00647181 movss xmm0, dword ptr [0x0081273C]
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00647189 movss [esp+0x20], xmm0
    LoadSS(c, 0, R32(0x812738u));  // 0064718F movss xmm0, dword ptr [0x00812738]
    Push(c, 0x0u);  // 00647197 push 0x00
    c.ecx = c.esp + 0x24u;  // 00647199 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0064719D push ecx
    c.edx = c.esp + 0x18u;  // 0064719E lea edx, [esp+0x18]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 006471A2 movss [esp+0x2C], xmm0
    LoadSS(c, 0, R32(0x812734u));  // 006471A8 movss xmm0, dword ptr [0x00812734]
    Push(c, c.edx);  // 006471B0 push edx
    W32(c.esp + 0x88u, 0x6u);  // 006471B1 mov dword ptr [esp+0x88], 0x06
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 006471BC movss [esp+0x34], xmm0
    CallAt(c, R32(0x9222F0u), 0x006471C8);  // 006471C2 call [0x009222F0]
    c.esp = c.esp + 0xCu;  // 006471C8 add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 006471CB lea ecx, [esp+0x10]
    c.esi = c.eax;  // 006471CF mov esi, eax
    W32(c.esp + 0x7Cu, c.edi);  // 006471D1 mov [esp+0x7C], edi
    CallAt(c, 0x0011D640, 0x006471DA);  // 006471D5 call 0x0011D640
    c.eax = R32(0x921F04u);  // 006471DA mov eax, [0x00921F04]
    c.ecx = R32(c.eax + 0x7F8u);  // 006471DF mov ecx, [eax+0x7F8]
    c.edx = R32(c.eax + 0x8B8u);  // 006471E5 mov edx, [eax+0x8B8]
    Push(c, c.ecx);  // 006471EB push ecx
    Push(c, c.edx);  // 006471EC push edx
    CallAt(c, R32(0x92268Cu), 0x006471F3);  // 006471ED call [0x0092268C]
    c.eax = c.esp + 0x64u;  // 006471F3 lea eax, [esp+0x64]
    Push(c, c.esi);  // 006471F7 push esi
    Push(c, c.eax);  // 006471F8 push eax
    CallAt(c, R32(0x922BA0u), 0x006471FF);  // 006471F9 call [0x00922BA0]
    c.ecx = R32(c.eax);  // 006471FF mov ecx, [eax]
    W32(c.esp + 0x3Cu, c.ecx);  // 00647201 mov [esp+0x3C], ecx
    c.edx = R32(c.eax + 0x4u);  // 00647205 mov edx, [eax+0x04]
    W32(c.esp + 0x40u, c.edx);  // 00647208 mov [esp+0x40], edx
    c.eax = R32(c.eax + 0x8u);  // 0064720C mov eax, [eax+0x08]
    c.ecx = c.esp + 0x78u;  // 0064720F lea ecx, [esp+0x78]
    Push(c, c.esi);  // 00647213 push esi
    Push(c, c.ecx);  // 00647214 push ecx
    W32(c.esp + 0x4Cu, c.eax);  // 00647215 mov [esp+0x4C], eax
    CallAt(c, R32(0x922B20u), 0x0064721F);  // 00647219 call [0x00922B20]
    c.edx = R32(c.eax);  // 0064721F mov edx, [eax]
    W32(c.esp + 0x50u, c.edx);  // 00647221 mov [esp+0x50], edx
    c.ecx = R32(c.eax + 0x4u);  // 00647225 mov ecx, [eax+0x04]
    W32(c.esp + 0x54u, c.ecx);  // 00647228 mov [esp+0x54], ecx
    c.edx = R32(c.eax + 0x8u);  // 0064722C mov edx, [eax+0x08]
    Push(c, 0x1u);  // 0064722F push 0x01
    W32(c.esp + 0x5Cu, c.edx);  // 00647231 mov [esp+0x5C], edx
    c.edx = R32(0x921F04u);  // 00647235 mov edx, [0x00921F04]
    c.eax = c.esp + 0x48u;  // 0064723B lea eax, [esp+0x48]
    Push(c, c.eax);  // 0064723F push eax
    c.eax = R32(c.edx + 0x8B8u);  // 00647240 mov eax, [edx+0x8B8]
    c.ecx = c.esp + 0x58u;  // 00647246 lea ecx, [esp+0x58]
    Push(c, c.ecx);  // 0064724A push ecx
    Push(c, c.eax);  // 0064724B push eax
    CallAt(c, R32(0x9226F8u), 0x00647252);  // 0064724C call [0x009226F8]
    Push(c, c.esi);  // 00647252 push esi
    CallAt(c, R32(0x922540u), 0x00647259);  // 00647253 call [0x00922540]
    c.ecx = R32(c.esp + 0xA0u);  // 00647259 mov ecx, [esp+0xA0]
    c.esp = c.esp + 0x2Cu;  // 00647260 add esp, 0x2C
    c.edi = Pop(c);  // 00647263 pop edi
    c.esi = Pop(c);  // 00647264 pop esi
    c.ebp = Pop(c);  // 00647265 pop ebp
    W32(c.fs_base, c.ecx);  // 00647266 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0064726D pop ebx
    c.esp = c.esp + 0x70u;  // 0064726E add esp, 0x70
    return Ret(c);  // 00647271 ret
}

// BroLvl_pianlupo_Start_lupo_Event5Mangin_Etc (0064CEE0): calls the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetEntArray ("event5_end_trig", "trigger"), ScrWait_NotifyName, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetEntArray ("deserter_trig"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetNode ("targetname", "ev5_hawkins_end_node"), the script interface's ScrSentient_SetFloat_18, the script interface's GScr_SetGoalPosFromNode, ScrWait_NotifyName ("goal"), the script interface's ScrPathNode_GetAngles, the script interface's ScrPathNode_GetOrigin, the script interface's GScr_AnimScriptedNoNotify, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_PlaySoundWithNotify ("PIA_E05L22_HAW_YouBoysFro"), Scr_WaitTill, Scr_HashName ("end medic tracker"), the script interface's Scr_QueueNotify (2 times), the script interface's GScr_Unlink, the script interface's Ent_SetSightFlags, the script interface's Actor_SetAllowedStances, the script interface's GScr_SetGoalEntity, BroScr_GetFriendlyChainNode, the script interface's GScr_SetGoalNode, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetEntArray ("ev6_navmed_move2", "trigger"), ScrWait_NotifyName, the script interface's GScr_GetEntArray ("ev6_navmed_move3", "trigger"), ScrWait_NotifyName, the script interface's GScr_PlaySoundWithNotify ("PIA_E06L02_HAW_LetsFindTh"), the script interface's Scr_QueueNotify (notify hashes 0xFFFFFFFF, 0x3F800000, 0x54E3B2B6, 0xD43E19BD, 0xD52CC6B7, 0xC1165808, 0x5DC0477D); threads of BroLvl_piano_lupo_Event5Mangin, BroLvl_piano_lupo_WoundedSoldier; in an SEH frame, its script strings released
void BroLvl_pianlupo_Start_lupo_Event5Mangin_Etc(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 0064CEE0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0064CEE6 push 0xFFFFFFFF
    Push(c, 0x357AADu);  // 0064CEE8 push 0x357AAD
    Push(c, c.eax);  // 0064CEED push eax
    c.eax = R32(0x921F04u);  // 0064CEEE mov eax, [0x00921F04]
    W32(c.fs_base, c.esp);  // 0064CEF3 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x40u;  // 0064CEFA sub esp, 0x40
    ua = c.eax;
    Push(c, c.ebp);  // 0064CEFF push ebp
    Push(c, c.esi);  // 0064CF00 push esi
    if (ua != 0) {  // 0064CF01 jz 0x0064CF08
        c.eax = c.eax + 0x4u;  // 0064CF03 add eax, 0x04
        goto loc_0064CF0A;  // 0064CF06 jmp 0x0064CF0A
    }
    c.eax = 0u;  // 0064CF08 xor eax, eax
loc_0064CF0A:
    c.esi = R32(c.eax);  // 0064CF0A mov esi, [eax]
    Push(c, 0xCu);  // 0064CF0C push 0x0C
    CallAt(c, R32(0x922928u), 0x0064CF14);  // 0064CF0E call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0064CF14 add esp, 0x04
    if (c.eax != 0) {  // 0064CF19 jz 0x0064CF2D
        W32(c.eax, 0x7F5BA0u);  // 0064CF1B mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x60FA00u);  // 0064CF21 mov dword ptr [eax+0x04], 0x60FA00
        W32(c.eax + 0x8u, c.esi);  // 0064CF28 mov [eax+0x08], esi
        goto loc_0064CF2F;  // 0064CF2B jmp 0x0064CF2F
    }
    c.eax = 0u;  // 0064CF2D xor eax, eax
loc_0064CF2F:
    Push(c, 0x0u);  // 0064CF2F push 0x00
    Push(c, c.eax);  // 0064CF31 push eax
    Push(c, c.esi);  // 0064CF32 push esi
    Push(c, 0x0u);  // 0064CF33 push 0x00
    Push(c, 0x0u);  // 0064CF35 push 0x00
    Push(c, 0x0u);  // 0064CF37 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0064CF3F);  // 0064CF39 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0064CF3F add esp, 0x18
    Push(c, 0x812C24u);  // 0064CF42 push 0x812C24
    c.ecx = c.esp + 0x10u;  // 0064CF47 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0064CF50);  // 0064CF4B call 0x0011EB50
    Push(c, 0x83AA58u);  // 0064CF50 push 0x83AA58
    Push(c, c.ecx);  // 0064CF55 push ecx
    W32(c.esp + 0x18u, c.esp);  // 0064CF56 mov [esp+0x18], esp
    c.esi = c.esp;  // 0064CF5A mov esi, esp
    Push(c, 0x0u);  // 0064CF5C push 0x00
    Push(c, 0x0u);  // 0064CF5E push 0x00
    Push(c, 0x0u);  // 0064CF60 push 0x00
    c.eax = c.esp + 0x20u;  // 0064CF62 lea eax, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 0064CF66 push 0xD786B4C
    Push(c, c.eax);  // 0064CF6B push eax
    W32(c.esp + 0x6Cu, 0x0u);  // 0064CF6C mov dword ptr [esp+0x6C], 0x00
    CallAt(c, R32(0x9221C4u), 0x0064CF7A);  // 0064CF74 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0064CF7A add esp, 0x14
    W32(c.esi, c.eax);  // 0064CF7D mov [esi], eax
    CallAt(c, 0x0011E750, 0x0064CF84);  // 0064CF7F call 0x0011E750
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 0064CF84 or ebp, 0xFFFFFFFF
    c.esp = c.esp + 0x8u;  // 0064CF87 add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 0064CF8A lea ecx, [esp+0x0C]
    W32(c.esp + 0x50u, c.ebp);  // 0064CF8E mov [esp+0x50], ebp
    CallAt(c, 0x0011D640, 0x0064CF97);  // 0064CF92 call 0x0011D640
    c.eax = R32(0x921F04u);  // 0064CF97 mov eax, [0x00921F04]
    if (c.eax != 0) {  // 0064CF9E jz 0x0064CFA5
        c.eax = c.eax + 0x4u;  // 0064CFA0 add eax, 0x04
        goto loc_0064CFA7;  // 0064CFA3 jmp 0x0064CFA7
    }
    c.eax = 0u;  // 0064CFA5 xor eax, eax
loc_0064CFA7:
    c.esi = R32(c.eax);  // 0064CFA7 mov esi, [eax]
    Push(c, 0xCu);  // 0064CFA9 push 0x0C
    CallAt(c, R32(0x922928u), 0x0064CFB1);  // 0064CFAB call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0064CFB1 add esp, 0x04
    if (c.eax != 0) {  // 0064CFB6 jz 0x0064CFCA
        W32(c.eax, 0x7F5BA0u);  // 0064CFB8 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x61E6D0u);  // 0064CFBE mov dword ptr [eax+0x04], 0x61E6D0
        W32(c.eax + 0x8u, c.esi);  // 0064CFC5 mov [eax+0x08], esi
        goto loc_0064CFCC;  // 0064CFC8 jmp 0x0064CFCC
    }
    c.eax = 0u;  // 0064CFCA xor eax, eax
loc_0064CFCC:
    Push(c, 0x0u);  // 0064CFCC push 0x00
    Push(c, c.eax);  // 0064CFCE push eax
    Push(c, c.esi);  // 0064CFCF push esi
    Push(c, 0x0u);  // 0064CFD0 push 0x00
    Push(c, 0x0u);  // 0064CFD2 push 0x00
    Push(c, 0x0u);  // 0064CFD4 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0064CFDC);  // 0064CFD6 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0064CFDC add esp, 0x18
    Push(c, 0x812C14u);  // 0064CFDF push 0x812C14
    c.ecx = c.esp + 0x10u;  // 0064CFE4 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0064CFED);  // 0064CFE8 call 0x0011EB50
    Push(c, 0x0u);  // 0064CFED push 0x00
    Push(c, 0x0u);  // 0064CFEF push 0x00
    Push(c, 0x0u);  // 0064CFF1 push 0x00
    c.ecx = c.esp + 0x18u;  // 0064CFF3 lea ecx, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 0064CFF7 push 0xD786B4C
    Push(c, c.ecx);  // 0064CFFC push ecx
    W32(c.esp + 0x64u, 0x1u);  // 0064CFFD mov dword ptr [esp+0x64], 0x01
    CallAt(c, R32(0x9221C4u), 0x0064D00B);  // 0064D005 call [0x009221C4]
    Push(c, 0x10u);  // 0064D00B push 0x10
    c.esi = c.eax;  // 0064D00D mov esi, eax
    CallAt(c, R32(0x922928u), 0x0064D015);  // 0064D00F call [0x00922928]
    c.esp = c.esp + 0x18u;  // 0064D015 add esp, 0x18
    if (c.eax != 0) {  // 0064D01A jz 0x0064D035
        W32(c.eax, 0x7F4A1Cu);  // 0064D01C mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, 0x60FF00u);  // 0064D022 mov dword ptr [eax+0x04], 0x60FF00
        W32(c.eax + 0x8u, c.esi);  // 0064D029 mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0x5u);  // 0064D02C mov dword ptr [eax+0x0C], 0x05
        goto loc_0064D037;  // 0064D033 jmp 0x0064D037
    }
    c.eax = 0u;  // 0064D035 xor eax, eax
loc_0064D037:
    Push(c, 0x0u);  // 0064D037 push 0x00
    Push(c, c.eax);  // 0064D039 push eax
    Push(c, c.esi);  // 0064D03A push esi
    Push(c, 0x0u);  // 0064D03B push 0x00
    Push(c, 0x0u);  // 0064D03D push 0x00
    Push(c, 0x0u);  // 0064D03F push 0x00
    CallAt(c, R32(0x92216Cu), 0x0064D047);  // 0064D041 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0064D047 add esp, 0x18
    c.ecx = c.esp + 0xCu;  // 0064D04A lea ecx, [esp+0x0C]
    W32(c.esp + 0x50u, c.ebp);  // 0064D04E mov [esp+0x50], ebp
    CallAt(c, 0x0011D640, 0x0064D057);  // 0064D052 call 0x0011D640
    Push(c, 0x82DDA8u);  // 0064D057 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 0064D05C lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0064D065);  // 0064D060 call 0x0011EB50
    Push(c, 0x812BFCu);  // 0064D065 push 0x812BFC
    c.ecx = c.esp + 0x10u;  // 0064D06A lea ecx, [esp+0x10]
    W32(c.esp + 0x54u, 0x2u);  // 0064D06E mov dword ptr [esp+0x54], 0x02
    CallAt(c, 0x0011EB50, 0x0064D07B);  // 0064D076 call 0x0011EB50
    Push(c, 0x0u);  // 0064D07B push 0x00
    Push(c, 0x0u);  // 0064D07D push 0x00
    c.edx = c.esp + 0x18u;  // 0064D07F lea edx, [esp+0x18]
    Push(c, c.edx);  // 0064D083 push edx
    c.eax = c.esp + 0x18u;  // 0064D084 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0064D088 push eax
    W8(c.esp + 0x60u, uint8_t(0x3u));  // 0064D089 mov byte ptr [esp+0x60], 0x03
    CallAt(c, R32(0x9221CCu), 0x0064D094);  // 0064D08E call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0064D094 add esp, 0x10
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x8u, c.eax);  // 0064D099 mov [esp+0x08], eax
    if (ua == ub) {  // 0064D09D jnz 0x0064D0A7
        W32(c.esp + 0x8u, 0x0u);  // 0064D09F mov dword ptr [esp+0x08], 0x00
    }
    c.ecx = c.esp + 0xCu;  // 0064D0A7 lea ecx, [esp+0x0C]
    W8(c.esp + 0x50u, uint8_t(0x2u));  // 0064D0AB mov byte ptr [esp+0x50], 0x02
    CallAt(c, 0x0011D640, 0x0064D0B5);  // 0064D0B0 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0064D0B5 lea ecx, [esp+0x10]
    W32(c.esp + 0x50u, c.ebp);  // 0064D0B9 mov [esp+0x50], ebp
    CallAt(c, 0x0011D640, 0x0064D0C2);  // 0064D0BD call 0x0011D640
    c.ecx = R32(0x921F04u);  // 0064D0C2 mov ecx, [0x00921F04]
    c.edx = R32(c.ecx + 0x880u);  // 0064D0C8 mov edx, [ecx+0x880]
    Push(c, 0x3F800000u);  // 0064D0CE push 0x3F800000
    Push(c, c.edx);  // 0064D0D3 push edx
    CallAt(c, R32(0x922DF4u), 0x0064D0DA);  // 0064D0D4 call [0x00922DF4]
    c.eax = R32(0x921F04u);  // 0064D0DA mov eax, [0x00921F04]
    c.eax = R32(c.eax + 0x880u);  // 0064D0DF mov eax, [eax+0x880]
    c.ecx = c.esp + 0x10u;  // 0064D0E5 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0064D0E9 push ecx
    Push(c, c.eax);  // 0064D0EA push eax
    CallAt(c, R32(0x922688u), 0x0064D0F1);  // 0064D0EB call [0x00922688]
    c.edx = R32(0x921F04u);  // 0064D0F1 mov edx, [0x00921F04]
    c.esp = c.esp + 0x10u;  // 0064D0F7 add esp, 0x10
    Push(c, 0x83AD18u);  // 0064D0FA push 0x83AD18
    Push(c, c.ecx);  // 0064D0FF push ecx
    c.ecx = R32(c.edx + 0x880u);  // 0064D100 mov ecx, [edx+0x880]
    c.eax = c.esp;  // 0064D106 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0064D108 mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 0064D10C mov [eax], ecx
    CallAt(c, 0x0011E750, 0x0064D113);  // 0064D10E call 0x0011E750
    c.edx = R32(c.esp + 0x10u);  // 0064D113 mov edx, [esp+0x10]
    Push(c, c.edx);  // 0064D117 push edx
    c.eax = c.esp + 0x3Cu;  // 0064D118 lea eax, [esp+0x3C]
    Push(c, c.eax);  // 0064D11C push eax
    CallAt(c, R32(0x922AC0u), 0x0064D123);  // 0064D11D call [0x00922AC0]
    c.ecx = R32(c.eax);  // 0064D123 mov ecx, [eax]
    W32(c.esp + 0x28u, c.ecx);  // 0064D125 mov [esp+0x28], ecx
    c.edx = R32(c.eax + 0x4u);  // 0064D129 mov edx, [eax+0x04]
    c.ecx = R32(c.esp + 0x18u);  // 0064D12C mov ecx, [esp+0x18]
    W32(c.esp + 0x2Cu, c.edx);  // 0064D130 mov [esp+0x2C], edx
    c.eax = R32(c.eax + 0x8u);  // 0064D134 mov eax, [eax+0x08]
    Push(c, c.ecx);  // 0064D137 push ecx
    c.edx = c.esp + 0x50u;  // 0064D138 lea edx, [esp+0x50]
    Push(c, c.edx);  // 0064D13C push edx
    W32(c.esp + 0x38u, c.eax);  // 0064D13D mov [esp+0x38], eax
    CallAt(c, R32(0x922AB8u), 0x0064D147);  // 0064D141 call [0x00922AB8]
    c.ecx = R32(c.eax);  // 0064D147 mov ecx, [eax]
    W32(c.esp + 0x3Cu, c.ecx);  // 0064D149 mov [esp+0x3C], ecx
    c.edx = R32(c.eax + 0x4u);  // 0064D14D mov edx, [eax+0x04]
    c.ecx = R32(0x921F04u);  // 0064D150 mov ecx, [0x00921F04]
    W32(c.esp + 0x40u, c.edx);  // 0064D156 mov [esp+0x40], edx
    c.eax = R32(c.eax + 0x8u);  // 0064D15A mov eax, [eax+0x08]
    c.edx = R32(0x8C9FA4u);  // 0064D15D mov edx, [0x008C9FA4]
    Push(c, c.edx);  // 0064D163 push edx
    W32(c.esp + 0x48u, c.eax);  // 0064D164 mov [esp+0x48], eax
    c.eax = R32(c.ecx + 0x880u);  // 0064D168 mov eax, [ecx+0x880]
    c.ecx = c.esp + 0x34u;  // 0064D16E lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 0064D172 push ecx
    c.edx = c.esp + 0x44u;  // 0064D173 lea edx, [esp+0x44]
    Push(c, c.edx);  // 0064D177 push edx
    Push(c, 0x54E3B2B6u);  // 0064D178 push 0x54E3B2B6
    Push(c, c.eax);  // 0064D17D push eax
    CallAt(c, R32(0x9224C0u), 0x0064D184);  // 0064D17E call [0x009224C0]
    c.eax = R32(0x921F04u);  // 0064D184 mov eax, [0x00921F04]
    c.esi = R32(c.eax + 0x880u);  // 0064D189 mov esi, [eax+0x880]
    Push(c, 0xCu);  // 0064D18F push 0x0C
    CallAt(c, R32(0x922928u), 0x0064D197);  // 0064D191 call [0x00922928]
    c.esp = c.esp + 0x30u;  // 0064D197 add esp, 0x30
    if (c.eax != 0) {  // 0064D19C jz 0x0064D1B0
        W32(c.eax, 0x7F5BA0u);  // 0064D19E mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x621050u);  // 0064D1A4 mov dword ptr [eax+0x04], 0x621050
        W32(c.eax + 0x8u, c.esi);  // 0064D1AB mov [eax+0x08], esi
        goto loc_0064D1B2;  // 0064D1AE jmp 0x0064D1B2
    }
    c.eax = 0u;  // 0064D1B0 xor eax, eax
loc_0064D1B2:
    Push(c, 0x0u);  // 0064D1B2 push 0x00
    Push(c, c.eax);  // 0064D1B4 push eax
    Push(c, c.esi);  // 0064D1B5 push esi
    Push(c, 0x0u);  // 0064D1B6 push 0x00
    Push(c, 0x0u);  // 0064D1B8 push 0x00
    Push(c, 0x0u);  // 0064D1BA push 0x00
    CallAt(c, R32(0x92216Cu), 0x0064D1C2);  // 0064D1BC call [0x0092216C]
    c.ecx = R32(0x921F04u);  // 0064D1C2 mov ecx, [0x00921F04]
    c.esi = R32(c.ecx + 0x880u);  // 0064D1C8 mov esi, [ecx+0x880]
    Push(c, 0xCu);  // 0064D1CE push 0x0C
    CallAt(c, R32(0x922928u), 0x0064D1D6);  // 0064D1D0 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 0064D1D6 add esp, 0x1C
    if (c.eax != 0) {  // 0064D1DB jz 0x0064D1EF
        W32(c.eax, 0x7F5BA0u);  // 0064D1DD mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x64CC80u);  // 0064D1E3 mov dword ptr [eax+0x04], 0x64CC80
        W32(c.eax + 0x8u, c.esi);  // 0064D1EA mov [eax+0x08], esi
        goto loc_0064D1F1;  // 0064D1ED jmp 0x0064D1F1
    }
    c.eax = 0u;  // 0064D1EF xor eax, eax
loc_0064D1F1:
    Push(c, 0x0u);  // 0064D1F1 push 0x00
    Push(c, c.eax);  // 0064D1F3 push eax
    Push(c, c.esi);  // 0064D1F4 push esi
    Push(c, 0x0u);  // 0064D1F5 push 0x00
    Push(c, 0x0u);  // 0064D1F7 push 0x00
    Push(c, 0x0u);  // 0064D1F9 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0064D201);  // 0064D1FB call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0064D201 add esp, 0x18
    Push(c, 0x812BE0u);  // 0064D204 push 0x812BE0
    c.ecx = c.esp + 0x14u;  // 0064D209 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0064D212);  // 0064D20D call 0x0011EB50
    c.edx = R32(0x921F04u);  // 0064D212 mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x880u);  // 0064D218 mov eax, [edx+0x880]
    Push(c, 0x0u);  // 0064D21E push 0x00
    Push(c, 0xD43E19BDu);  // 0064D220 push 0xD43E19BD
    c.ecx = c.esp + 0x18u;  // 0064D225 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0064D229 push ecx
    Push(c, c.eax);  // 0064D22A push eax
    W32(c.esp + 0x60u, 0x4u);  // 0064D22B mov dword ptr [esp+0x60], 0x04
    CallAt(c, R32(0x92220Cu), 0x0064D239);  // 0064D233 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0064D239 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 0064D23C lea ecx, [esp+0x10]
    W32(c.esp + 0x50u, c.ebp);  // 0064D240 mov [esp+0x50], ebp
    CallAt(c, 0x0011D640, 0x0064D249);  // 0064D244 call 0x0011D640
    c.eax = R32(0x921F04u);  // 0064D249 mov eax, [0x00921F04]
    if (c.eax != 0) {  // 0064D250 jz 0x0064D257
        c.ecx = c.eax + 0x4u;  // 0064D252 lea ecx, [eax+0x04]
        goto loc_0064D259;  // 0064D255 jmp 0x0064D259
    }
    c.ecx = 0u;  // 0064D257 xor ecx, ecx
loc_0064D259:
    c.edx = R32(c.ecx);  // 0064D259 mov edx, [ecx]
    c.eax = 0x47ABDDB2u;  // 0064D25B mov eax, 0x47ABDDB2
    Push(c, c.eax);  // 0064D260 push eax
    Push(c, c.ecx);  // 0064D261 push ecx
    c.eax = c.esp;  // 0064D262 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0064D264 mov [esp+0x18], esp
    W32(c.eax, c.edx);  // 0064D268 mov [eax], edx
    CallAt(c, 0x0011E570, 0x0064D26F);  // 0064D26A call 0x0011E570
    c.eax = R32(0x921F04u);  // 0064D26F mov eax, [0x00921F04]
    c.esp = c.esp + 0x8u;  // 0064D274 add esp, 0x08
    if (c.eax != 0) {  // 0064D279 jz 0x0064D280
        c.esi = c.eax + 0x4u;  // 0064D27B lea esi, [eax+0x04]
        goto loc_0064D282;  // 0064D27E jmp 0x0064D282
    }
    c.esi = 0u;  // 0064D280 xor esi, esi
loc_0064D282:
    c.eax = c.esp + 0x10u;  // 0064D282 lea eax, [esp+0x10]
    Push(c, 0x80E2F0u);  // 0064D286 push 0x80E2F0
    Push(c, c.eax);  // 0064D28B push eax
    CallAt(c, 0x0011D890, 0x0064D291);  // 0064D28C call 0x0011D890
    c.eax = R32(c.eax);  // 0064D291 mov eax, [eax]
    c.ecx = R32(c.esi);  // 0064D293 mov ecx, [esi]
    Push(c, c.eax);  // 0064D295 push eax
    Push(c, c.ecx);  // 0064D296 push ecx
    CallAt(c, R32(0x9221A4u), 0x0064D29D);  // 0064D297 call [0x009221A4]
    c.eax = R32(0x921F04u);  // 0064D29D mov eax, [0x00921F04]
    c.esp = c.esp + 0x10u;  // 0064D2A2 add esp, 0x10
    if (c.eax != 0) {  // 0064D2A7 jz 0x0064D2AE
        c.eax = c.eax + 0x4u;  // 0064D2A9 add eax, 0x04
        goto loc_0064D2B0;  // 0064D2AC jmp 0x0064D2B0
    }
    c.eax = 0u;  // 0064D2AE xor eax, eax
loc_0064D2B0:
    c.eax = R32(c.eax);  // 0064D2B0 mov eax, [eax]
    Push(c, 0xD52CC6B7u);  // 0064D2B2 push 0xD52CC6B7
    Push(c, c.eax);  // 0064D2B7 push eax
    CallAt(c, R32(0x9221A4u), 0x0064D2BE);  // 0064D2B8 call [0x009221A4]
    c.ecx = R32(0x921F04u);  // 0064D2BE mov ecx, [0x00921F04]
    c.eax = R32(c.ecx + 0x95Cu);  // 0064D2C4 mov eax, [ecx+0x95C]
    Push(c, c.eax);  // 0064D2CA push eax
    CallAt(c, R32(0x92250Cu), 0x0064D2D1);  // 0064D2CB call [0x0092250C]
    c.edx = R32(0x921F04u);  // 0064D2D1 mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x95Cu);  // 0064D2D7 mov eax, [edx+0x95C]
    Push(c, 0x0u);  // 0064D2DD push 0x00
    Push(c, 0x0u);  // 0064D2DF push 0x00
    Push(c, 0x0u);  // 0064D2E1 push 0x00
    Push(c, c.eax);  // 0064D2E3 push eax
    CallAt(c, R32(0x9223A0u), 0x0064D2EA);  // 0064D2E4 call [0x009223A0]
    c.eax = R32(0x921F04u);  // 0064D2EA mov eax, [0x00921F04]
    c.eax = R32(c.eax + 0x95Cu);  // 0064D2EF mov eax, [eax+0x95C]
    Push(c, 0x738B1A5u);  // 0064D2F5 push 0x738B1A5
    Push(c, 0x70B89A4u);  // 0064D2FA push 0x70B89A4
    Push(c, 0xC1165808u);  // 0064D2FF push 0xC1165808
    Push(c, c.eax);  // 0064D304 push eax
    CallAt(c, R32(0x922710u), 0x0064D30B);  // 0064D305 call [0x00922710]
    c.eax = R32(0x921F04u);  // 0064D30B mov eax, [0x00921F04]
    c.ecx = R32(c.eax + 0x7F8u);  // 0064D310 mov ecx, [eax+0x7F8]
    c.eax = R32(c.eax + 0x880u);  // 0064D316 mov eax, [eax+0x880]
    Push(c, c.ecx);  // 0064D31C push ecx
    Push(c, c.eax);  // 0064D31D push eax
    CallAt(c, R32(0x92268Cu), 0x0064D324);  // 0064D31E call [0x0092268C]
    c.esp = c.esp + 0x30u;  // 0064D324 add esp, 0x30
    c.ecx = c.esp;  // 0064D327 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 0064D329 mov [esp+0x14], esp
    Push(c, 0x812BDCu);  // 0064D32D push 0x812BDC
    CallAt(c, 0x0011EB50, 0x0064D337);  // 0064D332 call 0x0011EB50
    c.ecx = c.esp + 0x14u;  // 0064D337 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0064D33B push ecx
    CallAt(c, 0x001AA3B0, 0x0064D341);  // 0064D33C call 0x001AA3B0
    c.edx = R32(0x921F04u);  // 0064D341 mov edx, [0x00921F04]
    c.ecx = R32(c.edx + 0x7F8u);  // 0064D347 mov ecx, [edx+0x7F8]
    Push(c, c.eax);  // 0064D34D push eax
    Push(c, c.ecx);  // 0064D34E push ecx
    CallAt(c, R32(0x922618u), 0x0064D355);  // 0064D34F call [0x00922618]
    c.eax = R32(0x921F04u);  // 0064D355 mov eax, [0x00921F04]
    c.esp = c.esp + 0x10u;  // 0064D35A add esp, 0x10
    if (c.eax != 0) {  // 0064D35F jz 0x0064D366
        c.eax = c.eax + 0x4u;  // 0064D361 add eax, 0x04
        goto loc_0064D368;  // 0064D364 jmp 0x0064D368
    }
    c.eax = 0u;  // 0064D366 xor eax, eax
loc_0064D368:
    c.esi = R32(c.eax);  // 0064D368 mov esi, [eax]
    Push(c, 0xCu);  // 0064D36A push 0x0C
    CallAt(c, R32(0x922928u), 0x0064D372);  // 0064D36C call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0064D372 add esp, 0x04
    if (c.eax != 0) {  // 0064D377 jz 0x0064D38B
        W32(c.eax, 0x7F5BA0u);  // 0064D379 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x60FA80u);  // 0064D37F mov dword ptr [eax+0x04], 0x60FA80
        W32(c.eax + 0x8u, c.esi);  // 0064D386 mov [eax+0x08], esi
        goto loc_0064D38D;  // 0064D389 jmp 0x0064D38D
    }
    c.eax = 0u;  // 0064D38B xor eax, eax
loc_0064D38D:
    Push(c, 0x0u);  // 0064D38D push 0x00
    Push(c, c.eax);  // 0064D38F push eax
    Push(c, c.esi);  // 0064D390 push esi
    Push(c, 0x0u);  // 0064D391 push 0x00
    Push(c, 0x0u);  // 0064D393 push 0x00
    Push(c, 0x0u);  // 0064D395 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0064D39D);  // 0064D397 call [0x0092216C]
    c.eax = R32(0x921F04u);  // 0064D39D mov eax, [0x00921F04]
    c.esp = c.esp + 0x18u;  // 0064D3A2 add esp, 0x18
    if (c.eax != 0) {  // 0064D3A7 jz 0x0064D3AE
        c.eax = c.eax + 0x4u;  // 0064D3A9 add eax, 0x04
        goto loc_0064D3B0;  // 0064D3AC jmp 0x0064D3B0
    }
    c.eax = 0u;  // 0064D3AE xor eax, eax
loc_0064D3B0:
    c.esi = R32(c.eax);  // 0064D3B0 mov esi, [eax]
    Push(c, 0xCu);  // 0064D3B2 push 0x0C
    CallAt(c, R32(0x922928u), 0x0064D3BA);  // 0064D3B4 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0064D3BA add esp, 0x04
    if (c.eax != 0) {  // 0064D3BF jz 0x0064D3D3
        W32(c.eax, 0x7F5BA0u);  // 0064D3C1 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x605D20u);  // 0064D3C7 mov dword ptr [eax+0x04], 0x605D20
        W32(c.eax + 0x8u, c.esi);  // 0064D3CE mov [eax+0x08], esi
        goto loc_0064D3D5;  // 0064D3D1 jmp 0x0064D3D5
    }
    c.eax = 0u;  // 0064D3D3 xor eax, eax
loc_0064D3D5:
    Push(c, 0x0u);  // 0064D3D5 push 0x00
    Push(c, c.eax);  // 0064D3D7 push eax
    Push(c, c.esi);  // 0064D3D8 push esi
    Push(c, 0x0u);  // 0064D3D9 push 0x00
    Push(c, 0x0u);  // 0064D3DB push 0x00
    Push(c, 0x0u);  // 0064D3DD push 0x00
    CallAt(c, R32(0x92216Cu), 0x0064D3E5);  // 0064D3DF call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0064D3E5 add esp, 0x18
    Push(c, 0x80E2A0u);  // 0064D3E8 push 0x80E2A0
    c.ecx = c.esp + 0x14u;  // 0064D3ED lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0064D3F6);  // 0064D3F1 call 0x0011EB50
    Push(c, 0x83AA58u);  // 0064D3F6 push 0x83AA58
    Push(c, c.ecx);  // 0064D3FB push ecx
    W32(c.esp + 0x14u, c.esp);  // 0064D3FC mov [esp+0x14], esp
    c.esi = c.esp;  // 0064D400 mov esi, esp
    Push(c, 0x0u);  // 0064D402 push 0x00
    Push(c, 0x0u);  // 0064D404 push 0x00
    Push(c, 0x0u);  // 0064D406 push 0x00
    c.eax = c.esp + 0x24u;  // 0064D408 lea eax, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 0064D40C push 0xD786B4C
    Push(c, c.eax);  // 0064D411 push eax
    W32(c.esp + 0x6Cu, 0x5u);  // 0064D412 mov dword ptr [esp+0x6C], 0x05
    CallAt(c, R32(0x9221C4u), 0x0064D420);  // 0064D41A call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0064D420 add esp, 0x14
    W32(c.esi, c.eax);  // 0064D423 mov [esi], eax
    CallAt(c, 0x0011E750, 0x0064D42A);  // 0064D425 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 0064D42A add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 0064D42D lea ecx, [esp+0x10]
    W32(c.esp + 0x50u, c.ebp);  // 0064D431 mov [esp+0x50], ebp
    CallAt(c, 0x0011D640, 0x0064D43A);  // 0064D435 call 0x0011D640
    Push(c, 0x80E27Cu);  // 0064D43A push 0x80E27C
    c.ecx = c.esp + 0x14u;  // 0064D43F lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0064D448);  // 0064D443 call 0x0011EB50
    Push(c, 0x83AA58u);  // 0064D448 push 0x83AA58
    Push(c, c.ecx);  // 0064D44D push ecx
    W32(c.esp + 0x14u, c.esp);  // 0064D44E mov [esp+0x14], esp
    c.esi = c.esp;  // 0064D452 mov esi, esp
    Push(c, 0x0u);  // 0064D454 push 0x00
    Push(c, 0x0u);  // 0064D456 push 0x00
    Push(c, 0x0u);  // 0064D458 push 0x00
    c.ecx = c.esp + 0x24u;  // 0064D45A lea ecx, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 0064D45E push 0xD786B4C
    Push(c, c.ecx);  // 0064D463 push ecx
    W32(c.esp + 0x6Cu, 0x6u);  // 0064D464 mov dword ptr [esp+0x6C], 0x06
    CallAt(c, R32(0x9221C4u), 0x0064D472);  // 0064D46C call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0064D472 add esp, 0x14
    W32(c.esi, c.eax);  // 0064D475 mov [esi], eax
    CallAt(c, 0x0011E750, 0x0064D47C);  // 0064D477 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 0064D47C add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 0064D47F lea ecx, [esp+0x10]
    W32(c.esp + 0x50u, c.ebp);  // 0064D483 mov [esp+0x50], ebp
    CallAt(c, 0x0011D640, 0x0064D48C);  // 0064D487 call 0x0011D640
    Push(c, 0x812BC0u);  // 0064D48C push 0x812BC0
    c.ecx = c.esp + 0x18u;  // 0064D491 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0064D49A);  // 0064D495 call 0x0011EB50
    c.edx = R32(0x921F04u);  // 0064D49A mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x880u);  // 0064D4A0 mov eax, [edx+0x880]
    Push(c, 0x0u);  // 0064D4A6 push 0x00
    Push(c, 0xD43E19BDu);  // 0064D4A8 push 0xD43E19BD
    c.ecx = c.esp + 0x1Cu;  // 0064D4AD lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0064D4B1 push ecx
    Push(c, c.eax);  // 0064D4B2 push eax
    W32(c.esp + 0x60u, 0x7u);  // 0064D4B3 mov dword ptr [esp+0x60], 0x07
    CallAt(c, R32(0x92220Cu), 0x0064D4C1);  // 0064D4BB call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0064D4C1 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 0064D4C4 lea ecx, [esp+0x14]
    W32(c.esp + 0x50u, c.ebp);  // 0064D4C8 mov [esp+0x50], ebp
    CallAt(c, 0x0011D640, 0x0064D4D1);  // 0064D4CC call 0x0011D640
    c.eax = R32(0x921F04u);  // 0064D4D1 mov eax, [0x00921F04]
    if (c.eax != 0) {  // 0064D4D8 jz 0x0064D4DF
        c.eax = c.eax + 0x4u;  // 0064D4DA add eax, 0x04
        goto loc_0064D4E1;  // 0064D4DD jmp 0x0064D4E1
    }
    c.eax = 0u;  // 0064D4DF xor eax, eax
loc_0064D4E1:
    c.edx = R32(c.eax);  // 0064D4E1 mov edx, [eax]
    Push(c, 0x5DC0477Du);  // 0064D4E3 push 0x5DC0477D
    Push(c, c.edx);  // 0064D4E8 push edx
    CallAt(c, R32(0x9221A4u), 0x0064D4EF);  // 0064D4E9 call [0x009221A4]
    c.ecx = R32(c.esp + 0x50u);  // 0064D4EF mov ecx, [esp+0x50]
    c.esp = c.esp + 0x8u;  // 0064D4F3 add esp, 0x08
    c.esi = Pop(c);  // 0064D4F6 pop esi
    W32(c.fs_base, c.ecx);  // 0064D4F7 mov fs:[0x00000000], ecx
    c.ebp = Pop(c);  // 0064D4FE pop ebp
    c.esp = c.esp + 0x4Cu;  // 0064D4FF add esp, 0x4C
    return Ret(c);  // 0064D502 ret
}

// Bro_pianlupo__event5_end_battle (0065A370): calls the script interface's GScr_GetEntArray ("ev5_river_end_battle_trig"), Scr_HashName ("piano_lupo::event5_end_battle"), the script interface's GScr_GetEntVar, BroScr_GetFriendlyChainNode, the script interface's GScr_SetGoalNode, the script interface's Scr_QueueNotify, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_StartThread_ent_ent_hash_str_ent_ent_b_PIANLUPO ("ev5_mg end", "ev5_ground"), ScrWait_NotifyName ("goal"), the script interface's GScr_GetEntArray ("ev5_medic_start", "trigger"), ScrWait_NotifyName, the script interface's GScr_IsAlive, the script interface's GScr_PlaySoundWithNotify ("PIA_E05L13_SOL_SirUpAhead"), Scr_WaitTill, the script interface's GScr_PlaySoundWithNotify ("PIA_E05L17_BLO_ThereTheyA"), Scr_WaitTill, the script interface's GScr_PlaySoundWithNotify ("PIA_ADDL02_HAW_Wegotmachi"), Scr_WaitTill, Scr_HashName ("medic moveup 2"), the script interface's Scr_QueueNotify, Scr_Wait, Scr_HashName ("medic moveup 3"), the script interface's Scr_QueueNotify, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_PlaySoundWithNotify ("PIA_ADDL04_DEN_Snipethose"), Scr_WaitTill, the script interface's GScr_PlaySoundWithNotify ("PIA_ADDL09_MED_OkHereIgoC"), Scr_WaitTill, the script interface's GScr_GetEntArray ("ev5_river_end_battle_trig"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread (notify hashes 0xFFFFFFFF, 0xE2A210CF, 0xEFE3B1C7, 0x87C3B29F, 0x3DCCCCCD); sets to 1 the bytes +0x40, +0x40, +0x40, +0x40, +0x40, +0x40, +0x40, +0x40 of an object it holds (the level object for a notify); threads of BroLvl_piano_lupo_Ev5WoundedAndMangin, BroScr_SquadManagerSpawnSquad, BroLvl_piano_lupo_Event5MedicMoveUp; in an SEH frame, its script strings released
void Bro_pianlupo__event5_end_battle(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0065A370 push 0xFFFFFFFF
    Push(c, 0x35846Au);  // 0065A372 push 0x35846A
    c.eax = R32(c.fs_base);  // 0065A377 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0065A37D push eax
    W32(c.fs_base, c.esp);  // 0065A37E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x28u;  // 0065A385 sub esp, 0x28
    Push(c, c.ebx);  // 0065A388 push ebx
    Push(c, c.ebp);  // 0065A389 push ebp
    Push(c, c.esi);  // 0065A38A push esi
    Push(c, c.edi);  // 0065A38B push edi
    Push(c, 0x8131ECu);  // 0065A38C push 0x8131EC
    c.ecx = c.esp + 0x14u;  // 0065A391 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0065A39A);  // 0065A395 call 0x0011EB50
    c.ebp = 0u;  // 0065A39A xor ebp, ebp
    Push(c, c.ebp);  // 0065A39C push ebp
    Push(c, c.ebp);  // 0065A39D push ebp
    Push(c, c.ebp);  // 0065A39E push ebp
    c.eax = c.esp + 0x1Cu;  // 0065A39F lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0065A3A3 push 0xD786B4C
    Push(c, c.eax);  // 0065A3A8 push eax
    W32(c.esp + 0x54u, c.ebp);  // 0065A3A9 mov [esp+0x54], ebp
    CallAt(c, R32(0x9221C4u), 0x0065A3B3);  // 0065A3AD call [0x009221C4]
    c.ecx = c.esp + 0x38u;  // 0065A3B3 lea ecx, [esp+0x38]
    Push(c, 0x8131CCu);  // 0065A3B7 push 0x8131CC
    Push(c, c.ecx);  // 0065A3BC push ecx
    c.esi = c.eax;  // 0065A3BD mov esi, eax
    CallAt(c, 0x0011D890, 0x0065A3C4);  // 0065A3BF call 0x0011D890
    c.eax = R32(c.eax);  // 0065A3C4 mov eax, [eax]
    Push(c, c.eax);  // 0065A3C6 push eax
    Push(c, 0xE2A210CFu);  // 0065A3C7 push 0xE2A210CF
    Push(c, c.esi);  // 0065A3CC push esi
    CallAt(c, R32(0x9221C0u), 0x0065A3D3);  // 0065A3CD call [0x009221C0]
    c.esp = c.esp + 0x28u;  // 0065A3D3 add esp, 0x28
    c.ecx = c.esp + 0x10u;  // 0065A3D6 lea ecx, [esp+0x10]
    W32(c.esp + 0x40u, 0xFFFFFFFFu);  // 0065A3DA mov dword ptr [esp+0x40], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0065A3E7);  // 0065A3E2 call 0x0011D640
    Push(c, c.ecx);  // 0065A3E7 push ecx
    c.ecx = c.esp;  // 0065A3E8 mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 0065A3EA mov [esp+0x28], esp
    Push(c, 0x810440u);  // 0065A3EE push 0x810440
    CallAt(c, 0x0011EB50, 0x0065A3F8);  // 0065A3F3 call 0x0011EB50
    c.edx = c.esp + 0x28u;  // 0065A3F8 lea edx, [esp+0x28]
    Push(c, c.edx);  // 0065A3FC push edx
    CallAt(c, 0x001AA3B0, 0x0065A402);  // 0065A3FD call 0x001AA3B0
    c.ecx = R32(0x921F04u);  // 0065A402 mov ecx, [0x00921F04]
    c.ecx = R32(c.ecx + 0x7F8u);  // 0065A408 mov ecx, [ecx+0x7F8]
    Push(c, c.eax);  // 0065A40E push eax
    Push(c, c.ecx);  // 0065A40F push ecx
    CallAt(c, R32(0x922618u), 0x0065A416);  // 0065A410 call [0x00922618]
    c.eax = R32(0x921F04u);  // 0065A416 mov eax, [0x00921F04]
    c.esp = c.esp + 0x10u;  // 0065A41B add esp, 0x10
    if (c.eax != c.ebp) {  // 0065A420 jz 0x0065A427
        c.eax = c.eax + 0x4u;  // 0065A422 add eax, 0x04
        goto loc_0065A429;  // 0065A425 jmp 0x0065A429
    }
    c.eax = 0u;  // 0065A427 xor eax, eax
loc_0065A429:
    c.eax = R32(c.eax);  // 0065A429 mov eax, [eax]
    Push(c, 0xEFE3B1C7u);  // 0065A42B push 0xEFE3B1C7
    Push(c, c.eax);  // 0065A430 push eax
    CallAt(c, R32(0x9221A4u), 0x0065A437);  // 0065A431 call [0x009221A4]
    c.edx = R32(0x921F04u);  // 0065A437 mov edx, [0x00921F04]
    c.esp = c.esp + 0x8u;  // 0065A43D add esp, 0x08
    W32(c.edx + 0x938u, c.ebp);  // 0065A440 mov [edx+0x938], ebp
    W32(c.esp + 0x2Cu, c.ebp);  // 0065A446 mov [esp+0x2C], ebp
    W32(c.esp + 0x30u, c.ebp);  // 0065A44A mov [esp+0x30], ebp
    W32(c.esp + 0x34u, c.ebp);  // 0065A44E mov [esp+0x34], ebp
    c.eax = R32(0x921F04u);  // 0065A452 mov eax, [0x00921F04]
    ua = c.eax; ub = c.ebp;
    c.edi = 0x1u;  // 0065A459 mov edi, 0x01
    W32(c.esp + 0x40u, c.edi);  // 0065A45E mov [esp+0x40], edi
    W32(c.esp + 0x14u, 0x620D20u);  // 0065A462 mov dword ptr [esp+0x14], 0x620D20
    if (ua != ub) {  // 0065A46A jz 0x0065A471
        c.eax = c.eax + 0x4u;  // 0065A46C add eax, 0x04
        goto loc_0065A473;  // 0065A46F jmp 0x0065A473
    }
    c.eax = 0u;  // 0065A471 xor eax, eax
loc_0065A473:
    c.esi = R32(c.eax);  // 0065A473 mov esi, [eax]
    Push(c, 0xCu);  // 0065A475 push 0x0C
    CallAt(c, R32(0x922928u), 0x0065A47D);  // 0065A477 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0065A47D add esp, 0x04
    if (c.eax != c.ebp) {  // 0065A482 jz 0x0065A496
        W32(c.eax, 0x7F5BA0u);  // 0065A484 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6592F0u);  // 0065A48A mov dword ptr [eax+0x04], 0x6592F0
        W32(c.eax + 0x8u, c.esi);  // 0065A491 mov [eax+0x08], esi
        goto loc_0065A498;  // 0065A494 jmp 0x0065A498
    }
    c.eax = 0u;  // 0065A496 xor eax, eax
loc_0065A498:
    Push(c, c.ebp);  // 0065A498 push ebp
    Push(c, c.eax);  // 0065A499 push eax
    Push(c, c.esi);  // 0065A49A push esi
    Push(c, c.ebp);  // 0065A49B push ebp
    Push(c, c.ebp);  // 0065A49C push ebp
    Push(c, c.ebp);  // 0065A49D push ebp
    CallAt(c, R32(0x92216Cu), 0x0065A4A4);  // 0065A49E call [0x0092216C]
    c.eax = R32(0x921F04u);  // 0065A4A4 mov eax, [0x00921F04]
    W32(c.eax + 0x91Cu, c.edi);  // 0065A4A9 mov [eax+0x91C], edi
    c.eax = R32(0x921F04u);  // 0065A4AF mov eax, [0x00921F04]
    c.esp = c.esp + 0x18u;  // 0065A4B4 add esp, 0x18
    if (c.eax != c.ebp) {  // 0065A4B9 jz 0x0065A4C0
        c.eax = c.eax + 0x4u;  // 0065A4BB add eax, 0x04
        goto loc_0065A4C2;  // 0065A4BE jmp 0x0065A4C2
    }
    c.eax = 0u;  // 0065A4C0 xor eax, eax
loc_0065A4C2:
    c.esi = R32(c.eax);  // 0065A4C2 mov esi, [eax]
    Push(c, 0xCu);  // 0065A4C4 push 0x0C
    CallAt(c, R32(0x922928u), 0x0065A4CC);  // 0065A4C6 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0065A4CC add esp, 0x04
    if (c.eax != c.ebp) {  // 0065A4D1 jz 0x0065A4E5
        W32(c.eax, 0x7F5BA0u);  // 0065A4D3 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x62BCE0u);  // 0065A4D9 mov dword ptr [eax+0x04], 0x62BCE0
        W32(c.eax + 0x8u, c.esi);  // 0065A4E0 mov [eax+0x08], esi
        goto loc_0065A4E7;  // 0065A4E3 jmp 0x0065A4E7
    }
    c.eax = 0u;  // 0065A4E5 xor eax, eax
loc_0065A4E7:
    Push(c, c.ebp);  // 0065A4E7 push ebp
    Push(c, c.eax);  // 0065A4E8 push eax
    Push(c, c.esi);  // 0065A4E9 push esi
    Push(c, c.ebp);  // 0065A4EA push ebp
    Push(c, c.ebp);  // 0065A4EB push ebp
    Push(c, c.ebp);  // 0065A4EC push ebp
    CallAt(c, R32(0x92216Cu), 0x0065A4F3);  // 0065A4ED call [0x0092216C]
    c.eax = R32(0x921F04u);  // 0065A4F3 mov eax, [0x00921F04]
    c.esp = c.esp + 0x18u;  // 0065A4F8 add esp, 0x18
    if (c.eax != c.ebp) {  // 0065A4FD jz 0x0065A504
        c.eax = c.eax + 0x4u;  // 0065A4FF add eax, 0x04
        goto loc_0065A506;  // 0065A502 jmp 0x0065A506
    }
    c.eax = 0u;  // 0065A504 xor eax, eax
loc_0065A506:
    c.esi = R32(c.eax);  // 0065A506 mov esi, [eax]
    Push(c, 0xCu);  // 0065A508 push 0x0C
    CallAt(c, R32(0x922928u), 0x0065A510);  // 0065A50A call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0065A510 add esp, 0x04
    if (c.eax != c.ebp) {  // 0065A515 jz 0x0065A529
        W32(c.eax, 0x7F5BA0u);  // 0065A517 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x62BEF0u);  // 0065A51D mov dword ptr [eax+0x04], 0x62BEF0
        W32(c.eax + 0x8u, c.esi);  // 0065A524 mov [eax+0x08], esi
        goto loc_0065A52B;  // 0065A527 jmp 0x0065A52B
    }
    c.eax = 0u;  // 0065A529 xor eax, eax
loc_0065A52B:
    Push(c, c.ebp);  // 0065A52B push ebp
    Push(c, c.eax);  // 0065A52C push eax
    Push(c, c.esi);  // 0065A52D push esi
    Push(c, c.ebp);  // 0065A52E push ebp
    Push(c, c.ebp);  // 0065A52F push ebp
    Push(c, c.ebp);  // 0065A530 push ebp
    CallAt(c, R32(0x92216Cu), 0x0065A537);  // 0065A531 call [0x0092216C]
    c.eax = R32(0x921F04u);  // 0065A537 mov eax, [0x00921F04]
    c.esp = c.esp + 0x18u;  // 0065A53C add esp, 0x18
    if (c.eax != c.ebp) {  // 0065A541 jz 0x0065A548
        c.edi = c.eax + 0x4u;  // 0065A543 lea edi, [eax+0x04]
        goto loc_0065A54A;  // 0065A546 jmp 0x0065A54A
    }
    c.edi = 0u;  // 0065A548 xor edi, edi
loc_0065A54A:
    Push(c, 0x80ED04u);  // 0065A54A push 0x80ED04
    c.ecx = c.esp + 0x28u;  // 0065A54F lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x0065A558);  // 0065A553 call 0x0011EB50
    c.esi = c.eax;  // 0065A558 mov esi, eax
    c.ebx = 0x2u;  // 0065A55A mov ebx, 0x02
    Push(c, 0x8131C0u);  // 0065A55F push 0x8131C0
    c.ecx = c.esp + 0x24u;  // 0065A564 lea ecx, [esp+0x24]
    W8(c.esp + 0x44u, uint8_t((c.ebx & 0xFF)));  // 0065A568 mov byte ptr [esp+0x44], bl
    CallAt(c, 0x0011EB50, 0x0065A571);  // 0065A56C call 0x0011EB50
    LoadSS(c, 0, R32(0x83EB24u));  // 0065A571 movss xmm0, dword ptr [0x0083EB24]
    c.ecx = c.esp + 0x14u;  // 0065A579 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0065A57D push ecx
    c.edx = c.esp + 0x14u;  // 0065A57E lea edx, [esp+0x14]
    Push(c, c.edx);  // 0065A582 push edx
    Push(c, c.esi);  // 0065A583 push esi
    c.ecx = c.esp + 0x24u;  // 0065A584 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0065A588 push ecx
    c.edx = c.esp + 0x2Cu;  // 0065A589 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 0065A58D push edx
    Push(c, c.eax);  // 0065A58E push eax
    Push(c, c.ecx);  // 0065A58F push ecx
    c.ecx = R32(c.edi);  // 0065A590 mov ecx, [edi]
    c.eax = c.esp;  // 0065A592 mov eax, esp
    W32(c.esp + 0x44u, c.esp);  // 0065A594 mov [esp+0x44], esp
    Push(c, 0x14C5A0u);  // 0065A598 push 0x14C5A0
    Push(c, c.ebp);  // 0065A59D push ebp
    Push(c, c.ebp);  // 0065A59E push ebp
    Push(c, c.ebp);  // 0065A59F push ebp
    Push(c, c.ebp);  // 0065A5A0 push ebp
    W8(c.esp + 0x70u, uint8_t(0x3u));  // 0065A5A1 mov byte ptr [esp+0x70], 0x03
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0065A5A6 movss [esp+0x40], xmm0
    W32(c.esp + 0x48u, 0x5u);  // 0065A5AC mov dword ptr [esp+0x48], 0x05
    W32(c.esp + 0x4Cu, c.ebx);  // 0065A5B4 mov [esp+0x4C], ebx
    W32(c.eax, c.ecx);  // 0065A5B8 mov [eax], ecx
    CallAt(c, 0x00660320, 0x0065A5BF);  // 0065A5BA call 0x00660320
    c.esp = c.esp + 0x30u;  // 0065A5BF add esp, 0x30
    c.ecx = c.esp + 0x20u;  // 0065A5C2 lea ecx, [esp+0x20]
    W8(c.esp + 0x40u, uint8_t((c.ebx & 0xFF)));  // 0065A5C6 mov byte ptr [esp+0x40], bl
    CallAt(c, 0x0011D640, 0x0065A5CF);  // 0065A5CA call 0x0011D640
    c.ecx = c.esp + 0x24u;  // 0065A5CF lea ecx, [esp+0x24]
    W8(c.esp + 0x40u, uint8_t(0x1u));  // 0065A5D3 mov byte ptr [esp+0x40], 0x01
    CallAt(c, 0x0011D640, 0x0065A5DD);  // 0065A5D8 call 0x0011D640
    c.edx = R32(0x921F04u);  // 0065A5DD mov edx, [0x00921F04]
    Push(c, 0x83AD18u);  // 0065A5E3 push 0x83AD18
    Push(c, c.ecx);  // 0065A5E8 push ecx
    c.ecx = R32(c.edx + 0x958u);  // 0065A5E9 mov ecx, [edx+0x958]
    c.eax = c.esp;  // 0065A5EF mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 0065A5F1 mov [esp+0x30], esp
    W32(c.eax, c.ecx);  // 0065A5F5 mov [eax], ecx
    CallAt(c, 0x0011E750, 0x0065A5FC);  // 0065A5F7 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 0065A5FC add esp, 0x08
    Push(c, 0x8131B0u);  // 0065A5FF push 0x8131B0
    c.ecx = c.esp + 0x14u;  // 0065A604 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0065A60D);  // 0065A608 call 0x0011EB50
    Push(c, 0x83AA58u);  // 0065A60D push 0x83AA58
    Push(c, c.ecx);  // 0065A612 push ecx
    W32(c.esp + 0x30u, c.esp);  // 0065A613 mov [esp+0x30], esp
    c.esi = c.esp;  // 0065A617 mov esi, esp
    Push(c, c.ebp);  // 0065A619 push ebp
    Push(c, c.ebp);  // 0065A61A push ebp
    Push(c, c.ebp);  // 0065A61B push ebp
    c.edx = c.esp + 0x24u;  // 0065A61C lea edx, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 0065A620 push 0xD786B4C
    Push(c, c.edx);  // 0065A625 push edx
    W8(c.esp + 0x5Cu, uint8_t(0x4u));  // 0065A626 mov byte ptr [esp+0x5C], 0x04
    CallAt(c, R32(0x9221C4u), 0x0065A631);  // 0065A62B call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0065A631 add esp, 0x14
    W32(c.esi, c.eax);  // 0065A634 mov [esi], eax
    CallAt(c, 0x0011E750, 0x0065A63B);  // 0065A636 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 0065A63B add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 0065A63E lea ecx, [esp+0x10]
    W8(c.esp + 0x40u, uint8_t(0x1u));  // 0065A642 mov byte ptr [esp+0x40], 0x01
    CallAt(c, 0x0011D640, 0x0065A64C);  // 0065A647 call 0x0011D640
    c.eax = R32(0x921F04u);  // 0065A64C mov eax, [0x00921F04]
    c.ecx = R32(c.eax + 0x8B8u);  // 0065A651 mov ecx, [eax+0x8B8]
    Push(c, c.ecx);  // 0065A657 push ecx
    CallAt(c, R32(0x922214u), 0x0065A65E);  // 0065A658 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0065A65E add esp, 0x04
    if (c.eax == 0) goto loc_0065A6F1;  // 0065A663 jz 0x0065A6F1
    c.edx = R32(0x921F04u);  // 0065A669 mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x8B8u);  // 0065A66F mov eax, [edx+0x8B8]
    Push(c, c.eax);  // 0065A675 push eax
    CallAt(c, R32(0x922210u), 0x0065A67C);  // 0065A676 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 0065A67C add esp, 0x04
    if (c.eax == 0) goto loc_0065A6F1;  // 0065A681 jz 0x0065A6F1
    Push(c, 0x813194u);  // 0065A683 push 0x813194
    c.ecx = c.esp + 0x14u;  // 0065A688 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0065A691);  // 0065A68C call 0x0011EB50
    c.eax = R32(0x921F04u);  // 0065A691 mov eax, [0x00921F04]
    c.eax = R32(c.eax + 0x8B8u);  // 0065A696 mov eax, [eax+0x8B8]
    Push(c, c.ebp);  // 0065A69C push ebp
    Push(c, 0x87C3B29Fu);  // 0065A69D push 0x87C3B29F
    c.ecx = c.esp + 0x18u;  // 0065A6A2 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0065A6A6 push ecx
    Push(c, c.eax);  // 0065A6A7 push eax
    W8(c.esp + 0x50u, uint8_t(0x5u));  // 0065A6A8 mov byte ptr [esp+0x50], 0x05
    CallAt(c, R32(0x92220Cu), 0x0065A6B3);  // 0065A6AD call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0065A6B3 add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    c.ecx = c.esp + 0x10u;  // 0065A6B9 lea ecx, [esp+0x10]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 0065A6BD setnz bl
    W8(c.esp + 0x40u, uint8_t(0x1u));  // 0065A6C0 mov byte ptr [esp+0x40], 0x01
    CallAt(c, 0x0011D640, 0x0065A6CA);  // 0065A6C5 call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_0065A6F1;  // 0065A6CC jz 0x0065A6F1
    c.edx = R32(0x921F04u);  // 0065A6CE mov edx, [0x00921F04]
    c.eax = 0x87C3B29Fu;  // 0065A6D4 mov eax, 0x87C3B29F
    Push(c, c.eax);  // 0065A6D9 push eax
    Push(c, c.ecx);  // 0065A6DA push ecx
    c.ecx = R32(c.edx + 0x8B8u);  // 0065A6DB mov ecx, [edx+0x8B8]
    c.eax = c.esp;  // 0065A6E1 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 0065A6E3 mov [esp+0x30], esp
    W32(c.eax, c.ecx);  // 0065A6E7 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0065A6EE);  // 0065A6E9 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0065A6EE add esp, 0x08
loc_0065A6F1:
    Push(c, 0x813178u);  // 0065A6F1 push 0x813178
    c.ecx = c.esp + 0x14u;  // 0065A6F6 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0065A6FF);  // 0065A6FA call 0x0011EB50
    c.edx = R32(0x921F04u);  // 0065A6FF mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x854u);  // 0065A705 mov eax, [edx+0x854]
    Push(c, c.ebp);  // 0065A70B push ebp
    Push(c, 0x87C3B29Fu);  // 0065A70C push 0x87C3B29F
    c.ecx = c.esp + 0x18u;  // 0065A711 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0065A715 push ecx
    Push(c, c.eax);  // 0065A716 push eax
    W8(c.esp + 0x50u, uint8_t(0x6u));  // 0065A717 mov byte ptr [esp+0x50], 0x06
    CallAt(c, R32(0x92220Cu), 0x0065A722);  // 0065A71C call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0065A722 add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    c.ecx = c.esp + 0x10u;  // 0065A728 lea ecx, [esp+0x10]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 0065A72C setnz bl
    W8(c.esp + 0x40u, uint8_t(0x1u));  // 0065A72F mov byte ptr [esp+0x40], 0x01
    CallAt(c, 0x0011D640, 0x0065A739);  // 0065A734 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 0065A73B jz 0x0065A760
        c.edx = R32(0x921F04u);  // 0065A73D mov edx, [0x00921F04]
        c.eax = 0x87C3B29Fu;  // 0065A743 mov eax, 0x87C3B29F
        Push(c, c.eax);  // 0065A748 push eax
        Push(c, c.ecx);  // 0065A749 push ecx
        c.ecx = R32(c.edx + 0x854u);  // 0065A74A mov ecx, [edx+0x854]
        c.eax = c.esp;  // 0065A750 mov eax, esp
        W32(c.esp + 0x30u, c.esp);  // 0065A752 mov [esp+0x30], esp
        W32(c.eax, c.ecx);  // 0065A756 mov [eax], ecx
        CallAt(c, 0x0011E570, 0x0065A75D);  // 0065A758 call 0x0011E570
        c.esp = c.esp + 0x8u;  // 0065A75D add esp, 0x08
    }
    Push(c, 0x81315Cu);  // 0065A760 push 0x81315C
    c.ecx = c.esp + 0x14u;  // 0065A765 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0065A76E);  // 0065A769 call 0x0011EB50
    c.edx = R32(0x921F04u);  // 0065A76E mov edx, [0x00921F04]
    c.eax = R32(c.edx + 0x880u);  // 0065A774 mov eax, [edx+0x880]
    Push(c, c.ebp);  // 0065A77A push ebp
    Push(c, 0x87C3B29Fu);  // 0065A77B push 0x87C3B29F
    c.ecx = c.esp + 0x18u;  // 0065A780 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0065A784 push ecx
    Push(c, c.eax);  // 0065A785 push eax
    W8(c.esp + 0x50u, uint8_t(0x7u));  // 0065A786 mov byte ptr [esp+0x50], 0x07
    CallAt(c, R32(0x92220Cu), 0x0065A791);  // 0065A78B call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0065A791 add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    c.ecx = c.esp + 0x10u;  // 0065A797 lea ecx, [esp+0x10]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 0065A79B setnz bl
    W8(c.esp + 0x40u, uint8_t(0x1u));  // 0065A79E mov byte ptr [esp+0x40], 0x01
    CallAt(c, 0x0011D640, 0x0065A7A8);  // 0065A7A3 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 0065A7AA jz 0x0065A7CF
        c.edx = R32(0x921F04u);  // 0065A7AC mov edx, [0x00921F04]
        c.eax = 0x87C3B29Fu;  // 0065A7B2 mov eax, 0x87C3B29F
        Push(c, c.eax);  // 0065A7B7 push eax
        Push(c, c.ecx);  // 0065A7B8 push ecx
        c.ecx = R32(c.edx + 0x880u);  // 0065A7B9 mov ecx, [edx+0x880]
        c.eax = c.esp;  // 0065A7BF mov eax, esp
        W32(c.esp + 0x30u, c.esp);  // 0065A7C1 mov [esp+0x30], esp
        W32(c.eax, c.ecx);  // 0065A7C5 mov [eax], ecx
        CallAt(c, 0x0011E570, 0x0065A7CC);  // 0065A7C7 call 0x0011E570
        c.esp = c.esp + 0x8u;  // 0065A7CC add esp, 0x08
    }
    c.eax = R32(0x921F04u);  // 0065A7CF mov eax, [0x00921F04]
    if (c.eax != c.ebp) {  // 0065A7D6 jz 0x0065A7DD
        c.esi = c.eax + 0x4u;  // 0065A7D8 lea esi, [eax+0x04]
        goto loc_0065A7DF;  // 0065A7DB jmp 0x0065A7DF
    }
    c.esi = 0u;  // 0065A7DD xor esi, esi
loc_0065A7DF:
    c.edx = c.esp + 0x28u;  // 0065A7DF lea edx, [esp+0x28]
    Push(c, 0x80F264u);  // 0065A7E3 push 0x80F264
    Push(c, c.edx);  // 0065A7E8 push edx
    CallAt(c, 0x0011D890, 0x0065A7EE);  // 0065A7E9 call 0x0011D890
    c.eax = R32(c.eax);  // 0065A7EE mov eax, [eax]
    c.ecx = R32(c.esi);  // 0065A7F0 mov ecx, [esi]
    Push(c, c.eax);  // 0065A7F2 push eax
    Push(c, c.ecx);  // 0065A7F3 push ecx
    CallAt(c, R32(0x9221A4u), 0x0065A7FA);  // 0065A7F4 call [0x009221A4]
    Push(c, 0x3DCCCCCDu);  // 0065A7FA push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x0065A804);  // 0065A7FF call 0x0011E4F0
    c.eax = R32(0x921F04u);  // 0065A804 mov eax, [0x00921F04]
    c.esp = c.esp + 0x14u;  // 0065A809 add esp, 0x14
    if (c.eax != c.ebp) {  // 0065A80E jz 0x0065A815
        c.esi = c.eax + 0x4u;  // 0065A810 lea esi, [eax+0x04]
        goto loc_0065A817;  // 0065A813 jmp 0x0065A817
    }
    c.esi = 0u;  // 0065A815 xor esi, esi
loc_0065A817:
    c.eax = c.esp + 0x28u;  // 0065A817 lea eax, [esp+0x28]
    Push(c, 0x80F244u);  // 0065A81B push 0x80F244
    Push(c, c.eax);  // 0065A820 push eax
    CallAt(c, 0x0011D890, 0x0065A826);  // 0065A821 call 0x0011D890
    c.eax = R32(c.eax);  // 0065A826 mov eax, [eax]
    c.ecx = R32(c.esi);  // 0065A828 mov ecx, [esi]
    Push(c, c.eax);  // 0065A82A push eax
    Push(c, c.ecx);  // 0065A82B push ecx
    CallAt(c, R32(0x9221A4u), 0x0065A832);  // 0065A82C call [0x009221A4]
    c.eax = R32(0x921F04u);  // 0065A832 mov eax, [0x00921F04]
    c.esp = c.esp + 0x10u;  // 0065A837 add esp, 0x10
    if (c.eax != c.ebp) {  // 0065A83C jz 0x0065A843
        c.eax = c.eax + 0x4u;  // 0065A83E add eax, 0x04
        goto loc_0065A845;  // 0065A841 jmp 0x0065A845
    }
    c.eax = 0u;  // 0065A843 xor eax, eax
loc_0065A845:
    c.esi = R32(c.eax);  // 0065A845 mov esi, [eax]
    Push(c, 0xCu);  // 0065A847 push 0x0C
    CallAt(c, R32(0x922928u), 0x0065A84F);  // 0065A849 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0065A84F add esp, 0x04
    if (c.eax != c.ebp) {  // 0065A854 jz 0x0065A868
        W32(c.eax, 0x7F5BA0u);  // 0065A856 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x658650u);  // 0065A85C mov dword ptr [eax+0x04], 0x658650
        W32(c.eax + 0x8u, c.esi);  // 0065A863 mov [eax+0x08], esi
        goto loc_0065A86A;  // 0065A866 jmp 0x0065A86A
    }
    c.eax = 0u;  // 0065A868 xor eax, eax
loc_0065A86A:
    Push(c, c.ebp);  // 0065A86A push ebp
    Push(c, c.eax);  // 0065A86B push eax
    Push(c, c.esi);  // 0065A86C push esi
    Push(c, c.ebp);  // 0065A86D push ebp
    Push(c, c.ebp);  // 0065A86E push ebp
    Push(c, c.ebp);  // 0065A86F push ebp
    CallAt(c, R32(0x92216Cu), 0x0065A876);  // 0065A870 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0065A876 add esp, 0x18
    Push(c, 0x813140u);  // 0065A879 push 0x813140
    c.ecx = c.esp + 0x14u;  // 0065A87E lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0065A887);  // 0065A882 call 0x0011EB50
    c.ecx = R32(0x921F04u);  // 0065A887 mov ecx, [0x00921F04]
    c.eax = R32(c.ecx + 0x960u);  // 0065A88D mov eax, [ecx+0x960]
    Push(c, c.ebp);  // 0065A893 push ebp
    Push(c, 0x87C3B29Fu);  // 0065A894 push 0x87C3B29F
    c.edx = c.esp + 0x18u;  // 0065A899 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0065A89D push edx
    Push(c, c.eax);  // 0065A89E push eax
    W8(c.esp + 0x50u, uint8_t(0x8u));  // 0065A89F mov byte ptr [esp+0x50], 0x08
    CallAt(c, R32(0x92220Cu), 0x0065A8AA);  // 0065A8A4 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0065A8AA add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    c.ecx = c.esp + 0x10u;  // 0065A8B0 lea ecx, [esp+0x10]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 0065A8B4 setnz bl
    W8(c.esp + 0x40u, uint8_t(0x1u));  // 0065A8B7 mov byte ptr [esp+0x40], 0x01
    CallAt(c, 0x0011D640, 0x0065A8C1);  // 0065A8BC call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 0065A8C3 jz 0x0065A8E8
        c.eax = 0x87C3B29Fu;  // 0065A8C5 mov eax, 0x87C3B29F
        Push(c, c.eax);  // 0065A8CA push eax
        Push(c, c.ecx);  // 0065A8CB push ecx
        c.ecx = R32(0x921F04u);  // 0065A8CC mov ecx, [0x00921F04]
        c.edx = R32(c.ecx + 0x960u);  // 0065A8D2 mov edx, [ecx+0x960]
        c.eax = c.esp;  // 0065A8D8 mov eax, esp
        W32(c.esp + 0x30u, c.esp);  // 0065A8DA mov [esp+0x30], esp
        W32(c.eax, c.edx);  // 0065A8DE mov [eax], edx
        CallAt(c, 0x0011E570, 0x0065A8E5);  // 0065A8E0 call 0x0011E570
        c.esp = c.esp + 0x8u;  // 0065A8E5 add esp, 0x08
    }
    Push(c, 0x813124u);  // 0065A8E8 push 0x813124
    c.ecx = c.esp + 0x14u;  // 0065A8ED lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0065A8F6);  // 0065A8F1 call 0x0011EB50
    c.eax = R32(0x921F04u);  // 0065A8F6 mov eax, [0x00921F04]
    c.eax = R32(c.eax + 0x958u);  // 0065A8FB mov eax, [eax+0x958]
    Push(c, c.ebp);  // 0065A901 push ebp
    Push(c, 0x87C3B29Fu);  // 0065A902 push 0x87C3B29F
    c.ecx = c.esp + 0x18u;  // 0065A907 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0065A90B push ecx
    Push(c, c.eax);  // 0065A90C push eax
    W8(c.esp + 0x50u, uint8_t(0x9u));  // 0065A90D mov byte ptr [esp+0x50], 0x09
    CallAt(c, R32(0x92220Cu), 0x0065A918);  // 0065A912 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0065A918 add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    c.ecx = c.esp + 0x10u;  // 0065A91E lea ecx, [esp+0x10]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 0065A922 setnz bl
    W8(c.esp + 0x40u, uint8_t(0x1u));  // 0065A925 mov byte ptr [esp+0x40], 0x01
    CallAt(c, 0x0011D640, 0x0065A92F);  // 0065A92A call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 0065A931 jz 0x0065A956
        c.edx = R32(0x921F04u);  // 0065A933 mov edx, [0x00921F04]
        c.eax = 0x87C3B29Fu;  // 0065A939 mov eax, 0x87C3B29F
        Push(c, c.eax);  // 0065A93E push eax
        Push(c, c.ecx);  // 0065A93F push ecx
        c.ecx = R32(c.edx + 0x958u);  // 0065A940 mov ecx, [edx+0x958]
        c.eax = c.esp;  // 0065A946 mov eax, esp
        W32(c.esp + 0x30u, c.esp);  // 0065A948 mov [esp+0x30], esp
        W32(c.eax, c.ecx);  // 0065A94C mov [eax], ecx
        CallAt(c, 0x0011E570, 0x0065A953);  // 0065A94E call 0x0011E570
        c.esp = c.esp + 0x8u;  // 0065A953 add esp, 0x08
    }
    Push(c, 0x8131ECu);  // 0065A956 push 0x8131EC
    c.ecx = c.esp + 0x18u;  // 0065A95B lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0065A964);  // 0065A95F call 0x0011EB50
    Push(c, c.ebp);  // 0065A964 push ebp
    Push(c, c.ebp);  // 0065A965 push ebp
    Push(c, c.ebp);  // 0065A966 push ebp
    c.edx = c.esp + 0x20u;  // 0065A967 lea edx, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 0065A96B push 0xD786B4C
    Push(c, c.edx);  // 0065A970 push edx
    W8(c.esp + 0x54u, uint8_t(0xAu));  // 0065A971 mov byte ptr [esp+0x54], 0x0A
    CallAt(c, R32(0x9221C4u), 0x0065A97C);  // 0065A976 call [0x009221C4]
    Push(c, 0xCu);  // 0065A97C push 0x0C
    c.esi = c.eax;  // 0065A97E mov esi, eax
    CallAt(c, R32(0x922928u), 0x0065A986);  // 0065A980 call [0x00922928]
    c.esp = c.esp + 0x18u;  // 0065A986 add esp, 0x18
    if (c.eax != c.ebp) {  // 0065A98B jz 0x0065A99F
        W32(c.eax, 0x7F5BA0u);  // 0065A98D mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x608450u);  // 0065A993 mov dword ptr [eax+0x04], 0x608450
        W32(c.eax + 0x8u, c.esi);  // 0065A99A mov [eax+0x08], esi
        goto loc_0065A9A1;  // 0065A99D jmp 0x0065A9A1
    }
    c.eax = 0u;  // 0065A99F xor eax, eax
loc_0065A9A1:
    Push(c, c.ebp);  // 0065A9A1 push ebp
    Push(c, c.eax);  // 0065A9A2 push eax
    Push(c, c.esi);  // 0065A9A3 push esi
    Push(c, c.ebp);  // 0065A9A4 push ebp
    Push(c, c.ebp);  // 0065A9A5 push ebp
    Push(c, c.ebp);  // 0065A9A6 push ebp
    CallAt(c, R32(0x92216Cu), 0x0065A9AD);  // 0065A9A7 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0065A9AD add esp, 0x18
    c.ecx = c.esp + 0x14u;  // 0065A9B0 lea ecx, [esp+0x14]
    W8(c.esp + 0x40u, uint8_t(0x1u));  // 0065A9B4 mov byte ptr [esp+0x40], 0x01
    CallAt(c, 0x0011D640, 0x0065A9BE);  // 0065A9B9 call 0x0011D640
    c.ecx = R32(c.esp + 0x38u);  // 0065A9BE mov ecx, [esp+0x38]
    c.edi = Pop(c);  // 0065A9C2 pop edi
    c.esi = Pop(c);  // 0065A9C3 pop esi
    c.ebp = Pop(c);  // 0065A9C4 pop ebp
    W32(c.fs_base, c.ecx);  // 0065A9C5 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0065A9CC pop ebx
    c.esp = c.esp + 0x34u;  // 0065A9CD add esp, 0x34
    return Ret(c);  // 0065A9D0 ret
}

// BroLvl_pianlupo_StartLocation (0065CE10): calls BroLvl_pianlupo_DynArray_ReserveString_PROLOGUE_FindZone, the script interface's GScr_GetEntArray ("start_loc"), the script interface's ScrEnt_GetOrigin, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_WaitTill, the script interface's ScrEnt_SetAnimname ("tag_player"), the script interface's GScr_LinkTo, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetEntArray ("ev1_deserter"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, BroLvl_pianlupo_AaTruckStart, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_WaitExact, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_FindZone ("piano_lupo_bunkers"), the script interface's GameApi_SetFloat34AndBump, the script interface's GScr_FindZone ("piano_lupo_bunkers"), the script interface's GScr_ZoneClearField34, the script interface's GScr_FindZone ("piano_lupo_ruins"), the script interface's GameApi_SetFloat34AndBump, the script interface's GScr_FindZone ("piano_lupo_ruins"), the script interface's GScr_ZoneClearField34; threads of BroScr_MagicBulletShield, BroLvl_piano_lupo_Ev1SceneAnim, BroLvl_piano_lupo_Ev1Redshirts, BroLvl_piano_lupo_ObjectivesStart; in an SEH frame, its script strings released
void BroLvl_pianlupo_StartLocation(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0065CE10 push 0xFFFFFFFF
    Push(c, 0x358616u);  // 0065CE12 push 0x358616
    c.eax = R32(c.fs_base);  // 0065CE17 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0065CE1D push eax
    W32(c.fs_base, c.esp);  // 0065CE1E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x24u;  // 0065CE25 sub esp, 0x24
    Push(c, c.ebx);  // 0065CE28 push ebx
    Push(c, c.ebp);  // 0065CE29 push ebp
    Push(c, c.esi);  // 0065CE2A push esi
    Push(c, c.edi);  // 0065CE2B push edi
    Push(c, c.ecx);  // 0065CE2C push ecx
    c.eax = c.esp;  // 0065CE2D mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0065CE2F mov [esp+0x14], esp
    W32(c.eax, 0x1u);  // 0065CE33 mov dword ptr [eax], 0x01
    CallAt(c, 0x00627AB0, 0x0065CE3E);  // 0065CE39 call 0x00627AB0
    c.esp = c.esp + 0x4u;  // 0065CE3E add esp, 0x04
    Push(c, 0x8132B8u);  // 0065CE41 push 0x8132B8
    c.ecx = c.esp + 0x14u;  // 0065CE46 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0065CE4F);  // 0065CE4A call 0x0011EB50
    Push(c, 0x0u);  // 0065CE4F push 0x00
    Push(c, 0x0u);  // 0065CE51 push 0x00
    Push(c, 0x0u);  // 0065CE53 push 0x00
    c.eax = c.esp + 0x1Cu;  // 0065CE55 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0065CE59 push 0xD786B4C
    Push(c, c.eax);  // 0065CE5E push eax
    W32(c.esp + 0x50u, 0x0u);  // 0065CE5F mov dword ptr [esp+0x50], 0x00
    CallAt(c, R32(0x9221C4u), 0x0065CE6D);  // 0065CE67 call [0x009221C4]
    c.ebx = c.ebx | 0xFFFFFFFFu;  // 0065CE6D or ebx, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 0065CE70 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0065CE73 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 0065CE77 mov esi, eax
    W32(c.esp + 0x3Cu, c.ebx);  // 0065CE79 mov [esp+0x3C], ebx
    CallAt(c, 0x0011D640, 0x0065CE82);  // 0065CE7D call 0x0011D640
    c.ecx = c.esp + 0x28u;  // 0065CE82 lea ecx, [esp+0x28]
    Push(c, c.esi);  // 0065CE86 push esi
    Push(c, c.ecx);  // 0065CE87 push ecx
    CallAt(c, R32(0x922B20u), 0x0065CE8E);  // 0065CE88 call [0x00922B20]
    c.edx = R32(c.eax);  // 0065CE8E mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 0065CE90 mov ecx, [eax+0x04]
    W32(c.esp + 0x24u, c.edx);  // 0065CE93 mov [esp+0x24], edx
    c.edx = R32(c.eax + 0x8u);  // 0065CE97 mov edx, [eax+0x08]
    c.eax = R32(0x921F04u);  // 0065CE9A mov eax, [0x00921F04]
    LoadSS(c, 2, R32(c.esp + 0x24u));  // 0065CE9F movss xmm2, dword ptr [esp+0x24]
    c.edi = R32(c.eax + 0x7F8u);  // 0065CEA5 mov edi, [eax+0x7F8]
    W32(c.esp + 0x28u, c.ecx);  // 0065CEAB mov [esp+0x28], ecx
    LoadSS(c, 1, R32(c.esp + 0x28u));  // 0065CEAF movss xmm1, dword ptr [esp+0x28]
    W32(c.esp + 0x2Cu, c.edx);  // 0065CEB5 mov [esp+0x2C], edx
    LoadSS(c, 0, R32(c.esp + 0x2Cu));  // 0065CEB9 movss xmm0, dword ptr [esp+0x2C]
    Push(c, 0x18u);  // 0065CEBF push 0x18
    W32(c.esp + 0x28u, c.xmm[2].u[0]);  // 0065CEC1 movss [esp+0x28], xmm2
    W32(c.esp + 0x2Cu, c.xmm[1].u[0]);  // 0065CEC7 movss [esp+0x2C], xmm1
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0065CECD movss [esp+0x30], xmm0
    CallAt(c, R32(0x922928u), 0x0065CED9);  // 0065CED3 call [0x00922928]
    c.esp = c.esp + 0xCu;  // 0065CED9 add esp, 0x0C
    if (c.eax != 0) {  // 0065CEDE jz 0x0065CF09
        c.edx = R32(c.esp + 0x1Cu);  // 0065CEE0 mov edx, [esp+0x1C]
        c.ecx = c.eax + 0xCu;  // 0065CEE4 lea ecx, [eax+0x0C]
        W32(c.eax, 0x7F49E0u);  // 0065CEE7 mov dword ptr [eax], 0x7F49E0
        W32(c.eax + 0x4u, 0x606710u);  // 0065CEED mov dword ptr [eax+0x04], 0x606710
        W32(c.eax + 0x8u, c.edi);  // 0065CEF4 mov [eax+0x08], edi
        W32(c.ecx, c.edx);  // 0065CEF7 mov [ecx], edx
        c.edx = R32(c.esp + 0x20u);  // 0065CEF9 mov edx, [esp+0x20]
        W32(c.ecx + 0x4u, c.edx);  // 0065CEFD mov [ecx+0x04], edx
        c.edx = R32(c.esp + 0x24u);  // 0065CF00 mov edx, [esp+0x24]
        W32(c.ecx + 0x8u, c.edx);  // 0065CF04 mov [ecx+0x08], edx
        goto loc_0065CF0B;  // 0065CF07 jmp 0x0065CF0B
    }
    c.eax = 0u;  // 0065CF09 xor eax, eax
loc_0065CF0B:
    Push(c, 0x0u);  // 0065CF0B push 0x00
    Push(c, c.eax);  // 0065CF0D push eax
    Push(c, c.edi);  // 0065CF0E push edi
    Push(c, 0x0u);  // 0065CF0F push 0x00
    Push(c, 0x0u);  // 0065CF11 push 0x00
    Push(c, 0x0u);  // 0065CF13 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0065CF1B);  // 0065CF15 call [0x0092216C]
    c.eax = R32(0x921F04u);  // 0065CF1B mov eax, [0x00921F04]
    c.esp = c.esp + 0x18u;  // 0065CF20 add esp, 0x18
    if (c.eax != 0) {  // 0065CF25 jz 0x0065CF2C
        c.ecx = c.eax + 0x4u;  // 0065CF27 lea ecx, [eax+0x04]
        goto loc_0065CF2E;  // 0065CF2A jmp 0x0065CF2E
    }
    c.ecx = 0u;  // 0065CF2C xor ecx, ecx
loc_0065CF2E:
    c.eax = 0x15A0EF0u;  // 0065CF2E mov eax, 0x15A0EF0
    Push(c, c.eax);  // 0065CF33 push eax
    Push(c, c.ecx);  // 0065CF34 push ecx
    c.ecx = R32(c.ecx);  // 0065CF35 mov ecx, [ecx]
    c.eax = c.esp;  // 0065CF37 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0065CF39 mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 0065CF3D mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0065CF44);  // 0065CF3F call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0065CF44 add esp, 0x08
    Push(c, 0x838A54u);  // 0065CF47 push 0x838A54
    c.ecx = c.esp + 0x14u;  // 0065CF4C lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0065CF55);  // 0065CF50 call 0x0011EB50
    Push(c, c.ecx);  // 0065CF55 push ecx
    c.edx = c.esp + 0x14u;  // 0065CF56 lea edx, [esp+0x14]
    c.ecx = c.esp;  // 0065CF5A mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0065CF5C mov [esp+0x1C], esp
    Push(c, c.edx);  // 0065CF60 push edx
    W32(c.esp + 0x44u, 0x1u);  // 0065CF61 mov dword ptr [esp+0x44], 0x01
    CallAt(c, 0x0011D5E0, 0x0065CF6E);  // 0065CF69 call 0x0011D5E0
    Push(c, c.esi);  // 0065CF6E push esi
    CallAt(c, R32(0x922C44u), 0x0065CF75);  // 0065CF6F call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 0065CF75 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 0065CF78 lea ecx, [esp+0x10]
    W32(c.esp + 0x3Cu, c.ebx);  // 0065CF7C mov [esp+0x3C], ebx
    CallAt(c, 0x0011D640, 0x0065CF85);  // 0065CF80 call 0x0011D640
    c.eax = R32(0x921F04u);  // 0065CF85 mov eax, [0x00921F04]
    c.eax = R32(c.eax + 0x7F8u);  // 0065CF8A mov eax, [eax+0x7F8]
    Push(c, c.esi);  // 0065CF90 push esi
    Push(c, c.eax);  // 0065CF91 push eax
    CallAt(c, R32(0x9224FCu), 0x0065CF98);  // 0065CF92 call [0x009224FC]
    c.eax = R32(0x922EC0u);  // 0065CF98 mov eax, [0x00922EC0]
    c.ecx = R32(0x921F04u);  // 0065CF9D mov ecx, [0x00921F04]
    LoadSS(c, 0, R32(0x922EACu));  // 0065CFA3 movss xmm0, dword ptr [0x00922EAC]
    c.esi = R32(c.ecx + 0x8B8u);  // 0065CFAB mov esi, [ecx+0x8B8]
    Push(c, 0x1Cu);  // 0065CFB1 push 0x1C
    c.edi = c.eax;  // 0065CFB3 mov edi, eax
    c.ebx = c.eax;  // 0065CFB5 mov ebx, eax
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0065CFB7 movss [esp+0x1C], xmm0
    c.ebp = c.eax;  // 0065CFBD mov ebp, eax
    CallAt(c, R32(0x922928u), 0x0065CFC5);  // 0065CFBF call [0x00922928]
    c.esp = c.esp + 0xCu;  // 0065CFC5 add esp, 0x0C
    if (c.eax != 0) {  // 0065CFCA jz 0x0065CFEE
        c.edx = R32(c.esp + 0x10u);  // 0065CFCC mov edx, [esp+0x10]
        W32(c.eax, 0x7F49F8u);  // 0065CFD0 mov dword ptr [eax], 0x7F49F8
        W32(c.eax + 0x4u, 0x19BBF0u);  // 0065CFD6 mov dword ptr [eax+0x04], 0x19BBF0
        W32(c.eax + 0x8u, c.esi);  // 0065CFDD mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ebp);  // 0065CFE0 mov [eax+0x0C], ebp
        W32(c.eax + 0x10u, c.edx);  // 0065CFE3 mov [eax+0x10], edx
        W32(c.eax + 0x14u, c.ebx);  // 0065CFE6 mov [eax+0x14], ebx
        W32(c.eax + 0x18u, c.edi);  // 0065CFE9 mov [eax+0x18], edi
        goto loc_0065CFF0;  // 0065CFEC jmp 0x0065CFF0
    }
    c.eax = 0u;  // 0065CFEE xor eax, eax
loc_0065CFF0:
    Push(c, 0x0u);  // 0065CFF0 push 0x00
    Push(c, c.eax);  // 0065CFF2 push eax
    Push(c, c.esi);  // 0065CFF3 push esi
    Push(c, 0x0u);  // 0065CFF4 push 0x00
    Push(c, 0x0u);  // 0065CFF6 push 0x00
    Push(c, 0x0u);  // 0065CFF8 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0065D000);  // 0065CFFA call [0x0092216C]
    c.eax = R32(0x921F04u);  // 0065D000 mov eax, [0x00921F04]
    c.esp = c.esp + 0x18u;  // 0065D005 add esp, 0x18
    if (c.eax != 0) {  // 0065D00A jz 0x0065D011
        c.eax = c.eax + 0x4u;  // 0065D00C add eax, 0x04
        goto loc_0065D013;  // 0065D00F jmp 0x0065D013
    }
    c.eax = 0u;  // 0065D011 xor eax, eax
loc_0065D013:
    c.esi = R32(c.eax);  // 0065D013 mov esi, [eax]
    Push(c, 0xCu);  // 0065D015 push 0x0C
    CallAt(c, R32(0x922928u), 0x0065D01D);  // 0065D017 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0065D01D add esp, 0x04
    if (c.eax != 0) {  // 0065D022 jz 0x0065D036
        W32(c.eax, 0x7F5BA0u);  // 0065D024 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6536B0u);  // 0065D02A mov dword ptr [eax+0x04], 0x6536B0
        W32(c.eax + 0x8u, c.esi);  // 0065D031 mov [eax+0x08], esi
        goto loc_0065D038;  // 0065D034 jmp 0x0065D038
    }
    c.eax = 0u;  // 0065D036 xor eax, eax
loc_0065D038:
    Push(c, 0x0u);  // 0065D038 push 0x00
    Push(c, c.eax);  // 0065D03A push eax
    Push(c, c.esi);  // 0065D03B push esi
    Push(c, 0x0u);  // 0065D03C push 0x00
    Push(c, 0x0u);  // 0065D03E push 0x00
    Push(c, 0x0u);  // 0065D040 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0065D048);  // 0065D042 call [0x0092216C]
    c.eax = R32(0x921F04u);  // 0065D048 mov eax, [0x00921F04]
    c.esp = c.esp + 0x18u;  // 0065D04D add esp, 0x18
    if (c.eax != 0) {  // 0065D052 jz 0x0065D059
        c.eax = c.eax + 0x4u;  // 0065D054 add eax, 0x04
        goto loc_0065D05B;  // 0065D057 jmp 0x0065D05B
    }
    c.eax = 0u;  // 0065D059 xor eax, eax
loc_0065D05B:
    c.esi = R32(c.eax);  // 0065D05B mov esi, [eax]
    Push(c, 0xCu);  // 0065D05D push 0x0C
    CallAt(c, R32(0x922928u), 0x0065D065);  // 0065D05F call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0065D065 add esp, 0x04
    if (c.eax != 0) {  // 0065D06A jz 0x0065D07E
        W32(c.eax, 0x7F5BA0u);  // 0065D06C mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6539A0u);  // 0065D072 mov dword ptr [eax+0x04], 0x6539A0
        W32(c.eax + 0x8u, c.esi);  // 0065D079 mov [eax+0x08], esi
        goto loc_0065D080;  // 0065D07C jmp 0x0065D080
    }
    c.eax = 0u;  // 0065D07E xor eax, eax
loc_0065D080:
    Push(c, 0x0u);  // 0065D080 push 0x00
    Push(c, c.eax);  // 0065D082 push eax
    Push(c, c.esi);  // 0065D083 push esi
    Push(c, 0x0u);  // 0065D084 push 0x00
    Push(c, 0x0u);  // 0065D086 push 0x00
    Push(c, 0x0u);  // 0065D088 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0065D090);  // 0065D08A call [0x0092216C]
    c.eax = R32(0x921F04u);  // 0065D090 mov eax, [0x00921F04]
    c.esp = c.esp + 0x18u;  // 0065D095 add esp, 0x18
    if (c.eax != 0) {  // 0065D09A jz 0x0065D0A1
        c.eax = c.eax + 0x4u;  // 0065D09C add eax, 0x04
        goto loc_0065D0A3;  // 0065D09F jmp 0x0065D0A3
    }
    c.eax = 0u;  // 0065D0A1 xor eax, eax
loc_0065D0A3:
    c.esi = R32(c.eax);  // 0065D0A3 mov esi, [eax]
    Push(c, 0xCu);  // 0065D0A5 push 0x0C
    CallAt(c, R32(0x922928u), 0x0065D0AD);  // 0065D0A7 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0065D0AD add esp, 0x04
    if (c.eax != 0) {  // 0065D0B2 jz 0x0065D0C6
        W32(c.eax, 0x7F5BA0u);  // 0065D0B4 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x644070u);  // 0065D0BA mov dword ptr [eax+0x04], 0x644070
        W32(c.eax + 0x8u, c.esi);  // 0065D0C1 mov [eax+0x08], esi
        goto loc_0065D0C8;  // 0065D0C4 jmp 0x0065D0C8
    }
    c.eax = 0u;  // 0065D0C6 xor eax, eax
loc_0065D0C8:
    Push(c, 0x0u);  // 0065D0C8 push 0x00
    Push(c, c.eax);  // 0065D0CA push eax
    Push(c, c.esi);  // 0065D0CB push esi
    Push(c, 0x0u);  // 0065D0CC push 0x00
    Push(c, 0x0u);  // 0065D0CE push 0x00
    Push(c, 0x0u);  // 0065D0D0 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0065D0D8);  // 0065D0D2 call [0x0092216C]
    c.eax = R32(0x921F04u);  // 0065D0D8 mov eax, [0x00921F04]
    c.esp = c.esp + 0x18u;  // 0065D0DD add esp, 0x18
    if (c.eax != 0) {  // 0065D0E2 jz 0x0065D0E9
        c.eax = c.eax + 0x4u;  // 0065D0E4 add eax, 0x04
        goto loc_0065D0EB;  // 0065D0E7 jmp 0x0065D0EB
    }
    c.eax = 0u;  // 0065D0E9 xor eax, eax
loc_0065D0EB:
    c.esi = R32(c.eax);  // 0065D0EB mov esi, [eax]
    Push(c, 0xCu);  // 0065D0ED push 0x0C
    CallAt(c, R32(0x922928u), 0x0065D0F5);  // 0065D0EF call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0065D0F5 add esp, 0x04
    if (c.eax != 0) {  // 0065D0FA jz 0x0065D10E
        W32(c.eax, 0x7F5BA0u);  // 0065D0FC mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x61B300u);  // 0065D102 mov dword ptr [eax+0x04], 0x61B300
        W32(c.eax + 0x8u, c.esi);  // 0065D109 mov [eax+0x08], esi
        goto loc_0065D110;  // 0065D10C jmp 0x0065D110
    }
    c.eax = 0u;  // 0065D10E xor eax, eax
loc_0065D110:
    Push(c, 0x0u);  // 0065D110 push 0x00
    Push(c, c.eax);  // 0065D112 push eax
    Push(c, c.esi);  // 0065D113 push esi
    Push(c, 0x0u);  // 0065D114 push 0x00
    Push(c, 0x0u);  // 0065D116 push 0x00
    Push(c, 0x0u);  // 0065D118 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0065D120);  // 0065D11A call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0065D120 add esp, 0x18
    Push(c, 0x8132A8u);  // 0065D123 push 0x8132A8
    c.ecx = c.esp + 0x14u;  // 0065D128 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0065D131);  // 0065D12C call 0x0011EB50
    Push(c, 0x0u);  // 0065D131 push 0x00
    Push(c, 0x0u);  // 0065D133 push 0x00
    Push(c, 0x0u);  // 0065D135 push 0x00
    c.eax = c.esp + 0x1Cu;  // 0065D137 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0065D13B push 0xD786B4C
    c.edi = 0x2u;  // 0065D140 mov edi, 0x02
    Push(c, c.eax);  // 0065D145 push eax
    W32(c.esp + 0x50u, c.edi);  // 0065D146 mov [esp+0x50], edi
    CallAt(c, R32(0x9221C4u), 0x0065D150);  // 0065D14A call [0x009221C4]
    Push(c, 0x10u);  // 0065D150 push 0x10
    c.esi = c.eax;  // 0065D152 mov esi, eax
    CallAt(c, R32(0x922928u), 0x0065D15A);  // 0065D154 call [0x00922928]
    c.esp = c.esp + 0x18u;  // 0065D15A add esp, 0x18
    if (c.eax != 0) {  // 0065D15F jz 0x0065D176
        W32(c.eax, 0x7F4A1Cu);  // 0065D161 mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, 0x60FF00u);  // 0065D167 mov dword ptr [eax+0x04], 0x60FF00
        W32(c.eax + 0x8u, c.esi);  // 0065D16E mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.edi);  // 0065D171 mov [eax+0x0C], edi
        goto loc_0065D178;  // 0065D174 jmp 0x0065D178
    }
    c.eax = 0u;  // 0065D176 xor eax, eax
loc_0065D178:
    Push(c, 0x0u);  // 0065D178 push 0x00
    Push(c, c.eax);  // 0065D17A push eax
    Push(c, c.esi);  // 0065D17B push esi
    Push(c, 0x0u);  // 0065D17C push 0x00
    Push(c, 0x0u);  // 0065D17E push 0x00
    Push(c, 0x0u);  // 0065D180 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0065D188);  // 0065D182 call [0x0092216C]
    c.edi = c.edi | 0xFFFFFFFFu;  // 0065D188 or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x18u;  // 0065D18B add esp, 0x18
    c.ecx = c.esp + 0x10u;  // 0065D18E lea ecx, [esp+0x10]
    W32(c.esp + 0x3Cu, c.edi);  // 0065D192 mov [esp+0x3C], edi
    CallAt(c, 0x0011D640, 0x0065D19B);  // 0065D196 call 0x0011D640
    c.eax = R32(0x921F04u);  // 0065D19B mov eax, [0x00921F04]
    if (c.eax != 0) {  // 0065D1A2 jz 0x0065D1A9
        c.eax = c.eax + 0x4u;  // 0065D1A4 add eax, 0x04
        goto loc_0065D1AB;  // 0065D1A7 jmp 0x0065D1AB
    }
    c.eax = 0u;  // 0065D1A9 xor eax, eax
loc_0065D1AB:
    c.esi = R32(c.eax);  // 0065D1AB mov esi, [eax]
    Push(c, 0xCu);  // 0065D1AD push 0x0C
    CallAt(c, R32(0x922928u), 0x0065D1B5);  // 0065D1AF call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0065D1B5 add esp, 0x04
    if (c.eax != 0) {  // 0065D1BA jz 0x0065D1CE
        W32(c.eax, 0x7F5BA0u);  // 0065D1BC mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x60AB30u);  // 0065D1C2 mov dword ptr [eax+0x04], 0x60AB30
        W32(c.eax + 0x8u, c.esi);  // 0065D1C9 mov [eax+0x08], esi
        goto loc_0065D1D0;  // 0065D1CC jmp 0x0065D1D0
    }
    c.eax = 0u;  // 0065D1CE xor eax, eax
loc_0065D1D0:
    Push(c, 0x0u);  // 0065D1D0 push 0x00
    Push(c, c.eax);  // 0065D1D2 push eax
    Push(c, c.esi);  // 0065D1D3 push esi
    Push(c, 0x0u);  // 0065D1D4 push 0x00
    Push(c, 0x0u);  // 0065D1D6 push 0x00
    Push(c, 0x0u);  // 0065D1D8 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0065D1E0);  // 0065D1DA call [0x0092216C]
    c.eax = R32(0x921F04u);  // 0065D1E0 mov eax, [0x00921F04]
    c.esp = c.esp + 0x18u;  // 0065D1E5 add esp, 0x18
    if (c.eax != 0) {  // 0065D1EA jz 0x0065D1F1
        c.ecx = c.eax + 0x4u;  // 0065D1EC lea ecx, [eax+0x04]
        goto loc_0065D1F3;  // 0065D1EF jmp 0x0065D1F3
    }
    c.ecx = 0u;  // 0065D1F1 xor ecx, ecx
loc_0065D1F3:
    Push(c, c.ecx);  // 0065D1F3 push ecx
    c.ecx = R32(c.ecx);  // 0065D1F4 mov ecx, [ecx]
    c.eax = c.esp;  // 0065D1F6 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0065D1F8 mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 0065D1FC mov [eax], ecx
    CallAt(c, 0x006426E0, 0x0065D203);  // 0065D1FE call 0x006426E0
    c.eax = R32(0x921F04u);  // 0065D203 mov eax, [0x00921F04]
    c.esp = c.esp + 0x4u;  // 0065D208 add esp, 0x04
    if (c.eax != 0) {  // 0065D20D jz 0x0065D214
        c.eax = c.eax + 0x4u;  // 0065D20F add eax, 0x04
        goto loc_0065D216;  // 0065D212 jmp 0x0065D216
    }
    c.eax = 0u;  // 0065D214 xor eax, eax
loc_0065D216:
    c.esi = R32(c.eax);  // 0065D216 mov esi, [eax]
    Push(c, 0xCu);  // 0065D218 push 0x0C
    CallAt(c, R32(0x922928u), 0x0065D220);  // 0065D21A call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0065D220 add esp, 0x04
    if (c.eax != 0) {  // 0065D225 jz 0x0065D239
        W32(c.eax, 0x7F5BA0u);  // 0065D227 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x628040u);  // 0065D22D mov dword ptr [eax+0x04], 0x628040
        W32(c.eax + 0x8u, c.esi);  // 0065D234 mov [eax+0x08], esi
        goto loc_0065D23B;  // 0065D237 jmp 0x0065D23B
    }
    c.eax = 0u;  // 0065D239 xor eax, eax
loc_0065D23B:
    Push(c, 0x0u);  // 0065D23B push 0x00
    Push(c, c.eax);  // 0065D23D push eax
    Push(c, c.esi);  // 0065D23E push esi
    Push(c, 0x0u);  // 0065D23F push 0x00
    Push(c, 0x0u);  // 0065D241 push 0x00
    Push(c, 0x0u);  // 0065D243 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0065D24B);  // 0065D245 call [0x0092216C]
    Push(c, 0x41FECCCDu);  // 0065D24B push 0x41FECCCD
    CallAt(c, 0x0011E4B0, 0x0065D255);  // 0065D250 call 0x0011E4B0
    c.eax = R32(0x921F04u);  // 0065D255 mov eax, [0x00921F04]
    c.esp = c.esp + 0x1Cu;  // 0065D25A add esp, 0x1C
    if (c.eax != 0) {  // 0065D25F jz 0x0065D266
        c.eax = c.eax + 0x4u;  // 0065D261 add eax, 0x04
        goto loc_0065D268;  // 0065D264 jmp 0x0065D268
    }
    c.eax = 0u;  // 0065D266 xor eax, eax
loc_0065D268:
    c.esi = R32(c.eax);  // 0065D268 mov esi, [eax]
    Push(c, 0xCu);  // 0065D26A push 0x0C
    CallAt(c, R32(0x922928u), 0x0065D272);  // 0065D26C call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0065D272 add esp, 0x04
    if (c.eax != 0) {  // 0065D277 jz 0x0065D28B
        W32(c.eax, 0x7F5BA0u);  // 0065D279 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x65C1A0u);  // 0065D27F mov dword ptr [eax+0x04], 0x65C1A0
        W32(c.eax + 0x8u, c.esi);  // 0065D286 mov [eax+0x08], esi
        goto loc_0065D28D;  // 0065D289 jmp 0x0065D28D
    }
    c.eax = 0u;  // 0065D28B xor eax, eax
loc_0065D28D:
    Push(c, 0x0u);  // 0065D28D push 0x00
    Push(c, c.eax);  // 0065D28F push eax
    Push(c, c.esi);  // 0065D290 push esi
    Push(c, 0x0u);  // 0065D291 push 0x00
    Push(c, 0x0u);  // 0065D293 push 0x00
    Push(c, 0x0u);  // 0065D295 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0065D29D);  // 0065D297 call [0x0092216C]
    c.eax = R32(0x921F04u);  // 0065D29D mov eax, [0x00921F04]
    c.esp = c.esp + 0x18u;  // 0065D2A2 add esp, 0x18
    if (c.eax != 0) {  // 0065D2A7 jz 0x0065D2AE
        c.eax = c.eax + 0x4u;  // 0065D2A9 add eax, 0x04
        goto loc_0065D2B0;  // 0065D2AC jmp 0x0065D2B0
    }
    c.eax = 0u;  // 0065D2AE xor eax, eax
loc_0065D2B0:
    c.esi = R32(c.eax);  // 0065D2B0 mov esi, [eax]
    Push(c, 0xCu);  // 0065D2B2 push 0x0C
    CallAt(c, R32(0x922928u), 0x0065D2BA);  // 0065D2B4 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0065D2BA add esp, 0x04
    if (c.eax != 0) {  // 0065D2BF jz 0x0065D2D3
        W32(c.eax, 0x7F5BA0u);  // 0065D2C1 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x60AC90u);  // 0065D2C7 mov dword ptr [eax+0x04], 0x60AC90
        W32(c.eax + 0x8u, c.esi);  // 0065D2CE mov [eax+0x08], esi
        goto loc_0065D2D5;  // 0065D2D1 jmp 0x0065D2D5
    }
    c.eax = 0u;  // 0065D2D3 xor eax, eax
loc_0065D2D5:
    Push(c, 0x0u);  // 0065D2D5 push 0x00
    Push(c, c.eax);  // 0065D2D7 push eax
    Push(c, c.esi);  // 0065D2D8 push esi
    Push(c, 0x0u);  // 0065D2D9 push 0x00
    Push(c, 0x0u);  // 0065D2DB push 0x00
    Push(c, 0x0u);  // 0065D2DD push 0x00
    CallAt(c, R32(0x92216Cu), 0x0065D2E5);  // 0065D2DF call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0065D2E5 add esp, 0x18
    Push(c, 0x813360u);  // 0065D2E8 push 0x813360
    c.ecx = c.esp + 0x14u;  // 0065D2ED lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0065D2F6);  // 0065D2F1 call 0x0011EB50
    c.edx = c.esp + 0x10u;  // 0065D2F6 lea edx, [esp+0x10]
    Push(c, c.edx);  // 0065D2FA push edx
    W32(c.esp + 0x40u, 0x3u);  // 0065D2FB mov dword ptr [esp+0x40], 0x03
    CallAt(c, R32(0x922494u), 0x0065D309);  // 0065D303 call [0x00922494]
    Push(c, 0x0u);  // 0065D309 push 0x00
    Push(c, c.eax);  // 0065D30B push eax
    CallAt(c, R32(0x9224A4u), 0x0065D312);  // 0065D30C call [0x009224A4]
    c.esp = c.esp + 0xCu;  // 0065D312 add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 0065D315 lea ecx, [esp+0x10]
    W32(c.esp + 0x3Cu, c.edi);  // 0065D319 mov [esp+0x3C], edi
    CallAt(c, 0x0011D640, 0x0065D322);  // 0065D31D call 0x0011D640
    Push(c, 0x813360u);  // 0065D322 push 0x813360
    c.ecx = c.esp + 0x14u;  // 0065D327 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0065D330);  // 0065D32B call 0x0011EB50
    c.eax = c.esp + 0x10u;  // 0065D330 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0065D334 push eax
    W32(c.esp + 0x40u, 0x4u);  // 0065D335 mov dword ptr [esp+0x40], 0x04
    CallAt(c, R32(0x922494u), 0x0065D343);  // 0065D33D call [0x00922494]
    Push(c, c.eax);  // 0065D343 push eax
    CallAt(c, R32(0x9224A8u), 0x0065D34A);  // 0065D344 call [0x009224A8]
    c.esp = c.esp + 0x8u;  // 0065D34A add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 0065D34D lea ecx, [esp+0x10]
    W32(c.esp + 0x3Cu, c.edi);  // 0065D351 mov [esp+0x3C], edi
    CallAt(c, 0x0011D640, 0x0065D35A);  // 0065D355 call 0x0011D640
    Push(c, 0x81334Cu);  // 0065D35A push 0x81334C
    c.ecx = c.esp + 0x14u;  // 0065D35F lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0065D368);  // 0065D363 call 0x0011EB50
    c.ecx = c.esp + 0x10u;  // 0065D368 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0065D36C push ecx
    W32(c.esp + 0x40u, 0x5u);  // 0065D36D mov dword ptr [esp+0x40], 0x05
    CallAt(c, R32(0x922494u), 0x0065D37B);  // 0065D375 call [0x00922494]
    Push(c, 0x0u);  // 0065D37B push 0x00
    Push(c, c.eax);  // 0065D37D push eax
    CallAt(c, R32(0x9224A4u), 0x0065D384);  // 0065D37E call [0x009224A4]
    c.esp = c.esp + 0xCu;  // 0065D384 add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 0065D387 lea ecx, [esp+0x10]
    W32(c.esp + 0x3Cu, c.edi);  // 0065D38B mov [esp+0x3C], edi
    CallAt(c, 0x0011D640, 0x0065D394);  // 0065D38F call 0x0011D640
    Push(c, 0x81334Cu);  // 0065D394 push 0x81334C
    c.ecx = c.esp + 0x18u;  // 0065D399 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0065D3A2);  // 0065D39D call 0x0011EB50
    c.edx = c.esp + 0x14u;  // 0065D3A2 lea edx, [esp+0x14]
    Push(c, c.edx);  // 0065D3A6 push edx
    W32(c.esp + 0x40u, 0x6u);  // 0065D3A7 mov dword ptr [esp+0x40], 0x06
    CallAt(c, R32(0x922494u), 0x0065D3B5);  // 0065D3AF call [0x00922494]
    Push(c, c.eax);  // 0065D3B5 push eax
    CallAt(c, R32(0x9224A8u), 0x0065D3BC);  // 0065D3B6 call [0x009224A8]
    c.esp = c.esp + 0x8u;  // 0065D3BC add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 0065D3BF lea ecx, [esp+0x14]
    W32(c.esp + 0x3Cu, c.edi);  // 0065D3C3 mov [esp+0x3C], edi
    CallAt(c, 0x0011D640, 0x0065D3CC);  // 0065D3C7 call 0x0011D640
    c.ecx = R32(c.esp + 0x34u);  // 0065D3CC mov ecx, [esp+0x34]
    c.edi = Pop(c);  // 0065D3D0 pop edi
    c.esi = Pop(c);  // 0065D3D1 pop esi
    c.ebp = Pop(c);  // 0065D3D2 pop ebp
    W32(c.fs_base, c.ecx);  // 0065D3D3 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0065D3DA pop ebx
    c.esp = c.esp + 0x30u;  // 0065D3DB add esp, 0x30
    return Ret(c);  // 0065D3DE ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00612960) { decomp::BroLvl_pianlupo_MusicStopThenPlay_SetCvar_r_zfar(ctx); }
DECOMP_FUNC(00623BE0) { decomp::BroLvl_pianlupo_TruckKillerWaves(ctx); }
DECOMP_FUNC(00627360) { decomp::BroLvl_pianlupo_PrintScriptMessage(ctx); }
DECOMP_FUNC(00628200) { decomp::Bro_pianlupo__event3_wave1(ctx); }
DECOMP_FUNC(006332F9) { decomp::BroLvl_pianlupo_GetOrigin_Spawn_script_model(ctx); }
DECOMP_FUNC(00645B80) { decomp::BroLvl_pianlupo_SkipToMusicZfar(ctx); }
DECOMP_FUNC(00646B10) { decomp::BroLvl_pianlupo_SkipToZone11(ctx); }
DECOMP_FUNC(0064CEE0) { decomp::BroLvl_pianlupo_Start_lupo_Event5Mangin_Etc(ctx); }
DECOMP_FUNC(0065A370) { decomp::Bro_pianlupo__event5_end_battle(ctx); }
DECOMP_FUNC(0065CE10) { decomp::BroLvl_pianlupo_StartLocation(ctx); }
