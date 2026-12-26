// script / TUNISIA mission section, agent 2 round 42: tunisia level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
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

// BroLvl_tunisia_KubelwagenDeath_2 (004C55A0): calls ScrField_Slot_D6EAFAD9 ("v_kubelwagen_desert_d1"), Scr_WaitTillOutputEnt_ORAN, ScrField_Slot_E2A39A33 (2 times), DynArray_Resize, ScrCall_ScrEnt_GetScriptNoteworthy, the script interface's GScr_GetEntArray, ScrField_Slot_E2A39A33, DynArray_Resize, ScrField_Slot_D91E5C5B, the script interface's GScr_GetTagOrigin, the script interface's ScrEnt_SetOrigin, ScrField_Slot_E2A39A33, DynArray_Resize, ScrField_Slot_D91E5C5B, the script interface's GScr_GetTagAngles, the script interface's ScrEnt_SetAngles, the script interface's GScr_ForceSpawn, the script interface's ScrActor_SetInt_1378, the script interface's ScrEnt_GetOrigin (2 times), the script interface's Scr_VectorNormalize (2 times), Mission_Call128430_Undef, ScrField_Slot_E2A39A33, DynArray_Resize, the script interface's GScr_Delete, the script interface's ScrEnt_GetOrigin, the script interface's GScr_RadiusDamage, ScrField_Slot_D6EAFAD9, the script interface's GScr_SetModel, the script interface's GScr_PlaySound ("vehicle_explode"), the script interface's ScrEnt_GetOrigin, the script interface's GScr_Earthquake, ScrField_Default_70C2E5BB, the script interface's GScr_Vehicle_SetSpeed; in an SEH frame, its script strings released
void BroLvl_tunisia_KubelwagenDeath_2(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004C55A0 push 0xFFFFFFFF
    Push(c, 0x34466Bu);  // 004C55A2 push 0x34466B
    c.eax = R32(c.fs_base);  // 004C55A7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004C55AD push eax
    W32(c.fs_base, c.esp);  // 004C55AE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x90u;  // 004C55B5 sub esp, 0x90
    Push(c, c.ebx);  // 004C55BB push ebx
    Push(c, c.ebp);  // 004C55BC push ebp
    Push(c, c.esi);  // 004C55BD push esi
    c.esi = R32(c.esp + 0xACu);  // 004C55BE mov esi, [esp+0xAC]
    Push(c, c.edi);  // 004C55C5 push edi
    Push(c, 0x7FDEC0u);  // 004C55C6 push 0x7FDEC0
    Push(c, c.ecx);  // 004C55CB push ecx
    c.eax = c.esp;  // 004C55CC mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 004C55CE mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 004C55D2 mov [eax], esi
    CallAt(c, 0x0012CF80, 0x004C55D9);  // 004C55D4 call 0x0012CF80
    c.esp = c.esp + 0x4u;  // 004C55D9 add esp, 0x04
    c.ecx = c.eax;  // 004C55DC mov ecx, eax
    CallAt(c, 0x0011DD20, 0x004C55E3);  // 004C55DE call 0x0011DD20
    c.ecx = c.esp + 0x10u;  // 004C55E3 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004C55E7 push ecx
    c.eax = 0x6730AE8u;  // 004C55E8 mov eax, 0x6730AE8
    Push(c, c.eax);  // 004C55ED push eax
    Push(c, c.ecx);  // 004C55EE push ecx
    c.eax = c.esp;  // 004C55EF mov eax, esp
    c.ebp = 0u;  // 004C55F1 xor ebp, ebp
    W32(c.esp + 0x1Cu, c.ebp);  // 004C55F3 mov [esp+0x1C], ebp
    W32(c.esp + 0x24u, c.esp);  // 004C55F7 mov [esp+0x24], esp
    W32(c.eax, c.esi);  // 004C55FB mov [eax], esi
    CallAt(c, 0x004B1590, 0x004C5602);  // 004C55FD call 0x004B1590
    c.esp = c.esp + 0xCu;  // 004C5602 add esp, 0x0C
    c.ebx = 0x1u;  // 004C5605 mov ebx, 0x01
loc_004C560A:
    Push(c, c.ecx);  // 004C560A push ecx
    c.eax = c.esp;  // 004C560B mov eax, esp
    W32(c.esp + 0x14u, c.ebp);  // 004C560D mov [esp+0x14], ebp
    W32(c.esp + 0x18u, c.esp);  // 004C5611 mov [esp+0x18], esp
    W32(c.eax, c.esi);  // 004C5615 mov [eax], esi
    CallAt(c, 0x00146C40, 0x004C561C);  // 004C5617 call 0x00146C40
    c.eax = R32(c.eax + 0x8u);  // 004C561C mov eax, [eax+0x08]
    c.ecx = 0u;  // 004C561F xor ecx, ecx
    c.esp = c.esp + 0x4u;  // 004C5621 add esp, 0x04
    c.edx = c.ebx - 0x1u;  // 004C5624 lea edx, [ebx-0x01]
    SetLow8(c.ecx, (int32_t(c.edx) < int32_t(c.eax)) ? 1u : 0u);  // 004C5629 setl cl
    c.eax = c.ecx;  // 004C562C mov eax, ecx
    if (c.eax != 0) {  // 004C5630 jz 0x004C5985
        Push(c, c.ecx);  // 004C5636 push ecx
        c.eax = c.esp;  // 004C5637 mov eax, esp
        W32(c.esp + 0x18u, c.esp);  // 004C5639 mov [esp+0x18], esp
        W32(c.eax, c.esi);  // 004C563D mov [eax], esi
        CallAt(c, 0x00146C40, 0x004C5644);  // 004C563F call 0x00146C40
        c.edi = c.eax;  // 004C5644 mov edi, eax
        c.ecx = R32(c.edi + 0x8u);  // 004C5646 mov ecx, [edi+0x08]
        c.eax = c.ebx - 0x1u;  // 004C5649 lea eax, [ebx-0x01]
        c.esp = c.esp + 0x4u;  // 004C564C add esp, 0x04
        if (c.eax >= c.ecx) {  // 004C5651 jb 0x004C565F
            c.edx = c.ebx + 0x3u;  // 004C5653 lea edx, [ebx+0x03]
            Push(c, c.edx);  // 004C5656 push edx
            Push(c, c.ebx);  // 004C5657 push ebx
            c.ecx = c.edi;  // 004C5658 mov ecx, edi
            CallAt(c, 0x00015A90, 0x004C565F);  // 004C565A call 0x00015A90
        }
        c.eax = R32(c.edi);  // 004C565F mov eax, [edi]
        c.eax = c.eax + c.ebp;  // 004C5661 add eax, ebp
        c.eax = R32(c.eax);  // 004C5663 mov eax, [eax]
        Push(c, c.eax);  // 004C5665 push eax
        CallAt(c, R32(0x922214u), 0x004C566C);  // 004C5666 call [0x00922214]
        c.esp = c.esp + 0x4u;  // 004C566C add esp, 0x04
        if (c.eax != 0) {  // 004C5671 jz 0x004C597C
            c.ecx = c.esp + 0x18u;  // 004C5677 lea ecx, [esp+0x18]
            Push(c, c.ecx);  // 004C567B push ecx
            c.ecx = c.esp + 0xB4u;  // 004C567C lea ecx, [esp+0xB4]
            CallAt(c, 0x0011A0D0, 0x004C5688);  // 004C5683 call 0x0011A0D0
            Push(c, 0x0u);  // 004C5688 push 0x00
            Push(c, 0x0u);  // 004C568A push 0x00
            Push(c, 0x0u);  // 004C568C push 0x00
            Push(c, 0xD786B4Cu);  // 004C568E push 0xD786B4C
            Push(c, c.eax);  // 004C5693 push eax
            W32(c.esp + 0xBCu, 0x0u);  // 004C5694 mov dword ptr [esp+0xBC], 0x00
            CallAt(c, R32(0x9221C4u), 0x004C56A5);  // 004C569F call [0x009221C4]
            c.esp = c.esp + 0x14u;  // 004C56A5 add esp, 0x14
            c.ecx = c.esp + 0x18u;  // 004C56A8 lea ecx, [esp+0x18]
            c.edi = c.eax;  // 004C56AC mov edi, eax
            W32(c.esp + 0xA8u, 0xFFFFFFFFu);  // 004C56AE mov dword ptr [esp+0xA8], 0xFFFFFFFF
            CallAt(c, 0x0011D640, 0x004C56BE);  // 004C56B9 call 0x0011D640
            Push(c, c.edi);  // 004C56BE push edi
            CallAt(c, R32(0x922214u), 0x004C56C5);  // 004C56BF call [0x00922214]
            c.esp = c.esp + 0x4u;  // 004C56C5 add esp, 0x04
            if (c.eax != 0) {  // 004C56CA jz 0x004C5942
                Push(c, c.ecx);  // 004C56D0 push ecx
                c.eax = c.esp;  // 004C56D1 mov eax, esp
                W32(c.esp + 0x18u, c.esp);  // 004C56D3 mov [esp+0x18], esp
                W32(c.eax, c.esi);  // 004C56D7 mov [eax], esi
                CallAt(c, 0x00146C40, 0x004C56DE);  // 004C56D9 call 0x00146C40
                c.ebp = c.eax;  // 004C56DE mov ebp, eax
                c.ecx = R32(c.ebp + 0x8u);  // 004C56E0 mov ecx, [ebp+0x08]
                c.eax = c.ebx - 0x1u;  // 004C56E3 lea eax, [ebx-0x01]
                c.esp = c.esp + 0x4u;  // 004C56E6 add esp, 0x04
                if (c.eax >= c.ecx) {  // 004C56EB jb 0x004C56F9
                    c.edx = c.ebx + 0x3u;  // 004C56ED lea edx, [ebx+0x03]
                    Push(c, c.edx);  // 004C56F0 push edx
                    Push(c, c.ebx);  // 004C56F1 push ebx
                    c.ecx = c.ebp;  // 004C56F2 mov ecx, ebp
                    CallAt(c, 0x00015A90, 0x004C56F9);  // 004C56F4 call 0x00015A90
                }
                c.eax = R32(c.ebp);  // 004C56F9 mov eax, [ebp]
                c.eax = c.eax + R32(c.esp + 0x10u);  // 004C56FC add eax, [esp+0x10]
                c.eax = R32(c.eax);  // 004C5700 mov eax, [eax]
                Push(c, c.ecx);  // 004C5702 push ecx
                c.ecx = c.esp;  // 004C5703 mov ecx, esp
                W32(c.esp + 0x18u, c.esp);  // 004C5705 mov [esp+0x18], esp
                W32(c.ecx, c.eax);  // 004C5709 mov [ecx], eax
                CallAt(c, 0x0012CBB0, 0x004C5710);  // 004C570B call 0x0012CBB0
                LoadSS(c, 0, R32(0x922EB8u));  // 004C5710 movss xmm0, dword ptr [0x00922EB8]
                Push(c, c.eax);  // 004C5718 push eax
                c.ecx = c.esp + 0x54u;  // 004C5719 lea ecx, [esp+0x54]
                Push(c, c.ecx);  // 004C571D push ecx
                Push(c, c.esi);  // 004C571E push esi
                W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 004C571F movss [esp+0x5C], xmm0
                W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 004C5725 movss [esp+0x60], xmm0
                W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 004C572B movss [esp+0x64], xmm0
                CallAt(c, R32(0x92261Cu), 0x004C5737);  // 004C5731 call [0x0092261C]
                c.eax = R32(c.esp + 0x5Cu);  // 004C5737 mov eax, [esp+0x5C]
                c.ecx = R32(c.esp + 0x60u);  // 004C573B mov ecx, [esp+0x60]
                c.esp = c.esp + 0x4u;  // 004C573F add esp, 0x04
                c.edx = c.esp;  // 004C5742 mov edx, esp
                W32(c.edx, c.eax);  // 004C5744 mov [edx], eax
                c.eax = R32(c.esp + 0x60u);  // 004C5746 mov eax, [esp+0x60]
                W32(c.edx + 0x4u, c.ecx);  // 004C574A mov [edx+0x04], ecx
                Push(c, c.edi);  // 004C574D push edi
                W32(c.edx + 0x8u, c.eax);  // 004C574E mov [edx+0x08], eax
                CallAt(c, R32(0x922B24u), 0x004C5757);  // 004C5751 call [0x00922B24]
                c.esp = c.esp + 0xCu;  // 004C5757 add esp, 0x0C
                c.eax = c.esp;  // 004C575A mov eax, esp
                W32(c.esp + 0x18u, c.esp);  // 004C575C mov [esp+0x18], esp
                W32(c.eax, c.esi);  // 004C5760 mov [eax], esi
                CallAt(c, 0x00146C40, 0x004C5767);  // 004C5762 call 0x00146C40
                c.ebp = c.eax;  // 004C5767 mov ebp, eax
                c.ecx = R32(c.ebp + 0x8u);  // 004C5769 mov ecx, [ebp+0x08]
                c.eax = c.ebx - 0x1u;  // 004C576C lea eax, [ebx-0x01]
                c.esp = c.esp + 0x4u;  // 004C576F add esp, 0x04
                if (c.eax >= c.ecx) {  // 004C5774 jb 0x004C5782
                    c.ecx = c.ebx + 0x3u;  // 004C5776 lea ecx, [ebx+0x03]
                    Push(c, c.ecx);  // 004C5779 push ecx
                    Push(c, c.ebx);  // 004C577A push ebx
                    c.ecx = c.ebp;  // 004C577B mov ecx, ebp
                    CallAt(c, 0x00015A90, 0x004C5782);  // 004C577D call 0x00015A90
                }
                c.eax = R32(c.ebp);  // 004C5782 mov eax, [ebp]
                c.ecx = R32(c.esp + 0x10u);  // 004C5785 mov ecx, [esp+0x10]
                c.edx = R32(c.eax + c.ecx * 1);  // 004C5789 mov edx, [eax+ecx*1]
                c.eax = c.eax + c.ecx;  // 004C578C add eax, ecx
                Push(c, c.ecx);  // 004C578E push ecx
                c.ecx = c.esp;  // 004C578F mov ecx, esp
                W32(c.esp + 0x18u, c.esp);  // 004C5791 mov [esp+0x18], esp
                W32(c.ecx, c.edx);  // 004C5795 mov [ecx], edx
                CallAt(c, 0x0012CBB0, 0x004C579C);  // 004C5797 call 0x0012CBB0
                LoadSS(c, 0, R32(0x922EB8u));  // 004C579C movss xmm0, dword ptr [0x00922EB8]
                Push(c, c.eax);  // 004C57A4 push eax
                c.eax = c.esp + 0x48u;  // 004C57A5 lea eax, [esp+0x48]
                Push(c, c.eax);  // 004C57A9 push eax
                Push(c, c.esi);  // 004C57AA push esi
                W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 004C57AB movss [esp+0x50], xmm0
                W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 004C57B1 movss [esp+0x54], xmm0
                W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 004C57B7 movss [esp+0x58], xmm0
                CallAt(c, R32(0x922620u), 0x004C57C3);  // 004C57BD call [0x00922620]
                c.edx = R32(c.esp + 0x50u);  // 004C57C3 mov edx, [esp+0x50]
                c.eax = R32(c.esp + 0x54u);  // 004C57C7 mov eax, [esp+0x54]
                c.esp = c.esp + 0x4u;  // 004C57CB add esp, 0x04
                c.ecx = c.esp;  // 004C57CE mov ecx, esp
                W32(c.ecx, c.edx);  // 004C57D0 mov [ecx], edx
                c.edx = R32(c.esp + 0x54u);  // 004C57D2 mov edx, [esp+0x54]
                W32(c.ecx + 0x4u, c.eax);  // 004C57D6 mov [ecx+0x04], eax
                Push(c, c.edi);  // 004C57D9 push edi
                W32(c.ecx + 0x8u, c.edx);  // 004C57DA mov [ecx+0x08], edx
                CallAt(c, R32(0x922BA4u), 0x004C57E3);  // 004C57DD call [0x00922BA4]
                Push(c, 0x0u);  // 004C57E3 push 0x00
                Push(c, c.edi);  // 004C57E5 push edi
                CallAt(c, R32(0x922520u), 0x004C57EC);  // 004C57E6 call [0x00922520]
                c.edi = c.eax;  // 004C57EC mov edi, eax
                Push(c, 0x0u);  // 004C57EE push 0x00
                Push(c, c.edi);  // 004C57F0 push edi
                CallAt(c, R32(0x922D94u), 0x004C57F7);  // 004C57F1 call [0x00922D94]
                c.eax = c.esp + 0xA8u;  // 004C57F7 lea eax, [esp+0xA8]
                Push(c, c.esi);  // 004C57FE push esi
                Push(c, c.eax);  // 004C57FF push eax
                CallAt(c, R32(0x922B20u), 0x004C5806);  // 004C5800 call [0x00922B20]
                c.ecx = R32(c.eax);  // 004C5806 mov ecx, [eax]
                c.edx = R32(c.eax + 0x4u);  // 004C5808 mov edx, [eax+0x04]
                c.eax = R32(c.eax + 0x8u);  // 004C580B mov eax, [eax+0x08]
                W32(c.esp + 0x44u, c.ecx);  // 004C580E mov [esp+0x44], ecx
                c.ecx = R32(0x921D88u);  // 004C5812 mov ecx, [0x00921D88]
                W32(c.esp + 0x48u, c.edx);  // 004C5818 mov [esp+0x48], edx
                Push(c, c.ecx);  // 004C581C push ecx
                c.edx = c.esp + 0xA8u;  // 004C581D lea edx, [esp+0xA8]
                Push(c, c.edx);  // 004C5824 push edx
                W32(c.esp + 0x54u, c.eax);  // 004C5825 mov [esp+0x54], eax
                CallAt(c, R32(0x922B20u), 0x004C582F);  // 004C5829 call [0x00922B20]
                c.ecx = R32(c.eax);  // 004C582F mov ecx, [eax]
                c.edx = R32(c.eax + 0x4u);  // 004C5831 mov edx, [eax+0x04]
                c.eax = R32(c.eax + 0x8u);  // 004C5834 mov eax, [eax+0x08]
                W32(c.esp + 0x88u, c.ecx);  // 004C5837 mov [esp+0x88], ecx
                LoadSS(c, 2, R32(c.esp + 0x88u));  // 004C583E movss xmm2, dword ptr [esp+0x88]
                c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esp + 0x4Cu);  // 004C5847 subss xmm2, [esp+0x4C]
                W32(c.esp + 0x8Cu, c.edx);  // 004C584D mov [esp+0x8C], edx
                LoadSS(c, 1, R32(c.esp + 0x8Cu));  // 004C5854 movss xmm1, dword ptr [esp+0x8C]
                c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x50u);  // 004C585D subss xmm1, [esp+0x50]
                W32(c.esp + 0x90u, c.eax);  // 004C5863 mov [esp+0x90], eax
                LoadSS(c, 0, R32(c.esp + 0x90u));  // 004C586A movss xmm0, dword ptr [esp+0x90]
                c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x54u);  // 004C5873 subss xmm0, [esp+0x54]
                c.ecx = c.esp + 0x58u;  // 004C5879 lea ecx, [esp+0x58]
                Push(c, c.ecx);  // 004C587D push ecx
                c.edx = c.esp + 0xA4u;  // 004C587E lea edx, [esp+0xA4]
                W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 004C5885 movss [esp+0x64], xmm0
                LoadSS(c, 0, R32(0x922EB8u));  // 004C588B movss xmm0, dword ptr [0x00922EB8]
                Push(c, c.edx);  // 004C5893 push edx
                W32(c.esp + 0x60u, c.xmm[2].u[0]);  // 004C5894 movss [esp+0x60], xmm2
                W32(c.esp + 0x64u, c.xmm[1].u[0]);  // 004C589A movss [esp+0x64], xmm1
                W32(c.esp + 0xA8u, c.xmm[0].u[0]);  // 004C58A0 movss [esp+0xA8], xmm0
                W32(c.esp + 0xACu, c.xmm[0].u[0]);  // 004C58A9 movss [esp+0xAC], xmm0
                W32(c.esp + 0xB0u, c.xmm[0].u[0]);  // 004C58B2 movss [esp+0xB0], xmm0
                CallAt(c, R32(0x922280u), 0x004C58C1);  // 004C58BB call [0x00922280]
                LoadSS(c, 0, R32(c.esp + 0x68u));  // 004C58C1 movss xmm0, dword ptr [esp+0x68]
                c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EB24u));  // 004C58C7 addss xmm0, [0x0083EB24]
                W32(c.esp + 0x68u, c.xmm[0].u[0]);  // 004C58CF movss [esp+0x68], xmm0
                LoadSS(c, 0, R32(0x922EB8u));  // 004C58D5 movss xmm0, dword ptr [0x00922EB8]
                W32(c.esp + 0x6Cu, c.xmm[0].u[0]);  // 004C58DD movss [esp+0x6C], xmm0
                W32(c.esp + 0x70u, c.xmm[0].u[0]);  // 004C58E3 movss [esp+0x70], xmm0
                W32(c.esp + 0x74u, c.xmm[0].u[0]);  // 004C58E9 movss [esp+0x74], xmm0
                c.eax = c.esp + 0x60u;  // 004C58EF lea eax, [esp+0x60]
                Push(c, c.eax);  // 004C58F3 push eax
                c.ecx = c.esp + 0x70u;  // 004C58F4 lea ecx, [esp+0x70]
                Push(c, c.ecx);  // 004C58F8 push ecx
                CallAt(c, R32(0x922280u), 0x004C58FF);  // 004C58F9 call [0x00922280]
                LoadSS(c, 0, R32(0x7F6180u));  // 004C58FF movss xmm0, dword ptr [0x007F6180]
                c.esp = c.esp + 0x3Cu;  // 004C5907 add esp, 0x3C
                c.eax = c.esp;  // 004C590A mov eax, esp
                W32(c.eax, c.xmm[0].u[0]);  // 004C590C movss [eax], xmm0
                c.eax = R32(c.esp + 0x2Cu);  // 004C5910 mov eax, [esp+0x2C]
                c.ecx = R32(c.esp + 0x30u);  // 004C5914 mov ecx, [esp+0x30]
                W32(c.esp + 0x18u, c.esp);  // 004C5918 mov [esp+0x18], esp
                c.esp = c.esp - 0xCu;  // 004C591C sub esp, 0x0C
                c.edx = c.esp;  // 004C591F mov edx, esp
                W32(c.edx, c.eax);  // 004C5921 mov [edx], eax
                c.eax = R32(c.esp + 0x40u);  // 004C5923 mov eax, [esp+0x40]
                W32(c.edx + 0x4u, c.ecx);  // 004C5927 mov [edx+0x04], ecx
                Push(c, c.ecx);  // 004C592A push ecx
                W32(c.edx + 0x8u, c.eax);  // 004C592B mov [edx+0x08], eax
                c.eax = c.esp;  // 004C592E mov eax, esp
                W32(c.esp + 0x28u, c.esp);  // 004C5930 mov [esp+0x28], esp
                W32(c.eax, c.edi);  // 004C5934 mov [eax], edi
                CallAt(c, 0x00132B40, 0x004C593B);  // 004C5936 call 0x00132B40
                c.ebp = R32(c.esp + 0x24u);  // 004C593B mov ebp, [esp+0x24]
                c.esp = c.esp + 0x14u;  // 004C593F add esp, 0x14
            }
            Push(c, c.ecx);  // 004C5942 push ecx
            c.eax = c.esp;  // 004C5943 mov eax, esp
            W32(c.esp + 0x18u, c.esp);  // 004C5945 mov [esp+0x18], esp
            W32(c.eax, c.esi);  // 004C5949 mov [eax], esi
            CallAt(c, 0x00146C40, 0x004C5950);  // 004C594B call 0x00146C40
            c.edi = c.eax;  // 004C5950 mov edi, eax
            c.ecx = R32(c.edi + 0x8u);  // 004C5952 mov ecx, [edi+0x08]
            c.eax = c.ebx - 0x1u;  // 004C5955 lea eax, [ebx-0x01]
            c.esp = c.esp + 0x4u;  // 004C5958 add esp, 0x04
            if (c.eax >= c.ecx) {  // 004C595D jb 0x004C596B
                c.ecx = c.ebx + 0x3u;  // 004C595F lea ecx, [ebx+0x03]
                Push(c, c.ecx);  // 004C5962 push ecx
                Push(c, c.ebx);  // 004C5963 push ebx
                c.ecx = c.edi;  // 004C5964 mov ecx, edi
                CallAt(c, 0x00015A90, 0x004C596B);  // 004C5966 call 0x00015A90
            }
            c.eax = R32(c.edi);  // 004C596B mov eax, [edi]
            c.edx = R32(c.eax + c.ebp * 1);  // 004C596D mov edx, [eax+ebp*1]
            c.eax = c.eax + c.ebp;  // 004C5970 add eax, ebp
            Push(c, c.edx);  // 004C5972 push edx
            CallAt(c, R32(0x922540u), 0x004C5979);  // 004C5973 call [0x00922540]
            c.esp = c.esp + 0x4u;  // 004C5979 add esp, 0x04
        }
        c.ebx = c.ebx + 1u;  // 004C597C inc ebx
        c.ebp = c.ebp + 0x4u;  // 004C597D add ebp, 0x04
        goto loc_004C560A;  // 004C5980 jmp 0x004C560A
    }
    c.eax = c.esp + 0x7Cu;  // 004C5985 lea eax, [esp+0x7C]
    Push(c, c.esi);  // 004C5989 push esi
    Push(c, c.eax);  // 004C598A push eax
    CallAt(c, R32(0x922B20u), 0x004C5991);  // 004C598B call [0x00922B20]
    c.ecx = R32(c.eax);  // 004C5991 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 004C5993 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 004C5996 mov eax, [eax+0x08]
    Push(c, 0x43C80000u);  // 004C5999 push 0x43C80000
    W32(c.esp + 0x28u, c.ecx);  // 004C599E mov [esp+0x28], ecx
    LoadSS(c, 2, R32(c.esp + 0x28u));  // 004C59A2 movss xmm2, dword ptr [esp+0x28]
    Push(c, 0x44480000u);  // 004C59A8 push 0x44480000
    W32(c.esp + 0x34u, c.eax);  // 004C59AD mov [esp+0x34], eax
    LoadSS(c, 0, R32(c.esp + 0x34u));  // 004C59B1 movss xmm0, dword ptr [esp+0x34]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EBE8u));  // 004C59B7 addss xmm0, [0x0083EBE8]
    c.ecx = c.esp + 0x44u;  // 004C59BF lea ecx, [esp+0x44]
    W32(c.esp + 0x30u, c.edx);  // 004C59C3 mov [esp+0x30], edx
    LoadSS(c, 1, R32(c.esp + 0x30u));  // 004C59C7 movss xmm1, dword ptr [esp+0x30]
    Push(c, 0x43000000u);  // 004C59CD push 0x43000000
    Push(c, c.ecx);  // 004C59D2 push ecx
    W32(c.esp + 0x4Cu, c.xmm[2].u[0]);  // 004C59D3 movss [esp+0x4C], xmm2
    W32(c.esp + 0x50u, c.xmm[1].u[0]);  // 004C59D9 movss [esp+0x50], xmm1
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 004C59DF movss [esp+0x54], xmm0
    CallAt(c, R32(0x922428u), 0x004C59EB);  // 004C59E5 call [0x00922428]
    c.esp = c.esp + 0x14u;  // 004C59EB add esp, 0x14
    c.eax = c.esp;  // 004C59EE mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 004C59F0 mov [esp+0x18], esp
    W32(c.eax, c.esi);  // 004C59F4 mov [eax], esi
    CallAt(c, 0x0012CF80, 0x004C59FB);  // 004C59F6 call 0x0012CF80
    Push(c, 0x0u);  // 004C59FB push 0x00
    Push(c, c.eax);  // 004C59FD push eax
    Push(c, c.esi);  // 004C59FE push esi
    CallAt(c, R32(0x922548u), 0x004C5A05);  // 004C59FF call [0x00922548]
    c.esp = c.esp + 0x10u;  // 004C5A05 add esp, 0x10
    Push(c, 0x7F4E40u);  // 004C5A08 push 0x7F4E40
    c.ecx = c.esp + 0x14u;  // 004C5A0D lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004C5A16);  // 004C5A11 call 0x0011EB50
    Push(c, 0x0u);  // 004C5A16 push 0x00
    Push(c, 0x0u);  // 004C5A18 push 0x00
    Push(c, 0x0u);  // 004C5A1A push 0x00
    c.edx = c.esp + 0x1Cu;  // 004C5A1C lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004C5A20 push edx
    Push(c, c.esi);  // 004C5A21 push esi
    W32(c.esp + 0xBCu, 0x1u);  // 004C5A22 mov dword ptr [esp+0xBC], 0x01
    CallAt(c, R32(0x9221DCu), 0x004C5A33);  // 004C5A2D call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 004C5A33 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 004C5A36 lea ecx, [esp+0x10]
    W32(c.esp + 0xA8u, 0xFFFFFFFFu);  // 004C5A3A mov dword ptr [esp+0xA8], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004C5A4A);  // 004C5A45 call 0x0011D640
    c.eax = c.esp + 0x94u;  // 004C5A4A lea eax, [esp+0x94]
    Push(c, c.esi);  // 004C5A51 push esi
    Push(c, c.eax);  // 004C5A52 push eax
    CallAt(c, R32(0x922B20u), 0x004C5A59);  // 004C5A53 call [0x00922B20]
    c.ecx = R32(c.eax);  // 004C5A59 mov ecx, [eax]
    W32(c.esp + 0x6Cu, c.ecx);  // 004C5A5B mov [esp+0x6C], ecx
    c.edx = R32(c.eax + 0x4u);  // 004C5A5F mov edx, [eax+0x04]
    Push(c, 0x44834000u);  // 004C5A62 push 0x44834000
    c.ecx = c.esp + 0x70u;  // 004C5A67 lea ecx, [esp+0x70]
    Push(c, c.ecx);  // 004C5A6B push ecx
    W32(c.esp + 0x78u, c.edx);  // 004C5A6C mov [esp+0x78], edx
    c.eax = R32(c.eax + 0x8u);  // 004C5A70 mov eax, [eax+0x08]
    Push(c, 0x40400000u);  // 004C5A73 push 0x40400000
    Push(c, 0x3E800000u);  // 004C5A78 push 0x3E800000
    W32(c.esp + 0x84u, c.eax);  // 004C5A7D mov [esp+0x84], eax
    CallAt(c, R32(0x922444u), 0x004C5A8A);  // 004C5A84 call [0x00922444]
    c.esp = c.esp + 0x14u;  // 004C5A8A add esp, 0x14
    c.eax = c.esp;  // 004C5A8D mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 004C5A8F mov [esp+0x18], esp
    W32(c.eax, c.esi);  // 004C5A93 mov [eax], esi
    CallAt(c, 0x0012B360, 0x004C5A9A);  // 004C5A95 call 0x0012B360
    c.ecx = R32(c.eax);  // 004C5A9A mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 004C5A9C add esp, 0x04
    if (c.ecx != 0) {  // 004C5AA1 jz 0x004C5AAA
        Push(c, 0x41000000u);  // 004C5AA3 push 0x41000000
        goto loc_004C5AAF;  // 004C5AA8 jmp 0x004C5AAF
    }
    Push(c, 0x428C0000u);  // 004C5AAA push 0x428C0000
loc_004C5AAF:
    Push(c, 0x0u);  // 004C5AAF push 0x00
    Push(c, c.esi);  // 004C5AB1 push esi
    CallAt(c, R32(0x922890u), 0x004C5AB8);  // 004C5AB2 call [0x00922890]
    c.ecx = R32(c.esp + 0xACu);  // 004C5AB8 mov ecx, [esp+0xAC]
    c.esp = c.esp + 0xCu;  // 004C5ABF add esp, 0x0C
    c.edi = Pop(c);  // 004C5AC2 pop edi
    c.esi = Pop(c);  // 004C5AC3 pop esi
    c.ebp = Pop(c);  // 004C5AC4 pop ebp
    W32(c.fs_base, c.ecx);  // 004C5AC5 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004C5ACC pop ebx
    c.esp = c.esp + 0x9Cu;  // 004C5ACD add esp, 0x9C
    return Ret(c);  // 004C5AD3 ret
}

// BroLvl_tunisia_FlakDeath (004CADD0): calls the script interface's Scr_QueueNotify, Scr_WaitFrames, ScrField_5E241A2A_IsDefined_TUNISIA, ScrIface_Jump9E8, ScriptKeyTable_GetArray, ScrIface_Jump9E8, ScriptKeyTable_GetArray, DynArray_Resize, the script interface's GScr_IsAlive, ScrIface_Jump9E8, ScriptKeyTable_GetArray, DynArray_Resize, the script interface's ScrSentient_SetInt_30, ScrIface_Jump9E8, ScriptKeyTable_GetArray, DynArray_Resize, the script interface's ScrEnt_SetHealth, ScrIface_Jump9E8, ScriptKeyTable_GetArray, DynArray_Resize, the script interface's GScr_Unlink, the script interface's ScrEnt_GetOrigin, ScrIface_Jump9E8, ScriptKeyTable_GetArray, DynArray_Resize, the script interface's ScrEnt_GetOrigin, the script interface's Scr_VectorNormalize, ScrIface_Jump9E8, ScriptKeyTable_GetArray, DynArray_Resize, Mission_Call128430_Undef, the script interface's ScrEnt_GetOrigin, the script interface's ScrEnt_GetHealth, the script interface's GScr_DoDamage, the script interface's GScr_SetModel ("flak88_d1"), the script interface's GScr_PlaySound ("vehicle_explode"), the script interface's ScrEnt_GetOrigin, the script interface's GScr_Earthquake (notify hashes 0xFFFFFFFF, 0xA79D83C5, 0x5E241A2A, 0x44834000, 0x40400000, 0x3E800000); in an SEH frame, its script strings released
void BroLvl_tunisia_FlakDeath(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004CADD0 push 0xFFFFFFFF
    Push(c, 0x344B4Bu);  // 004CADD2 push 0x344B4B
    c.eax = R32(c.fs_base);  // 004CADD7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004CADDD push eax
    W32(c.fs_base, c.esp);  // 004CADDE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x6Cu;  // 004CADE5 sub esp, 0x6C
    Push(c, c.ebx);  // 004CADE8 push ebx
    c.ebx = R32(c.esp + 0x80u);  // 004CADE9 mov ebx, [esp+0x80]
    Push(c, c.ebp);  // 004CADF0 push ebp
    Push(c, c.esi);  // 004CADF1 push esi
    Push(c, c.edi);  // 004CADF2 push edi
    Push(c, 0xA79D83C5u);  // 004CADF3 push 0xA79D83C5
    Push(c, c.ebx);  // 004CADF8 push ebx
    CallAt(c, R32(0x9221A4u), 0x004CADFF);  // 004CADF9 call [0x009221A4]
    Push(c, 0x0u);  // 004CADFF push 0x00
    CallAt(c, 0x0011E540, 0x004CAE06);  // 004CAE01 call 0x0011E540
    c.esp = c.esp + 0x8u;  // 004CAE06 add esp, 0x08
    c.eax = c.esp;  // 004CAE09 mov eax, esp
    W32(c.esp + 0x90u, c.esp);  // 004CAE0B mov [esp+0x90], esp
    c.esi = c.esp + 0x90u;  // 004CAE12 lea esi, [esp+0x90]
    W32(c.eax, c.ebx);  // 004CAE19 mov [eax], ebx
    CallAt(c, 0x004C9BC0, 0x004CAE20);  // 004CAE1B call 0x004C9BC0
    SetLow8(c.eax, uint32_t(R8(c.eax)));  // 004CAE20 mov al, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 004CAE22 add esp, 0x04
    if ((c.eax & 0xFF) == 0) goto loc_004CB12A;  // 004CAE27 jz 0x004CB12A
    LoadSS(c, 0, R32(0x922EB8u));  // 004CAE2D movss xmm0, dword ptr [0x00922EB8]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 004CAE35 movss [esp+0x10], xmm0
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 004CAE3B movss [esp+0x14], xmm0
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 004CAE41 movss [esp+0x18], xmm0
    c.ebp = 0u;  // 004CAE47 xor ebp, ebp
    c.edi = 0x1u;  // 004CAE49 mov edi, 0x01
    c.edi = c.edi;  // 004CAE4E mov edi, edi
loc_004CAE50:
    Push(c, c.ebx);  // 004CAE50 push ebx
    CallAt(c, 0x0011DB20, 0x004CAE56);  // 004CAE51 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 004CAE56 add esp, 0x04
    if (c.eax == 0) {  // 004CAE5B jnz 0x004CAE62
        c.eax = 0x922E94u;  // 004CAE5D mov eax, 0x922E94
    }
    Push(c, 0x5E241A2Au);  // 004CAE62 push 0x5E241A2A
    c.ecx = c.eax;  // 004CAE67 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x004CAE6E);  // 004CAE69 call 0x0045CD50
    c.eax = R32(c.eax + 0x8u);  // 004CAE6E mov eax, [eax+0x08]
    c.edx = 0u;  // 004CAE71 xor edx, edx
    c.ecx = c.edi - 0x1u;  // 004CAE73 lea ecx, [edi-0x01]
    SetLow8(c.edx, (int32_t(c.ecx) < int32_t(c.eax)) ? 1u : 0u);  // 004CAE78 setl dl
    c.eax = c.edx;  // 004CAE7B mov eax, edx
    if (c.eax == 0) goto loc_004CB12A;  // 004CAE7F jz 0x004CB12A
    Push(c, c.ebx);  // 004CAE85 push ebx
    CallAt(c, 0x0011DB20, 0x004CAE8B);  // 004CAE86 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 004CAE8B add esp, 0x04
    if (c.eax == 0) {  // 004CAE90 jnz 0x004CAE97
        c.eax = 0x922E94u;  // 004CAE92 mov eax, 0x922E94
    }
    Push(c, 0x5E241A2Au);  // 004CAE97 push 0x5E241A2A
    c.ecx = c.eax;  // 004CAE9C mov ecx, eax
    CallAt(c, 0x0045CD50, 0x004CAEA3);  // 004CAE9E call 0x0045CD50
    c.esi = c.eax;  // 004CAEA3 mov esi, eax
    c.ecx = R32(c.esi + 0x8u);  // 004CAEA5 mov ecx, [esi+0x08]
    c.eax = c.edi - 0x1u;  // 004CAEA8 lea eax, [edi-0x01]
    if (c.eax >= c.ecx) {  // 004CAEAD jb 0x004CAEBB
        c.eax = c.edi + 0x3u;  // 004CAEAF lea eax, [edi+0x03]
        Push(c, c.eax);  // 004CAEB2 push eax
        Push(c, c.edi);  // 004CAEB3 push edi
        c.ecx = c.esi;  // 004CAEB4 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004CAEBB);  // 004CAEB6 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004CAEBB mov eax, [esi]
    c.eax = c.eax + c.ebp;  // 004CAEBD add eax, ebp
    c.eax = R32(c.eax);  // 004CAEBF mov eax, [eax]
    Push(c, c.eax);  // 004CAEC1 push eax
    CallAt(c, R32(0x922210u), 0x004CAEC8);  // 004CAEC2 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 004CAEC8 add esp, 0x04
    if (c.eax != 0) {  // 004CAECD jz 0x004CB121
        Push(c, c.ebx);  // 004CAED3 push ebx
        CallAt(c, 0x0011DB20, 0x004CAED9);  // 004CAED4 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 004CAED9 add esp, 0x04
        if (c.eax == 0) {  // 004CAEDE jnz 0x004CAEE5
            c.eax = 0x922E94u;  // 004CAEE0 mov eax, 0x922E94
        }
        Push(c, 0x5E241A2Au);  // 004CAEE5 push 0x5E241A2A
        c.ecx = c.eax;  // 004CAEEA mov ecx, eax
        CallAt(c, 0x0045CD50, 0x004CAEF1);  // 004CAEEC call 0x0045CD50
        c.esi = c.eax;  // 004CAEF1 mov esi, eax
        c.ecx = R32(c.esi + 0x8u);  // 004CAEF3 mov ecx, [esi+0x08]
        c.eax = c.edi - 0x1u;  // 004CAEF6 lea eax, [edi-0x01]
        if (c.eax >= c.ecx) {  // 004CAEFB jb 0x004CAF09
            c.ecx = c.edi + 0x3u;  // 004CAEFD lea ecx, [edi+0x03]
            Push(c, c.ecx);  // 004CAF00 push ecx
            Push(c, c.edi);  // 004CAF01 push edi
            c.ecx = c.esi;  // 004CAF02 mov ecx, esi
            CallAt(c, 0x00015A90, 0x004CAF09);  // 004CAF04 call 0x00015A90
        }
        c.eax = R32(c.esi);  // 004CAF09 mov eax, [esi]
        c.edx = R32(c.eax + c.ebp * 1);  // 004CAF0B mov edx, [eax+ebp*1]
        c.eax = c.eax + c.ebp;  // 004CAF0E add eax, ebp
        Push(c, 0x1u);  // 004CAF10 push 0x01
        Push(c, c.edx);  // 004CAF12 push edx
        CallAt(c, R32(0x922E0Cu), 0x004CAF19);  // 004CAF13 call [0x00922E0C]
        Push(c, c.ebx);  // 004CAF19 push ebx
        CallAt(c, 0x0011DB20, 0x004CAF1F);  // 004CAF1A call 0x0011DB20
        c.esp = c.esp + 0xCu;  // 004CAF1F add esp, 0x0C
        if (c.eax == 0) {  // 004CAF24 jnz 0x004CAF2B
            c.eax = 0x922E94u;  // 004CAF26 mov eax, 0x922E94
        }
        Push(c, 0x5E241A2Au);  // 004CAF2B push 0x5E241A2A
        c.ecx = c.eax;  // 004CAF30 mov ecx, eax
        CallAt(c, 0x0045CD50, 0x004CAF37);  // 004CAF32 call 0x0045CD50
        c.esi = c.eax;  // 004CAF37 mov esi, eax
        c.ecx = R32(c.esi + 0x8u);  // 004CAF39 mov ecx, [esi+0x08]
        c.eax = c.edi - 0x1u;  // 004CAF3C lea eax, [edi-0x01]
        if (c.eax >= c.ecx) {  // 004CAF41 jb 0x004CAF4F
            c.eax = c.edi + 0x3u;  // 004CAF43 lea eax, [edi+0x03]
            Push(c, c.eax);  // 004CAF46 push eax
            Push(c, c.edi);  // 004CAF47 push edi
            c.ecx = c.esi;  // 004CAF48 mov ecx, esi
            CallAt(c, 0x00015A90, 0x004CAF4F);  // 004CAF4A call 0x00015A90
        }
        c.eax = R32(c.esi);  // 004CAF4F mov eax, [esi]
        c.ecx = R32(c.eax + c.ebp * 1);  // 004CAF51 mov ecx, [eax+ebp*1]
        c.eax = c.eax + c.ebp;  // 004CAF54 add eax, ebp
        Push(c, 0x19u);  // 004CAF56 push 0x19
        Push(c, c.ecx);  // 004CAF58 push ecx
        CallAt(c, R32(0x922B94u), 0x004CAF5F);  // 004CAF59 call [0x00922B94]
        Push(c, c.ebx);  // 004CAF5F push ebx
        CallAt(c, 0x0011DB20, 0x004CAF65);  // 004CAF60 call 0x0011DB20
        c.esp = c.esp + 0xCu;  // 004CAF65 add esp, 0x0C
        if (c.eax == 0) {  // 004CAF6A jnz 0x004CAF71
            c.eax = 0x922E94u;  // 004CAF6C mov eax, 0x922E94
        }
        Push(c, 0x5E241A2Au);  // 004CAF71 push 0x5E241A2A
        c.ecx = c.eax;  // 004CAF76 mov ecx, eax
        CallAt(c, 0x0045CD50, 0x004CAF7D);  // 004CAF78 call 0x0045CD50
        c.esi = c.eax;  // 004CAF7D mov esi, eax
        c.ecx = R32(c.esi + 0x8u);  // 004CAF7F mov ecx, [esi+0x08]
        c.eax = c.edi - 0x1u;  // 004CAF82 lea eax, [edi-0x01]
        if (c.eax >= c.ecx) {  // 004CAF87 jb 0x004CAF95
            c.edx = c.edi + 0x3u;  // 004CAF89 lea edx, [edi+0x03]
            Push(c, c.edx);  // 004CAF8C push edx
            Push(c, c.edi);  // 004CAF8D push edi
            c.ecx = c.esi;  // 004CAF8E mov ecx, esi
            CallAt(c, 0x00015A90, 0x004CAF95);  // 004CAF90 call 0x00015A90
        }
        c.eax = R32(c.esi);  // 004CAF95 mov eax, [esi]
        c.eax = c.eax + c.ebp;  // 004CAF97 add eax, ebp
        c.eax = R32(c.eax);  // 004CAF99 mov eax, [eax]
        Push(c, c.eax);  // 004CAF9B push eax
        CallAt(c, R32(0x92250Cu), 0x004CAFA2);  // 004CAF9C call [0x0092250C]
        c.eax = c.esp + 0x5Cu;  // 004CAFA2 lea eax, [esp+0x5C]
        Push(c, c.ebx);  // 004CAFA6 push ebx
        Push(c, c.eax);  // 004CAFA7 push eax
        CallAt(c, R32(0x922B20u), 0x004CAFAE);  // 004CAFA8 call [0x00922B20]
        c.ecx = R32(c.eax);  // 004CAFAE mov ecx, [eax]
        c.edx = R32(c.eax + 0x4u);  // 004CAFB0 mov edx, [eax+0x04]
        c.eax = R32(c.eax + 0x8u);  // 004CAFB3 mov eax, [eax+0x08]
        Push(c, c.ebx);  // 004CAFB6 push ebx
        W32(c.esp + 0x38u, c.ecx);  // 004CAFB7 mov [esp+0x38], ecx
        W32(c.esp + 0x3Cu, c.edx);  // 004CAFBB mov [esp+0x3C], edx
        W32(c.esp + 0x40u, c.eax);  // 004CAFBF mov [esp+0x40], eax
        CallAt(c, 0x0011DB20, 0x004CAFC8);  // 004CAFC3 call 0x0011DB20
        c.esp = c.esp + 0x10u;  // 004CAFC8 add esp, 0x10
        if (c.eax == 0) {  // 004CAFCD jnz 0x004CAFD4
            c.eax = 0x922E94u;  // 004CAFCF mov eax, 0x922E94
        }
        Push(c, 0x5E241A2Au);  // 004CAFD4 push 0x5E241A2A
        c.ecx = c.eax;  // 004CAFD9 mov ecx, eax
        CallAt(c, 0x0045CD50, 0x004CAFE0);  // 004CAFDB call 0x0045CD50
        c.esi = c.eax;  // 004CAFE0 mov esi, eax
        c.ecx = R32(c.esi + 0x8u);  // 004CAFE2 mov ecx, [esi+0x08]
        c.eax = c.edi - 0x1u;  // 004CAFE5 lea eax, [edi-0x01]
        if (c.eax >= c.ecx) {  // 004CAFEA jb 0x004CAFF8
            c.ecx = c.edi + 0x3u;  // 004CAFEC lea ecx, [edi+0x03]
            Push(c, c.ecx);  // 004CAFEF push ecx
            Push(c, c.edi);  // 004CAFF0 push edi
            c.ecx = c.esi;  // 004CAFF1 mov ecx, esi
            CallAt(c, 0x00015A90, 0x004CAFF8);  // 004CAFF3 call 0x00015A90
        }
        c.eax = R32(c.esi);  // 004CAFF8 mov eax, [esi]
        c.edx = R32(c.eax + c.ebp * 1);  // 004CAFFA mov edx, [eax+ebp*1]
        c.eax = c.eax + c.ebp;  // 004CAFFD add eax, ebp
        Push(c, c.edx);  // 004CAFFF push edx
        c.eax = c.esp + 0x68u;  // 004CB000 lea eax, [esp+0x68]
        Push(c, c.eax);  // 004CB004 push eax
        CallAt(c, R32(0x922B20u), 0x004CB00B);  // 004CB005 call [0x00922B20]
        c.ecx = R32(c.eax);  // 004CB00B mov ecx, [eax]
        c.edx = R32(c.eax + 0x4u);  // 004CB00D mov edx, [eax+0x04]
        c.eax = R32(c.eax + 0x8u);  // 004CB010 mov eax, [eax+0x08]
        W32(c.esp + 0x24u, c.ecx);  // 004CB013 mov [esp+0x24], ecx
        LoadSS(c, 2, R32(c.esp + 0x24u));  // 004CB017 movss xmm2, dword ptr [esp+0x24]
        c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esp + 0x30u);  // 004CB01D subss xmm2, [esp+0x30]
        W32(c.esp + 0x28u, c.edx);  // 004CB023 mov [esp+0x28], edx
        LoadSS(c, 1, R32(c.esp + 0x28u));  // 004CB027 movss xmm1, dword ptr [esp+0x28]
        c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x34u);  // 004CB02D subss xmm1, [esp+0x34]
        W32(c.esp + 0x2Cu, c.eax);  // 004CB033 mov [esp+0x2C], eax
        LoadSS(c, 0, R32(c.esp + 0x2Cu));  // 004CB037 movss xmm0, dword ptr [esp+0x2C]
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x38u);  // 004CB03D subss xmm0, [esp+0x38]
        W32(c.esp + 0x3Cu, c.xmm[2].u[0]);  // 004CB043 movss [esp+0x3C], xmm2
        c.ecx = R32(c.esp + 0x3Cu);  // 004CB049 mov ecx, [esp+0x3C]
        W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 004CB04D movss [esp+0x44], xmm0
        c.eax = R32(c.esp + 0x44u);  // 004CB053 mov eax, [esp+0x44]
        c.xmm[0] = X86Xmm{};  // 004CB057 xorps xmm0, xmm0
        W32(c.esp + 0x40u, c.xmm[1].u[0]);  // 004CB05A movss [esp+0x40], xmm1
        c.edx = R32(c.esp + 0x40u);  // 004CB060 mov edx, [esp+0x40]
        W32(c.esp + 0x18u, c.ecx);  // 004CB064 mov [esp+0x18], ecx
        c.ecx = c.esp + 0x18u;  // 004CB068 lea ecx, [esp+0x18]
        W32(c.esp + 0x1Cu, c.edx);  // 004CB06C mov [esp+0x1C], edx
        W32(c.esp + 0x20u, c.eax);  // 004CB070 mov [esp+0x20], eax
        Push(c, c.ecx);  // 004CB074 push ecx
        c.edx = c.esp + 0x4Cu;  // 004CB075 lea edx, [esp+0x4C]
        W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 004CB079 movss [esp+0x24], xmm0
        LoadSS(c, 0, R32(0x922EB8u));  // 004CB07F movss xmm0, dword ptr [0x00922EB8]
        Push(c, c.edx);  // 004CB087 push edx
        W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 004CB088 movss [esp+0x50], xmm0
        W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 004CB08E movss [esp+0x54], xmm0
        W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 004CB094 movss [esp+0x58], xmm0
        CallAt(c, R32(0x922280u), 0x004CB0A0);  // 004CB09A call [0x00922280]
        LoadSS(c, 0, R32(0x7F6180u));  // 004CB0A0 movss xmm0, dword ptr [0x007F6180]
        c.esp = c.esp + 0xCu;  // 004CB0A8 add esp, 0x0C
        c.eax = c.esp;  // 004CB0AB mov eax, esp
        W32(c.eax, c.xmm[0].u[0]);  // 004CB0AD movss [eax], xmm0
        c.ecx = R32(c.esp + 0x14u);  // 004CB0B1 mov ecx, [esp+0x14]
        c.edx = R32(c.esp + 0x18u);  // 004CB0B5 mov edx, [esp+0x18]
        W32(c.esp + 0x90u, c.esp);  // 004CB0B9 mov [esp+0x90], esp
        c.esp = c.esp - 0xCu;  // 004CB0C0 sub esp, 0x0C
        c.eax = c.esp;  // 004CB0C3 mov eax, esp
        W32(c.eax, c.ecx);  // 004CB0C5 mov [eax], ecx
        c.ecx = R32(c.esp + 0x28u);  // 004CB0C7 mov ecx, [esp+0x28]
        W32(c.eax + 0x4u, c.edx);  // 004CB0CB mov [eax+0x04], edx
        Push(c, c.ebx);  // 004CB0CE push ebx
        W32(c.eax + 0x8u, c.ecx);  // 004CB0CF mov [eax+0x08], ecx
        CallAt(c, 0x0011DB20, 0x004CB0D7);  // 004CB0D2 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 004CB0D7 add esp, 0x04
        if (c.eax == 0) {  // 004CB0DC jnz 0x004CB0E3
            c.eax = 0x922E94u;  // 004CB0DE mov eax, 0x922E94
        }
        Push(c, 0x5E241A2Au);  // 004CB0E3 push 0x5E241A2A
        c.ecx = c.eax;  // 004CB0E8 mov ecx, eax
        CallAt(c, 0x0045CD50, 0x004CB0EF);  // 004CB0EA call 0x0045CD50
        c.esi = c.eax;  // 004CB0EF mov esi, eax
        c.ecx = R32(c.esi + 0x8u);  // 004CB0F1 mov ecx, [esi+0x08]
        c.eax = c.edi - 0x1u;  // 004CB0F4 lea eax, [edi-0x01]
        if (c.eax >= c.ecx) {  // 004CB0F9 jb 0x004CB107
            c.edx = c.edi + 0x3u;  // 004CB0FB lea edx, [edi+0x03]
            Push(c, c.edx);  // 004CB0FE push edx
            Push(c, c.edi);  // 004CB0FF push edi
            c.ecx = c.esi;  // 004CB100 mov ecx, esi
            CallAt(c, 0x00015A90, 0x004CB107);  // 004CB102 call 0x00015A90
        }
        c.eax = R32(c.esi);  // 004CB107 mov eax, [esi]
        Push(c, c.ecx);  // 004CB109 push ecx
        c.eax = c.eax + c.ebp;  // 004CB10A add eax, ebp
        c.eax = R32(c.eax);  // 004CB10C mov eax, [eax]
        c.ecx = c.esp;  // 004CB10E mov ecx, esp
        W32(c.esp + 0xA0u, c.esp);  // 004CB110 mov [esp+0xA0], esp
        W32(c.ecx, c.eax);  // 004CB117 mov [ecx], eax
        CallAt(c, 0x00132B40, 0x004CB11E);  // 004CB119 call 0x00132B40
        c.esp = c.esp + 0x14u;  // 004CB11E add esp, 0x14
    }
    c.edi = c.edi + 1u;  // 004CB121 inc edi
    c.ebp = c.ebp + 0x4u;  // 004CB122 add ebp, 0x04
    goto loc_004CAE50;  // 004CB125 jmp 0x004CAE50
loc_004CB12A:
    c.ecx = c.esp + 0x64u;  // 004CB12A lea ecx, [esp+0x64]
    Push(c, c.ebx);  // 004CB12E push ebx
    Push(c, c.ecx);  // 004CB12F push ecx
    CallAt(c, R32(0x922B20u), 0x004CB136);  // 004CB130 call [0x00922B20]
    c.edx = R32(c.eax);  // 004CB136 mov edx, [eax]
    W32(c.esp + 0x48u, c.edx);  // 004CB138 mov [esp+0x48], edx
    c.ecx = R32(c.eax + 0x4u);  // 004CB13C mov ecx, [eax+0x04]
    W32(c.esp + 0x4Cu, c.ecx);  // 004CB13F mov [esp+0x4C], ecx
    c.edx = R32(c.eax + 0x8u);  // 004CB143 mov edx, [eax+0x08]
    Push(c, c.ebx);  // 004CB146 push ebx
    W32(c.esp + 0x54u, c.edx);  // 004CB147 mov [esp+0x54], edx
    CallAt(c, R32(0x922B90u), 0x004CB151);  // 004CB14B call [0x00922B90]
    c.eax = c.eax + 0x32u;  // 004CB151 add eax, 0x32
    W32(c.esp + 0x98u, c.eax);  // 004CB154 mov [esp+0x98], eax
    { uint32_t ea = (uint32_t)(c.esp + 0x98u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 004CB15B fild [esp+0x98]
    c.eax = c.esp + 0x4Cu;  // 004CB162 lea eax, [esp+0x4C]
    Push(c, c.eax);  // 004CB166 push eax
    FstpF(c, c.esp + 0x9Cu);  // 004CB167 fstp [esp+0x9C]
    c.ecx = R32(c.esp + 0x9Cu);  // 004CB16E mov ecx, [esp+0x9C]
    Push(c, c.ecx);  // 004CB175 push ecx
    Push(c, c.ebx);  // 004CB176 push ebx
    CallAt(c, R32(0x922558u), 0x004CB17D);  // 004CB177 call [0x00922558]
    c.esp = c.esp + 0x18u;  // 004CB17D add esp, 0x18
    Push(c, 0x7FDE28u);  // 004CB180 push 0x7FDE28
    c.ecx = c.esp + 0x90u;  // 004CB185 lea ecx, [esp+0x90]
    CallAt(c, 0x0011EB50, 0x004CB191);  // 004CB18C call 0x0011EB50
    Push(c, 0x0u);  // 004CB191 push 0x00
    c.edx = c.esp + 0x90u;  // 004CB193 lea edx, [esp+0x90]
    Push(c, c.edx);  // 004CB19A push edx
    Push(c, c.ebx);  // 004CB19B push ebx
    W32(c.esp + 0x90u, 0x0u);  // 004CB19C mov dword ptr [esp+0x90], 0x00
    CallAt(c, R32(0x922548u), 0x004CB1AD);  // 004CB1A7 call [0x00922548]
    c.esi = c.esi | 0xFFFFFFFFu;  // 004CB1AD or esi, 0xFFFFFFFF
    c.esp = c.esp + 0xCu;  // 004CB1B0 add esp, 0x0C
    c.ecx = c.esp + 0x8Cu;  // 004CB1B3 lea ecx, [esp+0x8C]
    W32(c.esp + 0x84u, c.esi);  // 004CB1BA mov [esp+0x84], esi
    CallAt(c, 0x0011D640, 0x004CB1C6);  // 004CB1C1 call 0x0011D640
    Push(c, 0x7F4E40u);  // 004CB1C6 push 0x7F4E40
    c.ecx = c.esp + 0x90u;  // 004CB1CB lea ecx, [esp+0x90]
    CallAt(c, 0x0011EB50, 0x004CB1D7);  // 004CB1D2 call 0x0011EB50
    Push(c, 0x0u);  // 004CB1D7 push 0x00
    Push(c, 0x0u);  // 004CB1D9 push 0x00
    Push(c, 0x0u);  // 004CB1DB push 0x00
    c.eax = c.esp + 0x98u;  // 004CB1DD lea eax, [esp+0x98]
    Push(c, c.eax);  // 004CB1E4 push eax
    Push(c, c.ebx);  // 004CB1E5 push ebx
    W32(c.esp + 0x98u, 0x1u);  // 004CB1E6 mov dword ptr [esp+0x98], 0x01
    CallAt(c, R32(0x9221DCu), 0x004CB1F7);  // 004CB1F1 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 004CB1F7 add esp, 0x14
    c.ecx = c.esp + 0x8Cu;  // 004CB1FA lea ecx, [esp+0x8C]
    W32(c.esp + 0x84u, c.esi);  // 004CB201 mov [esp+0x84], esi
    CallAt(c, 0x0011D640, 0x004CB20D);  // 004CB208 call 0x0011D640
    c.ecx = c.esp + 0x70u;  // 004CB20D lea ecx, [esp+0x70]
    Push(c, c.ebx);  // 004CB211 push ebx
    Push(c, c.ecx);  // 004CB212 push ecx
    CallAt(c, R32(0x922B20u), 0x004CB219);  // 004CB213 call [0x00922B20]
    c.edx = R32(c.eax);  // 004CB219 mov edx, [eax]
    W32(c.esp + 0x54u, c.edx);  // 004CB21B mov [esp+0x54], edx
    c.ecx = R32(c.eax + 0x4u);  // 004CB21F mov ecx, [eax+0x04]
    W32(c.esp + 0x58u, c.ecx);  // 004CB222 mov [esp+0x58], ecx
    c.edx = R32(c.eax + 0x8u);  // 004CB226 mov edx, [eax+0x08]
    Push(c, 0x44834000u);  // 004CB229 push 0x44834000
    c.eax = c.esp + 0x58u;  // 004CB22E lea eax, [esp+0x58]
    Push(c, c.eax);  // 004CB232 push eax
    Push(c, 0x40400000u);  // 004CB233 push 0x40400000
    Push(c, 0x3E800000u);  // 004CB238 push 0x3E800000
    W32(c.esp + 0x6Cu, c.edx);  // 004CB23D mov [esp+0x6C], edx
    CallAt(c, R32(0x922444u), 0x004CB247);  // 004CB241 call [0x00922444]
    c.ecx = R32(c.esp + 0x94u);  // 004CB247 mov ecx, [esp+0x94]
    c.esp = c.esp + 0x18u;  // 004CB24E add esp, 0x18
    c.edi = Pop(c);  // 004CB251 pop edi
    c.esi = Pop(c);  // 004CB252 pop esi
    c.ebp = Pop(c);  // 004CB253 pop ebp
    W32(c.fs_base, c.ecx);  // 004CB254 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004CB25B pop ebx
    c.esp = c.esp + 0x78u;  // 004CB25C add esp, 0x78
    return Ret(c);  // 004CB25F ret
}

// BroLvl_tunisia_EndOn_WaitTill_targetname (004E6D40): calls the script interface's Scr_EndOn, Scr_WaitTill, the script interface's ScrEnt_SetHealth, BroLvl_tunisia_WaitTill_4BED20 ("targetname", "event6_cardoor_node"), the script interface's GScr_IsAlive, BroLvl_tunisia_WaitTill_4BED20 ("targetname", "event6_cover02"), BroLvl_tunisia_AttachDroneDriver ("driver"), the script interface's ScrEnt_SetHealth, the script interface's GScr_Vehicle_StartPath, the script interface's GScr_PlaySoundWithNotify ("TUN_E06LAA_TAN_Wegottasto"), the script interface's GScr_GetVehicleNode ("script_noteworthy", "kubelwagen_rollingdeath_on"), the script interface's GScr_Vehicle_SetWaitNode, Scr_WaitTill, ScrField_Default_70C2E5BB, the script interface's GScr_GetVehicleNode ("script_noteworthy", "kubelwagen_rollingdeath_off"), the script interface's GScr_Vehicle_SetWaitNode, Scr_WaitTill, ScrField_Default_70C2E5BB, the script interface's GScr_GetVehicleNode ("script_noteworthy", "car_invincible"), the script interface's GScr_Vehicle_SetWaitNode, Scr_WaitTill, the script interface's ScrEnt_SetHealth, BroLvl_tunisia_Event6ReinforcementWait_2, Scr_WaitTill, ScrCall_ScrEnt_GetScriptNoteworthy, the script interface's GScr_GetEntArray, the script interface's GScr_Delete (3 times); in an SEH frame, its script strings released
void BroLvl_tunisia_EndOn_WaitTill_targetname(X86Context& c) {
    c.eax = R32(c.fs_base);  // 004E6D40 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 004E6D46 push 0xFFFFFFFF
    Push(c, 0x345B1Eu);  // 004E6D48 push 0x345B1E
    Push(c, c.eax);  // 004E6D4D push eax
    W32(c.fs_base, c.esp);  // 004E6D4E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x18u;  // 004E6D55 sub esp, 0x18
    Push(c, c.ebx);  // 004E6D58 push ebx
    Push(c, c.ebp);  // 004E6D59 push ebp
    c.ebp = R32(c.esp + 0x30u);  // 004E6D5A mov ebp, [esp+0x30]
    Push(c, c.esi);  // 004E6D5E push esi
    Push(c, c.edi);  // 004E6D5F push edi
    Push(c, 0x6730AE8u);  // 004E6D60 push 0x6730AE8
    Push(c, c.ebp);  // 004E6D65 push ebp
    CallAt(c, R32(0x922188u), 0x004E6D6C);  // 004E6D66 call [0x00922188]
    c.eax = R32(0x921D6Cu);  // 004E6D6C mov eax, [0x00921D6C]
    c.esp = c.esp + 0x8u;  // 004E6D71 add esp, 0x08
    if (c.eax != 0) {  // 004E6D76 jz 0x004E6D7D
        c.ecx = c.eax + 0x4u;  // 004E6D78 lea ecx, [eax+0x04]
        goto loc_004E6D7F;  // 004E6D7B jmp 0x004E6D7F
    }
    c.ecx = 0u;  // 004E6D7D xor ecx, ecx
loc_004E6D7F:
    c.eax = 0x6E921C2Fu;  // 004E6D7F mov eax, 0x6E921C2F
    Push(c, c.eax);  // 004E6D84 push eax
    Push(c, c.ecx);  // 004E6D85 push ecx
    c.ecx = R32(c.ecx);  // 004E6D86 mov ecx, [ecx]
    c.eax = c.esp;  // 004E6D88 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004E6D8A mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 004E6D8E mov [eax], ecx
    CallAt(c, 0x0011E570, 0x004E6D95);  // 004E6D90 call 0x0011E570
    Push(c, 0x64u);  // 004E6D95 push 0x64
    Push(c, c.ebp);  // 004E6D97 push ebp
    CallAt(c, R32(0x922B94u), 0x004E6D9E);  // 004E6D98 call [0x00922B94]
    c.esp = c.esp + 0xCu;  // 004E6D9E add esp, 0x0C
    W32(c.esp + 0x18u, c.esp);  // 004E6DA1 mov [esp+0x18], esp
    c.eax = c.esp;  // 004E6DA5 mov eax, esp
    Push(c, c.ecx);  // 004E6DA7 push ecx
    c.ecx = c.esp;  // 004E6DA8 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004E6DAA mov [esp+0x1C], esp
    Push(c, 0x82DDA8u);  // 004E6DAE push 0x82DDA8
    W32(c.eax, 0xAu);  // 004E6DB3 mov dword ptr [eax], 0x0A
    CallAt(c, 0x0011EB50, 0x004E6DBE);  // 004E6DB9 call 0x0011EB50
    Push(c, c.ecx);  // 004E6DBE push ecx
    c.ecx = c.esp;  // 004E6DBF mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004E6DC1 mov [esp+0x1C], esp
    Push(c, 0x7FF6DCu);  // 004E6DC5 push 0x7FF6DC
    W32(c.esp + 0x40u, 0x0u);  // 004E6DCA mov dword ptr [esp+0x40], 0x00
    CallAt(c, 0x0011EB50, 0x004E6DD7);  // 004E6DD2 call 0x0011EB50
    Push(c, c.ecx);  // 004E6DD7 push ecx
    c.eax = c.esp;  // 004E6DD8 mov eax, esp
    c.edi = c.edi | 0xFFFFFFFFu;  // 004E6DDA or edi, 0xFFFFFFFF
    W32(c.esp + 0x24u, c.esp);  // 004E6DDD mov [esp+0x24], esp
    W32(c.eax, c.ebp);  // 004E6DE1 mov [eax], ebp
    W32(c.esp + 0x40u, c.edi);  // 004E6DE3 mov [esp+0x40], edi
    CallAt(c, 0x004BED20, 0x004E6DEC);  // 004E6DE7 call 0x004BED20
    c.esi = R32(c.esp + 0x4Cu);  // 004E6DEC mov esi, [esp+0x4C]
    Push(c, c.esi);  // 004E6DF0 push esi
    CallAt(c, R32(0x922210u), 0x004E6DF7);  // 004E6DF1 call [0x00922210]
    c.esp = c.esp + 0x14u;  // 004E6DF7 add esp, 0x14
    if (c.eax == 0) {  // 004E6DFC jnz 0x004E6E5D
        Push(c, c.ecx);  // 004E6DFE push ecx
        W32(c.esp + 0x18u, c.esp);  // 004E6DFF mov [esp+0x18], esp
        c.eax = c.esp;  // 004E6E03 mov eax, esp
        Push(c, c.ecx);  // 004E6E05 push ecx
        c.ecx = c.esp;  // 004E6E06 mov ecx, esp
        W32(c.esp + 0x1Cu, c.esp);  // 004E6E08 mov [esp+0x1C], esp
        Push(c, 0x82DDA8u);  // 004E6E0C push 0x82DDA8
        W32(c.eax, 0xAu);  // 004E6E11 mov dword ptr [eax], 0x0A
        CallAt(c, 0x0011EB50, 0x004E6E1C);  // 004E6E17 call 0x0011EB50
        Push(c, c.ecx);  // 004E6E1C push ecx
        c.ecx = c.esp;  // 004E6E1D mov ecx, esp
        W32(c.esp + 0x1Cu, c.esp);  // 004E6E1F mov [esp+0x1C], esp
        Push(c, 0x7FF6CCu);  // 004E6E23 push 0x7FF6CC
        W32(c.esp + 0x40u, 0x1u);  // 004E6E28 mov dword ptr [esp+0x40], 0x01
        CallAt(c, 0x0011EB50, 0x004E6E35);  // 004E6E30 call 0x0011EB50
        Push(c, c.ecx);  // 004E6E35 push ecx
        c.eax = c.esp;  // 004E6E36 mov eax, esp
        W32(c.esp + 0x24u, c.esp);  // 004E6E38 mov [esp+0x24], esp
        W32(c.eax, c.ebp);  // 004E6E3C mov [eax], ebp
        W32(c.esp + 0x40u, c.edi);  // 004E6E3E mov [esp+0x40], edi
        CallAt(c, 0x004BED20, 0x004E6E47);  // 004E6E42 call 0x004BED20
        c.esp = c.esp + 0x10u;  // 004E6E47 add esp, 0x10
        c.ecx = R32(c.esp + 0x28u);  // 004E6E4A mov ecx, [esp+0x28]
        W32(c.fs_base, c.ecx);  // 004E6E4E mov fs:[0x00000000], ecx
        c.edi = Pop(c);  // 004E6E55 pop edi
        c.esi = Pop(c);  // 004E6E56 pop esi
        c.ebp = Pop(c);  // 004E6E57 pop ebp
        c.ebx = Pop(c);  // 004E6E58 pop ebx
        c.esp = c.esp + 0x24u;  // 004E6E59 add esp, 0x24
        return Ret(c);  // 004E6E5C ret
    }
    c.xmm[0] = X86Xmm{};  // 004E6E5D xorps xmm0, xmm0
    c.esp = c.esp - 0xCu;  // 004E6E60 sub esp, 0x0C
    c.edx = c.esp;  // 004E6E63 mov edx, esp
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 004E6E65 movss [esp+0x28], xmm0
    c.eax = R32(c.esp + 0x28u);  // 004E6E6B mov eax, [esp+0x28]
    W32(c.edx, c.eax);  // 004E6E6F mov [edx], eax
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 004E6E71 movss [esp+0x2C], xmm0
    c.ecx = R32(c.esp + 0x2Cu);  // 004E6E77 mov ecx, [esp+0x2C]
    W32(c.edx + 0x4u, c.ecx);  // 004E6E7B mov [edx+0x04], ecx
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 004E6E7E movss [esp+0x30], xmm0
    c.eax = R32(c.esp + 0x30u);  // 004E6E84 mov eax, [esp+0x30]
    W32(c.edx + 0x8u, c.eax);  // 004E6E88 mov [edx+0x08], eax
    c.esp = c.esp - 0xCu;  // 004E6E8B sub esp, 0x0C
    c.ecx = c.esp;  // 004E6E8E mov ecx, esp
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 004E6E90 movss [esp+0x34], xmm0
    c.edx = R32(c.esp + 0x34u);  // 004E6E96 mov edx, [esp+0x34]
    W32(c.ecx, c.edx);  // 004E6E9A mov [ecx], edx
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 004E6E9C movss [esp+0x38], xmm0
    c.eax = R32(c.esp + 0x38u);  // 004E6EA2 mov eax, [esp+0x38]
    W32(c.ecx + 0x4u, c.eax);  // 004E6EA6 mov [ecx+0x04], eax
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 004E6EA9 movss [esp+0x3C], xmm0
    c.edx = R32(c.esp + 0x3Cu);  // 004E6EAF mov edx, [esp+0x3C]
    Push(c, c.ecx);  // 004E6EB3 push ecx
    W32(c.ecx + 0x8u, c.edx);  // 004E6EB4 mov [ecx+0x08], edx
    c.ecx = c.esp;  // 004E6EB7 mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 004E6EB9 mov [esp+0x30], esp
    Push(c, 0x7FC068u);  // 004E6EBD push 0x7FC068
    W32(c.esp + 0x58u, c.edi);  // 004E6EC2 mov [esp+0x58], edi
    CallAt(c, 0x0011EB50, 0x004E6ECB);  // 004E6EC6 call 0x0011EB50
    Push(c, c.ecx);  // 004E6ECB push ecx
    c.eax = c.esp;  // 004E6ECC mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 004E6ECE mov [esp+0x34], esp
    Push(c, c.ecx);  // 004E6ED2 push ecx
    W32(c.eax, c.ebp);  // 004E6ED3 mov [eax], ebp
    c.eax = c.esp;  // 004E6ED5 mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 004E6ED7 mov [esp+0x38], esp
    W32(c.eax, c.esi);  // 004E6EDB mov [eax], esi
    CallAt(c, 0x004E6170, 0x004E6EE2);  // 004E6EDD call 0x004E6170
    Push(c, 0xF4240u);  // 004E6EE2 push 0xF4240
    Push(c, c.ebp);  // 004E6EE7 push ebp
    CallAt(c, R32(0x922B94u), 0x004E6EEE);  // 004E6EE8 call [0x00922B94]
    Push(c, c.esi);  // 004E6EEE push esi
    CallAt(c, R32(0x922880u), 0x004E6EF5);  // 004E6EEF call [0x00922880]
    c.esp = c.esp + 0x30u;  // 004E6EF5 add esp, 0x30
    Push(c, 0x7FF6B0u);  // 004E6EF8 push 0x7FF6B0
    c.ecx = c.esp + 0x14u;  // 004E6EFD lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004E6F06);  // 004E6F01 call 0x0011EB50
    c.ecx = R32(0x921D88u);  // 004E6F06 mov ecx, [0x00921D88]
    Push(c, 0x0u);  // 004E6F0C push 0x00
    Push(c, 0x0u);  // 004E6F0E push 0x00
    c.eax = c.esp + 0x18u;  // 004E6F10 lea eax, [esp+0x18]
    Push(c, c.eax);  // 004E6F14 push eax
    Push(c, c.ecx);  // 004E6F15 push ecx
    W32(c.esp + 0x40u, 0x2u);  // 004E6F16 mov dword ptr [esp+0x40], 0x02
    CallAt(c, R32(0x92220Cu), 0x004E6F24);  // 004E6F1E call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 004E6F24 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 004E6F27 lea ecx, [esp+0x10]
    W32(c.esp + 0x30u, c.edi);  // 004E6F2B mov [esp+0x30], edi
    CallAt(c, 0x0011D640, 0x004E6F34);  // 004E6F2F call 0x0011D640
    Push(c, 0x833AB0u);  // 004E6F34 push 0x833AB0
    c.ecx = c.esp + 0x18u;  // 004E6F39 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004E6F42);  // 004E6F3D call 0x0011EB50
    c.ebx = 0x3u;  // 004E6F42 mov ebx, 0x03
    Push(c, 0x7FF694u);  // 004E6F47 push 0x7FF694
    c.ecx = c.esp + 0x14u;  // 004E6F4C lea ecx, [esp+0x14]
    W32(c.esp + 0x34u, c.ebx);  // 004E6F50 mov [esp+0x34], ebx
    CallAt(c, 0x0011EB50, 0x004E6F59);  // 004E6F54 call 0x0011EB50
    Push(c, 0x0u);  // 004E6F59 push 0x00
    Push(c, 0x0u);  // 004E6F5B push 0x00
    c.edx = c.esp + 0x1Cu;  // 004E6F5D lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004E6F61 push edx
    c.eax = c.esp + 0x1Cu;  // 004E6F62 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 004E6F66 push eax
    W8(c.esp + 0x40u, uint8_t(0x4u));  // 004E6F67 mov byte ptr [esp+0x40], 0x04
    CallAt(c, R32(0x9221D0u), 0x004E6F72);  // 004E6F6C call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 004E6F72 add esp, 0x10
    W32(c.esp + 0x38u, c.eax);  // 004E6F75 mov [esp+0x38], eax
    W8(c.esp + 0x30u, uint8_t((c.ebx & 0xFF)));  // 004E6F79 mov byte ptr [esp+0x30], bl
    c.ecx = c.esp + 0x10u;  // 004E6F7D lea ecx, [esp+0x10]
    CallAt(c, 0x0011D640, 0x004E6F86);  // 004E6F81 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 004E6F86 lea ecx, [esp+0x14]
    W32(c.esp + 0x30u, c.edi);  // 004E6F8A mov [esp+0x30], edi
    CallAt(c, 0x0011D640, 0x004E6F93);  // 004E6F8E call 0x0011D640
    c.ecx = c.esp + 0x38u;  // 004E6F93 lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 004E6F97 push ecx
    Push(c, c.esi);  // 004E6F98 push esi
    CallAt(c, R32(0x922888u), 0x004E6F9F);  // 004E6F99 call [0x00922888]
    c.esp = c.esp + 0x8u;  // 004E6F9F add esp, 0x08
    c.eax = 0x1EAC1477u;  // 004E6FA2 mov eax, 0x1EAC1477
    Push(c, c.eax);  // 004E6FA7 push eax
    Push(c, c.ecx);  // 004E6FA8 push ecx
    c.eax = c.esp;  // 004E6FA9 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004E6FAB mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 004E6FAF mov [eax], esi
    CallAt(c, 0x0011E570, 0x004E6FB6);  // 004E6FB1 call 0x0011E570
    c.esp = c.esp + 0x4u;  // 004E6FB6 add esp, 0x04
    c.eax = c.esp;  // 004E6FB9 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 004E6FBB mov [esp+0x18], esp
    W32(c.eax, c.esi);  // 004E6FBF mov [eax], esi
    CallAt(c, 0x0012B360, 0x004E6FC6);  // 004E6FC1 call 0x0012B360
    c.esp = c.esp + 0x4u;  // 004E6FC6 add esp, 0x04
    Push(c, 0x833AB0u);  // 004E6FC9 push 0x833AB0
    c.ecx = c.esp + 0x14u;  // 004E6FCE lea ecx, [esp+0x14]
    W32(c.eax, 0x1u);  // 004E6FD2 mov dword ptr [eax], 0x01
    CallAt(c, 0x0011EB50, 0x004E6FDD);  // 004E6FD8 call 0x0011EB50
    c.ebx = 0x5u;  // 004E6FDD mov ebx, 0x05
    Push(c, 0x7FF678u);  // 004E6FE2 push 0x7FF678
    c.ecx = c.esp + 0x18u;  // 004E6FE7 lea ecx, [esp+0x18]
    W32(c.esp + 0x34u, c.ebx);  // 004E6FEB mov [esp+0x34], ebx
    CallAt(c, 0x0011EB50, 0x004E6FF4);  // 004E6FEF call 0x0011EB50
    Push(c, 0x0u);  // 004E6FF4 push 0x00
    Push(c, 0x0u);  // 004E6FF6 push 0x00
    c.edx = c.esp + 0x18u;  // 004E6FF8 lea edx, [esp+0x18]
    Push(c, c.edx);  // 004E6FFC push edx
    c.eax = c.esp + 0x20u;  // 004E6FFD lea eax, [esp+0x20]
    Push(c, c.eax);  // 004E7001 push eax
    W8(c.esp + 0x40u, uint8_t(0x6u));  // 004E7002 mov byte ptr [esp+0x40], 0x06
    CallAt(c, R32(0x9221D0u), 0x004E700D);  // 004E7007 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 004E700D add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 004E7010 lea ecx, [esp+0x14]
    W32(c.esp + 0x38u, c.eax);  // 004E7014 mov [esp+0x38], eax
    W8(c.esp + 0x30u, uint8_t((c.ebx & 0xFF)));  // 004E7018 mov byte ptr [esp+0x30], bl
    CallAt(c, 0x0011D640, 0x004E7021);  // 004E701C call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 004E7021 lea ecx, [esp+0x10]
    W32(c.esp + 0x30u, c.edi);  // 004E7025 mov [esp+0x30], edi
    CallAt(c, 0x0011D640, 0x004E702E);  // 004E7029 call 0x0011D640
    c.ecx = c.esp + 0x38u;  // 004E702E lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 004E7032 push ecx
    Push(c, c.esi);  // 004E7033 push esi
    CallAt(c, R32(0x922888u), 0x004E703A);  // 004E7034 call [0x00922888]
    c.esp = c.esp + 0x8u;  // 004E703A add esp, 0x08
    c.eax = 0x1EAC1477u;  // 004E703D mov eax, 0x1EAC1477
    Push(c, c.eax);  // 004E7042 push eax
    Push(c, c.ecx);  // 004E7043 push ecx
    c.eax = c.esp;  // 004E7044 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004E7046 mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 004E704A mov [eax], esi
    CallAt(c, 0x0011E570, 0x004E7051);  // 004E704C call 0x0011E570
    c.esp = c.esp + 0x4u;  // 004E7051 add esp, 0x04
    c.eax = c.esp;  // 004E7054 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 004E7056 mov [esp+0x18], esp
    W32(c.eax, c.esi);  // 004E705A mov [eax], esi
    CallAt(c, 0x0012B360, 0x004E7061);  // 004E705C call 0x0012B360
    c.esp = c.esp + 0x4u;  // 004E7061 add esp, 0x04
    Push(c, 0x833AB0u);  // 004E7064 push 0x833AB0
    c.ecx = c.esp + 0x14u;  // 004E7069 lea ecx, [esp+0x14]
    W32(c.eax, 0x0u);  // 004E706D mov dword ptr [eax], 0x00
    CallAt(c, 0x0011EB50, 0x004E7078);  // 004E7073 call 0x0011EB50
    c.ebx = 0x7u;  // 004E7078 mov ebx, 0x07
    Push(c, 0x7FF668u);  // 004E707D push 0x7FF668
    c.ecx = c.esp + 0x18u;  // 004E7082 lea ecx, [esp+0x18]
    W32(c.esp + 0x34u, c.ebx);  // 004E7086 mov [esp+0x34], ebx
    CallAt(c, 0x0011EB50, 0x004E708F);  // 004E708A call 0x0011EB50
    W8(c.esp + 0x30u, uint8_t(0x8u));  // 004E708F mov byte ptr [esp+0x30], 0x08
    Push(c, 0x0u);  // 004E7094 push 0x00
    Push(c, 0x0u);  // 004E7096 push 0x00
    c.edx = c.esp + 0x18u;  // 004E7098 lea edx, [esp+0x18]
    Push(c, c.edx);  // 004E709C push edx
    c.eax = c.esp + 0x20u;  // 004E709D lea eax, [esp+0x20]
    Push(c, c.eax);  // 004E70A1 push eax
    CallAt(c, R32(0x9221D0u), 0x004E70A8);  // 004E70A2 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 004E70A8 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 004E70AB lea ecx, [esp+0x14]
    W32(c.esp + 0x38u, c.eax);  // 004E70AF mov [esp+0x38], eax
    W8(c.esp + 0x30u, uint8_t((c.ebx & 0xFF)));  // 004E70B3 mov byte ptr [esp+0x30], bl
    CallAt(c, 0x0011D640, 0x004E70BC);  // 004E70B7 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 004E70BC lea ecx, [esp+0x10]
    W32(c.esp + 0x30u, c.edi);  // 004E70C0 mov [esp+0x30], edi
    CallAt(c, 0x0011D640, 0x004E70C9);  // 004E70C4 call 0x0011D640
    c.ecx = c.esp + 0x38u;  // 004E70C9 lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 004E70CD push ecx
    Push(c, c.esi);  // 004E70CE push esi
    CallAt(c, R32(0x922888u), 0x004E70D5);  // 004E70CF call [0x00922888]
    c.esp = c.esp + 0x8u;  // 004E70D5 add esp, 0x08
    c.eax = 0x1EAC1477u;  // 004E70D8 mov eax, 0x1EAC1477
    Push(c, c.eax);  // 004E70DD push eax
    Push(c, c.ecx);  // 004E70DE push ecx
    c.eax = c.esp;  // 004E70DF mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004E70E1 mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 004E70E5 mov [eax], esi
    CallAt(c, 0x0011E570, 0x004E70EC);  // 004E70E7 call 0x0011E570
    Push(c, 0xF4240u);  // 004E70EC push 0xF4240
    Push(c, c.esi);  // 004E70F1 push esi
    CallAt(c, R32(0x922B94u), 0x004E70F8);  // 004E70F2 call [0x00922B94]
    c.edx = R32(0x921D6Cu);  // 004E70F8 mov edx, [0x00921D6C]
    c.esp = c.esp + 0x10u;  // 004E70FE add esp, 0x10
    W32(c.edx + 0x8C0u, 0x1u);  // 004E7101 mov dword ptr [edx+0x8C0], 0x01
    CallAt(c, 0x004B58B0, 0x004E7110);  // 004E710B call 0x004B58B0
    c.eax = 0x485DE552u;  // 004E7110 mov eax, 0x485DE552
    Push(c, c.eax);  // 004E7115 push eax
    Push(c, c.ecx);  // 004E7116 push ecx
    c.eax = c.esp;  // 004E7117 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004E7119 mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 004E711D mov [eax], esi
    CallAt(c, 0x0011E570, 0x004E7124);  // 004E711F call 0x0011E570
    c.esp = c.esp + 0x8u;  // 004E7124 add esp, 0x08
    c.eax = c.esp + 0x18u;  // 004E7127 lea eax, [esp+0x18]
    Push(c, c.eax);  // 004E712B push eax
    c.ecx = c.esp + 0x40u;  // 004E712C lea ecx, [esp+0x40]
    CallAt(c, 0x0011A0D0, 0x004E7135);  // 004E7130 call 0x0011A0D0
    Push(c, 0x0u);  // 004E7135 push 0x00
    Push(c, 0x0u);  // 004E7137 push 0x00
    Push(c, 0x0u);  // 004E7139 push 0x00
    Push(c, 0xD786B4Cu);  // 004E713B push 0xD786B4C
    Push(c, c.eax);  // 004E7140 push eax
    W32(c.esp + 0x44u, 0x9u);  // 004E7141 mov dword ptr [esp+0x44], 0x09
    CallAt(c, R32(0x9221C4u), 0x004E714F);  // 004E7149 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004E714F add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 004E7152 lea ecx, [esp+0x18]
    c.ebx = c.eax;  // 004E7156 mov ebx, eax
    W32(c.esp + 0x30u, c.edi);  // 004E7158 mov [esp+0x30], edi
    CallAt(c, 0x0011D640, 0x004E7161);  // 004E715C call 0x0011D640
    Push(c, c.ebx);  // 004E7161 push ebx
    CallAt(c, R32(0x922214u), 0x004E7168);  // 004E7162 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004E7168 add esp, 0x04
    if (c.eax != 0) {  // 004E716D jz 0x004E7179
        Push(c, c.ebx);  // 004E716F push ebx
        CallAt(c, R32(0x922540u), 0x004E7176);  // 004E7170 call [0x00922540]
        c.esp = c.esp + 0x4u;  // 004E7176 add esp, 0x04
    }
    Push(c, c.ebp);  // 004E7179 push ebp
    CallAt(c, R32(0x922540u), 0x004E7180);  // 004E717A call [0x00922540]
    Push(c, c.esi);  // 004E7180 push esi
    CallAt(c, R32(0x922540u), 0x004E7187);  // 004E7181 call [0x00922540]
    c.ecx = R32(c.esp + 0x30u);  // 004E7187 mov ecx, [esp+0x30]
    c.esp = c.esp + 0x8u;  // 004E718B add esp, 0x08
    c.edi = Pop(c);  // 004E718E pop edi
    c.esi = Pop(c);  // 004E718F pop esi
    c.ebp = Pop(c);  // 004E7190 pop ebp
    W32(c.fs_base, c.ecx);  // 004E7191 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004E7198 pop ebx
    c.esp = c.esp + 0x24u;  // 004E7199 add esp, 0x24
    return Ret(c);  // 004E719C ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(004C55A0) { decomp::BroLvl_tunisia_KubelwagenDeath_2(ctx); }
DECOMP_FUNC(004CADD0) { decomp::BroLvl_tunisia_FlakDeath(ctx); }
DECOMP_FUNC(004E6D40) { decomp::BroLvl_tunisia_EndOn_WaitTill_targetname(ctx); }
