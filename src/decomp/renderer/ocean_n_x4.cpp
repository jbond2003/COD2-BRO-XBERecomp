// renderer/ocean_n_x4: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

inline void MulPs(X86Xmm& a, X86Xmm b) { for (int i = 0; i < 4; i++) a.f[i] = a.f[i] * b.f[i]; }

inline void ShufPs(X86Xmm& r, X86Xmm b, uint32_t k) {
    const X86Xmm a = r;
    r.u[0] = a.u[k & 3], r.u[1] = a.u[k >> 2 & 3], r.u[2] = b.u[k >> 4 & 3], r.u[3] = b.u[k >> 6 & 3];
}

inline X86Xmm& M128(uint32_t a) { return kernel::G<X86Xmm>(a); }

// cdOcean_Draw (000505C0)
void cdOcean_Draw(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 000505C0 push ebp
    c.ebp = c.esp;  // 000505C1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 000505C3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x14u;  // 000505C6 sub esp, 0x14
    c.eax = R32(0x90259Cu);  // 000505C9 mov eax, [0x0090259C]
    Push(c, c.ebx);  // 000505CE push ebx
    Push(c, c.esi);  // 000505CF push esi
    Push(c, c.edi);  // 000505D0 push edi
    c.edi = c.ecx;  // 000505D1 mov edi, ecx
    c.ecx = R32(c.eax + 0x3D4u);  // 000505D3 mov ecx, [eax+0x3D4]
    c.eax = R32(0x902FACu);  // 000505D9 mov eax, [0x00902FAC]
    c.esi = 0x900u;  // 000505DE mov esi, 0x900
    ua = c.eax; ub = c.esi;
    W32(0x9026FCu, c.ecx);  // 000505E5 mov [0x009026FC], ecx
    if (ua != ub) {  // 000505EB jz 0x000505F9
        Push(c, c.esi);  // 000505ED push esi
        CallAt(c, 0x003E80F0, 0x000505F3);  // 000505EE call 0x003E80F0
        W32(0x902FACu, c.esi);  // 000505F3 mov [0x00902FAC], esi
    }
    SetLow8(c.eax, uint32_t(R8(0x902F58u)));  // 000505F9 mov al, byte ptr [0x00902F58]
    if ((c.eax & 0xFF) != 0) {  // 00050600 jz 0x0005061F
        c.edx = 0u;  // 00050602 xor edx, edx
        c.ecx = 0x40300u;  // 00050604 mov ecx, 0x40300
        CallAt(c, 0x003E89F0, 0x0005060E);  // 00050609 call 0x003E89F0
        W32(0x3F8418u, 0x0u);  // 0005060E mov dword ptr [0x003F8418], 0x00
        W8(0x902F58u, uint8_t(0x0u));  // 00050618 mov byte ptr [0x00902F58], 0x00
    }
    SetLow8(c.eax, uint32_t(R8(0x902F64u)));  // 0005061F mov al, byte ptr [0x00902F64]
    if ((c.eax & 0xFF) != 0) {  // 00050626 jz 0x00050645
        c.edx = 0u;  // 00050628 xor edx, edx
        c.ecx = 0x40304u;  // 0005062A mov ecx, 0x40304
        CallAt(c, 0x003E89F0, 0x00050634);  // 0005062F call 0x003E89F0
        W32(0x3F8414u, 0x0u);  // 00050634 mov dword ptr [0x003F8414], 0x00
        W8(0x902F64u, uint8_t(0x0u));  // 0005063E mov byte ptr [0x00902F64], 0x00
    }
    c.eax = R32(c.edi + 0x14u);  // 00050645 mov eax, [edi+0x14]
    c.esi = R32(c.eax + 0x38u);  // 00050648 mov esi, [eax+0x38]
    c.edx = R32(0x902124u);  // 0005064B mov edx, [0x00902124]
    SetLow8(c.ecx, (c.esi != 0) ? 1u : 0u);  // 00050653 setnz cl
    c.ebx = 0u;  // 00050656 xor ebx, ebx
    ua = c.edx;
    c.esi = 0x1u;  // 0005065A mov esi, 0x01
    if (ua != 0) {  // 0005065F jz 0x0005068D
        c.edx = R32(0x89E6D4u);  // 00050661 mov edx, [0x0089E6D4]
        if (c.edx != 0) {  // 00050669 jz 0x0005066D
            c.ebx = c.esi;  // 0005066B mov ebx, esi
        }
        c.edx = R32(0x89E6D8u);  // 0005066D mov edx, [0x0089E6D8]
        if (c.edx != 0) {  // 00050675 jz 0x0005067A
            c.ebx = c.ebx | 0x2u;  // 00050677 or ebx, 0x02
        }
        if ((c.ecx & 0xFF) == 0) goto loc_00050697;  // 0005067C jz 0x00050697
        c.ecx = R32(0x902130u);  // 0005067E mov ecx, [0x00902130]
        if (c.ecx == 0) goto loc_00050697;  // 00050686 jz 0x00050697
        c.ebx = c.ebx | 0x4u;  // 00050688 or ebx, 0x04
        goto loc_00050697;  // 0005068B jmp 0x00050697
    }
    ua = (c.ecx & 0xFF);
    c.ebx = R32(c.eax + 0x18u);  // 0005068F mov ebx, [eax+0x18]
    if (ua != 0) goto loc_00050697;  // 00050692 jnz 0x00050697
    c.ebx = c.ebx & 0xFFFFFFFBu;  // 00050694 and ebx, 0xFFFFFFFB
loc_00050697:
    c.edx = R32(c.eax + 0x20u);  // 00050697 mov edx, [eax+0x20]
    Push(c, 0x3u);  // 0005069A push 0x03
    Push(c, 0x2u);  // 0005069C push 0x02
    Push(c, c.edx);  // 0005069E push edx
    Push(c, 0x0u);  // 0005069F push 0x00
    CallAt(c, 0x0006A760, 0x000506A6);  // 000506A1 call 0x0006A760
    c.edx = R32(0x3F8320u);  // 000506A6 mov edx, [0x003F8320]
    c.edx = c.edx | c.esi;  // 000506AC or edx, esi
    W32(0x3F5C68u, c.esi);  // 000506AE mov [0x003F5C68], esi
    W32(0x3F8320u, c.edx);  // 000506B4 mov [0x003F8320], edx
    W32(0x3F5C6Cu, c.esi);  // 000506BA mov [0x003F5C6C], esi
    c.eax = R32(c.edi + 0x14u);  // 000506C0 mov eax, [edi+0x14]
    c.eax = R32(c.eax + 0x28u);  // 000506C3 mov eax, [eax+0x28]
    c.esp = c.esp + 0x10u;  // 000506C6 add esp, 0x10
    if (c.eax == 0) goto loc_000506FB;  // 000506CB jz 0x000506FB
    if (((c.ebx & 0xFF) & 0x1u) == 0) goto loc_000506FB;  // 000506D0 jz 0x000506FB
    Push(c, 0x3u);  // 000506D2 push 0x03
    Push(c, 0x2u);  // 000506D4 push 0x02
    Push(c, c.eax);  // 000506D6 push eax
    Push(c, c.esi);  // 000506D7 push esi
    CallAt(c, 0x0006A760, 0x000506DD);  // 000506D8 call 0x0006A760
    c.eax = R32(0x3F8320u);  // 000506DD mov eax, [0x003F8320]
    c.esp = c.esp + 0x10u;  // 000506E2 add esp, 0x10
    c.eax = c.eax | 0x2u;  // 000506E5 or eax, 0x02
    W32(0x3F5CE8u, c.esi);  // 000506E8 mov [0x003F5CE8], esi
    W32(0x3F8320u, c.eax);  // 000506EE mov [0x003F8320], eax
    W32(0x3F5CECu, c.esi);  // 000506F3 mov [0x003F5CEC], esi
    goto loc_000506FE;  // 000506F9 jmp 0x000506FE
loc_000506FB:
    c.ebx = c.ebx & 0xFFFFFFFEu;  // 000506FB and ebx, 0xFFFFFFFE
loc_000506FE:
    c.ecx = R32(c.edi + 0x14u);  // 000506FE mov ecx, [edi+0x14]
    c.eax = R32(c.ecx + 0x30u);  // 00050701 mov eax, [ecx+0x30]
    if (c.eax == 0) goto loc_00050737;  // 00050706 jz 0x00050737
    if (((c.ebx & 0xFF) & 0x2u) == 0) goto loc_00050737;  // 0005070B jz 0x00050737
    Push(c, 0x3u);  // 0005070D push 0x03
    Push(c, 0x2u);  // 0005070F push 0x02
    Push(c, c.eax);  // 00050711 push eax
    Push(c, 0x2u);  // 00050712 push 0x02
    CallAt(c, 0x0006A760, 0x00050719);  // 00050714 call 0x0006A760
    c.eax = R32(0x3F8320u);  // 00050719 mov eax, [0x003F8320]
    c.esp = c.esp + 0x10u;  // 0005071E add esp, 0x10
    c.eax = c.eax | 0x4u;  // 00050721 or eax, 0x04
    W32(0x3F5D68u, c.esi);  // 00050724 mov [0x003F5D68], esi
    W32(0x3F8320u, c.eax);  // 0005072A mov [0x003F8320], eax
    W32(0x3F5D6Cu, c.esi);  // 0005072F mov [0x003F5D6C], esi
    goto loc_0005073A;  // 00050735 jmp 0x0005073A
loc_00050737:
    c.ebx = c.ebx & 0xFFFFFFFDu;  // 00050737 and ebx, 0xFFFFFFFD
loc_0005073A:
    c.edx = R32(c.edi + 0x14u);  // 0005073A mov edx, [edi+0x14]
    c.eax = R32(c.edx + 0x38u);  // 0005073D mov eax, [edx+0x38]
    if (c.eax == 0) goto loc_00050778;  // 00050742 jz 0x00050778
    if (((c.ebx & 0xFF) & 0x4u) == 0) goto loc_00050778;  // 00050747 jz 0x00050778
    Push(c, 0x3u);  // 00050749 push 0x03
    Push(c, 0x2u);  // 0005074B push 0x02
    Push(c, c.eax);  // 0005074D push eax
    Push(c, 0x3u);  // 0005074E push 0x03
    CallAt(c, 0x0006A760, 0x00050755);  // 00050750 call 0x0006A760
    c.ecx = R32(0x3F8320u);  // 00050755 mov ecx, [0x003F8320]
    c.esp = c.esp + 0x10u;  // 0005075B add esp, 0x10
    c.eax = 0x3u;  // 0005075E mov eax, 0x03
    c.ecx = c.ecx | 0x8u;  // 00050763 or ecx, 0x08
    W32(0x3F5DE8u, c.eax);  // 00050766 mov [0x003F5DE8], eax
    W32(0x3F8320u, c.ecx);  // 0005076B mov [0x003F8320], ecx
    W32(0x3F5DECu, c.eax);  // 00050771 mov [0x003F5DEC], eax
    goto loc_0005077B;  // 00050776 jmp 0x0005077B
loc_00050778:
    c.ebx = c.ebx & 0xFFFFFFFBu;  // 00050778 and ebx, 0xFFFFFFFB
loc_0005077B:
    c.eax = R32(c.edi);  // 0005077B mov eax, [edi]
    c.ecx = c.edi;  // 0005077D mov ecx, edi
    CallAt(c, R32(c.eax + 0x8u), 0x00050782);  // 0005077F call [eax+0x08]
    Push(c, c.eax);  // 00050782 push eax
    CallAt(c, 0x000760C0, 0x00050788);  // 00050783 call 0x000760C0
    c.esp = c.esp + 0x4u;  // 00050788 add esp, 0x04
    CallAt(c, 0x00045620, 0x00050790);  // 0005078B call 0x00045620
    if (c.eax == c.esi) {  // 00050792 jnz 0x0005079D
        c.edx = R32(c.edi);  // 00050794 mov edx, [edi]
        c.ecx = c.edi;  // 00050796 mov ecx, edi
        CallAt(c, R32(c.edx + 0x10u), 0x0005079B);  // 00050798 call [edx+0x10]
        goto loc_000507B6;  // 0005079B jmp 0x000507B6
    }
    c.eax = R32(c.edi);  // 0005079D mov eax, [edi]
    c.ecx = c.ebx;  // 0005079F mov ecx, ebx
    c.ecx = c.ecx >> 2u;  // 000507A1 shr ecx, 0x02
    c.edx = c.ebx;  // 000507A4 mov edx, ebx
    c.ecx = c.ecx & c.esi;  // 000507A6 and ecx, esi
    Push(c, c.ecx);  // 000507A8 push ecx
    c.edx = c.edx >> 1u;  // 000507A9 shr edx, 0x01
    c.edx = c.edx & c.esi;  // 000507AB and edx, esi
    Push(c, c.edx);  // 000507AD push edx
    c.ebx = c.ebx & c.esi;  // 000507AE and ebx, esi
    Push(c, c.ebx);  // 000507B0 push ebx
    c.ecx = c.edi;  // 000507B1 mov ecx, edi
    CallAt(c, R32(c.eax + 0xCu), 0x000507B6);  // 000507B3 call [eax+0x0C]
loc_000507B6:
    Push(c, c.eax);  // 000507B6 push eax
    CallAt(c, 0x000760A0, 0x000507BC);  // 000507B7 call 0x000760A0
    c.esp = c.esp + 0x4u;  // 000507BC add esp, 0x04
    c.ecx = c.edi;  // 000507BF mov ecx, edi
    CallAt(c, 0x0004F810, 0x000507C6);  // 000507C1 call 0x0004F810
    c.eax = R32(0x90259Cu);  // 000507C6 mov eax, [0x0090259C]
    c.ecx = R32(c.eax + 0x394u);  // 000507CB mov ecx, [eax+0x394]
    c.edx = R32(c.eax + 0x390u);  // 000507D1 mov edx, [eax+0x390]
    Push(c, c.ecx);  // 000507D7 push ecx
    c.ecx = R32(c.eax + 0x38Cu);  // 000507D8 mov ecx, [eax+0x38C]
    Push(c, c.edx);  // 000507DE push edx
    c.edx = R32(c.eax + 0x388u);  // 000507DF mov edx, [eax+0x388]
    c.eax = R32(c.edi + 0xCu);  // 000507E5 mov eax, [edi+0x0C]
    Push(c, c.ecx);  // 000507E8 push ecx
    Push(c, c.edx);  // 000507E9 push edx
    c.edx = R32(c.edi);  // 000507EA mov edx, [edi]
    Push(c, c.eax);  // 000507EC push eax
    c.ecx = c.edi;  // 000507ED mov ecx, edi
    CallAt(c, R32(c.edx + 0x14u), 0x000507F2);  // 000507EF call [edx+0x14]
    Push(c, c.eax);  // 000507F2 push eax
    CallAt(c, 0x000776F0, 0x000507F8);  // 000507F3 call 0x000776F0
    c.eax = R32(0x90259Cu);  // 000507F8 mov eax, [0x0090259C]
    LoadSS(c, 0, R32(0x83EB8Cu));  // 000507FD movss xmm0, dword ptr [0x0083EB8C]
    c.xmm[1] = M128(c.eax + 0x3A0u);  // 00050805 movaps xmm1, [eax+0x3A0]
    ShufPs(c.xmm[0], c.xmm[0], 0x00u);  // 0005080C shufps xmm0, xmm0, 0x00
    MulPs(c.xmm[1], c.xmm[0]);  // 00050810 mulps xmm1, xmm0
    M128(c.esp + 0x28u) = c.xmm[1];  // 00050813 movaps [esp+0x28], xmm1
    x87_push(c, double(F(c.esp + 0x34u)));  // 00050818 fld [esp+0x34]
    c.esp = c.esp + 0x18u;  // 0005081C add esp, 0x18
    CallAt(c, 0x001F0BF4, 0x00050824);  // 0005081F call 0x001F0BF4
    x87_push(c, double(F(c.esp + 0x10u)));  // 00050824 fld [esp+0x10]
    c.esi = c.eax;  // 00050828 mov esi, eax
    c.esi = c.esi << 8u;  // 0005082A shl esi, 0x08
    CallAt(c, 0x001F0BF4, 0x00050832);  // 0005082D call 0x001F0BF4
    x87_push(c, double(F(c.esp + 0x14u)));  // 00050832 fld [esp+0x14]
    c.esi = c.esi | c.eax;  // 00050836 or esi, eax
    c.esi = c.esi << 8u;  // 00050838 shl esi, 0x08
    CallAt(c, 0x001F0BF4, 0x00050840);  // 0005083B call 0x001F0BF4
    x87_push(c, double(F(c.esp + 0x18u)));  // 00050840 fld [esp+0x18]
    c.esi = c.esi | c.eax;  // 00050844 or esi, eax
    c.esi = c.esi << 8u;  // 00050846 shl esi, 0x08
    CallAt(c, 0x001F0BF4, 0x0005084E);  // 00050849 call 0x001F0BF4
    c.esi = c.esi | c.eax;  // 0005084E or esi, eax
    if (R32(0x902F94u) != c.esi) {  // 00050856 jz 0x00050864
        Push(c, c.esi);  // 00050858 push esi
        CallAt(c, 0x003E8090, 0x0005085E);  // 00050859 call 0x003E8090
        W32(0x902F94u, c.esi);  // 0005085E mov [0x00902F94], esi
    }
    if (uint32_t(R8(0x902F93u)) != 0x1u) {  // 0005086B jz 0x00050888
        W32(0x3F8320u, R32(0x3F8320u) | 0x2000u);  // 0005086D or dword ptr [0x003F8320], 0x2000
        W32(0x3F8498u, 0x1u);  // 00050877 mov dword ptr [0x003F8498], 0x01
        W8(0x902F93u, uint8_t(0x1u));  // 00050881 mov byte ptr [0x00902F93], 0x01
    }
    c.ecx = R32(c.edi + 0x10u);  // 00050888 mov ecx, [edi+0x10]
    Push(c, c.ecx);  // 0005088B push ecx
    CallAt(c, 0x00078890, 0x00050891);  // 0005088C call 0x00078890
    c.esp = c.esp + 0x4u;  // 00050891 add esp, 0x04
    c.edi = Pop(c);  // 00050894 pop edi
    c.esi = Pop(c);  // 00050895 pop esi
    c.ebx = Pop(c);  // 00050896 pop ebx
    c.esp = c.ebp;  // 00050897 mov esp, ebp
    c.ebp = Pop(c);  // 00050899 pop ebp
    return Ret(c);  // 0005089A ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(000505C0) { decomp::exact::cdOcean_Draw(ctx); }
