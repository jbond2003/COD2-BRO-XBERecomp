// script / EILEDORF mission section, agent 2 round 35: eiledorf level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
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

// BroLvl_eiledorf_PlaySoundWithNotify_WaitTill_EIL_ADDL09_SMI_SargeIseet (0073F630): calls the script interface's GScr_PlaySoundWithNotify ("EIL_ADDL09_SMI_SargeIseet"), Scr_WaitTill, the script interface's GScr_PlaySoundWithNotify ("EIL_ADD10_SMI_Ifweshutit"); in an SEH frame, its script strings released
void BroLvl_eiledorf_PlaySoundWithNotify_WaitTill_EIL_ADDL09_SMI_SargeIseet(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0073F630 push 0xFFFFFFFF
    Push(c, 0x3656E0u);  // 0073F632 push 0x3656E0
    c.eax = R32(c.fs_base);  // 0073F637 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0073F63D push eax
    W32(c.fs_base, c.esp);  // 0073F63E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 0073F645 sub esp, 0x08
    Push(c, 0x81E2D4u);  // 0073F648 push 0x81E2D4
    c.ecx = c.esp + 0x4u;  // 0073F64D lea ecx, [esp+0x04]
    CallAt(c, 0x0011EB50, 0x0073F656);  // 0073F651 call 0x0011EB50
    c.eax = R32(0x922030u);  // 0073F656 mov eax, [0x00922030]
    c.eax = R32(c.eax + 0x908u);  // 0073F65B mov eax, [eax+0x908]
    Push(c, 0x0u);  // 0073F661 push 0x00
    Push(c, 0xF7458E42u);  // 0073F663 push 0xF7458E42
    c.ecx = c.esp + 0x8u;  // 0073F668 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0073F66C push ecx
    Push(c, c.eax);  // 0073F66D push eax
    W32(c.esp + 0x20u, 0x0u);  // 0073F66E mov dword ptr [esp+0x20], 0x00
    CallAt(c, R32(0x92220Cu), 0x0073F67C);  // 0073F676 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0073F67C add esp, 0x10
    c.ecx = c.esp;  // 0073F67F lea ecx, [esp]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 0073F682 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0073F68F);  // 0073F68A call 0x0011D640
    c.edx = R32(0x922030u);  // 0073F68F mov edx, [0x00922030]
    c.eax = 0xF7458E42u;  // 0073F695 mov eax, 0xF7458E42
    Push(c, c.eax);  // 0073F69A push eax
    Push(c, c.ecx);  // 0073F69B push ecx
    c.ecx = R32(c.edx + 0x908u);  // 0073F69C mov ecx, [edx+0x908]
    c.eax = c.esp;  // 0073F6A2 mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 0073F6A4 mov [esp+0x08], esp
    W32(c.eax, c.ecx);  // 0073F6A8 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0073F6AF);  // 0073F6AA call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0073F6AF add esp, 0x08
    Push(c, 0x81E2B8u);  // 0073F6B2 push 0x81E2B8
    c.ecx = c.esp + 0x8u;  // 0073F6B7 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x0073F6C0);  // 0073F6BB call 0x0011EB50
    c.edx = R32(0x922030u);  // 0073F6C0 mov edx, [0x00922030]
    c.eax = R32(c.edx + 0x908u);  // 0073F6C6 mov eax, [edx+0x908]
    Push(c, 0x0u);  // 0073F6CC push 0x00
    Push(c, 0x0u);  // 0073F6CE push 0x00
    c.ecx = c.esp + 0xCu;  // 0073F6D0 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0073F6D4 push ecx
    Push(c, c.eax);  // 0073F6D5 push eax
    W32(c.esp + 0x20u, 0x1u);  // 0073F6D6 mov dword ptr [esp+0x20], 0x01
    CallAt(c, R32(0x92220Cu), 0x0073F6E4);  // 0073F6DE call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0073F6E4 add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 0073F6E7 lea ecx, [esp+0x04]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 0073F6EB mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0073F6F8);  // 0073F6F3 call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 0073F6F8 mov ecx, [esp+0x08]
    W32(c.fs_base, c.ecx);  // 0073F6FC mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 0073F703 add esp, 0x14
    return Ret(c);  // 0073F706 ret
}

// BroLvl_eiledorf_GetEntArray_WaitTill_exit_comm_bunker (007438B0): calls the script interface's GScr_GetEntArray ("exit_comm_bunker"), Scr_WaitTill, the script interface's GScr_GetEntArray ("comm_bunker_door"), the script interface's Ent_RotateYaw; in an SEH frame, its script strings released
void BroLvl_eiledorf_GetEntArray_WaitTill_exit_comm_bunker(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 007438B0 push 0xFFFFFFFF
    Push(c, 0x365CEEu);  // 007438B2 push 0x365CEE
    c.eax = R32(c.fs_base);  // 007438B7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 007438BD push eax
    W32(c.fs_base, c.esp);  // 007438BE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 007438C5 sub esp, 0x08
    Push(c, c.esi);  // 007438C8 push esi
    Push(c, 0x81E82Cu);  // 007438C9 push 0x81E82C
    c.ecx = c.esp + 0x8u;  // 007438CE lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x007438D7);  // 007438D2 call 0x0011EB50
    Push(c, 0x1u);  // 007438D7 push 0x01
    Push(c, 0x0u);  // 007438D9 push 0x00
    Push(c, 0x0u);  // 007438DB push 0x00
    c.eax = c.esp + 0x10u;  // 007438DD lea eax, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 007438E1 push 0xD786B4C
    Push(c, c.eax);  // 007438E6 push eax
    W32(c.esp + 0x28u, 0x0u);  // 007438E7 mov dword ptr [esp+0x28], 0x00
    CallAt(c, R32(0x9221C4u), 0x007438F5);  // 007438EF call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 007438F5 add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 007438F8 lea ecx, [esp+0x04]
    c.esi = c.eax;  // 007438FC mov esi, eax
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 007438FE mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0074390B);  // 00743906 call 0x0011D640
    Push(c, c.esi);  // 0074390B push esi
    CallAt(c, R32(0x922214u), 0x00743912);  // 0074390C call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00743912 add esp, 0x04
    if (c.eax != 0) {  // 00743917 jz 0x00743930
        c.eax = 0xE2A210CFu;  // 00743919 mov eax, 0xE2A210CF
        Push(c, c.eax);  // 0074391E push eax
        Push(c, c.ecx);  // 0074391F push ecx
        c.eax = c.esp;  // 00743920 mov eax, esp
        W32(c.esp + 0xCu, c.esp);  // 00743922 mov [esp+0x0C], esp
        W32(c.eax, c.esi);  // 00743926 mov [eax], esi
        CallAt(c, 0x0011E570, 0x0074392D);  // 00743928 call 0x0011E570
        c.esp = c.esp + 0x8u;  // 0074392D add esp, 0x08
    }
    Push(c, 0x81EAF4u);  // 00743930 push 0x81EAF4
    c.ecx = c.esp + 0xCu;  // 00743935 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0074393E);  // 00743939 call 0x0011EB50
    Push(c, 0x0u);  // 0074393E push 0x00
    Push(c, 0x0u);  // 00743940 push 0x00
    Push(c, 0x0u);  // 00743942 push 0x00
    c.ecx = c.esp + 0x14u;  // 00743944 lea ecx, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 00743948 push 0xD786B4C
    Push(c, c.ecx);  // 0074394D push ecx
    W32(c.esp + 0x28u, 0x1u);  // 0074394E mov dword ptr [esp+0x28], 0x01
    CallAt(c, R32(0x9221C4u), 0x0074395C);  // 00743956 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0074395C add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 0074395F lea ecx, [esp+0x08]
    c.esi = c.eax;  // 00743963 mov esi, eax
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 00743965 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00743972);  // 0074396D call 0x0011D640
    Push(c, 0x0u);  // 00743972 push 0x00
    Push(c, 0x0u);  // 00743974 push 0x00
    Push(c, 0x3D4CCCCDu);  // 00743976 push 0x3D4CCCCD
    Push(c, 0xC2B40000u);  // 0074397B push 0xC2B40000
    Push(c, c.esi);  // 00743980 push esi
    CallAt(c, R32(0x9227B0u), 0x00743987);  // 00743981 call [0x009227B0]
    c.ecx = R32(c.esp + 0x20u);  // 00743987 mov ecx, [esp+0x20]
    c.esp = c.esp + 0x14u;  // 0074398B add esp, 0x14
    W32(c.fs_base, c.ecx);  // 0074398E mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00743995 pop esi
    c.esp = c.esp + 0x14u;  // 00743996 add esp, 0x14
    return Ret(c);  // 00743999 ret
}

// BroLvl_eiledorf_Ent_RotateYaw_PlaySound_Door_Kick_Metal (00745480): calls the script interface's Ent_RotateYaw, the script interface's GScr_PlaySound ("Door_Kick_Metal"), ScrWait_NotifyName ("rotatedone"), the script interface's GScr_ConnectPaths; in an SEH frame, its script strings released
void BroLvl_eiledorf_Ent_RotateYaw_PlaySound_Door_Kick_Metal(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00745480 push 0xFFFFFFFF
    Push(c, 0x365F52u);  // 00745482 push 0x365F52
    c.eax = R32(c.fs_base);  // 00745487 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0074548D push eax
    W32(c.fs_base, c.esp);  // 0074548E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00745495 sub esp, 0x08
    LoadSS(c, 0, R32(0x81EBD8u));  // 00745498 movss xmm0, dword ptr [0x0081EBD8]
    Push(c, c.esi);  // 007454A0 push esi
    c.esi = R32(c.esp + 0x1Cu);  // 007454A1 mov esi, [esp+0x1C]
    Push(c, c.esi);  // 007454A5 push esi
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 007454A6 movss [esp+0x0C], xmm0
    CallAt(c, R32(0x922214u), 0x007454B2);  // 007454AC call [0x00922214]
    c.esp = c.esp + 0x4u;  // 007454B2 add esp, 0x04
    if (c.eax != 0) {  // 007454B7 jz 0x00745548
        x87_push(c, double(F(c.esp + 0x20u)));  // 007454BD fld [esp+0x20]
        c.eax = R32(c.esp + 0x8u);  // 007454C1 mov eax, [esp+0x08]
        c.edx = R32(c.esp + 0x20u);  // 007454C5 mov edx, [esp+0x20]
        { ST(c, 0) = std::fabs(ST(c, 0)); }  // 007454C9 fabs
        W32(c.esp + 0x8u, c.eax);  // 007454CB mov [esp+0x08], eax
        x87_push(c, double(F(c.esp + 0x8u)));  // 007454CF fld [esp+0x08]
        { double s = ST(c, 1); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s)); }  // 007454D3 fmul st0, st1
        Push(c, 0x0u);  // 007454D5 push 0x00
        Push(c, 0x0u);  // 007454D7 push 0x00
        FstpF(c, c.esp + 0x10u);  // 007454D9 fstp [esp+0x10]
        c.ecx = R32(c.esp + 0x10u);  // 007454DD mov ecx, [esp+0x10]
        Push(c, c.ecx);  // 007454E1 push ecx
        { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 007454E2 fstp st0
        Push(c, c.edx);  // 007454E4 push edx
        Push(c, c.esi);  // 007454E5 push esi
        CallAt(c, R32(0x9227B0u), 0x007454EC);  // 007454E6 call [0x009227B0]
        c.esp = c.esp + 0x14u;  // 007454EC add esp, 0x14
        Push(c, 0x80B694u);  // 007454EF push 0x80B694
        c.ecx = c.esp + 0x8u;  // 007454F4 lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x007454FD);  // 007454F8 call 0x0011EB50
        Push(c, 0x0u);  // 007454FD push 0x00
        Push(c, 0x0u);  // 007454FF push 0x00
        Push(c, 0x0u);  // 00745501 push 0x00
        c.eax = c.esp + 0x10u;  // 00745503 lea eax, [esp+0x10]
        Push(c, c.eax);  // 00745507 push eax
        Push(c, c.esi);  // 00745508 push esi
        W32(c.esp + 0x28u, 0x0u);  // 00745509 mov dword ptr [esp+0x28], 0x00
        CallAt(c, R32(0x9221DCu), 0x00745517);  // 00745511 call [0x009221DC]
        c.esp = c.esp + 0x14u;  // 00745517 add esp, 0x14
        c.ecx = c.esp + 0x4u;  // 0074551A lea ecx, [esp+0x04]
        W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 0074551E mov dword ptr [esp+0x14], 0xFFFFFFFF
        CallAt(c, 0x0011D640, 0x0074552B);  // 00745526 call 0x0011D640
        Push(c, 0x83ABC8u);  // 0074552B push 0x83ABC8
        Push(c, c.ecx);  // 00745530 push ecx
        c.eax = c.esp;  // 00745531 mov eax, esp
        W32(c.esp + 0x10u, c.esp);  // 00745533 mov [esp+0x10], esp
        W32(c.eax, c.esi);  // 00745537 mov [eax], esi
        CallAt(c, 0x0011E750, 0x0074553E);  // 00745539 call 0x0011E750
        Push(c, c.esi);  // 0074553E push esi
        CallAt(c, R32(0x922574u), 0x00745545);  // 0074553F call [0x00922574]
        c.esp = c.esp + 0xCu;  // 00745545 add esp, 0x0C
    }
    c.ecx = R32(c.esp + 0xCu);  // 00745548 mov ecx, [esp+0x0C]
    W32(c.fs_base, c.ecx);  // 0074554C mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00745553 pop esi
    c.esp = c.esp + 0x14u;  // 00745554 add esp, 0x14
    return Ret(c);  // 00745557 ret
}

// BroLvl_eiledorf_NotifyFFFFFFFF (0074A330): calls the script interface's Scr_QueueNotify, Scr_Wait, BroLvl_eilendorf_NebelIncoming (notify hashes 0xFFFFFFFF, 0x799F38C6, 0x3DCCCCCD); in an SEH frame, its script strings released
void BroLvl_eiledorf_NotifyFFFFFFFF(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0074A330 push 0xFFFFFFFF
    Push(c, 0x3664F4u);  // 0074A332 push 0x3664F4
    c.eax = R32(c.fs_base);  // 0074A337 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0074A33D push eax
    W32(c.fs_base, c.esp);  // 0074A33E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0074A345 push ecx
    Push(c, c.esi);  // 0074A346 push esi
    c.eax = R32(0x922030u);  // 0074A347 mov eax, [0x00922030]
    c.esi = 0u;  // 0074A34C xor esi, esi
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x10u, c.esi);  // 0074A350 mov [esp+0x10], esi
    if (ua != ub) {  // 0074A354 jz 0x0074A35B
        c.eax = c.eax + 0x4u;  // 0074A356 add eax, 0x04
        goto loc_0074A35D;  // 0074A359 jmp 0x0074A35D
    }
    c.eax = 0u;  // 0074A35B xor eax, eax
loc_0074A35D:
    c.eax = R32(c.eax);  // 0074A35D mov eax, [eax]
    Push(c, 0x799F38C6u);  // 0074A35F push 0x799F38C6
    Push(c, c.eax);  // 0074A364 push eax
    CallAt(c, R32(0x9221A4u), 0x0074A36B);  // 0074A365 call [0x009221A4]
    c.eax = R32(0x922030u);  // 0074A36B mov eax, [0x00922030]
    c.xmm[0] = X86Xmm{};  // 0074A370 xorps xmm0, xmm0
    Push(c, 0x3DCCCCCDu);  // 0074A373 push 0x3DCCCCCD
    W32(c.eax + 0x950u, c.xmm[0].u[0]);  // 0074A378 movss [eax+0x950], xmm0
    CallAt(c, 0x0011E4F0, 0x0074A385);  // 0074A380 call 0x0011E4F0
    c.eax = R32(0x922030u);  // 0074A385 mov eax, [0x00922030]
    c.esp = c.esp + 0xCu;  // 0074A38A add esp, 0x0C
    if (c.eax != c.esi) {  // 0074A38F jz 0x0074A394
        c.esi = c.eax + 0x4u;  // 0074A391 lea esi, [eax+0x04]
    }
    Push(c, c.ecx);  // 0074A394 push ecx
    c.edx = c.esp + 0x20u;  // 0074A395 lea edx, [esp+0x20]
    c.ecx = c.esp;  // 0074A399 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 0074A39B mov [esp+0x08], esp
    Push(c, c.edx);  // 0074A39F push edx
    CallAt(c, 0x0011D5E0, 0x0074A3A5);  // 0074A3A0 call 0x0011D5E0
    Push(c, c.ecx);  // 0074A3A5 push ecx
    c.ecx = R32(c.esi);  // 0074A3A6 mov ecx, [esi]
    c.eax = c.esp;  // 0074A3A8 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 0074A3AA mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 0074A3AE mov [eax], ecx
    CallAt(c, 0x00749F10, 0x0074A3B5);  // 0074A3B0 call 0x00749F10
    c.esp = c.esp + 0x8u;  // 0074A3B5 add esp, 0x08
    c.ecx = c.esp + 0x1Cu;  // 0074A3B8 lea ecx, [esp+0x1C]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 0074A3BC mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0074A3C9);  // 0074A3C4 call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 0074A3C9 mov ecx, [esp+0x08]
    W32(c.fs_base, c.ecx);  // 0074A3CD mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0074A3D4 pop esi
    c.esp = c.esp + 0x10u;  // 0074A3D5 add esp, 0x10
    return Ret(c);  // 0074A3D8 ret
}

// BroLvl_eiledorf_TriggerOn_mid_comm_bunker (0074C7D0): calls 0x7498F0 ("mid_comm_bunker", "comm_germans1"), BroScr_TriggerOn; in an SEH frame, its script strings released
void BroLvl_eiledorf_TriggerOn_mid_comm_bunker(X86Context& c) {
    c.eax = R32(c.fs_base);  // 0074C7D0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0074C7D6 push 0xFFFFFFFF
    Push(c, 0x366782u);  // 0074C7D8 push 0x366782
    Push(c, c.eax);  // 0074C7DD push eax
    W32(c.fs_base, c.esp);  // 0074C7DE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 0074C7E5 sub esp, 0x08
    Push(c, c.esi);  // 0074C7E8 push esi
    Push(c, c.edi);  // 0074C7E9 push edi
    c.edi = R32(c.esp + 0x20u);  // 0074C7EA mov edi, [esp+0x20]
    Push(c, c.edi);  // 0074C7EE push edi
    CallAt(c, R32(0x922214u), 0x0074C7F5);  // 0074C7EF call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0074C7F5 add esp, 0x04
    if (c.eax == 0) goto loc_0074C86E;  // 0074C7FA jz 0x0074C86E
    c.eax = R32(0x922030u);  // 0074C7FC mov eax, [0x00922030]
    if (c.eax != 0) {  // 0074C803 jz 0x0074C80A
        c.esi = c.eax + 0x4u;  // 0074C805 lea esi, [eax+0x04]
        goto loc_0074C80C;  // 0074C808 jmp 0x0074C80C
    }
    c.esi = 0u;  // 0074C80A xor esi, esi
loc_0074C80C:
    Push(c, c.ecx);  // 0074C80C push ecx
    c.ecx = c.esp;  // 0074C80D mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 0074C80F mov [esp+0x0C], esp
    Push(c, 0x81E840u);  // 0074C813 push 0x81E840
    CallAt(c, 0x0011EB50, 0x0074C81D);  // 0074C818 call 0x0011EB50
    Push(c, c.ecx);  // 0074C81D push ecx
    W32(c.esp + 0x14u, c.esp);  // 0074C81E mov [esp+0x14], esp
    c.eax = c.esp;  // 0074C822 mov eax, esp
    Push(c, c.ecx);  // 0074C824 push ecx
    c.ecx = c.esp;  // 0074C825 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 0074C827 mov [esp+0x18], esp
    Push(c, 0x81F1F4u);  // 0074C82B push 0x81F1F4
    W32(c.esp + 0x28u, 0x0u);  // 0074C830 mov dword ptr [esp+0x28], 0x00
    W32(c.eax, 0x2u);  // 0074C838 mov dword ptr [eax], 0x02
    CallAt(c, 0x0011EB50, 0x0074C843);  // 0074C83E call 0x0011EB50
    Push(c, c.ecx);  // 0074C843 push ecx
    c.ecx = R32(c.esi);  // 0074C844 mov ecx, [esi]
    c.eax = c.esp;  // 0074C846 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0074C848 mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 0074C84C mov [eax], ecx
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 0074C84E mov dword ptr [esp+0x28], 0xFFFFFFFF
    CallAt(c, 0x007498F0, 0x0074C85B);  // 0074C856 call 0x007498F0
    c.esp = c.esp + 0xCu;  // 0074C85B add esp, 0x0C
    c.eax = c.esp;  // 0074C85E mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 0074C860 mov [esp+0x10], esp
    W32(c.eax, c.edi);  // 0074C864 mov [eax], edi
    CallAt(c, 0x0019B940, 0x0074C86B);  // 0074C866 call 0x0019B940
    c.esp = c.esp + 0x4u;  // 0074C86B add esp, 0x04
loc_0074C86E:
    c.ecx = R32(c.esp + 0x10u);  // 0074C86E mov ecx, [esp+0x10]
    c.edi = Pop(c);  // 0074C872 pop edi
    W32(c.fs_base, c.ecx);  // 0074C873 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0074C87A pop esi
    c.esp = c.esp + 0x14u;  // 0074C87B add esp, 0x14
    return Ret(c);  // 0074C87E ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0073F630) { decomp::BroLvl_eiledorf_PlaySoundWithNotify_WaitTill_EIL_ADDL09_SMI_SargeIseet(ctx); }
DECOMP_FUNC(007438B0) { decomp::BroLvl_eiledorf_GetEntArray_WaitTill_exit_comm_bunker(ctx); }
DECOMP_FUNC(00745480) { decomp::BroLvl_eiledorf_Ent_RotateYaw_PlaySound_Door_Kick_Metal(ctx); }
DECOMP_FUNC(0074A330) { decomp::BroLvl_eiledorf_NotifyFFFFFFFF(ctx); }
DECOMP_FUNC(0074C7D0) { decomp::BroLvl_eiledorf_TriggerOn_mid_comm_bunker(ctx); }
