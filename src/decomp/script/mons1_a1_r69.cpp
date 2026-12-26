// script / MONS1 mission section, agent 1 round 69: mons1 level script functions (one per code shape; the functions of
// the same shape elsewhere are generated from these), drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes, SEH frames
// and return addresses as the game.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;
inline double& ST(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }

// BroLvl_mons1_Event6MillWave3Tank (006F05E0): the texts event6_mill_wave3, mill_tank1; calls ScriptString_FromText, ScriptString_Release, Scr_GetArgStrings, DynArray_Resize, ScrVec_Call22B20, BroLvl_prologue_DynArray_At_Resize, Scr_StartThread_ent_vec_f_f_PROLOGUE, Scr_StartThread_ent_b_u_ORAN, Scr_StartThread_ent_ent_f_PROLOGUE, Scr_Free; the script interface's 0x9221C4, 0x922214, 0x922220, 0x922210, 0x922B20, 0x92226C; a loop; an SEH frame
void BroLvl_mons1_Event6MillWave3Tank(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    double da = 0, db = 0;
    Push(c, 0xFFFFFFFFu);  // 006F05E0 push 0xFFFFFFFF
    Push(c, 0x361407u);  // 006F05E2 push 0x361407
    c.eax = R32(c.fs_base);  // 006F05E7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006F05ED push eax
    W32(c.fs_base, c.esp);  // 006F05EE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x68u;  // 006F05F5 sub esp, 0x68
    Push(c, c.ebx);  // 006F05F8 push ebx
    Push(c, c.ebp);  // 006F05F9 push ebp
    c.ebx = 0u;  // 006F05FA xor ebx, ebx
    Push(c, c.esi);  // 006F05FC push esi
    Push(c, c.edi);  // 006F05FD push edi
    W32(c.esp + 0x3Cu, c.ebx);  // 006F05FE mov [esp+0x3C], ebx
    W32(c.esp + 0x40u, c.ebx);  // 006F0602 mov [esp+0x40], ebx
    W32(c.esp + 0x44u, c.ebx);  // 006F0606 mov [esp+0x44], ebx
    Push(c, 0x81B24Cu);  // 006F060A push 0x81B24C
    c.ecx = c.esp + 0x18u;  // 006F060F lea ecx, [esp+0x18]
    W32(c.esp + 0x84u, c.ebx);  // 006F0613 mov [esp+0x84], ebx
    CallAt(c, 0x0011EB50, 0x006F061F);  // 006F061A call 0x0011EB50
    Push(c, 0x81A744u);  // 006F061F push 0x81A744
    c.ecx = c.esp + 0x1Cu;  // 006F0624 lea ecx, [esp+0x1C]
    W8(c.esp + 0x84u, uint8_t(0x1u));  // 006F0628 mov byte ptr [esp+0x84], 0x01
    c.ebp = 0u;  // 006F0630 xor ebp, ebp
    CallAt(c, 0x0011EB50, 0x006F0637);  // 006F0632 call 0x0011EB50
    Push(c, c.ebx);  // 006F0637 push ebx
    Push(c, c.ebx);  // 006F0638 push ebx
    Push(c, c.ebx);  // 006F0639 push ebx
    c.eax = c.esp + 0x24u;  // 006F063A lea eax, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 006F063E push 0xD786B4C
    Push(c, c.eax);  // 006F0643 push eax
    W8(c.esp + 0x94u, uint8_t(0x2u));  // 006F0644 mov byte ptr [esp+0x94], 0x02
    CallAt(c, R32(0x9221C4u), 0x006F0652);  // 006F064C call [0x009221C4]
    c.edi = c.eax;  // 006F0652 mov edi, eax
    c.esp = c.esp + 0x14u;  // 006F0654 add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 006F0657 lea ecx, [esp+0x18]
    W32(c.esp + 0x1Cu, c.edi);  // 006F065B mov [esp+0x1C], edi
    W8(c.esp + 0x80u, uint8_t(0x1u));  // 006F065F mov byte ptr [esp+0x80], 0x01
    CallAt(c, 0x0011D640, 0x006F066C);  // 006F0667 call 0x0011D640
    Push(c, c.edi);  // 006F066C push edi
    CallAt(c, R32(0x922214u), 0x006F0673);  // 006F066D call [0x00922214]
    c.esp = c.esp + 0x4u;  // 006F0673 add esp, 0x04
    if (c.eax == 0) goto loc_006F0960;  // 006F0678 jz 0x006F0960
    Push(c, c.ebx);  // 006F067E push ebx
    c.ecx = c.esp + 0x40u;  // 006F067F lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 006F0683 push ecx
    c.eax = 0x2D36ED4Eu;  // 006F0684 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 006F0689 push eax
    c.edx = c.esp + 0x20u;  // 006F068A lea edx, [esp+0x20]
    Push(c, c.edx);  // 006F068E push edx
    CallAt(c, 0x0011F5D0, 0x006F0694);  // 006F068F call 0x0011F5D0
    c.ecx = R32(c.esp + 0x54u);  // 006F0694 mov ecx, [esp+0x54]
    c.eax = 0u;  // 006F0698 xor eax, eax
    c.esp = c.esp + 0x10u;  // 006F069A add esp, 0x10
    c.esi = 0u;  // 006F069D xor esi, esi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 006F06A1 setnle al
    if (c.eax == c.ebx) goto loc_006F0960;  // 006F06A6 jz 0x006F0960
    goto loc_006F06B2;  // 006F06AC jmp 0x006F06B2
loc_006F06AE:
    c.edi = R32(c.esp + 0x1Cu);  // 006F06AE mov edi, [esp+0x1C]
loc_006F06B2:
    if (c.esi < c.ecx) {  // 006F06B4 jnb 0x006F06BF
        c.eax = R32(c.esp + 0x3Cu);  // 006F06B6 mov eax, [esp+0x3C]
        c.eax = c.eax + c.esi * 4;  // 006F06BA lea eax, [eax+esi*4]
        goto loc_006F06D7;  // 006F06BD jmp 0x006F06D7
    }
    c.eax = c.esi + 0x1u;  // 006F06BF lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 006F06C2 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 006F06C5 push ecx
    Push(c, c.eax);  // 006F06C6 push eax
    c.ecx = c.esp + 0x44u;  // 006F06C7 lea ecx, [esp+0x44]
    CallAt(c, 0x00015A90, 0x006F06D0);  // 006F06CB call 0x00015A90
    c.edx = R32(c.esp + 0x3Cu);  // 006F06D0 mov edx, [esp+0x3C]
    c.eax = c.edx + c.esi * 4;  // 006F06D4 lea eax, [edx+esi*4]
loc_006F06D7:
    c.eax = R32(c.eax);  // 006F06D7 mov eax, [eax]
    Push(c, c.eax);  // 006F06D9 push eax
    CallAt(c, R32(0x922214u), 0x006F06E0);  // 006F06DA call [0x00922214]
    c.esp = c.esp + 0x4u;  // 006F06E0 add esp, 0x04
    if (c.eax == 0) goto loc_006F094C;  // 006F06E5 jz 0x006F094C
    if (c.esi < R32(c.esp + 0x44u)) {  // 006F06EF jnb 0x006F06FA
        c.ecx = R32(c.esp + 0x3Cu);  // 006F06F1 mov ecx, [esp+0x3C]
        c.eax = c.ecx + c.esi * 4;  // 006F06F5 lea eax, [ecx+esi*4]
        goto loc_006F0712;  // 006F06F8 jmp 0x006F0712
    }
    c.eax = c.esi + 0x1u;  // 006F06FA lea eax, [esi+0x01]
    c.edx = c.eax + 0x3u;  // 006F06FD lea edx, [eax+0x03]
    Push(c, c.edx);  // 006F0700 push edx
    Push(c, c.eax);  // 006F0701 push eax
    c.ecx = c.esp + 0x44u;  // 006F0702 lea ecx, [esp+0x44]
    CallAt(c, 0x00015A90, 0x006F070B);  // 006F0706 call 0x00015A90
    c.eax = R32(c.esp + 0x3Cu);  // 006F070B mov eax, [esp+0x3C]
    c.eax = c.eax + c.esi * 4;  // 006F070F lea eax, [eax+esi*4]
loc_006F0712:
    c.eax = R32(c.eax);  // 006F0712 mov eax, [eax]
    Push(c, c.eax);  // 006F0714 push eax
    CallAt(c, R32(0x922220u), 0x006F071B);  // 006F0715 call [0x00922220]
    c.esp = c.esp + 0x4u;  // 006F071B add esp, 0x04
    if (c.eax == 0) goto loc_006F094C;  // 006F0720 jz 0x006F094C
    if (c.esi < R32(c.esp + 0x44u)) {  // 006F072A jnb 0x006F0735
        c.ecx = R32(c.esp + 0x3Cu);  // 006F072C mov ecx, [esp+0x3C]
        c.eax = c.ecx + c.esi * 4;  // 006F0730 lea eax, [ecx+esi*4]
        goto loc_006F074D;  // 006F0733 jmp 0x006F074D
    }
    c.eax = c.esi + 0x1u;  // 006F0735 lea eax, [esi+0x01]
    c.edx = c.eax + 0x3u;  // 006F0738 lea edx, [eax+0x03]
    Push(c, c.edx);  // 006F073B push edx
    Push(c, c.eax);  // 006F073C push eax
    c.ecx = c.esp + 0x44u;  // 006F073D lea ecx, [esp+0x44]
    CallAt(c, 0x00015A90, 0x006F0746);  // 006F0741 call 0x00015A90
    c.eax = R32(c.esp + 0x3Cu);  // 006F0746 mov eax, [esp+0x3C]
    c.eax = c.eax + c.esi * 4;  // 006F074A lea eax, [eax+esi*4]
loc_006F074D:
    c.eax = R32(c.eax);  // 006F074D mov eax, [eax]
    Push(c, c.eax);  // 006F074F push eax
    CallAt(c, R32(0x922210u), 0x006F0756);  // 006F0750 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 006F0756 add esp, 0x04
    if (c.eax == 0) goto loc_006F094C;  // 006F075B jz 0x006F094C
    c.ecx = c.esp + 0x54u;  // 006F0761 lea ecx, [esp+0x54]
    Push(c, c.edi);  // 006F0765 push edi
    Push(c, c.ecx);  // 006F0766 push ecx
    CallAt(c, R32(0x922B20u), 0x006F076D);  // 006F0767 call [0x00922B20]
    c.edx = R32(c.eax);  // 006F076D mov edx, [eax]
    W32(c.esp + 0x50u, c.edx);  // 006F076F mov [esp+0x50], edx
    c.ecx = R32(c.eax + 0x4u);  // 006F0773 mov ecx, [eax+0x04]
    W32(c.esp + 0x54u, c.ecx);  // 006F0776 mov [esp+0x54], ecx
    c.edx = R32(c.eax + 0x8u);  // 006F077A mov edx, [eax+0x08]
    c.eax = R32(c.esp + 0x4Cu);  // 006F077D mov eax, [esp+0x4C]
    c.esp = c.esp + 0x8u;  // 006F0781 add esp, 0x08
    ua = c.esi; ub = c.eax;
    W32(c.esp + 0x50u, c.edx);  // 006F0786 mov [esp+0x50], edx
    if (ua < ub) {  // 006F078A jnb 0x006F0795
        c.eax = R32(c.esp + 0x3Cu);  // 006F078C mov eax, [esp+0x3C]
        c.ecx = c.eax + c.esi * 4;  // 006F0790 lea ecx, [eax+esi*4]
        goto loc_006F07AD;  // 006F0793 jmp 0x006F07AD
    }
    c.eax = c.esi + 0x1u;  // 006F0795 lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 006F0798 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 006F079B push ecx
    Push(c, c.eax);  // 006F079C push eax
    c.ecx = c.esp + 0x44u;  // 006F079D lea ecx, [esp+0x44]
    CallAt(c, 0x00015A90, 0x006F07A6);  // 006F07A1 call 0x00015A90
    c.edx = R32(c.esp + 0x3Cu);  // 006F07A6 mov edx, [esp+0x3C]
    c.ecx = c.edx + c.esi * 4;  // 006F07AA lea ecx, [edx+esi*4]
loc_006F07AD:
    c.eax = c.esp + 0x60u;  // 006F07AD lea eax, [esp+0x60]
    Push(c, c.eax);  // 006F07B1 push eax
    CallAt(c, 0x00119DA0, 0x006F07B7);  // 006F07B2 call 0x00119DA0
    c.ecx = c.esp + 0x48u;  // 006F07B7 lea ecx, [esp+0x48]
    Push(c, c.ecx);  // 006F07BB push ecx
    Push(c, c.eax);  // 006F07BC push eax
    CallAt(c, R32(0x92226Cu), 0x006F07C3);  // 006F07BD call [0x0092226C]
    x87_push(c, double(F(0x81B248u)));  // 006F07C3 fld [0x0081B248]
    c.esp = c.esp + 0x8u;  // 006F07C9 add esp, 0x08
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 006F07CC fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 006F07CE fstp st0
    if (!(da >= db)) goto loc_006F08C4;  // 006F07D0 jb 0x006F08C4
    if (int32_t(c.ebp) > int32_t(0x5u)) goto loc_006F0862;  // 006F07D9 jnle 0x006F0862
    LoadSS(c, 0, R32(0x83EC84u));  // 006F07DF movss xmm0, dword ptr [0x0083EC84]
    c.edx = c.esp + 0x18u;  // 006F07E7 lea edx, [esp+0x18]
    Push(c, c.edx);  // 006F07EB push edx
    c.eax = c.esp + 0x24u;  // 006F07EC lea eax, [esp+0x24]
    Push(c, c.eax);  // 006F07F0 push eax
    c.ecx = c.esp + 0x74u;  // 006F07F1 lea ecx, [esp+0x74]
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 006F07F5 movss [esp+0x20], xmm0
    LoadSS(c, 0, R32(0x83EB5Cu));  // 006F07FB movss xmm0, dword ptr [0x0083EB5C]
    Push(c, c.ecx);  // 006F0803 push ecx
    c.ecx = c.esp + 0x28u;  // 006F0804 lea ecx, [esp+0x28]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 006F0808 movss [esp+0x2C], xmm0
    CallAt(c, 0x00119DA0, 0x006F0813);  // 006F080E call 0x00119DA0
    Push(c, c.eax);  // 006F0813 push eax
    Push(c, c.esi);  // 006F0814 push esi
    c.ecx = c.esp + 0x4Cu;  // 006F0815 lea ecx, [esp+0x4C]
    CallAt(c, 0x0045CB70, 0x006F081E);  // 006F0819 call 0x0045CB70
    c.edx = R32(c.eax);  // 006F081E mov edx, [eax]
    Push(c, c.ecx);  // 006F0820 push ecx
    c.ecx = c.esp;  // 006F0821 mov ecx, esp
    W32(c.esp + 0x48u, c.esp);  // 006F0823 mov [esp+0x48], esp
    Push(c, 0x6E58B0u);  // 006F0827 push 0x6E58B0
    Push(c, c.ebx);  // 006F082C push ebx
    Push(c, c.ebx);  // 006F082D push ebx
    Push(c, c.ebx);  // 006F082E push ebx
    Push(c, c.ebx);  // 006F082F push ebx
    W32(c.ecx, c.edx);  // 006F0830 mov [ecx], edx
    CallAt(c, 0x0045B440, 0x006F0837);  // 006F0832 call 0x0045B440
    c.eax = R32(0x921FDCu);  // 006F0837 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x24u;  // 006F083C add esp, 0x24
    c.ebp = c.ebp + 1u;  // 006F083F inc ebp
    if (c.eax != c.ebx) {  // 006F0842 jz 0x006F0849
        c.edi = c.eax + 0x4u;  // 006F0844 lea edi, [eax+0x04]
        goto loc_006F084B;  // 006F0847 jmp 0x006F084B
    }
    c.edi = 0u;  // 006F0849 xor edi, edi
loc_006F084B:
    LoadSS(c, 0, R32(0x83EAF8u));  // 006F084B movss xmm0, dword ptr [0x0083EAF8]
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 006F0853 movss [esp+0x24], xmm0
    c.eax = c.esp + 0x24u;  // 006F0859 lea eax, [esp+0x24]
    goto loc_006F0924;  // 006F085D jmp 0x006F0924
loc_006F0862:
    c.xmm[0] = X86Xmm{};  // 006F0862 xorps xmm0, xmm0
    c.edx = c.esp + 0x28u;  // 006F0865 lea edx, [esp+0x28]
    Push(c, c.edx);  // 006F0869 push edx
    c.eax = c.esp + 0x17u;  // 006F086A lea eax, [esp+0x17]
    Push(c, c.eax);  // 006F086E push eax
    Push(c, c.esi);  // 006F086F push esi
    c.ecx = c.esp + 0x48u;  // 006F0870 lea ecx, [esp+0x48]
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 006F0874 movss [esp+0x34], xmm0
    W8(c.esp + 0x1Fu, uint8_t(0x1u));  // 006F087A mov byte ptr [esp+0x1F], 0x01
    CallAt(c, 0x0045CB70, 0x006F0884);  // 006F087F call 0x0045CB70
    c.edx = R32(c.eax);  // 006F0884 mov edx, [eax]
    Push(c, c.ecx);  // 006F0886 push ecx
    c.ecx = c.esp;  // 006F0887 mov ecx, esp
    W32(c.esp + 0x44u, c.esp);  // 006F0889 mov [esp+0x44], esp
    Push(c, 0x6ED1D0u);  // 006F088D push 0x6ED1D0
    Push(c, c.ebx);  // 006F0892 push ebx
    Push(c, c.ebx);  // 006F0893 push ebx
    Push(c, c.ebx);  // 006F0894 push ebx
    Push(c, c.ebx);  // 006F0895 push ebx
    W32(c.ecx, c.edx);  // 006F0896 mov [ecx], edx
    CallAt(c, 0x004B0B70, 0x006F089D);  // 006F0898 call 0x004B0B70
    c.eax = R32(0x921FDCu);  // 006F089D mov eax, [0x00921FDC]
    c.esp = c.esp + 0x20u;  // 006F08A2 add esp, 0x20
    if (c.eax != c.ebx) {  // 006F08A7 jz 0x006F08AE
        c.edi = c.eax + 0x4u;  // 006F08A9 lea edi, [eax+0x04]
        goto loc_006F08B0;  // 006F08AC jmp 0x006F08B0
    }
    c.edi = 0u;  // 006F08AE xor edi, edi
loc_006F08B0:
    LoadSS(c, 0, R32(0x83EAF8u));  // 006F08B0 movss xmm0, dword ptr [0x0083EAF8]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 006F08B8 movss [esp+0x2C], xmm0
    c.eax = c.esp + 0x2Cu;  // 006F08BE lea eax, [esp+0x2C]
    goto loc_006F0924;  // 006F08C2 jmp 0x006F0924
loc_006F08C4:
    c.xmm[0] = X86Xmm{};  // 006F08C4 xorps xmm0, xmm0
    c.edx = c.esp + 0x30u;  // 006F08C7 lea edx, [esp+0x30]
    Push(c, c.edx);  // 006F08CB push edx
    c.eax = c.esp + 0x17u;  // 006F08CC lea eax, [esp+0x17]
    Push(c, c.eax);  // 006F08D0 push eax
    Push(c, c.esi);  // 006F08D1 push esi
    c.ecx = c.esp + 0x48u;  // 006F08D2 lea ecx, [esp+0x48]
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 006F08D6 movss [esp+0x3C], xmm0
    W8(c.esp + 0x1Fu, uint8_t(0x1u));  // 006F08DC mov byte ptr [esp+0x1F], 0x01
    CallAt(c, 0x0045CB70, 0x006F08E6);  // 006F08E1 call 0x0045CB70
    c.edx = R32(c.eax);  // 006F08E6 mov edx, [eax]
    Push(c, c.ecx);  // 006F08E8 push ecx
    c.ecx = c.esp;  // 006F08E9 mov ecx, esp
    W32(c.esp + 0x44u, c.esp);  // 006F08EB mov [esp+0x44], esp
    Push(c, 0x6ED1D0u);  // 006F08EF push 0x6ED1D0
    Push(c, c.ebx);  // 006F08F4 push ebx
    Push(c, c.ebx);  // 006F08F5 push ebx
    Push(c, c.ebx);  // 006F08F6 push ebx
    Push(c, c.ebx);  // 006F08F7 push ebx
    W32(c.ecx, c.edx);  // 006F08F8 mov [ecx], edx
    CallAt(c, 0x004B0B70, 0x006F08FF);  // 006F08FA call 0x004B0B70
    c.eax = R32(0x921FDCu);  // 006F08FF mov eax, [0x00921FDC]
    c.esp = c.esp + 0x20u;  // 006F0904 add esp, 0x20
    if (c.eax != c.ebx) {  // 006F0909 jz 0x006F0910
        c.edi = c.eax + 0x4u;  // 006F090B lea edi, [eax+0x04]
        goto loc_006F0912;  // 006F090E jmp 0x006F0912
    }
    c.edi = 0u;  // 006F0910 xor edi, edi
loc_006F0912:
    LoadSS(c, 0, R32(0x83EAF8u));  // 006F0912 movss xmm0, dword ptr [0x0083EAF8]
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 006F091A movss [esp+0x34], xmm0
    c.eax = c.esp + 0x34u;  // 006F0920 lea eax, [esp+0x34]
loc_006F0924:
    Push(c, c.eax);  // 006F0924 push eax
    c.ecx = c.esp + 0x40u;  // 006F0925 lea ecx, [esp+0x40]
    Push(c, c.esi);  // 006F0929 push esi
    CallAt(c, 0x0045CB70, 0x006F092F);  // 006F092A call 0x0045CB70
    Push(c, c.eax);  // 006F092F push eax
    Push(c, c.ecx);  // 006F0930 push ecx
    c.ecx = R32(c.edi);  // 006F0931 mov ecx, [edi]
    c.eax = c.esp;  // 006F0933 mov eax, esp
    W32(c.esp + 0x44u, c.esp);  // 006F0935 mov [esp+0x44], esp
    Push(c, 0x6DE180u);  // 006F0939 push 0x6DE180
    Push(c, c.ebx);  // 006F093E push ebx
    Push(c, c.ebx);  // 006F093F push ebx
    Push(c, c.ebx);  // 006F0940 push ebx
    Push(c, c.ebx);  // 006F0941 push ebx
    W32(c.eax, c.ecx);  // 006F0942 mov [eax], ecx
    CallAt(c, 0x0045B530, 0x006F0949);  // 006F0944 call 0x0045B530
    c.esp = c.esp + 0x20u;  // 006F0949 add esp, 0x20
loc_006F094C:
    c.ecx = R32(c.esp + 0x44u);  // 006F094C mov ecx, [esp+0x44]
    c.esi = c.esi + 1u;  // 006F0950 inc esi
    c.eax = 0u;  // 006F0951 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 006F0955 setl al
    if (c.eax != c.ebx) goto loc_006F06AE;  // 006F095A jnz 0x006F06AE
loc_006F0960:
    c.ecx = c.esp + 0x14u;  // 006F0960 lea ecx, [esp+0x14]
    W8(c.esp + 0x80u, uint8_t((c.ebx & 0xFF)));  // 006F0964 mov byte ptr [esp+0x80], bl
    CallAt(c, 0x0011D640, 0x006F0970);  // 006F096B call 0x0011D640
    c.eax = R32(c.esp + 0x3Cu);  // 006F0970 mov eax, [esp+0x3C]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x80u, 0xFFFFFFFFu);  // 006F0976 mov dword ptr [esp+0x80], 0xFFFFFFFF
    if (ua != ub) {  // 006F0981 jz 0x006F098C
        Push(c, c.eax);  // 006F0983 push eax
        CallAt(c, 0x002F5E10, 0x006F0989);  // 006F0984 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006F0989 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x78u);  // 006F098C mov ecx, [esp+0x78]
    c.edi = Pop(c);  // 006F0990 pop edi
    c.esi = Pop(c);  // 006F0991 pop esi
    c.ebp = Pop(c);  // 006F0992 pop ebp
    W32(c.fs_base, c.ecx);  // 006F0993 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006F099A pop ebx
    c.esp = c.esp + 0x74u;  // 006F099B add esp, 0x74
    return Ret(c);  // 006F099E ret
}

// BroLvl_mons1_Event3ReactionDialogueTail (006F7BED): a piece of Bro_mons1_rail__event3_reactionDialogue (+0x28D); calls ScrIface_Jump9E8, ScriptKeyTable_GetArray, DynArray_Resize; the script interface's 0x922214, 0x922220, 0x922540; a loop
void BroLvl_mons1_Event3ReactionDialogueTail(X86Context& c) {
    c.ecx = c.ecx;  // 006F7BED lea ecx, [ecx]
loc_006F7BF0:
    c.eax = R32(0x921FDCu);  // 006F7BF0 mov eax, [0x00921FDC]
    c.eax = R32(c.eax + 0xA3Cu);  // 006F7BF5 mov eax, [eax+0xA3C]
    Push(c, c.eax);  // 006F7BFB push eax
    CallAt(c, 0x0011DB20, 0x006F7C01);  // 006F7BFC call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 006F7C01 add esp, 0x04
    if (c.eax == 0) {  // 006F7C06 jnz 0x006F7C0D
        c.eax = 0x922E94u;  // 006F7C08 mov eax, 0x922E94
    }
    Push(c, 0x2D315AF3u);  // 006F7C0D push 0x2D315AF3
    c.ecx = c.eax;  // 006F7C12 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x006F7C19);  // 006F7C14 call 0x0045CD50
    c.edx = R32(c.eax + 0x8u);  // 006F7C19 mov edx, [eax+0x08]
    c.ecx = c.edi - 0x1u;  // 006F7C1C lea ecx, [edi-0x01]
    if (int32_t(c.ecx) >= int32_t(c.edx)) goto loc_006F7D29;  // 006F7C21 jnl 0x006F7D29
    c.edx = R32(0x921FDCu);  // 006F7C27 mov edx, [0x00921FDC]
    c.eax = R32(c.edx + 0xA3Cu);  // 006F7C2D mov eax, [edx+0xA3C]
    Push(c, c.eax);  // 006F7C33 push eax
    CallAt(c, 0x0011DB20, 0x006F7C39);  // 006F7C34 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 006F7C39 add esp, 0x04
    if (c.eax == 0) {  // 006F7C3E jnz 0x006F7C45
        c.eax = 0x922E94u;  // 006F7C40 mov eax, 0x922E94
    }
    Push(c, 0x2D315AF3u);  // 006F7C45 push 0x2D315AF3
    c.ecx = c.eax;  // 006F7C4A mov ecx, eax
    CallAt(c, 0x0045CD50, 0x006F7C51);  // 006F7C4C call 0x0045CD50
    c.esi = c.eax;  // 006F7C51 mov esi, eax
    c.eax = R32(c.esi + 0x8u);  // 006F7C53 mov eax, [esi+0x08]
    c.ebp = c.edi - 0x1u;  // 006F7C56 lea ebp, [edi-0x01]
    if (c.ebp >= c.eax) {  // 006F7C5B jb 0x006F7C69
        c.eax = c.edi + 0x3u;  // 006F7C5D lea eax, [edi+0x03]
        Push(c, c.eax);  // 006F7C60 push eax
        Push(c, c.edi);  // 006F7C61 push edi
        c.ecx = c.esi;  // 006F7C62 mov ecx, esi
        CallAt(c, 0x00015A90, 0x006F7C69);  // 006F7C64 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 006F7C69 mov eax, [esi]
    c.ecx = R32(c.eax + c.ebx * 1);  // 006F7C6B mov ecx, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 006F7C6E add eax, ebx
    Push(c, c.ecx);  // 006F7C70 push ecx
    CallAt(c, R32(0x922214u), 0x006F7C77);  // 006F7C71 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 006F7C77 add esp, 0x04
    if (c.eax == 0) goto loc_006F7D20;  // 006F7C7C jz 0x006F7D20
    c.edx = R32(0x921FDCu);  // 006F7C82 mov edx, [0x00921FDC]
    c.eax = R32(c.edx + 0xA3Cu);  // 006F7C88 mov eax, [edx+0xA3C]
    Push(c, c.eax);  // 006F7C8E push eax
    CallAt(c, 0x0011DB20, 0x006F7C94);  // 006F7C8F call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 006F7C94 add esp, 0x04
    if (c.eax == 0) {  // 006F7C99 jnz 0x006F7CA0
        c.eax = 0x922E94u;  // 006F7C9B mov eax, 0x922E94
    }
    Push(c, 0x2D315AF3u);  // 006F7CA0 push 0x2D315AF3
    c.ecx = c.eax;  // 006F7CA5 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x006F7CAC);  // 006F7CA7 call 0x0045CD50
    c.esi = c.eax;  // 006F7CAC mov esi, eax
    if (c.ebp >= R32(c.esi + 0x8u)) {  // 006F7CB1 jb 0x006F7CBF
        c.eax = c.edi + 0x3u;  // 006F7CB3 lea eax, [edi+0x03]
        Push(c, c.eax);  // 006F7CB6 push eax
        Push(c, c.edi);  // 006F7CB7 push edi
        c.ecx = c.esi;  // 006F7CB8 mov ecx, esi
        CallAt(c, 0x00015A90, 0x006F7CBF);  // 006F7CBA call 0x00015A90
    }
    c.eax = R32(c.esi);  // 006F7CBF mov eax, [esi]
    c.eax = c.eax + c.ebx;  // 006F7CC1 add eax, ebx
    c.eax = R32(c.eax);  // 006F7CC3 mov eax, [eax]
    Push(c, c.eax);  // 006F7CC5 push eax
    CallAt(c, R32(0x922220u), 0x006F7CCC);  // 006F7CC6 call [0x00922220]
    c.esp = c.esp + 0x4u;  // 006F7CCC add esp, 0x04
    if (c.eax != 0) goto loc_006F7D20;  // 006F7CD1 jnz 0x006F7D20
    c.ecx = R32(0x921FDCu);  // 006F7CD3 mov ecx, [0x00921FDC]
    c.eax = R32(c.ecx + 0xA3Cu);  // 006F7CD9 mov eax, [ecx+0xA3C]
    Push(c, c.eax);  // 006F7CDF push eax
    CallAt(c, 0x0011DB20, 0x006F7CE5);  // 006F7CE0 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 006F7CE5 add esp, 0x04
    if (c.eax == 0) {  // 006F7CEA jnz 0x006F7CF1
        c.eax = 0x922E94u;  // 006F7CEC mov eax, 0x922E94
    }
    Push(c, 0x2D315AF3u);  // 006F7CF1 push 0x2D315AF3
    c.ecx = c.eax;  // 006F7CF6 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x006F7CFD);  // 006F7CF8 call 0x0045CD50
    c.esi = c.eax;  // 006F7CFD mov esi, eax
    if (c.ebp >= R32(c.esi + 0x8u)) {  // 006F7D02 jb 0x006F7D10
        c.edx = c.edi + 0x3u;  // 006F7D04 lea edx, [edi+0x03]
        Push(c, c.edx);  // 006F7D07 push edx
        Push(c, c.edi);  // 006F7D08 push edi
        c.ecx = c.esi;  // 006F7D09 mov ecx, esi
        CallAt(c, 0x00015A90, 0x006F7D10);  // 006F7D0B call 0x00015A90
    }
    c.eax = R32(c.esi);  // 006F7D10 mov eax, [esi]
    c.eax = c.eax + c.ebx;  // 006F7D12 add eax, ebx
    c.eax = R32(c.eax);  // 006F7D14 mov eax, [eax]
    Push(c, c.eax);  // 006F7D16 push eax
    CallAt(c, R32(0x922540u), 0x006F7D1D);  // 006F7D17 call [0x00922540]
    c.esp = c.esp + 0x4u;  // 006F7D1D add esp, 0x04
loc_006F7D20:
    c.edi = c.edi + 1u;  // 006F7D20 inc edi
    c.ebx = c.ebx + 0x4u;  // 006F7D21 add ebx, 0x04
    goto loc_006F7BF0;  // 006F7D24 jmp 0x006F7BF0
loc_006F7D29:
    c.ebx = 0u;  // 006F7D29 xor ebx, ebx
    c.edi = 0x1u;  // 006F7D2B mov edi, 0x01
loc_006F7D30:
    c.ecx = R32(0x921FDCu);  // 006F7D30 mov ecx, [0x00921FDC]
    c.eax = R32(c.ecx + 0x9CCu);  // 006F7D36 mov eax, [ecx+0x9CC]
    Push(c, c.eax);  // 006F7D3C push eax
    CallAt(c, 0x0011DB20, 0x006F7D42);  // 006F7D3D call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 006F7D42 add esp, 0x04
    if (c.eax == 0) {  // 006F7D47 jnz 0x006F7D4E
        c.eax = 0x922E94u;  // 006F7D49 mov eax, 0x922E94
    }
    Push(c, 0x2D315AF3u);  // 006F7D4E push 0x2D315AF3
    c.ecx = c.eax;  // 006F7D53 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x006F7D5A);  // 006F7D55 call 0x0045CD50
    c.ecx = R32(c.eax + 0x8u);  // 006F7D5A mov ecx, [eax+0x08]
    c.edx = c.edi - 0x1u;  // 006F7D5D lea edx, [edi-0x01]
    if (int32_t(c.edx) >= int32_t(c.ecx)) goto loc_006F7E69;  // 006F7D62 jnl 0x006F7E69
    c.eax = R32(0x921FDCu);  // 006F7D68 mov eax, [0x00921FDC]
    c.eax = R32(c.eax + 0x9CCu);  // 006F7D6D mov eax, [eax+0x9CC]
    Push(c, c.eax);  // 006F7D73 push eax
    CallAt(c, 0x0011DB20, 0x006F7D79);  // 006F7D74 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 006F7D79 add esp, 0x04
    if (c.eax == 0) {  // 006F7D7E jnz 0x006F7D85
        c.eax = 0x922E94u;  // 006F7D80 mov eax, 0x922E94
    }
    Push(c, 0x2D315AF3u);  // 006F7D85 push 0x2D315AF3
    c.ecx = c.eax;  // 006F7D8A mov ecx, eax
    CallAt(c, 0x0045CD50, 0x006F7D91);  // 006F7D8C call 0x0045CD50
    c.esi = c.eax;  // 006F7D91 mov esi, eax
    c.eax = R32(c.esi + 0x8u);  // 006F7D93 mov eax, [esi+0x08]
    c.ebp = c.edi - 0x1u;  // 006F7D96 lea ebp, [edi-0x01]
    if (c.ebp >= c.eax) {  // 006F7D9B jb 0x006F7DA9
        c.ecx = c.edi + 0x3u;  // 006F7D9D lea ecx, [edi+0x03]
        Push(c, c.ecx);  // 006F7DA0 push ecx
        Push(c, c.edi);  // 006F7DA1 push edi
        c.ecx = c.esi;  // 006F7DA2 mov ecx, esi
        CallAt(c, 0x00015A90, 0x006F7DA9);  // 006F7DA4 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 006F7DA9 mov eax, [esi]
    c.edx = R32(c.eax + c.ebx * 1);  // 006F7DAB mov edx, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 006F7DAE add eax, ebx
    Push(c, c.edx);  // 006F7DB0 push edx
    CallAt(c, R32(0x922214u), 0x006F7DB7);  // 006F7DB1 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 006F7DB7 add esp, 0x04
    if (c.eax == 0) goto loc_006F7E60;  // 006F7DBC jz 0x006F7E60
    c.eax = R32(0x921FDCu);  // 006F7DC2 mov eax, [0x00921FDC]
    c.eax = R32(c.eax + 0x9CCu);  // 006F7DC7 mov eax, [eax+0x9CC]
    Push(c, c.eax);  // 006F7DCD push eax
    CallAt(c, 0x0011DB20, 0x006F7DD3);  // 006F7DCE call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 006F7DD3 add esp, 0x04
    if (c.eax == 0) {  // 006F7DD8 jnz 0x006F7DDF
        c.eax = 0x922E94u;  // 006F7DDA mov eax, 0x922E94
    }
    Push(c, 0x2D315AF3u);  // 006F7DDF push 0x2D315AF3
    c.ecx = c.eax;  // 006F7DE4 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x006F7DEB);  // 006F7DE6 call 0x0045CD50
    c.esi = c.eax;  // 006F7DEB mov esi, eax
    if (c.ebp >= R32(c.esi + 0x8u)) {  // 006F7DF0 jb 0x006F7DFE
        c.ecx = c.edi + 0x3u;  // 006F7DF2 lea ecx, [edi+0x03]
        Push(c, c.ecx);  // 006F7DF5 push ecx
        Push(c, c.edi);  // 006F7DF6 push edi
        c.ecx = c.esi;  // 006F7DF7 mov ecx, esi
        CallAt(c, 0x00015A90, 0x006F7DFE);  // 006F7DF9 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 006F7DFE mov eax, [esi]
    c.eax = c.eax + c.ebx;  // 006F7E00 add eax, ebx
    c.eax = R32(c.eax);  // 006F7E02 mov eax, [eax]
    Push(c, c.eax);  // 006F7E04 push eax
    CallAt(c, R32(0x922220u), 0x006F7E0B);  // 006F7E05 call [0x00922220]
    c.esp = c.esp + 0x4u;  // 006F7E0B add esp, 0x04
    if (c.eax != 0) goto loc_006F7E60;  // 006F7E10 jnz 0x006F7E60
    c.edx = R32(0x921FDCu);  // 006F7E12 mov edx, [0x00921FDC]
    c.eax = R32(c.edx + 0x9CCu);  // 006F7E18 mov eax, [edx+0x9CC]
    Push(c, c.eax);  // 006F7E1E push eax
    CallAt(c, 0x0011DB20, 0x006F7E24);  // 006F7E1F call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 006F7E24 add esp, 0x04
    if (c.eax == 0) {  // 006F7E29 jnz 0x006F7E30
        c.eax = 0x922E94u;  // 006F7E2B mov eax, 0x922E94
    }
    Push(c, 0x2D315AF3u);  // 006F7E30 push 0x2D315AF3
    c.ecx = c.eax;  // 006F7E35 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x006F7E3C);  // 006F7E37 call 0x0045CD50
    c.esi = c.eax;  // 006F7E3C mov esi, eax
    if (c.ebp >= R32(c.esi + 0x8u)) {  // 006F7E41 jb 0x006F7E4F
        c.eax = c.edi + 0x3u;  // 006F7E43 lea eax, [edi+0x03]
        Push(c, c.eax);  // 006F7E46 push eax
        Push(c, c.edi);  // 006F7E47 push edi
        c.ecx = c.esi;  // 006F7E48 mov ecx, esi
        CallAt(c, 0x00015A90, 0x006F7E4F);  // 006F7E4A call 0x00015A90
    }
    c.eax = R32(c.esi);  // 006F7E4F mov eax, [esi]
    c.ecx = R32(c.eax + c.ebx * 1);  // 006F7E51 mov ecx, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 006F7E54 add eax, ebx
    Push(c, c.ecx);  // 006F7E56 push ecx
    CallAt(c, R32(0x922540u), 0x006F7E5D);  // 006F7E57 call [0x00922540]
    c.esp = c.esp + 0x4u;  // 006F7E5D add esp, 0x04
loc_006F7E60:
    c.edi = c.edi + 1u;  // 006F7E60 inc edi
    c.ebx = c.ebx + 0x4u;  // 006F7E61 add ebx, 0x04
    goto loc_006F7D30;  // 006F7E64 jmp 0x006F7D30
loc_006F7E69:
    c.ebp = 0u;  // 006F7E69 xor ebp, ebp
    c.edi = 0x1u;  // 006F7E6B mov edi, 0x01
loc_006F7E70:
    c.edx = R32(0x921FDCu);  // 006F7E70 mov edx, [0x00921FDC]
    c.eax = R32(c.edx + 0x88Cu);  // 006F7E76 mov eax, [edx+0x88C]
    Push(c, c.eax);  // 006F7E7C push eax
    CallAt(c, 0x0011DB20, 0x006F7E82);  // 006F7E7D call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 006F7E82 add esp, 0x04
    if (c.eax == 0) {  // 006F7E87 jnz 0x006F7E8E
        c.eax = 0x922E94u;  // 006F7E89 mov eax, 0x922E94
    }
    Push(c, 0x2D315AF3u);  // 006F7E8E push 0x2D315AF3
    c.ecx = c.eax;  // 006F7E93 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x006F7E9A);  // 006F7E95 call 0x0045CD50
    c.edx = R32(c.eax + 0x8u);  // 006F7E9A mov edx, [eax+0x08]
    c.ecx = c.edi - 0x1u;  // 006F7E9D lea ecx, [edi-0x01]
    if (int32_t(c.ecx) >= int32_t(c.edx)) goto loc_006F7FB2;  // 006F7EA2 jnl 0x006F7FB2
    if (c.ecx == 0x2u) goto loc_006F7FA9;  // 006F7EAB jz 0x006F7FA9
    c.eax = R32(0x921FDCu);  // 006F7EB1 mov eax, [0x00921FDC]
    c.eax = R32(c.eax + 0x88Cu);  // 006F7EB6 mov eax, [eax+0x88C]
    Push(c, c.eax);  // 006F7EBC push eax
    CallAt(c, 0x0011DB20, 0x006F7EC2);  // 006F7EBD call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 006F7EC2 add esp, 0x04
    if (c.eax == 0) {  // 006F7EC7 jnz 0x006F7ECE
        c.eax = 0x922E94u;  // 006F7EC9 mov eax, 0x922E94
    }
    Push(c, 0x2D315AF3u);  // 006F7ECE push 0x2D315AF3
    c.ecx = c.eax;  // 006F7ED3 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x006F7EDA);  // 006F7ED5 call 0x0045CD50
    c.esi = c.eax;  // 006F7EDA mov esi, eax
    c.eax = R32(c.esi + 0x8u);  // 006F7EDC mov eax, [esi+0x08]
    c.ebx = c.edi - 0x1u;  // 006F7EDF lea ebx, [edi-0x01]
    if (c.ebx >= c.eax) {  // 006F7EE4 jb 0x006F7EF2
        c.ecx = c.edi + 0x3u;  // 006F7EE6 lea ecx, [edi+0x03]
        Push(c, c.ecx);  // 006F7EE9 push ecx
        Push(c, c.edi);  // 006F7EEA push edi
        c.ecx = c.esi;  // 006F7EEB mov ecx, esi
        CallAt(c, 0x00015A90, 0x006F7EF2);  // 006F7EED call 0x00015A90
    }
    c.eax = R32(c.esi);  // 006F7EF2 mov eax, [esi]
    c.edx = R32(c.eax + c.ebp * 1);  // 006F7EF4 mov edx, [eax+ebp*1]
    c.eax = c.eax + c.ebp;  // 006F7EF7 add eax, ebp
    Push(c, c.edx);  // 006F7EF9 push edx
    CallAt(c, R32(0x922214u), 0x006F7F00);  // 006F7EFA call [0x00922214]
    c.esp = c.esp + 0x4u;  // 006F7F00 add esp, 0x04
    if (c.eax == 0) goto loc_006F7FA9;  // 006F7F05 jz 0x006F7FA9
    c.eax = R32(0x921FDCu);  // 006F7F0B mov eax, [0x00921FDC]
    c.eax = R32(c.eax + 0x88Cu);  // 006F7F10 mov eax, [eax+0x88C]
    Push(c, c.eax);  // 006F7F16 push eax
    CallAt(c, 0x0011DB20, 0x006F7F1C);  // 006F7F17 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 006F7F1C add esp, 0x04
    if (c.eax == 0) {  // 006F7F21 jnz 0x006F7F28
        c.eax = 0x922E94u;  // 006F7F23 mov eax, 0x922E94
    }
    Push(c, 0x2D315AF3u);  // 006F7F28 push 0x2D315AF3
    c.ecx = c.eax;  // 006F7F2D mov ecx, eax
    CallAt(c, 0x0045CD50, 0x006F7F34);  // 006F7F2F call 0x0045CD50
    c.esi = c.eax;  // 006F7F34 mov esi, eax
    if (c.ebx >= R32(c.esi + 0x8u)) {  // 006F7F39 jb 0x006F7F47
        c.ecx = c.edi + 0x3u;  // 006F7F3B lea ecx, [edi+0x03]
        Push(c, c.ecx);  // 006F7F3E push ecx
        Push(c, c.edi);  // 006F7F3F push edi
        c.ecx = c.esi;  // 006F7F40 mov ecx, esi
        CallAt(c, 0x00015A90, 0x006F7F47);  // 006F7F42 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 006F7F47 mov eax, [esi]
    c.eax = c.eax + c.ebp;  // 006F7F49 add eax, ebp
    c.eax = R32(c.eax);  // 006F7F4B mov eax, [eax]
    Push(c, c.eax);  // 006F7F4D push eax
    CallAt(c, R32(0x922220u), 0x006F7F54);  // 006F7F4E call [0x00922220]
    c.esp = c.esp + 0x4u;  // 006F7F54 add esp, 0x04
    if (c.eax != 0) goto loc_006F7FA9;  // 006F7F59 jnz 0x006F7FA9
    c.edx = R32(0x921FDCu);  // 006F7F5B mov edx, [0x00921FDC]
    c.eax = R32(c.edx + 0x88Cu);  // 006F7F61 mov eax, [edx+0x88C]
    Push(c, c.eax);  // 006F7F67 push eax
    CallAt(c, 0x0011DB20, 0x006F7F6D);  // 006F7F68 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 006F7F6D add esp, 0x04
    if (c.eax == 0) {  // 006F7F72 jnz 0x006F7F79
        c.eax = 0x922E94u;  // 006F7F74 mov eax, 0x922E94
    }
    Push(c, 0x2D315AF3u);  // 006F7F79 push 0x2D315AF3
    c.ecx = c.eax;  // 006F7F7E mov ecx, eax
    CallAt(c, 0x0045CD50, 0x006F7F85);  // 006F7F80 call 0x0045CD50
    c.esi = c.eax;  // 006F7F85 mov esi, eax
    if (c.ebx >= R32(c.esi + 0x8u)) {  // 006F7F8A jb 0x006F7F98
        c.eax = c.edi + 0x3u;  // 006F7F8C lea eax, [edi+0x03]
        Push(c, c.eax);  // 006F7F8F push eax
        Push(c, c.edi);  // 006F7F90 push edi
        c.ecx = c.esi;  // 006F7F91 mov ecx, esi
        CallAt(c, 0x00015A90, 0x006F7F98);  // 006F7F93 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 006F7F98 mov eax, [esi]
    c.ecx = R32(c.eax + c.ebp * 1);  // 006F7F9A mov ecx, [eax+ebp*1]
    c.eax = c.eax + c.ebp;  // 006F7F9D add eax, ebp
    Push(c, c.ecx);  // 006F7F9F push ecx
    CallAt(c, R32(0x922540u), 0x006F7FA6);  // 006F7FA0 call [0x00922540]
    c.esp = c.esp + 0x4u;  // 006F7FA6 add esp, 0x04
loc_006F7FA9:
    c.edi = c.edi + 1u;  // 006F7FA9 inc edi
    c.ebp = c.ebp + 0x4u;  // 006F7FAA add ebp, 0x04
    goto loc_006F7E70;  // 006F7FAD jmp 0x006F7E70
loc_006F7FB2:
    c.edx = R32(0x921FDCu);  // 006F7FB2 mov edx, [0x00921FDC]
    c.eax = R32(c.edx + 0xA8Cu);  // 006F7FB8 mov eax, [edx+0xA8C]
    Push(c, c.eax);  // 006F7FBE push eax
    CallAt(c, R32(0x922214u), 0x006F7FC5);  // 006F7FBF call [0x00922214]
    c.esp = c.esp + 0x4u;  // 006F7FC5 add esp, 0x04
    if (c.eax == 0) goto loc_006F8119;  // 006F7FCA jz 0x006F8119
    c.ebx = 0u;  // 006F7FD0 xor ebx, ebx
    c.edi = 0x1u;  // 006F7FD2 mov edi, 0x01
    goto loc_006F7FE0;  // 006F7FD7 jmp 0x006F7FE0
loc_006F7FE0:
    c.ecx = R32(0x921FDCu);  // 006F7FE0 mov ecx, [0x00921FDC]
    c.eax = R32(c.ecx + 0xA3Cu);  // 006F7FE6 mov eax, [ecx+0xA3C]
    Push(c, c.eax);  // 006F7FEC push eax
    CallAt(c, 0x0011DB20, 0x006F7FF2);  // 006F7FED call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 006F7FF2 add esp, 0x04
    if (c.eax == 0) {  // 006F7FF7 jnz 0x006F7FFE
        c.eax = 0x922E94u;  // 006F7FF9 mov eax, 0x922E94
    }
    Push(c, 0x2D315AF3u);  // 006F7FFE push 0x2D315AF3
    c.ecx = c.eax;  // 006F8003 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x006F800A);  // 006F8005 call 0x0045CD50
    c.ecx = R32(c.eax + 0x8u);  // 006F800A mov ecx, [eax+0x08]
    c.edx = c.edi - 0x1u;  // 006F800D lea edx, [edi-0x01]
    if (int32_t(c.edx) >= int32_t(c.ecx)) goto loc_006F8119;  // 006F8012 jnl 0x006F8119
    c.eax = R32(0x921FDCu);  // 006F8018 mov eax, [0x00921FDC]
    c.eax = R32(c.eax + 0xA3Cu);  // 006F801D mov eax, [eax+0xA3C]
    Push(c, c.eax);  // 006F8023 push eax
    CallAt(c, 0x0011DB20, 0x006F8029);  // 006F8024 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 006F8029 add esp, 0x04
    if (c.eax == 0) {  // 006F802E jnz 0x006F8035
        c.eax = 0x922E94u;  // 006F8030 mov eax, 0x922E94
    }
    Push(c, 0x2D315AF3u);  // 006F8035 push 0x2D315AF3
    c.ecx = c.eax;  // 006F803A mov ecx, eax
    CallAt(c, 0x0045CD50, 0x006F8041);  // 006F803C call 0x0045CD50
    c.esi = c.eax;  // 006F8041 mov esi, eax
    c.eax = R32(c.esi + 0x8u);  // 006F8043 mov eax, [esi+0x08]
    c.ebp = c.edi - 0x1u;  // 006F8046 lea ebp, [edi-0x01]
    if (c.ebp >= c.eax) {  // 006F804B jb 0x006F8059
        c.ecx = c.edi + 0x3u;  // 006F804D lea ecx, [edi+0x03]
        Push(c, c.ecx);  // 006F8050 push ecx
        Push(c, c.edi);  // 006F8051 push edi
        c.ecx = c.esi;  // 006F8052 mov ecx, esi
        CallAt(c, 0x00015A90, 0x006F8059);  // 006F8054 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 006F8059 mov eax, [esi]
    c.edx = R32(c.eax + c.ebx * 1);  // 006F805B mov edx, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 006F805E add eax, ebx
    Push(c, c.edx);  // 006F8060 push edx
    CallAt(c, R32(0x922214u), 0x006F8067);  // 006F8061 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 006F8067 add esp, 0x04
    if (c.eax == 0) goto loc_006F8110;  // 006F806C jz 0x006F8110
    c.eax = R32(0x921FDCu);  // 006F8072 mov eax, [0x00921FDC]
    c.eax = R32(c.eax + 0xA3Cu);  // 006F8077 mov eax, [eax+0xA3C]
    Push(c, c.eax);  // 006F807D push eax
    CallAt(c, 0x0011DB20, 0x006F8083);  // 006F807E call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 006F8083 add esp, 0x04
    if (c.eax == 0) {  // 006F8088 jnz 0x006F808F
        c.eax = 0x922E94u;  // 006F808A mov eax, 0x922E94
    }
    Push(c, 0x2D315AF3u);  // 006F808F push 0x2D315AF3
    c.ecx = c.eax;  // 006F8094 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x006F809B);  // 006F8096 call 0x0045CD50
    c.esi = c.eax;  // 006F809B mov esi, eax
    if (c.ebp >= R32(c.esi + 0x8u)) {  // 006F80A0 jb 0x006F80AE
        c.ecx = c.edi + 0x3u;  // 006F80A2 lea ecx, [edi+0x03]
        Push(c, c.ecx);  // 006F80A5 push ecx
        Push(c, c.edi);  // 006F80A6 push edi
        c.ecx = c.esi;  // 006F80A7 mov ecx, esi
        CallAt(c, 0x00015A90, 0x006F80AE);  // 006F80A9 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 006F80AE mov eax, [esi]
    c.eax = c.eax + c.ebx;  // 006F80B0 add eax, ebx
    c.eax = R32(c.eax);  // 006F80B2 mov eax, [eax]
    Push(c, c.eax);  // 006F80B4 push eax
    CallAt(c, R32(0x922220u), 0x006F80BB);  // 006F80B5 call [0x00922220]
    c.esp = c.esp + 0x4u;  // 006F80BB add esp, 0x04
    if (c.eax != 0) goto loc_006F8110;  // 006F80C0 jnz 0x006F8110
    c.edx = R32(0x921FDCu);  // 006F80C2 mov edx, [0x00921FDC]
    c.eax = R32(c.edx + 0xA3Cu);  // 006F80C8 mov eax, [edx+0xA3C]
    Push(c, c.eax);  // 006F80CE push eax
    CallAt(c, 0x0011DB20, 0x006F80D4);  // 006F80CF call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 006F80D4 add esp, 0x04
    if (c.eax == 0) {  // 006F80D9 jnz 0x006F80E0
        c.eax = 0x922E94u;  // 006F80DB mov eax, 0x922E94
    }
    Push(c, 0x2D315AF3u);  // 006F80E0 push 0x2D315AF3
    c.ecx = c.eax;  // 006F80E5 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x006F80EC);  // 006F80E7 call 0x0045CD50
    c.esi = c.eax;  // 006F80EC mov esi, eax
    if (c.ebp >= R32(c.esi + 0x8u)) {  // 006F80F1 jb 0x006F80FF
        c.eax = c.edi + 0x3u;  // 006F80F3 lea eax, [edi+0x03]
        Push(c, c.eax);  // 006F80F6 push eax
        Push(c, c.edi);  // 006F80F7 push edi
        c.ecx = c.esi;  // 006F80F8 mov ecx, esi
        CallAt(c, 0x00015A90, 0x006F80FF);  // 006F80FA call 0x00015A90
    }
    c.eax = R32(c.esi);  // 006F80FF mov eax, [esi]
    c.ecx = R32(c.eax + c.ebx * 1);  // 006F8101 mov ecx, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 006F8104 add eax, ebx
    Push(c, c.ecx);  // 006F8106 push ecx
    CallAt(c, R32(0x922540u), 0x006F810D);  // 006F8107 call [0x00922540]
    c.esp = c.esp + 0x4u;  // 006F810D add esp, 0x04
loc_006F8110:
    c.edi = c.edi + 1u;  // 006F8110 inc edi
    c.ebx = c.ebx + 0x4u;  // 006F8111 add ebx, 0x04
    goto loc_006F7FE0;  // 006F8114 jmp 0x006F7FE0
loc_006F8119:
    c.edx = R32(0x921FDCu);  // 006F8119 mov edx, [0x00921FDC]
    c.eax = R32(c.edx + 0x974u);  // 006F811F mov eax, [edx+0x974]
    Push(c, c.eax);  // 006F8125 push eax
    CallAt(c, R32(0x922540u), 0x006F812C);  // 006F8126 call [0x00922540]
    c.esp = c.esp + 0x4u;  // 006F812C add esp, 0x04
    c.edi = Pop(c);  // 006F812F pop edi
    c.esi = Pop(c);  // 006F8130 pop esi
    c.ebp = Pop(c);  // 006F8131 pop ebp
    c.ebx = Pop(c);  // 006F8132 pop ebx
    c.ecx = Pop(c);  // 006F8133 pop ecx
    return Ret(c);  // 006F8134 ret
}

// BroLvl_mons1_ArtilleryDirtGarbage (00722A30): the texts artillery_dirt, garbage; calls HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, StringMap_Index_PROLOGUE_461120, ScriptString_SetText, HashMap_Find_ORAN, HashMap_Insert_ORAN, Mission_LevelCheck438C482F_Day3, Level_TreeburstSetup, ScriptString_FromText, Scr_GetArgStrings, ScriptString_Release, DynArray_Resize, Scr_Free; the script interface's 0x922928, 0x92216C, 0x922540; a loop; an SEH frame
void BroLvl_mons1_ArtilleryDirtGarbage(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00722A30 push 0xFFFFFFFF
    Push(c, 0x363D91u);  // 00722A32 push 0x363D91
    c.eax = R32(c.fs_base);  // 00722A37 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00722A3D push eax
    W32(c.fs_base, c.esp);  // 00722A3E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x28u;  // 00722A45 sub esp, 0x28
    Push(c, c.ebx);  // 00722A48 push ebx
    Push(c, c.esi);  // 00722A49 push esi
    Push(c, c.edi);  // 00722A4A push edi
    c.edi = R32(0x921FDCu);  // 00722A4B mov edi, [0x00921FDC]
    c.eax = c.esp + 0xCu;  // 00722A51 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 00722A55 push eax
    c.ecx = c.esp + 0x14u;  // 00722A56 lea ecx, [esp+0x14]
    c.edi = c.edi + 0x2E8u;  // 00722A5A add edi, 0x2E8
    Push(c, c.ecx);  // 00722A60 push ecx
    c.esi = 0x6C6166BDu;  // 00722A61 mov esi, 0x6C6166BD
    c.ecx = c.edi;  // 00722A66 mov ecx, edi
    W32(c.esp + 0x14u, c.esi);  // 00722A68 mov [esp+0x14], esi
    CallAt(c, 0x0045E6D0, 0x00722A71);  // 00722A6C call 0x0045E6D0
    c.ecx = R32(c.edi + 0x8u);  // 00722A71 mov ecx, [edi+0x08]
    c.eax = R32(c.esp + 0x10u);  // 00722A74 mov eax, [esp+0x10]
    if (c.eax == c.ecx) {  // 00722A7A jnz 0x00722A9D
        c.edx = R32(0x922EC0u);  // 00722A7C mov edx, [0x00922EC0]
        c.eax = c.esp + 0x10u;  // 00722A82 lea eax, [esp+0x10]
        Push(c, c.eax);  // 00722A86 push eax
        c.ecx = c.esp + 0x1Cu;  // 00722A87 lea ecx, [esp+0x1C]
        Push(c, c.ecx);  // 00722A8B push ecx
        c.ecx = c.edi;  // 00722A8C mov ecx, edi
        W32(c.esp + 0x18u, c.esi);  // 00722A8E mov [esp+0x18], esi
        W32(c.esp + 0x1Cu, c.edx);  // 00722A92 mov [esp+0x1C], edx
        CallAt(c, 0x004608A0, 0x00722A9B);  // 00722A96 call 0x004608A0
        c.eax = R32(c.eax);  // 00722A9B mov eax, [eax]
    }
    c.ebx = 0u;  // 00722A9D xor ebx, ebx
    W32(c.eax + 0xCu, c.ebx);  // 00722A9F mov [eax+0x0C], ebx
    c.edi = R32(0x921FDCu);  // 00722AA2 mov edi, [0x00921FDC]
    c.edx = c.esp + 0x10u;  // 00722AA8 lea edx, [esp+0x10]
    Push(c, c.edx);  // 00722AAC push edx
    c.eax = c.esp + 0x10u;  // 00722AAD lea eax, [esp+0x10]
    c.edi = c.edi + 0x208u;  // 00722AB1 add edi, 0x208
    Push(c, c.eax);  // 00722AB7 push eax
    c.ecx = c.edi;  // 00722AB8 mov ecx, edi
    W32(c.esp + 0x18u, c.esi);  // 00722ABA mov [esp+0x18], esi
    CallAt(c, 0x0045E6D0, 0x00722AC3);  // 00722ABE call 0x0045E6D0
    c.ecx = R32(c.edi + 0x8u);  // 00722AC3 mov ecx, [edi+0x08]
    c.eax = R32(c.esp + 0xCu);  // 00722AC6 mov eax, [esp+0x0C]
    if (c.eax == c.ecx) {  // 00722ACC jnz 0x00722AEF
        c.ecx = R32(0x922EC0u);  // 00722ACE mov ecx, [0x00922EC0]
        c.edx = c.esp + 0x10u;  // 00722AD4 lea edx, [esp+0x10]
        Push(c, c.edx);  // 00722AD8 push edx
        c.eax = c.esp + 0x1Cu;  // 00722AD9 lea eax, [esp+0x1C]
        W32(c.esp + 0x18u, c.ecx);  // 00722ADD mov [esp+0x18], ecx
        Push(c, c.eax);  // 00722AE1 push eax
        c.ecx = c.edi;  // 00722AE2 mov ecx, edi
        W32(c.esp + 0x18u, c.esi);  // 00722AE4 mov [esp+0x18], esi
        CallAt(c, 0x004608A0, 0x00722AED);  // 00722AE8 call 0x004608A0
        c.eax = R32(c.eax);  // 00722AED mov eax, [eax]
    }
    W32(c.eax + 0xCu, 0x1u);  // 00722AEF mov dword ptr [eax+0x0C], 0x01
    c.edi = R32(0x921FDCu);  // 00722AF6 mov edi, [0x00921FDC]
    c.ecx = c.esp + 0x10u;  // 00722AFC lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00722B00 push ecx
    c.edx = c.esp + 0x10u;  // 00722B01 lea edx, [esp+0x10]
    c.edi = c.edi + 0x71Cu;  // 00722B05 add edi, 0x71C
    Push(c, c.edx);  // 00722B0B push edx
    c.ecx = c.edi;  // 00722B0C mov ecx, edi
    W32(c.esp + 0x18u, c.esi);  // 00722B0E mov [esp+0x18], esi
    CallAt(c, 0x0045E6D0, 0x00722B17);  // 00722B12 call 0x0045E6D0
    c.ecx = R32(c.edi + 0x8u);  // 00722B17 mov ecx, [edi+0x08]
    c.eax = R32(c.esp + 0xCu);  // 00722B1A mov eax, [esp+0x0C]
    if (c.eax == c.ecx) {  // 00722B20 jnz 0x00722B42
        c.eax = R32(0x922EC0u);  // 00722B22 mov eax, [0x00922EC0]
        c.ecx = c.esp + 0x10u;  // 00722B27 lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 00722B2B push ecx
        c.edx = c.esp + 0x1Cu;  // 00722B2C lea edx, [esp+0x1C]
        Push(c, c.edx);  // 00722B30 push edx
        c.ecx = c.edi;  // 00722B31 mov ecx, edi
        W32(c.esp + 0x18u, c.esi);  // 00722B33 mov [esp+0x18], esi
        W32(c.esp + 0x1Cu, c.eax);  // 00722B37 mov [esp+0x1C], eax
        CallAt(c, 0x004608A0, 0x00722B40);  // 00722B3B call 0x004608A0
        c.eax = R32(c.eax);  // 00722B40 mov eax, [eax]
    }
    W32(c.eax + 0xCu, c.ebx);  // 00722B42 mov [eax+0x0C], ebx
    c.ecx = R32(0x921FDCu);  // 00722B45 mov ecx, [0x00921FDC]
    Push(c, 0x7F7C7Cu);  // 00722B4B push 0x7F7C7C
    c.eax = c.esp + 0x14u;  // 00722B50 lea eax, [esp+0x14]
    Push(c, c.eax);  // 00722B54 push eax
    c.ecx = c.ecx + 0x488u;  // 00722B55 add ecx, 0x488
    W32(c.esp + 0x18u, c.esi);  // 00722B5B mov [esp+0x18], esi
    CallAt(c, 0x00461120, 0x00722B64);  // 00722B5F call 0x00461120
    c.ecx = c.eax;  // 00722B64 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00722B6B);  // 00722B66 call 0x0011DD20
    c.edi = R32(0x921FDCu);  // 00722B6B mov edi, [0x00921FDC]
    c.ecx = c.esp + 0x10u;  // 00722B71 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00722B75 push ecx
    c.edx = c.esp + 0x10u;  // 00722B76 lea edx, [esp+0x10]
    c.edi = c.edi + 0x65Cu;  // 00722B7A add edi, 0x65C
    Push(c, c.edx);  // 00722B80 push edx
    c.ecx = c.edi;  // 00722B81 mov ecx, edi
    W32(c.esp + 0x18u, c.esi);  // 00722B83 mov [esp+0x18], esi
    CallAt(c, 0x004B19E0, 0x00722B8C);  // 00722B87 call 0x004B19E0
    c.ecx = R32(c.edi + 0x8u);  // 00722B8C mov ecx, [edi+0x08]
    c.eax = R32(c.esp + 0xCu);  // 00722B8F mov eax, [esp+0x0C]
    if (c.eax == c.ecx) {  // 00722B95 jnz 0x00722BC4
        LoadSS(c, 0, R32(0x922EACu));  // 00722B97 movss xmm0, dword ptr [0x00922EAC]
        c.ecx = c.esp + 0x18u;  // 00722B9F lea ecx, [esp+0x18]
        Push(c, c.ecx);  // 00722BA3 push ecx
        W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00722BA4 movss [esp+0x14], xmm0
        c.eax = R32(c.esp + 0x14u);  // 00722BAA mov eax, [esp+0x14]
        c.edx = c.esp + 0x24u;  // 00722BAE lea edx, [esp+0x24]
        Push(c, c.edx);  // 00722BB2 push edx
        c.ecx = c.edi;  // 00722BB3 mov ecx, edi
        W32(c.esp + 0x20u, c.esi);  // 00722BB5 mov [esp+0x20], esi
        W32(c.esp + 0x24u, c.eax);  // 00722BB9 mov [esp+0x24], eax
        CallAt(c, 0x004B2620, 0x00722BC2);  // 00722BBD call 0x004B2620
        c.eax = R32(c.eax);  // 00722BC2 mov eax, [eax]
    }
    c.xmm[0] = X86Xmm{};  // 00722BC4 xorps xmm0, xmm0
    W32(c.eax + 0xCu, c.xmm[0].u[0]);  // 00722BC7 movss [eax+0x0C], xmm0
    c.edi = R32(0x921FDCu);  // 00722BCC mov edi, [0x00921FDC]
    c.eax = c.esp + 0x10u;  // 00722BD2 lea eax, [esp+0x10]
    Push(c, c.eax);  // 00722BD6 push eax
    c.ecx = c.esp + 0x10u;  // 00722BD7 lea ecx, [esp+0x10]
    c.edi = c.edi + 0x690u;  // 00722BDB add edi, 0x690
    Push(c, c.ecx);  // 00722BE1 push ecx
    c.ecx = c.edi;  // 00722BE2 mov ecx, edi
    W32(c.esp + 0x18u, c.esi);  // 00722BE4 mov [esp+0x18], esi
    CallAt(c, 0x004B19E0, 0x00722BED);  // 00722BE8 call 0x004B19E0
    c.ecx = R32(c.edi + 0x8u);  // 00722BED mov ecx, [edi+0x08]
    c.eax = R32(c.esp + 0xCu);  // 00722BF0 mov eax, [esp+0x0C]
    if (c.eax == c.ecx) {  // 00722BF6 jnz 0x00722C25
        LoadSS(c, 0, R32(0x922EACu));  // 00722BF8 movss xmm0, dword ptr [0x00922EAC]
        c.eax = c.esp + 0x18u;  // 00722C00 lea eax, [esp+0x18]
        Push(c, c.eax);  // 00722C04 push eax
        c.ecx = c.esp + 0x24u;  // 00722C05 lea ecx, [esp+0x24]
        W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00722C09 movss [esp+0x14], xmm0
        c.edx = R32(c.esp + 0x14u);  // 00722C0F mov edx, [esp+0x14]
        Push(c, c.ecx);  // 00722C13 push ecx
        c.ecx = c.edi;  // 00722C14 mov ecx, edi
        W32(c.esp + 0x20u, c.esi);  // 00722C16 mov [esp+0x20], esi
        W32(c.esp + 0x24u, c.edx);  // 00722C1A mov [esp+0x24], edx
        CallAt(c, 0x004B2620, 0x00722C23);  // 00722C1E call 0x004B2620
        c.eax = R32(c.eax);  // 00722C23 mov eax, [eax]
    }
    c.xmm[0] = X86Xmm{};  // 00722C25 xorps xmm0, xmm0
    W32(c.eax + 0xCu, c.xmm[0].u[0]);  // 00722C28 movss [eax+0x0C], xmm0
    c.edi = R32(0x921FDCu);  // 00722C2D mov edi, [0x00921FDC]
    c.edx = c.esp + 0x10u;  // 00722C33 lea edx, [esp+0x10]
    Push(c, c.edx);  // 00722C37 push edx
    c.eax = c.esp + 0x10u;  // 00722C38 lea eax, [esp+0x10]
    c.edi = c.edi + 0x7A0u;  // 00722C3C add edi, 0x7A0
    Push(c, c.eax);  // 00722C42 push eax
    c.ecx = c.edi;  // 00722C43 mov ecx, edi
    W32(c.esp + 0x18u, c.esi);  // 00722C45 mov [esp+0x18], esi
    CallAt(c, 0x004B19E0, 0x00722C4E);  // 00722C49 call 0x004B19E0
    c.ecx = R32(c.edi + 0x8u);  // 00722C4E mov ecx, [edi+0x08]
    c.eax = R32(c.esp + 0xCu);  // 00722C51 mov eax, [esp+0x0C]
    if (c.eax == c.ecx) {  // 00722C57 jnz 0x00722C86
        LoadSS(c, 0, R32(0x922EACu));  // 00722C59 movss xmm0, dword ptr [0x00922EAC]
        W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00722C61 movss [esp+0x10], xmm0
        c.ecx = R32(c.esp + 0x10u);  // 00722C67 mov ecx, [esp+0x10]
        c.edx = c.esp + 0x18u;  // 00722C6B lea edx, [esp+0x18]
        Push(c, c.edx);  // 00722C6F push edx
        c.eax = c.esp + 0x24u;  // 00722C70 lea eax, [esp+0x24]
        W32(c.esp + 0x20u, c.ecx);  // 00722C74 mov [esp+0x20], ecx
        Push(c, c.eax);  // 00722C78 push eax
        c.ecx = c.edi;  // 00722C79 mov ecx, edi
        W32(c.esp + 0x20u, c.esi);  // 00722C7B mov [esp+0x20], esi
        CallAt(c, 0x004B2620, 0x00722C84);  // 00722C7F call 0x004B2620
        c.eax = R32(c.eax);  // 00722C84 mov eax, [eax]
    }
    c.xmm[0] = X86Xmm{};  // 00722C86 xorps xmm0, xmm0
    W32(c.eax + 0xCu, c.xmm[0].u[0]);  // 00722C89 movss [eax+0x0C], xmm0
    c.eax = R32(0x921FDCu);  // 00722C8E mov eax, [0x00921FDC]
    if (c.eax != c.ebx) {  // 00722C95 jz 0x00722C9C
        c.ecx = c.eax + 0x4u;  // 00722C97 lea ecx, [eax+0x04]
        goto loc_00722C9E;  // 00722C9A jmp 0x00722C9E
    }
    c.ecx = 0u;  // 00722C9C xor ecx, ecx
loc_00722C9E:
    Push(c, c.ecx);  // 00722C9E push ecx
    c.ecx = R32(c.ecx);  // 00722C9F mov ecx, [ecx]
    c.eax = c.esp;  // 00722CA1 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 00722CA3 mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 00722CA7 mov [eax], ecx
    CallAt(c, 0x00163980, 0x00722CAE);  // 00722CA9 call 0x00163980
    c.edx = R32(0x921FDCu);  // 00722CAE mov edx, [0x00921FDC]
    SetLow8(c.eax, uint32_t(R8(c.edx + 0x94Du)));  // 00722CB4 mov al, byte ptr [edx+0x94D]
    c.esp = c.esp + 0x4u;  // 00722CBA add esp, 0x04
    if ((c.eax & 0xFF) == (c.ebx & 0xFF)) {  // 00722CBF jnz 0x00722CD2
        CallAt(c, 0x001682C0, 0x00722CC6);  // 00722CC1 call 0x001682C0
        c.eax = R32(0x921FDCu);  // 00722CC6 mov eax, [0x00921FDC]
        W8(c.eax + 0x94Du, uint8_t(0x1u));  // 00722CCB mov byte ptr [eax+0x94D], 0x01
    }
    c.ecx = R32(0x921FDCu);  // 00722CD2 mov ecx, [0x00921FDC]
    W8(c.ecx + 0x91Du, uint8_t((c.ebx & 0xFF)));  // 00722CD8 mov byte ptr [ecx+0x91D], bl
    c.edx = R32(0x921FDCu);  // 00722CDE mov edx, [0x00921FDC]
    W8(c.edx + 0x840u, uint8_t((c.ebx & 0xFF)));  // 00722CE4 mov byte ptr [edx+0x840], bl
    c.eax = R32(0x921FDCu);  // 00722CEA mov eax, [0x00921FDC]
    if (c.eax != c.ebx) {  // 00722CF1 jz 0x00722CF8
        c.eax = c.eax + 0x4u;  // 00722CF3 add eax, 0x04
        goto loc_00722CFA;  // 00722CF6 jmp 0x00722CFA
    }
    c.eax = 0u;  // 00722CF8 xor eax, eax
loc_00722CFA:
    c.esi = R32(c.eax);  // 00722CFA mov esi, [eax]
    Push(c, 0xCu);  // 00722CFC push 0x0C
    CallAt(c, R32(0x922928u), 0x00722D04);  // 00722CFE call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00722D04 add esp, 0x04
    if (c.eax != c.ebx) {  // 00722D09 jz 0x00722D1D
        W32(c.eax, 0x7F5BA0u);  // 00722D0B mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x720550u);  // 00722D11 mov dword ptr [eax+0x04], 0x720550
        W32(c.eax + 0x8u, c.esi);  // 00722D18 mov [eax+0x08], esi
        goto loc_00722D1F;  // 00722D1B jmp 0x00722D1F
    }
    c.eax = 0u;  // 00722D1D xor eax, eax
loc_00722D1F:
    Push(c, c.ebx);  // 00722D1F push ebx
    Push(c, c.eax);  // 00722D20 push eax
    Push(c, c.esi);  // 00722D21 push esi
    Push(c, c.ebx);  // 00722D22 push ebx
    Push(c, c.ebx);  // 00722D23 push ebx
    Push(c, c.ebx);  // 00722D24 push ebx
    CallAt(c, R32(0x92216Cu), 0x00722D2B);  // 00722D25 call [0x0092216C]
    c.eax = R32(0x921FDCu);  // 00722D2B mov eax, [0x00921FDC]
    c.esp = c.esp + 0x18u;  // 00722D30 add esp, 0x18
    if (c.eax != c.ebx) {  // 00722D35 jz 0x00722D3C
        c.eax = c.eax + 0x4u;  // 00722D37 add eax, 0x04
        goto loc_00722D3E;  // 00722D3A jmp 0x00722D3E
    }
    c.eax = 0u;  // 00722D3C xor eax, eax
loc_00722D3E:
    c.esi = R32(c.eax);  // 00722D3E mov esi, [eax]
    Push(c, 0xCu);  // 00722D40 push 0x0C
    CallAt(c, R32(0x922928u), 0x00722D48);  // 00722D42 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00722D48 add esp, 0x04
    if (c.eax != c.ebx) {  // 00722D4D jz 0x00722D61
        W32(c.eax, 0x7F5BA0u);  // 00722D4F mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x720720u);  // 00722D55 mov dword ptr [eax+0x04], 0x720720
        W32(c.eax + 0x8u, c.esi);  // 00722D5C mov [eax+0x08], esi
        goto loc_00722D63;  // 00722D5F jmp 0x00722D63
    }
    c.eax = 0u;  // 00722D61 xor eax, eax
loc_00722D63:
    Push(c, c.ebx);  // 00722D63 push ebx
    Push(c, c.eax);  // 00722D64 push eax
    Push(c, c.esi);  // 00722D65 push esi
    Push(c, c.ebx);  // 00722D66 push ebx
    Push(c, c.ebx);  // 00722D67 push ebx
    Push(c, c.ebx);  // 00722D68 push ebx
    CallAt(c, R32(0x92216Cu), 0x00722D6F);  // 00722D69 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00722D6F add esp, 0x18
    W32(c.esp + 0x28u, c.ebx);  // 00722D72 mov [esp+0x28], ebx
    W32(c.esp + 0x2Cu, c.ebx);  // 00722D76 mov [esp+0x2C], ebx
    W32(c.esp + 0x30u, c.ebx);  // 00722D7A mov [esp+0x30], ebx
    Push(c, 0x7F8AD4u);  // 00722D7E push 0x7F8AD4
    c.ecx = c.esp + 0x10u;  // 00722D83 lea ecx, [esp+0x10]
    W32(c.esp + 0x40u, c.ebx);  // 00722D87 mov [esp+0x40], ebx
    CallAt(c, 0x0011EB50, 0x00722D90);  // 00722D8B call 0x0011EB50
    Push(c, c.ebx);  // 00722D90 push ebx
    c.ecx = c.esp + 0x2Cu;  // 00722D91 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 00722D95 push ecx
    c.eax = 0xD786B4Cu;  // 00722D96 mov eax, 0xD786B4C
    Push(c, c.eax);  // 00722D9B push eax
    c.edx = c.esp + 0x18u;  // 00722D9C lea edx, [esp+0x18]
    Push(c, c.edx);  // 00722DA0 push edx
    W8(c.esp + 0x4Cu, uint8_t(0x1u));  // 00722DA1 mov byte ptr [esp+0x4C], 0x01
    CallAt(c, 0x0011F5D0, 0x00722DAB);  // 00722DA6 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 00722DAB add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 00722DAE lea ecx, [esp+0x0C]
    W8(c.esp + 0x3Cu, uint8_t((c.ebx & 0xFF)));  // 00722DB2 mov byte ptr [esp+0x3C], bl
    CallAt(c, 0x0011D640, 0x00722DBB);  // 00722DB6 call 0x0011D640
    c.eax = R32(c.esp + 0x30u);  // 00722DBB mov eax, [esp+0x30]
    c.ecx = 0u;  // 00722DBF xor ecx, ecx
    c.esi = 0u;  // 00722DC1 xor esi, esi
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.ebx)) ? 1u : 0u);  // 00722DC5 setnle cl
    if (c.ecx == c.ebx) goto loc_00722E11;  // 00722DCA jz 0x00722E11
    c.esp = c.esp;  // 00722DCC lea esp, [esp]
loc_00722DD0:
    if (c.esi < c.eax) {  // 00722DD2 jnb 0x00722DDD
        c.eax = R32(c.esp + 0x28u);  // 00722DD4 mov eax, [esp+0x28]
        c.eax = c.eax + c.esi * 4;  // 00722DD8 lea eax, [eax+esi*4]
        goto loc_00722DF5;  // 00722DDB jmp 0x00722DF5
    }
    c.eax = c.esi + 0x1u;  // 00722DDD lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 00722DE0 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 00722DE3 push ecx
    Push(c, c.eax);  // 00722DE4 push eax
    c.ecx = c.esp + 0x30u;  // 00722DE5 lea ecx, [esp+0x30]
    CallAt(c, 0x00015A90, 0x00722DEE);  // 00722DE9 call 0x00015A90
    c.edx = R32(c.esp + 0x28u);  // 00722DEE mov edx, [esp+0x28]
    c.eax = c.edx + c.esi * 4;  // 00722DF2 lea eax, [edx+esi*4]
loc_00722DF5:
    c.eax = R32(c.eax);  // 00722DF5 mov eax, [eax]
    Push(c, c.eax);  // 00722DF7 push eax
    CallAt(c, R32(0x922540u), 0x00722DFE);  // 00722DF8 call [0x00922540]
    c.eax = R32(c.esp + 0x34u);  // 00722DFE mov eax, [esp+0x34]
    c.esp = c.esp + 0x4u;  // 00722E02 add esp, 0x04
    c.esi = c.esi + 1u;  // 00722E05 inc esi
    c.ecx = 0u;  // 00722E06 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.esi) < int32_t(c.eax)) ? 1u : 0u);  // 00722E0A setl cl
    if (c.ecx != c.ebx) goto loc_00722DD0;  // 00722E0F jnz 0x00722DD0
loc_00722E11:
    c.eax = R32(c.esp + 0x28u);  // 00722E11 mov eax, [esp+0x28]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x3Cu, 0xFFFFFFFFu);  // 00722E17 mov dword ptr [esp+0x3C], 0xFFFFFFFF
    if (ua != ub) {  // 00722E1F jz 0x00722E2A
        Push(c, c.eax);  // 00722E21 push eax
        CallAt(c, 0x002F5E10, 0x00722E27);  // 00722E22 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00722E27 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x34u);  // 00722E2A mov ecx, [esp+0x34]
    c.edi = Pop(c);  // 00722E2E pop edi
    c.esi = Pop(c);  // 00722E2F pop esi
    W32(c.fs_base, c.ecx);  // 00722E30 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00722E37 pop ebx
    c.esp = c.esp + 0x34u;  // 00722E38 add esp, 0x34
    return Ret(c);  // 00722E3B ret
}

// BroLvl_mons1_Event4JeepCrash (00732600): the texts allies, jeep crash, play bg 4, MONS1_Event4_horn_loop, objective 2 complete, play_music4; calls ScriptString_FromText, ScriptString_Release, ScrIface_Jump9E8, ScriptKeyTable_GetArray, DynArray_Resize, Scr_HashName, ScriptKeyTable_Find, ScriptKeyTable_SetArray, Scr_Free; the script interface's 0x9223D0, 0x922928, 0x92216C, 0x92250C, 0x922A44, 0x9221A4, 0x9221DC, 0x922214, 0x922540; a loop; an SEH frame
void BroLvl_mons1_Event4JeepCrash(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00732600 push 0xFFFFFFFF
    Push(c, 0x364A56u);  // 00732602 push 0x364A56
    c.eax = R32(c.fs_base);  // 00732607 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0073260D push eax
    W32(c.fs_base, c.esp);  // 0073260E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x1Cu;  // 00732615 sub esp, 0x1C
    Push(c, c.ebx);  // 00732618 push ebx
    c.ebx = 0u;  // 00732619 xor ebx, ebx
    Push(c, c.esi);  // 0073261B push esi
    W32(c.esp + 0xCu, c.ebx);  // 0073261C mov [esp+0x0C], ebx
    W32(c.esp + 0x10u, c.ebx);  // 00732620 mov [esp+0x10], ebx
    W32(c.esp + 0x14u, c.ebx);  // 00732624 mov [esp+0x14], ebx
    c.eax = R32(0x921FDCu);  // 00732628 mov eax, [0x00921FDC]
    W32(c.eax + 0x83Cu, R32(c.eax + 0x83Cu) & 0xFFFFFFFEu);  // 0073262D and dword ptr [eax+0x83C], 0xFFFFFFFE
    Push(c, 0x832084u);  // 00732634 push 0x832084
    c.ecx = c.esp + 0xCu;  // 00732639 lea ecx, [esp+0x0C]
    W32(c.esp + 0x30u, c.ebx);  // 0073263D mov [esp+0x30], ebx
    CallAt(c, 0x0011EB50, 0x00732646);  // 00732641 call 0x0011EB50
    c.eax = c.esp + 0x8u;  // 00732646 lea eax, [esp+0x08]
    Push(c, c.eax);  // 0073264A push eax
    c.ecx = c.esp + 0x10u;  // 0073264B lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0073264F push ecx
    W8(c.esp + 0x34u, uint8_t(0x1u));  // 00732650 mov byte ptr [esp+0x34], 0x01
    CallAt(c, R32(0x9223D0u), 0x0073265B);  // 00732655 call [0x009223D0]
    c.esp = c.esp + 0x8u;  // 0073265B add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 0073265E lea ecx, [esp+0x08]
    W8(c.esp + 0x2Cu, uint8_t((c.ebx & 0xFF)));  // 00732662 mov byte ptr [esp+0x2C], bl
    CallAt(c, 0x0011D640, 0x0073266B);  // 00732666 call 0x0011D640
    c.edx = R32(0x921FDCu);  // 0073266B mov edx, [0x00921FDC]
    c.eax = R32(c.edx + 0xA3Cu);  // 00732671 mov eax, [edx+0xA3C]
    Push(c, c.eax);  // 00732677 push eax
    CallAt(c, 0x0011DB20, 0x0073267D);  // 00732678 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0073267D add esp, 0x04
    if (c.eax == c.ebx) {  // 00732682 jnz 0x00732689
        c.eax = 0x922E94u;  // 00732684 mov eax, 0x922E94
    }
    Push(c, 0x2D315AF3u);  // 00732689 push 0x2D315AF3
    c.ecx = c.eax;  // 0073268E mov ecx, eax
    CallAt(c, 0x0045CD50, 0x00732695);  // 00732690 call 0x0045CD50
    c.esi = c.eax;  // 00732695 mov esi, eax
    if (R32(c.esi + 0x8u) <= c.ebx) {  // 0073269A jnbe 0x007326A7
        Push(c, 0x4u);  // 0073269C push 0x04
        Push(c, 0x1u);  // 0073269E push 0x01
        c.ecx = c.esi;  // 007326A0 mov ecx, esi
        CallAt(c, 0x00015A90, 0x007326A7);  // 007326A2 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 007326A7 mov esi, [esi]
    c.esi = R32(c.esi);  // 007326A9 mov esi, [esi]
    Push(c, 0xCu);  // 007326AB push 0x0C
    CallAt(c, R32(0x922928u), 0x007326B3);  // 007326AD call [0x00922928]
    c.esp = c.esp + 0x4u;  // 007326B3 add esp, 0x04
    if (c.eax != c.ebx) {  // 007326B8 jz 0x007326CC
        W32(c.eax, 0x7F5BA0u);  // 007326BA mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6DA860u);  // 007326C0 mov dword ptr [eax+0x04], 0x6DA860
        W32(c.eax + 0x8u, c.esi);  // 007326C7 mov [eax+0x08], esi
        goto loc_007326CE;  // 007326CA jmp 0x007326CE
    }
    c.eax = 0u;  // 007326CC xor eax, eax
loc_007326CE:
    Push(c, c.ebx);  // 007326CE push ebx
    Push(c, c.eax);  // 007326CF push eax
    Push(c, c.esi);  // 007326D0 push esi
    Push(c, c.ebx);  // 007326D1 push ebx
    Push(c, c.ebx);  // 007326D2 push ebx
    Push(c, c.ebx);  // 007326D3 push ebx
    CallAt(c, R32(0x92216Cu), 0x007326DA);  // 007326D4 call [0x0092216C]
    c.eax = R32(0x921FDCu);  // 007326DA mov eax, [0x00921FDC]
    c.eax = R32(c.eax + 0x9CCu);  // 007326DF mov eax, [eax+0x9CC]
    Push(c, c.eax);  // 007326E5 push eax
    CallAt(c, 0x0011DB20, 0x007326EB);  // 007326E6 call 0x0011DB20
    c.esp = c.esp + 0x1Cu;  // 007326EB add esp, 0x1C
    if (c.eax == c.ebx) {  // 007326F0 jnz 0x007326F7
        c.eax = 0x922E94u;  // 007326F2 mov eax, 0x922E94
    }
    Push(c, 0x2D315AF3u);  // 007326F7 push 0x2D315AF3
    c.ecx = c.eax;  // 007326FC mov ecx, eax
    CallAt(c, 0x0045CD50, 0x00732703);  // 007326FE call 0x0045CD50
    c.esi = c.eax;  // 00732703 mov esi, eax
    if (R32(c.esi + 0x8u) <= c.ebx) {  // 00732708 jnbe 0x00732715
        Push(c, 0x4u);  // 0073270A push 0x04
        Push(c, 0x1u);  // 0073270C push 0x01
        c.ecx = c.esi;  // 0073270E mov ecx, esi
        CallAt(c, 0x00015A90, 0x00732715);  // 00732710 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 00732715 mov esi, [esi]
    c.esi = R32(c.esi);  // 00732717 mov esi, [esi]
    Push(c, 0xCu);  // 00732719 push 0x0C
    CallAt(c, R32(0x922928u), 0x00732721);  // 0073271B call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00732721 add esp, 0x04
    if (c.eax != c.ebx) {  // 00732726 jz 0x0073273A
        W32(c.eax, 0x7F5BA0u);  // 00732728 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6DA860u);  // 0073272E mov dword ptr [eax+0x04], 0x6DA860
        W32(c.eax + 0x8u, c.esi);  // 00732735 mov [eax+0x08], esi
        goto loc_0073273C;  // 00732738 jmp 0x0073273C
    }
    c.eax = 0u;  // 0073273A xor eax, eax
loc_0073273C:
    Push(c, c.ebx);  // 0073273C push ebx
    Push(c, c.eax);  // 0073273D push eax
    Push(c, c.esi);  // 0073273E push esi
    Push(c, c.ebx);  // 0073273F push ebx
    Push(c, c.ebx);  // 00732740 push ebx
    Push(c, c.ebx);  // 00732741 push ebx
    CallAt(c, R32(0x92216Cu), 0x00732748);  // 00732742 call [0x0092216C]
    c.ecx = R32(c.esp + 0x2Cu);  // 00732748 mov ecx, [esp+0x2C]
    c.eax = 0u;  // 0073274C xor eax, eax
    c.esp = c.esp + 0x18u;  // 0073274E add esp, 0x18
    c.esi = 0u;  // 00732751 xor esi, esi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 00732755 setnle al
    if (c.eax == c.ebx) goto loc_007327A1;  // 0073275A jz 0x007327A1
    c.esp = c.esp;  // 0073275C lea esp, [esp]
loc_00732760:
    if (c.esi < c.ecx) {  // 00732762 jnb 0x0073276D
        c.ecx = R32(c.esp + 0xCu);  // 00732764 mov ecx, [esp+0x0C]
        c.eax = c.ecx + c.esi * 4;  // 00732768 lea eax, [ecx+esi*4]
        goto loc_00732785;  // 0073276B jmp 0x00732785
    }
    c.eax = c.esi + 0x1u;  // 0073276D lea eax, [esi+0x01]
    c.edx = c.eax + 0x3u;  // 00732770 lea edx, [eax+0x03]
    Push(c, c.edx);  // 00732773 push edx
    Push(c, c.eax);  // 00732774 push eax
    c.ecx = c.esp + 0x14u;  // 00732775 lea ecx, [esp+0x14]
    CallAt(c, 0x00015A90, 0x0073277E);  // 00732779 call 0x00015A90
    c.eax = R32(c.esp + 0xCu);  // 0073277E mov eax, [esp+0x0C]
    c.eax = c.eax + c.esi * 4;  // 00732782 lea eax, [eax+esi*4]
loc_00732785:
    c.eax = R32(c.eax);  // 00732785 mov eax, [eax]
    Push(c, c.eax);  // 00732787 push eax
    CallAt(c, R32(0x92250Cu), 0x0073278E);  // 00732788 call [0x0092250C]
    c.ecx = R32(c.esp + 0x18u);  // 0073278E mov ecx, [esp+0x18]
    c.esp = c.esp + 0x4u;  // 00732792 add esp, 0x04
    c.esi = c.esi + 1u;  // 00732795 inc esi
    c.eax = 0u;  // 00732796 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 0073279A setl al
    if (c.eax != c.ebx) goto loc_00732760;  // 0073279F jnz 0x00732760
loc_007327A1:
    c.ecx = R32(0x921FDCu);  // 007327A1 mov ecx, [0x00921FDC]
    c.eax = R32(c.ecx + 0x938u);  // 007327A7 mov eax, [ecx+0x938]
    Push(c, c.eax);  // 007327AD push eax
    CallAt(c, R32(0x922A44u), 0x007327B4);  // 007327AE call [0x00922A44]
    c.edx = R32(0x921FDCu);  // 007327B4 mov edx, [0x00921FDC]
    c.eax = R32(c.edx + 0xA78u);  // 007327BA mov eax, [edx+0xA78]
    Push(c, c.eax);  // 007327C0 push eax
    CallAt(c, R32(0x922A44u), 0x007327C7);  // 007327C1 call [0x00922A44]
    c.eax = R32(0x921FDCu);  // 007327C7 mov eax, [0x00921FDC]
    c.eax = R32(c.eax + 0x9FCu);  // 007327CC mov eax, [eax+0x9FC]
    Push(c, c.eax);  // 007327D2 push eax
    CallAt(c, R32(0x922A44u), 0x007327D9);  // 007327D3 call [0x00922A44]
    c.eax = R32(0x921FDCu);  // 007327D9 mov eax, [0x00921FDC]
    c.esp = c.esp + 0xCu;  // 007327DE add esp, 0x0C
    if (c.eax != c.ebx) {  // 007327E3 jz 0x007327EA
        c.esi = c.eax + 0x4u;  // 007327E5 lea esi, [eax+0x04]
        goto loc_007327EC;  // 007327E8 jmp 0x007327EC
    }
    c.esi = 0u;  // 007327EA xor esi, esi
loc_007327EC:
    c.ecx = c.esp + 0x8u;  // 007327EC lea ecx, [esp+0x08]
    Push(c, 0x812CA0u);  // 007327F0 push 0x812CA0
    Push(c, c.ecx);  // 007327F5 push ecx
    CallAt(c, 0x0011D890, 0x007327FB);  // 007327F6 call 0x0011D890
    c.eax = R32(c.eax);  // 007327FB mov eax, [eax]
    c.ecx = R32(c.esi);  // 007327FD mov ecx, [esi]
    Push(c, c.eax);  // 007327FF push eax
    Push(c, c.ecx);  // 00732800 push ecx
    CallAt(c, R32(0x9221A4u), 0x00732807);  // 00732801 call [0x009221A4]
    c.eax = R32(0x921FDCu);  // 00732807 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x10u;  // 0073280C add esp, 0x10
    if (c.eax != c.ebx) {  // 00732811 jz 0x00732818
        c.esi = c.eax + 0x4u;  // 00732813 lea esi, [eax+0x04]
        goto loc_0073281A;  // 00732816 jmp 0x0073281A
    }
    c.esi = 0u;  // 00732818 xor esi, esi
loc_0073281A:
    c.edx = c.esp + 0x8u;  // 0073281A lea edx, [esp+0x08]
    Push(c, 0x81D8CCu);  // 0073281E push 0x81D8CC
    Push(c, c.edx);  // 00732823 push edx
    CallAt(c, 0x0011D890, 0x00732829);  // 00732824 call 0x0011D890
    c.eax = R32(c.eax);  // 00732829 mov eax, [eax]
    c.ecx = R32(c.esi);  // 0073282B mov ecx, [esi]
    Push(c, c.eax);  // 0073282D push eax
    Push(c, c.ecx);  // 0073282E push ecx
    CallAt(c, R32(0x9221A4u), 0x00732835);  // 0073282F call [0x009221A4]
    c.esp = c.esp + 0x10u;  // 00732835 add esp, 0x10
    Push(c, 0x81D8B4u);  // 00732838 push 0x81D8B4
    c.ecx = c.esp + 0xCu;  // 0073283D lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00732846);  // 00732841 call 0x0011EB50
    c.eax = R32(0x921FDCu);  // 00732846 mov eax, [0x00921FDC]
    c.eax = R32(c.eax + 0x88Cu);  // 0073284B mov eax, [eax+0x88C]
    Push(c, c.ebx);  // 00732851 push ebx
    Push(c, c.ebx);  // 00732852 push ebx
    Push(c, c.ebx);  // 00732853 push ebx
    c.ecx = c.esp + 0x14u;  // 00732854 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00732858 push ecx
    Push(c, c.eax);  // 00732859 push eax
    W8(c.esp + 0x40u, uint8_t(0x2u));  // 0073285A mov byte ptr [esp+0x40], 0x02
    CallAt(c, R32(0x9221DCu), 0x00732865);  // 0073285F call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00732865 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 00732868 lea ecx, [esp+0x08]
    W8(c.esp + 0x2Cu, uint8_t((c.ebx & 0xFF)));  // 0073286C mov byte ptr [esp+0x2C], bl
    CallAt(c, 0x0011D640, 0x00732875);  // 00732870 call 0x0011D640
    c.eax = R32(0x921FDCu);  // 00732875 mov eax, [0x00921FDC]
    if (c.eax != c.ebx) {  // 0073287C jz 0x00732883
        c.esi = c.eax + 0x4u;  // 0073287E lea esi, [eax+0x04]
        goto loc_00732885;  // 00732881 jmp 0x00732885
    }
    c.esi = 0u;  // 00732883 xor esi, esi
loc_00732885:
    c.edx = c.esp + 0x8u;  // 00732885 lea edx, [esp+0x08]
    Push(c, 0x81AB68u);  // 00732889 push 0x81AB68
    Push(c, c.edx);  // 0073288E push edx
    CallAt(c, 0x0011D890, 0x00732894);  // 0073288F call 0x0011D890
    c.eax = R32(c.eax);  // 00732894 mov eax, [eax]
    c.ecx = R32(c.esi);  // 00732896 mov ecx, [esi]
    Push(c, c.eax);  // 00732898 push eax
    Push(c, c.ecx);  // 00732899 push ecx
    CallAt(c, R32(0x9221A4u), 0x007328A0);  // 0073289A call [0x009221A4]
    c.eax = R32(0x921FDCu);  // 007328A0 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x10u;  // 007328A5 add esp, 0x10
    if (c.eax != c.ebx) {  // 007328AA jz 0x007328B1
        c.esi = c.eax + 0x4u;  // 007328AC lea esi, [eax+0x04]
        goto loc_007328B3;  // 007328AF jmp 0x007328B3
    }
    c.esi = 0u;  // 007328B1 xor esi, esi
loc_007328B3:
    c.eax = c.esp + 0x8u;  // 007328B3 lea eax, [esp+0x08]
    Push(c, 0x81D8A8u);  // 007328B7 push 0x81D8A8
    Push(c, c.eax);  // 007328BC push eax
    CallAt(c, 0x0011D890, 0x007328C2);  // 007328BD call 0x0011D890
    c.eax = R32(c.eax);  // 007328C2 mov eax, [eax]
    c.ecx = R32(c.esi);  // 007328C4 mov ecx, [esi]
    Push(c, c.eax);  // 007328C6 push eax
    Push(c, c.ecx);  // 007328C7 push ecx
    CallAt(c, R32(0x9221A4u), 0x007328CE);  // 007328C8 call [0x009221A4]
    c.ecx = R32(0x921FDCu);  // 007328CE mov ecx, [0x00921FDC]
    c.edx = R32(c.ecx + 0x9B8u);  // 007328D4 mov edx, [ecx+0x9B8]
    Push(c, c.edx);  // 007328DA push edx
    CallAt(c, R32(0x922214u), 0x007328E1);  // 007328DB call [0x00922214]
    c.esp = c.esp + 0x14u;  // 007328E1 add esp, 0x14
    if (c.eax != 0) {  // 007328E6 jz 0x007328FD
        c.eax = R32(0x921FDCu);  // 007328E8 mov eax, [0x00921FDC]
        c.eax = R32(c.eax + 0x9B8u);  // 007328ED mov eax, [eax+0x9B8]
        Push(c, c.eax);  // 007328F3 push eax
        CallAt(c, R32(0x922540u), 0x007328FA);  // 007328F4 call [0x00922540]
        c.esp = c.esp + 0x4u;  // 007328FA add esp, 0x04
    }
    c.ecx = R32(0x921FDCu);  // 007328FD mov ecx, [0x00921FDC]
    c.eax = R32(c.ecx + 0x88Cu);  // 00732903 mov eax, [ecx+0x88C]
    Push(c, c.eax);  // 00732909 push eax
    CallAt(c, 0x0011DB20, 0x0073290F);  // 0073290A call 0x0011DB20
    c.esi = c.eax;  // 0073290F mov esi, eax
    c.esp = c.esp + 0x4u;  // 00732911 add esp, 0x04
    if (c.esi == c.ebx) {  // 00732916 jnz 0x0073291D
        c.esi = 0x922E94u;  // 00732918 mov esi, 0x922E94
    }
    Push(c, 0x2D315AF3u);  // 0073291D push 0x2D315AF3
    c.ecx = c.esi;  // 00732922 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00732929);  // 00732924 call 0x0011DB70
    if (c.eax == c.ebx) {  // 0073292B jnz 0x00732953
        W32(c.esp + 0x18u, c.ebx);  // 0073292D mov [esp+0x18], ebx
        W32(c.esp + 0x1Cu, c.ebx);  // 00732931 mov [esp+0x1C], ebx
        W32(c.esp + 0x20u, c.ebx);  // 00732935 mov [esp+0x20], ebx
        c.edx = c.esp + 0x18u;  // 00732939 lea edx, [esp+0x18]
        Push(c, c.edx);  // 0073293D push edx
        Push(c, 0x2D315AF3u);  // 0073293E push 0x2D315AF3
        c.ecx = c.esi;  // 00732943 mov ecx, esi
        W8(c.esp + 0x34u, uint8_t(0x3u));  // 00732945 mov byte ptr [esp+0x34], 0x03
        CallAt(c, 0x0045CC80, 0x0073294F);  // 0073294A call 0x0045CC80
        W8(c.esp + 0x2Cu, uint8_t((c.ebx & 0xFF)));  // 0073294F mov byte ptr [esp+0x2C], bl
    }
    c.esi = R32(c.eax);  // 00732953 mov esi, [eax]
    if (R32(c.esi + 0x8u) <= 0x2u) {  // 00732959 jnbe 0x00732966
        Push(c, 0x6u);  // 0073295B push 0x06
        Push(c, 0x3u);  // 0073295D push 0x03
        c.ecx = c.esi;  // 0073295F mov ecx, esi
        CallAt(c, 0x00015A90, 0x00732966);  // 00732961 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 00732966 mov eax, [esi]
    c.eax = c.eax + 0x8u;  // 00732968 add eax, 0x08
    c.eax = R32(c.eax);  // 0073296B mov eax, [eax]
    Push(c, c.eax);  // 0073296D push eax
    CallAt(c, R32(0x922214u), 0x00732974);  // 0073296E call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00732974 add esp, 0x04
    if (c.eax != 0) {  // 00732979 jz 0x007329C9
        c.ecx = R32(0x921FDCu);  // 0073297B mov ecx, [0x00921FDC]
        c.eax = R32(c.ecx + 0x88Cu);  // 00732981 mov eax, [ecx+0x88C]
        Push(c, c.eax);  // 00732987 push eax
        CallAt(c, 0x0011DB20, 0x0073298D);  // 00732988 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0073298D add esp, 0x04
        if (c.eax == c.ebx) {  // 00732992 jnz 0x00732999
            c.eax = 0x922E94u;  // 00732994 mov eax, 0x922E94
        }
        Push(c, 0x2D315AF3u);  // 00732999 push 0x2D315AF3
        c.ecx = c.eax;  // 0073299E mov ecx, eax
        CallAt(c, 0x0045CD50, 0x007329A5);  // 007329A0 call 0x0045CD50
        c.esi = c.eax;  // 007329A5 mov esi, eax
        if (R32(c.esi + 0x8u) <= 0x2u) {  // 007329AB jnbe 0x007329B8
            Push(c, 0x6u);  // 007329AD push 0x06
            Push(c, 0x3u);  // 007329AF push 0x03
            c.ecx = c.esi;  // 007329B1 mov ecx, esi
            CallAt(c, 0x00015A90, 0x007329B8);  // 007329B3 call 0x00015A90
        }
        c.eax = R32(c.esi);  // 007329B8 mov eax, [esi]
        c.eax = c.eax + 0x8u;  // 007329BA add eax, 0x08
        c.eax = R32(c.eax);  // 007329BD mov eax, [eax]
        Push(c, c.eax);  // 007329BF push eax
        CallAt(c, R32(0x922540u), 0x007329C6);  // 007329C0 call [0x00922540]
        c.esp = c.esp + 0x4u;  // 007329C6 add esp, 0x04
    }
    c.edx = R32(0x921FDCu);  // 007329C9 mov edx, [0x00921FDC]
    c.eax = R32(c.edx + 0xA3Cu);  // 007329CF mov eax, [edx+0xA3C]
    Push(c, c.eax);  // 007329D5 push eax
    CallAt(c, R32(0x922540u), 0x007329DC);  // 007329D6 call [0x00922540]
    c.eax = R32(0x921FDCu);  // 007329DC mov eax, [0x00921FDC]
    c.eax = R32(c.eax + 0x9CCu);  // 007329E1 mov eax, [eax+0x9CC]
    Push(c, c.eax);  // 007329E7 push eax
    CallAt(c, R32(0x922540u), 0x007329EE);  // 007329E8 call [0x00922540]
    c.ecx = R32(0x921FDCu);  // 007329EE mov ecx, [0x00921FDC]
    c.eax = R32(c.ecx + 0x88Cu);  // 007329F4 mov eax, [ecx+0x88C]
    Push(c, c.eax);  // 007329FA push eax
    CallAt(c, R32(0x922540u), 0x00732A01);  // 007329FB call [0x00922540]
    c.eax = R32(0x921FDCu);  // 00732A01 mov eax, [0x00921FDC]
    c.esp = c.esp + 0xCu;  // 00732A06 add esp, 0x0C
    if (c.eax != c.ebx) {  // 00732A0B jz 0x00732A12
        c.eax = c.eax + 0x4u;  // 00732A0D add eax, 0x04
        goto loc_00732A14;  // 00732A10 jmp 0x00732A14
    }
    c.eax = 0u;  // 00732A12 xor eax, eax
loc_00732A14:
    c.esi = R32(c.eax);  // 00732A14 mov esi, [eax]
    Push(c, 0x10u);  // 00732A16 push 0x10
    CallAt(c, R32(0x922928u), 0x00732A1E);  // 00732A18 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00732A1E add esp, 0x04
    if (c.eax != c.ebx) {  // 00732A23 jz 0x00732A3A
        W32(c.eax, 0x7F4ADCu);  // 00732A25 mov dword ptr [eax], 0x7F4ADC
        W32(c.eax + 0x4u, 0x7318A0u);  // 00732A2B mov dword ptr [eax+0x04], 0x7318A0
        W32(c.eax + 0x8u, c.esi);  // 00732A32 mov [eax+0x08], esi
        W8(c.eax + 0xCu, uint8_t((c.ebx & 0xFF)));  // 00732A35 mov byte ptr [eax+0x0C], bl
        goto loc_00732A3C;  // 00732A38 jmp 0x00732A3C
    }
    c.eax = 0u;  // 00732A3A xor eax, eax
loc_00732A3C:
    Push(c, c.ebx);  // 00732A3C push ebx
    Push(c, c.eax);  // 00732A3D push eax
    Push(c, c.esi);  // 00732A3E push esi
    Push(c, c.ebx);  // 00732A3F push ebx
    Push(c, c.ebx);  // 00732A40 push ebx
    Push(c, c.ebx);  // 00732A41 push ebx
    CallAt(c, R32(0x92216Cu), 0x00732A48);  // 00732A42 call [0x0092216C]
    c.eax = R32(c.esp + 0x24u);  // 00732A48 mov eax, [esp+0x24]
    c.esp = c.esp + 0x18u;  // 00732A4C add esp, 0x18
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x2Cu, 0xFFFFFFFFu);  // 00732A51 mov dword ptr [esp+0x2C], 0xFFFFFFFF
    if (ua != ub) {  // 00732A59 jz 0x00732A64
        Push(c, c.eax);  // 00732A5B push eax
        CallAt(c, 0x002F5E10, 0x00732A61);  // 00732A5C call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00732A61 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x24u);  // 00732A64 mov ecx, [esp+0x24]
    c.esi = Pop(c);  // 00732A68 pop esi
    W32(c.fs_base, c.ecx);  // 00732A69 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00732A70 pop ebx
    c.esp = c.esp + 0x28u;  // 00732A71 add esp, 0x28
    return Ret(c);  // 00732A74 ret
}

// BroLvl_piano_lupo_SetupDrones_MONS1 (0070DE00): the texts piano_lupo_drones, c_1stInfsic_01, worldmodel_m1, w_ge_RFL_WORLD; calls StringMap_Index_PROLOGUE_461120, ScriptString_SetText, HashMap_Index_PROLOGUE_4642B0, StringMap_Index_PROLOGUE_461230, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, HashMap_Index_PROLOGUE_464380, EntArrayMap_Index_PROLOGUE, DynArray_ReserveInt0_PROLOGUE (the same code as BroLvl_piano_lupo_SetupDrones, 0x006524E0, of PIANLUPO)
void BroLvl_piano_lupo_SetupDrones_MONS1(X86Context& c) {
    c.esp = c.esp - 0x10u;  // 0070DE00 sub esp, 0x10
    c.ecx = R32(0x921FDCu);  // 0070DE03 mov ecx, [0x00921FDC]
    Push(c, c.ebx);  // 0070DE09 push ebx
    Push(c, c.ebp);  // 0070DE0A push ebp
    Push(c, c.esi);  // 0070DE0B push esi
    Push(c, c.edi);  // 0070DE0C push edi
    Push(c, 0x81A328u);  // 0070DE0D push 0x81A328
    c.eax = c.esp + 0x14u;  // 0070DE12 lea eax, [esp+0x14]
    c.edi = 0x658F8162u;  // 0070DE16 mov edi, 0x658F8162
    Push(c, c.eax);  // 0070DE1B push eax
    c.ecx = c.ecx + 0x238u;  // 0070DE1C add ecx, 0x238
    W32(c.esp + 0x18u, c.edi);  // 0070DE22 mov [esp+0x18], edi
    CallAt(c, 0x00461120, 0x0070DE2B);  // 0070DE26 call 0x00461120
    c.ecx = c.eax;  // 0070DE2B mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0070DE32);  // 0070DE2D call 0x0011DD20
    Push(c, 0x81BE5Cu);  // 0070DE32 push 0x81BE5C
    c.ecx = c.esp + 0x14u;  // 0070DE37 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0070DE3B push ecx
    c.ecx = R32(0x921FDCu);  // 0070DE3C mov ecx, [0x00921FDC]
    c.edx = c.esp + 0x20u;  // 0070DE42 lea edx, [esp+0x20]
    c.esi = 0u;  // 0070DE46 xor esi, esi
    Push(c, c.edx);  // 0070DE48 push edx
    c.ecx = c.ecx + 0x814u;  // 0070DE49 add ecx, 0x814
    W32(c.esp + 0x1Cu, c.esi);  // 0070DE4F mov [esp+0x1C], esi
    W32(c.esp + 0x24u, c.edi);  // 0070DE53 mov [esp+0x24], edi
    CallAt(c, 0x004642B0, 0x0070DE5C);  // 0070DE57 call 0x004642B0
    c.ecx = c.eax;  // 0070DE5C mov ecx, eax
    CallAt(c, 0x00461230, 0x0070DE63);  // 0070DE5E call 0x00461230
    c.ecx = c.eax;  // 0070DE63 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0070DE6A);  // 0070DE65 call 0x0011DD20
    Push(c, 0x81BE5Cu);  // 0070DE6A push 0x81BE5C
    c.eax = c.esp + 0x1Cu;  // 0070DE6F lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0070DE73 push eax
    c.ecx = c.esp + 0x18u;  // 0070DE74 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0070DE78 push ecx
    c.ecx = R32(0x921FDCu);  // 0070DE79 mov ecx, [0x00921FDC]
    c.ebp = 0x1u;  // 0070DE7F mov ebp, 0x01
    c.ecx = c.ecx + 0x814u;  // 0070DE84 add ecx, 0x814
    W32(c.esp + 0x24u, c.ebp);  // 0070DE8A mov [esp+0x24], ebp
    W32(c.esp + 0x1Cu, c.edi);  // 0070DE8E mov [esp+0x1C], edi
    CallAt(c, 0x004642B0, 0x0070DE97);  // 0070DE92 call 0x004642B0
    c.ecx = c.eax;  // 0070DE97 mov ecx, eax
    CallAt(c, 0x00461230, 0x0070DE9E);  // 0070DE99 call 0x00461230
    c.ecx = c.eax;  // 0070DE9E mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0070DEA5);  // 0070DEA0 call 0x0011DD20
    c.ecx = R32(0x921FDCu);  // 0070DEA5 mov ecx, [0x00921FDC]
    Push(c, 0x7F8584u);  // 0070DEAB push 0x7F8584
    c.edx = c.esp + 0x1Cu;  // 0070DEB0 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0070DEB4 push edx
    c.eax = c.esp + 0x18u;  // 0070DEB5 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0070DEB9 push eax
    c.ecx = c.ecx + 0x274u;  // 0070DEBA add ecx, 0x274
    W32(c.esp + 0x24u, c.esi);  // 0070DEC0 mov [esp+0x24], esi
    W32(c.esp + 0x1Cu, c.edi);  // 0070DEC4 mov [esp+0x1C], edi
    CallAt(c, 0x004642B0, 0x0070DECD);  // 0070DEC8 call 0x004642B0
    c.ecx = c.eax;  // 0070DECD mov ecx, eax
    CallAt(c, 0x00461230, 0x0070DED4);  // 0070DECF call 0x00461230
    c.ecx = c.eax;  // 0070DED4 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0070DEDB);  // 0070DED6 call 0x0011DD20
    Push(c, 0x804384u);  // 0070DEDB push 0x804384
    c.ecx = c.esp + 0x1Cu;  // 0070DEE0 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0070DEE4 push ecx
    c.ecx = R32(0x921FDCu);  // 0070DEE5 mov ecx, [0x00921FDC]
    c.edx = c.esp + 0x18u;  // 0070DEEB lea edx, [esp+0x18]
    Push(c, c.edx);  // 0070DEEF push edx
    c.ecx = c.ecx + 0x274u;  // 0070DEF0 add ecx, 0x274
    W32(c.esp + 0x24u, c.ebp);  // 0070DEF6 mov [esp+0x24], ebp
    W32(c.esp + 0x1Cu, c.edi);  // 0070DEFA mov [esp+0x1C], edi
    CallAt(c, 0x004642B0, 0x0070DF03);  // 0070DEFE call 0x004642B0
    c.ecx = c.eax;  // 0070DF03 mov ecx, eax
    CallAt(c, 0x00461230, 0x0070DF0A);  // 0070DF05 call 0x00461230
    c.ecx = c.eax;  // 0070DF0A mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0070DF11);  // 0070DF0C call 0x0011DD20
    c.esi = R32(0x921FDCu);  // 0070DF11 mov esi, [0x00921FDC]
    c.eax = c.esp + 0x18u;  // 0070DF17 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0070DF1B push eax
    c.ecx = c.esp + 0x14u;  // 0070DF1C lea ecx, [esp+0x14]
    c.esi = c.esi + 0x7C8u;  // 0070DF20 add esi, 0x7C8
    Push(c, c.ecx);  // 0070DF26 push ecx
    c.ecx = c.esi;  // 0070DF27 mov ecx, esi
    W32(c.esp + 0x20u, c.edi);  // 0070DF29 mov [esp+0x20], edi
    CallAt(c, 0x0045E6D0, 0x0070DF32);  // 0070DF2D call 0x0045E6D0
    c.eax = R32(c.esp + 0x10u);  // 0070DF32 mov eax, [esp+0x10]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0070DF39 jnz 0x0070DF5C
        c.edx = R32(0x922EC0u);  // 0070DF3B mov edx, [0x00922EC0]
        c.eax = c.esp + 0x18u;  // 0070DF41 lea eax, [esp+0x18]
        Push(c, c.eax);  // 0070DF45 push eax
        c.ecx = c.esp + 0x14u;  // 0070DF46 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 0070DF4A push ecx
        c.ecx = c.esi;  // 0070DF4B mov ecx, esi
        W32(c.esp + 0x20u, c.edi);  // 0070DF4D mov [esp+0x20], edi
        W32(c.esp + 0x24u, c.edx);  // 0070DF51 mov [esp+0x24], edx
        CallAt(c, 0x004608A0, 0x0070DF5A);  // 0070DF55 call 0x004608A0
        c.eax = R32(c.eax);  // 0070DF5A mov eax, [eax]
    }
    c.edx = R32(0x8CBEC4u);  // 0070DF5C mov edx, [0x008CBEC4]
    W32(c.eax + 0xCu, c.edx);  // 0070DF62 mov [eax+0x0C], edx
    c.eax = c.esp + 0x18u;  // 0070DF65 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0070DF69 push eax
    c.ecx = c.esp + 0x14u;  // 0070DF6A lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0070DF6E push ecx
    c.ecx = R32(0x921FDCu);  // 0070DF6F mov ecx, [0x00921FDC]
    c.ebx = 0x6E28ADC5u;  // 0070DF75 mov ebx, 0x6E28ADC5
    c.ecx = c.ecx + 0x744u;  // 0070DF7A add ecx, 0x744
    W32(c.esp + 0x20u, c.ebx);  // 0070DF80 mov [esp+0x20], ebx
    W32(c.esp + 0x18u, c.edi);  // 0070DF84 mov [esp+0x18], edi
    CallAt(c, 0x00464380, 0x0070DF8D);  // 0070DF88 call 0x00464380
    c.ecx = c.eax;  // 0070DF8D mov ecx, eax
    CallAt(c, 0x004612F0, 0x0070DF94);  // 0070DF8F call 0x004612F0
    c.esi = c.eax;  // 0070DF94 mov esi, eax
    c.eax = R32(c.esi + 0x8u);  // 0070DF96 mov eax, [esi+0x08]
    if (int32_t(c.eax) == 0) {  // 0070DF9B jnbe 0x0070DFA7
        Push(c, 0x4u);  // 0070DF9D push 0x04
        Push(c, c.ebp);  // 0070DF9F push ebp
        c.ecx = c.esi;  // 0070DFA0 mov ecx, esi
        CallAt(c, 0x0045D480, 0x0070DFA7);  // 0070DFA2 call 0x0045D480
    }
    c.esi = R32(c.esi);  // 0070DFA7 mov esi, [esi]
    c.edx = R32(0x8CBE34u);  // 0070DFA9 mov edx, [0x008CBE34]
    c.eax = c.esp + 0x18u;  // 0070DFAF lea eax, [esp+0x18]
    Push(c, c.eax);  // 0070DFB3 push eax
    c.ecx = c.esp + 0x14u;  // 0070DFB4 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0070DFB8 push ecx
    W32(c.esi, c.edx);  // 0070DFB9 mov [esi], edx
    c.ecx = R32(0x921FDCu);  // 0070DFBB mov ecx, [0x00921FDC]
    c.ecx = c.ecx + 0x744u;  // 0070DFC1 add ecx, 0x744
    W32(c.esp + 0x20u, c.ebx);  // 0070DFC7 mov [esp+0x20], ebx
    W32(c.esp + 0x18u, c.edi);  // 0070DFCB mov [esp+0x18], edi
    CallAt(c, 0x00464380, 0x0070DFD4);  // 0070DFCF call 0x00464380
    c.ecx = c.eax;  // 0070DFD4 mov ecx, eax
    CallAt(c, 0x004612F0, 0x0070DFDB);  // 0070DFD6 call 0x004612F0
    c.esi = c.eax;  // 0070DFDB mov esi, eax
    if (R32(c.esi + 0x8u) <= c.ebp) {  // 0070DFE0 jnbe 0x0070DFED
        Push(c, 0x5u);  // 0070DFE2 push 0x05
        Push(c, 0x2u);  // 0070DFE4 push 0x02
        c.ecx = c.esi;  // 0070DFE6 mov ecx, esi
        CallAt(c, 0x0045D480, 0x0070DFED);  // 0070DFE8 call 0x0045D480
    }
    c.eax = R32(c.esi);  // 0070DFED mov eax, [esi]
    c.edx = R32(0x8CBE40u);  // 0070DFEF mov edx, [0x008CBE40]
    c.eax = c.eax + 0x4u;  // 0070DFF5 add eax, 0x04
    W32(c.eax, c.edx);  // 0070DFF8 mov [eax], edx
    c.eax = c.esp + 0x18u;  // 0070DFFA lea eax, [esp+0x18]
    Push(c, c.eax);  // 0070DFFE push eax
    c.ecx = c.esp + 0x14u;  // 0070DFFF lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0070E003 push ecx
    c.ecx = R32(0x921FDCu);  // 0070E004 mov ecx, [0x00921FDC]
    c.ecx = c.ecx + 0x744u;  // 0070E00A add ecx, 0x744
    W32(c.esp + 0x20u, c.ebx);  // 0070E010 mov [esp+0x20], ebx
    W32(c.esp + 0x18u, c.edi);  // 0070E014 mov [esp+0x18], edi
    CallAt(c, 0x00464380, 0x0070E01D);  // 0070E018 call 0x00464380
    c.ecx = c.eax;  // 0070E01D mov ecx, eax
    CallAt(c, 0x004612F0, 0x0070E024);  // 0070E01F call 0x004612F0
    c.esi = c.eax;  // 0070E024 mov esi, eax
    if (R32(c.esi + 0x8u) <= 0x2u) {  // 0070E02A jnbe 0x0070E037
        Push(c, 0x6u);  // 0070E02C push 0x06
        Push(c, 0x3u);  // 0070E02E push 0x03
        c.ecx = c.esi;  // 0070E030 mov ecx, esi
        CallAt(c, 0x0045D480, 0x0070E037);  // 0070E032 call 0x0045D480
    }
    c.eax = R32(c.esi);  // 0070E037 mov eax, [esi]
    c.edx = R32(0x8CBEB8u);  // 0070E039 mov edx, [0x008CBEB8]
    c.eax = c.eax + 0x8u;  // 0070E03F add eax, 0x08
    W32(c.eax, c.edx);  // 0070E042 mov [eax], edx
    c.eax = c.esp + 0x18u;  // 0070E044 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0070E048 push eax
    c.ecx = c.esp + 0x14u;  // 0070E049 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0070E04D push ecx
    c.ecx = R32(0x921FDCu);  // 0070E04E mov ecx, [0x00921FDC]
    c.ecx = c.ecx + 0x744u;  // 0070E054 add ecx, 0x744
    W32(c.esp + 0x20u, 0xD5CDD358u);  // 0070E05A mov dword ptr [esp+0x20], 0xD5CDD358
    W32(c.esp + 0x18u, c.edi);  // 0070E062 mov [esp+0x18], edi
    CallAt(c, 0x00464380, 0x0070E06B);  // 0070E066 call 0x00464380
    c.ecx = c.eax;  // 0070E06B mov ecx, eax
    CallAt(c, 0x004612F0, 0x0070E072);  // 0070E06D call 0x004612F0
    c.esi = c.eax;  // 0070E072 mov esi, eax
    c.eax = R32(c.esi + 0x8u);  // 0070E074 mov eax, [esi+0x08]
    if (int32_t(c.eax) == 0) {  // 0070E079 jnbe 0x0070E085
        Push(c, 0x4u);  // 0070E07B push 0x04
        Push(c, c.ebp);  // 0070E07D push ebp
        c.ecx = c.esi;  // 0070E07E mov ecx, esi
        CallAt(c, 0x0045D480, 0x0070E085);  // 0070E080 call 0x0045D480
    }
    c.esi = R32(c.esi);  // 0070E085 mov esi, [esi]
    c.edx = R32(0x8CBE88u);  // 0070E087 mov edx, [0x008CBE88]
    c.eax = c.esp + 0x18u;  // 0070E08D lea eax, [esp+0x18]
    Push(c, c.eax);  // 0070E091 push eax
    c.ecx = c.esp + 0x14u;  // 0070E092 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0070E096 push ecx
    W32(c.esi, c.edx);  // 0070E097 mov [esi], edx
    c.ecx = R32(0x921FDCu);  // 0070E099 mov ecx, [0x00921FDC]
    c.ebx = 0xFC1193Cu;  // 0070E09F mov ebx, 0xFC1193C
    c.ecx = c.ecx + 0x744u;  // 0070E0A4 add ecx, 0x744
    W32(c.esp + 0x20u, c.ebx);  // 0070E0AA mov [esp+0x20], ebx
    W32(c.esp + 0x18u, c.edi);  // 0070E0AE mov [esp+0x18], edi
    CallAt(c, 0x00464380, 0x0070E0B7);  // 0070E0B2 call 0x00464380
    c.ecx = c.eax;  // 0070E0B7 mov ecx, eax
    CallAt(c, 0x004612F0, 0x0070E0BE);  // 0070E0B9 call 0x004612F0
    c.esi = c.eax;  // 0070E0BE mov esi, eax
    c.eax = R32(c.esi + 0x8u);  // 0070E0C0 mov eax, [esi+0x08]
    if (int32_t(c.eax) == 0) {  // 0070E0C5 jnbe 0x0070E0D1
        Push(c, 0x4u);  // 0070E0C7 push 0x04
        Push(c, c.ebp);  // 0070E0C9 push ebp
        c.ecx = c.esi;  // 0070E0CA mov ecx, esi
        CallAt(c, 0x0045D480, 0x0070E0D1);  // 0070E0CC call 0x0045D480
    }
    c.esi = R32(c.esi);  // 0070E0D1 mov esi, [esi]
    c.edx = R32(0x8CBE7Cu);  // 0070E0D3 mov edx, [0x008CBE7C]
    c.eax = c.esp + 0x18u;  // 0070E0D9 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0070E0DD push eax
    c.ecx = c.esp + 0x14u;  // 0070E0DE lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0070E0E2 push ecx
    W32(c.esi, c.edx);  // 0070E0E3 mov [esi], edx
    c.ecx = R32(0x921FDCu);  // 0070E0E5 mov ecx, [0x00921FDC]
    c.ecx = c.ecx + 0x744u;  // 0070E0EB add ecx, 0x744
    W32(c.esp + 0x20u, c.ebx);  // 0070E0F1 mov [esp+0x20], ebx
    W32(c.esp + 0x18u, c.edi);  // 0070E0F5 mov [esp+0x18], edi
    CallAt(c, 0x00464380, 0x0070E0FE);  // 0070E0F9 call 0x00464380
    c.ecx = c.eax;  // 0070E0FE mov ecx, eax
    CallAt(c, 0x004612F0, 0x0070E105);  // 0070E100 call 0x004612F0
    c.esi = c.eax;  // 0070E105 mov esi, eax
    if (R32(c.esi + 0x8u) <= c.ebp) {  // 0070E10A jnbe 0x0070E117
        Push(c, 0x5u);  // 0070E10C push 0x05
        Push(c, 0x2u);  // 0070E10E push 0x02
        c.ecx = c.esi;  // 0070E110 mov ecx, esi
        CallAt(c, 0x0045D480, 0x0070E117);  // 0070E112 call 0x0045D480
    }
    c.eax = R32(c.esi);  // 0070E117 mov eax, [esi]
    c.edx = R32(0x8CBE4Cu);  // 0070E119 mov edx, [0x008CBE4C]
    c.eax = c.eax + 0x4u;  // 0070E11F add eax, 0x04
    W32(c.eax, c.edx);  // 0070E122 mov [eax], edx
    c.eax = c.esp + 0x18u;  // 0070E124 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0070E128 push eax
    c.ecx = c.esp + 0x14u;  // 0070E129 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0070E12D push ecx
    c.ecx = R32(0x921FDCu);  // 0070E12E mov ecx, [0x00921FDC]
    c.ecx = c.ecx + 0x744u;  // 0070E134 add ecx, 0x744
    W32(c.esp + 0x20u, c.ebx);  // 0070E13A mov [esp+0x20], ebx
    W32(c.esp + 0x18u, c.edi);  // 0070E13E mov [esp+0x18], edi
    CallAt(c, 0x00464380, 0x0070E147);  // 0070E142 call 0x00464380
    c.ecx = c.eax;  // 0070E147 mov ecx, eax
    CallAt(c, 0x004612F0, 0x0070E14E);  // 0070E149 call 0x004612F0
    c.esi = c.eax;  // 0070E14E mov esi, eax
    if (R32(c.esi + 0x8u) <= 0x2u) {  // 0070E154 jnbe 0x0070E161
        Push(c, 0x6u);  // 0070E156 push 0x06
        Push(c, 0x3u);  // 0070E158 push 0x03
        c.ecx = c.esi;  // 0070E15A mov ecx, esi
        CallAt(c, 0x0045D480, 0x0070E161);  // 0070E15C call 0x0045D480
    }
    c.eax = R32(c.esi);  // 0070E161 mov eax, [esi]
    c.edx = R32(0x8CBE58u);  // 0070E163 mov edx, [0x008CBE58]
    c.eax = c.eax + 0x8u;  // 0070E169 add eax, 0x08
    W32(c.eax, c.edx);  // 0070E16C mov [eax], edx
    c.eax = c.esp + 0x18u;  // 0070E16E lea eax, [esp+0x18]
    Push(c, c.eax);  // 0070E172 push eax
    c.ecx = c.esp + 0x14u;  // 0070E173 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0070E177 push ecx
    c.ecx = R32(0x921FDCu);  // 0070E178 mov ecx, [0x00921FDC]
    c.ecx = c.ecx + 0x744u;  // 0070E17E add ecx, 0x744
    W32(c.esp + 0x20u, c.ebx);  // 0070E184 mov [esp+0x20], ebx
    W32(c.esp + 0x18u, c.edi);  // 0070E188 mov [esp+0x18], edi
    CallAt(c, 0x00464380, 0x0070E191);  // 0070E18C call 0x00464380
    c.ecx = c.eax;  // 0070E191 mov ecx, eax
    CallAt(c, 0x004612F0, 0x0070E198);  // 0070E193 call 0x004612F0
    c.esi = c.eax;  // 0070E198 mov esi, eax
    if (R32(c.esi + 0x8u) <= 0x3u) {  // 0070E19E jnbe 0x0070E1AB
        Push(c, 0x7u);  // 0070E1A0 push 0x07
        Push(c, 0x4u);  // 0070E1A2 push 0x04
        c.ecx = c.esi;  // 0070E1A4 mov ecx, esi
        CallAt(c, 0x0045D480, 0x0070E1AB);  // 0070E1A6 call 0x0045D480
    }
    c.eax = R32(c.esi);  // 0070E1AB mov eax, [esi]
    c.edx = R32(0x8CBE64u);  // 0070E1AD mov edx, [0x008CBE64]
    c.eax = c.eax + 0xCu;  // 0070E1B3 add eax, 0x0C
    W32(c.eax, c.edx);  // 0070E1B6 mov [eax], edx
    c.eax = c.esp + 0x18u;  // 0070E1B8 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0070E1BC push eax
    c.ecx = c.esp + 0x14u;  // 0070E1BD lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0070E1C1 push ecx
    c.ecx = R32(0x921FDCu);  // 0070E1C2 mov ecx, [0x00921FDC]
    c.ecx = c.ecx + 0x744u;  // 0070E1C8 add ecx, 0x744
    W32(c.esp + 0x20u, c.ebx);  // 0070E1CE mov [esp+0x20], ebx
    W32(c.esp + 0x18u, c.edi);  // 0070E1D2 mov [esp+0x18], edi
    CallAt(c, 0x00464380, 0x0070E1DB);  // 0070E1D6 call 0x00464380
    c.ecx = c.eax;  // 0070E1DB mov ecx, eax
    CallAt(c, 0x004612F0, 0x0070E1E2);  // 0070E1DD call 0x004612F0
    c.esi = c.eax;  // 0070E1E2 mov esi, eax
    if (R32(c.esi + 0x8u) > 0x4u) {  // 0070E1E8 jbe 0x0070E1FF
        c.esi = R32(c.esi);  // 0070E1EA mov esi, [esi]
        c.edx = R32(0x8CBE70u);  // 0070E1EC mov edx, [0x008CBE70]
        c.esi = c.esi + 0x10u;  // 0070E1F2 add esi, 0x10
        c.edi = Pop(c);  // 0070E1F5 pop edi
        W32(c.esi, c.edx);  // 0070E1F6 mov [esi], edx
        c.esi = Pop(c);  // 0070E1F8 pop esi
        c.ebp = Pop(c);  // 0070E1F9 pop ebp
        c.ebx = Pop(c);  // 0070E1FA pop ebx
        c.esp = c.esp + 0x10u;  // 0070E1FB add esp, 0x10
        return Ret(c);  // 0070E1FE ret
    }
    Push(c, 0x8u);  // 0070E1FF push 0x08
    Push(c, 0x5u);  // 0070E201 push 0x05
    c.ecx = c.esi;  // 0070E203 mov ecx, esi
    CallAt(c, 0x0045D480, 0x0070E20A);  // 0070E205 call 0x0045D480
    c.esi = R32(c.esi);  // 0070E20A mov esi, [esi]
    c.eax = R32(0x8CBE70u);  // 0070E20C mov eax, [0x008CBE70]
    c.esi = c.esi + 0x10u;  // 0070E211 add esi, 0x10
    c.edi = Pop(c);  // 0070E214 pop edi
    W32(c.esi, c.eax);  // 0070E215 mov [esi], eax
    c.esi = Pop(c);  // 0070E217 pop esi
    c.ebp = Pop(c);  // 0070E218 pop ebp
    c.ebx = Pop(c);  // 0070E219 pop ebx
    c.esp = c.esp + 0x10u;  // 0070E21A add esp, 0x10
    return Ret(c);  // 0070E21D ret
}

}  // namespace
}  // namespace decomp

namespace decomp::exact {
using regs::R32, regs::W32, regs::R16, regs::W16, regs::R8, regs::W8, regs::F, regs::Push, regs::Pop, regs::CallAt, regs::Jump, regs::Ret,
    regs::LoadSS, regs::SetLow8, regs::SetHigh8, regs::SetLow16;
// LevelScript_mons1_AnimHandles_mons1_jeep_passenger_dummies (006D95A0): the animation handle for a hash (a search tree of compares)
static void LevelScript_mons1_AnimHandles_mons1_jeep_passenger_dummies(X86Context& c) {
    if (c.ecx <= 0x94CFE0DBu) {  // 006D95A6 jnbe 0x006D97BA
        if (c.ecx != 0x94CFE0DBu) {  // 006D95AC jz 0x006D979F
            if (c.ecx <= 0x56F12F26u) {  // 006D95B8 jnbe 0x006D96BF
                if (c.ecx != 0x56F12F26u) {  // 006D95BE jz 0x006D96A4
                    if (c.ecx <= 0x37F34A02u) {  // 006D95CA jnbe 0x006D965A
                        if (c.ecx != 0x37F34A02u) {  // 006D95D0 jz 0x006D963F
                            if (c.ecx != 0x1B5047FBu) {  // 006D95D8 jz 0x006D9624
                                if (c.ecx != 0x2233834Au) {  // 006D95E0 jz 0x006D9609
                                    if (c.ecx != 0x30ABD3EDu) goto loc_006D9969;  // 006D95E8 jnz 0x006D9969
                                    if (c.eax != 0) {  // 006D95F0 jz 0x006D9600
                                        c.ecx = R32(0x8CC008u);  // 006D95F2 mov ecx, [0x008CC008]
                                        W32(c.eax, c.ecx);  // 006D95F8 mov [eax], ecx
                                        c.eax = R32(0x8CC008u);  // 006D95FA mov eax, [0x008CC008]
                                        return Ret(c);  // 006D95FF ret
                                    }
                                    W32(0x8CC008u, c.edx);  // 006D9600 mov [0x008CC008], edx
                                    c.eax = c.edx;  // 006D9606 mov eax, edx
                                    return Ret(c);  // 006D9608 ret
                                }
                                if (c.eax != 0) {  // 006D960B jz 0x006D961B
                                    c.edx = R32(0x8CC044u);  // 006D960D mov edx, [0x008CC044]
                                    W32(c.eax, c.edx);  // 006D9613 mov [eax], edx
                                    c.eax = R32(0x8CC044u);  // 006D9615 mov eax, [0x008CC044]
                                    return Ret(c);  // 006D961A ret
                                }
                                W32(0x8CC044u, c.edx);  // 006D961B mov [0x008CC044], edx
                                c.eax = c.edx;  // 006D9621 mov eax, edx
                                return Ret(c);  // 006D9623 ret
                            }
                            if (c.eax != 0) {  // 006D9626 jz 0x006D9636
                                c.ecx = R32(0x8CBFF0u);  // 006D9628 mov ecx, [0x008CBFF0]
                                W32(c.eax, c.ecx);  // 006D962E mov [eax], ecx
                                c.eax = R32(0x8CBFF0u);  // 006D9630 mov eax, [0x008CBFF0]
                                return Ret(c);  // 006D9635 ret
                            }
                            W32(0x8CBFF0u, c.edx);  // 006D9636 mov [0x008CBFF0], edx
                            c.eax = c.edx;  // 006D963C mov eax, edx
                            return Ret(c);  // 006D963E ret
                        }
                        if (c.eax != 0) {  // 006D9641 jz 0x006D9651
                            c.edx = R32(0x8CC11Cu);  // 006D9643 mov edx, [0x008CC11C]
                            W32(c.eax, c.edx);  // 006D9649 mov [eax], edx
                            c.eax = R32(0x8CC11Cu);  // 006D964B mov eax, [0x008CC11C]
                            return Ret(c);  // 006D9650 ret
                        }
                        W32(0x8CC11Cu, c.edx);  // 006D9651 mov [0x008CC11C], edx
                        c.eax = c.edx;  // 006D9657 mov eax, edx
                        return Ret(c);  // 006D9659 ret
                    }
                    if (c.ecx != 0x3B116454u) {  // 006D9660 jz 0x006D9689
                        if (c.ecx != 0x4FBEAE8Au) goto loc_006D9969;  // 006D9668 jnz 0x006D9969
                        if (c.eax != 0) {  // 006D9670 jz 0x006D9680
                            c.ecx = R32(0x8CC05Cu);  // 006D9672 mov ecx, [0x008CC05C]
                            W32(c.eax, c.ecx);  // 006D9678 mov [eax], ecx
                            c.eax = R32(0x8CC05Cu);  // 006D967A mov eax, [0x008CC05C]
                            return Ret(c);  // 006D967F ret
                        }
                        W32(0x8CC05Cu, c.edx);  // 006D9680 mov [0x008CC05C], edx
                        c.eax = c.edx;  // 006D9686 mov eax, edx
                        return Ret(c);  // 006D9688 ret
                    }
                    if (c.eax != 0) {  // 006D968B jz 0x006D969B
                        c.edx = R32(0x8CC0B0u);  // 006D968D mov edx, [0x008CC0B0]
                        W32(c.eax, c.edx);  // 006D9693 mov [eax], edx
                        c.eax = R32(0x8CC0B0u);  // 006D9695 mov eax, [0x008CC0B0]
                        return Ret(c);  // 006D969A ret
                    }
                    W32(0x8CC0B0u, c.edx);  // 006D969B mov [0x008CC0B0], edx
                    c.eax = c.edx;  // 006D96A1 mov eax, edx
                    return Ret(c);  // 006D96A3 ret
                }
                if (c.eax != 0) {  // 006D96A6 jz 0x006D96B6
                    c.ecx = R32(0x8CC074u);  // 006D96A8 mov ecx, [0x008CC074]
                    W32(c.eax, c.ecx);  // 006D96AE mov [eax], ecx
                    c.eax = R32(0x8CC074u);  // 006D96B0 mov eax, [0x008CC074]
                    return Ret(c);  // 006D96B5 ret
                }
                W32(0x8CC074u, c.edx);  // 006D96B6 mov [0x008CC074], edx
                c.eax = c.edx;  // 006D96BC mov eax, edx
                return Ret(c);  // 006D96BE ret
            }
            if (c.ecx <= 0x67E53B3Du) {  // 006D96C5 jnbe 0x006D9755
                if (c.ecx != 0x67E53B3Du) {  // 006D96CB jz 0x006D973A
                    if (c.ecx != 0x6342660Cu) {  // 006D96D3 jz 0x006D971F
                        if (c.ecx != 0x634D660Cu) {  // 006D96DB jz 0x006D9704
                            if (c.ecx != 0x6788CCA2u) goto loc_006D9969;  // 006D96E3 jnz 0x006D9969
                            if (c.eax != 0) {  // 006D96EB jz 0x006D96FB
                                c.edx = R32(0x8CC08Cu);  // 006D96ED mov edx, [0x008CC08C]
                                W32(c.eax, c.edx);  // 006D96F3 mov [eax], edx
                                c.eax = R32(0x8CC08Cu);  // 006D96F5 mov eax, [0x008CC08C]
                                return Ret(c);  // 006D96FA ret
                            }
                            W32(0x8CC08Cu, c.edx);  // 006D96FB mov [0x008CC08C], edx
                            c.eax = c.edx;  // 006D9701 mov eax, edx
                            return Ret(c);  // 006D9703 ret
                        }
                        if (c.eax != 0) {  // 006D9706 jz 0x006D9716
                            c.ecx = R32(0x8CC0E0u);  // 006D9708 mov ecx, [0x008CC0E0]
                            W32(c.eax, c.ecx);  // 006D970E mov [eax], ecx
                            c.eax = R32(0x8CC0E0u);  // 006D9710 mov eax, [0x008CC0E0]
                            return Ret(c);  // 006D9715 ret
                        }
                        W32(0x8CC0E0u, c.edx);  // 006D9716 mov [0x008CC0E0], edx
                        c.eax = c.edx;  // 006D971C mov eax, edx
                        return Ret(c);  // 006D971E ret
                    }
                    if (c.eax != 0) {  // 006D9721 jz 0x006D9731
                        c.edx = R32(0x8CC104u);  // 006D9723 mov edx, [0x008CC104]
                        W32(c.eax, c.edx);  // 006D9729 mov [eax], edx
                        c.eax = R32(0x8CC104u);  // 006D972B mov eax, [0x008CC104]
                        return Ret(c);  // 006D9730 ret
                    }
                    W32(0x8CC104u, c.edx);  // 006D9731 mov [0x008CC104], edx
                    c.eax = c.edx;  // 006D9737 mov eax, edx
                    return Ret(c);  // 006D9739 ret
                }
                if (c.eax != 0) {  // 006D973C jz 0x006D974C
                    c.ecx = R32(0x8CC0A4u);  // 006D973E mov ecx, [0x008CC0A4]
                    W32(c.eax, c.ecx);  // 006D9744 mov [eax], ecx
                    c.eax = R32(0x8CC0A4u);  // 006D9746 mov eax, [0x008CC0A4]
                    return Ret(c);  // 006D974B ret
                }
                W32(0x8CC0A4u, c.edx);  // 006D974C mov [0x008CC0A4], edx
                c.eax = c.edx;  // 006D9752 mov eax, edx
                return Ret(c);  // 006D9754 ret
            }
            if (c.ecx != 0x6A08E477u) {  // 006D975B jz 0x006D9784
                if (c.ecx != 0x94CFE0D8u) goto loc_006D9969;  // 006D9763 jnz 0x006D9969
                if (c.eax != 0) {  // 006D976B jz 0x006D977B
                    c.edx = R32(0x8CC014u);  // 006D976D mov edx, [0x008CC014]
                    W32(c.eax, c.edx);  // 006D9773 mov [eax], edx
                    c.eax = R32(0x8CC014u);  // 006D9775 mov eax, [0x008CC014]
                    return Ret(c);  // 006D977A ret
                }
                W32(0x8CC014u, c.edx);  // 006D977B mov [0x008CC014], edx
                c.eax = c.edx;  // 006D9781 mov eax, edx
                return Ret(c);  // 006D9783 ret
            }
            if (c.eax != 0) {  // 006D9786 jz 0x006D9796
                c.ecx = R32(0x8CBFFCu);  // 006D9788 mov ecx, [0x008CBFFC]
                W32(c.eax, c.ecx);  // 006D978E mov [eax], ecx
                c.eax = R32(0x8CBFFCu);  // 006D9790 mov eax, [0x008CBFFC]
                return Ret(c);  // 006D9795 ret
            }
            W32(0x8CBFFCu, c.edx);  // 006D9796 mov [0x008CBFFC], edx
            c.eax = c.edx;  // 006D979C mov eax, edx
            return Ret(c);  // 006D979E ret
        }
        if (c.eax != 0) {  // 006D97A1 jz 0x006D97B1
            c.edx = R32(0x8CC020u);  // 006D97A3 mov edx, [0x008CC020]
            W32(c.eax, c.edx);  // 006D97A9 mov [eax], edx
            c.eax = R32(0x8CC020u);  // 006D97AB mov eax, [0x008CC020]
            return Ret(c);  // 006D97B0 ret
        }
        W32(0x8CC020u, c.edx);  // 006D97B1 mov [0x008CC020], edx
        c.eax = c.edx;  // 006D97B7 mov eax, edx
        return Ret(c);  // 006D97B9 ret
    }
    if (c.ecx <= 0xAD46D412u) {  // 006D97C0 jnbe 0x006D98C7
        if (c.ecx != 0xAD46D412u) {  // 006D97C6 jz 0x006D98AC
            if (c.ecx <= 0xA9B0C699u) {  // 006D97D2 jnbe 0x006D9862
                if (c.ecx != 0xA9B0C699u) {  // 006D97D8 jz 0x006D9847
                    if (c.ecx != 0xA1DA04FCu) {  // 006D97E0 jz 0x006D982C
                        if (c.ecx != 0xA7D36D69u) {  // 006D97E8 jz 0x006D9811
                            if (c.ecx != 0xA9B0C687u) goto loc_006D9969;  // 006D97F0 jnz 0x006D9969
                            if (c.eax != 0) {  // 006D97F8 jz 0x006D9808
                                c.ecx = R32(0x8CC0ECu);  // 006D97FA mov ecx, [0x008CC0EC]
                                W32(c.eax, c.ecx);  // 006D9800 mov [eax], ecx
                                c.eax = R32(0x8CC0ECu);  // 006D9802 mov eax, [0x008CC0EC]
                                return Ret(c);  // 006D9807 ret
                            }
                            W32(0x8CC0ECu, c.edx);  // 006D9808 mov [0x008CC0EC], edx
                            c.eax = c.edx;  // 006D980E mov eax, edx
                            return Ret(c);  // 006D9810 ret
                        }
                        if (c.eax != 0) {  // 006D9813 jz 0x006D9823
                            c.edx = R32(0x8CC080u);  // 006D9815 mov edx, [0x008CC080]
                            W32(c.eax, c.edx);  // 006D981B mov [eax], edx
                            c.eax = R32(0x8CC080u);  // 006D981D mov eax, [0x008CC080]
                            return Ret(c);  // 006D9822 ret
                        }
                        W32(0x8CC080u, c.edx);  // 006D9823 mov [0x008CC080], edx
                        c.eax = c.edx;  // 006D9829 mov eax, edx
                        return Ret(c);  // 006D982B ret
                    }
                    if (c.eax != 0) {  // 006D982E jz 0x006D983E
                        c.ecx = R32(0x8CC02Cu);  // 006D9830 mov ecx, [0x008CC02C]
                        W32(c.eax, c.ecx);  // 006D9836 mov [eax], ecx
                        c.eax = R32(0x8CC02Cu);  // 006D9838 mov eax, [0x008CC02C]
                        return Ret(c);  // 006D983D ret
                    }
                    W32(0x8CC02Cu, c.edx);  // 006D983E mov [0x008CC02C], edx
                    c.eax = c.edx;  // 006D9844 mov eax, edx
                    return Ret(c);  // 006D9846 ret
                }
                if (c.eax != 0) {  // 006D9849 jz 0x006D9859
                    c.edx = R32(0x8CC0C8u);  // 006D984B mov edx, [0x008CC0C8]
                    W32(c.eax, c.edx);  // 006D9851 mov [eax], edx
                    c.eax = R32(0x8CC0C8u);  // 006D9853 mov eax, [0x008CC0C8]
                    return Ret(c);  // 006D9858 ret
                }
                W32(0x8CC0C8u, c.edx);  // 006D9859 mov [0x008CC0C8], edx
                c.eax = c.edx;  // 006D985F mov eax, edx
                return Ret(c);  // 006D9861 ret
            }
            if (c.ecx != 0xA9C00901u) {  // 006D9868 jz 0x006D9891
                if (c.ecx != 0xAA0EB349u) goto loc_006D9969;  // 006D9870 jnz 0x006D9969
                if (c.eax != 0) {  // 006D9878 jz 0x006D9888
                    c.ecx = R32(0x8CC110u);  // 006D987A mov ecx, [0x008CC110]
                    W32(c.eax, c.ecx);  // 006D9880 mov [eax], ecx
                    c.eax = R32(0x8CC110u);  // 006D9882 mov eax, [0x008CC110]
                    return Ret(c);  // 006D9887 ret
                }
                W32(0x8CC110u, c.edx);  // 006D9888 mov [0x008CC110], edx
                c.eax = c.edx;  // 006D988E mov eax, edx
                return Ret(c);  // 006D9890 ret
            }
            if (c.eax != 0) {  // 006D9893 jz 0x006D98A3
                c.edx = R32(0x8CC0BCu);  // 006D9895 mov edx, [0x008CC0BC]
                W32(c.eax, c.edx);  // 006D989B mov [eax], edx
                c.eax = R32(0x8CC0BCu);  // 006D989D mov eax, [0x008CC0BC]
                return Ret(c);  // 006D98A2 ret
            }
            W32(0x8CC0BCu, c.edx);  // 006D98A3 mov [0x008CC0BC], edx
            c.eax = c.edx;  // 006D98A9 mov eax, edx
            return Ret(c);  // 006D98AB ret
        }
        if (c.eax != 0) {  // 006D98AE jz 0x006D98BE
            c.ecx = R32(0x8CBFE4u);  // 006D98B0 mov ecx, [0x008CBFE4]
            W32(c.eax, c.ecx);  // 006D98B6 mov [eax], ecx
            c.eax = R32(0x8CBFE4u);  // 006D98B8 mov eax, [0x008CBFE4]
            return Ret(c);  // 006D98BD ret
        }
        W32(0x8CBFE4u, c.edx);  // 006D98BE mov [0x008CBFE4], edx
        c.eax = c.edx;  // 006D98C4 mov eax, edx
        return Ret(c);  // 006D98C6 ret
    }
    if (c.ecx <= 0xF113EFA8u) {  // 006D98CD jnbe 0x006D9959
        if (c.ecx != 0xF113EFA8u) {  // 006D98D3 jz 0x006D993E
            if (c.ecx != 0xC31A13E8u) {  // 006D98DB jz 0x006D9923
                if (c.ecx != 0xC31A6BE8u) {  // 006D98E3 jz 0x006D9908
                    if (c.ecx != 0xF1119CC2u) goto loc_006D9969;  // 006D98EB jnz 0x006D9969
                    if (c.eax != 0) {  // 006D98EF jz 0x006D98FF
                        c.edx = R32(0x8CC038u);  // 006D98F1 mov edx, [0x008CC038]
                        W32(c.eax, c.edx);  // 006D98F7 mov [eax], edx
                        c.eax = R32(0x8CC038u);  // 006D98F9 mov eax, [0x008CC038]
                        return Ret(c);  // 006D98FE ret
                    }
                    W32(0x8CC038u, c.edx);  // 006D98FF mov [0x008CC038], edx
                    c.eax = c.edx;  // 006D9905 mov eax, edx
                    return Ret(c);  // 006D9907 ret
                }
                if (c.eax != 0) {  // 006D990A jz 0x006D991A
                    c.ecx = R32(0x8CC0D4u);  // 006D990C mov ecx, [0x008CC0D4]
                    W32(c.eax, c.ecx);  // 006D9912 mov [eax], ecx
                    c.eax = R32(0x8CC0D4u);  // 006D9914 mov eax, [0x008CC0D4]
                    return Ret(c);  // 006D9919 ret
                }
                W32(0x8CC0D4u, c.edx);  // 006D991A mov [0x008CC0D4], edx
                c.eax = c.edx;  // 006D9920 mov eax, edx
                return Ret(c);  // 006D9922 ret
            }
            if (c.eax != 0) {  // 006D9925 jz 0x006D9935
                c.edx = R32(0x8CC0F8u);  // 006D9927 mov edx, [0x008CC0F8]
                W32(c.eax, c.edx);  // 006D992D mov [eax], edx
                c.eax = R32(0x8CC0F8u);  // 006D992F mov eax, [0x008CC0F8]
                return Ret(c);  // 006D9934 ret
            }
            W32(0x8CC0F8u, c.edx);  // 006D9935 mov [0x008CC0F8], edx
            c.eax = c.edx;  // 006D993B mov eax, edx
            return Ret(c);  // 006D993D ret
        }
        if (c.eax != 0) {  // 006D9940 jz 0x006D9950
            c.ecx = R32(0x8CC050u);  // 006D9942 mov ecx, [0x008CC050]
            W32(c.eax, c.ecx);  // 006D9948 mov [eax], ecx
            c.eax = R32(0x8CC050u);  // 006D994A mov eax, [0x008CC050]
            return Ret(c);  // 006D994F ret
        }
        W32(0x8CC050u, c.edx);  // 006D9950 mov [0x008CC050], edx
        c.eax = c.edx;  // 006D9956 mov eax, edx
        return Ret(c);  // 006D9958 ret
    }
    if (c.ecx == 0xF1198F58u) goto loc_006D9987;  // 006D995F jz 0x006D9987
    if (c.ecx == 0xF7D5CA5Du) goto loc_006D996C;  // 006D9967 jz 0x006D996C
loc_006D9969:
    c.eax = 0u;  // 006D9969 xor eax, eax
    return Ret(c);  // 006D996B ret
loc_006D996C:
    if (c.eax != 0) {  // 006D996E jz 0x006D997E
        c.edx = R32(0x8CC068u);  // 006D9970 mov edx, [0x008CC068]
        W32(c.eax, c.edx);  // 006D9976 mov [eax], edx
        c.eax = R32(0x8CC068u);  // 006D9978 mov eax, [0x008CC068]
        return Ret(c);  // 006D997D ret
    }
    W32(0x8CC068u, c.edx);  // 006D997E mov [0x008CC068], edx
    c.eax = c.edx;  // 006D9984 mov eax, edx
    return Ret(c);  // 006D9986 ret
loc_006D9987:
    if (c.eax != 0) {  // 006D9989 jz 0x006D9999
        c.ecx = R32(0x8CC098u);  // 006D998B mov ecx, [0x008CC098]
        W32(c.eax, c.ecx);  // 006D9991 mov [eax], ecx
        c.eax = R32(0x8CC098u);  // 006D9993 mov eax, [0x008CC098]
        return Ret(c);  // 006D9998 ret
    }
    W32(0x8CC098u, c.edx);  // 006D9999 mov [0x008CC098], edx
    c.eax = c.edx;  // 006D999F mov eax, edx
    return Ret(c);  // 006D99A1 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(006D95A0) { decomp::exact::LevelScript_mons1_AnimHandles_mons1_jeep_passenger_dummies(ctx); }
DECOMP_FUNC(006F05E0) { decomp::BroLvl_mons1_Event6MillWave3Tank(ctx); }
DECOMP_FUNC(006F7BED) { decomp::BroLvl_mons1_Event3ReactionDialogueTail(ctx); }
DECOMP_FUNC(00722A30) { decomp::BroLvl_mons1_ArtilleryDirtGarbage(ctx); }
DECOMP_FUNC(00732600) { decomp::BroLvl_mons1_Event4JeepCrash(ctx); }
DECOMP_FUNC(0070DE00) { decomp::BroLvl_piano_lupo_SetupDrones_MONS1(ctx); }
