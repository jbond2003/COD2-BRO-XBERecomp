// script / LIBEATOR mission section, agent 2 round 44: libeator level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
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
// fstp dword [a]: st0 stored as a float and popped
inline void FstpF(X86Context& c, uint32_t a) {
    kernel::G<float>(a) = float(ST(c, 0));
    x87_pop(c);
}

// BroLvl_libeator_QueueNotify_GetEntArray_bt_move_0 (00575AE0): calls the script interface's Scr_QueueNotify, the script interface's GScr_GetEntArray ("bt_move_0"), DynArray_Resize, the script interface's GScr_GetEntArray ("bt_move_1"), DynArray_Resize, the script interface's GScr_GetEntArray ("bt_move_2"), DynArray_Resize, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Ent_Call123900, the script interface's GScr_PlayerAllowPmFlag100000, the script interface's GScr_PlayerAllowPmFlag80000, Scr_WaitFrames, the script interface's GScr_PlayerSetInt_58c, the script interface's GScr_PlayerAllowPmFlag100000, the script interface's GScr_PlayerAllowPmFlag80000, the script interface's GScr_SetEntFlag400, the script interface's Scr_SetHintString, the script interface's Ent_SetTargetEnt, the script interface's Scr_QueueNotify, the script interface's GScr_GetEntArray ("bt_move_2", "script_origin"), the script interface's ScrEnt_GetOrigin, the script interface's GScr_Spawn, the script interface's GScr_PlaySound ("BallTurret_Wind"), the script interface's GScr_Unlink, the script interface's ScrEnt_GetAngles, the script interface's GScr_PlaySound ("BallDoor_Open"), the script interface's GScr_PlayerSetInt_58c, the script interface's GScr_RotateTo, Scr_WaitTill, the script interface's GScr_LinkTo, the script interface's GScr_PlayerSetInt_58c, Scr_StartThread_ent_vec_f_KASSPASS, the script interface's GScr_PlayerSetInt_58c, the script interface's ScrEnt_GetOrigin ("script_origin"), the script interface's GScr_Spawn, the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_SetAngles, the script interface's GScr_LinkTo, the script interface's GScr_PlayerSetInt_58c, DynArray_Resize, the script interface's ScrEnt_GetOrigin (2 times), the script interface's Scr_Distance, the script interface's GScr_MoveTo, Scr_WaitTill, the script interface's GScr_PlayerSetInt_58c, Scr_Wait, Ent_Call123900, the script interface's GScr_PlayerSetInt_58c, the script interface's GScr_Unlink, the script interface's GScr_PlayerSetInt_58c, the script interface's GScr_PlaySound ("BallDoor_Close"), the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_SetAngles, the script interface's GScr_GetTagOrigin ("tag_hatch"), the script interface's ScrEnt_SetOrigin, the script interface's GScr_GetFrameTime, Scr_WaitFrames, Ent_Call123900, the script interface's GScr_PlayerSetInt_58c, the script interface's Scr_QueueNotify, Scr_Free (notify hashes 0xFFFFFFFF, 0x2B53C51B, 0x3DCCCCCD, 0x3F000000, 0x3F800000, 0x3E800000, 0x8C18FB0F); sets to 1 the bytes +0x94, +0x10 of an object it holds (the level object for a notify); threads of BroScr_LetterboxFadeOn, BroScr_LerpPlayerAnglesCall_2; in an SEH frame, its script strings released
void BroLvl_libeator_QueueNotify_GetEntArray_bt_move_0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 00575AE0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00575AE6 push 0xFFFFFFFF
    Push(c, 0x34C771u);  // 00575AE8 push 0x34C771
    Push(c, c.eax);  // 00575AED push eax
    c.eax = R32(0x921E54u);  // 00575AEE mov eax, [0x00921E54]
    W32(c.fs_base, c.esp);  // 00575AF3 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x68u;  // 00575AFA sub esp, 0x68
    Push(c, c.ebx);  // 00575AFD push ebx
    Push(c, c.ebp);  // 00575AFE push ebp
    c.ebx = 0u;  // 00575AFF xor ebx, ebx
    ua = c.eax; ub = c.ebx;
    Push(c, c.esi);  // 00575B03 push esi
    Push(c, c.edi);  // 00575B04 push edi
    if (ua != ub) {  // 00575B05 jz 0x00575B0C
        c.eax = c.eax + 0x4u;  // 00575B07 add eax, 0x04
        goto loc_00575B0E;  // 00575B0A jmp 0x00575B0E
    }
    c.eax = 0u;  // 00575B0C xor eax, eax
loc_00575B0E:
    c.eax = R32(c.eax);  // 00575B0E mov eax, [eax]
    Push(c, 0x6A67034u);  // 00575B10 push 0x6A67034
    Push(c, c.eax);  // 00575B15 push eax
    CallAt(c, R32(0x9221A4u), 0x00575B1C);  // 00575B16 call [0x009221A4]
    LoadSS(c, 0, R32(0x922EB8u));  // 00575B1C movss xmm0, dword ptr [0x00922EB8]
    c.esp = c.esp + 0x8u;  // 00575B24 add esp, 0x08
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00575B27 movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00575B2D movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00575B33 movss [esp+0x38], xmm0
    W32(c.esp + 0x24u, c.ebx);  // 00575B39 mov [esp+0x24], ebx
    W32(c.esp + 0x28u, c.ebx);  // 00575B3D mov [esp+0x28], ebx
    W32(c.esp + 0x2Cu, c.ebx);  // 00575B41 mov [esp+0x2C], ebx
    Push(c, 0x805B34u);  // 00575B45 push 0x805B34
    c.ecx = c.esp + 0x14u;  // 00575B4A lea ecx, [esp+0x14]
    W32(c.esp + 0x84u, c.ebx);  // 00575B4E mov [esp+0x84], ebx
    CallAt(c, 0x0011EB50, 0x00575B5A);  // 00575B55 call 0x0011EB50
    Push(c, c.ebx);  // 00575B5A push ebx
    Push(c, c.ebx);  // 00575B5B push ebx
    Push(c, c.ebx);  // 00575B5C push ebx
    Push(c, 0xD786B4Cu);  // 00575B5D push 0xD786B4C
    Push(c, c.eax);  // 00575B62 push eax
    W8(c.esp + 0x94u, uint8_t(0x1u));  // 00575B63 mov byte ptr [esp+0x94], 0x01
    CallAt(c, R32(0x9221C4u), 0x00575B71);  // 00575B6B call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00575B71 add esp, 0x14
    Push(c, 0x4u);  // 00575B74 push 0x04
    Push(c, 0x1u);  // 00575B76 push 0x01
    c.ecx = c.esp + 0x2Cu;  // 00575B78 lea ecx, [esp+0x2C]
    c.esi = c.eax;  // 00575B7C mov esi, eax
    CallAt(c, 0x00015A90, 0x00575B83);  // 00575B7E call 0x00015A90
    c.edi = R32(c.esp + 0x24u);  // 00575B83 mov edi, [esp+0x24]
    c.ecx = c.esp + 0x10u;  // 00575B87 lea ecx, [esp+0x10]
    W32(c.edi, c.esi);  // 00575B8B mov [edi], esi
    W8(c.esp + 0x80u, uint8_t((c.ebx & 0xFF)));  // 00575B8D mov byte ptr [esp+0x80], bl
    CallAt(c, 0x0011D640, 0x00575B99);  // 00575B94 call 0x0011D640
    Push(c, 0x805B28u);  // 00575B99 push 0x805B28
    c.ecx = c.esp + 0x14u;  // 00575B9E lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00575BA7);  // 00575BA2 call 0x0011EB50
    Push(c, c.ebx);  // 00575BA7 push ebx
    Push(c, c.ebx);  // 00575BA8 push ebx
    Push(c, c.ebx);  // 00575BA9 push ebx
    Push(c, 0xD786B4Cu);  // 00575BAA push 0xD786B4C
    Push(c, c.eax);  // 00575BAF push eax
    W8(c.esp + 0x94u, uint8_t(0x2u));  // 00575BB0 mov byte ptr [esp+0x94], 0x02
    CallAt(c, R32(0x9221C4u), 0x00575BBE);  // 00575BB8 call [0x009221C4]
    c.ebp = R32(c.esp + 0x40u);  // 00575BBE mov ebp, [esp+0x40]
    c.esp = c.esp + 0x14u;  // 00575BC2 add esp, 0x14
    ua = c.ebp; ub = 0x1u;
    c.esi = c.eax;  // 00575BC8 mov esi, eax
    if (ua > ub) {  // 00575BCA jbe 0x00575BD1
        c.eax = c.edi + 0x4u;  // 00575BCC lea eax, [edi+0x04]
        goto loc_00575BED;  // 00575BCF jmp 0x00575BED
    }
    Push(c, 0x5u);  // 00575BD1 push 0x05
    Push(c, 0x2u);  // 00575BD3 push 0x02
    c.ecx = c.esp + 0x2Cu;  // 00575BD5 lea ecx, [esp+0x2C]
    CallAt(c, 0x00015A90, 0x00575BDE);  // 00575BD9 call 0x00015A90
    c.eax = R32(c.esp + 0x24u);  // 00575BDE mov eax, [esp+0x24]
    c.ebp = R32(c.esp + 0x2Cu);  // 00575BE2 mov ebp, [esp+0x2C]
    c.edi = R32(c.esp + 0x24u);  // 00575BE6 mov edi, [esp+0x24]
    c.eax = c.eax + 0x4u;  // 00575BEA add eax, 0x04
loc_00575BED:
    c.ecx = c.esp + 0x10u;  // 00575BED lea ecx, [esp+0x10]
    W32(c.eax, c.esi);  // 00575BF1 mov [eax], esi
    W8(c.esp + 0x80u, uint8_t((c.ebx & 0xFF)));  // 00575BF3 mov byte ptr [esp+0x80], bl
    CallAt(c, 0x0011D640, 0x00575BFF);  // 00575BFA call 0x0011D640
    Push(c, 0x805B1Cu);  // 00575BFF push 0x805B1C
    c.ecx = c.esp + 0x14u;  // 00575C04 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00575C0D);  // 00575C08 call 0x0011EB50
    Push(c, c.ebx);  // 00575C0D push ebx
    Push(c, c.ebx);  // 00575C0E push ebx
    Push(c, c.ebx);  // 00575C0F push ebx
    Push(c, 0xD786B4Cu);  // 00575C10 push 0xD786B4C
    Push(c, c.eax);  // 00575C15 push eax
    W8(c.esp + 0x94u, uint8_t(0x3u));  // 00575C16 mov byte ptr [esp+0x94], 0x03
    CallAt(c, R32(0x9221C4u), 0x00575C24);  // 00575C1E call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00575C24 add esp, 0x14
    ua = c.ebp; ub = 0x2u;
    c.esi = c.eax;  // 00575C2A mov esi, eax
    if (ua > ub) {  // 00575C2C jbe 0x00575C33
        c.eax = c.edi + 0x8u;  // 00575C2E lea eax, [edi+0x08]
        goto loc_00575C4B;  // 00575C31 jmp 0x00575C4B
    }
    Push(c, 0x6u);  // 00575C33 push 0x06
    Push(c, 0x3u);  // 00575C35 push 0x03
    c.ecx = c.esp + 0x2Cu;  // 00575C37 lea ecx, [esp+0x2C]
    CallAt(c, 0x00015A90, 0x00575C40);  // 00575C3B call 0x00015A90
    c.eax = R32(c.esp + 0x24u);  // 00575C40 mov eax, [esp+0x24]
    c.ebp = R32(c.esp + 0x2Cu);  // 00575C44 mov ebp, [esp+0x2C]
    c.eax = c.eax + 0x8u;  // 00575C48 add eax, 0x08
loc_00575C4B:
    c.ecx = c.esp + 0x10u;  // 00575C4B lea ecx, [esp+0x10]
    W32(c.eax, c.esi);  // 00575C4F mov [eax], esi
    W8(c.esp + 0x80u, uint8_t((c.ebx & 0xFF)));  // 00575C51 mov byte ptr [esp+0x80], bl
    CallAt(c, 0x0011D640, 0x00575C5D);  // 00575C58 call 0x0011D640
    c.eax = R32(0x921E54u);  // 00575C5D mov eax, [0x00921E54]
    if (c.eax != c.ebx) {  // 00575C64 jz 0x00575C6B
        c.eax = c.eax + 0x4u;  // 00575C66 add eax, 0x04
        goto loc_00575C6D;  // 00575C69 jmp 0x00575C6D
    }
    c.eax = 0u;  // 00575C6B xor eax, eax
loc_00575C6D:
    LoadSS(c, 0, R32(0x83EB24u));  // 00575C6D movss xmm0, dword ptr [0x0083EB24]
    c.esi = R32(c.eax);  // 00575C75 mov esi, [eax]
    Push(c, 0x14u);  // 00575C77 push 0x14
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00575C79 movss [esp+0x14], xmm0
    CallAt(c, R32(0x922928u), 0x00575C85);  // 00575C7F call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00575C85 add esp, 0x04
    if (c.eax != c.ebx) {  // 00575C8A jz 0x00575CA9
        c.ecx = R32(c.esp + 0x10u);  // 00575C8C mov ecx, [esp+0x10]
        W32(c.eax, 0x7F4BE4u);  // 00575C90 mov dword ptr [eax], 0x7F4BE4
        W32(c.eax + 0x4u, 0x148CE0u);  // 00575C96 mov dword ptr [eax+0x04], 0x148CE0
        W32(c.eax + 0x8u, c.esi);  // 00575C9D mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ecx);  // 00575CA0 mov [eax+0x0C], ecx
        W8(c.eax + 0x10u, uint8_t(0x1u));  // 00575CA3 mov byte ptr [eax+0x10], 0x01
        goto loc_00575CAB;  // 00575CA7 jmp 0x00575CAB
    }
    c.eax = 0u;  // 00575CA9 xor eax, eax
loc_00575CAB:
    Push(c, c.ebx);  // 00575CAB push ebx
    Push(c, c.eax);  // 00575CAC push eax
    Push(c, c.esi);  // 00575CAD push esi
    Push(c, c.ebx);  // 00575CAE push ebx
    Push(c, c.ebx);  // 00575CAF push ebx
    Push(c, c.ebx);  // 00575CB0 push ebx
    CallAt(c, R32(0x92216Cu), 0x00575CB7);  // 00575CB1 call [0x0092216C]
    LoadSS(c, 0, R32(0x83EB24u));  // 00575CB7 movss xmm0, dword ptr [0x0083EB24]
    c.esp = c.esp + 0x14u;  // 00575CBF add esp, 0x14
    c.eax = c.esp;  // 00575CC2 mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 00575CC4 movss [eax], xmm0
    LoadSS(c, 0, R32(0x83EF1Cu));  // 00575CC8 movss xmm0, dword ptr [0x0083EF1C]
    W32(c.esp + 0x24u, c.esp);  // 00575CD0 mov [esp+0x24], esp
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00575CD4 movss [esp+0x40], xmm0
    c.xmm[0] = X86Xmm{};  // 00575CDA xorps xmm0, xmm0
    c.eax = R32(c.esp + 0x40u);  // 00575CDD mov eax, [esp+0x40]
    c.esp = c.esp - 0xCu;  // 00575CE1 sub esp, 0x0C
    c.edx = c.esp;  // 00575CE4 mov edx, esp
    W32(c.edx, c.eax);  // 00575CE6 mov [edx], eax
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 00575CE8 movss [esp+0x50], xmm0
    c.ecx = R32(c.esp + 0x50u);  // 00575CEE mov ecx, [esp+0x50]
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 00575CF2 movss [esp+0x54], xmm0
    c.eax = R32(c.esp + 0x54u);  // 00575CF8 mov eax, [esp+0x54]
    W32(c.edx + 0x4u, c.ecx);  // 00575CFC mov [edx+0x04], ecx
    Push(c, c.ecx);  // 00575CFF push ecx
    c.ecx = R32(0x921E68u);  // 00575D00 mov ecx, [0x00921E68]
    W32(c.edx + 0x8u, c.eax);  // 00575D06 mov [edx+0x08], eax
    c.eax = c.esp;  // 00575D09 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 00575D0B mov [esp+0x34], esp
    W32(c.eax, c.ecx);  // 00575D0F mov [eax], ecx
    CallAt(c, 0x00128EF0, 0x00575D16);  // 00575D11 call 0x00128EF0
    c.edx = R32(0x921E68u);  // 00575D16 mov edx, [0x00921E68]
    Push(c, c.ebx);  // 00575D1C push ebx
    Push(c, c.edx);  // 00575D1D push edx
    CallAt(c, R32(0x922824u), 0x00575D24);  // 00575D1E call [0x00922824]
    c.eax = R32(0x921E68u);  // 00575D24 mov eax, [0x00921E68]
    Push(c, 0x1u);  // 00575D29 push 0x01
    Push(c, c.eax);  // 00575D2B push eax
    CallAt(c, R32(0x922820u), 0x00575D32);  // 00575D2C call [0x00922820]
    Push(c, c.ebx);  // 00575D32 push ebx
    CallAt(c, 0x0011E540, 0x00575D38);  // 00575D33 call 0x0011E540
    c.ecx = R32(0x921E68u);  // 00575D38 mov ecx, [0x00921E68]
    Push(c, 0x1u);  // 00575D3E push 0x01
    Push(c, c.ecx);  // 00575D40 push ecx
    CallAt(c, R32(0x922844u), 0x00575D47);  // 00575D41 call [0x00922844]
    c.edx = R32(0x921E68u);  // 00575D47 mov edx, [0x00921E68]
    Push(c, 0x1u);  // 00575D4D push 0x01
    Push(c, c.edx);  // 00575D4F push edx
    CallAt(c, R32(0x922824u), 0x00575D56);  // 00575D50 call [0x00922824]
    c.eax = R32(0x921E68u);  // 00575D56 mov eax, [0x00921E68]
    Push(c, 0x1u);  // 00575D5B push 0x01
    Push(c, c.eax);  // 00575D5D push eax
    CallAt(c, R32(0x922820u), 0x00575D64);  // 00575D5E call [0x00922820]
    c.ecx = R32(0x921E54u);  // 00575D64 mov ecx, [0x00921E54]
    c.eax = R32(c.ecx + 0xA40u);  // 00575D6A mov eax, [ecx+0xA40]
    c.esp = c.esp + 0x40u;  // 00575D70 add esp, 0x40
    Push(c, c.eax);  // 00575D73 push eax
    CallAt(c, R32(0x922568u), 0x00575D7A);  // 00575D74 call [0x00922568]
    c.esp = c.esp + 0x4u;  // 00575D7A add esp, 0x04
    Push(c, 0x83B134u);  // 00575D7D push 0x83B134
    c.ecx = c.esp + 0x14u;  // 00575D82 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00575D8B);  // 00575D86 call 0x0011EB50
    c.edx = R32(0x921E54u);  // 00575D8B mov edx, [0x00921E54]
    c.eax = R32(c.edx + 0xA40u);  // 00575D91 mov eax, [edx+0xA40]
    c.ecx = c.esp + 0x10u;  // 00575D97 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00575D9B push ecx
    Push(c, c.eax);  // 00575D9C push eax
    W8(c.esp + 0x88u, uint8_t(0x4u));  // 00575D9D mov byte ptr [esp+0x88], 0x04
    CallAt(c, R32(0x9225B4u), 0x00575DAB);  // 00575DA5 call [0x009225B4]
    c.esp = c.esp + 0x8u;  // 00575DAB add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 00575DAE lea ecx, [esp+0x10]
    W8(c.esp + 0x80u, uint8_t((c.ebx & 0xFF)));  // 00575DB2 mov byte ptr [esp+0x80], bl
    CallAt(c, 0x0011D640, 0x00575DBE);  // 00575DB9 call 0x0011D640
    c.edx = R32(0x921E54u);  // 00575DBE mov edx, [0x00921E54]
    c.eax = R32(c.edx + 0xA40u);  // 00575DC4 mov eax, [edx+0xA40]
    Push(c, 0x2B53C51Bu);  // 00575DCA push 0x2B53C51B
    Push(c, c.eax);  // 00575DCF push eax
    CallAt(c, R32(0x9225C0u), 0x00575DD6);  // 00575DD0 call [0x009225C0]
    c.eax = R32(0x921E54u);  // 00575DD6 mov eax, [0x00921E54]
    c.eax = R32(c.eax + 0xA40u);  // 00575DDB mov eax, [eax+0xA40]
    Push(c, 0x6D65A05u);  // 00575DE1 push 0x6D65A05
    Push(c, c.eax);  // 00575DE6 push eax
    CallAt(c, R32(0x9221A4u), 0x00575DED);  // 00575DE7 call [0x009221A4]
    c.esp = c.esp + 0x10u;  // 00575DED add esp, 0x10
    Push(c, 0x805B1Cu);  // 00575DF0 push 0x805B1C
    c.ecx = c.esp + 0x18u;  // 00575DF5 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00575DFE);  // 00575DF9 call 0x0011EB50
    c.esi = c.eax;  // 00575DFE mov esi, eax
    Push(c, 0x83AB88u);  // 00575E00 push 0x83AB88
    c.ecx = c.esp + 0x14u;  // 00575E05 lea ecx, [esp+0x14]
    W8(c.esp + 0x84u, uint8_t(0x5u));  // 00575E09 mov byte ptr [esp+0x84], 0x05
    CallAt(c, 0x0011EB50, 0x00575E16);  // 00575E11 call 0x0011EB50
    c.edi = c.eax;  // 00575E16 mov edi, eax
    Push(c, c.ebx);  // 00575E18 push ebx
    Push(c, c.ebx);  // 00575E19 push ebx
    Push(c, c.ebx);  // 00575E1A push ebx
    Push(c, 0xD786B4Cu);  // 00575E1B push 0xD786B4C
    Push(c, c.esi);  // 00575E20 push esi
    W8(c.esp + 0x94u, uint8_t(0x6u));  // 00575E21 mov byte ptr [esp+0x94], 0x06
    CallAt(c, R32(0x9221C4u), 0x00575E2F);  // 00575E29 call [0x009221C4]
    Push(c, c.eax);  // 00575E2F push eax
    c.ecx = c.esp + 0x60u;  // 00575E30 lea ecx, [esp+0x60]
    Push(c, c.ecx);  // 00575E34 push ecx
    CallAt(c, R32(0x922B20u), 0x00575E3B);  // 00575E35 call [0x00922B20]
    c.edx = R32(c.eax);  // 00575E3B mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 00575E3D mov ecx, [eax+0x04]
    W32(c.esp + 0x58u, c.edx);  // 00575E40 mov [esp+0x58], edx
    c.edx = R32(c.eax + 0x8u);  // 00575E44 mov edx, [eax+0x08]
    LoadSS(c, 2, R32(c.esp + 0x58u));  // 00575E47 movss xmm2, dword ptr [esp+0x58]
    Push(c, c.ebx);  // 00575E4D push ebx
    c.eax = c.esp + 0x74u;  // 00575E4E lea eax, [esp+0x74]
    W32(c.esp + 0x64u, c.edx);  // 00575E52 mov [esp+0x64], edx
    LoadSS(c, 0, R32(c.esp + 0x64u));  // 00575E56 movss xmm0, dword ptr [esp+0x64]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EB90u);  // 00575E5C subss xmm0, [0x0083EB90]
    Push(c, c.eax);  // 00575E64 push eax
    W32(c.esp + 0x64u, c.ecx);  // 00575E65 mov [esp+0x64], ecx
    LoadSS(c, 1, R32(c.esp + 0x64u));  // 00575E69 movss xmm1, dword ptr [esp+0x64]
    Push(c, c.edi);  // 00575E6F push edi
    W32(c.esp + 0x7Cu, c.xmm[2].u[0]);  // 00575E70 movss [esp+0x7C], xmm2
    W32(c.esp + 0x80u, c.xmm[1].u[0]);  // 00575E76 movss [esp+0x80], xmm1
    W32(c.esp + 0x84u, c.xmm[0].u[0]);  // 00575E7F movss [esp+0x84], xmm0
    CallAt(c, R32(0x9222F0u), 0x00575E8E);  // 00575E88 call [0x009222F0]
    c.esp = c.esp + 0x28u;  // 00575E8E add esp, 0x28
    c.ecx = c.esp + 0x10u;  // 00575E91 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 00575E95 mov esi, eax
    W8(c.esp + 0x80u, uint8_t(0x5u));  // 00575E97 mov byte ptr [esp+0x80], 0x05
    CallAt(c, 0x0011D640, 0x00575EA4);  // 00575E9F call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 00575EA4 lea ecx, [esp+0x14]
    W8(c.esp + 0x80u, uint8_t((c.ebx & 0xFF)));  // 00575EA8 mov byte ptr [esp+0x80], bl
    CallAt(c, 0x0011D640, 0x00575EB4);  // 00575EAF call 0x0011D640
    Push(c, 0x805B0Cu);  // 00575EB4 push 0x805B0C
    c.ecx = c.esp + 0x14u;  // 00575EB9 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00575EC2);  // 00575EBD call 0x0011EB50
    Push(c, c.ebx);  // 00575EC2 push ebx
    Push(c, c.ebx);  // 00575EC3 push ebx
    Push(c, c.ebx);  // 00575EC4 push ebx
    c.ecx = c.esp + 0x1Cu;  // 00575EC5 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00575EC9 push ecx
    Push(c, c.esi);  // 00575ECA push esi
    W8(c.esp + 0x94u, uint8_t(0x7u));  // 00575ECB mov byte ptr [esp+0x94], 0x07
    CallAt(c, R32(0x9221DCu), 0x00575ED9);  // 00575ED3 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00575ED9 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00575EDC lea ecx, [esp+0x10]
    W8(c.esp + 0x80u, uint8_t((c.ebx & 0xFF)));  // 00575EE0 mov byte ptr [esp+0x80], bl
    CallAt(c, 0x0011D640, 0x00575EEC);  // 00575EE7 call 0x0011D640
    c.edx = R32(0x921E54u);  // 00575EEC mov edx, [0x00921E54]
    c.eax = R32(c.edx + 0xDE4u);  // 00575EF2 mov eax, [edx+0xDE4]
    Push(c, c.eax);  // 00575EF8 push eax
    CallAt(c, R32(0x92250Cu), 0x00575EFF);  // 00575EF9 call [0x0092250C]
    c.eax = R32(0x921E54u);  // 00575EFF mov eax, [0x00921E54]
    c.ecx = R32(c.eax + 0xDE4u);  // 00575F04 mov ecx, [eax+0xDE4]
    Push(c, c.ecx);  // 00575F0A push ecx
    c.edx = c.esp + 0x5Cu;  // 00575F0B lea edx, [esp+0x5C]
    Push(c, c.edx);  // 00575F0F push edx
    CallAt(c, R32(0x922BA0u), 0x00575F16);  // 00575F10 call [0x00922BA0]
    c.ecx = R32(c.eax);  // 00575F16 mov ecx, [eax]
    c.esp = c.esp + 0xCu;  // 00575F18 add esp, 0x0C
    W32(c.esp + 0x3Cu, c.ecx);  // 00575F1B mov [esp+0x3C], ecx
    c.edx = R32(c.eax + 0x4u);  // 00575F1F mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00575F22 mov eax, [eax+0x08]
    LoadSS(c, 2, R32(c.esp + 0x3Cu));  // 00575F25 movss xmm2, dword ptr [esp+0x3C]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(0x7F4E18u));  // 00575F2B addss xmm2, [0x007F4E18]
    W32(c.esp + 0x40u, c.edx);  // 00575F33 mov [esp+0x40], edx
    LoadSS(c, 1, R32(c.esp + 0x40u));  // 00575F37 movss xmm1, dword ptr [esp+0x40]
    W32(c.esp + 0x44u, c.eax);  // 00575F3D mov [esp+0x44], eax
    LoadSS(c, 0, R32(c.esp + 0x44u));  // 00575F41 movss xmm0, dword ptr [esp+0x44]
    Push(c, 0x805AFCu);  // 00575F47 push 0x805AFC
    c.ecx = c.esp + 0x14u;  // 00575F4C lea ecx, [esp+0x14]
    W32(c.esp + 0x64u, c.xmm[2].u[0]);  // 00575F50 movss [esp+0x64], xmm2
    W32(c.esp + 0x68u, c.xmm[1].u[0]);  // 00575F56 movss [esp+0x68], xmm1
    W32(c.esp + 0x6Cu, c.xmm[0].u[0]);  // 00575F5C movss [esp+0x6C], xmm0
    CallAt(c, 0x0011EB50, 0x00575F67);  // 00575F62 call 0x0011EB50
    c.ecx = R32(0x921E54u);  // 00575F67 mov ecx, [0x00921E54]
    c.eax = R32(c.ecx + 0xDE4u);  // 00575F6D mov eax, [ecx+0xDE4]
    Push(c, c.ebx);  // 00575F73 push ebx
    Push(c, c.ebx);  // 00575F74 push ebx
    Push(c, c.ebx);  // 00575F75 push ebx
    c.edx = c.esp + 0x1Cu;  // 00575F76 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00575F7A push edx
    Push(c, c.eax);  // 00575F7B push eax
    W8(c.esp + 0x94u, uint8_t(0x8u));  // 00575F7C mov byte ptr [esp+0x94], 0x08
    CallAt(c, R32(0x9221DCu), 0x00575F8A);  // 00575F84 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00575F8A add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00575F8D lea ecx, [esp+0x10]
    W8(c.esp + 0x80u, uint8_t((c.ebx & 0xFF)));  // 00575F91 mov byte ptr [esp+0x80], bl
    CallAt(c, 0x0011D640, 0x00575F9D);  // 00575F98 call 0x0011D640
    c.eax = R32(0x921E68u);  // 00575F9D mov eax, [0x00921E68]
    Push(c, 0x1u);  // 00575FA2 push 0x01
    Push(c, c.eax);  // 00575FA4 push eax
    CallAt(c, R32(0x922844u), 0x00575FAB);  // 00575FA5 call [0x00922844]
    c.ecx = R32(0x921E54u);  // 00575FAB mov ecx, [0x00921E54]
    c.eax = R32(c.ecx + 0xDE4u);  // 00575FB1 mov eax, [ecx+0xDE4]
    Push(c, 0x3DCCCCCDu);  // 00575FB7 push 0x3DCCCCCD
    Push(c, 0x3F000000u);  // 00575FBC push 0x3F000000
    Push(c, 0x3F800000u);  // 00575FC1 push 0x3F800000
    c.edx = c.esp + 0x74u;  // 00575FC6 lea edx, [esp+0x74]
    Push(c, c.edx);  // 00575FCA push edx
    Push(c, c.eax);  // 00575FCB push eax
    CallAt(c, R32(0x9227A8u), 0x00575FD2);  // 00575FCC call [0x009227A8]
    c.esp = c.esp + 0x1Cu;  // 00575FD2 add esp, 0x1C
    c.eax = 0xAE6D9D1Du;  // 00575FD5 mov eax, 0xAE6D9D1D
    Push(c, c.eax);  // 00575FDA push eax
    Push(c, c.ecx);  // 00575FDB push ecx
    c.ecx = R32(0x921E54u);  // 00575FDC mov ecx, [0x00921E54]
    c.edx = R32(c.ecx + 0xDE4u);  // 00575FE2 mov edx, [ecx+0xDE4]
    c.eax = c.esp;  // 00575FE8 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 00575FEA mov [esp+0x28], esp
    W32(c.eax, c.edx);  // 00575FEE mov [eax], edx
    CallAt(c, 0x0011E570, 0x00575FF5);  // 00575FF0 call 0x0011E570
    c.eax = R32(0x921E54u);  // 00575FF5 mov eax, [0x00921E54]
    c.ecx = R32(c.eax + 0xA20u);  // 00575FFA mov ecx, [eax+0xA20]
    c.eax = R32(c.eax + 0xDE4u);  // 00576000 mov eax, [eax+0xDE4]
    Push(c, c.ecx);  // 00576006 push ecx
    Push(c, c.eax);  // 00576007 push eax
    CallAt(c, R32(0x9224FCu), 0x0057600E);  // 00576008 call [0x009224FC]
    c.eax = R32(0x921E68u);  // 0057600E mov eax, [0x00921E68]
    Push(c, 0x1u);  // 00576013 push 0x01
    Push(c, c.eax);  // 00576015 push eax
    CallAt(c, R32(0x922844u), 0x0057601C);  // 00576016 call [0x00922844]
    LoadSS(c, 0, R32(0x805AF8u));  // 0057601C movss xmm0, dword ptr [0x00805AF8]
    c.esp = c.esp + 0x18u;  // 00576024 add esp, 0x18
    c.ecx = c.esp + 0x14u;  // 00576027 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0057602B push ecx
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0057602C movss [esp+0x18], xmm0
    LoadSS(c, 0, R32(0x83EB64u));  // 00576032 movss xmm0, dword ptr [0x0083EB64]
    c.edx = c.esp + 0x58u;  // 0057603A lea edx, [esp+0x58]
    Push(c, c.edx);  // 0057603E push edx
    Push(c, c.ecx);  // 0057603F push ecx
    c.ecx = R32(0x921E68u);  // 00576040 mov ecx, [0x00921E68]
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 00576046 movss [esp+0x60], xmm0
    LoadSS(c, 0, R32(0x83EB60u));  // 0057604C movss xmm0, dword ptr [0x0083EB60]
    c.eax = c.esp;  // 00576054 mov eax, esp
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 00576056 movss [esp+0x64], xmm0
    c.xmm[0] = X86Xmm{};  // 0057605C xorps xmm0, xmm0
    W32(c.esp + 0x2Cu, c.esp);  // 0057605F mov [esp+0x2C], esp
    W32(c.esp + 0x68u, c.xmm[0].u[0]);  // 00576063 movss [esp+0x68], xmm0
    W32(c.eax, c.ecx);  // 00576069 mov [eax], ecx
    Push(c, 0x128EF0u);  // 0057606B push 0x128EF0
    Push(c, c.ebx);  // 00576070 push ebx
    Push(c, c.ebx);  // 00576071 push ebx
    Push(c, c.ebx);  // 00576072 push ebx
    Push(c, c.ebx);  // 00576073 push ebx
    CallAt(c, 0x0052D160, 0x00576079);  // 00576074 call 0x0052D160
    c.edx = R32(0x921E68u);  // 00576079 mov edx, [0x00921E68]
    Push(c, 0x1u);  // 0057607F push 0x01
    Push(c, c.edx);  // 00576081 push edx
    CallAt(c, R32(0x922844u), 0x00576088);  // 00576082 call [0x00922844]
    c.esp = c.esp + 0x28u;  // 00576088 add esp, 0x28
    Push(c, 0x83AB88u);  // 0057608B push 0x83AB88
    c.ecx = c.esp + 0x18u;  // 00576090 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00576099);  // 00576094 call 0x0011EB50
    c.esi = c.eax;  // 00576099 mov esi, eax
    c.eax = R32(0x921E68u);  // 0057609B mov eax, [0x00921E68]
    Push(c, c.eax);  // 005760A0 push eax
    c.ecx = c.esp + 0x4Cu;  // 005760A1 lea ecx, [esp+0x4C]
    Push(c, c.ecx);  // 005760A5 push ecx
    W8(c.esp + 0x88u, uint8_t(0x9u));  // 005760A6 mov byte ptr [esp+0x88], 0x09
    CallAt(c, R32(0x922B20u), 0x005760B4);  // 005760AE call [0x00922B20]
    c.edx = R32(c.eax);  // 005760B4 mov edx, [eax]
    W32(c.esp + 0x5Cu, c.edx);  // 005760B6 mov [esp+0x5C], edx
    c.ecx = R32(c.eax + 0x4u);  // 005760BA mov ecx, [eax+0x04]
    W32(c.esp + 0x60u, c.ecx);  // 005760BD mov [esp+0x60], ecx
    c.edx = R32(c.eax + 0x8u);  // 005760C1 mov edx, [eax+0x08]
    Push(c, c.ebx);  // 005760C4 push ebx
    c.eax = c.esp + 0x60u;  // 005760C5 lea eax, [esp+0x60]
    Push(c, c.eax);  // 005760C9 push eax
    Push(c, c.esi);  // 005760CA push esi
    W32(c.esp + 0x70u, c.edx);  // 005760CB mov [esp+0x70], edx
    CallAt(c, R32(0x9222F0u), 0x005760D5);  // 005760CF call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 005760D5 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 005760D8 lea ecx, [esp+0x14]
    c.esi = c.eax;  // 005760DC mov esi, eax
    W8(c.esp + 0x80u, uint8_t((c.ebx & 0xFF)));  // 005760DE mov byte ptr [esp+0x80], bl
    CallAt(c, 0x0011D640, 0x005760EA);  // 005760E5 call 0x0011D640
    c.ecx = R32(0x921E68u);  // 005760EA mov ecx, [0x00921E68]
    Push(c, c.ecx);  // 005760F0 push ecx
    c.edx = c.esp + 0x58u;  // 005760F1 lea edx, [esp+0x58]
    Push(c, c.edx);  // 005760F5 push edx
    CallAt(c, R32(0x922BA0u), 0x005760FC);  // 005760F6 call [0x00922BA0]
    c.edx = R32(c.eax);  // 005760FC mov edx, [eax]
    Push(c, c.ecx);  // 005760FE push ecx
    c.ecx = c.esp;  // 005760FF mov ecx, esp
    W32(c.ecx, c.edx);  // 00576101 mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 00576103 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00576106 mov eax, [eax+0x08]
    W32(c.ecx + 0x4u, c.edx);  // 00576109 mov [ecx+0x04], edx
    Push(c, c.esi);  // 0057610C push esi
    W32(c.ecx + 0x8u, c.eax);  // 0057610D mov [ecx+0x08], eax
    CallAt(c, R32(0x922BA4u), 0x00576116);  // 00576110 call [0x00922BA4]
    c.ecx = R32(0x921E68u);  // 00576116 mov ecx, [0x00921E68]
    Push(c, c.esi);  // 0057611C push esi
    Push(c, c.ecx);  // 0057611D push ecx
    CallAt(c, R32(0x9224FCu), 0x00576124);  // 0057611E call [0x009224FC]
    c.edx = R32(0x921E68u);  // 00576124 mov edx, [0x00921E68]
    Push(c, 0x1u);  // 0057612A push 0x01
    Push(c, c.edx);  // 0057612C push edx
    CallAt(c, R32(0x922844u), 0x00576133);  // 0057612D call [0x00922844]
    c.eax = 0u;  // 00576133 xor eax, eax
    c.esp = c.esp + 0x20u;  // 00576135 add esp, 0x20
    c.edi = 0u;  // 00576138 xor edi, edi
    SetLow8(c.eax, (int32_t(c.ebp) > int32_t(c.ebx)) ? 1u : 0u);  // 0057613C setnle al
    W32(c.esp + 0x20u, c.ebp);  // 0057613F mov [esp+0x20], ebp
    if (c.eax == c.ebx) goto loc_0057625F;  // 00576145 jz 0x0057625F
    goto loc_00576150;  // 0057614B jmp 0x00576150
loc_00576150:
    if (c.edi < c.ebp) {  // 00576152 jnb 0x0057615D
        c.eax = R32(c.esp + 0x24u);  // 00576154 mov eax, [esp+0x24]
        c.eax = c.eax + c.edi * 4;  // 00576158 lea eax, [eax+edi*4]
        goto loc_00576179;  // 0057615B jmp 0x00576179
    }
    c.eax = c.edi + 0x1u;  // 0057615D lea eax, [edi+0x01]
    c.ecx = c.eax + 0x3u;  // 00576160 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 00576163 push ecx
    Push(c, c.eax);  // 00576164 push eax
    c.ecx = c.esp + 0x2Cu;  // 00576165 lea ecx, [esp+0x2C]
    CallAt(c, 0x00015A90, 0x0057616E);  // 00576169 call 0x00015A90
    c.edx = R32(c.esp + 0x24u);  // 0057616E mov edx, [esp+0x24]
    c.ebp = R32(c.esp + 0x2Cu);  // 00576172 mov ebp, [esp+0x2C]
    c.eax = c.edx + c.edi * 4;  // 00576176 lea eax, [edx+edi*4]
loc_00576179:
    c.eax = R32(c.eax);  // 00576179 mov eax, [eax]
    Push(c, c.eax);  // 0057617B push eax
    c.ecx = c.esp + 0x4Cu;  // 0057617C lea ecx, [esp+0x4C]
    Push(c, c.ecx);  // 00576180 push ecx
    CallAt(c, R32(0x922B20u), 0x00576187);  // 00576181 call [0x00922B20]
    c.edx = R32(c.eax);  // 00576187 mov edx, [eax]
    W32(c.esp + 0x38u, c.edx);  // 00576189 mov [esp+0x38], edx
    c.ecx = R32(c.eax + 0x4u);  // 0057618D mov ecx, [eax+0x04]
    W32(c.esp + 0x3Cu, c.ecx);  // 00576190 mov [esp+0x3C], ecx
    c.edx = R32(c.eax + 0x8u);  // 00576194 mov edx, [eax+0x08]
    c.eax = R32(0x921E68u);  // 00576197 mov eax, [0x00921E68]
    Push(c, c.eax);  // 0057619C push eax
    c.ecx = c.esp + 0x48u;  // 0057619D lea ecx, [esp+0x48]
    Push(c, c.ecx);  // 005761A1 push ecx
    W32(c.esp + 0x48u, c.edx);  // 005761A2 mov [esp+0x48], edx
    CallAt(c, R32(0x922B20u), 0x005761AC);  // 005761A6 call [0x00922B20]
    c.edx = R32(c.eax);  // 005761AC mov edx, [eax]
    W32(c.esp + 0x64u, c.edx);  // 005761AE mov [esp+0x64], edx
    c.ecx = R32(c.eax + 0x4u);  // 005761B2 mov ecx, [eax+0x04]
    W32(c.esp + 0x68u, c.ecx);  // 005761B5 mov [esp+0x68], ecx
    c.edx = R32(c.eax + 0x8u);  // 005761B9 mov edx, [eax+0x08]
    c.eax = c.esp + 0x40u;  // 005761BC lea eax, [esp+0x40]
    Push(c, c.eax);  // 005761C0 push eax
    c.ecx = c.esp + 0x68u;  // 005761C1 lea ecx, [esp+0x68]
    Push(c, c.ecx);  // 005761C5 push ecx
    W32(c.esp + 0x74u, c.edx);  // 005761C6 mov [esp+0x74], edx
    CallAt(c, R32(0x922268u), 0x005761D0);  // 005761CA call [0x00922268]
    { uint32_t ea = (uint32_t)(0x83EF7Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 005761D0 fmul [0x0083EF7C]
    FstpF(c, c.esp + 0x2Cu);  // 005761D6 fstp [esp+0x2C]
    c.eax = R32(c.esp + 0x2Cu);  // 005761DA mov eax, [esp+0x2C]
    W32(c.esp + 0x28u, c.eax);  // 005761DE mov [esp+0x28], eax
    x87_push(c, double(F(c.esp + 0x28u)));  // 005761E2 fld [esp+0x28]
    { uint32_t ea = (uint32_t)(0x83EC24u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 005761E6 fmul [0x0083EC24]
    W32(c.esp + 0x28u, c.eax);  // 005761EC mov [esp+0x28], eax
    FstpF(c, c.esp + 0x30u);  // 005761F0 fstp [esp+0x30]
    x87_push(c, double(F(c.esp + 0x28u)));  // 005761F4 fld [esp+0x28]
    c.edx = R32(c.esp + 0x30u);  // 005761F8 mov edx, [esp+0x30]
    { uint32_t ea = (uint32_t)(0x83EB24u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 005761FC fmul [0x0083EB24]
    Push(c, c.edx);  // 00576202 push edx
    c.edx = c.esp + 0x4Cu;  // 00576203 lea edx, [esp+0x4C]
    FstpF(c, c.esp + 0x38u);  // 00576207 fstp [esp+0x38]
    c.ecx = R32(c.esp + 0x38u);  // 0057620B mov ecx, [esp+0x38]
    Push(c, c.ecx);  // 0057620F push ecx
    Push(c, c.eax);  // 00576210 push eax
    Push(c, c.edx);  // 00576211 push edx
    Push(c, c.esi);  // 00576212 push esi
    CallAt(c, R32(0x922794u), 0x00576219);  // 00576213 call [0x00922794]
    c.esp = c.esp + 0x2Cu;  // 00576219 add esp, 0x2C
    c.eax = 0x2A63B2D6u;  // 0057621C mov eax, 0x2A63B2D6
    Push(c, c.eax);  // 00576221 push eax
    Push(c, c.ecx);  // 00576222 push ecx
    c.eax = c.esp;  // 00576223 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00576225 mov [esp+0x18], esp
    W32(c.eax, c.esi);  // 00576229 mov [eax], esi
    CallAt(c, 0x0011E570, 0x00576230);  // 0057622B call 0x0011E570
    c.eax = R32(0x921E68u);  // 00576230 mov eax, [0x00921E68]
    Push(c, 0x1u);  // 00576235 push 0x01
    Push(c, c.eax);  // 00576237 push eax
    CallAt(c, R32(0x922844u), 0x0057623E);  // 00576238 call [0x00922844]
    Push(c, 0x3E800000u);  // 0057623E push 0x3E800000
    CallAt(c, 0x0011E4F0, 0x00576248);  // 00576243 call 0x0011E4F0
    c.edx = R32(c.esp + 0x34u);  // 00576248 mov edx, [esp+0x34]
    c.esp = c.esp + 0x14u;  // 0057624C add esp, 0x14
    c.edi = c.edi + 1u;  // 0057624F inc edi
    c.eax = 0u;  // 00576250 xor eax, eax
    SetLow8(c.eax, (int32_t(c.edi) < int32_t(c.edx)) ? 1u : 0u);  // 00576254 setl al
    if (c.eax != c.ebx) goto loc_00576150;  // 00576259 jnz 0x00576150
loc_0057625F:
    LoadSS(c, 0, R32(0x83EB58u));  // 0057625F movss xmm0, dword ptr [0x0083EB58]
    Push(c, c.ecx);  // 00576267 push ecx
    c.eax = c.esp;  // 00576268 mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 0057626A movss [eax], xmm0
    LoadSS(c, 0, R32(0x805AF4u));  // 0057626E movss xmm0, dword ptr [0x00805AF4]
    W32(c.esp + 0x24u, c.esp);  // 00576276 mov [esp+0x24], esp
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0057627A movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x83EB60u));  // 00576280 movss xmm0, dword ptr [0x0083EB60]
    c.edx = R32(c.esp + 0x40u);  // 00576288 mov edx, [esp+0x40]
    c.esp = c.esp - 0xCu;  // 0057628C sub esp, 0x0C
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 0057628F movss [esp+0x50], xmm0
    c.eax = R32(c.esp + 0x50u);  // 00576295 mov eax, [esp+0x50]
    c.xmm[0] = X86Xmm{};  // 00576299 xorps xmm0, xmm0
    c.ecx = c.esp;  // 0057629C mov ecx, esp
    W32(c.ecx, c.edx);  // 0057629E mov [ecx], edx
    W32(c.ecx + 0x4u, c.eax);  // 005762A0 mov [ecx+0x04], eax
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 005762A3 movss [esp+0x54], xmm0
    c.edx = R32(c.esp + 0x54u);  // 005762A9 mov edx, [esp+0x54]
    Push(c, c.ecx);  // 005762AD push ecx
    W32(c.ecx + 0x8u, c.edx);  // 005762AE mov [ecx+0x08], edx
    c.ecx = R32(0x921E68u);  // 005762B1 mov ecx, [0x00921E68]
    c.eax = c.esp;  // 005762B7 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 005762B9 mov [esp+0x34], esp
    W32(c.eax, c.ecx);  // 005762BD mov [eax], ecx
    CallAt(c, 0x00128EF0, 0x005762C4);  // 005762BF call 0x00128EF0
    c.edx = R32(0x921E68u);  // 005762C4 mov edx, [0x00921E68]
    Push(c, 0x1u);  // 005762CA push 0x01
    Push(c, c.edx);  // 005762CC push edx
    CallAt(c, R32(0x922844u), 0x005762D3);  // 005762CD call [0x00922844]
    c.eax = R32(0x921E54u);  // 005762D3 mov eax, [0x00921E54]
    c.eax = R32(c.eax + 0xDE4u);  // 005762D8 mov eax, [eax+0xDE4]
    Push(c, c.eax);  // 005762DE push eax
    CallAt(c, R32(0x92250Cu), 0x005762E5);  // 005762DF call [0x0092250C]
    c.ecx = R32(0x921E68u);  // 005762E5 mov ecx, [0x00921E68]
    Push(c, 0x1u);  // 005762EB push 0x01
    Push(c, c.ecx);  // 005762ED push ecx
    CallAt(c, R32(0x922844u), 0x005762F4);  // 005762EE call [0x00922844]
    c.esp = c.esp + 0x28u;  // 005762F4 add esp, 0x28
    Push(c, 0x8054A8u);  // 005762F7 push 0x8054A8
    c.ecx = c.esp + 0x14u;  // 005762FC lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00576305);  // 00576300 call 0x0011EB50
    c.edx = R32(0x921E54u);  // 00576305 mov edx, [0x00921E54]
    c.eax = R32(c.edx + 0xDE4u);  // 0057630B mov eax, [edx+0xDE4]
    Push(c, c.ebx);  // 00576311 push ebx
    Push(c, c.ebx);  // 00576312 push ebx
    Push(c, c.ebx);  // 00576313 push ebx
    c.ecx = c.esp + 0x1Cu;  // 00576314 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00576318 push ecx
    Push(c, c.eax);  // 00576319 push eax
    W8(c.esp + 0x94u, uint8_t(0xAu));  // 0057631A mov byte ptr [esp+0x94], 0x0A
    CallAt(c, R32(0x9221DCu), 0x00576328);  // 00576322 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00576328 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0057632B lea ecx, [esp+0x10]
    W8(c.esp + 0x80u, uint8_t((c.ebx & 0xFF)));  // 0057632F mov byte ptr [esp+0x80], bl
    CallAt(c, 0x0011D640, 0x0057633B);  // 00576336 call 0x0011D640
    c.esi = 0u;  // 0057633B xor esi, esi
    c.ecx = c.ecx;  // 0057633D lea ecx, [ecx]
loc_00576340:
    c.edx = R32(0x921E54u);  // 00576340 mov edx, [0x00921E54]
    c.eax = R32(c.edx + 0xDE4u);  // 00576346 mov eax, [edx+0xDE4]
    Push(c, c.eax);  // 0057634C push eax
    c.ecx = c.esp + 0x70u;  // 0057634D lea ecx, [esp+0x70]
    Push(c, c.ecx);  // 00576351 push ecx
    CallAt(c, R32(0x922BA0u), 0x00576358);  // 00576352 call [0x00922BA0]
    c.edx = R32(c.eax);  // 00576358 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 0057635A mov ecx, [eax+0x04]
    W32(c.esp + 0x50u, c.edx);  // 0057635D mov [esp+0x50], edx
    c.edx = R32(c.eax + 0x8u);  // 00576361 mov edx, [eax+0x08]
    LoadSS(c, 2, R32(c.esp + 0x50u));  // 00576364 movss xmm2, dword ptr [esp+0x50]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(0x83EC9Cu));  // 0057636A addss xmm2, [0x0083EC9C]
    Push(c, c.ecx);  // 00576372 push ecx
    W32(c.esp + 0x58u, c.ecx);  // 00576373 mov [esp+0x58], ecx
    LoadSS(c, 1, R32(c.esp + 0x58u));  // 00576377 movss xmm1, dword ptr [esp+0x58]
    W32(c.esp + 0x5Cu, c.edx);  // 0057637D mov [esp+0x5C], edx
    LoadSS(c, 0, R32(c.esp + 0x5Cu));  // 00576381 movss xmm0, dword ptr [esp+0x5C]
    W32(c.esp + 0x60u, c.xmm[2].u[0]);  // 00576387 movss [esp+0x60], xmm2
    c.ecx = R32(c.esp + 0x60u);  // 0057638D mov ecx, [esp+0x60]
    c.eax = c.esp;  // 00576391 mov eax, esp
    W32(c.eax, c.ecx);  // 00576393 mov [eax], ecx
    W32(c.esp + 0x64u, c.xmm[1].u[0]);  // 00576395 movss [esp+0x64], xmm1
    c.edx = R32(c.esp + 0x64u);  // 0057639B mov edx, [esp+0x64]
    W32(c.eax + 0x4u, c.edx);  // 0057639F mov [eax+0x04], edx
    c.edx = R32(0x921E54u);  // 005763A2 mov edx, [0x00921E54]
    W32(c.esp + 0x68u, c.xmm[0].u[0]);  // 005763A8 movss [esp+0x68], xmm0
    c.ecx = R32(c.esp + 0x68u);  // 005763AE mov ecx, [esp+0x68]
    W32(c.eax + 0x8u, c.ecx);  // 005763B2 mov [eax+0x08], ecx
    c.eax = R32(c.edx + 0xDE4u);  // 005763B5 mov eax, [edx+0xDE4]
    Push(c, c.eax);  // 005763BB push eax
    CallAt(c, R32(0x922BA4u), 0x005763C2);  // 005763BC call [0x00922BA4]
    c.esp = c.esp + 0x10u;  // 005763C2 add esp, 0x10
    Push(c, 0x8007C4u);  // 005763C5 push 0x8007C4
    c.ecx = c.esp + 0x24u;  // 005763CA lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x005763D3);  // 005763CE call 0x0011EB50
    c.ecx = R32(0x921E54u);  // 005763D3 mov ecx, [0x00921E54]
    LoadSS(c, 0, R32(0x922EB8u));  // 005763D9 movss xmm0, dword ptr [0x00922EB8]
    c.ecx = R32(c.ecx + 0xBDCu);  // 005763E1 mov ecx, [ecx+0xBDC]
    Push(c, c.eax);  // 005763E7 push eax
    c.edx = c.esp + 0x40u;  // 005763E8 lea edx, [esp+0x40]
    Push(c, c.edx);  // 005763EC push edx
    Push(c, c.ecx);  // 005763ED push ecx
    W8(c.esp + 0x8Cu, uint8_t(0xBu));  // 005763EE mov byte ptr [esp+0x8C], 0x0B
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 005763F6 movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 005763FC movss [esp+0x4C], xmm0
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 00576402 movss [esp+0x50], xmm0
    CallAt(c, R32(0x92261Cu), 0x0057640E);  // 00576408 call [0x0092261C]
    c.ecx = R32(c.esp + 0x48u);  // 0057640E mov ecx, [esp+0x48]
    c.edx = R32(c.esp + 0x4Cu);  // 00576412 mov edx, [esp+0x4C]
    c.eax = c.esp;  // 00576416 mov eax, esp
    W32(c.eax, c.ecx);  // 00576418 mov [eax], ecx
    c.ecx = R32(c.esp + 0x50u);  // 0057641A mov ecx, [esp+0x50]
    W32(c.eax + 0x4u, c.edx);  // 0057641E mov [eax+0x04], edx
    c.edx = R32(0x921E54u);  // 00576421 mov edx, [0x00921E54]
    W32(c.eax + 0x8u, c.ecx);  // 00576427 mov [eax+0x08], ecx
    c.eax = R32(c.edx + 0xDE4u);  // 0057642A mov eax, [edx+0xDE4]
    Push(c, c.eax);  // 00576430 push eax
    CallAt(c, R32(0x922B24u), 0x00576437);  // 00576431 call [0x00922B24]
    c.esp = c.esp + 0x10u;  // 00576437 add esp, 0x10
    c.ecx = c.esp + 0x20u;  // 0057643A lea ecx, [esp+0x20]
    W8(c.esp + 0x80u, uint8_t((c.ebx & 0xFF)));  // 0057643E mov byte ptr [esp+0x80], bl
    CallAt(c, 0x0011D640, 0x0057644A);  // 00576445 call 0x0011D640
    CallAt(c, R32(0x9223C8u), 0x00576450);  // 0057644A call [0x009223C8]
    FstpF(c, c.esp + 0x1Cu);  // 00576450 fstp [esp+0x1C]
    LoadSS(c, 0, R32(c.esp + 0x1Cu));  // 00576454 movss xmm0, dword ptr [esp+0x1C]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83ED7Cu));  // 0057645A mulss xmm0, [0x0083ED7C]
    c.ecx = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 00576462 cvttss2si ecx, xmm0
    Push(c, c.ecx);  // 00576466 push ecx
    CallAt(c, 0x0011E540, 0x0057646C);  // 00576467 call 0x0011E540
    c.esp = c.esp + 0x4u;  // 0057646C add esp, 0x04
    c.esi = c.esi + 1u;  // 0057646F inc esi
    c.eax = 0u;  // 00576470 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(0x1Eu)) ? 1u : 0u);  // 00576475 setl al
    if (c.eax != c.ebx) goto loc_00576340;  // 0057647A jnz 0x00576340
    LoadSS(c, 0, R32(0x83EB58u));  // 00576480 movss xmm0, dword ptr [0x0083EB58]
    Push(c, c.ecx);  // 00576488 push ecx
    c.eax = c.esp;  // 00576489 mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 0057648B movss [eax], xmm0
    LoadSS(c, 0, R32(0x83EB64u));  // 0057648F movss xmm0, dword ptr [0x0083EB64]
    W32(c.esp + 0x24u, c.esp);  // 00576497 mov [esp+0x24], esp
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 0057649B movss [esp+0x58], xmm0
    LoadSS(c, 0, R32(0x83EB60u));  // 005764A1 movss xmm0, dword ptr [0x0083EB60]
    c.eax = R32(c.esp + 0x58u);  // 005764A9 mov eax, [esp+0x58]
    c.esp = c.esp - 0xCu;  // 005764AD sub esp, 0x0C
    W32(c.esp + 0x68u, c.xmm[0].u[0]);  // 005764B0 movss [esp+0x68], xmm0
    c.ecx = R32(c.esp + 0x68u);  // 005764B6 mov ecx, [esp+0x68]
    c.xmm[0] = X86Xmm{};  // 005764BA xorps xmm0, xmm0
    c.edx = c.esp;  // 005764BD mov edx, esp
    W32(c.edx, c.eax);  // 005764BF mov [edx], eax
    W32(c.esp + 0x6Cu, c.xmm[0].u[0]);  // 005764C1 movss [esp+0x6C], xmm0
    c.eax = R32(c.esp + 0x6Cu);  // 005764C7 mov eax, [esp+0x6C]
    W32(c.edx + 0x4u, c.ecx);  // 005764CB mov [edx+0x04], ecx
    Push(c, c.ecx);  // 005764CE push ecx
    c.ecx = R32(0x921E68u);  // 005764CF mov ecx, [0x00921E68]
    W32(c.edx + 0x8u, c.eax);  // 005764D5 mov [edx+0x08], eax
    c.eax = c.esp;  // 005764D8 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 005764DA mov [esp+0x34], esp
    W32(c.eax, c.ecx);  // 005764DE mov [eax], ecx
    CallAt(c, 0x00128EF0, 0x005764E5);  // 005764E0 call 0x00128EF0
    c.edx = R32(0x921E68u);  // 005764E5 mov edx, [0x00921E68]
    Push(c, 0x1u);  // 005764EB push 0x01
    Push(c, c.edx);  // 005764ED push edx
    CallAt(c, R32(0x922844u), 0x005764F4);  // 005764EE call [0x00922844]
    c.eax = R32(0x921E54u);  // 005764F4 mov eax, [0x00921E54]
    c.esp = c.esp + 0x1Cu;  // 005764F9 add esp, 0x1C
    if (c.eax != c.ebx) {  // 005764FE jz 0x00576505
        c.eax = c.eax + 0x4u;  // 00576500 add eax, 0x04
        goto loc_00576507;  // 00576503 jmp 0x00576507
    }
    c.eax = 0u;  // 00576505 xor eax, eax
loc_00576507:
    c.eax = R32(c.eax);  // 00576507 mov eax, [eax]
    Push(c, 0x8C18FB0Fu);  // 00576509 push 0x8C18FB0F
    Push(c, c.eax);  // 0057650E push eax
    CallAt(c, R32(0x9221A4u), 0x00576515);  // 0057650F call [0x009221A4]
    c.eax = R32(c.esp + 0x2Cu);  // 00576515 mov eax, [esp+0x2C]
    c.esp = c.esp + 0x8u;  // 00576519 add esp, 0x08
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x80u, 0xFFFFFFFFu);  // 0057651E mov dword ptr [esp+0x80], 0xFFFFFFFF
    if (ua != ub) {  // 00576529 jz 0x00576534
        Push(c, c.eax);  // 0057652B push eax
        CallAt(c, 0x002F5E10, 0x00576531);  // 0057652C call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00576531 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x78u);  // 00576534 mov ecx, [esp+0x78]
    c.edi = Pop(c);  // 00576538 pop edi
    c.esi = Pop(c);  // 00576539 pop esi
    c.ebp = Pop(c);  // 0057653A pop ebp
    W32(c.fs_base, c.ecx);  // 0057653B mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00576542 pop ebx
    c.esp = c.esp + 0x74u;  // 00576543 add esp, 0x74
    return Ret(c);  // 00576546 ret
}

// BroLvl_liberator_PlaneExplode (0057B1B0): calls the script interface's Scr_EndOn, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's Scr_RandomFloat, Scr_StartThread_ent_i_f_LIBEATOR ("lib_plane_explode_a", "lib_plane_explode_b"), ScrField_003768B8_IsDefined_LIBEATOR, Scr_StartThread_ent_i_f_LIBEATOR ("fire_trail_fighter_pushed_b_lc"), ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, ScrField_003768B8_IsDefined_LIBEATOR, Scr_StartThread_ent_i_f_LIBEATOR ("fire_trail_fighter_pushed_b_lc"), ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, ScrField_003768B8_IsDefined_LIBEATOR, Scr_StartThread_ent_i_f_LIBEATOR ("fire_trail_fighter_pushed_b_lc"), ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, ScrField_003768B8_IsDefined_LIBEATOR, Scr_StartThread_ent_i_f_LIBEATOR ("fire_trail_fighter_pushed_b_lc"), ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's ScrEnt_GetAngles, the script interface's Scr_AnglesToForward, the script interface's ScrEnt_GetAngles, the script interface's Scr_AnglesToRight, the script interface's GScr_GetTagOrigin ("tag_tankspawn"), the script interface's GScr_Spawn ("script_model"), the script interface's GScr_SetModel ("proppanzer.xmp"), the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_SetAngles, the script interface's GScr_LinkTo, the script interface's GScr_PhysicsLaunch, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's Scr_RandomFloat, the script interface's GScr_PhysicsLaunch (2 times), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_WaitFrames, the script interface's Scr_RandomFloat, the script interface's GScr_PhysicsLaunch (2 times), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_WaitFrames, the script interface's Scr_RandomFloat, the script interface's GScr_PhysicsLaunch (2 times), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_WaitFrames, the script interface's Scr_RandomFloat, the script interface's GScr_PhysicsLaunch, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_PhysicsLaunch, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread; threads of BroLvl_liberator_BombWaterImpact; in an SEH frame, its script strings released
void BroLvl_liberator_PlaneExplode(X86Context& c) {
    uint32_t ua = 0;
    double da = 0, db = 0;
    c.eax = R32(c.fs_base);  // 0057B1B0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0057B1B6 push 0xFFFFFFFF
    Push(c, 0x34C948u);  // 0057B1B8 push 0x34C948
    Push(c, c.eax);  // 0057B1BD push eax
    W32(c.fs_base, c.esp);  // 0057B1BE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x78u;  // 0057B1C5 sub esp, 0x78
    Push(c, c.ebx);  // 0057B1C8 push ebx
    Push(c, c.ebp);  // 0057B1C9 push ebp
    Push(c, c.esi);  // 0057B1CA push esi
    Push(c, c.edi);  // 0057B1CB push edi
    c.edi = R32(c.esp + 0x98u);  // 0057B1CC mov edi, [esp+0x98]
    Push(c, 0x6730AE8u);  // 0057B1D3 push 0x6730AE8
    Push(c, c.edi);  // 0057B1D8 push edi
    CallAt(c, R32(0x922188u), 0x0057B1DF);  // 0057B1D9 call [0x00922188]
    Push(c, c.edi);  // 0057B1DF push edi
    CallAt(c, 0x0011DB20, 0x0057B1E5);  // 0057B1E0 call 0x0011DB20
    c.esi = c.eax;  // 0057B1E5 mov esi, eax
    c.esp = c.esp + 0xCu;  // 0057B1E7 add esp, 0x0C
    if (c.esi == 0) {  // 0057B1EC jnz 0x0057B1F3
        c.esi = 0x922E94u;  // 0057B1EE mov esi, 0x922E94
    }
    Push(c, 0xA6289AC2u);  // 0057B1F3 push 0xA6289AC2
    c.ecx = c.esi;  // 0057B1F8 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0057B1FF);  // 0057B1FA call 0x0011DB70
    if (c.eax == 0) {  // 0057B201 jnz 0x0057B210
        Push(c, c.eax);  // 0057B203 push eax
        Push(c, 0xA6289AC2u);  // 0057B204 push 0xA6289AC2
        c.ecx = c.esi;  // 0057B209 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0057B210);  // 0057B20B call 0x0011EA10
    }
    c.ebp = R32(c.eax);  // 0057B210 mov ebp, [eax]
    Push(c, c.ebp);  // 0057B212 push ebp
    W32(c.esp + 0x18u, c.ebp);  // 0057B213 mov [esp+0x18], ebp
    CallAt(c, 0x0011DB20, 0x0057B21C);  // 0057B217 call 0x0011DB20
    c.esi = c.eax;  // 0057B21C mov esi, eax
    c.esp = c.esp + 0x4u;  // 0057B21E add esp, 0x04
    if (c.esi == 0) {  // 0057B223 jnz 0x0057B22A
        c.esi = 0x922E94u;  // 0057B225 mov esi, 0x922E94
    }
    Push(c, 0x36B205u);  // 0057B22A push 0x36B205
    c.ecx = c.esi;  // 0057B22F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0057B236);  // 0057B231 call 0x0011DB70
    if (c.eax == 0) {  // 0057B238 jnz 0x0057B247
        Push(c, c.eax);  // 0057B23A push eax
        Push(c, 0x36B205u);  // 0057B23B push 0x36B205
        c.ecx = c.esi;  // 0057B240 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0057B247);  // 0057B242 call 0x0011EA10
    }
    c.ebx = R32(c.eax);  // 0057B247 mov ebx, [eax]
    Push(c, c.ebp);  // 0057B249 push ebp
    CallAt(c, 0x0011DB20, 0x0057B24F);  // 0057B24A call 0x0011DB20
    c.esi = c.eax;  // 0057B24F mov esi, eax
    c.esp = c.esp + 0x4u;  // 0057B251 add esp, 0x04
    if (c.esi == 0) {  // 0057B256 jnz 0x0057B25D
        c.esi = 0x922E94u;  // 0057B258 mov esi, 0x922E94
    }
    Push(c, 0x6FA29A7u);  // 0057B25D push 0x6FA29A7
    c.ecx = c.esi;  // 0057B262 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0057B269);  // 0057B264 call 0x0011DB70
    if (c.eax == 0) {  // 0057B26B jnz 0x0057B27A
        Push(c, c.eax);  // 0057B26D push eax
        Push(c, 0x6FA29A7u);  // 0057B26E push 0x6FA29A7
        c.ecx = c.esi;  // 0057B273 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0057B27A);  // 0057B275 call 0x0011EA10
    }
    c.ebp = R32(c.eax);  // 0057B27A mov ebp, [eax]
    c.eax = R32(c.esp + 0x14u);  // 0057B27C mov eax, [esp+0x14]
    Push(c, c.eax);  // 0057B280 push eax
    CallAt(c, 0x0011DB20, 0x0057B286);  // 0057B281 call 0x0011DB20
    c.esi = c.eax;  // 0057B286 mov esi, eax
    c.esp = c.esp + 0x4u;  // 0057B288 add esp, 0x04
    if (c.esi == 0) {  // 0057B28D jnz 0x0057B294
        c.esi = 0x922E94u;  // 0057B28F mov esi, 0x922E94
    }
    Push(c, 0x71A29A7u);  // 0057B294 push 0x71A29A7
    c.ecx = c.esi;  // 0057B299 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0057B2A0);  // 0057B29B call 0x0011DB70
    if (c.eax == 0) {  // 0057B2A2 jnz 0x0057B2B1
        Push(c, c.eax);  // 0057B2A4 push eax
        Push(c, 0x71A29A7u);  // 0057B2A5 push 0x71A29A7
        c.ecx = c.esi;  // 0057B2AA mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0057B2B1);  // 0057B2AC call 0x0011EA10
    }
    c.edx = R32(c.esp + 0x14u);  // 0057B2B1 mov edx, [esp+0x14]
    c.ecx = R32(c.eax);  // 0057B2B5 mov ecx, [eax]
    Push(c, c.edx);  // 0057B2B7 push edx
    W32(c.esp + 0x1Cu, c.ecx);  // 0057B2B8 mov [esp+0x1C], ecx
    CallAt(c, 0x0011DB20, 0x0057B2C1);  // 0057B2BC call 0x0011DB20
    c.esi = c.eax;  // 0057B2C1 mov esi, eax
    c.esp = c.esp + 0x4u;  // 0057B2C3 add esp, 0x04
    if (c.esi == 0) {  // 0057B2C8 jnz 0x0057B2CF
        c.esi = 0x922E94u;  // 0057B2CA mov esi, 0x922E94
    }
    Push(c, 0x3B894Cu);  // 0057B2CF push 0x3B894C
    c.ecx = c.esi;  // 0057B2D4 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0057B2DB);  // 0057B2D6 call 0x0011DB70
    if (c.eax == 0) {  // 0057B2DD jnz 0x0057B2EC
        Push(c, c.eax);  // 0057B2DF push eax
        Push(c, 0x3B894Cu);  // 0057B2E0 push 0x3B894C
        c.ecx = c.esi;  // 0057B2E5 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0057B2EC);  // 0057B2E7 call 0x0011EA10
    }
    c.eax = R32(c.eax);  // 0057B2EC mov eax, [eax]
    Push(c, 0x3F800000u);  // 0057B2EE push 0x3F800000
    W32(c.esp + 0x20u, c.eax);  // 0057B2F3 mov [esp+0x20], eax
    CallAt(c, R32(0x922230u), 0x0057B2FD);  // 0057B2F7 call [0x00922230]
    x87_push(c, double(F(0x83EB24u)));  // 0057B2FD fld [0x0083EB24]
    c.esp = c.esp + 0x4u;  // 0057B303 add esp, 0x04
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 0057B306 fxch st1
    Push(c, c.ecx);  // 0057B308 push ecx
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 0057B309 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0057B30B fstp st0
    W32(c.esp + 0x24u, c.esp);  // 0057B30D mov [esp+0x24], esp
    c.ecx = c.esp;  // 0057B311 mov ecx, esp
    if (da >= db) {  // 0057B313 jb 0x0057B32D
        Push(c, 0x805920u);  // 0057B315 push 0x805920
        CallAt(c, 0x0011EB50, 0x0057B31F);  // 0057B31A call 0x0011EB50
        Push(c, c.ecx);  // 0057B31F push ecx
        c.ecx = c.esp + 0x28u;  // 0057B320 lea ecx, [esp+0x28]
        W32(c.esp + 0x28u, c.esp);  // 0057B324 mov [esp+0x28], esp
        c.eax = c.esp;  // 0057B328 mov eax, esp
        Push(c, c.ecx);  // 0057B32A push ecx
        goto loc_0057B343;  // 0057B32B jmp 0x0057B343
    }
    Push(c, 0x80590Cu);  // 0057B32D push 0x80590C
    CallAt(c, 0x0011EB50, 0x0057B337);  // 0057B332 call 0x0011EB50
    Push(c, c.ecx);  // 0057B337 push ecx
    c.edx = c.esp + 0x28u;  // 0057B338 lea edx, [esp+0x28]
    W32(c.esp + 0x28u, c.esp);  // 0057B33C mov [esp+0x28], esp
    c.eax = c.esp;  // 0057B340 mov eax, esp
    Push(c, c.edx);  // 0057B342 push edx
loc_0057B343:
    W32(c.eax, c.edi);  // 0057B343 mov [eax], edi
    CallAt(c, 0x0056F060, 0x0057B34A);  // 0057B345 call 0x0056F060
    c.esp = c.esp + 0xCu;  // 0057B34A add esp, 0x0C
    Push(c, c.ecx);  // 0057B34D push ecx
    c.eax = c.esp;  // 0057B34E mov eax, esp
    c.esi = c.esp + 0x17u;  // 0057B350 lea esi, [esp+0x17]
    W32(c.esp + 0x24u, c.esp);  // 0057B354 mov [esp+0x24], esp
    W32(c.eax, c.ebx);  // 0057B358 mov [eax], ebx
    CallAt(c, 0x0056AE40, 0x0057B35F);  // 0057B35A call 0x0056AE40
    SetLow8(c.eax, uint32_t(R8(c.eax)));  // 0057B35F mov al, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 0057B361 add esp, 0x04
    if ((c.eax & 0xFF) == 0) {  // 0057B366 jnz 0x0057B3C8
        Push(c, c.ecx);  // 0057B368 push ecx
        c.ecx = c.esp;  // 0057B369 mov ecx, esp
        W32(c.esp + 0x24u, c.esp);  // 0057B36B mov [esp+0x24], esp
        Push(c, 0x80578Cu);  // 0057B36F push 0x80578C
        CallAt(c, 0x0011EB50, 0x0057B379);  // 0057B374 call 0x0011EB50
        Push(c, c.ecx);  // 0057B379 push ecx
        c.eax = c.esp;  // 0057B37A mov eax, esp
        W32(c.eax, c.ebx);  // 0057B37C mov [eax], ebx
        c.eax = c.esp + 0x2Cu;  // 0057B37E lea eax, [esp+0x2C]
        W32(c.esp + 0x28u, c.esp);  // 0057B382 mov [esp+0x28], esp
        Push(c, c.eax);  // 0057B386 push eax
        CallAt(c, 0x0056F060, 0x0057B38C);  // 0057B387 call 0x0056F060
        Push(c, c.ebx);  // 0057B38C push ebx
        c.edi = c.eax;  // 0057B38D mov edi, eax
        CallAt(c, 0x0011DB20, 0x0057B394);  // 0057B38F call 0x0011DB20
        c.esi = c.eax;  // 0057B394 mov esi, eax
        c.esp = c.esp + 0x10u;  // 0057B396 add esp, 0x10
        if (c.esi == 0) {  // 0057B39B jnz 0x0057B3A2
            c.esi = 0x922E94u;  // 0057B39D mov esi, 0x922E94
        }
        Push(c, 0x3768B8u);  // 0057B3A2 push 0x3768B8
        c.ecx = c.esi;  // 0057B3A7 mov ecx, esi
        CallAt(c, 0x0011DB70, 0x0057B3AE);  // 0057B3A9 call 0x0011DB70
        if (c.eax == 0) {  // 0057B3B0 jnz 0x0057B3C4
            c.eax = R32(0x922EC0u);  // 0057B3B2 mov eax, [0x00922EC0]
            Push(c, c.eax);  // 0057B3B7 push eax
            Push(c, 0x3768B8u);  // 0057B3B8 push 0x3768B8
            c.ecx = c.esi;  // 0057B3BD mov ecx, esi
            CallAt(c, 0x0011EA10, 0x0057B3C4);  // 0057B3BF call 0x0011EA10
        }
        c.ecx = R32(c.edi);  // 0057B3C4 mov ecx, [edi]
        W32(c.eax, c.ecx);  // 0057B3C6 mov [eax], ecx
    }
    Push(c, c.ecx);  // 0057B3C8 push ecx
    c.eax = c.esp;  // 0057B3C9 mov eax, esp
    c.esi = c.esp + 0x17u;  // 0057B3CB lea esi, [esp+0x17]
    W32(c.esp + 0x28u, c.esp);  // 0057B3CF mov [esp+0x28], esp
    W32(c.eax, c.ebp);  // 0057B3D3 mov [eax], ebp
    CallAt(c, 0x0056AE40, 0x0057B3DA);  // 0057B3D5 call 0x0056AE40
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0057B3DA mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 0057B3DC add esp, 0x04
    if ((c.ecx & 0xFF) == 0) {  // 0057B3E1 jnz 0x0057B443
        Push(c, c.ecx);  // 0057B3E3 push ecx
        c.ecx = c.esp;  // 0057B3E4 mov ecx, esp
        W32(c.esp + 0x28u, c.esp);  // 0057B3E6 mov [esp+0x28], esp
        Push(c, 0x80578Cu);  // 0057B3EA push 0x80578C
        CallAt(c, 0x0011EB50, 0x0057B3F4);  // 0057B3EF call 0x0011EB50
        Push(c, c.ecx);  // 0057B3F4 push ecx
        c.eax = c.esp;  // 0057B3F5 mov eax, esp
        c.edx = c.esp + 0x28u;  // 0057B3F7 lea edx, [esp+0x28]
        W32(c.esp + 0x2Cu, c.esp);  // 0057B3FB mov [esp+0x2C], esp
        Push(c, c.edx);  // 0057B3FF push edx
        W32(c.eax, c.ebp);  // 0057B400 mov [eax], ebp
        CallAt(c, 0x0056F060, 0x0057B407);  // 0057B402 call 0x0056F060
        Push(c, c.ebp);  // 0057B407 push ebp
        c.edi = c.eax;  // 0057B408 mov edi, eax
        CallAt(c, 0x0011DB20, 0x0057B40F);  // 0057B40A call 0x0011DB20
        c.esi = c.eax;  // 0057B40F mov esi, eax
        c.esp = c.esp + 0x10u;  // 0057B411 add esp, 0x10
        if (c.esi == 0) {  // 0057B416 jnz 0x0057B41D
            c.esi = 0x922E94u;  // 0057B418 mov esi, 0x922E94
        }
        Push(c, 0x3768B8u);  // 0057B41D push 0x3768B8
        c.ecx = c.esi;  // 0057B422 mov ecx, esi
        CallAt(c, 0x0011DB70, 0x0057B429);  // 0057B424 call 0x0011DB70
        if (c.eax == 0) {  // 0057B42B jnz 0x0057B43F
            c.eax = R32(0x922EC0u);  // 0057B42D mov eax, [0x00922EC0]
            Push(c, c.eax);  // 0057B432 push eax
            Push(c, 0x3768B8u);  // 0057B433 push 0x3768B8
            c.ecx = c.esi;  // 0057B438 mov ecx, esi
            CallAt(c, 0x0011EA10, 0x0057B43F);  // 0057B43A call 0x0011EA10
        }
        c.ecx = R32(c.edi);  // 0057B43F mov ecx, [edi]
        W32(c.eax, c.ecx);  // 0057B441 mov [eax], ecx
    }
    c.edi = R32(c.esp + 0x18u);  // 0057B443 mov edi, [esp+0x18]
    Push(c, c.ecx);  // 0057B447 push ecx
    c.eax = c.esp;  // 0057B448 mov eax, esp
    c.esi = c.esp + 0x17u;  // 0057B44A lea esi, [esp+0x17]
    W32(c.esp + 0x28u, c.esp);  // 0057B44E mov [esp+0x28], esp
    W32(c.eax, c.edi);  // 0057B452 mov [eax], edi
    CallAt(c, 0x0056AE40, 0x0057B459);  // 0057B454 call 0x0056AE40
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0057B459 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 0057B45B add esp, 0x04
    if ((c.ecx & 0xFF) == 0) {  // 0057B460 jnz 0x0057B4C6
        Push(c, c.ecx);  // 0057B462 push ecx
        c.ecx = c.esp;  // 0057B463 mov ecx, esp
        W32(c.esp + 0x28u, c.esp);  // 0057B465 mov [esp+0x28], esp
        Push(c, 0x80578Cu);  // 0057B469 push 0x80578C
        CallAt(c, 0x0011EB50, 0x0057B473);  // 0057B46E call 0x0011EB50
        Push(c, c.ecx);  // 0057B473 push ecx
        c.eax = c.esp;  // 0057B474 mov eax, esp
        c.edx = c.esp + 0x28u;  // 0057B476 lea edx, [esp+0x28]
        W32(c.esp + 0x2Cu, c.esp);  // 0057B47A mov [esp+0x2C], esp
        Push(c, c.edx);  // 0057B47E push edx
        W32(c.eax, c.edi);  // 0057B47F mov [eax], edi
        CallAt(c, 0x0056F060, 0x0057B486);  // 0057B481 call 0x0056F060
        c.edi = c.eax;  // 0057B486 mov edi, eax
        c.eax = R32(c.esp + 0x24u);  // 0057B488 mov eax, [esp+0x24]
        Push(c, c.eax);  // 0057B48C push eax
        CallAt(c, 0x0011DB20, 0x0057B492);  // 0057B48D call 0x0011DB20
        c.esi = c.eax;  // 0057B492 mov esi, eax
        c.esp = c.esp + 0x10u;  // 0057B494 add esp, 0x10
        if (c.esi == 0) {  // 0057B499 jnz 0x0057B4A0
            c.esi = 0x922E94u;  // 0057B49B mov esi, 0x922E94
        }
        Push(c, 0x3768B8u);  // 0057B4A0 push 0x3768B8
        c.ecx = c.esi;  // 0057B4A5 mov ecx, esi
        CallAt(c, 0x0011DB70, 0x0057B4AC);  // 0057B4A7 call 0x0011DB70
        if (c.eax == 0) {  // 0057B4AE jnz 0x0057B4C2
            c.eax = R32(0x922EC0u);  // 0057B4B0 mov eax, [0x00922EC0]
            Push(c, c.eax);  // 0057B4B5 push eax
            Push(c, 0x3768B8u);  // 0057B4B6 push 0x3768B8
            c.ecx = c.esi;  // 0057B4BB mov ecx, esi
            CallAt(c, 0x0011EA10, 0x0057B4C2);  // 0057B4BD call 0x0011EA10
        }
        c.ecx = R32(c.edi);  // 0057B4C2 mov ecx, [edi]
        W32(c.eax, c.ecx);  // 0057B4C4 mov [eax], ecx
    }
    c.edi = R32(c.esp + 0x1Cu);  // 0057B4C6 mov edi, [esp+0x1C]
    Push(c, c.ecx);  // 0057B4CA push ecx
    c.eax = c.esp;  // 0057B4CB mov eax, esp
    c.esi = c.esp + 0x17u;  // 0057B4CD lea esi, [esp+0x17]
    W32(c.esp + 0x28u, c.esp);  // 0057B4D1 mov [esp+0x28], esp
    W32(c.eax, c.edi);  // 0057B4D5 mov [eax], edi
    CallAt(c, 0x0056AE40, 0x0057B4DC);  // 0057B4D7 call 0x0056AE40
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0057B4DC mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 0057B4DE add esp, 0x04
    if ((c.ecx & 0xFF) == 0) {  // 0057B4E3 jnz 0x0057B549
        Push(c, c.ecx);  // 0057B4E5 push ecx
        c.ecx = c.esp;  // 0057B4E6 mov ecx, esp
        W32(c.esp + 0x28u, c.esp);  // 0057B4E8 mov [esp+0x28], esp
        Push(c, 0x80578Cu);  // 0057B4EC push 0x80578C
        CallAt(c, 0x0011EB50, 0x0057B4F6);  // 0057B4F1 call 0x0011EB50
        Push(c, c.ecx);  // 0057B4F6 push ecx
        c.eax = c.esp;  // 0057B4F7 mov eax, esp
        c.edx = c.esp + 0x28u;  // 0057B4F9 lea edx, [esp+0x28]
        W32(c.esp + 0x2Cu, c.esp);  // 0057B4FD mov [esp+0x2C], esp
        Push(c, c.edx);  // 0057B501 push edx
        W32(c.eax, c.edi);  // 0057B502 mov [eax], edi
        CallAt(c, 0x0056F060, 0x0057B509);  // 0057B504 call 0x0056F060
        c.edi = c.eax;  // 0057B509 mov edi, eax
        c.eax = R32(c.esp + 0x28u);  // 0057B50B mov eax, [esp+0x28]
        Push(c, c.eax);  // 0057B50F push eax
        CallAt(c, 0x0011DB20, 0x0057B515);  // 0057B510 call 0x0011DB20
        c.esi = c.eax;  // 0057B515 mov esi, eax
        c.esp = c.esp + 0x10u;  // 0057B517 add esp, 0x10
        if (c.esi == 0) {  // 0057B51C jnz 0x0057B523
            c.esi = 0x922E94u;  // 0057B51E mov esi, 0x922E94
        }
        Push(c, 0x3768B8u);  // 0057B523 push 0x3768B8
        c.ecx = c.esi;  // 0057B528 mov ecx, esi
        CallAt(c, 0x0011DB70, 0x0057B52F);  // 0057B52A call 0x0011DB70
        if (c.eax == 0) {  // 0057B531 jnz 0x0057B545
            c.eax = R32(0x922EC0u);  // 0057B533 mov eax, [0x00922EC0]
            Push(c, c.eax);  // 0057B538 push eax
            Push(c, 0x3768B8u);  // 0057B539 push 0x3768B8
            c.ecx = c.esi;  // 0057B53E mov ecx, esi
            CallAt(c, 0x0011EA10, 0x0057B545);  // 0057B540 call 0x0011EA10
        }
        c.ecx = R32(c.edi);  // 0057B545 mov ecx, [edi]
        W32(c.eax, c.ecx);  // 0057B547 mov [eax], ecx
    }
    c.esi = R32(c.esp + 0x14u);  // 0057B549 mov esi, [esp+0x14]
    c.edx = c.esp + 0x7Cu;  // 0057B54D lea edx, [esp+0x7C]
    Push(c, c.esi);  // 0057B551 push esi
    Push(c, c.edx);  // 0057B552 push edx
    CallAt(c, R32(0x922BA0u), 0x0057B559);  // 0057B553 call [0x00922BA0]
    c.ecx = R32(c.eax);  // 0057B559 mov ecx, [eax]
    LoadSS(c, 0, R32(0x922EB8u));  // 0057B55B movss xmm0, dword ptr [0x00922EB8]
    W32(c.esp + 0x6Cu, c.ecx);  // 0057B563 mov [esp+0x6C], ecx
    c.edx = R32(c.eax + 0x4u);  // 0057B567 mov edx, [eax+0x04]
    W32(c.esp + 0x70u, c.edx);  // 0057B56A mov [esp+0x70], edx
    c.eax = R32(c.eax + 0x8u);  // 0057B56E mov eax, [eax+0x08]
    c.ecx = c.esp + 0x6Cu;  // 0057B571 lea ecx, [esp+0x6C]
    Push(c, c.ecx);  // 0057B575 push ecx
    c.edx = c.esp + 0x64u;  // 0057B576 lea edx, [esp+0x64]
    Push(c, c.edx);  // 0057B57A push edx
    W32(c.esp + 0x7Cu, c.eax);  // 0057B57B mov [esp+0x7C], eax
    W32(c.esp + 0x68u, c.xmm[0].u[0]);  // 0057B57F movss [esp+0x68], xmm0
    W32(c.esp + 0x6Cu, c.xmm[0].u[0]);  // 0057B585 movss [esp+0x6C], xmm0
    W32(c.esp + 0x70u, c.xmm[0].u[0]);  // 0057B58B movss [esp+0x70], xmm0
    CallAt(c, R32(0x922290u), 0x0057B597);  // 0057B591 call [0x00922290]
    c.eax = R32(c.esp + 0x68u);  // 0057B597 mov eax, [esp+0x68]
    c.ecx = R32(c.esp + 0x6Cu);  // 0057B59B mov ecx, [esp+0x6C]
    c.edx = R32(c.esp + 0x70u);  // 0057B59F mov edx, [esp+0x70]
    W32(c.esp + 0x50u, c.eax);  // 0057B5A3 mov [esp+0x50], eax
    c.eax = c.esp + 0x8Cu;  // 0057B5A7 lea eax, [esp+0x8C]
    Push(c, c.esi);  // 0057B5AE push esi
    Push(c, c.eax);  // 0057B5AF push eax
    W32(c.esp + 0x5Cu, c.ecx);  // 0057B5B0 mov [esp+0x5C], ecx
    W32(c.esp + 0x60u, c.edx);  // 0057B5B4 mov [esp+0x60], edx
    CallAt(c, R32(0x922BA0u), 0x0057B5BE);  // 0057B5B8 call [0x00922BA0]
    c.ecx = R32(c.eax);  // 0057B5BE mov ecx, [eax]
    LoadSS(c, 0, R32(0x922EB8u));  // 0057B5C0 movss xmm0, dword ptr [0x00922EB8]
    W32(c.esp + 0x7Cu, c.ecx);  // 0057B5C8 mov [esp+0x7C], ecx
    c.edx = R32(c.eax + 0x4u);  // 0057B5CC mov edx, [eax+0x04]
    W32(c.esp + 0x80u, c.edx);  // 0057B5CF mov [esp+0x80], edx
    c.eax = R32(c.eax + 0x8u);  // 0057B5D6 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x7Cu;  // 0057B5D9 lea ecx, [esp+0x7C]
    Push(c, c.ecx);  // 0057B5DD push ecx
    c.edx = c.esp + 0x74u;  // 0057B5DE lea edx, [esp+0x74]
    Push(c, c.edx);  // 0057B5E2 push edx
    W32(c.esp + 0x8Cu, c.eax);  // 0057B5E3 mov [esp+0x8C], eax
    W32(c.esp + 0x78u, c.xmm[0].u[0]);  // 0057B5EA movss [esp+0x78], xmm0
    W32(c.esp + 0x7Cu, c.xmm[0].u[0]);  // 0057B5F0 movss [esp+0x7C], xmm0
    W32(c.esp + 0x80u, c.xmm[0].u[0]);  // 0057B5F6 movss [esp+0x80], xmm0
    CallAt(c, R32(0x92228Cu), 0x0057B605);  // 0057B5FF call [0x0092228C]
    c.xmm[0] = X86Xmm{};  // 0057B605 xorps xmm0, xmm0
    c.ecx = R32(c.esp + 0x7Cu);  // 0057B608 mov ecx, [esp+0x7C]
    c.eax = R32(c.esp + 0x78u);  // 0057B60C mov eax, [esp+0x78]
    c.edx = R32(c.esp + 0x80u);  // 0057B610 mov edx, [esp+0x80]
    c.esp = c.esp + 0x20u;  // 0057B617 add esp, 0x20
    W32(c.esp + 0x38u, c.ecx);  // 0057B61A mov [esp+0x38], ecx
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 0057B61E movss [esp+0x4C], xmm0
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 0057B624 movss [esp+0x50], xmm0
    LoadSS(c, 0, R32(0x83EB20u));  // 0057B62A movss xmm0, dword ptr [0x0083EB20]
    Push(c, 0x80577Cu);  // 0057B632 push 0x80577C
    c.ecx = c.esp + 0x24u;  // 0057B637 lea ecx, [esp+0x24]
    W32(c.esp + 0x38u, c.eax);  // 0057B63B mov [esp+0x38], eax
    W32(c.esp + 0x40u, c.edx);  // 0057B63F mov [esp+0x40], edx
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 0057B643 movss [esp+0x58], xmm0
    CallAt(c, 0x0011EB50, 0x0057B64E);  // 0057B649 call 0x0011EB50
    LoadSS(c, 0, R32(0x922EB8u));  // 0057B64E movss xmm0, dword ptr [0x00922EB8]
    c.eax = c.esp + 0x20u;  // 0057B656 lea eax, [esp+0x20]
    Push(c, c.eax);  // 0057B65A push eax
    c.ecx = c.esp + 0x5Cu;  // 0057B65B lea ecx, [esp+0x5C]
    Push(c, c.ecx);  // 0057B65F push ecx
    Push(c, c.ebx);  // 0057B660 push ebx
    W32(c.esp + 0x9Cu, 0x0u);  // 0057B661 mov dword ptr [esp+0x9C], 0x00
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 0057B66C movss [esp+0x64], xmm0
    W32(c.esp + 0x68u, c.xmm[0].u[0]);  // 0057B672 movss [esp+0x68], xmm0
    W32(c.esp + 0x6Cu, c.xmm[0].u[0]);  // 0057B678 movss [esp+0x6C], xmm0
    CallAt(c, R32(0x92261Cu), 0x0057B684);  // 0057B67E call [0x0092261C]
    c.edx = R32(c.esp + 0x64u);  // 0057B684 mov edx, [esp+0x64]
    c.eax = R32(c.esp + 0x68u);  // 0057B688 mov eax, [esp+0x68]
    c.ecx = R32(c.esp + 0x6Cu);  // 0057B68C mov ecx, [esp+0x6C]
    c.esp = c.esp + 0xCu;  // 0057B690 add esp, 0x0C
    c.edi = c.edi | 0xFFFFFFFFu;  // 0057B693 or edi, 0xFFFFFFFF
    W32(c.esp + 0x70u, c.edx);  // 0057B696 mov [esp+0x70], edx
    W32(c.esp + 0x74u, c.eax);  // 0057B69A mov [esp+0x74], eax
    W32(c.esp + 0x78u, c.ecx);  // 0057B69E mov [esp+0x78], ecx
    W32(c.esp + 0x90u, c.edi);  // 0057B6A2 mov [esp+0x90], edi
    c.ecx = c.esp + 0x20u;  // 0057B6A9 lea ecx, [esp+0x20]
    CallAt(c, 0x0011D640, 0x0057B6B2);  // 0057B6AD call 0x0011D640
    Push(c, 0x83AB98u);  // 0057B6B2 push 0x83AB98
    c.ecx = c.esp + 0x24u;  // 0057B6B7 lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x0057B6C0);  // 0057B6BB call 0x0011EB50
    Push(c, 0x0u);  // 0057B6C0 push 0x00
    c.edx = c.esp + 0x74u;  // 0057B6C2 lea edx, [esp+0x74]
    Push(c, c.edx);  // 0057B6C6 push edx
    Push(c, c.eax);  // 0057B6C7 push eax
    W32(c.esp + 0x9Cu, 0x1u);  // 0057B6C8 mov dword ptr [esp+0x9C], 0x01
    CallAt(c, R32(0x9222F0u), 0x0057B6D9);  // 0057B6D3 call [0x009222F0]
    c.esp = c.esp + 0xCu;  // 0057B6D9 add esp, 0x0C
    c.ecx = c.esp + 0x20u;  // 0057B6DC lea ecx, [esp+0x20]
    c.esi = c.eax;  // 0057B6E0 mov esi, eax
    W32(c.esp + 0x90u, c.edi);  // 0057B6E2 mov [esp+0x90], edi
    CallAt(c, 0x0011D640, 0x0057B6EE);  // 0057B6E9 call 0x0011D640
    Push(c, 0x805D8Cu);  // 0057B6EE push 0x805D8C
    c.ecx = c.esp + 0x24u;  // 0057B6F3 lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x0057B6FC);  // 0057B6F7 call 0x0011EB50
    Push(c, 0x0u);  // 0057B6FC push 0x00
    c.eax = c.esp + 0x24u;  // 0057B6FE lea eax, [esp+0x24]
    Push(c, c.eax);  // 0057B702 push eax
    Push(c, c.esi);  // 0057B703 push esi
    W32(c.esp + 0x9Cu, 0x2u);  // 0057B704 mov dword ptr [esp+0x9C], 0x02
    CallAt(c, R32(0x922548u), 0x0057B715);  // 0057B70F call [0x00922548]
    c.esp = c.esp + 0xCu;  // 0057B715 add esp, 0x0C
    c.ecx = c.esp + 0x20u;  // 0057B718 lea ecx, [esp+0x20]
    W32(c.esp + 0x90u, c.edi);  // 0057B71C mov [esp+0x90], edi
    CallAt(c, 0x0011D640, 0x0057B728);  // 0057B723 call 0x0011D640
    c.edi = R32(c.esp + 0x14u);  // 0057B728 mov edi, [esp+0x14]
    c.ecx = c.esp + 0x7Cu;  // 0057B72C lea ecx, [esp+0x7C]
    Push(c, c.edi);  // 0057B730 push edi
    Push(c, c.ecx);  // 0057B731 push ecx
    CallAt(c, R32(0x922BA0u), 0x0057B738);  // 0057B732 call [0x00922BA0]
    Push(c, c.ecx);  // 0057B738 push ecx
    c.ecx = R32(c.eax);  // 0057B739 mov ecx, [eax]
    c.edx = c.esp;  // 0057B73B mov edx, esp
    W32(c.edx, c.ecx);  // 0057B73D mov [edx], ecx
    c.ecx = R32(c.eax + 0x4u);  // 0057B73F mov ecx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0057B742 mov eax, [eax+0x08]
    W32(c.edx + 0x4u, c.ecx);  // 0057B745 mov [edx+0x04], ecx
    Push(c, c.esi);  // 0057B748 push esi
    W32(c.edx + 0x8u, c.eax);  // 0057B749 mov [edx+0x08], eax
    CallAt(c, R32(0x922BA4u), 0x0057B752);  // 0057B74C call [0x00922BA4]
    Push(c, c.edi);  // 0057B752 push edi
    Push(c, c.esi);  // 0057B753 push esi
    CallAt(c, R32(0x9224FCu), 0x0057B75A);  // 0057B754 call [0x009224FC]
    LoadSS(c, 0, R32(0x83F240u));  // 0057B75A movss xmm0, dword ptr [0x0083F240]
    LoadSS(c, 1, R32(c.esp + 0x58u));  // 0057B762 movss xmm1, dword ptr [esp+0x58]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0057B768 mulss xmm1, xmm0
    Push(c, 0x0u);  // 0057B76C push 0x00
    W32(c.esp + 0x44u, c.xmm[1].u[0]);  // 0057B76E movss [esp+0x44], xmm1
    LoadSS(c, 1, R32(c.esp + 0x60u));  // 0057B774 movss xmm1, dword ptr [esp+0x60]
    Push(c, 0x3F4CCCCDu);  // 0057B77A push 0x3F4CCCCD
    c.ecx = c.esp + 0x6Cu;  // 0057B77F lea ecx, [esp+0x6C]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0057B783 mulss xmm1, xmm0
    Push(c, c.ecx);  // 0057B787 push ecx
    c.edx = c.esp + 0x4Cu;  // 0057B788 lea edx, [esp+0x4C]
    W32(c.esp + 0x50u, c.xmm[1].u[0]);  // 0057B78C movss [esp+0x50], xmm1
    LoadSS(c, 1, R32(c.esp + 0x6Cu));  // 0057B792 movss xmm1, dword ptr [esp+0x6C]
    Push(c, c.edx);  // 0057B798 push edx
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0057B799 mulss xmm1, xmm0
    Push(c, c.esi);  // 0057B79D push esi
    W32(c.esp + 0x5Cu, c.xmm[1].u[0]);  // 0057B79E movss [esp+0x5C], xmm1
    CallAt(c, R32(0x9228DCu), 0x0057B7AA);  // 0057B7A4 call [0x009228DC]
    c.eax = R32(0x921E54u);  // 0057B7AA mov eax, [0x00921E54]
    c.esp = c.esp + 0x2Cu;  // 0057B7AF add esp, 0x2C
    if (c.eax != 0) {  // 0057B7B4 jz 0x0057B7BB
        c.eax = c.eax + 0x4u;  // 0057B7B6 add eax, 0x04
        goto loc_0057B7BD;  // 0057B7B9 jmp 0x0057B7BD
    }
    c.eax = 0u;  // 0057B7BB xor eax, eax
loc_0057B7BD:
    c.edi = R32(c.eax);  // 0057B7BD mov edi, [eax]
    Push(c, 0x10u);  // 0057B7BF push 0x10
    CallAt(c, R32(0x922928u), 0x0057B7C7);  // 0057B7C1 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0057B7C7 add esp, 0x04
    if (c.eax != 0) {  // 0057B7CC jz 0x0057B7E3
        W32(c.eax, 0x7F4A28u);  // 0057B7CE mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, 0x570330u);  // 0057B7D4 mov dword ptr [eax+0x04], 0x570330
        W32(c.eax + 0x8u, c.edi);  // 0057B7DB mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.esi);  // 0057B7DE mov [eax+0x0C], esi
        goto loc_0057B7E5;  // 0057B7E1 jmp 0x0057B7E5
    }
    c.eax = 0u;  // 0057B7E3 xor eax, eax
loc_0057B7E5:
    Push(c, 0x0u);  // 0057B7E5 push 0x00
    Push(c, c.eax);  // 0057B7E7 push eax
    Push(c, c.edi);  // 0057B7E8 push edi
    Push(c, 0x0u);  // 0057B7E9 push 0x00
    Push(c, 0x0u);  // 0057B7EB push 0x00
    Push(c, 0x0u);  // 0057B7ED push 0x00
    CallAt(c, R32(0x92216Cu), 0x0057B7F5);  // 0057B7EF call [0x0092216C]
    LoadSS(c, 0, R32(0x7C4DA0u));  // 0057B7F5 movss xmm0, dword ptr [0x007C4DA0]
    LoadSS(c, 1, R32(c.esp + 0x58u));  // 0057B7FD movss xmm1, dword ptr [esp+0x58]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0057B803 mulss xmm1, xmm0
    W32(c.esp + 0x70u, c.xmm[1].u[0]);  // 0057B807 movss [esp+0x70], xmm1
    LoadSS(c, 1, R32(c.esp + 0x5Cu));  // 0057B80D movss xmm1, dword ptr [esp+0x5C]
    c.eax = R32(c.esp + 0x70u);  // 0057B813 mov eax, [esp+0x70]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0057B817 mulss xmm1, xmm0
    W32(c.esp + 0x74u, c.xmm[1].u[0]);  // 0057B81B movss [esp+0x74], xmm1
    LoadSS(c, 1, R32(c.esp + 0x60u));  // 0057B821 movss xmm1, dword ptr [esp+0x60]
    c.ecx = R32(c.esp + 0x74u);  // 0057B827 mov ecx, [esp+0x74]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0057B82B mulss xmm1, xmm0
    W32(c.esp + 0x78u, c.xmm[1].u[0]);  // 0057B82F movss [esp+0x78], xmm1
    c.edx = R32(c.esp + 0x78u);  // 0057B835 mov edx, [esp+0x78]
    Push(c, 0x3F800000u);  // 0057B839 push 0x3F800000
    W32(c.esp + 0x44u, c.eax);  // 0057B83E mov [esp+0x44], eax
    W32(c.esp + 0x48u, c.ecx);  // 0057B842 mov [esp+0x48], ecx
    W32(c.esp + 0x4Cu, c.edx);  // 0057B846 mov [esp+0x4C], edx
    CallAt(c, R32(0x922230u), 0x0057B850);  // 0057B84A call [0x00922230]
    x87_push(c, double(F(0x83EB24u)));  // 0057B850 fld [0x0083EB24]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 0057B856 fxch st1
    c.esp = c.esp + 0x1Cu;  // 0057B858 add esp, 0x1C
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 0057B85B fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0057B85D fstp st0
    if (da >= db) {  // 0057B85F jb 0x0057B899
        LoadSS(c, 0, R32(0x83EB34u));  // 0057B861 movss xmm0, dword ptr [0x0083EB34]
        LoadSS(c, 1, R32(c.esp + 0x28u));  // 0057B869 movss xmm1, dword ptr [esp+0x28]
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0057B86F mulss xmm1, xmm0
        W32(c.esp + 0x28u, c.xmm[1].u[0]);  // 0057B873 movss [esp+0x28], xmm1
        LoadSS(c, 1, R32(c.esp + 0x2Cu));  // 0057B879 movss xmm1, dword ptr [esp+0x2C]
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0057B87F mulss xmm1, xmm0
        W32(c.esp + 0x2Cu, c.xmm[1].u[0]);  // 0057B883 movss [esp+0x2C], xmm1
        LoadSS(c, 1, R32(c.esp + 0x30u));  // 0057B889 movss xmm1, dword ptr [esp+0x30]
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0057B88F mulss xmm1, xmm0
        W32(c.esp + 0x30u, c.xmm[1].u[0]);  // 0057B893 movss [esp+0x30], xmm1
    }
    Push(c, 0x1u);  // 0057B899 push 0x01
    Push(c, 0x41F00000u);  // 0057B89B push 0x41F00000
    c.eax = c.esp + 0x54u;  // 0057B8A0 lea eax, [esp+0x54]
    Push(c, c.eax);  // 0057B8A4 push eax
    c.ecx = c.esp + 0x34u;  // 0057B8A5 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 0057B8A9 push ecx
    Push(c, c.ebx);  // 0057B8AA push ebx
    CallAt(c, R32(0x9228DCu), 0x0057B8B1);  // 0057B8AB call [0x009228DC]
    c.xmm[0] = X86Xmm{};  // 0057B8B1 xorps xmm0, xmm0
    Push(c, 0x1u);  // 0057B8B4 push 0x01
    Push(c, 0x44FA0000u);  // 0057B8B6 push 0x44FA0000
    c.edx = c.esp + 0x5Cu;  // 0057B8BB lea edx, [esp+0x5C]
    Push(c, c.edx);  // 0057B8BF push edx
    c.eax = c.esp + 0x84u;  // 0057B8C0 lea eax, [esp+0x84]
    Push(c, c.eax);  // 0057B8C7 push eax
    Push(c, c.ebx);  // 0057B8C8 push ebx
    W32(c.esp + 0x8Cu, c.xmm[0].u[0]);  // 0057B8C9 movss [esp+0x8C], xmm0
    W32(c.esp + 0x90u, c.xmm[0].u[0]);  // 0057B8D2 movss [esp+0x90], xmm0
    W32(c.esp + 0x94u, c.xmm[0].u[0]);  // 0057B8DB movss [esp+0x94], xmm0
    CallAt(c, R32(0x9228DCu), 0x0057B8EA);  // 0057B8E4 call [0x009228DC]
    c.eax = R32(0x921E54u);  // 0057B8EA mov eax, [0x00921E54]
    c.esp = c.esp + 0x28u;  // 0057B8EF add esp, 0x28
    if (c.eax != 0) {  // 0057B8F4 jz 0x0057B8FB
        c.eax = c.eax + 0x4u;  // 0057B8F6 add eax, 0x04
        goto loc_0057B8FD;  // 0057B8F9 jmp 0x0057B8FD
    }
    c.eax = 0u;  // 0057B8FB xor eax, eax
loc_0057B8FD:
    c.esi = R32(c.eax);  // 0057B8FD mov esi, [eax]
    Push(c, 0x10u);  // 0057B8FF push 0x10
    CallAt(c, R32(0x922928u), 0x0057B907);  // 0057B901 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0057B907 add esp, 0x04
    ua = c.eax;
    c.edi = 0x56FD40u;  // 0057B90C mov edi, 0x56FD40
    if (ua != 0) {  // 0057B911 jz 0x0057B924
        W32(c.eax, 0x7F4A28u);  // 0057B913 mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, c.edi);  // 0057B919 mov [eax+0x04], edi
        W32(c.eax + 0x8u, c.esi);  // 0057B91C mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ebx);  // 0057B91F mov [eax+0x0C], ebx
        goto loc_0057B926;  // 0057B922 jmp 0x0057B926
    }
    c.eax = 0u;  // 0057B924 xor eax, eax
loc_0057B926:
    Push(c, 0x0u);  // 0057B926 push 0x00
    Push(c, c.eax);  // 0057B928 push eax
    Push(c, c.esi);  // 0057B929 push esi
    Push(c, 0x0u);  // 0057B92A push 0x00
    Push(c, 0x0u);  // 0057B92C push 0x00
    Push(c, 0x0u);  // 0057B92E push 0x00
    CallAt(c, R32(0x92216Cu), 0x0057B936);  // 0057B930 call [0x0092216C]
    Push(c, 0x0u);  // 0057B936 push 0x00
    CallAt(c, 0x0011E540, 0x0057B93D);  // 0057B938 call 0x0011E540
    LoadSS(c, 0, R32(0x7C4DA0u));  // 0057B93D movss xmm0, dword ptr [0x007C4DA0]
    LoadSS(c, 1, R32(c.esp + 0x50u));  // 0057B945 movss xmm1, dword ptr [esp+0x50]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0057B94B mulss xmm1, xmm0
    W32(c.esp + 0x74u, c.xmm[1].u[0]);  // 0057B94F movss [esp+0x74], xmm1
    LoadSS(c, 1, R32(c.esp + 0x54u));  // 0057B955 movss xmm1, dword ptr [esp+0x54]
    c.ecx = R32(c.esp + 0x74u);  // 0057B95B mov ecx, [esp+0x74]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0057B95F mulss xmm1, xmm0
    W32(c.esp + 0x78u, c.xmm[1].u[0]);  // 0057B963 movss [esp+0x78], xmm1
    LoadSS(c, 1, R32(c.esp + 0x58u));  // 0057B969 movss xmm1, dword ptr [esp+0x58]
    c.edx = R32(c.esp + 0x78u);  // 0057B96F mov edx, [esp+0x78]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0057B973 mulss xmm1, xmm0
    W32(c.esp + 0x7Cu, c.xmm[1].u[0]);  // 0057B977 movss [esp+0x7C], xmm1
    c.eax = R32(c.esp + 0x7Cu);  // 0057B97D mov eax, [esp+0x7C]
    Push(c, 0x3F800000u);  // 0057B981 push 0x3F800000
    W32(c.esp + 0x48u, c.ecx);  // 0057B986 mov [esp+0x48], ecx
    W32(c.esp + 0x4Cu, c.edx);  // 0057B98A mov [esp+0x4C], edx
    W32(c.esp + 0x50u, c.eax);  // 0057B98E mov [esp+0x50], eax
    CallAt(c, R32(0x922230u), 0x0057B998);  // 0057B992 call [0x00922230]
    x87_push(c, double(F(0x83EB24u)));  // 0057B998 fld [0x0083EB24]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 0057B99E fxch st1
    c.esp = c.esp + 0x20u;  // 0057B9A0 add esp, 0x20
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 0057B9A3 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0057B9A5 fstp st0
    if (da >= db) {  // 0057B9A7 jb 0x0057B9E1
        LoadSS(c, 0, R32(0x83EB34u));  // 0057B9A9 movss xmm0, dword ptr [0x0083EB34]
        LoadSS(c, 1, R32(c.esp + 0x28u));  // 0057B9B1 movss xmm1, dword ptr [esp+0x28]
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0057B9B7 mulss xmm1, xmm0
        W32(c.esp + 0x28u, c.xmm[1].u[0]);  // 0057B9BB movss [esp+0x28], xmm1
        LoadSS(c, 1, R32(c.esp + 0x2Cu));  // 0057B9C1 movss xmm1, dword ptr [esp+0x2C]
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0057B9C7 mulss xmm1, xmm0
        W32(c.esp + 0x2Cu, c.xmm[1].u[0]);  // 0057B9CB movss [esp+0x2C], xmm1
        LoadSS(c, 1, R32(c.esp + 0x30u));  // 0057B9D1 movss xmm1, dword ptr [esp+0x30]
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0057B9D7 mulss xmm1, xmm0
        W32(c.esp + 0x30u, c.xmm[1].u[0]);  // 0057B9DB movss [esp+0x30], xmm1
    }
    Push(c, 0x1u);  // 0057B9E1 push 0x01
    Push(c, 0x42C80000u);  // 0057B9E3 push 0x42C80000
    c.ecx = c.esp + 0x54u;  // 0057B9E8 lea ecx, [esp+0x54]
    Push(c, c.ecx);  // 0057B9EC push ecx
    c.edx = c.esp + 0x34u;  // 0057B9ED lea edx, [esp+0x34]
    Push(c, c.edx);  // 0057B9F1 push edx
    Push(c, c.ebp);  // 0057B9F2 push ebp
    CallAt(c, R32(0x9228DCu), 0x0057B9F9);  // 0057B9F3 call [0x009228DC]
    LoadSS(c, 0, R32(0x83EB34u));  // 0057B9F9 movss xmm0, dword ptr [0x0083EB34]
    LoadSS(c, 1, R32(c.esp + 0x48u));  // 0057BA01 movss xmm1, dword ptr [esp+0x48]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0057BA07 mulss xmm1, xmm0
    Push(c, 0x1u);  // 0057BA0B push 0x01
    W32(c.esp + 0x7Cu, c.xmm[1].u[0]);  // 0057BA0D movss [esp+0x7C], xmm1
    LoadSS(c, 1, R32(c.esp + 0x50u));  // 0057BA13 movss xmm1, dword ptr [esp+0x50]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0057BA19 mulss xmm1, xmm0
    Push(c, 0x447A0000u);  // 0057BA1D push 0x447A0000
    c.eax = c.esp + 0x80u;  // 0057BA22 lea eax, [esp+0x80]
    Push(c, c.eax);  // 0057BA29 push eax
    W32(c.esp + 0x88u, c.xmm[1].u[0]);  // 0057BA2A movss [esp+0x88], xmm1
    LoadSS(c, 1, R32(c.esp + 0x5Cu));  // 0057BA33 movss xmm1, dword ptr [esp+0x5C]
    c.ecx = c.esp + 0x78u;  // 0057BA39 lea ecx, [esp+0x78]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0057BA3D mulss xmm1, xmm0
    c.xmm[0] = X86Xmm{};  // 0057BA41 xorps xmm0, xmm0
    Push(c, c.ecx);  // 0057BA44 push ecx
    Push(c, c.ebp);  // 0057BA45 push ebp
    W32(c.esp + 0x94u, c.xmm[1].u[0]);  // 0057BA46 movss [esp+0x94], xmm1
    W32(c.esp + 0x80u, c.xmm[0].u[0]);  // 0057BA4F movss [esp+0x80], xmm0
    W32(c.esp + 0x84u, c.xmm[0].u[0]);  // 0057BA58 movss [esp+0x84], xmm0
    W32(c.esp + 0x88u, c.xmm[0].u[0]);  // 0057BA61 movss [esp+0x88], xmm0
    CallAt(c, R32(0x9228DCu), 0x0057BA70);  // 0057BA6A call [0x009228DC]
    c.eax = R32(0x921E54u);  // 0057BA70 mov eax, [0x00921E54]
    c.esp = c.esp + 0x28u;  // 0057BA75 add esp, 0x28
    if (c.eax != 0) {  // 0057BA7A jz 0x0057BA81
        c.eax = c.eax + 0x4u;  // 0057BA7C add eax, 0x04
        goto loc_0057BA83;  // 0057BA7F jmp 0x0057BA83
    }
    c.eax = 0u;  // 0057BA81 xor eax, eax
loc_0057BA83:
    c.esi = R32(c.eax);  // 0057BA83 mov esi, [eax]
    Push(c, 0x10u);  // 0057BA85 push 0x10
    CallAt(c, R32(0x922928u), 0x0057BA8D);  // 0057BA87 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0057BA8D add esp, 0x04
    if (c.eax != 0) {  // 0057BA92 jz 0x0057BAA5
        W32(c.eax, 0x7F4A28u);  // 0057BA94 mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, c.edi);  // 0057BA9A mov [eax+0x04], edi
        W32(c.eax + 0x8u, c.esi);  // 0057BA9D mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ebp);  // 0057BAA0 mov [eax+0x0C], ebp
        goto loc_0057BAA7;  // 0057BAA3 jmp 0x0057BAA7
    }
    c.eax = 0u;  // 0057BAA5 xor eax, eax
loc_0057BAA7:
    Push(c, 0x0u);  // 0057BAA7 push 0x00
    Push(c, c.eax);  // 0057BAA9 push eax
    Push(c, c.esi);  // 0057BAAA push esi
    Push(c, 0x0u);  // 0057BAAB push 0x00
    Push(c, 0x0u);  // 0057BAAD push 0x00
    Push(c, 0x0u);  // 0057BAAF push 0x00
    CallAt(c, R32(0x92216Cu), 0x0057BAB7);  // 0057BAB1 call [0x0092216C]
    Push(c, 0x0u);  // 0057BAB7 push 0x00
    CallAt(c, 0x0011E540, 0x0057BABE);  // 0057BAB9 call 0x0011E540
    LoadSS(c, 0, R32(0x7F4EE8u));  // 0057BABE movss xmm0, dword ptr [0x007F4EE8]
    LoadSS(c, 1, R32(c.esp + 0x50u));  // 0057BAC6 movss xmm1, dword ptr [esp+0x50]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0057BACC mulss xmm1, xmm0
    W32(c.esp + 0x74u, c.xmm[1].u[0]);  // 0057BAD0 movss [esp+0x74], xmm1
    LoadSS(c, 1, R32(c.esp + 0x54u));  // 0057BAD6 movss xmm1, dword ptr [esp+0x54]
    c.edx = R32(c.esp + 0x74u);  // 0057BADC mov edx, [esp+0x74]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0057BAE0 mulss xmm1, xmm0
    W32(c.esp + 0x78u, c.xmm[1].u[0]);  // 0057BAE4 movss [esp+0x78], xmm1
    LoadSS(c, 1, R32(c.esp + 0x58u));  // 0057BAEA movss xmm1, dword ptr [esp+0x58]
    c.eax = R32(c.esp + 0x78u);  // 0057BAF0 mov eax, [esp+0x78]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0057BAF4 mulss xmm1, xmm0
    W32(c.esp + 0x7Cu, c.xmm[1].u[0]);  // 0057BAF8 movss [esp+0x7C], xmm1
    c.ecx = R32(c.esp + 0x7Cu);  // 0057BAFE mov ecx, [esp+0x7C]
    Push(c, 0x3F800000u);  // 0057BB02 push 0x3F800000
    W32(c.esp + 0x48u, c.edx);  // 0057BB07 mov [esp+0x48], edx
    W32(c.esp + 0x4Cu, c.eax);  // 0057BB0B mov [esp+0x4C], eax
    W32(c.esp + 0x50u, c.ecx);  // 0057BB0F mov [esp+0x50], ecx
    CallAt(c, R32(0x922230u), 0x0057BB19);  // 0057BB13 call [0x00922230]
    x87_push(c, double(F(0x83EB24u)));  // 0057BB19 fld [0x0083EB24]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 0057BB1F fxch st1
    c.esp = c.esp + 0x20u;  // 0057BB21 add esp, 0x20
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 0057BB24 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0057BB26 fstp st0
    if (da >= db) {  // 0057BB28 jb 0x0057BB62
        LoadSS(c, 0, R32(0x83EB34u));  // 0057BB2A movss xmm0, dword ptr [0x0083EB34]
        LoadSS(c, 1, R32(c.esp + 0x28u));  // 0057BB32 movss xmm1, dword ptr [esp+0x28]
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0057BB38 mulss xmm1, xmm0
        W32(c.esp + 0x28u, c.xmm[1].u[0]);  // 0057BB3C movss [esp+0x28], xmm1
        LoadSS(c, 1, R32(c.esp + 0x2Cu));  // 0057BB42 movss xmm1, dword ptr [esp+0x2C]
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0057BB48 mulss xmm1, xmm0
        W32(c.esp + 0x2Cu, c.xmm[1].u[0]);  // 0057BB4C movss [esp+0x2C], xmm1
        LoadSS(c, 1, R32(c.esp + 0x30u));  // 0057BB52 movss xmm1, dword ptr [esp+0x30]
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0057BB58 mulss xmm1, xmm0
        W32(c.esp + 0x30u, c.xmm[1].u[0]);  // 0057BB5C movss [esp+0x30], xmm1
    }
    c.ebx = R32(c.esp + 0x18u);  // 0057BB62 mov ebx, [esp+0x18]
    Push(c, 0x1u);  // 0057BB66 push 0x01
    Push(c, 0x42C80000u);  // 0057BB68 push 0x42C80000
    c.edx = c.esp + 0x54u;  // 0057BB6D lea edx, [esp+0x54]
    Push(c, c.edx);  // 0057BB71 push edx
    c.eax = c.esp + 0x34u;  // 0057BB72 lea eax, [esp+0x34]
    Push(c, c.eax);  // 0057BB76 push eax
    Push(c, c.ebx);  // 0057BB77 push ebx
    CallAt(c, R32(0x9228DCu), 0x0057BB7E);  // 0057BB78 call [0x009228DC]
    c.xmm[0] = X86Xmm{};  // 0057BB7E xorps xmm0, xmm0
    Push(c, 0x1u);  // 0057BB81 push 0x01
    Push(c, 0x447A0000u);  // 0057BB83 push 0x447A0000
    c.ecx = c.esp + 0x50u;  // 0057BB88 lea ecx, [esp+0x50]
    Push(c, c.ecx);  // 0057BB8C push ecx
    c.edx = c.esp + 0x84u;  // 0057BB8D lea edx, [esp+0x84]
    Push(c, c.edx);  // 0057BB94 push edx
    Push(c, c.ebx);  // 0057BB95 push ebx
    W32(c.esp + 0x8Cu, c.xmm[0].u[0]);  // 0057BB96 movss [esp+0x8C], xmm0
    W32(c.esp + 0x90u, c.xmm[0].u[0]);  // 0057BB9F movss [esp+0x90], xmm0
    W32(c.esp + 0x94u, c.xmm[0].u[0]);  // 0057BBA8 movss [esp+0x94], xmm0
    CallAt(c, R32(0x9228DCu), 0x0057BBB7);  // 0057BBB1 call [0x009228DC]
    c.eax = R32(0x921E54u);  // 0057BBB7 mov eax, [0x00921E54]
    c.esp = c.esp + 0x28u;  // 0057BBBC add esp, 0x28
    if (c.eax != 0) {  // 0057BBC1 jz 0x0057BBC8
        c.eax = c.eax + 0x4u;  // 0057BBC3 add eax, 0x04
        goto loc_0057BBCA;  // 0057BBC6 jmp 0x0057BBCA
    }
    c.eax = 0u;  // 0057BBC8 xor eax, eax
loc_0057BBCA:
    c.esi = R32(c.eax);  // 0057BBCA mov esi, [eax]
    Push(c, 0x10u);  // 0057BBCC push 0x10
    CallAt(c, R32(0x922928u), 0x0057BBD4);  // 0057BBCE call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0057BBD4 add esp, 0x04
    if (c.eax != 0) {  // 0057BBD9 jz 0x0057BBEC
        W32(c.eax, 0x7F4A28u);  // 0057BBDB mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, c.edi);  // 0057BBE1 mov [eax+0x04], edi
        W32(c.eax + 0x8u, c.esi);  // 0057BBE4 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ebx);  // 0057BBE7 mov [eax+0x0C], ebx
        goto loc_0057BBEE;  // 0057BBEA jmp 0x0057BBEE
    }
    c.eax = 0u;  // 0057BBEC xor eax, eax
loc_0057BBEE:
    Push(c, 0x0u);  // 0057BBEE push 0x00
    Push(c, c.eax);  // 0057BBF0 push eax
    Push(c, c.esi);  // 0057BBF1 push esi
    Push(c, 0x0u);  // 0057BBF2 push 0x00
    Push(c, 0x0u);  // 0057BBF4 push 0x00
    Push(c, 0x0u);  // 0057BBF6 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0057BBFE);  // 0057BBF8 call [0x0092216C]
    Push(c, 0x0u);  // 0057BBFE push 0x00
    CallAt(c, 0x0011E540, 0x0057BC05);  // 0057BC00 call 0x0011E540
    LoadSS(c, 0, R32(0x7C4DA0u));  // 0057BC05 movss xmm0, dword ptr [0x007C4DA0]
    LoadSS(c, 1, R32(c.esp + 0x5Cu));  // 0057BC0D movss xmm1, dword ptr [esp+0x5C]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0057BC13 mulss xmm1, xmm0
    W32(c.esp + 0x74u, c.xmm[1].u[0]);  // 0057BC17 movss [esp+0x74], xmm1
    LoadSS(c, 1, R32(c.esp + 0x60u));  // 0057BC1D movss xmm1, dword ptr [esp+0x60]
    c.eax = R32(c.esp + 0x74u);  // 0057BC23 mov eax, [esp+0x74]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0057BC27 mulss xmm1, xmm0
    W32(c.esp + 0x78u, c.xmm[1].u[0]);  // 0057BC2B movss [esp+0x78], xmm1
    LoadSS(c, 1, R32(c.esp + 0x64u));  // 0057BC31 movss xmm1, dword ptr [esp+0x64]
    c.ecx = R32(c.esp + 0x78u);  // 0057BC37 mov ecx, [esp+0x78]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0057BC3B mulss xmm1, xmm0
    W32(c.esp + 0x7Cu, c.xmm[1].u[0]);  // 0057BC3F movss [esp+0x7C], xmm1
    c.edx = R32(c.esp + 0x7Cu);  // 0057BC45 mov edx, [esp+0x7C]
    Push(c, 0x3F800000u);  // 0057BC49 push 0x3F800000
    W32(c.esp + 0x48u, c.eax);  // 0057BC4E mov [esp+0x48], eax
    W32(c.esp + 0x4Cu, c.ecx);  // 0057BC52 mov [esp+0x4C], ecx
    W32(c.esp + 0x50u, c.edx);  // 0057BC56 mov [esp+0x50], edx
    CallAt(c, R32(0x922230u), 0x0057BC60);  // 0057BC5A call [0x00922230]
    x87_push(c, double(F(0x83EB24u)));  // 0057BC60 fld [0x0083EB24]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 0057BC66 fxch st1
    c.esp = c.esp + 0x20u;  // 0057BC68 add esp, 0x20
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 0057BC6B fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0057BC6D fstp st0
    if (da >= db) {  // 0057BC6F jb 0x0057BCA9
        LoadSS(c, 0, R32(0x83EB34u));  // 0057BC71 movss xmm0, dword ptr [0x0083EB34]
        LoadSS(c, 1, R32(c.esp + 0x28u));  // 0057BC79 movss xmm1, dword ptr [esp+0x28]
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0057BC7F mulss xmm1, xmm0
        W32(c.esp + 0x28u, c.xmm[1].u[0]);  // 0057BC83 movss [esp+0x28], xmm1
        LoadSS(c, 1, R32(c.esp + 0x2Cu));  // 0057BC89 movss xmm1, dword ptr [esp+0x2C]
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0057BC8F mulss xmm1, xmm0
        W32(c.esp + 0x2Cu, c.xmm[1].u[0]);  // 0057BC93 movss [esp+0x2C], xmm1
        LoadSS(c, 1, R32(c.esp + 0x30u));  // 0057BC99 movss xmm1, dword ptr [esp+0x30]
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0057BC9F mulss xmm1, xmm0
        W32(c.esp + 0x30u, c.xmm[1].u[0]);  // 0057BCA3 movss [esp+0x30], xmm1
    }
    c.ebx = R32(c.esp + 0x1Cu);  // 0057BCA9 mov ebx, [esp+0x1C]
    Push(c, 0x1u);  // 0057BCAD push 0x01
    Push(c, 0x42480000u);  // 0057BCAF push 0x42480000
    c.eax = c.esp + 0x54u;  // 0057BCB4 lea eax, [esp+0x54]
    Push(c, c.eax);  // 0057BCB8 push eax
    c.ecx = c.esp + 0x34u;  // 0057BCB9 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 0057BCBD push ecx
    Push(c, c.ebx);  // 0057BCBE push ebx
    CallAt(c, R32(0x9228DCu), 0x0057BCC5);  // 0057BCBF call [0x009228DC]
    c.eax = R32(0x921E54u);  // 0057BCC5 mov eax, [0x00921E54]
    c.esp = c.esp + 0x14u;  // 0057BCCA add esp, 0x14
    if (c.eax != 0) {  // 0057BCCF jz 0x0057BCD6
        c.eax = c.eax + 0x4u;  // 0057BCD1 add eax, 0x04
        goto loc_0057BCD8;  // 0057BCD4 jmp 0x0057BCD8
    }
    c.eax = 0u;  // 0057BCD6 xor eax, eax
loc_0057BCD8:
    c.esi = R32(c.eax);  // 0057BCD8 mov esi, [eax]
    Push(c, 0x10u);  // 0057BCDA push 0x10
    CallAt(c, R32(0x922928u), 0x0057BCE2);  // 0057BCDC call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0057BCE2 add esp, 0x04
    if (c.eax != 0) {  // 0057BCE7 jz 0x0057BCFA
        W32(c.eax, 0x7F4A28u);  // 0057BCE9 mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, c.edi);  // 0057BCEF mov [eax+0x04], edi
        W32(c.eax + 0x8u, c.esi);  // 0057BCF2 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ebx);  // 0057BCF5 mov [eax+0x0C], ebx
        goto loc_0057BCFC;  // 0057BCF8 jmp 0x0057BCFC
    }
    c.eax = 0u;  // 0057BCFA xor eax, eax
loc_0057BCFC:
    Push(c, 0x0u);  // 0057BCFC push 0x00
    Push(c, c.eax);  // 0057BCFE push eax
    Push(c, c.esi);  // 0057BCFF push esi
    Push(c, 0x0u);  // 0057BD00 push 0x00
    Push(c, 0x0u);  // 0057BD02 push 0x00
    Push(c, 0x0u);  // 0057BD04 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0057BD0C);  // 0057BD06 call [0x0092216C]
    c.xmm[0] = X86Xmm{};  // 0057BD0C xorps xmm0, xmm0
    c.edi = R32(c.esp + 0x2Cu);  // 0057BD0F mov edi, [esp+0x2C]
    Push(c, 0x0u);  // 0057BD13 push 0x00
    Push(c, 0x3F800000u);  // 0057BD15 push 0x3F800000
    c.edx = c.esp + 0x78u;  // 0057BD1A lea edx, [esp+0x78]
    Push(c, c.edx);  // 0057BD1E push edx
    c.eax = c.edx;  // 0057BD1F mov eax, edx
    Push(c, c.eax);  // 0057BD21 push eax
    Push(c, c.edi);  // 0057BD22 push edi
    W32(c.esp + 0x84u, c.xmm[0].u[0]);  // 0057BD23 movss [esp+0x84], xmm0
    W32(c.esp + 0x88u, c.xmm[0].u[0]);  // 0057BD2C movss [esp+0x88], xmm0
    W32(c.esp + 0x8Cu, c.xmm[0].u[0]);  // 0057BD35 movss [esp+0x8C], xmm0
    CallAt(c, R32(0x9228DCu), 0x0057BD44);  // 0057BD3E call [0x009228DC]
    c.eax = R32(0x921E54u);  // 0057BD44 mov eax, [0x00921E54]
    c.esp = c.esp + 0x2Cu;  // 0057BD49 add esp, 0x2C
    if (c.eax != 0) {  // 0057BD4E jz 0x0057BD55
        c.eax = c.eax + 0x4u;  // 0057BD50 add eax, 0x04
        goto loc_0057BD57;  // 0057BD53 jmp 0x0057BD57
    }
    c.eax = 0u;  // 0057BD55 xor eax, eax
loc_0057BD57:
    c.esi = R32(c.eax);  // 0057BD57 mov esi, [eax]
    Push(c, 0x10u);  // 0057BD59 push 0x10
    CallAt(c, R32(0x922928u), 0x0057BD61);  // 0057BD5B call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0057BD61 add esp, 0x04
    if (c.eax != 0) {  // 0057BD66 jz 0x0057BD7D
        W32(c.eax, 0x7F4A28u);  // 0057BD68 mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, 0x57B060u);  // 0057BD6E mov dword ptr [eax+0x04], 0x57B060
        W32(c.eax + 0x8u, c.esi);  // 0057BD75 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.edi);  // 0057BD78 mov [eax+0x0C], edi
        goto loc_0057BD7F;  // 0057BD7B jmp 0x0057BD7F
    }
    c.eax = 0u;  // 0057BD7D xor eax, eax
loc_0057BD7F:
    Push(c, 0x0u);  // 0057BD7F push 0x00
    Push(c, c.eax);  // 0057BD81 push eax
    Push(c, c.esi);  // 0057BD82 push esi
    Push(c, 0x0u);  // 0057BD83 push 0x00
    Push(c, 0x0u);  // 0057BD85 push 0x00
    Push(c, 0x0u);  // 0057BD87 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0057BD8F);  // 0057BD89 call [0x0092216C]
    c.ecx = R32(c.esp + 0xA0u);  // 0057BD8F mov ecx, [esp+0xA0]
    c.esp = c.esp + 0x18u;  // 0057BD96 add esp, 0x18
    c.edi = Pop(c);  // 0057BD99 pop edi
    c.esi = Pop(c);  // 0057BD9A pop esi
    c.ebp = Pop(c);  // 0057BD9B pop ebp
    W32(c.fs_base, c.ecx);  // 0057BD9C mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0057BDA3 pop ebx
    c.esp = c.esp + 0x84u;  // 0057BDA4 add esp, 0x84
    return Ret(c);  // 0057BDAA ret
}

// BroLvl_libeator_QueueNotify_SetEntFlag400_cl_disable_ads (005A99D0): calls the script interface's Scr_QueueNotify, the script interface's GScr_SetEntFlag400, the script interface's Scr_SetHintString, the script interface's Ent_SetTargetEnt, the script interface's Scr_QueueNotify, the script interface's Ent_ClearFlag400, the script interface's Scr_SetHintString, the script interface's Ent_SetTargetEnt, BroLvl_liberator_PlayBomberDamageSound_Wait_581A20, the script interface's GScr_SetCvarInt ("cl_disable_ads"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, DynArray_Resize, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's Scr_GetTurretTarget, the script interface's GScr_HudSetTextByHash, BroLvl_liberator_CheckNoLock, Scr_WaitTill, Scr_WaitFrames, the script interface's GScr_HudSetTextByHash, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's Scr_QueueNotify, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Wait, the script interface's GScr_GetVehicleNode ("targetname", "scouts_"), DynArray_ReserveIntNeg1_PROLOGUE, DynArray_ReserveIntNeg1_PROLOGUE ("enemy_notarget"), BroLvl_liberator_SpawnConvoyPlanes, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, DynArray_Resize, BroLvl_liberator_PlayDialogArray_WaitTill_593690, DynArray_Resize, BroLvl_liberator_PlayDialogArray_WaitTill_593690, DynArray_Resize, BroLvl_liberator_PlayDialogArray_WaitTill_593690, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's Scr_QueueNotify, Scr_Free (notify hashes 0xFFFFFFFF, 0xB731ABAC, 0x2B53C51B, 0x69E7CC00, 0xC5E8077D, 0x5E498E4A, 0x40800000, 0x9E977C12); threads of BroLvl_liberator_FighterFlyby; in an SEH frame, its script strings released
void BroLvl_libeator_QueueNotify_SetEntFlag400_cl_disable_ads(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 005A99D0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 005A99D6 push 0xFFFFFFFF
    Push(c, 0x34DA89u);  // 005A99D8 push 0x34DA89
    Push(c, c.eax);  // 005A99DD push eax
    c.eax = R32(0x921E54u);  // 005A99DE mov eax, [0x00921E54]
    W32(c.fs_base, c.esp);  // 005A99E3 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x20u;  // 005A99EA sub esp, 0x20
    Push(c, c.ebp);  // 005A99ED push ebp
    c.ebp = 0u;  // 005A99EE xor ebp, ebp
    ua = c.eax; ub = c.ebp;
    Push(c, c.esi);  // 005A99F2 push esi
    Push(c, c.edi);  // 005A99F3 push edi
    if (ua != ub) {  // 005A99F4 jz 0x005A99FB
        c.eax = c.eax + 0x4u;  // 005A99F6 add eax, 0x04
        goto loc_005A99FD;  // 005A99F9 jmp 0x005A99FD
    }
    c.eax = 0u;  // 005A99FB xor eax, eax
loc_005A99FD:
    c.eax = R32(c.eax);  // 005A99FD mov eax, [eax]
    Push(c, 0xB731ABACu);  // 005A99FF push 0xB731ABAC
    Push(c, c.eax);  // 005A9A04 push eax
    CallAt(c, R32(0x9221A4u), 0x005A9A0B);  // 005A9A05 call [0x009221A4]
    c.eax = R32(0x921E54u);  // 005A9A0B mov eax, [0x00921E54]
    c.eax = R32(c.eax + 0xA40u);  // 005A9A10 mov eax, [eax+0xA40]
    Push(c, c.eax);  // 005A9A16 push eax
    CallAt(c, R32(0x922568u), 0x005A9A1D);  // 005A9A17 call [0x00922568]
    c.esp = c.esp + 0xCu;  // 005A9A1D add esp, 0x0C
    Push(c, 0x83B134u);  // 005A9A20 push 0x83B134
    c.ecx = c.esp + 0x10u;  // 005A9A25 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x005A9A2E);  // 005A9A29 call 0x0011EB50
    c.ecx = R32(0x921E54u);  // 005A9A2E mov ecx, [0x00921E54]
    c.eax = R32(c.ecx + 0xA40u);  // 005A9A34 mov eax, [ecx+0xA40]
    c.edx = c.esp + 0xCu;  // 005A9A3A lea edx, [esp+0x0C]
    Push(c, c.edx);  // 005A9A3E push edx
    Push(c, c.eax);  // 005A9A3F push eax
    W32(c.esp + 0x3Cu, c.ebp);  // 005A9A40 mov [esp+0x3C], ebp
    CallAt(c, R32(0x9225B4u), 0x005A9A4A);  // 005A9A44 call [0x009225B4]
    c.esi = c.esi | 0xFFFFFFFFu;  // 005A9A4A or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x8u;  // 005A9A4D add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 005A9A50 lea ecx, [esp+0x0C]
    W32(c.esp + 0x34u, c.esi);  // 005A9A54 mov [esp+0x34], esi
    CallAt(c, 0x0011D640, 0x005A9A5D);  // 005A9A58 call 0x0011D640
    c.eax = R32(0x921E54u);  // 005A9A5D mov eax, [0x00921E54]
    c.eax = R32(c.eax + 0xA40u);  // 005A9A62 mov eax, [eax+0xA40]
    Push(c, 0x2B53C51Bu);  // 005A9A68 push 0x2B53C51B
    Push(c, c.eax);  // 005A9A6D push eax
    CallAt(c, R32(0x9225C0u), 0x005A9A74);  // 005A9A6E call [0x009225C0]
    c.ecx = R32(0x921E54u);  // 005A9A74 mov ecx, [0x00921E54]
    c.eax = R32(c.ecx + 0xA40u);  // 005A9A7A mov eax, [ecx+0xA40]
    Push(c, 0x6D65A05u);  // 005A9A80 push 0x6D65A05
    Push(c, c.eax);  // 005A9A85 push eax
    CallAt(c, R32(0x9221A4u), 0x005A9A8C);  // 005A9A86 call [0x009221A4]
    c.edx = R32(0x921E54u);  // 005A9A8C mov edx, [0x00921E54]
    c.eax = R32(c.edx + 0xA64u);  // 005A9A92 mov eax, [edx+0xA64]
    Push(c, c.eax);  // 005A9A98 push eax
    CallAt(c, R32(0x922564u), 0x005A9A9F);  // 005A9A99 call [0x00922564]
    c.esp = c.esp + 0x14u;  // 005A9A9F add esp, 0x14
    Push(c, 0x83B124u);  // 005A9AA2 push 0x83B124
    c.ecx = c.esp + 0x10u;  // 005A9AA7 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x005A9AB0);  // 005A9AAB call 0x0011EB50
    c.eax = R32(0x921E54u);  // 005A9AB0 mov eax, [0x00921E54]
    c.eax = R32(c.eax + 0xA64u);  // 005A9AB5 mov eax, [eax+0xA64]
    c.ecx = c.esp + 0xCu;  // 005A9ABB lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 005A9ABF push ecx
    Push(c, c.eax);  // 005A9AC0 push eax
    W32(c.esp + 0x3Cu, 0x1u);  // 005A9AC1 mov dword ptr [esp+0x3C], 0x01
    CallAt(c, R32(0x9225B4u), 0x005A9ACF);  // 005A9AC9 call [0x009225B4]
    c.esp = c.esp + 0x8u;  // 005A9ACF add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 005A9AD2 lea ecx, [esp+0x0C]
    W32(c.esp + 0x34u, c.esi);  // 005A9AD6 mov [esp+0x34], esi
    CallAt(c, 0x0011D640, 0x005A9ADF);  // 005A9ADA call 0x0011D640
    c.edx = R32(0x921E54u);  // 005A9ADF mov edx, [0x00921E54]
    c.eax = R32(c.edx + 0xA64u);  // 005A9AE5 mov eax, [edx+0xA64]
    Push(c, 0x69E7CC00u);  // 005A9AEB push 0x69E7CC00
    Push(c, c.eax);  // 005A9AF0 push eax
    CallAt(c, R32(0x9225C0u), 0x005A9AF7);  // 005A9AF1 call [0x009225C0]
    c.ecx = R32(0x921E54u);  // 005A9AF7 mov ecx, [0x00921E54]
    c.eax = R32(c.ecx + 0xA44u);  // 005A9AFD mov eax, [ecx+0xA44]
    c.edx = 0u;  // 005A9B03 xor edx, edx
    c.esp = c.esp + 0x8u;  // 005A9B05 add esp, 0x08
    c.edi = 0x2u;  // 005A9B08 mov edi, 0x02
    SetLow8(c.edx, (int32_t(c.eax) < int32_t(c.edi)) ? 1u : 0u);  // 005A9B0F setl dl
    c.eax = c.edx;  // 005A9B12 mov eax, edx
    if (c.eax == c.ebp) goto loc_005A9B4A;  // 005A9B16 jz 0x005A9B4A
    W32(c.ecx + 0xA44u, c.edi);  // 005A9B18 mov [ecx+0xA44], edi
    c.eax = R32(0x921E54u);  // 005A9B1E mov eax, [0x00921E54]
    if (c.eax != c.ebp) {  // 005A9B25 jz 0x005A9B2C
        c.ecx = c.eax + 0x4u;  // 005A9B27 lea ecx, [eax+0x04]
        goto loc_005A9B2E;  // 005A9B2A jmp 0x005A9B2E
    }
    c.ecx = 0u;  // 005A9B2C xor ecx, ecx
loc_005A9B2E:
    Push(c, c.ecx);  // 005A9B2E push ecx
    c.eax = c.esp;  // 005A9B2F mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 005A9B31 mov [esp+0x18], esp
    Push(c, c.ecx);  // 005A9B35 push ecx
    W32(c.eax, c.edi);  // 005A9B36 mov [eax], edi
    c.ecx = R32(c.ecx);  // 005A9B38 mov ecx, [ecx]
    c.eax = c.esp;  // 005A9B3A mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005A9B3C mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 005A9B40 mov [eax], ecx
    CallAt(c, 0x00581A20, 0x005A9B47);  // 005A9B42 call 0x00581A20
    c.esp = c.esp + 0x8u;  // 005A9B47 add esp, 0x08
loc_005A9B4A:
    Push(c, c.ebp);  // 005A9B4A push ebp
    Push(c, 0x834394u);  // 005A9B4B push 0x834394
    CallAt(c, R32(0x9222E8u), 0x005A9B56);  // 005A9B50 call [0x009222E8]
    c.eax = R32(0x921E54u);  // 005A9B56 mov eax, [0x00921E54]
    c.esp = c.esp + 0x8u;  // 005A9B5B add esp, 0x08
    if (c.eax != c.ebp) {  // 005A9B60 jz 0x005A9B67
        c.eax = c.eax + 0x4u;  // 005A9B62 add eax, 0x04
        goto loc_005A9B69;  // 005A9B65 jmp 0x005A9B69
    }
    c.eax = 0u;  // 005A9B67 xor eax, eax
loc_005A9B69:
    c.esi = R32(c.eax);  // 005A9B69 mov esi, [eax]
    Push(c, 0xCu);  // 005A9B6B push 0x0C
    CallAt(c, R32(0x922928u), 0x005A9B73);  // 005A9B6D call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005A9B73 add esp, 0x04
    if (c.eax != c.ebp) {  // 005A9B78 jz 0x005A9B8C
        W32(c.eax, 0x7F5BA0u);  // 005A9B7A mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x582480u);  // 005A9B80 mov dword ptr [eax+0x04], 0x582480
        W32(c.eax + 0x8u, c.esi);  // 005A9B87 mov [eax+0x08], esi
        goto loc_005A9B8E;  // 005A9B8A jmp 0x005A9B8E
    }
    c.eax = 0u;  // 005A9B8C xor eax, eax
loc_005A9B8E:
    Push(c, c.ebp);  // 005A9B8E push ebp
    Push(c, c.eax);  // 005A9B8F push eax
    Push(c, c.esi);  // 005A9B90 push esi
    Push(c, c.ebp);  // 005A9B91 push ebp
    Push(c, c.ebp);  // 005A9B92 push ebp
    Push(c, c.ebp);  // 005A9B93 push ebp
    CallAt(c, R32(0x92216Cu), 0x005A9B9A);  // 005A9B94 call [0x0092216C]
    c.esi = R32(0x921E54u);  // 005A9B9A mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xC9Cu);  // 005A9BA0 mov eax, [esi+0xC9C]
    c.esi = c.esi + 0xC94u;  // 005A9BA6 add esi, 0xC94
    c.esp = c.esp + 0x18u;  // 005A9BAC add esp, 0x18
    if (c.eax <= c.ebp) {  // 005A9BB1 jnbe 0x005A9BBE
        Push(c, 0x4u);  // 005A9BB3 push 0x04
        Push(c, 0x1u);  // 005A9BB5 push 0x01
        c.ecx = c.esi;  // 005A9BB7 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A9BBE);  // 005A9BB9 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 005A9BBE mov esi, [esi]
    c.esi = R32(c.esi);  // 005A9BC0 mov esi, [esi]
    Push(c, 0x14u);  // 005A9BC2 push 0x14
    CallAt(c, R32(0x922928u), 0x005A9BCA);  // 005A9BC4 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005A9BCA add esp, 0x04
    if (c.eax != c.ebp) {  // 005A9BCF jz 0x005A9BF1
        W32(c.eax, 0x7FFB9Cu);  // 005A9BD1 mov dword ptr [eax], 0x7FFB9C
        W32(c.eax + 0x4u, 0x597C00u);  // 005A9BD7 mov dword ptr [eax+0x04], 0x597C00
        W32(c.eax + 0x8u, c.esi);  // 005A9BDE mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0x3u);  // 005A9BE1 mov dword ptr [eax+0x0C], 0x03
        W32(c.eax + 0x10u, 0xEu);  // 005A9BE8 mov dword ptr [eax+0x10], 0x0E
        goto loc_005A9BF3;  // 005A9BEF jmp 0x005A9BF3
    }
    c.eax = 0u;  // 005A9BF1 xor eax, eax
loc_005A9BF3:
    Push(c, c.ebp);  // 005A9BF3 push ebp
    Push(c, c.eax);  // 005A9BF4 push eax
    Push(c, c.esi);  // 005A9BF5 push esi
    Push(c, c.ebp);  // 005A9BF6 push ebp
    Push(c, c.ebp);  // 005A9BF7 push ebp
    Push(c, c.ebp);  // 005A9BF8 push ebp
    CallAt(c, R32(0x92216Cu), 0x005A9BFF);  // 005A9BF9 call [0x0092216C]
    c.eax = R32(0x921E54u);  // 005A9BFF mov eax, [0x00921E54]
    c.esp = c.esp + 0x18u;  // 005A9C04 add esp, 0x18
    if (c.eax != c.ebp) {  // 005A9C09 jz 0x005A9C10
        c.eax = c.eax + 0x4u;  // 005A9C0B add eax, 0x04
        goto loc_005A9C12;  // 005A9C0E jmp 0x005A9C12
    }
    c.eax = 0u;  // 005A9C10 xor eax, eax
loc_005A9C12:
    c.esi = R32(c.eax);  // 005A9C12 mov esi, [eax]
    Push(c, 0xCu);  // 005A9C14 push 0x0C
    CallAt(c, R32(0x922928u), 0x005A9C1C);  // 005A9C16 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005A9C1C add esp, 0x04
    if (c.eax != c.ebp) {  // 005A9C21 jz 0x005A9C35
        W32(c.eax, 0x7F5BA0u);  // 005A9C23 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x567040u);  // 005A9C29 mov dword ptr [eax+0x04], 0x567040
        W32(c.eax + 0x8u, c.esi);  // 005A9C30 mov [eax+0x08], esi
        goto loc_005A9C37;  // 005A9C33 jmp 0x005A9C37
    }
    c.eax = 0u;  // 005A9C35 xor eax, eax
loc_005A9C37:
    Push(c, c.ebp);  // 005A9C37 push ebp
    Push(c, c.eax);  // 005A9C38 push eax
    Push(c, c.esi);  // 005A9C39 push esi
    Push(c, c.ebp);  // 005A9C3A push ebp
    Push(c, c.ebp);  // 005A9C3B push ebp
    Push(c, c.ebp);  // 005A9C3C push ebp
    CallAt(c, R32(0x92216Cu), 0x005A9C43);  // 005A9C3D call [0x0092216C]
    c.edx = R32(0x921E54u);  // 005A9C43 mov edx, [0x00921E54]
    c.eax = R32(c.edx + 0xCD4u);  // 005A9C49 mov eax, [edx+0xCD4]
    Push(c, c.eax);  // 005A9C4F push eax
    CallAt(c, R32(0x922588u), 0x005A9C56);  // 005A9C50 call [0x00922588]
    c.ecx = R32(0x921E68u);  // 005A9C56 mov ecx, [0x00921E68]
    c.esp = c.esp + 0x1Cu;  // 005A9C5C add esp, 0x1C
    if (c.eax != c.ecx) goto loc_005A9CC8;  // 005A9C61 jnz 0x005A9CC8
    Push(c, 0xC5E8077Du);  // 005A9C63 push 0xC5E8077D
    CallAt(c, R32(0x922364u), 0x005A9C6E);  // 005A9C68 call [0x00922364]
    c.eax = c.esp;  // 005A9C6E mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 005A9C70 mov [esp+0x18], esp
    Push(c, c.ecx);  // 005A9C74 push ecx
    W8(c.eax, uint8_t(0x1u));  // 005A9C75 mov byte ptr [eax], 0x01
    c.ecx = R32(0x921E68u);  // 005A9C78 mov ecx, [0x00921E68]
    c.eax = c.esp;  // 005A9C7E mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005A9C80 mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 005A9C84 mov [eax], ecx
    CallAt(c, 0x0056C7F0, 0x005A9C8B);  // 005A9C86 call 0x0056C7F0
    c.eax = R32(0x921E54u);  // 005A9C8B mov eax, [0x00921E54]
    c.esp = c.esp + 0x8u;  // 005A9C90 add esp, 0x08
    if (c.eax != c.ebp) {  // 005A9C95 jz 0x005A9C9C
        c.ecx = c.eax + 0x4u;  // 005A9C97 lea ecx, [eax+0x04]
        goto loc_005A9C9E;  // 005A9C9A jmp 0x005A9C9E
    }
    c.ecx = 0u;  // 005A9C9C xor ecx, ecx
loc_005A9C9E:
    c.edx = R32(c.ecx);  // 005A9C9E mov edx, [ecx]
    c.eax = 0x485E9011u;  // 005A9CA0 mov eax, 0x485E9011
    Push(c, c.eax);  // 005A9CA5 push eax
    Push(c, c.ecx);  // 005A9CA6 push ecx
    c.eax = c.esp;  // 005A9CA7 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005A9CA9 mov [esp+0x1C], esp
    W32(c.eax, c.edx);  // 005A9CAD mov [eax], edx
    CallAt(c, 0x0011E570, 0x005A9CB4);  // 005A9CAF call 0x0011E570
    Push(c, c.ebp);  // 005A9CB4 push ebp
    CallAt(c, 0x0011E540, 0x005A9CBA);  // 005A9CB5 call 0x0011E540
    Push(c, 0x2B53C51Bu);  // 005A9CBA push 0x2B53C51B
    CallAt(c, R32(0x922364u), 0x005A9CC5);  // 005A9CBF call [0x00922364]
    c.esp = c.esp + 0x10u;  // 005A9CC5 add esp, 0x10
loc_005A9CC8:
    c.eax = R32(0x921E54u);  // 005A9CC8 mov eax, [0x00921E54]
    if (c.eax != c.ebp) {  // 005A9CCF jz 0x005A9CD6
        c.eax = c.eax + 0x4u;  // 005A9CD1 add eax, 0x04
        goto loc_005A9CD8;  // 005A9CD4 jmp 0x005A9CD8
    }
    c.eax = 0u;  // 005A9CD6 xor eax, eax
loc_005A9CD8:
    c.esi = R32(c.eax);  // 005A9CD8 mov esi, [eax]
    Push(c, 0xCu);  // 005A9CDA push 0x0C
    CallAt(c, R32(0x922928u), 0x005A9CE2);  // 005A9CDC call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005A9CE2 add esp, 0x04
    if (c.eax != c.ebp) {  // 005A9CE7 jz 0x005A9CFB
        W32(c.eax, 0x7F5BA0u);  // 005A9CE9 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x59A530u);  // 005A9CEF mov dword ptr [eax+0x04], 0x59A530
        W32(c.eax + 0x8u, c.esi);  // 005A9CF6 mov [eax+0x08], esi
        goto loc_005A9CFD;  // 005A9CF9 jmp 0x005A9CFD
    }
    c.eax = 0u;  // 005A9CFB xor eax, eax
loc_005A9CFD:
    Push(c, c.ebp);  // 005A9CFD push ebp
    Push(c, c.eax);  // 005A9CFE push eax
    Push(c, c.esi);  // 005A9CFF push esi
    Push(c, c.ebp);  // 005A9D00 push ebp
    Push(c, c.ebp);  // 005A9D01 push ebp
    Push(c, c.ebp);  // 005A9D02 push ebp
    CallAt(c, R32(0x92216Cu), 0x005A9D09);  // 005A9D03 call [0x0092216C]
    c.eax = R32(0x921E54u);  // 005A9D09 mov eax, [0x00921E54]
    c.esp = c.esp + 0x18u;  // 005A9D0E add esp, 0x18
    if (c.eax != c.ebp) {  // 005A9D13 jz 0x005A9D1A
        c.eax = c.eax + 0x4u;  // 005A9D15 add eax, 0x04
        goto loc_005A9D1C;  // 005A9D18 jmp 0x005A9D1C
    }
    c.eax = 0u;  // 005A9D1A xor eax, eax
loc_005A9D1C:
    c.eax = R32(c.eax);  // 005A9D1C mov eax, [eax]
    Push(c, 0x5E498E4Au);  // 005A9D1E push 0x5E498E4A
    Push(c, c.eax);  // 005A9D23 push eax
    CallAt(c, R32(0x9221A4u), 0x005A9D2A);  // 005A9D24 call [0x009221A4]
    c.eax = R32(0x921E54u);  // 005A9D2A mov eax, [0x00921E54]
    c.esp = c.esp + 0x8u;  // 005A9D2F add esp, 0x08
    if (c.eax != c.ebp) {  // 005A9D34 jz 0x005A9D3B
        c.eax = c.eax + 0x4u;  // 005A9D36 add eax, 0x04
        goto loc_005A9D3D;  // 005A9D39 jmp 0x005A9D3D
    }
    c.eax = 0u;  // 005A9D3B xor eax, eax
loc_005A9D3D:
    c.esi = R32(c.eax);  // 005A9D3D mov esi, [eax]
    Push(c, 0xCu);  // 005A9D3F push 0x0C
    CallAt(c, R32(0x922928u), 0x005A9D47);  // 005A9D41 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005A9D47 add esp, 0x04
    if (c.eax != c.ebp) {  // 005A9D4C jz 0x005A9D60
        W32(c.eax, 0x7F5BA0u);  // 005A9D4E mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x568AF0u);  // 005A9D54 mov dword ptr [eax+0x04], 0x568AF0
        W32(c.eax + 0x8u, c.esi);  // 005A9D5B mov [eax+0x08], esi
        goto loc_005A9D62;  // 005A9D5E jmp 0x005A9D62
    }
    c.eax = 0u;  // 005A9D60 xor eax, eax
loc_005A9D62:
    Push(c, c.ebp);  // 005A9D62 push ebp
    Push(c, c.eax);  // 005A9D63 push eax
    Push(c, c.esi);  // 005A9D64 push esi
    Push(c, c.ebp);  // 005A9D65 push ebp
    Push(c, c.ebp);  // 005A9D66 push ebp
    Push(c, c.ebp);  // 005A9D67 push ebp
    CallAt(c, R32(0x92216Cu), 0x005A9D6E);  // 005A9D68 call [0x0092216C]
    Push(c, 0x40800000u);  // 005A9D6E push 0x40800000
    CallAt(c, 0x0011E4F0, 0x005A9D78);  // 005A9D73 call 0x0011E4F0
    c.esp = c.esp + 0x1Cu;  // 005A9D78 add esp, 0x1C
    W32(c.esp + 0x20u, c.ebp);  // 005A9D7B mov [esp+0x20], ebp
    W32(c.esp + 0x24u, c.ebp);  // 005A9D7F mov [esp+0x24], ebp
    W32(c.esp + 0x28u, c.ebp);  // 005A9D83 mov [esp+0x28], ebp
    W32(c.esp + 0x34u, c.edi);  // 005A9D87 mov [esp+0x34], edi
    c.esi = 0u;  // 005A9D8B xor esi, esi
    goto loc_005A9D91;  // 005A9D8D jmp 0x005A9D91
loc_005A9D8F:
    c.ebp = 0u;  // 005A9D8F xor ebp, ebp
loc_005A9D91:
    Push(c, 0x82DDA8u);  // 005A9D91 push 0x82DDA8
    c.ecx = c.esp + 0x10u;  // 005A9D96 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x005A9D9F);  // 005A9D9A call 0x0011EB50
    Push(c, c.esi);  // 005A9D9F push esi
    c.eax = c.esp + 0x14u;  // 005A9DA0 lea eax, [esp+0x14]
    Push(c, 0x80824Cu);  // 005A9DA4 push 0x80824C
    Push(c, c.eax);  // 005A9DA9 push eax
    W8(c.esp + 0x40u, uint8_t(0x3u));  // 005A9DAA mov byte ptr [esp+0x40], 0x03
    CallAt(c, 0x0011A7D0, 0x005A9DB4);  // 005A9DAF call 0x0011A7D0
    Push(c, c.ebp);  // 005A9DB4 push ebp
    Push(c, c.ebp);  // 005A9DB5 push ebp
    c.ecx = c.esp + 0x20u;  // 005A9DB6 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 005A9DBA push ecx
    Push(c, c.eax);  // 005A9DBB push eax
    W8(c.esp + 0x50u, uint8_t(0x4u));  // 005A9DBC mov byte ptr [esp+0x50], 0x04
    CallAt(c, R32(0x9221D0u), 0x005A9DC7);  // 005A9DC1 call [0x009221D0]
    c.ebp = c.eax;  // 005A9DC7 mov ebp, eax
    c.eax = R32(c.esp + 0x44u);  // 005A9DC9 mov eax, [esp+0x44]
    c.esp = c.esp + 0x1Cu;  // 005A9DCD add esp, 0x1C
    if (c.esi >= c.eax) {  // 005A9DD2 jb 0x005A9DE5
        c.eax = c.esi + 0x4u;  // 005A9DD4 lea eax, [esi+0x04]
        Push(c, c.eax);  // 005A9DD7 push eax
        c.ecx = c.esi + 0x1u;  // 005A9DD8 lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 005A9DDB push ecx
        c.ecx = c.esp + 0x28u;  // 005A9DDC lea ecx, [esp+0x28]
        CallAt(c, 0x0045C4A0, 0x005A9DE5);  // 005A9DE0 call 0x0045C4A0
    }
    c.edx = R32(c.esp + 0x20u);  // 005A9DE5 mov edx, [esp+0x20]
    c.edi = c.edx + c.esi * 4;  // 005A9DE9 lea edi, [edx+esi*4]
    c.eax = c.edi;  // 005A9DEC mov eax, edi
    c.ecx = c.esp + 0x10u;  // 005A9DEE lea ecx, [esp+0x10]
    W32(c.eax, c.ebp);  // 005A9DF2 mov [eax], ebp
    W8(c.esp + 0x34u, uint8_t(0x3u));  // 005A9DF4 mov byte ptr [esp+0x34], 0x03
    CallAt(c, 0x0011D640, 0x005A9DFE);  // 005A9DF9 call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 005A9DFE lea ecx, [esp+0x0C]
    W8(c.esp + 0x34u, uint8_t(0x2u));  // 005A9E02 mov byte ptr [esp+0x34], 0x02
    CallAt(c, 0x0011D640, 0x005A9E0C);  // 005A9E07 call 0x0011D640
    c.eax = R32(0x921E54u);  // 005A9E0C mov eax, [0x00921E54]
    if (c.eax != 0) {  // 005A9E13 jz 0x005A9E1A
        c.ebp = c.eax + 0x4u;  // 005A9E15 lea ebp, [eax+0x04]
        goto loc_005A9E1C;  // 005A9E18 jmp 0x005A9E1C
    }
    c.ebp = 0u;  // 005A9E1A xor ebp, ebp
loc_005A9E1C:
    Push(c, c.ecx);  // 005A9E1C push ecx
    c.ecx = c.esp;  // 005A9E1D mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005A9E1F mov [esp+0x1C], esp
    Push(c, 0x80823Cu);  // 005A9E23 push 0x80823C
    CallAt(c, 0x0011EB50, 0x005A9E2D);  // 005A9E28 call 0x0011EB50
    Push(c, c.ecx);  // 005A9E2D push ecx
    c.eax = c.esp;  // 005A9E2E mov eax, esp
    W8(c.eax, uint8_t(0x0u));  // 005A9E30 mov byte ptr [eax], 0x00
    ua = c.esi; ub = R32(c.esp + 0x30u);
    W8(c.esp + 0x3Cu, uint8_t(0x5u));  // 005A9E37 mov byte ptr [esp+0x3C], 0x05
    W32(c.esp + 0x24u, c.esp);  // 005A9E3C mov [esp+0x24], esp
    if (ua < ub) {  // 005A9E40 jnb 0x005A9E46
        c.eax = c.edi;  // 005A9E42 mov eax, edi
        goto loc_005A9E5E;  // 005A9E44 jmp 0x005A9E5E
    }
    c.eax = c.esi + 0x4u;  // 005A9E46 lea eax, [esi+0x04]
    Push(c, c.eax);  // 005A9E49 push eax
    c.ecx = c.esi + 0x1u;  // 005A9E4A lea ecx, [esi+0x01]
    Push(c, c.ecx);  // 005A9E4D push ecx
    c.ecx = c.esp + 0x30u;  // 005A9E4E lea ecx, [esp+0x30]
    CallAt(c, 0x0045C4A0, 0x005A9E57);  // 005A9E52 call 0x0045C4A0
    c.edx = R32(c.esp + 0x28u);  // 005A9E57 mov edx, [esp+0x28]
    c.eax = c.edx + c.esi * 4;  // 005A9E5B lea eax, [edx+esi*4]
loc_005A9E5E:
    c.eax = R32(c.eax);  // 005A9E5E mov eax, [eax]
    Push(c, c.eax);  // 005A9E60 push eax
    Push(c, c.ecx);  // 005A9E61 push ecx
    c.eax = c.esp;  // 005A9E62 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 005A9E64 mov [esp+0x2C], esp
    Push(c, c.ecx);  // 005A9E68 push ecx
    W32(c.eax, 0x1u);  // 005A9E69 mov dword ptr [eax], 0x01
    c.ecx = R32(c.ebp);  // 005A9E6F mov ecx, [ebp]
    c.eax = c.esp;  // 005A9E72 mov eax, esp
    c.edx = c.esp + 0x28u;  // 005A9E74 lea edx, [esp+0x28]
    W32(c.esp + 0x30u, c.esp);  // 005A9E78 mov [esp+0x30], esp
    Push(c, c.edx);  // 005A9E7C push edx
    W32(c.eax, c.ecx);  // 005A9E7D mov [eax], ecx
    W8(c.esp + 0x4Cu, uint8_t(0x2u));  // 005A9E7F mov byte ptr [esp+0x4C], 0x02
    CallAt(c, 0x005A06C0, 0x005A9E89);  // 005A9E84 call 0x005A06C0
    c.ebp = R32(c.esp + 0x2Cu);  // 005A9E89 mov ebp, [esp+0x2C]
    Push(c, c.ebp);  // 005A9E8D push ebp
    CallAt(c, 0x0011DB20, 0x005A9E93);  // 005A9E8E call 0x0011DB20
    c.edi = c.eax;  // 005A9E93 mov edi, eax
    c.esp = c.esp + 0x1Cu;  // 005A9E95 add esp, 0x1C
    if (c.edi == 0) {  // 005A9E9A jnz 0x005A9EA1
        c.edi = 0x922E94u;  // 005A9E9C mov edi, 0x922E94
    }
    Push(c, 0xC44u);  // 005A9EA1 push 0xC44
    c.ecx = c.edi;  // 005A9EA6 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x005A9EAD);  // 005A9EA8 call 0x0011DB70
    if (c.eax == 0) {  // 005A9EAF jnz 0x005A9EC3
        c.eax = R32(0x922EC0u);  // 005A9EB1 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 005A9EB6 push eax
        Push(c, 0xC44u);  // 005A9EB7 push 0xC44
        c.ecx = c.edi;  // 005A9EBC mov ecx, edi
        CallAt(c, 0x0011EA10, 0x005A9EC3);  // 005A9EBE call 0x0011EA10
    }
    Push(c, 0xCu);  // 005A9EC3 push 0x0C
    W32(c.eax, 0xCu);  // 005A9EC5 mov dword ptr [eax], 0x0C
    CallAt(c, R32(0x922928u), 0x005A9ED1);  // 005A9ECB call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005A9ED1 add esp, 0x04
    if (c.eax != 0) {  // 005A9ED6 jz 0x005A9EEA
        W32(c.eax, 0x7F5BA0u);  // 005A9ED8 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x57CC20u);  // 005A9EDE mov dword ptr [eax+0x04], 0x57CC20
        W32(c.eax + 0x8u, c.ebp);  // 005A9EE5 mov [eax+0x08], ebp
        goto loc_005A9EEC;  // 005A9EE8 jmp 0x005A9EEC
    }
    c.eax = 0u;  // 005A9EEA xor eax, eax
loc_005A9EEC:
    Push(c, 0x0u);  // 005A9EEC push 0x00
    Push(c, c.eax);  // 005A9EEE push eax
    Push(c, c.ebp);  // 005A9EEF push ebp
    Push(c, 0x0u);  // 005A9EF0 push 0x00
    Push(c, 0x0u);  // 005A9EF2 push 0x00
    Push(c, 0x0u);  // 005A9EF4 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005A9EFC);  // 005A9EF6 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 005A9EFC add esp, 0x18
    c.esi = c.esi + 1u;  // 005A9EFF inc esi
    c.eax = 0u;  // 005A9F00 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(0x3u)) ? 1u : 0u);  // 005A9F05 setl al
    if (c.eax != 0) goto loc_005A9D8F;  // 005A9F0A jnz 0x005A9D8F
    Push(c, c.ecx);  // 005A9F10 push ecx
    c.eax = c.esp;  // 005A9F11 mov eax, esp
    W8(c.eax, uint8_t(0x1u));  // 005A9F13 mov byte ptr [eax], 0x01
    W32(c.esp + 0x20u, c.esp);  // 005A9F16 mov [esp+0x20], esp
    Push(c, c.ecx);  // 005A9F1A push ecx
    c.eax = c.esp;  // 005A9F1B mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 005A9F1D mov [esp+0x24], esp
    W32(c.eax, 0x9u);  // 005A9F21 mov dword ptr [eax], 0x09
    Push(c, c.ecx);  // 005A9F27 push ecx
    c.eax = c.esp;  // 005A9F28 mov eax, esp
    W32(c.eax, 0x4u);  // 005A9F2A mov dword ptr [eax], 0x04
    c.esi = R32(0x921E54u);  // 005A9F30 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xC9Cu);  // 005A9F36 mov eax, [esi+0xC9C]
    c.esi = c.esi + 0xC94u;  // 005A9F3C add esi, 0xC94
    ua = c.eax; ub = 0x5u;
    W32(c.esp + 0x28u, c.esp);  // 005A9F45 mov [esp+0x28], esp
    if (ua <= ub) {  // 005A9F49 jnbe 0x005A9F56
        Push(c, 0x9u);  // 005A9F4B push 0x09
        Push(c, 0x6u);  // 005A9F4D push 0x06
        c.ecx = c.esi;  // 005A9F4F mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A9F56);  // 005A9F51 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005A9F56 mov eax, [esi]
    Push(c, c.ecx);  // 005A9F58 push ecx
    c.eax = c.eax + 0x14u;  // 005A9F59 add eax, 0x14
    c.eax = R32(c.eax);  // 005A9F5C mov eax, [eax]
    c.ecx = c.esp;  // 005A9F5E mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 005A9F60 mov [esp+0x2C], esp
    W32(c.ecx, c.eax);  // 005A9F64 mov [ecx], eax
    CallAt(c, 0x00593690, 0x005A9F6B);  // 005A9F66 call 0x00593690
    c.esp = c.esp + 0xCu;  // 005A9F6B add esp, 0x0C
    c.eax = c.esp;  // 005A9F6E mov eax, esp
    W8(c.eax, uint8_t(0x1u));  // 005A9F70 mov byte ptr [eax], 0x01
    W32(c.esp + 0x20u, c.esp);  // 005A9F73 mov [esp+0x20], esp
    Push(c, c.ecx);  // 005A9F77 push ecx
    c.eax = c.esp;  // 005A9F78 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 005A9F7A mov [esp+0x24], esp
    W32(c.eax, 0xAu);  // 005A9F7E mov dword ptr [eax], 0x0A
    Push(c, c.ecx);  // 005A9F84 push ecx
    c.eax = c.esp;  // 005A9F85 mov eax, esp
    W32(c.eax, 0x4u);  // 005A9F87 mov dword ptr [eax], 0x04
    c.esi = R32(0x921E54u);  // 005A9F8D mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xC9Cu);  // 005A9F93 mov eax, [esi+0xC9C]
    c.esi = c.esi + 0xC94u;  // 005A9F99 add esi, 0xC94
    ua = c.eax;
    W32(c.esp + 0x28u, c.esp);  // 005A9FA1 mov [esp+0x28], esp
    if (int32_t(ua) == 0) {  // 005A9FA5 jnbe 0x005A9FB2
        Push(c, 0x4u);  // 005A9FA7 push 0x04
        Push(c, 0x1u);  // 005A9FA9 push 0x01
        c.ecx = c.esi;  // 005A9FAB mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A9FB2);  // 005A9FAD call 0x00015A90
    }
    c.esi = R32(c.esi);  // 005A9FB2 mov esi, [esi]
    Push(c, c.ecx);  // 005A9FB4 push ecx
    c.ecx = R32(c.esi);  // 005A9FB5 mov ecx, [esi]
    c.eax = c.esp;  // 005A9FB7 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 005A9FB9 mov [esp+0x2C], esp
    W32(c.eax, c.ecx);  // 005A9FBD mov [eax], ecx
    CallAt(c, 0x00593690, 0x005A9FC4);  // 005A9FBF call 0x00593690
    c.esi = R32(0x921E54u);  // 005A9FC4 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xC9Cu);  // 005A9FCA mov eax, [esi+0xC9C]
    c.esi = c.esi + 0xC94u;  // 005A9FD0 add esi, 0xC94
    c.esp = c.esp + 0x10u;  // 005A9FD6 add esp, 0x10
    ua = c.eax; ub = 0x5u;
    c.edi = 0xBu;  // 005A9FDC mov edi, 0x0B
    c.ebp = 0x4u;  // 005A9FE1 mov ebp, 0x04
    if (ua <= ub) {  // 005A9FE6 jnbe 0x005A9FF3
        Push(c, 0x9u);  // 005A9FE8 push 0x09
        Push(c, 0x6u);  // 005A9FEA push 0x06
        c.ecx = c.esi;  // 005A9FEC mov ecx, esi
        CallAt(c, 0x00015A90, 0x005A9FF3);  // 005A9FEE call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005A9FF3 mov eax, [esi]
    Push(c, c.ecx);  // 005A9FF5 push ecx
    c.ecx = c.esp;  // 005A9FF6 mov ecx, esp
    Push(c, c.edi);  // 005A9FF8 push edi
    c.eax = c.eax + 0x14u;  // 005A9FF9 add eax, 0x14
    c.eax = R32(c.eax);  // 005A9FFC mov eax, [eax]
    Push(c, c.ebp);  // 005A9FFE push ebp
    W8(c.ecx, uint8_t(0x1u));  // 005A9FFF mov byte ptr [ecx], 0x01
    Push(c, c.ecx);  // 005AA002 push ecx
    c.ecx = c.esp;  // 005AA003 mov ecx, esp
    W32(c.ecx, c.eax);  // 005AA005 mov [ecx], eax
    CallAt(c, 0x00593690, 0x005AA00C);  // 005AA007 call 0x00593690
    c.eax = R32(0x921E54u);  // 005AA00C mov eax, [0x00921E54]
    c.esp = c.esp + 0x10u;  // 005AA011 add esp, 0x10
    if (c.eax != 0) {  // 005AA016 jz 0x005AA01D
        c.eax = c.eax + 0x4u;  // 005AA018 add eax, 0x04
        goto loc_005AA01F;  // 005AA01B jmp 0x005AA01F
    }
    c.eax = 0u;  // 005AA01D xor eax, eax
loc_005AA01F:
    c.esi = R32(c.eax);  // 005AA01F mov esi, [eax]
    Push(c, 0xCu);  // 005AA021 push 0x0C
    CallAt(c, R32(0x922928u), 0x005AA029);  // 005AA023 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005AA029 add esp, 0x04
    if (c.eax != 0) {  // 005AA02E jz 0x005AA042
        W32(c.eax, 0x7F5BA0u);  // 005AA030 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x59A5E0u);  // 005AA036 mov dword ptr [eax+0x04], 0x59A5E0
        W32(c.eax + 0x8u, c.esi);  // 005AA03D mov [eax+0x08], esi
        goto loc_005AA044;  // 005AA040 jmp 0x005AA044
    }
    c.eax = 0u;  // 005AA042 xor eax, eax
loc_005AA044:
    Push(c, 0x0u);  // 005AA044 push 0x00
    Push(c, c.eax);  // 005AA046 push eax
    Push(c, c.esi);  // 005AA047 push esi
    Push(c, 0x0u);  // 005AA048 push 0x00
    Push(c, 0x0u);  // 005AA04A push 0x00
    Push(c, 0x0u);  // 005AA04C push 0x00
    CallAt(c, R32(0x92216Cu), 0x005AA054);  // 005AA04E call [0x0092216C]
    c.eax = R32(0x921E54u);  // 005AA054 mov eax, [0x00921E54]
    c.esp = c.esp + 0x18u;  // 005AA059 add esp, 0x18
    if (c.eax != 0) {  // 005AA05E jz 0x005AA065
        c.eax = c.eax + 0x4u;  // 005AA060 add eax, 0x04
        goto loc_005AA067;  // 005AA063 jmp 0x005AA067
    }
    c.eax = 0u;  // 005AA065 xor eax, eax
loc_005AA067:
    c.esi = R32(c.eax);  // 005AA067 mov esi, [eax]
    Push(c, 0xCu);  // 005AA069 push 0x0C
    CallAt(c, R32(0x922928u), 0x005AA071);  // 005AA06B call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005AA071 add esp, 0x04
    if (c.eax != 0) {  // 005AA076 jz 0x005AA08A
        W32(c.eax, 0x7F5BA0u);  // 005AA078 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x59A760u);  // 005AA07E mov dword ptr [eax+0x04], 0x59A760
        W32(c.eax + 0x8u, c.esi);  // 005AA085 mov [eax+0x08], esi
        goto loc_005AA08C;  // 005AA088 jmp 0x005AA08C
    }
    c.eax = 0u;  // 005AA08A xor eax, eax
loc_005AA08C:
    Push(c, 0x0u);  // 005AA08C push 0x00
    Push(c, c.eax);  // 005AA08E push eax
    Push(c, c.esi);  // 005AA08F push esi
    Push(c, 0x0u);  // 005AA090 push 0x00
    Push(c, 0x0u);  // 005AA092 push 0x00
    Push(c, 0x0u);  // 005AA094 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005AA09C);  // 005AA096 call [0x0092216C]
    c.eax = R32(0x921E54u);  // 005AA09C mov eax, [0x00921E54]
    c.esp = c.esp + 0x18u;  // 005AA0A1 add esp, 0x18
    if (c.eax != 0) {  // 005AA0A6 jz 0x005AA0AD
        c.eax = c.eax + 0x4u;  // 005AA0A8 add eax, 0x04
        goto loc_005AA0AF;  // 005AA0AB jmp 0x005AA0AF
    }
    c.eax = 0u;  // 005AA0AD xor eax, eax
loc_005AA0AF:
    c.eax = R32(c.eax);  // 005AA0AF mov eax, [eax]
    Push(c, 0x9E977C12u);  // 005AA0B1 push 0x9E977C12
    Push(c, c.eax);  // 005AA0B6 push eax
    CallAt(c, R32(0x9221A4u), 0x005AA0BD);  // 005AA0B7 call [0x009221A4]
    c.eax = R32(c.esp + 0x28u);  // 005AA0BD mov eax, [esp+0x28]
    c.esp = c.esp + 0x8u;  // 005AA0C1 add esp, 0x08
    ua = c.eax;
    W32(c.esp + 0x34u, 0xFFFFFFFFu);  // 005AA0C6 mov dword ptr [esp+0x34], 0xFFFFFFFF
    if (ua != 0) {  // 005AA0CE jz 0x005AA0D9
        Push(c, c.eax);  // 005AA0D0 push eax
        CallAt(c, 0x002F5E10, 0x005AA0D6);  // 005AA0D1 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005AA0D6 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x2Cu);  // 005AA0D9 mov ecx, [esp+0x2C]
    c.edi = Pop(c);  // 005AA0DD pop edi
    c.esi = Pop(c);  // 005AA0DE pop esi
    W32(c.fs_base, c.ecx);  // 005AA0DF mov fs:[0x00000000], ecx
    c.ebp = Pop(c);  // 005AA0E6 pop ebp
    c.esp = c.esp + 0x2Cu;  // 005AA0E7 add esp, 0x2C
    return Ret(c);  // 005AA0EA ret
}

// BroLvl_libeator_StartThreadFunctor1_WaitTill (005B2CD0): calls Scr_StartThreadFunctor1 (2 times), Scr_WaitTill, the script interface's Scr_QueueNotify, Scr_WaitFrames, Scr_StartThreadFunctor1, Scr_WaitTill, the script interface's Scr_QueueNotify, Scr_WaitFrames, the script interface's Scr_QueueNotify, Scr_WaitFrames, the script interface's Scr_QueueNotify, DynArray_Resize, the script interface's Ent_SetInList, DynArray_Resize, the script interface's GScr_SetEntFlag400, Scr_StartThreadFunctor1, Scr_WaitTill, the script interface's Scr_QueueNotify, Scr_WaitFrames, the script interface's Scr_QueueNotify, Scr_WaitFrames, the script interface's Scr_QueueNotify, Scr_WaitFrames, the script interface's Scr_QueueNotify, Scr_WaitFrames, the script interface's Scr_QueueNotify, Scr_StartThreadFunctor1, Scr_WaitTill, the script interface's Scr_QueueNotify, Scr_WaitFrames, the script interface's Scr_QueueNotify, Scr_WaitFrames, the script interface's Scr_QueueNotify, Scr_WaitFrames, the script interface's Scr_QueueNotify, Scr_WaitFrames, the script interface's Scr_QueueNotify, Scr_StartThreadFunctor1, Scr_WaitTill, the script interface's Scr_QueueNotify, Scr_WaitFrames, the script interface's Scr_QueueNotify, Scr_WaitFrames, the script interface's Scr_QueueNotify, Scr_WaitFrames, the script interface's Scr_QueueNotify, Scr_WaitFrames, the script interface's Scr_QueueNotify, Scr_WaitFrames, the script interface's Scr_QueueNotify, Scr_WaitFrames, the script interface's Scr_QueueNotify, Scr_WaitFrames, the script interface's Scr_QueueNotify, Scr_WaitFrames, the script interface's Scr_QueueNotify, Scr_WaitFrames, the script interface's Scr_QueueNotify, Scr_WaitFrames, the script interface's Scr_QueueNotify, Scr_WaitFrames, the script interface's Scr_QueueNotify, Scr_StartThreadFunctor1, Scr_WaitTill (notify hashes 0x5E498E4E, 0x5E498E4F, 0x5E498E4C, 0x5E498E4D, 0x5E498E4A, 0x5E498E4B, 0x5E498E48, 0x5E498E49, 0x5E498E46, 0x5E498E47, 0xC931C9DB, 0xC931C9DA)
void BroLvl_libeator_StartThreadFunctor1_WaitTill(X86Context& c) {
    Push(c, c.ebx);  // 005B2CD0 push ebx
    c.ebx = R32(c.esp + 0x8u);  // 005B2CD1 mov ebx, [esp+0x08]
    c.eax = 0u;  // 005B2CD5 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ebx) < int32_t(0x2u)) ? 1u : 0u);  // 005B2CDA setl al
    Push(c, c.esi);  // 005B2CDD push esi
    if (c.eax == 0) goto loc_005B2D5F;  // 005B2CE0 jz 0x005B2D5F
    c.eax = R32(0x921E54u);  // 005B2CE2 mov eax, [0x00921E54]
    if (c.eax != 0) {  // 005B2CE9 jz 0x005B2CF0
        c.ecx = c.eax + 0x4u;  // 005B2CEB lea ecx, [eax+0x04]
        goto loc_005B2CF2;  // 005B2CEE jmp 0x005B2CF2
    }
    c.ecx = 0u;  // 005B2CF0 xor ecx, ecx
loc_005B2CF2:
    Push(c, c.ecx);  // 005B2CF2 push ecx
    c.ecx = R32(c.ecx);  // 005B2CF3 mov ecx, [ecx]
    c.eax = c.esp;  // 005B2CF5 mov eax, esp
    Push(c, 0x582480u);  // 005B2CF7 push 0x582480
    Push(c, 0x0u);  // 005B2CFC push 0x00
    Push(c, 0x0u);  // 005B2CFE push 0x00
    Push(c, 0x0u);  // 005B2D00 push 0x00
    Push(c, 0x0u);  // 005B2D02 push 0x00
    W32(c.eax, c.ecx);  // 005B2D04 mov [eax], ecx
    CallAt(c, 0x0011A910, 0x005B2D0B);  // 005B2D06 call 0x0011A910
    c.eax = R32(0x921E54u);  // 005B2D0B mov eax, [0x00921E54]
    c.esp = c.esp + 0x18u;  // 005B2D10 add esp, 0x18
    if (c.eax != 0) {  // 005B2D15 jz 0x005B2D1C
        c.ecx = c.eax + 0x4u;  // 005B2D17 lea ecx, [eax+0x04]
        goto loc_005B2D1E;  // 005B2D1A jmp 0x005B2D1E
    }
    c.ecx = 0u;  // 005B2D1C xor ecx, ecx
loc_005B2D1E:
    c.edx = R32(c.ecx);  // 005B2D1E mov edx, [ecx]
    Push(c, c.ecx);  // 005B2D20 push ecx
    c.eax = c.esp;  // 005B2D21 mov eax, esp
    Push(c, 0x59F9B0u);  // 005B2D23 push 0x59F9B0
    Push(c, 0x0u);  // 005B2D28 push 0x00
    Push(c, 0x0u);  // 005B2D2A push 0x00
    Push(c, 0x0u);  // 005B2D2C push 0x00
    Push(c, 0x0u);  // 005B2D2E push 0x00
    W32(c.eax, c.edx);  // 005B2D30 mov [eax], edx
    CallAt(c, 0x0011A910, 0x005B2D37);  // 005B2D32 call 0x0011A910
    c.eax = R32(0x921E54u);  // 005B2D37 mov eax, [0x00921E54]
    c.esp = c.esp + 0x18u;  // 005B2D3C add esp, 0x18
    if (c.eax != 0) {  // 005B2D41 jz 0x005B2D48
        c.eax = c.eax + 0x4u;  // 005B2D43 add eax, 0x04
        goto loc_005B2D4A;  // 005B2D46 jmp 0x005B2D4A
    }
    c.eax = 0u;  // 005B2D48 xor eax, eax
loc_005B2D4A:
    c.eax = R32(c.eax);  // 005B2D4A mov eax, [eax]
    c.ecx = 0x94977C12u;  // 005B2D4C mov ecx, 0x94977C12
    Push(c, c.ecx);  // 005B2D51 push ecx
    Push(c, c.ecx);  // 005B2D52 push ecx
    c.ecx = c.esp;  // 005B2D53 mov ecx, esp
    W32(c.ecx, c.eax);  // 005B2D55 mov [ecx], eax
    CallAt(c, 0x0011E570, 0x005B2D5C);  // 005B2D57 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 005B2D5C add esp, 0x08
loc_005B2D5F:
    c.eax = 0u;  // 005B2D5F xor eax, eax
    SetLow8(c.eax, (int32_t(c.ebx) < int32_t(0x3u)) ? 1u : 0u);  // 005B2D64 setl al
    if (c.eax == 0) goto loc_005B2DE4;  // 005B2D69 jz 0x005B2DE4
    c.eax = R32(0x921E54u);  // 005B2D6B mov eax, [0x00921E54]
    if (c.eax != 0) {  // 005B2D72 jz 0x005B2D79
        c.eax = c.eax + 0x4u;  // 005B2D74 add eax, 0x04
        goto loc_005B2D7B;  // 005B2D77 jmp 0x005B2D7B
    }
    c.eax = 0u;  // 005B2D79 xor eax, eax
loc_005B2D7B:
    c.eax = R32(c.eax);  // 005B2D7B mov eax, [eax]
    Push(c, 0x5E498E4Eu);  // 005B2D7D push 0x5E498E4E
    Push(c, c.eax);  // 005B2D82 push eax
    CallAt(c, R32(0x9221A4u), 0x005B2D89);  // 005B2D83 call [0x009221A4]
    Push(c, 0x0u);  // 005B2D89 push 0x00
    CallAt(c, 0x0011E540, 0x005B2D90);  // 005B2D8B call 0x0011E540
    c.eax = R32(0x921E54u);  // 005B2D90 mov eax, [0x00921E54]
    c.esp = c.esp + 0xCu;  // 005B2D95 add esp, 0x0C
    if (c.eax != 0) {  // 005B2D9A jz 0x005B2DA1
        c.ecx = c.eax + 0x4u;  // 005B2D9C lea ecx, [eax+0x04]
        goto loc_005B2DA3;  // 005B2D9F jmp 0x005B2DA3
    }
    c.ecx = 0u;  // 005B2DA1 xor ecx, ecx
loc_005B2DA3:
    Push(c, c.ecx);  // 005B2DA3 push ecx
    c.ecx = R32(c.ecx);  // 005B2DA4 mov ecx, [ecx]
    c.eax = c.esp;  // 005B2DA6 mov eax, esp
    Push(c, 0x5AFAA0u);  // 005B2DA8 push 0x5AFAA0
    Push(c, 0x0u);  // 005B2DAD push 0x00
    Push(c, 0x0u);  // 005B2DAF push 0x00
    Push(c, 0x0u);  // 005B2DB1 push 0x00
    Push(c, 0x0u);  // 005B2DB3 push 0x00
    W32(c.eax, c.ecx);  // 005B2DB5 mov [eax], ecx
    CallAt(c, 0x0011A910, 0x005B2DBC);  // 005B2DB7 call 0x0011A910
    c.eax = R32(0x921E54u);  // 005B2DBC mov eax, [0x00921E54]
    c.esp = c.esp + 0x18u;  // 005B2DC1 add esp, 0x18
    if (c.eax != 0) {  // 005B2DC6 jz 0x005B2DCD
        c.eax = c.eax + 0x4u;  // 005B2DC8 add eax, 0x04
        goto loc_005B2DCF;  // 005B2DCB jmp 0x005B2DCF
    }
    c.eax = 0u;  // 005B2DCD xor eax, eax
loc_005B2DCF:
    c.edx = R32(c.eax);  // 005B2DCF mov edx, [eax]
    c.ecx = 0x92977C12u;  // 005B2DD1 mov ecx, 0x92977C12
    Push(c, c.ecx);  // 005B2DD6 push ecx
    Push(c, c.ecx);  // 005B2DD7 push ecx
    c.ecx = c.esp;  // 005B2DD8 mov ecx, esp
    W32(c.ecx, c.edx);  // 005B2DDA mov [ecx], edx
    CallAt(c, 0x0011E570, 0x005B2DE1);  // 005B2DDC call 0x0011E570
    c.esp = c.esp + 0x8u;  // 005B2DE1 add esp, 0x08
loc_005B2DE4:
    c.eax = 0u;  // 005B2DE4 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ebx) < int32_t(0x4u)) ? 1u : 0u);  // 005B2DE9 setl al
    if (c.eax == 0) goto loc_005B2F1E;  // 005B2DEE jz 0x005B2F1E
    c.eax = R32(0x921E54u);  // 005B2DF4 mov eax, [0x00921E54]
    if (c.eax != 0) {  // 005B2DFB jz 0x005B2E02
        c.eax = c.eax + 0x4u;  // 005B2DFD add eax, 0x04
        goto loc_005B2E04;  // 005B2E00 jmp 0x005B2E04
    }
    c.eax = 0u;  // 005B2E02 xor eax, eax
loc_005B2E04:
    c.eax = R32(c.eax);  // 005B2E04 mov eax, [eax]
    Push(c, 0x5E498E4Eu);  // 005B2E06 push 0x5E498E4E
    Push(c, c.eax);  // 005B2E0B push eax
    CallAt(c, R32(0x9221A4u), 0x005B2E12);  // 005B2E0C call [0x009221A4]
    Push(c, 0x0u);  // 005B2E12 push 0x00
    CallAt(c, 0x0011E540, 0x005B2E19);  // 005B2E14 call 0x0011E540
    c.eax = R32(0x921E54u);  // 005B2E19 mov eax, [0x00921E54]
    c.esp = c.esp + 0xCu;  // 005B2E1E add esp, 0x0C
    if (c.eax != 0) {  // 005B2E23 jz 0x005B2E2A
        c.eax = c.eax + 0x4u;  // 005B2E25 add eax, 0x04
        goto loc_005B2E2C;  // 005B2E28 jmp 0x005B2E2C
    }
    c.eax = 0u;  // 005B2E2A xor eax, eax
loc_005B2E2C:
    c.eax = R32(c.eax);  // 005B2E2C mov eax, [eax]
    Push(c, 0x5E498E4Fu);  // 005B2E2E push 0x5E498E4F
    Push(c, c.eax);  // 005B2E33 push eax
    CallAt(c, R32(0x9221A4u), 0x005B2E3A);  // 005B2E34 call [0x009221A4]
    Push(c, 0x0u);  // 005B2E3A push 0x00
    CallAt(c, 0x0011E540, 0x005B2E41);  // 005B2E3C call 0x0011E540
    c.eax = R32(0x921E54u);  // 005B2E41 mov eax, [0x00921E54]
    c.esp = c.esp + 0xCu;  // 005B2E46 add esp, 0x0C
    if (c.eax != 0) {  // 005B2E4B jz 0x005B2E52
        c.eax = c.eax + 0x4u;  // 005B2E4D add eax, 0x04
        goto loc_005B2E54;  // 005B2E50 jmp 0x005B2E54
    }
    c.eax = 0u;  // 005B2E52 xor eax, eax
loc_005B2E54:
    c.eax = R32(c.eax);  // 005B2E54 mov eax, [eax]
    Push(c, 0x5E498E4Cu);  // 005B2E56 push 0x5E498E4C
    Push(c, c.eax);  // 005B2E5B push eax
    CallAt(c, R32(0x9221A4u), 0x005B2E62);  // 005B2E5C call [0x009221A4]
    c.esi = R32(0x921E54u);  // 005B2E62 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xDBCu);  // 005B2E68 mov eax, [esi+0xDBC]
    c.esi = c.esi + 0xDB4u;  // 005B2E6E add esi, 0xDB4
    c.esp = c.esp + 0x8u;  // 005B2E74 add esp, 0x08
    if (c.eax <= 0xCu) {  // 005B2E7A jnbe 0x005B2E87
        Push(c, 0x10u);  // 005B2E7C push 0x10
        Push(c, 0xDu);  // 005B2E7E push 0x0D
        c.ecx = c.esi;  // 005B2E80 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005B2E87);  // 005B2E82 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005B2E87 mov eax, [esi]
    c.eax = c.eax + 0x30u;  // 005B2E89 add eax, 0x30
    c.eax = R32(c.eax);  // 005B2E8C mov eax, [eax]
    Push(c, 0x0u);  // 005B2E8E push 0x00
    Push(c, c.eax);  // 005B2E90 push eax
    CallAt(c, R32(0x922560u), 0x005B2E97);  // 005B2E91 call [0x00922560]
    c.esi = R32(0x921E54u);  // 005B2E97 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xDBCu);  // 005B2E9D mov eax, [esi+0xDBC]
    c.esi = c.esi + 0xDB4u;  // 005B2EA3 add esi, 0xDB4
    c.esp = c.esp + 0x8u;  // 005B2EA9 add esp, 0x08
    if (c.eax <= 0xCu) {  // 005B2EAF jnbe 0x005B2EBC
        Push(c, 0x10u);  // 005B2EB1 push 0x10
        Push(c, 0xDu);  // 005B2EB3 push 0x0D
        c.ecx = c.esi;  // 005B2EB5 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005B2EBC);  // 005B2EB7 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005B2EBC mov eax, [esi]
    c.eax = c.eax + 0x30u;  // 005B2EBE add eax, 0x30
    c.eax = R32(c.eax);  // 005B2EC1 mov eax, [eax]
    Push(c, c.eax);  // 005B2EC3 push eax
    CallAt(c, R32(0x922568u), 0x005B2ECA);  // 005B2EC4 call [0x00922568]
    c.eax = R32(0x921E54u);  // 005B2ECA mov eax, [0x00921E54]
    c.esp = c.esp + 0x4u;  // 005B2ECF add esp, 0x04
    if (c.eax != 0) {  // 005B2ED4 jz 0x005B2EDB
        c.ecx = c.eax + 0x4u;  // 005B2ED6 lea ecx, [eax+0x04]
        goto loc_005B2EDD;  // 005B2ED9 jmp 0x005B2EDD
    }
    c.ecx = 0u;  // 005B2EDB xor ecx, ecx
loc_005B2EDD:
    Push(c, c.ecx);  // 005B2EDD push ecx
    c.ecx = R32(c.ecx);  // 005B2EDE mov ecx, [ecx]
    c.eax = c.esp;  // 005B2EE0 mov eax, esp
    Push(c, 0x5B1BD0u);  // 005B2EE2 push 0x5B1BD0
    Push(c, 0x0u);  // 005B2EE7 push 0x00
    Push(c, 0x0u);  // 005B2EE9 push 0x00
    Push(c, 0x0u);  // 005B2EEB push 0x00
    Push(c, 0x0u);  // 005B2EED push 0x00
    W32(c.eax, c.ecx);  // 005B2EEF mov [eax], ecx
    CallAt(c, 0x0011A910, 0x005B2EF6);  // 005B2EF1 call 0x0011A910
    c.eax = R32(0x921E54u);  // 005B2EF6 mov eax, [0x00921E54]
    c.esp = c.esp + 0x18u;  // 005B2EFB add esp, 0x18
    if (c.eax != 0) {  // 005B2F00 jz 0x005B2F07
        c.eax = c.eax + 0x4u;  // 005B2F02 add eax, 0x04
        goto loc_005B2F09;  // 005B2F05 jmp 0x005B2F09
    }
    c.eax = 0u;  // 005B2F07 xor eax, eax
loc_005B2F09:
    c.edx = R32(c.eax);  // 005B2F09 mov edx, [eax]
    c.ecx = 0x90977C12u;  // 005B2F0B mov ecx, 0x90977C12
    Push(c, c.ecx);  // 005B2F10 push ecx
    Push(c, c.ecx);  // 005B2F11 push ecx
    c.ecx = c.esp;  // 005B2F12 mov ecx, esp
    W32(c.ecx, c.edx);  // 005B2F14 mov [ecx], edx
    CallAt(c, 0x0011E570, 0x005B2F1B);  // 005B2F16 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 005B2F1B add esp, 0x08
loc_005B2F1E:
    c.eax = 0u;  // 005B2F1E xor eax, eax
    SetLow8(c.eax, (int32_t(c.ebx) < int32_t(0x5u)) ? 1u : 0u);  // 005B2F23 setl al
    if (c.eax == 0) goto loc_005B3040;  // 005B2F28 jz 0x005B3040
    c.eax = R32(0x921E54u);  // 005B2F2E mov eax, [0x00921E54]
    if (c.eax != 0) {  // 005B2F35 jz 0x005B2F3C
        c.eax = c.eax + 0x4u;  // 005B2F37 add eax, 0x04
        goto loc_005B2F3E;  // 005B2F3A jmp 0x005B2F3E
    }
    c.eax = 0u;  // 005B2F3C xor eax, eax
loc_005B2F3E:
    c.eax = R32(c.eax);  // 005B2F3E mov eax, [eax]
    Push(c, 0x5E498E4Eu);  // 005B2F40 push 0x5E498E4E
    Push(c, c.eax);  // 005B2F45 push eax
    CallAt(c, R32(0x9221A4u), 0x005B2F4C);  // 005B2F46 call [0x009221A4]
    Push(c, 0x0u);  // 005B2F4C push 0x00
    CallAt(c, 0x0011E540, 0x005B2F53);  // 005B2F4E call 0x0011E540
    c.eax = R32(0x921E54u);  // 005B2F53 mov eax, [0x00921E54]
    c.esp = c.esp + 0xCu;  // 005B2F58 add esp, 0x0C
    if (c.eax != 0) {  // 005B2F5D jz 0x005B2F64
        c.eax = c.eax + 0x4u;  // 005B2F5F add eax, 0x04
        goto loc_005B2F66;  // 005B2F62 jmp 0x005B2F66
    }
    c.eax = 0u;  // 005B2F64 xor eax, eax
loc_005B2F66:
    c.eax = R32(c.eax);  // 005B2F66 mov eax, [eax]
    Push(c, 0x5E498E4Fu);  // 005B2F68 push 0x5E498E4F
    Push(c, c.eax);  // 005B2F6D push eax
    CallAt(c, R32(0x9221A4u), 0x005B2F74);  // 005B2F6E call [0x009221A4]
    Push(c, 0x0u);  // 005B2F74 push 0x00
    CallAt(c, 0x0011E540, 0x005B2F7B);  // 005B2F76 call 0x0011E540
    c.eax = R32(0x921E54u);  // 005B2F7B mov eax, [0x00921E54]
    c.esp = c.esp + 0xCu;  // 005B2F80 add esp, 0x0C
    if (c.eax != 0) {  // 005B2F85 jz 0x005B2F8C
        c.eax = c.eax + 0x4u;  // 005B2F87 add eax, 0x04
        goto loc_005B2F8E;  // 005B2F8A jmp 0x005B2F8E
    }
    c.eax = 0u;  // 005B2F8C xor eax, eax
loc_005B2F8E:
    c.eax = R32(c.eax);  // 005B2F8E mov eax, [eax]
    Push(c, 0x5E498E4Cu);  // 005B2F90 push 0x5E498E4C
    Push(c, c.eax);  // 005B2F95 push eax
    CallAt(c, R32(0x9221A4u), 0x005B2F9C);  // 005B2F96 call [0x009221A4]
    Push(c, 0x0u);  // 005B2F9C push 0x00
    CallAt(c, 0x0011E540, 0x005B2FA3);  // 005B2F9E call 0x0011E540
    c.eax = R32(0x921E54u);  // 005B2FA3 mov eax, [0x00921E54]
    c.esp = c.esp + 0xCu;  // 005B2FA8 add esp, 0x0C
    if (c.eax != 0) {  // 005B2FAD jz 0x005B2FB4
        c.eax = c.eax + 0x4u;  // 005B2FAF add eax, 0x04
        goto loc_005B2FB6;  // 005B2FB2 jmp 0x005B2FB6
    }
    c.eax = 0u;  // 005B2FB4 xor eax, eax
loc_005B2FB6:
    c.eax = R32(c.eax);  // 005B2FB6 mov eax, [eax]
    Push(c, 0x5E498E4Du);  // 005B2FB8 push 0x5E498E4D
    Push(c, c.eax);  // 005B2FBD push eax
    CallAt(c, R32(0x9221A4u), 0x005B2FC4);  // 005B2FBE call [0x009221A4]
    Push(c, 0x0u);  // 005B2FC4 push 0x00
    CallAt(c, 0x0011E540, 0x005B2FCB);  // 005B2FC6 call 0x0011E540
    c.eax = R32(0x921E54u);  // 005B2FCB mov eax, [0x00921E54]
    c.esp = c.esp + 0xCu;  // 005B2FD0 add esp, 0x0C
    if (c.eax != 0) {  // 005B2FD5 jz 0x005B2FDC
        c.eax = c.eax + 0x4u;  // 005B2FD7 add eax, 0x04
        goto loc_005B2FDE;  // 005B2FDA jmp 0x005B2FDE
    }
    c.eax = 0u;  // 005B2FDC xor eax, eax
loc_005B2FDE:
    c.eax = R32(c.eax);  // 005B2FDE mov eax, [eax]
    Push(c, 0x5E498E4Au);  // 005B2FE0 push 0x5E498E4A
    Push(c, c.eax);  // 005B2FE5 push eax
    CallAt(c, R32(0x9221A4u), 0x005B2FEC);  // 005B2FE6 call [0x009221A4]
    c.eax = R32(0x921E54u);  // 005B2FEC mov eax, [0x00921E54]
    c.esp = c.esp + 0x8u;  // 005B2FF1 add esp, 0x08
    if (c.eax != 0) {  // 005B2FF6 jz 0x005B2FFD
        c.ecx = c.eax + 0x4u;  // 005B2FF8 lea ecx, [eax+0x04]
        goto loc_005B2FFF;  // 005B2FFB jmp 0x005B2FFF
    }
    c.ecx = 0u;  // 005B2FFD xor ecx, ecx
loc_005B2FFF:
    Push(c, c.ecx);  // 005B2FFF push ecx
    c.ecx = R32(c.ecx);  // 005B3000 mov ecx, [ecx]
    c.eax = c.esp;  // 005B3002 mov eax, esp
    Push(c, 0x5A99D0u);  // 005B3004 push 0x5A99D0
    Push(c, 0x0u);  // 005B3009 push 0x00
    Push(c, 0x0u);  // 005B300B push 0x00
    Push(c, 0x0u);  // 005B300D push 0x00
    Push(c, 0x0u);  // 005B300F push 0x00
    W32(c.eax, c.ecx);  // 005B3011 mov [eax], ecx
    CallAt(c, 0x0011A910, 0x005B3018);  // 005B3013 call 0x0011A910
    c.eax = R32(0x921E54u);  // 005B3018 mov eax, [0x00921E54]
    c.esp = c.esp + 0x18u;  // 005B301D add esp, 0x18
    if (c.eax != 0) {  // 005B3022 jz 0x005B3029
        c.eax = c.eax + 0x4u;  // 005B3024 add eax, 0x04
        goto loc_005B302B;  // 005B3027 jmp 0x005B302B
    }
    c.eax = 0u;  // 005B3029 xor eax, eax
loc_005B302B:
    c.edx = R32(c.eax);  // 005B302B mov edx, [eax]
    c.ecx = 0x9E977C12u;  // 005B302D mov ecx, 0x9E977C12
    Push(c, c.ecx);  // 005B3032 push ecx
    Push(c, c.ecx);  // 005B3033 push ecx
    c.ecx = c.esp;  // 005B3034 mov ecx, esp
    W32(c.ecx, c.edx);  // 005B3036 mov [ecx], edx
    CallAt(c, 0x0011E570, 0x005B303D);  // 005B3038 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 005B303D add esp, 0x08
loc_005B3040:
    c.eax = 0u;  // 005B3040 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ebx) < int32_t(0x6u)) ? 1u : 0u);  // 005B3045 setl al
    if (c.eax == 0) goto loc_005B3162;  // 005B304A jz 0x005B3162
    c.eax = R32(0x921E54u);  // 005B3050 mov eax, [0x00921E54]
    if (c.eax != 0) {  // 005B3057 jz 0x005B305E
        c.eax = c.eax + 0x4u;  // 005B3059 add eax, 0x04
        goto loc_005B3060;  // 005B305C jmp 0x005B3060
    }
    c.eax = 0u;  // 005B305E xor eax, eax
loc_005B3060:
    c.eax = R32(c.eax);  // 005B3060 mov eax, [eax]
    Push(c, 0x5E498E4Eu);  // 005B3062 push 0x5E498E4E
    Push(c, c.eax);  // 005B3067 push eax
    CallAt(c, R32(0x9221A4u), 0x005B306E);  // 005B3068 call [0x009221A4]
    Push(c, 0x0u);  // 005B306E push 0x00
    CallAt(c, 0x0011E540, 0x005B3075);  // 005B3070 call 0x0011E540
    c.eax = R32(0x921E54u);  // 005B3075 mov eax, [0x00921E54]
    c.esp = c.esp + 0xCu;  // 005B307A add esp, 0x0C
    if (c.eax != 0) {  // 005B307F jz 0x005B3086
        c.eax = c.eax + 0x4u;  // 005B3081 add eax, 0x04
        goto loc_005B3088;  // 005B3084 jmp 0x005B3088
    }
    c.eax = 0u;  // 005B3086 xor eax, eax
loc_005B3088:
    c.eax = R32(c.eax);  // 005B3088 mov eax, [eax]
    Push(c, 0x5E498E4Fu);  // 005B308A push 0x5E498E4F
    Push(c, c.eax);  // 005B308F push eax
    CallAt(c, R32(0x9221A4u), 0x005B3096);  // 005B3090 call [0x009221A4]
    Push(c, 0x0u);  // 005B3096 push 0x00
    CallAt(c, 0x0011E540, 0x005B309D);  // 005B3098 call 0x0011E540
    c.eax = R32(0x921E54u);  // 005B309D mov eax, [0x00921E54]
    c.esp = c.esp + 0xCu;  // 005B30A2 add esp, 0x0C
    if (c.eax != 0) {  // 005B30A7 jz 0x005B30AE
        c.eax = c.eax + 0x4u;  // 005B30A9 add eax, 0x04
        goto loc_005B30B0;  // 005B30AC jmp 0x005B30B0
    }
    c.eax = 0u;  // 005B30AE xor eax, eax
loc_005B30B0:
    c.eax = R32(c.eax);  // 005B30B0 mov eax, [eax]
    Push(c, 0x5E498E4Cu);  // 005B30B2 push 0x5E498E4C
    Push(c, c.eax);  // 005B30B7 push eax
    CallAt(c, R32(0x9221A4u), 0x005B30BE);  // 005B30B8 call [0x009221A4]
    Push(c, 0x0u);  // 005B30BE push 0x00
    CallAt(c, 0x0011E540, 0x005B30C5);  // 005B30C0 call 0x0011E540
    c.eax = R32(0x921E54u);  // 005B30C5 mov eax, [0x00921E54]
    c.esp = c.esp + 0xCu;  // 005B30CA add esp, 0x0C
    if (c.eax != 0) {  // 005B30CF jz 0x005B30D6
        c.eax = c.eax + 0x4u;  // 005B30D1 add eax, 0x04
        goto loc_005B30D8;  // 005B30D4 jmp 0x005B30D8
    }
    c.eax = 0u;  // 005B30D6 xor eax, eax
loc_005B30D8:
    c.eax = R32(c.eax);  // 005B30D8 mov eax, [eax]
    Push(c, 0x5E498E4Du);  // 005B30DA push 0x5E498E4D
    Push(c, c.eax);  // 005B30DF push eax
    CallAt(c, R32(0x9221A4u), 0x005B30E6);  // 005B30E0 call [0x009221A4]
    Push(c, 0x0u);  // 005B30E6 push 0x00
    CallAt(c, 0x0011E540, 0x005B30ED);  // 005B30E8 call 0x0011E540
    c.eax = R32(0x921E54u);  // 005B30ED mov eax, [0x00921E54]
    c.esp = c.esp + 0xCu;  // 005B30F2 add esp, 0x0C
    if (c.eax != 0) {  // 005B30F7 jz 0x005B30FE
        c.eax = c.eax + 0x4u;  // 005B30F9 add eax, 0x04
        goto loc_005B3100;  // 005B30FC jmp 0x005B3100
    }
    c.eax = 0u;  // 005B30FE xor eax, eax
loc_005B3100:
    c.eax = R32(c.eax);  // 005B3100 mov eax, [eax]
    Push(c, 0x5E498E4Au);  // 005B3102 push 0x5E498E4A
    Push(c, c.eax);  // 005B3107 push eax
    CallAt(c, R32(0x9221A4u), 0x005B310E);  // 005B3108 call [0x009221A4]
    c.eax = R32(0x921E54u);  // 005B310E mov eax, [0x00921E54]
    c.esp = c.esp + 0x8u;  // 005B3113 add esp, 0x08
    if (c.eax != 0) {  // 005B3118 jz 0x005B311F
        c.ecx = c.eax + 0x4u;  // 005B311A lea ecx, [eax+0x04]
        goto loc_005B3121;  // 005B311D jmp 0x005B3121
    }
    c.ecx = 0u;  // 005B311F xor ecx, ecx
loc_005B3121:
    Push(c, c.ecx);  // 005B3121 push ecx
    c.ecx = R32(c.ecx);  // 005B3122 mov ecx, [ecx]
    c.eax = c.esp;  // 005B3124 mov eax, esp
    Push(c, 0x5B0B40u);  // 005B3126 push 0x5B0B40
    Push(c, 0x0u);  // 005B312B push 0x00
    Push(c, 0x0u);  // 005B312D push 0x00
    Push(c, 0x0u);  // 005B312F push 0x00
    Push(c, 0x0u);  // 005B3131 push 0x00
    W32(c.eax, c.ecx);  // 005B3133 mov [eax], ecx
    CallAt(c, 0x0011A910, 0x005B313A);  // 005B3135 call 0x0011A910
    c.eax = R32(0x921E54u);  // 005B313A mov eax, [0x00921E54]
    c.esp = c.esp + 0x18u;  // 005B313F add esp, 0x18
    if (c.eax != 0) {  // 005B3144 jz 0x005B314B
        c.eax = c.eax + 0x4u;  // 005B3146 add eax, 0x04
        goto loc_005B314D;  // 005B3149 jmp 0x005B314D
    }
    c.eax = 0u;  // 005B314B xor eax, eax
loc_005B314D:
    c.edx = R32(c.eax);  // 005B314D mov edx, [eax]
    c.ecx = 0x9C977C12u;  // 005B314F mov ecx, 0x9C977C12
    Push(c, c.ecx);  // 005B3154 push ecx
    Push(c, c.ecx);  // 005B3155 push ecx
    c.ecx = c.esp;  // 005B3156 mov ecx, esp
    W32(c.ecx, c.edx);  // 005B3158 mov [ecx], edx
    CallAt(c, 0x0011E570, 0x005B315F);  // 005B315A call 0x0011E570
    c.esp = c.esp + 0x8u;  // 005B315F add esp, 0x08
loc_005B3162:
    c.eax = 0u;  // 005B3162 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ebx) < int32_t(0x8u)) ? 1u : 0u);  // 005B3167 setl al
    if (c.eax == 0) goto loc_005B339C;  // 005B316C jz 0x005B339C
    c.eax = R32(0x921E54u);  // 005B3172 mov eax, [0x00921E54]
    if (c.eax != 0) {  // 005B3179 jz 0x005B3180
        c.eax = c.eax + 0x4u;  // 005B317B add eax, 0x04
        goto loc_005B3182;  // 005B317E jmp 0x005B3182
    }
    c.eax = 0u;  // 005B3180 xor eax, eax
loc_005B3182:
    c.eax = R32(c.eax);  // 005B3182 mov eax, [eax]
    Push(c, 0x5E498E4Eu);  // 005B3184 push 0x5E498E4E
    Push(c, c.eax);  // 005B3189 push eax
    CallAt(c, R32(0x9221A4u), 0x005B3190);  // 005B318A call [0x009221A4]
    Push(c, 0x0u);  // 005B3190 push 0x00
    CallAt(c, 0x0011E540, 0x005B3197);  // 005B3192 call 0x0011E540
    c.eax = R32(0x921E54u);  // 005B3197 mov eax, [0x00921E54]
    c.esp = c.esp + 0xCu;  // 005B319C add esp, 0x0C
    if (c.eax != 0) {  // 005B31A1 jz 0x005B31A8
        c.eax = c.eax + 0x4u;  // 005B31A3 add eax, 0x04
        goto loc_005B31AA;  // 005B31A6 jmp 0x005B31AA
    }
    c.eax = 0u;  // 005B31A8 xor eax, eax
loc_005B31AA:
    c.eax = R32(c.eax);  // 005B31AA mov eax, [eax]
    Push(c, 0x5E498E4Fu);  // 005B31AC push 0x5E498E4F
    Push(c, c.eax);  // 005B31B1 push eax
    CallAt(c, R32(0x9221A4u), 0x005B31B8);  // 005B31B2 call [0x009221A4]
    Push(c, 0x0u);  // 005B31B8 push 0x00
    CallAt(c, 0x0011E540, 0x005B31BF);  // 005B31BA call 0x0011E540
    c.eax = R32(0x921E54u);  // 005B31BF mov eax, [0x00921E54]
    c.esp = c.esp + 0xCu;  // 005B31C4 add esp, 0x0C
    if (c.eax != 0) {  // 005B31C9 jz 0x005B31D0
        c.eax = c.eax + 0x4u;  // 005B31CB add eax, 0x04
        goto loc_005B31D2;  // 005B31CE jmp 0x005B31D2
    }
    c.eax = 0u;  // 005B31D0 xor eax, eax
loc_005B31D2:
    c.eax = R32(c.eax);  // 005B31D2 mov eax, [eax]
    Push(c, 0x5E498E4Cu);  // 005B31D4 push 0x5E498E4C
    Push(c, c.eax);  // 005B31D9 push eax
    CallAt(c, R32(0x9221A4u), 0x005B31E0);  // 005B31DA call [0x009221A4]
    Push(c, 0x0u);  // 005B31E0 push 0x00
    CallAt(c, 0x0011E540, 0x005B31E7);  // 005B31E2 call 0x0011E540
    c.eax = R32(0x921E54u);  // 005B31E7 mov eax, [0x00921E54]
    c.esp = c.esp + 0xCu;  // 005B31EC add esp, 0x0C
    if (c.eax != 0) {  // 005B31F1 jz 0x005B31F8
        c.eax = c.eax + 0x4u;  // 005B31F3 add eax, 0x04
        goto loc_005B31FA;  // 005B31F6 jmp 0x005B31FA
    }
    c.eax = 0u;  // 005B31F8 xor eax, eax
loc_005B31FA:
    c.eax = R32(c.eax);  // 005B31FA mov eax, [eax]
    Push(c, 0x5E498E4Du);  // 005B31FC push 0x5E498E4D
    Push(c, c.eax);  // 005B3201 push eax
    CallAt(c, R32(0x9221A4u), 0x005B3208);  // 005B3202 call [0x009221A4]
    Push(c, 0x0u);  // 005B3208 push 0x00
    CallAt(c, 0x0011E540, 0x005B320F);  // 005B320A call 0x0011E540
    c.eax = R32(0x921E54u);  // 005B320F mov eax, [0x00921E54]
    c.esp = c.esp + 0xCu;  // 005B3214 add esp, 0x0C
    if (c.eax != 0) {  // 005B3219 jz 0x005B3220
        c.eax = c.eax + 0x4u;  // 005B321B add eax, 0x04
        goto loc_005B3222;  // 005B321E jmp 0x005B3222
    }
    c.eax = 0u;  // 005B3220 xor eax, eax
loc_005B3222:
    c.eax = R32(c.eax);  // 005B3222 mov eax, [eax]
    Push(c, 0x5E498E4Au);  // 005B3224 push 0x5E498E4A
    Push(c, c.eax);  // 005B3229 push eax
    CallAt(c, R32(0x9221A4u), 0x005B3230);  // 005B322A call [0x009221A4]
    Push(c, 0x0u);  // 005B3230 push 0x00
    CallAt(c, 0x0011E540, 0x005B3237);  // 005B3232 call 0x0011E540
    c.eax = R32(0x921E54u);  // 005B3237 mov eax, [0x00921E54]
    c.esp = c.esp + 0xCu;  // 005B323C add esp, 0x0C
    if (c.eax != 0) {  // 005B3241 jz 0x005B3248
        c.eax = c.eax + 0x4u;  // 005B3243 add eax, 0x04
        goto loc_005B324A;  // 005B3246 jmp 0x005B324A
    }
    c.eax = 0u;  // 005B3248 xor eax, eax
loc_005B324A:
    c.eax = R32(c.eax);  // 005B324A mov eax, [eax]
    Push(c, 0x5E498E4Bu);  // 005B324C push 0x5E498E4B
    Push(c, c.eax);  // 005B3251 push eax
    CallAt(c, R32(0x9221A4u), 0x005B3258);  // 005B3252 call [0x009221A4]
    Push(c, 0x0u);  // 005B3258 push 0x00
    CallAt(c, 0x0011E540, 0x005B325F);  // 005B325A call 0x0011E540
    c.eax = R32(0x921E54u);  // 005B325F mov eax, [0x00921E54]
    c.esp = c.esp + 0xCu;  // 005B3264 add esp, 0x0C
    if (c.eax != 0) {  // 005B3269 jz 0x005B3270
        c.eax = c.eax + 0x4u;  // 005B326B add eax, 0x04
        goto loc_005B3272;  // 005B326E jmp 0x005B3272
    }
    c.eax = 0u;  // 005B3270 xor eax, eax
loc_005B3272:
    c.eax = R32(c.eax);  // 005B3272 mov eax, [eax]
    Push(c, 0x5E498E48u);  // 005B3274 push 0x5E498E48
    Push(c, c.eax);  // 005B3279 push eax
    CallAt(c, R32(0x9221A4u), 0x005B3280);  // 005B327A call [0x009221A4]
    Push(c, 0x0u);  // 005B3280 push 0x00
    CallAt(c, 0x0011E540, 0x005B3287);  // 005B3282 call 0x0011E540
    c.eax = R32(0x921E54u);  // 005B3287 mov eax, [0x00921E54]
    c.esp = c.esp + 0xCu;  // 005B328C add esp, 0x0C
    if (c.eax != 0) {  // 005B3291 jz 0x005B3298
        c.eax = c.eax + 0x4u;  // 005B3293 add eax, 0x04
        goto loc_005B329A;  // 005B3296 jmp 0x005B329A
    }
    c.eax = 0u;  // 005B3298 xor eax, eax
loc_005B329A:
    c.eax = R32(c.eax);  // 005B329A mov eax, [eax]
    Push(c, 0x5E498E49u);  // 005B329C push 0x5E498E49
    Push(c, c.eax);  // 005B32A1 push eax
    CallAt(c, R32(0x9221A4u), 0x005B32A8);  // 005B32A2 call [0x009221A4]
    Push(c, 0x0u);  // 005B32A8 push 0x00
    CallAt(c, 0x0011E540, 0x005B32AF);  // 005B32AA call 0x0011E540
    c.eax = R32(0x921E54u);  // 005B32AF mov eax, [0x00921E54]
    c.esp = c.esp + 0xCu;  // 005B32B4 add esp, 0x0C
    if (c.eax != 0) {  // 005B32B9 jz 0x005B32C0
        c.eax = c.eax + 0x4u;  // 005B32BB add eax, 0x04
        goto loc_005B32C2;  // 005B32BE jmp 0x005B32C2
    }
    c.eax = 0u;  // 005B32C0 xor eax, eax
loc_005B32C2:
    c.eax = R32(c.eax);  // 005B32C2 mov eax, [eax]
    Push(c, 0x5E498E46u);  // 005B32C4 push 0x5E498E46
    Push(c, c.eax);  // 005B32C9 push eax
    CallAt(c, R32(0x9221A4u), 0x005B32D0);  // 005B32CA call [0x009221A4]
    Push(c, 0x0u);  // 005B32D0 push 0x00
    CallAt(c, 0x0011E540, 0x005B32D7);  // 005B32D2 call 0x0011E540
    c.eax = R32(0x921E54u);  // 005B32D7 mov eax, [0x00921E54]
    c.esp = c.esp + 0xCu;  // 005B32DC add esp, 0x0C
    if (c.eax != 0) {  // 005B32E1 jz 0x005B32E8
        c.eax = c.eax + 0x4u;  // 005B32E3 add eax, 0x04
        goto loc_005B32EA;  // 005B32E6 jmp 0x005B32EA
    }
    c.eax = 0u;  // 005B32E8 xor eax, eax
loc_005B32EA:
    c.eax = R32(c.eax);  // 005B32EA mov eax, [eax]
    Push(c, 0x5E498E47u);  // 005B32EC push 0x5E498E47
    Push(c, c.eax);  // 005B32F1 push eax
    CallAt(c, R32(0x9221A4u), 0x005B32F8);  // 005B32F2 call [0x009221A4]
    Push(c, 0x0u);  // 005B32F8 push 0x00
    CallAt(c, 0x0011E540, 0x005B32FF);  // 005B32FA call 0x0011E540
    c.eax = R32(0x921E54u);  // 005B32FF mov eax, [0x00921E54]
    c.esp = c.esp + 0xCu;  // 005B3304 add esp, 0x0C
    if (c.eax != 0) {  // 005B3309 jz 0x005B3310
        c.eax = c.eax + 0x4u;  // 005B330B add eax, 0x04
        goto loc_005B3312;  // 005B330E jmp 0x005B3312
    }
    c.eax = 0u;  // 005B3310 xor eax, eax
loc_005B3312:
    c.eax = R32(c.eax);  // 005B3312 mov eax, [eax]
    Push(c, 0xC931C9DBu);  // 005B3314 push 0xC931C9DB
    Push(c, c.eax);  // 005B3319 push eax
    CallAt(c, R32(0x9221A4u), 0x005B3320);  // 005B331A call [0x009221A4]
    Push(c, 0x0u);  // 005B3320 push 0x00
    CallAt(c, 0x0011E540, 0x005B3327);  // 005B3322 call 0x0011E540
    c.eax = R32(0x921E54u);  // 005B3327 mov eax, [0x00921E54]
    c.esp = c.esp + 0xCu;  // 005B332C add esp, 0x0C
    if (c.eax != 0) {  // 005B3331 jz 0x005B3338
        c.eax = c.eax + 0x4u;  // 005B3333 add eax, 0x04
        goto loc_005B333A;  // 005B3336 jmp 0x005B333A
    }
    c.eax = 0u;  // 005B3338 xor eax, eax
loc_005B333A:
    c.eax = R32(c.eax);  // 005B333A mov eax, [eax]
    Push(c, 0xC931C9DAu);  // 005B333C push 0xC931C9DA
    Push(c, c.eax);  // 005B3341 push eax
    CallAt(c, R32(0x9221A4u), 0x005B3348);  // 005B3342 call [0x009221A4]
    c.eax = R32(0x921E54u);  // 005B3348 mov eax, [0x00921E54]
    c.esp = c.esp + 0x8u;  // 005B334D add esp, 0x08
    if (c.eax != 0) {  // 005B3352 jz 0x005B3359
        c.ecx = c.eax + 0x4u;  // 005B3354 lea ecx, [eax+0x04]
        goto loc_005B335B;  // 005B3357 jmp 0x005B335B
    }
    c.ecx = 0u;  // 005B3359 xor ecx, ecx
loc_005B335B:
    Push(c, c.ecx);  // 005B335B push ecx
    c.ecx = R32(c.ecx);  // 005B335C mov ecx, [ecx]
    c.eax = c.esp;  // 005B335E mov eax, esp
    Push(c, 0x5B2CA0u);  // 005B3360 push 0x5B2CA0
    Push(c, 0x0u);  // 005B3365 push 0x00
    Push(c, 0x0u);  // 005B3367 push 0x00
    Push(c, 0x0u);  // 005B3369 push 0x00
    Push(c, 0x0u);  // 005B336B push 0x00
    W32(c.eax, c.ecx);  // 005B336D mov [eax], ecx
    CallAt(c, 0x0011A910, 0x005B3374);  // 005B336F call 0x0011A910
    c.eax = R32(0x921E54u);  // 005B3374 mov eax, [0x00921E54]
    c.esp = c.esp + 0x18u;  // 005B3379 add esp, 0x18
    if (c.eax != 0) {  // 005B337E jz 0x005B3385
        c.eax = c.eax + 0x4u;  // 005B3380 add eax, 0x04
        goto loc_005B3387;  // 005B3383 jmp 0x005B3387
    }
    c.eax = 0u;  // 005B3385 xor eax, eax
loc_005B3387:
    c.edx = R32(c.eax);  // 005B3387 mov edx, [eax]
    c.ecx = 0x98977C12u;  // 005B3389 mov ecx, 0x98977C12
    Push(c, c.ecx);  // 005B338E push ecx
    Push(c, c.ecx);  // 005B338F push ecx
    c.ecx = c.esp;  // 005B3390 mov ecx, esp
    W32(c.ecx, c.edx);  // 005B3392 mov [ecx], edx
    CallAt(c, 0x0011E570, 0x005B3399);  // 005B3394 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 005B3399 add esp, 0x08
loc_005B339C:
    c.esi = Pop(c);  // 005B339C pop esi
    c.ebx = Pop(c);  // 005B339D pop ebx
    return Ret(c);  // 005B339E ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00575AE0) { decomp::BroLvl_libeator_QueueNotify_GetEntArray_bt_move_0(ctx); }
DECOMP_FUNC(0057B1B0) { decomp::BroLvl_liberator_PlaneExplode(ctx); }
DECOMP_FUNC(005A99D0) { decomp::BroLvl_libeator_QueueNotify_SetEntFlag400_cl_disable_ads(ctx); }
DECOMP_FUNC(005B2CD0) { decomp::BroLvl_libeator_StartThreadFunctor1_WaitTill(ctx); }
