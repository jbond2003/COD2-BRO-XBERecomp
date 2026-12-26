// script / TROINA mission section, agent 1 round 78: troina level script functions (one per code shape; the functions of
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

// BroLvl_troina_Wait_6676E0 (006676E0): the texts targetname; calls ScriptString_FromText, ScriptString_Release, Scr_Wait; the script interface's 0x9221CC, 0x922688, 0x922618, 0x92268C, 0x922210; an SEH frame
void BroLvl_troina_Wait_6676E0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 006676E0 push 0xFFFFFFFF
    Push(c, 0x358F9Cu);  // 006676E2 push 0x358F9C
    c.eax = R32(c.fs_base);  // 006676E7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006676ED push eax
    W32(c.fs_base, c.esp);  // 006676EE mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 006676F5 sub esp, 0x0C
    Push(c, 0x82DDA8u);  // 006676F8 push 0x82DDA8
    c.ecx = c.esp + 0x4u;  // 006676FD lea ecx, [esp+0x04]
    W32(c.esp + 0x18u, 0x1u);  // 00667701 mov dword ptr [esp+0x18], 0x01
    CallAt(c, 0x0011EB50, 0x0066770E);  // 00667709 call 0x0011EB50
    Push(c, 0x0u);  // 0066770E push 0x00
    Push(c, 0x0u);  // 00667710 push 0x00
    c.eax = c.esp + 0x8u;  // 00667712 lea eax, [esp+0x08]
    Push(c, c.eax);  // 00667716 push eax
    c.ecx = c.esp + 0x2Cu;  // 00667717 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 0066771B push ecx
    W8(c.esp + 0x24u, uint8_t(0x2u));  // 0066771C mov byte ptr [esp+0x24], 0x02
    CallAt(c, R32(0x9221CCu), 0x00667727);  // 00667721 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 00667727 add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x4u, c.eax);  // 0066772D mov [esp+0x04], eax
    if (ua == ub) {  // 00667731 jnz 0x0066773B
        W32(c.esp + 0x4u, 0x0u);  // 00667733 mov dword ptr [esp+0x04], 0x00
    }
    c.ecx = c.esp;  // 0066773B lea ecx, [esp]
    W8(c.esp + 0x14u, uint8_t(0x1u));  // 0066773E mov byte ptr [esp+0x14], 0x01
    CallAt(c, 0x0011D640, 0x00667748);  // 00667743 call 0x0011D640
    c.edx = R32(0x921F4Cu);  // 00667748 mov edx, [0x00921F4C]
    c.eax = R32(c.edx + 0x8E8u);  // 0066774E mov eax, [edx+0x8E8]
    c.ecx = c.esp + 0x4u;  // 00667754 lea ecx, [esp+0x04]
    Push(c, c.ecx);  // 00667758 push ecx
    Push(c, c.eax);  // 00667759 push eax
    CallAt(c, R32(0x922688u), 0x00667760);  // 0066775A call [0x00922688]
    c.edx = R32(c.esp + 0x30u);  // 00667760 mov edx, [esp+0x30]
    Push(c, c.edx);  // 00667764 push edx
    CallAt(c, 0x0011E4F0, 0x0066776A);  // 00667765 call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 0066776A add esp, 0x0C
    Push(c, 0x82DDA8u);  // 0066776D push 0x82DDA8
    c.ecx = c.esp + 0xCu;  // 00667772 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0066777B);  // 00667776 call 0x0011EB50
    Push(c, 0x0u);  // 0066777B push 0x00
    Push(c, 0x0u);  // 0066777D push 0x00
    c.eax = c.esp + 0x10u;  // 0066777F lea eax, [esp+0x10]
    Push(c, c.eax);  // 00667783 push eax
    c.ecx = c.esp + 0x30u;  // 00667784 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 00667788 push ecx
    W8(c.esp + 0x24u, uint8_t(0x3u));  // 00667789 mov byte ptr [esp+0x24], 0x03
    CallAt(c, R32(0x9221CCu), 0x00667794);  // 0066778E call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 00667794 add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp, c.eax);  // 0066779A mov [esp], eax
    if (ua == ub) {  // 0066779D jnz 0x006677A6
        W32(c.esp, 0x0u);  // 0066779F mov dword ptr [esp], 0x00
    }
    c.edx = R32(0x921F4Cu);  // 006677A6 mov edx, [0x00921F4C]
    c.eax = R32(c.edx + 0x8E8u);  // 006677AC mov eax, [edx+0x8E8]
    c.ecx = c.esp;  // 006677B2 lea ecx, [esp]
    Push(c, c.ecx);  // 006677B5 push ecx
    Push(c, c.eax);  // 006677B6 push eax
    CallAt(c, R32(0x922618u), 0x006677BD);  // 006677B7 call [0x00922618]
    c.esp = c.esp + 0x8u;  // 006677BD add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 006677C0 lea ecx, [esp+0x08]
    W8(c.esp + 0x14u, uint8_t(0x1u));  // 006677C4 mov byte ptr [esp+0x14], 0x01
    CallAt(c, 0x0011D640, 0x006677CE);  // 006677C9 call 0x0011D640
    c.eax = R32(0x921F4Cu);  // 006677CE mov eax, [0x00921F4C]
    c.ecx = R32(c.eax + 0x8E8u);  // 006677D3 mov ecx, [eax+0x8E8]
    c.eax = R32(c.eax + 0x840u);  // 006677D9 mov eax, [eax+0x840]
    Push(c, c.ecx);  // 006677DF push ecx
    Push(c, c.eax);  // 006677E0 push eax
    CallAt(c, R32(0x92268Cu), 0x006677E7);  // 006677E1 call [0x0092268C]
    c.eax = R32(0x921F4Cu);  // 006677E7 mov eax, [0x00921F4C]
    c.ecx = R32(c.eax + 0x8E8u);  // 006677EC mov ecx, [eax+0x8E8]
    c.eax = R32(c.eax + 0x854u);  // 006677F2 mov eax, [eax+0x854]
    Push(c, c.ecx);  // 006677F8 push ecx
    Push(c, c.eax);  // 006677F9 push eax
    CallAt(c, R32(0x92268Cu), 0x00667800);  // 006677FA call [0x0092268C]
    c.edx = R32(0x921F4Cu);  // 00667800 mov edx, [0x00921F4C]
    c.eax = R32(c.edx + 0x900u);  // 00667806 mov eax, [edx+0x900]
    Push(c, c.eax);  // 0066780C push eax
    CallAt(c, R32(0x922210u), 0x00667813);  // 0066780D call [0x00922210]
    c.esp = c.esp + 0x14u;  // 00667813 add esp, 0x14
    if (c.eax != 0) {  // 00667818 jz 0x00667836
        c.eax = R32(0x921F4Cu);  // 0066781A mov eax, [0x00921F4C]
        c.ecx = R32(c.eax + 0x8E8u);  // 0066781F mov ecx, [eax+0x8E8]
        c.eax = R32(c.eax + 0x900u);  // 00667825 mov eax, [eax+0x900]
        Push(c, c.ecx);  // 0066782B push ecx
        Push(c, c.eax);  // 0066782C push eax
        CallAt(c, R32(0x92268Cu), 0x00667833);  // 0066782D call [0x0092268C]
        c.esp = c.esp + 0x8u;  // 00667833 add esp, 0x08
    }
    c.eax = R32(0x921F4Cu);  // 00667836 mov eax, [0x00921F4C]
    c.eax = R32(c.eax + 0x8BCu);  // 0066783B mov eax, [eax+0x8BC]
    Push(c, c.eax);  // 00667841 push eax
    CallAt(c, R32(0x922210u), 0x00667848);  // 00667842 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 00667848 add esp, 0x04
    if (c.eax != 0) {  // 0066784D jz 0x0066786B
        c.eax = R32(0x921F4Cu);  // 0066784F mov eax, [0x00921F4C]
        c.ecx = R32(c.eax + 0x8E8u);  // 00667854 mov ecx, [eax+0x8E8]
        c.eax = R32(c.eax + 0x900u);  // 0066785A mov eax, [eax+0x900]
        Push(c, c.ecx);  // 00667860 push ecx
        Push(c, c.eax);  // 00667861 push eax
        CallAt(c, R32(0x92268Cu), 0x00667868);  // 00667862 call [0x0092268C]
        c.esp = c.esp + 0x8u;  // 00667868 add esp, 0x08
    }
    c.ecx = c.esp + 0x20u;  // 0066786B lea ecx, [esp+0x20]
    W8(c.esp + 0x14u, uint8_t(0x0u));  // 0066786F mov byte ptr [esp+0x14], 0x00
    CallAt(c, 0x0011D640, 0x00667879);  // 00667874 call 0x0011D640
    c.ecx = c.esp + 0x24u;  // 00667879 lea ecx, [esp+0x24]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 0066787D mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0066788A);  // 00667885 call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 0066788A mov ecx, [esp+0x0C]
    W32(c.fs_base, c.ecx);  // 0066788E mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x18u;  // 00667895 add esp, 0x18
    return Ret(c);  // 00667898 ret
}

// BroLvl_troina_P47Attack_WaitLoop_66B5D0 (0066B5D0): a piece of BroLvl_troina_P47Attack (+0x2E0); calls ScrField_script_burst_max, ScrField_script_burst_min, ScrField_script_delay_max, ScrField_script_delay_min, Scr_StartThread_ent_vec_f_KASSPASS, Scr_Wait; the script interface's 0x922188, 0x922238; a loop; no return of its own (runs on or jumps on)
void BroLvl_troina_P47Attack_WaitLoop_66B5D0(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x921F4Cu);  // 0066B5D0 mov eax, [0x00921F4C]
    c.esp = c.esp - 0x18u;  // 0066B5D5 sub esp, 0x18
    ua = c.eax;
    Push(c, c.esi);  // 0066B5DA push esi
    Push(c, c.edi);  // 0066B5DB push edi
    if (ua != 0) {  // 0066B5DC jz 0x0066B5E3
        c.eax = c.eax + 0x4u;  // 0066B5DE add eax, 0x04
        goto loc_0066B5E5;  // 0066B5E1 jmp 0x0066B5E5
    }
    c.eax = 0u;  // 0066B5E3 xor eax, eax
loc_0066B5E5:
    c.eax = R32(c.eax);  // 0066B5E5 mov eax, [eax]
    Push(c, 0x42540B79u);  // 0066B5E7 push 0x42540B79
    Push(c, c.eax);  // 0066B5EC push eax
    CallAt(c, R32(0x922188u), 0x0066B5F3);  // 0066B5ED call [0x00922188]
    LoadSS(c, 0, R32(0x813D6Cu));  // 0066B5F3 movss xmm0, dword ptr [0x00813D6C]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0066B5FB movss [esp+0x1C], xmm0
    LoadSS(c, 0, R32(0x813D68u));  // 0066B601 movss xmm0, dword ptr [0x00813D68]
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0066B609 movss [esp+0x20], xmm0
    LoadSS(c, 0, R32(0x813D64u));  // 0066B60F movss xmm0, dword ptr [0x00813D64]
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0066B617 movss [esp+0x24], xmm0
loc_0066B61D:
    c.esp = c.esp + 0x8u;  // 0066B61D add esp, 0x08
    Push(c, 0x40800000u);  // 0066B620 push 0x40800000
    Push(c, 0x40000000u);  // 0066B625 push 0x40000000
    CallAt(c, R32(0x922238u), 0x0066B630);  // 0066B62A call [0x00922238]
    c.ecx = R32(0x921F4Cu);  // 0066B630 mov ecx, [0x00921F4C]
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x89Cu)));  // 0066B636 mov al, byte ptr [ecx+0x89C]
    c.esp = c.esp + 0x8u;  // 0066B63C add esp, 0x08
    ua = (c.eax & 0xFF);
    FstpF(c, c.esp + 0x8u);  // 0066B641 fstp [esp+0x08]
    if (ua == 0) {  // 0066B645 jnz 0x0066B650
        c.xmm[0] = X86Xmm{};  // 0066B647 xorps xmm0, xmm0
        W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 0066B64A movss [esp+0x08], xmm0
    }
    Push(c, c.ecx);  // 0066B650 push ecx
    c.ecx = R32(c.ecx + 0x968u);  // 0066B651 mov ecx, [ecx+0x968]
    c.eax = c.esp;  // 0066B657 mov eax, esp
    W32(c.eax, c.ecx);  // 0066B659 mov [eax], ecx
    CallAt(c, 0x00193310, 0x0066B660);  // 0066B65B call 0x00193310
    c.xmm[0] = X86Xmm{};  // 0066B660 xorps xmm0, xmm0
    W32(c.eax, c.xmm[0].u[0]);  // 0066B663 movss [eax], xmm0
    c.edx = R32(0x921F4Cu);  // 0066B667 mov edx, [0x00921F4C]
    c.ecx = R32(c.edx + 0x968u);  // 0066B66D mov ecx, [edx+0x968]
    c.eax = c.esp;  // 0066B673 mov eax, esp
    W32(c.eax, c.ecx);  // 0066B675 mov [eax], ecx
    CallAt(c, 0x00194630, 0x0066B67C);  // 0066B677 call 0x00194630
    c.xmm[0] = X86Xmm{};  // 0066B67C xorps xmm0, xmm0
    W32(c.eax, c.xmm[0].u[0]);  // 0066B67F movss [eax], xmm0
    c.edx = R32(0x921F4Cu);  // 0066B683 mov edx, [0x00921F4C]
    c.ecx = R32(c.edx + 0x968u);  // 0066B689 mov ecx, [edx+0x968]
    c.eax = c.esp;  // 0066B68F mov eax, esp
    W32(c.eax, c.ecx);  // 0066B691 mov [eax], ecx
    CallAt(c, 0x0018FB10, 0x0066B698);  // 0066B693 call 0x0018FB10
    LoadSS(c, 0, R32(0x83EB24u));  // 0066B698 movss xmm0, dword ptr [0x0083EB24]
    W32(c.eax, c.xmm[0].u[0]);  // 0066B6A0 movss [eax], xmm0
    c.edx = R32(0x921F4Cu);  // 0066B6A4 mov edx, [0x00921F4C]
    c.ecx = R32(c.edx + 0x968u);  // 0066B6AA mov ecx, [edx+0x968]
    c.eax = c.esp;  // 0066B6B0 mov eax, esp
    W32(c.eax, c.ecx);  // 0066B6B2 mov [eax], ecx
    CallAt(c, 0x001904F0, 0x0066B6B9);  // 0066B6B4 call 0x001904F0
    LoadSS(c, 0, R32(0x83EB24u));  // 0066B6B9 movss xmm0, dword ptr [0x0083EB24]
    c.esp = c.esp + 0x4u;  // 0066B6C1 add esp, 0x04
    W32(c.eax, c.xmm[0].u[0]);  // 0066B6C4 movss [eax], xmm0
    c.edx = c.esp + 0x8u;  // 0066B6C8 lea edx, [esp+0x08]
    Push(c, c.edx);  // 0066B6CC push edx
    c.eax = c.esp + 0x18u;  // 0066B6CD lea eax, [esp+0x18]
    Push(c, c.eax);  // 0066B6D1 push eax
    Push(c, c.ecx);  // 0066B6D2 push ecx
    c.ecx = R32(0x921F4Cu);  // 0066B6D3 mov ecx, [0x00921F4C]
    c.edx = R32(c.ecx + 0x8E8u);  // 0066B6D9 mov edx, [ecx+0x8E8]
    c.eax = c.esp;  // 0066B6DF mov eax, esp
    Push(c, 0x665270u);  // 0066B6E1 push 0x665270
    Push(c, 0x0u);  // 0066B6E6 push 0x00
    Push(c, 0x0u);  // 0066B6E8 push 0x00
    Push(c, 0x0u);  // 0066B6EA push 0x00
    Push(c, 0x0u);  // 0066B6EC push 0x00
    W32(c.eax, c.edx);  // 0066B6EE mov [eax], edx
    CallAt(c, 0x0052D160, 0x0066B6F5);  // 0066B6F0 call 0x0052D160
    c.eax = R32(c.esp + 0x28u);  // 0066B6F5 mov eax, [esp+0x28]
    Push(c, c.eax);  // 0066B6F9 push eax
    CallAt(c, 0x0011E4F0, 0x0066B6FF);  // 0066B6FA call 0x0011E4F0
    Push(c, 0x40C00000u);  // 0066B6FF push 0x40C00000
    Push(c, 0x40400000u);  // 0066B704 push 0x40400000
    CallAt(c, R32(0x922238u), 0x0066B70F);  // 0066B709 call [0x00922238]
    c.ecx = R32(0x921F4Cu);  // 0066B70F mov ecx, [0x00921F4C]
    c.edx = R32(c.ecx + 0x968u);  // 0066B715 mov edx, [ecx+0x968]
    FstpF(c, c.esp + 0x34u);  // 0066B71B fstp [esp+0x34]
    c.esi = R32(c.esp + 0x34u);  // 0066B71F mov esi, [esp+0x34]
    c.esp = c.esp + 0x28u;  // 0066B723 add esp, 0x28
    W32(c.esp + 0x10u, c.esi);  // 0066B726 mov [esp+0x10], esi
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 0066B72A movss xmm0, dword ptr [esp+0x10]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EB20u));  // 0066B730 addss xmm0, [0x0083EB20]
    c.eax = c.esp;  // 0066B738 mov eax, esp
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 0066B73A movss [esp+0x14], xmm0
    W32(c.eax, c.edx);  // 0066B740 mov [eax], edx
    CallAt(c, 0x00193310, 0x0066B747);  // 0066B742 call 0x00193310
    c.edi = R32(c.esp + 0x14u);  // 0066B747 mov edi, [esp+0x14]
    W32(c.eax, c.edi);  // 0066B74B mov [eax], edi
    c.ecx = R32(0x921F4Cu);  // 0066B74D mov ecx, [0x00921F4C]
    c.edx = R32(c.ecx + 0x968u);  // 0066B753 mov edx, [ecx+0x968]
    c.eax = c.esp;  // 0066B759 mov eax, esp
    W32(c.eax, c.edx);  // 0066B75B mov [eax], edx
    CallAt(c, 0x00194630, 0x0066B762);  // 0066B75D call 0x00194630
    W32(c.eax, c.edi);  // 0066B762 mov [eax], edi
    c.ecx = R32(0x921F4Cu);  // 0066B764 mov ecx, [0x00921F4C]
    c.edx = R32(c.ecx + 0x968u);  // 0066B76A mov edx, [ecx+0x968]
    c.eax = c.esp;  // 0066B770 mov eax, esp
    W32(c.eax, c.edx);  // 0066B772 mov [eax], edx
    CallAt(c, 0x0018FB10, 0x0066B779);  // 0066B774 call 0x0018FB10
    c.xmm[0] = X86Xmm{};  // 0066B779 xorps xmm0, xmm0
    W32(c.eax, c.xmm[0].u[0]);  // 0066B77C movss [eax], xmm0
    c.ecx = R32(0x921F4Cu);  // 0066B780 mov ecx, [0x00921F4C]
    c.edx = R32(c.ecx + 0x968u);  // 0066B786 mov edx, [ecx+0x968]
    c.eax = c.esp;  // 0066B78C mov eax, esp
    W32(c.eax, c.edx);  // 0066B78E mov [eax], edx
    CallAt(c, 0x001904F0, 0x0066B795);  // 0066B790 call 0x001904F0
    c.xmm[0] = X86Xmm{};  // 0066B795 xorps xmm0, xmm0
    Push(c, c.esi);  // 0066B798 push esi
    W32(c.eax, c.xmm[0].u[0]);  // 0066B799 movss [eax], xmm0
    CallAt(c, 0x0011E4F0, 0x0066B7A2);  // 0066B79D call 0x0011E4F0
    goto loc_0066B61D;  // 0066B7A2 jmp 0x0066B61D
}

// BroLvl_troina_WaitTill_66E3D0 (0066E3D0): the texts script_origin; calls ScriptString_FromText, ScriptString_Release, Scr_WaitTill, BroLvl_troina_LocationalTraceSurface, Scr_WaitFrames; the script interface's 0x922B20, 0x9222F0, 0x9224FC, 0x922794, 0x92250C, 0x922540; an SEH frame
void BroLvl_troina_WaitTill_66E3D0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0066E3D0 push 0xFFFFFFFF
    Push(c, 0x3596A6u);  // 0066E3D2 push 0x3596A6
    c.eax = R32(c.fs_base);  // 0066E3D7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0066E3DD push eax
    W32(c.fs_base, c.esp);  // 0066E3DE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x44u;  // 0066E3E5 sub esp, 0x44
    c.eax = R32(c.esp + 0x70u);  // 0066E3E8 mov eax, [esp+0x70]
    c.eax = c.eax + 1u;  // 0066E3EC inc eax
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0066E3ED cvtsi2ss xmm0, eax
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x6Cu));  // 0066E3F1 mulss xmm0, [esp+0x6C]
    W32(c.esp, c.xmm[0].u[0]);  // 0066E3F7 movss [esp], xmm0
    Push(c, c.esi);  // 0066E3FC push esi
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0066E3FD cvtsi2ss xmm0, eax
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x6Cu));  // 0066E401 mulss xmm0, [esp+0x6C]
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 0066E407 movss [esp+0x08], xmm0
    Push(c, c.edi);  // 0066E40D push edi
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0066E40E cvtsi2ss xmm0, eax
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x6Cu));  // 0066E412 mulss xmm0, [esp+0x6C]
    Push(c, 0x83AB88u);  // 0066E418 push 0x83AB88
    c.ecx = c.esp + 0x7Cu;  // 0066E41D lea ecx, [esp+0x7C]
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0066E421 movss [esp+0x20], xmm0
    CallAt(c, 0x0011EB50, 0x0066E42C);  // 0066E427 call 0x0011EB50
    c.edi = R32(c.esp + 0x5Cu);  // 0066E42C mov edi, [esp+0x5C]
    c.eax = c.esp + 0x34u;  // 0066E430 lea eax, [esp+0x34]
    Push(c, c.edi);  // 0066E434 push edi
    Push(c, c.eax);  // 0066E435 push eax
    W32(c.esp + 0x5Cu, 0x0u);  // 0066E436 mov dword ptr [esp+0x5C], 0x00
    CallAt(c, R32(0x922B20u), 0x0066E444);  // 0066E43E call [0x00922B20]
    c.ecx = R32(c.eax);  // 0066E444 mov ecx, [eax]
    W32(c.esp + 0x18u, c.ecx);  // 0066E446 mov [esp+0x18], ecx
    c.edx = R32(c.eax + 0x4u);  // 0066E44A mov edx, [eax+0x04]
    W32(c.esp + 0x1Cu, c.edx);  // 0066E44D mov [esp+0x1C], edx
    c.eax = R32(c.eax + 0x8u);  // 0066E451 mov eax, [eax+0x08]
    Push(c, 0x0u);  // 0066E454 push 0x00
    c.ecx = c.esp + 0x1Cu;  // 0066E456 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0066E45A push ecx
    c.edx = c.esp + 0x88u;  // 0066E45B lea edx, [esp+0x88]
    Push(c, c.edx);  // 0066E462 push edx
    W32(c.esp + 0x2Cu, c.eax);  // 0066E463 mov [esp+0x2C], eax
    CallAt(c, R32(0x9222F0u), 0x0066E46D);  // 0066E467 call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 0066E46D add esp, 0x14
    c.ecx = c.esp + 0x78u;  // 0066E470 lea ecx, [esp+0x78]
    c.esi = c.eax;  // 0066E474 mov esi, eax
    W32(c.esp + 0x54u, 0xFFFFFFFFu);  // 0066E476 mov dword ptr [esp+0x54], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0066E483);  // 0066E47E call 0x0011D640
    Push(c, c.esi);  // 0066E483 push esi
    Push(c, c.edi);  // 0066E484 push edi
    CallAt(c, R32(0x9224FCu), 0x0066E48B);  // 0066E485 call [0x009224FC]
    LoadSS(c, 0, R32(c.esp + 0x70u));  // 0066E48B movss xmm0, dword ptr [esp+0x70]
    LoadSS(c, 1, R32(c.esp + 0x6Cu));  // 0066E491 movss xmm1, dword ptr [esp+0x6C]
    LoadSS(c, 2, R32(c.esp + 0x24u));  // 0066E497 movss xmm2, dword ptr [esp+0x24]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x10u));  // 0066E49D addss xmm0, [esp+0x10]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.esp + 0x14u));  // 0066E4A3 addss xmm1, [esp+0x14]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(c.esp + 0x68u));  // 0066E4A9 addss xmm2, [esp+0x68]
    Push(c, 0x0u);  // 0066E4AF push 0x00
    Push(c, 0x0u);  // 0066E4B1 push 0x00
    Push(c, 0x3F000000u);  // 0066E4B3 push 0x3F000000
    c.eax = c.esp + 0x74u;  // 0066E4B8 lea eax, [esp+0x74]
    Push(c, c.eax);  // 0066E4BC push eax
    Push(c, c.esi);  // 0066E4BD push esi
    W32(c.esp + 0x7Cu, c.xmm[2].u[0]);  // 0066E4BE movss [esp+0x7C], xmm2
    W32(c.esp + 0x80u, c.xmm[1].u[0]);  // 0066E4C4 movss [esp+0x80], xmm1
    W32(c.esp + 0x84u, c.xmm[0].u[0]);  // 0066E4CD movss [esp+0x84], xmm0
    CallAt(c, R32(0x922794u), 0x0066E4DC);  // 0066E4D6 call [0x00922794]
    c.esp = c.esp + 0x1Cu;  // 0066E4DC add esp, 0x1C
    c.eax = 0x2A63B2D6u;  // 0066E4DF mov eax, 0x2A63B2D6
    Push(c, c.eax);  // 0066E4E4 push eax
    Push(c, c.ecx);  // 0066E4E5 push ecx
    c.eax = c.esp;  // 0066E4E6 mov eax, esp
    W32(c.esp + 0x80u, c.esp);  // 0066E4E8 mov [esp+0x80], esp
    W32(c.eax, c.esi);  // 0066E4EF mov [eax], esi
    CallAt(c, 0x0011E570, 0x0066E4F6);  // 0066E4F1 call 0x0011E570
    c.ecx = c.esp + 0x48u;  // 0066E4F6 lea ecx, [esp+0x48]
    Push(c, c.esi);  // 0066E4FA push esi
    Push(c, c.ecx);  // 0066E4FB push ecx
    CallAt(c, R32(0x922B20u), 0x0066E502);  // 0066E4FC call [0x00922B20]
    c.ecx = R32(c.eax);  // 0066E502 mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 0066E504 add esp, 0x04
    c.edx = c.esp;  // 0066E507 mov edx, esp
    W32(c.edx, c.ecx);  // 0066E509 mov [edx], ecx
    c.ecx = R32(c.eax + 0x4u);  // 0066E50B mov ecx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0066E50E mov eax, [eax+0x08]
    W32(c.edx + 0x4u, c.ecx);  // 0066E511 mov [edx+0x04], ecx
    c.ecx = c.esp + 0x34u;  // 0066E514 lea ecx, [esp+0x34]
    W32(c.edx + 0x8u, c.eax);  // 0066E518 mov [edx+0x08], eax
    Push(c, c.ecx);  // 0066E51B push ecx
    CallAt(c, 0x0066A8B0, 0x0066E521);  // 0066E51C call 0x0066A8B0
    Push(c, 0x0u);  // 0066E521 push 0x00
    Push(c, 0x0u);  // 0066E523 push 0x00
    Push(c, 0x3F000000u);  // 0066E525 push 0x3F000000
    c.edx = c.esp + 0x44u;  // 0066E52A lea edx, [esp+0x44]
    Push(c, c.edx);  // 0066E52E push edx
    Push(c, c.esi);  // 0066E52F push esi
    CallAt(c, R32(0x922794u), 0x0066E536);  // 0066E530 call [0x00922794]
    c.esp = c.esp + 0x24u;  // 0066E536 add esp, 0x24
    c.eax = 0x2A63B2D6u;  // 0066E539 mov eax, 0x2A63B2D6
    Push(c, c.eax);  // 0066E53E push eax
    Push(c, c.ecx);  // 0066E53F push ecx
    c.eax = c.esp;  // 0066E540 mov eax, esp
    W32(c.esp + 0x80u, c.esp);  // 0066E542 mov [esp+0x80], esp
    W32(c.eax, c.esi);  // 0066E549 mov [eax], esi
    CallAt(c, 0x0011E570, 0x0066E550);  // 0066E54B call 0x0011E570
    Push(c, c.edi);  // 0066E550 push edi
    CallAt(c, R32(0x92250Cu), 0x0066E557);  // 0066E551 call [0x0092250C]
    Push(c, 0x0u);  // 0066E557 push 0x00
    CallAt(c, 0x0011E540, 0x0066E55E);  // 0066E559 call 0x0011E540
    Push(c, c.esi);  // 0066E55E push esi
    CallAt(c, R32(0x922540u), 0x0066E565);  // 0066E55F call [0x00922540]
    c.ecx = R32(c.esp + 0x60u);  // 0066E565 mov ecx, [esp+0x60]
    c.esp = c.esp + 0x14u;  // 0066E569 add esp, 0x14
    c.edi = Pop(c);  // 0066E56C pop edi
    W32(c.fs_base, c.ecx);  // 0066E56D mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0066E574 pop esi
    c.esp = c.esp + 0x50u;  // 0066E575 add esp, 0x50
    return Ret(c);  // 0066E578 ret
}

// BroLvl_troina_WaitTillLoop_685E60 (00685E60): calls BroLvl_troina_EntFlagD4D42A1D, ScrField_D4D42A1D_TROINA, Scr_WaitTill, ScriptString_Copy, BroLvl_troina_MuzzleFlashShot, Scr_Wait, FUN_00684e20; the script interface's 0x922188, 0x9221A4, 0x9228CC, 0x922B94, 0x922210; a loop
void BroLvl_troina_WaitTillLoop_685E60(X86Context& c) {
    c.esp = c.esp - 0x1Cu;  // 00685E60 sub esp, 0x1C
    Push(c, c.ebx);  // 00685E63 push ebx
    Push(c, c.ebp);  // 00685E64 push ebp
    Push(c, c.esi);  // 00685E65 push esi
    Push(c, c.edi);  // 00685E66 push edi
    c.edi = R32(c.esp + 0x30u);  // 00685E67 mov edi, [esp+0x30]
    Push(c, 0x6730AE8u);  // 00685E6B push 0x6730AE8
    Push(c, c.edi);  // 00685E70 push edi
    CallAt(c, R32(0x922188u), 0x00685E77);  // 00685E71 call [0x00922188]
    Push(c, 0xA79D83C5u);  // 00685E77 push 0xA79D83C5
    Push(c, c.edi);  // 00685E7C push edi
    CallAt(c, R32(0x922188u), 0x00685E83);  // 00685E7D call [0x00922188]
    Push(c, 0xBC55CF1Eu);  // 00685E83 push 0xBC55CF1E
    Push(c, c.edi);  // 00685E88 push edi
    CallAt(c, R32(0x922188u), 0x00685E8F);  // 00685E89 call [0x00922188]
    c.esp = c.esp + 0x14u;  // 00685E8F add esp, 0x14
    c.eax = c.esp;  // 00685E92 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 00685E94 mov [esp+0x34], esp
    c.esi = c.esp + 0x34u;  // 00685E98 lea esi, [esp+0x34]
    W32(c.eax, c.edi);  // 00685E9C mov [eax], edi
    CallAt(c, 0x00669E00, 0x00685EA3);  // 00685E9E call 0x00669E00
    SetLow8(c.eax, uint32_t(R8(c.eax)));  // 00685EA3 mov al, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 00685EA5 add esp, 0x04
    if ((c.eax & 0xFF) == 0) goto loc_00685ED2;  // 00685EAA jz 0x00685ED2
    Push(c, c.ecx);  // 00685EAC push ecx
    c.eax = c.esp;  // 00685EAD mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 00685EAF mov [esp+0x34], esp
    W32(c.eax, c.edi);  // 00685EB3 mov [eax], edi
    CallAt(c, 0x00669DB0, 0x00685EBA);  // 00685EB5 call 0x00669DB0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00685EBA mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 00685EBC add esp, 0x04
    if ((c.ecx & 0xFF) == 0) goto loc_00685ED2;  // 00685EC1 jz 0x00685ED2
    Push(c, 0xA79D83C5u);  // 00685EC3 push 0xA79D83C5
    Push(c, c.edi);  // 00685EC8 push edi
    CallAt(c, R32(0x9221A4u), 0x00685ECF);  // 00685EC9 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 00685ECF add esp, 0x08
loc_00685ED2:
    c.xmm[0] = X86Xmm{};  // 00685ED2 xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x83ECD8u));  // 00685ED5 movss xmm1, dword ptr [0x0083ECD8]
    c.esi = R32(c.esp + 0x34u);  // 00685EDD mov esi, [esp+0x34]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00685EE1 movss [esp+0x14], xmm0
    c.ebp = R32(c.esp + 0x14u);  // 00685EE7 mov ebp, [esp+0x14]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00685EEB movss [esp+0x18], xmm0
    c.ebx = R32(c.esp + 0x18u);  // 00685EF1 mov ebx, [esp+0x18]
    W32(c.esp + 0x1Cu, c.xmm[1].u[0]);  // 00685EF5 movss [esp+0x1C], xmm1
    goto loc_00685F00;  // 00685EFB jmp 0x00685F00
loc_00685EFD:
    c.xmm[0] = X86Xmm{};  // 00685EFD xorps xmm0, xmm0
loc_00685F00:
    c.eax = c.esp + 0x20u;  // 00685F00 lea eax, [esp+0x20]
    Push(c, c.eax);  // 00685F04 push eax
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00685F05 movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00685F0B movss [esp+0x28], xmm0
    LoadSS(c, 0, R32(0x83ECD8u));  // 00685F11 movss xmm0, dword ptr [0x0083ECD8]
    Push(c, c.esi);  // 00685F19 push esi
    Push(c, c.edi);  // 00685F1A push edi
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00685F1B movss [esp+0x34], xmm0
    CallAt(c, R32(0x9228CCu), 0x00685F27);  // 00685F21 call [0x009228CC]
    c.esp = c.esp + 0xCu;  // 00685F27 add esp, 0x0C
    c.eax = 0x3D70A110u;  // 00685F2A mov eax, 0x3D70A110
    Push(c, c.eax);  // 00685F2F push eax
    Push(c, c.ecx);  // 00685F30 push ecx
    c.eax = c.esp;  // 00685F31 mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 00685F33 mov [esp+0x3C], esp
    W32(c.eax, c.edi);  // 00685F37 mov [eax], edi
    CallAt(c, 0x0011E570, 0x00685F3E);  // 00685F39 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00685F3E add esp, 0x08
loc_00685F41:
    c.edx = R32(c.esp + 0x1Cu);  // 00685F41 mov edx, [esp+0x1C]
    c.esp = c.esp - 0xCu;  // 00685F45 sub esp, 0x0C
    c.ecx = c.esp;  // 00685F48 mov ecx, esp
    W32(c.ecx, c.ebp);  // 00685F4A mov [ecx], ebp
    W32(c.ecx + 0x4u, c.ebx);  // 00685F4C mov [ecx+0x04], ebx
    Push(c, c.ecx);  // 00685F4F push ecx
    W32(c.ecx + 0x8u, c.edx);  // 00685F50 mov [ecx+0x08], edx
    c.ecx = c.esp;  // 00685F53 mov ecx, esp
    W32(c.esp + 0x44u, c.esp);  // 00685F55 mov [esp+0x44], esp
    Push(c, 0x922E90u);  // 00685F59 push 0x922E90
    CallAt(c, 0x0011D5E0, 0x00685F63);  // 00685F5E call 0x0011D5E0
    Push(c, c.ecx);  // 00685F63 push ecx
    c.eax = c.esp;  // 00685F64 mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 00685F66 mov [esp+0x48], esp
    Push(c, c.ecx);  // 00685F6A push ecx
    W32(c.eax, c.esi);  // 00685F6B mov [eax], esi
    c.eax = c.esp;  // 00685F6D mov eax, esp
    W32(c.eax, c.edi);  // 00685F6F mov [eax], edi
    c.eax = c.esp + 0x48u;  // 00685F71 lea eax, [esp+0x48]
    W32(c.esp + 0x4Cu, c.esp);  // 00685F75 mov [esp+0x4C], esp
    Push(c, c.eax);  // 00685F79 push eax
    CallAt(c, 0x00668A90, 0x00685F7F);  // 00685F7A call 0x00668A90
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00685F7F mov cl, byte ptr [eax]
    c.esp = c.esp + 0x1Cu;  // 00685F81 add esp, 0x1C
    if ((c.ecx & 0xFF) == 0) {  // 00685F86 jnz 0x00685F97
        Push(c, 0x3F800000u);  // 00685F88 push 0x3F800000
        CallAt(c, 0x0011E4F0, 0x00685F92);  // 00685F8D call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 00685F92 add esp, 0x04
        goto loc_00685F41;  // 00685F95 jmp 0x00685F41
    }
    Push(c, 0x1u);  // 00685F97 push 0x01
    Push(c, c.esi);  // 00685F99 push esi
    CallAt(c, R32(0x922B94u), 0x00685FA0);  // 00685F9A call [0x00922B94]
    c.esp = c.esp + 0x4u;  // 00685FA0 add esp, 0x04
    c.eax = c.esp;  // 00685FA3 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 00685FA5 mov [esp+0x14], esp
    Push(c, c.ecx);  // 00685FA9 push ecx
    W32(c.eax, c.esi);  // 00685FAA mov [eax], esi
    c.eax = c.esp;  // 00685FAC mov eax, esp
    c.ecx = c.esp + 0x3Cu;  // 00685FAE lea ecx, [esp+0x3C]
    W32(c.esp + 0x18u, c.esp);  // 00685FB2 mov [esp+0x18], esp
    Push(c, c.ecx);  // 00685FB6 push ecx
    W32(c.eax, c.edi);  // 00685FB7 mov [eax], edi
    CallAt(c, 0x00684E20, 0x00685FBE);  // 00685FB9 call 0x00684E20
    c.esp = c.esp + 0xCu;  // 00685FBE add esp, 0x0C
    c.eax = 0x6EE43305u;  // 00685FC1 mov eax, 0x6EE43305
    Push(c, c.eax);  // 00685FC6 push eax
    Push(c, c.ecx);  // 00685FC7 push ecx
    c.eax = c.esp;  // 00685FC8 mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 00685FCA mov [esp+0x3C], esp
    W32(c.eax, c.edi);  // 00685FCE mov [eax], edi
    CallAt(c, 0x0011E570, 0x00685FD5);  // 00685FD0 call 0x0011E570
    Push(c, c.esi);  // 00685FD5 push esi
    CallAt(c, R32(0x922210u), 0x00685FDC);  // 00685FD6 call [0x00922210]
    c.esp = c.esp + 0xCu;  // 00685FDC add esp, 0x0C
    if (c.eax != 0) goto loc_00685EFD;  // 00685FE1 jnz 0x00685EFD
    c.edi = Pop(c);  // 00685FE7 pop edi
    c.esi = Pop(c);  // 00685FE8 pop esi
    c.ebp = Pop(c);  // 00685FE9 pop ebp
    c.ebx = Pop(c);  // 00685FEA pop ebx
    c.esp = c.esp + 0x1Cu;  // 00685FEB add esp, 0x1C
    return Ret(c);  // 00685FEE ret
}

// BroLvl_troina_WaitTill_688A90 (00688A90): the texts jl110, day_708; calls Scr_WaitTill, ScriptString_FromText, Scr_StartThread_ent_str_f_f_TUNISIA_4E95F0, ScriptString_Release; the script interface's 0x922928, 0x92216C; an SEH frame
void BroLvl_troina_WaitTill_688A90(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 00688A90 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00688A96 push 0xFFFFFFFF
    Push(c, 0x35AF37u);  // 00688A98 push 0x35AF37
    Push(c, c.eax);  // 00688A9D push eax
    c.eax = R32(0x921F4Cu);  // 00688A9E mov eax, [0x00921F4C]
    W32(c.fs_base, c.esp);  // 00688AA3 mov fs:[0x00000000], esp
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x942u)));  // 00688AAA mov cl, byte ptr [eax+0x942]
    c.esp = c.esp - 0x10u;  // 00688AB0 sub esp, 0x10
    ua = (c.ecx & 0xFF);
    Push(c, c.esi);  // 00688AB5 push esi
    Push(c, c.edi);  // 00688AB6 push edi
    if (ua == 0) {  // 00688AB7 jnz 0x00688AD8
        c.eax = R32(c.eax + 0x4u);  // 00688AB9 mov eax, [eax+0x04]
        c.ecx = 0xDD60B77Bu;  // 00688ABC mov ecx, 0xDD60B77B
        Push(c, c.ecx);  // 00688AC1 push ecx
        Push(c, c.ecx);  // 00688AC2 push ecx
        c.ecx = c.esp;  // 00688AC3 mov ecx, esp
        W32(c.esp + 0x18u, c.esp);  // 00688AC5 mov [esp+0x18], esp
        W32(c.ecx, c.eax);  // 00688AC9 mov [ecx], eax
        CallAt(c, 0x0011E570, 0x00688AD0);  // 00688ACB call 0x0011E570
        c.eax = R32(0x921F4Cu);  // 00688AD0 mov eax, [0x00921F4C]
        c.esp = c.esp + 0x8u;  // 00688AD5 add esp, 0x08
    }
    if (c.eax != 0) {  // 00688ADA jz 0x00688AE1
        c.edi = c.eax + 0x4u;  // 00688ADC lea edi, [eax+0x04]
        goto loc_00688AE3;  // 00688ADF jmp 0x00688AE3
    }
    c.edi = 0u;  // 00688AE1 xor edi, edi
loc_00688AE3:
    Push(c, 0x814F44u);  // 00688AE3 push 0x814F44
    c.ecx = c.esp + 0x14u;  // 00688AE8 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00688AF1);  // 00688AEC call 0x0011EB50
    c.esi = c.eax;  // 00688AF1 mov esi, eax
    Push(c, 0x814F3Cu);  // 00688AF3 push 0x814F3C
    c.ecx = c.esp + 0x10u;  // 00688AF8 lea ecx, [esp+0x10]
    W32(c.esp + 0x24u, 0x0u);  // 00688AFC mov dword ptr [esp+0x24], 0x00
    CallAt(c, 0x0011EB50, 0x00688B09);  // 00688B04 call 0x0011EB50
    c.edx = R32(c.edi);  // 00688B09 mov edx, [edi]
    LoadSS(c, 0, R32(0x83EBA8u));  // 00688B0B movss xmm0, dword ptr [0x0083EBA8]
    c.ecx = c.esp + 0x8u;  // 00688B13 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 00688B17 push ecx
    Push(c, c.esi);  // 00688B18 push esi
    Push(c, c.eax);  // 00688B19 push eax
    Push(c, c.ecx);  // 00688B1A push ecx
    c.eax = c.esp;  // 00688B1B mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 00688B1D mov [esp+0x24], esp
    Push(c, 0x6676E0u);  // 00688B21 push 0x6676E0
    Push(c, 0x0u);  // 00688B26 push 0x00
    Push(c, 0x0u);  // 00688B28 push 0x00
    Push(c, 0x0u);  // 00688B2A push 0x00
    Push(c, 0x0u);  // 00688B2C push 0x00
    W8(c.esp + 0x44u, uint8_t(0x1u));  // 00688B2E mov byte ptr [esp+0x44], 0x01
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00688B33 movss [esp+0x2C], xmm0
    W32(c.eax, c.edx);  // 00688B39 mov [eax], edx
    CallAt(c, 0x004E95F0, 0x00688B40);  // 00688B3B call 0x004E95F0
    c.esp = c.esp + 0x24u;  // 00688B40 add esp, 0x24
    c.ecx = c.esp + 0xCu;  // 00688B43 lea ecx, [esp+0x0C]
    W8(c.esp + 0x20u, uint8_t(0x0u));  // 00688B47 mov byte ptr [esp+0x20], 0x00
    CallAt(c, 0x0011D640, 0x00688B51);  // 00688B4C call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 00688B51 lea ecx, [esp+0x10]
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 00688B55 mov dword ptr [esp+0x20], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00688B62);  // 00688B5D call 0x0011D640
    c.eax = R32(0x921F4Cu);  // 00688B62 mov eax, [0x00921F4C]
    if (c.eax != 0) {  // 00688B69 jz 0x00688B70
        c.eax = c.eax + 0x4u;  // 00688B6B add eax, 0x04
        goto loc_00688B72;  // 00688B6E jmp 0x00688B72
    }
    c.eax = 0u;  // 00688B70 xor eax, eax
loc_00688B72:
    c.esi = R32(c.eax);  // 00688B72 mov esi, [eax]
    Push(c, 0xCu);  // 00688B74 push 0x0C
    CallAt(c, R32(0x922928u), 0x00688B7C);  // 00688B76 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00688B7C add esp, 0x04
    if (c.eax != 0) {  // 00688B81 jz 0x00688B95
        W32(c.eax, 0x7F5BA0u);  // 00688B83 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x687450u);  // 00688B89 mov dword ptr [eax+0x04], 0x687450
        W32(c.eax + 0x8u, c.esi);  // 00688B90 mov [eax+0x08], esi
        goto loc_00688B97;  // 00688B93 jmp 0x00688B97
    }
    c.eax = 0u;  // 00688B95 xor eax, eax
loc_00688B97:
    Push(c, 0x0u);  // 00688B97 push 0x00
    Push(c, c.eax);  // 00688B99 push eax
    Push(c, c.esi);  // 00688B9A push esi
    Push(c, 0x0u);  // 00688B9B push 0x00
    Push(c, 0x0u);  // 00688B9D push 0x00
    Push(c, 0x0u);  // 00688B9F push 0x00
    CallAt(c, R32(0x92216Cu), 0x00688BA7);  // 00688BA1 call [0x0092216C]
    c.eax = R32(0x921F4Cu);  // 00688BA7 mov eax, [0x00921F4C]
    c.esp = c.esp + 0x18u;  // 00688BAC add esp, 0x18
    if (c.eax != 0) {  // 00688BB1 jz 0x00688BB8
        c.eax = c.eax + 0x4u;  // 00688BB3 add eax, 0x04
        goto loc_00688BBA;  // 00688BB6 jmp 0x00688BBA
    }
    c.eax = 0u;  // 00688BB8 xor eax, eax
loc_00688BBA:
    c.esi = R32(c.eax);  // 00688BBA mov esi, [eax]
    Push(c, 0xCu);  // 00688BBC push 0x0C
    CallAt(c, R32(0x922928u), 0x00688BC4);  // 00688BBE call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00688BC4 add esp, 0x04
    if (c.eax != 0) {  // 00688BC9 jz 0x00688BDD
        W32(c.eax, 0x7F5BA0u);  // 00688BCB mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x67CDA0u);  // 00688BD1 mov dword ptr [eax+0x04], 0x67CDA0
        W32(c.eax + 0x8u, c.esi);  // 00688BD8 mov [eax+0x08], esi
        goto loc_00688BDF;  // 00688BDB jmp 0x00688BDF
    }
    c.eax = 0u;  // 00688BDD xor eax, eax
loc_00688BDF:
    Push(c, 0x0u);  // 00688BDF push 0x00
    Push(c, c.eax);  // 00688BE1 push eax
    Push(c, c.esi);  // 00688BE2 push esi
    Push(c, 0x0u);  // 00688BE3 push 0x00
    Push(c, 0x0u);  // 00688BE5 push 0x00
    Push(c, 0x0u);  // 00688BE7 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00688BEF);  // 00688BE9 call [0x0092216C]
    c.ecx = R32(c.esp + 0x30u);  // 00688BEF mov ecx, [esp+0x30]
    c.esp = c.esp + 0x18u;  // 00688BF3 add esp, 0x18
    c.edi = Pop(c);  // 00688BF6 pop edi
    W32(c.fs_base, c.ecx);  // 00688BF7 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00688BFE pop esi
    c.esp = c.esp + 0x1Cu;  // 00688BFF add esp, 0x1C
    return Ret(c);  // 00688C02 ret
}

// BroLvl_troina_Wait_68F7E0 (0068F7E0): calls Scr_AddThreadImport, Scr_Wait, BroLvl_troina_Event1AllyDroneWalk
void BroLvl_troina_Wait_68F7E0(X86Context& c) {
    c.eax = R32(0x921F4Cu);  // 0068F7E0 mov eax, [0x00921F4C]
    if (c.eax != 0) {  // 0068F7E7 jz 0x0068F7EE
        c.ecx = c.eax + 0x4u;  // 0068F7E9 lea ecx, [eax+0x04]
        goto loc_0068F7F0;  // 0068F7EC jmp 0x0068F7F0
    }
    c.ecx = 0u;  // 0068F7EE xor ecx, ecx
loc_0068F7F0:
    Push(c, c.ecx);  // 0068F7F0 push ecx
    c.ecx = R32(c.ecx);  // 0068F7F1 mov ecx, [ecx]
    c.eax = c.esp;  // 0068F7F3 mov eax, esp
    Push(c, 0x68F180u);  // 0068F7F5 push 0x68F180
    Push(c, 0x0u);  // 0068F7FA push 0x00
    Push(c, 0x0u);  // 0068F7FC push 0x00
    Push(c, 0x0u);  // 0068F7FE push 0x00
    Push(c, 0x0u);  // 0068F800 push 0x00
    W32(c.eax, c.ecx);  // 0068F802 mov [eax], ecx
    CallAt(c, 0x0011A910, 0x0068F809);  // 0068F804 call 0x0011A910
    c.eax = R32(0x921F4Cu);  // 0068F809 mov eax, [0x00921F4C]
    c.esp = c.esp + 0x18u;  // 0068F80E add esp, 0x18
    if (c.eax != 0) {  // 0068F813 jz 0x0068F81A
        c.ecx = c.eax + 0x4u;  // 0068F815 lea ecx, [eax+0x04]
        goto loc_0068F81C;  // 0068F818 jmp 0x0068F81C
    }
    c.ecx = 0u;  // 0068F81A xor ecx, ecx
loc_0068F81C:
    c.edx = R32(c.ecx);  // 0068F81C mov edx, [ecx]
    Push(c, c.ecx);  // 0068F81E push ecx
    c.eax = c.esp;  // 0068F81F mov eax, esp
    Push(c, 0x66E580u);  // 0068F821 push 0x66E580
    Push(c, 0x0u);  // 0068F826 push 0x00
    Push(c, 0x0u);  // 0068F828 push 0x00
    Push(c, 0x0u);  // 0068F82A push 0x00
    Push(c, 0x0u);  // 0068F82C push 0x00
    W32(c.eax, c.edx);  // 0068F82E mov [eax], edx
    CallAt(c, 0x0011A910, 0x0068F835);  // 0068F830 call 0x0011A910
    c.eax = R32(0x921F4Cu);  // 0068F835 mov eax, [0x00921F4C]
    c.esp = c.esp + 0x18u;  // 0068F83A add esp, 0x18
    if (c.eax != 0) {  // 0068F83F jz 0x0068F846
        c.ecx = c.eax + 0x4u;  // 0068F841 lea ecx, [eax+0x04]
        goto loc_0068F848;  // 0068F844 jmp 0x0068F848
    }
    c.ecx = 0u;  // 0068F846 xor ecx, ecx
loc_0068F848:
    Push(c, c.ecx);  // 0068F848 push ecx
    c.ecx = R32(c.ecx);  // 0068F849 mov ecx, [ecx]
    c.eax = c.esp;  // 0068F84B mov eax, esp
    Push(c, 0x66F2F0u);  // 0068F84D push 0x66F2F0
    Push(c, 0x0u);  // 0068F852 push 0x00
    Push(c, 0x0u);  // 0068F854 push 0x00
    Push(c, 0x0u);  // 0068F856 push 0x00
    Push(c, 0x0u);  // 0068F858 push 0x00
    W32(c.eax, c.ecx);  // 0068F85A mov [eax], ecx
    CallAt(c, 0x0011A910, 0x0068F861);  // 0068F85C call 0x0011A910
    c.eax = R32(0x921F4Cu);  // 0068F861 mov eax, [0x00921F4C]
    c.esp = c.esp + 0x18u;  // 0068F866 add esp, 0x18
    if (c.eax != 0) {  // 0068F86B jz 0x0068F872
        c.ecx = c.eax + 0x4u;  // 0068F86D lea ecx, [eax+0x04]
        goto loc_0068F874;  // 0068F870 jmp 0x0068F874
    }
    c.ecx = 0u;  // 0068F872 xor ecx, ecx
loc_0068F874:
    c.edx = R32(c.ecx);  // 0068F874 mov edx, [ecx]
    Push(c, c.ecx);  // 0068F876 push ecx
    c.eax = c.esp;  // 0068F877 mov eax, esp
    Push(c, 0x66A9A0u);  // 0068F879 push 0x66A9A0
    Push(c, 0x0u);  // 0068F87E push 0x00
    Push(c, 0x0u);  // 0068F880 push 0x00
    Push(c, 0x0u);  // 0068F882 push 0x00
    Push(c, 0x0u);  // 0068F884 push 0x00
    W32(c.eax, c.edx);  // 0068F886 mov [eax], edx
    CallAt(c, 0x0011A910, 0x0068F88D);  // 0068F888 call 0x0011A910
    c.eax = R32(0x921F4Cu);  // 0068F88D mov eax, [0x00921F4C]
    c.esp = c.esp + 0x18u;  // 0068F892 add esp, 0x18
    if (c.eax != 0) {  // 0068F897 jz 0x0068F89E
        c.ecx = c.eax + 0x4u;  // 0068F899 lea ecx, [eax+0x04]
        goto loc_0068F8A0;  // 0068F89C jmp 0x0068F8A0
    }
    c.ecx = 0u;  // 0068F89E xor ecx, ecx
loc_0068F8A0:
    Push(c, c.ecx);  // 0068F8A0 push ecx
    c.ecx = R32(c.ecx);  // 0068F8A1 mov ecx, [ecx]
    c.eax = c.esp;  // 0068F8A3 mov eax, esp
    Push(c, 0x66AA20u);  // 0068F8A5 push 0x66AA20
    Push(c, 0x0u);  // 0068F8AA push 0x00
    Push(c, 0x0u);  // 0068F8AC push 0x00
    Push(c, 0x0u);  // 0068F8AE push 0x00
    Push(c, 0x0u);  // 0068F8B0 push 0x00
    W32(c.eax, c.ecx);  // 0068F8B2 mov [eax], ecx
    CallAt(c, 0x0011A910, 0x0068F8B9);  // 0068F8B4 call 0x0011A910
    Push(c, 0x40400000u);  // 0068F8B9 push 0x40400000
    CallAt(c, 0x0011E4F0, 0x0068F8C3);  // 0068F8BE call 0x0011E4F0
    c.eax = R32(0x921F4Cu);  // 0068F8C3 mov eax, [0x00921F4C]
    c.esp = c.esp + 0x1Cu;  // 0068F8C8 add esp, 0x1C
    if (c.eax != 0) {  // 0068F8CD jz 0x0068F8D4
        c.ecx = c.eax + 0x4u;  // 0068F8CF lea ecx, [eax+0x04]
        goto loc_0068F8D6;  // 0068F8D2 jmp 0x0068F8D6
    }
    c.ecx = 0u;  // 0068F8D4 xor ecx, ecx
loc_0068F8D6:
    c.edx = R32(c.ecx);  // 0068F8D6 mov edx, [ecx]
    Push(c, c.ecx);  // 0068F8D8 push ecx
    c.eax = c.esp;  // 0068F8D9 mov eax, esp
    Push(c, 0x663CA0u);  // 0068F8DB push 0x663CA0
    Push(c, 0x0u);  // 0068F8E0 push 0x00
    Push(c, 0x0u);  // 0068F8E2 push 0x00
    Push(c, 0x0u);  // 0068F8E4 push 0x00
    Push(c, 0x0u);  // 0068F8E6 push 0x00
    W32(c.eax, c.edx);  // 0068F8E8 mov [eax], edx
    CallAt(c, 0x0011A910, 0x0068F8EF);  // 0068F8EA call 0x0011A910
    c.eax = R32(0x921F4Cu);  // 0068F8EF mov eax, [0x00921F4C]
    c.esp = c.esp + 0x18u;  // 0068F8F4 add esp, 0x18
    if (c.eax != 0) {  // 0068F8F9 jz 0x0068F90C
        c.eax = c.eax + 0x4u;  // 0068F8FB add eax, 0x04
        c.eax = R32(c.eax);  // 0068F8FE mov eax, [eax]
        Push(c, c.ecx);  // 0068F900 push ecx
        c.ecx = c.esp;  // 0068F901 mov ecx, esp
        W32(c.ecx, c.eax);  // 0068F903 mov [ecx], eax
        CallAt(c, 0x00675CE0, 0x0068F90A);  // 0068F905 call 0x00675CE0
        c.ecx = Pop(c);  // 0068F90A pop ecx
        return Ret(c);  // 0068F90B ret
    }
    c.eax = 0u;  // 0068F90C xor eax, eax
    c.eax = R32(c.eax);  // 0068F90E mov eax, [eax]
    Push(c, c.ecx);  // 0068F910 push ecx
    c.ecx = c.esp;  // 0068F911 mov ecx, esp
    W32(c.ecx, c.eax);  // 0068F913 mov [ecx], eax
    CallAt(c, 0x00675CE0, 0x0068F91A);  // 0068F915 call 0x00675CE0
    c.ecx = Pop(c);  // 0068F91A pop ecx
    return Ret(c);  // 0068F91B ret
}

// BroLvl_troina_WaitTill_66DAC0 (0066DAC0): the texts fake_target; calls Scr_WaitTill, ScrField_2E267BEB_IsDefined_TUNISIA, ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set, ScrHandle_GetString2C28, ScrField_2E267BEB_TUNISIA, ScriptString_Equals, ScriptString_Release, ScrField_7B6F1CB4_TUNISIA; the script interface's 0x922188; an SEH frame (the same code as BroLvl_tunisia_WaitTill_4BE880, 0x004BE880, of TUNISIA)
void BroLvl_troina_WaitTill_66DAC0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0066DAC0 push 0xFFFFFFFF
    Push(c, 0x3595ECu);  // 0066DAC2 push 0x3595EC
    c.eax = R32(c.fs_base);  // 0066DAC7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0066DACD push eax
    W32(c.fs_base, c.esp);  // 0066DACE mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 0066DAD5 sub esp, 0x0C
    Push(c, c.ebx);  // 0066DAD8 push ebx
    Push(c, c.esi);  // 0066DAD9 push esi
    Push(c, c.edi);  // 0066DADA push edi
    W32(c.esp + 0xCu, 0x0u);  // 0066DADB mov dword ptr [esp+0x0C], 0x00
    c.edi = R32(c.esp + 0x28u);  // 0066DAE3 mov edi, [esp+0x28]
    Push(c, 0x2F9D0580u);  // 0066DAE7 push 0x2F9D0580
    Push(c, c.edi);  // 0066DAEC push edi
    CallAt(c, R32(0x922188u), 0x0066DAF3);  // 0066DAED call [0x00922188]
    c.esp = c.esp + 0x8u;  // 0066DAF3 add esp, 0x08
    c.eax = 0x3D70A110u;  // 0066DAF6 mov eax, 0x3D70A110
    Push(c, c.eax);  // 0066DAFB push eax
    Push(c, c.ecx);  // 0066DAFC push ecx
    c.eax = c.esp;  // 0066DAFD mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 0066DAFF mov [esp+0x30], esp
    W32(c.eax, c.edi);  // 0066DB03 mov [eax], edi
    CallAt(c, 0x0011E570, 0x0066DB0A);  // 0066DB05 call 0x0011E570
    c.esp = c.esp + 0x4u;  // 0066DB0A add esp, 0x04
    c.eax = c.esp;  // 0066DB0D mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0066DB0F mov [esp+0x2C], esp
    c.esi = c.esp + 0x2Cu;  // 0066DB13 lea esi, [esp+0x2C]
    W32(c.eax, c.edi);  // 0066DB17 mov [eax], edi
    CallAt(c, 0x00669F50, 0x0066DB1E);  // 0066DB19 call 0x00669F50
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0066DB1E mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 0066DB20 add esp, 0x04
    if ((c.ecx & 0xFF) == 0) goto loc_0066DC2A;  // 0066DB25 jz 0x0066DC2A
    c.eax = c.esp + 0x14u;  // 0066DB2B lea eax, [esp+0x14]
    Push(c, c.eax);  // 0066DB2F push eax
    Push(c, c.edi);  // 0066DB30 push edi
    CallAt(c, 0x0011DB20, 0x0066DB36);  // 0066DB31 call 0x0011DB20
    c.esi = c.eax;  // 0066DB36 mov esi, eax
    c.esp = c.esp + 0x4u;  // 0066DB38 add esp, 0x04
    if (c.esi == 0) {  // 0066DB3D jnz 0x0066DB44
        c.esi = 0x922E94u;  // 0066DB3F mov esi, 0x922E94
    }
    Push(c, 0x2E267BEBu);  // 0066DB44 push 0x2E267BEB
    c.ecx = c.esi;  // 0066DB49 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0066DB50);  // 0066DB4B call 0x0011DB70
    if (c.eax == 0) {  // 0066DB52 jnz 0x0066DB61
        Push(c, c.eax);  // 0066DB54 push eax
        Push(c, 0x2E267BEBu);  // 0066DB55 push 0x2E267BEB
        c.ecx = c.esi;  // 0066DB5A mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0066DB61);  // 0066DB5C call 0x0011EA10
    }
    c.ecx = c.eax;  // 0066DB61 mov ecx, eax
    CallAt(c, 0x0011A0D0, 0x0066DB68);  // 0066DB63 call 0x0011A0D0
    ua = R32(c.eax); ub = 0x0u;
    c.ebx = 0x1u;  // 0066DB6B mov ebx, 0x01
    W32(c.esp + 0x20u, 0x0u);  // 0066DB70 mov dword ptr [esp+0x20], 0x00
    W32(c.esp + 0xCu, c.ebx);  // 0066DB78 mov [esp+0x0C], ebx
    if (ua != ub) {  // 0066DB7C jz 0x0066DBBF
        c.ecx = c.esp + 0x10u;  // 0066DB7E lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 0066DB82 push ecx
        Push(c, c.ecx);  // 0066DB83 push ecx
        c.eax = c.esp;  // 0066DB84 mov eax, esp
        W32(c.esp + 0x30u, c.esp);  // 0066DB86 mov [esp+0x30], esp
        W32(c.eax, c.edi);  // 0066DB8A mov [eax], edi
        CallAt(c, 0x00669F00, 0x0066DB91);  // 0066DB8C call 0x00669F00
        c.esp = c.esp + 0x4u;  // 0066DB91 add esp, 0x04
        c.ecx = c.eax;  // 0066DB94 mov ecx, eax
        CallAt(c, 0x0011A0D0, 0x0066DB9B);  // 0066DB96 call 0x0011A0D0
        W32(c.esp + 0x20u, c.ebx);  // 0066DB9B mov [esp+0x20], ebx
        Push(c, 0x7F7958u);  // 0066DB9F push 0x7F7958
        c.ebx = 0x3u;  // 0066DBA4 mov ebx, 0x03
        Push(c, c.eax);  // 0066DBA9 push eax
        W32(c.esp + 0x14u, c.ebx);  // 0066DBAA mov [esp+0x14], ebx
        CallAt(c, 0x0011D7C0, 0x0066DBB3);  // 0066DBAE call 0x0011D7C0
        c.esp = c.esp + 0x8u;  // 0066DBB3 add esp, 0x08
        ua = (c.eax & 0xFF);
        W8(c.esp + 0x28u, uint8_t(0x1u));  // 0066DBB8 mov byte ptr [esp+0x28], 0x01
        if (ua == 0) goto loc_0066DBC4;  // 0066DBBD jz 0x0066DBC4
    }
    W8(c.esp + 0x28u, uint8_t(0x0u));  // 0066DBBF mov byte ptr [esp+0x28], 0x00
loc_0066DBC4:
    ua = (c.ebx & 0xFF); ub = 0x2u;
    W32(c.esp + 0x20u, 0x0u);  // 0066DBC7 mov dword ptr [esp+0x20], 0x00
    if ((ua & ub) != 0) {  // 0066DBCF jz 0x0066DBE1
        c.ebx = c.ebx & 0xFFFFFFFDu;  // 0066DBD1 and ebx, 0xFFFFFFFD
        c.ecx = c.esp + 0x10u;  // 0066DBD4 lea ecx, [esp+0x10]
        W32(c.esp + 0xCu, c.ebx);  // 0066DBD8 mov [esp+0x0C], ebx
        CallAt(c, 0x0011D640, 0x0066DBE1);  // 0066DBDC call 0x0011D640
    }
    ua = (c.ebx & 0xFF); ub = 0x1u;
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 0066DBE4 mov dword ptr [esp+0x20], 0xFFFFFFFF
    if ((ua & ub) != 0) {  // 0066DBEC jz 0x0066DBF7
        c.ecx = c.esp + 0x14u;  // 0066DBEE lea ecx, [esp+0x14]
        CallAt(c, 0x0011D640, 0x0066DBF7);  // 0066DBF2 call 0x0011D640
    }
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x28u)));  // 0066DBF7 mov al, byte ptr [esp+0x28]
    if ((c.eax & 0xFF) != 0) {  // 0066DBFD jz 0x0066DC16
        c.eax = 0x36CA8C2Cu;  // 0066DBFF mov eax, 0x36CA8C2C
        Push(c, c.eax);  // 0066DC04 push eax
        Push(c, c.ecx);  // 0066DC05 push ecx
        c.eax = c.esp;  // 0066DC06 mov eax, esp
        W32(c.esp + 0x30u, c.esp);  // 0066DC08 mov [esp+0x30], esp
        W32(c.eax, c.edi);  // 0066DC0C mov [eax], edi
        CallAt(c, 0x0011E570, 0x0066DC13);  // 0066DC0E call 0x0011E570
        c.esp = c.esp + 0x8u;  // 0066DC13 add esp, 0x08
    }
    Push(c, c.ecx);  // 0066DC16 push ecx
    c.eax = c.esp;  // 0066DC17 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0066DC19 mov [esp+0x2C], esp
    W32(c.eax, c.edi);  // 0066DC1D mov [eax], edi
    CallAt(c, 0x0066A090, 0x0066DC24);  // 0066DC1F call 0x0066A090
    c.esp = c.esp + 0x4u;  // 0066DC24 add esp, 0x04
    W8(c.eax, uint8_t(0x1u));  // 0066DC27 mov byte ptr [eax], 0x01
loc_0066DC2A:
    c.ecx = R32(c.esp + 0x18u);  // 0066DC2A mov ecx, [esp+0x18]
    c.edi = Pop(c);  // 0066DC2E pop edi
    c.esi = Pop(c);  // 0066DC2F pop esi
    W32(c.fs_base, c.ecx);  // 0066DC30 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0066DC37 pop ebx
    c.esp = c.esp + 0x18u;  // 0066DC38 add esp, 0x18
    return Ret(c);  // 0066DC3B ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(006676E0) { decomp::BroLvl_troina_Wait_6676E0(ctx); }
DECOMP_FUNC(0066B5D0) { decomp::BroLvl_troina_P47Attack_WaitLoop_66B5D0(ctx); }
DECOMP_FUNC(0066E3D0) { decomp::BroLvl_troina_WaitTill_66E3D0(ctx); }
DECOMP_FUNC(00685E60) { decomp::BroLvl_troina_WaitTillLoop_685E60(ctx); }
DECOMP_FUNC(00688A90) { decomp::BroLvl_troina_WaitTill_688A90(ctx); }
DECOMP_FUNC(0068F7E0) { decomp::BroLvl_troina_Wait_68F7E0(ctx); }
DECOMP_FUNC(0066DAC0) { decomp::BroLvl_troina_WaitTill_66DAC0(ctx); }
