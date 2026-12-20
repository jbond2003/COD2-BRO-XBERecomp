// script / TUNISIA mission section, agent 1 round 69: tunisia level script functions (one per code shape; the functions of
// the same shape elsewhere are generated from these), drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes, SEH frames
// and return addresses as the game.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// BroLvl_tunisia_HandleEarlyEventGroups (004C27E0): the texts event5_m13_attack, event3_alliedinfantry, event3_flakguns, tankjack_guys, event4_tanks, event3_cleanuptarget, event4_justincase1, event4_justincase2, event5_justincase; calls ScriptString_FromText, Scr_GetArgStrings, ScriptString_Release, DynArray_Resize, Scr_Free; the script interface's 0x922540; a loop; an SEH frame
void BroLvl_tunisia_HandleEarlyEventGroups(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 004C27E0 push 0xFFFFFFFF
    Push(c, 0x344273u);  // 004C27E2 push 0x344273
    c.eax = R32(c.fs_base);  // 004C27E7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004C27ED push eax
    W32(c.fs_base, c.esp);  // 004C27EE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 004C27F5 sub esp, 0x10
    Push(c, c.ebx);  // 004C27F8 push ebx
    c.ebx = 0u;  // 004C27F9 xor ebx, ebx
    Push(c, c.esi);  // 004C27FB push esi
    W32(c.esp + 0xCu, c.ebx);  // 004C27FC mov [esp+0x0C], ebx
    W32(c.esp + 0x10u, c.ebx);  // 004C2800 mov [esp+0x10], ebx
    W32(c.esp + 0x14u, c.ebx);  // 004C2804 mov [esp+0x14], ebx
    Push(c, 0x7FE3D4u);  // 004C2808 push 0x7FE3D4
    c.ecx = c.esp + 0xCu;  // 004C280D lea ecx, [esp+0x0C]
    W32(c.esp + 0x24u, c.ebx);  // 004C2811 mov [esp+0x24], ebx
    CallAt(c, 0x0011EB50, 0x004C281A);  // 004C2815 call 0x0011EB50
    Push(c, c.ebx);  // 004C281A push ebx
    c.ecx = c.esp + 0x10u;  // 004C281B lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004C281F push ecx
    c.eax = 0x2D36ED4Eu;  // 004C2820 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 004C2825 push eax
    c.edx = c.esp + 0x14u;  // 004C2826 lea edx, [esp+0x14]
    Push(c, c.edx);  // 004C282A push edx
    W8(c.esp + 0x30u, uint8_t(0x1u));  // 004C282B mov byte ptr [esp+0x30], 0x01
    CallAt(c, 0x0011F5D0, 0x004C2835);  // 004C2830 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 004C2835 add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 004C2838 lea ecx, [esp+0x08]
    W8(c.esp + 0x20u, uint8_t((c.ebx & 0xFF)));  // 004C283C mov byte ptr [esp+0x20], bl
    CallAt(c, 0x0011D640, 0x004C2845);  // 004C2840 call 0x0011D640
    c.ecx = R32(c.esp + 0x14u);  // 004C2845 mov ecx, [esp+0x14]
    c.eax = 0u;  // 004C2849 xor eax, eax
    c.esi = 0u;  // 004C284B xor esi, esi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 004C284F setnle al
    if (c.eax == c.ebx) goto loc_004C2897;  // 004C2854 jz 0x004C2897
loc_004C2856:
    if (c.esi < c.ecx) {  // 004C2858 jnb 0x004C2863
        c.eax = R32(c.esp + 0xCu);  // 004C285A mov eax, [esp+0x0C]
        c.eax = c.eax + c.esi * 4;  // 004C285E lea eax, [eax+esi*4]
        goto loc_004C287B;  // 004C2861 jmp 0x004C287B
    }
    c.eax = c.esi + 0x1u;  // 004C2863 lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 004C2866 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 004C2869 push ecx
    Push(c, c.eax);  // 004C286A push eax
    c.ecx = c.esp + 0x14u;  // 004C286B lea ecx, [esp+0x14]
    CallAt(c, 0x00015A90, 0x004C2874);  // 004C286F call 0x00015A90
    c.edx = R32(c.esp + 0xCu);  // 004C2874 mov edx, [esp+0x0C]
    c.eax = c.edx + c.esi * 4;  // 004C2878 lea eax, [edx+esi*4]
loc_004C287B:
    c.eax = R32(c.eax);  // 004C287B mov eax, [eax]
    Push(c, c.eax);  // 004C287D push eax
    CallAt(c, R32(0x922540u), 0x004C2884);  // 004C287E call [0x00922540]
    c.ecx = R32(c.esp + 0x18u);  // 004C2884 mov ecx, [esp+0x18]
    c.esp = c.esp + 0x4u;  // 004C2888 add esp, 0x04
    c.esi = c.esi + 1u;  // 004C288B inc esi
    c.eax = 0u;  // 004C288C xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 004C2890 setl al
    if (c.eax != c.ebx) goto loc_004C2856;  // 004C2895 jnz 0x004C2856
loc_004C2897:
    Push(c, 0x7FE3BCu);  // 004C2897 push 0x7FE3BC
    c.ecx = c.esp + 0xCu;  // 004C289C lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x004C28A5);  // 004C28A0 call 0x0011EB50
    Push(c, c.ebx);  // 004C28A5 push ebx
    c.ecx = c.esp + 0x10u;  // 004C28A6 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004C28AA push ecx
    c.eax = 0x2D36ED4Eu;  // 004C28AB mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 004C28B0 push eax
    c.edx = c.esp + 0x14u;  // 004C28B1 lea edx, [esp+0x14]
    Push(c, c.edx);  // 004C28B5 push edx
    W8(c.esp + 0x30u, uint8_t(0x2u));  // 004C28B6 mov byte ptr [esp+0x30], 0x02
    CallAt(c, 0x0011F5D0, 0x004C28C0);  // 004C28BB call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 004C28C0 add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 004C28C3 lea ecx, [esp+0x08]
    W8(c.esp + 0x20u, uint8_t((c.ebx & 0xFF)));  // 004C28C7 mov byte ptr [esp+0x20], bl
    CallAt(c, 0x0011D640, 0x004C28D0);  // 004C28CB call 0x0011D640
    c.ecx = R32(c.esp + 0x14u);  // 004C28D0 mov ecx, [esp+0x14]
    c.eax = 0u;  // 004C28D4 xor eax, eax
    c.esi = 0u;  // 004C28D6 xor esi, esi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 004C28DA setnle al
    if (c.eax == c.ebx) goto loc_004C2922;  // 004C28DF jz 0x004C2922
loc_004C28E1:
    if (c.esi < c.ecx) {  // 004C28E3 jnb 0x004C28EE
        c.eax = R32(c.esp + 0xCu);  // 004C28E5 mov eax, [esp+0x0C]
        c.eax = c.eax + c.esi * 4;  // 004C28E9 lea eax, [eax+esi*4]
        goto loc_004C2906;  // 004C28EC jmp 0x004C2906
    }
    c.eax = c.esi + 0x1u;  // 004C28EE lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 004C28F1 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 004C28F4 push ecx
    Push(c, c.eax);  // 004C28F5 push eax
    c.ecx = c.esp + 0x14u;  // 004C28F6 lea ecx, [esp+0x14]
    CallAt(c, 0x00015A90, 0x004C28FF);  // 004C28FA call 0x00015A90
    c.edx = R32(c.esp + 0xCu);  // 004C28FF mov edx, [esp+0x0C]
    c.eax = c.edx + c.esi * 4;  // 004C2903 lea eax, [edx+esi*4]
loc_004C2906:
    c.eax = R32(c.eax);  // 004C2906 mov eax, [eax]
    Push(c, c.eax);  // 004C2908 push eax
    CallAt(c, R32(0x922540u), 0x004C290F);  // 004C2909 call [0x00922540]
    c.ecx = R32(c.esp + 0x18u);  // 004C290F mov ecx, [esp+0x18]
    c.esp = c.esp + 0x4u;  // 004C2913 add esp, 0x04
    c.esi = c.esi + 1u;  // 004C2916 inc esi
    c.eax = 0u;  // 004C2917 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 004C291B setl al
    if (c.eax != c.ebx) goto loc_004C28E1;  // 004C2920 jnz 0x004C28E1
loc_004C2922:
    Push(c, 0x7FE3ACu);  // 004C2922 push 0x7FE3AC
    c.ecx = c.esp + 0xCu;  // 004C2927 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x004C2930);  // 004C292B call 0x0011EB50
    Push(c, c.ebx);  // 004C2930 push ebx
    c.ecx = c.esp + 0x10u;  // 004C2931 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004C2935 push ecx
    c.eax = 0x2D36ED4Eu;  // 004C2936 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 004C293B push eax
    c.edx = c.esp + 0x14u;  // 004C293C lea edx, [esp+0x14]
    Push(c, c.edx);  // 004C2940 push edx
    W8(c.esp + 0x30u, uint8_t(0x3u));  // 004C2941 mov byte ptr [esp+0x30], 0x03
    CallAt(c, 0x0011F5D0, 0x004C294B);  // 004C2946 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 004C294B add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 004C294E lea ecx, [esp+0x08]
    W8(c.esp + 0x20u, uint8_t((c.ebx & 0xFF)));  // 004C2952 mov byte ptr [esp+0x20], bl
    CallAt(c, 0x0011D640, 0x004C295B);  // 004C2956 call 0x0011D640
    c.ecx = R32(c.esp + 0x14u);  // 004C295B mov ecx, [esp+0x14]
    c.eax = 0u;  // 004C295F xor eax, eax
    c.esi = 0u;  // 004C2961 xor esi, esi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 004C2965 setnle al
    if (c.eax == c.ebx) goto loc_004C29B1;  // 004C296A jz 0x004C29B1
    c.esp = c.esp;  // 004C296C lea esp, [esp]
loc_004C2970:
    if (c.esi < c.ecx) {  // 004C2972 jnb 0x004C297D
        c.eax = R32(c.esp + 0xCu);  // 004C2974 mov eax, [esp+0x0C]
        c.eax = c.eax + c.esi * 4;  // 004C2978 lea eax, [eax+esi*4]
        goto loc_004C2995;  // 004C297B jmp 0x004C2995
    }
    c.eax = c.esi + 0x1u;  // 004C297D lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 004C2980 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 004C2983 push ecx
    Push(c, c.eax);  // 004C2984 push eax
    c.ecx = c.esp + 0x14u;  // 004C2985 lea ecx, [esp+0x14]
    CallAt(c, 0x00015A90, 0x004C298E);  // 004C2989 call 0x00015A90
    c.edx = R32(c.esp + 0xCu);  // 004C298E mov edx, [esp+0x0C]
    c.eax = c.edx + c.esi * 4;  // 004C2992 lea eax, [edx+esi*4]
loc_004C2995:
    c.eax = R32(c.eax);  // 004C2995 mov eax, [eax]
    Push(c, c.eax);  // 004C2997 push eax
    CallAt(c, R32(0x922540u), 0x004C299E);  // 004C2998 call [0x00922540]
    c.ecx = R32(c.esp + 0x18u);  // 004C299E mov ecx, [esp+0x18]
    c.esp = c.esp + 0x4u;  // 004C29A2 add esp, 0x04
    c.esi = c.esi + 1u;  // 004C29A5 inc esi
    c.eax = 0u;  // 004C29A6 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 004C29AA setl al
    if (c.eax != c.ebx) goto loc_004C2970;  // 004C29AF jnz 0x004C2970
loc_004C29B1:
    Push(c, 0x7FE110u);  // 004C29B1 push 0x7FE110
    c.ecx = c.esp + 0xCu;  // 004C29B6 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x004C29BF);  // 004C29BA call 0x0011EB50
    Push(c, c.ebx);  // 004C29BF push ebx
    c.ecx = c.esp + 0x10u;  // 004C29C0 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004C29C4 push ecx
    c.eax = 0x2D36ED4Eu;  // 004C29C5 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 004C29CA push eax
    c.edx = c.esp + 0x14u;  // 004C29CB lea edx, [esp+0x14]
    Push(c, c.edx);  // 004C29CF push edx
    W8(c.esp + 0x30u, uint8_t(0x4u));  // 004C29D0 mov byte ptr [esp+0x30], 0x04
    CallAt(c, 0x0011F5D0, 0x004C29DA);  // 004C29D5 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 004C29DA add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 004C29DD lea ecx, [esp+0x08]
    W8(c.esp + 0x20u, uint8_t((c.ebx & 0xFF)));  // 004C29E1 mov byte ptr [esp+0x20], bl
    CallAt(c, 0x0011D640, 0x004C29EA);  // 004C29E5 call 0x0011D640
    c.ecx = R32(c.esp + 0x14u);  // 004C29EA mov ecx, [esp+0x14]
    c.eax = 0u;  // 004C29EE xor eax, eax
    c.esi = 0u;  // 004C29F0 xor esi, esi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 004C29F4 setnle al
    if (c.eax == c.ebx) goto loc_004C2A41;  // 004C29F9 jz 0x004C2A41
    goto loc_004C2A00;  // 004C29FB jmp 0x004C2A00
loc_004C2A00:
    if (c.esi < c.ecx) {  // 004C2A02 jnb 0x004C2A0D
        c.eax = R32(c.esp + 0xCu);  // 004C2A04 mov eax, [esp+0x0C]
        c.eax = c.eax + c.esi * 4;  // 004C2A08 lea eax, [eax+esi*4]
        goto loc_004C2A25;  // 004C2A0B jmp 0x004C2A25
    }
    c.eax = c.esi + 0x1u;  // 004C2A0D lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 004C2A10 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 004C2A13 push ecx
    Push(c, c.eax);  // 004C2A14 push eax
    c.ecx = c.esp + 0x14u;  // 004C2A15 lea ecx, [esp+0x14]
    CallAt(c, 0x00015A90, 0x004C2A1E);  // 004C2A19 call 0x00015A90
    c.edx = R32(c.esp + 0xCu);  // 004C2A1E mov edx, [esp+0x0C]
    c.eax = c.edx + c.esi * 4;  // 004C2A22 lea eax, [edx+esi*4]
loc_004C2A25:
    c.eax = R32(c.eax);  // 004C2A25 mov eax, [eax]
    Push(c, c.eax);  // 004C2A27 push eax
    CallAt(c, R32(0x922540u), 0x004C2A2E);  // 004C2A28 call [0x00922540]
    c.ecx = R32(c.esp + 0x18u);  // 004C2A2E mov ecx, [esp+0x18]
    c.esp = c.esp + 0x4u;  // 004C2A32 add esp, 0x04
    c.esi = c.esi + 1u;  // 004C2A35 inc esi
    c.eax = 0u;  // 004C2A36 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 004C2A3A setl al
    if (c.eax != c.ebx) goto loc_004C2A00;  // 004C2A3F jnz 0x004C2A00
loc_004C2A41:
    Push(c, 0x7FE39Cu);  // 004C2A41 push 0x7FE39C
    c.ecx = c.esp + 0xCu;  // 004C2A46 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x004C2A4F);  // 004C2A4A call 0x0011EB50
    Push(c, c.ebx);  // 004C2A4F push ebx
    c.ecx = c.esp + 0x10u;  // 004C2A50 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004C2A54 push ecx
    c.eax = 0x2D36ED4Eu;  // 004C2A55 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 004C2A5A push eax
    c.edx = c.esp + 0x14u;  // 004C2A5B lea edx, [esp+0x14]
    Push(c, c.edx);  // 004C2A5F push edx
    W8(c.esp + 0x30u, uint8_t(0x5u));  // 004C2A60 mov byte ptr [esp+0x30], 0x05
    CallAt(c, 0x0011F5D0, 0x004C2A6A);  // 004C2A65 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 004C2A6A add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 004C2A6D lea ecx, [esp+0x08]
    W8(c.esp + 0x20u, uint8_t((c.ebx & 0xFF)));  // 004C2A71 mov byte ptr [esp+0x20], bl
    CallAt(c, 0x0011D640, 0x004C2A7A);  // 004C2A75 call 0x0011D640
    c.ecx = R32(c.esp + 0x14u);  // 004C2A7A mov ecx, [esp+0x14]
    c.eax = 0u;  // 004C2A7E xor eax, eax
    c.esi = 0u;  // 004C2A80 xor esi, esi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 004C2A84 setnle al
    if (c.eax == c.ebx) goto loc_004C2AD1;  // 004C2A89 jz 0x004C2AD1
    goto loc_004C2A90;  // 004C2A8B jmp 0x004C2A90
loc_004C2A90:
    if (c.esi < c.ecx) {  // 004C2A92 jnb 0x004C2A9D
        c.eax = R32(c.esp + 0xCu);  // 004C2A94 mov eax, [esp+0x0C]
        c.eax = c.eax + c.esi * 4;  // 004C2A98 lea eax, [eax+esi*4]
        goto loc_004C2AB5;  // 004C2A9B jmp 0x004C2AB5
    }
    c.eax = c.esi + 0x1u;  // 004C2A9D lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 004C2AA0 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 004C2AA3 push ecx
    Push(c, c.eax);  // 004C2AA4 push eax
    c.ecx = c.esp + 0x14u;  // 004C2AA5 lea ecx, [esp+0x14]
    CallAt(c, 0x00015A90, 0x004C2AAE);  // 004C2AA9 call 0x00015A90
    c.edx = R32(c.esp + 0xCu);  // 004C2AAE mov edx, [esp+0x0C]
    c.eax = c.edx + c.esi * 4;  // 004C2AB2 lea eax, [edx+esi*4]
loc_004C2AB5:
    c.eax = R32(c.eax);  // 004C2AB5 mov eax, [eax]
    Push(c, c.eax);  // 004C2AB7 push eax
    CallAt(c, R32(0x922540u), 0x004C2ABE);  // 004C2AB8 call [0x00922540]
    c.ecx = R32(c.esp + 0x18u);  // 004C2ABE mov ecx, [esp+0x18]
    c.esp = c.esp + 0x4u;  // 004C2AC2 add esp, 0x04
    c.esi = c.esi + 1u;  // 004C2AC5 inc esi
    c.eax = 0u;  // 004C2AC6 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 004C2ACA setl al
    if (c.eax != c.ebx) goto loc_004C2A90;  // 004C2ACF jnz 0x004C2A90
loc_004C2AD1:
    Push(c, 0x7FE384u);  // 004C2AD1 push 0x7FE384
    c.ecx = c.esp + 0xCu;  // 004C2AD6 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x004C2ADF);  // 004C2ADA call 0x0011EB50
    Push(c, c.ebx);  // 004C2ADF push ebx
    c.ecx = c.esp + 0x10u;  // 004C2AE0 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004C2AE4 push ecx
    c.eax = 0xD786B4Cu;  // 004C2AE5 mov eax, 0xD786B4C
    Push(c, c.eax);  // 004C2AEA push eax
    c.edx = c.esp + 0x14u;  // 004C2AEB lea edx, [esp+0x14]
    Push(c, c.edx);  // 004C2AEF push edx
    W8(c.esp + 0x30u, uint8_t(0x6u));  // 004C2AF0 mov byte ptr [esp+0x30], 0x06
    CallAt(c, 0x0011F5D0, 0x004C2AFA);  // 004C2AF5 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 004C2AFA add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 004C2AFD lea ecx, [esp+0x08]
    W8(c.esp + 0x20u, uint8_t((c.ebx & 0xFF)));  // 004C2B01 mov byte ptr [esp+0x20], bl
    CallAt(c, 0x0011D640, 0x004C2B0A);  // 004C2B05 call 0x0011D640
    c.ecx = R32(c.esp + 0x14u);  // 004C2B0A mov ecx, [esp+0x14]
    c.eax = 0u;  // 004C2B0E xor eax, eax
    c.esi = 0u;  // 004C2B10 xor esi, esi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 004C2B14 setnle al
    if (c.eax == c.ebx) goto loc_004C2B61;  // 004C2B19 jz 0x004C2B61
    goto loc_004C2B20;  // 004C2B1B jmp 0x004C2B20
loc_004C2B20:
    if (c.esi < c.ecx) {  // 004C2B22 jnb 0x004C2B2D
        c.eax = R32(c.esp + 0xCu);  // 004C2B24 mov eax, [esp+0x0C]
        c.eax = c.eax + c.esi * 4;  // 004C2B28 lea eax, [eax+esi*4]
        goto loc_004C2B45;  // 004C2B2B jmp 0x004C2B45
    }
    c.eax = c.esi + 0x1u;  // 004C2B2D lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 004C2B30 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 004C2B33 push ecx
    Push(c, c.eax);  // 004C2B34 push eax
    c.ecx = c.esp + 0x14u;  // 004C2B35 lea ecx, [esp+0x14]
    CallAt(c, 0x00015A90, 0x004C2B3E);  // 004C2B39 call 0x00015A90
    c.edx = R32(c.esp + 0xCu);  // 004C2B3E mov edx, [esp+0x0C]
    c.eax = c.edx + c.esi * 4;  // 004C2B42 lea eax, [edx+esi*4]
loc_004C2B45:
    c.eax = R32(c.eax);  // 004C2B45 mov eax, [eax]
    Push(c, c.eax);  // 004C2B47 push eax
    CallAt(c, R32(0x922540u), 0x004C2B4E);  // 004C2B48 call [0x00922540]
    c.ecx = R32(c.esp + 0x18u);  // 004C2B4E mov ecx, [esp+0x18]
    c.esp = c.esp + 0x4u;  // 004C2B52 add esp, 0x04
    c.esi = c.esi + 1u;  // 004C2B55 inc esi
    c.eax = 0u;  // 004C2B56 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 004C2B5A setl al
    if (c.eax != c.ebx) goto loc_004C2B20;  // 004C2B5F jnz 0x004C2B20
loc_004C2B61:
    Push(c, 0x7FE370u);  // 004C2B61 push 0x7FE370
    c.ecx = c.esp + 0xCu;  // 004C2B66 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x004C2B6F);  // 004C2B6A call 0x0011EB50
    Push(c, c.ebx);  // 004C2B6F push ebx
    c.ecx = c.esp + 0x10u;  // 004C2B70 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004C2B74 push ecx
    c.eax = 0xD786B4Cu;  // 004C2B75 mov eax, 0xD786B4C
    Push(c, c.eax);  // 004C2B7A push eax
    c.edx = c.esp + 0x14u;  // 004C2B7B lea edx, [esp+0x14]
    Push(c, c.edx);  // 004C2B7F push edx
    W8(c.esp + 0x30u, uint8_t(0x7u));  // 004C2B80 mov byte ptr [esp+0x30], 0x07
    CallAt(c, 0x0011F5D0, 0x004C2B8A);  // 004C2B85 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 004C2B8A add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 004C2B8D lea ecx, [esp+0x08]
    W8(c.esp + 0x20u, uint8_t((c.ebx & 0xFF)));  // 004C2B91 mov byte ptr [esp+0x20], bl
    CallAt(c, 0x0011D640, 0x004C2B9A);  // 004C2B95 call 0x0011D640
    c.ecx = R32(c.esp + 0x14u);  // 004C2B9A mov ecx, [esp+0x14]
    c.eax = 0u;  // 004C2B9E xor eax, eax
    c.esi = 0u;  // 004C2BA0 xor esi, esi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 004C2BA4 setnle al
    if (c.eax == c.ebx) goto loc_004C2BF1;  // 004C2BA9 jz 0x004C2BF1
    goto loc_004C2BB0;  // 004C2BAB jmp 0x004C2BB0
loc_004C2BB0:
    if (c.esi < c.ecx) {  // 004C2BB2 jnb 0x004C2BBD
        c.eax = R32(c.esp + 0xCu);  // 004C2BB4 mov eax, [esp+0x0C]
        c.eax = c.eax + c.esi * 4;  // 004C2BB8 lea eax, [eax+esi*4]
        goto loc_004C2BD5;  // 004C2BBB jmp 0x004C2BD5
    }
    c.eax = c.esi + 0x1u;  // 004C2BBD lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 004C2BC0 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 004C2BC3 push ecx
    Push(c, c.eax);  // 004C2BC4 push eax
    c.ecx = c.esp + 0x14u;  // 004C2BC5 lea ecx, [esp+0x14]
    CallAt(c, 0x00015A90, 0x004C2BCE);  // 004C2BC9 call 0x00015A90
    c.edx = R32(c.esp + 0xCu);  // 004C2BCE mov edx, [esp+0x0C]
    c.eax = c.edx + c.esi * 4;  // 004C2BD2 lea eax, [edx+esi*4]
loc_004C2BD5:
    c.eax = R32(c.eax);  // 004C2BD5 mov eax, [eax]
    Push(c, c.eax);  // 004C2BD7 push eax
    CallAt(c, R32(0x922540u), 0x004C2BDE);  // 004C2BD8 call [0x00922540]
    c.ecx = R32(c.esp + 0x18u);  // 004C2BDE mov ecx, [esp+0x18]
    c.esp = c.esp + 0x4u;  // 004C2BE2 add esp, 0x04
    c.esi = c.esi + 1u;  // 004C2BE5 inc esi
    c.eax = 0u;  // 004C2BE6 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 004C2BEA setl al
    if (c.eax != c.ebx) goto loc_004C2BB0;  // 004C2BEF jnz 0x004C2BB0
loc_004C2BF1:
    Push(c, 0x7FE35Cu);  // 004C2BF1 push 0x7FE35C
    c.ecx = c.esp + 0xCu;  // 004C2BF6 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x004C2BFF);  // 004C2BFA call 0x0011EB50
    Push(c, c.ebx);  // 004C2BFF push ebx
    c.ecx = c.esp + 0x10u;  // 004C2C00 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004C2C04 push ecx
    c.eax = 0xD786B4Cu;  // 004C2C05 mov eax, 0xD786B4C
    Push(c, c.eax);  // 004C2C0A push eax
    c.edx = c.esp + 0x14u;  // 004C2C0B lea edx, [esp+0x14]
    Push(c, c.edx);  // 004C2C0F push edx
    W8(c.esp + 0x30u, uint8_t(0x8u));  // 004C2C10 mov byte ptr [esp+0x30], 0x08
    CallAt(c, 0x0011F5D0, 0x004C2C1A);  // 004C2C15 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 004C2C1A add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 004C2C1D lea ecx, [esp+0x08]
    W8(c.esp + 0x20u, uint8_t((c.ebx & 0xFF)));  // 004C2C21 mov byte ptr [esp+0x20], bl
    CallAt(c, 0x0011D640, 0x004C2C2A);  // 004C2C25 call 0x0011D640
    c.ecx = R32(c.esp + 0x14u);  // 004C2C2A mov ecx, [esp+0x14]
    c.eax = 0u;  // 004C2C2E xor eax, eax
    c.esi = 0u;  // 004C2C30 xor esi, esi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 004C2C34 setnle al
    if (c.eax == c.ebx) goto loc_004C2C81;  // 004C2C39 jz 0x004C2C81
    goto loc_004C2C40;  // 004C2C3B jmp 0x004C2C40
loc_004C2C40:
    if (c.esi < c.ecx) {  // 004C2C42 jnb 0x004C2C4D
        c.eax = R32(c.esp + 0xCu);  // 004C2C44 mov eax, [esp+0x0C]
        c.eax = c.eax + c.esi * 4;  // 004C2C48 lea eax, [eax+esi*4]
        goto loc_004C2C65;  // 004C2C4B jmp 0x004C2C65
    }
    c.eax = c.esi + 0x1u;  // 004C2C4D lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 004C2C50 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 004C2C53 push ecx
    Push(c, c.eax);  // 004C2C54 push eax
    c.ecx = c.esp + 0x14u;  // 004C2C55 lea ecx, [esp+0x14]
    CallAt(c, 0x00015A90, 0x004C2C5E);  // 004C2C59 call 0x00015A90
    c.edx = R32(c.esp + 0xCu);  // 004C2C5E mov edx, [esp+0x0C]
    c.eax = c.edx + c.esi * 4;  // 004C2C62 lea eax, [edx+esi*4]
loc_004C2C65:
    c.eax = R32(c.eax);  // 004C2C65 mov eax, [eax]
    Push(c, c.eax);  // 004C2C67 push eax
    CallAt(c, R32(0x922540u), 0x004C2C6E);  // 004C2C68 call [0x00922540]
    c.ecx = R32(c.esp + 0x18u);  // 004C2C6E mov ecx, [esp+0x18]
    c.esp = c.esp + 0x4u;  // 004C2C72 add esp, 0x04
    c.esi = c.esi + 1u;  // 004C2C75 inc esi
    c.eax = 0u;  // 004C2C76 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 004C2C7A setl al
    if (c.eax != c.ebx) goto loc_004C2C40;  // 004C2C7F jnz 0x004C2C40
loc_004C2C81:
    Push(c, 0x7FE348u);  // 004C2C81 push 0x7FE348
    c.ecx = c.esp + 0xCu;  // 004C2C86 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x004C2C8F);  // 004C2C8A call 0x0011EB50
    Push(c, c.ebx);  // 004C2C8F push ebx
    c.ecx = c.esp + 0x10u;  // 004C2C90 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004C2C94 push ecx
    c.eax = 0xD786B4Cu;  // 004C2C95 mov eax, 0xD786B4C
    Push(c, c.eax);  // 004C2C9A push eax
    c.edx = c.esp + 0x14u;  // 004C2C9B lea edx, [esp+0x14]
    Push(c, c.edx);  // 004C2C9F push edx
    W8(c.esp + 0x30u, uint8_t(0x9u));  // 004C2CA0 mov byte ptr [esp+0x30], 0x09
    CallAt(c, 0x0011F5D0, 0x004C2CAA);  // 004C2CA5 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 004C2CAA add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 004C2CAD lea ecx, [esp+0x08]
    W8(c.esp + 0x20u, uint8_t((c.ebx & 0xFF)));  // 004C2CB1 mov byte ptr [esp+0x20], bl
    CallAt(c, 0x0011D640, 0x004C2CBA);  // 004C2CB5 call 0x0011D640
    c.ecx = R32(c.esp + 0x14u);  // 004C2CBA mov ecx, [esp+0x14]
    c.eax = 0u;  // 004C2CBE xor eax, eax
    c.esi = 0u;  // 004C2CC0 xor esi, esi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 004C2CC4 setnle al
    if (c.eax == c.ebx) goto loc_004C2D11;  // 004C2CC9 jz 0x004C2D11
    goto loc_004C2CD0;  // 004C2CCB jmp 0x004C2CD0
loc_004C2CD0:
    if (c.esi < c.ecx) {  // 004C2CD2 jnb 0x004C2CDD
        c.eax = R32(c.esp + 0xCu);  // 004C2CD4 mov eax, [esp+0x0C]
        c.eax = c.eax + c.esi * 4;  // 004C2CD8 lea eax, [eax+esi*4]
        goto loc_004C2CF5;  // 004C2CDB jmp 0x004C2CF5
    }
    c.eax = c.esi + 0x1u;  // 004C2CDD lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 004C2CE0 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 004C2CE3 push ecx
    Push(c, c.eax);  // 004C2CE4 push eax
    c.ecx = c.esp + 0x14u;  // 004C2CE5 lea ecx, [esp+0x14]
    CallAt(c, 0x00015A90, 0x004C2CEE);  // 004C2CE9 call 0x00015A90
    c.edx = R32(c.esp + 0xCu);  // 004C2CEE mov edx, [esp+0x0C]
    c.eax = c.edx + c.esi * 4;  // 004C2CF2 lea eax, [edx+esi*4]
loc_004C2CF5:
    c.eax = R32(c.eax);  // 004C2CF5 mov eax, [eax]
    Push(c, c.eax);  // 004C2CF7 push eax
    CallAt(c, R32(0x922540u), 0x004C2CFE);  // 004C2CF8 call [0x00922540]
    c.ecx = R32(c.esp + 0x18u);  // 004C2CFE mov ecx, [esp+0x18]
    c.esp = c.esp + 0x4u;  // 004C2D02 add esp, 0x04
    c.esi = c.esi + 1u;  // 004C2D05 inc esi
    c.eax = 0u;  // 004C2D06 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 004C2D0A setl al
    if (c.eax != c.ebx) goto loc_004C2CD0;  // 004C2D0F jnz 0x004C2CD0
loc_004C2D11:
    c.eax = R32(c.esp + 0xCu);  // 004C2D11 mov eax, [esp+0x0C]
    c.esi = Pop(c);  // 004C2D15 pop esi
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 004C2D18 mov dword ptr [esp+0x1C], 0xFFFFFFFF
    c.ebx = Pop(c);  // 004C2D20 pop ebx
    if (ua != ub) {  // 004C2D21 jz 0x004C2D2C
        Push(c, c.eax);  // 004C2D23 push eax
        CallAt(c, 0x002F5E10, 0x004C2D29);  // 004C2D24 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 004C2D29 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x10u);  // 004C2D2C mov ecx, [esp+0x10]
    W32(c.fs_base, c.ecx);  // 004C2D30 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x1Cu;  // 004C2D37 add esp, 0x1C
    return Ret(c);  // 004C2D3A ret
}

// BroLvl_tunisia_Event6Extras (004C3270): the texts event6_extra_01, event6_extra_02, event6_extra_03, event6_extra_04, event6_trenchschreck_spawner, event6_truckguy, event6_extrab, event6_extrac, event6_extrad, event6_trenchschreck, event6, targetname, event6_truck_cover, event6_flakgun_node, event6_trench01_node, event6_trench02_node, event6_trenchschreck_node; calls ScriptString_FromText, ScriptString_Release, ScrVec_Call22B94, ScrObj_SetHandle_D94, ScrObj_SetString_B54, ScrObj_SetHandle_D6C, ScrObj_SetString_C1C, Scr_StartThread_ent_str_f_f_TUNISIA; the script interface's 0x9221C4, 0x922520, 0x922214; an SEH frame
void BroLvl_tunisia_Event6Extras(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004C3270 push 0xFFFFFFFF
    Push(c, 0x344391u);  // 004C3272 push 0x344391
    c.eax = R32(c.fs_base);  // 004C3277 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004C327D push eax
    W32(c.fs_base, c.esp);  // 004C327E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x2Cu;  // 004C3285 sub esp, 0x2C
    Push(c, c.ebx);  // 004C3288 push ebx
    Push(c, c.ebp);  // 004C3289 push ebp
    Push(c, c.esi);  // 004C328A push esi
    Push(c, c.edi);  // 004C328B push edi
    Push(c, 0x7FE5F0u);  // 004C328C push 0x7FE5F0
    c.ecx = c.esp + 0x24u;  // 004C3291 lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x004C329A);  // 004C3295 call 0x0011EB50
    c.ebp = 0u;  // 004C329A xor ebp, ebp
    Push(c, c.ebp);  // 004C329C push ebp
    Push(c, c.ebp);  // 004C329D push ebp
    Push(c, c.ebp);  // 004C329E push ebp
    c.eax = c.esp + 0x2Cu;  // 004C329F lea eax, [esp+0x2C]
    Push(c, 0xD786B4Cu);  // 004C32A3 push 0xD786B4C
    Push(c, c.eax);  // 004C32A8 push eax
    W32(c.esp + 0x58u, c.ebp);  // 004C32A9 mov [esp+0x58], ebp
    CallAt(c, R32(0x9221C4u), 0x004C32B3);  // 004C32AD call [0x009221C4]
    Push(c, c.ebp);  // 004C32B3 push ebp
    Push(c, c.eax);  // 004C32B4 push eax
    CallAt(c, R32(0x922520u), 0x004C32BB);  // 004C32B5 call [0x00922520]
    c.edi = c.eax;  // 004C32BB mov edi, eax
    c.esi = c.esi | 0xFFFFFFFFu;  // 004C32BD or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x1Cu;  // 004C32C0 add esp, 0x1C
    c.ecx = c.esp + 0x20u;  // 004C32C3 lea ecx, [esp+0x20]
    W32(c.esp + 0x1Cu, c.edi);  // 004C32C7 mov [esp+0x1C], edi
    W32(c.esp + 0x44u, c.esi);  // 004C32CB mov [esp+0x44], esi
    CallAt(c, 0x0011D640, 0x004C32D4);  // 004C32CF call 0x0011D640
    Push(c, 0x7FE5E0u);  // 004C32D4 push 0x7FE5E0
    c.ecx = c.esp + 0x1Cu;  // 004C32D9 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x004C32E2);  // 004C32DD call 0x0011EB50
    Push(c, c.ebp);  // 004C32E2 push ebp
    Push(c, c.ebp);  // 004C32E3 push ebp
    Push(c, c.ebp);  // 004C32E4 push ebp
    c.ecx = c.esp + 0x24u;  // 004C32E5 lea ecx, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 004C32E9 push 0xD786B4C
    Push(c, c.ecx);  // 004C32EE push ecx
    W32(c.esp + 0x58u, 0x1u);  // 004C32EF mov dword ptr [esp+0x58], 0x01
    CallAt(c, R32(0x9221C4u), 0x004C32FD);  // 004C32F7 call [0x009221C4]
    Push(c, c.ebp);  // 004C32FD push ebp
    Push(c, c.eax);  // 004C32FE push eax
    CallAt(c, R32(0x922520u), 0x004C3305);  // 004C32FF call [0x00922520]
    c.ebx = c.eax;  // 004C3305 mov ebx, eax
    c.esp = c.esp + 0x1Cu;  // 004C3307 add esp, 0x1C
    c.ecx = c.esp + 0x18u;  // 004C330A lea ecx, [esp+0x18]
    W32(c.esp + 0x20u, c.ebx);  // 004C330E mov [esp+0x20], ebx
    W32(c.esp + 0x44u, c.esi);  // 004C3312 mov [esp+0x44], esi
    CallAt(c, 0x0011D640, 0x004C331B);  // 004C3316 call 0x0011D640
    Push(c, 0x7FE5D0u);  // 004C331B push 0x7FE5D0
    c.ecx = c.esp + 0x1Cu;  // 004C3320 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x004C3329);  // 004C3324 call 0x0011EB50
    Push(c, c.ebp);  // 004C3329 push ebp
    Push(c, c.ebp);  // 004C332A push ebp
    Push(c, c.ebp);  // 004C332B push ebp
    c.edx = c.esp + 0x24u;  // 004C332C lea edx, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 004C3330 push 0xD786B4C
    Push(c, c.edx);  // 004C3335 push edx
    W32(c.esp + 0x58u, 0x2u);  // 004C3336 mov dword ptr [esp+0x58], 0x02
    CallAt(c, R32(0x9221C4u), 0x004C3344);  // 004C333E call [0x009221C4]
    Push(c, c.ebp);  // 004C3344 push ebp
    Push(c, c.eax);  // 004C3345 push eax
    CallAt(c, R32(0x922520u), 0x004C334C);  // 004C3346 call [0x00922520]
    c.esp = c.esp + 0x1Cu;  // 004C334C add esp, 0x1C
    c.ecx = c.esp + 0x18u;  // 004C334F lea ecx, [esp+0x18]
    W32(c.esp + 0x10u, c.eax);  // 004C3353 mov [esp+0x10], eax
    W32(c.esp + 0x44u, c.esi);  // 004C3357 mov [esp+0x44], esi
    CallAt(c, 0x0011D640, 0x004C3360);  // 004C335B call 0x0011D640
    Push(c, 0x7FE5C0u);  // 004C3360 push 0x7FE5C0
    c.ecx = c.esp + 0x1Cu;  // 004C3365 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x004C336E);  // 004C3369 call 0x0011EB50
    Push(c, c.ebp);  // 004C336E push ebp
    Push(c, c.ebp);  // 004C336F push ebp
    Push(c, c.ebp);  // 004C3370 push ebp
    c.eax = c.esp + 0x24u;  // 004C3371 lea eax, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 004C3375 push 0xD786B4C
    Push(c, c.eax);  // 004C337A push eax
    W32(c.esp + 0x58u, 0x3u);  // 004C337B mov dword ptr [esp+0x58], 0x03
    CallAt(c, R32(0x9221C4u), 0x004C3389);  // 004C3383 call [0x009221C4]
    Push(c, c.ebp);  // 004C3389 push ebp
    Push(c, c.eax);  // 004C338A push eax
    CallAt(c, R32(0x922520u), 0x004C3391);  // 004C338B call [0x00922520]
    c.esp = c.esp + 0x1Cu;  // 004C3391 add esp, 0x1C
    c.ecx = c.esp + 0x18u;  // 004C3394 lea ecx, [esp+0x18]
    W32(c.esp + 0x14u, c.eax);  // 004C3398 mov [esp+0x14], eax
    W32(c.esp + 0x44u, c.esi);  // 004C339C mov [esp+0x44], esi
    CallAt(c, 0x0011D640, 0x004C33A5);  // 004C33A0 call 0x0011D640
    Push(c, 0x7FE5A0u);  // 004C33A5 push 0x7FE5A0
    c.ecx = c.esp + 0x28u;  // 004C33AA lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x004C33B3);  // 004C33AE call 0x0011EB50
    Push(c, c.ebp);  // 004C33B3 push ebp
    Push(c, c.ebp);  // 004C33B4 push ebp
    Push(c, c.ebp);  // 004C33B5 push ebp
    c.ecx = c.esp + 0x30u;  // 004C33B6 lea ecx, [esp+0x30]
    Push(c, 0xD786B4Cu);  // 004C33BA push 0xD786B4C
    Push(c, c.ecx);  // 004C33BF push ecx
    W32(c.esp + 0x58u, 0x4u);  // 004C33C0 mov dword ptr [esp+0x58], 0x04
    CallAt(c, R32(0x9221C4u), 0x004C33CE);  // 004C33C8 call [0x009221C4]
    Push(c, c.ebp);  // 004C33CE push ebp
    Push(c, c.eax);  // 004C33CF push eax
    CallAt(c, R32(0x922520u), 0x004C33D6);  // 004C33D0 call [0x00922520]
    c.esp = c.esp + 0x1Cu;  // 004C33D6 add esp, 0x1C
    c.ecx = c.esp + 0x24u;  // 004C33D9 lea ecx, [esp+0x24]
    W32(c.esp + 0x18u, c.eax);  // 004C33DD mov [esp+0x18], eax
    W32(c.esp + 0x44u, c.esi);  // 004C33E1 mov [esp+0x44], esi
    CallAt(c, 0x0011D640, 0x004C33EA);  // 004C33E5 call 0x0011D640
    Push(c, c.edi);  // 004C33EA push edi
    CallAt(c, R32(0x922214u), 0x004C33F1);  // 004C33EB call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004C33F1 add esp, 0x04
    if (c.eax == 0) goto loc_004C38A8;  // 004C33F6 jz 0x004C38A8
    Push(c, c.ebx);  // 004C33FC push ebx
    CallAt(c, R32(0x922214u), 0x004C3403);  // 004C33FD call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004C3403 add esp, 0x04
    if (c.eax == 0) goto loc_004C38A8;  // 004C3408 jz 0x004C38A8
    c.edx = R32(c.esp + 0x10u);  // 004C340E mov edx, [esp+0x10]
    Push(c, c.edx);  // 004C3412 push edx
    CallAt(c, R32(0x922214u), 0x004C3419);  // 004C3413 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004C3419 add esp, 0x04
    if (c.eax == 0) goto loc_004C38A8;  // 004C341E jz 0x004C38A8
    c.eax = R32(c.esp + 0x14u);  // 004C3424 mov eax, [esp+0x14]
    Push(c, c.eax);  // 004C3428 push eax
    CallAt(c, R32(0x922214u), 0x004C342F);  // 004C3429 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004C342F add esp, 0x04
    if (c.eax == 0) goto loc_004C38A8;  // 004C3434 jz 0x004C38A8
    c.ecx = R32(c.esp + 0x18u);  // 004C343A mov ecx, [esp+0x18]
    Push(c, c.ecx);  // 004C343E push ecx
    CallAt(c, R32(0x922214u), 0x004C3445);  // 004C343F call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004C3445 add esp, 0x04
    if (c.eax == 0) goto loc_004C38A8;  // 004C344A jz 0x004C38A8
    c.edx = c.esp + 0x24u;  // 004C3450 lea edx, [esp+0x24]
    c.edi = 0x64u;  // 004C3454 mov edi, 0x64
    Push(c, c.edx);  // 004C3459 push edx
    c.ecx = c.esp + 0x20u;  // 004C345A lea ecx, [esp+0x20]
    W32(c.esp + 0x28u, c.edi);  // 004C345E mov [esp+0x28], edi
    CallAt(c, 0x00119F80, 0x004C3467);  // 004C3462 call 0x00119F80
    c.eax = c.esp + 0x24u;  // 004C3467 lea eax, [esp+0x24]
    Push(c, c.eax);  // 004C346B push eax
    c.ecx = c.esp + 0x24u;  // 004C346C lea ecx, [esp+0x24]
    W32(c.esp + 0x28u, c.edi);  // 004C3470 mov [esp+0x28], edi
    CallAt(c, 0x00119F80, 0x004C3479);  // 004C3474 call 0x00119F80
    c.ecx = c.esp + 0x24u;  // 004C3479 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 004C347D push ecx
    c.ecx = c.esp + 0x14u;  // 004C347E lea ecx, [esp+0x14]
    W32(c.esp + 0x28u, c.edi);  // 004C3482 mov [esp+0x28], edi
    CallAt(c, 0x00119F80, 0x004C348B);  // 004C3486 call 0x00119F80
    c.edx = c.esp + 0x24u;  // 004C348B lea edx, [esp+0x24]
    Push(c, c.edx);  // 004C348F push edx
    c.ecx = c.esp + 0x18u;  // 004C3490 lea ecx, [esp+0x18]
    W32(c.esp + 0x28u, c.edi);  // 004C3494 mov [esp+0x28], edi
    CallAt(c, 0x00119F80, 0x004C349D);  // 004C3498 call 0x00119F80
    c.eax = c.esp + 0x24u;  // 004C349D lea eax, [esp+0x24]
    Push(c, c.eax);  // 004C34A1 push eax
    c.ecx = c.esp + 0x20u;  // 004C34A2 lea ecx, [esp+0x20]
    W32(c.esp + 0x28u, c.ebp);  // 004C34A6 mov [esp+0x28], ebp
    CallAt(c, 0x0011B810, 0x004C34AF);  // 004C34AA call 0x0011B810
    c.ecx = c.esp + 0x24u;  // 004C34AF lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 004C34B3 push ecx
    c.ecx = c.esp + 0x24u;  // 004C34B4 lea ecx, [esp+0x24]
    W32(c.esp + 0x28u, c.ebp);  // 004C34B8 mov [esp+0x28], ebp
    CallAt(c, 0x0011B810, 0x004C34C1);  // 004C34BC call 0x0011B810
    c.edx = c.esp + 0x24u;  // 004C34C1 lea edx, [esp+0x24]
    Push(c, c.edx);  // 004C34C5 push edx
    c.ecx = c.esp + 0x14u;  // 004C34C6 lea ecx, [esp+0x14]
    W32(c.esp + 0x28u, c.ebp);  // 004C34CA mov [esp+0x28], ebp
    CallAt(c, 0x0011B810, 0x004C34D3);  // 004C34CE call 0x0011B810
    c.eax = c.esp + 0x24u;  // 004C34D3 lea eax, [esp+0x24]
    Push(c, c.eax);  // 004C34D7 push eax
    c.ecx = c.esp + 0x18u;  // 004C34D8 lea ecx, [esp+0x18]
    W32(c.esp + 0x28u, c.ebp);  // 004C34DC mov [esp+0x28], ebp
    CallAt(c, 0x0011B810, 0x004C34E5);  // 004C34E0 call 0x0011B810
    Push(c, 0x7FDD78u);  // 004C34E5 push 0x7FDD78
    c.ecx = c.esp + 0x28u;  // 004C34EA lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x004C34F3);  // 004C34EE call 0x0011EB50
    c.ecx = c.esp + 0x24u;  // 004C34F3 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 004C34F7 push ecx
    c.ecx = c.esp + 0x20u;  // 004C34F8 lea ecx, [esp+0x20]
    W32(c.esp + 0x48u, 0x5u);  // 004C34FC mov dword ptr [esp+0x48], 0x05
    CallAt(c, 0x00119EC0, 0x004C3509);  // 004C3504 call 0x00119EC0
    c.ecx = c.esp + 0x24u;  // 004C3509 lea ecx, [esp+0x24]
    W32(c.esp + 0x44u, c.esi);  // 004C350D mov [esp+0x44], esi
    CallAt(c, 0x0011D640, 0x004C3516);  // 004C3511 call 0x0011D640
    c.edx = c.esp + 0x24u;  // 004C3516 lea edx, [esp+0x24]
    c.ebx = 0x7A69u;  // 004C351A mov ebx, 0x7A69
    Push(c, c.edx);  // 004C351F push edx
    c.ecx = c.esp + 0x20u;  // 004C3520 lea ecx, [esp+0x20]
    W32(c.esp + 0x28u, c.ebx);  // 004C3524 mov [esp+0x28], ebx
    CallAt(c, 0x0011A270, 0x004C352D);  // 004C3528 call 0x0011A270
    Push(c, 0x7FE590u);  // 004C352D push 0x7FE590
    c.ecx = c.esp + 0x28u;  // 004C3532 lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x004C353B);  // 004C3536 call 0x0011EB50
    c.eax = c.esp + 0x24u;  // 004C353B lea eax, [esp+0x24]
    Push(c, c.eax);  // 004C353F push eax
    c.ecx = c.esp + 0x24u;  // 004C3540 lea ecx, [esp+0x24]
    W32(c.esp + 0x48u, 0x6u);  // 004C3544 mov dword ptr [esp+0x48], 0x06
    CallAt(c, 0x00119EC0, 0x004C3551);  // 004C354C call 0x00119EC0
    c.ecx = c.esp + 0x24u;  // 004C3551 lea ecx, [esp+0x24]
    W32(c.esp + 0x44u, c.esi);  // 004C3555 mov [esp+0x44], esi
    CallAt(c, 0x0011D640, 0x004C355E);  // 004C3559 call 0x0011D640
    c.ecx = c.esp + 0x24u;  // 004C355E lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 004C3562 push ecx
    c.ecx = c.esp + 0x24u;  // 004C3563 lea ecx, [esp+0x24]
    W32(c.esp + 0x28u, c.ebx);  // 004C3567 mov [esp+0x28], ebx
    CallAt(c, 0x0011A270, 0x004C3570);  // 004C356B call 0x0011A270
    Push(c, 0x7FE580u);  // 004C3570 push 0x7FE580
    c.ecx = c.esp + 0x28u;  // 004C3575 lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x004C357E);  // 004C3579 call 0x0011EB50
    W32(c.esp + 0x44u, 0x7u);  // 004C357E mov dword ptr [esp+0x44], 0x07
    c.edx = c.esp + 0x24u;  // 004C3586 lea edx, [esp+0x24]
    Push(c, c.edx);  // 004C358A push edx
    c.ecx = c.esp + 0x14u;  // 004C358B lea ecx, [esp+0x14]
    CallAt(c, 0x00119EC0, 0x004C3594);  // 004C358F call 0x00119EC0
    c.ecx = c.esp + 0x24u;  // 004C3594 lea ecx, [esp+0x24]
    W32(c.esp + 0x44u, c.esi);  // 004C3598 mov [esp+0x44], esi
    CallAt(c, 0x0011D640, 0x004C35A1);  // 004C359C call 0x0011D640
    c.eax = c.esp + 0x24u;  // 004C35A1 lea eax, [esp+0x24]
    Push(c, c.eax);  // 004C35A5 push eax
    c.ecx = c.esp + 0x14u;  // 004C35A6 lea ecx, [esp+0x14]
    W32(c.esp + 0x28u, c.ebx);  // 004C35AA mov [esp+0x28], ebx
    CallAt(c, 0x0011A270, 0x004C35B3);  // 004C35AE call 0x0011A270
    Push(c, 0x7FE570u);  // 004C35B3 push 0x7FE570
    c.ecx = c.esp + 0x28u;  // 004C35B8 lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x004C35C1);  // 004C35BC call 0x0011EB50
    c.ecx = c.esp + 0x24u;  // 004C35C1 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 004C35C5 push ecx
    c.ecx = c.esp + 0x18u;  // 004C35C6 lea ecx, [esp+0x18]
    W32(c.esp + 0x48u, 0x8u);  // 004C35CA mov dword ptr [esp+0x48], 0x08
    CallAt(c, 0x00119EC0, 0x004C35D7);  // 004C35D2 call 0x00119EC0
    c.ecx = c.esp + 0x24u;  // 004C35D7 lea ecx, [esp+0x24]
    W32(c.esp + 0x44u, c.esi);  // 004C35DB mov [esp+0x44], esi
    CallAt(c, 0x0011D640, 0x004C35E4);  // 004C35DF call 0x0011D640
    c.edx = c.esp + 0x24u;  // 004C35E4 lea edx, [esp+0x24]
    Push(c, c.edx);  // 004C35E8 push edx
    c.ecx = c.esp + 0x18u;  // 004C35E9 lea ecx, [esp+0x18]
    W32(c.esp + 0x28u, c.ebx);  // 004C35ED mov [esp+0x28], ebx
    CallAt(c, 0x0011A270, 0x004C35F6);  // 004C35F1 call 0x0011A270
    c.eax = c.esp + 0x24u;  // 004C35F6 lea eax, [esp+0x24]
    Push(c, c.eax);  // 004C35FA push eax
    c.ecx = c.esp + 0x1Cu;  // 004C35FB lea ecx, [esp+0x1C]
    W32(c.esp + 0x28u, c.edi);  // 004C35FF mov [esp+0x28], edi
    CallAt(c, 0x00119F80, 0x004C3608);  // 004C3603 call 0x00119F80
    c.ecx = c.esp + 0x24u;  // 004C3608 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 004C360C push ecx
    c.ecx = c.esp + 0x1Cu;  // 004C360D lea ecx, [esp+0x1C]
    W32(c.esp + 0x28u, c.ebp);  // 004C3611 mov [esp+0x28], ebp
    CallAt(c, 0x0011B810, 0x004C361A);  // 004C3615 call 0x0011B810
    Push(c, 0x7FE558u);  // 004C361A push 0x7FE558
    c.ecx = c.esp + 0x28u;  // 004C361F lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x004C3628);  // 004C3623 call 0x0011EB50
    c.edx = c.esp + 0x24u;  // 004C3628 lea edx, [esp+0x24]
    Push(c, c.edx);  // 004C362C push edx
    c.ecx = c.esp + 0x1Cu;  // 004C362D lea ecx, [esp+0x1C]
    W32(c.esp + 0x48u, 0x9u);  // 004C3631 mov dword ptr [esp+0x48], 0x09
    CallAt(c, 0x00119EC0, 0x004C363E);  // 004C3639 call 0x00119EC0
    c.ecx = c.esp + 0x24u;  // 004C363E lea ecx, [esp+0x24]
    W32(c.esp + 0x44u, c.esi);  // 004C3642 mov [esp+0x44], esi
    CallAt(c, 0x0011D640, 0x004C364B);  // 004C3646 call 0x0011D640
    Push(c, 0x7FCF40u);  // 004C364B push 0x7FCF40
    c.ecx = c.esp + 0x28u;  // 004C3650 lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x004C3659);  // 004C3654 call 0x0011EB50
    c.eax = c.esp + 0x24u;  // 004C3659 lea eax, [esp+0x24]
    c.edi = 0xAu;  // 004C365D mov edi, 0x0A
    Push(c, c.eax);  // 004C3662 push eax
    c.ecx = c.esp + 0x1Cu;  // 004C3663 lea ecx, [esp+0x1C]
    W32(c.esp + 0x48u, c.edi);  // 004C3667 mov [esp+0x48], edi
    CallAt(c, 0x0011B2A0, 0x004C3670);  // 004C366B call 0x0011B2A0
    c.ecx = c.esp + 0x24u;  // 004C3670 lea ecx, [esp+0x24]
    W32(c.esp + 0x44u, c.esi);  // 004C3674 mov [esp+0x44], esi
    CallAt(c, 0x0011D640, 0x004C367D);  // 004C3678 call 0x0011D640
    Push(c, 0x82DDA8u);  // 004C367D push 0x82DDA8
    c.ecx = c.esp + 0x30u;  // 004C3682 lea ecx, [esp+0x30]
    CallAt(c, 0x0011EB50, 0x004C368B);  // 004C3686 call 0x0011EB50
    c.ebx = c.eax;  // 004C368B mov ebx, eax
    Push(c, 0x7FE544u);  // 004C368D push 0x7FE544
    c.ecx = c.esp + 0x2Cu;  // 004C3692 lea ecx, [esp+0x2C]
    W32(c.esp + 0x48u, 0xBu);  // 004C3696 mov dword ptr [esp+0x48], 0x0B
    CallAt(c, 0x0011EB50, 0x004C36A3);  // 004C369E call 0x0011EB50
    c.ecx = c.esp + 0x24u;  // 004C36A3 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 004C36A7 push ecx
    Push(c, c.ebx);  // 004C36A8 push ebx
    Push(c, c.eax);  // 004C36A9 push eax
    W8(c.esp + 0x50u, uint8_t(0xCu));  // 004C36AA mov byte ptr [esp+0x50], 0x0C
    W32(c.esp + 0x30u, c.edi);  // 004C36AF mov [esp+0x30], edi
    Push(c, c.ecx);  // 004C36B3 push ecx
    c.edx = R32(c.esp + 0x2Cu);  // 004C36B4 mov edx, [esp+0x2C]
    c.eax = c.esp;  // 004C36B8 mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 004C36BA mov [esp+0x48], esp
    Push(c, 0x4BED20u);  // 004C36BE push 0x4BED20
    Push(c, c.ebp);  // 004C36C3 push ebp
    Push(c, c.ebp);  // 004C36C4 push ebp
    Push(c, c.ebp);  // 004C36C5 push ebp
    Push(c, c.ebp);  // 004C36C6 push ebp
    W32(c.eax, c.edx);  // 004C36C7 mov [eax], edx
    CallAt(c, 0x004E9500, 0x004C36CE);  // 004C36C9 call 0x004E9500
    c.esp = c.esp + 0x24u;  // 004C36CE add esp, 0x24
    c.ecx = c.esp + 0x28u;  // 004C36D1 lea ecx, [esp+0x28]
    W8(c.esp + 0x44u, uint8_t(0xBu));  // 004C36D5 mov byte ptr [esp+0x44], 0x0B
    CallAt(c, 0x0011D640, 0x004C36DF);  // 004C36DA call 0x0011D640
    c.ecx = c.esp + 0x2Cu;  // 004C36DF lea ecx, [esp+0x2C]
    W32(c.esp + 0x44u, c.esi);  // 004C36E3 mov [esp+0x44], esi
    CallAt(c, 0x0011D640, 0x004C36EC);  // 004C36E7 call 0x0011D640
    Push(c, 0x82DDA8u);  // 004C36EC push 0x82DDA8
    c.ecx = c.esp + 0x28u;  // 004C36F1 lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x004C36FA);  // 004C36F5 call 0x0011EB50
    c.ebx = c.eax;  // 004C36FA mov ebx, eax
    Push(c, 0x7FE530u);  // 004C36FC push 0x7FE530
    c.ecx = c.esp + 0x2Cu;  // 004C3701 lea ecx, [esp+0x2C]
    W32(c.esp + 0x48u, 0xDu);  // 004C3705 mov dword ptr [esp+0x48], 0x0D
    CallAt(c, 0x0011EB50, 0x004C3712);  // 004C370D call 0x0011EB50
    c.edx = R32(c.esp + 0x20u);  // 004C3712 mov edx, [esp+0x20]
    c.ecx = c.esp + 0x2Cu;  // 004C3716 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 004C371A push ecx
    Push(c, c.ebx);  // 004C371B push ebx
    Push(c, c.eax);  // 004C371C push eax
    Push(c, c.ecx);  // 004C371D push ecx
    c.eax = c.esp;  // 004C371E mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 004C3720 mov [esp+0x48], esp
    Push(c, 0x4BED20u);  // 004C3724 push 0x4BED20
    Push(c, c.ebp);  // 004C3729 push ebp
    Push(c, c.ebp);  // 004C372A push ebp
    Push(c, c.ebp);  // 004C372B push ebp
    Push(c, c.ebp);  // 004C372C push ebp
    W8(c.esp + 0x68u, uint8_t(0xEu));  // 004C372D mov byte ptr [esp+0x68], 0x0E
    W32(c.esp + 0x50u, c.edi);  // 004C3732 mov [esp+0x50], edi
    W32(c.eax, c.edx);  // 004C3736 mov [eax], edx
    CallAt(c, 0x004E9500, 0x004C373D);  // 004C3738 call 0x004E9500
    c.esp = c.esp + 0x24u;  // 004C373D add esp, 0x24
    c.ecx = c.esp + 0x28u;  // 004C3740 lea ecx, [esp+0x28]
    W8(c.esp + 0x44u, uint8_t(0xDu));  // 004C3744 mov byte ptr [esp+0x44], 0x0D
    CallAt(c, 0x0011D640, 0x004C374E);  // 004C3749 call 0x0011D640
    c.ecx = c.esp + 0x24u;  // 004C374E lea ecx, [esp+0x24]
    W32(c.esp + 0x44u, c.esi);  // 004C3752 mov [esp+0x44], esi
    CallAt(c, 0x0011D640, 0x004C375B);  // 004C3756 call 0x0011D640
    Push(c, 0x82DDA8u);  // 004C375B push 0x82DDA8
    c.ecx = c.esp + 0x28u;  // 004C3760 lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x004C3769);  // 004C3764 call 0x0011EB50
    c.ebx = c.eax;  // 004C3769 mov ebx, eax
    Push(c, 0x7FE518u);  // 004C376B push 0x7FE518
    c.ecx = c.esp + 0x2Cu;  // 004C3770 lea ecx, [esp+0x2C]
    W32(c.esp + 0x48u, 0xFu);  // 004C3774 mov dword ptr [esp+0x48], 0x0F
    CallAt(c, 0x0011EB50, 0x004C3781);  // 004C377C call 0x0011EB50
    c.edx = R32(c.esp + 0x10u);  // 004C3781 mov edx, [esp+0x10]
    c.ecx = c.esp + 0x2Cu;  // 004C3785 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 004C3789 push ecx
    Push(c, c.ebx);  // 004C378A push ebx
    Push(c, c.eax);  // 004C378B push eax
    Push(c, c.ecx);  // 004C378C push ecx
    c.eax = c.esp;  // 004C378D mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 004C378F mov [esp+0x48], esp
    Push(c, 0x4BED20u);  // 004C3793 push 0x4BED20
    Push(c, c.ebp);  // 004C3798 push ebp
    Push(c, c.ebp);  // 004C3799 push ebp
    Push(c, c.ebp);  // 004C379A push ebp
    Push(c, c.ebp);  // 004C379B push ebp
    W8(c.esp + 0x68u, uint8_t(0x10u));  // 004C379C mov byte ptr [esp+0x68], 0x10
    W32(c.esp + 0x50u, c.edi);  // 004C37A1 mov [esp+0x50], edi
    W32(c.eax, c.edx);  // 004C37A5 mov [eax], edx
    CallAt(c, 0x004E9500, 0x004C37AC);  // 004C37A7 call 0x004E9500
    c.esp = c.esp + 0x24u;  // 004C37AC add esp, 0x24
    W8(c.esp + 0x44u, uint8_t(0xFu));  // 004C37AF mov byte ptr [esp+0x44], 0x0F
    c.ecx = c.esp + 0x28u;  // 004C37B4 lea ecx, [esp+0x28]
    CallAt(c, 0x0011D640, 0x004C37BD);  // 004C37B8 call 0x0011D640
    c.ecx = c.esp + 0x24u;  // 004C37BD lea ecx, [esp+0x24]
    W32(c.esp + 0x44u, c.esi);  // 004C37C1 mov [esp+0x44], esi
    CallAt(c, 0x0011D640, 0x004C37CA);  // 004C37C5 call 0x0011D640
    Push(c, 0x82DDA8u);  // 004C37CA push 0x82DDA8
    c.ecx = c.esp + 0x28u;  // 004C37CF lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x004C37D8);  // 004C37D3 call 0x0011EB50
    c.ebx = c.eax;  // 004C37D8 mov ebx, eax
    Push(c, 0x7FE500u);  // 004C37DA push 0x7FE500
    c.ecx = c.esp + 0x2Cu;  // 004C37DF lea ecx, [esp+0x2C]
    W32(c.esp + 0x48u, 0x11u);  // 004C37E3 mov dword ptr [esp+0x48], 0x11
    CallAt(c, 0x0011EB50, 0x004C37F0);  // 004C37EB call 0x0011EB50
    c.edx = R32(c.esp + 0x14u);  // 004C37F0 mov edx, [esp+0x14]
    c.ecx = c.esp + 0x2Cu;  // 004C37F4 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 004C37F8 push ecx
    Push(c, c.ebx);  // 004C37F9 push ebx
    Push(c, c.eax);  // 004C37FA push eax
    Push(c, c.ecx);  // 004C37FB push ecx
    c.eax = c.esp;  // 004C37FC mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 004C37FE mov [esp+0x48], esp
    Push(c, 0x4BED20u);  // 004C3802 push 0x4BED20
    Push(c, c.ebp);  // 004C3807 push ebp
    Push(c, c.ebp);  // 004C3808 push ebp
    Push(c, c.ebp);  // 004C3809 push ebp
    Push(c, c.ebp);  // 004C380A push ebp
    W8(c.esp + 0x68u, uint8_t(0x12u));  // 004C380B mov byte ptr [esp+0x68], 0x12
    W32(c.esp + 0x50u, c.edi);  // 004C3810 mov [esp+0x50], edi
    W32(c.eax, c.edx);  // 004C3814 mov [eax], edx
    CallAt(c, 0x004E9500, 0x004C381B);  // 004C3816 call 0x004E9500
    c.esp = c.esp + 0x24u;  // 004C381B add esp, 0x24
    c.ecx = c.esp + 0x28u;  // 004C381E lea ecx, [esp+0x28]
    W8(c.esp + 0x44u, uint8_t(0x11u));  // 004C3822 mov byte ptr [esp+0x44], 0x11
    CallAt(c, 0x0011D640, 0x004C382C);  // 004C3827 call 0x0011D640
    c.ecx = c.esp + 0x24u;  // 004C382C lea ecx, [esp+0x24]
    W32(c.esp + 0x44u, c.esi);  // 004C3830 mov [esp+0x44], esi
    CallAt(c, 0x0011D640, 0x004C3839);  // 004C3834 call 0x0011D640
    Push(c, 0x82DDA8u);  // 004C3839 push 0x82DDA8
    c.ecx = c.esp + 0x38u;  // 004C383E lea ecx, [esp+0x38]
    CallAt(c, 0x0011EB50, 0x004C3847);  // 004C3842 call 0x0011EB50
    c.ebx = c.eax;  // 004C3847 mov ebx, eax
    Push(c, 0x7FE4E4u);  // 004C3849 push 0x7FE4E4
    c.ecx = c.esp + 0x34u;  // 004C384E lea ecx, [esp+0x34]
    W32(c.esp + 0x48u, 0x13u);  // 004C3852 mov dword ptr [esp+0x48], 0x13
    CallAt(c, 0x0011EB50, 0x004C385F);  // 004C385A call 0x0011EB50
    c.edx = R32(c.esp + 0x18u);  // 004C385F mov edx, [esp+0x18]
    c.ecx = c.esp + 0x2Cu;  // 004C3863 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 004C3867 push ecx
    Push(c, c.ebx);  // 004C3868 push ebx
    Push(c, c.eax);  // 004C3869 push eax
    Push(c, c.ecx);  // 004C386A push ecx
    c.eax = c.esp;  // 004C386B mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 004C386D mov [esp+0x48], esp
    Push(c, 0x4BED20u);  // 004C3871 push 0x4BED20
    Push(c, c.ebp);  // 004C3876 push ebp
    Push(c, c.ebp);  // 004C3877 push ebp
    Push(c, c.ebp);  // 004C3878 push ebp
    Push(c, c.ebp);  // 004C3879 push ebp
    W8(c.esp + 0x68u, uint8_t(0x14u));  // 004C387A mov byte ptr [esp+0x68], 0x14
    W32(c.esp + 0x50u, c.edi);  // 004C387F mov [esp+0x50], edi
    W32(c.eax, c.edx);  // 004C3883 mov [eax], edx
    CallAt(c, 0x004E9500, 0x004C388A);  // 004C3885 call 0x004E9500
    c.esp = c.esp + 0x24u;  // 004C388A add esp, 0x24
    c.ecx = c.esp + 0x30u;  // 004C388D lea ecx, [esp+0x30]
    W8(c.esp + 0x44u, uint8_t(0x13u));  // 004C3891 mov byte ptr [esp+0x44], 0x13
    CallAt(c, 0x0011D640, 0x004C389B);  // 004C3896 call 0x0011D640
    c.ecx = c.esp + 0x34u;  // 004C389B lea ecx, [esp+0x34]
    W32(c.esp + 0x44u, c.esi);  // 004C389F mov [esp+0x44], esi
    CallAt(c, 0x0011D640, 0x004C38A8);  // 004C38A3 call 0x0011D640
loc_004C38A8:
    c.ecx = R32(c.esp + 0x3Cu);  // 004C38A8 mov ecx, [esp+0x3C]
    c.edi = Pop(c);  // 004C38AC pop edi
    c.esi = Pop(c);  // 004C38AD pop esi
    c.ebp = Pop(c);  // 004C38AE pop ebp
    W32(c.fs_base, c.ecx);  // 004C38AF mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004C38B6 pop ebx
    c.esp = c.esp + 0x38u;  // 004C38B7 add esp, 0x38
    return Ret(c);  // 004C38BA ret
}

// BroLvl_tunisia_SetCrewTags (004DB660): a piece of BroScr_SetWheelSmokeFxCall_TUNISIA_2 (+0x1C20); the texts tag_leader, ejecter, tag_loader, loader, tag_passer, passer; calls ScrIface_Jump9E8, ScriptKeyTable_GetString, ScriptString_SetText, ScrField_Slot_62BEA65, BroLvl_tunisia_GetHashMapKeyField, HashMap_Index_PROLOGUE_13, ScriptKeyTable_Find, BroLvl_prologue_KeyTable_SetFromPtr; the script interface's 0x9224F4
void BroLvl_tunisia_SetCrewTags(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.esp + 0xCu);  // 004DB660 mov eax, [esp+0x0C]
    c.esp = c.esp - 0x18u;  // 004DB664 sub esp, 0x18
    ua = c.eax;
    Push(c, c.ebx);  // 004DB669 push ebx
    Push(c, c.esi);  // 004DB66A push esi
    Push(c, c.edi);  // 004DB66B push edi
    if (ua == 0) {  // 004DB66C jnz 0x004DB87E
        c.esi = R32(c.esp + 0x28u);  // 004DB672 mov esi, [esp+0x28]
        Push(c, 0x7FF398u);  // 004DB676 push 0x7FF398
        Push(c, c.esi);  // 004DB67B push esi
        CallAt(c, 0x0011DB20, 0x004DB681);  // 004DB67C call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 004DB681 add esp, 0x04
        if (c.eax == 0) {  // 004DB686 jnz 0x004DB68D
            c.eax = 0x922E94u;  // 004DB688 mov eax, 0x922E94
        }
        Push(c, 0x1B231515u);  // 004DB68D push 0x1B231515
        c.ecx = c.eax;  // 004DB692 mov ecx, eax
        CallAt(c, 0x00458DA0, 0x004DB699);  // 004DB694 call 0x00458DA0
        c.ecx = c.eax;  // 004DB699 mov ecx, eax
        CallAt(c, 0x0011DD20, 0x004DB6A0);  // 004DB69B call 0x0011DD20
        Push(c, 0x7FF390u);  // 004DB6A0 push 0x7FF390
        Push(c, c.ecx);  // 004DB6A5 push ecx
        c.eax = c.esp;  // 004DB6A6 mov eax, esp
        W32(c.eax, c.esi);  // 004DB6A8 mov [eax], esi
        CallAt(c, 0x0012C840, 0x004DB6AF);  // 004DB6AA call 0x0012C840
        c.esp = c.esp + 0x4u;  // 004DB6AF add esp, 0x04
        c.ecx = c.eax;  // 004DB6B2 mov ecx, eax
        CallAt(c, 0x0011DD20, 0x004DB6B9);  // 004DB6B4 call 0x0011DD20
        c.eax = c.esp + 0x30u;  // 004DB6B9 lea eax, [esp+0x30]
        Push(c, c.eax);  // 004DB6BD push eax
        Push(c, c.esi);  // 004DB6BE push esi
        W32(c.esp + 0x38u, 0xE2651DF9u);  // 004DB6BF mov dword ptr [esp+0x38], 0xE2651DF9
        CallAt(c, 0x0011DB20, 0x004DB6CC);  // 004DB6C7 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 004DB6CC add esp, 0x04
        if (c.eax == 0) {  // 004DB6D1 jnz 0x004DB6D8
            c.eax = 0x922E94u;  // 004DB6D3 mov eax, 0x922E94
        }
        Push(c, 0xCBA2ABE2u);  // 004DB6D8 push 0xCBA2ABE2
        c.ecx = c.eax;  // 004DB6DD mov ecx, eax
        CallAt(c, 0x004E9B30, 0x004DB6E4);  // 004DB6DF call 0x004E9B30
        c.ecx = c.eax;  // 004DB6E4 mov ecx, eax
        CallAt(c, 0x00461030, 0x004DB6EB);  // 004DB6E6 call 0x00461030
        c.ecx = R32(0x8CD260u);  // 004DB6EB mov ecx, [0x008CD260]
        c.edx = c.esp + 0x30u;  // 004DB6F1 lea edx, [esp+0x30]
        Push(c, c.edx);  // 004DB6F5 push edx
        Push(c, c.esi);  // 004DB6F6 push esi
        W32(c.eax, c.ecx);  // 004DB6F7 mov [eax], ecx
        W32(c.esp + 0x38u, 0x3BDA2Eu);  // 004DB6F9 mov dword ptr [esp+0x38], 0x3BDA2E
        CallAt(c, 0x0011DB20, 0x004DB706);  // 004DB701 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 004DB706 add esp, 0x04
        if (c.eax == 0) {  // 004DB70B jnz 0x004DB712
            c.eax = 0x922E94u;  // 004DB70D mov eax, 0x922E94
        }
        Push(c, 0xCBA2ABE2u);  // 004DB712 push 0xCBA2ABE2
        c.ecx = c.eax;  // 004DB717 mov ecx, eax
        CallAt(c, 0x004E9B30, 0x004DB71E);  // 004DB719 call 0x004E9B30
        c.ecx = c.eax;  // 004DB71E mov ecx, eax
        CallAt(c, 0x00461030, 0x004DB725);  // 004DB720 call 0x00461030
        c.ecx = R32(0x8CD278u);  // 004DB725 mov ecx, [0x008CD278]
        c.edx = c.esp + 0x30u;  // 004DB72B lea edx, [esp+0x30]
        Push(c, c.edx);  // 004DB72F push edx
        Push(c, c.esi);  // 004DB730 push esi
        W32(c.eax, c.ecx);  // 004DB731 mov [eax], ecx
        W32(c.esp + 0x38u, 0x32AA25u);  // 004DB733 mov dword ptr [esp+0x38], 0x32AA25
        CallAt(c, 0x0011DB20, 0x004DB740);  // 004DB73B call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 004DB740 add esp, 0x04
        if (c.eax == 0) {  // 004DB745 jnz 0x004DB74C
            c.eax = 0x922E94u;  // 004DB747 mov eax, 0x922E94
        }
        Push(c, 0xCBA2ABE2u);  // 004DB74C push 0xCBA2ABE2
        c.ecx = c.eax;  // 004DB751 mov ecx, eax
        CallAt(c, 0x004E9B30, 0x004DB758);  // 004DB753 call 0x004E9B30
        c.ecx = c.eax;  // 004DB758 mov ecx, eax
        CallAt(c, 0x00461030, 0x004DB75F);  // 004DB75A call 0x00461030
        c.ecx = R32(0x8CD23Cu);  // 004DB75F mov ecx, [0x008CD23C]
        c.edx = c.esp + 0x30u;  // 004DB765 lea edx, [esp+0x30]
        Push(c, c.edx);  // 004DB769 push edx
        Push(c, c.esi);  // 004DB76A push esi
        W32(c.eax, c.ecx);  // 004DB76B mov [eax], ecx
        W32(c.esp + 0x38u, 0x351DE5u);  // 004DB76D mov dword ptr [esp+0x38], 0x351DE5
        CallAt(c, 0x0011DB20, 0x004DB77A);  // 004DB775 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 004DB77A add esp, 0x04
        if (c.eax == 0) {  // 004DB77F jnz 0x004DB786
            c.eax = 0x922E94u;  // 004DB781 mov eax, 0x922E94
        }
        Push(c, 0xCBA2ABE2u);  // 004DB786 push 0xCBA2ABE2
        c.ecx = c.eax;  // 004DB78B mov ecx, eax
        CallAt(c, 0x004E9B30, 0x004DB792);  // 004DB78D call 0x004E9B30
        c.ecx = c.eax;  // 004DB792 mov ecx, eax
        CallAt(c, 0x00461030, 0x004DB799);  // 004DB794 call 0x00461030
        c.ecx = R32(0x8CD254u);  // 004DB799 mov ecx, [0x008CD254]
        c.edx = c.esp + 0x30u;  // 004DB79F lea edx, [esp+0x30]
        Push(c, c.edx);  // 004DB7A3 push edx
        Push(c, c.esi);  // 004DB7A4 push esi
        W32(c.eax, c.ecx);  // 004DB7A5 mov [eax], ecx
        W32(c.esp + 0x38u, 0xEF455C08u);  // 004DB7A7 mov dword ptr [esp+0x38], 0xEF455C08
        CallAt(c, 0x0011DB20, 0x004DB7B4);  // 004DB7AF call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 004DB7B4 add esp, 0x04
        if (c.eax == 0) {  // 004DB7B9 jnz 0x004DB7C0
            c.eax = 0x922E94u;  // 004DB7BB mov eax, 0x922E94
        }
        Push(c, 0xCBA2ABE2u);  // 004DB7C0 push 0xCBA2ABE2
        c.ecx = c.eax;  // 004DB7C5 mov ecx, eax
        CallAt(c, 0x004E9B30, 0x004DB7CC);  // 004DB7C7 call 0x004E9B30
        c.ecx = c.eax;  // 004DB7CC mov ecx, eax
        CallAt(c, 0x00461030, 0x004DB7D3);  // 004DB7CE call 0x00461030
        c.ecx = R32(0x8CD290u);  // 004DB7D3 mov ecx, [0x008CD290]
        c.ebx = R32(c.esp + 0x2Cu);  // 004DB7D9 mov ebx, [esp+0x2C]
        Push(c, c.ebx);  // 004DB7DD push ebx
        W32(c.eax, c.ecx);  // 004DB7DE mov [eax], ecx
        CallAt(c, 0x0011DB20, 0x004DB7E5);  // 004DB7E0 call 0x0011DB20
        c.edi = c.eax;  // 004DB7E5 mov edi, eax
        c.esp = c.esp + 0x4u;  // 004DB7E7 add esp, 0x04
        if (c.edi == 0) {  // 004DB7EC jnz 0x004DB7F3
            c.edi = 0x922E94u;  // 004DB7EE mov edi, 0x922E94
        }
        Push(c, 0xCC9734DCu);  // 004DB7F3 push 0xCC9734DC
        c.ecx = c.edi;  // 004DB7F8 mov ecx, edi
        CallAt(c, 0x0011DB70, 0x004DB7FF);  // 004DB7FA call 0x0011DB70
        if (c.eax == 0) {  // 004DB801 jnz 0x004DB818
            c.edx = c.esp + 0x30u;  // 004DB803 lea edx, [esp+0x30]
            Push(c, c.edx);  // 004DB807 push edx
            Push(c, 0xCC9734DCu);  // 004DB808 push 0xCC9734DC
            c.ecx = c.edi;  // 004DB80D mov ecx, edi
            W32(c.esp + 0x38u, c.eax);  // 004DB80F mov [esp+0x38], eax
            CallAt(c, 0x00458E10, 0x004DB818);  // 004DB813 call 0x00458E10
        }
        c.xmm[0] = X86Xmm{};  // 004DB818 xorps xmm0, xmm0
        Push(c, c.esi);  // 004DB81B push esi
        W32(c.eax, c.esi);  // 004DB81C mov [eax], esi
        W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 004DB81E movss [esp+0x10], xmm0
        W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 004DB824 movss [esp+0x14], xmm0
        W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 004DB82A movss [esp+0x18], xmm0
        W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 004DB830 movss [esp+0x1C], xmm0
        W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 004DB836 movss [esp+0x20], xmm0
        W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 004DB83C movss [esp+0x24], xmm0
        CallAt(c, 0x0011DB20, 0x004DB847);  // 004DB842 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 004DB847 add esp, 0x04
        if (c.eax == 0) {  // 004DB84C jnz 0x004DB853
            c.eax = 0x922E94u;  // 004DB84E mov eax, 0x922E94
        }
        Push(c, 0x1B231515u);  // 004DB853 push 0x1B231515
        c.ecx = c.eax;  // 004DB858 mov ecx, eax
        CallAt(c, 0x00458DA0, 0x004DB85F);  // 004DB85A call 0x00458DA0
        Push(c, 0x0u);  // 004DB85F push 0x00
        c.ecx = c.esp + 0x10u;  // 004DB861 lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 004DB865 push ecx
        c.edx = c.esp + 0x20u;  // 004DB866 lea edx, [esp+0x20]
        Push(c, c.edx);  // 004DB86A push edx
        Push(c, c.eax);  // 004DB86B push eax
        Push(c, c.ebx);  // 004DB86C push ebx
        Push(c, c.esi);  // 004DB86D push esi
        CallAt(c, R32(0x9224F4u), 0x004DB874);  // 004DB86E call [0x009224F4]
        c.esp = c.esp + 0x18u;  // 004DB874 add esp, 0x18
        c.edi = Pop(c);  // 004DB877 pop edi
        c.esi = Pop(c);  // 004DB878 pop esi
        c.ebx = Pop(c);  // 004DB879 pop ebx
        c.esp = c.esp + 0x18u;  // 004DB87A add esp, 0x18
        return Ret(c);  // 004DB87D ret
    }
    if (c.eax == 0x1u) {  // 004DB881 jnz 0x004DB9F3
        c.esi = R32(c.esp + 0x28u);  // 004DB887 mov esi, [esp+0x28]
        Push(c, 0x7FF384u);  // 004DB88B push 0x7FF384
        Push(c, c.esi);  // 004DB890 push esi
        CallAt(c, 0x0011DB20, 0x004DB896);  // 004DB891 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 004DB896 add esp, 0x04
        if (c.eax == 0) {  // 004DB89B jnz 0x004DB8A2
            c.eax = 0x922E94u;  // 004DB89D mov eax, 0x922E94
        }
        Push(c, 0x1B231515u);  // 004DB8A2 push 0x1B231515
        c.ecx = c.eax;  // 004DB8A7 mov ecx, eax
        CallAt(c, 0x00458DA0, 0x004DB8AE);  // 004DB8A9 call 0x00458DA0
        c.ecx = c.eax;  // 004DB8AE mov ecx, eax
        CallAt(c, 0x0011DD20, 0x004DB8B5);  // 004DB8B0 call 0x0011DD20
        Push(c, 0x7FF37Cu);  // 004DB8B5 push 0x7FF37C
        Push(c, c.ecx);  // 004DB8BA push ecx
        c.eax = c.esp;  // 004DB8BB mov eax, esp
        W32(c.eax, c.esi);  // 004DB8BD mov [eax], esi
        CallAt(c, 0x0012C840, 0x004DB8C4);  // 004DB8BF call 0x0012C840
        c.esp = c.esp + 0x4u;  // 004DB8C4 add esp, 0x04
        c.ecx = c.eax;  // 004DB8C7 mov ecx, eax
        CallAt(c, 0x0011DD20, 0x004DB8CE);  // 004DB8C9 call 0x0011DD20
        c.eax = c.esp + 0x30u;  // 004DB8CE lea eax, [esp+0x30]
        Push(c, c.eax);  // 004DB8D2 push eax
        Push(c, c.esi);  // 004DB8D3 push esi
        W32(c.esp + 0x38u, 0xE2651DF9u);  // 004DB8D4 mov dword ptr [esp+0x38], 0xE2651DF9
        CallAt(c, 0x0011DB20, 0x004DB8E1);  // 004DB8DC call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 004DB8E1 add esp, 0x04
        if (c.eax == 0) {  // 004DB8E6 jnz 0x004DB8ED
            c.eax = 0x922E94u;  // 004DB8E8 mov eax, 0x922E94
        }
        Push(c, 0xCBA2ABE2u);  // 004DB8ED push 0xCBA2ABE2
        c.ecx = c.eax;  // 004DB8F2 mov ecx, eax
        CallAt(c, 0x004E9B30, 0x004DB8F9);  // 004DB8F4 call 0x004E9B30
        c.ecx = c.eax;  // 004DB8F9 mov ecx, eax
        CallAt(c, 0x00461030, 0x004DB900);  // 004DB8FB call 0x00461030
        c.ecx = R32(0x8CD314u);  // 004DB900 mov ecx, [0x008CD314]
        c.edx = c.esp + 0x30u;  // 004DB906 lea edx, [esp+0x30]
        Push(c, c.edx);  // 004DB90A push edx
        Push(c, c.esi);  // 004DB90B push esi
        W32(c.eax, c.ecx);  // 004DB90C mov [eax], ecx
        W32(c.esp + 0x38u, 0x3BDA2Eu);  // 004DB90E mov dword ptr [esp+0x38], 0x3BDA2E
        CallAt(c, 0x0011DB20, 0x004DB91B);  // 004DB916 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 004DB91B add esp, 0x04
        if (c.eax == 0) {  // 004DB920 jnz 0x004DB927
            c.eax = 0x922E94u;  // 004DB922 mov eax, 0x922E94
        }
        Push(c, 0xCBA2ABE2u);  // 004DB927 push 0xCBA2ABE2
        c.ecx = c.eax;  // 004DB92C mov ecx, eax
        CallAt(c, 0x004E9B30, 0x004DB933);  // 004DB92E call 0x004E9B30
        c.ecx = c.eax;  // 004DB933 mov ecx, eax
        CallAt(c, 0x00461030, 0x004DB93A);  // 004DB935 call 0x00461030
        c.ecx = R32(0x8CD32Cu);  // 004DB93A mov ecx, [0x008CD32C]
        c.edx = c.esp + 0x30u;  // 004DB940 lea edx, [esp+0x30]
        Push(c, c.edx);  // 004DB944 push edx
        Push(c, c.esi);  // 004DB945 push esi
        W32(c.eax, c.ecx);  // 004DB946 mov [eax], ecx
        W32(c.esp + 0x38u, 0x32AA25u);  // 004DB948 mov dword ptr [esp+0x38], 0x32AA25
        CallAt(c, 0x0011DB20, 0x004DB955);  // 004DB950 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 004DB955 add esp, 0x04
        if (c.eax == 0) {  // 004DB95A jnz 0x004DB961
            c.eax = 0x922E94u;  // 004DB95C mov eax, 0x922E94
        }
        Push(c, 0xCBA2ABE2u);  // 004DB961 push 0xCBA2ABE2
        c.ecx = c.eax;  // 004DB966 mov ecx, eax
        CallAt(c, 0x004E9B30, 0x004DB96D);  // 004DB968 call 0x004E9B30
        c.ecx = c.eax;  // 004DB96D mov ecx, eax
        CallAt(c, 0x00461030, 0x004DB974);  // 004DB96F call 0x00461030
        c.ecx = R32(0x8CD2F0u);  // 004DB974 mov ecx, [0x008CD2F0]
        c.edx = c.esp + 0x30u;  // 004DB97A lea edx, [esp+0x30]
        Push(c, c.edx);  // 004DB97E push edx
        Push(c, c.esi);  // 004DB97F push esi
        W32(c.eax, c.ecx);  // 004DB980 mov [eax], ecx
        W32(c.esp + 0x38u, 0x351DE5u);  // 004DB982 mov dword ptr [esp+0x38], 0x351DE5
        CallAt(c, 0x0011DB20, 0x004DB98F);  // 004DB98A call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 004DB98F add esp, 0x04
        if (c.eax == 0) {  // 004DB994 jnz 0x004DB99B
            c.eax = 0x922E94u;  // 004DB996 mov eax, 0x922E94
        }
        Push(c, 0xCBA2ABE2u);  // 004DB99B push 0xCBA2ABE2
        c.ecx = c.eax;  // 004DB9A0 mov ecx, eax
        CallAt(c, 0x004E9B30, 0x004DB9A7);  // 004DB9A2 call 0x004E9B30
        c.ecx = c.eax;  // 004DB9A7 mov ecx, eax
        CallAt(c, 0x00461030, 0x004DB9AE);  // 004DB9A9 call 0x00461030
        c.ecx = R32(0x8CD308u);  // 004DB9AE mov ecx, [0x008CD308]
        c.edx = c.esp + 0x30u;  // 004DB9B4 lea edx, [esp+0x30]
        Push(c, c.edx);  // 004DB9B8 push edx
        Push(c, c.esi);  // 004DB9B9 push esi
        W32(c.eax, c.ecx);  // 004DB9BA mov [eax], ecx
        W32(c.esp + 0x38u, 0xEF455C08u);  // 004DB9BC mov dword ptr [esp+0x38], 0xEF455C08
        CallAt(c, 0x0011DB20, 0x004DB9C9);  // 004DB9C4 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 004DB9C9 add esp, 0x04
        if (c.eax == 0) {  // 004DB9CE jnz 0x004DB9D5
            c.eax = 0x922E94u;  // 004DB9D0 mov eax, 0x922E94
        }
        Push(c, 0xCBA2ABE2u);  // 004DB9D5 push 0xCBA2ABE2
        c.ecx = c.eax;  // 004DB9DA mov ecx, eax
        CallAt(c, 0x004E9B30, 0x004DB9E1);  // 004DB9DC call 0x004E9B30
        c.ecx = c.eax;  // 004DB9E1 mov ecx, eax
        CallAt(c, 0x00461030, 0x004DB9E8);  // 004DB9E3 call 0x00461030
        c.ecx = R32(0x8CD344u);  // 004DB9E8 mov ecx, [0x008CD344]
        goto loc_004DBB63;  // 004DB9EE jmp 0x004DBB63
    }
    if (c.eax != 0x2u) goto loc_004DBBC6;  // 004DB9F6 jnz 0x004DBBC6
    c.esi = R32(c.esp + 0x28u);  // 004DB9FC mov esi, [esp+0x28]
    Push(c, 0x7FF370u);  // 004DBA00 push 0x7FF370
    Push(c, c.esi);  // 004DBA05 push esi
    CallAt(c, 0x0011DB20, 0x004DBA0B);  // 004DBA06 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 004DBA0B add esp, 0x04
    if (c.eax == 0) {  // 004DBA10 jnz 0x004DBA17
        c.eax = 0x922E94u;  // 004DBA12 mov eax, 0x922E94
    }
    Push(c, 0x1B231515u);  // 004DBA17 push 0x1B231515
    c.ecx = c.eax;  // 004DBA1C mov ecx, eax
    CallAt(c, 0x00458DA0, 0x004DBA23);  // 004DBA1E call 0x00458DA0
    c.ecx = c.eax;  // 004DBA23 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x004DBA2A);  // 004DBA25 call 0x0011DD20
    Push(c, 0x7FF368u);  // 004DBA2A push 0x7FF368
    Push(c, c.ecx);  // 004DBA2F push ecx
    c.eax = c.esp;  // 004DBA30 mov eax, esp
    W32(c.eax, c.esi);  // 004DBA32 mov [eax], esi
    CallAt(c, 0x0012C840, 0x004DBA39);  // 004DBA34 call 0x0012C840
    c.esp = c.esp + 0x4u;  // 004DBA39 add esp, 0x04
    c.ecx = c.eax;  // 004DBA3C mov ecx, eax
    CallAt(c, 0x0011DD20, 0x004DBA43);  // 004DBA3E call 0x0011DD20
    c.eax = c.esp + 0x30u;  // 004DBA43 lea eax, [esp+0x30]
    Push(c, c.eax);  // 004DBA47 push eax
    Push(c, c.esi);  // 004DBA48 push esi
    W32(c.esp + 0x38u, 0xE2651DF9u);  // 004DBA49 mov dword ptr [esp+0x38], 0xE2651DF9
    CallAt(c, 0x0011DB20, 0x004DBA56);  // 004DBA51 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 004DBA56 add esp, 0x04
    if (c.eax == 0) {  // 004DBA5B jnz 0x004DBA62
        c.eax = 0x922E94u;  // 004DBA5D mov eax, 0x922E94
    }
    Push(c, 0xCBA2ABE2u);  // 004DBA62 push 0xCBA2ABE2
    c.ecx = c.eax;  // 004DBA67 mov ecx, eax
    CallAt(c, 0x004E9B30, 0x004DBA6E);  // 004DBA69 call 0x004E9B30
    c.ecx = c.eax;  // 004DBA6E mov ecx, eax
    CallAt(c, 0x00461030, 0x004DBA75);  // 004DBA70 call 0x00461030
    c.ecx = R32(0x8CD368u);  // 004DBA75 mov ecx, [0x008CD368]
    c.edx = c.esp + 0x30u;  // 004DBA7B lea edx, [esp+0x30]
    Push(c, c.edx);  // 004DBA7F push edx
    Push(c, c.esi);  // 004DBA80 push esi
    W32(c.eax, c.ecx);  // 004DBA81 mov [eax], ecx
    W32(c.esp + 0x38u, 0x3BDA2Eu);  // 004DBA83 mov dword ptr [esp+0x38], 0x3BDA2E
    CallAt(c, 0x0011DB20, 0x004DBA90);  // 004DBA8B call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 004DBA90 add esp, 0x04
    if (c.eax == 0) {  // 004DBA95 jnz 0x004DBA9C
        c.eax = 0x922E94u;  // 004DBA97 mov eax, 0x922E94
    }
    Push(c, 0xCBA2ABE2u);  // 004DBA9C push 0xCBA2ABE2
    c.ecx = c.eax;  // 004DBAA1 mov ecx, eax
    CallAt(c, 0x004E9B30, 0x004DBAA8);  // 004DBAA3 call 0x004E9B30
    c.ecx = c.eax;  // 004DBAA8 mov ecx, eax
    CallAt(c, 0x00461030, 0x004DBAAF);  // 004DBAAA call 0x00461030
    c.ecx = R32(0x8CD374u);  // 004DBAAF mov ecx, [0x008CD374]
    c.edx = c.esp + 0x30u;  // 004DBAB5 lea edx, [esp+0x30]
    Push(c, c.edx);  // 004DBAB9 push edx
    Push(c, c.esi);  // 004DBABA push esi
    W32(c.eax, c.ecx);  // 004DBABB mov [eax], ecx
    W32(c.esp + 0x38u, 0x32AA25u);  // 004DBABD mov dword ptr [esp+0x38], 0x32AA25
    CallAt(c, 0x0011DB20, 0x004DBACA);  // 004DBAC5 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 004DBACA add esp, 0x04
    if (c.eax == 0) {  // 004DBACF jnz 0x004DBAD6
        c.eax = 0x922E94u;  // 004DBAD1 mov eax, 0x922E94
    }
    Push(c, 0xCBA2ABE2u);  // 004DBAD6 push 0xCBA2ABE2
    c.ecx = c.eax;  // 004DBADB mov ecx, eax
    CallAt(c, 0x004E9B30, 0x004DBAE2);  // 004DBADD call 0x004E9B30
    c.ecx = c.eax;  // 004DBAE2 mov ecx, eax
    CallAt(c, 0x00461030, 0x004DBAE9);  // 004DBAE4 call 0x00461030
    c.ecx = R32(0x8CD350u);  // 004DBAE9 mov ecx, [0x008CD350]
    c.edx = c.esp + 0x30u;  // 004DBAEF lea edx, [esp+0x30]
    Push(c, c.edx);  // 004DBAF3 push edx
    Push(c, c.esi);  // 004DBAF4 push esi
    W32(c.eax, c.ecx);  // 004DBAF5 mov [eax], ecx
    W32(c.esp + 0x38u, 0x351DE5u);  // 004DBAF7 mov dword ptr [esp+0x38], 0x351DE5
    CallAt(c, 0x0011DB20, 0x004DBB04);  // 004DBAFF call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 004DBB04 add esp, 0x04
    if (c.eax == 0) {  // 004DBB09 jnz 0x004DBB10
        c.eax = 0x922E94u;  // 004DBB0B mov eax, 0x922E94
    }
    Push(c, 0xCBA2ABE2u);  // 004DBB10 push 0xCBA2ABE2
    c.ecx = c.eax;  // 004DBB15 mov ecx, eax
    CallAt(c, 0x004E9B30, 0x004DBB1C);  // 004DBB17 call 0x004E9B30
    c.ecx = c.eax;  // 004DBB1C mov ecx, eax
    CallAt(c, 0x00461030, 0x004DBB23);  // 004DBB1E call 0x00461030
    c.ecx = R32(0x8CD35Cu);  // 004DBB23 mov ecx, [0x008CD35C]
    c.edx = c.esp + 0x30u;  // 004DBB29 lea edx, [esp+0x30]
    Push(c, c.edx);  // 004DBB2D push edx
    Push(c, c.esi);  // 004DBB2E push esi
    W32(c.eax, c.ecx);  // 004DBB2F mov [eax], ecx
    W32(c.esp + 0x38u, 0xEF455C08u);  // 004DBB31 mov dword ptr [esp+0x38], 0xEF455C08
    CallAt(c, 0x0011DB20, 0x004DBB3E);  // 004DBB39 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 004DBB3E add esp, 0x04
    if (c.eax == 0) {  // 004DBB43 jnz 0x004DBB4A
        c.eax = 0x922E94u;  // 004DBB45 mov eax, 0x922E94
    }
    Push(c, 0xCBA2ABE2u);  // 004DBB4A push 0xCBA2ABE2
    c.ecx = c.eax;  // 004DBB4F mov ecx, eax
    CallAt(c, 0x004E9B30, 0x004DBB56);  // 004DBB51 call 0x004E9B30
    c.ecx = c.eax;  // 004DBB56 mov ecx, eax
    CallAt(c, 0x00461030, 0x004DBB5D);  // 004DBB58 call 0x00461030
    c.ecx = R32(0x8CD380u);  // 004DBB5D mov ecx, [0x008CD380]
loc_004DBB63:
    c.xmm[0] = X86Xmm{};  // 004DBB63 xorps xmm0, xmm0
    Push(c, c.esi);  // 004DBB66 push esi
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 004DBB67 movss [esp+0x18], xmm0
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 004DBB6D movss [esp+0x14], xmm0
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 004DBB73 movss [esp+0x10], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 004DBB79 movss [esp+0x24], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 004DBB7F movss [esp+0x20], xmm0
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 004DBB85 movss [esp+0x1C], xmm0
    W32(c.eax, c.ecx);  // 004DBB8B mov [eax], ecx
    CallAt(c, 0x0011DB20, 0x004DBB92);  // 004DBB8D call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 004DBB92 add esp, 0x04
    if (c.eax == 0) {  // 004DBB97 jnz 0x004DBB9E
        c.eax = 0x922E94u;  // 004DBB99 mov eax, 0x922E94
    }
    c.ecx = c.eax;  // 004DBB9E mov ecx, eax
    Push(c, 0x1B231515u);  // 004DBBA0 push 0x1B231515
    CallAt(c, 0x00458DA0, 0x004DBBAA);  // 004DBBA5 call 0x00458DA0
    Push(c, 0x0u);  // 004DBBAA push 0x00
    c.edx = c.esp + 0x1Cu;  // 004DBBAC lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004DBBB0 push edx
    c.edx = R32(c.esp + 0x34u);  // 004DBBB1 mov edx, [esp+0x34]
    c.ecx = c.esp + 0x14u;  // 004DBBB5 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 004DBBB9 push ecx
    Push(c, c.eax);  // 004DBBBA push eax
    Push(c, c.edx);  // 004DBBBB push edx
    Push(c, c.esi);  // 004DBBBC push esi
    CallAt(c, R32(0x9224F4u), 0x004DBBC3);  // 004DBBBD call [0x009224F4]
    c.esp = c.esp + 0x18u;  // 004DBBC3 add esp, 0x18
loc_004DBBC6:
    c.edi = Pop(c);  // 004DBBC6 pop edi
    c.esi = Pop(c);  // 004DBBC7 pop esi
    c.ebx = Pop(c);  // 004DBBC8 pop ebx
    c.esp = c.esp + 0x18u;  // 004DBBC9 add esp, 0x18
    return Ret(c);  // 004DBBCC ret
}

// BroLvl_tunisia_Event4Panzers (004E64D0): the texts friendlytank_2, friendlytank_3, event4_panzer_1_spot, panzeriv, event4_panzer_1, v_panzeriv_desert, event4_panzer_2_spot, event4_panzer_2; calls ScriptString_FromText, ScriptString_Release, DynArray_Resize; the script interface's 0x9221C4, 0x922214, 0x922BA0, 0x922B20, 0x9222FC, 0x922928, 0x92216C; an SEH frame
void BroLvl_tunisia_Event4Panzers(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 004E64D0 push 0xFFFFFFFF
    Push(c, 0x345AC4u);  // 004E64D2 push 0x345AC4
    c.eax = R32(c.fs_base);  // 004E64D7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004E64DD push eax
    W32(c.fs_base, c.esp);  // 004E64DE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x3Cu;  // 004E64E5 sub esp, 0x3C
    c.eax = R32(0x921D6Cu);  // 004E64E8 mov eax, [0x00921D6C]
    Push(c, c.ebx);  // 004E64ED push ebx
    c.ebx = 0u;  // 004E64EE xor ebx, ebx
    W32(c.eax + 0x900u, c.ebx);  // 004E64F0 mov [eax+0x900], ebx
    c.ecx = R32(0x921D6Cu);  // 004E64F6 mov ecx, [0x00921D6C]
    W8(c.ecx + 0x94Cu, uint8_t((c.ebx & 0xFF)));  // 004E64FC mov byte ptr [ecx+0x94C], bl
    c.edx = R32(0x921D6Cu);  // 004E6502 mov edx, [0x00921D6C]
    W8(c.edx + 0x849u, uint8_t((c.ebx & 0xFF)));  // 004E6508 mov byte ptr [edx+0x849], bl
    c.eax = R32(0x921D6Cu);  // 004E650E mov eax, [0x00921D6C]
    W8(c.eax + 0x84Au, uint8_t((c.ebx & 0xFF)));  // 004E6513 mov byte ptr [eax+0x84A], bl
    c.ecx = R32(0x921D6Cu);  // 004E6519 mov ecx, [0x00921D6C]
    W8(c.ecx + 0x904u, uint8_t((c.ebx & 0xFF)));  // 004E651F mov byte ptr [ecx+0x904], bl
    c.edx = R32(0x921D6Cu);  // 004E6525 mov edx, [0x00921D6C]
    W8(c.edx + 0x890u, uint8_t(0x1u));  // 004E652B mov byte ptr [edx+0x890], 0x01
    c.eax = R32(0x921D6Cu);  // 004E6532 mov eax, [0x00921D6C]
    W8(c.eax + 0x8A0u, uint8_t((c.ebx & 0xFF)));  // 004E6537 mov byte ptr [eax+0x8A0], bl
    c.ecx = R32(0x921D6Cu);  // 004E653D mov ecx, [0x00921D6C]
    Push(c, c.esi);  // 004E6543 push esi
    W8(c.ecx + 0x8C4u, uint8_t((c.ebx & 0xFF)));  // 004E6544 mov byte ptr [ecx+0x8C4], bl
    c.edx = R32(0x921D6Cu);  // 004E654A mov edx, [0x00921D6C]
    Push(c, c.edi);  // 004E6550 push edi
    Push(c, 0x7FF234u);  // 004E6551 push 0x7FF234
    c.ecx = c.esp + 0x10u;  // 004E6556 lea ecx, [esp+0x10]
    W32(c.edx + 0x88Cu, 0x1u);  // 004E655A mov dword ptr [edx+0x88C], 0x01
    CallAt(c, 0x0011EB50, 0x004E6569);  // 004E6564 call 0x0011EB50
    Push(c, c.ebx);  // 004E6569 push ebx
    Push(c, c.ebx);  // 004E656A push ebx
    Push(c, c.ebx);  // 004E656B push ebx
    c.eax = c.esp + 0x18u;  // 004E656C lea eax, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 004E6570 push 0xD786B4C
    Push(c, c.eax);  // 004E6575 push eax
    W32(c.esp + 0x64u, c.ebx);  // 004E6576 mov [esp+0x64], ebx
    CallAt(c, R32(0x9221C4u), 0x004E6580);  // 004E657A call [0x009221C4]
    c.ecx = R32(0x921D6Cu);  // 004E6580 mov ecx, [0x00921D6C]
    W32(c.ecx + 0x8BCu, c.eax);  // 004E6586 mov [ecx+0x8BC], eax
    c.edi = c.edi | 0xFFFFFFFFu;  // 004E658C or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 004E658F add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 004E6592 lea ecx, [esp+0x0C]
    W32(c.esp + 0x50u, c.edi);  // 004E6596 mov [esp+0x50], edi
    CallAt(c, 0x0011D640, 0x004E659F);  // 004E659A call 0x0011D640
    Push(c, 0x7FF214u);  // 004E659F push 0x7FF214
    c.ecx = c.esp + 0x10u;  // 004E65A4 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x004E65AD);  // 004E65A8 call 0x0011EB50
    Push(c, c.ebx);  // 004E65AD push ebx
    Push(c, c.ebx);  // 004E65AE push ebx
    Push(c, c.ebx);  // 004E65AF push ebx
    c.edx = c.esp + 0x18u;  // 004E65B0 lea edx, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 004E65B4 push 0xD786B4C
    Push(c, c.edx);  // 004E65B9 push edx
    W32(c.esp + 0x64u, 0x1u);  // 004E65BA mov dword ptr [esp+0x64], 0x01
    CallAt(c, R32(0x9221C4u), 0x004E65C8);  // 004E65C2 call [0x009221C4]
    c.ecx = R32(0x921D6Cu);  // 004E65C8 mov ecx, [0x00921D6C]
    W32(c.ecx + 0x874u, c.eax);  // 004E65CE mov [ecx+0x874], eax
    c.esp = c.esp + 0x14u;  // 004E65D4 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 004E65D7 lea ecx, [esp+0x0C]
    W32(c.esp + 0x50u, c.edi);  // 004E65DB mov [esp+0x50], edi
    CallAt(c, 0x0011D640, 0x004E65E4);  // 004E65DF call 0x0011D640
    Push(c, 0x7FDE78u);  // 004E65E4 push 0x7FDE78
    c.ecx = c.esp + 0x10u;  // 004E65E9 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x004E65F2);  // 004E65ED call 0x0011EB50
    Push(c, c.ebx);  // 004E65F2 push ebx
    Push(c, c.ebx);  // 004E65F3 push ebx
    Push(c, c.ebx);  // 004E65F4 push ebx
    c.edx = c.esp + 0x18u;  // 004E65F5 lea edx, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 004E65F9 push 0xD786B4C
    Push(c, c.edx);  // 004E65FE push edx
    W32(c.esp + 0x64u, 0x2u);  // 004E65FF mov dword ptr [esp+0x64], 0x02
    CallAt(c, R32(0x9221C4u), 0x004E660D);  // 004E6607 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004E660D add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 004E6610 lea ecx, [esp+0x0C]
    c.esi = c.eax;  // 004E6614 mov esi, eax
    W32(c.esp + 0x50u, c.edi);  // 004E6616 mov [esp+0x50], edi
    CallAt(c, 0x0011D640, 0x004E661F);  // 004E661A call 0x0011D640
    Push(c, c.esi);  // 004E661F push esi
    CallAt(c, R32(0x922214u), 0x004E6626);  // 004E6620 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004E6626 add esp, 0x04
    if (c.eax != 0) {  // 004E662B jz 0x004E66F9
        Push(c, 0x7F755Cu);  // 004E6631 push 0x7F755C
        c.ecx = c.esp + 0x18u;  // 004E6636 lea ecx, [esp+0x18]
        CallAt(c, 0x0011EB50, 0x004E663F);  // 004E663A call 0x0011EB50
        Push(c, 0x7FEEB4u);  // 004E663F push 0x7FEEB4
        c.ecx = c.esp + 0x14u;  // 004E6644 lea ecx, [esp+0x14]
        W32(c.esp + 0x54u, 0x3u);  // 004E6648 mov dword ptr [esp+0x54], 0x03
        CallAt(c, 0x0011EB50, 0x004E6655);  // 004E6650 call 0x0011EB50
        Push(c, 0x7FE6F8u);  // 004E6655 push 0x7FE6F8
        c.ecx = c.esp + 0x10u;  // 004E665A lea ecx, [esp+0x10]
        W8(c.esp + 0x54u, uint8_t(0x4u));  // 004E665E mov byte ptr [esp+0x54], 0x04
        CallAt(c, 0x0011EB50, 0x004E6668);  // 004E6663 call 0x0011EB50
        c.eax = c.esp + 0x30u;  // 004E6668 lea eax, [esp+0x30]
        Push(c, c.esi);  // 004E666C push esi
        Push(c, c.eax);  // 004E666D push eax
        W8(c.esp + 0x58u, uint8_t(0x5u));  // 004E666E mov byte ptr [esp+0x58], 0x05
        CallAt(c, R32(0x922BA0u), 0x004E6679);  // 004E6673 call [0x00922BA0]
        c.ecx = R32(c.eax);  // 004E6679 mov ecx, [eax]
        W32(c.esp + 0x20u, c.ecx);  // 004E667B mov [esp+0x20], ecx
        c.edx = R32(c.eax + 0x4u);  // 004E667F mov edx, [eax+0x04]
        W32(c.esp + 0x24u, c.edx);  // 004E6682 mov [esp+0x24], edx
        c.eax = R32(c.eax + 0x8u);  // 004E6686 mov eax, [eax+0x08]
        c.ecx = c.esp + 0x44u;  // 004E6689 lea ecx, [esp+0x44]
        Push(c, c.esi);  // 004E668D push esi
        Push(c, c.ecx);  // 004E668E push ecx
        W32(c.esp + 0x30u, c.eax);  // 004E668F mov [esp+0x30], eax
        CallAt(c, R32(0x922B20u), 0x004E6699);  // 004E6693 call [0x00922B20]
        c.edx = R32(c.eax);  // 004E6699 mov edx, [eax]
        W32(c.esp + 0x34u, c.edx);  // 004E669B mov [esp+0x34], edx
        c.ecx = R32(c.eax + 0x4u);  // 004E669F mov ecx, [eax+0x04]
        W32(c.esp + 0x38u, c.ecx);  // 004E66A2 mov [esp+0x38], ecx
        c.edx = R32(c.eax + 0x8u);  // 004E66A6 mov edx, [eax+0x08]
        Push(c, c.ebx);  // 004E66A9 push ebx
        c.eax = c.esp + 0x2Cu;  // 004E66AA lea eax, [esp+0x2C]
        Push(c, c.eax);  // 004E66AE push eax
        c.ecx = c.esp + 0x3Cu;  // 004E66AF lea ecx, [esp+0x3C]
        Push(c, c.ecx);  // 004E66B3 push ecx
        W32(c.esp + 0x48u, c.edx);  // 004E66B4 mov [esp+0x48], edx
        c.edx = c.esp + 0x30u;  // 004E66B8 lea edx, [esp+0x30]
        Push(c, c.edx);  // 004E66BC push edx
        c.eax = c.esp + 0x30u;  // 004E66BD lea eax, [esp+0x30]
        Push(c, c.eax);  // 004E66C1 push eax
        c.ecx = c.esp + 0x30u;  // 004E66C2 lea ecx, [esp+0x30]
        Push(c, c.ecx);  // 004E66C6 push ecx
        CallAt(c, R32(0x9222FCu), 0x004E66CD);  // 004E66C7 call [0x009222FC]
        c.esp = c.esp + 0x28u;  // 004E66CD add esp, 0x28
        c.ecx = c.esp + 0xCu;  // 004E66D0 lea ecx, [esp+0x0C]
        W8(c.esp + 0x50u, uint8_t(0x4u));  // 004E66D4 mov byte ptr [esp+0x50], 0x04
        CallAt(c, 0x0011D640, 0x004E66DE);  // 004E66D9 call 0x0011D640
        c.ecx = c.esp + 0x10u;  // 004E66DE lea ecx, [esp+0x10]
        W8(c.esp + 0x50u, uint8_t(0x3u));  // 004E66E2 mov byte ptr [esp+0x50], 0x03
        CallAt(c, 0x0011D640, 0x004E66EC);  // 004E66E7 call 0x0011D640
        c.ecx = c.esp + 0x14u;  // 004E66EC lea ecx, [esp+0x14]
        W32(c.esp + 0x50u, c.edi);  // 004E66F0 mov [esp+0x50], edi
        CallAt(c, 0x0011D640, 0x004E66F9);  // 004E66F4 call 0x0011D640
    }
    Push(c, 0x7FDE48u);  // 004E66F9 push 0x7FDE48
    c.ecx = c.esp + 0x18u;  // 004E66FE lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004E6707);  // 004E6702 call 0x0011EB50
    Push(c, c.ebx);  // 004E6707 push ebx
    Push(c, c.ebx);  // 004E6708 push ebx
    Push(c, c.ebx);  // 004E6709 push ebx
    c.edx = c.esp + 0x20u;  // 004E670A lea edx, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 004E670E push 0xD786B4C
    Push(c, c.edx);  // 004E6713 push edx
    W32(c.esp + 0x64u, 0x6u);  // 004E6714 mov dword ptr [esp+0x64], 0x06
    CallAt(c, R32(0x9221C4u), 0x004E6722);  // 004E671C call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004E6722 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 004E6725 lea ecx, [esp+0x14]
    c.esi = c.eax;  // 004E6729 mov esi, eax
    W32(c.esp + 0x50u, c.edi);  // 004E672B mov [esp+0x50], edi
    CallAt(c, 0x0011D640, 0x004E6734);  // 004E672F call 0x0011D640
    Push(c, c.esi);  // 004E6734 push esi
    CallAt(c, R32(0x922214u), 0x004E673B);  // 004E6735 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004E673B add esp, 0x04
    if (c.eax != 0) {  // 004E6740 jz 0x004E680E
        Push(c, 0x7F755Cu);  // 004E6746 push 0x7F755C
        c.ecx = c.esp + 0x10u;  // 004E674B lea ecx, [esp+0x10]
        CallAt(c, 0x0011EB50, 0x004E6754);  // 004E674F call 0x0011EB50
        Push(c, 0x7FEE78u);  // 004E6754 push 0x7FEE78
        c.ecx = c.esp + 0x14u;  // 004E6759 lea ecx, [esp+0x14]
        W32(c.esp + 0x54u, 0x7u);  // 004E675D mov dword ptr [esp+0x54], 0x07
        CallAt(c, 0x0011EB50, 0x004E676A);  // 004E6765 call 0x0011EB50
        Push(c, 0x7FE6F8u);  // 004E676A push 0x7FE6F8
        c.ecx = c.esp + 0x18u;  // 004E676F lea ecx, [esp+0x18]
        W8(c.esp + 0x54u, uint8_t(0x8u));  // 004E6773 mov byte ptr [esp+0x54], 0x08
        CallAt(c, 0x0011EB50, 0x004E677D);  // 004E6778 call 0x0011EB50
        c.eax = c.esp + 0x3Cu;  // 004E677D lea eax, [esp+0x3C]
        Push(c, c.esi);  // 004E6781 push esi
        Push(c, c.eax);  // 004E6782 push eax
        W8(c.esp + 0x58u, uint8_t(0x9u));  // 004E6783 mov byte ptr [esp+0x58], 0x09
        CallAt(c, R32(0x922BA0u), 0x004E678E);  // 004E6788 call [0x00922BA0]
        c.ecx = R32(c.eax);  // 004E678E mov ecx, [eax]
        W32(c.esp + 0x2Cu, c.ecx);  // 004E6790 mov [esp+0x2C], ecx
        c.edx = R32(c.eax + 0x4u);  // 004E6794 mov edx, [eax+0x04]
        W32(c.esp + 0x30u, c.edx);  // 004E6797 mov [esp+0x30], edx
        c.eax = R32(c.eax + 0x8u);  // 004E679B mov eax, [eax+0x08]
        c.ecx = c.esp + 0x38u;  // 004E679E lea ecx, [esp+0x38]
        Push(c, c.esi);  // 004E67A2 push esi
        Push(c, c.ecx);  // 004E67A3 push ecx
        W32(c.esp + 0x3Cu, c.eax);  // 004E67A4 mov [esp+0x3C], eax
        CallAt(c, R32(0x922B20u), 0x004E67AE);  // 004E67A8 call [0x00922B20]
        c.edx = R32(c.eax);  // 004E67AE mov edx, [eax]
        W32(c.esp + 0x28u, c.edx);  // 004E67B0 mov [esp+0x28], edx
        c.ecx = R32(c.eax + 0x4u);  // 004E67B4 mov ecx, [eax+0x04]
        W32(c.esp + 0x2Cu, c.ecx);  // 004E67B7 mov [esp+0x2C], ecx
        c.edx = R32(c.eax + 0x8u);  // 004E67BB mov edx, [eax+0x08]
        Push(c, c.ebx);  // 004E67BE push ebx
        c.eax = c.esp + 0x38u;  // 004E67BF lea eax, [esp+0x38]
        Push(c, c.eax);  // 004E67C3 push eax
        c.ecx = c.esp + 0x30u;  // 004E67C4 lea ecx, [esp+0x30]
        Push(c, c.ecx);  // 004E67C8 push ecx
        W32(c.esp + 0x3Cu, c.edx);  // 004E67C9 mov [esp+0x3C], edx
        c.edx = c.esp + 0x28u;  // 004E67CD lea edx, [esp+0x28]
        Push(c, c.edx);  // 004E67D1 push edx
        c.eax = c.esp + 0x30u;  // 004E67D2 lea eax, [esp+0x30]
        Push(c, c.eax);  // 004E67D6 push eax
        c.ecx = c.esp + 0x38u;  // 004E67D7 lea ecx, [esp+0x38]
        Push(c, c.ecx);  // 004E67DB push ecx
        CallAt(c, R32(0x9222FCu), 0x004E67E2);  // 004E67DC call [0x009222FC]
        c.esp = c.esp + 0x28u;  // 004E67E2 add esp, 0x28
        c.ecx = c.esp + 0x14u;  // 004E67E5 lea ecx, [esp+0x14]
        W8(c.esp + 0x50u, uint8_t(0x8u));  // 004E67E9 mov byte ptr [esp+0x50], 0x08
        CallAt(c, 0x0011D640, 0x004E67F3);  // 004E67EE call 0x0011D640
        c.ecx = c.esp + 0x10u;  // 004E67F3 lea ecx, [esp+0x10]
        W8(c.esp + 0x50u, uint8_t(0x7u));  // 004E67F7 mov byte ptr [esp+0x50], 0x07
        CallAt(c, 0x0011D640, 0x004E6801);  // 004E67FC call 0x0011D640
        c.ecx = c.esp + 0xCu;  // 004E6801 lea ecx, [esp+0x0C]
        W32(c.esp + 0x50u, c.edi);  // 004E6805 mov [esp+0x50], edi
        CallAt(c, 0x0011D640, 0x004E680E);  // 004E6809 call 0x0011D640
    }
    c.esi = R32(0x921D6Cu);  // 004E680E mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x914u);  // 004E6814 mov eax, [esi+0x914]
    c.esi = c.esi + 0x90Cu;  // 004E681A add esi, 0x90C
    if (c.eax <= c.ebx) {  // 004E6822 jnbe 0x004E682F
        Push(c, 0x4u);  // 004E6824 push 0x04
        Push(c, 0x1u);  // 004E6826 push 0x01
        c.ecx = c.esi;  // 004E6828 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004E682F);  // 004E682A call 0x00015A90
    }
    c.esi = R32(c.esi);  // 004E682F mov esi, [esi]
    c.esi = R32(c.esi);  // 004E6831 mov esi, [esi]
    Push(c, 0xCu);  // 004E6833 push 0x0C
    CallAt(c, R32(0x922928u), 0x004E683B);  // 004E6835 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004E683B add esp, 0x04
    ua = c.eax; ub = c.ebx;
    c.edi = 0x4CEFF0u;  // 004E6840 mov edi, 0x4CEFF0
    if (ua != ub) {  // 004E6845 jz 0x004E6855
        W32(c.eax, 0x7F5BA0u);  // 004E6847 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, c.edi);  // 004E684D mov [eax+0x04], edi
        W32(c.eax + 0x8u, c.esi);  // 004E6850 mov [eax+0x08], esi
        goto loc_004E6857;  // 004E6853 jmp 0x004E6857
    }
    c.eax = 0u;  // 004E6855 xor eax, eax
loc_004E6857:
    Push(c, c.ebx);  // 004E6857 push ebx
    Push(c, c.eax);  // 004E6858 push eax
    Push(c, c.esi);  // 004E6859 push esi
    Push(c, c.ebx);  // 004E685A push ebx
    Push(c, c.ebx);  // 004E685B push ebx
    Push(c, c.ebx);  // 004E685C push ebx
    CallAt(c, R32(0x92216Cu), 0x004E6863);  // 004E685D call [0x0092216C]
    c.esi = R32(0x921D6Cu);  // 004E6863 mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x914u);  // 004E6869 mov eax, [esi+0x914]
    c.esi = c.esi + 0x90Cu;  // 004E686F add esi, 0x90C
    c.esp = c.esp + 0x18u;  // 004E6875 add esp, 0x18
    if (c.eax <= 0x1u) {  // 004E687B jnbe 0x004E6888
        Push(c, 0x5u);  // 004E687D push 0x05
        Push(c, 0x2u);  // 004E687F push 0x02
        c.ecx = c.esi;  // 004E6881 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004E6888);  // 004E6883 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004E6888 mov eax, [esi]
    c.esi = R32(c.eax + 0x4u);  // 004E688A mov esi, [eax+0x04]
    c.eax = c.eax + 0x4u;  // 004E688D add eax, 0x04
    Push(c, 0xCu);  // 004E6890 push 0x0C
    CallAt(c, R32(0x922928u), 0x004E6898);  // 004E6892 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004E6898 add esp, 0x04
    if (c.eax != c.ebx) {  // 004E689D jz 0x004E68AD
        W32(c.eax, 0x7F5BA0u);  // 004E689F mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, c.edi);  // 004E68A5 mov [eax+0x04], edi
        W32(c.eax + 0x8u, c.esi);  // 004E68A8 mov [eax+0x08], esi
        goto loc_004E68AF;  // 004E68AB jmp 0x004E68AF
    }
    c.eax = 0u;  // 004E68AD xor eax, eax
loc_004E68AF:
    Push(c, c.ebx);  // 004E68AF push ebx
    Push(c, c.eax);  // 004E68B0 push eax
    Push(c, c.esi);  // 004E68B1 push esi
    Push(c, c.ebx);  // 004E68B2 push ebx
    Push(c, c.ebx);  // 004E68B3 push ebx
    Push(c, c.ebx);  // 004E68B4 push ebx
    CallAt(c, R32(0x92216Cu), 0x004E68BB);  // 004E68B5 call [0x0092216C]
    c.esi = R32(0x921D6Cu);  // 004E68BB mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x914u);  // 004E68C1 mov eax, [esi+0x914]
    c.esi = c.esi + 0x90Cu;  // 004E68C7 add esi, 0x90C
    c.esp = c.esp + 0x18u;  // 004E68CD add esp, 0x18
    if (c.eax <= 0x2u) {  // 004E68D3 jnbe 0x004E68E0
        Push(c, 0x6u);  // 004E68D5 push 0x06
        Push(c, 0x3u);  // 004E68D7 push 0x03
        c.ecx = c.esi;  // 004E68D9 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004E68E0);  // 004E68DB call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004E68E0 mov eax, [esi]
    c.esi = R32(c.eax + 0x8u);  // 004E68E2 mov esi, [eax+0x08]
    c.eax = c.eax + 0x8u;  // 004E68E5 add eax, 0x08
    Push(c, 0xCu);  // 004E68E8 push 0x0C
    CallAt(c, R32(0x922928u), 0x004E68F0);  // 004E68EA call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004E68F0 add esp, 0x04
    if (c.eax != c.ebx) {  // 004E68F5 jz 0x004E6905
        W32(c.eax, 0x7F5BA0u);  // 004E68F7 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, c.edi);  // 004E68FD mov [eax+0x04], edi
        W32(c.eax + 0x8u, c.esi);  // 004E6900 mov [eax+0x08], esi
        goto loc_004E6907;  // 004E6903 jmp 0x004E6907
    }
    c.eax = 0u;  // 004E6905 xor eax, eax
loc_004E6907:
    Push(c, c.ebx);  // 004E6907 push ebx
    Push(c, c.eax);  // 004E6908 push eax
    Push(c, c.esi);  // 004E6909 push esi
    Push(c, c.ebx);  // 004E690A push ebx
    Push(c, c.ebx);  // 004E690B push ebx
    Push(c, c.ebx);  // 004E690C push ebx
    CallAt(c, R32(0x92216Cu), 0x004E6913);  // 004E690D call [0x0092216C]
    c.eax = R32(0x921D6Cu);  // 004E6913 mov eax, [0x00921D6C]
    c.esp = c.esp + 0x18u;  // 004E6918 add esp, 0x18
    if (c.eax != c.ebx) {  // 004E691D jz 0x004E6924
        c.eax = c.eax + 0x4u;  // 004E691F add eax, 0x04
        goto loc_004E6926;  // 004E6922 jmp 0x004E6926
    }
    c.eax = 0u;  // 004E6924 xor eax, eax
loc_004E6926:
    c.esi = R32(c.eax);  // 004E6926 mov esi, [eax]
    Push(c, 0xCu);  // 004E6928 push 0x0C
    CallAt(c, R32(0x922928u), 0x004E6930);  // 004E692A call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004E6930 add esp, 0x04
    if (c.eax != c.ebx) {  // 004E6935 jz 0x004E6949
        W32(c.eax, 0x7F5BA0u);  // 004E6937 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4DFF40u);  // 004E693D mov dword ptr [eax+0x04], 0x4DFF40
        W32(c.eax + 0x8u, c.esi);  // 004E6944 mov [eax+0x08], esi
        goto loc_004E694B;  // 004E6947 jmp 0x004E694B
    }
    c.eax = 0u;  // 004E6949 xor eax, eax
loc_004E694B:
    Push(c, c.ebx);  // 004E694B push ebx
    Push(c, c.eax);  // 004E694C push eax
    Push(c, c.esi);  // 004E694D push esi
    Push(c, c.ebx);  // 004E694E push ebx
    Push(c, c.ebx);  // 004E694F push ebx
    Push(c, c.ebx);  // 004E6950 push ebx
    CallAt(c, R32(0x92216Cu), 0x004E6957);  // 004E6951 call [0x0092216C]
    c.eax = R32(0x921D6Cu);  // 004E6957 mov eax, [0x00921D6C]
    c.esp = c.esp + 0x18u;  // 004E695C add esp, 0x18
    if (c.eax != c.ebx) {  // 004E6961 jz 0x004E6968
        c.eax = c.eax + 0x4u;  // 004E6963 add eax, 0x04
        goto loc_004E696A;  // 004E6966 jmp 0x004E696A
    }
    c.eax = 0u;  // 004E6968 xor eax, eax
loc_004E696A:
    c.esi = R32(c.eax);  // 004E696A mov esi, [eax]
    Push(c, 0xCu);  // 004E696C push 0x0C
    CallAt(c, R32(0x922928u), 0x004E6974);  // 004E696E call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004E6974 add esp, 0x04
    if (c.eax != c.ebx) {  // 004E6979 jz 0x004E698D
        W32(c.eax, 0x7F5BA0u);  // 004E697B mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4D1330u);  // 004E6981 mov dword ptr [eax+0x04], 0x4D1330
        W32(c.eax + 0x8u, c.esi);  // 004E6988 mov [eax+0x08], esi
        goto loc_004E698F;  // 004E698B jmp 0x004E698F
    }
    c.eax = 0u;  // 004E698D xor eax, eax
loc_004E698F:
    Push(c, c.ebx);  // 004E698F push ebx
    Push(c, c.eax);  // 004E6990 push eax
    Push(c, c.esi);  // 004E6991 push esi
    Push(c, c.ebx);  // 004E6992 push ebx
    Push(c, c.ebx);  // 004E6993 push ebx
    Push(c, c.ebx);  // 004E6994 push ebx
    CallAt(c, R32(0x92216Cu), 0x004E699B);  // 004E6995 call [0x0092216C]
    c.eax = R32(0x921D6Cu);  // 004E699B mov eax, [0x00921D6C]
    c.esp = c.esp + 0x18u;  // 004E69A0 add esp, 0x18
    if (c.eax != c.ebx) {  // 004E69A5 jz 0x004E69AC
        c.eax = c.eax + 0x4u;  // 004E69A7 add eax, 0x04
        goto loc_004E69AE;  // 004E69AA jmp 0x004E69AE
    }
    c.eax = 0u;  // 004E69AC xor eax, eax
loc_004E69AE:
    c.esi = R32(c.eax);  // 004E69AE mov esi, [eax]
    Push(c, 0xCu);  // 004E69B0 push 0x0C
    CallAt(c, R32(0x922928u), 0x004E69B8);  // 004E69B2 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004E69B8 add esp, 0x04
    if (c.eax != c.ebx) {  // 004E69BD jz 0x004E69D1
        W32(c.eax, 0x7F5BA0u);  // 004E69BF mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4D8F70u);  // 004E69C5 mov dword ptr [eax+0x04], 0x4D8F70
        W32(c.eax + 0x8u, c.esi);  // 004E69CC mov [eax+0x08], esi
        goto loc_004E69D3;  // 004E69CF jmp 0x004E69D3
    }
    c.eax = 0u;  // 004E69D1 xor eax, eax
loc_004E69D3:
    Push(c, c.ebx);  // 004E69D3 push ebx
    Push(c, c.eax);  // 004E69D4 push eax
    Push(c, c.esi);  // 004E69D5 push esi
    Push(c, c.ebx);  // 004E69D6 push ebx
    Push(c, c.ebx);  // 004E69D7 push ebx
    Push(c, c.ebx);  // 004E69D8 push ebx
    CallAt(c, R32(0x92216Cu), 0x004E69DF);  // 004E69D9 call [0x0092216C]
    c.eax = R32(0x921D6Cu);  // 004E69DF mov eax, [0x00921D6C]
    c.esp = c.esp + 0x18u;  // 004E69E4 add esp, 0x18
    if (c.eax != c.ebx) {  // 004E69E9 jz 0x004E69F0
        c.eax = c.eax + 0x4u;  // 004E69EB add eax, 0x04
        goto loc_004E69F2;  // 004E69EE jmp 0x004E69F2
    }
    c.eax = 0u;  // 004E69F0 xor eax, eax
loc_004E69F2:
    c.esi = R32(c.eax);  // 004E69F2 mov esi, [eax]
    Push(c, 0xCu);  // 004E69F4 push 0x0C
    CallAt(c, R32(0x922928u), 0x004E69FC);  // 004E69F6 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004E69FC add esp, 0x04
    if (c.eax != c.ebx) {  // 004E6A01 jz 0x004E6A15
        W32(c.eax, 0x7F5BA0u);  // 004E6A03 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4C2E30u);  // 004E6A09 mov dword ptr [eax+0x04], 0x4C2E30
        W32(c.eax + 0x8u, c.esi);  // 004E6A10 mov [eax+0x08], esi
        goto loc_004E6A17;  // 004E6A13 jmp 0x004E6A17
    }
    c.eax = 0u;  // 004E6A15 xor eax, eax
loc_004E6A17:
    Push(c, c.ebx);  // 004E6A17 push ebx
    Push(c, c.eax);  // 004E6A18 push eax
    Push(c, c.esi);  // 004E6A19 push esi
    Push(c, c.ebx);  // 004E6A1A push ebx
    Push(c, c.ebx);  // 004E6A1B push ebx
    Push(c, c.ebx);  // 004E6A1C push ebx
    CallAt(c, R32(0x92216Cu), 0x004E6A23);  // 004E6A1D call [0x0092216C]
    c.ecx = R32(c.esp + 0x60u);  // 004E6A23 mov ecx, [esp+0x60]
    c.esp = c.esp + 0x18u;  // 004E6A27 add esp, 0x18
    c.edi = Pop(c);  // 004E6A2A pop edi
    c.esi = Pop(c);  // 004E6A2B pop esi
    c.ebx = Pop(c);  // 004E6A2C pop ebx
    W32(c.fs_base, c.ecx);  // 004E6A2D mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x48u;  // 004E6A34 add esp, 0x48
    return Ret(c);  // 004E6A37 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(004C27E0) { decomp::BroLvl_tunisia_HandleEarlyEventGroups(ctx); }
DECOMP_FUNC(004C3270) { decomp::BroLvl_tunisia_Event6Extras(ctx); }
DECOMP_FUNC(004DB660) { decomp::BroLvl_tunisia_SetCrewTags(ctx); }
DECOMP_FUNC(004E64D0) { decomp::BroLvl_tunisia_Event4Panzers(ctx); }
