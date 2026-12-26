// qcommon/stream: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/fpu.h"
#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// Stream_UpdateLoad (002926C0)
void Stream_UpdateLoad(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0xF0u;  // 002926C0 sub esp, 0xF0
    Push(c, c.ebp);  // 002926C6 push ebp
    c.ebp = R32(c.esp + 0xF8u);  // 002926C7 mov ebp, [esp+0xF8]
    Push(c, c.esi);  // 002926CE push esi
    Push(c, c.edi);  // 002926CF push edi
    CallAt(c, 0x000CA690, 0x002926D5);  // 002926D0 call 0x000CA690
    c.eax = R32(c.ebp + 0xE0u);  // 002926D5 mov eax, [ebp+0xE0]
    c.edi = R32(0x95F614u);  // 002926DB mov edi, [0x0095F614]
    c.esi = 0u;  // 002926E1 xor esi, esi
    ua = c.eax; ub = c.esi;
    c.eax = c.eax - c.esi;  // 002926E3 sub eax, esi
    W32(0x95F614u, c.esi);  // 002926E5 mov [0x0095F614], esi
    if (ua == ub) goto loc_00292B69;  // 002926EB jz 0x00292B69
    ua = c.eax; ub = 0x2u;
    c.eax = c.eax - 0x2u;  // 002926F1 sub eax, 0x02
    Push(c, c.ebx);  // 002926F4 push ebx
    if (ua == ub) goto loc_00292AE2;  // 002926F5 jz 0x00292AE2
    c.eax = c.eax - 1u;  // 002926FB dec eax
    if (c.eax != 0) goto loc_00292AD5;  // 002926FC jnz 0x00292AD5
    c.eax = R32(c.ebp + 0x50u);  // 00292702 mov eax, [ebp+0x50]
    Push(c, c.eax);  // 00292705 push eax
    CallAt(c, 0x000CAC90, 0x0029270B);  // 00292706 call 0x000CAC90
    c.eax = R32(c.ebp + 0x78u);  // 0029270B mov eax, [ebp+0x78]
    c.esp = c.esp + 0x4u;  // 0029270E add esp, 0x04
    ua = c.eax; ub = c.esi;
    W32(c.ebp + 0x50u, 0xFFFFFFFFu);  // 00292713 mov dword ptr [ebp+0x50], 0xFFFFFFFF
    W32(c.ebp + 0xDCu, c.esi);  // 0029271A mov [ebp+0xDC], esi
    if (ua == ub) {  // 00292720 jnz 0x00292734
        c.ecx = R32(c.ebp + 0x74u);  // 00292722 mov ecx, [ebp+0x74]
        Push(c, c.ecx);  // 00292725 push ecx
        c.ecx = R32(0x95F638u);  // 00292726 mov ecx, [0x0095F638]
        CallAt(c, 0x0028E550, 0x00292731);  // 0029272C call 0x0028E550
        W32(c.ebp + 0x78u, c.eax);  // 00292731 mov [ebp+0x78], eax
    }
    c.edx = R32(c.ebp + 0x78u);  // 00292734 mov edx, [ebp+0x78]
    c.eax = R32(c.edx + 0x4u);  // 00292737 mov eax, [edx+0x04]
    Push(c, c.eax);  // 0029273A push eax
    CallAt(c, 0x002FB480, 0x00292740);  // 0029273B call 0x002FB480
    c.ebx = R32(c.ebp + 0x80u);  // 00292740 mov ebx, [ebp+0x80]
    c.ecx = R32(c.ebp + 0x7Cu);  // 00292746 mov ecx, [ebp+0x7C]
    c.eax = R32(c.ecx + 0xCu);  // 00292749 mov eax, [ecx+0x0C]
    c.esp = c.esp + 0x4u;  // 0029274C add esp, 0x04
    c.ebx = c.ebx + 1u;  // 0029274F inc ebx
    ua = c.ebx; ub = c.eax;
    W32(c.esp + 0x14u, c.ebx);  // 00292752 mov [esp+0x14], ebx
    if (ua >= ub) goto loc_002929F9;  // 00292756 jnb 0x002929F9
    c.eax = c.ebx + c.ebx * 2;  // 0029275C lea eax, [ebx+ebx*2]
    c.eax = c.eax << 3u;  // 0029275F shl eax, 0x03
    W32(c.esp + 0x10u, c.eax);  // 00292762 mov [esp+0x10], eax
loc_00292766:
    c.edx = R32(c.ebp + 0x7Cu);  // 00292766 mov edx, [ebp+0x7C]
    c.esi = R32(c.edx + 0x8u);  // 00292769 mov esi, [edx+0x08]
    c.esi = c.esi + c.eax;  // 0029276C add esi, eax
    c.eax = 0u;  // 0029276E xor eax, eax
    W32(c.esp + 0x1Cu, c.eax);  // 00292770 mov [esp+0x1C], eax
    W32(c.esp + 0x20u, c.eax);  // 00292774 mov [esp+0x20], eax
    W32(c.esp + 0x24u, c.eax);  // 00292778 mov [esp+0x24], eax
    W32(c.esp + 0x28u, c.eax);  // 0029277C mov [esp+0x28], eax
    W32(c.esp + 0x2Cu, c.eax);  // 00292780 mov [esp+0x2C], eax
    Push(c, 0x8u);  // 00292784 push 0x08
    W32(c.esp + 0x34u, c.eax);  // 00292786 mov [esp+0x34], eax
    W32(c.esp + 0x38u, c.eax);  // 0029278A mov [esp+0x38], eax
    Push(c, 0x83847Cu);  // 0029278E push 0x83847C
    Push(c, c.esi);  // 00292793 push esi
    W32(c.esp + 0x44u, c.eax);  // 00292794 mov [esp+0x44], eax
    CallAt(c, 0x001EEAF0, 0x0029279D);  // 00292798 call 0x001EEAF0
    c.esp = c.esp + 0xCu;  // 0029279D add esp, 0x0C
    if (c.eax != 0) goto loc_00292958;  // 002927A2 jnz 0x00292958
    ua = uint32_t(R16(c.esi + 0xEu)); ub = (c.eax & 0xFFFF);
    W32(c.esp + 0x18u, c.eax);  // 002927AC mov [esp+0x18], eax
    if (ua <= ub) goto loc_00292940;  // 002927B0 jbe 0x00292940
    goto loc_002927C0;  // 002927B6 jmp 0x002927C0
loc_002927B8:
    c.eax = R32(c.esp + 0x18u);  // 002927B8 mov eax, [esp+0x18]
    // 002927BC lea esp, [esp] (filler)
loc_002927C0:
    c.edx = R32(c.esi + 0x14u);  // 002927C0 mov edx, [esi+0x14]
    c.ecx = c.eax + c.eax * 4;  // 002927C3 lea ecx, [eax+eax*4]
    c.eax = R32(c.edx + c.ecx * 4);  // 002927C6 mov eax, [edx+ecx*4]
    c.edi = c.edx + c.ecx * 4;  // 002927C9 lea edi, [edx+ecx*4]
    Push(c, 0x8379A4u);  // 002927CC push 0x8379A4
    Push(c, c.eax);  // 002927D1 push eax
    c.ebx = 0x5u;  // 002927D2 mov ebx, 0x05
    CallAt(c, 0x001EFB10, 0x002927DC);  // 002927D7 call 0x001EFB10
    c.esp = c.esp + 0x8u;  // 002927DC add esp, 0x08
    if (c.eax != 0) {  // 002927E1 jz 0x002927E7
        c.ebx = 0u;  // 002927E3 xor ebx, ebx
        goto loc_00292851;  // 002927E5 jmp 0x00292851
    }
    c.ecx = R32(c.edi);  // 002927E7 mov ecx, [edi]
    Push(c, 0x837994u);  // 002927E9 push 0x837994
    Push(c, c.ecx);  // 002927EE push ecx
    CallAt(c, 0x001EFB10, 0x002927F4);  // 002927EF call 0x001EFB10
    c.esp = c.esp + 0x8u;  // 002927F4 add esp, 0x08
    if (c.eax != 0) {  // 002927F9 jz 0x00292802
        c.ebx = 0x1u;  // 002927FB mov ebx, 0x01
        goto loc_00292851;  // 00292800 jmp 0x00292851
    }
    c.edx = R32(c.edi);  // 00292802 mov edx, [edi]
    Push(c, 0x83799Cu);  // 00292804 push 0x83799C
    Push(c, c.edx);  // 00292809 push edx
    CallAt(c, 0x001EFB10, 0x0029280F);  // 0029280A call 0x001EFB10
    c.esp = c.esp + 0x8u;  // 0029280F add esp, 0x08
    if (c.eax != 0) {  // 00292814 jz 0x0029281D
        c.ebx = 0x2u;  // 00292816 mov ebx, 0x02
        goto loc_00292851;  // 0029281B jmp 0x00292851
    }
    c.eax = R32(c.edi);  // 0029281D mov eax, [edi]
    Push(c, 0x83798Cu);  // 0029281F push 0x83798C
    Push(c, c.eax);  // 00292824 push eax
    CallAt(c, 0x001EFB10, 0x0029282A);  // 00292825 call 0x001EFB10
    c.esp = c.esp + 0x8u;  // 0029282A add esp, 0x08
    if (c.eax != 0) {  // 0029282F jz 0x00292838
        c.ebx = 0x3u;  // 00292831 mov ebx, 0x03
        goto loc_00292851;  // 00292836 jmp 0x00292851
    }
    c.ecx = R32(c.edi);  // 00292838 mov ecx, [edi]
    Push(c, 0x837984u);  // 0029283A push 0x837984
    Push(c, c.ecx);  // 0029283F push ecx
    CallAt(c, 0x001EFB10, 0x00292845);  // 00292840 call 0x001EFB10
    c.esp = c.esp + 0x8u;  // 00292845 add esp, 0x08
    if (c.eax == 0) goto loc_00292851;  // 0029284A jz 0x00292851
    c.ebx = 0x4u;  // 0029284C mov ebx, 0x04
loc_00292851:
    c.edx = R32(c.edi);  // 00292851 mov edx, [edi]
    Push(c, c.edx);  // 00292853 push edx
    Push(c, 0x7Fu);  // 00292854 push 0x7F
    c.eax = c.esp + 0x44u;  // 00292856 lea eax, [esp+0x44]
    Push(c, c.eax);  // 0029285A push eax
    c.ecx = c.esp + 0x8Cu;  // 0029285B lea ecx, [esp+0x8C]
    Push(c, c.ecx);  // 00292862 push ecx
    CallAt(c, 0x000442E0, 0x00292868);  // 00292863 call 0x000442E0
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x90u)));  // 00292868 mov cl, byte ptr [esp+0x90]
    SetLow8(c.edx, uint32_t(R8(c.esp + 0x4Cu)));  // 0029286F mov dl, byte ptr [esp+0x4C]
    c.esp = c.esp + 0x10u;  // 00292873 add esp, 0x10
    ua = (c.ecx & 0xFF);
    W8(c.esp + 0xFFu, uint8_t((c.edx & 0xFF)));  // 00292878 mov byte ptr [esp+0xFF], dl
    c.eax = c.esp + 0x80u;  // 0029287F lea eax, [esp+0x80]
    if (ua == 0) goto loc_0029289A;  // 00292886 jz 0x0029289A
loc_00292888:
    if (uint32_t(R8(c.eax)) != 0x2Eu) {  // 0029288B jz 0x00292897
        SetLow8(c.ecx, uint32_t(R8(c.eax + 0x1u)));  // 0029288D mov cl, byte ptr [eax+0x01]
        c.eax = c.eax + 1u;  // 00292890 inc eax
        if ((c.ecx & 0xFF) != 0) goto loc_00292888;  // 00292893 jnz 0x00292888
        goto loc_0029289A;  // 00292895 jmp 0x0029289A
    }
    W8(c.eax, uint8_t(0x0u));  // 00292897 mov byte ptr [eax], 0x00
loc_0029289A:
    c.eax = c.esp + 0x80u;  // 0029289A lea eax, [esp+0x80]
    Push(c, c.eax);  // 002928A1 push eax
    c.ecx = c.esp + 0x64u;  // 002928A2 lea ecx, [esp+0x64]
    CallAt(c, 0x00011060, 0x002928AB);  // 002928A6 call 0x00011060
    c.ecx = R32(c.edi + 0xCu);  // 002928AB mov ecx, [edi+0x0C]
    c.edx = R32(c.esi + 0x10u);  // 002928AE mov edx, [esi+0x10]
    c.ecx = uint32_t(uint32_t(c.ecx) * uint32_t(0x1Cu));  // 002928B1 imul ecx, ecx, 0x1C
    c.eax = R32(c.ecx + c.edx * 1);  // 002928B4 mov eax, [ecx+edx*1]
    c.edx = R32(c.edi + 0x10u);  // 002928B7 mov edx, [edi+0x10]
    c.ecx = R32(c.ebp + 0x74u);  // 002928BA mov ecx, [ebp+0x74]
    c.eax = c.eax + c.edx;  // 002928BD add eax, edx
    c.edx = R32(0x95F4C0u);  // 002928BF mov edx, [0x0095F4C0]
    Push(c, c.eax);  // 002928C5 push eax
    Push(c, c.ecx);  // 002928C6 push ecx
    Push(c, c.ebx);  // 002928C7 push ebx
    Push(c, c.edx);  // 002928C8 push edx
    c.eax = c.esp + 0x70u;  // 002928C9 lea eax, [esp+0x70]
    CallAt(c, 0x002C3500, 0x002928D2);  // 002928CD call 0x002C3500
    c.edi = R32(c.esp + 0x18u);  // 002928D2 mov edi, [esp+0x18]
    if (c.edi == 0) {  // 002928D8 jnz 0x0029292B
        c.eax = c.esp + 0x80u;  // 002928DA lea eax, [esp+0x80]
        Push(c, c.eax);  // 002928E1 push eax
        c.ecx = c.esp + 0x44u;  // 002928E2 lea ecx, [esp+0x44]
        CallAt(c, 0x00011060, 0x002928EB);  // 002928E6 call 0x00011060
        c.ecx = R32(c.esp + 0x40u);  // 002928EB mov ecx, [esp+0x40]
        c.edx = R32(c.esp + 0x44u);  // 002928EF mov edx, [esp+0x44]
        c.eax = R32(c.esp + 0x48u);  // 002928F3 mov eax, [esp+0x48]
        W32(c.esp + 0x1Cu, c.ecx);  // 002928F7 mov [esp+0x1C], ecx
        c.ecx = R32(c.esp + 0x4Cu);  // 002928FB mov ecx, [esp+0x4C]
        W32(c.esp + 0x20u, c.edx);  // 002928FF mov [esp+0x20], edx
        c.edx = R32(c.esp + 0x50u);  // 00292903 mov edx, [esp+0x50]
        W32(c.esp + 0x24u, c.eax);  // 00292907 mov [esp+0x24], eax
        c.eax = R32(c.esp + 0x54u);  // 0029290B mov eax, [esp+0x54]
        W32(c.esp + 0x28u, c.ecx);  // 0029290F mov [esp+0x28], ecx
        c.ecx = R32(c.esp + 0x58u);  // 00292913 mov ecx, [esp+0x58]
        W32(c.esp + 0x2Cu, c.edx);  // 00292917 mov [esp+0x2C], edx
        c.edx = R32(c.esp + 0x5Cu);  // 0029291B mov edx, [esp+0x5C]
        W32(c.esp + 0x30u, c.eax);  // 0029291F mov [esp+0x30], eax
        W32(c.esp + 0x34u, c.ecx);  // 00292923 mov [esp+0x34], ecx
        W32(c.esp + 0x38u, c.edx);  // 00292927 mov [esp+0x38], edx
    }
    c.eax = uint32_t(R16(c.esi + 0xEu));  // 0029292B movzx eax, word ptr [esi+0x0E]
    c.edi = c.edi + 1u;  // 0029292F inc edi
    ua = c.edi; ub = c.eax;
    W32(c.esp + 0x18u, c.edi);  // 00292932 mov [esp+0x18], edi
    if (int32_t(ua) < int32_t(ub)) goto loc_002927B8;  // 00292936 jl 0x002927B8
    c.ebx = R32(c.esp + 0x14u);  // 0029293C mov ebx, [esp+0x14]
loc_00292940:
    c.edx = R32(0x95F4C0u);  // 00292940 mov edx, [0x0095F4C0]
    Push(c, 0x1u);  // 00292946 push 0x01
    c.ecx = c.esp + 0x20u;  // 00292948 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0029294C push ecx
    Push(c, c.edx);  // 0029294D push edx
    CallAt(c, 0x002CE8F0, 0x00292953);  // 0029294E call 0x002CE8F0
    goto loc_002929D9;  // 00292953 jmp 0x002929D9
loc_00292958:
    Push(c, 0x8u);  // 00292958 push 0x08
    Push(c, 0x838474u);  // 0029295A push 0x838474
    Push(c, c.esi);  // 0029295F push esi
    CallAt(c, 0x001EEAF0, 0x00292965);  // 00292960 call 0x001EEAF0
    c.esp = c.esp + 0xCu;  // 00292965 add esp, 0x0C
    if (c.eax == 0) {  // 0029296A jnz 0x00292987
        c.eax = R32(c.ebp + 0x78u);  // 0029296C mov eax, [ebp+0x78]
        if (c.eax != 0) goto loc_002929D9;  // 00292971 jnz 0x002929D9
        c.eax = R32(c.ebp + 0x74u);  // 00292973 mov eax, [ebp+0x74]
        c.ecx = R32(0x95F638u);  // 00292976 mov ecx, [0x0095F638]
        Push(c, c.eax);  // 0029297C push eax
        CallAt(c, 0x0028E550, 0x00292982);  // 0029297D call 0x0028E550
        W32(c.ebp + 0x78u, c.eax);  // 00292982 mov [ebp+0x78], eax
        goto loc_002929D9;  // 00292985 jmp 0x002929D9
    }
    Push(c, 0x8u);  // 00292987 push 0x08
    Push(c, 0x83846Cu);  // 00292989 push 0x83846C
    Push(c, c.esi);  // 0029298E push esi
    CallAt(c, 0x001EEAF0, 0x00292994);  // 0029298F call 0x001EEAF0
    c.esp = c.esp + 0xCu;  // 00292994 add esp, 0x0C
    if (c.eax != 0) goto loc_002929D9;  // 00292999 jnz 0x002929D9
    c.edi = 0u;  // 0029299B xor edi, edi
    if (uint32_t(R16(c.esi + 0xEu)) <= (c.edi & 0xFFFF)) goto loc_002929D9;  // 002929A1 jbe 0x002929D9
    c.ebx = 0u;  // 002929A3 xor ebx, ebx
loc_002929A5:
    c.eax = R32(c.esi + 0x14u);  // 002929A5 mov eax, [esi+0x14]
    c.ecx = R32(c.eax + c.ebx * 1 + 0x8u);  // 002929A8 mov ecx, [eax+ebx*1+0x08]
    c.edx = R32(c.esi + 0x10u);  // 002929AC mov edx, [esi+0x10]
    c.eax = c.eax + c.ebx;  // 002929AF add eax, ebx
    Push(c, c.ecx);  // 002929B1 push ecx
    c.ecx = R32(c.eax + 0x10u);  // 002929B2 mov ecx, [eax+0x10]
    c.ecx = c.ecx + R32(c.edx);  // 002929B5 add ecx, [edx]
    c.edx = R32(0x95F630u);  // 002929B7 mov edx, [0x0095F630]
    c.eax = R32(c.eax);  // 002929BD mov eax, [eax]
    Push(c, c.ecx);  // 002929BF push ecx
    c.ecx = R32(c.ebp + 0x74u);  // 002929C0 mov ecx, [ebp+0x74]
    Push(c, c.edx);  // 002929C3 push edx
    CallAt(c, 0x0028EAA0, 0x002929C9);  // 002929C4 call 0x0028EAA0
    c.eax = uint32_t(R16(c.esi + 0xEu));  // 002929C9 movzx eax, word ptr [esi+0x0E]
    c.edi = c.edi + 1u;  // 002929CD inc edi
    c.ebx = c.ebx + 0x14u;  // 002929CE add ebx, 0x14
    if (int32_t(c.edi) < int32_t(c.eax)) goto loc_002929A5;  // 002929D3 jl 0x002929A5
    c.ebx = R32(c.esp + 0x14u);  // 002929D5 mov ebx, [esp+0x14]
loc_002929D9:
    c.eax = R32(c.esp + 0x10u);  // 002929D9 mov eax, [esp+0x10]
    c.ecx = R32(c.ebp + 0x7Cu);  // 002929DD mov ecx, [ebp+0x7C]
    c.edx = R32(c.ecx + 0xCu);  // 002929E0 mov edx, [ecx+0x0C]
    c.ebx = c.ebx + 1u;  // 002929E3 inc ebx
    c.eax = c.eax + 0x18u;  // 002929E4 add eax, 0x18
    ua = c.ebx; ub = c.edx;
    W32(c.esp + 0x14u, c.ebx);  // 002929E9 mov [esp+0x14], ebx
    W32(c.esp + 0x10u, c.eax);  // 002929ED mov [esp+0x10], eax
    if (ua < ub) goto loc_00292766;  // 002929F1 jb 0x00292766
    c.esi = 0u;  // 002929F7 xor esi, esi
loc_002929F9:
    c.edx = c.ebp + 0x64u;  // 002929F9 lea edx, [ebp+0x64]
    c.eax = 0u;  // 002929FC xor eax, eax
    // 002929FE mov edi, edi (filler)
loc_00292A00:
    if (R32(c.edx + c.eax * 4) != c.esi) goto loc_00292A1F;  // 00292A03 jnz 0x00292A1F
    c.eax = c.eax + 1u;  // 00292A05 inc eax
    if (int32_t(c.eax) < int32_t(0x2u)) goto loc_00292A00;  // 00292A09 jl 0x00292A00
    c.eax = 0u;  // 00292A0B xor eax, eax
    c.ecx = c.edx + 0x8u;  // 00292A0D lea ecx, [edx+0x08]
loc_00292A10:
    if (R32(c.ecx) != c.esi) goto loc_00292A1F;  // 00292A12 jnz 0x00292A1F
    c.eax = c.eax + 1u;  // 00292A14 inc eax
    c.ecx = c.ecx + 0x4u;  // 00292A15 add ecx, 0x04
    if (int32_t(c.eax) < int32_t(0x2u)) goto loc_00292A10;  // 00292A1B jl 0x00292A10
    goto loc_00292A2C;  // 00292A1D jmp 0x00292A2C
loc_00292A1F:
    c.eax = R32(0x95F62Cu);  // 00292A1F mov eax, [0x0095F62C]
    Push(c, 0xFFFFFFFFu);  // 00292A24 push 0xFFFFFFFF
    Push(c, c.eax);  // 00292A26 push eax
    CallAt(c, 0x0028D4C0, 0x00292A2C);  // 00292A27 call 0x0028D4C0
loc_00292A2C:
    c.eax = R32(c.ebp + 0x80u);  // 00292A2C mov eax, [ebp+0x80]
    c.edx = R32(c.ebp + 0x7Cu);  // 00292A32 mov edx, [ebp+0x7C]
    c.ecx = c.eax + c.eax * 2;  // 00292A35 lea ecx, [eax+eax*2]
    c.eax = R32(c.edx + 0x8u);  // 00292A38 mov eax, [edx+0x08]
    ua = uint32_t(R16(c.eax + c.ecx * 8 + 0xCu)); ub = (c.esi & 0xFFFF);
    c.edi = c.eax + c.ecx * 8;  // 00292A40 lea edi, [eax+ecx*8]
    W32(c.esp + 0x10u, c.esi);  // 00292A43 mov [esp+0x10], esi
    if (ua <= ub) goto loc_00292A8D;  // 00292A47 jbe 0x00292A8D
    c.ebx = 0u;  // 00292A49 xor ebx, ebx
    goto loc_00292A50;  // 00292A4B jmp 0x00292A50
loc_00292A50:
    c.esi = R32(c.edi + 0x10u);  // 00292A50 mov esi, [edi+0x10]
    c.eax = R32(c.esi + c.ebx * 1 + 0xCu);  // 00292A53 mov eax, [esi+ebx*1+0x0C]
    c.esi = c.esi + c.ebx;  // 00292A57 add esi, ebx
    if (((c.eax & 0xFF) & 0x8u) == 0) goto loc_00292A79;  // 00292A5B jz 0x00292A79
    if (((c.eax & 0xFF) & 0x1u) == 0) goto loc_00292A79;  // 00292A5F jz 0x00292A79
    c.eax = R32(c.esi + 0x14u);  // 00292A61 mov eax, [esi+0x14]
    if (c.eax != 0) {  // 00292A66 jz 0x00292A71
        Push(c, c.eax);  // 00292A68 push eax
        CallAt(c, 0x000428D0, 0x00292A6E);  // 00292A69 call 0x000428D0
        c.esp = c.esp + 0x4u;  // 00292A6E add esp, 0x04
    }
    c.eax = 0u;  // 00292A71 xor eax, eax
    W32(c.esi + 0x14u, c.eax);  // 00292A73 mov [esi+0x14], eax
    W32(c.esi + 0x18u, c.eax);  // 00292A76 mov [esi+0x18], eax
loc_00292A79:
    c.eax = R32(c.esp + 0x10u);  // 00292A79 mov eax, [esp+0x10]
    c.ecx = uint32_t(R16(c.edi + 0xCu));  // 00292A7D movzx ecx, word ptr [edi+0x0C]
    c.eax = c.eax + 1u;  // 00292A81 inc eax
    c.ebx = c.ebx + 0x1Cu;  // 00292A82 add ebx, 0x1C
    ua = c.eax; ub = c.ecx;
    W32(c.esp + 0x10u, c.eax);  // 00292A87 mov [esp+0x10], eax
    if (int32_t(ua) < int32_t(ub)) goto loc_00292A50;  // 00292A8B jl 0x00292A50
loc_00292A8D:
    c.edx = R32(c.ebp + 0x7Cu);  // 00292A8D mov edx, [ebp+0x7C]
    c.eax = R32(c.edx + 0x10u);  // 00292A90 mov eax, [edx+0x10]
    Push(c, c.eax);  // 00292A93 push eax
    CallAt(c, 0x00042C30, 0x00292A99);  // 00292A94 call 0x00042C30
    c.esi = R32(c.ebp + 0x7Cu);  // 00292A99 mov esi, [ebp+0x7C]
    c.esp = c.esp + 0x4u;  // 00292A9C add esp, 0x04
    c.ebx = c.eax;  // 00292A9F mov ebx, eax
    CallAt(c, 0x00024B90, 0x00292AA6);  // 00292AA1 call 0x00024B90
    c.esi = R32(c.ebp + 0x7Cu);  // 00292AA6 mov esi, [ebp+0x7C]
    c.ecx = R32(c.esi + 0x10u);  // 00292AA9 mov ecx, [esi+0x10]
    c.eax = c.ecx;  // 00292AAC mov eax, ecx
    c.ecx = c.ecx >> 2u;  // 00292AAE shr ecx, 0x02
    c.edi = c.ebx;  // 00292AB1 mov edi, ebx
    x86_rep_movs(c, kernel::g_base, 4);  // 00292AB3 rep movsd
    c.ecx = c.eax;  // 00292AB5 mov ecx, eax
    c.ecx = c.ecx & 0x3u;  // 00292AB7 and ecx, 0x03
    x86_rep_movs(c, kernel::g_base, 1);  // 00292ABA rep movsb
    Push(c, 0x1u);  // 00292ABC push 0x01
    c.edx = c.ebx;  // 00292ABE mov edx, ebx
    W8(0x95F610u, uint8_t(0x0u));  // 00292AC0 mov byte ptr [0x0095F610], 0x00
    W32(c.ebp + 0x84u, c.ebx);  // 00292AC7 mov [ebp+0x84], ebx
    W32(c.ebp + 0x7Cu, c.ebx);  // 00292ACD mov [ebp+0x7C], ebx
    CallAt(c, 0x00024C10, 0x00292AD5);  // 00292AD0 call 0x00024C10
loc_00292AD5:
    c.ebx = Pop(c);  // 00292AD5 pop ebx
loc_00292AD6:
    c.edi = Pop(c);  // 00292AD6 pop edi
    c.esi = Pop(c);  // 00292AD7 pop esi
    c.ebp = Pop(c);  // 00292AD8 pop ebp
    c.esp = c.esp + 0xF0u;  // 00292AD9 add esp, 0xF0
    return Ret(c, 0x4);  // 00292ADF ret 0x04
loc_00292AE2:
    if (c.edi >= R32(0x8FEF6Cu)) goto loc_00292AD5;  // 00292AE8 jnb 0x00292AD5
    // 00292AEA lea ebx, [ebx] (filler)
loc_00292AF0:
    c.eax = c.ebp;  // 00292AF0 mov eax, ebp
    CallAt(c, 0x00292220, 0x00292AF7);  // 00292AF2 call 0x00292220
    if ((c.eax & 0xFF) == 0) goto loc_00292AD5;  // 00292AF9 jz 0x00292AD5
    c.eax = R32(c.ebp + 0x80u);  // 00292AFB mov eax, [ebp+0x80]
    c.edx = R32(c.ebp + 0x7Cu);  // 00292B01 mov edx, [ebp+0x7C]
    c.edx = R32(c.edx + 0x8u);  // 00292B04 mov edx, [edx+0x08]
    c.ecx = c.eax + c.eax * 2;  // 00292B07 lea ecx, [eax+eax*2]
    c.eax = R32(c.ebp + 0xD4u);  // 00292B0A mov eax, [ebp+0xD4]
    c.ecx = R32(c.edx + c.ecx * 8 + 0x14u);  // 00292B10 mov ecx, [edx+ecx*8+0x14]
    c.eax = c.eax + c.eax * 4;  // 00292B14 lea eax, [eax+eax*4]
    c.ebx = R32(c.ecx + c.eax * 4);  // 00292B17 mov ebx, [ecx+eax*4]
    c.esi = R32(c.ecx + c.eax * 4 + 0x8u);  // 00292B1A mov esi, [ecx+eax*4+0x08]
    c.eax = c.ecx + c.eax * 4;  // 00292B1E lea eax, [ecx+eax*4]
    c.eax = c.ebx;  // 00292B21 mov eax, ebx
    CallAt(c, 0x0028D920, 0x00292B28);  // 00292B23 call 0x0028D920
    c.edx = R32(c.ebp + 0x74u);  // 00292B28 mov edx, [ebp+0x74]
    Push(c, c.edx);  // 00292B2B push edx
    c.edi = c.edi + c.eax;  // 00292B2C add edi, eax
    c.eax = R32(c.ebp + 0xD8u);  // 00292B2E mov eax, [ebp+0xD8]
    Push(c, c.esi);  // 00292B34 push esi
    Push(c, c.eax);  // 00292B35 push eax
    c.eax = c.ebp;  // 00292B36 mov eax, ebp
    CallAt(c, 0x00292650, 0x00292B3D);  // 00292B38 call 0x00292650
    W32(c.ebp + 0xD4u, R32(c.ebp + 0xD4u) + 1u);  // 00292B3D inc [ebp+0xD4]
    c.ecx = c.ebp;  // 00292B43 mov ecx, ebp
    CallAt(c, 0x0028C240, 0x00292B4A);  // 00292B45 call 0x0028C240
    c.eax = R32(c.ebp + 0xD8u);  // 00292B4A mov eax, [ebp+0xD8]
    if (c.eax == 0) goto loc_00292AD5;  // 00292B52 jz 0x00292AD5
    if (c.edi < R32(0x8FEF6Cu)) goto loc_00292AF0;  // 00292B5A jb 0x00292AF0
    c.ebx = Pop(c);  // 00292B5C pop ebx
    c.edi = Pop(c);  // 00292B5D pop edi
    c.esi = Pop(c);  // 00292B5E pop esi
    c.ebp = Pop(c);  // 00292B5F pop ebp
    c.esp = c.esp + 0xF0u;  // 00292B60 add esp, 0xF0
    return Ret(c, 0x4);  // 00292B66 ret 0x04
loc_00292B69:
    c.eax = R32(c.ebp + 0x88u);  // 00292B69 mov eax, [ebp+0x88]
    Push(c, c.eax);  // 00292B6F push eax
    CallAt(c, 0x000C9DB0, 0x00292B75);  // 00292B70 call 0x000C9DB0
    c.esp = c.esp + 0x4u;  // 00292B75 add esp, 0x04
    if (c.eax != 0xFFFFFFFFu) goto loc_00292AD6;  // 00292B7B jnz 0x00292AD6
    c.edx = 0x8000u;  // 00292B81 mov edx, 0x8000
    c.ecx = 0x95F738u;  // 00292B86 mov ecx, 0x95F738
    CallAt(c, 0x00024E40, 0x00292B90);  // 00292B8B call 0x00024E40
    c.edx = R32(0x95F73Cu);  // 00292B90 mov edx, [0x0095F73C]
    c.xmm[0] = X86Xmm{};  // 00292B96 xorps xmm0, xmm0
    c.xmm[1] = c.xmm[0];  // 00292B99 movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(0x95F740u);  // 00292B9C subss xmm1, [0x0095F740]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(0x95F744u));  // 00292BA4 addss xmm1, [0x0095F744]
    c.edx = c.edx + 0x8000u;  // 00292BAC add edx, 0x8000
    W32(0x95F744u, c.xmm[1].u[0]);  // 00292BB2 movss [0x0095F744], xmm1
    W32(0x95F740u, c.xmm[0].u[0]);  // 00292BBA movss [0x0095F740], xmm0
    W32(0x95F73Cu, c.edx);  // 00292BC2 mov [0x0095F73C], edx
    W32(0x95F738u, c.esi);  // 00292BC8 mov [0x0095F738], esi
    c.edx = R32(c.ebp + 0x84u);  // 00292BCE mov edx, [ebp+0x84]
    Push(c, c.esi);  // 00292BD4 push esi
    W32(c.ebp + 0x7Cu, c.edx);  // 00292BD5 mov [ebp+0x7C], edx
    CallAt(c, 0x00024C10, 0x00292BDD);  // 00292BD8 call 0x00024C10
    Push(c, c.ebp);  // 00292BDD push ebp
    W32(c.ebp + 0x88u, 0xFFFFFFFFu);  // 00292BDE mov dword ptr [ebp+0x88], 0xFFFFFFFF
    CallAt(c, 0x00291B00, 0x00292BED);  // 00292BE8 call 0x00291B00
    c.edi = Pop(c);  // 00292BED pop edi
    c.esi = Pop(c);  // 00292BEE pop esi
    c.ebp = Pop(c);  // 00292BEF pop ebp
    c.esp = c.esp + 0xF0u;  // 00292BF0 add esp, 0xF0
    return Ret(c, 0x4);  // 00292BF6 ret 0x04
}

// Func_002938F0 (002938F0)
void Func_002938F0(X86Context& c) {
    x86_trap(c, 0x2938F0, "int3");  // 002938F0 int3
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(002926C0) { decomp::exact::Stream_UpdateLoad(ctx); }
DECOMP_FUNC(002938F0) { decomp::exact::Func_002938F0(ctx); }
