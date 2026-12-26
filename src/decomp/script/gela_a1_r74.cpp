// script / GELA mission section, agent 1 round 74: gela level script functions (one per code shape; the functions of
// the same shape elsewhere are generated from these), drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes, SEH frames
// and return addresses as the game.
#include "decomp/fpu.h"
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;
inline double& ST(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }
inline void FstpF(X86Context& c, uint32_t a) {
    kernel::G<float>(a) = float(ST(c, 0));
    x87_pop(c);
}

// BroLvl_gela_WaitNotify_5BD690 (005BD690): the texts trigger; calls ScrWait_NotifyName, BroScr_TriggerOff, ScriptString_Release; the script interface's 0x9221C4; an SEH frame
void BroLvl_gela_WaitNotify_5BD690(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005BD690 push 0xFFFFFFFF
    Push(c, 0x34EE79u);  // 005BD692 push 0x34EE79
    c.eax = R32(c.fs_base);  // 005BD697 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005BD69D push eax
    W32(c.fs_base, c.esp);  // 005BD69E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 005BD6A5 push ecx
    Push(c, c.esi);  // 005BD6A6 push esi
    c.eax = R32(c.esp + 0x1Cu);  // 005BD6A7 mov eax, [esp+0x1C]
    Push(c, 0x0u);  // 005BD6AB push 0x00
    Push(c, 0x0u);  // 005BD6AD push 0x00
    Push(c, 0x0u);  // 005BD6AF push 0x00
    Push(c, c.eax);  // 005BD6B1 push eax
    c.ecx = c.esp + 0x28u;  // 005BD6B2 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 005BD6B6 push ecx
    W32(c.esp + 0x24u, 0x0u);  // 005BD6B7 mov dword ptr [esp+0x24], 0x00
    CallAt(c, R32(0x9221C4u), 0x005BD6C5);  // 005BD6BF call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005BD6C5 add esp, 0x14
    Push(c, 0x83AA58u);  // 005BD6C8 push 0x83AA58
    Push(c, c.ecx);  // 005BD6CD push ecx
    c.esi = c.eax;  // 005BD6CE mov esi, eax
    c.eax = c.esp;  // 005BD6D0 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 005BD6D2 mov [esp+0x0C], esp
    W32(c.eax, c.esi);  // 005BD6D6 mov [eax], esi
    CallAt(c, 0x0011E750, 0x005BD6DD);  // 005BD6D8 call 0x0011E750
    c.esp = c.esp + 0x4u;  // 005BD6DD add esp, 0x04
    c.eax = c.esp;  // 005BD6E0 mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 005BD6E2 mov [esp+0x08], esp
    W32(c.eax, c.esi);  // 005BD6E6 mov [eax], esi
    CallAt(c, 0x0019B830, 0x005BD6ED);  // 005BD6E8 call 0x0019B830
    c.esp = c.esp + 0x4u;  // 005BD6ED add esp, 0x04
    c.ecx = c.esp + 0x18u;  // 005BD6F0 lea ecx, [esp+0x18]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 005BD6F4 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005BD701);  // 005BD6FC call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 005BD701 mov ecx, [esp+0x08]
    W32(c.fs_base, c.ecx);  // 005BD705 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 005BD70C pop esi
    c.esp = c.esp + 0x10u;  // 005BD70D add esp, 0x10
    return Ret(c);  // 005BD710 ret
}

// BroLvl_gela_Wait_5BDF00 (005BDF00): the texts gela_dukw; calls ScriptString_FromText, ScriptString_Release, Scr_Wait; the script interface's 0x9225F0, 0x9225E4; an SEH frame
void BroLvl_gela_Wait_5BDF00(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005BDF00 push 0xFFFFFFFF
    Push(c, 0x34EF4Fu);  // 005BDF02 push 0x34EF4F
    c.eax = R32(c.fs_base);  // 005BDF07 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005BDF0D push eax
    W32(c.fs_base, c.esp);  // 005BDF0E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 005BDF15 push ecx
    Push(c, c.esi);  // 005BDF16 push esi
    Push(c, 0x808B9Cu);  // 005BDF17 push 0x808B9C
    c.ecx = c.esp + 0x8u;  // 005BDF1C lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x005BDF25);  // 005BDF20 call 0x0011EB50
    c.esi = R32(c.esp + 0x18u);  // 005BDF25 mov esi, [esp+0x18]
    c.eax = c.esp + 0x4u;  // 005BDF29 lea eax, [esp+0x04]
    Push(c, c.eax);  // 005BDF2D push eax
    Push(c, c.esi);  // 005BDF2E push esi
    W32(c.esp + 0x18u, 0x0u);  // 005BDF2F mov dword ptr [esp+0x18], 0x00
    CallAt(c, R32(0x9225F0u), 0x005BDF3D);  // 005BDF37 call [0x009225F0]
    c.esp = c.esp + 0x8u;  // 005BDF3D add esp, 0x08
    c.ecx = c.esp + 0x4u;  // 005BDF40 lea ecx, [esp+0x04]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 005BDF44 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005BDF51);  // 005BDF4C call 0x0011D640
    c.ecx = R32(0x8C9914u);  // 005BDF51 mov ecx, [0x008C9914]
    c.edx = R32(0x8C9920u);  // 005BDF57 mov edx, [0x008C9920]
    Push(c, 0x1u);  // 005BDF5D push 0x01
    Push(c, 0x3F800000u);  // 005BDF5F push 0x3F800000
    Push(c, 0x3F800000u);  // 005BDF64 push 0x3F800000
    Push(c, 0x3F800000u);  // 005BDF69 push 0x3F800000
    Push(c, c.ecx);  // 005BDF6E push ecx
    Push(c, c.edx);  // 005BDF6F push edx
    Push(c, 0x54E3B2B6u);  // 005BDF70 push 0x54E3B2B6
    Push(c, c.esi);  // 005BDF75 push esi
    CallAt(c, R32(0x9225E4u), 0x005BDF7C);  // 005BDF76 call [0x009225E4]
    Push(c, 0x40400000u);  // 005BDF7C push 0x40400000
    CallAt(c, 0x0011E4F0, 0x005BDF86);  // 005BDF81 call 0x0011E4F0
    c.ecx = R32(c.esp + 0x2Cu);  // 005BDF86 mov ecx, [esp+0x2C]
    c.esp = c.esp + 0x24u;  // 005BDF8A add esp, 0x24
    c.esi = Pop(c);  // 005BDF8D pop esi
    W32(c.fs_base, c.ecx);  // 005BDF8E mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 005BDF95 add esp, 0x10
    return Ret(c);  // 005BDF98 ret
}

// BroLvl_gela_Wait_5BE2C0 (005BE2C0): the texts trig_evnt08_start, trigger; calls Scr_Wait, ScriptString_FromText, ScriptString_Release, Scr_HashName; the script interface's 0x9221C4, 0x9221A4; an SEH frame
void BroLvl_gela_Wait_5BE2C0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005BE2C0 push 0xFFFFFFFF
    Push(c, 0x34EFB5u);  // 005BE2C2 push 0x34EFB5
    c.eax = R32(c.fs_base);  // 005BE2C7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005BE2CD push eax
    W32(c.fs_base, c.esp);  // 005BE2CE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 005BE2D5 sub esp, 0x08
    Push(c, c.esi);  // 005BE2D8 push esi
    Push(c, 0x3F800000u);  // 005BE2D9 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x005BE2E3);  // 005BE2DE call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005BE2E3 add esp, 0x04
    Push(c, 0x808CFCu);  // 005BE2E6 push 0x808CFC
    c.ecx = c.esp + 0x8u;  // 005BE2EB lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x005BE2F4);  // 005BE2EF call 0x0011EB50
    Push(c, 0x0u);  // 005BE2F4 push 0x00
    Push(c, 0x0u);  // 005BE2F6 push 0x00
    Push(c, 0x0u);  // 005BE2F8 push 0x00
    c.eax = c.esp + 0x10u;  // 005BE2FA lea eax, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 005BE2FE push 0xD786B4C
    Push(c, c.eax);  // 005BE303 push eax
    W32(c.esp + 0x28u, 0x0u);  // 005BE304 mov dword ptr [esp+0x28], 0x00
    CallAt(c, R32(0x9221C4u), 0x005BE312);  // 005BE30C call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005BE312 add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 005BE315 lea ecx, [esp+0x04]
    c.esi = c.eax;  // 005BE319 mov esi, eax
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 005BE31B mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005BE328);  // 005BE323 call 0x0011D640
    c.ecx = c.esp + 0x8u;  // 005BE328 lea ecx, [esp+0x08]
    Push(c, 0x83AA58u);  // 005BE32C push 0x83AA58
    Push(c, c.ecx);  // 005BE331 push ecx
    CallAt(c, 0x0011D890, 0x005BE337);  // 005BE332 call 0x0011D890
    c.edx = R32(c.eax);  // 005BE337 mov edx, [eax]
    Push(c, c.edx);  // 005BE339 push edx
    Push(c, c.esi);  // 005BE33A push esi
    CallAt(c, R32(0x9221A4u), 0x005BE341);  // 005BE33B call [0x009221A4]
    Push(c, 0x3DCCCCCDu);  // 005BE341 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x005BE34B);  // 005BE346 call 0x0011E4F0
    c.eax = R32(0x921EBCu);  // 005BE34B mov eax, [0x00921EBC]
    c.ecx = R32(c.esp + 0x20u);  // 005BE350 mov ecx, [esp+0x20]
    c.esp = c.esp + 0x14u;  // 005BE354 add esp, 0x14
    W8(c.eax + 0x260u, uint8_t(0x0u));  // 005BE357 mov byte ptr [eax+0x260], 0x00
    c.esi = Pop(c);  // 005BE35E pop esi
    W32(c.fs_base, c.ecx);  // 005BE35F mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 005BE366 add esp, 0x14
    return Ret(c);  // 005BE369 ret
}

// BroLvl_gela_WaitFramesLoop_5BE860 (005BE860): the texts reached_end_node; calls Scr_EndOnString, Scr_WaitFrames; the script interface's 0x922800, 0x9227FC; a loop; no return of its own (runs on or jumps on)
void BroLvl_gela_WaitFramesLoop_5BE860(X86Context& c) {
    float fa = 0, fb = 0;
    c.esp = c.esp - 0x18u;  // 005BE860 sub esp, 0x18
    Push(c, 0x83ABFCu);  // 005BE863 push 0x83ABFC
    Push(c, c.ecx);  // 005BE868 push ecx
    c.ecx = R32(c.esp + 0x24u);  // 005BE869 mov ecx, [esp+0x24]
    c.eax = c.esp;  // 005BE86D mov eax, esp
    W32(c.eax, c.ecx);  // 005BE86F mov [eax], ecx
    CallAt(c, 0x0011D930, 0x005BE876);  // 005BE871 call 0x0011D930
    LoadSS(c, 0, R32(0x922EB8u));  // 005BE876 movss xmm0, dword ptr [0x00922EB8]
    c.esp = c.esp + 0x8u;  // 005BE87E add esp, 0x08
    W32(c.esp, c.xmm[0].u[0]);  // 005BE881 movss [esp], xmm0
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 005BE886 movss [esp+0x04], xmm0
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 005BE88C movss [esp+0x08], xmm0
loc_005BE892:
    c.edx = R32(0x921EBCu);  // 005BE892 mov edx, [0x00921EBC]
    c.eax = R32(c.edx + 0x7F8u);  // 005BE898 mov eax, [edx+0x7F8]
    Push(c, c.eax);  // 005BE89E push eax
    c.eax = c.esp + 0x10u;  // 005BE89F lea eax, [esp+0x10]
    Push(c, c.eax);  // 005BE8A3 push eax
    CallAt(c, R32(0x922800u), 0x005BE8AA);  // 005BE8A4 call [0x00922800]
    c.ecx = R32(c.eax);  // 005BE8AA mov ecx, [eax]
    LoadSS(c, 0, R32(0x83EF10u));  // 005BE8AC movss xmm0, dword ptr [0x0083EF10]
    W32(c.esp + 0x8u, c.ecx);  // 005BE8B4 mov [esp+0x08], ecx
    c.edx = R32(c.eax + 0x4u);  // 005BE8B8 mov edx, [eax+0x04]
    LoadSS(c, 1, R32(c.esp + 0x8u));  // 005BE8BB movss xmm1, dword ptr [esp+0x08]
    W32(c.esp + 0xCu, c.edx);  // 005BE8C1 mov [esp+0x0C], edx
    c.eax = R32(c.eax + 0x8u);  // 005BE8C5 mov eax, [eax+0x08]
    c.esp = c.esp + 0x8u;  // 005BE8C8 add esp, 0x08
    fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
    W32(c.esp + 0x8u, c.eax);  // 005BE8CE mov [esp+0x08], eax
    if (fa > fb) {  // 005BE8D2 jbe 0x005BE8F3
        c.edx = R32(0x921EBCu);  // 005BE8D4 mov edx, [0x00921EBC]
        c.ecx = c.esp;  // 005BE8DA lea ecx, [esp]
        W32(c.esp, c.xmm[0].u[0]);  // 005BE8DD movss [esp], xmm0
        c.eax = R32(c.edx + 0x7F8u);  // 005BE8E2 mov eax, [edx+0x7F8]
        Push(c, c.ecx);  // 005BE8E8 push ecx
        Push(c, c.eax);  // 005BE8E9 push eax
        CallAt(c, R32(0x9227FCu), 0x005BE8F0);  // 005BE8EA call [0x009227FC]
        c.esp = c.esp + 0x8u;  // 005BE8F0 add esp, 0x08
    }
    Push(c, 0x0u);  // 005BE8F3 push 0x00
    CallAt(c, 0x0011E540, 0x005BE8FA);  // 005BE8F5 call 0x0011E540
    c.esp = c.esp + 0x4u;  // 005BE8FA add esp, 0x04
    goto loc_005BE892;  // 005BE8FD jmp 0x005BE892
}

// BroLvl_gela_RunOn_5BFC00 (005BFC00): the texts drip_gushheavy_r_002_water, gela_zone08; calls ScriptString_FromText, ScriptString_Release, Scr_WaitOnObjectNoFlag; the script interface's 0x9221DC, 0x922494, 0x9221F4; an SEH frame
void BroLvl_gela_RunOn_5BFC00(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005BFC00 push 0xFFFFFFFF
    Push(c, 0x34F1C9u);  // 005BFC02 push 0x34F1C9
    c.eax = R32(c.fs_base);  // 005BFC07 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005BFC0D push eax
    W32(c.fs_base, c.esp);  // 005BFC0E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 005BFC15 sub esp, 0x08
    Push(c, c.esi);  // 005BFC18 push esi
    Push(c, c.edi);  // 005BFC19 push edi
    Push(c, 0x808FD0u);  // 005BFC1A push 0x808FD0
    c.ecx = c.esp + 0xCu;  // 005BFC1F lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x005BFC28);  // 005BFC23 call 0x0011EB50
    c.ecx = R32(c.esp + 0x20u);  // 005BFC28 mov ecx, [esp+0x20]
    Push(c, 0x0u);  // 005BFC2C push 0x00
    Push(c, 0x0u);  // 005BFC2E push 0x00
    Push(c, 0x0u);  // 005BFC30 push 0x00
    c.eax = c.esp + 0x14u;  // 005BFC32 lea eax, [esp+0x14]
    Push(c, c.eax);  // 005BFC36 push eax
    Push(c, c.ecx);  // 005BFC37 push ecx
    W32(c.esp + 0x2Cu, 0x0u);  // 005BFC38 mov dword ptr [esp+0x2C], 0x00
    CallAt(c, R32(0x9221DCu), 0x005BFC46);  // 005BFC40 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 005BFC46 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 005BFC49 lea ecx, [esp+0x08]
    c.esi = c.eax;  // 005BFC4D mov esi, eax
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 005BFC4F mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005BFC5C);  // 005BFC57 call 0x0011D640
    Push(c, 0x808FC4u);  // 005BFC5C push 0x808FC4
    c.ecx = c.esp + 0x10u;  // 005BFC61 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x005BFC6A);  // 005BFC65 call 0x0011EB50
    Push(c, c.eax);  // 005BFC6A push eax
    W32(c.esp + 0x1Cu, 0x1u);  // 005BFC6B mov dword ptr [esp+0x1C], 0x01
    CallAt(c, R32(0x922494u), 0x005BFC79);  // 005BFC73 call [0x00922494]
    c.esp = c.esp + 0x4u;  // 005BFC79 add esp, 0x04
    c.ecx = c.esp + 0xCu;  // 005BFC7C lea ecx, [esp+0x0C]
    c.edi = c.eax;  // 005BFC80 mov edi, eax
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 005BFC82 mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005BFC8F);  // 005BFC8A call 0x0011D640
    Push(c, c.edi);  // 005BFC8F push edi
    CallAt(c, 0x0011E7C0, 0x005BFC95);  // 005BFC90 call 0x0011E7C0
    Push(c, c.esi);  // 005BFC95 push esi
    CallAt(c, R32(0x9221F4u), 0x005BFC9C);  // 005BFC96 call [0x009221F4]
    c.ecx = R32(c.esp + 0x18u);  // 005BFC9C mov ecx, [esp+0x18]
    c.esp = c.esp + 0x8u;  // 005BFCA0 add esp, 0x08
    c.edi = Pop(c);  // 005BFCA3 pop edi
    c.esi = Pop(c);  // 005BFCA4 pop esi
    W32(c.fs_base, c.ecx);  // 005BFCA5 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 005BFCAC add esp, 0x14
    return Ret(c);  // 005BFCAF ret
}

// BroLvl_gela_WaitTill_5C00F0 (005C00F0): the texts event6_bunker_objective_updater; calls ScriptString_FromText, BroLvl_gela_WaitTriggerOff, Scr_WaitTill; the script interface's 0x9222CC, 0x9222D4
void BroLvl_gela_WaitTill_5C00F0(X86Context& c) {
    c.esp = c.esp - 0x10u;  // 005C00F0 sub esp, 0x10
    Push(c, c.ecx);  // 005C00F3 push ecx
    c.ecx = c.esp;  // 005C00F4 mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 005C00F6 mov [esp+0x04], esp
    Push(c, 0x809074u);  // 005C00FA push 0x809074
    CallAt(c, 0x0011EB50, 0x005C0104);  // 005C00FF call 0x0011EB50
    CallAt(c, 0x005BD600, 0x005C0109);  // 005C0104 call 0x005BD600
    LoadSS(c, 0, R32(0x809070u));  // 005C0109 movss xmm0, dword ptr [0x00809070]
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 005C0111 movss [esp+0x08], xmm0
    LoadSS(c, 0, R32(0x80906Cu));  // 005C0117 movss xmm0, dword ptr [0x0080906C]
    c.eax = c.esp + 0x8u;  // 005C011F lea eax, [esp+0x08]
    Push(c, c.eax);  // 005C0123 push eax
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 005C0124 movss [esp+0x10], xmm0
    LoadSS(c, 0, R32(0x83F1F4u));  // 005C012A movss xmm0, dword ptr [0x0083F1F4]
    Push(c, 0x1u);  // 005C0132 push 0x01
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 005C0134 movss [esp+0x18], xmm0
    CallAt(c, R32(0x9222CCu), 0x005C0140);  // 005C013A call [0x009222CC]
    Push(c, 0x1u);  // 005C0140 push 0x01
    CallAt(c, R32(0x9222D4u), 0x005C0148);  // 005C0142 call [0x009222D4]
    c.eax = R32(0x921EBCu);  // 005C0148 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x10u;  // 005C014D add esp, 0x10
    if (c.eax != 0) {  // 005C0152 jz 0x005C0159
        c.eax = c.eax + 0x4u;  // 005C0154 add eax, 0x04
        goto loc_005C015B;  // 005C0157 jmp 0x005C015B
    }
    c.eax = 0u;  // 005C0159 xor eax, eax
loc_005C015B:
    c.edx = R32(c.eax);  // 005C015B mov edx, [eax]
    c.ecx = 0xE64F3B1Fu;  // 005C015D mov ecx, 0xE64F3B1F
    Push(c, c.ecx);  // 005C0162 push ecx
    Push(c, c.ecx);  // 005C0163 push ecx
    c.ecx = c.esp;  // 005C0164 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 005C0166 mov [esp+0x08], esp
    W32(c.ecx, c.edx);  // 005C016A mov [ecx], edx
    CallAt(c, 0x0011E570, 0x005C0171);  // 005C016C call 0x0011E570
    c.esp = c.esp + 0x18u;  // 005C0171 add esp, 0x18
    return Ret(c);  // 005C0174 ret
}

// BroLvl_gela_WaitTill_5C04E0 (005C04E0): a piece of FUN_005c0450 (+0x90); the texts 640; calls Scr_WaitTill, Scr_Wait, ScriptString_FromText, BroLvl_gela_SetFriendlyChain; the script interface's 0x922230, 0x9221A4
void BroLvl_gela_WaitTill_5C04E0(X86Context& c) {
    Push(c, c.ecx);  // 005C04E0 push ecx
    c.eax = R32(0x921EBCu);  // 005C04E1 mov eax, [0x00921EBC]
    if (c.eax != 0) {  // 005C04E8 jz 0x005C04EF
        c.ecx = c.eax + 0x4u;  // 005C04EA lea ecx, [eax+0x04]
        goto loc_005C04F1;  // 005C04ED jmp 0x005C04F1
    }
    c.ecx = 0u;  // 005C04EF xor ecx, ecx
loc_005C04F1:
    c.eax = 0x6628D17Eu;  // 005C04F1 mov eax, 0x6628D17E
    Push(c, c.eax);  // 005C04F6 push eax
    Push(c, c.ecx);  // 005C04F7 push ecx
    c.ecx = R32(c.ecx);  // 005C04F8 mov ecx, [ecx]
    c.eax = c.esp;  // 005C04FA mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 005C04FC mov [esp+0x08], esp
    W32(c.eax, c.ecx);  // 005C0500 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x005C0507);  // 005C0502 call 0x0011E570
    Push(c, 0x3F800000u);  // 005C0507 push 0x3F800000
    CallAt(c, R32(0x922230u), 0x005C0512);  // 005C050C call [0x00922230]
    { uint32_t ea = (uint32_t)(0x83EB20u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 005C0512 fadd [0x0083EB20]
    c.esp = c.esp + 0x8u;  // 005C0518 add esp, 0x08
    FstpF(c, c.esp);  // 005C051B fstp [esp]
    CallAt(c, 0x0011E4F0, 0x005C0523);  // 005C051E call 0x0011E4F0
    c.eax = R32(0x921EBCu);  // 005C0523 mov eax, [0x00921EBC]
    c.esp = c.esp + 0x4u;  // 005C0528 add esp, 0x04
    if (c.eax != 0) {  // 005C052D jz 0x005C0534
        c.eax = c.eax + 0x4u;  // 005C052F add eax, 0x04
        goto loc_005C0536;  // 005C0532 jmp 0x005C0536
    }
    c.eax = 0u;  // 005C0534 xor eax, eax
loc_005C0536:
    c.edx = R32(c.eax);  // 005C0536 mov edx, [eax]
    Push(c, 0xF6E2C61Eu);  // 005C0538 push 0xF6E2C61E
    Push(c, c.edx);  // 005C053D push edx
    CallAt(c, R32(0x9221A4u), 0x005C0544);  // 005C053E call [0x009221A4]
    c.esp = c.esp + 0x4u;  // 005C0544 add esp, 0x04
    c.ecx = c.esp;  // 005C0547 mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 005C0549 mov [esp+0x04], esp
    Push(c, 0x809104u);  // 005C054D push 0x809104
    CallAt(c, 0x0011EB50, 0x005C0557);  // 005C0552 call 0x0011EB50
    CallAt(c, 0x005BD570, 0x005C055C);  // 005C0557 call 0x005BD570
    c.esp = c.esp + 0x8u;  // 005C055C add esp, 0x08
    return Ret(c);  // 005C055F ret
}

// BroLvl_gela_DelayedTriggerOff_Wait_5C30F0 (005C30F0): the texts axis; calls Scr_Wait, ScriptString_FromText, BroScr_WaitUntilTeamNotTouchingCall, BroScr_TriggerOff, ScriptString_Release; the script interface's 0x9221C4, 0x922214; an SEH frame
void BroLvl_gela_DelayedTriggerOff_Wait_5C30F0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005C30F0 push 0xFFFFFFFF
    Push(c, 0x34F455u);  // 005C30F2 push 0x34F455
    c.eax = R32(c.fs_base);  // 005C30F7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005C30FD push eax
    W32(c.fs_base, c.esp);  // 005C30FE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 005C3105 push ecx
    Push(c, c.esi);  // 005C3106 push esi
    Push(c, 0x3DCCCCCDu);  // 005C3107 push 0x3DCCCCCD
    W32(c.esp + 0x14u, 0x0u);  // 005C310C mov dword ptr [esp+0x14], 0x00
    CallAt(c, 0x0011E4F0, 0x005C3119);  // 005C3114 call 0x0011E4F0
    Push(c, 0x0u);  // 005C3119 push 0x00
    Push(c, 0x0u);  // 005C311B push 0x00
    Push(c, 0x0u);  // 005C311D push 0x00
    c.eax = c.esp + 0x28u;  // 005C311F lea eax, [esp+0x28]
    Push(c, 0xD786B4Cu);  // 005C3123 push 0xD786B4C
    Push(c, c.eax);  // 005C3128 push eax
    CallAt(c, R32(0x9221C4u), 0x005C312F);  // 005C3129 call [0x009221C4]
    c.esi = c.eax;  // 005C312F mov esi, eax
    Push(c, c.esi);  // 005C3131 push esi
    CallAt(c, R32(0x922214u), 0x005C3138);  // 005C3132 call [0x00922214]
    c.esp = c.esp + 0x1Cu;  // 005C3138 add esp, 0x1C
    if (c.eax != 0) {  // 005C313D jz 0x005C3171
        Push(c, c.ecx);  // 005C313F push ecx
        c.ecx = c.esp;  // 005C3140 mov ecx, esp
        W32(c.esp + 0x8u, c.esp);  // 005C3142 mov [esp+0x08], esp
        Push(c, 0x83208Cu);  // 005C3146 push 0x83208C
        CallAt(c, 0x0011EB50, 0x005C3150);  // 005C314B call 0x0011EB50
        Push(c, c.ecx);  // 005C3150 push ecx
        c.eax = c.esp;  // 005C3151 mov eax, esp
        W32(c.esp + 0xCu, c.esp);  // 005C3153 mov [esp+0x0C], esp
        W32(c.eax, c.esi);  // 005C3157 mov [eax], esi
        CallAt(c, 0x001C5BF0, 0x005C315E);  // 005C3159 call 0x001C5BF0
        c.esp = c.esp + 0x4u;  // 005C315E add esp, 0x04
        c.eax = c.esp;  // 005C3161 mov eax, esp
        W32(c.esp + 0x8u, c.esp);  // 005C3163 mov [esp+0x08], esp
        W32(c.eax, c.esi);  // 005C3167 mov [eax], esi
        CallAt(c, 0x0019B830, 0x005C316E);  // 005C3169 call 0x0019B830
        c.esp = c.esp + 0x4u;  // 005C316E add esp, 0x04
    }
    c.ecx = c.esp + 0x18u;  // 005C3171 lea ecx, [esp+0x18]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 005C3175 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005C3182);  // 005C317D call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 005C3182 mov ecx, [esp+0x08]
    W32(c.fs_base, c.ecx);  // 005C3186 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 005C318D pop esi
    c.esp = c.esp + 0x10u;  // 005C318E add esp, 0x10
    return Ret(c);  // 005C3191 ret
}

// BroLvl_gela_Event5UpBridge_RunOn_5C3560 (005C3560): the texts trig_evnt05_upbridge, trig_evnt05_kcheck510, SQD_HAW_MVT_07_MoveUp, 520; calls ScriptString_FromText, BroLvl_gela_WaitTriggerOff, BroLvl_gela_DelayedTriggerOff, ScriptString_Release, BroLvl_gela_SetFriendlyChain; the script interface's 0x92220C; an SEH frame
void BroLvl_gela_Event5UpBridge_RunOn_5C3560(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005C3560 push 0xFFFFFFFF
    Push(c, 0x34F4A3u);  // 005C3562 push 0x34F4A3
    c.eax = R32(c.fs_base);  // 005C3567 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005C356D push eax
    W32(c.fs_base, c.esp);  // 005C356E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 005C3575 sub esp, 0x08
    Push(c, c.ecx);  // 005C3578 push ecx
    c.ecx = c.esp;  // 005C3579 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 005C357B mov [esp+0x08], esp
    Push(c, 0x809478u);  // 005C357F push 0x809478
    CallAt(c, 0x0011EB50, 0x005C3589);  // 005C3584 call 0x0011EB50
    CallAt(c, 0x005BD600, 0x005C358E);  // 005C3589 call 0x005BD600
    c.ecx = c.esp;  // 005C358E mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 005C3590 mov [esp+0x08], esp
    Push(c, 0x809460u);  // 005C3594 push 0x809460
    CallAt(c, 0x0011EB50, 0x005C359E);  // 005C3599 call 0x0011EB50
    CallAt(c, 0x005C30F0, 0x005C35A3);  // 005C359E call 0x005C30F0
    c.esp = c.esp + 0x4u;  // 005C35A3 add esp, 0x04
    Push(c, 0x809448u);  // 005C35A6 push 0x809448
    c.ecx = c.esp + 0x4u;  // 005C35AB lea ecx, [esp+0x04]
    CallAt(c, 0x0011EB50, 0x005C35B4);  // 005C35AF call 0x0011EB50
    c.eax = R32(0x921EBCu);  // 005C35B4 mov eax, [0x00921EBC]
    c.eax = R32(c.eax + 0x864u);  // 005C35B9 mov eax, [eax+0x864]
    Push(c, 0x0u);  // 005C35BF push 0x00
    Push(c, 0x9BCFE79Fu);  // 005C35C1 push 0x9BCFE79F
    c.ecx = c.esp + 0x8u;  // 005C35C6 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 005C35CA push ecx
    Push(c, c.eax);  // 005C35CB push eax
    W32(c.esp + 0x20u, 0x0u);  // 005C35CC mov dword ptr [esp+0x20], 0x00
    CallAt(c, R32(0x92220Cu), 0x005C35DA);  // 005C35D4 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 005C35DA add esp, 0x10
    c.ecx = c.esp;  // 005C35DD lea ecx, [esp]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 005C35E0 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005C35ED);  // 005C35E8 call 0x0011D640
    Push(c, c.ecx);  // 005C35ED push ecx
    c.ecx = c.esp;  // 005C35EE mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 005C35F0 mov [esp+0x08], esp
    Push(c, 0x809444u);  // 005C35F4 push 0x809444
    CallAt(c, 0x0011EB50, 0x005C35FE);  // 005C35F9 call 0x0011EB50
    CallAt(c, 0x005BD570, 0x005C3603);  // 005C35FE call 0x005BD570
    c.ecx = R32(c.esp + 0xCu);  // 005C3603 mov ecx, [esp+0x0C]
    W32(c.fs_base, c.ecx);  // 005C3607 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x18u;  // 005C360E add esp, 0x18
    return Ret(c);  // 005C3611 ret
}

// BroLvl_gela_Scr_StartThread_ent_GELA_3_Wait_5C52E0 (005C52E0): a piece of Scr_StartThread_ent_GELA_3 (+0x620); the texts trig_evnt10_HouseB_1, <Squadmate> - We got enemy infantry in the streets below Sarge! I think they're moving into the building we just left., Sarge - Push the planks off the window so that they can't follow us. Let's get out of here., 1045, trig_evnt10_HouseB_2, <Pointman> - Sarge, there's more in the backyard. We're surrounded!, trig_evnt10_kcheck1040, 1050; calls ScriptString_FromText, BroLvl_gela_WaitTriggerOff, ScrCall_SendGameMessageBoldCStr_GELA, Scr_Wait, BroLvl_gela_SetFriendlyChain, BroLvl_gela_DelayedTriggerOff
void BroLvl_gela_Scr_StartThread_ent_GELA_3_Wait_5C52E0(X86Context& c) {
    Push(c, c.ecx);  // 005C52E0 push ecx
    Push(c, c.ecx);  // 005C52E1 push ecx
    c.ecx = c.esp;  // 005C52E2 mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 005C52E4 mov [esp+0x04], esp
    Push(c, 0x809CE0u);  // 005C52E8 push 0x809CE0
    CallAt(c, 0x0011EB50, 0x005C52F2);  // 005C52ED call 0x0011EB50
    CallAt(c, 0x005BD600, 0x005C52F7);  // 005C52F2 call 0x005BD600
    Push(c, 0x809C68u);  // 005C52F7 push 0x809C68
    CallAt(c, 0x006025B0, 0x005C5301);  // 005C52FC call 0x006025B0
    Push(c, 0x3FC00000u);  // 005C5301 push 0x3FC00000
    CallAt(c, 0x0011E4F0, 0x005C530B);  // 005C5306 call 0x0011E4F0
    Push(c, 0x809C08u);  // 005C530B push 0x809C08
    CallAt(c, 0x006025B0, 0x005C5315);  // 005C5310 call 0x006025B0
    Push(c, 0x40000000u);  // 005C5315 push 0x40000000
    CallAt(c, 0x0011E4F0, 0x005C531F);  // 005C531A call 0x0011E4F0
    c.esp = c.esp + 0x10u;  // 005C531F add esp, 0x10
    c.ecx = c.esp;  // 005C5322 mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 005C5324 mov [esp+0x04], esp
    Push(c, 0x809BFCu);  // 005C5328 push 0x809BFC
    CallAt(c, 0x0011EB50, 0x005C5332);  // 005C532D call 0x0011EB50
    CallAt(c, 0x005BD570, 0x005C5337);  // 005C5332 call 0x005BD570
    c.ecx = c.esp;  // 005C5337 mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 005C5339 mov [esp+0x04], esp
    Push(c, 0x809BE4u);  // 005C533D push 0x809BE4
    CallAt(c, 0x0011EB50, 0x005C5347);  // 005C5342 call 0x0011EB50
    CallAt(c, 0x005BD600, 0x005C534C);  // 005C5347 call 0x005BD600
    Push(c, 0x809BA0u);  // 005C534C push 0x809BA0
    CallAt(c, 0x006025B0, 0x005C5356);  // 005C5351 call 0x006025B0
    Push(c, 0x809B10u);  // 005C5356 push 0x809B10
    CallAt(c, 0x006025B0, 0x005C5360);  // 005C535B call 0x006025B0
    Push(c, 0x3DCCCCCDu);  // 005C5360 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x005C536A);  // 005C5365 call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 005C536A add esp, 0x0C
    c.ecx = c.esp;  // 005C536D mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 005C536F mov [esp+0x04], esp
    Push(c, 0x809AF8u);  // 005C5373 push 0x809AF8
    CallAt(c, 0x0011EB50, 0x005C537D);  // 005C5378 call 0x0011EB50
    CallAt(c, 0x005C30F0, 0x005C5382);  // 005C537D call 0x005C30F0
    c.ecx = c.esp;  // 005C5382 mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 005C5384 mov [esp+0x04], esp
    Push(c, 0x809AF0u);  // 005C5388 push 0x809AF0
    CallAt(c, 0x0011EB50, 0x005C5392);  // 005C538D call 0x0011EB50
    CallAt(c, 0x005BD570, 0x005C5397);  // 005C5392 call 0x005BD570
    c.esp = c.esp + 0x8u;  // 005C5397 add esp, 0x08
    return Ret(c);  // 005C539A ret
}

// BroLvl_gela_WaitLoop_5C800D (005C800D): a piece of FUN_005c7f20 (+0xED); calls Scr_Wait, DynArray_Resize, Scr_Free; the script interface's 0x92268C; a loop
void BroLvl_gela_WaitLoop_5C800D(X86Context& c) {
    uint32_t ua = 0;
    c.ecx = c.ecx;  // 005C800D lea ecx, [ecx]
loc_005C8010:
    Push(c, c.ebx);  // 005C8010 push ebx
    CallAt(c, 0x0011E4F0, 0x005C8016);  // 005C8011 call 0x0011E4F0
    c.eax = R32(c.esp + 0x4Cu);  // 005C8016 mov eax, [esp+0x4C]
    c.esp = c.esp + 0x4u;  // 005C801A add esp, 0x04
    if (c.esi >= c.eax) {  // 005C801F jb 0x005C8036
        c.eax = c.esi + 0x1u;  // 005C8021 lea eax, [esi+0x01]
        c.edx = c.eax + 0x3u;  // 005C8024 lea edx, [eax+0x03]
        Push(c, c.edx);  // 005C8027 push edx
        Push(c, c.eax);  // 005C8028 push eax
        c.ecx = c.esp + 0x48u;  // 005C8029 lea ecx, [esp+0x48]
        CallAt(c, 0x00015A90, 0x005C8032);  // 005C802D call 0x00015A90
        c.ebp = R32(c.esp + 0x40u);  // 005C8032 mov ebp, [esp+0x40]
    }
    c.eax = R32(0x921EBCu);  // 005C8036 mov eax, [0x00921EBC]
    c.eax = R32(c.eax + 0x7F8u);  // 005C803B mov eax, [eax+0x7F8]
    c.ecx = R32(c.ebp + c.esi * 4);  // 005C8041 mov ecx, [ebp+esi*4]
    Push(c, c.eax);  // 005C8045 push eax
    Push(c, c.ecx);  // 005C8046 push ecx
    CallAt(c, R32(0x92268Cu), 0x005C804D);  // 005C8047 call [0x0092268C]
    c.esp = c.esp + 0x8u;  // 005C804D add esp, 0x08
    c.esi = c.esi + 1u;  // 005C8050 inc esi
    c.eax = 0u;  // 005C8051 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.edi)) ? 1u : 0u);  // 005C8055 setl al
    if (c.eax != 0) goto loc_005C8010;  // 005C805A jnz 0x005C8010
    ua = c.ebp;
    W32(c.esp + 0x34u, 0xFFFFFFFFu);  // 005C805E mov dword ptr [esp+0x34], 0xFFFFFFFF
    if (ua != 0) {  // 005C8066 jz 0x005C8071
        Push(c, c.ebp);  // 005C8068 push ebp
        CallAt(c, 0x002F5E10, 0x005C806E);  // 005C8069 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005C806E add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x2Cu);  // 005C8071 mov ecx, [esp+0x2C]
    c.edi = Pop(c);  // 005C8075 pop edi
    c.esi = Pop(c);  // 005C8076 pop esi
    c.ebp = Pop(c);  // 005C8077 pop ebp
    c.ebx = Pop(c);  // 005C8078 pop ebx
    W32(c.fs_base, c.ecx);  // 005C8079 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x28u;  // 005C8080 add esp, 0x28
    return Ret(c);  // 005C8083 ret
}

// BroLvl_gela_SpawnHigginsProp_WaitLoop_5C8A90 (005C8A90): a piece of BroLvl_gela_SpawnHigginsProp (+0x160); calls Scr_Wait, DynArray_Resize; the script interface's 0x9223A0; a loop
void BroLvl_gela_SpawnHigginsProp_WaitLoop_5C8A90(X86Context& c) {
    Push(c, c.esi);  // 005C8A90 push esi
    Push(c, 0x40000000u);  // 005C8A91 push 0x40000000
    CallAt(c, 0x0011E4F0, 0x005C8A9B);  // 005C8A96 call 0x0011E4F0
    c.eax = R32(0x921EBCu);  // 005C8A9B mov eax, [0x00921EBC]
    c.ecx = R32(c.eax + 0x8B4u);  // 005C8AA0 mov ecx, [eax+0x8B4]
    c.esp = c.esp + 0x4u;  // 005C8AA6 add esp, 0x04
    c.esi = 0u;  // 005C8AA9 xor esi, esi
    if (int32_t(c.ecx) <= 0) goto loc_005C8AF9;  // 005C8AAD jle 0x005C8AF9
    Push(c, c.edi);  // 005C8AAF push edi
loc_005C8AB0:
    c.edi = c.eax + 0x8ACu;  // 005C8AB0 lea edi, [eax+0x8AC]
    if (c.esi < R32(c.edi + 0x8u)) {  // 005C8AB9 jnb 0x005C8AC2
        c.eax = R32(c.edi);  // 005C8ABB mov eax, [edi]
        c.eax = c.eax + c.esi * 4;  // 005C8ABD lea eax, [eax+esi*4]
        goto loc_005C8AD6;  // 005C8AC0 jmp 0x005C8AD6
    }
    c.eax = c.esi + 0x1u;  // 005C8AC2 lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 005C8AC5 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 005C8AC8 push ecx
    Push(c, c.eax);  // 005C8AC9 push eax
    c.ecx = c.edi;  // 005C8ACA mov ecx, edi
    CallAt(c, 0x00015A90, 0x005C8AD1);  // 005C8ACC call 0x00015A90
    c.edx = R32(c.edi);  // 005C8AD1 mov edx, [edi]
    c.eax = c.edx + c.esi * 4;  // 005C8AD3 lea eax, [edx+esi*4]
loc_005C8AD6:
    c.eax = R32(c.eax);  // 005C8AD6 mov eax, [eax]
    Push(c, 0x0u);  // 005C8AD8 push 0x00
    Push(c, 0x1u);  // 005C8ADA push 0x01
    Push(c, 0x0u);  // 005C8ADC push 0x00
    Push(c, c.eax);  // 005C8ADE push eax
    CallAt(c, R32(0x9223A0u), 0x005C8AE5);  // 005C8ADF call [0x009223A0]
    c.eax = R32(0x921EBCu);  // 005C8AE5 mov eax, [0x00921EBC]
    c.ecx = R32(c.eax + 0x8B4u);  // 005C8AEA mov ecx, [eax+0x8B4]
    c.esp = c.esp + 0x10u;  // 005C8AF0 add esp, 0x10
    c.esi = c.esi + 1u;  // 005C8AF3 inc esi
    if (int32_t(c.esi) < int32_t(c.ecx)) goto loc_005C8AB0;  // 005C8AF6 jl 0x005C8AB0
    c.edi = Pop(c);  // 005C8AF8 pop edi
loc_005C8AF9:
    c.esi = Pop(c);  // 005C8AF9 pop esi
    return Ret(c);  // 005C8AFA ret
}

// BroLvl_gela_WaitLoop_5C94BD (005C94BD): a piece of FUN_005c9490 (+0x2D); calls DynArray_Resize, Scr_Wait; the script interface's 0x92222C, 0x922524, 0x922794; a loop; no return of its own (runs on or jumps on)
void BroLvl_gela_WaitLoop_5C94BD(X86Context& c) {
    c.ecx = c.ecx;  // 005C94BD lea ecx, [ecx]
loc_005C94C0:
    Push(c, 0x3u);  // 005C94C0 push 0x03
    CallAt(c, R32(0x92222Cu), 0x005C94C8);  // 005C94C2 call [0x0092222C]
    c.esi = c.eax;  // 005C94C8 mov esi, eax
    c.eax = R32(c.esp + 0x44u);  // 005C94CA mov eax, [esp+0x44]
    c.esp = c.esp + 0x4u;  // 005C94CE add esp, 0x04
    if (c.esi >= c.eax) {  // 005C94D3 jb 0x005C94EA
        c.eax = c.esi + 0x4u;  // 005C94D5 lea eax, [esi+0x04]
        Push(c, c.eax);  // 005C94D8 push eax
        c.ecx = c.esi + 0x1u;  // 005C94D9 lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 005C94DC push ecx
        c.ecx = c.esp + 0x40u;  // 005C94DD lea ecx, [esp+0x40]
        CallAt(c, 0x00015A90, 0x005C94E6);  // 005C94E1 call 0x00015A90
        c.edi = R32(c.esp + 0x38u);  // 005C94E6 mov edi, [esp+0x38]
    }
    LoadSS(c, 0, R32(0x922EB8u));  // 005C94EA movss xmm0, dword ptr [0x00922EB8]
    c.eax = c.edi + c.esi * 4;  // 005C94F2 lea eax, [edi+esi*4]
    c.eax = R32(c.eax);  // 005C94F5 mov eax, [eax]
    c.edx = c.esp + 0xCu;  // 005C94F7 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 005C94FB push edx
    Push(c, c.eax);  // 005C94FC push eax
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 005C94FD movss [esp+0x14], xmm0
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 005C9503 movss [esp+0x18], xmm0
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 005C9509 movss [esp+0x1C], xmm0
    CallAt(c, R32(0x922524u), 0x005C9515);  // 005C950F call [0x00922524]
    c.ecx = R32(c.esp + 0x14u);  // 005C9515 mov ecx, [esp+0x14]
    c.edx = R32(c.esp + 0x18u);  // 005C9519 mov edx, [esp+0x18]
    c.eax = R32(c.esp + 0x1Cu);  // 005C951D mov eax, [esp+0x1C]
    Push(c, 0x0u);  // 005C9521 push 0x00
    Push(c, 0x0u);  // 005C9523 push 0x00
    W32(c.esp + 0x28u, c.ecx);  // 005C9525 mov [esp+0x28], ecx
    Push(c, 0x41100000u);  // 005C9529 push 0x41100000
    c.ecx = c.esp + 0x2Cu;  // 005C952E lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 005C9532 push ecx
    Push(c, c.ebx);  // 005C9533 push ebx
    W32(c.esp + 0x38u, c.edx);  // 005C9534 mov [esp+0x38], edx
    W32(c.esp + 0x3Cu, c.eax);  // 005C9538 mov [esp+0x3C], eax
    CallAt(c, R32(0x922794u), 0x005C9542);  // 005C953C call [0x00922794]
    Push(c, 0x41100000u);  // 005C9542 push 0x41100000
    CallAt(c, 0x0011E4F0, 0x005C954C);  // 005C9547 call 0x0011E4F0
    c.esp = c.esp + 0x20u;  // 005C954C add esp, 0x20
    goto loc_005C94C0;  // 005C954F jmp 0x005C94C0
}

// BroLvl_gela_RunOn_5D5600 (005D5600): calls PtrVector_Assign_PROLOGUE_45C270, ScriptString_Copy, FUN_005c7850, ScriptString_Release; an SEH frame
void BroLvl_gela_RunOn_5D5600(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005D5600 push 0xFFFFFFFF
    Push(c, 0x350931u);  // 005D5602 push 0x350931
    c.eax = R32(c.fs_base);  // 005D5607 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005D560D push eax
    W32(c.fs_base, c.esp);  // 005D560E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 005D5615 push ecx
    Push(c, c.ebx);  // 005D5616 push ebx
    c.eax = R32(0x921EBCu);  // 005D5617 mov eax, [0x00921EBC]
    c.esp = c.esp - 0xCu;  // 005D561C sub esp, 0x0C
    c.ecx = c.esp;  // 005D561F mov ecx, esp
    c.ebx = 0u;  // 005D5621 xor ebx, ebx
    c.eax = c.eax + 0x8ACu;  // 005D5623 add eax, 0x8AC
    W32(c.esp + 0x10u, c.esp);  // 005D5628 mov [esp+0x10], esp
    Push(c, c.eax);  // 005D562C push eax
    W32(c.esp + 0x20u, c.ebx);  // 005D562D mov [esp+0x20], ebx
    W32(c.ecx, c.ebx);  // 005D5631 mov [ecx], ebx
    W32(c.ecx + 0x4u, c.ebx);  // 005D5633 mov [ecx+0x04], ebx
    W32(c.ecx + 0x8u, c.ebx);  // 005D5636 mov [ecx+0x08], ebx
    CallAt(c, 0x0045C270, 0x005D563E);  // 005D5639 call 0x0045C270
    c.eax = R32(c.esp + 0x28u);  // 005D563E mov eax, [esp+0x28]
    Push(c, c.eax);  // 005D5642 push eax
    Push(c, c.ecx);  // 005D5643 push ecx
    c.edx = c.esp + 0x2Cu;  // 005D5644 lea edx, [esp+0x2C]
    c.ecx = c.esp;  // 005D5648 mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 005D564A mov [esp+0x30], esp
    Push(c, c.edx);  // 005D564E push edx
    W8(c.esp + 0x28u, uint8_t(0x1u));  // 005D564F mov byte ptr [esp+0x28], 0x01
    CallAt(c, 0x0011D5E0, 0x005D5659);  // 005D5654 call 0x0011D5E0
    W8(c.esp + 0x24u, uint8_t((c.ebx & 0xFF)));  // 005D5659 mov byte ptr [esp+0x24], bl
    CallAt(c, 0x005C7850, 0x005D5662);  // 005D565D call 0x005C7850
    c.esp = c.esp + 0x14u;  // 005D5662 add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 005D5665 lea ecx, [esp+0x18]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 005D5669 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005D5676);  // 005D5671 call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 005D5676 mov ecx, [esp+0x08]
    W32(c.fs_base, c.ecx);  // 005D567A mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005D5681 pop ebx
    c.esp = c.esp + 0x10u;  // 005D5682 add esp, 0x10
    return Ret(c);  // 005D5685 ret
}

// BroLvl_gela_Event00VehicleEndNodes_RunOn_5D6620 (005D6620): the texts nod_event00_DukwB_end, nod_event00_DukwA_end, pos_event01_prop_vehc_end_6, pos_event01_prop_vehc_end_8, pos_event01_prop_vehc_end_10, pos_event01_prop_vehc_end_11; calls ScriptString_FromText, BroLvl_gela_SpawnDukwPropCovered, BroLvl_gela_SpawnDukwProp, BroLvl_gela_SpawnHigginsProp
void BroLvl_gela_Event00VehicleEndNodes_RunOn_5D6620(X86Context& c) {
    Push(c, c.ecx);  // 005D6620 push ecx
    Push(c, c.ecx);  // 005D6621 push ecx
    c.ecx = c.esp;  // 005D6622 mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 005D6624 mov [esp+0x04], esp
    Push(c, 0x80B734u);  // 005D6628 push 0x80B734
    CallAt(c, 0x0011EB50, 0x005D6632);  // 005D662D call 0x0011EB50
    CallAt(c, 0x005C87D0, 0x005D6637);  // 005D6632 call 0x005C87D0
    c.ecx = c.esp;  // 005D6637 mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 005D6639 mov [esp+0x04], esp
    Push(c, 0x80B71Cu);  // 005D663D push 0x80B71C
    CallAt(c, 0x0011EB50, 0x005D6647);  // 005D6642 call 0x0011EB50
    CallAt(c, 0x005C8670, 0x005D664C);  // 005D6647 call 0x005C8670
    c.ecx = c.esp;  // 005D664C mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 005D664E mov [esp+0x04], esp
    Push(c, 0x80B700u);  // 005D6652 push 0x80B700
    CallAt(c, 0x0011EB50, 0x005D665C);  // 005D6657 call 0x0011EB50
    CallAt(c, 0x005C8930, 0x005D6661);  // 005D665C call 0x005C8930
    c.ecx = c.esp;  // 005D6661 mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 005D6663 mov [esp+0x04], esp
    Push(c, 0x80B6E4u);  // 005D6667 push 0x80B6E4
    CallAt(c, 0x0011EB50, 0x005D6671);  // 005D666C call 0x0011EB50
    CallAt(c, 0x005C87D0, 0x005D6676);  // 005D6671 call 0x005C87D0
    c.ecx = c.esp;  // 005D6676 mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 005D6678 mov [esp+0x04], esp
    Push(c, 0x80B6C4u);  // 005D667C push 0x80B6C4
    CallAt(c, 0x0011EB50, 0x005D6686);  // 005D6681 call 0x0011EB50
    CallAt(c, 0x005C8930, 0x005D668B);  // 005D6686 call 0x005C8930
    c.ecx = c.esp;  // 005D668B mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 005D668D mov [esp+0x04], esp
    Push(c, 0x80B6A4u);  // 005D6691 push 0x80B6A4
    CallAt(c, 0x0011EB50, 0x005D669B);  // 005D6696 call 0x0011EB50
    CallAt(c, 0x005C8930, 0x005D66A0);  // 005D669B call 0x005C8930
    c.esp = c.esp + 0x8u;  // 005D66A0 add esp, 0x08
    return Ret(c);  // 005D66A3 ret
}

// BroLvl_gela_RunOn_5DC050 (005DC050): a piece of FUN_00437f60 (+0xA0); calls ScriptString_Copy, FUN_00430c40, ScriptString_Release; an SEH frame (the same code as BroLvl_prologue_RunOn_438000, 0x00438000, of PROLOGUE)
void BroLvl_gela_RunOn_5DC050(X86Context& c) {
    c.eax = R32(c.fs_base);  // 005DC050 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 005DC056 push 0xFFFFFFFF
    Push(c, 0x351048u);  // 005DC058 push 0x351048
    Push(c, c.eax);  // 005DC05D push eax
    W32(c.fs_base, c.esp);  // 005DC05E mov fs:[0x00000000], esp
    c.ecx = R32(c.esp + 0x28u);  // 005DC065 mov ecx, [esp+0x28]
    c.edx = R32(c.esp + 0x24u);  // 005DC069 mov edx, [esp+0x24]
    c.eax = 0u;  // 005DC06D xor eax, eax
    SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 005DC06F mov al, byte ptr [0x00922ED0]
    W32(c.esp + 0x8u, 0x0u);  // 005DC074 mov dword ptr [esp+0x08], 0x00
    Push(c, c.eax);  // 005DC07C push eax
    Push(c, c.ecx);  // 005DC07D push ecx
    Push(c, c.ecx);  // 005DC07E push ecx
    c.eax = c.esp;  // 005DC07F mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 005DC081 mov [esp+0x34], esp
    W32(c.eax, c.edx);  // 005DC085 mov [eax], edx
    c.eax = R32(c.esp + 0x2Cu);  // 005DC087 mov eax, [esp+0x2C]
    Push(c, c.eax);  // 005DC08B push eax
    Push(c, c.ecx);  // 005DC08C push ecx
    c.edx = c.esp + 0x30u;  // 005DC08D lea edx, [esp+0x30]
    c.ecx = c.esp;  // 005DC091 mov ecx, esp
    W32(c.esp + 0x3Cu, c.esp);  // 005DC093 mov [esp+0x3C], esp
    Push(c, c.edx);  // 005DC097 push edx
    CallAt(c, 0x0011D5E0, 0x005DC09D);  // 005DC098 call 0x0011D5E0
    c.eax = R32(c.esp + 0x2Cu);  // 005DC09D mov eax, [esp+0x2C]
    c.edx = R32(c.esp + 0x24u);  // 005DC0A1 mov edx, [esp+0x24]
    Push(c, c.eax);  // 005DC0A5 push eax
    Push(c, c.ecx);  // 005DC0A6 push ecx
    c.ecx = R32(c.esp + 0x30u);  // 005DC0A7 mov ecx, [esp+0x30]
    c.eax = c.esp;  // 005DC0AB mov eax, esp
    W32(c.esp + 0x44u, c.esp);  // 005DC0AD mov [esp+0x44], esp
    Push(c, c.ecx);  // 005DC0B1 push ecx
    W32(c.eax, c.ecx);  // 005DC0B2 mov [eax], ecx
    c.eax = c.esp;  // 005DC0B4 mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 005DC0B6 mov [esp+0x48], esp
    W32(c.eax, c.edx);  // 005DC0BA mov [eax], edx
    CallAt(c, 0x005D09E0, 0x005DC0C1);  // 005DC0BC call 0x005D09E0
    c.esp = c.esp + 0x20u;  // 005DC0C1 add esp, 0x20
    c.ecx = c.esp + 0x1Cu;  // 005DC0C4 lea ecx, [esp+0x1C]
    W32(c.esp + 0x8u, 0xFFFFFFFFu);  // 005DC0C8 mov dword ptr [esp+0x08], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005DC0D5);  // 005DC0D0 call 0x0011D640
    c.ecx = R32(c.esp);  // 005DC0D5 mov ecx, [esp]
    W32(c.fs_base, c.ecx);  // 005DC0D8 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0xCu;  // 005DC0DF add esp, 0x0C
    return Ret(c);  // 005DC0E2 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(005BD690) { decomp::BroLvl_gela_WaitNotify_5BD690(ctx); }
DECOMP_FUNC(005BDF00) { decomp::BroLvl_gela_Wait_5BDF00(ctx); }
DECOMP_FUNC(005BE2C0) { decomp::BroLvl_gela_Wait_5BE2C0(ctx); }
DECOMP_FUNC(005BE860) { decomp::BroLvl_gela_WaitFramesLoop_5BE860(ctx); }
DECOMP_FUNC(005BFC00) { decomp::BroLvl_gela_RunOn_5BFC00(ctx); }
DECOMP_FUNC(005C00F0) { decomp::BroLvl_gela_WaitTill_5C00F0(ctx); }
DECOMP_FUNC(005C04E0) { decomp::BroLvl_gela_WaitTill_5C04E0(ctx); }
DECOMP_FUNC(005C30F0) { decomp::BroLvl_gela_DelayedTriggerOff_Wait_5C30F0(ctx); }
DECOMP_FUNC(005C3560) { decomp::BroLvl_gela_Event5UpBridge_RunOn_5C3560(ctx); }
DECOMP_FUNC(005C52E0) { decomp::BroLvl_gela_Scr_StartThread_ent_GELA_3_Wait_5C52E0(ctx); }
DECOMP_FUNC(005C800D) { decomp::BroLvl_gela_WaitLoop_5C800D(ctx); }
DECOMP_FUNC(005C8A90) { decomp::BroLvl_gela_SpawnHigginsProp_WaitLoop_5C8A90(ctx); }
DECOMP_FUNC(005C94BD) { decomp::BroLvl_gela_WaitLoop_5C94BD(ctx); }
DECOMP_FUNC(005D5600) { decomp::BroLvl_gela_RunOn_5D5600(ctx); }
DECOMP_FUNC(005D6620) { decomp::BroLvl_gela_Event00VehicleEndNodes_RunOn_5D6620(ctx); }
DECOMP_FUNC(005DC050) { decomp::BroLvl_gela_RunOn_5DC050(ctx); }
