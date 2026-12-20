// script / EILEDORF mission section, agent 2 round 33: eiledorf level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
// and have no twin decompiled before (one per shape; the identical copies are generated from these in the same round),
// drafted by tools/decomp/draft.py and reviewed line by line against the game's listing (each line keeps the
// instruction it comes from): the same registers, pushes, SEH frames and return addresses as the game. The script
// interface's slots (0x922xxx) are named by the engine function the running game holds in each.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// BroLvl_eiledorf_WaitOnObject_GetEntArray_t_start_bridge_shermans (007401F0): calls Scr_WaitOnObject, the script interface's GScr_GetEntArray ("t_start_bridge_shermans"), the script interface's GScr_Delete; in an SEH frame, its script strings released
void BroLvl_eiledorf_WaitOnObject_GetEntArray_t_start_bridge_shermans(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 007401F0 push 0xFFFFFFFF
    Push(c, 0x3657F0u);  // 007401F2 push 0x3657F0
    c.eax = R32(c.fs_base);  // 007401F7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 007401FD push eax
    W32(c.fs_base, c.esp);  // 007401FE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00740205 push ecx
    c.eax = R32(0x922030u);  // 00740206 mov eax, [0x00922030]
    c.ecx = R32(c.eax + 0x880u);  // 0074020B mov ecx, [eax+0x880]
    Push(c, c.ecx);  // 00740211 push ecx
    CallAt(c, 0x0011E780, 0x00740217);  // 00740212 call 0x0011E780
    c.esp = c.esp + 0x4u;  // 00740217 add esp, 0x04
    Push(c, 0x81E568u);  // 0074021A push 0x81E568
    c.ecx = c.esp + 0x4u;  // 0074021F lea ecx, [esp+0x04]
    CallAt(c, 0x0011EB50, 0x00740228);  // 00740223 call 0x0011EB50
    Push(c, 0x0u);  // 00740228 push 0x00
    Push(c, 0x0u);  // 0074022A push 0x00
    Push(c, 0x0u);  // 0074022C push 0x00
    c.edx = c.esp + 0xCu;  // 0074022E lea edx, [esp+0x0C]
    Push(c, 0xD786B4Cu);  // 00740232 push 0xD786B4C
    Push(c, c.edx);  // 00740237 push edx
    W32(c.esp + 0x20u, 0x0u);  // 00740238 mov dword ptr [esp+0x20], 0x00
    CallAt(c, R32(0x9221C4u), 0x00740246);  // 00740240 call [0x009221C4]
    Push(c, c.eax);  // 00740246 push eax
    CallAt(c, R32(0x922540u), 0x0074024D);  // 00740247 call [0x00922540]
    c.esp = c.esp + 0x18u;  // 0074024D add esp, 0x18
    c.ecx = c.esp;  // 00740250 lea ecx, [esp]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 00740253 mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00740260);  // 0074025B call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 00740260 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 00740264 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0074026B add esp, 0x10
    return Ret(c);  // 0074026E ret
}

// BroLvl_eiledorf_SetFlaggedAnimKnobAll_WaitTillArgs (007425A6): calls the script interface's GScr_SetFlaggedAnimKnobAll, Scr_WaitTillArgs
void BroLvl_eiledorf_SetFlaggedAnimKnobAll_WaitTillArgs(X86Context& c) {
    c.esp = c.esp;  // 007425A6 lea esp, [esp]
    c.ecx = c.ecx;  // 007425AD lea ecx, [ecx]
loc_007425B0:
    c.ecx = R32(0x8CC38Cu);  // 007425B0 mov ecx, [0x008CC38C]
    Push(c, 0x1u);  // 007425B6 push 0x01
    Push(c, 0x3F800000u);  // 007425B8 push 0x3F800000
    Push(c, 0x3E4CCCCDu);  // 007425BD push 0x3E4CCCCD
    Push(c, 0x3F800000u);  // 007425C2 push 0x3F800000
    Push(c, c.ecx);  // 007425C7 push ecx
    Push(c, c.ebx);  // 007425C8 push ebx
    Push(c, 0x4FCDC42Eu);  // 007425C9 push 0x4FCDC42E
    Push(c, c.esi);  // 007425CE push esi
    CallAt(c, R32(0x9225E4u), 0x007425D5);  // 007425CF call [0x009225E4]
    c.esp = c.esp + 0x1Cu;  // 007425D5 add esp, 0x1C
    c.eax = c.esp;  // 007425D8 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 007425DA mov [esp+0x14], esp
    Push(c, c.ecx);  // 007425DE push ecx
    W32(c.eax, 0x0u);  // 007425DF mov dword ptr [eax], 0x00
    c.eax = c.esp;  // 007425E5 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 007425E7 mov [esp+0x18], esp
    Push(c, c.edi);  // 007425EB push edi
    Push(c, c.ebp);  // 007425EC push ebp
    Push(c, c.ecx);  // 007425ED push ecx
    W32(c.eax, 0x0u);  // 007425EE mov dword ptr [eax], 0x00
    c.eax = c.esp;  // 007425F4 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 007425F6 mov [esp+0x24], esp
    W32(c.eax, c.esi);  // 007425FA mov [eax], esi
    CallAt(c, 0x0011E650, 0x00742601);  // 007425FC call 0x0011E650
    c.esp = c.esp + 0x14u;  // 00742601 add esp, 0x14
    goto loc_007425B0;  // 00742604 jmp 0x007425B0
}

// BroLvl_eiledorf_Wait_QueueNotify_742970 (00742970): calls Scr_Wait, the script interface's Scr_QueueNotify (2 times) (notify hashes 0x41F00000, 0xB47B1A32) (the same code as BroLvl_prologue_Wait_QueueNotify, 0x0041E700, of PROLOGUE)
void BroLvl_eiledorf_Wait_QueueNotify_742970(X86Context& c) {
    Push(c, 0x41F00000u);  // 00742970 push 0x41F00000
    CallAt(c, 0x0011E4F0, 0x0074297A);  // 00742975 call 0x0011E4F0
    c.eax = R32(0x922030u);  // 0074297A mov eax, [0x00922030]
    c.esp = c.esp + 0x4u;  // 0074297F add esp, 0x04
    if (c.eax != 0) {  // 00742984 jz 0x0074299B
        c.eax = c.eax + 0x4u;  // 00742986 add eax, 0x04
        c.eax = R32(c.eax);  // 00742989 mov eax, [eax]
        Push(c, 0xB47B1A32u);  // 0074298B push 0xB47B1A32
        Push(c, c.eax);  // 00742990 push eax
        CallAt(c, R32(0x9221A4u), 0x00742997);  // 00742991 call [0x009221A4]
        c.esp = c.esp + 0x8u;  // 00742997 add esp, 0x08
        return Ret(c);  // 0074299A ret
    }
    c.eax = 0u;  // 0074299B xor eax, eax
    c.eax = R32(c.eax);  // 0074299D mov eax, [eax]
    Push(c, 0xB47B1A32u);  // 0074299F push 0xB47B1A32
    Push(c, c.eax);  // 007429A4 push eax
    CallAt(c, R32(0x9221A4u), 0x007429AB);  // 007429A5 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 007429AB add esp, 0x08
    return Ret(c);  // 007429AE ret
}

// BroLvl_eiledorf_Wait_QueueNotify_7429B0 (007429B0): calls Scr_Wait, the script interface's Scr_QueueNotify (2 times) (notify hashes 0x41F00000, 0x6AC4AFB5) (the same code as BroLvl_prologue_Wait_QueueNotify, 0x0041E700, of PROLOGUE)
void BroLvl_eiledorf_Wait_QueueNotify_7429B0(X86Context& c) {
    Push(c, 0x41F00000u);  // 007429B0 push 0x41F00000
    CallAt(c, 0x0011E4F0, 0x007429BA);  // 007429B5 call 0x0011E4F0
    c.eax = R32(0x922030u);  // 007429BA mov eax, [0x00922030]
    c.esp = c.esp + 0x4u;  // 007429BF add esp, 0x04
    if (c.eax != 0) {  // 007429C4 jz 0x007429DB
        c.eax = c.eax + 0x4u;  // 007429C6 add eax, 0x04
        c.eax = R32(c.eax);  // 007429C9 mov eax, [eax]
        Push(c, 0x6AC4AFB5u);  // 007429CB push 0x6AC4AFB5
        Push(c, c.eax);  // 007429D0 push eax
        CallAt(c, R32(0x9221A4u), 0x007429D7);  // 007429D1 call [0x009221A4]
        c.esp = c.esp + 0x8u;  // 007429D7 add esp, 0x08
        return Ret(c);  // 007429DA ret
    }
    c.eax = 0u;  // 007429DB xor eax, eax
    c.eax = R32(c.eax);  // 007429DD mov eax, [eax]
    Push(c, 0x6AC4AFB5u);  // 007429DF push 0x6AC4AFB5
    Push(c, c.eax);  // 007429E4 push eax
    CallAt(c, R32(0x9221A4u), 0x007429EB);  // 007429E5 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 007429EB add esp, 0x08
    return Ret(c);  // 007429EE ret
}

// BroLvl_eiledorf_EndOn_Wait (00745560): calls the script interface's Scr_EndOn, Scr_Wait, 0x745480
void BroLvl_eiledorf_EndOn_Wait(X86Context& c) {
    c.eax = R32(0x922030u);  // 00745560 mov eax, [0x00922030]
    if (c.eax != 0) {  // 00745567 jz 0x0074556E
        c.eax = c.eax + 0x4u;  // 00745569 add eax, 0x04
        goto loc_00745570;  // 0074556C jmp 0x00745570
    }
    c.eax = 0u;  // 0074556E xor eax, eax
loc_00745570:
    c.eax = R32(c.eax);  // 00745570 mov eax, [eax]
    Push(c, 0xA2DE892Du);  // 00745572 push 0xA2DE892D
    Push(c, c.eax);  // 00745577 push eax
    CallAt(c, R32(0x922188u), 0x0074557E);  // 00745578 call [0x00922188]
    c.eax = R32(c.esp + 0x14u);  // 0074557E mov eax, [esp+0x14]
    Push(c, c.eax);  // 00745582 push eax
    CallAt(c, 0x0011E4F0, 0x00745588);  // 00745583 call 0x0011E4F0
    c.ecx = R32(c.esp + 0x14u);  // 00745588 mov ecx, [esp+0x14]
    c.edx = R32(c.esp + 0x10u);  // 0074558C mov edx, [esp+0x10]
    c.esp = c.esp + 0xCu;  // 00745590 add esp, 0x0C
    Push(c, c.ecx);  // 00745593 push ecx
    Push(c, c.ecx);  // 00745594 push ecx
    c.eax = c.esp;  // 00745595 mov eax, esp
    W32(c.eax, c.edx);  // 00745597 mov [eax], edx
    CallAt(c, 0x00745480, 0x0074559E);  // 00745599 call 0x00745480
    c.esp = c.esp + 0x8u;  // 0074559E add esp, 0x08
    return Ret(c);  // 007455A1 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(007401F0) { decomp::BroLvl_eiledorf_WaitOnObject_GetEntArray_t_start_bridge_shermans(ctx); }
DECOMP_FUNC(007425A6) { decomp::BroLvl_eiledorf_SetFlaggedAnimKnobAll_WaitTillArgs(ctx); }
DECOMP_FUNC(00742970) { decomp::BroLvl_eiledorf_Wait_QueueNotify_742970(ctx); }
DECOMP_FUNC(007429B0) { decomp::BroLvl_eiledorf_Wait_QueueNotify_7429B0(ctx); }
DECOMP_FUNC(00745560) { decomp::BroLvl_eiledorf_EndOn_Wait(ctx); }
