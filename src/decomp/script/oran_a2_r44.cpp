// script / ORAN mission section, agent 2 round 44: oran level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
// and have no twin decompiled before (one per shape; the identical copies are generated from these in the same round),
// drafted by tools/decomp/draft.py and reviewed line by line against the game's listing (each line keeps the
// instruction it comes from): the same registers, pushes, SEH frames and return addresses as the game. The script
// interface's slots (0x922xxx) are named by the engine function the running game holds in each.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// BroLvl_oran_QueueNotify_Wait_trigger_door_teleport (00472D90): calls the script interface's Scr_QueueNotify, Scr_Wait, the script interface's Scr_EndOn, Scr_GetEntArray ("trigger_door_teleport"), DynArray_Resize, ScrField_h6067ece3, DynArray_Resize, ScrCall_ScrEnt_GetTarget, the script interface's GScr_GetEntArray, DynArray_Resize, Scr_Free, DynArray_Resize, Scr_Free, DynArray_Resize, ScrCall_ScrEnt_GetTarget, DynArray_Resize, ScrCall_ScrEnt_GetTarget, the script interface's GScr_GetEntArray, DynArray_Resize (3 times), the script interface's GScr_IsAlive, DynArray_Resize, ScrField_h6067ece3, the script interface's GScr_GetEntArray ("door_teleport_bloomfield"), DynArray_Resize (2 times), the script interface's GScr_IsAlive, the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_GetOrigin, DynArray_Resize, the script interface's GScr_ActorTryTeleport, Scr_WaitFrames (2 times), DynArray_Resize (2 times), the script interface's GScr_IsAlive, DynArray_Resize, the script interface's ScrEnt_GetAngles, DynArray_Resize, the script interface's ScrEnt_GetOrigin, DynArray_Resize, the script interface's GScr_ActorTryTeleport, Scr_WaitFrames (2 times), Scr_Free (2 times) (notify hashes 0xFFFFFFFF, 0xE64CCA35, 0x3F000000); sets to 1 the bytes +0xA4, +0xA0, +0xA0, +0xA0, +0xA0 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_oran_QueueNotify_Wait_trigger_door_teleport(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 00472D90 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00472D96 push 0xFFFFFFFF
    Push(c, 0x33FE8Au);  // 00472D98 push 0x33FE8A
    Push(c, c.eax);  // 00472D9D push eax
    c.eax = R32(0x921D04u);  // 00472D9E mov eax, [0x00921D04]
    W32(c.fs_base, c.esp);  // 00472DA3 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x88u;  // 00472DAA sub esp, 0x88
    Push(c, c.ebx);  // 00472DB0 push ebx
    Push(c, c.ebp);  // 00472DB1 push ebp
    Push(c, c.esi);  // 00472DB2 push esi
    Push(c, c.edi);  // 00472DB3 push edi
    c.edi = 0u;  // 00472DB4 xor edi, edi
    if (c.eax != c.edi) {  // 00472DB8 jz 0x00472DBF
        c.eax = c.eax + 0x4u;  // 00472DBA add eax, 0x04
        goto loc_00472DC1;  // 00472DBD jmp 0x00472DC1
    }
    c.eax = 0u;  // 00472DBF xor eax, eax
loc_00472DC1:
    c.eax = R32(c.eax);  // 00472DC1 mov eax, [eax]
    Push(c, 0xE64CCA35u);  // 00472DC3 push 0xE64CCA35
    Push(c, c.eax);  // 00472DC8 push eax
    CallAt(c, R32(0x9221A4u), 0x00472DCF);  // 00472DC9 call [0x009221A4]
    Push(c, 0x3F000000u);  // 00472DCF push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x00472DD9);  // 00472DD4 call 0x0011E4F0
    c.eax = R32(0x921D04u);  // 00472DD9 mov eax, [0x00921D04]
    c.esp = c.esp + 0xCu;  // 00472DDE add esp, 0x0C
    if (c.eax != c.edi) {  // 00472DE3 jz 0x00472DEA
        c.eax = c.eax + 0x4u;  // 00472DE5 add eax, 0x04
        goto loc_00472DEC;  // 00472DE8 jmp 0x00472DEC
    }
    c.eax = 0u;  // 00472DEA xor eax, eax
loc_00472DEC:
    c.eax = R32(c.eax);  // 00472DEC mov eax, [eax]
    Push(c, 0xE64CCA35u);  // 00472DEE push 0xE64CCA35
    Push(c, c.eax);  // 00472DF3 push eax
    CallAt(c, R32(0x922188u), 0x00472DFA);  // 00472DF4 call [0x00922188]
    c.ebx = 0u;  // 00472DFA xor ebx, ebx
    c.esp = c.esp + 0x8u;  // 00472DFC add esp, 0x08
    W32(c.esp + 0x10u, c.ebx);  // 00472DFF mov [esp+0x10], ebx
    W32(c.esp + 0x14u, c.edi);  // 00472E03 mov [esp+0x14], edi
    W32(c.esp + 0x18u, c.edi);  // 00472E07 mov [esp+0x18], edi
    W32(c.esp + 0xA0u, c.edi);  // 00472E0B mov [esp+0xA0], edi
    W32(c.esp + 0x28u, c.edi);  // 00472E12 mov [esp+0x28], edi
    W32(c.esp + 0x2Cu, c.edi);  // 00472E16 mov [esp+0x2C], edi
    W32(c.esp + 0x30u, c.edi);  // 00472E1A mov [esp+0x30], edi
    Push(c, 0x7F9AA8u);  // 00472E1E push 0x7F9AA8
    c.ecx = c.esp + 0x20u;  // 00472E23 lea ecx, [esp+0x20]
    W8(c.esp + 0xA4u, uint8_t(0x1u));  // 00472E27 mov byte ptr [esp+0xA4], 0x01
    CallAt(c, 0x0011EB50, 0x00472E34);  // 00472E2F call 0x0011EB50
    Push(c, c.edi);  // 00472E34 push edi
    c.ecx = c.esp + 0x2Cu;  // 00472E35 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 00472E39 push ecx
    c.eax = 0xD786B4Cu;  // 00472E3A mov eax, 0xD786B4C
    Push(c, c.eax);  // 00472E3F push eax
    c.edx = c.esp + 0x28u;  // 00472E40 lea edx, [esp+0x28]
    Push(c, c.edx);  // 00472E44 push edx
    W8(c.esp + 0xB0u, uint8_t(0x2u));  // 00472E45 mov byte ptr [esp+0xB0], 0x02
    CallAt(c, 0x0011F5D0, 0x00472E52);  // 00472E4D call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 00472E52 add esp, 0x10
    c.ecx = c.esp + 0x1Cu;  // 00472E55 lea ecx, [esp+0x1C]
    W8(c.esp + 0xA0u, uint8_t(0x1u));  // 00472E59 mov byte ptr [esp+0xA0], 0x01
    CallAt(c, 0x0011D640, 0x00472E66);  // 00472E61 call 0x0011D640
    c.eax = R32(c.esp + 0x30u);  // 00472E66 mov eax, [esp+0x30]
    c.ebp = R32(c.esp + 0xACu);  // 00472E6A mov ebp, [esp+0xAC]
    c.ecx = 0u;  // 00472E71 xor ecx, ecx
    c.esi = 0u;  // 00472E73 xor esi, esi
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.edi)) ? 1u : 0u);  // 00472E77 setnle cl
    if (c.ecx == c.edi) goto loc_00472F3E;  // 00472E7C jz 0x00472F3E
loc_00472E82:
    if (c.esi < c.eax) {  // 00472E84 jnb 0x00472E8F
        c.eax = R32(c.esp + 0x28u);  // 00472E86 mov eax, [esp+0x28]
        c.eax = c.eax + c.esi * 4;  // 00472E8A lea eax, [eax+esi*4]
        goto loc_00472EA7;  // 00472E8D jmp 0x00472EA7
    }
    c.eax = c.esi + 0x1u;  // 00472E8F lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 00472E92 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 00472E95 push ecx
    Push(c, c.eax);  // 00472E96 push eax
    c.ecx = c.esp + 0x30u;  // 00472E97 lea ecx, [esp+0x30]
    CallAt(c, 0x00015A90, 0x00472EA0);  // 00472E9B call 0x00015A90
    c.edx = R32(c.esp + 0x28u);  // 00472EA0 mov edx, [esp+0x28]
    c.eax = c.edx + c.esi * 4;  // 00472EA4 lea eax, [edx+esi*4]
loc_00472EA7:
    c.eax = R32(c.eax);  // 00472EA7 mov eax, [eax]
    Push(c, c.ecx);  // 00472EA9 push ecx
    c.ecx = c.esp;  // 00472EAA mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 00472EAC mov [esp+0x24], esp
    W32(c.ecx, c.eax);  // 00472EB0 mov [ecx], eax
    CallAt(c, 0x00191150, 0x00472EB7);  // 00472EB2 call 0x00191150
    c.ecx = R32(c.eax);  // 00472EB7 mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 00472EB9 add esp, 0x04
    if (c.ecx != c.ebp) {  // 00472EBE jz 0x00472ED2
        c.eax = R32(c.esp + 0x30u);  // 00472EC0 mov eax, [esp+0x30]
        c.esi = c.esi + 1u;  // 00472EC4 inc esi
        c.ecx = 0u;  // 00472EC5 xor ecx, ecx
        SetLow8(c.ecx, (int32_t(c.esi) < int32_t(c.eax)) ? 1u : 0u);  // 00472EC9 setl cl
        if (c.ecx != c.edi) goto loc_00472E82;  // 00472ECE jnz 0x00472E82
        goto loc_00472F3E;  // 00472ED0 jmp 0x00472F3E
    }
    if (c.esi >= R32(c.esp + 0x30u)) {  // 00472ED6 jb 0x00472EE9
        c.edx = c.esi + 0x4u;  // 00472ED8 lea edx, [esi+0x04]
        Push(c, c.edx);  // 00472EDB push edx
        c.eax = c.esi + 0x1u;  // 00472EDC lea eax, [esi+0x01]
        Push(c, c.eax);  // 00472EDF push eax
        c.ecx = c.esp + 0x30u;  // 00472EE0 lea ecx, [esp+0x30]
        CallAt(c, 0x00015A90, 0x00472EE9);  // 00472EE4 call 0x00015A90
    }
    c.ecx = R32(c.esp + 0x28u);  // 00472EE9 mov ecx, [esp+0x28]
    c.edx = c.esp + 0x20u;  // 00472EED lea edx, [esp+0x20]
    c.ecx = c.ecx + c.esi * 4;  // 00472EF1 lea ecx, [ecx+esi*4]
    Push(c, c.edx);  // 00472EF4 push edx
    CallAt(c, 0x00119E50, 0x00472EFA);  // 00472EF5 call 0x00119E50
    Push(c, c.edi);  // 00472EFA push edi
    Push(c, c.edi);  // 00472EFB push edi
    Push(c, c.edi);  // 00472EFC push edi
    Push(c, 0xD786B4Cu);  // 00472EFD push 0xD786B4C
    Push(c, c.eax);  // 00472F02 push eax
    W8(c.esp + 0xB4u, uint8_t(0x3u));  // 00472F03 mov byte ptr [esp+0xB4], 0x03
    CallAt(c, R32(0x9221C4u), 0x00472F11);  // 00472F0B call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00472F11 add esp, 0x14
    Push(c, 0x4u);  // 00472F14 push 0x04
    Push(c, 0x1u);  // 00472F16 push 0x01
    c.ecx = c.esp + 0x18u;  // 00472F18 lea ecx, [esp+0x18]
    c.ebp = c.eax;  // 00472F1C mov ebp, eax
    CallAt(c, 0x00015A90, 0x00472F23);  // 00472F1E call 0x00015A90
    c.ebx = R32(c.esp + 0x10u);  // 00472F23 mov ebx, [esp+0x10]
    c.ecx = c.esp + 0x20u;  // 00472F27 lea ecx, [esp+0x20]
    W32(c.ebx, c.ebp);  // 00472F2B mov [ebx], ebp
    W8(c.esp + 0xA0u, uint8_t(0x1u));  // 00472F2D mov byte ptr [esp+0xA0], 0x01
    CallAt(c, 0x0011D640, 0x00472F3A);  // 00472F35 call 0x0011D640
    c.eax = R32(c.esp + 0x30u);  // 00472F3A mov eax, [esp+0x30]
loc_00472F3E:
    if (c.esi == c.eax) {  // 00472F40 jnz 0x00472F74
        c.eax = R32(c.esp + 0x28u);  // 00472F42 mov eax, [esp+0x28]
        ua = c.eax; ub = c.edi;
        W8(c.esp + 0xA0u, uint8_t(0x0u));  // 00472F48 mov byte ptr [esp+0xA0], 0x00
        if (ua != ub) {  // 00472F50 jz 0x00472F5B
            Push(c, c.eax);  // 00472F52 push eax
            CallAt(c, 0x002F5E10, 0x00472F58);  // 00472F53 call 0x002F5E10
            c.esp = c.esp + 0x4u;  // 00472F58 add esp, 0x04
        }
        ua = c.ebx; ub = c.edi;
        W32(c.esp + 0xA0u, 0xFFFFFFFFu);  // 00472F5D mov dword ptr [esp+0xA0], 0xFFFFFFFF
        if (ua == ub) goto loc_004734DC;  // 00472F68 jz 0x004734DC
        Push(c, c.ebx);  // 00472F6E push ebx
        goto loc_004734D4;  // 00472F6F jmp 0x004734D4
    }
    if (R32(c.esp + 0x18u) <= c.edi) {  // 00472F78 jnbe 0x00472F8B
        Push(c, 0x4u);  // 00472F7A push 0x04
        Push(c, 0x1u);  // 00472F7C push 0x01
        c.ecx = c.esp + 0x18u;  // 00472F7E lea ecx, [esp+0x18]
        CallAt(c, 0x00015A90, 0x00472F87);  // 00472F82 call 0x00015A90
        c.ebx = R32(c.esp + 0x10u);  // 00472F87 mov ebx, [esp+0x10]
    }
    c.eax = R32(c.ebx);  // 00472F8B mov eax, [ebx]
    Push(c, c.eax);  // 00472F8D push eax
    CallAt(c, R32(0x922214u), 0x00472F94);  // 00472F8E call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00472F94 add esp, 0x04
    if (c.eax == 0) {  // 00472F99 jnz 0x00472FC4
        W8(c.esp + 0xA0u, uint8_t((c.eax & 0xFF)));  // 00472F9B mov byte ptr [esp+0xA0], al
        c.eax = R32(c.esp + 0x28u);  // 00472FA2 mov eax, [esp+0x28]
        if (c.eax != c.edi) {  // 00472FA8 jz 0x00472FB3
            Push(c, c.eax);  // 00472FAA push eax
            CallAt(c, 0x002F5E10, 0x00472FB0);  // 00472FAB call 0x002F5E10
            c.esp = c.esp + 0x4u;  // 00472FB0 add esp, 0x04
        }
        W32(c.esp + 0xA0u, 0xFFFFFFFFu);  // 00472FB3 mov dword ptr [esp+0xA0], 0xFFFFFFFF
        Push(c, c.ebx);  // 00472FBE push ebx
        goto loc_004734D4;  // 00472FBF jmp 0x004734D4
    }
    c.esi = 0x1u;  // 00472FC4 mov esi, 0x01
    c.esp = c.esp;  // 00472FC9 lea esp, [esp]
loc_00472FD0:
    c.ecx = R32(c.esp + 0x18u);  // 00472FD0 mov ecx, [esp+0x18]
    c.eax = c.esi - 0x1u;  // 00472FD4 lea eax, [esi-0x01]
    if (c.eax >= c.ecx) {  // 00472FD9 jb 0x00472FED
        c.ecx = c.esi + 0x3u;  // 00472FDB lea ecx, [esi+0x03]
        Push(c, c.ecx);  // 00472FDE push ecx
        Push(c, c.esi);  // 00472FDF push esi
        c.ecx = c.esp + 0x18u;  // 00472FE0 lea ecx, [esp+0x18]
        CallAt(c, 0x00015A90, 0x00472FE9);  // 00472FE4 call 0x00015A90
        c.ebx = R32(c.esp + 0x10u);  // 00472FE9 mov ebx, [esp+0x10]
    }
    c.edx = c.esp + 0x20u;  // 00472FED lea edx, [esp+0x20]
    c.ebp = c.edi + c.ebx * 1;  // 00472FF1 lea ebp, [edi+ebx*1]
    c.ecx = c.ebp;  // 00472FF4 mov ecx, ebp
    Push(c, c.edx);  // 00472FF6 push edx
    CallAt(c, 0x00119E50, 0x00472FFC);  // 00472FF7 call 0x00119E50
    ua = R32(c.eax); ub = 0x0u;
    c.ecx = c.esp + 0x20u;  // 00472FFF lea ecx, [esp+0x20]
    W8(c.esp + 0x27u, uint8_t((ua != ub) ? 1u : 0u));  // 00473003 setnz byte ptr [esp+0x27]
    CallAt(c, 0x0011D640, 0x0047300D);  // 00473008 call 0x0011D640
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x27u)));  // 0047300D mov al, byte ptr [esp+0x27]
    if ((c.eax & 0xFF) == 0) goto loc_004730B0;  // 00473013 jz 0x004730B0
    c.ecx = R32(c.esp + 0x18u);  // 00473019 mov ecx, [esp+0x18]
    c.eax = c.esi - 0x1u;  // 0047301D lea eax, [esi-0x01]
    if (c.eax >= c.ecx) {  // 00473022 jb 0x00473039
        c.eax = c.esi + 0x3u;  // 00473024 lea eax, [esi+0x03]
        Push(c, c.eax);  // 00473027 push eax
        Push(c, c.esi);  // 00473028 push esi
        c.ecx = c.esp + 0x18u;  // 00473029 lea ecx, [esp+0x18]
        CallAt(c, 0x00015A90, 0x00473032);  // 0047302D call 0x00015A90
        c.ebx = R32(c.esp + 0x10u);  // 00473032 mov ebx, [esp+0x10]
        c.ebp = c.edi + c.ebx * 1;  // 00473036 lea ebp, [edi+ebx*1]
    }
    c.ecx = c.esp + 0x1Cu;  // 00473039 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0047303D push ecx
    c.ecx = c.ebp;  // 0047303E mov ecx, ebp
    CallAt(c, 0x00119E50, 0x00473045);  // 00473040 call 0x00119E50
    Push(c, 0x0u);  // 00473045 push 0x00
    Push(c, 0x0u);  // 00473047 push 0x00
    Push(c, 0x0u);  // 00473049 push 0x00
    Push(c, 0xD786B4Cu);  // 0047304B push 0xD786B4C
    Push(c, c.eax);  // 00473050 push eax
    W8(c.esp + 0xB4u, uint8_t(0x4u));  // 00473051 mov byte ptr [esp+0xB4], 0x04
    CallAt(c, R32(0x9221C4u), 0x0047305F);  // 00473059 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0047305F add esp, 0x14
    c.ecx = c.esp + 0x1Cu;  // 00473062 lea ecx, [esp+0x1C]
    c.ebp = c.eax;  // 00473066 mov ebp, eax
    W8(c.esp + 0xA0u, uint8_t(0x1u));  // 00473068 mov byte ptr [esp+0xA0], 0x01
    CallAt(c, 0x0011D640, 0x00473075);  // 00473070 call 0x0011D640
    Push(c, c.ebp);  // 00473075 push ebp
    CallAt(c, R32(0x922214u), 0x0047307C);  // 00473076 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0047307C add esp, 0x04
    if (c.eax == 0) goto loc_004730B0;  // 00473081 jz 0x004730B0
    c.eax = R32(c.esp + 0x18u);  // 00473083 mov eax, [esp+0x18]
    c.esi = c.esi + 1u;  // 00473087 inc esi
    c.edx = c.esi - 0x1u;  // 00473088 lea edx, [esi-0x01]
    c.edi = c.edi + 0x4u;  // 0047308B add edi, 0x04
    if (c.edx >= c.eax) {  // 00473090 jb 0x004730A4
        c.eax = c.esi + 0x3u;  // 00473092 lea eax, [esi+0x03]
        Push(c, c.eax);  // 00473095 push eax
        Push(c, c.esi);  // 00473096 push esi
        c.ecx = c.esp + 0x18u;  // 00473097 lea ecx, [esp+0x18]
        CallAt(c, 0x00015A90, 0x004730A0);  // 0047309B call 0x00015A90
        c.ebx = R32(c.esp + 0x10u);  // 004730A0 mov ebx, [esp+0x10]
    }
    W32(c.edi + c.ebx * 1, c.ebp);  // 004730A4 mov [edi+ebx*1], ebp
    goto loc_00472FD0;  // 004730A7 jmp 0x00472FD0
loc_004730B0:
    c.eax = R32(0x921D04u);  // 004730B0 mov eax, [0x00921D04]
    c.ecx = R32(c.eax + 0x8D0u);  // 004730B5 mov ecx, [eax+0x8D0]
    c.ebp = 0u;  // 004730BB xor ebp, ebp
    c.edx = 0u;  // 004730BD xor edx, edx
    SetLow8(c.edx, (int32_t(c.ecx) > int32_t(c.ebp)) ? 1u : 0u);  // 004730C1 setnle dl
    W32(c.esp + 0x1Cu, c.ebp);  // 004730C4 mov [esp+0x1C], ebp
    c.ecx = c.edx;  // 004730C8 mov ecx, edx
    if (c.ecx == c.ebp) goto loc_0047348A;  // 004730CC jz 0x0047348A
loc_004730D2:
    c.esi = c.eax + 0x8C8u;  // 004730D2 lea esi, [eax+0x8C8]
    if (c.ebp >= R32(c.esi + 0x8u)) {  // 004730DB jb 0x004730EC
        c.eax = c.ebp + 0x4u;  // 004730DD lea eax, [ebp+0x04]
        Push(c, c.eax);  // 004730E0 push eax
        c.ecx = c.ebp + 0x1u;  // 004730E1 lea ecx, [ebp+0x01]
        Push(c, c.ecx);  // 004730E4 push ecx
        c.ecx = c.esi;  // 004730E5 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004730EC);  // 004730E7 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004730EC mov eax, [esi]
    c.ebx = c.ebp * 4;  // 004730EE lea ebx, [ebp*4]
    c.edx = R32(c.eax + c.ebx * 1);  // 004730F5 mov edx, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 004730F8 add eax, ebx
    Push(c, c.edx);  // 004730FA push edx
    CallAt(c, R32(0x922214u), 0x00473101);  // 004730FB call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00473101 add esp, 0x04
    if (c.eax == 0) goto loc_0047346D;  // 00473106 jz 0x0047346D
    c.esi = R32(0x921D04u);  // 0047310C mov esi, [0x00921D04]
    c.eax = R32(c.esi + 0x8D0u);  // 00473112 mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 00473118 add esi, 0x8C8
    if (c.ebp >= c.eax) {  // 00473120 jb 0x00473131
        c.eax = c.ebp + 0x4u;  // 00473122 lea eax, [ebp+0x04]
        Push(c, c.eax);  // 00473125 push eax
        c.ecx = c.ebp + 0x1u;  // 00473126 lea ecx, [ebp+0x01]
        Push(c, c.ecx);  // 00473129 push ecx
        c.ecx = c.esi;  // 0047312A mov ecx, esi
        CallAt(c, 0x00015A90, 0x00473131);  // 0047312C call 0x00015A90
    }
    c.eax = R32(c.esi);  // 00473131 mov eax, [esi]
    c.eax = c.eax + c.ebx;  // 00473133 add eax, ebx
    c.eax = R32(c.eax);  // 00473135 mov eax, [eax]
    Push(c, c.eax);  // 00473137 push eax
    CallAt(c, R32(0x922210u), 0x0047313E);  // 00473138 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 0047313E add esp, 0x04
    if (c.eax == 0) goto loc_0047346D;  // 00473143 jz 0x0047346D
    c.esi = R32(0x921D04u);  // 00473149 mov esi, [0x00921D04]
    c.eax = R32(c.esi + 0x8D0u);  // 0047314F mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 00473155 add esi, 0x8C8
    if (c.ebp >= c.eax) {  // 0047315D jb 0x0047316E
        c.edx = c.ebp + 0x4u;  // 0047315F lea edx, [ebp+0x04]
        Push(c, c.edx);  // 00473162 push edx
        c.eax = c.ebp + 0x1u;  // 00473163 lea eax, [ebp+0x01]
        Push(c, c.eax);  // 00473166 push eax
        c.ecx = c.esi;  // 00473167 mov ecx, esi
        CallAt(c, 0x00015A90, 0x0047316E);  // 00473169 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 0047316E mov eax, [esi]
    c.edx = R32(c.eax + c.ebx * 1);  // 00473170 mov edx, [eax+ebx*1]
    Push(c, c.ecx);  // 00473173 push ecx
    c.eax = c.eax + c.ebx;  // 00473174 add eax, ebx
    c.ecx = c.esp;  // 00473176 mov ecx, esp
    W32(c.esp + 0x68u, c.esp);  // 00473178 mov [esp+0x68], esp
    W32(c.ecx, c.edx);  // 0047317C mov [ecx], edx
    CallAt(c, 0x00191150, 0x00473183);  // 0047317E call 0x00191150
    c.eax = R32(c.eax);  // 00473183 mov eax, [eax]
    c.esi = R32(c.esp + 0xB0u);  // 00473185 mov esi, [esp+0xB0]
    c.ecx = 0u;  // 0047318C xor ecx, ecx
    c.esp = c.esp + 0x4u;  // 0047318E add esp, 0x04
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(c.esi)) ? 1u : 0u);  // 00473193 setl cl
    c.eax = c.ecx;  // 00473196 mov eax, ecx
    if (c.eax == 0) goto loc_00473469;  // 0047319A jz 0x00473469
    if (c.esi != 0x5u) goto loc_004732FE;  // 004731A3 jnz 0x004732FE
    if (c.ebp != 0) goto loc_004732FE;  // 004731AB jnz 0x004732FE
    Push(c, 0x7F9A8Cu);  // 004731B1 push 0x7F9A8C
    c.ecx = c.esp + 0x24u;  // 004731B6 lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x004731BF);  // 004731BA call 0x0011EB50
    Push(c, c.ebp);  // 004731BF push ebp
    Push(c, c.ebp);  // 004731C0 push ebp
    Push(c, c.ebp);  // 004731C1 push ebp
    c.edx = c.esp + 0x2Cu;  // 004731C2 lea edx, [esp+0x2C]
    Push(c, 0xD786B4Cu);  // 004731C6 push 0xD786B4C
    Push(c, c.edx);  // 004731CB push edx
    W8(c.esp + 0xB4u, uint8_t(0x5u));  // 004731CC mov byte ptr [esp+0xB4], 0x05
    CallAt(c, R32(0x9221C4u), 0x004731DA);  // 004731D4 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004731DA add esp, 0x14
    c.ecx = c.esp + 0x20u;  // 004731DD lea ecx, [esp+0x20]
    c.edi = c.eax;  // 004731E1 mov edi, eax
    W8(c.esp + 0xA0u, uint8_t(0x1u));  // 004731E3 mov byte ptr [esp+0xA0], 0x01
    CallAt(c, 0x0011D640, 0x004731F0);  // 004731EB call 0x0011D640
loc_004731F0:
    c.esi = R32(0x921D04u);  // 004731F0 mov esi, [0x00921D04]
    c.eax = R32(c.esi + 0x8D0u);  // 004731F6 mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 004731FC add esi, 0x8C8
    if (int32_t(c.eax) == 0) {  // 00473204 jnbe 0x00473211
        Push(c, 0x4u);  // 00473206 push 0x04
        Push(c, 0x1u);  // 00473208 push 0x01
        c.ecx = c.esi;  // 0047320A mov ecx, esi
        CallAt(c, 0x00015A90, 0x00473211);  // 0047320C call 0x00015A90
    }
    c.esi = R32(c.esi);  // 00473211 mov esi, [esi]
    c.eax = R32(c.esi);  // 00473213 mov eax, [esi]
    Push(c, c.eax);  // 00473215 push eax
    CallAt(c, R32(0x922214u), 0x0047321C);  // 00473216 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0047321C add esp, 0x04
    if (c.eax == 0) goto loc_004732EF;  // 00473221 jz 0x004732EF
    c.esi = R32(0x921D04u);  // 00473227 mov esi, [0x00921D04]
    c.eax = R32(c.esi + 0x8D0u);  // 0047322D mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 00473233 add esi, 0x8C8
    if (int32_t(c.eax) == 0) {  // 0047323B jnbe 0x00473248
        Push(c, 0x4u);  // 0047323D push 0x04
        Push(c, 0x1u);  // 0047323F push 0x01
        c.ecx = c.esi;  // 00473241 mov ecx, esi
        CallAt(c, 0x00015A90, 0x00473248);  // 00473243 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 00473248 mov esi, [esi]
    c.esi = R32(c.esi);  // 0047324A mov esi, [esi]
    Push(c, c.esi);  // 0047324C push esi
    CallAt(c, R32(0x922210u), 0x00473253);  // 0047324D call [0x00922210]
    c.esp = c.esp + 0x4u;  // 00473253 add esp, 0x04
    if (c.eax == 0) goto loc_004732EF;  // 00473258 jz 0x004732EF
    c.ecx = c.esp + 0x68u;  // 0047325E lea ecx, [esp+0x68]
    Push(c, c.edi);  // 00473262 push edi
    Push(c, c.ecx);  // 00473263 push ecx
    CallAt(c, R32(0x922BA0u), 0x0047326A);  // 00473264 call [0x00922BA0]
    c.edx = R32(c.eax);  // 0047326A mov edx, [eax]
    W32(c.esp + 0x3Cu, c.edx);  // 0047326C mov [esp+0x3C], edx
    c.ecx = R32(c.eax + 0x4u);  // 00473270 mov ecx, [eax+0x04]
    W32(c.esp + 0x40u, c.ecx);  // 00473273 mov [esp+0x40], ecx
    c.edx = R32(c.eax + 0x8u);  // 00473277 mov edx, [eax+0x08]
    c.eax = c.esp + 0x88u;  // 0047327A lea eax, [esp+0x88]
    Push(c, c.edi);  // 00473281 push edi
    Push(c, c.eax);  // 00473282 push eax
    W32(c.esp + 0x4Cu, c.edx);  // 00473283 mov [esp+0x4C], edx
    CallAt(c, R32(0x922B20u), 0x0047328D);  // 00473287 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0047328D mov ecx, [eax]
    c.esi = R32(0x921D04u);  // 0047328F mov esi, [0x00921D04]
    W32(c.esp + 0x68u, c.ecx);  // 00473295 mov [esp+0x68], ecx
    c.edx = R32(c.eax + 0x4u);  // 00473299 mov edx, [eax+0x04]
    W32(c.esp + 0x6Cu, c.edx);  // 0047329C mov [esp+0x6C], edx
    c.eax = R32(c.eax + 0x8u);  // 004732A0 mov eax, [eax+0x08]
    c.esi = c.esi + 0x8C8u;  // 004732A3 add esi, 0x8C8
    W32(c.esp + 0x70u, c.eax);  // 004732A9 mov [esp+0x70], eax
    c.eax = R32(c.esi + 0x8u);  // 004732AD mov eax, [esi+0x08]
    c.esp = c.esp + 0x10u;  // 004732B0 add esp, 0x10
    if (int32_t(c.eax) == 0) {  // 004732B5 jnbe 0x004732C2
        Push(c, 0x4u);  // 004732B7 push 0x04
        Push(c, 0x1u);  // 004732B9 push 0x01
        c.ecx = c.esi;  // 004732BB mov ecx, esi
        CallAt(c, 0x00015A90, 0x004732C2);  // 004732BD call 0x00015A90
    }
    c.esi = R32(c.esi);  // 004732C2 mov esi, [esi]
    c.esi = R32(c.esi);  // 004732C4 mov esi, [esi]
    Push(c, 0x0u);  // 004732C6 push 0x00
    c.ecx = c.esp + 0x38u;  // 004732C8 lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 004732CC push ecx
    c.edx = c.esp + 0x60u;  // 004732CD lea edx, [esp+0x60]
    Push(c, c.edx);  // 004732D1 push edx
    Push(c, c.esi);  // 004732D2 push esi
    CallAt(c, R32(0x9226F8u), 0x004732D9);  // 004732D3 call [0x009226F8]
    c.esp = c.esp + 0x10u;  // 004732D9 add esp, 0x10
    if ((c.eax & 0xFF) != 0) goto loc_004732EF;  // 004732DE jnz 0x004732EF
    Push(c, 0x0u);  // 004732E0 push 0x00
    CallAt(c, 0x0011E540, 0x004732E7);  // 004732E2 call 0x0011E540
    c.esp = c.esp + 0x4u;  // 004732E7 add esp, 0x04
    goto loc_004731F0;  // 004732EA jmp 0x004731F0
loc_004732EF:
    Push(c, 0x0u);  // 004732EF push 0x00
    CallAt(c, 0x0011E540, 0x004732F6);  // 004732F1 call 0x0011E540
    c.esp = c.esp + 0x4u;  // 004732F6 add esp, 0x04
    goto loc_0047346D;  // 004732F9 jmp 0x0047346D
loc_004732FE:
    c.eax = R32(c.esp + 0x18u);  // 004732FE mov eax, [esp+0x18]
    if (int32_t(c.ebp) >= int32_t(c.eax)) {  // 00473304 jl 0x0047330B
        c.edi = c.eax;  // 00473306 mov edi, eax
        c.edi = c.edi - 1u;  // 00473308 dec edi
        goto loc_00473310;  // 00473309 jmp 0x00473310
    }
    c.edi = c.ebp;  // 0047330B mov edi, ebp
    c.ecx = c.ecx;  // 0047330D lea ecx, [ecx]
loc_00473310:
    c.esi = R32(0x921D04u);  // 00473310 mov esi, [0x00921D04]
    c.eax = R32(c.esi + 0x8D0u);  // 00473316 mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 0047331C add esi, 0x8C8
    if (c.ebp >= c.eax) {  // 00473324 jb 0x00473335
        c.eax = c.ebp + 0x4u;  // 00473326 lea eax, [ebp+0x04]
        Push(c, c.eax);  // 00473329 push eax
        c.ecx = c.ebp + 0x1u;  // 0047332A lea ecx, [ebp+0x01]
        Push(c, c.ecx);  // 0047332D push ecx
        c.ecx = c.esi;  // 0047332E mov ecx, esi
        CallAt(c, 0x00015A90, 0x00473335);  // 00473330 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 00473335 mov eax, [esi]
    c.edx = R32(c.eax + c.ebx * 1);  // 00473337 mov edx, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 0047333A add eax, ebx
    Push(c, c.edx);  // 0047333C push edx
    CallAt(c, R32(0x922214u), 0x00473343);  // 0047333D call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00473343 add esp, 0x04
    if (c.eax == 0) goto loc_004732EF;  // 00473348 jz 0x004732EF
    c.esi = R32(0x921D04u);  // 0047334A mov esi, [0x00921D04]
    c.eax = R32(c.esi + 0x8D0u);  // 00473350 mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 00473356 add esi, 0x8C8
    if (c.ebp >= c.eax) {  // 0047335E jb 0x0047336F
        c.eax = c.ebp + 0x4u;  // 00473360 lea eax, [ebp+0x04]
        Push(c, c.eax);  // 00473363 push eax
        c.ecx = c.ebp + 0x1u;  // 00473364 lea ecx, [ebp+0x01]
        Push(c, c.ecx);  // 00473367 push ecx
        c.ecx = c.esi;  // 00473368 mov ecx, esi
        CallAt(c, 0x00015A90, 0x0047336F);  // 0047336A call 0x00015A90
    }
    c.eax = R32(c.esi);  // 0047336F mov eax, [esi]
    c.eax = c.eax + c.ebx;  // 00473371 add eax, ebx
    c.eax = R32(c.eax);  // 00473373 mov eax, [eax]
    Push(c, c.eax);  // 00473375 push eax
    CallAt(c, R32(0x922210u), 0x0047337C);  // 00473376 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 0047337C add esp, 0x04
    if (c.eax == 0) goto loc_004732EF;  // 00473381 jz 0x004732EF
    if (c.edi >= R32(c.esp + 0x18u)) {  // 0047338B jb 0x0047339E
        c.eax = c.edi + 0x4u;  // 0047338D lea eax, [edi+0x04]
        Push(c, c.eax);  // 00473390 push eax
        c.ecx = c.edi + 0x1u;  // 00473391 lea ecx, [edi+0x01]
        Push(c, c.ecx);  // 00473394 push ecx
        c.ecx = c.esp + 0x18u;  // 00473395 lea ecx, [esp+0x18]
        CallAt(c, 0x00015A90, 0x0047339E);  // 00473399 call 0x00015A90
    }
    c.edx = R32(c.esp + 0x10u);  // 0047339E mov edx, [esp+0x10]
    c.esi = c.edx + c.edi * 4;  // 004733A2 lea esi, [edx+edi*4]
    c.eax = c.esi;  // 004733A5 mov eax, esi
    c.eax = R32(c.eax);  // 004733A7 mov eax, [eax]
    Push(c, c.eax);  // 004733A9 push eax
    c.ecx = c.esp + 0x78u;  // 004733AA lea ecx, [esp+0x78]
    Push(c, c.ecx);  // 004733AE push ecx
    CallAt(c, R32(0x922BA0u), 0x004733B5);  // 004733AF call [0x00922BA0]
    c.edx = R32(c.eax);  // 004733B5 mov edx, [eax]
    W32(c.esp + 0x54u, c.edx);  // 004733B7 mov [esp+0x54], edx
    c.ecx = R32(c.eax + 0x4u);  // 004733BB mov ecx, [eax+0x04]
    W32(c.esp + 0x58u, c.ecx);  // 004733BE mov [esp+0x58], ecx
    c.edx = R32(c.eax + 0x8u);  // 004733C2 mov edx, [eax+0x08]
    c.eax = R32(c.esp + 0x20u);  // 004733C5 mov eax, [esp+0x20]
    c.esp = c.esp + 0x8u;  // 004733C9 add esp, 0x08
    ua = c.edi; ub = c.eax;
    W32(c.esp + 0x54u, c.edx);  // 004733CE mov [esp+0x54], edx
    if (ua >= ub) {  // 004733D2 jb 0x004733EC
        c.eax = c.edi + 0x4u;  // 004733D4 lea eax, [edi+0x04]
        Push(c, c.eax);  // 004733D7 push eax
        c.ecx = c.edi + 0x1u;  // 004733D8 lea ecx, [edi+0x01]
        Push(c, c.ecx);  // 004733DB push ecx
        c.ecx = c.esp + 0x18u;  // 004733DC lea ecx, [esp+0x18]
        CallAt(c, 0x00015A90, 0x004733E5);  // 004733E0 call 0x00015A90
        c.edx = R32(c.esp + 0x10u);  // 004733E5 mov edx, [esp+0x10]
        c.esi = c.edx + c.edi * 4;  // 004733E9 lea esi, [edx+edi*4]
    }
    c.eax = R32(c.esi);  // 004733EC mov eax, [esi]
    Push(c, c.eax);  // 004733EE push eax
    c.ecx = c.esp + 0x90u;  // 004733EF lea ecx, [esp+0x90]
    Push(c, c.ecx);  // 004733F6 push ecx
    CallAt(c, R32(0x922B20u), 0x004733FD);  // 004733F7 call [0x00922B20]
    c.edx = R32(c.eax);  // 004733FD mov edx, [eax]
    c.esi = R32(0x921D04u);  // 004733FF mov esi, [0x00921D04]
    W32(c.esp + 0x48u, c.edx);  // 00473405 mov [esp+0x48], edx
    c.ecx = R32(c.eax + 0x4u);  // 00473409 mov ecx, [eax+0x04]
    W32(c.esp + 0x4Cu, c.ecx);  // 0047340C mov [esp+0x4C], ecx
    c.edx = R32(c.eax + 0x8u);  // 00473410 mov edx, [eax+0x08]
    c.esi = c.esi + 0x8C8u;  // 00473413 add esi, 0x8C8
    W32(c.esp + 0x50u, c.edx);  // 00473419 mov [esp+0x50], edx
    c.eax = R32(c.esi + 0x8u);  // 0047341D mov eax, [esi+0x08]
    c.esp = c.esp + 0x8u;  // 00473420 add esp, 0x08
    if (c.ebp >= c.eax) {  // 00473425 jb 0x00473436
        c.eax = c.ebp + 0x4u;  // 00473427 lea eax, [ebp+0x04]
        Push(c, c.eax);  // 0047342A push eax
        c.ecx = c.ebp + 0x1u;  // 0047342B lea ecx, [ebp+0x01]
        Push(c, c.ecx);  // 0047342E push ecx
        c.ecx = c.esi;  // 0047342F mov ecx, esi
        CallAt(c, 0x00015A90, 0x00473436);  // 00473431 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 00473436 mov eax, [esi]
    Push(c, 0x0u);  // 00473438 push 0x00
    c.edx = c.esp + 0x50u;  // 0047343A lea edx, [esp+0x50]
    Push(c, c.edx);  // 0047343E push edx
    c.eax = c.eax + c.ebx;  // 0047343F add eax, ebx
    c.eax = R32(c.eax);  // 00473441 mov eax, [eax]
    c.ecx = c.esp + 0x48u;  // 00473443 lea ecx, [esp+0x48]
    Push(c, c.ecx);  // 00473447 push ecx
    Push(c, c.eax);  // 00473448 push eax
    CallAt(c, R32(0x9226F8u), 0x0047344F);  // 00473449 call [0x009226F8]
    c.esp = c.esp + 0x10u;  // 0047344F add esp, 0x10
    if ((c.eax & 0xFF) != 0) goto loc_004732EF;  // 00473454 jnz 0x004732EF
    Push(c, 0x0u);  // 0047345A push 0x00
    CallAt(c, 0x0011E540, 0x00473461);  // 0047345C call 0x0011E540
    c.esp = c.esp + 0x4u;  // 00473461 add esp, 0x04
    goto loc_00473310;  // 00473464 jmp 0x00473310
loc_00473469:
    W32(c.esp + 0x1Cu, R32(c.esp + 0x1Cu) + 1u);  // 00473469 inc [esp+0x1C]
loc_0047346D:
    c.eax = R32(0x921D04u);  // 0047346D mov eax, [0x00921D04]
    c.ecx = R32(c.eax + 0x8D0u);  // 00473472 mov ecx, [eax+0x8D0]
    c.edx = 0u;  // 00473478 xor edx, edx
    c.ebp = c.ebp + 1u;  // 0047347A inc ebp
    SetLow8(c.edx, (int32_t(c.ebp) < int32_t(c.ecx)) ? 1u : 0u);  // 0047347D setl dl
    c.ecx = c.edx;  // 00473480 mov ecx, edx
    if (c.ecx != 0) goto loc_004730D2;  // 00473484 jnz 0x004730D2
loc_0047348A:
    Push(c, 0x0u);  // 0047348A push 0x00
    CallAt(c, 0x0011E540, 0x00473491);  // 0047348C call 0x0011E540
    c.edx = R32(c.esp + 0x20u);  // 00473491 mov edx, [esp+0x20]
    c.eax = 0u;  // 00473495 xor eax, eax
    c.esp = c.esp + 0x4u;  // 00473497 add esp, 0x04
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(0x4u)) ? 1u : 0u);  // 0047349D setl al
    if (c.eax != 0) goto loc_004730B0;  // 004734A2 jnz 0x004730B0
    W8(c.esp + 0xA0u, uint8_t((c.eax & 0xFF)));  // 004734A8 mov byte ptr [esp+0xA0], al
    c.eax = R32(c.esp + 0x28u);  // 004734AF mov eax, [esp+0x28]
    if (c.eax != 0) {  // 004734B5 jz 0x004734C0
        Push(c, c.eax);  // 004734B7 push eax
        CallAt(c, 0x002F5E10, 0x004734BD);  // 004734B8 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 004734BD add esp, 0x04
    }
    c.eax = R32(c.esp + 0x10u);  // 004734C0 mov eax, [esp+0x10]
    ua = c.eax;
    W32(c.esp + 0xA0u, 0xFFFFFFFFu);  // 004734C6 mov dword ptr [esp+0xA0], 0xFFFFFFFF
    if (ua == 0) goto loc_004734DC;  // 004734D1 jz 0x004734DC
    Push(c, c.eax);  // 004734D3 push eax
loc_004734D4:
    CallAt(c, 0x002F5E10, 0x004734D9);  // 004734D4 call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 004734D9 add esp, 0x04
loc_004734DC:
    c.ecx = R32(c.esp + 0x98u);  // 004734DC mov ecx, [esp+0x98]
    c.edi = Pop(c);  // 004734E3 pop edi
    c.esi = Pop(c);  // 004734E4 pop esi
    c.ebp = Pop(c);  // 004734E5 pop ebp
    W32(c.fs_base, c.ecx);  // 004734E6 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004734ED pop ebx
    c.esp = c.esp + 0x94u;  // 004734EE add esp, 0x94
    return Ret(c);  // 004734F4 ret
}

// BroLvl_oran_Hangar3Squad (0048ED30): calls the script interface's GScr_GetEntArray ("spawner_hanger3"), BroLvl_oran_MovePlayerViaScriptOrigin, the script interface's Player_Call24EBF0, BroLvl_oran_SpawnSquadMember ("bloomfield"), DynArray_Resize, BroLvl_oran_SpawnSquadMember ("kelly"), DynArray_Resize, BroLvl_oran_SpawnSquadMember ("red_shirt"), DynArray_Resize, BroLvl_oran_SpawnSquadMember ("red_shirt"), DynArray_Resize (2 times), ScrField_h6067ece3, the script interface's GScr_ZoneClearField34, the script interface's GScr_FindZone ("oran_zone06a"), the script interface's GameApi_SetFloat34AndBump, the script interface's GScr_FindZone ("oran_zone06b"), the script interface's GScr_ZoneClearField34, the script interface's GScr_FindZone ("oran_zone06c"), the script interface's GameApi_SetFloat34AndBump, the script interface's GScr_FindZone ("oran_zone06d"), the script interface's GameApi_SetFloat34AndBump, the script interface's GScr_FindZone ("oran_zone07"), the script interface's GameApi_SetFloat34AndBump, the script interface's GScr_FindZone ("oran_zone20a"), the script interface's GameApi_SetFloat34AndBump, the script interface's GScr_FindZone ("oran_zone08a"), the script interface's GameApi_SetFloat34AndBump, the script interface's GScr_GetNode ("targetname", "node_event4_hanger2_moveup_4_"), DynArray_Resize, the script interface's GScr_SetGoalPosFromNode, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_GetEntArray ("event4_hanger2_entities"), DynArray_Resize, the script interface's GScr_Delete, BroLvl_oran_StartOnce48DFD0, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetEntArray ("event4_buzz_target"), the script interface's GScr_FindZone ("oran_Vehicles", "stuka_d"), the script interface's GScr_SetModel, the script interface's GScr_PlaySound ("Vehicle_Explode"), Scr_Free; threads of BroLvl_oran_Event4StukaTaxi; in an SEH frame, its script strings released
void BroLvl_oran_Hangar3Squad(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0048ED30 push 0xFFFFFFFF
    Push(c, 0x34176Bu);  // 0048ED32 push 0x34176B
    c.eax = R32(c.fs_base);  // 0048ED37 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0048ED3D push eax
    W32(c.fs_base, c.esp);  // 0048ED3E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x28u;  // 0048ED45 sub esp, 0x28
    Push(c, c.ebx);  // 0048ED48 push ebx
    Push(c, c.ebp);  // 0048ED49 push ebp
    Push(c, c.esi);  // 0048ED4A push esi
    Push(c, c.edi);  // 0048ED4B push edi
    Push(c, 0x7FAD1Cu);  // 0048ED4C push 0x7FAD1C
    c.ecx = c.esp + 0x14u;  // 0048ED51 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0048ED5A);  // 0048ED55 call 0x0011EB50
    Push(c, 0x0u);  // 0048ED5A push 0x00
    Push(c, 0x0u);  // 0048ED5C push 0x00
    Push(c, 0x0u);  // 0048ED5E push 0x00
    c.eax = c.esp + 0x1Cu;  // 0048ED60 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0048ED64 push 0xD786B4C
    Push(c, c.eax);  // 0048ED69 push eax
    W32(c.esp + 0x54u, 0x0u);  // 0048ED6A mov dword ptr [esp+0x54], 0x00
    CallAt(c, R32(0x9221C4u), 0x0048ED78);  // 0048ED72 call [0x009221C4]
    c.ecx = R32(0x921D04u);  // 0048ED78 mov ecx, [0x00921D04]
    W32(c.ecx + 0x94Cu, c.eax);  // 0048ED7E mov [ecx+0x94C], eax
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 0048ED84 or ebp, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 0048ED87 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0048ED8A lea ecx, [esp+0x10]
    W32(c.esp + 0x40u, c.ebp);  // 0048ED8E mov [esp+0x40], ebp
    CallAt(c, 0x0011D640, 0x0048ED97);  // 0048ED92 call 0x0011D640
    LoadSS(c, 0, R32(0x7FAD18u));  // 0048ED97 movss xmm0, dword ptr [0x007FAD18]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0048ED9F movss [esp+0x2C], xmm0
    LoadSS(c, 0, R32(0x7FAD14u));  // 0048EDA5 movss xmm0, dword ptr [0x007FAD14]
    c.eax = R32(c.esp + 0x2Cu);  // 0048EDAD mov eax, [esp+0x2C]
    c.esp = c.esp - 0xCu;  // 0048EDB1 sub esp, 0x0C
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0048EDB4 movss [esp+0x3C], xmm0
    LoadSS(c, 0, R32(0x83EB64u));  // 0048EDBA movss xmm0, dword ptr [0x0083EB64]
    c.ecx = R32(c.esp + 0x3Cu);  // 0048EDC2 mov ecx, [esp+0x3C]
    c.edx = c.esp;  // 0048EDC6 mov edx, esp
    W32(c.edx, c.eax);  // 0048EDC8 mov [edx], eax
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0048EDCA movss [esp+0x40], xmm0
    c.eax = R32(c.esp + 0x40u);  // 0048EDD0 mov eax, [esp+0x40]
    W32(c.edx + 0x4u, c.ecx);  // 0048EDD4 mov [edx+0x04], ecx
    W32(c.edx + 0x8u, c.eax);  // 0048EDD7 mov [edx+0x08], eax
    CallAt(c, 0x0046A810, 0x0048EDDF);  // 0048EDDA call 0x0046A810
    c.xmm[0] = X86Xmm{};  // 0048EDDF xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x7FAD10u));  // 0048EDE2 movss xmm1, dword ptr [0x007FAD10]
    c.ecx = R32(0x921D04u);  // 0048EDEA mov ecx, [0x00921D04]
    c.edx = c.esp + 0x38u;  // 0048EDF0 lea edx, [esp+0x38]
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0048EDF4 movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[1].u[0]);  // 0048EDFA movss [esp+0x3C], xmm1
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0048EE00 movss [esp+0x40], xmm0
    c.eax = R32(c.ecx + 0x7F8u);  // 0048EE06 mov eax, [ecx+0x7F8]
    Push(c, c.edx);  // 0048EE0C push edx
    Push(c, c.eax);  // 0048EE0D push eax
    CallAt(c, R32(0x9227FCu), 0x0048EE14);  // 0048EE0E call [0x009227FC]
    LoadSS(c, 0, R32(0x7FAD18u));  // 0048EE14 movss xmm0, dword ptr [0x007FAD18]
    c.esp = c.esp + 0x8u;  // 0048EE1C add esp, 0x08
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0048EE1F movss [esp+0x38], xmm0
    LoadSS(c, 0, R32(0x7FAD0Cu));  // 0048EE25 movss xmm0, dword ptr [0x007FAD0C]
    c.ecx = R32(c.esp + 0x38u);  // 0048EE2D mov ecx, [esp+0x38]
    c.eax = c.esp;  // 0048EE31 mov eax, esp
    W32(c.eax, c.ecx);  // 0048EE33 mov [eax], ecx
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0048EE35 movss [esp+0x3C], xmm0
    LoadSS(c, 0, R32(0x83EB3Cu));  // 0048EE3B movss xmm0, dword ptr [0x0083EB3C]
    c.edx = R32(c.esp + 0x3Cu);  // 0048EE43 mov edx, [esp+0x3C]
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0048EE47 movss [esp+0x40], xmm0
    c.ecx = R32(c.esp + 0x40u);  // 0048EE4D mov ecx, [esp+0x40]
    Push(c, c.ecx);  // 0048EE51 push ecx
    W32(c.eax + 0x4u, c.edx);  // 0048EE52 mov [eax+0x04], edx
    W32(c.eax + 0x8u, c.ecx);  // 0048EE55 mov [eax+0x08], ecx
    W32(c.esp + 0x2Cu, c.esp);  // 0048EE58 mov [esp+0x2C], esp
    c.eax = c.esp;  // 0048EE5C mov eax, esp
    Push(c, c.ecx);  // 0048EE5E push ecx
    c.ecx = c.esp;  // 0048EE5F mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 0048EE61 mov [esp+0x30], esp
    Push(c, 0x7F602Cu);  // 0048EE65 push 0x7F602C
    W8(c.eax, uint8_t(0x0u));  // 0048EE6A mov byte ptr [eax], 0x00
    CallAt(c, 0x0011EB50, 0x0048EE72);  // 0048EE6D call 0x0011EB50
    c.edx = c.esp + 0x28u;  // 0048EE72 lea edx, [esp+0x28]
    Push(c, c.edx);  // 0048EE76 push edx
    CallAt(c, 0x004706B0, 0x0048EE7C);  // 0048EE77 call 0x004706B0
    c.esi = R32(0x921D04u);  // 0048EE7C mov esi, [0x00921D04]
    c.esi = c.esi + 0x8C8u;  // 0048EE82 add esi, 0x8C8
    c.edi = c.eax;  // 0048EE88 mov edi, eax
    c.eax = R32(c.esi + 0x8u);  // 0048EE8A mov eax, [esi+0x08]
    c.esp = c.esp + 0x18u;  // 0048EE8D add esp, 0x18
    if (int32_t(c.eax) == 0) {  // 0048EE92 jnbe 0x0048EE9F
        Push(c, 0x4u);  // 0048EE94 push 0x04
        Push(c, 0x1u);  // 0048EE96 push 0x01
        c.ecx = c.esi;  // 0048EE98 mov ecx, esi
        CallAt(c, 0x00015A90, 0x0048EE9F);  // 0048EE9A call 0x00015A90
    }
    c.eax = R32(c.edi);  // 0048EE9F mov eax, [edi]
    LoadSS(c, 0, R32(0x7FAD18u));  // 0048EEA1 movss xmm0, dword ptr [0x007FAD18]
    c.esi = R32(c.esi);  // 0048EEA9 mov esi, [esi]
    c.esp = c.esp - 0xCu;  // 0048EEAB sub esp, 0x0C
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0048EEAE movss [esp+0x38], xmm0
    LoadSS(c, 0, R32(0x7FAD08u));  // 0048EEB4 movss xmm0, dword ptr [0x007FAD08]
    c.edx = R32(c.esp + 0x38u);  // 0048EEBC mov edx, [esp+0x38]
    c.ecx = c.esp;  // 0048EEC0 mov ecx, esp
    W32(c.esi, c.eax);  // 0048EEC2 mov [esi], eax
    W32(c.ecx, c.edx);  // 0048EEC4 mov [ecx], edx
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0048EEC6 movss [esp+0x3C], xmm0
    c.eax = R32(c.esp + 0x3Cu);  // 0048EECC mov eax, [esp+0x3C]
    LoadSS(c, 0, R32(0x83EB3Cu));  // 0048EED0 movss xmm0, dword ptr [0x0083EB3C]
    W32(c.ecx + 0x4u, c.eax);  // 0048EED8 mov [ecx+0x04], eax
    Push(c, c.ecx);  // 0048EEDB push ecx
    W32(c.esp + 0x2Cu, c.esp);  // 0048EEDC mov [esp+0x2C], esp
    c.eax = c.esp;  // 0048EEE0 mov eax, esp
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0048EEE2 movss [esp+0x44], xmm0
    c.edx = R32(c.esp + 0x44u);  // 0048EEE8 mov edx, [esp+0x44]
    Push(c, c.ecx);  // 0048EEEC push ecx
    W32(c.ecx + 0x8u, c.edx);  // 0048EEED mov [ecx+0x08], edx
    c.ecx = c.esp;  // 0048EEF0 mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 0048EEF2 mov [esp+0x30], esp
    Push(c, 0x7F6024u);  // 0048EEF6 push 0x7F6024
    W8(c.eax, uint8_t(0x0u));  // 0048EEFB mov byte ptr [eax], 0x00
    CallAt(c, 0x0011EB50, 0x0048EF03);  // 0048EEFE call 0x0011EB50
    c.eax = c.esp + 0x28u;  // 0048EF03 lea eax, [esp+0x28]
    Push(c, c.eax);  // 0048EF07 push eax
    CallAt(c, 0x004706B0, 0x0048EF0D);  // 0048EF08 call 0x004706B0
    c.esi = R32(0x921D04u);  // 0048EF0D mov esi, [0x00921D04]
    c.esi = c.esi + 0x8C8u;  // 0048EF13 add esi, 0x8C8
    c.edi = c.eax;  // 0048EF19 mov edi, eax
    c.eax = R32(c.esi + 0x8u);  // 0048EF1B mov eax, [esi+0x08]
    c.esp = c.esp + 0x18u;  // 0048EF1E add esp, 0x18
    if (c.eax <= 0x1u) {  // 0048EF24 jnbe 0x0048EF31
        Push(c, 0x5u);  // 0048EF26 push 0x05
        Push(c, 0x2u);  // 0048EF28 push 0x02
        c.ecx = c.esi;  // 0048EF2A mov ecx, esi
        CallAt(c, 0x00015A90, 0x0048EF31);  // 0048EF2C call 0x00015A90
    }
    c.eax = R32(c.esi);  // 0048EF31 mov eax, [esi]
    c.ecx = R32(c.edi);  // 0048EF33 mov ecx, [edi]
    LoadSS(c, 0, R32(0x7FAD18u));  // 0048EF35 movss xmm0, dword ptr [0x007FAD18]
    c.eax = c.eax + 0x4u;  // 0048EF3D add eax, 0x04
    W32(c.eax, c.ecx);  // 0048EF40 mov [eax], ecx
    c.esp = c.esp - 0xCu;  // 0048EF42 sub esp, 0x0C
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0048EF45 movss [esp+0x38], xmm0
    LoadSS(c, 0, R32(0x7FAD04u));  // 0048EF4B movss xmm0, dword ptr [0x007FAD04]
    c.eax = R32(c.esp + 0x38u);  // 0048EF53 mov eax, [esp+0x38]
    c.edx = c.esp;  // 0048EF57 mov edx, esp
    W32(c.edx, c.eax);  // 0048EF59 mov [edx], eax
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0048EF5B movss [esp+0x3C], xmm0
    c.ecx = R32(c.esp + 0x3Cu);  // 0048EF61 mov ecx, [esp+0x3C]
    LoadSS(c, 0, R32(0x83EB3Cu));  // 0048EF65 movss xmm0, dword ptr [0x0083EB3C]
    Push(c, c.ecx);  // 0048EF6D push ecx
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0048EF6E movss [esp+0x44], xmm0
    c.eax = R32(c.esp + 0x44u);  // 0048EF74 mov eax, [esp+0x44]
    W32(c.edx + 0x4u, c.ecx);  // 0048EF78 mov [edx+0x04], ecx
    W32(c.esp + 0x2Cu, c.esp);  // 0048EF7B mov [esp+0x2C], esp
    W32(c.edx + 0x8u, c.eax);  // 0048EF7F mov [edx+0x08], eax
    c.eax = c.esp;  // 0048EF82 mov eax, esp
    Push(c, c.ecx);  // 0048EF84 push ecx
    c.ecx = c.esp;  // 0048EF85 mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 0048EF87 mov [esp+0x30], esp
    Push(c, 0x7F9690u);  // 0048EF8B push 0x7F9690
    W8(c.eax, uint8_t(0x0u));  // 0048EF90 mov byte ptr [eax], 0x00
    CallAt(c, 0x0011EB50, 0x0048EF98);  // 0048EF93 call 0x0011EB50
    c.ecx = c.esp + 0x28u;  // 0048EF98 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 0048EF9C push ecx
    CallAt(c, 0x004706B0, 0x0048EFA2);  // 0048EF9D call 0x004706B0
    c.esi = R32(0x921D04u);  // 0048EFA2 mov esi, [0x00921D04]
    c.esi = c.esi + 0x8C8u;  // 0048EFA8 add esi, 0x8C8
    c.edi = c.eax;  // 0048EFAE mov edi, eax
    c.eax = R32(c.esi + 0x8u);  // 0048EFB0 mov eax, [esi+0x08]
    c.esp = c.esp + 0x18u;  // 0048EFB3 add esp, 0x18
    ua = c.eax; ub = 0x2u;
    c.ebx = 0x3u;  // 0048EFB9 mov ebx, 0x03
    if (ua <= ub) {  // 0048EFBE jnbe 0x0048EFCA
        Push(c, 0x6u);  // 0048EFC0 push 0x06
        Push(c, c.ebx);  // 0048EFC2 push ebx
        c.ecx = c.esi;  // 0048EFC3 mov ecx, esi
        CallAt(c, 0x00015A90, 0x0048EFCA);  // 0048EFC5 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 0048EFCA mov esi, [esi]
    LoadSS(c, 0, R32(0x7FAD18u));  // 0048EFCC movss xmm0, dword ptr [0x007FAD18]
    c.edx = R32(c.edi);  // 0048EFD4 mov edx, [edi]
    c.esp = c.esp - 0xCu;  // 0048EFD6 sub esp, 0x0C
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0048EFD9 movss [esp+0x38], xmm0
    LoadSS(c, 0, R32(0x7FAD00u));  // 0048EFDF movss xmm0, dword ptr [0x007FAD00]
    c.ecx = R32(c.esp + 0x38u);  // 0048EFE7 mov ecx, [esp+0x38]
    c.eax = c.esp;  // 0048EFEB mov eax, esp
    W32(c.eax, c.ecx);  // 0048EFED mov [eax], ecx
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0048EFEF movss [esp+0x3C], xmm0
    LoadSS(c, 0, R32(0x83EB3Cu));  // 0048EFF5 movss xmm0, dword ptr [0x0083EB3C]
    c.esi = c.esi + 0x8u;  // 0048EFFD add esi, 0x08
    W32(c.esi, c.edx);  // 0048F000 mov [esi], edx
    c.edx = R32(c.esp + 0x3Cu);  // 0048F002 mov edx, [esp+0x3C]
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0048F006 movss [esp+0x40], xmm0
    c.ecx = R32(c.esp + 0x40u);  // 0048F00C mov ecx, [esp+0x40]
    Push(c, c.ecx);  // 0048F010 push ecx
    W32(c.eax + 0x4u, c.edx);  // 0048F011 mov [eax+0x04], edx
    W32(c.eax + 0x8u, c.ecx);  // 0048F014 mov [eax+0x08], ecx
    W32(c.esp + 0x2Cu, c.esp);  // 0048F017 mov [esp+0x2C], esp
    c.eax = c.esp;  // 0048F01B mov eax, esp
    Push(c, c.ecx);  // 0048F01D push ecx
    c.ecx = c.esp;  // 0048F01E mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 0048F020 mov [esp+0x30], esp
    Push(c, 0x7F9690u);  // 0048F024 push 0x7F9690
    W8(c.eax, uint8_t(0x0u));  // 0048F029 mov byte ptr [eax], 0x00
    CallAt(c, 0x0011EB50, 0x0048F031);  // 0048F02C call 0x0011EB50
    c.edx = c.esp + 0x28u;  // 0048F031 lea edx, [esp+0x28]
    Push(c, c.edx);  // 0048F035 push edx
    CallAt(c, 0x004706B0, 0x0048F03B);  // 0048F036 call 0x004706B0
    c.esi = R32(0x921D04u);  // 0048F03B mov esi, [0x00921D04]
    c.esi = c.esi + 0x8C8u;  // 0048F041 add esi, 0x8C8
    c.edi = c.eax;  // 0048F047 mov edi, eax
    c.eax = R32(c.esi + 0x8u);  // 0048F049 mov eax, [esi+0x08]
    c.esp = c.esp + 0x18u;  // 0048F04C add esp, 0x18
    if (c.eax <= c.ebx) {  // 0048F051 jnbe 0x0048F05E
        Push(c, 0x7u);  // 0048F053 push 0x07
        Push(c, 0x4u);  // 0048F055 push 0x04
        c.ecx = c.esi;  // 0048F057 mov ecx, esi
        CallAt(c, 0x00015A90, 0x0048F05E);  // 0048F059 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 0048F05E mov esi, [esi]
    c.eax = R32(c.edi);  // 0048F060 mov eax, [edi]
    c.esi = c.esi + 0xCu;  // 0048F062 add esi, 0x0C
    W32(c.esi, c.eax);  // 0048F065 mov [esi], eax
    c.eax = R32(0x921D04u);  // 0048F067 mov eax, [0x00921D04]
    c.ecx = R32(c.eax + 0x8D0u);  // 0048F06C mov ecx, [eax+0x8D0]
    c.edx = 0u;  // 0048F072 xor edx, edx
    c.esi = 0u;  // 0048F074 xor esi, esi
    SetLow8(c.edx, (int32_t(c.ecx) > 0) ? 1u : 0u);  // 0048F078 setnle dl
    c.ecx = c.edx;  // 0048F07B mov ecx, edx
    if (c.ecx == 0) goto loc_0048F0D9;  // 0048F07F jz 0x0048F0D9
loc_0048F081:
    c.edi = c.eax + 0x8C8u;  // 0048F081 lea edi, [eax+0x8C8]
    if (c.esi < R32(c.edi + 0x8u)) {  // 0048F08A jnb 0x0048F093
        c.eax = R32(c.edi);  // 0048F08C mov eax, [edi]
        c.ecx = c.eax + c.esi * 4;  // 0048F08E lea ecx, [eax+esi*4]
        goto loc_0048F0A7;  // 0048F091 jmp 0x0048F0A7
    }
    c.eax = c.esi + 0x1u;  // 0048F093 lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 0048F096 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 0048F099 push ecx
    Push(c, c.eax);  // 0048F09A push eax
    c.ecx = c.edi;  // 0048F09B mov ecx, edi
    CallAt(c, 0x00015A90, 0x0048F0A2);  // 0048F09D call 0x00015A90
    c.edx = R32(c.edi);  // 0048F0A2 mov edx, [edi]
    c.ecx = c.edx + c.esi * 4;  // 0048F0A4 lea ecx, [edx+esi*4]
loc_0048F0A7:
    Push(c, c.ecx);  // 0048F0A7 push ecx
    c.ecx = R32(c.ecx);  // 0048F0A8 mov ecx, [ecx]
    c.eax = c.esp;  // 0048F0AA mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0048F0AC mov [esp+0x20], esp
    W32(c.eax, c.ecx);  // 0048F0B0 mov [eax], ecx
    CallAt(c, 0x00191150, 0x0048F0B7);  // 0048F0B2 call 0x00191150
    W32(c.eax, 0x5u);  // 0048F0B7 mov dword ptr [eax], 0x05
    c.eax = R32(0x921D04u);  // 0048F0BD mov eax, [0x00921D04]
    c.ecx = R32(c.eax + 0x8D0u);  // 0048F0C2 mov ecx, [eax+0x8D0]
    c.esp = c.esp + 0x4u;  // 0048F0C8 add esp, 0x04
    c.edx = 0u;  // 0048F0CB xor edx, edx
    c.esi = c.esi + 1u;  // 0048F0CD inc esi
    SetLow8(c.edx, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 0048F0D0 setl dl
    c.ecx = c.edx;  // 0048F0D3 mov ecx, edx
    if (c.ecx != 0) goto loc_0048F081;  // 0048F0D7 jnz 0x0048F081
loc_0048F0D9:
    c.eax = R32(c.eax + 0x988u);  // 0048F0D9 mov eax, [eax+0x988]
    Push(c, c.eax);  // 0048F0DF push eax
    CallAt(c, R32(0x9224A8u), 0x0048F0E6);  // 0048F0E0 call [0x009224A8]
    c.esp = c.esp + 0x4u;  // 0048F0E6 add esp, 0x04
    Push(c, 0x7F95E4u);  // 0048F0E9 push 0x7F95E4
    c.ecx = c.esp + 0x14u;  // 0048F0EE lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0048F0F7);  // 0048F0F2 call 0x0011EB50
    c.eax = c.esp + 0x10u;  // 0048F0F7 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0048F0FB push eax
    W32(c.esp + 0x44u, 0x1u);  // 0048F0FC mov dword ptr [esp+0x44], 0x01
    CallAt(c, R32(0x922494u), 0x0048F10A);  // 0048F104 call [0x00922494]
    Push(c, 0xBF800000u);  // 0048F10A push 0xBF800000
    Push(c, c.eax);  // 0048F10F push eax
    CallAt(c, R32(0x9224A4u), 0x0048F116);  // 0048F110 call [0x009224A4]
    c.esp = c.esp + 0xCu;  // 0048F116 add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 0048F119 lea ecx, [esp+0x10]
    W32(c.esp + 0x40u, c.ebp);  // 0048F11D mov [esp+0x40], ebp
    CallAt(c, 0x0011D640, 0x0048F126);  // 0048F121 call 0x0011D640
    Push(c, 0x7F95F4u);  // 0048F126 push 0x7F95F4
    c.ecx = c.esp + 0x14u;  // 0048F12B lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0048F134);  // 0048F12F call 0x0011EB50
    c.ecx = c.esp + 0x10u;  // 0048F134 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0048F138 push ecx
    W32(c.esp + 0x44u, 0x2u);  // 0048F139 mov dword ptr [esp+0x44], 0x02
    CallAt(c, R32(0x922494u), 0x0048F147);  // 0048F141 call [0x00922494]
    Push(c, c.eax);  // 0048F147 push eax
    CallAt(c, R32(0x9224A8u), 0x0048F14E);  // 0048F148 call [0x009224A8]
    c.esp = c.esp + 0x8u;  // 0048F14E add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 0048F151 lea ecx, [esp+0x10]
    W32(c.esp + 0x40u, c.ebp);  // 0048F155 mov [esp+0x40], ebp
    CallAt(c, 0x0011D640, 0x0048F15E);  // 0048F159 call 0x0011D640
    Push(c, 0x7F95D4u);  // 0048F15E push 0x7F95D4
    c.ecx = c.esp + 0x14u;  // 0048F163 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0048F16C);  // 0048F167 call 0x0011EB50
    c.edx = c.esp + 0x10u;  // 0048F16C lea edx, [esp+0x10]
    Push(c, c.edx);  // 0048F170 push edx
    W32(c.esp + 0x44u, c.ebx);  // 0048F171 mov [esp+0x44], ebx
    CallAt(c, R32(0x922494u), 0x0048F17B);  // 0048F175 call [0x00922494]
    Push(c, 0x0u);  // 0048F17B push 0x00
    Push(c, c.eax);  // 0048F17D push eax
    CallAt(c, R32(0x9224A4u), 0x0048F184);  // 0048F17E call [0x009224A4]
    c.esp = c.esp + 0xCu;  // 0048F184 add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 0048F187 lea ecx, [esp+0x10]
    W32(c.esp + 0x40u, c.ebp);  // 0048F18B mov [esp+0x40], ebp
    CallAt(c, 0x0011D640, 0x0048F194);  // 0048F18F call 0x0011D640
    Push(c, 0x7F95C4u);  // 0048F194 push 0x7F95C4
    c.ecx = c.esp + 0x14u;  // 0048F199 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0048F1A2);  // 0048F19D call 0x0011EB50
    c.eax = c.esp + 0x10u;  // 0048F1A2 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0048F1A6 push eax
    W32(c.esp + 0x44u, 0x4u);  // 0048F1A7 mov dword ptr [esp+0x44], 0x04
    CallAt(c, R32(0x922494u), 0x0048F1B5);  // 0048F1AF call [0x00922494]
    Push(c, 0x0u);  // 0048F1B5 push 0x00
    Push(c, c.eax);  // 0048F1B7 push eax
    CallAt(c, R32(0x9224A4u), 0x0048F1BE);  // 0048F1B8 call [0x009224A4]
    c.esp = c.esp + 0xCu;  // 0048F1BE add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 0048F1C1 lea ecx, [esp+0x10]
    W32(c.esp + 0x40u, c.ebp);  // 0048F1C5 mov [esp+0x40], ebp
    CallAt(c, 0x0011D640, 0x0048F1CE);  // 0048F1C9 call 0x0011D640
    Push(c, 0x7F95B8u);  // 0048F1CE push 0x7F95B8
    c.ecx = c.esp + 0x14u;  // 0048F1D3 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0048F1DC);  // 0048F1D7 call 0x0011EB50
    c.ecx = c.esp + 0x10u;  // 0048F1DC lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0048F1E0 push ecx
    W32(c.esp + 0x44u, 0x5u);  // 0048F1E1 mov dword ptr [esp+0x44], 0x05
    CallAt(c, R32(0x922494u), 0x0048F1EF);  // 0048F1E9 call [0x00922494]
    Push(c, 0x0u);  // 0048F1EF push 0x00
    Push(c, c.eax);  // 0048F1F1 push eax
    CallAt(c, R32(0x9224A4u), 0x0048F1F8);  // 0048F1F2 call [0x009224A4]
    c.esp = c.esp + 0xCu;  // 0048F1F8 add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 0048F1FB lea ecx, [esp+0x10]
    W32(c.esp + 0x40u, c.ebp);  // 0048F1FF mov [esp+0x40], ebp
    CallAt(c, 0x0011D640, 0x0048F208);  // 0048F203 call 0x0011D640
    Push(c, 0x7F95A8u);  // 0048F208 push 0x7F95A8
    c.ecx = c.esp + 0x14u;  // 0048F20D lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0048F216);  // 0048F211 call 0x0011EB50
    c.edx = c.esp + 0x10u;  // 0048F216 lea edx, [esp+0x10]
    Push(c, c.edx);  // 0048F21A push edx
    W32(c.esp + 0x44u, 0x6u);  // 0048F21B mov dword ptr [esp+0x44], 0x06
    CallAt(c, R32(0x922494u), 0x0048F229);  // 0048F223 call [0x00922494]
    Push(c, 0x0u);  // 0048F229 push 0x00
    Push(c, c.eax);  // 0048F22B push eax
    CallAt(c, R32(0x9224A4u), 0x0048F232);  // 0048F22C call [0x009224A4]
    c.esp = c.esp + 0xCu;  // 0048F232 add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 0048F235 lea ecx, [esp+0x10]
    W32(c.esp + 0x40u, c.ebp);  // 0048F239 mov [esp+0x40], ebp
    CallAt(c, 0x0011D640, 0x0048F242);  // 0048F23D call 0x0011D640
    Push(c, 0x7F9578u);  // 0048F242 push 0x7F9578
    c.ecx = c.esp + 0x14u;  // 0048F247 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0048F250);  // 0048F24B call 0x0011EB50
    c.eax = c.esp + 0x10u;  // 0048F250 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0048F254 push eax
    W32(c.esp + 0x44u, 0x7u);  // 0048F255 mov dword ptr [esp+0x44], 0x07
    CallAt(c, R32(0x922494u), 0x0048F263);  // 0048F25D call [0x00922494]
    Push(c, 0x0u);  // 0048F263 push 0x00
    Push(c, c.eax);  // 0048F265 push eax
    CallAt(c, R32(0x9224A4u), 0x0048F26C);  // 0048F266 call [0x009224A4]
    c.esp = c.esp + 0xCu;  // 0048F26C add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 0048F26F lea ecx, [esp+0x10]
    W32(c.esp + 0x40u, c.ebp);  // 0048F273 mov [esp+0x40], ebp
    CallAt(c, 0x0011D640, 0x0048F27C);  // 0048F277 call 0x0011D640
    c.eax = R32(0x921D04u);  // 0048F27C mov eax, [0x00921D04]
    c.ecx = R32(c.eax + 0x8D0u);  // 0048F281 mov ecx, [eax+0x8D0]
    c.edx = 0u;  // 0048F287 xor edx, edx
    c.esi = 0u;  // 0048F289 xor esi, esi
    SetLow8(c.edx, (int32_t(c.ecx) > 0) ? 1u : 0u);  // 0048F28D setnle dl
    c.ecx = c.edx;  // 0048F290 mov ecx, edx
    if (c.ecx == 0) goto loc_0048F360;  // 0048F294 jz 0x0048F360
    SetLow8(c.ebx, 0x9u);  // 0048F29A mov bl, 0x09
    c.esp = c.esp;  // 0048F29C lea esp, [esp]
loc_0048F2A0:
    Push(c, 0x82DDA8u);  // 0048F2A0 push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 0048F2A5 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0048F2AE);  // 0048F2A9 call 0x0011EB50
    Push(c, c.esi);  // 0048F2AE push esi
    c.eax = c.esp + 0x20u;  // 0048F2AF lea eax, [esp+0x20]
    Push(c, 0x7FACE0u);  // 0048F2B3 push 0x7FACE0
    Push(c, c.eax);  // 0048F2B8 push eax
    W32(c.esp + 0x4Cu, 0x8u);  // 0048F2B9 mov dword ptr [esp+0x4C], 0x08
    CallAt(c, 0x0011A7D0, 0x0048F2C6);  // 0048F2C1 call 0x0011A7D0
    Push(c, 0x0u);  // 0048F2C6 push 0x00
    Push(c, 0x0u);  // 0048F2C8 push 0x00
    c.ecx = c.esp + 0x28u;  // 0048F2CA lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 0048F2CE push ecx
    Push(c, c.eax);  // 0048F2CF push eax
    W8(c.esp + 0x5Cu, uint8_t((c.ebx & 0xFF)));  // 0048F2D0 mov byte ptr [esp+0x5C], bl
    CallAt(c, R32(0x9221CCu), 0x0048F2DA);  // 0048F2D4 call [0x009221CC]
    c.esp = c.esp + 0x1Cu;  // 0048F2DA add esp, 0x1C
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x10u, c.eax);  // 0048F2DF mov [esp+0x10], eax
    if (ua == ub) {  // 0048F2E3 jnz 0x0048F2ED
        W32(c.esp + 0x10u, 0x0u);  // 0048F2E5 mov dword ptr [esp+0x10], 0x00
    }
    c.edi = R32(0x921D04u);  // 0048F2ED mov edi, [0x00921D04]
    c.eax = R32(c.edi + 0x8D0u);  // 0048F2F3 mov eax, [edi+0x8D0]
    c.edi = c.edi + 0x8C8u;  // 0048F2F9 add edi, 0x8C8
    if (c.esi >= c.eax) {  // 0048F301 jb 0x0048F312
        c.eax = c.esi + 0x4u;  // 0048F303 lea eax, [esi+0x04]
        Push(c, c.eax);  // 0048F306 push eax
        c.ecx = c.esi + 0x1u;  // 0048F307 lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 0048F30A push ecx
        c.ecx = c.edi;  // 0048F30B mov ecx, edi
        CallAt(c, 0x00015A90, 0x0048F312);  // 0048F30D call 0x00015A90
    }
    c.edx = R32(c.edi);  // 0048F312 mov edx, [edi]
    c.eax = c.edx + c.esi * 4;  // 0048F314 lea eax, [edx+esi*4]
    c.eax = R32(c.eax);  // 0048F317 mov eax, [eax]
    c.ecx = c.esp + 0x10u;  // 0048F319 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0048F31D push ecx
    Push(c, c.eax);  // 0048F31E push eax
    CallAt(c, R32(0x922688u), 0x0048F325);  // 0048F31F call [0x00922688]
    c.esp = c.esp + 0x8u;  // 0048F325 add esp, 0x08
    c.ecx = c.esp + 0x1Cu;  // 0048F328 lea ecx, [esp+0x1C]
    W8(c.esp + 0x40u, uint8_t(0x8u));  // 0048F32C mov byte ptr [esp+0x40], 0x08
    CallAt(c, 0x0011D640, 0x0048F336);  // 0048F331 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 0048F336 lea ecx, [esp+0x14]
    W32(c.esp + 0x40u, c.ebp);  // 0048F33A mov [esp+0x40], ebp
    CallAt(c, 0x0011D640, 0x0048F343);  // 0048F33E call 0x0011D640
    c.eax = R32(0x921D04u);  // 0048F343 mov eax, [0x00921D04]
    c.ecx = R32(c.eax + 0x8D0u);  // 0048F348 mov ecx, [eax+0x8D0]
    c.edx = 0u;  // 0048F34E xor edx, edx
    c.esi = c.esi + 1u;  // 0048F350 inc esi
    SetLow8(c.edx, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 0048F353 setl dl
    c.ecx = c.edx;  // 0048F356 mov ecx, edx
    if (c.ecx != 0) goto loc_0048F2A0;  // 0048F35A jnz 0x0048F2A0
loc_0048F360:
    c.esi = R32(c.eax + 0x4u);  // 0048F360 mov esi, [eax+0x04]
    Push(c, 0xCu);  // 0048F363 push 0x0C
    CallAt(c, R32(0x922928u), 0x0048F36B);  // 0048F365 call [0x00922928]
    c.edi = 0u;  // 0048F36B xor edi, edi
    c.esp = c.esp + 0x4u;  // 0048F36D add esp, 0x04
    if (c.eax != c.edi) {  // 0048F372 jz 0x0048F386
        W32(c.eax, 0x7F5BA0u);  // 0048F374 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x473AB0u);  // 0048F37A mov dword ptr [eax+0x04], 0x473AB0
        W32(c.eax + 0x8u, c.esi);  // 0048F381 mov [eax+0x08], esi
        goto loc_0048F388;  // 0048F384 jmp 0x0048F388
    }
    c.eax = 0u;  // 0048F386 xor eax, eax
loc_0048F388:
    Push(c, c.edi);  // 0048F388 push edi
    Push(c, c.eax);  // 0048F389 push eax
    Push(c, c.esi);  // 0048F38A push esi
    Push(c, c.edi);  // 0048F38B push edi
    Push(c, c.edi);  // 0048F38C push edi
    Push(c, c.edi);  // 0048F38D push edi
    CallAt(c, R32(0x92216Cu), 0x0048F394);  // 0048F38E call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0048F394 add esp, 0x18
    W32(c.esp + 0x20u, c.edi);  // 0048F397 mov [esp+0x20], edi
    W32(c.esp + 0x24u, c.edi);  // 0048F39B mov [esp+0x24], edi
    W32(c.esp + 0x28u, c.edi);  // 0048F39F mov [esp+0x28], edi
    Push(c, 0x7FACC8u);  // 0048F3A3 push 0x7FACC8
    c.ecx = c.esp + 0x18u;  // 0048F3A8 lea ecx, [esp+0x18]
    W32(c.esp + 0x44u, 0xAu);  // 0048F3AC mov dword ptr [esp+0x44], 0x0A
    CallAt(c, 0x0011EB50, 0x0048F3B9);  // 0048F3B4 call 0x0011EB50
    Push(c, c.edi);  // 0048F3B9 push edi
    c.ecx = c.esp + 0x24u;  // 0048F3BA lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0048F3BE push ecx
    c.eax = 0x2D36ED4Eu;  // 0048F3BF mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 0048F3C4 push eax
    c.edx = c.esp + 0x20u;  // 0048F3C5 lea edx, [esp+0x20]
    Push(c, c.edx);  // 0048F3C9 push edx
    W8(c.esp + 0x50u, uint8_t(0xBu));  // 0048F3CA mov byte ptr [esp+0x50], 0x0B
    CallAt(c, 0x0011F5D0, 0x0048F3D4);  // 0048F3CF call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 0048F3D4 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 0048F3D7 lea ecx, [esp+0x14]
    W8(c.esp + 0x40u, uint8_t(0xAu));  // 0048F3DB mov byte ptr [esp+0x40], 0x0A
    CallAt(c, 0x0011D640, 0x0048F3E5);  // 0048F3E0 call 0x0011D640
    c.eax = R32(c.esp + 0x28u);  // 0048F3E5 mov eax, [esp+0x28]
    c.ecx = 0u;  // 0048F3E9 xor ecx, ecx
    c.esi = 0u;  // 0048F3EB xor esi, esi
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.edi)) ? 1u : 0u);  // 0048F3EF setnle cl
    if (c.ecx == c.edi) goto loc_0048F437;  // 0048F3F4 jz 0x0048F437
loc_0048F3F6:
    if (c.esi < c.eax) {  // 0048F3F8 jnb 0x0048F403
        c.eax = R32(c.esp + 0x20u);  // 0048F3FA mov eax, [esp+0x20]
        c.eax = c.eax + c.esi * 4;  // 0048F3FE lea eax, [eax+esi*4]
        goto loc_0048F41B;  // 0048F401 jmp 0x0048F41B
    }
    c.eax = c.esi + 0x1u;  // 0048F403 lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 0048F406 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 0048F409 push ecx
    Push(c, c.eax);  // 0048F40A push eax
    c.ecx = c.esp + 0x28u;  // 0048F40B lea ecx, [esp+0x28]
    CallAt(c, 0x00015A90, 0x0048F414);  // 0048F40F call 0x00015A90
    c.edx = R32(c.esp + 0x20u);  // 0048F414 mov edx, [esp+0x20]
    c.eax = c.edx + c.esi * 4;  // 0048F418 lea eax, [edx+esi*4]
loc_0048F41B:
    c.eax = R32(c.eax);  // 0048F41B mov eax, [eax]
    Push(c, c.eax);  // 0048F41D push eax
    CallAt(c, R32(0x922540u), 0x0048F424);  // 0048F41E call [0x00922540]
    c.eax = R32(c.esp + 0x2Cu);  // 0048F424 mov eax, [esp+0x2C]
    c.esp = c.esp + 0x4u;  // 0048F428 add esp, 0x04
    c.esi = c.esi + 1u;  // 0048F42B inc esi
    c.ecx = 0u;  // 0048F42C xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.esi) < int32_t(c.eax)) ? 1u : 0u);  // 0048F430 setl cl
    if (c.ecx != c.edi) goto loc_0048F3F6;  // 0048F435 jnz 0x0048F3F6
loc_0048F437:
    CallAt(c, 0x0048E590, 0x0048F43C);  // 0048F437 call 0x0048E590
    c.eax = R32(0x921D04u);  // 0048F43C mov eax, [0x00921D04]
    if (c.eax != c.edi) {  // 0048F443 jz 0x0048F44A
        c.eax = c.eax + 0x4u;  // 0048F445 add eax, 0x04
        goto loc_0048F44C;  // 0048F448 jmp 0x0048F44C
    }
    c.eax = 0u;  // 0048F44A xor eax, eax
loc_0048F44C:
    c.esi = R32(c.eax);  // 0048F44C mov esi, [eax]
    Push(c, 0xCu);  // 0048F44E push 0x0C
    CallAt(c, R32(0x922928u), 0x0048F456);  // 0048F450 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0048F456 add esp, 0x04
    if (c.eax != c.edi) {  // 0048F45B jz 0x0048F46F
        W32(c.eax, 0x7F5BA0u);  // 0048F45D mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x48DB00u);  // 0048F463 mov dword ptr [eax+0x04], 0x48DB00
        W32(c.eax + 0x8u, c.esi);  // 0048F46A mov [eax+0x08], esi
        goto loc_0048F471;  // 0048F46D jmp 0x0048F471
    }
    c.eax = 0u;  // 0048F46F xor eax, eax
loc_0048F471:
    Push(c, c.edi);  // 0048F471 push edi
    Push(c, c.eax);  // 0048F472 push eax
    Push(c, c.esi);  // 0048F473 push esi
    Push(c, c.edi);  // 0048F474 push edi
    Push(c, c.edi);  // 0048F475 push edi
    Push(c, c.edi);  // 0048F476 push edi
    CallAt(c, R32(0x92216Cu), 0x0048F47D);  // 0048F477 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0048F47D add esp, 0x18
    Push(c, 0x7FACB4u);  // 0048F480 push 0x7FACB4
    c.ecx = c.esp + 0x18u;  // 0048F485 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0048F48E);  // 0048F489 call 0x0011EB50
    Push(c, c.edi);  // 0048F48E push edi
    Push(c, c.edi);  // 0048F48F push edi
    Push(c, c.edi);  // 0048F490 push edi
    c.eax = c.esp + 0x20u;  // 0048F491 lea eax, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 0048F495 push 0xD786B4C
    Push(c, c.eax);  // 0048F49A push eax
    W8(c.esp + 0x54u, uint8_t(0xCu));  // 0048F49B mov byte ptr [esp+0x54], 0x0C
    CallAt(c, R32(0x9221C4u), 0x0048F4A6);  // 0048F4A0 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0048F4A6 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 0048F4A9 lea ecx, [esp+0x14]
    c.esi = c.eax;  // 0048F4AD mov esi, eax
    W8(c.esp + 0x40u, uint8_t(0xAu));  // 0048F4AF mov byte ptr [esp+0x40], 0x0A
    CallAt(c, 0x0011D640, 0x0048F4B9);  // 0048F4B4 call 0x0011D640
    Push(c, 0x7F8DA8u);  // 0048F4B9 push 0x7F8DA8
    c.ecx = c.esp + 0x14u;  // 0048F4BE lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0048F4C7);  // 0048F4C2 call 0x0011EB50
    SetLow8(c.ebx, 0xDu);  // 0048F4C7 mov bl, 0x0D
    Push(c, 0x7FA5E8u);  // 0048F4C9 push 0x7FA5E8
    c.ecx = c.esp + 0x18u;  // 0048F4CE lea ecx, [esp+0x18]
    W8(c.esp + 0x44u, uint8_t((c.ebx & 0xFF)));  // 0048F4D2 mov byte ptr [esp+0x44], bl
    CallAt(c, 0x0011EB50, 0x0048F4DB);  // 0048F4D6 call 0x0011EB50
    c.ecx = c.esp + 0x10u;  // 0048F4DB lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0048F4DF push ecx
    W8(c.esp + 0x44u, uint8_t(0xEu));  // 0048F4E0 mov byte ptr [esp+0x44], 0x0E
    CallAt(c, R32(0x922494u), 0x0048F4EB);  // 0048F4E5 call [0x00922494]
    Push(c, c.eax);  // 0048F4EB push eax
    c.edx = c.esp + 0x1Cu;  // 0048F4EC lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0048F4F0 push edx
    Push(c, c.esi);  // 0048F4F1 push esi
    CallAt(c, R32(0x922548u), 0x0048F4F8);  // 0048F4F2 call [0x00922548]
    c.esp = c.esp + 0x10u;  // 0048F4F8 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 0048F4FB lea ecx, [esp+0x14]
    W8(c.esp + 0x40u, uint8_t((c.ebx & 0xFF)));  // 0048F4FF mov byte ptr [esp+0x40], bl
    CallAt(c, 0x0011D640, 0x0048F508);  // 0048F503 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0048F508 lea ecx, [esp+0x10]
    W8(c.esp + 0x40u, uint8_t(0xAu));  // 0048F50C mov byte ptr [esp+0x40], 0x0A
    CallAt(c, 0x0011D640, 0x0048F516);  // 0048F511 call 0x0011D640
    Push(c, 0x7F8DECu);  // 0048F516 push 0x7F8DEC
    c.ecx = c.esp + 0x1Cu;  // 0048F51B lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0048F524);  // 0048F51F call 0x0011EB50
    Push(c, 0x0u);  // 0048F524 push 0x00
    Push(c, 0x0u);  // 0048F526 push 0x00
    Push(c, 0x0u);  // 0048F528 push 0x00
    c.eax = c.esp + 0x24u;  // 0048F52A lea eax, [esp+0x24]
    Push(c, c.eax);  // 0048F52E push eax
    Push(c, c.esi);  // 0048F52F push esi
    W8(c.esp + 0x54u, uint8_t(0xFu));  // 0048F530 mov byte ptr [esp+0x54], 0x0F
    CallAt(c, R32(0x9221DCu), 0x0048F53B);  // 0048F535 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0048F53B add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 0048F53E lea ecx, [esp+0x18]
    W8(c.esp + 0x40u, uint8_t(0xAu));  // 0048F542 mov byte ptr [esp+0x40], 0x0A
    CallAt(c, 0x0011D640, 0x0048F54C);  // 0048F547 call 0x0011D640
    c.eax = R32(c.esp + 0x20u);  // 0048F54C mov eax, [esp+0x20]
    ua = c.eax;
    W32(c.esp + 0x40u, c.ebp);  // 0048F552 mov [esp+0x40], ebp
    if (ua != 0) {  // 0048F556 jz 0x0048F561
        Push(c, c.eax);  // 0048F558 push eax
        CallAt(c, 0x002F5E10, 0x0048F55E);  // 0048F559 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0048F55E add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x38u);  // 0048F561 mov ecx, [esp+0x38]
    c.edi = Pop(c);  // 0048F565 pop edi
    c.esi = Pop(c);  // 0048F566 pop esi
    c.ebp = Pop(c);  // 0048F567 pop ebp
    W32(c.fs_base, c.ecx);  // 0048F568 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0048F56F pop ebx
    c.esp = c.esp + 0x34u;  // 0048F570 add esp, 0x34
    return Ret(c);  // 0048F573 ret
}

// BroLvl_oran_EndOn_FD2768EA_IsSet_ORAN_targetname (0048F680): calls the script interface's Scr_EndOn (2 times), ScrField_FD2768EA_IsSet_ORAN, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, DynArray_ReserveIntNeg1_PROLOGUE, ScrCall_ScrVehNode_GetTarget, ScrCall_ScrVehNode_GetTarget ("targetname"), the script interface's GScr_GetVehicleNode, DynArray_ReserveIntNeg1_PROLOGUE, ScrCall_ScrVehNode_GetScriptNoteworthy, DynArray_ReserveIntNeg1_PROLOGUE, the script interface's GScr_Vehicle_SetWaitNode, Scr_WaitTill, DynArray_ReserveIntNeg1_PROLOGUE, ScrCall_ScrVehNode_GetScriptNoteworthy, Scr_HashScriptString, ScrField_Default_59CB9DD1, BroLvl_oran_WaitTill_4716F0, BroLvl_oran_SetFieldB8826C68ByKind, Scr_StartThreadFunctor1, Scr_WaitTill, BroLvl_oran_WaitTill_4716F0, ScrField_Default_59CB9DD1, BroLvl_prologue_DynArrayIntNeg1_At, ScrObj_GetField_AECB47FD, Scr_StartThreadFunctor1, BroLvl_prologue_DynArrayIntNeg1_At, ScrObj_GetField_AECB47FD, Scr_StartThread_ent_i_PROLOGUE, ScrCall_GScr_GetEntArray ("target_mg2_1"), Scr_StartThread_ent_ent_f_f_PROLOGUE, Scr_StartThread_ent_ent_PROLOGUE, ScrIface_Call1D0 ("targetname", "event1_stuka_bomb_convoy"), BroLvl_oran_Call48E320_B ("stuka"), ScrObj_SetString_B54 ("stuka_bomber"), Scr_StartThreadFunctor1, ScrIface_Call1D0 ("targetname", "downed_stuka_start"), BroLvl_oran_Call48E320_B ("stuka"), ScrObj_SetString_B54 ("downed_stuka"), Scr_StartThread_ent_str_f_ORAN_4B0950 ("event1_panzerchreck2"), the script interface's Scr_QueueNotify, BroLvl_oran_FindVehicleByTargetname ("convoy0"), the script interface's Scr_QueueNotify (2 times), ScrField_Default_59CB9DD1, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThreadWait, Scr_Free (notify hashes 0xFFFFFFFF, 0xA44F8D6B, 0xFD2768EA, 0x89CBC466, 0x4BEBC305, 0x485DE552); sets to 1 the bytes +0x80, +0x7C of an object it holds (the level object for a notify); threads of BroLvl_oran_NewtonSniperShot, BroLvl_oran_Mg2Destroyed, BroLvl_oran_StukaBomberFlyby, BroLvl_oran_DownedStuka, BroScr_SpawnerGroupManagerCall_2, BroLvl_oran_Event2TowerPanzerGuy, BroLvl_oran_Event2GateExplode; in an SEH frame, its script strings released
void BroLvl_oran_EndOn_FD2768EA_IsSet_ORAN_targetname(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 0048F680 mov eax, fs:[0x00000000]
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0048F686 mov cl, byte ptr [0x00922ED0]
    Push(c, 0xFFFFFFFFu);  // 0048F68C push 0xFFFFFFFF
    Push(c, 0x3417D5u);  // 0048F68E push 0x3417D5
    Push(c, c.eax);  // 0048F693 push eax
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x14u)));  // 0048F694 mov al, byte ptr [esp+0x14]
    W32(c.fs_base, c.esp);  // 0048F698 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x64u;  // 0048F69F sub esp, 0x64
    Push(c, c.ebx);  // 0048F6A2 push ebx
    Push(c, c.ebp);  // 0048F6A3 push ebp
    c.ebp = R32(c.esp + 0x7Cu);  // 0048F6A4 mov ebp, [esp+0x7C]
    Push(c, c.esi);  // 0048F6A8 push esi
    Push(c, c.edi);  // 0048F6A9 push edi
    c.edi = 0u;  // 0048F6AA xor edi, edi
    if ((c.eax & 0xFF) == (c.ecx & 0xFF)) goto loc_0048F6C3;  // 0048F6AE jz 0x0048F6C3
    if ((c.eax & 0xFF) == 0) goto loc_0048F6C3;  // 0048F6B2 jz 0x0048F6C3
    Push(c, 0x6730AE8u);  // 0048F6B4 push 0x6730AE8
    Push(c, c.ebp);  // 0048F6B9 push ebp
    CallAt(c, R32(0x922188u), 0x0048F6C0);  // 0048F6BA call [0x00922188]
    c.esp = c.esp + 0x8u;  // 0048F6C0 add esp, 0x08
loc_0048F6C3:
    Push(c, 0xA44F8D6Bu);  // 0048F6C3 push 0xA44F8D6B
    Push(c, c.ebp);  // 0048F6C8 push ebp
    CallAt(c, R32(0x922188u), 0x0048F6CF);  // 0048F6C9 call [0x00922188]
    c.esp = c.esp + 0x4u;  // 0048F6CF add esp, 0x04
    c.eax = c.esp;  // 0048F6D2 mov eax, esp
    W32(c.esp + 0x8Cu, c.esp);  // 0048F6D4 mov [esp+0x8C], esp
    c.esi = c.esp + 0x8Cu;  // 0048F6DB lea esi, [esp+0x8C]
    W32(c.eax, c.ebp);  // 0048F6E2 mov [eax], ebp
    CallAt(c, 0x00470230, 0x0048F6E9);  // 0048F6E4 call 0x00470230
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0048F6E9 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 0048F6EB add esp, 0x04
    if ((c.ecx & 0xFF) == 0) goto loc_0048FFED;  // 0048F6F0 jz 0x0048FFED
    Push(c, c.ebp);  // 0048F6F6 push ebp
    CallAt(c, 0x0011DB20, 0x0048F6FC);  // 0048F6F7 call 0x0011DB20
    c.esi = c.eax;  // 0048F6FC mov esi, eax
    c.esp = c.esp + 0x4u;  // 0048F6FE add esp, 0x04
    if (c.esi == c.edi) {  // 0048F703 jnz 0x0048F70A
        c.esi = 0x922E94u;  // 0048F705 mov esi, 0x922E94
    }
    Push(c, 0xFD2768EAu);  // 0048F70A push 0xFD2768EA
    c.ecx = c.esi;  // 0048F70F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0048F716);  // 0048F711 call 0x0011DB70
    if (c.eax == c.edi) {  // 0048F718 jnz 0x0048F728
        Push(c, 0xFFFFFFFFu);  // 0048F71A push 0xFFFFFFFF
        Push(c, 0xFD2768EAu);  // 0048F71C push 0xFD2768EA
        c.ecx = c.esi;  // 0048F721 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0048F728);  // 0048F723 call 0x0011EA10
    }
    c.esi = R32(c.eax);  // 0048F728 mov esi, [eax]
    W32(c.esp + 0x88u, c.esi);  // 0048F72A mov [esp+0x88], esi
    W32(c.esp + 0x68u, c.edi);  // 0048F731 mov [esp+0x68], edi
    W32(c.esp + 0x6Cu, c.edi);  // 0048F735 mov [esp+0x6C], edi
    W32(c.esp + 0x70u, c.edi);  // 0048F739 mov [esp+0x70], edi
    ua = c.esi; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x7Cu, c.edi);  // 0048F740 mov [esp+0x7C], edi
    if (ua == ub) goto loc_0048F81A;  // 0048F744 jz 0x0048F81A
    c.ebp = 0u;  // 0048F74A xor ebp, ebp
    c.edi = 0x1u;  // 0048F74C mov edi, 0x01
loc_0048F751:
    c.ecx = R32(c.esp + 0x70u);  // 0048F751 mov ecx, [esp+0x70]
    c.eax = c.edi - 0x1u;  // 0048F755 lea eax, [edi-0x01]
    if (c.eax < c.ecx) {  // 0048F75A jnb 0x0048F765
        c.ecx = R32(c.esp + 0x68u);  // 0048F75C mov ecx, [esp+0x68]
        c.eax = c.ecx + c.ebp * 1;  // 0048F760 lea eax, [ecx+ebp*1]
        goto loc_0048F779;  // 0048F763 jmp 0x0048F779
    }
    c.edx = c.edi + 0x3u;  // 0048F765 lea edx, [edi+0x03]
    Push(c, c.edx);  // 0048F768 push edx
    Push(c, c.edi);  // 0048F769 push edi
    c.ecx = c.esp + 0x70u;  // 0048F76A lea ecx, [esp+0x70]
    CallAt(c, 0x0045C4A0, 0x0048F773);  // 0048F76E call 0x0045C4A0
    c.eax = R32(c.esp + 0x68u);  // 0048F773 mov eax, [esp+0x68]
    c.eax = c.eax + c.ebp;  // 0048F777 add eax, ebp
loc_0048F779:
    c.ecx = c.esp + 0x24u;  // 0048F779 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0048F77D push ecx
    c.ecx = c.esp + 0x8Cu;  // 0048F77E lea ecx, [esp+0x8C]
    W32(c.eax, c.esi);  // 0048F785 mov [eax], esi
    c.edi = c.edi + 1u;  // 0048F787 inc edi
    c.ebp = c.ebp + 0x4u;  // 0048F788 add ebp, 0x04
    CallAt(c, 0x00119BE0, 0x0048F790);  // 0048F78B call 0x00119BE0
    ua = R32(c.eax); ub = 0x0u;
    c.ecx = c.esp + 0x24u;  // 0048F793 lea ecx, [esp+0x24]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 0048F797 setnz bl
    CallAt(c, 0x0011D640, 0x0048F79F);  // 0048F79A call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 0048F7A1 jz 0x0048F813
        Push(c, 0x82DDA8u);  // 0048F7A3 push 0x82DDA8
        c.ecx = c.esp + 0x14u;  // 0048F7A8 lea ecx, [esp+0x14]
        CallAt(c, 0x0011EB50, 0x0048F7B1);  // 0048F7AC call 0x0011EB50
        c.edx = c.esp + 0x20u;  // 0048F7B1 lea edx, [esp+0x20]
        Push(c, c.edx);  // 0048F7B5 push edx
        c.ecx = c.esp + 0x8Cu;  // 0048F7B6 lea ecx, [esp+0x8C]
        W8(c.esp + 0x80u, uint8_t(0x1u));  // 0048F7BD mov byte ptr [esp+0x80], 0x01
        CallAt(c, 0x00119BE0, 0x0048F7CA);  // 0048F7C5 call 0x00119BE0
        Push(c, 0x0u);  // 0048F7CA push 0x00
        Push(c, 0x0u);  // 0048F7CC push 0x00
        c.ecx = c.esp + 0x18u;  // 0048F7CE lea ecx, [esp+0x18]
        Push(c, c.ecx);  // 0048F7D2 push ecx
        Push(c, c.eax);  // 0048F7D3 push eax
        W8(c.esp + 0x8Cu, uint8_t(0x2u));  // 0048F7D4 mov byte ptr [esp+0x8C], 0x02
        CallAt(c, R32(0x9221D0u), 0x0048F7E2);  // 0048F7DC call [0x009221D0]
        c.esi = c.eax;  // 0048F7E2 mov esi, eax
        c.esp = c.esp + 0x10u;  // 0048F7E4 add esp, 0x10
        c.ecx = c.esp + 0x20u;  // 0048F7E7 lea ecx, [esp+0x20]
        W32(c.esp + 0x88u, c.esi);  // 0048F7EB mov [esp+0x88], esi
        W8(c.esp + 0x7Cu, uint8_t(0x1u));  // 0048F7F2 mov byte ptr [esp+0x7C], 0x01
        CallAt(c, 0x0011D640, 0x0048F7FC);  // 0048F7F7 call 0x0011D640
        c.ecx = c.esp + 0x10u;  // 0048F7FC lea ecx, [esp+0x10]
        W8(c.esp + 0x7Cu, uint8_t(0x0u));  // 0048F800 mov byte ptr [esp+0x7C], 0x00
        CallAt(c, 0x0011D640, 0x0048F80A);  // 0048F805 call 0x0011D640
        if (c.esi != 0xFFFFFFFFu) goto loc_0048F751;  // 0048F80D jnz 0x0048F751
    }
    c.ebp = R32(c.esp + 0x84u);  // 0048F813 mov ebp, [esp+0x84]
loc_0048F81A:
    c.edx = R32(c.esp + 0x70u);  // 0048F81A mov edx, [esp+0x70]
    c.eax = 0u;  // 0048F81E xor eax, eax
    c.edi = 0u;  // 0048F820 xor edi, edi
    SetLow8(c.eax, (int32_t(c.edx) > 0) ? 1u : 0u);  // 0048F824 setnle al
    if (c.eax == 0) goto loc_0048FF97;  // 0048F829 jz 0x0048FF97
loc_0048F830:
    if (c.edi >= R32(c.esp + 0x70u)) {  // 0048F834 jb 0x0048F847
        c.eax = c.edi + 0x1u;  // 0048F836 lea eax, [edi+0x01]
        c.ecx = c.eax + 0x3u;  // 0048F839 lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 0048F83C push ecx
        Push(c, c.eax);  // 0048F83D push eax
        c.ecx = c.esp + 0x70u;  // 0048F83E lea ecx, [esp+0x70]
        CallAt(c, 0x0045C4A0, 0x0048F847);  // 0048F842 call 0x0045C4A0
    }
    c.edx = R32(c.esp + 0x68u);  // 0048F847 mov edx, [esp+0x68]
    c.esi = c.edx + c.edi * 4;  // 0048F84B lea esi, [edx+edi*4]
    c.eax = c.esp + 0x28u;  // 0048F84E lea eax, [esp+0x28]
    c.ecx = c.esi;  // 0048F852 mov ecx, esi
    Push(c, c.eax);  // 0048F854 push eax
    CallAt(c, 0x00119C90, 0x0048F85A);  // 0048F855 call 0x00119C90
    ua = R32(c.eax); ub = 0x0u;
    c.ecx = c.esp + 0x28u;  // 0048F85D lea ecx, [esp+0x28]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 0048F861 setnz bl
    CallAt(c, 0x0011D640, 0x0048F869);  // 0048F864 call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_0048FF83;  // 0048F86B jz 0x0048FF83
    if (c.edi >= R32(c.esp + 0x70u)) {  // 0048F875 jb 0x0048F88F
        c.eax = c.edi + 0x1u;  // 0048F877 lea eax, [edi+0x01]
        c.ecx = c.eax + 0x3u;  // 0048F87A lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 0048F87D push ecx
        Push(c, c.eax);  // 0048F87E push eax
        c.ecx = c.esp + 0x70u;  // 0048F87F lea ecx, [esp+0x70]
        CallAt(c, 0x0045C4A0, 0x0048F888);  // 0048F883 call 0x0045C4A0
        c.edx = R32(c.esp + 0x68u);  // 0048F888 mov edx, [esp+0x68]
        c.esi = c.edx + c.edi * 4;  // 0048F88C lea esi, [edx+edi*4]
    }
    c.eax = c.esi;  // 0048F88F mov eax, esi
    Push(c, c.eax);  // 0048F891 push eax
    Push(c, c.ebp);  // 0048F892 push ebp
    CallAt(c, R32(0x922888u), 0x0048F899);  // 0048F893 call [0x00922888]
    c.esp = c.esp + 0x8u;  // 0048F899 add esp, 0x08
    c.eax = 0x1EAC1477u;  // 0048F89C mov eax, 0x1EAC1477
    Push(c, c.eax);  // 0048F8A1 push eax
    Push(c, c.ecx);  // 0048F8A2 push ecx
    c.eax = c.esp;  // 0048F8A3 mov eax, esp
    W32(c.esp + 0x4Cu, c.esp);  // 0048F8A5 mov [esp+0x4C], esp
    W32(c.eax, c.ebp);  // 0048F8A9 mov [eax], ebp
    CallAt(c, 0x0011E570, 0x0048F8B0);  // 0048F8AB call 0x0011E570
    c.eax = R32(c.esp + 0x78u);  // 0048F8B0 mov eax, [esp+0x78]
    c.esp = c.esp + 0x8u;  // 0048F8B4 add esp, 0x08
    if (c.edi >= c.eax) {  // 0048F8B9 jb 0x0048F8D3
        c.eax = c.edi + 0x1u;  // 0048F8BB lea eax, [edi+0x01]
        c.ecx = c.eax + 0x3u;  // 0048F8BE lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 0048F8C1 push ecx
        Push(c, c.eax);  // 0048F8C2 push eax
        c.ecx = c.esp + 0x70u;  // 0048F8C3 lea ecx, [esp+0x70]
        CallAt(c, 0x0045C4A0, 0x0048F8CC);  // 0048F8C7 call 0x0045C4A0
        c.edx = R32(c.esp + 0x68u);  // 0048F8CC mov edx, [esp+0x68]
        c.esi = c.edx + c.edi * 4;  // 0048F8D0 lea esi, [edx+edi*4]
    }
    c.eax = c.esp + 0x2Cu;  // 0048F8D3 lea eax, [esp+0x2C]
    Push(c, c.eax);  // 0048F8D7 push eax
    c.ecx = c.esi;  // 0048F8D8 mov ecx, esi
    CallAt(c, 0x00119C90, 0x0048F8DF);  // 0048F8DA call 0x00119C90
    Push(c, c.eax);  // 0048F8DF push eax
    c.ecx = c.esp + 0x54u;  // 0048F8E0 lea ecx, [esp+0x54]
    Push(c, c.ecx);  // 0048F8E4 push ecx
    W8(c.esp + 0x84u, uint8_t(0x8u));  // 0048F8E5 mov byte ptr [esp+0x84], 0x08
    CallAt(c, 0x0011D8B0, 0x0048F8F2);  // 0048F8ED call 0x0011D8B0
    c.esi = R32(c.eax);  // 0048F8F2 mov esi, [eax]
    c.esp = c.esp + 0x8u;  // 0048F8F4 add esp, 0x08
    c.ecx = c.esp + 0x2Cu;  // 0048F8F7 lea ecx, [esp+0x2C]
    W8(c.esp + 0x7Cu, uint8_t(0x0u));  // 0048F8FB mov byte ptr [esp+0x7C], 0x00
    CallAt(c, 0x0011D640, 0x0048F905);  // 0048F900 call 0x0011D640
    if (c.esi == 0x59C7EF00u) {  // 0048F90B jnz 0x0048F926
        Push(c, c.ecx);  // 0048F90D push ecx
        c.eax = c.esp;  // 0048F90E mov eax, esp
        W32(c.esp + 0x48u, c.esp);  // 0048F910 mov [esp+0x48], esp
        W32(c.eax, c.ebp);  // 0048F914 mov [eax], ebp
        CallAt(c, 0x00129400, 0x0048F91B);  // 0048F916 call 0x00129400
        W32(c.eax, 0x3798B4u);  // 0048F91B mov dword ptr [eax], 0x3798B4
        goto loc_0048FF80;  // 0048F921 jmp 0x0048FF80
    }
    if (c.esi == 0x391BE7FFu) {  // 0048F92C jnz 0x0048F934
        Push(c, c.ecx);  // 0048F92E push ecx
        goto loc_0048FA03;  // 0048F92F jmp 0x0048FA03
    }
    if (c.esi == 0xF02B85DAu) goto loc_0048FF6C;  // 0048F93A jz 0x0048FF6C
    if (c.esi == 0x7FDD881Au) goto loc_0048FF6C;  // 0048F946 jz 0x0048FF6C
    if (c.esi == 0xADC6C4F7u) {  // 0048F952 jnz 0x0048F967
        Push(c, c.ecx);  // 0048F954 push ecx
        c.eax = c.esp;  // 0048F955 mov eax, esp
        W32(c.esp + 0x48u, c.esp);  // 0048F957 mov [esp+0x48], esp
        W32(c.eax, c.ebp);  // 0048F95B mov [eax], ebp
        CallAt(c, 0x004716F0, 0x0048F962);  // 0048F95D call 0x004716F0
        goto loc_0048FF80;  // 0048F962 jmp 0x0048FF80
    }
    if (c.esi != 0xF9E5788Du) goto loc_0048F98B;  // 0048F96D jnz 0x0048F98B
    c.eax = 0x6279A34u;  // 0048F96F mov eax, 0x6279A34
loc_0048F974:
    Push(c, c.eax);  // 0048F974 push eax
    Push(c, c.ecx);  // 0048F975 push ecx
    c.eax = c.esp;  // 0048F976 mov eax, esp
    W32(c.esp + 0x4Cu, c.esp);  // 0048F978 mov [esp+0x4C], esp
    W32(c.eax, c.ebp);  // 0048F97C mov [eax], ebp
    CallAt(c, 0x0046EAB0, 0x0048F983);  // 0048F97E call 0x0046EAB0
    c.esp = c.esp + 0x8u;  // 0048F983 add esp, 0x08
    goto loc_0048FF83;  // 0048F986 jmp 0x0048FF83
loc_0048F98B:
    if (c.esi == 0x389B536Bu) {  // 0048F991 jnz 0x0048F99A
        c.eax = 0xC0C70454u;  // 0048F993 mov eax, 0xC0C70454
        goto loc_0048F974;  // 0048F998 jmp 0x0048F974
    }
    if (c.esi != 0x1BCB12F9u) goto loc_0048FA1B;  // 0048F9A0 jnz 0x0048FA1B
    c.ecx = R32(0x921D04u);  // 0048F9A2 mov ecx, [0x00921D04]
    if (c.ecx != 0) {  // 0048F9AA jz 0x0048F9B1
        c.ecx = c.ecx + 0x4u;  // 0048F9AC add ecx, 0x04
        goto loc_0048F9B3;  // 0048F9AF jmp 0x0048F9B3
    }
    c.ecx = 0u;  // 0048F9B1 xor ecx, ecx
loc_0048F9B3:
    c.edx = R32(c.ecx);  // 0048F9B3 mov edx, [ecx]
    Push(c, c.ecx);  // 0048F9B5 push ecx
    c.eax = c.esp;  // 0048F9B6 mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 0048F9B8 mov [esp+0x48], esp
    Push(c, 0x4837C0u);  // 0048F9BC push 0x4837C0
    Push(c, 0x0u);  // 0048F9C1 push 0x00
    Push(c, 0x0u);  // 0048F9C3 push 0x00
    Push(c, 0x0u);  // 0048F9C5 push 0x00
    Push(c, 0x0u);  // 0048F9C7 push 0x00
    W32(c.eax, c.edx);  // 0048F9C9 mov [eax], edx
    CallAt(c, 0x0011A910, 0x0048F9D0);  // 0048F9CB call 0x0011A910
    c.esp = c.esp + 0x18u;  // 0048F9D0 add esp, 0x18
    c.eax = 0x385D90u;  // 0048F9D3 mov eax, 0x385D90
    Push(c, c.eax);  // 0048F9D8 push eax
    Push(c, c.ecx);  // 0048F9D9 push ecx
    c.ecx = R32(0x921D04u);  // 0048F9DA mov ecx, [0x00921D04]
    c.edx = R32(c.ecx + 0x9BCu);  // 0048F9E0 mov edx, [ecx+0x9BC]
    c.eax = c.esp;  // 0048F9E6 mov eax, esp
    W32(c.esp + 0x4Cu, c.esp);  // 0048F9E8 mov [esp+0x4C], esp
    W32(c.eax, c.edx);  // 0048F9EC mov [eax], edx
    CallAt(c, 0x0011E570, 0x0048F9F3);  // 0048F9EE call 0x0011E570
    c.esp = c.esp + 0x4u;  // 0048F9F3 add esp, 0x04
    c.eax = c.esp;  // 0048F9F6 mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 0048F9F8 mov [esp+0x48], esp
    W32(c.eax, c.ebp);  // 0048F9FC mov [eax], ebp
    CallAt(c, 0x004716F0, 0x0048FA03);  // 0048F9FE call 0x004716F0
loc_0048FA03:
    c.eax = c.esp;  // 0048FA03 mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 0048FA05 mov [esp+0x48], esp
    W32(c.eax, c.ebp);  // 0048FA09 mov [eax], ebp
    CallAt(c, 0x00129400, 0x0048FA10);  // 0048FA0B call 0x00129400
    W32(c.eax, 0x7151174u);  // 0048FA10 mov dword ptr [eax], 0x7151174
    goto loc_0048FF80;  // 0048FA16 jmp 0x0048FF80
loc_0048FA1B:
    if (c.esi != 0x14C7D75Du) goto loc_0048FAC0;  // 0048FA21 jnz 0x0048FAC0
    c.eax = c.esp + 0x54u;  // 0048FA27 lea eax, [esp+0x54]
    Push(c, c.eax);  // 0048FA2B push eax
    Push(c, c.edi);  // 0048FA2C push edi
    c.ecx = c.esp + 0x70u;  // 0048FA2D lea ecx, [esp+0x70]
    CallAt(c, 0x0045CEE0, 0x0048FA36);  // 0048FA31 call 0x0045CEE0
    c.ecx = c.eax;  // 0048FA36 mov ecx, eax
    CallAt(c, 0x0011B280, 0x0048FA3D);  // 0048FA38 call 0x0011B280
    if (R32(c.eax) != 0x1u) goto loc_0048FA73;  // 0048FA40 jnz 0x0048FA73
    c.ecx = R32(0x921D04u);  // 0048FA42 mov ecx, [0x00921D04]
    if (c.ecx != 0) {  // 0048FA4A jz 0x0048FA51
        c.ecx = c.ecx + 0x4u;  // 0048FA4C add ecx, 0x04
        goto loc_0048FA53;  // 0048FA4F jmp 0x0048FA53
    }
    c.ecx = 0u;  // 0048FA51 xor ecx, ecx
loc_0048FA53:
    Push(c, c.ecx);  // 0048FA53 push ecx
    c.ecx = R32(c.ecx);  // 0048FA54 mov ecx, [ecx]
    c.eax = c.esp;  // 0048FA56 mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 0048FA58 mov [esp+0x48], esp
    Push(c, 0x471F00u);  // 0048FA5C push 0x471F00
    Push(c, 0x0u);  // 0048FA61 push 0x00
    Push(c, 0x0u);  // 0048FA63 push 0x00
    Push(c, 0x0u);  // 0048FA65 push 0x00
    Push(c, 0x0u);  // 0048FA67 push 0x00
    W32(c.eax, c.ecx);  // 0048FA69 mov [eax], ecx
    CallAt(c, 0x0011A910, 0x0048FA70);  // 0048FA6B call 0x0011A910
    c.esp = c.esp + 0x18u;  // 0048FA70 add esp, 0x18
loc_0048FA73:
    c.esi = R32(0x921D04u);  // 0048FA73 mov esi, [0x00921D04]
    if (c.esi != 0) {  // 0048FA7B jz 0x0048FA82
        c.esi = c.esi + 0x4u;  // 0048FA7D add esi, 0x04
        goto loc_0048FA84;  // 0048FA80 jmp 0x0048FA84
    }
    c.esi = 0u;  // 0048FA82 xor esi, esi
loc_0048FA84:
    c.edx = c.esp + 0x58u;  // 0048FA84 lea edx, [esp+0x58]
    Push(c, c.edx);  // 0048FA88 push edx
    Push(c, c.edi);  // 0048FA89 push edi
    c.ecx = c.esp + 0x70u;  // 0048FA8A lea ecx, [esp+0x70]
    CallAt(c, 0x0045CEE0, 0x0048FA93);  // 0048FA8E call 0x0045CEE0
    c.ecx = c.eax;  // 0048FA93 mov ecx, eax
    CallAt(c, 0x0011B280, 0x0048FA9A);  // 0048FA95 call 0x0011B280
    Push(c, c.eax);  // 0048FA9A push eax
    Push(c, c.ecx);  // 0048FA9B push ecx
    c.ecx = R32(c.esi);  // 0048FA9C mov ecx, [esi]
    c.eax = c.esp;  // 0048FA9E mov eax, esp
    W32(c.esp + 0x4Cu, c.esp);  // 0048FAA0 mov [esp+0x4C], esp
    Push(c, 0x484570u);  // 0048FAA4 push 0x484570
    Push(c, 0x0u);  // 0048FAA9 push 0x00
    Push(c, 0x0u);  // 0048FAAB push 0x00
    Push(c, 0x0u);  // 0048FAAD push 0x00
    Push(c, 0x0u);  // 0048FAAF push 0x00
    W32(c.eax, c.ecx);  // 0048FAB1 mov [eax], ecx
    CallAt(c, 0x0045A680, 0x0048FAB8);  // 0048FAB3 call 0x0045A680
    c.esp = c.esp + 0x1Cu;  // 0048FAB8 add esp, 0x1C
    goto loc_0048FF83;  // 0048FABB jmp 0x0048FF83
loc_0048FAC0:
    if (c.esi == 0x917B2061u) {  // 0048FAC6 jnz 0x0048FB61
        Push(c, 0x7FAD88u);  // 0048FACC push 0x7FAD88
        c.ecx = c.esp + 0x8Cu;  // 0048FAD1 lea ecx, [esp+0x8C]
        CallAt(c, 0x0011EB50, 0x0048FADD);  // 0048FAD8 call 0x0011EB50
        Push(c, 0x0u);  // 0048FADD push 0x00
        c.eax = 0xD786B4Cu;  // 0048FADF mov eax, 0xD786B4C
        Push(c, c.eax);  // 0048FAE4 push eax
        c.edx = c.esp + 0x90u;  // 0048FAE5 lea edx, [esp+0x90]
        Push(c, c.edx);  // 0048FAEC push edx
        c.eax = c.esp + 0x44u;  // 0048FAED lea eax, [esp+0x44]
        Push(c, c.eax);  // 0048FAF1 push eax
        W8(c.esp + 0x8Cu, uint8_t(0x9u));  // 0048FAF2 mov byte ptr [esp+0x8C], 0x09
        CallAt(c, 0x0011A2E0, 0x0048FAFF);  // 0048FAFA call 0x0011A2E0
        c.esp = c.esp + 0x10u;  // 0048FAFF add esp, 0x10
        c.ecx = c.esp + 0x88u;  // 0048FB02 lea ecx, [esp+0x88]
        W8(c.esp + 0x7Cu, uint8_t(0x0u));  // 0048FB09 mov byte ptr [esp+0x7C], 0x00
        CallAt(c, 0x0011D640, 0x0048FB13);  // 0048FB0E call 0x0011D640
        LoadSS(c, 0, R32(0x83EBA8u));  // 0048FB13 movss xmm0, dword ptr [0x0083EBA8]
        c.ecx = c.esp + 0x30u;  // 0048FB1B lea ecx, [esp+0x30]
        Push(c, c.ecx);  // 0048FB1F push ecx
        c.edx = c.esp + 0x38u;  // 0048FB20 lea edx, [esp+0x38]
        Push(c, c.edx);  // 0048FB24 push edx
        c.eax = c.esp + 0x40u;  // 0048FB25 lea eax, [esp+0x40]
        Push(c, c.eax);  // 0048FB29 push eax
        Push(c, c.ecx);  // 0048FB2A push ecx
        c.eax = c.esp;  // 0048FB2B mov eax, esp
        W32(c.esp + 0x54u, c.esp);  // 0048FB2D mov [esp+0x54], esp
        Push(c, 0x46C200u);  // 0048FB31 push 0x46C200
        Push(c, 0x0u);  // 0048FB36 push 0x00
        Push(c, 0x0u);  // 0048FB38 push 0x00
        W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 0048FB3A movss [esp+0x4C], xmm0
        LoadSS(c, 0, R32(0x83EB20u));  // 0048FB40 movss xmm0, dword ptr [0x0083EB20]
        Push(c, 0x0u);  // 0048FB48 push 0x00
        Push(c, 0x0u);  // 0048FB4A push 0x00
        W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 0048FB4C movss [esp+0x58], xmm0
        W32(c.eax, c.ebp);  // 0048FB52 mov [eax], ebp
        CallAt(c, 0x0045A850, 0x0048FB59);  // 0048FB54 call 0x0045A850
        c.esp = c.esp + 0x24u;  // 0048FB59 add esp, 0x24
        goto loc_0048FF83;  // 0048FB5C jmp 0x0048FF83
    }
    if (c.esi != 0x9564317Eu) goto loc_0048FBA7;  // 0048FB67 jnz 0x0048FBA7
    c.ecx = R32(0x921D04u);  // 0048FB69 mov ecx, [0x00921D04]
    if (c.ecx != 0) {  // 0048FB71 jz 0x0048FB78
        c.ecx = c.ecx + 0x4u;  // 0048FB73 add ecx, 0x04
        goto loc_0048FB7A;  // 0048FB76 jmp 0x0048FB7A
    }
    c.ecx = 0u;  // 0048FB78 xor ecx, ecx
loc_0048FB7A:
    c.edx = c.esp + 0x84u;  // 0048FB7A lea edx, [esp+0x84]
    Push(c, c.edx);  // 0048FB81 push edx
    Push(c, c.ecx);  // 0048FB82 push ecx
    W32(c.esp + 0x4Cu, c.esp);  // 0048FB83 mov [esp+0x4C], esp
    c.eax = c.esp;  // 0048FB87 mov eax, esp
    Push(c, 0x4717C0u);  // 0048FB89 push 0x4717C0
loc_0048FB8E:
    c.ecx = R32(c.ecx);  // 0048FB8E mov ecx, [ecx]
    Push(c, 0x0u);  // 0048FB90 push 0x00
    Push(c, 0x0u);  // 0048FB92 push 0x00
    Push(c, 0x0u);  // 0048FB94 push 0x00
    Push(c, 0x0u);  // 0048FB96 push 0x00
    W32(c.eax, c.ecx);  // 0048FB98 mov [eax], ecx
    CallAt(c, 0x0045A6D0, 0x0048FB9F);  // 0048FB9A call 0x0045A6D0
    c.esp = c.esp + 0x1Cu;  // 0048FB9F add esp, 0x1C
    goto loc_0048FF83;  // 0048FBA2 jmp 0x0048FF83
loc_0048FBA7:
    if (c.esi == 0xCC55E8E0u) {  // 0048FBAD jnz 0x0048FBEA
        c.ecx = R32(0x921D04u);  // 0048FBAF mov ecx, [0x00921D04]
        if (c.ecx != 0) {  // 0048FBB7 jz 0x0048FBD2
            c.edx = c.esp + 0x84u;  // 0048FBB9 lea edx, [esp+0x84]
            Push(c, c.edx);  // 0048FBC0 push edx
            c.ecx = c.ecx + 0x4u;  // 0048FBC1 add ecx, 0x04
            Push(c, c.ecx);  // 0048FBC4 push ecx
            W32(c.esp + 0x4Cu, c.esp);  // 0048FBC5 mov [esp+0x4C], esp
            c.eax = c.esp;  // 0048FBC9 mov eax, esp
            Push(c, 0x476F00u);  // 0048FBCB push 0x476F00
            goto loc_0048FB8E;  // 0048FBD0 jmp 0x0048FB8E
        }
        c.edx = c.esp + 0x84u;  // 0048FBD2 lea edx, [esp+0x84]
        Push(c, c.edx);  // 0048FBD9 push edx
        c.ecx = 0u;  // 0048FBDA xor ecx, ecx
        Push(c, c.ecx);  // 0048FBDC push ecx
        W32(c.esp + 0x4Cu, c.esp);  // 0048FBDD mov [esp+0x4C], esp
        c.eax = c.esp;  // 0048FBE1 mov eax, esp
        Push(c, 0x476F00u);  // 0048FBE3 push 0x476F00
        goto loc_0048FB8E;  // 0048FBE8 jmp 0x0048FB8E
    }
    if (c.esi != 0x321668F5u) goto loc_0048FD0D;  // 0048FBF0 jnz 0x0048FD0D
    Push(c, 0x82DDA8u);  // 0048FBF6 push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 0048FBFB lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0048FC04);  // 0048FBFF call 0x0011EB50
    Push(c, 0x7FAD6Cu);  // 0048FC04 push 0x7FAD6C
    c.ecx = c.esp + 0x14u;  // 0048FC09 lea ecx, [esp+0x14]
    W8(c.esp + 0x80u, uint8_t(0xAu));  // 0048FC0D mov byte ptr [esp+0x80], 0x0A
    CallAt(c, 0x0011EB50, 0x0048FC1A);  // 0048FC15 call 0x0011EB50
    c.esi = R32(0x921D04u);  // 0048FC1A mov esi, [0x00921D04]
    ua = c.esi;
    W8(c.esp + 0x7Cu, uint8_t(0xBu));  // 0048FC22 mov byte ptr [esp+0x7C], 0x0B
    if (ua != 0) {  // 0048FC27 jz 0x0048FC2E
        c.esi = c.esi + 0x4u;  // 0048FC29 add esi, 0x04
        goto loc_0048FC30;  // 0048FC2C jmp 0x0048FC30
    }
    c.esi = 0u;  // 0048FC2E xor esi, esi
loc_0048FC30:
    Push(c, c.ecx);  // 0048FC30 push ecx
    c.eax = c.esp;  // 0048FC31 mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 0048FC33 mov [esp+0x48], esp
    Push(c, c.ecx);  // 0048FC37 push ecx
    W32(c.eax, 0x3u);  // 0048FC38 mov dword ptr [eax], 0x03
    c.eax = c.esp;  // 0048FC3E mov eax, esp
    W32(c.esp + 0x4Cu, c.esp);  // 0048FC40 mov [esp+0x4C], esp
    c.edx = c.esp + 0x1Cu;  // 0048FC44 lea edx, [esp+0x1C]
    W8(c.eax, uint8_t(0x0u));  // 0048FC48 mov byte ptr [eax], 0x00
    Push(c, c.edx);  // 0048FC4B push edx
    c.eax = c.esp + 0x1Cu;  // 0048FC4C lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0048FC50 push eax
    c.ecx = c.esp + 0x6Cu;  // 0048FC51 lea ecx, [esp+0x6C]
    Push(c, c.ecx);  // 0048FC55 push ecx
    CallAt(c, 0x0011A340, 0x0048FC5B);  // 0048FC56 call 0x0011A340
    c.edx = R32(c.eax);  // 0048FC5B mov edx, [eax]
    c.esp = c.esp + 0xCu;  // 0048FC5D add esp, 0x0C
    Push(c, c.edx);  // 0048FC60 push edx
    Push(c, c.ecx);  // 0048FC61 push ecx
    c.ecx = c.esp;  // 0048FC62 mov ecx, esp
    W32(c.esp + 0x54u, c.esp);  // 0048FC64 mov [esp+0x54], esp
    Push(c, 0x7F4970u);  // 0048FC68 push 0x7F4970
    CallAt(c, 0x0011EB50, 0x0048FC72);  // 0048FC6D call 0x0011EB50
    Push(c, c.ecx);  // 0048FC72 push ecx
    c.ecx = R32(c.esi);  // 0048FC73 mov ecx, [esi]
    c.eax = c.esp;  // 0048FC75 mov eax, esp
    c.edx = c.esp + 0x50u;  // 0048FC77 lea edx, [esp+0x50]
    W32(c.esp + 0x58u, c.esp);  // 0048FC7B mov [esp+0x58], esp
    Push(c, c.edx);  // 0048FC7F push edx
    W32(c.eax, c.ecx);  // 0048FC80 mov [eax], ecx
    CallAt(c, 0x0048EC10, 0x0048FC87);  // 0048FC82 call 0x0048EC10
    c.esp = c.esp + 0x18u;  // 0048FC87 add esp, 0x18
    c.ecx = c.esp + 0x10u;  // 0048FC8A lea ecx, [esp+0x10]
    W8(c.esp + 0x7Cu, uint8_t(0xAu));  // 0048FC8E mov byte ptr [esp+0x7C], 0x0A
    CallAt(c, 0x0011D640, 0x0048FC98);  // 0048FC93 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 0048FC98 lea ecx, [esp+0x14]
    W8(c.esp + 0x7Cu, uint8_t(0x0u));  // 0048FC9C mov byte ptr [esp+0x7C], 0x00
    CallAt(c, 0x0011D640, 0x0048FCA6);  // 0048FCA1 call 0x0011D640
    Push(c, 0x7F91B4u);  // 0048FCA6 push 0x7F91B4
    c.ecx = c.esp + 0x1Cu;  // 0048FCAB lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0048FCB4);  // 0048FCAF call 0x0011EB50
    c.eax = c.esp + 0x18u;  // 0048FCB4 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0048FCB8 push eax
    c.ecx = c.esp + 0x40u;  // 0048FCB9 lea ecx, [esp+0x40]
    W8(c.esp + 0x80u, uint8_t(0xCu));  // 0048FCBD mov byte ptr [esp+0x80], 0x0C
    CallAt(c, 0x00119EC0, 0x0048FCCA);  // 0048FCC5 call 0x00119EC0
    c.ecx = c.esp + 0x18u;  // 0048FCCA lea ecx, [esp+0x18]
    W8(c.esp + 0x7Cu, uint8_t(0x0u));  // 0048FCCE mov byte ptr [esp+0x7C], 0x00
    CallAt(c, 0x0011D640, 0x0048FCD8);  // 0048FCD3 call 0x0011D640
    c.eax = R32(0x921D04u);  // 0048FCD8 mov eax, [0x00921D04]
    if (c.eax != 0) {  // 0048FCDF jz 0x0048FCE6
        c.eax = c.eax + 0x4u;  // 0048FCE1 add eax, 0x04
        goto loc_0048FCE8;  // 0048FCE4 jmp 0x0048FCE8
    }
    c.eax = 0u;  // 0048FCE6 xor eax, eax
loc_0048FCE8:
    Push(c, c.ecx);  // 0048FCE8 push ecx
    W32(c.esp + 0x48u, c.esp);  // 0048FCE9 mov [esp+0x48], esp
    c.ecx = c.esp;  // 0048FCED mov ecx, esp
    Push(c, 0x46C7A0u);  // 0048FCEF push 0x46C7A0
loc_0048FCF4:
    c.edx = R32(c.eax);  // 0048FCF4 mov edx, [eax]
    W32(c.ecx, c.edx);  // 0048FCF6 mov [ecx], edx
loc_0048FCF8:
    Push(c, 0x0u);  // 0048FCF8 push 0x00
    Push(c, 0x0u);  // 0048FCFA push 0x00
    Push(c, 0x0u);  // 0048FCFC push 0x00
    Push(c, 0x0u);  // 0048FCFE push 0x00
    CallAt(c, 0x0011A910, 0x0048FD05);  // 0048FD00 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 0048FD05 add esp, 0x18
    goto loc_0048FF83;  // 0048FD08 jmp 0x0048FF83
loc_0048FD0D:
    if (c.esi != 0xE01F3956u) goto loc_0048FE2B;  // 0048FD13 jnz 0x0048FE2B
    Push(c, 0x82DDA8u);  // 0048FD19 push 0x82DDA8
    c.ecx = c.esp + 0x24u;  // 0048FD1E lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x0048FD27);  // 0048FD22 call 0x0011EB50
    Push(c, 0x7FAD58u);  // 0048FD27 push 0x7FAD58
    c.ecx = c.esp + 0x20u;  // 0048FD2C lea ecx, [esp+0x20]
    W8(c.esp + 0x80u, uint8_t(0xDu));  // 0048FD30 mov byte ptr [esp+0x80], 0x0D
    CallAt(c, 0x0011EB50, 0x0048FD3D);  // 0048FD38 call 0x0011EB50
    c.esi = R32(0x921D04u);  // 0048FD3D mov esi, [0x00921D04]
    ua = c.esi;
    W8(c.esp + 0x7Cu, uint8_t(0xEu));  // 0048FD45 mov byte ptr [esp+0x7C], 0x0E
    if (ua != 0) {  // 0048FD4A jz 0x0048FD51
        c.esi = c.esi + 0x4u;  // 0048FD4C add esi, 0x04
        goto loc_0048FD53;  // 0048FD4F jmp 0x0048FD53
    }
    c.esi = 0u;  // 0048FD51 xor esi, esi
loc_0048FD53:
    Push(c, c.ecx);  // 0048FD53 push ecx
    c.eax = c.esp;  // 0048FD54 mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 0048FD56 mov [esp+0x48], esp
    Push(c, c.ecx);  // 0048FD5A push ecx
    W32(c.eax, 0x0u);  // 0048FD5B mov dword ptr [eax], 0x00
    c.eax = c.esp;  // 0048FD61 mov eax, esp
    W8(c.eax, uint8_t(0x0u));  // 0048FD63 mov byte ptr [eax], 0x00
    W32(c.esp + 0x4Cu, c.esp);  // 0048FD66 mov [esp+0x4C], esp
    c.eax = c.esp + 0x28u;  // 0048FD6A lea eax, [esp+0x28]
    Push(c, c.eax);  // 0048FD6E push eax
    c.ecx = c.esp + 0x28u;  // 0048FD6F lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 0048FD73 push ecx
    c.edx = c.esp + 0x70u;  // 0048FD74 lea edx, [esp+0x70]
    Push(c, c.edx);  // 0048FD78 push edx
    CallAt(c, 0x0011A340, 0x0048FD7E);  // 0048FD79 call 0x0011A340
    c.eax = R32(c.eax);  // 0048FD7E mov eax, [eax]
    c.esp = c.esp + 0xCu;  // 0048FD80 add esp, 0x0C
    Push(c, c.eax);  // 0048FD83 push eax
    Push(c, c.ecx);  // 0048FD84 push ecx
    c.ecx = c.esp;  // 0048FD85 mov ecx, esp
    W32(c.esp + 0x54u, c.esp);  // 0048FD87 mov [esp+0x54], esp
    Push(c, 0x7F4970u);  // 0048FD8B push 0x7F4970
    CallAt(c, 0x0011EB50, 0x0048FD95);  // 0048FD90 call 0x0011EB50
    Push(c, c.ecx);  // 0048FD95 push ecx
    c.ecx = R32(c.esi);  // 0048FD96 mov ecx, [esi]
    c.eax = c.esp;  // 0048FD98 mov eax, esp
    c.edx = c.esp + 0x54u;  // 0048FD9A lea edx, [esp+0x54]
    W32(c.esp + 0x58u, c.esp);  // 0048FD9E mov [esp+0x58], esp
    Push(c, c.edx);  // 0048FDA2 push edx
    W32(c.eax, c.ecx);  // 0048FDA3 mov [eax], ecx
    CallAt(c, 0x0048EC10, 0x0048FDAA);  // 0048FDA5 call 0x0048EC10
    c.esp = c.esp + 0x18u;  // 0048FDAA add esp, 0x18
    c.ecx = c.esp + 0x1Cu;  // 0048FDAD lea ecx, [esp+0x1C]
    W8(c.esp + 0x7Cu, uint8_t(0xDu));  // 0048FDB1 mov byte ptr [esp+0x7C], 0x0D
    CallAt(c, 0x0011D640, 0x0048FDBB);  // 0048FDB6 call 0x0011D640
    c.ecx = c.esp + 0x20u;  // 0048FDBB lea ecx, [esp+0x20]
    W8(c.esp + 0x7Cu, uint8_t(0x0u));  // 0048FDBF mov byte ptr [esp+0x7C], 0x00
    CallAt(c, 0x0011D640, 0x0048FDC9);  // 0048FDC4 call 0x0011D640
    Push(c, 0x7F91F8u);  // 0048FDC9 push 0x7F91F8
    c.ecx = c.esp + 0x28u;  // 0048FDCE lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x0048FDD7);  // 0048FDD2 call 0x0011EB50
    c.eax = c.esp + 0x24u;  // 0048FDD7 lea eax, [esp+0x24]
    Push(c, c.eax);  // 0048FDDB push eax
    c.ecx = c.esp + 0x44u;  // 0048FDDC lea ecx, [esp+0x44]
    W8(c.esp + 0x80u, uint8_t(0xFu));  // 0048FDE0 mov byte ptr [esp+0x80], 0x0F
    CallAt(c, 0x00119EC0, 0x0048FDED);  // 0048FDE8 call 0x00119EC0
    c.ecx = c.esp + 0x24u;  // 0048FDED lea ecx, [esp+0x24]
    W8(c.esp + 0x7Cu, uint8_t(0x0u));  // 0048FDF1 mov byte ptr [esp+0x7C], 0x00
    CallAt(c, 0x0011D640, 0x0048FDFB);  // 0048FDF6 call 0x0011D640
    c.eax = R32(0x921D04u);  // 0048FDFB mov eax, [0x00921D04]
    if (c.eax != 0) {  // 0048FE02 jz 0x0048FE18
        Push(c, c.ecx);  // 0048FE04 push ecx
        W32(c.esp + 0x48u, c.esp);  // 0048FE05 mov [esp+0x48], esp
        c.ecx = c.esp;  // 0048FE09 mov ecx, esp
        c.eax = c.eax + 0x4u;  // 0048FE0B add eax, 0x04
        Push(c, 0x46C900u);  // 0048FE0E push 0x46C900
        goto loc_0048FCF4;  // 0048FE13 jmp 0x0048FCF4
    }
    Push(c, c.ecx);  // 0048FE18 push ecx
    W32(c.esp + 0x48u, c.esp);  // 0048FE19 mov [esp+0x48], esp
    c.ecx = c.esp;  // 0048FE1D mov ecx, esp
    c.eax = 0u;  // 0048FE1F xor eax, eax
    Push(c, 0x46C900u);  // 0048FE21 push 0x46C900
    goto loc_0048FCF4;  // 0048FE26 jmp 0x0048FCF4
loc_0048FE2B:
    if (c.esi != 0x97EA295Bu) goto loc_0048FE9B;  // 0048FE31 jnz 0x0048FE9B
    c.esi = R32(0x921D04u);  // 0048FE33 mov esi, [0x00921D04]
    if (c.esi != 0) {  // 0048FE3B jz 0x0048FE42
        c.esi = c.esi + 0x4u;  // 0048FE3D add esi, 0x04
        goto loc_0048FE44;  // 0048FE40 jmp 0x0048FE44
    }
    c.esi = 0u;  // 0048FE42 xor esi, esi
loc_0048FE44:
    Push(c, 0x7FAD40u);  // 0048FE44 push 0x7FAD40
    c.ecx = c.esp + 0x4Cu;  // 0048FE49 lea ecx, [esp+0x4C]
    CallAt(c, 0x0011EB50, 0x0048FE52);  // 0048FE4D call 0x0011EB50
    c.edx = R32(c.esi);  // 0048FE52 mov edx, [esi]
    c.ecx = c.esp + 0x44u;  // 0048FE54 lea ecx, [esp+0x44]
    Push(c, c.ecx);  // 0048FE58 push ecx
    Push(c, c.eax);  // 0048FE59 push eax
    Push(c, c.ecx);  // 0048FE5A push ecx
    c.eax = c.esp;  // 0048FE5B mov eax, esp
    W32(c.esp + 0x70u, c.esp);  // 0048FE5D mov [esp+0x70], esp
    Push(c, 0x159400u);  // 0048FE61 push 0x159400
    Push(c, 0x0u);  // 0048FE66 push 0x00
    Push(c, 0x0u);  // 0048FE68 push 0x00
    Push(c, 0x0u);  // 0048FE6A push 0x00
    Push(c, 0x0u);  // 0048FE6C push 0x00
    W8(c.esp + 0x9Cu, uint8_t(0x10u));  // 0048FE6E mov byte ptr [esp+0x9C], 0x10
    W32(c.esp + 0x64u, 0x1u);  // 0048FE76 mov dword ptr [esp+0x64], 0x01
    W32(c.eax, c.edx);  // 0048FE7E mov [eax], edx
    CallAt(c, 0x004B0950, 0x0048FE85);  // 0048FE80 call 0x004B0950
    c.esp = c.esp + 0x20u;  // 0048FE85 add esp, 0x20
    c.ecx = c.esp + 0x48u;  // 0048FE88 lea ecx, [esp+0x48]
    W8(c.esp + 0x7Cu, uint8_t(0x0u));  // 0048FE8C mov byte ptr [esp+0x7C], 0x00
    CallAt(c, 0x0011D640, 0x0048FE96);  // 0048FE91 call 0x0011D640
    goto loc_0048FF83;  // 0048FE96 jmp 0x0048FF83
loc_0048FE9B:
    if (c.esi != 0x8BE20FDCu) goto loc_0048FEFD;  // 0048FEA1 jnz 0x0048FEFD
    c.eax = R32(0x921D04u);  // 0048FEA3 mov eax, [0x00921D04]
    if (c.eax != 0) {  // 0048FEAA jz 0x0048FEB1
        c.eax = c.eax + 0x4u;  // 0048FEAC add eax, 0x04
        goto loc_0048FEB3;  // 0048FEAF jmp 0x0048FEB3
    }
    c.eax = 0u;  // 0048FEB1 xor eax, eax
loc_0048FEB3:
    c.eax = R32(c.eax);  // 0048FEB3 mov eax, [eax]
    Push(c, 0x89CBC466u);  // 0048FEB5 push 0x89CBC466
    Push(c, c.eax);  // 0048FEBA push eax
    CallAt(c, R32(0x9221A4u), 0x0048FEC1);  // 0048FEBB call [0x009221A4]
    c.ecx = R32(0x921D04u);  // 0048FEC1 mov ecx, [0x00921D04]
    c.esp = c.esp + 0x8u;  // 0048FEC7 add esp, 0x08
    if (c.ecx != 0) {  // 0048FECC jz 0x0048FEE6
        c.ecx = c.ecx + 0x4u;  // 0048FECE add ecx, 0x04
        Push(c, c.ecx);  // 0048FED1 push ecx
        c.ecx = R32(c.ecx);  // 0048FED2 mov ecx, [ecx]
        c.eax = c.esp;  // 0048FED4 mov eax, esp
        W32(c.esp + 0x68u, c.esp);  // 0048FED6 mov [esp+0x68], esp
        W32(c.eax, c.ecx);  // 0048FEDA mov [eax], ecx
        Push(c, 0x47F3A0u);  // 0048FEDC push 0x47F3A0
        goto loc_0048FCF8;  // 0048FEE1 jmp 0x0048FCF8
    }
    c.ecx = 0u;  // 0048FEE6 xor ecx, ecx
    Push(c, c.ecx);  // 0048FEE8 push ecx
    c.ecx = R32(c.ecx);  // 0048FEE9 mov ecx, [ecx]
    c.eax = c.esp;  // 0048FEEB mov eax, esp
    W32(c.esp + 0x68u, c.esp);  // 0048FEED mov [esp+0x68], esp
    W32(c.eax, c.ecx);  // 0048FEF1 mov [eax], ecx
    Push(c, 0x47F3A0u);  // 0048FEF3 push 0x47F3A0
    goto loc_0048FCF8;  // 0048FEF8 jmp 0x0048FCF8
loc_0048FEFD:
    if (c.esi == 0x286726F0u) {  // 0048FF03 jnz 0x0048FF31
        Push(c, c.ecx);  // 0048FF05 push ecx
        c.ecx = c.esp;  // 0048FF06 mov ecx, esp
        W32(c.esp + 0x68u, c.esp);  // 0048FF08 mov [esp+0x68], esp
        Push(c, 0x7FA4C4u);  // 0048FF0C push 0x7FA4C4
        CallAt(c, 0x0011EB50, 0x0048FF16);  // 0048FF11 call 0x0011EB50
        c.edx = c.esp + 0x50u;  // 0048FF16 lea edx, [esp+0x50]
        Push(c, c.edx);  // 0048FF1A push edx
        CallAt(c, 0x0047CCC0, 0x0048FF20);  // 0048FF1B call 0x0047CCC0
        c.eax = R32(c.esp + 0x54u);  // 0048FF20 mov eax, [esp+0x54]
        Push(c, c.esi);  // 0048FF24 push esi
        Push(c, c.eax);  // 0048FF25 push eax
        CallAt(c, R32(0x9221A4u), 0x0048FF2C);  // 0048FF26 call [0x009221A4]
        c.esp = c.esp + 0x10u;  // 0048FF2C add esp, 0x10
        goto loc_0048FF83;  // 0048FF2F jmp 0x0048FF83
    }
    if (c.esi != 0x15C26BF1u) goto loc_0048FF83;  // 0048FF37 jnz 0x0048FF83
    c.eax = R32(0x921D04u);  // 0048FF39 mov eax, [0x00921D04]
    if (c.eax != 0) {  // 0048FF40 jz 0x0048FF47
        c.eax = c.eax + 0x4u;  // 0048FF42 add eax, 0x04
        goto loc_0048FF49;  // 0048FF45 jmp 0x0048FF49
    }
    c.eax = 0u;  // 0048FF47 xor eax, eax
loc_0048FF49:
    c.eax = R32(c.eax);  // 0048FF49 mov eax, [eax]
    Push(c, 0x4BEBC305u);  // 0048FF4B push 0x4BEBC305
    Push(c, c.eax);  // 0048FF50 push eax
    CallAt(c, R32(0x9221A4u), 0x0048FF57);  // 0048FF51 call [0x009221A4]
    c.esp = c.esp + 0x4u;  // 0048FF57 add esp, 0x04
    c.eax = c.esp;  // 0048FF5A mov eax, esp
    W32(c.esp + 0x68u, c.esp);  // 0048FF5C mov [esp+0x68], esp
    W32(c.eax, c.ebp);  // 0048FF60 mov [eax], ebp
    Push(c, 0x471CF0u);  // 0048FF62 push 0x471CF0
    goto loc_0048FCF8;  // 0048FF67 jmp 0x0048FCF8
loc_0048FF6C:
    Push(c, c.ecx);  // 0048FF6C push ecx
    c.eax = c.esp;  // 0048FF6D mov eax, esp
    W32(c.esp + 0x68u, c.esp);  // 0048FF6F mov [esp+0x68], esp
    W32(c.eax, c.ebp);  // 0048FF73 mov [eax], ebp
    CallAt(c, 0x00129400, 0x0048FF7A);  // 0048FF75 call 0x00129400
    W32(c.eax, 0xE22512F1u);  // 0048FF7A mov dword ptr [eax], 0xE22512F1
loc_0048FF80:
    c.esp = c.esp + 0x4u;  // 0048FF80 add esp, 0x04
loc_0048FF83:
    c.edx = R32(c.esp + 0x70u);  // 0048FF83 mov edx, [esp+0x70]
    c.edi = c.edi + 1u;  // 0048FF87 inc edi
    c.eax = 0u;  // 0048FF88 xor eax, eax
    SetLow8(c.eax, (int32_t(c.edi) < int32_t(c.edx)) ? 1u : 0u);  // 0048FF8C setl al
    if (c.eax != 0) goto loc_0048F830;  // 0048FF91 jnz 0x0048F830
loc_0048FF97:
    Push(c, 0xCu);  // 0048FF97 push 0x0C
    CallAt(c, R32(0x922928u), 0x0048FF9F);  // 0048FF99 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0048FF9F add esp, 0x04
    if (c.eax != 0) {  // 0048FFA4 jz 0x0048FFB8
        W32(c.eax, 0x7F5BA0u);  // 0048FFA6 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4835F0u);  // 0048FFAC mov dword ptr [eax+0x04], 0x4835F0
        W32(c.eax + 0x8u, c.ebp);  // 0048FFB3 mov [eax+0x08], ebp
        goto loc_0048FFBA;  // 0048FFB6 jmp 0x0048FFBA
    }
    c.eax = 0u;  // 0048FFB8 xor eax, eax
loc_0048FFBA:
    Push(c, c.eax);  // 0048FFBA push eax
    Push(c, 0x485DE552u);  // 0048FFBB push 0x485DE552
    Push(c, c.ebp);  // 0048FFC0 push ebp
    Push(c, c.ebp);  // 0048FFC1 push ebp
    Push(c, 0x0u);  // 0048FFC2 push 0x00
    Push(c, 0x0u);  // 0048FFC4 push 0x00
    Push(c, 0x0u);  // 0048FFC6 push 0x00
    CallAt(c, R32(0x922170u), 0x0048FFCE);  // 0048FFC8 call [0x00922170]
    c.eax = R32(c.esp + 0x84u);  // 0048FFCE mov eax, [esp+0x84]
    c.esp = c.esp + 0x1Cu;  // 0048FFD5 add esp, 0x1C
    ua = c.eax;
    W32(c.esp + 0x7Cu, 0xFFFFFFFFu);  // 0048FFDA mov dword ptr [esp+0x7C], 0xFFFFFFFF
    if (ua == 0) goto loc_0048FFED;  // 0048FFE2 jz 0x0048FFED
    Push(c, c.eax);  // 0048FFE4 push eax
    CallAt(c, 0x002F5E10, 0x0048FFEA);  // 0048FFE5 call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 0048FFEA add esp, 0x04
loc_0048FFED:
    c.ecx = R32(c.esp + 0x74u);  // 0048FFED mov ecx, [esp+0x74]
    c.edi = Pop(c);  // 0048FFF1 pop edi
    c.esi = Pop(c);  // 0048FFF2 pop esi
    c.ebp = Pop(c);  // 0048FFF3 pop ebp
    W32(c.fs_base, c.ecx);  // 0048FFF4 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0048FFFB pop ebx
    c.esp = c.esp + 0x70u;  // 0048FFFC add esp, 0x70
    return Ret(c);  // 0048FFFF ret
}

// BroLvl_oran_Event5ControlTower (004A50B0): calls the script interface's GScr_GetEntArray ("trigger_event5_control_moveup_0"), Scr_WaitTill, the script interface's Scr_QueueNotify, the script interface's GScr_GetNode ("targetname", "node_control_tower_kick_roll", "door_event5_1", "targetname" ...), the script interface's GScr_GetEntArray, the script interface's GScr_GetNode, DynArray_Resize, Scr_StartThread_ent_i_f_f_i_i_i_ORAN, BroLvl_oran_SpawnFourField602384D4, DynArray_Resize, Scr_WaitTill, the script interface's GScr_GetEntArray ("spawner_event5_control"), BroLvl_oran_GetEntArray_DynArray_Resize ("control_tower_entrance_guy"), BroLvl_oran_SpawnFourField602384D4, BroLvl_oran_StartThread4742A0 ("node_event5_control_moveup_0_"), Scr_Wait, DynArray_Resize, the script interface's Ent_SetSightFlags, DynArray_Resize, the script interface's Ent_SetSightFlags, the script interface's GScr_GetEntArray ("trigger_event5_control_moveup_1"), Scr_WaitTill, the script interface's GScr_GetEntArray ("event5_radio_guy"), DynArray_Resize, DynArray_Resize ("map_room"), the script interface's ScrEnt_SetAnimname, DynArray_Resize, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetEntArray ("door_event5_2", "targetname", "event5_kick_2"), the script interface's GScr_GetNode, DynArray_Resize, BroLvl_oran_SoldierOpenDoorQuiet, DynArray_Resize, the script interface's ScrActor_SetFloat_7a4, DynArray_Resize, the script interface's ScrActor_SetInt_7e8, DynArray_Resize, the script interface's ScrActor_SetFloat_7a4, DynArray_Resize, the script interface's ScrActor_SetInt_7e8, BroLvl_oran_SpawnFourField602384D4, the script interface's GScr_GetNode ("targetname", "node_event5_surprise0"), DynArray_Resize, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetNode ("targetname", "node_event5_surprise1"), DynArray_Resize, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetEntArray ("trigger_event5_surprise"), Scr_WaitTill, the script interface's Scr_QueueNotify, BroLvl_oran_GetEntArray_DynArray_Resize ("event5_map_guy"), BroLvl_oran_SpawnFourField602384D4, BroLvl_oran_StartThread4742A0 ("node_event5_control_moveup_1_"), the script interface's Scr_QueueNotify, the script interface's GScr_GetEntArray ("trigger_event5_at_stairs"), Scr_WaitTill, Scr_Wait, BroLvl_oran_GetEntArray_DynArray_Resize ("event5_tower_guy"), the script interface's Scr_QueueNotify (2 times), Scr_WaitFrames, the script interface's GScr_GetNode ("targetname", "node_event5_control_moveup_2_0"), DynArray_Resize, the script interface's GScr_SetGoalPosFromNode, Scr_Wait, BroLvl_oran_Call ("ORA_E05L01_BLO_OurPlanesA"), BroLvl_oran_Call ("ORA_E05L02_BLO_UseThatSni"), Scr_Free (notify hashes 0xFFFFFFFF, 0xCE41EFA8, 0x3F000000, 0x47C34F80, 0xA338A980, 0x57B7B03F, 0x57D0573F, 0xB12702B8, 0x3F800000); sets to 1 the bytes +0x54, +0x854 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_oran_Event5ControlTower(X86Context& c) {
    bool zf = false;  // the zero flag of the compares the jumps and moves marked zf read
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 004A50B0 push 0xFFFFFFFF
    Push(c, 0x342745u);  // 004A50B2 push 0x342745
    c.eax = R32(c.fs_base);  // 004A50B7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004A50BD push eax
    W32(c.fs_base, c.esp);  // 004A50BE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x3Cu;  // 004A50C5 sub esp, 0x3C
    Push(c, c.ebx);  // 004A50C8 push ebx
    Push(c, c.ebp);  // 004A50C9 push ebp
    Push(c, c.esi);  // 004A50CA push esi
    Push(c, c.edi);  // 004A50CB push edi
    Push(c, 0x7FC5D4u);  // 004A50CC push 0x7FC5D4
    c.ecx = c.esp + 0x14u;  // 004A50D1 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004A50DA);  // 004A50D5 call 0x0011EB50
    c.eax = 0xE2A210CFu;  // 004A50DA mov eax, 0xE2A210CF
    Push(c, c.eax);  // 004A50DF push eax
    Push(c, c.ecx);  // 004A50E0 push ecx
    c.ebx = 0u;  // 004A50E1 xor ebx, ebx
    W32(c.esp + 0x44u, c.esp);  // 004A50E3 mov [esp+0x44], esp
    c.esi = c.esp;  // 004A50E7 mov esi, esp
    Push(c, c.ebx);  // 004A50E9 push ebx
    Push(c, c.ebx);  // 004A50EA push ebx
    Push(c, c.ebx);  // 004A50EB push ebx
    c.eax = c.esp + 0x24u;  // 004A50EC lea eax, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 004A50F0 push 0xD786B4C
    Push(c, c.eax);  // 004A50F5 push eax
    W32(c.esp + 0x70u, c.ebx);  // 004A50F6 mov [esp+0x70], ebx
    CallAt(c, R32(0x9221C4u), 0x004A5100);  // 004A50FA call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004A5100 add esp, 0x14
    W32(c.esi, c.eax);  // 004A5103 mov [esi], eax
    CallAt(c, 0x0011E570, 0x004A510A);  // 004A5105 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 004A510A add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 004A510D lea ecx, [esp+0x10]
    W32(c.esp + 0x54u, 0xFFFFFFFFu);  // 004A5111 mov dword ptr [esp+0x54], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004A511E);  // 004A5119 call 0x0011D640
    c.eax = R32(0x921D04u);  // 004A511E mov eax, [0x00921D04]
    if (c.eax != c.ebx) {  // 004A5125 jz 0x004A512C
        c.eax = c.eax + 0x4u;  // 004A5127 add eax, 0x04
        goto loc_004A512E;  // 004A512A jmp 0x004A512E
    }
    c.eax = 0u;  // 004A512C xor eax, eax
loc_004A512E:
    c.eax = R32(c.eax);  // 004A512E mov eax, [eax]
    Push(c, 0xCE41EFA8u);  // 004A5130 push 0xCE41EFA8
    Push(c, c.eax);  // 004A5135 push eax
    CallAt(c, R32(0x9221A4u), 0x004A513C);  // 004A5136 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 004A513C add esp, 0x08
    Push(c, 0x82DDA8u);  // 004A513F push 0x82DDA8
    c.ecx = c.esp + 0x24u;  // 004A5144 lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x004A514D);  // 004A5148 call 0x0011EB50
    Push(c, 0x7FC5B4u);  // 004A514D push 0x7FC5B4
    c.ecx = c.esp + 0x20u;  // 004A5152 lea ecx, [esp+0x20]
    W32(c.esp + 0x58u, 0x1u);  // 004A5156 mov dword ptr [esp+0x58], 0x01
    CallAt(c, 0x0011EB50, 0x004A5163);  // 004A515E call 0x0011EB50
    Push(c, 0x7FC5A4u);  // 004A5163 push 0x7FC5A4
    c.ecx = c.esp + 0x1Cu;  // 004A5168 lea ecx, [esp+0x1C]
    W8(c.esp + 0x58u, uint8_t(0x2u));  // 004A516C mov byte ptr [esp+0x58], 0x02
    CallAt(c, 0x0011EB50, 0x004A5176);  // 004A5171 call 0x0011EB50
    Push(c, 0x82DDA8u);  // 004A5176 push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 004A517B lea ecx, [esp+0x18]
    W8(c.esp + 0x58u, uint8_t(0x3u));  // 004A517F mov byte ptr [esp+0x58], 0x03
    CallAt(c, 0x0011EB50, 0x004A5189);  // 004A5184 call 0x0011EB50
    Push(c, 0x7FC594u);  // 004A5189 push 0x7FC594
    c.ecx = c.esp + 0x14u;  // 004A518E lea ecx, [esp+0x14]
    W8(c.esp + 0x58u, uint8_t(0x4u));  // 004A5192 mov byte ptr [esp+0x58], 0x04
    CallAt(c, 0x0011EB50, 0x004A519C);  // 004A5197 call 0x0011EB50
    Push(c, c.ebx);  // 004A519C push ebx
    Push(c, c.ebx);  // 004A519D push ebx
    c.ecx = c.esp + 0x28u;  // 004A519E lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 004A51A2 push ecx
    c.edx = c.esp + 0x28u;  // 004A51A3 lea edx, [esp+0x28]
    Push(c, c.edx);  // 004A51A7 push edx
    W8(c.esp + 0x64u, uint8_t(0x5u));  // 004A51A8 mov byte ptr [esp+0x64], 0x05
    CallAt(c, R32(0x9221CCu), 0x004A51B3);  // 004A51AD call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 004A51B3 add esp, 0x10
    Push(c, c.ebx);  // 004A51B6 push ebx
    Push(c, c.ebx);  // 004A51B7 push ebx
    c.esi = c.eax;  // 004A51B8 mov esi, eax
    Push(c, c.ebx);  // 004A51BA push ebx
    c.eax = c.esp + 0x24u;  // 004A51BB lea eax, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 004A51BF push 0xD786B4C
    zf = c.esi == 0xFFFFFFFFu;  // 004A51C4 cmp esi, 0xFFFFFFFF
    Push(c, c.eax);  // 004A51C7 push eax
    if (zf) c.esi = c.ebx;  // 004A51C8 cmovz esi, ebx
    CallAt(c, R32(0x9221C4u), 0x004A51D1);  // 004A51CB call [0x009221C4]
    c.ecx = R32(0x922E84u);  // 004A51D1 mov ecx, [0x00922E84]
    Push(c, c.ebx);  // 004A51D7 push ebx
    Push(c, c.ebx);  // 004A51D8 push ebx
    c.edx = c.esp + 0x30u;  // 004A51D9 lea edx, [esp+0x30]
    W32(c.esp + 0x48u, c.eax);  // 004A51DD mov [esp+0x48], eax
    Push(c, c.edx);  // 004A51E1 push edx
    c.eax = c.esp + 0x30u;  // 004A51E2 lea eax, [esp+0x30]
    Push(c, c.eax);  // 004A51E6 push eax
    W32(c.esp + 0x4Cu, c.ecx);  // 004A51E7 mov [esp+0x4C], ecx
    CallAt(c, R32(0x9221CCu), 0x004A51F1);  // 004A51EB call [0x009221CC]
    c.ebp = R32(0x921D04u);  // 004A51F1 mov ebp, [0x00921D04]
    c.edi = c.eax;  // 004A51F7 mov edi, eax
    c.eax = R32(c.ebp + 0x8D0u);  // 004A51F9 mov eax, [ebp+0x8D0]
    c.esp = c.esp + 0x24u;  // 004A51FF add esp, 0x24
    zf = c.edi == 0xFFFFFFFFu;  // 004A5202 cmp edi, 0xFFFFFFFF
    if (zf) c.edi = c.ebx;  // 004A5205 cmovz edi, ebx
    c.ebp = c.ebp + 0x8C8u;  // 004A5208 add ebp, 0x8C8
    if (c.eax <= c.ebx) {  // 004A5210 jnbe 0x004A521D
        Push(c, 0x4u);  // 004A5212 push 0x04
        Push(c, 0x1u);  // 004A5214 push 0x01
        c.ecx = c.ebp;  // 004A5216 mov ecx, ebp
        CallAt(c, 0x00015A90, 0x004A521D);  // 004A5218 call 0x00015A90
    }
    c.eax = R32(c.ebp);  // 004A521D mov eax, [ebp]
    LoadSS(c, 0, R32(0x83EDA4u));  // 004A5220 movss xmm0, dword ptr [0x0083EDA4]
    c.eax = R32(c.eax);  // 004A5228 mov eax, [eax]
    c.ecx = c.esp + 0x30u;  // 004A522A lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 004A522E push ecx
    c.edx = c.esp + 0x38u;  // 004A522F lea edx, [esp+0x38]
    Push(c, c.edx);  // 004A5233 push edx
    c.ecx = c.esp + 0x34u;  // 004A5234 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 004A5238 push ecx
    c.edx = c.esp + 0x44u;  // 004A5239 lea edx, [esp+0x44]
    Push(c, c.edx);  // 004A523D push edx
    c.ecx = c.esp + 0x38u;  // 004A523E lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 004A5242 push ecx
    c.edx = c.esp + 0x50u;  // 004A5243 lea edx, [esp+0x50]
    Push(c, c.edx);  // 004A5247 push edx
    Push(c, c.ecx);  // 004A5248 push ecx
    c.ecx = c.esp;  // 004A5249 mov ecx, esp
    Push(c, 0x4937D0u);  // 004A524B push 0x4937D0
    Push(c, c.ebx);  // 004A5250 push ebx
    Push(c, c.ebx);  // 004A5251 push ebx
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 004A5252 movss [esp+0x5C], xmm0
    LoadSS(c, 0, R32(0x83EB68u));  // 004A5258 movss xmm0, dword ptr [0x0083EB68]
    Push(c, c.ebx);  // 004A5260 push ebx
    Push(c, c.ebx);  // 004A5261 push ebx
    W32(c.esp + 0x60u, c.esi);  // 004A5262 mov [esp+0x60], esi
    W32(c.esp + 0x6Cu, c.edi);  // 004A5266 mov [esp+0x6C], edi
    W32(c.esp + 0x68u, c.xmm[0].u[0]);  // 004A526A movss [esp+0x68], xmm0
    W32(c.ecx, c.eax);  // 004A5270 mov [ecx], eax
    CallAt(c, 0x004B0540, 0x004A5277);  // 004A5272 call 0x004B0540
    c.esp = c.esp + 0x30u;  // 004A5277 add esp, 0x30
    c.ecx = c.esp + 0x10u;  // 004A527A lea ecx, [esp+0x10]
    W8(c.esp + 0x54u, uint8_t(0x4u));  // 004A527E mov byte ptr [esp+0x54], 0x04
    CallAt(c, 0x0011D640, 0x004A5288);  // 004A5283 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 004A5288 lea ecx, [esp+0x14]
    W8(c.esp + 0x54u, uint8_t(0x3u));  // 004A528C mov byte ptr [esp+0x54], 0x03
    CallAt(c, 0x0011D640, 0x004A5296);  // 004A5291 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 004A5296 lea ecx, [esp+0x18]
    W8(c.esp + 0x54u, uint8_t(0x2u));  // 004A529A mov byte ptr [esp+0x54], 0x02
    CallAt(c, 0x0011D640, 0x004A52A4);  // 004A529F call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 004A52A4 lea ecx, [esp+0x1C]
    W8(c.esp + 0x54u, uint8_t(0x1u));  // 004A52A8 mov byte ptr [esp+0x54], 0x01
    CallAt(c, 0x0011D640, 0x004A52B2);  // 004A52AD call 0x0011D640
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 004A52B2 or ebp, 0xFFFFFFFF
    c.ecx = c.esp + 0x20u;  // 004A52B5 lea ecx, [esp+0x20]
    W32(c.esp + 0x54u, c.ebp);  // 004A52B9 mov [esp+0x54], ebp
    CallAt(c, 0x0011D640, 0x004A52C2);  // 004A52BD call 0x0011D640
    Push(c, c.ecx);  // 004A52C2 push ecx
    c.eax = c.esp;  // 004A52C3 mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 004A52C5 mov [esp+0x40], esp
    W8(c.eax, uint8_t(0x0u));  // 004A52C9 mov byte ptr [eax], 0x00
    CallAt(c, 0x004753A0, 0x004A52D1);  // 004A52CC call 0x004753A0
    c.esi = R32(0x921D04u);  // 004A52D1 mov esi, [0x00921D04]
    c.eax = R32(c.esi + 0x8D0u);  // 004A52D7 mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 004A52DD add esi, 0x8C8
    c.esp = c.esp + 0x4u;  // 004A52E3 add esp, 0x04
    ua = c.eax; ub = c.ebx;
    c.edi = 0xDDC3C0C6u;  // 004A52E8 mov edi, 0xDDC3C0C6
    if (ua <= ub) {  // 004A52ED jnbe 0x004A52FA
        Push(c, 0x4u);  // 004A52EF push 0x04
        Push(c, 0x1u);  // 004A52F1 push 0x01
        c.ecx = c.esi;  // 004A52F3 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004A52FA);  // 004A52F5 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 004A52FA mov esi, [esi]
    Push(c, c.edi);  // 004A52FC push edi
    Push(c, c.ecx);  // 004A52FD push ecx
    c.ecx = R32(c.esi);  // 004A52FE mov ecx, [esi]
    c.eax = c.esp;  // 004A5300 mov eax, esp
    W32(c.esp + 0x44u, c.esp);  // 004A5302 mov [esp+0x44], esp
    W32(c.eax, c.ecx);  // 004A5306 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x004A530D);  // 004A5308 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 004A530D add esp, 0x08
    Push(c, 0x7FC57Cu);  // 004A5310 push 0x7FC57C
    c.ecx = c.esp + 0x24u;  // 004A5315 lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x004A531E);  // 004A5319 call 0x0011EB50
    Push(c, c.ebx);  // 004A531E push ebx
    Push(c, c.ebx);  // 004A531F push ebx
    Push(c, c.ebx);  // 004A5320 push ebx
    c.edx = c.esp + 0x2Cu;  // 004A5321 lea edx, [esp+0x2C]
    Push(c, 0xD786B4Cu);  // 004A5325 push 0xD786B4C
    Push(c, c.edx);  // 004A532A push edx
    W32(c.esp + 0x68u, 0x6u);  // 004A532B mov dword ptr [esp+0x68], 0x06
    CallAt(c, R32(0x9221C4u), 0x004A5339);  // 004A5333 call [0x009221C4]
    c.ecx = R32(0x921D04u);  // 004A5339 mov ecx, [0x00921D04]
    W32(c.ecx + 0x94Cu, c.eax);  // 004A533F mov [ecx+0x94C], eax
    c.esp = c.esp + 0x14u;  // 004A5345 add esp, 0x14
    c.ecx = c.esp + 0x20u;  // 004A5348 lea ecx, [esp+0x20]
    W32(c.esp + 0x54u, c.ebp);  // 004A534C mov [esp+0x54], ebp
    CallAt(c, 0x0011D640, 0x004A5355);  // 004A5350 call 0x0011D640
    c.eax = 0xD786B4Cu;  // 004A5355 mov eax, 0xD786B4C
    Push(c, c.eax);  // 004A535A push eax
    Push(c, c.ecx);  // 004A535B push ecx
    c.ecx = c.esp;  // 004A535C mov ecx, esp
    W32(c.esp + 0x44u, c.esp);  // 004A535E mov [esp+0x44], esp
    Push(c, 0x7FC560u);  // 004A5362 push 0x7FC560
    CallAt(c, 0x0011EB50, 0x004A536C);  // 004A5367 call 0x0011EB50
    CallAt(c, 0x00474830, 0x004A5371);  // 004A536C call 0x00474830
    c.esp = c.esp + 0x4u;  // 004A5371 add esp, 0x04
    c.eax = c.esp;  // 004A5374 mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 004A5376 mov [esp+0x40], esp
    W8(c.eax, uint8_t(0x1u));  // 004A537A mov byte ptr [eax], 0x01
    CallAt(c, 0x004753A0, 0x004A5382);  // 004A537D call 0x004753A0
    LoadSS(c, 0, R32(0x83EBF8u));  // 004A5382 movss xmm0, dword ptr [0x0083EBF8]
    W32(c.esp + 0x40u, c.esp);  // 004A538A mov [esp+0x40], esp
    c.eax = c.esp;  // 004A538E mov eax, esp
    Push(c, c.ecx);  // 004A5390 push ecx
    c.ecx = c.esp;  // 004A5391 mov ecx, esp
    W32(c.esp + 0x44u, c.esp);  // 004A5393 mov [esp+0x44], esp
    Push(c, 0x7FC540u);  // 004A5397 push 0x7FC540
    W32(c.eax, c.xmm[0].u[0]);  // 004A539C movss [eax], xmm0
    CallAt(c, 0x0011EB50, 0x004A53A5);  // 004A53A0 call 0x0011EB50
    CallAt(c, 0x0047D7A0, 0x004A53AA);  // 004A53A5 call 0x0047D7A0
    Push(c, 0x3F000000u);  // 004A53AA push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x004A53B4);  // 004A53AF call 0x0011E4F0
    c.esi = R32(0x921D04u);  // 004A53B4 mov esi, [0x00921D04]
    c.eax = R32(c.esi + 0x8D0u);  // 004A53BA mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 004A53C0 add esi, 0x8C8
    c.esp = c.esp + 0xCu;  // 004A53C6 add esp, 0x0C
    if (c.eax <= c.ebx) {  // 004A53CB jnbe 0x004A53D8
        Push(c, 0x4u);  // 004A53CD push 0x04
        Push(c, 0x1u);  // 004A53CF push 0x01
        c.ecx = c.esi;  // 004A53D1 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004A53D8);  // 004A53D3 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 004A53D8 mov esi, [esi]
    c.eax = R32(c.esi);  // 004A53DA mov eax, [esi]
    Push(c, 0x1u);  // 004A53DC push 0x01
    Push(c, 0x1u);  // 004A53DE push 0x01
    Push(c, 0x1u);  // 004A53E0 push 0x01
    Push(c, c.eax);  // 004A53E2 push eax
    CallAt(c, R32(0x9223A0u), 0x004A53E9);  // 004A53E3 call [0x009223A0]
    c.esi = R32(0x921D04u);  // 004A53E9 mov esi, [0x00921D04]
    c.eax = R32(c.esi + 0x8D0u);  // 004A53EF mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 004A53F5 add esi, 0x8C8
    c.esp = c.esp + 0x10u;  // 004A53FB add esp, 0x10
    if (c.eax <= 0x2u) {  // 004A5401 jnbe 0x004A540E
        Push(c, 0x6u);  // 004A5403 push 0x06
        Push(c, 0x3u);  // 004A5405 push 0x03
        c.ecx = c.esi;  // 004A5407 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004A540E);  // 004A5409 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004A540E mov eax, [esi]
    Push(c, 0x1u);  // 004A5410 push 0x01
    c.eax = c.eax + 0x8u;  // 004A5412 add eax, 0x08
    c.eax = R32(c.eax);  // 004A5415 mov eax, [eax]
    Push(c, 0x1u);  // 004A5417 push 0x01
    Push(c, 0x1u);  // 004A5419 push 0x01
    Push(c, c.eax);  // 004A541B push eax
    CallAt(c, R32(0x9223A0u), 0x004A5422);  // 004A541C call [0x009223A0]
    c.esp = c.esp + 0x10u;  // 004A5422 add esp, 0x10
    Push(c, 0x7FC520u);  // 004A5425 push 0x7FC520
    c.ecx = c.esp + 0x24u;  // 004A542A lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x004A5433);  // 004A542E call 0x0011EB50
    c.eax = 0xE2A210CFu;  // 004A5433 mov eax, 0xE2A210CF
    Push(c, c.eax);  // 004A5438 push eax
    Push(c, c.ecx);  // 004A5439 push ecx
    W32(c.esp + 0x44u, c.esp);  // 004A543A mov [esp+0x44], esp
    c.esi = c.esp;  // 004A543E mov esi, esp
    Push(c, c.ebx);  // 004A5440 push ebx
    Push(c, c.ebx);  // 004A5441 push ebx
    Push(c, c.ebx);  // 004A5442 push ebx
    c.edx = c.esp + 0x34u;  // 004A5443 lea edx, [esp+0x34]
    Push(c, 0xD786B4Cu);  // 004A5447 push 0xD786B4C
    Push(c, c.edx);  // 004A544C push edx
    W32(c.esp + 0x70u, 0x7u);  // 004A544D mov dword ptr [esp+0x70], 0x07
    CallAt(c, R32(0x9221C4u), 0x004A545B);  // 004A5455 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004A545B add esp, 0x14
    W32(c.esi, c.eax);  // 004A545E mov [esi], eax
    CallAt(c, 0x0011E570, 0x004A5465);  // 004A5460 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 004A5465 add esp, 0x08
    c.ecx = c.esp + 0x20u;  // 004A5468 lea ecx, [esp+0x20]
    W32(c.esp + 0x54u, c.ebp);  // 004A546C mov [esp+0x54], ebp
    CallAt(c, 0x0011D640, 0x004A5475);  // 004A5470 call 0x0011D640
    W32(c.esp + 0x40u, c.ebx);  // 004A5475 mov [esp+0x40], ebx
    W32(c.esp + 0x44u, c.ebx);  // 004A5479 mov [esp+0x44], ebx
    W32(c.esp + 0x48u, c.ebx);  // 004A547D mov [esp+0x48], ebx
    W32(c.esp + 0x54u, 0x8u);  // 004A5481 mov dword ptr [esp+0x54], 0x08
    c.esi = 0x1u;  // 004A5489 mov esi, 0x01
    c.edi = c.edi;  // 004A548E mov edi, edi
loc_004A5490:
    Push(c, c.esi);  // 004A5490 push esi
    c.eax = c.esp + 0x40u;  // 004A5491 lea eax, [esp+0x40]
    Push(c, 0x7FC50Cu);  // 004A5495 push 0x7FC50C
    Push(c, c.eax);  // 004A549A push eax
    CallAt(c, 0x0011A7D0, 0x004A54A0);  // 004A549B call 0x0011A7D0
    Push(c, c.ebx);  // 004A54A0 push ebx
    Push(c, c.ebx);  // 004A54A1 push ebx
    Push(c, c.ebx);  // 004A54A2 push ebx
    Push(c, 0xD786B4Cu);  // 004A54A3 push 0xD786B4C
    Push(c, c.eax);  // 004A54A8 push eax
    W8(c.esp + 0x74u, uint8_t(0x9u));  // 004A54A9 mov byte ptr [esp+0x74], 0x09
    CallAt(c, R32(0x9221C4u), 0x004A54B4);  // 004A54AE call [0x009221C4]
    c.ebp = c.eax;  // 004A54B4 mov ebp, eax
    c.eax = R32(c.esp + 0x68u);  // 004A54B6 mov eax, [esp+0x68]
    c.esp = c.esp + 0x20u;  // 004A54BA add esp, 0x20
    if (c.esi >= c.eax) {  // 004A54BF jb 0x004A54D2
        c.edx = c.esi + 0x4u;  // 004A54C1 lea edx, [esi+0x04]
        Push(c, c.edx);  // 004A54C4 push edx
        c.eax = c.esi + 0x1u;  // 004A54C5 lea eax, [esi+0x01]
        Push(c, c.eax);  // 004A54C8 push eax
        c.ecx = c.esp + 0x48u;  // 004A54C9 lea ecx, [esp+0x48]
        CallAt(c, 0x00015A90, 0x004A54D2);  // 004A54CD call 0x00015A90
    }
    c.ecx = R32(c.esp + 0x40u);  // 004A54D2 mov ecx, [esp+0x40]
    c.edi = c.ecx + c.esi * 4;  // 004A54D6 lea edi, [ecx+esi*4]
    c.eax = c.edi;  // 004A54D9 mov eax, edi
    c.ecx = c.esp + 0x3Cu;  // 004A54DB lea ecx, [esp+0x3C]
    W32(c.eax, c.ebp);  // 004A54DF mov [eax], ebp
    W8(c.esp + 0x54u, uint8_t(0x8u));  // 004A54E1 mov byte ptr [esp+0x54], 0x08
    CallAt(c, 0x0011D640, 0x004A54EB);  // 004A54E6 call 0x0011D640
    Push(c, c.esi);  // 004A54EB push esi
    c.edx = c.esp + 0x3Cu;  // 004A54EC lea edx, [esp+0x3C]
    Push(c, 0x7FC500u);  // 004A54F0 push 0x7FC500
    Push(c, c.edx);  // 004A54F5 push edx
    CallAt(c, 0x0011A7D0, 0x004A54FB);  // 004A54F6 call 0x0011A7D0
    c.esp = c.esp + 0xCu;  // 004A54FB add esp, 0x0C
    c.ebp = c.eax;  // 004A54FE mov ebp, eax
    ua = c.esi; ub = R32(c.esp + 0x48u);
    W8(c.esp + 0x54u, uint8_t(0xAu));  // 004A5504 mov byte ptr [esp+0x54], 0x0A
    if (ua >= ub) {  // 004A5509 jb 0x004A5523
        c.eax = c.esi + 0x4u;  // 004A550B lea eax, [esi+0x04]
        Push(c, c.eax);  // 004A550E push eax
        c.ecx = c.esi + 0x1u;  // 004A550F lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 004A5512 push ecx
        c.ecx = c.esp + 0x48u;  // 004A5513 lea ecx, [esp+0x48]
        CallAt(c, 0x00015A90, 0x004A551C);  // 004A5517 call 0x00015A90
        c.edx = R32(c.esp + 0x40u);  // 004A551C mov edx, [esp+0x40]
        c.edi = c.edx + c.esi * 4;  // 004A5520 lea edi, [edx+esi*4]
    }
    Push(c, c.ecx);  // 004A5523 push ecx
    c.ecx = c.esp;  // 004A5524 mov ecx, esp
    W32(c.esp + 0x38u, c.esp);  // 004A5526 mov [esp+0x38], esp
    Push(c, c.ebp);  // 004A552A push ebp
    CallAt(c, 0x0011D5E0, 0x004A5530);  // 004A552B call 0x0011D5E0
    c.eax = R32(c.edi);  // 004A5530 mov eax, [edi]
    Push(c, c.eax);  // 004A5532 push eax
    CallAt(c, R32(0x922C44u), 0x004A5539);  // 004A5533 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 004A5539 add esp, 0x08
    c.ecx = c.esp + 0x38u;  // 004A553C lea ecx, [esp+0x38]
    W8(c.esp + 0x54u, uint8_t(0x8u));  // 004A5540 mov byte ptr [esp+0x54], 0x08
    CallAt(c, 0x0011D640, 0x004A554A);  // 004A5545 call 0x0011D640
    if (c.esi >= R32(c.esp + 0x48u)) {  // 004A554E jb 0x004A5568
        c.ecx = c.esi + 0x4u;  // 004A5550 lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 004A5553 push ecx
        c.edx = c.esi + 0x1u;  // 004A5554 lea edx, [esi+0x01]
        Push(c, c.edx);  // 004A5557 push edx
        c.ecx = c.esp + 0x48u;  // 004A5558 lea ecx, [esp+0x48]
        CallAt(c, 0x00015A90, 0x004A5561);  // 004A555C call 0x00015A90
        c.eax = R32(c.esp + 0x40u);  // 004A5561 mov eax, [esp+0x40]
        c.edi = c.eax + c.esi * 4;  // 004A5565 lea edi, [eax+esi*4]
    }
    c.edi = R32(c.edi);  // 004A5568 mov edi, [edi]
    Push(c, 0xCu);  // 004A556A push 0x0C
    CallAt(c, R32(0x922928u), 0x004A5572);  // 004A556C call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004A5572 add esp, 0x04
    if (c.eax != c.ebx) {  // 004A5577 jz 0x004A558B
        W32(c.eax, 0x7F5BA0u);  // 004A5579 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4A2230u);  // 004A557F mov dword ptr [eax+0x04], 0x4A2230
        W32(c.eax + 0x8u, c.edi);  // 004A5586 mov [eax+0x08], edi
        goto loc_004A558D;  // 004A5589 jmp 0x004A558D
    }
    c.eax = 0u;  // 004A558B xor eax, eax
loc_004A558D:
    Push(c, c.ebx);  // 004A558D push ebx
    Push(c, c.eax);  // 004A558E push eax
    Push(c, c.edi);  // 004A558F push edi
    Push(c, c.ebx);  // 004A5590 push ebx
    Push(c, c.ebx);  // 004A5591 push ebx
    Push(c, c.ebx);  // 004A5592 push ebx
    CallAt(c, R32(0x92216Cu), 0x004A5599);  // 004A5593 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 004A5599 add esp, 0x18
    c.esi = c.esi + 1u;  // 004A559C inc esi
    c.eax = 0u;  // 004A559D xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(0x5u)) ? 1u : 0u);  // 004A55A2 setl al
    if (c.eax != c.ebx) goto loc_004A5490;  // 004A55A7 jnz 0x004A5490
    Push(c, 0x7FC4F0u);  // 004A55AD push 0x7FC4F0
    c.ecx = c.esp + 0x1Cu;  // 004A55B2 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x004A55BB);  // 004A55B6 call 0x0011EB50
    Push(c, 0x82DDA8u);  // 004A55BB push 0x82DDA8
    c.ecx = c.esp + 0x20u;  // 004A55C0 lea ecx, [esp+0x20]
    W8(c.esp + 0x58u, uint8_t(0xBu));  // 004A55C4 mov byte ptr [esp+0x58], 0x0B
    CallAt(c, 0x0011EB50, 0x004A55CE);  // 004A55C9 call 0x0011EB50
    Push(c, 0x7FC4E0u);  // 004A55CE push 0x7FC4E0
    c.ecx = c.esp + 0x24u;  // 004A55D3 lea ecx, [esp+0x24]
    W8(c.esp + 0x58u, uint8_t(0xCu));  // 004A55D7 mov byte ptr [esp+0x58], 0x0C
    CallAt(c, 0x0011EB50, 0x004A55E1);  // 004A55DC call 0x0011EB50
    c.edi = R32(0x922E84u);  // 004A55E1 mov edi, [0x00922E84]
    Push(c, c.ebx);  // 004A55E7 push ebx
    Push(c, c.ebx);  // 004A55E8 push ebx
    Push(c, c.ebx);  // 004A55E9 push ebx
    c.ecx = c.esp + 0x24u;  // 004A55EA lea ecx, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 004A55EE push 0xD786B4C
    Push(c, c.ecx);  // 004A55F3 push ecx
    W8(c.esp + 0x68u, uint8_t(0xDu));  // 004A55F4 mov byte ptr [esp+0x68], 0x0D
    CallAt(c, R32(0x9221C4u), 0x004A55FF);  // 004A55F9 call [0x009221C4]
    Push(c, c.ebx);  // 004A55FF push ebx
    Push(c, c.ebx);  // 004A5600 push ebx
    c.edx = c.esp + 0x38u;  // 004A5601 lea edx, [esp+0x38]
    c.ebp = c.eax;  // 004A5605 mov ebp, eax
    Push(c, c.edx);  // 004A5607 push edx
    c.eax = c.esp + 0x40u;  // 004A5608 lea eax, [esp+0x40]
    Push(c, c.eax);  // 004A560C push eax
    CallAt(c, R32(0x9221CCu), 0x004A5613);  // 004A560D call [0x009221CC]
    c.esi = c.eax;  // 004A5613 mov esi, eax
    c.esp = c.esp + 0x24u;  // 004A5615 add esp, 0x24
    zf = c.esi == 0xFFFFFFFFu;  // 004A5618 cmp esi, 0xFFFFFFFF
    if (zf) c.esi = c.ebx;  // 004A561B cmovz esi, ebx
    c.ebx = R32(0x921D04u);  // 004A561E mov ebx, [0x00921D04]
    c.eax = R32(c.ebx + 0x8D0u);  // 004A5624 mov eax, [ebx+0x8D0]
    c.ebx = c.ebx + 0x8C8u;  // 004A562A add ebx, 0x8C8
    if (int32_t(c.eax) == 0) {  // 004A5632 jnbe 0x004A563F
        Push(c, 0x4u);  // 004A5634 push 0x04
        Push(c, 0x1u);  // 004A5636 push 0x01
        c.ecx = c.ebx;  // 004A5638 mov ecx, ebx
        CallAt(c, 0x00015A90, 0x004A563F);  // 004A563A call 0x00015A90
    }
    c.eax = R32(c.ebx);  // 004A563F mov eax, [ebx]
    c.eax = R32(c.eax);  // 004A5641 mov eax, [eax]
    LoadSS(c, 0, R32(0x83EDA4u));  // 004A5643 movss xmm0, dword ptr [0x0083EDA4]
    Push(c, c.ecx);  // 004A564B push ecx
    c.ecx = c.esp;  // 004A564C mov ecx, esp
    W32(c.ecx, c.xmm[0].u[0]);  // 004A564E movss [ecx], xmm0
    LoadSS(c, 0, R32(0x83EB68u));  // 004A5652 movss xmm0, dword ptr [0x0083EB68]
    Push(c, c.ecx);  // 004A565A push ecx
    c.ecx = c.esp;  // 004A565B mov ecx, esp
    Push(c, c.ecx);  // 004A565D push ecx
    W32(c.ecx, c.edi);  // 004A565E mov [ecx], edi
    c.ecx = c.esp;  // 004A5660 mov ecx, esp
    Push(c, c.ecx);  // 004A5662 push ecx
    W32(c.ecx, c.xmm[0].u[0]);  // 004A5663 movss [ecx], xmm0
    c.ecx = c.esp;  // 004A5667 mov ecx, esp
    Push(c, c.esi);  // 004A5669 push esi
    W32(c.ecx, c.ebp);  // 004A566A mov [ecx], ebp
    Push(c, c.ecx);  // 004A566C push ecx
    c.ecx = c.esp;  // 004A566D mov ecx, esp
    W32(c.ecx, c.eax);  // 004A566F mov [ecx], eax
    CallAt(c, 0x00490C40, 0x004A5676);  // 004A5671 call 0x00490C40
    c.esp = c.esp + 0x18u;  // 004A5676 add esp, 0x18
    c.ecx = c.esp + 0x20u;  // 004A5679 lea ecx, [esp+0x20]
    W8(c.esp + 0x54u, uint8_t(0xCu));  // 004A567D mov byte ptr [esp+0x54], 0x0C
    CallAt(c, 0x0011D640, 0x004A5687);  // 004A5682 call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 004A5687 lea ecx, [esp+0x1C]
    W8(c.esp + 0x54u, uint8_t(0xBu));  // 004A568B mov byte ptr [esp+0x54], 0x0B
    CallAt(c, 0x0011D640, 0x004A5695);  // 004A5690 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 004A5695 lea ecx, [esp+0x18]
    W8(c.esp + 0x54u, uint8_t(0x8u));  // 004A5699 mov byte ptr [esp+0x54], 0x08
    CallAt(c, 0x0011D640, 0x004A56A3);  // 004A569E call 0x0011D640
    c.esi = R32(0x921D04u);  // 004A56A3 mov esi, [0x00921D04]
    c.eax = R32(c.esi + 0x8D0u);  // 004A56A9 mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 004A56AF add esi, 0x8C8
    if (int32_t(c.eax) == 0) {  // 004A56B7 jnbe 0x004A56C4
        Push(c, 0x4u);  // 004A56B9 push 0x04
        Push(c, 0x1u);  // 004A56BB push 0x01
        c.ecx = c.esi;  // 004A56BD mov ecx, esi
        CallAt(c, 0x00015A90, 0x004A56C4);  // 004A56BF call 0x00015A90
    }
    c.esi = R32(c.esi);  // 004A56C4 mov esi, [esi]
    c.ecx = R32(c.esi);  // 004A56C6 mov ecx, [esi]
    Push(c, 0x47C34F80u);  // 004A56C8 push 0x47C34F80
    Push(c, c.ecx);  // 004A56CD push ecx
    CallAt(c, R32(0x922CFCu), 0x004A56D4);  // 004A56CE call [0x00922CFC]
    c.esi = R32(0x921D04u);  // 004A56D4 mov esi, [0x00921D04]
    c.eax = R32(c.esi + 0x8D0u);  // 004A56DA mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 004A56E0 add esi, 0x8C8
    c.esp = c.esp + 0x8u;  // 004A56E6 add esp, 0x08
    if (int32_t(c.eax) == 0) {  // 004A56EB jnbe 0x004A56F8
        Push(c, 0x4u);  // 004A56ED push 0x04
        Push(c, 0x1u);  // 004A56EF push 0x01
        c.ecx = c.esi;  // 004A56F1 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004A56F8);  // 004A56F3 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 004A56F8 mov esi, [esi]
    c.edx = R32(c.esi);  // 004A56FA mov edx, [esi]
    Push(c, 0x1u);  // 004A56FC push 0x01
    Push(c, c.edx);  // 004A56FE push edx
    CallAt(c, R32(0x922D14u), 0x004A5705);  // 004A56FF call [0x00922D14]
    c.esi = R32(0x921D04u);  // 004A5705 mov esi, [0x00921D04]
    c.eax = R32(c.esi + 0x8D0u);  // 004A570B mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 004A5711 add esi, 0x8C8
    c.edi = 0x2u;  // 004A5717 mov edi, 0x02
    c.esp = c.esp + 0x8u;  // 004A571C add esp, 0x08
    if (c.eax <= c.edi) {  // 004A5721 jnbe 0x004A572E
        Push(c, 0x6u);  // 004A5723 push 0x06
        Push(c, 0x3u);  // 004A5725 push 0x03
        c.ecx = c.esi;  // 004A5727 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004A572E);  // 004A5729 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004A572E mov eax, [esi]
    c.eax = c.eax + 0x8u;  // 004A5730 add eax, 0x08
    c.eax = R32(c.eax);  // 004A5733 mov eax, [eax]
    Push(c, 0x47C34F80u);  // 004A5735 push 0x47C34F80
    Push(c, c.eax);  // 004A573A push eax
    CallAt(c, R32(0x922CFCu), 0x004A5741);  // 004A573B call [0x00922CFC]
    c.esi = R32(0x921D04u);  // 004A5741 mov esi, [0x00921D04]
    c.eax = R32(c.esi + 0x8D0u);  // 004A5747 mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 004A574D add esi, 0x8C8
    c.esp = c.esp + 0x8u;  // 004A5753 add esp, 0x08
    if (c.eax <= c.edi) {  // 004A5758 jnbe 0x004A5765
        Push(c, 0x6u);  // 004A575A push 0x06
        Push(c, 0x3u);  // 004A575C push 0x03
        c.ecx = c.esi;  // 004A575E mov ecx, esi
        CallAt(c, 0x00015A90, 0x004A5765);  // 004A5760 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004A5765 mov eax, [esi]
    c.ecx = R32(c.eax + 0x8u);  // 004A5767 mov ecx, [eax+0x08]
    c.eax = c.eax + 0x8u;  // 004A576A add eax, 0x08
    Push(c, 0x1u);  // 004A576D push 0x01
    Push(c, c.ecx);  // 004A576F push ecx
    CallAt(c, R32(0x922D14u), 0x004A5776);  // 004A5770 call [0x00922D14]
    c.esp = c.esp + 0x4u;  // 004A5776 add esp, 0x04
    c.eax = c.esp;  // 004A5779 mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 004A577B mov [esp+0x40], esp
    W8(c.eax, uint8_t(0x0u));  // 004A577F mov byte ptr [eax], 0x00
    CallAt(c, 0x004753A0, 0x004A5787);  // 004A5782 call 0x004753A0
    c.esp = c.esp + 0x4u;  // 004A5787 add esp, 0x04
    Push(c, 0x82DDA8u);  // 004A578A push 0x82DDA8
    c.ecx = c.esp + 0x20u;  // 004A578F lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x004A5798);  // 004A5793 call 0x0011EB50
    SetLow8(c.ebx, 0xEu);  // 004A5798 mov bl, 0x0E
    Push(c, 0x7FC4C8u);  // 004A579A push 0x7FC4C8
    c.ecx = c.esp + 0x24u;  // 004A579F lea ecx, [esp+0x24]
    W8(c.esp + 0x58u, uint8_t((c.ebx & 0xFF)));  // 004A57A3 mov byte ptr [esp+0x58], bl
    CallAt(c, 0x0011EB50, 0x004A57AC);  // 004A57A7 call 0x0011EB50
    Push(c, 0x0u);  // 004A57AC push 0x00
    Push(c, 0x0u);  // 004A57AE push 0x00
    c.edx = c.esp + 0x24u;  // 004A57B0 lea edx, [esp+0x24]
    Push(c, c.edx);  // 004A57B4 push edx
    c.eax = c.esp + 0x2Cu;  // 004A57B5 lea eax, [esp+0x2C]
    Push(c, c.eax);  // 004A57B9 push eax
    W8(c.esp + 0x64u, uint8_t(0xFu));  // 004A57BA mov byte ptr [esp+0x64], 0x0F
    CallAt(c, R32(0x9221CCu), 0x004A57C5);  // 004A57BF call [0x009221CC]
    c.edi = c.eax;  // 004A57C5 mov edi, eax
    c.esp = c.esp + 0x10u;  // 004A57C7 add esp, 0x10
    if (c.edi == 0xFFFFFFFFu) {  // 004A57CD jnz 0x004A57D1
        c.edi = 0u;  // 004A57CF xor edi, edi
    }
    c.esi = R32(0x921D04u);  // 004A57D1 mov esi, [0x00921D04]
    c.eax = R32(c.esi + 0x8D0u);  // 004A57D7 mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 004A57DD add esi, 0x8C8
    if (int32_t(c.eax) == 0) {  // 004A57E5 jnbe 0x004A57F2
        Push(c, 0x4u);  // 004A57E7 push 0x04
        Push(c, 0x1u);  // 004A57E9 push 0x01
        c.ecx = c.esi;  // 004A57EB mov ecx, esi
        CallAt(c, 0x00015A90, 0x004A57F2);  // 004A57ED call 0x00015A90
    }
    c.esi = R32(c.esi);  // 004A57F2 mov esi, [esi]
    c.esi = R32(c.esi);  // 004A57F4 mov esi, [esi]
    Push(c, 0x10u);  // 004A57F6 push 0x10
    CallAt(c, R32(0x922928u), 0x004A57FE);  // 004A57F8 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004A57FE add esp, 0x04
    ua = c.eax;
    c.ebp = 0x472540u;  // 004A5803 mov ebp, 0x472540
    if (ua != 0) {  // 004A5808 jz 0x004A581B
        W32(c.eax, 0x7F4AACu);  // 004A580A mov dword ptr [eax], 0x7F4AAC
        W32(c.eax + 0x4u, c.ebp);  // 004A5810 mov [eax+0x04], ebp
        W32(c.eax + 0x8u, c.esi);  // 004A5813 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.edi);  // 004A5816 mov [eax+0x0C], edi
        goto loc_004A581D;  // 004A5819 jmp 0x004A581D
    }
    c.eax = 0u;  // 004A581B xor eax, eax
loc_004A581D:
    Push(c, 0x0u);  // 004A581D push 0x00
    Push(c, c.eax);  // 004A581F push eax
    Push(c, c.esi);  // 004A5820 push esi
    Push(c, 0x0u);  // 004A5821 push 0x00
    Push(c, 0x0u);  // 004A5823 push 0x00
    Push(c, 0x0u);  // 004A5825 push 0x00
    CallAt(c, R32(0x92216Cu), 0x004A582D);  // 004A5827 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 004A582D add esp, 0x18
    c.ecx = c.esp + 0x20u;  // 004A5830 lea ecx, [esp+0x20]
    W8(c.esp + 0x54u, uint8_t((c.ebx & 0xFF)));  // 004A5834 mov byte ptr [esp+0x54], bl
    CallAt(c, 0x0011D640, 0x004A583D);  // 004A5838 call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 004A583D lea ecx, [esp+0x1C]
    W8(c.esp + 0x54u, uint8_t(0x8u));  // 004A5841 mov byte ptr [esp+0x54], 0x08
    CallAt(c, 0x0011D640, 0x004A584B);  // 004A5846 call 0x0011D640
    Push(c, 0x82DDA8u);  // 004A584B push 0x82DDA8
    c.ecx = c.esp + 0x20u;  // 004A5850 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x004A5859);  // 004A5854 call 0x0011EB50
    Push(c, 0x7FC4B0u);  // 004A5859 push 0x7FC4B0
    c.ecx = c.esp + 0x24u;  // 004A585E lea ecx, [esp+0x24]
    W8(c.esp + 0x58u, uint8_t(0x10u));  // 004A5862 mov byte ptr [esp+0x58], 0x10
    CallAt(c, 0x0011EB50, 0x004A586C);  // 004A5867 call 0x0011EB50
    Push(c, 0x0u);  // 004A586C push 0x00
    Push(c, 0x0u);  // 004A586E push 0x00
    c.ecx = c.esp + 0x24u;  // 004A5870 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 004A5874 push ecx
    c.edx = c.esp + 0x2Cu;  // 004A5875 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 004A5879 push edx
    W8(c.esp + 0x64u, uint8_t(0x11u));  // 004A587A mov byte ptr [esp+0x64], 0x11
    CallAt(c, R32(0x9221CCu), 0x004A5885);  // 004A587F call [0x009221CC]
    c.edi = c.eax;  // 004A5885 mov edi, eax
    c.esp = c.esp + 0x10u;  // 004A5887 add esp, 0x10
    if (c.edi == 0xFFFFFFFFu) {  // 004A588D jnz 0x004A5891
        c.edi = 0u;  // 004A588F xor edi, edi
    }
    c.esi = R32(0x921D04u);  // 004A5891 mov esi, [0x00921D04]
    c.eax = R32(c.esi + 0x8D0u);  // 004A5897 mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 004A589D add esi, 0x8C8
    if (c.eax <= 0x2u) {  // 004A58A6 jnbe 0x004A58B3
        Push(c, 0x6u);  // 004A58A8 push 0x06
        Push(c, 0x3u);  // 004A58AA push 0x03
        c.ecx = c.esi;  // 004A58AC mov ecx, esi
        CallAt(c, 0x00015A90, 0x004A58B3);  // 004A58AE call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004A58B3 mov eax, [esi]
    c.esi = R32(c.eax + 0x8u);  // 004A58B5 mov esi, [eax+0x08]
    c.eax = c.eax + 0x8u;  // 004A58B8 add eax, 0x08
    Push(c, 0x10u);  // 004A58BB push 0x10
    CallAt(c, R32(0x922928u), 0x004A58C3);  // 004A58BD call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004A58C3 add esp, 0x04
    if (c.eax != 0) {  // 004A58C8 jz 0x004A58DB
        W32(c.eax, 0x7F4AACu);  // 004A58CA mov dword ptr [eax], 0x7F4AAC
        W32(c.eax + 0x4u, c.ebp);  // 004A58D0 mov [eax+0x04], ebp
        W32(c.eax + 0x8u, c.esi);  // 004A58D3 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.edi);  // 004A58D6 mov [eax+0x0C], edi
        goto loc_004A58DD;  // 004A58D9 jmp 0x004A58DD
    }
    c.eax = 0u;  // 004A58DB xor eax, eax
loc_004A58DD:
    Push(c, 0x0u);  // 004A58DD push 0x00
    Push(c, c.eax);  // 004A58DF push eax
    Push(c, c.esi);  // 004A58E0 push esi
    Push(c, 0x0u);  // 004A58E1 push 0x00
    Push(c, 0x0u);  // 004A58E3 push 0x00
    Push(c, 0x0u);  // 004A58E5 push 0x00
    CallAt(c, R32(0x92216Cu), 0x004A58ED);  // 004A58E7 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 004A58ED add esp, 0x18
    c.ecx = c.esp + 0x20u;  // 004A58F0 lea ecx, [esp+0x20]
    W8(c.esp + 0x54u, uint8_t(0x10u));  // 004A58F4 mov byte ptr [esp+0x54], 0x10
    CallAt(c, 0x0011D640, 0x004A58FE);  // 004A58F9 call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 004A58FE lea ecx, [esp+0x1C]
    W8(c.esp + 0x54u, uint8_t(0x8u));  // 004A5902 mov byte ptr [esp+0x54], 0x08
    CallAt(c, 0x0011D640, 0x004A590C);  // 004A5907 call 0x0011D640
    Push(c, 0x7FC498u);  // 004A590C push 0x7FC498
    c.ecx = c.esp + 0x24u;  // 004A5911 lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x004A591A);  // 004A5915 call 0x0011EB50
    c.eax = 0xE2A210CFu;  // 004A591A mov eax, 0xE2A210CF
    Push(c, c.eax);  // 004A591F push eax
    Push(c, c.ecx);  // 004A5920 push ecx
    W32(c.esp + 0x44u, c.esp);  // 004A5921 mov [esp+0x44], esp
    c.esi = c.esp;  // 004A5925 mov esi, esp
    Push(c, 0x0u);  // 004A5927 push 0x00
    Push(c, 0x0u);  // 004A5929 push 0x00
    Push(c, 0x0u);  // 004A592B push 0x00
    c.eax = c.esp + 0x34u;  // 004A592D lea eax, [esp+0x34]
    Push(c, 0xD786B4Cu);  // 004A5931 push 0xD786B4C
    Push(c, c.eax);  // 004A5936 push eax
    W8(c.esp + 0x70u, uint8_t(0x12u));  // 004A5937 mov byte ptr [esp+0x70], 0x12
    CallAt(c, R32(0x9221C4u), 0x004A5942);  // 004A593C call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004A5942 add esp, 0x14
    W32(c.esi, c.eax);  // 004A5945 mov [esi], eax
    CallAt(c, 0x0011E570, 0x004A594C);  // 004A5947 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 004A594C add esp, 0x08
    c.ecx = c.esp + 0x20u;  // 004A594F lea ecx, [esp+0x20]
    W8(c.esp + 0x54u, uint8_t(0x8u));  // 004A5953 mov byte ptr [esp+0x54], 0x08
    CallAt(c, 0x0011D640, 0x004A595D);  // 004A5958 call 0x0011D640
    c.eax = R32(0x921D04u);  // 004A595D mov eax, [0x00921D04]
    if (c.eax != 0) {  // 004A5964 jz 0x004A596B
        c.eax = c.eax + 0x4u;  // 004A5966 add eax, 0x04
        goto loc_004A596D;  // 004A5969 jmp 0x004A596D
    }
    c.eax = 0u;  // 004A596B xor eax, eax
loc_004A596D:
    c.eax = R32(c.eax);  // 004A596D mov eax, [eax]
    Push(c, 0xA338A980u);  // 004A596F push 0xA338A980
    Push(c, c.eax);  // 004A5974 push eax
    CallAt(c, R32(0x9221A4u), 0x004A597B);  // 004A5975 call [0x009221A4]
    c.ecx = R32(0x921D04u);  // 004A597B mov ecx, [0x00921D04]
    c.esp = c.esp + 0x8u;  // 004A5981 add esp, 0x08
    c.eax = 0xD786B4Cu;  // 004A5984 mov eax, 0xD786B4C
    Push(c, c.eax);  // 004A5989 push eax
    Push(c, c.ecx);  // 004A598A push ecx
    W8(c.ecx + 0x854u, uint8_t(0x1u));  // 004A598B mov byte ptr [ecx+0x854], 0x01
    c.ecx = c.esp;  // 004A5992 mov ecx, esp
    W32(c.esp + 0x44u, c.esp);  // 004A5994 mov [esp+0x44], esp
    Push(c, 0x7FC488u);  // 004A5998 push 0x7FC488
    CallAt(c, 0x0011EB50, 0x004A59A2);  // 004A599D call 0x0011EB50
    CallAt(c, 0x00474830, 0x004A59A7);  // 004A59A2 call 0x00474830
    c.esp = c.esp + 0x4u;  // 004A59A7 add esp, 0x04
    c.eax = c.esp;  // 004A59AA mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 004A59AC mov [esp+0x40], esp
    W8(c.eax, uint8_t(0x1u));  // 004A59B0 mov byte ptr [eax], 0x01
    CallAt(c, 0x004753A0, 0x004A59B8);  // 004A59B3 call 0x004753A0
    LoadSS(c, 0, R32(0x83EB24u));  // 004A59B8 movss xmm0, dword ptr [0x0083EB24]
    W32(c.esp + 0x40u, c.esp);  // 004A59C0 mov [esp+0x40], esp
    c.eax = c.esp;  // 004A59C4 mov eax, esp
    Push(c, c.ecx);  // 004A59C6 push ecx
    c.ecx = c.esp;  // 004A59C7 mov ecx, esp
    W32(c.esp + 0x44u, c.esp);  // 004A59C9 mov [esp+0x44], esp
    Push(c, 0x7FC468u);  // 004A59CD push 0x7FC468
    W32(c.eax, c.xmm[0].u[0]);  // 004A59D2 movss [eax], xmm0
    CallAt(c, 0x0011EB50, 0x004A59DB);  // 004A59D6 call 0x0011EB50
    CallAt(c, 0x0047D7A0, 0x004A59E0);  // 004A59DB call 0x0047D7A0
    c.eax = R32(0x921D04u);  // 004A59E0 mov eax, [0x00921D04]
    c.esp = c.esp + 0x8u;  // 004A59E5 add esp, 0x08
    if (c.eax != 0) {  // 004A59EA jz 0x004A59F1
        c.eax = c.eax + 0x4u;  // 004A59EC add eax, 0x04
        goto loc_004A59F3;  // 004A59EF jmp 0x004A59F3
    }
    c.eax = 0u;  // 004A59F1 xor eax, eax
loc_004A59F3:
    c.eax = R32(c.eax);  // 004A59F3 mov eax, [eax]
    Push(c, 0x57B7B03Fu);  // 004A59F5 push 0x57B7B03F
    Push(c, c.eax);  // 004A59FA push eax
    CallAt(c, R32(0x9221A4u), 0x004A5A01);  // 004A59FB call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 004A5A01 add esp, 0x08
    Push(c, 0x7FC44Cu);  // 004A5A04 push 0x7FC44C
    c.ecx = c.esp + 0x24u;  // 004A5A09 lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x004A5A12);  // 004A5A0D call 0x0011EB50
    c.eax = 0xE2A210CFu;  // 004A5A12 mov eax, 0xE2A210CF
    Push(c, c.eax);  // 004A5A17 push eax
    Push(c, c.ecx);  // 004A5A18 push ecx
    W32(c.esp + 0x44u, c.esp);  // 004A5A19 mov [esp+0x44], esp
    c.esi = c.esp;  // 004A5A1D mov esi, esp
    Push(c, 0x0u);  // 004A5A1F push 0x00
    Push(c, 0x0u);  // 004A5A21 push 0x00
    Push(c, 0x0u);  // 004A5A23 push 0x00
    c.edx = c.esp + 0x34u;  // 004A5A25 lea edx, [esp+0x34]
    Push(c, 0xD786B4Cu);  // 004A5A29 push 0xD786B4C
    Push(c, c.edx);  // 004A5A2E push edx
    W8(c.esp + 0x70u, uint8_t(0x13u));  // 004A5A2F mov byte ptr [esp+0x70], 0x13
    CallAt(c, R32(0x9221C4u), 0x004A5A3A);  // 004A5A34 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004A5A3A add esp, 0x14
    W32(c.esi, c.eax);  // 004A5A3D mov [esi], eax
    CallAt(c, 0x0011E570, 0x004A5A44);  // 004A5A3F call 0x0011E570
    c.esp = c.esp + 0x8u;  // 004A5A44 add esp, 0x08
    c.ecx = c.esp + 0x20u;  // 004A5A47 lea ecx, [esp+0x20]
    W8(c.esp + 0x54u, uint8_t(0x8u));  // 004A5A4B mov byte ptr [esp+0x54], 0x08
    CallAt(c, 0x0011D640, 0x004A5A55);  // 004A5A50 call 0x0011D640
    Push(c, 0x3F000000u);  // 004A5A55 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x004A5A5F);  // 004A5A5A call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 004A5A5F add esp, 0x04
    c.eax = 0xD786B4Cu;  // 004A5A62 mov eax, 0xD786B4C
    Push(c, c.eax);  // 004A5A67 push eax
    Push(c, c.ecx);  // 004A5A68 push ecx
    c.ecx = c.esp;  // 004A5A69 mov ecx, esp
    W32(c.esp + 0x44u, c.esp);  // 004A5A6B mov [esp+0x44], esp
    Push(c, 0x7FC438u);  // 004A5A6F push 0x7FC438
    CallAt(c, 0x0011EB50, 0x004A5A79);  // 004A5A74 call 0x0011EB50
    CallAt(c, 0x00474830, 0x004A5A7E);  // 004A5A79 call 0x00474830
    c.eax = R32(0x921D04u);  // 004A5A7E mov eax, [0x00921D04]
    c.esp = c.esp + 0x8u;  // 004A5A83 add esp, 0x08
    if (c.eax != 0) {  // 004A5A88 jz 0x004A5A8F
        c.eax = c.eax + 0x4u;  // 004A5A8A add eax, 0x04
        goto loc_004A5A91;  // 004A5A8D jmp 0x004A5A91
    }
    c.eax = 0u;  // 004A5A8F xor eax, eax
loc_004A5A91:
    c.eax = R32(c.eax);  // 004A5A91 mov eax, [eax]
    Push(c, 0x57D0573Fu);  // 004A5A93 push 0x57D0573F
    Push(c, c.eax);  // 004A5A98 push eax
    CallAt(c, R32(0x9221A4u), 0x004A5A9F);  // 004A5A99 call [0x009221A4]
    c.eax = R32(0x921D04u);  // 004A5A9F mov eax, [0x00921D04]
    c.esp = c.esp + 0x8u;  // 004A5AA4 add esp, 0x08
    if (c.eax != 0) {  // 004A5AA9 jz 0x004A5AB0
        c.eax = c.eax + 0x4u;  // 004A5AAB add eax, 0x04
        goto loc_004A5AB2;  // 004A5AAE jmp 0x004A5AB2
    }
    c.eax = 0u;  // 004A5AB0 xor eax, eax
loc_004A5AB2:
    c.eax = R32(c.eax);  // 004A5AB2 mov eax, [eax]
    Push(c, 0xB12702B8u);  // 004A5AB4 push 0xB12702B8
    Push(c, c.eax);  // 004A5AB9 push eax
    CallAt(c, R32(0x9221A4u), 0x004A5AC0);  // 004A5ABA call [0x009221A4]
    Push(c, 0x0u);  // 004A5AC0 push 0x00
    CallAt(c, 0x0011E540, 0x004A5AC7);  // 004A5AC2 call 0x0011E540
    c.esp = c.esp + 0xCu;  // 004A5AC7 add esp, 0x0C
    Push(c, 0x82DDA8u);  // 004A5ACA push 0x82DDA8
    c.ecx = c.esp + 0x30u;  // 004A5ACF lea ecx, [esp+0x30]
    CallAt(c, 0x0011EB50, 0x004A5AD8);  // 004A5AD3 call 0x0011EB50
    SetLow8(c.ebx, 0x14u);  // 004A5AD8 mov bl, 0x14
    Push(c, 0x7FC418u);  // 004A5ADA push 0x7FC418
    c.ecx = c.esp + 0x2Cu;  // 004A5ADF lea ecx, [esp+0x2C]
    W8(c.esp + 0x58u, uint8_t((c.ebx & 0xFF)));  // 004A5AE3 mov byte ptr [esp+0x58], bl
    CallAt(c, 0x0011EB50, 0x004A5AEC);  // 004A5AE7 call 0x0011EB50
    Push(c, 0x0u);  // 004A5AEC push 0x00
    Push(c, 0x0u);  // 004A5AEE push 0x00
    c.eax = c.esp + 0x34u;  // 004A5AF0 lea eax, [esp+0x34]
    Push(c, c.eax);  // 004A5AF4 push eax
    c.ecx = c.esp + 0x34u;  // 004A5AF5 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 004A5AF9 push ecx
    W8(c.esp + 0x64u, uint8_t(0x15u));  // 004A5AFA mov byte ptr [esp+0x64], 0x15
    CallAt(c, R32(0x9221CCu), 0x004A5B05);  // 004A5AFF call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 004A5B05 add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x24u, c.eax);  // 004A5B0B mov [esp+0x24], eax
    if (ua == ub) {  // 004A5B0F jnz 0x004A5B19
        W32(c.esp + 0x24u, 0x0u);  // 004A5B11 mov dword ptr [esp+0x24], 0x00
    }
    c.esi = R32(0x921D04u);  // 004A5B19 mov esi, [0x00921D04]
    c.eax = R32(c.esi + 0x8D0u);  // 004A5B1F mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 004A5B25 add esi, 0x8C8
    if (int32_t(c.eax) == 0) {  // 004A5B2D jnbe 0x004A5B3A
        Push(c, 0x4u);  // 004A5B2F push 0x04
        Push(c, 0x1u);  // 004A5B31 push 0x01
        c.ecx = c.esi;  // 004A5B33 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004A5B3A);  // 004A5B35 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004A5B3A mov eax, [esi]
    c.eax = R32(c.eax);  // 004A5B3C mov eax, [eax]
    c.edx = c.esp + 0x24u;  // 004A5B3E lea edx, [esp+0x24]
    Push(c, c.edx);  // 004A5B42 push edx
    Push(c, c.eax);  // 004A5B43 push eax
    CallAt(c, R32(0x922688u), 0x004A5B4A);  // 004A5B44 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 004A5B4A add esp, 0x08
    c.ecx = c.esp + 0x28u;  // 004A5B4D lea ecx, [esp+0x28]
    W8(c.esp + 0x54u, uint8_t((c.ebx & 0xFF)));  // 004A5B51 mov byte ptr [esp+0x54], bl
    CallAt(c, 0x0011D640, 0x004A5B5A);  // 004A5B55 call 0x0011D640
    c.ecx = c.esp + 0x2Cu;  // 004A5B5A lea ecx, [esp+0x2C]
    W8(c.esp + 0x54u, uint8_t(0x8u));  // 004A5B5E mov byte ptr [esp+0x54], 0x08
    CallAt(c, 0x0011D640, 0x004A5B68);  // 004A5B63 call 0x0011D640
    Push(c, 0x3F800000u);  // 004A5B68 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x004A5B72);  // 004A5B6D call 0x0011E4F0
    c.ecx = c.esp;  // 004A5B72 mov ecx, esp
    W32(c.esp + 0x40u, c.esp);  // 004A5B74 mov [esp+0x40], esp
    Push(c, 0x7FC3FCu);  // 004A5B78 push 0x7FC3FC
    CallAt(c, 0x0011EB50, 0x004A5B82);  // 004A5B7D call 0x0011EB50
    Push(c, c.ecx);  // 004A5B82 push ecx
    c.ecx = R32(0x921D04u);  // 004A5B83 mov ecx, [0x00921D04]
    c.edx = R32(c.ecx + 0x850u);  // 004A5B89 mov edx, [ecx+0x850]
    c.eax = c.esp;  // 004A5B8F mov eax, esp
    W32(c.esp + 0x44u, c.esp);  // 004A5B91 mov [esp+0x44], esp
    W32(c.eax, c.edx);  // 004A5B95 mov [eax], edx
    CallAt(c, 0x00470FE0, 0x004A5B9C);  // 004A5B97 call 0x00470FE0
    c.esp = c.esp + 0x4u;  // 004A5B9C add esp, 0x04
    c.ecx = c.esp;  // 004A5B9F mov ecx, esp
    W32(c.esp + 0x40u, c.esp);  // 004A5BA1 mov [esp+0x40], esp
    Push(c, 0x7FC3E0u);  // 004A5BA5 push 0x7FC3E0
    CallAt(c, 0x0011EB50, 0x004A5BAF);  // 004A5BAA call 0x0011EB50
    Push(c, c.ecx);  // 004A5BAF push ecx
    c.ecx = R32(0x921D04u);  // 004A5BB0 mov ecx, [0x00921D04]
    c.edx = R32(c.ecx + 0x850u);  // 004A5BB6 mov edx, [ecx+0x850]
    c.eax = c.esp;  // 004A5BBC mov eax, esp
    W32(c.esp + 0x44u, c.esp);  // 004A5BBE mov [esp+0x44], esp
    W32(c.eax, c.edx);  // 004A5BC2 mov [eax], edx
    CallAt(c, 0x00470FE0, 0x004A5BC9);  // 004A5BC4 call 0x00470FE0
    c.eax = R32(c.esp + 0x48u);  // 004A5BC9 mov eax, [esp+0x48]
    c.esp = c.esp + 0x8u;  // 004A5BCD add esp, 0x08
    ua = c.eax;
    W32(c.esp + 0x54u, 0xFFFFFFFFu);  // 004A5BD2 mov dword ptr [esp+0x54], 0xFFFFFFFF
    if (ua != 0) {  // 004A5BDA jz 0x004A5BE5
        Push(c, c.eax);  // 004A5BDC push eax
        CallAt(c, 0x002F5E10, 0x004A5BE2);  // 004A5BDD call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 004A5BE2 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x4Cu);  // 004A5BE5 mov ecx, [esp+0x4C]
    c.edi = Pop(c);  // 004A5BE9 pop edi
    c.esi = Pop(c);  // 004A5BEA pop esi
    c.ebp = Pop(c);  // 004A5BEB pop ebp
    W32(c.fs_base, c.ecx);  // 004A5BEC mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004A5BF3 pop ebx
    c.esp = c.esp + 0x48u;  // 004A5BF4 add esp, 0x48
    return Ret(c);  // 004A5BF7 ret
}

// BroLvl_oran_CheckpointHangars (004A7180): calls the script interface's GScr_GetEntArray ("spawner_hanger1"), BroLvl_oran_MovePlayerViaScriptOrigin, BroLvl_oran_SpawnSquadMember ("hawkins"), BroLvl_oran_SpawnSquadMember ("bloomfield"), DynArray_Resize, BroLvl_oran_SpawnSquadMember ("kelly"), DynArray_Resize, BroLvl_oran_SpawnSquadMember ("red_shirt"), DynArray_Resize, BroLvl_oran_SpawnSquadMember ("red_shirt"), DynArray_Resize (2 times), ScrField_h6067ece3, the script interface's GScr_ZoneClearField34, the script interface's GScr_GetNode ("targetname", "node_event4_start_"), DynArray_Resize, the script interface's GScr_SetGoalPosFromNode, the script interface's GScr_GetNode ("targetname", "node_hawkins_at_hangers"), the script interface's GScr_SetGoalPosFromNode, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetVehicleNode ("targetname", "event3_convoy_tohanger_2_end"), the script interface's ScrVehNode_GetAngles, the script interface's ScrVehNode_GetOrigin, BroLvl_oran_SpawnConvoyVehicle ("convoy2", "v_m3a1_halftrack_troop_desert"), BroLvl_oran_AttachHalftrackCrew, BroLvl_oran_Slot_E2A39A33_DynArray_Resize ("tag_passenger2"), BroLvl_oran_Slot_E2A39A33_DynArray_Resize ("tag_passenger3"), the script interface's GScr_GetVehicleNode ("targetname", "event3_convoy_tohanger_3_end"), the script interface's ScrVehNode_GetAngles, the script interface's ScrVehNode_GetOrigin, BroLvl_oran_SpawnConvoyVehicle ("convoy3", "v_m3a1_halftrack_troop_desert"), BroLvl_oran_AttachHalftrackCrew, the script interface's GScr_FindZone ("oran_zone04"), Scr_WaitOnObject, the script interface's GScr_GetEntArray ("door_armory"), the script interface's Ent_RotateYaw, BroLvl_oran_RunOn_47DAC0 ("event1_axis_group1"), BroLvl_oran_GetEntArray_DynArray_Resize ("event1_axis_group2"), BroLvl_oran_RunOn_47DAC0 ("event1_panzers"), BroLvl_oran_GetEntArray_DynArray_Resize ("event2_gate_guys"), BroLvl_oran_GetEntArray_DynArray_Resize ("event3_entities"), BroLvl_oran_StartOnce48DFD0; sets to 1 the byte +0x34 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_oran_CheckpointHangars(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 004A7180 push 0xFFFFFFFF
    Push(c, 0x342901u);  // 004A7182 push 0x342901
    c.eax = R32(c.fs_base);  // 004A7187 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004A718D push eax
    W32(c.fs_base, c.esp);  // 004A718E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x1Cu;  // 004A7195 sub esp, 0x1C
    Push(c, c.ebx);  // 004A7198 push ebx
    Push(c, c.ebp);  // 004A7199 push ebp
    Push(c, c.esi);  // 004A719A push esi
    Push(c, c.edi);  // 004A719B push edi
    Push(c, 0x7FC6CCu);  // 004A719C push 0x7FC6CC
    c.ecx = c.esp + 0x14u;  // 004A71A1 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004A71AA);  // 004A71A5 call 0x0011EB50
    c.ebx = 0u;  // 004A71AA xor ebx, ebx
    Push(c, c.ebx);  // 004A71AC push ebx
    Push(c, c.ebx);  // 004A71AD push ebx
    Push(c, c.ebx);  // 004A71AE push ebx
    c.eax = c.esp + 0x1Cu;  // 004A71AF lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 004A71B3 push 0xD786B4C
    Push(c, c.eax);  // 004A71B8 push eax
    W32(c.esp + 0x48u, c.ebx);  // 004A71B9 mov [esp+0x48], ebx
    CallAt(c, R32(0x9221C4u), 0x004A71C3);  // 004A71BD call [0x009221C4]
    c.ecx = R32(0x921D04u);  // 004A71C3 mov ecx, [0x00921D04]
    W32(c.ecx + 0x94Cu, c.eax);  // 004A71C9 mov [ecx+0x94C], eax
    c.edi = c.edi | 0xFFFFFFFFu;  // 004A71CF or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 004A71D2 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 004A71D5 lea ecx, [esp+0x10]
    W32(c.esp + 0x34u, c.edi);  // 004A71D9 mov [esp+0x34], edi
    CallAt(c, 0x0011D640, 0x004A71E2);  // 004A71DD call 0x0011D640
    LoadSS(c, 0, R32(0x7FC6C8u));  // 004A71E2 movss xmm0, dword ptr [0x007FC6C8]
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 004A71EA movss [esp+0x20], xmm0
    LoadSS(c, 0, R32(0x7FC6C4u));  // 004A71F0 movss xmm0, dword ptr [0x007FC6C4]
    c.eax = R32(c.esp + 0x20u);  // 004A71F8 mov eax, [esp+0x20]
    c.esp = c.esp - 0xCu;  // 004A71FC sub esp, 0x0C
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 004A71FF movss [esp+0x30], xmm0
    LoadSS(c, 0, R32(0x83EEB0u));  // 004A7205 movss xmm0, dword ptr [0x0083EEB0]
    c.ecx = R32(c.esp + 0x30u);  // 004A720D mov ecx, [esp+0x30]
    c.edx = c.esp;  // 004A7211 mov edx, esp
    W32(c.edx, c.eax);  // 004A7213 mov [edx], eax
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 004A7215 movss [esp+0x34], xmm0
    c.eax = R32(c.esp + 0x34u);  // 004A721B mov eax, [esp+0x34]
    W32(c.edx + 0x4u, c.ecx);  // 004A721F mov [edx+0x04], ecx
    W32(c.edx + 0x8u, c.eax);  // 004A7222 mov [edx+0x08], eax
    CallAt(c, 0x0046A810, 0x004A722A);  // 004A7225 call 0x0046A810
    LoadSS(c, 0, R32(0x7FC6C0u));  // 004A722A movss xmm0, dword ptr [0x007FC6C0]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 004A7232 movss [esp+0x2C], xmm0
    LoadSS(c, 0, R32(0x7FC6BCu));  // 004A7238 movss xmm0, dword ptr [0x007FC6BC]
    c.edx = R32(c.esp + 0x2Cu);  // 004A7240 mov edx, [esp+0x2C]
    c.ecx = c.esp;  // 004A7244 mov ecx, esp
    W32(c.ecx, c.edx);  // 004A7246 mov [ecx], edx
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 004A7248 movss [esp+0x30], xmm0
    c.eax = R32(c.esp + 0x30u);  // 004A724E mov eax, [esp+0x30]
    LoadSS(c, 0, R32(0x83EEACu));  // 004A7252 movss xmm0, dword ptr [0x0083EEAC]
    W32(c.ecx + 0x4u, c.eax);  // 004A725A mov [ecx+0x04], eax
    Push(c, c.ecx);  // 004A725D push ecx
    W32(c.esp + 0x28u, c.esp);  // 004A725E mov [esp+0x28], esp
    c.eax = c.esp;  // 004A7262 mov eax, esp
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 004A7264 movss [esp+0x38], xmm0
    c.edx = R32(c.esp + 0x38u);  // 004A726A mov edx, [esp+0x38]
    Push(c, c.ecx);  // 004A726E push ecx
    W32(c.ecx + 0x8u, c.edx);  // 004A726F mov [ecx+0x08], edx
    c.ecx = c.esp;  // 004A7272 mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 004A7274 mov [esp+0x2C], esp
    Push(c, 0x7F96D8u);  // 004A7278 push 0x7F96D8
    W8(c.eax, uint8_t((c.ebx & 0xFF)));  // 004A727D mov byte ptr [eax], bl
    CallAt(c, 0x0011EB50, 0x004A7284);  // 004A727F call 0x0011EB50
    c.eax = c.esp + 0x2Cu;  // 004A7284 lea eax, [esp+0x2C]
    Push(c, c.eax);  // 004A7288 push eax
    CallAt(c, 0x004706B0, 0x004A728E);  // 004A7289 call 0x004706B0
    LoadSS(c, 0, R32(0x7FC6B8u));  // 004A728E movss xmm0, dword ptr [0x007FC6B8]
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 004A7296 movss [esp+0x38], xmm0
    LoadSS(c, 0, R32(0x7FC6B4u));  // 004A729C movss xmm0, dword ptr [0x007FC6B4]
    c.edx = R32(c.esp + 0x38u);  // 004A72A4 mov edx, [esp+0x38]
    c.esp = c.esp + 0xCu;  // 004A72A8 add esp, 0x0C
    c.ecx = c.esp;  // 004A72AB mov ecx, esp
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 004A72AD movss [esp+0x30], xmm0
    c.eax = R32(c.esp + 0x30u);  // 004A72B3 mov eax, [esp+0x30]
    LoadSS(c, 0, R32(0x83EEB0u));  // 004A72B7 movss xmm0, dword ptr [0x0083EEB0]
    W32(c.ecx, c.edx);  // 004A72BF mov [ecx], edx
    W32(c.ecx + 0x4u, c.eax);  // 004A72C1 mov [ecx+0x04], eax
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 004A72C4 movss [esp+0x34], xmm0
    c.edx = R32(c.esp + 0x34u);  // 004A72CA mov edx, [esp+0x34]
    Push(c, c.ecx);  // 004A72CE push ecx
    W32(c.ecx + 0x8u, c.edx);  // 004A72CF mov [ecx+0x08], edx
    W32(c.esp + 0x28u, c.esp);  // 004A72D2 mov [esp+0x28], esp
    c.eax = c.esp;  // 004A72D6 mov eax, esp
    Push(c, c.ecx);  // 004A72D8 push ecx
    c.ecx = c.esp;  // 004A72D9 mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 004A72DB mov [esp+0x2C], esp
    Push(c, 0x7F602Cu);  // 004A72DF push 0x7F602C
    W8(c.eax, uint8_t((c.ebx & 0xFF)));  // 004A72E4 mov byte ptr [eax], bl
    CallAt(c, 0x0011EB50, 0x004A72EB);  // 004A72E6 call 0x0011EB50
    c.eax = c.esp + 0x28u;  // 004A72EB lea eax, [esp+0x28]
    Push(c, c.eax);  // 004A72EF push eax
    CallAt(c, 0x004706B0, 0x004A72F5);  // 004A72F0 call 0x004706B0
    c.esi = R32(0x921D04u);  // 004A72F5 mov esi, [0x00921D04]
    c.esi = c.esi + 0x8C8u;  // 004A72FB add esi, 0x8C8
    c.ebp = c.eax;  // 004A7301 mov ebp, eax
    c.eax = R32(c.esi + 0x8u);  // 004A7303 mov eax, [esi+0x08]
    c.esp = c.esp + 0x18u;  // 004A7306 add esp, 0x18
    if (c.eax <= c.ebx) {  // 004A730B jnbe 0x004A7318
        Push(c, 0x4u);  // 004A730D push 0x04
        Push(c, 0x1u);  // 004A730F push 0x01
        c.ecx = c.esi;  // 004A7311 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004A7318);  // 004A7313 call 0x00015A90
    }
    c.ecx = R32(c.ebp);  // 004A7318 mov ecx, [ebp]
    LoadSS(c, 0, R32(0x7FC6B0u));  // 004A731B movss xmm0, dword ptr [0x007FC6B0]
    c.esi = R32(c.esi);  // 004A7323 mov esi, [esi]
    c.esp = c.esp - 0xCu;  // 004A7325 sub esp, 0x0C
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 004A7328 movss [esp+0x2C], xmm0
    LoadSS(c, 0, R32(0x7FC6B4u));  // 004A732E movss xmm0, dword ptr [0x007FC6B4]
    c.eax = R32(c.esp + 0x2Cu);  // 004A7336 mov eax, [esp+0x2C]
    c.edx = c.esp;  // 004A733A mov edx, esp
    W32(c.esi, c.ecx);  // 004A733C mov [esi], ecx
    W32(c.edx, c.eax);  // 004A733E mov [edx], eax
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 004A7340 movss [esp+0x30], xmm0
    c.ecx = R32(c.esp + 0x30u);  // 004A7346 mov ecx, [esp+0x30]
    LoadSS(c, 0, R32(0x83EEB0u));  // 004A734A movss xmm0, dword ptr [0x0083EEB0]
    Push(c, c.ecx);  // 004A7352 push ecx
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 004A7353 movss [esp+0x38], xmm0
    c.eax = R32(c.esp + 0x38u);  // 004A7359 mov eax, [esp+0x38]
    W32(c.edx + 0x4u, c.ecx);  // 004A735D mov [edx+0x04], ecx
    W32(c.esp + 0x28u, c.esp);  // 004A7360 mov [esp+0x28], esp
    W32(c.edx + 0x8u, c.eax);  // 004A7364 mov [edx+0x08], eax
    c.eax = c.esp;  // 004A7367 mov eax, esp
    Push(c, c.ecx);  // 004A7369 push ecx
    c.ecx = c.esp;  // 004A736A mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 004A736C mov [esp+0x2C], esp
    Push(c, 0x7F6024u);  // 004A7370 push 0x7F6024
    W8(c.eax, uint8_t((c.ebx & 0xFF)));  // 004A7375 mov byte ptr [eax], bl
    CallAt(c, 0x0011EB50, 0x004A737C);  // 004A7377 call 0x0011EB50
    c.ecx = c.esp + 0x28u;  // 004A737C lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 004A7380 push ecx
    CallAt(c, 0x004706B0, 0x004A7386);  // 004A7381 call 0x004706B0
    c.esi = R32(0x921D04u);  // 004A7386 mov esi, [0x00921D04]
    c.esi = c.esi + 0x8C8u;  // 004A738C add esi, 0x8C8
    c.ebp = c.eax;  // 004A7392 mov ebp, eax
    c.eax = R32(c.esi + 0x8u);  // 004A7394 mov eax, [esi+0x08]
    c.esp = c.esp + 0x18u;  // 004A7397 add esp, 0x18
    if (c.eax <= 0x1u) {  // 004A739D jnbe 0x004A73AA
        Push(c, 0x5u);  // 004A739F push 0x05
        Push(c, 0x2u);  // 004A73A1 push 0x02
        c.ecx = c.esi;  // 004A73A3 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004A73AA);  // 004A73A5 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004A73AA mov eax, [esi]
    c.edx = R32(c.ebp);  // 004A73AC mov edx, [ebp]
    LoadSS(c, 0, R32(0x7FC6ACu));  // 004A73AF movss xmm0, dword ptr [0x007FC6AC]
    c.eax = c.eax + 0x4u;  // 004A73B7 add eax, 0x04
    W32(c.eax, c.edx);  // 004A73BA mov [eax], edx
    c.esp = c.esp - 0xCu;  // 004A73BC sub esp, 0x0C
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 004A73BF movss [esp+0x2C], xmm0
    LoadSS(c, 0, R32(0x7FC6B4u));  // 004A73C5 movss xmm0, dword ptr [0x007FC6B4]
    c.ecx = R32(c.esp + 0x2Cu);  // 004A73CD mov ecx, [esp+0x2C]
    c.eax = c.esp;  // 004A73D1 mov eax, esp
    W32(c.eax, c.ecx);  // 004A73D3 mov [eax], ecx
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 004A73D5 movss [esp+0x30], xmm0
    LoadSS(c, 0, R32(0x83EEB0u));  // 004A73DB movss xmm0, dword ptr [0x0083EEB0]
    c.edx = R32(c.esp + 0x30u);  // 004A73E3 mov edx, [esp+0x30]
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 004A73E7 movss [esp+0x34], xmm0
    c.ecx = R32(c.esp + 0x34u);  // 004A73ED mov ecx, [esp+0x34]
    Push(c, c.ecx);  // 004A73F1 push ecx
    W32(c.eax + 0x4u, c.edx);  // 004A73F2 mov [eax+0x04], edx
    W32(c.eax + 0x8u, c.ecx);  // 004A73F5 mov [eax+0x08], ecx
    W32(c.esp + 0x28u, c.esp);  // 004A73F8 mov [esp+0x28], esp
    c.eax = c.esp;  // 004A73FC mov eax, esp
    Push(c, c.ecx);  // 004A73FE push ecx
    c.ecx = c.esp;  // 004A73FF mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 004A7401 mov [esp+0x2C], esp
    Push(c, 0x7F9690u);  // 004A7405 push 0x7F9690
    W8(c.eax, uint8_t((c.ebx & 0xFF)));  // 004A740A mov byte ptr [eax], bl
    CallAt(c, 0x0011EB50, 0x004A7411);  // 004A740C call 0x0011EB50
    c.edx = c.esp + 0x28u;  // 004A7411 lea edx, [esp+0x28]
    Push(c, c.edx);  // 004A7415 push edx
    CallAt(c, 0x004706B0, 0x004A741B);  // 004A7416 call 0x004706B0
    c.esi = R32(0x921D04u);  // 004A741B mov esi, [0x00921D04]
    c.esi = c.esi + 0x8C8u;  // 004A7421 add esi, 0x8C8
    c.ebp = c.eax;  // 004A7427 mov ebp, eax
    c.eax = R32(c.esi + 0x8u);  // 004A7429 mov eax, [esi+0x08]
    c.esp = c.esp + 0x18u;  // 004A742C add esp, 0x18
    if (c.eax <= 0x2u) {  // 004A7432 jnbe 0x004A743F
        Push(c, 0x6u);  // 004A7434 push 0x06
        Push(c, 0x3u);  // 004A7436 push 0x03
        c.ecx = c.esi;  // 004A7438 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004A743F);  // 004A743A call 0x00015A90
    }
    c.esi = R32(c.esi);  // 004A743F mov esi, [esi]
    c.eax = R32(c.ebp);  // 004A7441 mov eax, [ebp]
    LoadSS(c, 0, R32(0x7FC6A8u));  // 004A7444 movss xmm0, dword ptr [0x007FC6A8]
    c.esp = c.esp - 0xCu;  // 004A744C sub esp, 0x0C
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 004A744F movss [esp+0x2C], xmm0
    LoadSS(c, 0, R32(0x7FC6B4u));  // 004A7455 movss xmm0, dword ptr [0x007FC6B4]
    c.edx = R32(c.esp + 0x2Cu);  // 004A745D mov edx, [esp+0x2C]
    c.ecx = c.esp;  // 004A7461 mov ecx, esp
    W32(c.esi + 0x8u, c.eax);  // 004A7463 mov [esi+0x08], eax
    W32(c.ecx, c.edx);  // 004A7466 mov [ecx], edx
    c.esi = c.esi + 0x8u;  // 004A7468 add esi, 0x08
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 004A746B movss [esp+0x30], xmm0
    c.eax = R32(c.esp + 0x30u);  // 004A7471 mov eax, [esp+0x30]
    LoadSS(c, 0, R32(0x83EEB0u));  // 004A7475 movss xmm0, dword ptr [0x0083EEB0]
    W32(c.ecx + 0x4u, c.eax);  // 004A747D mov [ecx+0x04], eax
    Push(c, c.ecx);  // 004A7480 push ecx
    W32(c.esp + 0x28u, c.esp);  // 004A7481 mov [esp+0x28], esp
    c.eax = c.esp;  // 004A7485 mov eax, esp
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 004A7487 movss [esp+0x38], xmm0
    c.edx = R32(c.esp + 0x38u);  // 004A748D mov edx, [esp+0x38]
    Push(c, c.ecx);  // 004A7491 push ecx
    W32(c.ecx + 0x8u, c.edx);  // 004A7492 mov [ecx+0x08], edx
    c.ecx = c.esp;  // 004A7495 mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 004A7497 mov [esp+0x2C], esp
    Push(c, 0x7F9690u);  // 004A749B push 0x7F9690
    W8(c.eax, uint8_t((c.ebx & 0xFF)));  // 004A74A0 mov byte ptr [eax], bl
    CallAt(c, 0x0011EB50, 0x004A74A7);  // 004A74A2 call 0x0011EB50
    c.eax = c.esp + 0x28u;  // 004A74A7 lea eax, [esp+0x28]
    Push(c, c.eax);  // 004A74AB push eax
    CallAt(c, 0x004706B0, 0x004A74B1);  // 004A74AC call 0x004706B0
    c.esi = R32(0x921D04u);  // 004A74B1 mov esi, [0x00921D04]
    c.esi = c.esi + 0x8C8u;  // 004A74B7 add esi, 0x8C8
    c.ebp = c.eax;  // 004A74BD mov ebp, eax
    c.eax = R32(c.esi + 0x8u);  // 004A74BF mov eax, [esi+0x08]
    c.esp = c.esp + 0x18u;  // 004A74C2 add esp, 0x18
    if (c.eax <= 0x3u) {  // 004A74C8 jnbe 0x004A74D5
        Push(c, 0x7u);  // 004A74CA push 0x07
        Push(c, 0x4u);  // 004A74CC push 0x04
        c.ecx = c.esi;  // 004A74CE mov ecx, esi
        CallAt(c, 0x00015A90, 0x004A74D5);  // 004A74D0 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 004A74D5 mov esi, [esi]
    c.ecx = R32(c.ebp);  // 004A74D7 mov ecx, [ebp]
    c.esi = c.esi + 0xCu;  // 004A74DA add esi, 0x0C
    W32(c.esi, c.ecx);  // 004A74DD mov [esi], ecx
    c.eax = R32(0x921D04u);  // 004A74DF mov eax, [0x00921D04]
    c.ecx = R32(c.eax + 0x8D0u);  // 004A74E4 mov ecx, [eax+0x8D0]
    c.edx = 0u;  // 004A74EA xor edx, edx
    c.esi = 0u;  // 004A74EC xor esi, esi
    SetLow8(c.edx, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 004A74F0 setnle dl
    c.ecx = c.edx;  // 004A74F3 mov ecx, edx
    if (c.ecx == c.ebx) goto loc_004A755A;  // 004A74F7 jz 0x004A755A
    c.esp = c.esp;  // 004A74F9 lea esp, [esp]
loc_004A7500:
    c.ebp = c.eax + 0x8C8u;  // 004A7500 lea ebp, [eax+0x8C8]
    if (c.esi < R32(c.ebp + 0x8u)) {  // 004A7509 jnb 0x004A7513
        c.eax = R32(c.ebp);  // 004A750B mov eax, [ebp]
        c.ecx = c.eax + c.esi * 4;  // 004A750E lea ecx, [eax+esi*4]
        goto loc_004A7528;  // 004A7511 jmp 0x004A7528
    }
    c.eax = c.esi + 0x1u;  // 004A7513 lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 004A7516 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 004A7519 push ecx
    Push(c, c.eax);  // 004A751A push eax
    c.ecx = c.ebp;  // 004A751B mov ecx, ebp
    CallAt(c, 0x00015A90, 0x004A7522);  // 004A751D call 0x00015A90
    c.edx = R32(c.ebp);  // 004A7522 mov edx, [ebp]
    c.ecx = c.edx + c.esi * 4;  // 004A7525 lea ecx, [edx+esi*4]
loc_004A7528:
    Push(c, c.ecx);  // 004A7528 push ecx
    c.ecx = R32(c.ecx);  // 004A7529 mov ecx, [ecx]
    c.eax = c.esp;  // 004A752B mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004A752D mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 004A7531 mov [eax], ecx
    CallAt(c, 0x00191150, 0x004A7538);  // 004A7533 call 0x00191150
    W32(c.eax, 0x3u);  // 004A7538 mov dword ptr [eax], 0x03
    c.eax = R32(0x921D04u);  // 004A753E mov eax, [0x00921D04]
    c.ecx = R32(c.eax + 0x8D0u);  // 004A7543 mov ecx, [eax+0x8D0]
    c.esp = c.esp + 0x4u;  // 004A7549 add esp, 0x04
    c.edx = 0u;  // 004A754C xor edx, edx
    c.esi = c.esi + 1u;  // 004A754E inc esi
    SetLow8(c.edx, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 004A7551 setl dl
    c.ecx = c.edx;  // 004A7554 mov ecx, edx
    if (c.ecx != c.ebx) goto loc_004A7500;  // 004A7558 jnz 0x004A7500
loc_004A755A:
    c.eax = R32(c.eax + 0x988u);  // 004A755A mov eax, [eax+0x988]
    Push(c, c.eax);  // 004A7560 push eax
    CallAt(c, R32(0x9224A8u), 0x004A7567);  // 004A7561 call [0x009224A8]
    c.eax = R32(0x921D04u);  // 004A7567 mov eax, [0x00921D04]
    c.eax = R32(c.eax + 0x8D0u);  // 004A756C mov eax, [eax+0x8D0]
    c.ecx = 0u;  // 004A7572 xor ecx, ecx
    c.esp = c.esp + 0x4u;  // 004A7574 add esp, 0x04
    c.esi = 0u;  // 004A7577 xor esi, esi
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.ebx)) ? 1u : 0u);  // 004A757B setnle cl
    c.eax = c.ecx;  // 004A757E mov eax, ecx
    if (c.eax == c.ebx) goto loc_004A764D;  // 004A7582 jz 0x004A764D
    goto loc_004A7590;  // 004A7588 jmp 0x004A7590
loc_004A7590:
    Push(c, 0x82DDA8u);  // 004A7590 push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 004A7595 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004A759E);  // 004A7599 call 0x0011EB50
    Push(c, c.esi);  // 004A759E push esi
    c.edx = c.esp + 0x1Cu;  // 004A759F lea edx, [esp+0x1C]
    Push(c, 0x7FC694u);  // 004A75A3 push 0x7FC694
    Push(c, c.edx);  // 004A75A8 push edx
    W32(c.esp + 0x40u, 0x1u);  // 004A75A9 mov dword ptr [esp+0x40], 0x01
    CallAt(c, 0x0011A7D0, 0x004A75B6);  // 004A75B1 call 0x0011A7D0
    Push(c, c.ebx);  // 004A75B6 push ebx
    Push(c, c.ebx);  // 004A75B7 push ebx
    c.ecx = c.esp + 0x28u;  // 004A75B8 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 004A75BC push ecx
    Push(c, c.eax);  // 004A75BD push eax
    W8(c.esp + 0x50u, uint8_t(0x2u));  // 004A75BE mov byte ptr [esp+0x50], 0x02
    CallAt(c, R32(0x9221CCu), 0x004A75C9);  // 004A75C3 call [0x009221CC]
    c.esp = c.esp + 0x1Cu;  // 004A75C9 add esp, 0x1C
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x10u, c.eax);  // 004A75CE mov [esp+0x10], eax
    if (ua == ub) {  // 004A75D2 jnz 0x004A75D8
        W32(c.esp + 0x10u, c.ebx);  // 004A75D4 mov [esp+0x10], ebx
    }
    c.ebp = R32(0x921D04u);  // 004A75D8 mov ebp, [0x00921D04]
    c.eax = R32(c.ebp + 0x8D0u);  // 004A75DE mov eax, [ebp+0x8D0]
    c.ebp = c.ebp + 0x8C8u;  // 004A75E4 add ebp, 0x8C8
    if (c.esi >= c.eax) {  // 004A75EC jb 0x004A75FD
        c.eax = c.esi + 0x4u;  // 004A75EE lea eax, [esi+0x04]
        Push(c, c.eax);  // 004A75F1 push eax
        c.ecx = c.esi + 0x1u;  // 004A75F2 lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 004A75F5 push ecx
        c.ecx = c.ebp;  // 004A75F6 mov ecx, ebp
        CallAt(c, 0x00015A90, 0x004A75FD);  // 004A75F8 call 0x00015A90
    }
    c.edx = R32(c.ebp);  // 004A75FD mov edx, [ebp]
    c.eax = c.edx + c.esi * 4;  // 004A7600 lea eax, [edx+esi*4]
    c.eax = R32(c.eax);  // 004A7603 mov eax, [eax]
    c.ecx = c.esp + 0x10u;  // 004A7605 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004A7609 push ecx
    Push(c, c.eax);  // 004A760A push eax
    CallAt(c, R32(0x922688u), 0x004A7611);  // 004A760B call [0x00922688]
    c.esp = c.esp + 0x8u;  // 004A7611 add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 004A7614 lea ecx, [esp+0x18]
    W8(c.esp + 0x34u, uint8_t(0x1u));  // 004A7618 mov byte ptr [esp+0x34], 0x01
    CallAt(c, 0x0011D640, 0x004A7622);  // 004A761D call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 004A7622 lea ecx, [esp+0x14]
    W32(c.esp + 0x34u, c.edi);  // 004A7626 mov [esp+0x34], edi
    CallAt(c, 0x0011D640, 0x004A762F);  // 004A762A call 0x0011D640
    c.edx = R32(0x921D04u);  // 004A762F mov edx, [0x00921D04]
    c.eax = R32(c.edx + 0x8D0u);  // 004A7635 mov eax, [edx+0x8D0]
    c.ecx = 0u;  // 004A763B xor ecx, ecx
    c.esi = c.esi + 1u;  // 004A763D inc esi
    SetLow8(c.ecx, (int32_t(c.esi) < int32_t(c.eax)) ? 1u : 0u);  // 004A7640 setl cl
    c.eax = c.ecx;  // 004A7643 mov eax, ecx
    if (c.eax != c.ebx) goto loc_004A7590;  // 004A7647 jnz 0x004A7590
loc_004A764D:
    Push(c, 0x82DDA8u);  // 004A764D push 0x82DDA8
    c.ecx = c.esp + 0x1Cu;  // 004A7652 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x004A765B);  // 004A7656 call 0x0011EB50
    Push(c, 0x7FADF4u);  // 004A765B push 0x7FADF4
    c.ecx = c.esp + 0x14u;  // 004A7660 lea ecx, [esp+0x14]
    W32(c.esp + 0x38u, 0x3u);  // 004A7664 mov dword ptr [esp+0x38], 0x03
    CallAt(c, 0x0011EB50, 0x004A7671);  // 004A766C call 0x0011EB50
    Push(c, c.ebx);  // 004A7671 push ebx
    Push(c, c.ebx);  // 004A7672 push ebx
    c.edx = c.esp + 0x20u;  // 004A7673 lea edx, [esp+0x20]
    Push(c, c.edx);  // 004A7677 push edx
    c.eax = c.esp + 0x1Cu;  // 004A7678 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 004A767C push eax
    W8(c.esp + 0x44u, uint8_t(0x4u));  // 004A767D mov byte ptr [esp+0x44], 0x04
    CallAt(c, R32(0x9221CCu), 0x004A7688);  // 004A7682 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 004A7688 add esp, 0x10
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x14u, c.eax);  // 004A768D mov [esp+0x14], eax
    if (ua == ub) {  // 004A7691 jnz 0x004A7697
        W32(c.esp + 0x14u, c.ebx);  // 004A7693 mov [esp+0x14], ebx
    }
    c.ecx = R32(0x921D04u);  // 004A7697 mov ecx, [0x00921D04]
    c.eax = R32(c.ecx + 0x85Cu);  // 004A769D mov eax, [ecx+0x85C]
    c.edx = c.esp + 0x14u;  // 004A76A3 lea edx, [esp+0x14]
    Push(c, c.edx);  // 004A76A7 push edx
    Push(c, c.eax);  // 004A76A8 push eax
    CallAt(c, R32(0x922688u), 0x004A76AF);  // 004A76A9 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 004A76AF add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 004A76B2 lea ecx, [esp+0x10]
    W8(c.esp + 0x34u, uint8_t(0x3u));  // 004A76B6 mov byte ptr [esp+0x34], 0x03
    CallAt(c, 0x0011D640, 0x004A76C0);  // 004A76BB call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 004A76C0 lea ecx, [esp+0x18]
    W32(c.esp + 0x34u, c.edi);  // 004A76C4 mov [esp+0x34], edi
    CallAt(c, 0x0011D640, 0x004A76CD);  // 004A76C8 call 0x0011D640
    c.eax = R32(0x921D04u);  // 004A76CD mov eax, [0x00921D04]
    if (c.eax != c.ebx) {  // 004A76D4 jz 0x004A76DB
        c.eax = c.eax + 0x4u;  // 004A76D6 add eax, 0x04
        goto loc_004A76DD;  // 004A76D9 jmp 0x004A76DD
    }
    c.eax = 0u;  // 004A76DB xor eax, eax
loc_004A76DD:
    c.esi = R32(c.eax);  // 004A76DD mov esi, [eax]
    Push(c, 0xCu);  // 004A76DF push 0x0C
    CallAt(c, R32(0x922928u), 0x004A76E7);  // 004A76E1 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004A76E7 add esp, 0x04
    if (c.eax != c.ebx) {  // 004A76EC jz 0x004A7700
        W32(c.eax, 0x7F5BA0u);  // 004A76EE mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x473AB0u);  // 004A76F4 mov dword ptr [eax+0x04], 0x473AB0
        W32(c.eax + 0x8u, c.esi);  // 004A76FB mov [eax+0x08], esi
        goto loc_004A7702;  // 004A76FE jmp 0x004A7702
    }
    c.eax = 0u;  // 004A7700 xor eax, eax
loc_004A7702:
    Push(c, c.ebx);  // 004A7702 push ebx
    Push(c, c.eax);  // 004A7703 push eax
    Push(c, c.esi);  // 004A7704 push esi
    Push(c, c.ebx);  // 004A7705 push ebx
    Push(c, c.ebx);  // 004A7706 push ebx
    Push(c, c.ebx);  // 004A7707 push ebx
    CallAt(c, R32(0x92216Cu), 0x004A770E);  // 004A7708 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 004A770E add esp, 0x18
    Push(c, 0x82DDA8u);  // 004A7711 push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 004A7716 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004A771F);  // 004A771A call 0x0011EB50
    Push(c, 0x7FC674u);  // 004A771F push 0x7FC674
    c.ecx = c.esp + 0x1Cu;  // 004A7724 lea ecx, [esp+0x1C]
    W32(c.esp + 0x38u, 0x5u);  // 004A7728 mov dword ptr [esp+0x38], 0x05
    CallAt(c, 0x0011EB50, 0x004A7735);  // 004A7730 call 0x0011EB50
    Push(c, c.ebx);  // 004A7735 push ebx
    Push(c, c.ebx);  // 004A7736 push ebx
    c.eax = c.esp + 0x1Cu;  // 004A7737 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 004A773B push eax
    c.ecx = c.esp + 0x24u;  // 004A773C lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 004A7740 push ecx
    W8(c.esp + 0x44u, uint8_t(0x6u));  // 004A7741 mov byte ptr [esp+0x44], 0x06
    CallAt(c, R32(0x9221D0u), 0x004A774C);  // 004A7746 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 004A774C add esp, 0x10
    c.ecx = c.esp + 0x18u;  // 004A774F lea ecx, [esp+0x18]
    c.esi = c.eax;  // 004A7753 mov esi, eax
    W8(c.esp + 0x34u, uint8_t(0x5u));  // 004A7755 mov byte ptr [esp+0x34], 0x05
    CallAt(c, 0x0011D640, 0x004A775F);  // 004A775A call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 004A775F lea ecx, [esp+0x14]
    W32(c.esp + 0x34u, c.edi);  // 004A7763 mov [esp+0x34], edi
    CallAt(c, 0x0011D640, 0x004A776C);  // 004A7767 call 0x0011D640
    Push(c, c.ecx);  // 004A776C push ecx
    c.eax = c.esp;  // 004A776D mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004A776F mov [esp+0x1C], esp
    c.edx = c.esp + 0x24u;  // 004A7773 lea edx, [esp+0x24]
    Push(c, c.esi);  // 004A7777 push esi
    Push(c, c.edx);  // 004A7778 push edx
    W8(c.eax, uint8_t((c.ebx & 0xFF)));  // 004A7779 mov byte ptr [eax], bl
    CallAt(c, R32(0x922AF8u), 0x004A7781);  // 004A777B call [0x00922AF8]
    c.edx = R32(c.eax);  // 004A7781 mov edx, [eax]
    Push(c, c.ecx);  // 004A7783 push ecx
    c.ecx = c.esp;  // 004A7784 mov ecx, esp
    W32(c.ecx, c.edx);  // 004A7786 mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 004A7788 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 004A778B mov eax, [eax+0x08]
    W32(c.ecx + 0x4u, c.edx);  // 004A778E mov [ecx+0x04], edx
    W32(c.ecx + 0x8u, c.eax);  // 004A7791 mov [ecx+0x08], eax
    c.ecx = c.esp + 0x30u;  // 004A7794 lea ecx, [esp+0x30]
    Push(c, c.esi);  // 004A7798 push esi
    Push(c, c.ecx);  // 004A7799 push ecx
    CallAt(c, R32(0x922AF0u), 0x004A77A0);  // 004A779A call [0x00922AF0]
    Push(c, c.ecx);  // 004A77A0 push ecx
    c.ecx = R32(c.eax);  // 004A77A1 mov ecx, [eax]
    c.edx = c.esp;  // 004A77A3 mov edx, esp
    W32(c.edx, c.ecx);  // 004A77A5 mov [edx], ecx
    c.ecx = R32(c.eax + 0x4u);  // 004A77A7 mov ecx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 004A77AA mov eax, [eax+0x08]
    Push(c, c.ecx);  // 004A77AD push ecx
    W32(c.edx + 0x4u, c.ecx);  // 004A77AE mov [edx+0x04], ecx
    c.ecx = c.esp;  // 004A77B1 mov ecx, esp
    W32(c.esp + 0x38u, c.esp);  // 004A77B3 mov [esp+0x38], esp
    Push(c, 0x7FA264u);  // 004A77B7 push 0x7FA264
    W32(c.edx + 0x8u, c.eax);  // 004A77BC mov [edx+0x08], eax
    CallAt(c, 0x0011EB50, 0x004A77C4);  // 004A77BF call 0x0011EB50
    Push(c, c.ecx);  // 004A77C4 push ecx
    c.ecx = c.esp;  // 004A77C5 mov ecx, esp
    W32(c.esp + 0x38u, c.esp);  // 004A77C7 mov [esp+0x38], esp
    Push(c, 0x7FA2C4u);  // 004A77CB push 0x7FA2C4
    W32(c.esp + 0x5Cu, 0x7u);  // 004A77D0 mov dword ptr [esp+0x5C], 0x07
    CallAt(c, 0x0011EB50, 0x004A77DD);  // 004A77D8 call 0x0011EB50
    c.ecx = c.esp + 0x34u;  // 004A77DD lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 004A77E1 push ecx
    W32(c.esp + 0x5Cu, c.edi);  // 004A77E2 mov [esp+0x5C], edi
    CallAt(c, 0x00489910, 0x004A77EB);  // 004A77E6 call 0x00489910
    c.esi = R32(c.eax);  // 004A77EB mov esi, [eax]
    c.esp = c.esp + 0x24u;  // 004A77ED add esp, 0x24
    W32(c.esp + 0x1Cu, c.esp);  // 004A77F0 mov [esp+0x1C], esp
    c.eax = c.esp;  // 004A77F4 mov eax, esp
    W8(c.eax, uint8_t(0x1u));  // 004A77F6 mov byte ptr [eax], 0x01
    Push(c, c.ecx);  // 004A77F9 push ecx
    c.eax = c.esp;  // 004A77FA mov eax, esp
    W32(c.eax, 0x5u);  // 004A77FC mov dword ptr [eax], 0x05
    W32(c.esp + 0x20u, c.esp);  // 004A7802 mov [esp+0x20], esp
    Push(c, c.ecx);  // 004A7806 push ecx
    c.eax = c.esp;  // 004A7807 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 004A7809 mov [esp+0x24], esp
    W8(c.eax, uint8_t(0x1u));  // 004A780D mov byte ptr [eax], 0x01
    Push(c, c.ecx);  // 004A7810 push ecx
    c.eax = c.esp;  // 004A7811 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 004A7813 mov [esp+0x28], esp
    Push(c, c.ecx);  // 004A7817 push ecx
    W8(c.eax, uint8_t(0x1u));  // 004A7818 mov byte ptr [eax], 0x01
    c.eax = c.esp;  // 004A781B mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 004A781D mov [esp+0x2C], esp
    W32(c.eax, c.esi);  // 004A7821 mov [eax], esi
    CallAt(c, 0x004A6060, 0x004A7828);  // 004A7823 call 0x004A6060
    c.esp = c.esp + 0x10u;  // 004A7828 add esp, 0x10
    c.ecx = c.esp;  // 004A782B mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004A782D mov [esp+0x1C], esp
    Push(c, 0x7F5C08u);  // 004A7831 push 0x7F5C08
    CallAt(c, 0x0011EB50, 0x004A783B);  // 004A7836 call 0x0011EB50
    Push(c, c.ecx);  // 004A783B push ecx
    c.eax = c.esp;  // 004A783C mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 004A783E mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 004A7842 mov [eax], esi
    CallAt(c, 0x0047B180, 0x004A7849);  // 004A7844 call 0x0047B180
    c.esp = c.esp + 0x4u;  // 004A7849 add esp, 0x04
    c.ecx = c.esp;  // 004A784C mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004A784E mov [esp+0x1C], esp
    Push(c, 0x7FC094u);  // 004A7852 push 0x7FC094
    CallAt(c, 0x0011EB50, 0x004A785C);  // 004A7857 call 0x0011EB50
    Push(c, c.ecx);  // 004A785C push ecx
    c.eax = c.esp;  // 004A785D mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 004A785F mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 004A7863 mov [eax], esi
    CallAt(c, 0x0047B180, 0x004A786A);  // 004A7865 call 0x0047B180
    c.esp = c.esp + 0x8u;  // 004A786A add esp, 0x08
    Push(c, 0x82DDA8u);  // 004A786D push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 004A7872 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004A787B);  // 004A7876 call 0x0011EB50
    Push(c, 0x7FC654u);  // 004A787B push 0x7FC654
    c.ecx = c.esp + 0x1Cu;  // 004A7880 lea ecx, [esp+0x1C]
    W32(c.esp + 0x38u, 0x8u);  // 004A7884 mov dword ptr [esp+0x38], 0x08
    CallAt(c, 0x0011EB50, 0x004A7891);  // 004A788C call 0x0011EB50
    Push(c, c.ebx);  // 004A7891 push ebx
    Push(c, c.ebx);  // 004A7892 push ebx
    c.edx = c.esp + 0x1Cu;  // 004A7893 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004A7897 push edx
    c.eax = c.esp + 0x24u;  // 004A7898 lea eax, [esp+0x24]
    Push(c, c.eax);  // 004A789C push eax
    W8(c.esp + 0x44u, uint8_t(0x9u));  // 004A789D mov byte ptr [esp+0x44], 0x09
    CallAt(c, R32(0x9221D0u), 0x004A78A8);  // 004A78A2 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 004A78A8 add esp, 0x10
    c.ecx = c.esp + 0x18u;  // 004A78AB lea ecx, [esp+0x18]
    c.esi = c.eax;  // 004A78AF mov esi, eax
    W8(c.esp + 0x34u, uint8_t(0x8u));  // 004A78B1 mov byte ptr [esp+0x34], 0x08
    CallAt(c, 0x0011D640, 0x004A78BB);  // 004A78B6 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 004A78BB lea ecx, [esp+0x14]
    W32(c.esp + 0x34u, c.edi);  // 004A78BF mov [esp+0x34], edi
    CallAt(c, 0x0011D640, 0x004A78C8);  // 004A78C3 call 0x0011D640
    Push(c, c.ecx);  // 004A78C8 push ecx
    c.eax = c.esp;  // 004A78C9 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004A78CB mov [esp+0x1C], esp
    c.ecx = c.esp + 0x24u;  // 004A78CF lea ecx, [esp+0x24]
    Push(c, c.esi);  // 004A78D3 push esi
    Push(c, c.ecx);  // 004A78D4 push ecx
    W8(c.eax, uint8_t((c.ebx & 0xFF)));  // 004A78D5 mov byte ptr [eax], bl
    CallAt(c, R32(0x922AF8u), 0x004A78DD);  // 004A78D7 call [0x00922AF8]
    Push(c, c.ecx);  // 004A78DD push ecx
    c.ecx = R32(c.eax);  // 004A78DE mov ecx, [eax]
    c.edx = c.esp;  // 004A78E0 mov edx, esp
    W32(c.edx, c.ecx);  // 004A78E2 mov [edx], ecx
    c.ecx = R32(c.eax + 0x4u);  // 004A78E4 mov ecx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 004A78E7 mov eax, [eax+0x08]
    W32(c.edx + 0x4u, c.ecx);  // 004A78EA mov [edx+0x04], ecx
    W32(c.edx + 0x8u, c.eax);  // 004A78ED mov [edx+0x08], eax
    Push(c, c.esi);  // 004A78F0 push esi
    c.ecx = c.esp + 0x34u;  // 004A78F1 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 004A78F5 push ecx
    CallAt(c, R32(0x922AF0u), 0x004A78FC);  // 004A78F6 call [0x00922AF0]
    Push(c, c.ecx);  // 004A78FC push ecx
    c.ecx = R32(c.eax);  // 004A78FD mov ecx, [eax]
    c.edx = c.esp;  // 004A78FF mov edx, esp
    W32(c.edx, c.ecx);  // 004A7901 mov [edx], ecx
    c.ecx = R32(c.eax + 0x4u);  // 004A7903 mov ecx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 004A7906 mov eax, [eax+0x08]
    Push(c, c.ecx);  // 004A7909 push ecx
    W32(c.edx + 0x4u, c.ecx);  // 004A790A mov [edx+0x04], ecx
    c.ecx = c.esp;  // 004A790D mov ecx, esp
    W32(c.esp + 0x38u, c.esp);  // 004A790F mov [esp+0x38], esp
    Push(c, 0x7FA63Cu);  // 004A7913 push 0x7FA63C
    W32(c.edx + 0x8u, c.eax);  // 004A7918 mov [edx+0x08], eax
    CallAt(c, 0x0011EB50, 0x004A7920);  // 004A791B call 0x0011EB50
    Push(c, c.ecx);  // 004A7920 push ecx
    c.ecx = c.esp;  // 004A7921 mov ecx, esp
    W32(c.esp + 0x38u, c.esp);  // 004A7923 mov [esp+0x38], esp
    Push(c, 0x7FA2C4u);  // 004A7927 push 0x7FA2C4
    W32(c.esp + 0x5Cu, 0xAu);  // 004A792C mov dword ptr [esp+0x5C], 0x0A
    CallAt(c, 0x0011EB50, 0x004A7939);  // 004A7934 call 0x0011EB50
    c.ecx = c.esp + 0x34u;  // 004A7939 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 004A793D push ecx
    W32(c.esp + 0x5Cu, c.edi);  // 004A793E mov [esp+0x5C], edi
    CallAt(c, 0x00489910, 0x004A7947);  // 004A7942 call 0x00489910
    c.eax = R32(c.eax);  // 004A7947 mov eax, [eax]
    c.esp = c.esp + 0x24u;  // 004A7949 add esp, 0x24
    c.ecx = c.esp;  // 004A794C mov ecx, esp
    W8(c.ecx, uint8_t(0x1u));  // 004A794E mov byte ptr [ecx], 0x01
    W32(c.esp + 0x1Cu, c.esp);  // 004A7951 mov [esp+0x1C], esp
    Push(c, c.ecx);  // 004A7955 push ecx
    c.ecx = c.esp;  // 004A7956 mov ecx, esp
    W32(c.ecx, 0x5u);  // 004A7958 mov dword ptr [ecx], 0x05
    W32(c.esp + 0x20u, c.esp);  // 004A795E mov [esp+0x20], esp
    Push(c, c.ecx);  // 004A7962 push ecx
    c.ecx = c.esp;  // 004A7963 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 004A7965 mov [esp+0x24], esp
    Push(c, c.ecx);  // 004A7969 push ecx
    W8(c.ecx, uint8_t(0x1u));  // 004A796A mov byte ptr [ecx], 0x01
    c.ecx = c.esp;  // 004A796D mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 004A796F mov [esp+0x28], esp
    Push(c, c.ecx);  // 004A7973 push ecx
    W8(c.ecx, uint8_t(0x1u));  // 004A7974 mov byte ptr [ecx], 0x01
    c.ecx = c.esp;  // 004A7977 mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 004A7979 mov [esp+0x2C], esp
    W32(c.ecx, c.eax);  // 004A797D mov [ecx], eax
    CallAt(c, 0x004A6060, 0x004A7984);  // 004A797F call 0x004A6060
    c.esp = c.esp + 0x14u;  // 004A7984 add esp, 0x14
    Push(c, 0x7F9610u);  // 004A7987 push 0x7F9610
    c.ecx = c.esp + 0x1Cu;  // 004A798C lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x004A7995);  // 004A7990 call 0x0011EB50
    c.edx = c.esp + 0x18u;  // 004A7995 lea edx, [esp+0x18]
    Push(c, c.edx);  // 004A7999 push edx
    W32(c.esp + 0x38u, 0xBu);  // 004A799A mov dword ptr [esp+0x38], 0x0B
    CallAt(c, R32(0x922494u), 0x004A79A8);  // 004A79A2 call [0x00922494]
    Push(c, c.eax);  // 004A79A8 push eax
    CallAt(c, 0x0011E780, 0x004A79AE);  // 004A79A9 call 0x0011E780
    c.esp = c.esp + 0x8u;  // 004A79AE add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 004A79B1 lea ecx, [esp+0x18]
    W32(c.esp + 0x34u, c.edi);  // 004A79B5 mov [esp+0x34], edi
    CallAt(c, 0x0011D640, 0x004A79BE);  // 004A79B9 call 0x0011D640
    Push(c, 0x7FB98Cu);  // 004A79BE push 0x7FB98C
    c.ecx = c.esp + 0x20u;  // 004A79C3 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x004A79CC);  // 004A79C7 call 0x0011EB50
    Push(c, c.ebx);  // 004A79CC push ebx
    Push(c, c.ebx);  // 004A79CD push ebx
    Push(c, c.ebx);  // 004A79CE push ebx
    c.eax = c.esp + 0x28u;  // 004A79CF lea eax, [esp+0x28]
    Push(c, 0xD786B4Cu);  // 004A79D3 push 0xD786B4C
    Push(c, c.eax);  // 004A79D8 push eax
    W32(c.esp + 0x48u, 0xCu);  // 004A79D9 mov dword ptr [esp+0x48], 0x0C
    CallAt(c, R32(0x9221C4u), 0x004A79E7);  // 004A79E1 call [0x009221C4]
    Push(c, c.ebx);  // 004A79E7 push ebx
    Push(c, c.ebx);  // 004A79E8 push ebx
    Push(c, 0x3DCCCCCDu);  // 004A79E9 push 0x3DCCCCCD
    Push(c, 0x42F00000u);  // 004A79EE push 0x42F00000
    Push(c, c.eax);  // 004A79F3 push eax
    CallAt(c, R32(0x9227B0u), 0x004A79FA);  // 004A79F4 call [0x009227B0]
    c.esp = c.esp + 0x28u;  // 004A79FA add esp, 0x28
    c.ecx = c.esp + 0x1Cu;  // 004A79FD lea ecx, [esp+0x1C]
    W32(c.esp + 0x34u, c.edi);  // 004A7A01 mov [esp+0x34], edi
    CallAt(c, 0x0011D640, 0x004A7A0A);  // 004A7A05 call 0x0011D640
    c.eax = R32(0x921D04u);  // 004A7A0A mov eax, [0x00921D04]
    if (c.eax != c.ebx) {  // 004A7A11 jz 0x004A7A18
        c.esi = c.eax + 0x4u;  // 004A7A13 lea esi, [eax+0x04]
        goto loc_004A7A1A;  // 004A7A16 jmp 0x004A7A1A
    }
    c.esi = 0u;  // 004A7A18 xor esi, esi
loc_004A7A1A:
    Push(c, c.ecx);  // 004A7A1A push ecx
    c.ecx = c.esp;  // 004A7A1B mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004A7A1D mov [esp+0x1C], esp
    Push(c, 0x7FA45Cu);  // 004A7A21 push 0x7FA45C
    CallAt(c, 0x0011EB50, 0x004A7A2B);  // 004A7A26 call 0x0011EB50
    Push(c, c.ecx);  // 004A7A2B push ecx
    c.ecx = R32(c.esi);  // 004A7A2C mov ecx, [esi]
    c.eax = c.esp;  // 004A7A2E mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 004A7A30 mov [esp+0x20], esp
    W32(c.eax, c.ecx);  // 004A7A34 mov [eax], ecx
    CallAt(c, 0x0047DAC0, 0x004A7A3B);  // 004A7A36 call 0x0047DAC0
    c.eax = R32(0x921D04u);  // 004A7A3B mov eax, [0x00921D04]
    c.esp = c.esp + 0x8u;  // 004A7A40 add esp, 0x08
    if (c.eax != c.ebx) {  // 004A7A45 jz 0x004A7A4C
        c.esi = c.eax + 0x4u;  // 004A7A47 lea esi, [eax+0x04]
        goto loc_004A7A4E;  // 004A7A4A jmp 0x004A7A4E
    }
    c.esi = 0u;  // 004A7A4C xor esi, esi
loc_004A7A4E:
    Push(c, c.ecx);  // 004A7A4E push ecx
    W32(c.esp + 0x1Cu, c.esp);  // 004A7A4F mov [esp+0x1C], esp
    c.eax = c.esp;  // 004A7A53 mov eax, esp
    Push(c, c.ecx);  // 004A7A55 push ecx
    c.ecx = c.esp;  // 004A7A56 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 004A7A58 mov [esp+0x20], esp
    Push(c, 0x7F8C94u);  // 004A7A5C push 0x7F8C94
    W8(c.eax, uint8_t((c.ebx & 0xFF)));  // 004A7A61 mov byte ptr [eax], bl
    CallAt(c, 0x0011EB50, 0x004A7A68);  // 004A7A63 call 0x0011EB50
    Push(c, c.ecx);  // 004A7A68 push ecx
    c.ecx = c.esp;  // 004A7A69 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 004A7A6B mov [esp+0x20], esp
    Push(c, c.ebx);  // 004A7A6F push ebx
    W32(c.esp + 0x44u, 0xDu);  // 004A7A70 mov dword ptr [esp+0x44], 0x0D
    CallAt(c, 0x0011D5D0, 0x004A7A7D);  // 004A7A78 call 0x0011D5D0
    c.edx = R32(c.esi);  // 004A7A7D mov edx, [esi]
    Push(c, c.ecx);  // 004A7A7F push ecx
    c.eax = c.esp;  // 004A7A80 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 004A7A82 mov [esp+0x28], esp
    W32(c.eax, c.edx);  // 004A7A86 mov [eax], edx
    W32(c.esp + 0x44u, c.edi);  // 004A7A88 mov [esp+0x44], edi
    CallAt(c, 0x004745D0, 0x004A7A91);  // 004A7A8C call 0x004745D0
    c.eax = R32(0x921D04u);  // 004A7A91 mov eax, [0x00921D04]
    c.esp = c.esp + 0x10u;  // 004A7A96 add esp, 0x10
    if (c.eax != c.ebx) {  // 004A7A9B jz 0x004A7AA2
        c.esi = c.eax + 0x4u;  // 004A7A9D lea esi, [eax+0x04]
        goto loc_004A7AA4;  // 004A7AA0 jmp 0x004A7AA4
    }
    c.esi = 0u;  // 004A7AA2 xor esi, esi
loc_004A7AA4:
    Push(c, c.ecx);  // 004A7AA4 push ecx
    c.ecx = c.esp;  // 004A7AA5 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004A7AA7 mov [esp+0x1C], esp
    Push(c, 0x7FA44Cu);  // 004A7AAB push 0x7FA44C
    CallAt(c, 0x0011EB50, 0x004A7AB5);  // 004A7AB0 call 0x0011EB50
    Push(c, c.ecx);  // 004A7AB5 push ecx
    c.ecx = R32(c.esi);  // 004A7AB6 mov ecx, [esi]
    c.eax = c.esp;  // 004A7AB8 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 004A7ABA mov [esp+0x20], esp
    W32(c.eax, c.ecx);  // 004A7ABE mov [eax], ecx
    CallAt(c, 0x0047DAC0, 0x004A7AC5);  // 004A7AC0 call 0x0047DAC0
    c.eax = R32(0x921D04u);  // 004A7AC5 mov eax, [0x00921D04]
    c.esp = c.esp + 0x8u;  // 004A7ACA add esp, 0x08
    if (c.eax != c.ebx) {  // 004A7ACF jz 0x004A7AD6
        c.esi = c.eax + 0x4u;  // 004A7AD1 lea esi, [eax+0x04]
        goto loc_004A7AD8;  // 004A7AD4 jmp 0x004A7AD8
    }
    c.esi = 0u;  // 004A7AD6 xor esi, esi
loc_004A7AD8:
    Push(c, c.ecx);  // 004A7AD8 push ecx
    W32(c.esp + 0x1Cu, c.esp);  // 004A7AD9 mov [esp+0x1C], esp
    c.eax = c.esp;  // 004A7ADD mov eax, esp
    Push(c, c.ecx);  // 004A7ADF push ecx
    c.ecx = c.esp;  // 004A7AE0 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 004A7AE2 mov [esp+0x20], esp
    Push(c, 0x7FC640u);  // 004A7AE6 push 0x7FC640
    W8(c.eax, uint8_t((c.ebx & 0xFF)));  // 004A7AEB mov byte ptr [eax], bl
    CallAt(c, 0x0011EB50, 0x004A7AF2);  // 004A7AED call 0x0011EB50
    Push(c, c.ecx);  // 004A7AF2 push ecx
    c.ecx = c.esp;  // 004A7AF3 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 004A7AF5 mov [esp+0x20], esp
    Push(c, c.ebx);  // 004A7AF9 push ebx
    W32(c.esp + 0x44u, 0xEu);  // 004A7AFA mov dword ptr [esp+0x44], 0x0E
    CallAt(c, 0x0011D5D0, 0x004A7B07);  // 004A7B02 call 0x0011D5D0
    c.edx = R32(c.esi);  // 004A7B07 mov edx, [esi]
    Push(c, c.ecx);  // 004A7B09 push ecx
    c.eax = c.esp;  // 004A7B0A mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 004A7B0C mov [esp+0x28], esp
    W32(c.eax, c.edx);  // 004A7B10 mov [eax], edx
    W32(c.esp + 0x44u, c.edi);  // 004A7B12 mov [esp+0x44], edi
    CallAt(c, 0x004745D0, 0x004A7B1B);  // 004A7B16 call 0x004745D0
    c.eax = R32(0x921D04u);  // 004A7B1B mov eax, [0x00921D04]
    c.esp = c.esp + 0x10u;  // 004A7B20 add esp, 0x10
    if (c.eax != c.ebx) {  // 004A7B25 jz 0x004A7B2C
        c.esi = c.eax + 0x4u;  // 004A7B27 lea esi, [eax+0x04]
        goto loc_004A7B2E;  // 004A7B2A jmp 0x004A7B2E
    }
    c.esi = 0u;  // 004A7B2C xor esi, esi
loc_004A7B2E:
    Push(c, c.ecx);  // 004A7B2E push ecx
    W32(c.esp + 0x1Cu, c.esp);  // 004A7B2F mov [esp+0x1C], esp
    c.eax = c.esp;  // 004A7B33 mov eax, esp
    Push(c, c.ecx);  // 004A7B35 push ecx
    c.ecx = c.esp;  // 004A7B36 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 004A7B38 mov [esp+0x20], esp
    Push(c, 0x7FB758u);  // 004A7B3C push 0x7FB758
    W8(c.eax, uint8_t((c.ebx & 0xFF)));  // 004A7B41 mov byte ptr [eax], bl
    CallAt(c, 0x0011EB50, 0x004A7B48);  // 004A7B43 call 0x0011EB50
    Push(c, c.ecx);  // 004A7B48 push ecx
    c.ecx = c.esp;  // 004A7B49 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 004A7B4B mov [esp+0x20], esp
    Push(c, c.ebx);  // 004A7B4F push ebx
    W32(c.esp + 0x44u, 0xFu);  // 004A7B50 mov dword ptr [esp+0x44], 0x0F
    CallAt(c, 0x0011D5D0, 0x004A7B5D);  // 004A7B58 call 0x0011D5D0
    Push(c, c.ecx);  // 004A7B5D push ecx
    c.ecx = R32(c.esi);  // 004A7B5E mov ecx, [esi]
    c.eax = c.esp;  // 004A7B60 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 004A7B62 mov [esp+0x28], esp
    W32(c.eax, c.ecx);  // 004A7B66 mov [eax], ecx
    W32(c.esp + 0x44u, c.edi);  // 004A7B68 mov [esp+0x44], edi
    CallAt(c, 0x004745D0, 0x004A7B71);  // 004A7B6C call 0x004745D0
    c.esp = c.esp + 0x10u;  // 004A7B71 add esp, 0x10
    CallAt(c, 0x0048E590, 0x004A7B79);  // 004A7B74 call 0x0048E590
    c.ecx = R32(c.esp + 0x2Cu);  // 004A7B79 mov ecx, [esp+0x2C]
    c.edi = Pop(c);  // 004A7B7D pop edi
    c.esi = Pop(c);  // 004A7B7E pop esi
    c.ebp = Pop(c);  // 004A7B7F pop ebp
    W32(c.fs_base, c.ecx);  // 004A7B80 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004A7B87 pop ebx
    c.esp = c.esp + 0x28u;  // 004A7B88 add esp, 0x28
    return Ret(c);  // 004A7B8B ret
}

// BroLvl_oran_Event3Start (004A9E20): calls BroLvl_oran_FindVehicleByTargetname ("convoy2"), Scr_HashName ("oran_event3::Out_Of_Convoy_2"), the script interface's GScr_SetEntVar, Scr_Wait, Scr_WaitTill, the script interface's Scr_QueueNotify, BroLvl_oran_Event3MgOffice_WaitNotifyLoop_477A40, Scr_StartThread_ent_str_str_u_u_ORAN ("event2_gate_guys"), Scr_StartThread_ent_str_str_u_u_ORAN ("event1_panzerchreck2"), BroLvl_oran_GetEntArray_DynArray_Resize ("event2_gate_guys"), BroLvl_oran_FindVehicleByTargetname ("convoy1"), BroLvl_oran_SetFieldB8826C68ByKind, BroLvl_oran_FindVehicleByTargetname ("convoy2"), BroLvl_oran_SetFieldB8826C68ByKind, the script interface's GScr_GetNode ("targetname", "event3_hawkins_brief_0"), the script interface's GScr_SetGoalPosFromNode, the script interface's GScr_GetNode ("targetname", "node_event3_outside_1"), the script interface's GScr_SetGoalPosFromNode, the script interface's GScr_GetNode ("targetname", "node_event3_outside_2"), the script interface's GScr_SetGoalPosFromNode, the script interface's GScr_GetNode ("targetname", "node_event3_outside_3"), the script interface's GScr_SetGoalPosFromNode, BroLvl_oran_Event3MgOffice_WaitNotifyLoop_477A40, the script interface's GScr_GetEntArray ("spawner_convoy"), the script interface's GScr_GetEntArray ("trigger_regroup_gate"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Wait, BroLvl_oran_SpawnFourField602384D4, DynArray_Resize, the script interface's Ent_SetSightFlags, the script interface's GScr_GetEntArray ("tigger_event3_player_at_barrack"), Scr_WaitTill, BroLvl_oran_GetEntArray_DynArray_Resize ("event2_gate_guys"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, ScrCall_GScr_GetCvar ("checkpoint"), the script interface's GScr_SaveCheckpoint ("barracks_start", "barracks_start"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_WaitTill, BroLvl_oran_Event3Barracks, BroLvl_oran_Event3BreachOffice, BroLvl_oran_Event3DiningRoom, BroLvl_oran_SpawnFourField602384D4, BroLvl_oran_StartRandomPairThreads ("node_event4_start_") (notify hashes 0xFFFFFFFF, 0x2D302553, 0x3DCCCCCD, 0xE0FB87F5, 0x40400000); sets to 1 the byte +0x54 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_oran_Event3Start(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 004A9E20 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 004A9E26 push 0xFFFFFFFF
    Push(c, 0x342B93u);  // 004A9E28 push 0x342B93
    Push(c, c.eax);  // 004A9E2D push eax
    c.eax = R32(0x921D04u);  // 004A9E2E mov eax, [0x00921D04]
    W32(c.fs_base, c.esp);  // 004A9E33 mov fs:[0x00000000], esp
    c.ecx = R32(c.eax + 0x95Cu);  // 004A9E3A mov ecx, [eax+0x95C]
    c.esp = c.esp - 0x14u;  // 004A9E40 sub esp, 0x14
    ua = c.ecx; ub = 0x1u;
    Push(c, c.ebx);  // 004A9E46 push ebx
    Push(c, c.ebp);  // 004A9E47 push ebp
    Push(c, c.esi);  // 004A9E48 push esi
    Push(c, c.edi);  // 004A9E49 push edi
    if (ua == ub) goto loc_004AA296;  // 004A9E4A jz 0x004AA296
    Push(c, c.ecx);  // 004A9E50 push ecx
    c.ecx = c.esp;  // 004A9E51 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 004A9E53 mov [esp+0x20], esp
    Push(c, 0x7FA264u);  // 004A9E57 push 0x7FA264
    CallAt(c, 0x0011EB50, 0x004A9E61);  // 004A9E5C call 0x0011EB50
    c.ecx = c.esp + 0x1Cu;  // 004A9E61 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 004A9E65 push ecx
    CallAt(c, 0x0047CCC0, 0x004A9E6B);  // 004A9E66 call 0x0047CCC0
    c.edx = c.esp + 0x24u;  // 004A9E6B lea edx, [esp+0x24]
    Push(c, 0x7FC844u);  // 004A9E6F push 0x7FC844
    Push(c, c.edx);  // 004A9E74 push edx
    CallAt(c, 0x0011D890, 0x004A9E7A);  // 004A9E75 call 0x0011D890
    c.eax = R32(c.eax);  // 004A9E7A mov eax, [eax]
    Push(c, c.eax);  // 004A9E7C push eax
    c.eax = R32(c.esp + 0x2Cu);  // 004A9E7D mov eax, [esp+0x2C]
    Push(c, 0x2D302553u);  // 004A9E81 push 0x2D302553
    Push(c, c.eax);  // 004A9E86 push eax
    CallAt(c, R32(0x9221BCu), 0x004A9E8D);  // 004A9E87 call [0x009221BC]
    Push(c, 0x3DCCCCCDu);  // 004A9E8D push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x004A9E97);  // 004A9E92 call 0x0011E4F0
    c.eax = R32(0x921D04u);  // 004A9E97 mov eax, [0x00921D04]
    c.esp = c.esp + 0x20u;  // 004A9E9C add esp, 0x20
    if (c.eax != 0) {  // 004A9EA1 jz 0x004A9EA8
        c.ecx = c.eax + 0x4u;  // 004A9EA3 lea ecx, [eax+0x04]
        goto loc_004A9EAA;  // 004A9EA6 jmp 0x004A9EAA
    }
    c.ecx = 0u;  // 004A9EA8 xor ecx, ecx
loc_004A9EAA:
    c.eax = 0x3E78F0A0u;  // 004A9EAA mov eax, 0x3E78F0A0
    Push(c, c.eax);  // 004A9EAF push eax
    Push(c, c.ecx);  // 004A9EB0 push ecx
    c.ecx = R32(c.ecx);  // 004A9EB1 mov ecx, [ecx]
    c.eax = c.esp;  // 004A9EB3 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 004A9EB5 mov [esp+0x24], esp
    W32(c.eax, c.ecx);  // 004A9EB9 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x004A9EC0);  // 004A9EBB call 0x0011E570
    c.eax = R32(0x921D04u);  // 004A9EC0 mov eax, [0x00921D04]
    c.esp = c.esp + 0x8u;  // 004A9EC5 add esp, 0x08
    if (c.eax != 0) {  // 004A9ECA jz 0x004A9ED1
        c.eax = c.eax + 0x4u;  // 004A9ECC add eax, 0x04
        goto loc_004A9ED3;  // 004A9ECF jmp 0x004A9ED3
    }
    c.eax = 0u;  // 004A9ED1 xor eax, eax
loc_004A9ED3:
    c.eax = R32(c.eax);  // 004A9ED3 mov eax, [eax]
    Push(c, 0xE0FB87F5u);  // 004A9ED5 push 0xE0FB87F5
    Push(c, c.eax);  // 004A9EDA push eax
    CallAt(c, R32(0x9221A4u), 0x004A9EE1);  // 004A9EDB call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 004A9EE1 add esp, 0x08
    CallAt(c, 0x00477A40, 0x004A9EE9);  // 004A9EE4 call 0x00477A40
    c.eax = R32(0x921D04u);  // 004A9EE9 mov eax, [0x00921D04]
    if (c.eax != 0) {  // 004A9EF0 jz 0x004A9EF7
        c.edi = c.eax + 0x4u;  // 004A9EF2 lea edi, [eax+0x04]
        goto loc_004A9EF9;  // 004A9EF5 jmp 0x004A9EF9
    }
    c.edi = 0u;  // 004A9EF7 xor edi, edi
loc_004A9EF9:
    Push(c, 0x7FC640u);  // 004A9EF9 push 0x7FC640
    c.ecx = c.esp + 0x20u;  // 004A9EFE lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x004A9F07);  // 004A9F02 call 0x0011EB50
    c.esi = c.eax;  // 004A9F07 mov esi, eax
    Push(c, 0x0u);  // 004A9F09 push 0x00
    c.ecx = c.esp + 0x14u;  // 004A9F0B lea ecx, [esp+0x14]
    W32(c.esp + 0x30u, 0x0u);  // 004A9F0F mov dword ptr [esp+0x30], 0x00
    CallAt(c, 0x0011D5D0, 0x004A9F1C);  // 004A9F17 call 0x0011D5D0
    LoadSS(c, 0, R32(0x83EB98u));  // 004A9F1C movss xmm0, dword ptr [0x0083EB98]
    c.edx = c.esp + 0x18u;  // 004A9F24 lea edx, [esp+0x18]
    Push(c, c.edx);  // 004A9F28 push edx
    c.edx = R32(c.edi);  // 004A9F29 mov edx, [edi]
    c.ecx = c.esp + 0x18u;  // 004A9F2B lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 004A9F2F push ecx
    Push(c, c.esi);  // 004A9F30 push esi
    Push(c, c.eax);  // 004A9F31 push eax
    Push(c, c.ecx);  // 004A9F32 push ecx
    c.eax = c.esp;  // 004A9F33 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 004A9F35 mov [esp+0x34], esp
    Push(c, 0x4806C0u);  // 004A9F39 push 0x4806C0
    Push(c, 0x0u);  // 004A9F3E push 0x00
    Push(c, 0x0u);  // 004A9F40 push 0x00
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 004A9F42 movss [esp+0x38], xmm0
    LoadSS(c, 0, R32(0x83ECE8u));  // 004A9F48 movss xmm0, dword ptr [0x0083ECE8]
    Push(c, 0x0u);  // 004A9F50 push 0x00
    Push(c, 0x0u);  // 004A9F52 push 0x00
    W8(c.esp + 0x54u, uint8_t(0x1u));  // 004A9F54 mov byte ptr [esp+0x54], 0x01
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 004A9F59 movss [esp+0x3C], xmm0
    W32(c.eax, c.edx);  // 004A9F5F mov [eax], edx
    CallAt(c, 0x004B0A50, 0x004A9F66);  // 004A9F61 call 0x004B0A50
    c.esp = c.esp + 0x28u;  // 004A9F66 add esp, 0x28
    c.ecx = c.esp + 0x10u;  // 004A9F69 lea ecx, [esp+0x10]
    W8(c.esp + 0x2Cu, uint8_t(0x0u));  // 004A9F6D mov byte ptr [esp+0x2C], 0x00
    CallAt(c, 0x0011D640, 0x004A9F77);  // 004A9F72 call 0x0011D640
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 004A9F77 or ebp, 0xFFFFFFFF
    c.ecx = c.esp + 0x1Cu;  // 004A9F7A lea ecx, [esp+0x1C]
    W32(c.esp + 0x2Cu, c.ebp);  // 004A9F7E mov [esp+0x2C], ebp
    CallAt(c, 0x0011D640, 0x004A9F87);  // 004A9F82 call 0x0011D640
    c.edi = R32(0x921D04u);  // 004A9F87 mov edi, [0x00921D04]
    if (c.edi != 0) {  // 004A9F8F jz 0x004A9F96
        c.edi = c.edi + 0x4u;  // 004A9F91 add edi, 0x04
        goto loc_004A9F98;  // 004A9F94 jmp 0x004A9F98
    }
    c.edi = 0u;  // 004A9F96 xor edi, edi
loc_004A9F98:
    Push(c, 0x7FAD40u);  // 004A9F98 push 0x7FAD40
    c.ecx = c.esp + 0x14u;  // 004A9F9D lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004A9FA6);  // 004A9FA1 call 0x0011EB50
    c.esi = c.eax;  // 004A9FA6 mov esi, eax
    c.ebx = 0x2u;  // 004A9FA8 mov ebx, 0x02
    Push(c, 0x0u);  // 004A9FAD push 0x00
    c.ecx = c.esp + 0x18u;  // 004A9FAF lea ecx, [esp+0x18]
    W32(c.esp + 0x30u, c.ebx);  // 004A9FB3 mov [esp+0x30], ebx
    CallAt(c, 0x0011D5D0, 0x004A9FBC);  // 004A9FB7 call 0x0011D5D0
    c.xmm[0] = X86Xmm{};  // 004A9FBC xorps xmm0, xmm0
    c.ecx = c.esp + 0x1Cu;  // 004A9FBF lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 004A9FC3 push ecx
    c.edx = c.esp + 0x1Cu;  // 004A9FC4 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004A9FC8 push edx
    Push(c, c.esi);  // 004A9FC9 push esi
    Push(c, c.eax);  // 004A9FCA push eax
    Push(c, c.ecx);  // 004A9FCB push ecx
    c.ecx = R32(c.edi);  // 004A9FCC mov ecx, [edi]
    c.eax = c.esp;  // 004A9FCE mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 004A9FD0 mov [esp+0x34], esp
    Push(c, 0x4806C0u);  // 004A9FD4 push 0x4806C0
    c.edi = 0u;  // 004A9FD9 xor edi, edi
    Push(c, c.edi);  // 004A9FDB push edi
    Push(c, c.edi);  // 004A9FDC push edi
    Push(c, c.edi);  // 004A9FDD push edi
    Push(c, c.edi);  // 004A9FDE push edi
    W8(c.esp + 0x54u, uint8_t(0x3u));  // 004A9FDF mov byte ptr [esp+0x54], 0x03
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 004A9FE4 movss [esp+0x44], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 004A9FEA movss [esp+0x40], xmm0
    W32(c.eax, c.ecx);  // 004A9FF0 mov [eax], ecx
    CallAt(c, 0x004B0A50, 0x004A9FF7);  // 004A9FF2 call 0x004B0A50
    c.esp = c.esp + 0x28u;  // 004A9FF7 add esp, 0x28
    c.ecx = c.esp + 0x14u;  // 004A9FFA lea ecx, [esp+0x14]
    W8(c.esp + 0x2Cu, uint8_t((c.ebx & 0xFF)));  // 004A9FFE mov byte ptr [esp+0x2C], bl
    CallAt(c, 0x0011D640, 0x004AA007);  // 004AA002 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 004AA007 lea ecx, [esp+0x10]
    W32(c.esp + 0x2Cu, c.ebp);  // 004AA00B mov [esp+0x2C], ebp
    CallAt(c, 0x0011D640, 0x004AA014);  // 004AA00F call 0x0011D640
    c.eax = 0x2D36ED4Eu;  // 004AA014 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 004AA019 push eax
    Push(c, c.ecx);  // 004AA01A push ecx
    c.ecx = c.esp;  // 004AA01B mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 004AA01D mov [esp+0x28], esp
    Push(c, 0x7FC640u);  // 004AA021 push 0x7FC640
    CallAt(c, 0x0011EB50, 0x004AA02B);  // 004AA026 call 0x0011EB50
    CallAt(c, 0x00474830, 0x004AA030);  // 004AA02B call 0x00474830
    c.esp = c.esp + 0x8u;  // 004AA030 add esp, 0x08
    c.eax = 0x6279A34u;  // 004AA033 mov eax, 0x6279A34
    Push(c, c.eax);  // 004AA038 push eax
    Push(c, c.ecx);  // 004AA039 push ecx
    W32(c.esp + 0x28u, c.esp);  // 004AA03A mov [esp+0x28], esp
    c.esi = c.esp;  // 004AA03E mov esi, esp
    Push(c, c.ecx);  // 004AA040 push ecx
    c.ecx = c.esp;  // 004AA041 mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 004AA043 mov [esp+0x2C], esp
    Push(c, 0x7FA470u);  // 004AA047 push 0x7FA470
    CallAt(c, 0x0011EB50, 0x004AA051);  // 004AA04C call 0x0011EB50
    Push(c, c.esi);  // 004AA051 push esi
    CallAt(c, 0x0047CCC0, 0x004AA057);  // 004AA052 call 0x0047CCC0
    c.esp = c.esp + 0x8u;  // 004AA057 add esp, 0x08
    CallAt(c, 0x0046EAB0, 0x004AA05F);  // 004AA05A call 0x0046EAB0
    c.esp = c.esp + 0x8u;  // 004AA05F add esp, 0x08
    c.eax = 0x6279A34u;  // 004AA062 mov eax, 0x6279A34
    Push(c, c.eax);  // 004AA067 push eax
    Push(c, c.ecx);  // 004AA068 push ecx
    W32(c.esp + 0x28u, c.esp);  // 004AA069 mov [esp+0x28], esp
    c.esi = c.esp;  // 004AA06D mov esi, esp
    Push(c, c.ecx);  // 004AA06F push ecx
    c.ecx = c.esp;  // 004AA070 mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 004AA072 mov [esp+0x2C], esp
    Push(c, 0x7FA264u);  // 004AA076 push 0x7FA264
    CallAt(c, 0x0011EB50, 0x004AA080);  // 004AA07B call 0x0011EB50
    Push(c, c.esi);  // 004AA080 push esi
    CallAt(c, 0x0047CCC0, 0x004AA086);  // 004AA081 call 0x0047CCC0
    c.esp = c.esp + 0x8u;  // 004AA086 add esp, 0x08
    CallAt(c, 0x0046EAB0, 0x004AA08E);  // 004AA089 call 0x0046EAB0
    c.esp = c.esp + 0x8u;  // 004AA08E add esp, 0x08
    Push(c, 0x82DDA8u);  // 004AA091 push 0x82DDA8
    c.ecx = c.esp + 0x1Cu;  // 004AA096 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x004AA09F);  // 004AA09A call 0x0011EB50
    Push(c, 0x7FB608u);  // 004AA09F push 0x7FB608
    c.ecx = c.esp + 0x18u;  // 004AA0A4 lea ecx, [esp+0x18]
    W32(c.esp + 0x30u, 0x4u);  // 004AA0A8 mov dword ptr [esp+0x30], 0x04
    CallAt(c, 0x0011EB50, 0x004AA0B5);  // 004AA0B0 call 0x0011EB50
    Push(c, c.edi);  // 004AA0B5 push edi
    Push(c, c.edi);  // 004AA0B6 push edi
    c.edx = c.esp + 0x20u;  // 004AA0B7 lea edx, [esp+0x20]
    Push(c, c.edx);  // 004AA0BB push edx
    c.eax = c.esp + 0x20u;  // 004AA0BC lea eax, [esp+0x20]
    Push(c, c.eax);  // 004AA0C0 push eax
    W8(c.esp + 0x3Cu, uint8_t(0x5u));  // 004AA0C1 mov byte ptr [esp+0x3C], 0x05
    CallAt(c, R32(0x9221CCu), 0x004AA0CC);  // 004AA0C6 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 004AA0CC add esp, 0x10
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x10u, c.eax);  // 004AA0D1 mov [esp+0x10], eax
    if (ua == ub) {  // 004AA0D5 jnz 0x004AA0DB
        W32(c.esp + 0x10u, c.edi);  // 004AA0D7 mov [esp+0x10], edi
    }
    c.ecx = R32(0x921D04u);  // 004AA0DB mov ecx, [0x00921D04]
    c.eax = R32(c.ecx + 0x85Cu);  // 004AA0E1 mov eax, [ecx+0x85C]
    c.edx = c.esp + 0x10u;  // 004AA0E7 lea edx, [esp+0x10]
    Push(c, c.edx);  // 004AA0EB push edx
    Push(c, c.eax);  // 004AA0EC push eax
    CallAt(c, R32(0x922688u), 0x004AA0F3);  // 004AA0ED call [0x00922688]
    c.esp = c.esp + 0x8u;  // 004AA0F3 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 004AA0F6 lea ecx, [esp+0x14]
    W8(c.esp + 0x2Cu, uint8_t(0x4u));  // 004AA0FA mov byte ptr [esp+0x2C], 0x04
    CallAt(c, 0x0011D640, 0x004AA104);  // 004AA0FF call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 004AA104 lea ecx, [esp+0x18]
    W32(c.esp + 0x2Cu, c.ebp);  // 004AA108 mov [esp+0x2C], ebp
    CallAt(c, 0x0011D640, 0x004AA111);  // 004AA10C call 0x0011D640
    Push(c, 0x82DDA8u);  // 004AA111 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 004AA116 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004AA11F);  // 004AA11A call 0x0011EB50
    c.ebx = 0x6u;  // 004AA11F mov ebx, 0x06
    Push(c, 0x7FB330u);  // 004AA124 push 0x7FB330
    c.ecx = c.esp + 0x18u;  // 004AA129 lea ecx, [esp+0x18]
    W32(c.esp + 0x30u, c.ebx);  // 004AA12D mov [esp+0x30], ebx
    CallAt(c, 0x0011EB50, 0x004AA136);  // 004AA131 call 0x0011EB50
    Push(c, c.edi);  // 004AA136 push edi
    Push(c, c.edi);  // 004AA137 push edi
    c.eax = c.esp + 0x18u;  // 004AA138 lea eax, [esp+0x18]
    Push(c, c.eax);  // 004AA13C push eax
    c.ecx = c.esp + 0x20u;  // 004AA13D lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 004AA141 push ecx
    W8(c.esp + 0x3Cu, uint8_t(0x7u));  // 004AA142 mov byte ptr [esp+0x3C], 0x07
    CallAt(c, R32(0x9221CCu), 0x004AA14D);  // 004AA147 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 004AA14D add esp, 0x10
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x18u, c.eax);  // 004AA152 mov [esp+0x18], eax
    if (ua == ub) {  // 004AA156 jnz 0x004AA15C
        W32(c.esp + 0x18u, c.edi);  // 004AA158 mov [esp+0x18], edi
    }
    c.edx = R32(0x921D04u);  // 004AA15C mov edx, [0x00921D04]
    c.eax = R32(c.edx + 0x850u);  // 004AA162 mov eax, [edx+0x850]
    c.ecx = c.esp + 0x18u;  // 004AA168 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 004AA16C push ecx
    Push(c, c.eax);  // 004AA16D push eax
    CallAt(c, R32(0x922688u), 0x004AA174);  // 004AA16E call [0x00922688]
    c.esp = c.esp + 0x8u;  // 004AA174 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 004AA177 lea ecx, [esp+0x14]
    W8(c.esp + 0x2Cu, uint8_t((c.ebx & 0xFF)));  // 004AA17B mov byte ptr [esp+0x2C], bl
    CallAt(c, 0x0011D640, 0x004AA184);  // 004AA17F call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 004AA184 lea ecx, [esp+0x10]
    W32(c.esp + 0x2Cu, c.ebp);  // 004AA188 mov [esp+0x2C], ebp
    CallAt(c, 0x0011D640, 0x004AA191);  // 004AA18C call 0x0011D640
    Push(c, 0x82DDA8u);  // 004AA191 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 004AA196 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004AA19F);  // 004AA19A call 0x0011EB50
    c.ebx = 0x8u;  // 004AA19F mov ebx, 0x08
    Push(c, 0x7FC82Cu);  // 004AA1A4 push 0x7FC82C
    c.ecx = c.esp + 0x18u;  // 004AA1A9 lea ecx, [esp+0x18]
    W32(c.esp + 0x30u, c.ebx);  // 004AA1AD mov [esp+0x30], ebx
    CallAt(c, 0x0011EB50, 0x004AA1B6);  // 004AA1B1 call 0x0011EB50
    Push(c, c.edi);  // 004AA1B6 push edi
    Push(c, c.edi);  // 004AA1B7 push edi
    c.edx = c.esp + 0x18u;  // 004AA1B8 lea edx, [esp+0x18]
    Push(c, c.edx);  // 004AA1BC push edx
    c.eax = c.esp + 0x20u;  // 004AA1BD lea eax, [esp+0x20]
    Push(c, c.eax);  // 004AA1C1 push eax
    W8(c.esp + 0x3Cu, uint8_t(0x9u));  // 004AA1C2 mov byte ptr [esp+0x3C], 0x09
    CallAt(c, R32(0x9221CCu), 0x004AA1CD);  // 004AA1C7 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 004AA1CD add esp, 0x10
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x18u, c.eax);  // 004AA1D2 mov [esp+0x18], eax
    if (ua == ub) {  // 004AA1D6 jnz 0x004AA1DC
        W32(c.esp + 0x18u, c.edi);  // 004AA1D8 mov [esp+0x18], edi
    }
    c.ecx = R32(0x921D04u);  // 004AA1DC mov ecx, [0x00921D04]
    c.eax = R32(c.ecx + 0x84Cu);  // 004AA1E2 mov eax, [ecx+0x84C]
    c.edx = c.esp + 0x18u;  // 004AA1E8 lea edx, [esp+0x18]
    Push(c, c.edx);  // 004AA1EC push edx
    Push(c, c.eax);  // 004AA1ED push eax
    CallAt(c, R32(0x922688u), 0x004AA1F4);  // 004AA1EE call [0x00922688]
    c.esp = c.esp + 0x8u;  // 004AA1F4 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 004AA1F7 lea ecx, [esp+0x14]
    W8(c.esp + 0x2Cu, uint8_t((c.ebx & 0xFF)));  // 004AA1FB mov byte ptr [esp+0x2C], bl
    CallAt(c, 0x0011D640, 0x004AA204);  // 004AA1FF call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 004AA204 lea ecx, [esp+0x10]
    W32(c.esp + 0x2Cu, c.ebp);  // 004AA208 mov [esp+0x2C], ebp
    CallAt(c, 0x0011D640, 0x004AA211);  // 004AA20C call 0x0011D640
    Push(c, 0x82DDA8u);  // 004AA211 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 004AA216 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004AA21F);  // 004AA21A call 0x0011EB50
    c.ebx = 0xAu;  // 004AA21F mov ebx, 0x0A
    Push(c, 0x7FC814u);  // 004AA224 push 0x7FC814
    c.ecx = c.esp + 0x18u;  // 004AA229 lea ecx, [esp+0x18]
    W32(c.esp + 0x30u, c.ebx);  // 004AA22D mov [esp+0x30], ebx
    CallAt(c, 0x0011EB50, 0x004AA236);  // 004AA231 call 0x0011EB50
    Push(c, c.edi);  // 004AA236 push edi
    Push(c, c.edi);  // 004AA237 push edi
    c.eax = c.esp + 0x18u;  // 004AA238 lea eax, [esp+0x18]
    Push(c, c.eax);  // 004AA23C push eax
    c.ecx = c.esp + 0x20u;  // 004AA23D lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 004AA241 push ecx
    W8(c.esp + 0x3Cu, uint8_t(0xBu));  // 004AA242 mov byte ptr [esp+0x3C], 0x0B
    CallAt(c, R32(0x9221CCu), 0x004AA24D);  // 004AA247 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 004AA24D add esp, 0x10
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x18u, c.eax);  // 004AA252 mov [esp+0x18], eax
    if (ua == ub) {  // 004AA256 jnz 0x004AA25C
        W32(c.esp + 0x18u, c.edi);  // 004AA258 mov [esp+0x18], edi
    }
    c.edx = R32(0x921D04u);  // 004AA25C mov edx, [0x00921D04]
    c.eax = R32(c.edx + 0x948u);  // 004AA262 mov eax, [edx+0x948]
    c.ecx = c.esp + 0x18u;  // 004AA268 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 004AA26C push ecx
    Push(c, c.eax);  // 004AA26D push eax
    CallAt(c, R32(0x922688u), 0x004AA274);  // 004AA26E call [0x00922688]
    c.esp = c.esp + 0x8u;  // 004AA274 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 004AA277 lea ecx, [esp+0x14]
    W8(c.esp + 0x2Cu, uint8_t((c.ebx & 0xFF)));  // 004AA27B mov byte ptr [esp+0x2C], bl
    CallAt(c, 0x0011D640, 0x004AA284);  // 004AA27F call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 004AA284 lea ecx, [esp+0x10]
    W32(c.esp + 0x2Cu, c.ebp);  // 004AA288 mov [esp+0x2C], ebp
    CallAt(c, 0x0011D640, 0x004AA291);  // 004AA28C call 0x0011D640
    goto loc_004AA36D;  // 004AA291 jmp 0x004AA36D
loc_004AA296:
    CallAt(c, 0x00477A40, 0x004AA29B);  // 004AA296 call 0x00477A40
    Push(c, 0x7FC39Cu);  // 004AA29B push 0x7FC39C
    c.ecx = c.esp + 0x1Cu;  // 004AA2A0 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x004AA2A9);  // 004AA2A4 call 0x0011EB50
    Push(c, 0x0u);  // 004AA2A9 push 0x00
    Push(c, 0x0u);  // 004AA2AB push 0x00
    Push(c, 0x0u);  // 004AA2AD push 0x00
    c.edx = c.esp + 0x24u;  // 004AA2AF lea edx, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 004AA2B3 push 0xD786B4C
    Push(c, c.edx);  // 004AA2B8 push edx
    W32(c.esp + 0x40u, 0xCu);  // 004AA2B9 mov dword ptr [esp+0x40], 0x0C
    CallAt(c, R32(0x9221C4u), 0x004AA2C7);  // 004AA2C1 call [0x009221C4]
    c.ecx = R32(0x921D04u);  // 004AA2C7 mov ecx, [0x00921D04]
    W32(c.ecx + 0x94Cu, c.eax);  // 004AA2CD mov [ecx+0x94C], eax
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 004AA2D3 or ebp, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 004AA2D6 add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 004AA2D9 lea ecx, [esp+0x18]
    W32(c.esp + 0x2Cu, c.ebp);  // 004AA2DD mov [esp+0x2C], ebp
    CallAt(c, 0x0011D640, 0x004AA2E6);  // 004AA2E1 call 0x0011D640
    Push(c, 0x7FA524u);  // 004AA2E6 push 0x7FA524
    c.ecx = c.esp + 0x1Cu;  // 004AA2EB lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x004AA2F4);  // 004AA2EF call 0x0011EB50
    Push(c, 0x0u);  // 004AA2F4 push 0x00
    Push(c, 0x0u);  // 004AA2F6 push 0x00
    Push(c, 0x0u);  // 004AA2F8 push 0x00
    c.edx = c.esp + 0x24u;  // 004AA2FA lea edx, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 004AA2FE push 0xD786B4C
    Push(c, c.edx);  // 004AA303 push edx
    W32(c.esp + 0x40u, 0xDu);  // 004AA304 mov dword ptr [esp+0x40], 0x0D
    CallAt(c, R32(0x9221C4u), 0x004AA312);  // 004AA30C call [0x009221C4]
    Push(c, 0x10u);  // 004AA312 push 0x10
    c.esi = c.eax;  // 004AA314 mov esi, eax
    CallAt(c, R32(0x922928u), 0x004AA31C);  // 004AA316 call [0x00922928]
    c.esp = c.esp + 0x18u;  // 004AA31C add esp, 0x18
    if (c.eax != 0) {  // 004AA321 jz 0x004AA33C
        W32(c.eax, 0x7F4B00u);  // 004AA323 mov dword ptr [eax], 0x7F4B00
        W32(c.eax + 0x4u, 0x471060u);  // 004AA329 mov dword ptr [eax+0x04], 0x471060
        W32(c.eax + 0x8u, c.esi);  // 004AA330 mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0xD32323Du);  // 004AA333 mov dword ptr [eax+0x0C], 0xD32323D
        goto loc_004AA33E;  // 004AA33A jmp 0x004AA33E
    }
    c.eax = 0u;  // 004AA33C xor eax, eax
loc_004AA33E:
    Push(c, 0x0u);  // 004AA33E push 0x00
    Push(c, c.eax);  // 004AA340 push eax
    Push(c, c.esi);  // 004AA341 push esi
    Push(c, 0x0u);  // 004AA342 push 0x00
    Push(c, 0x0u);  // 004AA344 push 0x00
    Push(c, 0x0u);  // 004AA346 push 0x00
    CallAt(c, R32(0x92216Cu), 0x004AA34E);  // 004AA348 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 004AA34E add esp, 0x18
    c.ecx = c.esp + 0x18u;  // 004AA351 lea ecx, [esp+0x18]
    W32(c.esp + 0x2Cu, c.ebp);  // 004AA355 mov [esp+0x2C], ebp
    CallAt(c, 0x0011D640, 0x004AA35E);  // 004AA359 call 0x0011D640
    Push(c, 0x40400000u);  // 004AA35E push 0x40400000
    CallAt(c, 0x0011E4F0, 0x004AA368);  // 004AA363 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 004AA368 add esp, 0x04
    c.edi = 0u;  // 004AA36B xor edi, edi
loc_004AA36D:
    Push(c, c.ecx);  // 004AA36D push ecx
    c.eax = c.esp;  // 004AA36E mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 004AA370 mov [esp+0x24], esp
    W8(c.eax, uint8_t(0x1u));  // 004AA374 mov byte ptr [eax], 0x01
    CallAt(c, 0x004753A0, 0x004AA37C);  // 004AA377 call 0x004753A0
    c.esi = R32(0x921D04u);  // 004AA37C mov esi, [0x00921D04]
    c.eax = R32(c.esi + 0x8D0u);  // 004AA382 mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 004AA388 add esi, 0x8C8
    c.esp = c.esp + 0x4u;  // 004AA38E add esp, 0x04
    if (c.eax <= c.edi) {  // 004AA393 jnbe 0x004AA3A0
        Push(c, 0x4u);  // 004AA395 push 0x04
        Push(c, 0x1u);  // 004AA397 push 0x01
        c.ecx = c.esi;  // 004AA399 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004AA3A0);  // 004AA39B call 0x00015A90
    }
    c.esi = R32(c.esi);  // 004AA3A0 mov esi, [esi]
    c.eax = R32(c.esi);  // 004AA3A2 mov eax, [esi]
    Push(c, c.edi);  // 004AA3A4 push edi
    Push(c, 0x1u);  // 004AA3A5 push 0x01
    Push(c, 0x1u);  // 004AA3A7 push 0x01
    Push(c, c.eax);  // 004AA3A9 push eax
    CallAt(c, R32(0x9223A0u), 0x004AA3B0);  // 004AA3AA call [0x009223A0]
    c.esp = c.esp + 0x10u;  // 004AA3B0 add esp, 0x10
    Push(c, 0x7FC7F4u);  // 004AA3B3 push 0x7FC7F4
    c.ecx = c.esp + 0x1Cu;  // 004AA3B8 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x004AA3C1);  // 004AA3BC call 0x0011EB50
    c.eax = 0xE2A210CFu;  // 004AA3C1 mov eax, 0xE2A210CF
    Push(c, c.eax);  // 004AA3C6 push eax
    Push(c, c.ecx);  // 004AA3C7 push ecx
    W32(c.esp + 0x28u, c.esp);  // 004AA3C8 mov [esp+0x28], esp
    c.esi = c.esp;  // 004AA3CC mov esi, esp
    Push(c, c.edi);  // 004AA3CE push edi
    Push(c, c.edi);  // 004AA3CF push edi
    Push(c, c.edi);  // 004AA3D0 push edi
    c.eax = c.esp + 0x2Cu;  // 004AA3D1 lea eax, [esp+0x2C]
    Push(c, 0xD786B4Cu);  // 004AA3D5 push 0xD786B4C
    Push(c, c.eax);  // 004AA3DA push eax
    W32(c.esp + 0x48u, 0xEu);  // 004AA3DB mov dword ptr [esp+0x48], 0x0E
    CallAt(c, R32(0x9221C4u), 0x004AA3E9);  // 004AA3E3 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004AA3E9 add esp, 0x14
    W32(c.esi, c.eax);  // 004AA3EC mov [esi], eax
    CallAt(c, 0x0011E570, 0x004AA3F3);  // 004AA3EE call 0x0011E570
    c.esp = c.esp + 0x8u;  // 004AA3F3 add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 004AA3F6 lea ecx, [esp+0x18]
    W32(c.esp + 0x2Cu, c.ebp);  // 004AA3FA mov [esp+0x2C], ebp
    CallAt(c, 0x0011D640, 0x004AA403);  // 004AA3FE call 0x0011D640
    c.eax = R32(0x921D04u);  // 004AA403 mov eax, [0x00921D04]
    if (c.eax != c.edi) {  // 004AA40A jz 0x004AA411
        c.esi = c.eax + 0x4u;  // 004AA40C lea esi, [eax+0x04]
        goto loc_004AA413;  // 004AA40F jmp 0x004AA413
    }
    c.esi = 0u;  // 004AA411 xor esi, esi
loc_004AA413:
    Push(c, c.ecx);  // 004AA413 push ecx
    W32(c.esp + 0x24u, c.esp);  // 004AA414 mov [esp+0x24], esp
    c.eax = c.esp;  // 004AA418 mov eax, esp
    Push(c, c.ecx);  // 004AA41A push ecx
    c.ecx = c.esp;  // 004AA41B mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 004AA41D mov [esp+0x28], esp
    Push(c, 0x7FC640u);  // 004AA421 push 0x7FC640
    W8(c.eax, uint8_t(0x0u));  // 004AA426 mov byte ptr [eax], 0x00
    CallAt(c, 0x0011EB50, 0x004AA42E);  // 004AA429 call 0x0011EB50
    Push(c, c.ecx);  // 004AA42E push ecx
    c.ecx = c.esp;  // 004AA42F mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 004AA431 mov [esp+0x28], esp
    Push(c, c.edi);  // 004AA435 push edi
    W32(c.esp + 0x3Cu, 0xFu);  // 004AA436 mov dword ptr [esp+0x3C], 0x0F
    CallAt(c, 0x0011D5D0, 0x004AA443);  // 004AA43E call 0x0011D5D0
    Push(c, c.ecx);  // 004AA443 push ecx
    c.ecx = R32(c.esi);  // 004AA444 mov ecx, [esi]
    c.eax = c.esp;  // 004AA446 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 004AA448 mov [esp+0x30], esp
    W32(c.eax, c.ecx);  // 004AA44C mov [eax], ecx
    W32(c.esp + 0x3Cu, c.ebp);  // 004AA44E mov [esp+0x3C], ebp
    CallAt(c, 0x004745D0, 0x004AA457);  // 004AA452 call 0x004745D0
    c.eax = R32(0x921D04u);  // 004AA457 mov eax, [0x00921D04]
    c.esp = c.esp + 0x10u;  // 004AA45C add esp, 0x10
    if (c.eax != c.edi) {  // 004AA461 jz 0x004AA468
        c.eax = c.eax + 0x4u;  // 004AA463 add eax, 0x04
        goto loc_004AA46A;  // 004AA466 jmp 0x004AA46A
    }
    c.eax = 0u;  // 004AA468 xor eax, eax
loc_004AA46A:
    c.esi = R32(c.eax);  // 004AA46A mov esi, [eax]
    Push(c, 0xCu);  // 004AA46C push 0x0C
    CallAt(c, R32(0x922928u), 0x004AA474);  // 004AA46E call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004AA474 add esp, 0x04
    if (c.eax != c.edi) {  // 004AA479 jz 0x004AA48D
        W32(c.eax, 0x7F5BA0u);  // 004AA47B mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x473AB0u);  // 004AA481 mov dword ptr [eax+0x04], 0x473AB0
        W32(c.eax + 0x8u, c.esi);  // 004AA488 mov [eax+0x08], esi
        goto loc_004AA48F;  // 004AA48B jmp 0x004AA48F
    }
    c.eax = 0u;  // 004AA48D xor eax, eax
loc_004AA48F:
    Push(c, c.edi);  // 004AA48F push edi
    Push(c, c.eax);  // 004AA490 push eax
    Push(c, c.esi);  // 004AA491 push esi
    Push(c, c.edi);  // 004AA492 push edi
    Push(c, c.edi);  // 004AA493 push edi
    Push(c, c.edi);  // 004AA494 push edi
    CallAt(c, R32(0x92216Cu), 0x004AA49B);  // 004AA495 call [0x0092216C]
    c.edx = c.esp + 0x34u;  // 004AA49B lea edx, [esp+0x34]
    Push(c, 0x8353B8u);  // 004AA49F push 0x8353B8
    Push(c, c.edx);  // 004AA4A4 push edx
    CallAt(c, 0x0011A6B0, 0x004AA4AA);  // 004AA4A5 call 0x0011A6B0
    Push(c, 0x7FC7E4u);  // 004AA4AA push 0x7FC7E4
    Push(c, c.eax);  // 004AA4AF push eax
    W32(c.esp + 0x54u, 0x10u);  // 004AA4B0 mov dword ptr [esp+0x54], 0x10
    CallAt(c, 0x0011D7C0, 0x004AA4BD);  // 004AA4B8 call 0x0011D7C0
    c.esp = c.esp + 0x28u;  // 004AA4BD add esp, 0x28
    SetLow8(c.ebx, (c.eax & 0xFF));  // 004AA4C0 mov bl, al
    SetLow8(c.ebx, 0u - (c.ebx & 0xFF));  // 004AA4C2 neg bl
    SetLow8(c.ebx, (c.ebx & 0xFF) != 0 ? 0xFFu : 0u);  // 004AA4C4 sbb bl, bl (the carry of neg bl: it was not 0)
    c.ecx = c.esp + 0x1Cu;  // 004AA4C6 lea ecx, [esp+0x1C]
    SetLow8(c.ebx, (c.ebx & 0xFF) + 1u);  // 004AA4CA inc bl
    W32(c.esp + 0x2Cu, c.ebp);  // 004AA4CC mov [esp+0x2C], ebp
    CallAt(c, 0x0011D640, 0x004AA4D5);  // 004AA4D0 call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_004AA515;  // 004AA4D7 jz 0x004AA515
    Push(c, 0x7FC7E4u);  // 004AA4D9 push 0x7FC7E4
    c.ecx = c.esp + 0x1Cu;  // 004AA4DE lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x004AA4E7);  // 004AA4E2 call 0x0011EB50
    c.eax = R32(c.esp + 0x18u);  // 004AA4E7 mov eax, [esp+0x18]
    ua = c.eax;
    W32(c.esp + 0x2Cu, 0x11u);  // 004AA4ED mov dword ptr [esp+0x2C], 0x11
    if (ua != 0) {  // 004AA4F5 jz 0x004AA4FC
        c.eax = c.eax + 0x6u;  // 004AA4F7 add eax, 0x06
        goto loc_004AA4FE;  // 004AA4FA jmp 0x004AA4FE
    }
    c.eax = 0u;  // 004AA4FC xor eax, eax
loc_004AA4FE:
    Push(c, c.eax);  // 004AA4FE push eax
    CallAt(c, R32(0x922320u), 0x004AA505);  // 004AA4FF call [0x00922320]
    c.esp = c.esp + 0x4u;  // 004AA505 add esp, 0x04
    c.ecx = c.esp + 0x18u;  // 004AA508 lea ecx, [esp+0x18]
    W32(c.esp + 0x2Cu, c.ebp);  // 004AA50C mov [esp+0x2C], ebp
    CallAt(c, 0x0011D640, 0x004AA515);  // 004AA510 call 0x0011D640
loc_004AA515:
    c.eax = R32(0x921D04u);  // 004AA515 mov eax, [0x00921D04]
    if (c.eax != 0) {  // 004AA51C jz 0x004AA523
        c.eax = c.eax + 0x4u;  // 004AA51E add eax, 0x04
        goto loc_004AA525;  // 004AA521 jmp 0x004AA525
    }
    c.eax = 0u;  // 004AA523 xor eax, eax
loc_004AA525:
    c.esi = R32(c.eax);  // 004AA525 mov esi, [eax]
    Push(c, 0xCu);  // 004AA527 push 0x0C
    CallAt(c, R32(0x922928u), 0x004AA52F);  // 004AA529 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004AA52F add esp, 0x04
    if (c.eax != 0) {  // 004AA534 jz 0x004AA548
        W32(c.eax, 0x7F5BA0u);  // 004AA536 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x49F690u);  // 004AA53C mov dword ptr [eax+0x04], 0x49F690
        W32(c.eax + 0x8u, c.esi);  // 004AA543 mov [eax+0x08], esi
        goto loc_004AA54A;  // 004AA546 jmp 0x004AA54A
    }
    c.eax = 0u;  // 004AA548 xor eax, eax
loc_004AA54A:
    Push(c, 0x0u);  // 004AA54A push 0x00
    Push(c, c.eax);  // 004AA54C push eax
    Push(c, c.esi);  // 004AA54D push esi
    Push(c, 0x0u);  // 004AA54E push 0x00
    Push(c, 0x0u);  // 004AA550 push 0x00
    Push(c, 0x0u);  // 004AA552 push 0x00
    CallAt(c, R32(0x92216Cu), 0x004AA55A);  // 004AA554 call [0x0092216C]
    c.eax = R32(0x921D04u);  // 004AA55A mov eax, [0x00921D04]
    c.esp = c.esp + 0x18u;  // 004AA55F add esp, 0x18
    if (c.eax != 0) {  // 004AA564 jz 0x004AA56B
        c.ecx = c.eax + 0x4u;  // 004AA566 lea ecx, [eax+0x04]
        goto loc_004AA56D;  // 004AA569 jmp 0x004AA56D
    }
    c.ecx = 0u;  // 004AA56B xor ecx, ecx
loc_004AA56D:
    c.eax = 0x536B74F0u;  // 004AA56D mov eax, 0x536B74F0
    Push(c, c.eax);  // 004AA572 push eax
    Push(c, c.ecx);  // 004AA573 push ecx
    c.ecx = R32(c.ecx);  // 004AA574 mov ecx, [ecx]
    c.eax = c.esp;  // 004AA576 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 004AA578 mov [esp+0x28], esp
    W32(c.eax, c.ecx);  // 004AA57C mov [eax], ecx
    CallAt(c, 0x0011E570, 0x004AA583);  // 004AA57E call 0x0011E570
    CallAt(c, 0x004938C0, 0x004AA588);  // 004AA583 call 0x004938C0
    CallAt(c, 0x004A3900, 0x004AA58D);  // 004AA588 call 0x004A3900
    CallAt(c, 0x0049F720, 0x004AA592);  // 004AA58D call 0x0049F720
    c.esp = c.esp + 0x4u;  // 004AA592 add esp, 0x04
    c.eax = c.esp;  // 004AA595 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 004AA597 mov [esp+0x24], esp
    W8(c.eax, uint8_t(0x1u));  // 004AA59B mov byte ptr [eax], 0x01
    CallAt(c, 0x004753A0, 0x004AA5A3);  // 004AA59E call 0x004753A0
    LoadSS(c, 0, R32(0x83EB24u));  // 004AA5A3 movss xmm0, dword ptr [0x0083EB24]
    W32(c.esp + 0x24u, c.esp);  // 004AA5AB mov [esp+0x24], esp
    c.eax = c.esp;  // 004AA5AF mov eax, esp
    Push(c, c.ecx);  // 004AA5B1 push ecx
    c.ecx = c.esp;  // 004AA5B2 mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 004AA5B4 mov [esp+0x28], esp
    Push(c, 0x7FC694u);  // 004AA5B8 push 0x7FC694
    W32(c.eax, c.xmm[0].u[0]);  // 004AA5BD movss [eax], xmm0
    CallAt(c, 0x0011EB50, 0x004AA5C6);  // 004AA5C1 call 0x0011EB50
    CallAt(c, 0x0047D850, 0x004AA5CB);  // 004AA5C6 call 0x0047D850
    c.ecx = R32(c.esp + 0x2Cu);  // 004AA5CB mov ecx, [esp+0x2C]
    c.esp = c.esp + 0x8u;  // 004AA5CF add esp, 0x08
    c.edi = Pop(c);  // 004AA5D2 pop edi
    c.esi = Pop(c);  // 004AA5D3 pop esi
    c.ebp = Pop(c);  // 004AA5D4 pop ebp
    W32(c.fs_base, c.ecx);  // 004AA5D5 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004AA5DC pop ebx
    c.esp = c.esp + 0x20u;  // 004AA5DD add esp, 0x20
    return Ret(c);  // 004AA5E0 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00472D90) { decomp::BroLvl_oran_QueueNotify_Wait_trigger_door_teleport(ctx); }
DECOMP_FUNC(0048ED30) { decomp::BroLvl_oran_Hangar3Squad(ctx); }
DECOMP_FUNC(0048F680) { decomp::BroLvl_oran_EndOn_FD2768EA_IsSet_ORAN_targetname(ctx); }
DECOMP_FUNC(004A50B0) { decomp::BroLvl_oran_Event5ControlTower(ctx); }
DECOMP_FUNC(004A7180) { decomp::BroLvl_oran_CheckpointHangars(ctx); }
DECOMP_FUNC(004A9E20) { decomp::BroLvl_oran_Event3Start(ctx); }
