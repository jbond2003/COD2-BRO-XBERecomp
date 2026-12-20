// script / TUNISIA mission section, agent 1 round 75: tunisia level script functions (one per code shape; the functions of
// the same shape elsewhere are generated from these), drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes, SEH frames
// and return addresses as the game.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// BroLvl_tunisia_RunOn_4B84F0 (004B84F0): calls Mission_Call128430_Undef; the script interface's 0x922214, 0x922210, 0x922B20, 0x922280
void BroLvl_tunisia_RunOn_4B84F0(X86Context& c) {
    c.esp = c.esp - 0x24u;  // 004B84F0 sub esp, 0x24
    Push(c, c.esi);  // 004B84F3 push esi
    c.esi = R32(c.esp + 0x2Cu);  // 004B84F4 mov esi, [esp+0x2C]
    Push(c, c.esi);  // 004B84F8 push esi
    CallAt(c, R32(0x922214u), 0x004B84FF);  // 004B84F9 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004B84FF add esp, 0x04
    if (c.eax == 0) goto loc_004B85D3;  // 004B8504 jz 0x004B85D3
    Push(c, c.esi);  // 004B850A push esi
    CallAt(c, R32(0x922210u), 0x004B8511);  // 004B850B call [0x00922210]
    c.esp = c.esp + 0x4u;  // 004B8511 add esp, 0x04
    if (c.eax == 0) goto loc_004B85D3;  // 004B8516 jz 0x004B85D3
    c.eax = c.esp + 0x1Cu;  // 004B851C lea eax, [esp+0x1C]
    Push(c, c.esi);  // 004B8520 push esi
    Push(c, c.eax);  // 004B8521 push eax
    CallAt(c, R32(0x922B20u), 0x004B8528);  // 004B8522 call [0x00922B20]
    c.ecx = R32(c.eax);  // 004B8528 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 004B852A mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 004B852D mov eax, [eax+0x08]
    W32(c.esp + 0x18u, c.ecx);  // 004B8530 mov [esp+0x18], ecx
    LoadSS(c, 2, R32(c.esp + 0x18u));  // 004B8534 movss xmm2, dword ptr [esp+0x18]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esp + 0x38u);  // 004B853A subss xmm2, [esp+0x38]
    W32(c.esp + 0x1Cu, c.edx);  // 004B8540 mov [esp+0x1C], edx
    LoadSS(c, 1, R32(c.esp + 0x1Cu));  // 004B8544 movss xmm1, dword ptr [esp+0x1C]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x3Cu);  // 004B854A subss xmm1, [esp+0x3C]
    W32(c.esp + 0x20u, c.eax);  // 004B8550 mov [esp+0x20], eax
    LoadSS(c, 0, R32(c.esp + 0x20u));  // 004B8554 movss xmm0, dword ptr [esp+0x20]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x40u);  // 004B855A subss xmm0, [esp+0x40]
    c.ecx = c.esp + 0xCu;  // 004B8560 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 004B8564 push ecx
    c.edx = c.esp + 0x1Cu;  // 004B8565 lea edx, [esp+0x1C]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 004B8569 movss [esp+0x18], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 004B856F movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.edx);  // 004B8577 push edx
    W32(c.esp + 0x14u, c.xmm[2].u[0]);  // 004B8578 movss [esp+0x14], xmm2
    W32(c.esp + 0x18u, c.xmm[1].u[0]);  // 004B857E movss [esp+0x18], xmm1
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 004B8584 movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 004B858A movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 004B8590 movss [esp+0x28], xmm0
    CallAt(c, R32(0x922280u), 0x004B859C);  // 004B8596 call [0x00922280]
    LoadSS(c, 0, R32(0x7F6180u));  // 004B859C movss xmm0, dword ptr [0x007F6180]
    c.esp = c.esp + 0xCu;  // 004B85A4 add esp, 0x0C
    c.eax = c.esp;  // 004B85A7 mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 004B85A9 movss [eax], xmm0
    c.ecx = R32(c.esp + 0x8u);  // 004B85AD mov ecx, [esp+0x08]
    c.edx = R32(c.esp + 0xCu);  // 004B85B1 mov edx, [esp+0x0C]
    c.esp = c.esp - 0xCu;  // 004B85B5 sub esp, 0x0C
    c.eax = c.esp;  // 004B85B8 mov eax, esp
    W32(c.eax, c.ecx);  // 004B85BA mov [eax], ecx
    c.ecx = R32(c.esp + 0x1Cu);  // 004B85BC mov ecx, [esp+0x1C]
    W32(c.eax + 0x4u, c.edx);  // 004B85C0 mov [eax+0x04], edx
    Push(c, c.ecx);  // 004B85C3 push ecx
    W32(c.eax + 0x8u, c.ecx);  // 004B85C4 mov [eax+0x08], ecx
    c.eax = c.esp;  // 004B85C7 mov eax, esp
    W32(c.eax, c.esi);  // 004B85C9 mov [eax], esi
    CallAt(c, 0x00132B40, 0x004B85D0);  // 004B85CB call 0x00132B40
    c.esp = c.esp + 0x14u;  // 004B85D0 add esp, 0x14
loc_004B85D3:
    c.esi = Pop(c);  // 004B85D3 pop esi
    c.esp = c.esp + 0x24u;  // 004B85D4 add esp, 0x24
    return Ret(c);  // 004B85D7 ret
}

// BroLvl_tunisia_WaitTill_4BB960 (004BB960): calls Scr_WaitTill; the script interface's 0x922188, 0x922214, 0x922210, 0x922B20, 0x922B90, 0x922558
void BroLvl_tunisia_WaitTill_4BB960(X86Context& c) {
    c.esp = c.esp - 0x18u;  // 004BB960 sub esp, 0x18
    Push(c, c.esi);  // 004BB963 push esi
    c.esi = R32(c.esp + 0x24u);  // 004BB964 mov esi, [esp+0x24]
    Push(c, 0x6730AE8u);  // 004BB968 push 0x6730AE8
    Push(c, c.esi);  // 004BB96D push esi
    CallAt(c, R32(0x922188u), 0x004BB974);  // 004BB96E call [0x00922188]
    c.esp = c.esp + 0x8u;  // 004BB974 add esp, 0x08
    c.eax = 0xCE270885u;  // 004BB977 mov eax, 0xCE270885
    Push(c, c.eax);  // 004BB97C push eax
    Push(c, c.ecx);  // 004BB97D push ecx
    c.ecx = R32(c.esp + 0x28u);  // 004BB97E mov ecx, [esp+0x28]
    c.eax = c.esp;  // 004BB982 mov eax, esp
    W32(c.eax, c.ecx);  // 004BB984 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x004BB98B);  // 004BB986 call 0x0011E570
    Push(c, c.esi);  // 004BB98B push esi
    CallAt(c, R32(0x922214u), 0x004BB992);  // 004BB98C call [0x00922214]
    c.esp = c.esp + 0xCu;  // 004BB992 add esp, 0x0C
    if (c.eax == 0) goto loc_004BB9ED;  // 004BB997 jz 0x004BB9ED
    Push(c, c.esi);  // 004BB999 push esi
    CallAt(c, R32(0x922210u), 0x004BB9A0);  // 004BB99A call [0x00922210]
    c.esp = c.esp + 0x4u;  // 004BB9A0 add esp, 0x04
    if (c.eax == 0) goto loc_004BB9ED;  // 004BB9A5 jz 0x004BB9ED
    c.edx = c.esp + 0x10u;  // 004BB9A7 lea edx, [esp+0x10]
    Push(c, c.esi);  // 004BB9AB push esi
    Push(c, c.edx);  // 004BB9AC push edx
    CallAt(c, R32(0x922B20u), 0x004BB9B3);  // 004BB9AD call [0x00922B20]
    c.ecx = R32(c.eax);  // 004BB9B3 mov ecx, [eax]
    W32(c.esp + 0xCu, c.ecx);  // 004BB9B5 mov [esp+0x0C], ecx
    c.edx = R32(c.eax + 0x4u);  // 004BB9B9 mov edx, [eax+0x04]
    W32(c.esp + 0x10u, c.edx);  // 004BB9BC mov [esp+0x10], edx
    c.eax = R32(c.eax + 0x8u);  // 004BB9C0 mov eax, [eax+0x08]
    Push(c, c.esi);  // 004BB9C3 push esi
    W32(c.esp + 0x18u, c.eax);  // 004BB9C4 mov [esp+0x18], eax
    CallAt(c, R32(0x922B90u), 0x004BB9CE);  // 004BB9C8 call [0x00922B90]
    c.esp = c.esp + 0xCu;  // 004BB9CE add esp, 0x0C
    c.ecx = c.esp + 0x4u;  // 004BB9D1 lea ecx, [esp+0x04]
    Push(c, c.ecx);  // 004BB9D5 push ecx
    c.eax = c.eax + 0x32u;  // 004BB9D6 add eax, 0x32
    Push(c, c.ecx);  // 004BB9D9 push ecx
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 004BB9DA cvtsi2ss xmm0, eax
    W32(c.esp, c.xmm[0].u[0]);  // 004BB9DE movss [esp], xmm0
    Push(c, c.esi);  // 004BB9E3 push esi
    CallAt(c, R32(0x922558u), 0x004BB9EA);  // 004BB9E4 call [0x00922558]
    c.esp = c.esp + 0xCu;  // 004BB9EA add esp, 0x0C
loc_004BB9ED:
    c.esi = Pop(c);  // 004BB9ED pop esi
    c.esp = c.esp + 0x18u;  // 004BB9EE add esp, 0x18
    return Ret(c);  // 004BB9F1 ret
}

// BroLvl_tunisia_WaitTillLoop_4BE480 (004BE480): calls Scr_WaitTill, Scr_StartThread_ent_ent_PROLOGUE; the script interface's 0x922188; a loop; no return of its own (runs on or jumps on)
void BroLvl_tunisia_WaitTillLoop_4BE480(X86Context& c) {
    Push(c, c.esi);  // 004BE480 push esi
    c.esi = R32(c.esp + 0xCu);  // 004BE481 mov esi, [esp+0x0C]
    Push(c, c.edi);  // 004BE485 push edi
    Push(c, 0x6730AE8u);  // 004BE486 push 0x6730AE8
    Push(c, c.esi);  // 004BE48B push esi
    CallAt(c, R32(0x922188u), 0x004BE492);  // 004BE48C call [0x00922188]
    c.esp = c.esp + 0x8u;  // 004BE492 add esp, 0x08
    c.edi = 0xED15DCC0u;  // 004BE495 mov edi, 0xED15DCC0
    c.ebx = c.ebx;  // 004BE49A lea ebx, [ebx]
loc_004BE4A0:
    Push(c, c.edi);  // 004BE4A0 push edi
    Push(c, c.ecx);  // 004BE4A1 push ecx
    c.eax = c.esp;  // 004BE4A2 mov eax, esp
    W32(c.eax, c.esi);  // 004BE4A4 mov [eax], esi
    CallAt(c, 0x0011E570, 0x004BE4AB);  // 004BE4A6 call 0x0011E570
    c.eax = R32(0x921D6Cu);  // 004BE4AB mov eax, [0x00921D6C]
    c.esp = c.esp + 0x8u;  // 004BE4B0 add esp, 0x08
    if (c.eax != 0) {  // 004BE4B5 jz 0x004BE4BC
        c.ecx = c.eax + 0x4u;  // 004BE4B7 lea ecx, [eax+0x04]
        goto loc_004BE4BE;  // 004BE4BA jmp 0x004BE4BE
    }
    c.ecx = 0u;  // 004BE4BC xor ecx, ecx
loc_004BE4BE:
    c.eax = c.esp + 0x10u;  // 004BE4BE lea eax, [esp+0x10]
    Push(c, c.eax);  // 004BE4C2 push eax
    Push(c, c.ecx);  // 004BE4C3 push ecx
    c.ecx = R32(c.ecx);  // 004BE4C4 mov ecx, [ecx]
    c.eax = c.esp;  // 004BE4C6 mov eax, esp
    Push(c, 0x4B5C60u);  // 004BE4C8 push 0x4B5C60
    Push(c, 0x0u);  // 004BE4CD push 0x00
    Push(c, 0x0u);  // 004BE4CF push 0x00
    Push(c, 0x0u);  // 004BE4D1 push 0x00
    Push(c, 0x0u);  // 004BE4D3 push 0x00
    W32(c.eax, c.ecx);  // 004BE4D5 mov [eax], ecx
    CallAt(c, 0x0045A6D0, 0x004BE4DC);  // 004BE4D7 call 0x0045A6D0
    c.eax = R32(0x921D6Cu);  // 004BE4DC mov eax, [0x00921D6C]
    c.esp = c.esp + 0x1Cu;  // 004BE4E1 add esp, 0x1C
    if (c.eax != 0) {  // 004BE4E6 jz 0x004BE4ED
        c.ecx = c.eax + 0x4u;  // 004BE4E8 lea ecx, [eax+0x04]
        goto loc_004BE4EF;  // 004BE4EB jmp 0x004BE4EF
    }
    c.ecx = 0u;  // 004BE4ED xor ecx, ecx
loc_004BE4EF:
    c.edx = c.esp + 0x10u;  // 004BE4EF lea edx, [esp+0x10]
    Push(c, c.edx);  // 004BE4F3 push edx
    Push(c, c.ecx);  // 004BE4F4 push ecx
    c.ecx = R32(c.ecx);  // 004BE4F5 mov ecx, [ecx]
    c.eax = c.esp;  // 004BE4F7 mov eax, esp
    Push(c, 0x4B5DE0u);  // 004BE4F9 push 0x4B5DE0
    Push(c, 0x0u);  // 004BE4FE push 0x00
    Push(c, 0x0u);  // 004BE500 push 0x00
    Push(c, 0x0u);  // 004BE502 push 0x00
    Push(c, 0x0u);  // 004BE504 push 0x00
    W32(c.eax, c.ecx);  // 004BE506 mov [eax], ecx
    CallAt(c, 0x0045A6D0, 0x004BE50D);  // 004BE508 call 0x0045A6D0
    c.esp = c.esp + 0x1Cu;  // 004BE50D add esp, 0x1C
    goto loc_004BE4A0;  // 004BE510 jmp 0x004BE4A0
}

// BroLvl_tunisia_WaitTillLoop_4BF850 (004BF850): calls Scr_WaitTill, DynArray_Resize, Scr_Free; the script interface's 0x922880; a loop; an SEH frame
void BroLvl_tunisia_WaitTillLoop_4BF850(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 004BF850 push 0xFFFFFFFF
    Push(c, 0x343ED8u);  // 004BF852 push 0x343ED8
    c.eax = R32(c.fs_base);  // 004BF857 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004BF85D push eax
    W32(c.fs_base, c.esp);  // 004BF85E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 004BF865 push ecx
    Push(c, c.ebx);  // 004BF866 push ebx
    Push(c, c.esi);  // 004BF867 push esi
    Push(c, c.edi);  // 004BF868 push edi
    c.eax = 0xE2A210CFu;  // 004BF869 mov eax, 0xE2A210CF
    Push(c, c.eax);  // 004BF86E push eax
    Push(c, c.ecx);  // 004BF86F push ecx
    c.ecx = R32(c.esp + 0x28u);  // 004BF870 mov ecx, [esp+0x28]
    c.eax = c.esp;  // 004BF874 mov eax, esp
    W32(c.esp + 0x20u, 0x0u);  // 004BF876 mov dword ptr [esp+0x20], 0x00
    W32(c.esp + 0x14u, c.esp);  // 004BF87E mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 004BF882 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x004BF889);  // 004BF884 call 0x0011E570
    c.edi = R32(c.esp + 0x34u);  // 004BF889 mov edi, [esp+0x34]
    c.ebx = R32(c.esp + 0x2Cu);  // 004BF88D mov ebx, [esp+0x2C]
    c.eax = 0u;  // 004BF891 xor eax, eax
    c.esp = c.esp + 0x8u;  // 004BF893 add esp, 0x08
    c.esi = 0u;  // 004BF896 xor esi, esi
    SetLow8(c.eax, (int32_t(c.edi) > 0) ? 1u : 0u);  // 004BF89A setnle al
    if (c.eax == 0) goto loc_004BF8D7;  // 004BF89F jz 0x004BF8D7
loc_004BF8A1:
    if (c.esi >= c.edi) {  // 004BF8A3 jb 0x004BF8BE
        c.eax = c.esi + 0x1u;  // 004BF8A5 lea eax, [esi+0x01]
        c.edx = c.eax + 0x3u;  // 004BF8A8 lea edx, [eax+0x03]
        Push(c, c.edx);  // 004BF8AB push edx
        Push(c, c.eax);  // 004BF8AC push eax
        c.ecx = c.esp + 0x2Cu;  // 004BF8AD lea ecx, [esp+0x2C]
        CallAt(c, 0x00015A90, 0x004BF8B6);  // 004BF8B1 call 0x00015A90
        c.ebx = R32(c.esp + 0x24u);  // 004BF8B6 mov ebx, [esp+0x24]
        c.edi = R32(c.esp + 0x2Cu);  // 004BF8BA mov edi, [esp+0x2C]
    }
    c.eax = R32(c.ebx + c.esi * 4);  // 004BF8BE mov eax, [ebx+esi*4]
    Push(c, c.eax);  // 004BF8C1 push eax
    CallAt(c, R32(0x922880u), 0x004BF8C8);  // 004BF8C2 call [0x00922880]
    c.esp = c.esp + 0x4u;  // 004BF8C8 add esp, 0x04
    c.esi = c.esi + 1u;  // 004BF8CB inc esi
    c.eax = 0u;  // 004BF8CC xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.edi)) ? 1u : 0u);  // 004BF8D0 setl al
    if (c.eax != 0) goto loc_004BF8A1;  // 004BF8D5 jnz 0x004BF8A1
loc_004BF8D7:
    ua = c.ebx;
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 004BF8D9 mov dword ptr [esp+0x18], 0xFFFFFFFF
    if (ua != 0) {  // 004BF8E1 jz 0x004BF8EC
        Push(c, c.ebx);  // 004BF8E3 push ebx
        CallAt(c, 0x002F5E10, 0x004BF8E9);  // 004BF8E4 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 004BF8E9 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x10u);  // 004BF8EC mov ecx, [esp+0x10]
    c.edi = Pop(c);  // 004BF8F0 pop edi
    c.esi = Pop(c);  // 004BF8F1 pop esi
    W32(c.fs_base, c.ecx);  // 004BF8F2 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004BF8F9 pop ebx
    c.esp = c.esp + 0x10u;  // 004BF8FA add esp, 0x10
    return Ret(c);  // 004BF8FD ret
}

// BroLvl_tunisia_Event2PanzerschreckGuys_2_WaitLoop_4C13BD (004C13BD): a piece of BroLvl_tunisia_Event2PanzerschreckGuys_2 (+0x22D); the texts done; calls Scr_Wait, BroLvl_tunisia_Event2DkramerNodes, ScriptString_FromText, ScriptString_Release; the script interface's 0x922210, 0x922B20, 0x9222CC, 0x922214, 0x9222BC, 0x9221A4; a loop
void BroLvl_tunisia_Event2PanzerschreckGuys_2_WaitLoop_4C13BD(X86Context& c) {
    uint32_t ua = 0;
    c.ecx = c.ecx;  // 004C13BD lea ecx, [ecx]
loc_004C13C0:
    Push(c, c.esi);  // 004C13C0 push esi
    CallAt(c, R32(0x922210u), 0x004C13C7);  // 004C13C1 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 004C13C7 add esp, 0x04
    if (c.eax != 0) {  // 004C13CC jz 0x004C1413
        c.edx = c.esp + 0x1Cu;  // 004C13CE lea edx, [esp+0x1C]
        Push(c, c.esi);  // 004C13D2 push esi
        Push(c, c.edx);  // 004C13D3 push edx
        CallAt(c, R32(0x922B20u), 0x004C13DA);  // 004C13D4 call [0x00922B20]
        c.ecx = R32(c.eax);  // 004C13DA mov ecx, [eax]
        W32(c.esp + 0x18u, c.ecx);  // 004C13DC mov [esp+0x18], ecx
        c.edx = R32(c.eax + 0x4u);  // 004C13E0 mov edx, [eax+0x04]
        c.ecx = c.esp + 0x18u;  // 004C13E3 lea ecx, [esp+0x18]
        W32(c.esp + 0x1Cu, c.edx);  // 004C13E7 mov [esp+0x1C], edx
        c.eax = R32(c.eax + 0x8u);  // 004C13EB mov eax, [eax+0x08]
        Push(c, c.ecx);  // 004C13EE push ecx
        Push(c, 0x3u);  // 004C13EF push 0x03
        W32(c.esp + 0x28u, c.eax);  // 004C13F1 mov [esp+0x28], eax
        CallAt(c, R32(0x9222CCu), 0x004C13FB);  // 004C13F5 call [0x009222CC]
        Push(c, 0x3D4CCCCDu);  // 004C13FB push 0x3D4CCCCD
        CallAt(c, 0x0011E4F0, 0x004C1405);  // 004C1400 call 0x0011E4F0
        Push(c, c.esi);  // 004C1405 push esi
        CallAt(c, R32(0x922214u), 0x004C140C);  // 004C1406 call [0x00922214]
        c.esp = c.esp + 0x18u;  // 004C140C add esp, 0x18
        if (c.eax != 0) goto loc_004C13C0;  // 004C1411 jnz 0x004C13C0
    }
    CallAt(c, 0x004B4AA0, 0x004C1418);  // 004C1413 call 0x004B4AA0
    Push(c, 0x83AE34u);  // 004C1418 push 0x83AE34
    c.ecx = c.esp + 0x10u;  // 004C141D lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x004C1426);  // 004C1421 call 0x0011EB50
    c.edx = c.esp + 0xCu;  // 004C1426 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 004C142A push edx
    Push(c, 0x3u);  // 004C142B push 0x03
    W32(c.esp + 0x38u, 0x3u);  // 004C142D mov dword ptr [esp+0x38], 0x03
    CallAt(c, R32(0x9222BCu), 0x004C143B);  // 004C1435 call [0x009222BC]
    c.esp = c.esp + 0x8u;  // 004C143B add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 004C143E lea ecx, [esp+0x0C]
    W32(c.esp + 0x30u, c.edi);  // 004C1442 mov [esp+0x30], edi
    CallAt(c, 0x0011D640, 0x004C144B);  // 004C1446 call 0x0011D640
    c.eax = R32(0x921D6Cu);  // 004C144B mov eax, [0x00921D6C]
    ua = c.eax;
    c.edi = Pop(c);  // 004C1452 pop edi
    c.esi = Pop(c);  // 004C1453 pop esi
    if (ua != 0) {  // 004C1454 jz 0x004C145B
        c.eax = c.eax + 0x4u;  // 004C1456 add eax, 0x04
        goto loc_004C145D;  // 004C1459 jmp 0x004C145D
    }
    c.eax = 0u;  // 004C145B xor eax, eax
loc_004C145D:
    c.eax = R32(c.eax);  // 004C145D mov eax, [eax]
    Push(c, 0x9718510Au);  // 004C145F push 0x9718510A
    Push(c, c.eax);  // 004C1464 push eax
    CallAt(c, R32(0x9221A4u), 0x004C146B);  // 004C1465 call [0x009221A4]
    c.ecx = R32(c.esp + 0x28u);  // 004C146B mov ecx, [esp+0x28]
    W32(c.fs_base, c.ecx);  // 004C146F mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x34u;  // 004C1476 add esp, 0x34
    return Ret(c);  // 004C1479 ret
}

// BroLvl_tunisia_WaitLoop_4C3D20 (004C3D20): the texts flak_burst; calls ScriptString_FromText, DynArray_Resize, ScriptString_Release, Scr_Wait; the script interface's 0x92222C, 0x9221DC; a loop; an SEH frame; no return of its own (runs on or jumps on)
void BroLvl_tunisia_WaitLoop_4C3D20(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004C3D20 push 0xFFFFFFFF
    Push(c, 0x3443F9u);  // 004C3D22 push 0x3443F9
    c.eax = R32(c.fs_base);  // 004C3D27 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004C3D2D push eax
    W32(c.fs_base, c.esp);  // 004C3D2E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 004C3D35 push ecx
    Push(c, c.ebp);  // 004C3D36 push ebp
    Push(c, c.esi);  // 004C3D37 push esi
    Push(c, c.edi);  // 004C3D38 push edi
    c.ebp = R32(c.esp + 0x2Cu);  // 004C3D39 mov ebp, [esp+0x2C]
    c.edi = R32(c.esp + 0x24u);  // 004C3D3D mov edi, [esp+0x24]
    W32(c.esp + 0x18u, 0x0u);  // 004C3D41 mov dword ptr [esp+0x18], 0x00
    c.esp = c.esp;  // 004C3D49 lea esp, [esp]
loc_004C3D50:
    Push(c, 0x7F5DC0u);  // 004C3D50 push 0x7F5DC0
    c.ecx = c.esp + 0x10u;  // 004C3D55 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x004C3D5E);  // 004C3D59 call 0x0011EB50
    Push(c, c.ebp);  // 004C3D5E push ebp
    W8(c.esp + 0x1Cu, uint8_t(0x1u));  // 004C3D5F mov byte ptr [esp+0x1C], 0x01
    CallAt(c, R32(0x92222Cu), 0x004C3D6A);  // 004C3D64 call [0x0092222C]
    c.esi = c.eax;  // 004C3D6A mov esi, eax
    c.eax = R32(c.esp + 0x30u);  // 004C3D6C mov eax, [esp+0x30]
    c.esp = c.esp + 0x4u;  // 004C3D70 add esp, 0x04
    if (c.esi >= c.eax) {  // 004C3D75 jb 0x004C3D8C
        c.eax = c.esi + 0x4u;  // 004C3D77 lea eax, [esi+0x04]
        Push(c, c.eax);  // 004C3D7A push eax
        c.ecx = c.esi + 0x1u;  // 004C3D7B lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 004C3D7E push ecx
        c.ecx = c.esp + 0x2Cu;  // 004C3D7F lea ecx, [esp+0x2C]
        CallAt(c, 0x00015A90, 0x004C3D88);  // 004C3D83 call 0x00015A90
        c.edi = R32(c.esp + 0x24u);  // 004C3D88 mov edi, [esp+0x24]
    }
    Push(c, 0x0u);  // 004C3D8C push 0x00
    Push(c, 0x0u);  // 004C3D8E push 0x00
    c.eax = c.edi + c.esi * 4;  // 004C3D90 lea eax, [edi+esi*4]
    c.eax = R32(c.eax);  // 004C3D93 mov eax, [eax]
    Push(c, 0x0u);  // 004C3D95 push 0x00
    c.edx = c.esp + 0x18u;  // 004C3D97 lea edx, [esp+0x18]
    Push(c, c.edx);  // 004C3D9B push edx
    Push(c, c.eax);  // 004C3D9C push eax
    CallAt(c, R32(0x9221DCu), 0x004C3DA3);  // 004C3D9D call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 004C3DA3 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 004C3DA6 lea ecx, [esp+0x0C]
    W8(c.esp + 0x18u, uint8_t(0x0u));  // 004C3DAA mov byte ptr [esp+0x18], 0x00
    CallAt(c, 0x0011D640, 0x004C3DB4);  // 004C3DAF call 0x0011D640
    Push(c, 0x3DCCCCCDu);  // 004C3DB4 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x004C3DBE);  // 004C3DB9 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 004C3DBE add esp, 0x04
    goto loc_004C3D50;  // 004C3DC1 jmp 0x004C3D50
}

// BroLvl_tunisia_Wait_4CE390 (004CE390): the texts event7_flak1; calls ScriptString_FromText, ScriptString_Release, FUN_004cad00, Scr_Wait; the script interface's 0x9221C4, 0x922214, 0x922210, 0x922540; an SEH frame
void BroLvl_tunisia_Wait_4CE390(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004CE390 push 0xFFFFFFFF
    Push(c, 0x344E98u);  // 004CE392 push 0x344E98
    c.eax = R32(c.fs_base);  // 004CE397 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004CE39D push eax
    W32(c.fs_base, c.esp);  // 004CE39E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 004CE3A5 sub esp, 0x08
    Push(c, c.esi);  // 004CE3A8 push esi
    Push(c, 0x7FE6ACu);  // 004CE3A9 push 0x7FE6AC
    c.ecx = c.esp + 0x8u;  // 004CE3AE lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x004CE3B7);  // 004CE3B2 call 0x0011EB50
    Push(c, 0x0u);  // 004CE3B7 push 0x00
    Push(c, 0x0u);  // 004CE3B9 push 0x00
    Push(c, 0x0u);  // 004CE3BB push 0x00
    c.eax = c.esp + 0x10u;  // 004CE3BD lea eax, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 004CE3C1 push 0xD786B4C
    Push(c, c.eax);  // 004CE3C6 push eax
    W32(c.esp + 0x28u, 0x0u);  // 004CE3C7 mov dword ptr [esp+0x28], 0x00
    CallAt(c, R32(0x9221C4u), 0x004CE3D5);  // 004CE3CF call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004CE3D5 add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 004CE3D8 lea ecx, [esp+0x04]
    c.esi = c.eax;  // 004CE3DC mov esi, eax
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 004CE3DE mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004CE3EB);  // 004CE3E6 call 0x0011D640
    Push(c, c.esi);  // 004CE3EB push esi
    CallAt(c, R32(0x922214u), 0x004CE3F2);  // 004CE3EC call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004CE3F2 add esp, 0x04
    if (c.eax == 0) goto loc_004CE418;  // 004CE3F7 jz 0x004CE418
    Push(c, c.esi);  // 004CE3F9 push esi
    CallAt(c, R32(0x922210u), 0x004CE400);  // 004CE3FA call [0x00922210]
    c.esp = c.esp + 0x4u;  // 004CE400 add esp, 0x04
    if (c.eax == 0) goto loc_004CE418;  // 004CE405 jz 0x004CE418
    Push(c, c.ecx);  // 004CE407 push ecx
    c.eax = c.esp;  // 004CE408 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 004CE40A mov [esp+0x0C], esp
    W32(c.eax, c.esi);  // 004CE40E mov [eax], esi
    CallAt(c, 0x004CAD00, 0x004CE415);  // 004CE410 call 0x004CAD00
    c.esp = c.esp + 0x4u;  // 004CE415 add esp, 0x04
loc_004CE418:
    Push(c, 0x3F800000u);  // 004CE418 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x004CE422);  // 004CE41D call 0x0011E4F0
    c.ecx = R32(c.esp + 0x20u);  // 004CE422 mov ecx, [esp+0x20]
    Push(c, c.ecx);  // 004CE426 push ecx
    CallAt(c, R32(0x922540u), 0x004CE42D);  // 004CE427 call [0x00922540]
    c.ecx = R32(c.esp + 0x14u);  // 004CE42D mov ecx, [esp+0x14]
    c.esp = c.esp + 0x8u;  // 004CE431 add esp, 0x08
    W32(c.fs_base, c.ecx);  // 004CE434 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 004CE43B pop esi
    c.esp = c.esp + 0x14u;  // 004CE43C add esp, 0x14
    return Ret(c);  // 004CE43F ret
}

// BroLvl_tunisia_Wait_4CE440 (004CE440): the texts event7_flak1; calls ScriptString_FromText, ScriptString_Release, FUN_004cad00, Scr_Wait; the script interface's 0x9221C4, 0x922214, 0x922210, 0x922540; an SEH frame (the same code as BroLvl_tunisia_Wait_4CE390, 0x004CE390, of TUNISIA)
void BroLvl_tunisia_Wait_4CE440(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004CE440 push 0xFFFFFFFF
    Push(c, 0x344EAAu);  // 004CE442 push 0x344EAA
    c.eax = R32(c.fs_base);  // 004CE447 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004CE44D push eax
    W32(c.fs_base, c.esp);  // 004CE44E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 004CE455 sub esp, 0x08
    Push(c, c.esi);  // 004CE458 push esi
    Push(c, 0x7FE8F8u);  // 004CE459 push 0x7FE8F8
    c.ecx = c.esp + 0x8u;  // 004CE45E lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x004CE467);  // 004CE462 call 0x0011EB50
    Push(c, 0x0u);  // 004CE467 push 0x00
    Push(c, 0x0u);  // 004CE469 push 0x00
    Push(c, 0x0u);  // 004CE46B push 0x00
    c.eax = c.esp + 0x10u;  // 004CE46D lea eax, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 004CE471 push 0xD786B4C
    Push(c, c.eax);  // 004CE476 push eax
    W32(c.esp + 0x28u, 0x0u);  // 004CE477 mov dword ptr [esp+0x28], 0x00
    CallAt(c, R32(0x9221C4u), 0x004CE485);  // 004CE47F call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004CE485 add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 004CE488 lea ecx, [esp+0x04]
    c.esi = c.eax;  // 004CE48C mov esi, eax
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 004CE48E mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004CE49B);  // 004CE496 call 0x0011D640
    Push(c, c.esi);  // 004CE49B push esi
    CallAt(c, R32(0x922214u), 0x004CE4A2);  // 004CE49C call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004CE4A2 add esp, 0x04
    if (c.eax == 0) goto loc_004CE4C8;  // 004CE4A7 jz 0x004CE4C8
    Push(c, c.esi);  // 004CE4A9 push esi
    CallAt(c, R32(0x922210u), 0x004CE4B0);  // 004CE4AA call [0x00922210]
    c.esp = c.esp + 0x4u;  // 004CE4B0 add esp, 0x04
    if (c.eax == 0) goto loc_004CE4C8;  // 004CE4B5 jz 0x004CE4C8
    Push(c, c.ecx);  // 004CE4B7 push ecx
    c.eax = c.esp;  // 004CE4B8 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 004CE4BA mov [esp+0x0C], esp
    W32(c.eax, c.esi);  // 004CE4BE mov [eax], esi
    CallAt(c, 0x004CAD00, 0x004CE4C5);  // 004CE4C0 call 0x004CAD00
    c.esp = c.esp + 0x4u;  // 004CE4C5 add esp, 0x04
loc_004CE4C8:
    Push(c, 0x3F800000u);  // 004CE4C8 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x004CE4D2);  // 004CE4CD call 0x0011E4F0
    c.ecx = R32(c.esp + 0x20u);  // 004CE4D2 mov ecx, [esp+0x20]
    Push(c, c.ecx);  // 004CE4D6 push ecx
    CallAt(c, R32(0x922540u), 0x004CE4DD);  // 004CE4D7 call [0x00922540]
    c.ecx = R32(c.esp + 0x14u);  // 004CE4DD mov ecx, [esp+0x14]
    c.esp = c.esp + 0x8u;  // 004CE4E1 add esp, 0x08
    W32(c.fs_base, c.ecx);  // 004CE4E4 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 004CE4EB pop esi
    c.esp = c.esp + 0x14u;  // 004CE4EC add esp, 0x14
    return Ret(c);  // 004CE4EF ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(004B84F0) { decomp::BroLvl_tunisia_RunOn_4B84F0(ctx); }
DECOMP_FUNC(004BB960) { decomp::BroLvl_tunisia_WaitTill_4BB960(ctx); }
DECOMP_FUNC(004BE480) { decomp::BroLvl_tunisia_WaitTillLoop_4BE480(ctx); }
DECOMP_FUNC(004BF850) { decomp::BroLvl_tunisia_WaitTillLoop_4BF850(ctx); }
DECOMP_FUNC(004C13BD) { decomp::BroLvl_tunisia_Event2PanzerschreckGuys_2_WaitLoop_4C13BD(ctx); }
DECOMP_FUNC(004C3D20) { decomp::BroLvl_tunisia_WaitLoop_4C3D20(ctx); }
DECOMP_FUNC(004CE390) { decomp::BroLvl_tunisia_Wait_4CE390(ctx); }
DECOMP_FUNC(004CE440) { decomp::BroLvl_tunisia_Wait_4CE440(ctx); }
