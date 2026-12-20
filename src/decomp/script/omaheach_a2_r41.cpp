// script / OMAHEACH mission section, agent 2 round 41: omaheach level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
// and have no twin decompiled before (one per shape; the identical copies are generated from these in the same round),
// drafted by tools/decomp/draft.py and reviewed line by line against the game's listing (each line keeps the
// instruction it comes from): the same registers, pushes, SEH frames and return addresses as the game. The script
// interface's slots (0x922xxx) are named by the engine function the running game holds in each.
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

// BroLvl_omaha_beach_Second88Explosion (006AA6C0): calls the script interface's Scr_EndOn, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrSentient_SetFloat_18, the script interface's ScrActor_SetFloat_7e4, the script interface's ScrActor_SetInt_7e8, the script interface's ScrActor_SetInt_1308, the script interface's ScrSentient_SetInt_30, the script interface's ScrEnt_SetHealth, the script interface's GScr_GetNode ("targetname"), the script interface's GScr_SetGoalPosFromNode, Scr_WaitTill, the script interface's ScrEnt_GetOrigin, BroScr_ForceShootThink, BroScr_TryReload, Scr_Wait, the script interface's ScrEnt_GetOrigin, BroScr_ForceShootThink, the script interface's GScr_GetEntArray ("origin_2nd_88_explosion"), the script interface's ScrEnt_GetOrigin, BroScr_ForceShootThink, the script interface's ScrEnt_GetOrigin, the script interface's GScr_DoDamage, the script interface's ScrEnt_GetHealth, the script interface's GScr_ShellShock ("default"); sets to 1 the byte +0x64 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_omaha_beach_Second88Explosion(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 006AA6C0 push 0xFFFFFFFF
    Push(c, 0x35D2B8u);  // 006AA6C2 push 0x35D2B8
    c.eax = R32(c.fs_base);  // 006AA6C7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006AA6CD push eax
    W32(c.fs_base, c.esp);  // 006AA6CE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x40u;  // 006AA6D5 sub esp, 0x40
    Push(c, c.ebx);  // 006AA6D8 push ebx
    Push(c, c.esi);  // 006AA6D9 push esi
    Push(c, c.edi);  // 006AA6DA push edi
    c.esi = R32(c.esp + 0x5Cu);  // 006AA6DB mov esi, [esp+0x5C]
    Push(c, 0x6730AE8u);  // 006AA6DF push 0x6730AE8
    c.ebx = 0u;  // 006AA6E4 xor ebx, ebx
    Push(c, c.esi);  // 006AA6E6 push esi
    W32(c.esp + 0x5Cu, c.ebx);  // 006AA6E7 mov [esp+0x5C], ebx
    CallAt(c, R32(0x922188u), 0x006AA6F1);  // 006AA6EB call [0x00922188]
    Push(c, 0xCu);  // 006AA6F1 push 0x0C
    CallAt(c, R32(0x922928u), 0x006AA6F9);  // 006AA6F3 call [0x00922928]
    c.esp = c.esp + 0xCu;  // 006AA6F9 add esp, 0x0C
    if (c.eax != c.ebx) {  // 006AA6FE jz 0x006AA712
        W32(c.eax, 0x7F5BA0u);  // 006AA700 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x697870u);  // 006AA706 mov dword ptr [eax+0x04], 0x697870
        W32(c.eax + 0x8u, c.esi);  // 006AA70D mov [eax+0x08], esi
        goto loc_006AA714;  // 006AA710 jmp 0x006AA714
    }
    c.eax = 0u;  // 006AA712 xor eax, eax
loc_006AA714:
    Push(c, c.ebx);  // 006AA714 push ebx
    Push(c, c.eax);  // 006AA715 push eax
    Push(c, c.esi);  // 006AA716 push esi
    Push(c, c.ebx);  // 006AA717 push ebx
    Push(c, c.ebx);  // 006AA718 push ebx
    Push(c, c.ebx);  // 006AA719 push ebx
    CallAt(c, R32(0x92216Cu), 0x006AA720);  // 006AA71A call [0x0092216C]
    Push(c, 0x41800000u);  // 006AA720 push 0x41800000
    Push(c, c.esi);  // 006AA725 push esi
    CallAt(c, R32(0x922DF4u), 0x006AA72C);  // 006AA726 call [0x00922DF4]
    Push(c, 0x49742400u);  // 006AA72C push 0x49742400
    Push(c, c.esi);  // 006AA731 push esi
    CallAt(c, R32(0x922D0Cu), 0x006AA738);  // 006AA732 call [0x00922D0C]
    Push(c, 0x1u);  // 006AA738 push 0x01
    Push(c, c.esi);  // 006AA73A push esi
    CallAt(c, R32(0x922D14u), 0x006AA741);  // 006AA73B call [0x00922D14]
    Push(c, c.ebx);  // 006AA741 push ebx
    Push(c, c.esi);  // 006AA742 push esi
    CallAt(c, R32(0x922D24u), 0x006AA749);  // 006AA743 call [0x00922D24]
    Push(c, 0x1u);  // 006AA749 push 0x01
    Push(c, c.esi);  // 006AA74B push esi
    CallAt(c, R32(0x922E0Cu), 0x006AA752);  // 006AA74C call [0x00922E0C]
    c.esp = c.esp + 0x40u;  // 006AA752 add esp, 0x40
    Push(c, 0xC8u);  // 006AA755 push 0xC8
    Push(c, c.esi);  // 006AA75A push esi
    CallAt(c, R32(0x922B94u), 0x006AA761);  // 006AA75B call [0x00922B94]
    c.esp = c.esp + 0x8u;  // 006AA761 add esp, 0x08
    Push(c, 0x82DDA8u);  // 006AA764 push 0x82DDA8
    c.ecx = c.esp + 0x10u;  // 006AA769 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x006AA772);  // 006AA76D call 0x0011EB50
    Push(c, c.ebx);  // 006AA772 push ebx
    Push(c, c.ebx);  // 006AA773 push ebx
    c.eax = c.esp + 0x14u;  // 006AA774 lea eax, [esp+0x14]
    Push(c, c.eax);  // 006AA778 push eax
    c.ecx = c.esp + 0x6Cu;  // 006AA779 lea ecx, [esp+0x6C]
    Push(c, c.ecx);  // 006AA77D push ecx
    W8(c.esp + 0x64u, uint8_t(0x1u));  // 006AA77E mov byte ptr [esp+0x64], 0x01
    CallAt(c, R32(0x9221CCu), 0x006AA789);  // 006AA783 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 006AA789 add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x5Cu, c.eax);  // 006AA78F mov [esp+0x5C], eax
    if (ua == ub) {  // 006AA793 jnz 0x006AA799
        W32(c.esp + 0x5Cu, c.ebx);  // 006AA795 mov [esp+0x5C], ebx
    }
    c.edx = c.esp + 0x5Cu;  // 006AA799 lea edx, [esp+0x5C]
    Push(c, c.edx);  // 006AA79D push edx
    Push(c, c.esi);  // 006AA79E push esi
    CallAt(c, R32(0x922688u), 0x006AA7A5);  // 006AA79F call [0x00922688]
    c.esp = c.esp + 0x8u;  // 006AA7A5 add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 006AA7A8 lea ecx, [esp+0x0C]
    W8(c.esp + 0x54u, uint8_t((c.ebx & 0xFF)));  // 006AA7AC mov byte ptr [esp+0x54], bl
    CallAt(c, 0x0011D640, 0x006AA7B5);  // 006AA7B0 call 0x0011D640
    c.eax = 0x32304Cu;  // 006AA7B5 mov eax, 0x32304C
    Push(c, c.eax);  // 006AA7BA push eax
    Push(c, c.ecx);  // 006AA7BB push ecx
    c.eax = c.esp;  // 006AA7BC mov eax, esp
    W32(c.esp + 0x64u, c.esp);  // 006AA7BE mov [esp+0x64], esp
    W32(c.eax, c.esi);  // 006AA7C2 mov [eax], esi
    CallAt(c, 0x0011E570, 0x006AA7C9);  // 006AA7C4 call 0x0011E570
    c.esp = c.esp + 0x4u;  // 006AA7C9 add esp, 0x04
    c.eax = c.esp;  // 006AA7CC mov eax, esp
    W32(c.esp + 0x60u, c.esp);  // 006AA7CE mov [esp+0x60], esp
    Push(c, c.ecx);  // 006AA7D2 push ecx
    W32(c.eax, 0x1u);  // 006AA7D3 mov dword ptr [eax], 0x01
    c.ecx = R32(0x922E84u);  // 006AA7D9 mov ecx, [0x00922E84]
    c.eax = c.esp;  // 006AA7DF mov eax, esp
    W32(c.esp + 0x64u, c.esp);  // 006AA7E1 mov [esp+0x64], esp
    Push(c, c.ecx);  // 006AA7E5 push ecx
    W32(c.eax, c.ecx);  // 006AA7E6 mov [eax], ecx
    c.eax = c.esp;  // 006AA7E8 mov eax, esp
    W32(c.esp + 0x68u, c.esp);  // 006AA7EA mov [esp+0x68], esp
    Push(c, c.ecx);  // 006AA7EE push ecx
    c.ecx = c.esp;  // 006AA7EF mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 006AA7F1 mov [esp+0x24], esp
    Push(c, 0x922E90u);  // 006AA7F5 push 0x922E90
    W32(c.eax, c.ebx);  // 006AA7FA mov [eax], ebx
    CallAt(c, 0x0011D5E0, 0x006AA801);  // 006AA7FC call 0x0011D5E0
    c.edi = R32(c.esp + 0x74u);  // 006AA801 mov edi, [esp+0x74]
    c.xmm[0] = X86Xmm{};  // 006AA805 xorps xmm0, xmm0
    c.edx = c.esp + 0x2Cu;  // 006AA808 lea edx, [esp+0x2C]
    Push(c, c.edi);  // 006AA80C push edi
    Push(c, c.edx);  // 006AA80D push edx
    W8(c.esp + 0x6Cu, uint8_t(0x3u));  // 006AA80E mov byte ptr [esp+0x6C], 0x03
    W32(c.esp + 0x74u, c.xmm[0].u[0]);  // 006AA813 movss [esp+0x74], xmm0
    CallAt(c, R32(0x922B20u), 0x006AA81F);  // 006AA819 call [0x00922B20]
    c.ecx = R32(c.esp + 0x74u);  // 006AA81F mov ecx, [esp+0x74]
    c.esp = c.esp + 0x8u;  // 006AA823 add esp, 0x08
    Push(c, c.ecx);  // 006AA826 push ecx
    c.ecx = R32(c.eax);  // 006AA827 mov ecx, [eax]
    c.esp = c.esp - 0xCu;  // 006AA829 sub esp, 0x0C
    c.edx = c.esp;  // 006AA82C mov edx, esp
    W32(c.edx, c.ecx);  // 006AA82E mov [edx], ecx
    c.ecx = R32(c.eax + 0x4u);  // 006AA830 mov ecx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 006AA833 mov eax, [eax+0x08]
    W32(c.edx + 0x4u, c.ecx);  // 006AA836 mov [edx+0x04], ecx
    Push(c, c.ecx);  // 006AA839 push ecx
    W32(c.edx + 0x8u, c.eax);  // 006AA83A mov [edx+0x08], eax
    c.eax = c.esp;  // 006AA83D mov eax, esp
    W32(c.esp + 0x80u, c.esp);  // 006AA83F mov [esp+0x80], esp
    W32(c.eax, c.esi);  // 006AA846 mov [eax], esi
    W8(c.esp + 0x78u, uint8_t((c.ebx & 0xFF)));  // 006AA848 mov byte ptr [esp+0x78], bl
    CallAt(c, 0x001D5890, 0x006AA851);  // 006AA84C call 0x001D5890
    c.ecx = R32(0x922EA8u);  // 006AA851 mov ecx, [0x00922EA8]
    c.esp = c.esp + 0x24u;  // 006AA857 add esp, 0x24
    Push(c, c.ecx);  // 006AA85A push ecx
    Push(c, c.ecx);  // 006AA85B push ecx
    W32(c.esp + 0x64u, c.esp);  // 006AA85C mov [esp+0x64], esp
    c.eax = c.esp;  // 006AA860 mov eax, esp
    Push(c, c.ecx);  // 006AA862 push ecx
    W32(c.esp + 0x68u, c.esp);  // 006AA863 mov [esp+0x68], esp
loc_006AA867:
    c.xmm[0] = X86Xmm{};  // 006AA867 xorps xmm0, xmm0
    W32(c.eax, c.xmm[0].u[0]);  // 006AA86A movss [eax], xmm0
    c.eax = c.esp;  // 006AA86E mov eax, esp
    W32(c.eax, c.esi);  // 006AA870 mov [eax], esi
    CallAt(c, 0x001C99F0, 0x006AA877);  // 006AA872 call 0x001C99F0
    c.esp = c.esp + 0xCu;  // 006AA877 add esp, 0x0C
    Push(c, 0x40800000u);  // 006AA87A push 0x40800000
    CallAt(c, 0x0011E4F0, 0x006AA884);  // 006AA87F call 0x0011E4F0
    c.edx = R32(0x921F94u);  // 006AA884 mov edx, [0x00921F94]
    c.eax = R32(c.edx + 0xA30u);  // 006AA88A mov eax, [edx+0xA30]
    c.esp = c.esp + 0x4u;  // 006AA890 add esp, 0x04
    if (c.eax == c.ebx) {  // 006AA895 jnz 0x006AA927
        Push(c, c.ecx);  // 006AA89B push ecx
        c.eax = c.esp;  // 006AA89C mov eax, esp
        W32(c.esp + 0x1Cu, c.esp);  // 006AA89E mov [esp+0x1C], esp
        Push(c, c.ecx);  // 006AA8A2 push ecx
        W32(c.eax, 0x1u);  // 006AA8A3 mov dword ptr [eax], 0x01
        c.ecx = R32(0x922E84u);  // 006AA8A9 mov ecx, [0x00922E84]
        c.eax = c.esp;  // 006AA8AF mov eax, esp
        W32(c.esp + 0x20u, c.esp);  // 006AA8B1 mov [esp+0x20], esp
        Push(c, c.ecx);  // 006AA8B5 push ecx
        W32(c.eax, c.ecx);  // 006AA8B6 mov [eax], ecx
        W32(c.esp + 0x24u, c.esp);  // 006AA8B8 mov [esp+0x24], esp
        c.eax = c.esp;  // 006AA8BC mov eax, esp
        Push(c, c.ecx);  // 006AA8BE push ecx
        c.ecx = c.esp;  // 006AA8BF mov ecx, esp
        W32(c.esp + 0x28u, c.esp);  // 006AA8C1 mov [esp+0x28], esp
        Push(c, 0x922E90u);  // 006AA8C5 push 0x922E90
        W32(c.eax, c.ebx);  // 006AA8CA mov [eax], ebx
        CallAt(c, 0x0011D5E0, 0x006AA8D1);  // 006AA8CC call 0x0011D5E0
        LoadSS(c, 0, R32(0x83EAF4u));  // 006AA8D1 movss xmm0, dword ptr [0x0083EAF4]
        c.edx = c.esp + 0x38u;  // 006AA8D9 lea edx, [esp+0x38]
        Push(c, c.edi);  // 006AA8DD push edi
        Push(c, c.edx);  // 006AA8DE push edx
        W8(c.esp + 0x6Cu, uint8_t(0x4u));  // 006AA8DF mov byte ptr [esp+0x6C], 0x04
        W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 006AA8E4 movss [esp+0x28], xmm0
        CallAt(c, R32(0x922B20u), 0x006AA8F0);  // 006AA8EA call [0x00922B20]
        c.ecx = R32(c.esp + 0x28u);  // 006AA8F0 mov ecx, [esp+0x28]
        c.esp = c.esp + 0x8u;  // 006AA8F4 add esp, 0x08
        Push(c, c.ecx);  // 006AA8F7 push ecx
        c.ecx = R32(c.eax);  // 006AA8F8 mov ecx, [eax]
        c.esp = c.esp - 0xCu;  // 006AA8FA sub esp, 0x0C
        c.edx = c.esp;  // 006AA8FD mov edx, esp
        W32(c.edx, c.ecx);  // 006AA8FF mov [edx], ecx
        c.ecx = R32(c.eax + 0x4u);  // 006AA901 mov ecx, [eax+0x04]
        c.eax = R32(c.eax + 0x8u);  // 006AA904 mov eax, [eax+0x08]
        W32(c.edx + 0x4u, c.ecx);  // 006AA907 mov [edx+0x04], ecx
        Push(c, c.ecx);  // 006AA90A push ecx
        W32(c.edx + 0x8u, c.eax);  // 006AA90B mov [edx+0x08], eax
        c.eax = c.esp;  // 006AA90E mov eax, esp
        W32(c.esp + 0x3Cu, c.esp);  // 006AA910 mov [esp+0x3C], esp
        W32(c.eax, c.esi);  // 006AA914 mov [eax], esi
        W8(c.esp + 0x78u, uint8_t((c.ebx & 0xFF)));  // 006AA916 mov byte ptr [esp+0x78], bl
        CallAt(c, 0x001D5890, 0x006AA91F);  // 006AA91A call 0x001D5890
        c.esp = c.esp + 0x24u;  // 006AA91F add esp, 0x24
        goto loc_006AAA7F;  // 006AA922 jmp 0x006AAA7F
    }
    Push(c, 0x8177E4u);  // 006AA927 push 0x8177E4
    c.ecx = c.esp + 0x60u;  // 006AA92C lea ecx, [esp+0x60]
    CallAt(c, 0x0011EB50, 0x006AA935);  // 006AA930 call 0x0011EB50
    Push(c, c.ecx);  // 006AA935 push ecx
    c.eax = c.esp;  // 006AA936 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 006AA938 mov [esp+0x1C], esp
    Push(c, c.ecx);  // 006AA93C push ecx
    W32(c.eax, 0x1u);  // 006AA93D mov dword ptr [eax], 0x01
    c.ecx = R32(0x922E84u);  // 006AA943 mov ecx, [0x00922E84]
    c.eax = c.esp;  // 006AA949 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 006AA94B mov [esp+0x20], esp
    Push(c, c.ecx);  // 006AA94F push ecx
    W32(c.eax, c.ecx);  // 006AA950 mov [eax], ecx
    W32(c.esp + 0x24u, c.esp);  // 006AA952 mov [esp+0x24], esp
    c.eax = c.esp;  // 006AA956 mov eax, esp
    Push(c, c.ecx);  // 006AA958 push ecx
    c.ecx = c.esp;  // 006AA959 mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 006AA95B mov [esp+0x28], esp
    Push(c, 0x922E90u);  // 006AA95F push 0x922E90
    W8(c.esp + 0x68u, uint8_t(0x5u));  // 006AA964 mov byte ptr [esp+0x68], 0x05
    W32(c.eax, c.ebx);  // 006AA969 mov [eax], ebx
    CallAt(c, 0x0011D5E0, 0x006AA970);  // 006AA96B call 0x0011D5E0
    c.xmm[0] = X86Xmm{};  // 006AA970 xorps xmm0, xmm0
    Push(c, c.ebx);  // 006AA973 push ebx
    Push(c, c.ebx);  // 006AA974 push ebx
    Push(c, c.ebx);  // 006AA975 push ebx
    c.edx = c.esp + 0x78u;  // 006AA976 lea edx, [esp+0x78]
    Push(c, 0xD786B4Cu);  // 006AA97A push 0xD786B4C
    Push(c, c.edx);  // 006AA97F push edx
    W8(c.esp + 0x78u, uint8_t(0x6u));  // 006AA980 mov byte ptr [esp+0x78], 0x06
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 006AA985 movss [esp+0x38], xmm0
    CallAt(c, R32(0x9221C4u), 0x006AA991);  // 006AA98B call [0x009221C4]
    Push(c, c.eax);  // 006AA991 push eax
    c.eax = c.esp + 0x5Cu;  // 006AA992 lea eax, [esp+0x5C]
    Push(c, c.eax);  // 006AA996 push eax
    CallAt(c, R32(0x922B20u), 0x006AA99D);  // 006AA997 call [0x00922B20]
    c.ecx = R32(c.esp + 0x40u);  // 006AA99D mov ecx, [esp+0x40]
    c.esp = c.esp + 0x1Cu;  // 006AA9A1 add esp, 0x1C
    Push(c, c.ecx);  // 006AA9A4 push ecx
    c.ecx = R32(c.eax);  // 006AA9A5 mov ecx, [eax]
    c.esp = c.esp - 0xCu;  // 006AA9A7 sub esp, 0x0C
    c.edx = c.esp;  // 006AA9AA mov edx, esp
    W32(c.edx, c.ecx);  // 006AA9AC mov [edx], ecx
    c.ecx = R32(c.eax + 0x4u);  // 006AA9AE mov ecx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 006AA9B1 mov eax, [eax+0x08]
    W32(c.edx + 0x4u, c.ecx);  // 006AA9B4 mov [edx+0x04], ecx
    Push(c, c.ecx);  // 006AA9B7 push ecx
    W32(c.edx + 0x8u, c.eax);  // 006AA9B8 mov [edx+0x08], eax
    c.eax = c.esp;  // 006AA9BB mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 006AA9BD mov [esp+0x3C], esp
    W32(c.eax, c.esi);  // 006AA9C1 mov [eax], esi
    W8(c.esp + 0x78u, uint8_t(0x5u));  // 006AA9C3 mov byte ptr [esp+0x78], 0x05
    CallAt(c, 0x001D5890, 0x006AA9CD);  // 006AA9C8 call 0x001D5890
    c.esp = c.esp + 0x24u;  // 006AA9CD add esp, 0x24
    c.ecx = c.esp + 0x5Cu;  // 006AA9D0 lea ecx, [esp+0x5C]
    W8(c.esp + 0x54u, uint8_t((c.ebx & 0xFF)));  // 006AA9D4 mov byte ptr [esp+0x54], bl
    CallAt(c, 0x0011D640, 0x006AA9DD);  // 006AA9D8 call 0x0011D640
    c.ecx = R32(0x921F94u);  // 006AA9DD mov ecx, [0x00921F94]
    c.edx = R32(c.ecx + 0x7F8u);  // 006AA9E3 mov edx, [ecx+0x7F8]
    Push(c, c.edx);  // 006AA9E9 push edx
    c.eax = c.esp + 0x44u;  // 006AA9EA lea eax, [esp+0x44]
    Push(c, c.eax);  // 006AA9EE push eax
    CallAt(c, R32(0x922B20u), 0x006AA9F5);  // 006AA9EF call [0x00922B20]
    c.ecx = R32(c.eax);  // 006AA9F5 mov ecx, [eax]
    W32(c.esp + 0x24u, c.ecx);  // 006AA9F7 mov [esp+0x24], ecx
    c.edx = R32(c.eax + 0x4u);  // 006AA9FB mov edx, [eax+0x04]
    c.ecx = R32(0x921F94u);  // 006AA9FE mov ecx, [0x00921F94]
    W32(c.esp + 0x28u, c.edx);  // 006AAA04 mov [esp+0x28], edx
    c.eax = R32(c.eax + 0x8u);  // 006AAA08 mov eax, [eax+0x08]
    c.edx = c.esp + 0x24u;  // 006AAA0B lea edx, [esp+0x24]
    Push(c, c.edx);  // 006AAA0F push edx
    W32(c.esp + 0x30u, c.eax);  // 006AAA10 mov [esp+0x30], eax
    c.eax = R32(c.ecx + 0x7F8u);  // 006AAA14 mov eax, [ecx+0x7F8]
    Push(c, 0x43AF0000u);  // 006AAA1A push 0x43AF0000
    Push(c, c.eax);  // 006AAA1F push eax
    CallAt(c, R32(0x922558u), 0x006AAA26);  // 006AAA20 call [0x00922558]
    c.eax = R32(0x921F94u);  // 006AAA26 mov eax, [0x00921F94]
    c.ecx = R32(c.eax + 0x7F8u);  // 006AAA2B mov ecx, [eax+0x7F8]
    Push(c, c.ecx);  // 006AAA31 push ecx
    CallAt(c, R32(0x922B90u), 0x006AAA38);  // 006AAA32 call [0x00922B90]
    c.esp = c.esp + 0x18u;  // 006AAA38 add esp, 0x18
    if (int32_t(c.eax) > int32_t(c.ebx)) goto loc_006AAA7F;  // 006AAA3D jnle 0x006AAA7F
    Push(c, 0x831F70u);  // 006AAA3F push 0x831F70
    c.ecx = c.esp + 0x10u;  // 006AAA44 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x006AAA4D);  // 006AAA48 call 0x0011EB50
    c.edx = R32(0x921F94u);  // 006AAA4D mov edx, [0x00921F94]
    c.eax = R32(c.edx + 0x7F8u);  // 006AAA53 mov eax, [edx+0x7F8]
    Push(c, 0x40C00000u);  // 006AAA59 push 0x40C00000
    c.ecx = c.esp + 0x10u;  // 006AAA5E lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 006AAA62 push ecx
    Push(c, c.eax);  // 006AAA63 push eax
    W8(c.esp + 0x60u, uint8_t(0x7u));  // 006AAA64 mov byte ptr [esp+0x60], 0x07
    CallAt(c, R32(0x922624u), 0x006AAA6F);  // 006AAA69 call [0x00922624]
    c.esp = c.esp + 0xCu;  // 006AAA6F add esp, 0x0C
    c.ecx = c.esp + 0xCu;  // 006AAA72 lea ecx, [esp+0x0C]
    W8(c.esp + 0x54u, uint8_t((c.ebx & 0xFF)));  // 006AAA76 mov byte ptr [esp+0x54], bl
    CallAt(c, 0x0011D640, 0x006AAA7F);  // 006AAA7A call 0x0011D640
loc_006AAA7F:
    c.edx = R32(0x922EA8u);  // 006AAA7F mov edx, [0x00922EA8]
    Push(c, c.edx);  // 006AAA85 push edx
    Push(c, c.ecx);  // 006AAA86 push ecx
    W32(c.esp + 0x20u, c.esp);  // 006AAA87 mov [esp+0x20], esp
    c.eax = c.esp;  // 006AAA8B mov eax, esp
    Push(c, c.ecx);  // 006AAA8D push ecx
    W32(c.esp + 0x24u, c.esp);  // 006AAA8E mov [esp+0x24], esp
    goto loc_006AA867;  // 006AAA92 jmp 0x006AA867
}

// BroLvl_omaha_beach_CheckBunkers (006B0070): calls Scr_GetEntArray ("check_bunkers"), DynArray_Resize, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Wait, the script interface's Scr_QueueNotify, ScrCall_SendGameMessageBoldCStr_LIBEATOR ("outstanding!!!!"), the script interface's GScr_PlaySoundWithNotify ("OMA_E07L04n_HAW_Outstandi"), Scr_WaitTill, the script interface's GScr_GetEntArray ("mg_beach_trig"), the script interface's Scr_QueueNotify (2 times), ScrCall_SendGameMessageBoldCStr_GELA ("Those 88s are slaughtering us!"), the script interface's GScr_PlaySoundWithNotify ("OMA_E01L14_HAW_Those88sAr"), Scr_WaitTill, the script interface's GScr_PlaySound ("OMA_Big_Water_explo"), Scr_Wait, the script interface's GScr_PlaySound ("fire_fuel_a150_xxlg_a"), the script interface's ScrEnt_GetOrigin, the script interface's GScr_Earthquake, Scr_Wait, the script interface's ScrEnt_GetOrigin, the script interface's ScrEnt_GetHealth, the script interface's GScr_DoDamage, the script interface's GScr_MissionFailed, Scr_Free (notify hashes 0xFFFFFFFF, 0x3DCCCCCD, 0x47B05CA0, 0x4DC7AA96, 0xE2A210CF, 0x6C85ED88, 0x3FC00000, 0x44200000, 0x40000000, 0x3F800000, 0x3F000000); sets to 1 the byte +0x4C of an object it holds (the level object for a notify); threads of BroLvl_omaha_beach_CheckBunkerKills; in an SEH frame, its script strings released
void BroLvl_omaha_beach_CheckBunkers(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 006B0070 push 0xFFFFFFFF
    Push(c, 0x35D98Du);  // 006B0072 push 0x35D98D
    c.eax = R32(c.fs_base);  // 006B0077 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006B007D push eax
    W32(c.fs_base, c.esp);  // 006B007E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x28u;  // 006B0085 sub esp, 0x28
    Push(c, c.ebx);  // 006B0088 push ebx
    c.ebx = 0u;  // 006B0089 xor ebx, ebx
    Push(c, c.esi);  // 006B008B push esi
    Push(c, c.edi);  // 006B008C push edi
    W32(c.esp + 0x10u, c.ebx);  // 006B008D mov [esp+0x10], ebx
    W32(c.esp + 0x14u, c.ebx);  // 006B0091 mov [esp+0x14], ebx
    W32(c.esp + 0x18u, c.ebx);  // 006B0095 mov [esp+0x18], ebx
    Push(c, 0x817E2Cu);  // 006B0099 push 0x817E2C
    c.ecx = c.esp + 0x10u;  // 006B009E lea ecx, [esp+0x10]
    W32(c.esp + 0x40u, c.ebx);  // 006B00A2 mov [esp+0x40], ebx
    CallAt(c, 0x0011EB50, 0x006B00AB);  // 006B00A6 call 0x0011EB50
    Push(c, c.ebx);  // 006B00AB push ebx
    c.ecx = c.esp + 0x14u;  // 006B00AC lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 006B00B0 push ecx
    c.eax = 0xD786B4Cu;  // 006B00B1 mov eax, 0xD786B4C
    Push(c, c.eax);  // 006B00B6 push eax
    c.edx = c.esp + 0x18u;  // 006B00B7 lea edx, [esp+0x18]
    Push(c, c.edx);  // 006B00BB push edx
    W8(c.esp + 0x4Cu, uint8_t(0x1u));  // 006B00BC mov byte ptr [esp+0x4C], 0x01
    CallAt(c, 0x0011F5D0, 0x006B00C6);  // 006B00C1 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 006B00C6 add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 006B00C9 lea ecx, [esp+0x0C]
    W8(c.esp + 0x3Cu, uint8_t((c.ebx & 0xFF)));  // 006B00CD mov byte ptr [esp+0x3C], bl
    CallAt(c, 0x0011D640, 0x006B00D6);  // 006B00D1 call 0x0011D640
    c.eax = R32(c.esp + 0x18u);  // 006B00D6 mov eax, [esp+0x18]
    c.ecx = R32(0x921F94u);  // 006B00DA mov ecx, [0x00921F94]
    W32(c.ecx + 0xA78u, c.eax);  // 006B00E0 mov [ecx+0xA78], eax
    c.eax = R32(0x921F94u);  // 006B00E6 mov eax, [0x00921F94]
    c.edi = R32(c.eax + 0xA78u);  // 006B00EB mov edi, [eax+0xA78]
    c.ecx = 0u;  // 006B00F1 xor ecx, ecx
    c.esi = 0u;  // 006B00F3 xor esi, esi
    SetLow8(c.ecx, (int32_t(c.edi) > int32_t(c.ebx)) ? 1u : 0u);  // 006B00F7 setnle cl
    if (c.ecx == c.ebx) goto loc_006B016A;  // 006B00FC jz 0x006B016A
    c.edi = c.edi;  // 006B00FE mov edi, edi
loc_006B0100:
    if (c.esi >= R32(c.esp + 0x18u)) {  // 006B0104 jb 0x006B0117
        c.eax = c.esi + 0x1u;  // 006B0106 lea eax, [esi+0x01]
        c.ecx = c.eax + 0x3u;  // 006B0109 lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 006B010C push ecx
        Push(c, c.eax);  // 006B010D push eax
        c.ecx = c.esp + 0x18u;  // 006B010E lea ecx, [esp+0x18]
        CallAt(c, 0x00015A90, 0x006B0117);  // 006B0112 call 0x00015A90
    }
    c.edx = R32(c.esp + 0x10u);  // 006B0117 mov edx, [esp+0x10]
    c.edi = R32(c.edx + c.esi * 4);  // 006B011B mov edi, [edx+esi*4]
    c.eax = c.edx + c.esi * 4;  // 006B011E lea eax, [edx+esi*4]
    Push(c, 0xCu);  // 006B0121 push 0x0C
    CallAt(c, R32(0x922928u), 0x006B0129);  // 006B0123 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006B0129 add esp, 0x04
    if (c.eax != c.ebx) {  // 006B012E jz 0x006B0142
        W32(c.eax, 0x7F5BA0u);  // 006B0130 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x69CAA0u);  // 006B0136 mov dword ptr [eax+0x04], 0x69CAA0
        W32(c.eax + 0x8u, c.edi);  // 006B013D mov [eax+0x08], edi
        goto loc_006B0144;  // 006B0140 jmp 0x006B0144
    }
    c.eax = 0u;  // 006B0142 xor eax, eax
loc_006B0144:
    Push(c, c.ebx);  // 006B0144 push ebx
    Push(c, c.eax);  // 006B0145 push eax
    Push(c, c.edi);  // 006B0146 push edi
    Push(c, c.ebx);  // 006B0147 push ebx
    Push(c, c.ebx);  // 006B0148 push ebx
    Push(c, c.ebx);  // 006B0149 push ebx
    CallAt(c, R32(0x92216Cu), 0x006B0150);  // 006B014A call [0x0092216C]
    c.eax = R32(0x921F94u);  // 006B0150 mov eax, [0x00921F94]
    c.edi = R32(c.eax + 0xA78u);  // 006B0155 mov edi, [eax+0xA78]
    c.esp = c.esp + 0x18u;  // 006B015B add esp, 0x18
    c.esi = c.esi + 1u;  // 006B015E inc esi
    c.ecx = 0u;  // 006B015F xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.esi) < int32_t(c.edi)) ? 1u : 0u);  // 006B0163 setl cl
    if (c.ecx != c.ebx) goto loc_006B0100;  // 006B0168 jnz 0x006B0100
loc_006B016A:
    W32(c.eax + 0xA54u, c.ebx);  // 006B016A mov [eax+0xA54], ebx
    c.eax = R32(0x921F94u);  // 006B0170 mov eax, [0x00921F94]
    c.esi = R32(c.eax + 0xA78u);  // 006B0175 mov esi, [eax+0xA78]
    c.edi = R32(c.eax + 0xA54u);  // 006B017B mov edi, [eax+0xA54]
    c.ecx = 0u;  // 006B0181 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.edi) < int32_t(c.esi)) ? 1u : 0u);  // 006B0185 setl cl
    if (c.ecx == c.ebx) goto loc_006B01C3;  // 006B018A jz 0x006B01C3
    c.esp = c.esp;  // 006B018C lea esp, [esp]
loc_006B0190:
    Push(c, 0x3DCCCCCDu);  // 006B0190 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x006B019A);  // 006B0195 call 0x0011E4F0
    c.eax = R32(0x921F94u);  // 006B019A mov eax, [0x00921F94]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x9F0u)));  // 006B019F mov cl, byte ptr [eax+0x9F0]
    c.esp = c.esp + 0x4u;  // 006B01A5 add esp, 0x04
    if ((c.ecx & 0xFF) != (c.ebx & 0xFF)) goto loc_006B01CF;  // 006B01AA jnz 0x006B01CF
    c.esi = R32(c.eax + 0xA78u);  // 006B01AC mov esi, [eax+0xA78]
    c.edi = R32(c.eax + 0xA54u);  // 006B01B2 mov edi, [eax+0xA54]
    c.ecx = 0u;  // 006B01B8 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.edi) < int32_t(c.esi)) ? 1u : 0u);  // 006B01BC setl cl
    if (c.ecx != c.ebx) goto loc_006B0190;  // 006B01C1 jnz 0x006B0190
loc_006B01C3:
    if (uint32_t(R8(c.eax + 0x9F0u)) == (c.ebx & 0xFF)) goto loc_006B0288;  // 006B01C9 jz 0x006B0288
loc_006B01CF:
    c.eax = R32(c.eax + 0x4u);  // 006B01CF mov eax, [eax+0x04]
    Push(c, 0x47B05CA0u);  // 006B01D2 push 0x47B05CA0
    Push(c, c.eax);  // 006B01D7 push eax
    CallAt(c, R32(0x9221A4u), 0x006B01DE);  // 006B01D8 call [0x009221A4]
    Push(c, 0x817E1Cu);  // 006B01DE push 0x817E1C
    CallAt(c, 0x005B45B0, 0x006B01E8);  // 006B01E3 call 0x005B45B0
    c.esp = c.esp + 0xCu;  // 006B01E8 add esp, 0x0C
    Push(c, 0x817E00u);  // 006B01EB push 0x817E00
    c.ecx = c.esp + 0x10u;  // 006B01F0 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x006B01F9);  // 006B01F4 call 0x0011EB50
    c.eax = R32(0x921F94u);  // 006B01F9 mov eax, [0x00921F94]
    c.eax = R32(c.eax + 0x8A0u);  // 006B01FE mov eax, [eax+0x8A0]
    Push(c, c.ebx);  // 006B0204 push ebx
    Push(c, 0x4DC7AA96u);  // 006B0205 push 0x4DC7AA96
    c.ecx = c.esp + 0x14u;  // 006B020A lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 006B020E push ecx
    Push(c, c.eax);  // 006B020F push eax
    W8(c.esp + 0x4Cu, uint8_t(0x2u));  // 006B0210 mov byte ptr [esp+0x4C], 0x02
    CallAt(c, R32(0x92220Cu), 0x006B021B);  // 006B0215 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 006B021B add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 006B021E lea ecx, [esp+0x0C]
    W8(c.esp + 0x3Cu, uint8_t((c.ebx & 0xFF)));  // 006B0222 mov byte ptr [esp+0x3C], bl
    CallAt(c, 0x0011D640, 0x006B022B);  // 006B0226 call 0x0011D640
    c.edx = R32(0x921F94u);  // 006B022B mov edx, [0x00921F94]
    c.eax = 0x4DC7AA96u;  // 006B0231 mov eax, 0x4DC7AA96
    Push(c, c.eax);  // 006B0236 push eax
    Push(c, c.ecx);  // 006B0237 push ecx
    c.ecx = R32(c.edx + 0x8A0u);  // 006B0238 mov ecx, [edx+0x8A0]
    c.eax = c.esp;  // 006B023E mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 006B0240 mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 006B0244 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x006B024B);  // 006B0246 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 006B024B add esp, 0x08
    Push(c, 0x817DF0u);  // 006B024E push 0x817DF0
    c.ecx = c.esp + 0x10u;  // 006B0253 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x006B025C);  // 006B0257 call 0x0011EB50
    Push(c, c.ebx);  // 006B025C push ebx
    Push(c, c.ebx);  // 006B025D push ebx
    Push(c, c.ebx);  // 006B025E push ebx
    c.edx = c.esp + 0x18u;  // 006B025F lea edx, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 006B0263 push 0xD786B4C
    Push(c, c.edx);  // 006B0268 push edx
    W8(c.esp + 0x50u, uint8_t(0x3u));  // 006B0269 mov byte ptr [esp+0x50], 0x03
    CallAt(c, R32(0x9221C4u), 0x006B0274);  // 006B026E call [0x009221C4]
    Push(c, 0xE2A210CFu);  // 006B0274 push 0xE2A210CF
    Push(c, c.eax);  // 006B0279 push eax
    CallAt(c, R32(0x9221A4u), 0x006B0280);  // 006B027A call [0x009221A4]
    c.esp = c.esp + 0x1Cu;  // 006B0280 add esp, 0x1C
    goto loc_006B0457;  // 006B0283 jmp 0x006B0457
loc_006B0288:
    c.eax = R32(c.eax + 0x4u);  // 006B0288 mov eax, [eax+0x04]
    Push(c, 0x6C85ED88u);  // 006B028B push 0x6C85ED88
    Push(c, c.eax);  // 006B0290 push eax
    CallAt(c, R32(0x9221A4u), 0x006B0297);  // 006B0291 call [0x009221A4]
    Push(c, 0x817DD0u);  // 006B0297 push 0x817DD0
    CallAt(c, 0x006025B0, 0x006B02A1);  // 006B029C call 0x006025B0
    c.esp = c.esp + 0xCu;  // 006B02A1 add esp, 0x0C
    Push(c, 0x817DB4u);  // 006B02A4 push 0x817DB4
    c.ecx = c.esp + 0x10u;  // 006B02A9 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x006B02B2);  // 006B02AD call 0x0011EB50
    c.eax = R32(0x921F94u);  // 006B02B2 mov eax, [0x00921F94]
    c.eax = R32(c.eax + 0x8A0u);  // 006B02B7 mov eax, [eax+0x8A0]
    Push(c, c.ebx);  // 006B02BD push ebx
    Push(c, 0x4DC7AA96u);  // 006B02BE push 0x4DC7AA96
    c.ecx = c.esp + 0x14u;  // 006B02C3 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 006B02C7 push ecx
    Push(c, c.eax);  // 006B02C8 push eax
    W8(c.esp + 0x4Cu, uint8_t(0x4u));  // 006B02C9 mov byte ptr [esp+0x4C], 0x04
    CallAt(c, R32(0x92220Cu), 0x006B02D4);  // 006B02CE call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 006B02D4 add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 006B02D7 lea ecx, [esp+0x0C]
    W8(c.esp + 0x3Cu, uint8_t((c.ebx & 0xFF)));  // 006B02DB mov byte ptr [esp+0x3C], bl
    CallAt(c, 0x0011D640, 0x006B02E4);  // 006B02DF call 0x0011D640
    c.edx = R32(0x921F94u);  // 006B02E4 mov edx, [0x00921F94]
    c.eax = 0x4DC7AA96u;  // 006B02EA mov eax, 0x4DC7AA96
    Push(c, c.eax);  // 006B02EF push eax
    Push(c, c.ecx);  // 006B02F0 push ecx
    c.ecx = R32(c.edx + 0x8A0u);  // 006B02F1 mov ecx, [edx+0x8A0]
    c.eax = c.esp;  // 006B02F7 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 006B02F9 mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 006B02FD mov [eax], ecx
    CallAt(c, 0x0011E570, 0x006B0304);  // 006B02FF call 0x0011E570
    c.esp = c.esp + 0x8u;  // 006B0304 add esp, 0x08
    Push(c, 0x8169BCu);  // 006B0307 push 0x8169BC
    c.ecx = c.esp + 0x10u;  // 006B030C lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x006B0315);  // 006B0310 call 0x0011EB50
    c.edx = R32(0x921F94u);  // 006B0315 mov edx, [0x00921F94]
    c.eax = R32(c.edx + 0x8BCu);  // 006B031B mov eax, [edx+0x8BC]
    Push(c, c.ebx);  // 006B0321 push ebx
    Push(c, c.ebx);  // 006B0322 push ebx
    Push(c, c.ebx);  // 006B0323 push ebx
    c.ecx = c.esp + 0x18u;  // 006B0324 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 006B0328 push ecx
    Push(c, c.eax);  // 006B0329 push eax
    W8(c.esp + 0x50u, uint8_t(0x5u));  // 006B032A mov byte ptr [esp+0x50], 0x05
    CallAt(c, R32(0x9221DCu), 0x006B0335);  // 006B032F call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 006B0335 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 006B0338 lea ecx, [esp+0x0C]
    W8(c.esp + 0x3Cu, uint8_t((c.ebx & 0xFF)));  // 006B033C mov byte ptr [esp+0x3C], bl
    CallAt(c, 0x0011D640, 0x006B0345);  // 006B0340 call 0x0011D640
    Push(c, 0x3FC00000u);  // 006B0345 push 0x3FC00000
    CallAt(c, 0x0011E4F0, 0x006B034F);  // 006B034A call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 006B034F add esp, 0x04
    Push(c, 0x81601Cu);  // 006B0352 push 0x81601C
    c.ecx = c.esp + 0x10u;  // 006B0357 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x006B0360);  // 006B035B call 0x0011EB50
    c.edx = R32(0x921F94u);  // 006B0360 mov edx, [0x00921F94]
    c.eax = R32(c.edx + 0x8BCu);  // 006B0366 mov eax, [edx+0x8BC]
    Push(c, c.ebx);  // 006B036C push ebx
    Push(c, c.ebx);  // 006B036D push ebx
    Push(c, c.ebx);  // 006B036E push ebx
    c.ecx = c.esp + 0x18u;  // 006B036F lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 006B0373 push ecx
    Push(c, c.eax);  // 006B0374 push eax
    W8(c.esp + 0x50u, uint8_t(0x6u));  // 006B0375 mov byte ptr [esp+0x50], 0x06
    CallAt(c, R32(0x9221DCu), 0x006B0380);  // 006B037A call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 006B0380 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 006B0383 lea ecx, [esp+0x0C]
    W8(c.esp + 0x3Cu, uint8_t((c.ebx & 0xFF)));  // 006B0387 mov byte ptr [esp+0x3C], bl
    CallAt(c, 0x0011D640, 0x006B0390);  // 006B038B call 0x0011D640
    c.edx = R32(0x921FA8u);  // 006B0390 mov edx, [0x00921FA8]
    Push(c, c.edx);  // 006B0396 push edx
    c.eax = c.esp + 0x2Cu;  // 006B0397 lea eax, [esp+0x2C]
    Push(c, c.eax);  // 006B039B push eax
    CallAt(c, R32(0x922B20u), 0x006B03A2);  // 006B039C call [0x00922B20]
    c.ecx = R32(c.eax);  // 006B03A2 mov ecx, [eax]
    W32(c.esp + 0x24u, c.ecx);  // 006B03A4 mov [esp+0x24], ecx
    c.edx = R32(c.eax + 0x4u);  // 006B03A8 mov edx, [eax+0x04]
    Push(c, 0x44200000u);  // 006B03AB push 0x44200000
    c.ecx = c.esp + 0x28u;  // 006B03B0 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 006B03B4 push ecx
    W32(c.esp + 0x30u, c.edx);  // 006B03B5 mov [esp+0x30], edx
    c.eax = R32(c.eax + 0x8u);  // 006B03B9 mov eax, [eax+0x08]
    Push(c, 0x40000000u);  // 006B03BC push 0x40000000
    Push(c, 0x3F800000u);  // 006B03C1 push 0x3F800000
    W32(c.esp + 0x3Cu, c.eax);  // 006B03C6 mov [esp+0x3C], eax
    CallAt(c, R32(0x922444u), 0x006B03D0);  // 006B03CA call [0x00922444]
    Push(c, 0x3F000000u);  // 006B03D0 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x006B03DA);  // 006B03D5 call 0x0011E4F0
    c.edx = R32(0x921FA8u);  // 006B03DA mov edx, [0x00921FA8]
    Push(c, c.edx);  // 006B03E0 push edx
    c.eax = c.esp + 0x48u;  // 006B03E1 lea eax, [esp+0x48]
    Push(c, c.eax);  // 006B03E5 push eax
    CallAt(c, R32(0x922B20u), 0x006B03EC);  // 006B03E6 call [0x00922B20]
    c.ecx = R32(c.eax);  // 006B03EC mov ecx, [eax]
    W32(c.esp + 0x40u, c.ecx);  // 006B03EE mov [esp+0x40], ecx
    c.edx = R32(c.eax + 0x4u);  // 006B03F2 mov edx, [eax+0x04]
    c.ecx = R32(0x921FA8u);  // 006B03F5 mov ecx, [0x00921FA8]
    W32(c.esp + 0x44u, c.edx);  // 006B03FB mov [esp+0x44], edx
    c.eax = R32(c.eax + 0x8u);  // 006B03FF mov eax, [eax+0x08]
    Push(c, c.ecx);  // 006B0402 push ecx
    W32(c.esp + 0x4Cu, c.eax);  // 006B0403 mov [esp+0x4C], eax
    CallAt(c, R32(0x922B90u), 0x006B040D);  // 006B0407 call [0x00922B90]
    c.ecx = R32(0x921FA8u);  // 006B040D mov ecx, [0x00921FA8]
    c.eax = c.eax + 0xAu;  // 006B0413 add eax, 0x0A
    W32(c.esp + 0x34u, c.eax);  // 006B0416 mov [esp+0x34], eax
    { uint32_t ea = (uint32_t)(c.esp + 0x34u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 006B041A fild [esp+0x34]
    c.edx = c.esp + 0x44u;  // 006B041E lea edx, [esp+0x44]
    Push(c, c.edx);  // 006B0422 push edx
    FstpF(c, c.esp + 0x38u);  // 006B0423 fstp [esp+0x38]
    c.eax = R32(c.esp + 0x38u);  // 006B0427 mov eax, [esp+0x38]
    Push(c, c.eax);  // 006B042B push eax
    Push(c, c.ecx);  // 006B042C push ecx
    CallAt(c, R32(0x922558u), 0x006B0433);  // 006B042D call [0x00922558]
    c.esp = c.esp + 0x34u;  // 006B0433 add esp, 0x34
    Push(c, 0x8324B8u);  // 006B0436 push 0x8324B8
    c.ecx = c.esp + 0x10u;  // 006B043B lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x006B0444);  // 006B043F call 0x0011EB50
    c.edx = c.esp + 0xCu;  // 006B0444 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 006B0448 push edx
    W8(c.esp + 0x40u, uint8_t(0x7u));  // 006B0449 mov byte ptr [esp+0x40], 0x07
    CallAt(c, R32(0x922438u), 0x006B0454);  // 006B044E call [0x00922438]
    c.esp = c.esp + 0x4u;  // 006B0454 add esp, 0x04
loc_006B0457:
    c.ecx = c.esp + 0xCu;  // 006B0457 lea ecx, [esp+0x0C]
    W8(c.esp + 0x3Cu, uint8_t((c.ebx & 0xFF)));  // 006B045B mov byte ptr [esp+0x3C], bl
    CallAt(c, 0x0011D640, 0x006B0464);  // 006B045F call 0x0011D640
    c.eax = R32(c.esp + 0x10u);  // 006B0464 mov eax, [esp+0x10]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x3Cu, 0xFFFFFFFFu);  // 006B046A mov dword ptr [esp+0x3C], 0xFFFFFFFF
    if (ua != ub) {  // 006B0472 jz 0x006B047D
        Push(c, c.eax);  // 006B0474 push eax
        CallAt(c, 0x002F5E10, 0x006B047A);  // 006B0475 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006B047A add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x34u);  // 006B047D mov ecx, [esp+0x34]
    c.edi = Pop(c);  // 006B0481 pop edi
    c.esi = Pop(c);  // 006B0482 pop esi
    W32(c.fs_base, c.ecx);  // 006B0483 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006B048A pop ebx
    c.esp = c.esp + 0x34u;  // 006B048B add esp, 0x34
    return Ret(c);  // 006B048E ret
}

// BroLvl_omaha_beach_SkipToBeach (006CDC60): calls the script interface's GScr_Delete, Scr_HashScriptString ("objective_complete_"), the script interface's Scr_QueueNotify, Scr_WaitFrames, the script interface's GScr_GetNode ("targetname", "beach_skip"), the script interface's ScrPathNode_GetOrigin, the script interface's Player_Teleport, the script interface's ScrPathNode_GetOrigin, the script interface's GScr_GetZoneAtPoint, Scr_WaitOnObject, the script interface's GScr_FindZone ("omaha_beach_zone04"), Scr_WaitOnObject, the script interface's GScr_FindZone ("omaha_beach_zone06"), Scr_WaitOnObject, the script interface's GScr_FindZone ("omaha_beach_zone07"), Scr_WaitOnObject, the script interface's ScrPathNode_GetOrigin, BroLvl_omaheach_EntVecThreads, BroScr_GetFriendlyChainNode ("initial"), the script interface's GScr_SetGoalNode, BroLvl_omaheach_SetOceanWavesA, the script interface's Player_Call24EBF0, the script interface's ScrIface_Alloc, the script interface's Scr_BeginThread, the script interface's Scr_InThread, Scr_WaitFrames, the script interface's Scr_QueueNotify (notify hashes 0xFFFFFFFF, 0x6515945E); sets to 1 the byte +0x50 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_omaha_beach_SkipToBeach(X86Context& c) {
    bool zf = false;  // the zero flag of the compares the jumps and moves marked zf read
    Push(c, 0xFFFFFFFFu);  // 006CDC60 push 0xFFFFFFFF
    Push(c, 0x35F16Eu);  // 006CDC62 push 0x35F16E
    c.eax = R32(c.fs_base);  // 006CDC67 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006CDC6D push eax
    W32(c.fs_base, c.esp);  // 006CDC6E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x28u;  // 006CDC75 sub esp, 0x28
    c.eax = R32(0x921F94u);  // 006CDC78 mov eax, [0x00921F94]
    c.eax = R32(c.eax + 0x840u);  // 006CDC7D mov eax, [eax+0x840]
    Push(c, c.ebx);  // 006CDC83 push ebx
    Push(c, c.esi);  // 006CDC84 push esi
    Push(c, c.edi);  // 006CDC85 push edi
    Push(c, c.eax);  // 006CDC86 push eax
    CallAt(c, R32(0x922540u), 0x006CDC8D);  // 006CDC87 call [0x00922540]
    c.ecx = R32(0x921F94u);  // 006CDC8D mov ecx, [0x00921F94]
    c.esp = c.esp + 0x4u;  // 006CDC93 add esp, 0x04
    c.ebx = 0u;  // 006CDC96 xor ebx, ebx
    W32(c.ecx + 0x844u, 0x2u);  // 006CDC98 mov dword ptr [ecx+0x844], 0x02
    Push(c, c.ebx);  // 006CDCA2 push ebx
    c.ecx = c.esp + 0x1Cu;  // 006CDCA3 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011D5D0, 0x006CDCAC);  // 006CDCA7 call 0x0011D5D0
    W32(c.esp + 0x3Cu, c.ebx);  // 006CDCAC mov [esp+0x3C], ebx
    c.esi = 0x1u;  // 006CDCB0 mov esi, 0x01
loc_006CDCB5:
    c.eax = R32(0x921F94u);  // 006CDCB5 mov eax, [0x00921F94]
    if (c.eax != c.ebx) {  // 006CDCBC jz 0x006CDCC3
        c.edi = c.eax + 0x4u;  // 006CDCBE lea edi, [eax+0x04]
        goto loc_006CDCC5;  // 006CDCC1 jmp 0x006CDCC5
    }
    c.edi = 0u;  // 006CDCC3 xor edi, edi
loc_006CDCC5:
    Push(c, c.esi);  // 006CDCC5 push esi
    c.edx = c.esp + 0x14u;  // 006CDCC6 lea edx, [esp+0x14]
    Push(c, 0x8184ACu);  // 006CDCCA push 0x8184AC
    Push(c, c.edx);  // 006CDCCF push edx
    CallAt(c, 0x0011A7D0, 0x006CDCD5);  // 006CDCD0 call 0x0011A7D0
    Push(c, c.eax);  // 006CDCD5 push eax
    c.eax = c.esp + 0x1Cu;  // 006CDCD6 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 006CDCDA push eax
    W8(c.esp + 0x50u, uint8_t(0x1u));  // 006CDCDB mov byte ptr [esp+0x50], 0x01
    CallAt(c, 0x0011D8B0, 0x006CDCE5);  // 006CDCE0 call 0x0011D8B0
    c.eax = R32(c.eax);  // 006CDCE5 mov eax, [eax]
    c.ecx = R32(c.edi);  // 006CDCE7 mov ecx, [edi]
    Push(c, c.eax);  // 006CDCE9 push eax
    Push(c, c.ecx);  // 006CDCEA push ecx
    CallAt(c, R32(0x9221A4u), 0x006CDCF1);  // 006CDCEB call [0x009221A4]
    c.esp = c.esp + 0x1Cu;  // 006CDCF1 add esp, 0x1C
    c.ecx = c.esp + 0x10u;  // 006CDCF4 lea ecx, [esp+0x10]
    W8(c.esp + 0x3Cu, uint8_t((c.ebx & 0xFF)));  // 006CDCF8 mov byte ptr [esp+0x3C], bl
    CallAt(c, 0x0011D640, 0x006CDD01);  // 006CDCFC call 0x0011D640
    Push(c, c.ebx);  // 006CDD01 push ebx
    CallAt(c, 0x0011E540, 0x006CDD07);  // 006CDD02 call 0x0011E540
    c.esp = c.esp + 0x4u;  // 006CDD07 add esp, 0x04
    c.esi = c.esi + 1u;  // 006CDD0A inc esi
    c.eax = 0u;  // 006CDD0B xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(0x2u)) ? 1u : 0u);  // 006CDD10 setl al
    if (c.eax != c.ebx) goto loc_006CDCB5;  // 006CDD15 jnz 0x006CDCB5
    Push(c, 0x82DDA8u);  // 006CDD17 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 006CDD1C lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006CDD25);  // 006CDD20 call 0x0011EB50
    Push(c, 0x8187A8u);  // 006CDD25 push 0x8187A8
    c.ecx = c.esp + 0x10u;  // 006CDD2A lea ecx, [esp+0x10]
    W8(c.esp + 0x40u, uint8_t(0x2u));  // 006CDD2E mov byte ptr [esp+0x40], 0x02
    CallAt(c, 0x0011EB50, 0x006CDD38);  // 006CDD33 call 0x0011EB50
    Push(c, c.ebx);  // 006CDD38 push ebx
    Push(c, c.ebx);  // 006CDD39 push ebx
    c.ecx = c.esp + 0x18u;  // 006CDD3A lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 006CDD3E push ecx
    c.edx = c.esp + 0x18u;  // 006CDD3F lea edx, [esp+0x18]
    Push(c, c.edx);  // 006CDD43 push edx
    W8(c.esp + 0x4Cu, uint8_t(0x3u));  // 006CDD44 mov byte ptr [esp+0x4C], 0x03
    CallAt(c, R32(0x9221CCu), 0x006CDD4F);  // 006CDD49 call [0x009221CC]
    c.esi = c.eax;  // 006CDD4F mov esi, eax
    c.esp = c.esp + 0x10u;  // 006CDD51 add esp, 0x10
    zf = c.esi == 0xFFFFFFFFu;  // 006CDD54 cmp esi, 0xFFFFFFFF
    c.ecx = c.esp + 0xCu;  // 006CDD57 lea ecx, [esp+0x0C]
    if (zf) c.esi = c.ebx;  // 006CDD5B cmovz esi, ebx
    W8(c.esp + 0x3Cu, uint8_t(0x2u));  // 006CDD5E mov byte ptr [esp+0x3C], 0x02
    CallAt(c, 0x0011D640, 0x006CDD68);  // 006CDD63 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 006CDD68 lea ecx, [esp+0x10]
    W8(c.esp + 0x3Cu, uint8_t((c.ebx & 0xFF)));  // 006CDD6C mov byte ptr [esp+0x3C], bl
    CallAt(c, 0x0011D640, 0x006CDD75);  // 006CDD70 call 0x0011D640
    c.eax = c.esp + 0x28u;  // 006CDD75 lea eax, [esp+0x28]
    Push(c, c.esi);  // 006CDD79 push esi
    Push(c, c.eax);  // 006CDD7A push eax
    CallAt(c, R32(0x922AB8u), 0x006CDD81);  // 006CDD7B call [0x00922AB8]
    c.ecx = R32(c.eax);  // 006CDD81 mov ecx, [eax]
    W32(c.esp + 0x24u, c.ecx);  // 006CDD83 mov [esp+0x24], ecx
    c.edx = R32(c.eax + 0x4u);  // 006CDD87 mov edx, [eax+0x04]
    W32(c.esp + 0x28u, c.edx);  // 006CDD8A mov [esp+0x28], edx
    c.edx = R32(0x921FA8u);  // 006CDD8E mov edx, [0x00921FA8]
    c.eax = R32(c.eax + 0x8u);  // 006CDD94 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x24u;  // 006CDD97 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 006CDD9B push ecx
    Push(c, c.edx);  // 006CDD9C push edx
    W32(c.esp + 0x34u, c.eax);  // 006CDD9D mov [esp+0x34], eax
    CallAt(c, R32(0x9227F4u), 0x006CDDA7);  // 006CDDA1 call [0x009227F4]
    c.eax = c.esp + 0x38u;  // 006CDDA7 lea eax, [esp+0x38]
    Push(c, c.esi);  // 006CDDAB push esi
    Push(c, c.eax);  // 006CDDAC push eax
    CallAt(c, R32(0x922AB8u), 0x006CDDB3);  // 006CDDAD call [0x00922AB8]
    c.ecx = R32(c.eax);  // 006CDDB3 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 006CDDB5 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 006CDDB8 mov eax, [eax+0x08]
    Push(c, c.eax);  // 006CDDBB push eax
    Push(c, c.edx);  // 006CDDBC push edx
    Push(c, c.ecx);  // 006CDDBD push ecx
    CallAt(c, R32(0x92249Cu), 0x006CDDC4);  // 006CDDBE call [0x0092249C]
    Push(c, c.eax);  // 006CDDC4 push eax
    CallAt(c, 0x0011E780, 0x006CDDCA);  // 006CDDC5 call 0x0011E780
    c.esp = c.esp + 0x28u;  // 006CDDCA add esp, 0x28
    Push(c, 0x818510u);  // 006CDDCD push 0x818510
    c.ecx = c.esp + 0x14u;  // 006CDDD2 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006CDDDB);  // 006CDDD6 call 0x0011EB50
    c.ecx = c.esp + 0x10u;  // 006CDDDB lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 006CDDDF push ecx
    W8(c.esp + 0x40u, uint8_t(0x4u));  // 006CDDE0 mov byte ptr [esp+0x40], 0x04
    CallAt(c, R32(0x922494u), 0x006CDDEB);  // 006CDDE5 call [0x00922494]
    c.esp = c.esp + 0x4u;  // 006CDDEB add esp, 0x04
    c.ecx = c.esp + 0x10u;  // 006CDDEE lea ecx, [esp+0x10]
    c.edi = c.eax;  // 006CDDF2 mov edi, eax
    W8(c.esp + 0x3Cu, uint8_t((c.ebx & 0xFF)));  // 006CDDF4 mov byte ptr [esp+0x3C], bl
    CallAt(c, 0x0011D640, 0x006CDDFD);  // 006CDDF8 call 0x0011D640
    Push(c, c.edi);  // 006CDDFD push edi
    CallAt(c, 0x0011E780, 0x006CDE03);  // 006CDDFE call 0x0011E780
    c.esp = c.esp + 0x4u;  // 006CDE03 add esp, 0x04
    Push(c, 0x816AECu);  // 006CDE06 push 0x816AEC
    c.ecx = c.esp + 0x14u;  // 006CDE0B lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006CDE14);  // 006CDE0F call 0x0011EB50
    c.edx = c.esp + 0x10u;  // 006CDE14 lea edx, [esp+0x10]
    Push(c, c.edx);  // 006CDE18 push edx
    W8(c.esp + 0x40u, uint8_t(0x5u));  // 006CDE19 mov byte ptr [esp+0x40], 0x05
    CallAt(c, R32(0x922494u), 0x006CDE24);  // 006CDE1E call [0x00922494]
    c.esp = c.esp + 0x4u;  // 006CDE24 add esp, 0x04
    c.ecx = c.esp + 0x10u;  // 006CDE27 lea ecx, [esp+0x10]
    c.edi = c.eax;  // 006CDE2B mov edi, eax
    W8(c.esp + 0x3Cu, uint8_t((c.ebx & 0xFF)));  // 006CDE2D mov byte ptr [esp+0x3C], bl
    CallAt(c, 0x0011D640, 0x006CDE36);  // 006CDE31 call 0x0011D640
    Push(c, c.edi);  // 006CDE36 push edi
    CallAt(c, 0x0011E780, 0x006CDE3C);  // 006CDE37 call 0x0011E780
    c.esp = c.esp + 0x4u;  // 006CDE3C add esp, 0x04
    Push(c, 0x819890u);  // 006CDE3F push 0x819890
    c.ecx = c.esp + 0x14u;  // 006CDE44 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006CDE4D);  // 006CDE48 call 0x0011EB50
    c.eax = c.esp + 0x10u;  // 006CDE4D lea eax, [esp+0x10]
    Push(c, c.eax);  // 006CDE51 push eax
    W8(c.esp + 0x40u, uint8_t(0x6u));  // 006CDE52 mov byte ptr [esp+0x40], 0x06
    CallAt(c, R32(0x922494u), 0x006CDE5D);  // 006CDE57 call [0x00922494]
    c.esp = c.esp + 0x4u;  // 006CDE5D add esp, 0x04
    c.ecx = c.esp + 0x10u;  // 006CDE60 lea ecx, [esp+0x10]
    c.edi = c.eax;  // 006CDE64 mov edi, eax
    W8(c.esp + 0x3Cu, uint8_t((c.ebx & 0xFF)));  // 006CDE66 mov byte ptr [esp+0x3C], bl
    CallAt(c, 0x0011D640, 0x006CDE6F);  // 006CDE6A call 0x0011D640
    Push(c, c.edi);  // 006CDE6F push edi
    CallAt(c, 0x0011E780, 0x006CDE75);  // 006CDE70 call 0x0011E780
    c.ecx = c.esp + 0x2Cu;  // 006CDE75 lea ecx, [esp+0x2C]
    Push(c, c.esi);  // 006CDE79 push esi
    Push(c, c.ecx);  // 006CDE7A push ecx
    CallAt(c, R32(0x922AB8u), 0x006CDE81);  // 006CDE7B call [0x00922AB8]
    c.ecx = R32(c.eax);  // 006CDE81 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 006CDE83 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 006CDE86 mov eax, [eax+0x08]
    c.xmm[0] = X86Xmm{};  // 006CDE89 xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x83F01Cu));  // 006CDE8C movss xmm1, dword ptr [0x0083F01C]
    c.esp = c.esp + 0x8u;  // 006CDE94 add esp, 0x08
    c.esi = c.esp;  // 006CDE97 mov esi, esp
    W8(c.esi, uint8_t((c.ebx & 0xFF)));  // 006CDE99 mov byte ptr [esi], bl
    W32(c.esp + 0x14u, c.esp);  // 006CDE9B mov [esp+0x14], esp
    c.esp = c.esp - 0xCu;  // 006CDE9F sub esp, 0x0C
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 006CDEA2 movss [esp+0x2C], xmm0
    c.edi = R32(c.esp + 0x2Cu);  // 006CDEA8 mov edi, [esp+0x2C]
    c.esi = c.esp;  // 006CDEAC mov esi, esp
    W32(c.esi, c.edi);  // 006CDEAE mov [esi], edi
    W32(c.esp + 0x30u, c.xmm[1].u[0]);  // 006CDEB0 movss [esp+0x30], xmm1
    c.edi = R32(c.esp + 0x30u);  // 006CDEB6 mov edi, [esp+0x30]
    W32(c.esi + 0x4u, c.edi);  // 006CDEBA mov [esi+0x04], edi
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 006CDEBD movss [esp+0x34], xmm0
    c.edi = R32(c.esp + 0x34u);  // 006CDEC3 mov edi, [esp+0x34]
    W32(c.esi + 0x8u, c.edi);  // 006CDEC7 mov [esi+0x08], edi
    c.esp = c.esp - 0xCu;  // 006CDECA sub esp, 0x0C
    c.esi = c.esp;  // 006CDECD mov esi, esp
    W32(c.esi, c.ecx);  // 006CDECF mov [esi], ecx
    W32(c.esi + 0x4u, c.edx);  // 006CDED1 mov [esi+0x04], edx
    W32(c.esi + 0x8u, c.eax);  // 006CDED4 mov [esi+0x08], eax
    CallAt(c, 0x006B0C20, 0x006CDEDC);  // 006CDED7 call 0x006B0C20
    c.esp = c.esp + 0x18u;  // 006CDEDC add esp, 0x18
    c.ecx = c.esp;  // 006CDEDF mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 006CDEE1 mov [esp+0x14], esp
    Push(c, 0x819860u);  // 006CDEE5 push 0x819860
    CallAt(c, 0x0011EB50, 0x006CDEEF);  // 006CDEEA call 0x0011EB50
    c.edx = c.esp + 0x18u;  // 006CDEEF lea edx, [esp+0x18]
    Push(c, c.edx);  // 006CDEF3 push edx
    CallAt(c, 0x001AA3B0, 0x006CDEF9);  // 006CDEF4 call 0x001AA3B0
    c.eax = R32(0x921F94u);  // 006CDEF9 mov eax, [0x00921F94]
    c.eax = R32(c.eax + 0x7F8u);  // 006CDEFE mov eax, [eax+0x7F8]
    c.ecx = c.esp + 0x1Cu;  // 006CDF04 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 006CDF08 push ecx
    Push(c, c.eax);  // 006CDF09 push eax
    CallAt(c, R32(0x922618u), 0x006CDF10);  // 006CDF0A call [0x00922618]
    CallAt(c, 0x006971B0, 0x006CDF15);  // 006CDF10 call 0x006971B0
    LoadSS(c, 0, R32(0x83F198u));  // 006CDF15 movss xmm0, dword ptr [0x0083F198]
    c.eax = R32(0x921FA8u);  // 006CDF1D mov eax, [0x00921FA8]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 006CDF22 movss [esp+0x2C], xmm0
    LoadSS(c, 0, R32(0x83EF38u));  // 006CDF28 movss xmm0, dword ptr [0x0083EF38]
    c.edx = c.esp + 0x2Cu;  // 006CDF30 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 006CDF34 push edx
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 006CDF35 movss [esp+0x34], xmm0
    c.xmm[0] = X86Xmm{};  // 006CDF3B xorps xmm0, xmm0
    Push(c, c.eax);  // 006CDF3E push eax
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 006CDF3F movss [esp+0x3C], xmm0
    CallAt(c, R32(0x9227FCu), 0x006CDF4B);  // 006CDF45 call [0x009227FC]
    c.eax = R32(0x921F94u);  // 006CDF4B mov eax, [0x00921F94]
    c.esp = c.esp + 0x18u;  // 006CDF50 add esp, 0x18
    if (c.eax != c.ebx) {  // 006CDF55 jz 0x006CDF5C
        c.eax = c.eax + 0x4u;  // 006CDF57 add eax, 0x04
        goto loc_006CDF5E;  // 006CDF5A jmp 0x006CDF5E
    }
    c.eax = 0u;  // 006CDF5C xor eax, eax
loc_006CDF5E:
    c.esi = R32(c.eax);  // 006CDF5E mov esi, [eax]
    Push(c, 0xCu);  // 006CDF60 push 0x0C
    CallAt(c, R32(0x922928u), 0x006CDF68);  // 006CDF62 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006CDF68 add esp, 0x04
    if (c.eax != c.ebx) {  // 006CDF6D jz 0x006CDF81
        W32(c.eax, 0x7F5BA0u);  // 006CDF6F mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6CC650u);  // 006CDF75 mov dword ptr [eax+0x04], 0x6CC650
        W32(c.eax + 0x8u, c.esi);  // 006CDF7C mov [eax+0x08], esi
        goto loc_006CDF83;  // 006CDF7F jmp 0x006CDF83
    }
    c.eax = 0u;  // 006CDF81 xor eax, eax
loc_006CDF83:
    Push(c, c.ebx);  // 006CDF83 push ebx
    Push(c, c.eax);  // 006CDF84 push eax
    Push(c, c.esi);  // 006CDF85 push esi
    Push(c, c.ebx);  // 006CDF86 push ebx
    Push(c, c.ebx);  // 006CDF87 push ebx
    Push(c, c.ebx);  // 006CDF88 push ebx
    CallAt(c, R32(0x922168u), 0x006CDF8F);  // 006CDF89 call [0x00922168]
    c.esp = c.esp + 0x18u;  // 006CDF8F add esp, 0x18
    CallAt(c, R32(0x92218Cu), 0x006CDF98);  // 006CDF92 call [0x0092218C]
    if ((c.eax & 0xFF) != 0) {  // 006CDF9A jz 0x006CDFA5
        Push(c, c.ebx);  // 006CDF9C push ebx
        CallAt(c, 0x0011E540, 0x006CDFA2);  // 006CDF9D call 0x0011E540
        c.esp = c.esp + 0x4u;  // 006CDFA2 add esp, 0x04
    }
    c.eax = R32(0x921F94u);  // 006CDFA5 mov eax, [0x00921F94]
    if (c.eax != c.ebx) {  // 006CDFAC jz 0x006CDFB1
        c.ebx = c.eax + 0x4u;  // 006CDFAE lea ebx, [eax+0x04]
    }
    c.ebx = R32(c.ebx);  // 006CDFB1 mov ebx, [ebx]
    Push(c, 0x6515945Eu);  // 006CDFB3 push 0x6515945E
    Push(c, c.ebx);  // 006CDFB8 push ebx
    CallAt(c, R32(0x9221A4u), 0x006CDFBF);  // 006CDFB9 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 006CDFBF add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 006CDFC2 lea ecx, [esp+0x18]
    W32(c.esp + 0x3Cu, 0xFFFFFFFFu);  // 006CDFC6 mov dword ptr [esp+0x3C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006CDFD3);  // 006CDFCE call 0x0011D640
    c.ecx = R32(c.esp + 0x34u);  // 006CDFD3 mov ecx, [esp+0x34]
    c.edi = Pop(c);  // 006CDFD7 pop edi
    c.esi = Pop(c);  // 006CDFD8 pop esi
    W32(c.fs_base, c.ecx);  // 006CDFD9 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006CDFE0 pop ebx
    c.esp = c.esp + 0x34u;  // 006CDFE1 add esp, 0x34
    return Ret(c);  // 006CDFE4 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(006AA6C0) { decomp::BroLvl_omaha_beach_Second88Explosion(ctx); }
DECOMP_FUNC(006B0070) { decomp::BroLvl_omaha_beach_CheckBunkers(ctx); }
DECOMP_FUNC(006CDC60) { decomp::BroLvl_omaha_beach_SkipToBeach(ctx); }
