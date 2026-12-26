// ui/fe_bonus: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/fpu.h"
#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// st(i) of the x87 stack
inline double& ST(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }

// BonusMenu_PlaySelected (00335640): (edi the menu) plays the movie of the selected item: its file by the page (+0x7C), the campaign and [0x95EE00]
void BonusMenu_PlaySelected(X86Context& c) {
    uint32_t state = 0;
    Push(c, c.ebx);  // 00335640 push ebx
    Push(c, c.esi);  // 00335641 push esi
    c.esi = R32(0x95F4CCu);  // 00335642 mov esi, [0x0095F4CC]
    CallAt(c, 0x002C8BC0, 0x0033564D);  // 00335648 call 0x002C8BC0
    CallAt(c, 0x000C3700, 0x00335652);  // 0033564D call 0x000C3700
    c.ebx = 0x1u;  // 00335652 mov ebx, 0x01
    Push(c, c.ebx);  // 00335657 push ebx
    CallAt(c, 0x00316320, 0x0033565D);  // 00335658 call 0x00316320
    c.esp = c.esp + 0x4u;  // 0033565D add esp, 0x04
    c.esi = c.edi;  // 00335660 mov esi, edi
    CallAt(c, 0x0030DCC0, 0x00335667);  // 00335662 call 0x0030DCC0
    if (uint32_t(R16(c.edi + 0x22u)) == 0x0u) {  // 0033566C jnz 0x0033567E
        W8(0x95F46Du, uint8_t((c.ebx & 0xFF)));  // 0033566E mov byte ptr [0x0095F46D], bl
        c.esi = 0x82C528u;  // 00335674 mov esi, 0x82C528
        goto loc_003356FF;  // 00335679 jmp 0x003356FF
    }
    c.eax = R32(0x95F5DCu);  // 0033567E mov eax, [0x0095F5DC]
    if (c.eax != 0) goto loc_003356BE;  // 00335685 jnz 0x003356BE
    SetLow8(c.eax, uint32_t(R8(0x95EE00u)));  // 00335687 mov al, byte ptr [0x0095EE00]
    if ((c.eax & 0xFF) != 0) goto loc_003356E0;  // 0033568E jnz 0x003356E0
    c.eax = R32(c.edi + 0x7Cu);  // 00335690 mov eax, [edi+0x7C]
    if (c.eax != 0) goto loc_003356A4;  // 00335695 jnz 0x003356A4
loc_00335697:
    c.esi = 0x82BA00u;  // 00335697 mov esi, 0x82BA00
    W8(0x95F46Du, uint8_t((c.ebx & 0xFF)));  // 0033569C mov byte ptr [0x0095F46D], bl
    goto loc_003356FF;  // 003356A2 jmp 0x003356FF
loc_003356A4:
    if (c.eax == c.ebx) {  // 003356A6 jnz 0x003356AF
        c.esi = 0x82B9F4u;  // 003356A8 mov esi, 0x82B9F4
        goto loc_003356FF;  // 003356AD jmp 0x003356FF
    }
    if (c.eax == 0x2u) goto loc_003356C9;  // 003356B2 jz 0x003356C9
    if (c.eax == 0x3u) goto loc_003356D4;  // 003356B7 jz 0x003356D4
    state = 0x4u;  // cmp eax, 0x04
    goto loc_003356F3;  // 003356BC jmp 0x003356F3
loc_003356BE:
    if (c.eax != c.ebx) goto loc_003356E0;  // 003356C0 jnz 0x003356E0
    c.eax = R32(c.edi + 0x7Cu);  // 003356C2 mov eax, [edi+0x7C]
    if (c.eax != 0) goto loc_003356D0;  // 003356C7 jnz 0x003356D0
loc_003356C9:
    c.esi = 0x82BA24u;  // 003356C9 mov esi, 0x82BA24
    goto loc_003356FF;  // 003356CE jmp 0x003356FF
loc_003356D0:
    if (c.eax != c.ebx) goto loc_003356DB;  // 003356D2 jnz 0x003356DB
loc_003356D4:
    c.esi = 0x82BA18u;  // 003356D4 mov esi, 0x82BA18
    goto loc_003356FF;  // 003356D9 jmp 0x003356FF
loc_003356DB:
    state = 0x2u;  // cmp eax, 0x02
    goto loc_003356F3;  // 003356DE jmp 0x003356F3
loc_003356E0:
    c.eax = R32(c.edi + 0x7Cu);  // 003356E0 mov eax, [edi+0x7C]
    if (c.eax == 0) goto loc_00335697;  // 003356E5 jz 0x00335697
    if (c.eax == c.ebx) goto loc_003356C9;  // 003356E9 jz 0x003356C9
    if (c.eax == 0x2u) goto loc_003356D4;  // 003356EE jz 0x003356D4
    state = 0x3u;  // 003356F0 cmp eax, 0x03
loc_003356F3:
    c.esi = 0x82BA0Cu;  // 003356F3 mov esi, 0x82BA0C
    if (c.eax == state) goto loc_003356FF;  // 003356F8 jz 0x003356FF
    c.esi = 0x82C530u;  // 003356FA mov esi, 0x82C530
loc_003356FF:
    W8(c.edi + 0x3Cu, uint8_t((c.ebx & 0xFF)));  // 003356FF mov byte ptr [edi+0x3C], bl
    Push(c, 0x82DFEBu);  // 00335702 push 0x82DFEB
    W8(0x8DCE8Du, uint8_t((c.ebx & 0xFF)));  // 00335707 mov byte ptr [0x008DCE8D], bl
    CallAt(c, 0x00332230, 0x00335712);  // 0033570D call 0x00332230
    c.esp = c.esp + 0x4u;  // 00335712 add esp, 0x04
    c.esi = Pop(c);  // 00335715 pop esi
    W8(c.edi + 0x60u, uint8_t(0x0u));  // 00335716 mov byte ptr [edi+0x60], 0x00
    W32(c.edi + 0x84u, 0x5u);  // 0033571A mov dword ptr [edi+0x84], 0x05
    W8(c.edi + 0x3Cu, uint8_t(0x0u));  // 00335724 mov byte ptr [edi+0x3C], 0x00
    c.eax = c.edi;  // 00335728 mov eax, edi
    c.ebx = Pop(c);  // 0033572A pop ebx
    return Jump(c, 0x0031D9D0);  // 0033572B jmp 0x0031D9D0
}

// BonusMenu_Update (003357B0): (ecx the menu, the frame time; ret 4) the menu's fade, its six pictures, the page number and the texts of a frame
void BonusMenu_Update(X86Context& c) {
    uint32_t state = 0;
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    double da = 0, db = 0;
    SetLow8(c.eax, uint32_t(R8(0x95F91Eu)));  // 003357B0 mov al, byte ptr [0x0095F91E]
    c.esp = c.esp - 0x8u;  // 003357B5 sub esp, 0x08
    ua = (c.eax & 0xFF);
    Push(c, c.esi);  // 003357BA push esi
    c.esi = c.ecx;  // 003357BB mov esi, ecx
    if (ua != 0) goto loc_00335AC2;  // 003357BD jnz 0x00335AC2
    c.eax = R32(c.esp + 0x10u);  // 003357C3 mov eax, [esp+0x10]
    Push(c, c.eax);  // 003357C7 push eax
    CallAt(c, 0x00314BA0, 0x003357CD);  // 003357C8 call 0x00314BA0
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x3Cu)));  // 003357CD mov al, byte ptr [esi+0x3C]
    if ((c.eax & 0xFF) != 0) goto loc_00335B01;  // 003357D2 jnz 0x00335B01
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x44u)));  // 003357D8 mov al, byte ptr [esi+0x44]
    ua = (c.eax & 0xFF);
    LoadSS(c, 0, R32(c.esi + 0x40u));  // 003357DD movss xmm0, dword ptr [esi+0x40]
    if (ua != 0) {  // 003357E2 jz 0x00335818
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x10u));  // 003357E4 addss xmm0, [esp+0x10]
        { uint32_t ea = (uint32_t)(0x83EB10u); x87_push(c, kernel::G<double>(ea)); }  // 003357EA fld [0x0083EB10]
        W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 003357F0 movss [esp+0x10], xmm0
        x87_push(c, double(F(c.esp + 0x10u)));  // 003357F6 fld [esp+0x10]
        W32(c.esi + 0x40u, c.xmm[0].u[0]);  // 003357FA movss [esi+0x40], xmm0
        da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 003357FF fcomip st0, st1
        { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00335801 fstp st0
        if (!(da >= db)) goto loc_00335834;  // 00335803 jb 0x00335834
        LoadSS(c, 0, R32(0x83EB20u));  // 00335805 movss xmm0, dword ptr [0x0083EB20]
        W32(c.esi + 0x40u, c.xmm[0].u[0]);  // 0033580D movss [esi+0x40], xmm0
        W8(c.esi + 0x44u, uint8_t(0x0u));  // 00335812 mov byte ptr [esi+0x44], 0x00
        goto loc_00335834;  // 00335816 jmp 0x00335834
    }
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x10u);  // 00335818 subss xmm0, [esp+0x10]
    c.xmm[1] = X86Xmm{};  // 0033581E xorps xmm1, xmm1
    fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
    W32(c.esi + 0x40u, c.xmm[0].u[0]);  // 00335824 movss [esi+0x40], xmm0
    if (!(fa >= fb)) goto loc_00335834;  // 00335829 jb 0x00335834
    W32(c.esi + 0x40u, c.xmm[1].u[0]);  // 0033582B movss [esi+0x40], xmm1
    W8(c.esi + 0x44u, uint8_t(0x1u));  // 00335830 mov byte ptr [esi+0x44], 0x01
loc_00335834:
    Push(c, c.ebx);  // 00335834 push ebx
    Push(c, c.ebp);  // 00335835 push ebp
    c.ebx = c.esi + 0x48u;  // 00335836 lea ebx, [esi+0x48]
    Push(c, c.edi);  // 00335839 push edi
    c.edi = c.ebx;  // 0033583A mov edi, ebx
    c.ebp = 0x6u;  // 0033583C mov ebp, 0x06
loc_00335841:
    c.ecx = R32(c.edi);  // 00335841 mov ecx, [edi]
    c.eax = R32(c.esi + 0x40u);  // 00335843 mov eax, [esi+0x40]
    c.edx = R32(c.ecx);  // 00335846 mov edx, [ecx]
    Push(c, c.eax);  // 00335848 push eax
    CallAt(c, R32(c.edx + 0x7Cu), 0x0033584C);  // 00335849 call [edx+0x7C]
    c.edi = c.edi + 0x4u;  // 0033584C add edi, 0x04
    c.ebp = c.ebp - 1u;  // 0033584F dec ebp
    if (c.ebp != 0) goto loc_00335841;  // 00335850 jnz 0x00335841
    c.edi = 0u;  // 00335852 xor edi, edi
    c.ebp = c.ebx;  // 00335854 mov ebp, ebx
loc_00335856:
    SetLow8(c.eax, uint32_t(R8(c.esi + c.edi * 1 + 0x60u)));  // 00335856 mov al, byte ptr [esi+edi*1+0x60]
    if ((c.eax & 0xFF) == 0) {  // 0033585C jnz 0x00335868
        c.ecx = R32(c.ebp);  // 0033585E mov ecx, [ebp]
        c.edx = R32(c.ecx);  // 00335861 mov edx, [ecx]
        Push(c, 0x0u);  // 00335863 push 0x00
        CallAt(c, R32(c.edx + 0x7Cu), 0x00335868);  // 00335865 call [edx+0x7C]
    }
    c.edi = c.edi + 1u;  // 00335868 inc edi
    c.ebp = c.ebp + 0x4u;  // 00335869 add ebp, 0x04
    if (int32_t(c.edi) < int32_t(0x6u)) goto loc_00335856;  // 0033586F jl 0x00335856
    c.eax = R32(c.esi + 0x84u);  // 00335871 mov eax, [esi+0x84]
    if (c.eax != 0) {  // 00335879 jz 0x00335882
        c.eax = c.eax - 1u;  // 0033587B dec eax
        W32(c.esi + 0x84u, c.eax);  // 0033587C mov [esi+0x84], eax
    }
    c.eax = R32(c.esi + 0x84u);  // 00335882 mov eax, [esi+0x84]
    c.edi = 0x1u;  // 00335888 mov edi, 0x01
    if (c.eax == c.edi) {  // 0033588F jnz 0x003358AA
        c.eax = R32(0x95F4CCu);  // 00335891 mov eax, [0x0095F4CC]
        Push(c, 0x82CBE0u);  // 00335896 push 0x82CBE0
        W32(c.esi + 0x84u, 0x0u);  // 0033589B mov dword ptr [esi+0x84], 0x00
        CallAt(c, 0x002CE520, 0x003358AA);  // 003358A5 call 0x002CE520
    }
    SetLow16(c.eax, uint32_t(R16(c.esi + 0x22u)));  // 003358AA mov ax, word ptr [esi+0x22]
    if ((c.eax & 0xFFFF) == (c.edi & 0xFFFF)) goto loc_003358C7;  // 003358B1 jz 0x003358C7
    if ((c.eax & 0xFFFF) == 0) goto loc_003358C7;  // 003358B6 jz 0x003358C7
    c.ecx = R32(c.esi + 0x38u);  // 003358B8 mov ecx, [esi+0x38]
    c.eax = R32(c.ecx);  // 003358BB mov eax, [ecx]
    Push(c, 0x82BB64u);  // 003358BD push 0x82BB64
    CallAt(c, R32(c.eax + 0x6Cu), 0x003358C5);  // 003358C2 call [eax+0x6C]
    goto loc_003358D4;  // 003358C5 jmp 0x003358D4
loc_003358C7:
    c.ecx = R32(c.esi + 0x38u);  // 003358C7 mov ecx, [esi+0x38]
    c.edx = R32(c.ecx);  // 003358CA mov edx, [ecx]
    Push(c, 0x82BB78u);  // 003358CC push 0x82BB78
    CallAt(c, R32(c.edx + 0x6Cu), 0x003358D4);  // 003358D1 call [edx+0x6C]
loc_003358D4:
    if (uint32_t(R16(c.esi + 0x22u)) != (c.edi & 0xFFFF)) goto loc_00335AC9;  // 003358D8 jnz 0x00335AC9
    if (int32_t(R32(0x8DCF0Cu)) < int32_t(c.edi)) {  // 003358E4 jnl 0x003358EC
        W32(0x8DCF0Cu, c.edi);  // 003358E6 mov [0x008DCF0C], edi
    }
    c.eax = R32(c.esi + 0x78u);  // 003358EC mov eax, [esi+0x78]
    c.ecx = R32(c.esi + 0x7Cu);  // 003358EF mov ecx, [esi+0x7C]
    Push(c, c.eax);  // 003358F2 push eax
    c.ecx = c.ecx + 1u;  // 003358F3 inc ecx
    Push(c, c.ecx);  // 003358F4 push ecx
    c.edx = c.esp + 0x18u;  // 003358F5 lea edx, [esp+0x18]
    Push(c, 0x82BB5Cu);  // 003358F9 push 0x82BB5C
    Push(c, c.edx);  // 003358FE push edx
    CallAt(c, 0x001EE901, 0x00335904);  // 003358FF call 0x001EE901
    c.ecx = R32(c.esi + 0x74u);  // 00335904 mov ecx, [esi+0x74]
    c.eax = R32(c.ecx);  // 00335907 mov eax, [ecx]
    c.esp = c.esp + 0x10u;  // 00335909 add esp, 0x10
    c.edx = c.esp + 0x10u;  // 0033590C lea edx, [esp+0x10]
    Push(c, c.edx);  // 00335910 push edx
    CallAt(c, R32(c.eax + 0x6Cu), 0x00335914);  // 00335911 call [eax+0x6C]
    c.eax = R32(c.esi + 0x7Cu);  // 00335914 mov eax, [esi+0x7C]
    if (c.eax == 0) {  // 00335919 jnz 0x0033593D
        c.ecx = R32(c.esi + 0x68u);  // 0033591B mov ecx, [esi+0x68]
        c.eax = R32(c.ecx);  // 0033591E mov eax, [ecx]
        Push(c, 0x0u);  // 00335920 push 0x00
        CallAt(c, R32(c.eax + 0x7Cu), 0x00335925);  // 00335922 call [eax+0x7C]
        ua = R32(c.esi + 0x78u); ub = c.edi;
        c.ecx = R32(c.esi + 0x6Cu);  // 00335928 mov ecx, [esi+0x6C]
        if (int32_t(ua) > int32_t(ub)) {  // 0033592B jle 0x00335939
            c.edx = R32(c.ecx);  // 0033592D mov edx, [ecx]
            Push(c, 0x3F800000u);  // 0033592F push 0x3F800000
            CallAt(c, R32(c.edx + 0x7Cu), 0x00335937);  // 00335934 call [edx+0x7C]
            goto loc_00335966;  // 00335937 jmp 0x00335966
        }
        Push(c, 0x0u);  // 00335939 push 0x00
        goto loc_00335961;  // 0033593B jmp 0x00335961
    }
    c.ecx = R32(c.esi + 0x78u);  // 0033593D mov ecx, [esi+0x78]
    c.ecx = c.ecx - 1u;  // 00335940 dec ecx
    ua = c.eax; ub = c.ecx;
    c.ecx = R32(c.esi + 0x68u);  // 00335943 mov ecx, [esi+0x68]
    c.edx = R32(c.ecx);  // 00335946 mov edx, [ecx]
    Push(c, 0x3F800000u);  // 00335948 push 0x3F800000
    if (ua == ub) {  // 0033594D jnz 0x00335956
        CallAt(c, R32(c.edx + 0x7Cu), 0x00335952);  // 0033594F call [edx+0x7C]
        Push(c, 0x0u);  // 00335952 push 0x00
        goto loc_0033595E;  // 00335954 jmp 0x0033595E
    }
    CallAt(c, R32(c.edx + 0x7Cu), 0x00335959);  // 00335956 call [edx+0x7C]
    Push(c, 0x3F800000u);  // 00335959 push 0x3F800000
loc_0033595E:
    c.ecx = R32(c.esi + 0x6Cu);  // 0033595E mov ecx, [esi+0x6C]
loc_00335961:
    c.eax = R32(c.ecx);  // 00335961 mov eax, [ecx]
    CallAt(c, R32(c.eax + 0x7Cu), 0x00335966);  // 00335963 call [eax+0x7C]
loc_00335966:
    c.eax = R32(0x95F5DCu);  // 00335966 mov eax, [0x0095F5DC]
    if (c.eax == 0) {  // 0033596D jnz 0x00335979
        SetLow8(c.ecx, uint32_t(R8(0x95EE00u)));  // 0033596F mov cl, byte ptr [0x0095EE00]
        if ((c.ecx & 0xFF) == 0) goto loc_003359B0;  // 00335977 jz 0x003359B0
    }
    if (R32(c.esi + 0x7Cu) == 0x4u) {  // 0033597D jnz 0x0033599B
        c.ecx = R32(c.esi + 0x68u);  // 0033597F mov ecx, [esi+0x68]
        c.edx = R32(c.ecx);  // 00335982 mov edx, [ecx]
        Push(c, 0x3F800000u);  // 00335984 push 0x3F800000
        CallAt(c, R32(c.edx + 0x7Cu), 0x0033598C);  // 00335989 call [edx+0x7C]
        c.ecx = R32(c.esi + 0x6Cu);  // 0033598C mov ecx, [esi+0x6C]
        c.eax = R32(c.ecx);  // 0033598F mov eax, [ecx]
        Push(c, 0x0u);  // 00335991 push 0x00
        CallAt(c, R32(c.eax + 0x7Cu), 0x00335996);  // 00335993 call [eax+0x7C]
        c.eax = R32(0x95F5DCu);  // 00335996 mov eax, [0x0095F5DC]
    }
    if (c.eax != 0) goto loc_00335A27;  // 0033599D jnz 0x00335A27
    SetLow8(c.eax, uint32_t(R8(0x95EE00u)));  // 003359A3 mov al, byte ptr [0x0095EE00]
    if ((c.eax & 0xFF) != 0) goto loc_00335A5D;  // 003359AA jnz 0x00335A5D
loc_003359B0:
    c.eax = R32(c.esi + 0x7Cu);  // 003359B0 mov eax, [esi+0x7C]
    if (c.eax == 0) {  // 003359B5 jnz 0x003359C1
        Push(c, 0x82BB10u);  // 003359B7 push 0x82BB10
        goto loc_00335AA8;  // 003359BC jmp 0x00335AA8
    }
    if (c.eax == c.edi) {  // 003359C3 jnz 0x003359D7
        c.ecx = R32(c.esi + 0x70u);  // 003359C5 mov ecx, [esi+0x70]
        c.eax = R32(c.ecx);  // 003359C8 mov eax, [ecx]
        Push(c, 0x82BB00u);  // 003359CA push 0x82BB00
        CallAt(c, R32(c.eax + 0x6Cu), 0x003359D2);  // 003359CF call [eax+0x6C]
        goto loc_00335AB0;  // 003359D2 jmp 0x00335AB0
    }
    if (c.eax == 0x2u) {  // 003359DA jnz 0x003359E6
        Push(c, 0x82BB50u);  // 003359DC push 0x82BB50
        goto loc_00335AA8;  // 003359E1 jmp 0x00335AA8
    }
    if (c.eax == 0x3u) {  // 003359E9 jnz 0x003359FD
        c.ecx = R32(c.esi + 0x70u);  // 003359EB mov ecx, [esi+0x70]
        c.eax = R32(c.ecx);  // 003359EE mov eax, [ecx]
        Push(c, 0x82BB44u);  // 003359F0 push 0x82BB44
        CallAt(c, R32(c.eax + 0x6Cu), 0x003359F8);  // 003359F5 call [eax+0x6C]
        goto loc_00335AB0;  // 003359F8 jmp 0x00335AB0
    }
    if (c.eax == 0x4u) {  // 00335A00 jnz 0x00335A0C
        Push(c, 0x82BB34u);  // 00335A02 push 0x82BB34
        goto loc_00335AA8;  // 00335A07 jmp 0x00335AA8
    }
    state = 0x5u;  // 00335A0C cmp eax, 0x05
loc_00335A0F:
    if (c.eax != state) goto loc_00335AB0;  // 00335A0F jnz 0x00335AB0
    c.ecx = R32(c.esi + 0x70u);  // 00335A15 mov ecx, [esi+0x70]
    c.eax = R32(c.ecx);  // 00335A18 mov eax, [ecx]
    Push(c, 0x82BB24u);  // 00335A1A push 0x82BB24
    CallAt(c, R32(c.eax + 0x6Cu), 0x00335A22);  // 00335A1F call [eax+0x6C]
    goto loc_00335AB0;  // 00335A22 jmp 0x00335AB0
loc_00335A27:
    if (c.eax != c.edi) goto loc_00335A5D;  // 00335A29 jnz 0x00335A5D
    c.eax = R32(c.esi + 0x7Cu);  // 00335A2B mov eax, [esi+0x7C]
    if (c.eax == 0) {  // 00335A30 jnz 0x00335A39
        Push(c, 0x82BB50u);  // 00335A32 push 0x82BB50
        goto loc_00335AA8;  // 00335A37 jmp 0x00335AA8
    }
    if (c.eax == c.edi) {  // 00335A3B jnz 0x00335A4C
        c.ecx = R32(c.esi + 0x70u);  // 00335A3D mov ecx, [esi+0x70]
        c.eax = R32(c.ecx);  // 00335A40 mov eax, [ecx]
        Push(c, 0x82BB44u);  // 00335A42 push 0x82BB44
        CallAt(c, R32(c.eax + 0x6Cu), 0x00335A4A);  // 00335A47 call [eax+0x6C]
        goto loc_00335AB0;  // 00335A4A jmp 0x00335AB0
    }
    if (c.eax == 0x2u) {  // 00335A4F jnz 0x00335A58
        Push(c, 0x82BB34u);  // 00335A51 push 0x82BB34
        goto loc_00335AA8;  // 00335A56 jmp 0x00335AA8
    }
    state = 0x3u;  // 00335A58 cmp eax, 0x03
    goto loc_00335A0F;  // 00335A5B jmp 0x00335A0F
loc_00335A5D:
    c.eax = R32(c.esi + 0x7Cu);  // 00335A5D mov eax, [esi+0x7C]
    if (c.eax == 0) {  // 00335A62 jnz 0x00335A6B
        Push(c, 0x82BB10u);  // 00335A64 push 0x82BB10
        goto loc_00335AA8;  // 00335A69 jmp 0x00335AA8
    }
    if (c.eax == c.edi) {  // 00335A6D jnz 0x00335A7E
        c.ecx = R32(c.esi + 0x70u);  // 00335A6F mov ecx, [esi+0x70]
        c.eax = R32(c.ecx);  // 00335A72 mov eax, [ecx]
        Push(c, 0x82BB50u);  // 00335A74 push 0x82BB50
        CallAt(c, R32(c.eax + 0x6Cu), 0x00335A7C);  // 00335A79 call [eax+0x6C]
        goto loc_00335AB0;  // 00335A7C jmp 0x00335AB0
    }
    if (c.eax == 0x2u) {  // 00335A81 jnz 0x00335A8A
        Push(c, 0x82BB44u);  // 00335A83 push 0x82BB44
        goto loc_00335AA8;  // 00335A88 jmp 0x00335AA8
    }
    if (c.eax == 0x3u) {  // 00335A8D jnz 0x00335A9E
        c.ecx = R32(c.esi + 0x70u);  // 00335A8F mov ecx, [esi+0x70]
        c.eax = R32(c.ecx);  // 00335A92 mov eax, [ecx]
        Push(c, 0x82BB34u);  // 00335A94 push 0x82BB34
        CallAt(c, R32(c.eax + 0x6Cu), 0x00335A9C);  // 00335A99 call [eax+0x6C]
        goto loc_00335AB0;  // 00335A9C jmp 0x00335AB0
    }
    if (c.eax != 0x4u) goto loc_00335AB0;  // 00335AA1 jnz 0x00335AB0
    Push(c, 0x82BB24u);  // 00335AA3 push 0x82BB24
loc_00335AA8:
    c.ecx = R32(c.esi + 0x70u);  // 00335AA8 mov ecx, [esi+0x70]
    c.edx = R32(c.ecx);  // 00335AAB mov edx, [ecx]
    CallAt(c, R32(c.edx + 0x6Cu), 0x00335AB0);  // 00335AAD call [edx+0x6C]
loc_00335AB0:
    c.eax = R32(c.esi + 0x7Cu);  // 00335AB0 mov eax, [esi+0x7C]
    c.ecx = R32(c.esi + 0x78u);  // 00335AB3 mov ecx, [esi+0x78]
    c.eax = c.eax + 1u;  // 00335AB6 inc eax
    if (c.eax == c.ecx) {  // 00335AB9 jnz 0x00335ABF
        W8(c.esi + 0x61u, uint8_t(0x0u));  // 00335ABB mov byte ptr [esi+0x61], 0x00
    }
    c.edi = Pop(c);  // 00335ABF pop edi
    c.ebp = Pop(c);  // 00335AC0 pop ebp
    c.ebx = Pop(c);  // 00335AC1 pop ebx
loc_00335AC2:
    c.esi = Pop(c);  // 00335AC2 pop esi
    c.esp = c.esp + 0x8u;  // 00335AC3 add esp, 0x08
    return Ret(c, 0x4);  // 00335AC6 ret 0x04
loc_00335AC9:
    c.ecx = R32(c.esi + 0x70u);  // 00335AC9 mov ecx, [esi+0x70]
    c.edx = R32(c.ecx);  // 00335ACC mov edx, [ecx]
    Push(c, 0x82DFEBu);  // 00335ACE push 0x82DFEB
    CallAt(c, R32(c.edx + 0x78u), 0x00335AD6);  // 00335AD3 call [edx+0x78]
    c.ecx = R32(c.esi + 0x74u);  // 00335AD6 mov ecx, [esi+0x74]
    c.eax = R32(c.ecx);  // 00335AD9 mov eax, [ecx]
    Push(c, 0x82DFEBu);  // 00335ADB push 0x82DFEB
    CallAt(c, R32(c.eax + 0x78u), 0x00335AE3);  // 00335AE0 call [eax+0x78]
    c.ecx = R32(c.esi + 0x68u);  // 00335AE3 mov ecx, [esi+0x68]
    c.edx = R32(c.ecx);  // 00335AE6 mov edx, [ecx]
    Push(c, 0x0u);  // 00335AE8 push 0x00
    CallAt(c, R32(c.edx + 0x7Cu), 0x00335AED);  // 00335AEA call [edx+0x7C]
    c.ecx = R32(c.esi + 0x6Cu);  // 00335AED mov ecx, [esi+0x6C]
    c.eax = R32(c.ecx);  // 00335AF0 mov eax, [ecx]
    Push(c, 0x0u);  // 00335AF2 push 0x00
    CallAt(c, R32(c.eax + 0x7Cu), 0x00335AF7);  // 00335AF4 call [eax+0x7C]
    c.edi = Pop(c);  // 00335AF7 pop edi
    c.ebp = Pop(c);  // 00335AF8 pop ebp
    c.ebx = Pop(c);  // 00335AF9 pop ebx
    c.esi = Pop(c);  // 00335AFA pop esi
    c.esp = c.esp + 0x8u;  // 00335AFB add esp, 0x08
    return Ret(c, 0x4);  // 00335AFE ret 0x04
loc_00335B01:
    CallAt(c, 0x00331FB0, 0x00335B06);  // 00335B01 call 0x00331FB0
    c.esi = Pop(c);  // 00335B06 pop esi
    c.esp = c.esp + 0x8u;  // 00335B07 add esp, 0x08
    return Ret(c, 0x4);  // 00335B0A ret 0x04
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(00335640) { decomp::exact::BonusMenu_PlaySelected(ctx); }
DECOMP_FUNC(003357B0) { decomp::exact::BonusMenu_Update(ctx); }
