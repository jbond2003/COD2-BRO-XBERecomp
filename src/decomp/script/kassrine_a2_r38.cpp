// script / KASSRINE mission section, agent 2 round 38: kassrine level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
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

// BroLvl_kassrine_GetNode_Wait_targetname (005357F0): calls the script interface's GScr_GetNode ("targetname", "ev05_get_on_mg_node0"), Scr_Wait, BroLvl_kasserine_GoToNodeUntilNear_WaitLoop_531B70, ScrCall_ScrPathNode_GetTarget, the script interface's GScr_GetEntArray, the script interface's Scr_ActorUseTurret; sets to 1 the byte +0x38 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_kassrine_GetNode_Wait_targetname(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 005357F0 push 0xFFFFFFFF
    Push(c, 0x349AF2u);  // 005357F2 push 0x349AF2
    c.eax = R32(c.fs_base);  // 005357F7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005357FD push eax
    W32(c.fs_base, c.esp);  // 005357FE mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 00535805 sub esp, 0x0C
    Push(c, c.esi);  // 00535808 push esi
    Push(c, c.edi);  // 00535809 push edi
    Push(c, 0x82DDA8u);  // 0053580A push 0x82DDA8
    c.ecx = c.esp + 0xCu;  // 0053580F lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00535818);  // 00535813 call 0x0011EB50
    c.eax = R32(c.esp + 0x28u);  // 00535818 mov eax, [esp+0x28]
    Push(c, c.eax);  // 0053581C push eax
    c.ecx = c.esp + 0x14u;  // 0053581D lea ecx, [esp+0x14]
    Push(c, 0x80286Cu);  // 00535821 push 0x80286C
    Push(c, c.ecx);  // 00535826 push ecx
    W32(c.esp + 0x28u, 0x0u);  // 00535827 mov dword ptr [esp+0x28], 0x00
    CallAt(c, 0x0011A7D0, 0x00535834);  // 0053582F call 0x0011A7D0
    Push(c, 0x0u);  // 00535834 push 0x00
    Push(c, 0x0u);  // 00535836 push 0x00
    c.edx = c.esp + 0x1Cu;  // 00535838 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0053583C push edx
    Push(c, c.eax);  // 0053583D push eax
    W8(c.esp + 0x38u, uint8_t(0x1u));  // 0053583E mov byte ptr [esp+0x38], 0x01
    CallAt(c, R32(0x9221CCu), 0x00535849);  // 00535843 call [0x009221CC]
    c.edi = c.eax;  // 00535849 mov edi, eax
    c.esp = c.esp + 0x1Cu;  // 0053584B add esp, 0x1C
    ua = c.edi; ub = 0xFFFFFFFFu;
    W32(c.esp + 0xCu, c.edi);  // 00535851 mov [esp+0x0C], edi
    if (ua == ub) {  // 00535855 jnz 0x0053585D
        c.edi = 0u;  // 00535857 xor edi, edi
        W32(c.esp + 0xCu, c.edi);  // 00535859 mov [esp+0x0C], edi
    }
    c.ecx = c.esp + 0x10u;  // 0053585D lea ecx, [esp+0x10]
    W8(c.esp + 0x1Cu, uint8_t(0x0u));  // 00535861 mov byte ptr [esp+0x1C], 0x00
    CallAt(c, 0x0011D640, 0x0053586B);  // 00535866 call 0x0011D640
    c.ecx = c.esp + 0x8u;  // 0053586B lea ecx, [esp+0x08]
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 0053586F mov dword ptr [esp+0x1C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0053587C);  // 00535877 call 0x0011D640
    c.eax = R32(0x921E04u);  // 0053587C mov eax, [0x00921E04]
    c.eax = R32(c.eax + 0x8F0u);  // 00535881 mov eax, [eax+0x8F0]
    c.xmm[0] = X86Xmm{};  // 00535887 xorps xmm0, xmm0
    c.ecx = 0u;  // 0053588A xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(0x2u)) ? 1u : 0u);  // 0053588F setl cl
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 00535892 movss [esp+0x08], xmm0
    c.eax = c.ecx;  // 00535898 mov eax, ecx
    if (c.eax == 0) goto loc_00535910;  // 0053589C jz 0x00535910
    c.edi = c.edi;  // 0053589E mov edi, edi
loc_005358A0:
    c.esi = R32(c.esp + 0x8u);  // 005358A0 mov esi, [esp+0x08]
    LoadSS(c, 0, R32(0x83F1F8u));  // 005358A4 movss xmm0, dword ptr [0x0083F1F8]
    W32(c.esp + 0x10u, c.esi);  // 005358AC mov [esp+0x10], esi
    if (c.xmm[0].f[0] > F(c.esp + 0x10u)) {  // 005358B5 jbe 0x005358BE
        c.eax = 0x1u;  // 005358B7 mov eax, 0x01
        goto loc_005358C0;  // 005358BC jmp 0x005358C0
    }
    c.eax = 0u;  // 005358BE xor eax, eax
loc_005358C0:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 005358C0 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 005358CB lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00535910;  // 005358CF jnp 0x00535910
    Push(c, 0x3E99999Au);  // 005358D1 push 0x3E99999A
    CallAt(c, 0x0011E4F0, 0x005358DB);  // 005358D6 call 0x0011E4F0
    c.edx = R32(0x921E04u);  // 005358DB mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x8F0u);  // 005358E1 mov eax, [edx+0x8F0]
    c.ecx = 0u;  // 005358E7 xor ecx, ecx
    c.esp = c.esp + 0x4u;  // 005358E9 add esp, 0x04
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(0x2u)) ? 1u : 0u);  // 005358EF setl cl
    W32(c.esp + 0x10u, c.esi);  // 005358F2 mov [esp+0x10], esi
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 005358F6 movss xmm0, dword ptr [esp+0x10]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x7C6490u));  // 005358FC addss xmm0, [0x007C6490]
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 00535904 movss [esp+0x08], xmm0
    c.eax = c.ecx;  // 0053590A mov eax, ecx
    if (c.eax != 0) goto loc_005358A0;  // 0053590E jnz 0x005358A0
loc_00535910:
    c.esi = R32(c.esp + 0x24u);  // 00535910 mov esi, [esp+0x24]
    Push(c, c.ecx);  // 00535914 push ecx
    c.eax = c.esp;  // 00535915 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 00535917 mov [esp+0x14], esp
    Push(c, c.edi);  // 0053591B push edi
    Push(c, c.ecx);  // 0053591C push ecx
    W32(c.eax, 0x400u);  // 0053591D mov dword ptr [eax], 0x400
    c.eax = c.esp;  // 00535923 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00535925 mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 00535929 mov [eax], esi
    CallAt(c, 0x00531B70, 0x00535930);  // 0053592B call 0x00531B70
    c.esp = c.esp + 0xCu;  // 00535930 add esp, 0x0C
    c.edx = c.esp + 0x24u;  // 00535933 lea edx, [esp+0x24]
    Push(c, c.edx);  // 00535937 push edx
    c.ecx = c.esp + 0x10u;  // 00535938 lea ecx, [esp+0x10]
    CallAt(c, 0x00119A80, 0x00535941);  // 0053593C call 0x00119A80
    Push(c, 0x0u);  // 00535941 push 0x00
    Push(c, 0x0u);  // 00535943 push 0x00
    Push(c, 0x0u);  // 00535945 push 0x00
    Push(c, 0xD786B4Cu);  // 00535947 push 0xD786B4C
    Push(c, c.eax);  // 0053594C push eax
    W32(c.esp + 0x30u, 0x2u);  // 0053594D mov dword ptr [esp+0x30], 0x02
    CallAt(c, R32(0x9221C4u), 0x0053595B);  // 00535955 call [0x009221C4]
    Push(c, c.eax);  // 0053595B push eax
    Push(c, c.esi);  // 0053595C push esi
    CallAt(c, R32(0x92272Cu), 0x00535963);  // 0053595D call [0x0092272C]
    c.esp = c.esp + 0x1Cu;  // 00535963 add esp, 0x1C
    c.ecx = c.esp + 0x24u;  // 00535966 lea ecx, [esp+0x24]
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 0053596A mov dword ptr [esp+0x1C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00535977);  // 00535972 call 0x0011D640
    c.ecx = R32(c.esp + 0x14u);  // 00535977 mov ecx, [esp+0x14]
    c.edi = Pop(c);  // 0053597B pop edi
    W32(c.fs_base, c.ecx);  // 0053597C mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00535983 pop esi
    c.esp = c.esp + 0x18u;  // 00535984 add esp, 0x18
    return Ret(c);  // 00535987 ret
}

// BroLvl_kassrine_GetEntArray_ForceSpawn_pvt_bloomfield (00538F90): calls the script interface's GScr_GetEntArray ("pvt_bloomfield"), the script interface's GScr_ForceSpawn, ScrWait_NotifyName ("finished spawning"), the script interface's GScr_GetEntArray ("pvt_denley_for_ev03"), the script interface's GScr_ForceSpawn, ScrWait_NotifyName ("finished spawning"), the script interface's Ent_Set29C (2 times), the script interface's ScrActor_SetInt_7b0, the script interface's ScrActor_SetInt_7b4, the script interface's ScrActor_SetInt_7b0, the script interface's ScrActor_SetInt_7b4, the script interface's ScrActor_SetInt_1308 (2 times), the script interface's Scr_QueueNotify (notify hashes 0xFFFFFFFF, 0x5BD86D7C); in an SEH frame, its script strings released
void BroLvl_kassrine_GetEntArray_ForceSpawn_pvt_bloomfield(X86Context& c) {
    c.eax = R32(c.fs_base);  // 00538F90 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00538F96 push 0xFFFFFFFF
    Push(c, 0x349D9Au);  // 00538F98 push 0x349D9A
    Push(c, c.eax);  // 00538F9D push eax
    c.eax = R32(0x921E04u);  // 00538F9E mov eax, [0x00921E04]
    W32(c.fs_base, c.esp);  // 00538FA3 mov fs:[0x00000000], esp
    c.ecx = R32(c.eax + 0x860u);  // 00538FAA mov ecx, [eax+0x860]
    c.esp = c.esp - 0x8u;  // 00538FB0 sub esp, 0x08
    Push(c, c.ecx);  // 00538FB3 push ecx
    CallAt(c, R32(0x922214u), 0x00538FBA);  // 00538FB4 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00538FBA add esp, 0x04
    if (c.eax == 0) {  // 00538FBF jnz 0x00539056
        Push(c, 0x802BD0u);  // 00538FC5 push 0x802BD0
        c.ecx = c.esp + 0x4u;  // 00538FCA lea ecx, [esp+0x04]
        CallAt(c, 0x0011EB50, 0x00538FD3);  // 00538FCE call 0x0011EB50
        Push(c, 0x0u);  // 00538FD3 push 0x00
        Push(c, 0x0u);  // 00538FD5 push 0x00
        Push(c, 0x0u);  // 00538FD7 push 0x00
        c.edx = c.esp + 0xCu;  // 00538FD9 lea edx, [esp+0x0C]
        Push(c, 0xD786B4Cu);  // 00538FDD push 0xD786B4C
        Push(c, c.edx);  // 00538FE2 push edx
        W32(c.esp + 0x24u, 0x0u);  // 00538FE3 mov dword ptr [esp+0x24], 0x00
        CallAt(c, R32(0x9221C4u), 0x00538FF1);  // 00538FEB call [0x009221C4]
        c.ecx = R32(0x921E04u);  // 00538FF1 mov ecx, [0x00921E04]
        W32(c.ecx + 0x860u, c.eax);  // 00538FF7 mov [ecx+0x860], eax
        c.esp = c.esp + 0x14u;  // 00538FFD add esp, 0x14
        c.ecx = c.esp;  // 00539000 lea ecx, [esp]
        W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 00539003 mov dword ptr [esp+0x10], 0xFFFFFFFF
        CallAt(c, 0x0011D640, 0x00539010);  // 0053900B call 0x0011D640
        c.edx = R32(0x921E04u);  // 00539010 mov edx, [0x00921E04]
        c.eax = R32(c.edx + 0x860u);  // 00539016 mov eax, [edx+0x860]
        Push(c, 0x0u);  // 0053901C push 0x00
        Push(c, c.eax);  // 0053901E push eax
        CallAt(c, R32(0x922520u), 0x00539025);  // 0053901F call [0x00922520]
        c.ecx = R32(0x921E04u);  // 00539025 mov ecx, [0x00921E04]
        c.esp = c.esp + 0x8u;  // 0053902B add esp, 0x08
        W32(c.ecx + 0x860u, c.eax);  // 0053902E mov [ecx+0x860], eax
        c.edx = R32(0x921E04u);  // 00539034 mov edx, [0x00921E04]
        Push(c, 0x7F6000u);  // 0053903A push 0x7F6000
        Push(c, c.ecx);  // 0053903F push ecx
        c.ecx = R32(c.edx + 0x860u);  // 00539040 mov ecx, [edx+0x860]
        c.eax = c.esp;  // 00539046 mov eax, esp
        W32(c.esp + 0x8u, c.esp);  // 00539048 mov [esp+0x08], esp
        W32(c.eax, c.ecx);  // 0053904C mov [eax], ecx
        CallAt(c, 0x0011E750, 0x00539053);  // 0053904E call 0x0011E750
        c.esp = c.esp + 0x8u;  // 00539053 add esp, 0x08
    }
    c.edx = R32(0x921E04u);  // 00539056 mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x934u);  // 0053905C mov eax, [edx+0x934]
    Push(c, c.eax);  // 00539062 push eax
    CallAt(c, R32(0x922214u), 0x00539069);  // 00539063 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00539069 add esp, 0x04
    if (c.eax == 0) {  // 0053906E jnz 0x00539105
        Push(c, 0x802BBCu);  // 00539074 push 0x802BBC
        c.ecx = c.esp + 0x8u;  // 00539079 lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x00539082);  // 0053907D call 0x0011EB50
        Push(c, 0x0u);  // 00539082 push 0x00
        Push(c, 0x0u);  // 00539084 push 0x00
        Push(c, 0x0u);  // 00539086 push 0x00
        c.ecx = c.esp + 0x10u;  // 00539088 lea ecx, [esp+0x10]
        Push(c, 0xD786B4Cu);  // 0053908C push 0xD786B4C
        Push(c, c.ecx);  // 00539091 push ecx
        W32(c.esp + 0x24u, 0x1u);  // 00539092 mov dword ptr [esp+0x24], 0x01
        CallAt(c, R32(0x9221C4u), 0x005390A0);  // 0053909A call [0x009221C4]
        c.edx = R32(0x921E04u);  // 005390A0 mov edx, [0x00921E04]
        c.esp = c.esp + 0x14u;  // 005390A6 add esp, 0x14
        c.ecx = c.esp + 0x4u;  // 005390A9 lea ecx, [esp+0x04]
        W32(c.edx + 0x934u, c.eax);  // 005390AD mov [edx+0x934], eax
        W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 005390B3 mov dword ptr [esp+0x10], 0xFFFFFFFF
        CallAt(c, 0x0011D640, 0x005390C0);  // 005390BB call 0x0011D640
        c.eax = R32(0x921E04u);  // 005390C0 mov eax, [0x00921E04]
        c.eax = R32(c.eax + 0x934u);  // 005390C5 mov eax, [eax+0x934]
        Push(c, 0x0u);  // 005390CB push 0x00
        Push(c, c.eax);  // 005390CD push eax
        CallAt(c, R32(0x922520u), 0x005390D4);  // 005390CE call [0x00922520]
        c.ecx = R32(0x921E04u);  // 005390D4 mov ecx, [0x00921E04]
        c.esp = c.esp + 0x8u;  // 005390DA add esp, 0x08
        W32(c.ecx + 0x934u, c.eax);  // 005390DD mov [ecx+0x934], eax
        c.edx = R32(0x921E04u);  // 005390E3 mov edx, [0x00921E04]
        Push(c, 0x7F6000u);  // 005390E9 push 0x7F6000
        Push(c, c.ecx);  // 005390EE push ecx
        c.ecx = R32(c.edx + 0x934u);  // 005390EF mov ecx, [edx+0x934]
        c.eax = c.esp;  // 005390F5 mov eax, esp
        W32(c.esp + 0x8u, c.esp);  // 005390F7 mov [esp+0x08], esp
        W32(c.eax, c.ecx);  // 005390FB mov [eax], ecx
        CallAt(c, 0x0011E750, 0x00539102);  // 005390FD call 0x0011E750
        c.esp = c.esp + 0x8u;  // 00539102 add esp, 0x08
    }
    c.edx = R32(0x921E04u);  // 00539105 mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x860u);  // 0053910B mov eax, [edx+0x860]
    Push(c, 0x0u);  // 00539111 push 0x00
    Push(c, c.eax);  // 00539113 push eax
    CallAt(c, R32(0x92255Cu), 0x0053911A);  // 00539114 call [0x0092255C]
    c.ecx = R32(0x921E04u);  // 0053911A mov ecx, [0x00921E04]
    c.edx = R32(c.ecx + 0x934u);  // 00539120 mov edx, [ecx+0x934]
    Push(c, 0x0u);  // 00539126 push 0x00
    Push(c, c.edx);  // 00539128 push edx
    CallAt(c, R32(0x92255Cu), 0x0053912F);  // 00539129 call [0x0092255C]
    c.eax = R32(0x921E04u);  // 0053912F mov eax, [0x00921E04]
    c.ecx = R32(c.eax + 0x860u);  // 00539134 mov ecx, [eax+0x860]
    Push(c, 0x0u);  // 0053913A push 0x00
    Push(c, c.ecx);  // 0053913C push ecx
    CallAt(c, R32(0x922CA4u), 0x00539143);  // 0053913D call [0x00922CA4]
    c.edx = R32(0x921E04u);  // 00539143 mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x860u);  // 00539149 mov eax, [edx+0x860]
    Push(c, 0x2u);  // 0053914F push 0x02
    Push(c, c.eax);  // 00539151 push eax
    CallAt(c, R32(0x922CACu), 0x00539158);  // 00539152 call [0x00922CAC]
    c.ecx = R32(0x921E04u);  // 00539158 mov ecx, [0x00921E04]
    c.edx = R32(c.ecx + 0x934u);  // 0053915E mov edx, [ecx+0x934]
    Push(c, 0x0u);  // 00539164 push 0x00
    Push(c, c.edx);  // 00539166 push edx
    CallAt(c, R32(0x922CA4u), 0x0053916D);  // 00539167 call [0x00922CA4]
    c.eax = R32(0x921E04u);  // 0053916D mov eax, [0x00921E04]
    c.ecx = R32(c.eax + 0x934u);  // 00539172 mov ecx, [eax+0x934]
    Push(c, 0x1u);  // 00539178 push 0x01
    Push(c, c.ecx);  // 0053917A push ecx
    CallAt(c, R32(0x922CACu), 0x00539181);  // 0053917B call [0x00922CAC]
    c.edx = R32(0x921E04u);  // 00539181 mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x860u);  // 00539187 mov eax, [edx+0x860]
    Push(c, 0x0u);  // 0053918D push 0x00
    Push(c, c.eax);  // 0053918F push eax
    CallAt(c, R32(0x922D24u), 0x00539196);  // 00539190 call [0x00922D24]
    c.ecx = R32(0x921E04u);  // 00539196 mov ecx, [0x00921E04]
    c.edx = R32(c.ecx + 0x934u);  // 0053919C mov edx, [ecx+0x934]
    Push(c, 0x0u);  // 005391A2 push 0x00
    Push(c, c.edx);  // 005391A4 push edx
    CallAt(c, R32(0x922D24u), 0x005391AB);  // 005391A5 call [0x00922D24]
    c.eax = R32(0x921E04u);  // 005391AB mov eax, [0x00921E04]
    c.esp = c.esp + 0x40u;  // 005391B0 add esp, 0x40
    if (c.eax != 0) {  // 005391B5 jz 0x005391BC
        c.eax = c.eax + 0x4u;  // 005391B7 add eax, 0x04
        goto loc_005391BE;  // 005391BA jmp 0x005391BE
    }
    c.eax = 0u;  // 005391BC xor eax, eax
loc_005391BE:
    c.eax = R32(c.eax);  // 005391BE mov eax, [eax]
    Push(c, 0x5BD86D7Cu);  // 005391C0 push 0x5BD86D7C
    Push(c, c.eax);  // 005391C5 push eax
    CallAt(c, R32(0x9221A4u), 0x005391CC);  // 005391C6 call [0x009221A4]
    c.ecx = R32(c.esp + 0x10u);  // 005391CC mov ecx, [esp+0x10]
    W32(c.fs_base, c.ecx);  // 005391D0 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x1Cu;  // 005391D7 add esp, 0x1C
    return Ret(c);  // 005391DA ret
}

// BroLvl_kassrine_Start_Event2Dialogue (00544DE0): calls the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Wait, the script interface's GScr_GetEntArray ("ev06_fake_mimi_position"), the script interface's GScr_PlaySound ("nebelwerfer_death"), the script interface's Scr_QueueNotify, Scr_Wait, the script interface's GScr_PlaySound ("nebelwerfer_death"), the script interface's Scr_QueueNotify, Scr_Wait, the script interface's Scr_QueueNotify (notify hashes 0xFFFFFFFF, 0x40800000, 0x5B5BA628, 0x3FA66666, 0x3E4CCCCD); threads of BroLvl_kasserine_Event2Dialogue; in an SEH frame, its script strings released
void BroLvl_kassrine_Start_Event2Dialogue(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 00544DE0 mov eax, fs:[0x00000000]
    c.ecx = R32(0x921E04u);  // 00544DE6 mov ecx, [0x00921E04]
    Push(c, 0xFFFFFFFFu);  // 00544DEC push 0xFFFFFFFF
    Push(c, 0x34A972u);  // 00544DEE push 0x34A972
    Push(c, c.eax);  // 00544DF3 push eax
    W32(c.fs_base, c.esp);  // 00544DF4 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00544DFB sub esp, 0x08
    ua = c.ecx;
    Push(c, c.esi);  // 00544E00 push esi
    Push(c, c.edi);  // 00544E01 push edi
    if (ua != 0) {  // 00544E02 jz 0x00544E09
        c.eax = c.ecx + 0x4u;  // 00544E04 lea eax, [ecx+0x04]
        goto loc_00544E0B;  // 00544E07 jmp 0x00544E0B
    }
    c.eax = 0u;  // 00544E09 xor eax, eax
loc_00544E0B:
    LoadSS(c, 0, R32(0x83EBA8u));  // 00544E0B movss xmm0, dword ptr [0x0083EBA8]
    c.esi = R32(c.eax);  // 00544E13 mov esi, [eax]
    Push(c, 0x18u);  // 00544E15 push 0x18
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 00544E17 movss [esp+0x0C], xmm0
    c.edi = c.ecx + 0x8C0u;  // 00544E1D lea edi, [ecx+0x8C0]
    CallAt(c, R32(0x922928u), 0x00544E29);  // 00544E23 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00544E29 add esp, 0x04
    if (c.eax != 0) {  // 00544E2E jz 0x00544E55
        c.edx = R32(c.esp + 0x8u);  // 00544E30 mov edx, [esp+0x08]
        W32(c.eax, 0x8023D4u);  // 00544E34 mov dword ptr [eax], 0x8023D4
        W32(c.eax + 0x4u, 0x53C8F0u);  // 00544E3A mov dword ptr [eax+0x04], 0x53C8F0
        W32(c.eax + 0x8u, c.esi);  // 00544E41 mov [eax+0x08], esi
        c.ecx = R32(c.edi);  // 00544E44 mov ecx, [edi]
        W32(c.eax + 0xCu, c.ecx);  // 00544E46 mov [eax+0x0C], ecx
        W32(c.eax + 0x10u, 0x29Au);  // 00544E49 mov dword ptr [eax+0x10], 0x29A
        W32(c.eax + 0x14u, c.edx);  // 00544E50 mov [eax+0x14], edx
        goto loc_00544E57;  // 00544E53 jmp 0x00544E57
    }
    c.eax = 0u;  // 00544E55 xor eax, eax
loc_00544E57:
    Push(c, 0x0u);  // 00544E57 push 0x00
    Push(c, c.eax);  // 00544E59 push eax
    Push(c, c.esi);  // 00544E5A push esi
    Push(c, 0x0u);  // 00544E5B push 0x00
    Push(c, 0x0u);  // 00544E5D push 0x00
    Push(c, 0x0u);  // 00544E5F push 0x00
    CallAt(c, R32(0x92216Cu), 0x00544E67);  // 00544E61 call [0x0092216C]
    Push(c, 0x40800000u);  // 00544E67 push 0x40800000
    CallAt(c, 0x0011E4F0, 0x00544E71);  // 00544E6C call 0x0011E4F0
    c.esp = c.esp + 0x1Cu;  // 00544E71 add esp, 0x1C
    Push(c, 0x803CD0u);  // 00544E74 push 0x803CD0
    c.ecx = c.esp + 0xCu;  // 00544E79 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00544E82);  // 00544E7D call 0x0011EB50
    Push(c, 0x0u);  // 00544E82 push 0x00
    Push(c, 0x0u);  // 00544E84 push 0x00
    Push(c, 0x0u);  // 00544E86 push 0x00
    c.eax = c.esp + 0x14u;  // 00544E88 lea eax, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 00544E8C push 0xD786B4C
    Push(c, c.eax);  // 00544E91 push eax
    W32(c.esp + 0x2Cu, 0x0u);  // 00544E92 mov dword ptr [esp+0x2C], 0x00
    CallAt(c, R32(0x9221C4u), 0x00544EA0);  // 00544E9A call [0x009221C4]
    c.edi = c.edi | 0xFFFFFFFFu;  // 00544EA0 or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 00544EA3 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 00544EA6 lea ecx, [esp+0x08]
    c.esi = c.eax;  // 00544EAA mov esi, eax
    W32(c.esp + 0x18u, c.edi);  // 00544EAC mov [esp+0x18], edi
    CallAt(c, 0x0011D640, 0x00544EB5);  // 00544EB0 call 0x0011D640
    Push(c, 0x80280Cu);  // 00544EB5 push 0x80280C
    c.ecx = c.esp + 0xCu;  // 00544EBA lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00544EC3);  // 00544EBE call 0x0011EB50
    Push(c, 0x0u);  // 00544EC3 push 0x00
    Push(c, 0x0u);  // 00544EC5 push 0x00
    Push(c, 0x0u);  // 00544EC7 push 0x00
    c.ecx = c.esp + 0x14u;  // 00544EC9 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00544ECD push ecx
    Push(c, c.esi);  // 00544ECE push esi
    W32(c.esp + 0x2Cu, 0x1u);  // 00544ECF mov dword ptr [esp+0x2C], 0x01
    CallAt(c, R32(0x9221DCu), 0x00544EDD);  // 00544ED7 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00544EDD add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 00544EE0 lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, c.edi);  // 00544EE4 mov [esp+0x18], edi
    CallAt(c, 0x0011D640, 0x00544EED);  // 00544EE8 call 0x0011D640
    c.eax = R32(0x921E04u);  // 00544EED mov eax, [0x00921E04]
    if (c.eax != 0) {  // 00544EF4 jz 0x00544EFB
        c.eax = c.eax + 0x4u;  // 00544EF6 add eax, 0x04
        goto loc_00544EFD;  // 00544EF9 jmp 0x00544EFD
    }
    c.eax = 0u;  // 00544EFB xor eax, eax
loc_00544EFD:
    c.eax = R32(c.eax);  // 00544EFD mov eax, [eax]
    Push(c, 0x5B5BA628u);  // 00544EFF push 0x5B5BA628
    Push(c, c.eax);  // 00544F04 push eax
    CallAt(c, R32(0x9221A4u), 0x00544F0B);  // 00544F05 call [0x009221A4]
    c.edx = R32(0x921E04u);  // 00544F0B mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x850u);  // 00544F11 mov eax, [edx+0x850]
    c.esp = c.esp + 0x8u;  // 00544F17 add esp, 0x08
    if (c.eax != 0) goto loc_00544F84;  // 00544F1C jnz 0x00544F84
    Push(c, 0x3FA66666u);  // 00544F1E push 0x3FA66666
    CallAt(c, 0x0011E4F0, 0x00544F28);  // 00544F23 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00544F28 add esp, 0x04
    Push(c, 0x80280Cu);  // 00544F2B push 0x80280C
    c.ecx = c.esp + 0x10u;  // 00544F30 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00544F39);  // 00544F34 call 0x0011EB50
    Push(c, 0x0u);  // 00544F39 push 0x00
    Push(c, 0x0u);  // 00544F3B push 0x00
    Push(c, 0x0u);  // 00544F3D push 0x00
    c.eax = c.esp + 0x18u;  // 00544F3F lea eax, [esp+0x18]
    Push(c, c.eax);  // 00544F43 push eax
    Push(c, c.esi);  // 00544F44 push esi
    W32(c.esp + 0x2Cu, 0x2u);  // 00544F45 mov dword ptr [esp+0x2C], 0x02
    CallAt(c, R32(0x9221DCu), 0x00544F53);  // 00544F4D call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00544F53 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 00544F56 lea ecx, [esp+0x0C]
    W32(c.esp + 0x18u, c.edi);  // 00544F5A mov [esp+0x18], edi
    CallAt(c, 0x0011D640, 0x00544F63);  // 00544F5E call 0x0011D640
    c.eax = R32(0x921E04u);  // 00544F63 mov eax, [0x00921E04]
    if (c.eax != 0) {  // 00544F6A jz 0x00544F71
        c.eax = c.eax + 0x4u;  // 00544F6C add eax, 0x04
        goto loc_00544F73;  // 00544F6F jmp 0x00544F73
    }
    c.eax = 0u;  // 00544F71 xor eax, eax
loc_00544F73:
    c.ecx = R32(c.eax);  // 00544F73 mov ecx, [eax]
    Push(c, 0x5B5BA628u);  // 00544F75 push 0x5B5BA628
    Push(c, c.ecx);  // 00544F7A push ecx
    CallAt(c, R32(0x9221A4u), 0x00544F81);  // 00544F7B call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 00544F81 add esp, 0x08
loc_00544F84:
    Push(c, 0x3E4CCCCDu);  // 00544F84 push 0x3E4CCCCD
    CallAt(c, 0x0011E4F0, 0x00544F8E);  // 00544F89 call 0x0011E4F0
    c.eax = R32(0x921E04u);  // 00544F8E mov eax, [0x00921E04]
    c.esp = c.esp + 0x4u;  // 00544F93 add esp, 0x04
    if (c.eax != 0) {  // 00544F98 jz 0x00544F9F
        c.eax = c.eax + 0x4u;  // 00544F9A add eax, 0x04
        goto loc_00544FA1;  // 00544F9D jmp 0x00544FA1
    }
    c.eax = 0u;  // 00544F9F xor eax, eax
loc_00544FA1:
    c.edx = R32(c.eax);  // 00544FA1 mov edx, [eax]
    Push(c, 0x5B5BA628u);  // 00544FA3 push 0x5B5BA628
    Push(c, c.edx);  // 00544FA8 push edx
    CallAt(c, R32(0x9221A4u), 0x00544FAF);  // 00544FA9 call [0x009221A4]
    c.ecx = R32(c.esp + 0x18u);  // 00544FAF mov ecx, [esp+0x18]
    c.esp = c.esp + 0x8u;  // 00544FB3 add esp, 0x08
    c.edi = Pop(c);  // 00544FB6 pop edi
    W32(c.fs_base, c.ecx);  // 00544FB7 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00544FBE pop esi
    c.esp = c.esp + 0x14u;  // 00544FBF add esp, 0x14
    return Ret(c);  // 00544FC2 ret
}

// BroLvl_kassrine_GetEntArray_DynArray_Resize_ev06_pinched_germans (005452C0): calls Scr_GetEntArray ("ev06_pinched_germans"), DynArray_Resize, the script interface's ScrEnt_GetHealth, DynArray_Resize, the script interface's GScr_DoDamage, the script interface's Scr_RandomFloatRange, Scr_Wait, Scr_Free; sets to 1 the byte +0x38 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_kassrine_GetEntArray_DynArray_Resize_ev06_pinched_germans(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 005452C0 push 0xFFFFFFFF
    Push(c, 0x34A9B6u);  // 005452C2 push 0x34A9B6
    c.eax = R32(c.fs_base);  // 005452C7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005452CD push eax
    W32(c.fs_base, c.esp);  // 005452CE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x1Cu;  // 005452D5 sub esp, 0x1C
    Push(c, c.ebx);  // 005452D8 push ebx
    c.ebx = 0u;  // 005452D9 xor ebx, ebx
    c.eax = 0u;  // 005452DB xor eax, eax
    W32(c.esp + 0x8u, c.eax);  // 005452DD mov [esp+0x08], eax
    W32(c.esp + 0xCu, c.ebx);  // 005452E1 mov [esp+0x0C], ebx
    W32(c.esp + 0x10u, c.ebx);  // 005452E5 mov [esp+0x10], ebx
    c.ecx = R32(0x921E04u);  // 005452E9 mov ecx, [0x00921E04]
    ua = uint32_t(R8(c.ecx + 0x8E8u)); ub = (c.ebx & 0xFF);
    W32(c.esp + 0x28u, c.ebx);  // 005452F5 mov [esp+0x28], ebx
    if (ua != ub) goto loc_00545425;  // 005452F9 jnz 0x00545425
    Push(c, 0x803CE8u);  // 005452FF push 0x803CE8
    c.ecx = c.esp + 0x8u;  // 00545304 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x0054530D);  // 00545308 call 0x0011EB50
    Push(c, c.ebx);  // 0054530D push ebx
    c.edx = c.esp + 0xCu;  // 0054530E lea edx, [esp+0x0C]
    Push(c, c.edx);  // 00545312 push edx
    c.eax = 0x2D36ED4Eu;  // 00545313 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 00545318 push eax
    c.eax = c.esp + 0x10u;  // 00545319 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0054531D push eax
    W8(c.esp + 0x38u, uint8_t(0x1u));  // 0054531E mov byte ptr [esp+0x38], 0x01
    CallAt(c, 0x0011F5D0, 0x00545328);  // 00545323 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 00545328 add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 0054532B lea ecx, [esp+0x04]
    W8(c.esp + 0x28u, uint8_t((c.ebx & 0xFF)));  // 0054532F mov byte ptr [esp+0x28], bl
    CallAt(c, 0x0011D640, 0x00545338);  // 00545333 call 0x0011D640
    c.ecx = R32(c.esp + 0x10u);  // 00545338 mov ecx, [esp+0x10]
    c.eax = 0u;  // 0054533C xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 00545340 setnle al
    if (c.eax == c.ebx) goto loc_00545402;  // 00545345 jz 0x00545402
    Push(c, c.ebp);  // 0054534B push ebp
    Push(c, c.esi);  // 0054534C push esi
    Push(c, c.edi);  // 0054534D push edi
    c.edi = 0u;  // 0054534E xor edi, edi
    c.esi = 0x1u;  // 00545350 mov esi, 0x01
loc_00545355:
    c.xmm[0] = X86Xmm{};  // 00545355 xorps xmm0, xmm0
    c.ebp = c.esi - 0x1u;  // 00545358 lea ebp, [esi-0x01]
    ua = c.ebp; ub = c.ecx;
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0054535D movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00545363 movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00545369 movss [esp+0x28], xmm0
    if (ua < ub) {  // 0054536F jnb 0x0054537A
        c.ecx = R32(c.esp + 0x14u);  // 00545371 mov ecx, [esp+0x14]
        c.eax = c.edi + c.ecx * 1;  // 00545375 lea eax, [edi+ecx*1]
        goto loc_0054538E;  // 00545378 jmp 0x0054538E
    }
    c.edx = c.esi + 0x3u;  // 0054537A lea edx, [esi+0x03]
    Push(c, c.edx);  // 0054537D push edx
    Push(c, c.esi);  // 0054537E push esi
    c.ecx = c.esp + 0x1Cu;  // 0054537F lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x00545388);  // 00545383 call 0x00015A90
    c.eax = R32(c.esp + 0x14u);  // 00545388 mov eax, [esp+0x14]
    c.eax = c.eax + c.edi;  // 0054538C add eax, edi
loc_0054538E:
    c.ecx = R32(c.eax);  // 0054538E mov ecx, [eax]
    Push(c, c.ecx);  // 00545390 push ecx
    CallAt(c, R32(0x922B90u), 0x00545397);  // 00545391 call [0x00922B90]
    c.eax = c.eax + 0x32u;  // 00545397 add eax, 0x32
    W32(c.esp + 0x14u, c.eax);  // 0054539A mov [esp+0x14], eax
    c.eax = R32(c.esp + 0x20u);  // 0054539E mov eax, [esp+0x20]
    c.esp = c.esp + 0x4u;  // 005453A2 add esp, 0x04
    if (c.ebp < c.eax) {  // 005453A7 jnb 0x005453B2
        c.edx = R32(c.esp + 0x14u);  // 005453A9 mov edx, [esp+0x14]
        c.eax = c.edi + c.edx * 1;  // 005453AD lea eax, [edi+edx*1]
        goto loc_005453C7;  // 005453B0 jmp 0x005453C7
    }
    c.eax = c.esi + 0x3u;  // 005453B2 lea eax, [esi+0x03]
    Push(c, c.eax);  // 005453B5 push eax
    Push(c, c.esi);  // 005453B6 push esi
    c.ecx = c.esp + 0x1Cu;  // 005453B7 lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x005453C0);  // 005453BB call 0x00015A90
    c.ecx = R32(c.esp + 0x14u);  // 005453C0 mov ecx, [esp+0x14]
    c.eax = c.edi + c.ecx * 1;  // 005453C4 lea eax, [edi+ecx*1]
loc_005453C7:
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 005453C7 fild [esp+0x10]
    c.eax = R32(c.eax);  // 005453CB mov eax, [eax]
    c.edx = c.esp + 0x20u;  // 005453CD lea edx, [esp+0x20]
    Push(c, c.edx);  // 005453D1 push edx
    FstpF(c, c.esp + 0x14u);  // 005453D2 fstp [esp+0x14]
    c.ecx = R32(c.esp + 0x14u);  // 005453D6 mov ecx, [esp+0x14]
    Push(c, c.ecx);  // 005453DA push ecx
    Push(c, c.eax);  // 005453DB push eax
    CallAt(c, R32(0x922558u), 0x005453E2);  // 005453DC call [0x00922558]
    c.ecx = R32(c.esp + 0x28u);  // 005453E2 mov ecx, [esp+0x28]
    c.esp = c.esp + 0xCu;  // 005453E6 add esp, 0x0C
    c.esi = c.esi + 1u;  // 005453E9 inc esi
    c.eax = 0u;  // 005453EA xor eax, eax
    c.edi = c.edi + 0x4u;  // 005453EC add edi, 0x04
    c.edx = c.esi - 0x1u;  // 005453EF lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ecx)) ? 1u : 0u);  // 005453F4 setl al
    if (c.eax != c.ebx) goto loc_00545355;  // 005453F9 jnz 0x00545355
    c.edi = Pop(c);  // 005453FF pop edi
    c.esi = Pop(c);  // 00545400 pop esi
    c.ebp = Pop(c);  // 00545401 pop ebp
loc_00545402:
    Push(c, 0x3F4CCCCDu);  // 00545402 push 0x3F4CCCCD
    Push(c, 0x3E4CCCCDu);  // 00545407 push 0x3E4CCCCD
    CallAt(c, R32(0x922238u), 0x00545412);  // 0054540C call [0x00922238]
    FstpF(c, c.esp + 0x4u);  // 00545412 fstp [esp+0x04]
    c.esp = c.esp + 0x4u;  // 00545416 add esp, 0x04
    CallAt(c, 0x0011E4F0, 0x0054541E);  // 00545419 call 0x0011E4F0
    c.eax = R32(c.esp + 0xCu);  // 0054541E mov eax, [esp+0x0C]
    c.esp = c.esp + 0x4u;  // 00545422 add esp, 0x04
loc_00545425:
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 00545427 mov dword ptr [esp+0x28], 0xFFFFFFFF
    c.ebx = Pop(c);  // 0054542F pop ebx
    if (ua != ub) {  // 00545430 jz 0x0054543B
        Push(c, c.eax);  // 00545432 push eax
        CallAt(c, 0x002F5E10, 0x00545438);  // 00545433 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00545438 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x1Cu);  // 0054543B mov ecx, [esp+0x1C]
    W32(c.fs_base, c.ecx);  // 0054543F mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x28u;  // 00545446 add esp, 0x28
    return Ret(c);  // 00545449 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(005357F0) { decomp::BroLvl_kassrine_GetNode_Wait_targetname(ctx); }
DECOMP_FUNC(00538F90) { decomp::BroLvl_kassrine_GetEntArray_ForceSpawn_pvt_bloomfield(ctx); }
DECOMP_FUNC(00544DE0) { decomp::BroLvl_kassrine_Start_Event2Dialogue(ctx); }
DECOMP_FUNC(005452C0) { decomp::BroLvl_kassrine_GetEntArray_DynArray_Resize_ev06_pinched_germans(ctx); }
