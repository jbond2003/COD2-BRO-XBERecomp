// script / LIBEATOR mission section, agent 1 round 83: libeator level script functions (one per code shape; the functions of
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
inline uint32_t LahfOf(double a, double b) {
    const bool un = a != a || b != b;
    return ((un || a == b) ? 0x40u : 0u) | (un ? 0x4u : 0u) | 0x2u | ((un || a < b) ? 0x1u : 0u);
}
inline bool EvenParity(uint32_t v) {
    v &= 0xFF;
    v ^= v >> 4;
    v ^= v >> 2;
    v ^= v >> 1;
    return !(v & 1);
}

// BroLvl_liberator_FighterExplode_2_WaitFrames_587D60 (00587D60): the texts lib_plane_explode_a, lib_plane_explode_b, smk_trail_fighter_pushed_a_lc, fire_trail_fighter_pushed_a_lc; calls ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set, ScriptString_FromText, Scr_StartThread_ent_i_f_LIBEATOR, ScrField_003768B8_IsDefined_LIBEATOR, ScrField_003768B8_LIBEATOR, Scr_WaitFrames; the script interface's 0x922BA0, 0x922290, 0x92228C, 0x922B20, 0x922230, 0x9228DC, 0x922928, 0x92216C
void BroLvl_liberator_FighterExplode_2_WaitFrames_587D60(X86Context& c) {
    uint32_t ua = 0;
    double da = 0, db = 0;
    c.esp = c.esp - 0x68u;  // 00587D60 sub esp, 0x68
    Push(c, c.ebx);  // 00587D63 push ebx
    Push(c, c.ebp);  // 00587D64 push ebp
    Push(c, c.esi);  // 00587D65 push esi
    Push(c, c.edi);  // 00587D66 push edi
    c.edi = R32(c.esp + 0x7Cu);  // 00587D67 mov edi, [esp+0x7C]
    Push(c, c.edi);  // 00587D6B push edi
    CallAt(c, 0x0011DB20, 0x00587D71);  // 00587D6C call 0x0011DB20
    c.esi = c.eax;  // 00587D71 mov esi, eax
    c.esp = c.esp + 0x4u;  // 00587D73 add esp, 0x04
    if (c.esi == 0) {  // 00587D78 jnz 0x00587D7F
        c.esi = 0x922E94u;  // 00587D7A mov esi, 0x922E94
    }
    Push(c, 0x36B205u);  // 00587D7F push 0x36B205
    c.ecx = c.esi;  // 00587D84 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00587D8B);  // 00587D86 call 0x0011DB70
    if (c.eax == 0) {  // 00587D8D jnz 0x00587D9C
        Push(c, c.eax);  // 00587D8F push eax
        Push(c, 0x36B205u);  // 00587D90 push 0x36B205
        c.ecx = c.esi;  // 00587D95 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00587D9C);  // 00587D97 call 0x0011EA10
    }
    c.eax = R32(c.eax);  // 00587D9C mov eax, [eax]
    Push(c, c.edi);  // 00587D9E push edi
    W32(c.esp + 0x18u, c.eax);  // 00587D9F mov [esp+0x18], eax
    CallAt(c, 0x0011DB20, 0x00587DA8);  // 00587DA3 call 0x0011DB20
    c.esi = c.eax;  // 00587DA8 mov esi, eax
    c.esp = c.esp + 0x4u;  // 00587DAA add esp, 0x04
    if (c.esi == 0) {  // 00587DAF jnz 0x00587DB6
        c.esi = 0x922E94u;  // 00587DB1 mov esi, 0x922E94
    }
    Push(c, 0x6FA29A7u);  // 00587DB6 push 0x6FA29A7
    c.ecx = c.esi;  // 00587DBB mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00587DC2);  // 00587DBD call 0x0011DB70
    if (c.eax == 0) {  // 00587DC4 jnz 0x00587DD3
        Push(c, c.eax);  // 00587DC6 push eax
        Push(c, 0x6FA29A7u);  // 00587DC7 push 0x6FA29A7
        c.ecx = c.esi;  // 00587DCC mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00587DD3);  // 00587DCE call 0x0011EA10
    }
    c.ebp = R32(c.eax);  // 00587DD3 mov ebp, [eax]
    Push(c, c.edi);  // 00587DD5 push edi
    CallAt(c, 0x0011DB20, 0x00587DDB);  // 00587DD6 call 0x0011DB20
    c.esi = c.eax;  // 00587DDB mov esi, eax
    c.esp = c.esp + 0x4u;  // 00587DDD add esp, 0x04
    if (c.esi == 0) {  // 00587DE2 jnz 0x00587DE9
        c.esi = 0x922E94u;  // 00587DE4 mov esi, 0x922E94
    }
    Push(c, 0x71A29A7u);  // 00587DE9 push 0x71A29A7
    c.ecx = c.esi;  // 00587DEE mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00587DF5);  // 00587DF0 call 0x0011DB70
    if (c.eax == 0) {  // 00587DF7 jnz 0x00587E06
        Push(c, c.eax);  // 00587DF9 push eax
        Push(c, 0x71A29A7u);  // 00587DFA push 0x71A29A7
        c.ecx = c.esi;  // 00587DFF mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00587E06);  // 00587E01 call 0x0011EA10
    }
    c.ebx = R32(c.eax);  // 00587E06 mov ebx, [eax]
    Push(c, c.edi);  // 00587E08 push edi
    W32(c.esp + 0x1Cu, c.ebx);  // 00587E09 mov [esp+0x1C], ebx
    CallAt(c, 0x0011DB20, 0x00587E12);  // 00587E0D call 0x0011DB20
    c.esi = c.eax;  // 00587E12 mov esi, eax
    c.esp = c.esp + 0x4u;  // 00587E14 add esp, 0x04
    if (c.esi == 0) {  // 00587E19 jnz 0x00587E20
        c.esi = 0x922E94u;  // 00587E1B mov esi, 0x922E94
    }
    Push(c, 0x3B894Cu);  // 00587E20 push 0x3B894C
    c.ecx = c.esi;  // 00587E25 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00587E2C);  // 00587E27 call 0x0011DB70
    if (c.eax == 0) {  // 00587E2E jnz 0x00587E3D
        Push(c, c.eax);  // 00587E30 push eax
        Push(c, 0x3B894Cu);  // 00587E31 push 0x3B894C
        c.ecx = c.esi;  // 00587E36 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00587E3D);  // 00587E38 call 0x0011EA10
    }
    c.esi = R32(c.esp + 0x7Cu);  // 00587E3D mov esi, [esp+0x7C]
    c.edi = R32(c.eax);  // 00587E41 mov edi, [eax]
    c.ecx = c.esp + 0x60u;  // 00587E43 lea ecx, [esp+0x60]
    Push(c, c.esi);  // 00587E47 push esi
    Push(c, c.ecx);  // 00587E48 push ecx
    CallAt(c, R32(0x922BA0u), 0x00587E4F);  // 00587E49 call [0x00922BA0]
    c.edx = R32(c.eax);  // 00587E4F mov edx, [eax]
    LoadSS(c, 0, R32(0x922EB8u));  // 00587E51 movss xmm0, dword ptr [0x00922EB8]
    W32(c.esp + 0x74u, c.edx);  // 00587E59 mov [esp+0x74], edx
    c.ecx = R32(c.eax + 0x4u);  // 00587E5D mov ecx, [eax+0x04]
    W32(c.esp + 0x78u, c.ecx);  // 00587E60 mov [esp+0x78], ecx
    c.edx = R32(c.eax + 0x8u);  // 00587E64 mov edx, [eax+0x08]
    c.eax = c.esp + 0x74u;  // 00587E67 lea eax, [esp+0x74]
    Push(c, c.eax);  // 00587E6B push eax
    c.ecx = c.esp + 0x54u;  // 00587E6C lea ecx, [esp+0x54]
    Push(c, c.ecx);  // 00587E70 push ecx
    W32(c.esp + 0x84u, c.edx);  // 00587E71 mov [esp+0x84], edx
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 00587E78 movss [esp+0x58], xmm0
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 00587E7E movss [esp+0x5C], xmm0
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 00587E84 movss [esp+0x60], xmm0
    CallAt(c, R32(0x922290u), 0x00587E90);  // 00587E8A call [0x00922290]
    c.edx = R32(c.esp + 0x58u);  // 00587E90 mov edx, [esp+0x58]
    c.eax = R32(c.esp + 0x5Cu);  // 00587E94 mov eax, [esp+0x5C]
    c.ecx = R32(c.esp + 0x60u);  // 00587E98 mov ecx, [esp+0x60]
    W32(c.esp + 0x4Cu, c.edx);  // 00587E9C mov [esp+0x4C], edx
    c.edx = c.esp + 0x70u;  // 00587EA0 lea edx, [esp+0x70]
    Push(c, c.esi);  // 00587EA4 push esi
    Push(c, c.edx);  // 00587EA5 push edx
    W32(c.esp + 0x58u, c.eax);  // 00587EA6 mov [esp+0x58], eax
    W32(c.esp + 0x5Cu, c.ecx);  // 00587EAA mov [esp+0x5C], ecx
    CallAt(c, R32(0x922BA0u), 0x00587EB4);  // 00587EAE call [0x00922BA0]
    c.ecx = R32(c.eax);  // 00587EB4 mov ecx, [eax]
    LoadSS(c, 0, R32(0x922EB8u));  // 00587EB6 movss xmm0, dword ptr [0x00922EB8]
    W32(c.esp + 0x84u, c.ecx);  // 00587EBE mov [esp+0x84], ecx
    c.edx = R32(c.eax + 0x4u);  // 00587EC5 mov edx, [eax+0x04]
    W32(c.esp + 0x88u, c.edx);  // 00587EC8 mov [esp+0x88], edx
    c.eax = R32(c.eax + 0x8u);  // 00587ECF mov eax, [eax+0x08]
    c.ecx = c.esp + 0x84u;  // 00587ED2 lea ecx, [esp+0x84]
    Push(c, c.ecx);  // 00587ED9 push ecx
    c.edx = c.esp + 0x70u;  // 00587EDA lea edx, [esp+0x70]
    Push(c, c.edx);  // 00587EDE push edx
    W32(c.esp + 0x94u, c.eax);  // 00587EDF mov [esp+0x94], eax
    W32(c.esp + 0x74u, c.xmm[0].u[0]);  // 00587EE6 movss [esp+0x74], xmm0
    W32(c.esp + 0x78u, c.xmm[0].u[0]);  // 00587EEC movss [esp+0x78], xmm0
    W32(c.esp + 0x7Cu, c.xmm[0].u[0]);  // 00587EF2 movss [esp+0x7C], xmm0
    CallAt(c, R32(0x92228Cu), 0x00587EFE);  // 00587EF8 call [0x0092228C]
    c.eax = R32(c.esp + 0x74u);  // 00587EFE mov eax, [esp+0x74]
    c.esi = R32(c.esp + 0xA0u);  // 00587F02 mov esi, [esp+0xA0]
    c.ecx = R32(c.esp + 0x78u);  // 00587F09 mov ecx, [esp+0x78]
    c.edx = R32(c.esp + 0x7Cu);  // 00587F0D mov edx, [esp+0x7C]
    W32(c.esp + 0x68u, c.eax);  // 00587F11 mov [esp+0x68], eax
    c.eax = c.esp + 0x8Cu;  // 00587F15 lea eax, [esp+0x8C]
    Push(c, c.esi);  // 00587F1C push esi
    Push(c, c.eax);  // 00587F1D push eax
    W32(c.esp + 0x74u, c.ecx);  // 00587F1E mov [esp+0x74], ecx
    W32(c.esp + 0x78u, c.edx);  // 00587F22 mov [esp+0x78], edx
    CallAt(c, R32(0x922B20u), 0x00587F2C);  // 00587F26 call [0x00922B20]
    c.ecx = R32(c.eax);  // 00587F2C mov ecx, [eax]
    LoadSS(c, 0, R32(0x922EB8u));  // 00587F2E movss xmm0, dword ptr [0x00922EB8]
    W32(c.esp + 0x58u, c.ecx);  // 00587F36 mov [esp+0x58], ecx
    c.edx = R32(c.eax + 0x4u);  // 00587F3A mov edx, [eax+0x04]
    W32(c.esp + 0x5Cu, c.edx);  // 00587F3D mov [esp+0x5C], edx
    c.eax = R32(c.eax + 0x8u);  // 00587F41 mov eax, [eax+0x08]
    Push(c, 0x3F800000u);  // 00587F44 push 0x3F800000
    W32(c.esp + 0x64u, c.eax);  // 00587F49 mov [esp+0x64], eax
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 00587F4D movss [esp+0x50], xmm0
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 00587F53 movss [esp+0x54], xmm0
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 00587F59 movss [esp+0x58], xmm0
    CallAt(c, R32(0x922230u), 0x00587F65);  // 00587F5F call [0x00922230]
    x87_push(c, double(F(0x83EB24u)));  // 00587F65 fld [0x0083EB24]
    c.esp = c.esp + 0x2Cu;  // 00587F6B add esp, 0x2C
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 00587F6E fxch st1
    Push(c, c.ecx);  // 00587F70 push ecx
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 00587F71 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00587F73 fstp st0
    W32(c.esp + 0x20u, c.esp);  // 00587F75 mov [esp+0x20], esp
    c.ecx = c.esp;  // 00587F79 mov ecx, esp
    if (da >= db) {  // 00587F7B jb 0x00587F95
        Push(c, 0x805920u);  // 00587F7D push 0x805920
        CallAt(c, 0x0011EB50, 0x00587F87);  // 00587F82 call 0x0011EB50
        Push(c, c.ecx);  // 00587F87 push ecx
        c.ecx = c.esp + 0x24u;  // 00587F88 lea ecx, [esp+0x24]
        W32(c.esp + 0x24u, c.esp);  // 00587F8C mov [esp+0x24], esp
        c.eax = c.esp;  // 00587F90 mov eax, esp
        Push(c, c.ecx);  // 00587F92 push ecx
        goto loc_00587FAB;  // 00587F93 jmp 0x00587FAB
    }
    Push(c, 0x80590Cu);  // 00587F95 push 0x80590C
    CallAt(c, 0x0011EB50, 0x00587F9F);  // 00587F9A call 0x0011EB50
    Push(c, c.ecx);  // 00587F9F push ecx
    c.edx = c.esp + 0x24u;  // 00587FA0 lea edx, [esp+0x24]
    W32(c.esp + 0x24u, c.esp);  // 00587FA4 mov [esp+0x24], esp
    c.eax = c.esp;  // 00587FA8 mov eax, esp
    Push(c, c.edx);  // 00587FAA push edx
loc_00587FAB:
    W32(c.eax, c.esi);  // 00587FAB mov [eax], esi
    CallAt(c, 0x0056F060, 0x00587FB2);  // 00587FAD call 0x0056F060
    c.esp = c.esp + 0xCu;  // 00587FB2 add esp, 0x0C
    Push(c, c.ecx);  // 00587FB5 push ecx
    c.ecx = R32(c.esp + 0x18u);  // 00587FB6 mov ecx, [esp+0x18]
    c.eax = c.esp;  // 00587FBA mov eax, esp
    c.esi = c.esp + 0x17u;  // 00587FBC lea esi, [esp+0x17]
    W32(c.esp + 0x20u, c.esp);  // 00587FC0 mov [esp+0x20], esp
    W32(c.eax, c.ecx);  // 00587FC4 mov [eax], ecx
    CallAt(c, 0x0056AE40, 0x00587FCB);  // 00587FC6 call 0x0056AE40
    SetLow8(c.eax, uint32_t(R8(c.eax)));  // 00587FCB mov al, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 00587FCD add esp, 0x04
    if ((c.eax & 0xFF) == 0) {  // 00587FD2 jnz 0x00588040
        Push(c, c.ecx);  // 00587FD4 push ecx
        c.ecx = c.esp;  // 00587FD5 mov ecx, esp
        W32(c.esp + 0x20u, c.esp);  // 00587FD7 mov [esp+0x20], esp
        Push(c, 0x80575Cu);  // 00587FDB push 0x80575C
        CallAt(c, 0x0011EB50, 0x00587FE5);  // 00587FE0 call 0x0011EB50
        c.edx = R32(c.esp + 0x18u);  // 00587FE5 mov edx, [esp+0x18]
        Push(c, c.ecx);  // 00587FE9 push ecx
        c.eax = c.esp;  // 00587FEA mov eax, esp
        W32(c.eax, c.edx);  // 00587FEC mov [eax], edx
        c.eax = c.esp + 0x28u;  // 00587FEE lea eax, [esp+0x28]
        W32(c.esp + 0x24u, c.esp);  // 00587FF2 mov [esp+0x24], esp
        Push(c, c.eax);  // 00587FF6 push eax
        CallAt(c, 0x0056F060, 0x00587FFC);  // 00587FF7 call 0x0056F060
        c.ecx = R32(c.esp + 0x20u);  // 00587FFC mov ecx, [esp+0x20]
        Push(c, c.ecx);  // 00588000 push ecx
        c.ebx = c.eax;  // 00588001 mov ebx, eax
        CallAt(c, 0x0011DB20, 0x00588008);  // 00588003 call 0x0011DB20
        c.esi = c.eax;  // 00588008 mov esi, eax
        c.esp = c.esp + 0x10u;  // 0058800A add esp, 0x10
        if (c.esi == 0) {  // 0058800F jnz 0x00588016
            c.esi = 0x922E94u;  // 00588011 mov esi, 0x922E94
        }
        Push(c, 0x3768B8u);  // 00588016 push 0x3768B8
        c.ecx = c.esi;  // 0058801B mov ecx, esi
        CallAt(c, 0x0011DB70, 0x00588022);  // 0058801D call 0x0011DB70
        if (c.eax == 0) {  // 00588024 jnz 0x00588038
            c.eax = R32(0x922EC0u);  // 00588026 mov eax, [0x00922EC0]
            Push(c, c.eax);  // 0058802B push eax
            Push(c, 0x3768B8u);  // 0058802C push 0x3768B8
            c.ecx = c.esi;  // 00588031 mov ecx, esi
            CallAt(c, 0x0011EA10, 0x00588038);  // 00588033 call 0x0011EA10
        }
        c.edx = R32(c.ebx);  // 00588038 mov edx, [ebx]
        c.ebx = R32(c.esp + 0x18u);  // 0058803A mov ebx, [esp+0x18]
        W32(c.eax, c.edx);  // 0058803E mov [eax], edx
    }
    Push(c, c.ecx);  // 00588040 push ecx
    c.eax = c.esp;  // 00588041 mov eax, esp
    c.esi = c.esp + 0x17u;  // 00588043 lea esi, [esp+0x17]
    W32(c.esp + 0x24u, c.esp);  // 00588047 mov [esp+0x24], esp
    W32(c.eax, c.ebp);  // 0058804B mov [eax], ebp
    CallAt(c, 0x0056AE40, 0x00588052);  // 0058804D call 0x0056AE40
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00588052 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 00588054 add esp, 0x04
    if ((c.ecx & 0xFF) != 0) goto loc_005880B4;  // 00588059 jnz 0x005880B4
    Push(c, 0x3F800000u);  // 0058805B push 0x3F800000
    CallAt(c, R32(0x922230u), 0x00588066);  // 00588060 call [0x00922230]
    x87_push(c, double(F(0x83EB24u)));  // 00588066 fld [0x0083EB24]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 0058806C fxch st1
    c.esp = c.esp + 0x4u;  // 0058806E add esp, 0x04
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 00588071 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00588073 fstp st0
    if (!(da >= db)) goto loc_005880B4;  // 00588075 jb 0x005880B4
    Push(c, c.ecx);  // 00588077 push ecx
    c.ecx = c.esp;  // 00588078 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 0058807A mov [esp+0x24], esp
    Push(c, 0x80575Cu);  // 0058807E push 0x80575C
    CallAt(c, 0x0011EB50, 0x00588088);  // 00588083 call 0x0011EB50
    Push(c, c.ecx);  // 00588088 push ecx
    c.eax = c.esp;  // 00588089 mov eax, esp
    W32(c.eax, c.ebp);  // 0058808B mov [eax], ebp
    c.eax = c.esp + 0x24u;  // 0058808D lea eax, [esp+0x24]
    W32(c.esp + 0x28u, c.esp);  // 00588091 mov [esp+0x28], esp
    Push(c, c.eax);  // 00588095 push eax
    CallAt(c, 0x0056F060, 0x0058809B);  // 00588096 call 0x0056F060
    c.esp = c.esp + 0x8u;  // 0058809B add esp, 0x08
    c.esi = c.eax;  // 0058809E mov esi, eax
    c.eax = c.esp;  // 005880A0 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 005880A2 mov [esp+0x24], esp
    W32(c.eax, c.ebp);  // 005880A6 mov [eax], ebp
    CallAt(c, 0x0056AE00, 0x005880AD);  // 005880A8 call 0x0056AE00
    c.ecx = R32(c.esi);  // 005880AD mov ecx, [esi]
    c.esp = c.esp + 0x4u;  // 005880AF add esp, 0x04
    W32(c.eax, c.ecx);  // 005880B2 mov [eax], ecx
loc_005880B4:
    Push(c, c.ecx);  // 005880B4 push ecx
    c.eax = c.esp;  // 005880B5 mov eax, esp
    c.esi = c.esp + 0x17u;  // 005880B7 lea esi, [esp+0x17]
    W32(c.esp + 0x24u, c.esp);  // 005880BB mov [esp+0x24], esp
    W32(c.eax, c.ebx);  // 005880BF mov [eax], ebx
    CallAt(c, 0x0056AE40, 0x005880C6);  // 005880C1 call 0x0056AE40
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 005880C6 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 005880C8 add esp, 0x04
    if ((c.ecx & 0xFF) != 0) goto loc_00588128;  // 005880CD jnz 0x00588128
    Push(c, 0x3F800000u);  // 005880CF push 0x3F800000
    CallAt(c, R32(0x922230u), 0x005880DA);  // 005880D4 call [0x00922230]
    x87_push(c, double(F(0x83EB24u)));  // 005880DA fld [0x0083EB24]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 005880E0 fxch st1
    c.esp = c.esp + 0x4u;  // 005880E2 add esp, 0x04
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 005880E5 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 005880E7 fstp st0
    if (!(da >= db)) goto loc_00588128;  // 005880E9 jb 0x00588128
    Push(c, c.ecx);  // 005880EB push ecx
    c.ecx = c.esp;  // 005880EC mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 005880EE mov [esp+0x24], esp
    Push(c, 0x80575Cu);  // 005880F2 push 0x80575C
    CallAt(c, 0x0011EB50, 0x005880FC);  // 005880F7 call 0x0011EB50
    Push(c, c.ecx);  // 005880FC push ecx
    c.eax = c.esp;  // 005880FD mov eax, esp
    c.edx = c.esp + 0x24u;  // 005880FF lea edx, [esp+0x24]
    W32(c.esp + 0x28u, c.esp);  // 00588103 mov [esp+0x28], esp
    Push(c, c.edx);  // 00588107 push edx
    W32(c.eax, c.ebx);  // 00588108 mov [eax], ebx
    CallAt(c, 0x0056F060, 0x0058810F);  // 0058810A call 0x0056F060
    c.esp = c.esp + 0x8u;  // 0058810F add esp, 0x08
    c.esi = c.eax;  // 00588112 mov esi, eax
    c.eax = c.esp;  // 00588114 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 00588116 mov [esp+0x24], esp
    W32(c.eax, c.ebx);  // 0058811A mov [eax], ebx
    CallAt(c, 0x0056AE00, 0x00588121);  // 0058811C call 0x0056AE00
    c.ecx = R32(c.esi);  // 00588121 mov ecx, [esi]
    c.esp = c.esp + 0x4u;  // 00588123 add esp, 0x04
    W32(c.eax, c.ecx);  // 00588126 mov [eax], ecx
loc_00588128:
    Push(c, c.ecx);  // 00588128 push ecx
    c.eax = c.esp;  // 00588129 mov eax, esp
    c.esi = c.esp + 0x17u;  // 0058812B lea esi, [esp+0x17]
    W32(c.esp + 0x24u, c.esp);  // 0058812F mov [esp+0x24], esp
    W32(c.eax, c.edi);  // 00588133 mov [eax], edi
    CallAt(c, 0x0056AE40, 0x0058813A);  // 00588135 call 0x0056AE40
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0058813A mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 0058813C add esp, 0x04
    if ((c.ecx & 0xFF) != 0) goto loc_005881A3;  // 00588141 jnz 0x005881A3
    Push(c, 0x3F800000u);  // 00588143 push 0x3F800000
    CallAt(c, R32(0x922230u), 0x0058814E);  // 00588148 call [0x00922230]
    x87_push(c, double(F(0x83EB24u)));  // 0058814E fld [0x0083EB24]
    c.esp = c.esp + 0x4u;  // 00588154 add esp, 0x04
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 00588157 fxch st1
    Push(c, c.ecx);  // 00588159 push ecx
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 0058815A fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0058815C fstp st0
    W32(c.esp + 0x24u, c.esp);  // 0058815E mov [esp+0x24], esp
    c.ecx = c.esp;  // 00588162 mov ecx, esp
    if (da >= db) {  // 00588164 jb 0x0058816D
        Push(c, 0x80575Cu);  // 00588166 push 0x80575C
        goto loc_00588172;  // 0058816B jmp 0x00588172
    }
    Push(c, 0x8061C8u);  // 0058816D push 0x8061C8
loc_00588172:
    CallAt(c, 0x0011EB50, 0x00588177);  // 00588172 call 0x0011EB50
    Push(c, c.ecx);  // 00588177 push ecx
    c.eax = c.esp;  // 00588178 mov eax, esp
    c.edx = c.esp + 0x24u;  // 0058817A lea edx, [esp+0x24]
    W32(c.esp + 0x28u, c.esp);  // 0058817E mov [esp+0x28], esp
    Push(c, c.edx);  // 00588182 push edx
    W32(c.eax, c.edi);  // 00588183 mov [eax], edi
    CallAt(c, 0x0056F060, 0x0058818A);  // 00588185 call 0x0056F060
    c.esp = c.esp + 0x8u;  // 0058818A add esp, 0x08
    c.esi = c.eax;  // 0058818D mov esi, eax
    c.eax = c.esp;  // 0058818F mov eax, esp
    W32(c.eax, c.edi);  // 00588191 mov [eax], edi
    W32(c.esp + 0x24u, c.esp);  // 00588193 mov [esp+0x24], esp
    CallAt(c, 0x0056AE00, 0x0058819C);  // 00588197 call 0x0056AE00
    c.ecx = R32(c.esi);  // 0058819C mov ecx, [esi]
    c.esp = c.esp + 0x4u;  // 0058819E add esp, 0x04
    W32(c.eax, c.ecx);  // 005881A1 mov [eax], ecx
loc_005881A3:
    LoadSS(c, 1, R32(0x7F4EE8u));  // 005881A3 movss xmm1, dword ptr [0x007F4EE8]
    LoadSS(c, 0, R32(c.esp + 0x3Cu));  // 005881AB movss xmm0, dword ptr [esp+0x3C]
    c.esi = R32(c.esp + 0x14u);  // 005881B1 mov esi, [esp+0x14]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 005881B5 mulss xmm0, xmm1
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 005881B9 movss [esp+0x60], xmm0
    LoadSS(c, 0, R32(c.esp + 0x40u));  // 005881BF movss xmm0, dword ptr [esp+0x40]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 005881C5 mulss xmm0, xmm1
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 005881C9 movss [esp+0x64], xmm0
    LoadSS(c, 0, R32(c.esp + 0x44u));  // 005881CF movss xmm0, dword ptr [esp+0x44]
    c.edx = c.esp + 0x6Cu;  // 005881D5 lea edx, [esp+0x6C]
    Push(c, c.esi);  // 005881D9 push esi
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 005881DA mulss xmm0, xmm1
    Push(c, c.edx);  // 005881DE push edx
    W32(c.esp + 0x70u, c.xmm[0].u[0]);  // 005881DF movss [esp+0x70], xmm0
    CallAt(c, R32(0x922B20u), 0x005881EB);  // 005881E5 call [0x00922B20]
    c.ecx = R32(c.eax);  // 005881EB mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 005881ED mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 005881F0 mov eax, [eax+0x08]
    W32(c.esp + 0x5Cu, c.ecx);  // 005881F3 mov [esp+0x5C], ecx
    LoadSS(c, 0, R32(c.esp + 0x5Cu));  // 005881F7 movss xmm0, dword ptr [esp+0x5C]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x68u));  // 005881FD addss xmm0, [esp+0x68]
    W32(c.esp + 0x74u, c.xmm[0].u[0]);  // 00588203 movss [esp+0x74], xmm0
    c.ecx = R32(c.esp + 0x74u);  // 00588209 mov ecx, [esp+0x74]
    W32(c.esp + 0x60u, c.edx);  // 0058820D mov [esp+0x60], edx
    LoadSS(c, 0, R32(c.esp + 0x60u));  // 00588211 movss xmm0, dword ptr [esp+0x60]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x6Cu));  // 00588217 addss xmm0, [esp+0x6C]
    W32(c.esp + 0x78u, c.xmm[0].u[0]);  // 0058821D movss [esp+0x78], xmm0
    c.edx = R32(c.esp + 0x78u);  // 00588223 mov edx, [esp+0x78]
    W32(c.esp + 0x64u, c.eax);  // 00588227 mov [esp+0x64], eax
    LoadSS(c, 0, R32(c.esp + 0x64u));  // 0058822B movss xmm0, dword ptr [esp+0x64]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x70u));  // 00588231 addss xmm0, [esp+0x70]
    W32(c.esp + 0x7Cu, c.xmm[0].u[0]);  // 00588237 movss [esp+0x7C], xmm0
    c.xmm[0] = X86Xmm{};  // 0058823D xorps xmm0, xmm0
    c.eax = R32(c.esp + 0x7Cu);  // 00588240 mov eax, [esp+0x7C]
    W32(c.esp + 0x38u, c.ecx);  // 00588244 mov [esp+0x38], ecx
    W32(c.esp + 0x74u, c.xmm[0].u[0]);  // 00588248 movss [esp+0x74], xmm0
    c.ecx = R32(c.esp + 0x74u);  // 0058824E mov ecx, [esp+0x74]
    Push(c, 0x0u);  // 00588252 push 0x00
    W32(c.esp + 0x40u, c.edx);  // 00588254 mov [esp+0x40], edx
    W32(c.esp + 0x7Cu, c.xmm[0].u[0]);  // 00588258 movss [esp+0x7C], xmm0
    c.edx = R32(c.esp + 0x7Cu);  // 0058825E mov edx, [esp+0x7C]
    LoadSS(c, 0, R32(0x83EB20u));  // 00588262 movss xmm0, dword ptr [0x0083EB20]
    W32(c.esp + 0x30u, c.ecx);  // 0058826A mov [esp+0x30], ecx
    Push(c, 0x40000000u);  // 0058826E push 0x40000000
    c.ecx = c.esp + 0x34u;  // 00588273 lea ecx, [esp+0x34]
    W32(c.esp + 0x38u, c.edx);  // 00588277 mov [esp+0x38], edx
    Push(c, c.ecx);  // 0058827B push ecx
    c.edx = c.esp + 0x44u;  // 0058827C lea edx, [esp+0x44]
    W32(c.esp + 0x4Cu, c.eax);  // 00588280 mov [esp+0x4C], eax
    W32(c.esp + 0x88u, c.xmm[0].u[0]);  // 00588284 movss [esp+0x88], xmm0
    c.eax = R32(c.esp + 0x88u);  // 0058828D mov eax, [esp+0x88]
    Push(c, c.edx);  // 00588294 push edx
    Push(c, c.esi);  // 00588295 push esi
    W32(c.esp + 0x48u, c.eax);  // 00588296 mov [esp+0x48], eax
    CallAt(c, R32(0x9228DCu), 0x005882A0);  // 0058829A call [0x009228DC]
    c.xmm[0] = X86Xmm{};  // 005882A0 xorps xmm0, xmm0
    Push(c, 0x1u);  // 005882A3 push 0x01
    Push(c, 0x43FA0000u);  // 005882A5 push 0x43FA0000
    c.eax = c.esp + 0x60u;  // 005882AA lea eax, [esp+0x60]
    Push(c, c.eax);  // 005882AE push eax
    c.ecx = c.esp + 0x94u;  // 005882AF lea ecx, [esp+0x94]
    Push(c, c.ecx);  // 005882B6 push ecx
    Push(c, c.esi);  // 005882B7 push esi
    W32(c.esp + 0x9Cu, c.xmm[0].u[0]);  // 005882B8 movss [esp+0x9C], xmm0
    W32(c.esp + 0xA0u, c.xmm[0].u[0]);  // 005882C1 movss [esp+0xA0], xmm0
    W32(c.esp + 0xA4u, c.xmm[0].u[0]);  // 005882CA movss [esp+0xA4], xmm0
    CallAt(c, R32(0x9228DCu), 0x005882D9);  // 005882D3 call [0x009228DC]
    c.eax = R32(0x921E54u);  // 005882D9 mov eax, [0x00921E54]
    c.esp = c.esp + 0x30u;  // 005882DE add esp, 0x30
    if (c.eax != 0) {  // 005882E3 jz 0x005882EA
        c.eax = c.eax + 0x4u;  // 005882E5 add eax, 0x04
        goto loc_005882EC;  // 005882E8 jmp 0x005882EC
    }
    c.eax = 0u;  // 005882EA xor eax, eax
loc_005882EC:
    c.esi = R32(c.eax);  // 005882EC mov esi, [eax]
    Push(c, 0x10u);  // 005882EE push 0x10
    CallAt(c, R32(0x922928u), 0x005882F6);  // 005882F0 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005882F6 add esp, 0x04
    ua = c.eax;
    c.edi = 0x570F20u;  // 005882FB mov edi, 0x570F20
    if (ua != 0) {  // 00588300 jz 0x00588317
        c.edx = R32(c.esp + 0x14u);  // 00588302 mov edx, [esp+0x14]
        W32(c.eax, 0x7F4A28u);  // 00588306 mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, c.edi);  // 0058830C mov [eax+0x04], edi
        W32(c.eax + 0x8u, c.esi);  // 0058830F mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.edx);  // 00588312 mov [eax+0x0C], edx
        goto loc_00588319;  // 00588315 jmp 0x00588319
    }
    c.eax = 0u;  // 00588317 xor eax, eax
loc_00588319:
    Push(c, 0x0u);  // 00588319 push 0x00
    Push(c, c.eax);  // 0058831B push eax
    Push(c, c.esi);  // 0058831C push esi
    Push(c, 0x0u);  // 0058831D push 0x00
    Push(c, 0x0u);  // 0058831F push 0x00
    Push(c, 0x0u);  // 00588321 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00588329);  // 00588323 call [0x0092216C]
    Push(c, 0x0u);  // 00588329 push 0x00
    CallAt(c, 0x0011E540, 0x00588330);  // 0058832B call 0x0011E540
    c.eax = c.esp + 0x88u;  // 00588330 lea eax, [esp+0x88]
    Push(c, c.ebp);  // 00588337 push ebp
    Push(c, c.eax);  // 00588338 push eax
    CallAt(c, R32(0x922B20u), 0x0058833F);  // 00588339 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0058833F mov ecx, [eax]
    W32(c.esp + 0x54u, c.ecx);  // 00588341 mov [esp+0x54], ecx
    c.edx = R32(c.eax + 0x4u);  // 00588345 mov edx, [eax+0x04]
    W32(c.esp + 0x58u, c.edx);  // 00588348 mov [esp+0x58], edx
    c.eax = R32(c.eax + 0x8u);  // 0058834C mov eax, [eax+0x08]
    Push(c, 0x43480000u);  // 0058834F push 0x43480000
    W32(c.esp + 0x60u, c.eax);  // 00588354 mov [esp+0x60], eax
    CallAt(c, R32(0x922230u), 0x0058835E);  // 00588358 call [0x00922230]
    x87_push(c, double(F(c.esp + 0x64u)));  // 0058835E fld [esp+0x64]
    { double s = ST(c, 1); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s)); }  // 00588362 fmul st0, st1
    Push(c, 0xC3480000u);  // 00588364 push 0xC3480000
    FstpF(c, c.esp + 0x98u);  // 00588369 fstp [esp+0x98]
    c.ecx = R32(c.esp + 0x98u);  // 00588370 mov ecx, [esp+0x98]
    x87_push(c, double(F(c.esp + 0x6Cu)));  // 00588377 fld [esp+0x6C]
    W32(c.esp + 0x50u, c.ecx);  // 0058837B mov [esp+0x50], ecx
    { double s = ST(c, 1); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s)); }  // 0058837F fmul st0, st1
    FstpF(c, c.esp + 0x9Cu);  // 00588381 fstp [esp+0x9C]
    c.edx = R32(c.esp + 0x9Cu);  // 00588388 mov edx, [esp+0x9C]
    x87_push(c, double(F(c.esp + 0x70u)));  // 0058838F fld [esp+0x70]
    W32(c.esp + 0x54u, c.edx);  // 00588393 mov [esp+0x54], edx
    { double s = ST(c, 1); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s)); }  // 00588397 fmul st0, st1
    FstpF(c, c.esp + 0xA0u);  // 00588399 fstp [esp+0xA0]
    c.eax = R32(c.esp + 0xA0u);  // 005883A0 mov eax, [esp+0xA0]
    W32(c.esp + 0x58u, c.eax);  // 005883A7 mov [esp+0x58], eax
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 005883AB fstp st0
    CallAt(c, R32(0x922230u), 0x005883B3);  // 005883AD call [0x00922230]
    LoadSS(c, 0, R32(c.esp + 0x74u));  // 005883B3 movss xmm0, dword ptr [esp+0x74]
    LoadSS(c, 1, R32(c.esp + 0x78u));  // 005883B9 movss xmm1, dword ptr [esp+0x78]
    LoadSS(c, 2, R32(c.esp + 0x7Cu));  // 005883BF movss xmm2, dword ptr [esp+0x7C]
    Push(c, 0x0u);  // 005883C5 push 0x00
    Push(c, 0x3F800000u);  // 005883C7 push 0x3F800000
    c.ecx = c.esp + 0x58u;  // 005883CC lea ecx, [esp+0x58]
    Push(c, c.ecx);  // 005883D0 push ecx
    FstpF(c, c.esp + 0x50u);  // 005883D1 fstp [esp+0x50]
    LoadSS(c, 3, R32(c.esp + 0x50u));  // 005883D5 movss xmm3, dword ptr [esp+0x50]
    c.edx = c.esp + 0x68u;  // 005883DB lea edx, [esp+0x68]
    Push(c, c.edx);  // 005883DF push edx
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 005883E0 mulss xmm0, xmm3
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x60u));  // 005883E4 addss xmm0, [esp+0x60]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 005883EA mulss xmm1, xmm3
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.esp + 0x64u));  // 005883EE addss xmm1, [esp+0x64]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[3].f[0]);  // 005883F4 mulss xmm2, xmm3
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(c.esp + 0x68u));  // 005883F8 addss xmm2, [esp+0x68]
    Push(c, c.ebp);  // 005883FE push ebp
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 005883FF movss [esp+0x64], xmm0
    W32(c.esp + 0x68u, c.xmm[1].u[0]);  // 00588405 movss [esp+0x68], xmm1
    W32(c.esp + 0x6Cu, c.xmm[2].u[0]);  // 0058840B movss [esp+0x6C], xmm2
    CallAt(c, R32(0x9228DCu), 0x00588417);  // 00588411 call [0x009228DC]
    c.eax = R32(0x921E54u);  // 00588417 mov eax, [0x00921E54]
    c.esp = c.esp + 0x40u;  // 0058841C add esp, 0x40
    if (c.eax != 0) {  // 00588421 jz 0x00588428
        c.eax = c.eax + 0x4u;  // 00588423 add eax, 0x04
        goto loc_0058842A;  // 00588426 jmp 0x0058842A
    }
    c.eax = 0u;  // 00588428 xor eax, eax
loc_0058842A:
    c.esi = R32(c.eax);  // 0058842A mov esi, [eax]
    Push(c, 0x10u);  // 0058842C push 0x10
    CallAt(c, R32(0x922928u), 0x00588434);  // 0058842E call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00588434 add esp, 0x04
    if (c.eax != 0) {  // 00588439 jz 0x0058844C
        W32(c.eax, 0x7F4A28u);  // 0058843B mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, c.edi);  // 00588441 mov [eax+0x04], edi
        W32(c.eax + 0x8u, c.esi);  // 00588444 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ebp);  // 00588447 mov [eax+0x0C], ebp
        goto loc_0058844E;  // 0058844A jmp 0x0058844E
    }
    c.eax = 0u;  // 0058844C xor eax, eax
loc_0058844E:
    Push(c, 0x0u);  // 0058844E push 0x00
    Push(c, c.eax);  // 00588450 push eax
    Push(c, c.esi);  // 00588451 push esi
    Push(c, 0x0u);  // 00588452 push 0x00
    Push(c, 0x0u);  // 00588454 push 0x00
    Push(c, 0x0u);  // 00588456 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0058845E);  // 00588458 call [0x0092216C]
    Push(c, 0x0u);  // 0058845E push 0x00
    CallAt(c, 0x0011E540, 0x00588465);  // 00588460 call 0x0011E540
    c.eax = c.esp + 0x88u;  // 00588465 lea eax, [esp+0x88]
    Push(c, c.ebx);  // 0058846C push ebx
    Push(c, c.eax);  // 0058846D push eax
    CallAt(c, R32(0x922B20u), 0x00588474);  // 0058846E call [0x00922B20]
    c.ecx = R32(c.eax);  // 00588474 mov ecx, [eax]
    W32(c.esp + 0x54u, c.ecx);  // 00588476 mov [esp+0x54], ecx
    c.edx = R32(c.eax + 0x4u);  // 0058847A mov edx, [eax+0x04]
    W32(c.esp + 0x58u, c.edx);  // 0058847D mov [esp+0x58], edx
    c.eax = R32(c.eax + 0x8u);  // 00588481 mov eax, [eax+0x08]
    Push(c, 0x43480000u);  // 00588484 push 0x43480000
    W32(c.esp + 0x60u, c.eax);  // 00588489 mov [esp+0x60], eax
    CallAt(c, R32(0x922230u), 0x00588493);  // 0058848D call [0x00922230]
    x87_push(c, double(F(c.esp + 0x64u)));  // 00588493 fld [esp+0x64]
    { double s = ST(c, 1); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s)); }  // 00588497 fmul st0, st1
    Push(c, 0x43480000u);  // 00588499 push 0x43480000
    FstpF(c, c.esp + 0x98u);  // 0058849E fstp [esp+0x98]
    c.ecx = R32(c.esp + 0x98u);  // 005884A5 mov ecx, [esp+0x98]
    x87_push(c, double(F(c.esp + 0x6Cu)));  // 005884AC fld [esp+0x6C]
    W32(c.esp + 0x50u, c.ecx);  // 005884B0 mov [esp+0x50], ecx
    { double s = ST(c, 1); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s)); }  // 005884B4 fmul st0, st1
    FstpF(c, c.esp + 0x9Cu);  // 005884B6 fstp [esp+0x9C]
    c.edx = R32(c.esp + 0x9Cu);  // 005884BD mov edx, [esp+0x9C]
    x87_push(c, double(F(c.esp + 0x70u)));  // 005884C4 fld [esp+0x70]
    W32(c.esp + 0x54u, c.edx);  // 005884C8 mov [esp+0x54], edx
    { double s = ST(c, 1); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s)); }  // 005884CC fmul st0, st1
    FstpF(c, c.esp + 0xA0u);  // 005884CE fstp [esp+0xA0]
    c.eax = R32(c.esp + 0xA0u);  // 005884D5 mov eax, [esp+0xA0]
    W32(c.esp + 0x58u, c.eax);  // 005884DC mov [esp+0x58], eax
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 005884E0 fstp st0
    CallAt(c, R32(0x922230u), 0x005884E8);  // 005884E2 call [0x00922230]
    LoadSS(c, 0, R32(c.esp + 0x74u));  // 005884E8 movss xmm0, dword ptr [esp+0x74]
    LoadSS(c, 1, R32(c.esp + 0x78u));  // 005884EE movss xmm1, dword ptr [esp+0x78]
    LoadSS(c, 2, R32(c.esp + 0x7Cu));  // 005884F4 movss xmm2, dword ptr [esp+0x7C]
    Push(c, 0x0u);  // 005884FA push 0x00
    Push(c, 0x3F800000u);  // 005884FC push 0x3F800000
    c.ecx = c.esp + 0x58u;  // 00588501 lea ecx, [esp+0x58]
    Push(c, c.ecx);  // 00588505 push ecx
    FstpF(c, c.esp + 0x50u);  // 00588506 fstp [esp+0x50]
    LoadSS(c, 3, R32(c.esp + 0x50u));  // 0058850A movss xmm3, dword ptr [esp+0x50]
    c.edx = c.esp + 0x68u;  // 00588510 lea edx, [esp+0x68]
    Push(c, c.edx);  // 00588514 push edx
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 00588515 mulss xmm0, xmm3
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x60u));  // 00588519 addss xmm0, [esp+0x60]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 0058851F mulss xmm1, xmm3
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.esp + 0x64u));  // 00588523 addss xmm1, [esp+0x64]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[3].f[0]);  // 00588529 mulss xmm2, xmm3
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(c.esp + 0x68u));  // 0058852D addss xmm2, [esp+0x68]
    Push(c, c.ebx);  // 00588533 push ebx
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 00588534 movss [esp+0x64], xmm0
    W32(c.esp + 0x68u, c.xmm[1].u[0]);  // 0058853A movss [esp+0x68], xmm1
    W32(c.esp + 0x6Cu, c.xmm[2].u[0]);  // 00588540 movss [esp+0x6C], xmm2
    CallAt(c, R32(0x9228DCu), 0x0058854C);  // 00588546 call [0x009228DC]
    c.eax = R32(0x921E54u);  // 0058854C mov eax, [0x00921E54]
    c.esp = c.esp + 0x40u;  // 00588551 add esp, 0x40
    if (c.eax != 0) {  // 00588556 jz 0x0058855D
        c.eax = c.eax + 0x4u;  // 00588558 add eax, 0x04
        goto loc_0058855F;  // 0058855B jmp 0x0058855F
    }
    c.eax = 0u;  // 0058855D xor eax, eax
loc_0058855F:
    c.esi = R32(c.eax);  // 0058855F mov esi, [eax]
    Push(c, 0x10u);  // 00588561 push 0x10
    CallAt(c, R32(0x922928u), 0x00588569);  // 00588563 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00588569 add esp, 0x04
    if (c.eax != 0) {  // 0058856E jz 0x00588581
        W32(c.eax, 0x7F4A28u);  // 00588570 mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, c.edi);  // 00588576 mov [eax+0x04], edi
        W32(c.eax + 0x8u, c.esi);  // 00588579 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ebx);  // 0058857C mov [eax+0x0C], ebx
        goto loc_00588583;  // 0058857F jmp 0x00588583
    }
    c.eax = 0u;  // 00588581 xor eax, eax
loc_00588583:
    Push(c, 0x0u);  // 00588583 push 0x00
    Push(c, c.eax);  // 00588585 push eax
    Push(c, c.esi);  // 00588586 push esi
    Push(c, 0x0u);  // 00588587 push 0x00
    Push(c, 0x0u);  // 00588589 push 0x00
    Push(c, 0x0u);  // 0058858B push 0x00
    CallAt(c, R32(0x92216Cu), 0x00588593);  // 0058858D call [0x0092216C]
    Push(c, 0x0u);  // 00588593 push 0x00
    CallAt(c, 0x0011E540, 0x0058859A);  // 00588595 call 0x0011E540
    c.edi = R32(c.esp + 0x98u);  // 0058859A mov edi, [esp+0x98]
    c.eax = c.esp + 0x88u;  // 005885A1 lea eax, [esp+0x88]
    Push(c, c.edi);  // 005885A8 push edi
    Push(c, c.eax);  // 005885A9 push eax
    CallAt(c, R32(0x922B20u), 0x005885B0);  // 005885AA call [0x00922B20]
    c.ecx = R32(c.eax);  // 005885B0 mov ecx, [eax]
    W32(c.esp + 0x54u, c.ecx);  // 005885B2 mov [esp+0x54], ecx
    c.edx = R32(c.eax + 0x4u);  // 005885B6 mov edx, [eax+0x04]
    W32(c.esp + 0x58u, c.edx);  // 005885B9 mov [esp+0x58], edx
    c.eax = R32(c.eax + 0x8u);  // 005885BD mov eax, [eax+0x08]
    Push(c, 0xC3480000u);  // 005885C0 push 0xC3480000
    W32(c.esp + 0x60u, c.eax);  // 005885C5 mov [esp+0x60], eax
    CallAt(c, R32(0x922230u), 0x005885CF);  // 005885C9 call [0x00922230]
    x87_push(c, double(F(c.esp + 0x64u)));  // 005885CF fld [esp+0x64]
    { double s = ST(c, 1); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s)); }  // 005885D3 fmul st0, st1
    Push(c, 0x43490000u);  // 005885D5 push 0x43490000
    FstpF(c, c.esp + 0x98u);  // 005885DA fstp [esp+0x98]
    c.ecx = R32(c.esp + 0x98u);  // 005885E1 mov ecx, [esp+0x98]
    x87_push(c, double(F(c.esp + 0x6Cu)));  // 005885E8 fld [esp+0x6C]
    W32(c.esp + 0x50u, c.ecx);  // 005885EC mov [esp+0x50], ecx
    { double s = ST(c, 1); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s)); }  // 005885F0 fmul st0, st1
    FstpF(c, c.esp + 0x9Cu);  // 005885F2 fstp [esp+0x9C]
    c.edx = R32(c.esp + 0x9Cu);  // 005885F9 mov edx, [esp+0x9C]
    x87_push(c, double(F(c.esp + 0x70u)));  // 00588600 fld [esp+0x70]
    W32(c.esp + 0x54u, c.edx);  // 00588604 mov [esp+0x54], edx
    { double s = ST(c, 1); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s)); }  // 00588608 fmul st0, st1
    FstpF(c, c.esp + 0xA0u);  // 0058860A fstp [esp+0xA0]
    c.eax = R32(c.esp + 0xA0u);  // 00588611 mov eax, [esp+0xA0]
    W32(c.esp + 0x58u, c.eax);  // 00588618 mov [esp+0x58], eax
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0058861C fstp st0
    CallAt(c, R32(0x922230u), 0x00588624);  // 0058861E call [0x00922230]
    LoadSS(c, 0, R32(c.esp + 0x74u));  // 00588624 movss xmm0, dword ptr [esp+0x74]
    LoadSS(c, 1, R32(c.esp + 0x78u));  // 0058862A movss xmm1, dword ptr [esp+0x78]
    LoadSS(c, 2, R32(c.esp + 0x7Cu));  // 00588630 movss xmm2, dword ptr [esp+0x7C]
    Push(c, 0x0u);  // 00588636 push 0x00
    { uint32_t ea = (uint32_t)(0x83EB90u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87SubR(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00588638 fsubr [0x0083EB90]
    Push(c, 0x3F800000u);  // 0058863E push 0x3F800000
    c.ecx = c.esp + 0x58u;  // 00588643 lea ecx, [esp+0x58]
    Push(c, c.ecx);  // 00588647 push ecx
    FstpF(c, c.esp + 0xB4u);  // 00588648 fstp [esp+0xB4]
    LoadSS(c, 3, R32(c.esp + 0xB4u));  // 0058864F movss xmm3, dword ptr [esp+0xB4]
    c.edx = c.esp + 0x68u;  // 00588658 lea edx, [esp+0x68]
    Push(c, c.edx);  // 0058865C push edx
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 0058865D mulss xmm0, xmm3
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x60u));  // 00588661 addss xmm0, [esp+0x60]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 00588667 mulss xmm1, xmm3
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.esp + 0x64u));  // 0058866B addss xmm1, [esp+0x64]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[3].f[0]);  // 00588671 mulss xmm2, xmm3
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(c.esp + 0x68u));  // 00588675 addss xmm2, [esp+0x68]
    Push(c, c.edi);  // 0058867B push edi
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 0058867C movss [esp+0x64], xmm0
    W32(c.esp + 0x68u, c.xmm[1].u[0]);  // 00588682 movss [esp+0x68], xmm1
    W32(c.esp + 0x6Cu, c.xmm[2].u[0]);  // 00588688 movss [esp+0x6C], xmm2
    CallAt(c, R32(0x9228DCu), 0x00588694);  // 0058868E call [0x009228DC]
    c.eax = R32(0x921E54u);  // 00588694 mov eax, [0x00921E54]
    c.esp = c.esp + 0x40u;  // 00588699 add esp, 0x40
    if (c.eax != 0) {  // 0058869E jz 0x005886A5
        c.eax = c.eax + 0x4u;  // 005886A0 add eax, 0x04
        goto loc_005886A7;  // 005886A3 jmp 0x005886A7
    }
    c.eax = 0u;  // 005886A5 xor eax, eax
loc_005886A7:
    c.esi = R32(c.eax);  // 005886A7 mov esi, [eax]
    Push(c, 0x10u);  // 005886A9 push 0x10
    CallAt(c, R32(0x922928u), 0x005886B1);  // 005886AB call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005886B1 add esp, 0x04
    if (c.eax != 0) {  // 005886B6 jz 0x005886CD
        W32(c.eax, 0x7F4A28u);  // 005886B8 mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, 0x57C9E0u);  // 005886BE mov dword ptr [eax+0x04], 0x57C9E0
        W32(c.eax + 0x8u, c.esi);  // 005886C5 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.edi);  // 005886C8 mov [eax+0x0C], edi
        goto loc_005886CF;  // 005886CB jmp 0x005886CF
    }
    c.eax = 0u;  // 005886CD xor eax, eax
loc_005886CF:
    Push(c, 0x0u);  // 005886CF push 0x00
    Push(c, c.eax);  // 005886D1 push eax
    Push(c, c.esi);  // 005886D2 push esi
    Push(c, 0x0u);  // 005886D3 push 0x00
    Push(c, 0x0u);  // 005886D5 push 0x00
    Push(c, 0x0u);  // 005886D7 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005886DF);  // 005886D9 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 005886DF add esp, 0x18
    c.edi = Pop(c);  // 005886E2 pop edi
    c.esi = Pop(c);  // 005886E3 pop esi
    c.ebp = Pop(c);  // 005886E4 pop ebp
    c.ebx = Pop(c);  // 005886E5 pop ebx
    c.esp = c.esp + 0x68u;  // 005886E6 add esp, 0x68
    return Ret(c);  // 005886E9 ret
}

// BroLvl_liberator_RunOn_58E600 (0058E600): a piece of FUN_0058e1a0 (+0x460); the texts Metal_Break; calls ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set, BroLvl_prologue_Scr_WaitTillOutput2_PROLOGUE_WaitTill_45CF40, ScrField_hefb05f93_LIBEATOR_56B1B0, ScrField_890B89DE_LIBEATOR, ScriptString_FromText, ScriptString_Release, ScrField_C51BB6D1_LIBEATOR, DynArray_Resize4_PROLOGUE, ScrField_9EAB50E1_LIBEATOR, BroLvl_libeator_DynArray_At_Resize, ScrIface_Call4A4Notify, BroLvl_prologue_DynArrayString_At; the script interface's 0x922188, 0x922C30, 0x92255C, 0x922928, 0x92216C, 0x9221DC, 0x92237C, 0x922548, 0x9224A8; an SEH frame
void BroLvl_liberator_RunOn_58E600(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 0058E600 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0058E606 push 0xFFFFFFFF
    Push(c, 0x34CDCFu);  // 0058E608 push 0x34CDCF
    Push(c, c.eax);  // 0058E60D push eax
    c.eax = R32(0x921E54u);  // 0058E60E mov eax, [0x00921E54]
    W32(c.fs_base, c.esp);  // 0058E613 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 0058E61A sub esp, 0x10
    Push(c, c.ebx);  // 0058E61D push ebx
    Push(c, c.ebp);  // 0058E61E push ebp
    c.ebp = 0u;  // 0058E61F xor ebp, ebp
    ua = c.eax; ub = c.ebp;
    Push(c, c.esi);  // 0058E623 push esi
    Push(c, c.edi);  // 0058E624 push edi
    if (ua != ub) {  // 0058E625 jz 0x0058E62C
        c.eax = c.eax + 0x4u;  // 0058E627 add eax, 0x04
        goto loc_0058E62E;  // 0058E62A jmp 0x0058E62E
    }
    c.eax = 0u;  // 0058E62C xor eax, eax
loc_0058E62E:
    c.eax = R32(c.eax);  // 0058E62E mov eax, [eax]
    Push(c, 0x7D1E69EDu);  // 0058E630 push 0x7D1E69ED
    Push(c, c.eax);  // 0058E635 push eax
    CallAt(c, R32(0x922188u), 0x0058E63C);  // 0058E636 call [0x00922188]
    c.esi = R32(c.esp + 0x38u);  // 0058E63C mov esi, [esp+0x38]
    Push(c, c.esi);  // 0058E640 push esi
    CallAt(c, 0x0011DB20, 0x0058E646);  // 0058E641 call 0x0011DB20
    c.edi = c.eax;  // 0058E646 mov edi, eax
    c.esp = c.esp + 0xCu;  // 0058E648 add esp, 0x0C
    if (c.edi == c.ebp) {  // 0058E64D jnz 0x0058E654
        c.edi = 0x922E94u;  // 0058E64F mov edi, 0x922E94
    }
    Push(c, 0xA6289AC2u);  // 0058E654 push 0xA6289AC2
    c.ecx = c.edi;  // 0058E659 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0058E660);  // 0058E65B call 0x0011DB70
    if (c.eax == c.ebp) {  // 0058E662 jnz 0x0058E671
        Push(c, c.ebp);  // 0058E664 push ebp
        Push(c, 0xA6289AC2u);  // 0058E665 push 0xA6289AC2
        c.ecx = c.edi;  // 0058E66A mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0058E671);  // 0058E66C call 0x0011EA10
    }
    c.eax = R32(0x922EC0u);  // 0058E671 mov eax, [0x00922EC0]
    Push(c, c.esi);  // 0058E676 push esi
    W32(c.esp + 0x14u, c.eax);  // 0058E677 mov [esp+0x14], eax
    W32(c.esp + 0x34u, c.ebp);  // 0058E67B mov [esp+0x34], ebp
    CallAt(c, 0x0011DB20, 0x0058E684);  // 0058E67F call 0x0011DB20
    c.edi = c.eax;  // 0058E684 mov edi, eax
    c.esp = c.esp + 0x4u;  // 0058E686 add esp, 0x04
    if (c.edi == c.ebp) {  // 0058E68B jnz 0x0058E692
        c.edi = 0x922E94u;  // 0058E68D mov edi, 0x922E94
    }
    Push(c, 0x890B89DEu);  // 0058E692 push 0x890B89DE
    c.ecx = c.edi;  // 0058E697 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0058E69E);  // 0058E699 call 0x0011DB70
    if (c.eax == c.ebp) {  // 0058E6A0 jnz 0x0058E6B4
        c.eax = R32(0x922EC0u);  // 0058E6A2 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0058E6A7 push eax
        Push(c, 0x890B89DEu);  // 0058E6A8 push 0x890B89DE
        c.ecx = c.edi;  // 0058E6AD mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0058E6B4);  // 0058E6AF call 0x0011EA10
    }
    c.ebx = R32(c.eax);  // 0058E6B4 mov ebx, [eax]
    Push(c, c.esi);  // 0058E6B6 push esi
    CallAt(c, R32(0x922C30u), 0x0058E6BD);  // 0058E6B7 call [0x00922C30]
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0058E6BD cvtsi2ss xmm0, eax
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83ECA4u));  // 0058E6C1 mulss xmm0, [0x0083ECA4]
    Push(c, c.esi);  // 0058E6C9 push esi
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0058E6CA movss [esp+0x1C], xmm0
    CallAt(c, R32(0x922C30u), 0x0058E6D6);  // 0058E6D0 call [0x00922C30]
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0058E6D6 cvtsi2ss xmm0, eax
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EC3Cu));  // 0058E6DA mulss xmm0, [0x0083EC3C]
    Push(c, 0x1u);  // 0058E6E2 push 0x01
    Push(c, c.esi);  // 0058E6E4 push esi
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0058E6E5 movss [esp+0x28], xmm0
    CallAt(c, R32(0x92255Cu), 0x0058E6F1);  // 0058E6EB call [0x0092255C]
    c.esp = c.esp + 0x10u;  // 0058E6F1 add esp, 0x10
    c.ecx = c.esp + 0x30u;  // 0058E6F4 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 0058E6F8 push ecx
    c.edx = c.esp + 0x14u;  // 0058E6F9 lea edx, [esp+0x14]
    Push(c, c.edx);  // 0058E6FD push edx
    c.eax = 0xCE270885u;  // 0058E6FE mov eax, 0xCE270885
    Push(c, c.eax);  // 0058E703 push eax
    Push(c, c.ecx);  // 0058E704 push ecx
    c.eax = c.esp;  // 0058E705 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0058E707 mov [esp+0x2C], esp
    W32(c.eax, c.esi);  // 0058E70B mov [eax], esi
    CallAt(c, 0x0045CF40, 0x0058E712);  // 0058E70D call 0x0045CF40
    Push(c, c.esi);  // 0058E712 push esi
    CallAt(c, 0x0011DB20, 0x0058E718);  // 0058E713 call 0x0011DB20
    c.edi = c.eax;  // 0058E718 mov edi, eax
    c.esp = c.esp + 0x14u;  // 0058E71A add esp, 0x14
    if (c.edi == c.ebp) {  // 0058E71F jnz 0x0058E726
        c.edi = 0x922E94u;  // 0058E721 mov edi, 0x922E94
    }
    Push(c, 0x7827B39Eu);  // 0058E726 push 0x7827B39E
    c.ecx = c.edi;  // 0058E72B mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0058E732);  // 0058E72D call 0x0011DB70
    if (c.eax == c.ebp) {  // 0058E734 jnz 0x0058E750
        SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 0058E736 mov al, byte ptr [0x00922ED0]
        W8(c.esp + 0x1Cu, uint8_t((c.eax & 0xFF)));  // 0058E73B mov byte ptr [esp+0x1C], al
        c.ecx = R32(c.esp + 0x1Cu);  // 0058E73F mov ecx, [esp+0x1C]
        Push(c, c.ecx);  // 0058E743 push ecx
        Push(c, 0x7827B39Eu);  // 0058E744 push 0x7827B39E
        c.ecx = c.edi;  // 0058E749 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0058E750);  // 0058E74B call 0x0011EA10
    }
    if (uint32_t(R8(c.eax)) != 0x0u) {  // 0058E753 jz 0x0058E783
        Push(c, 0xCu);  // 0058E755 push 0x0C
        CallAt(c, R32(0x922928u), 0x0058E75D);  // 0058E757 call [0x00922928]
        c.esp = c.esp + 0x4u;  // 0058E75D add esp, 0x04
        if (c.eax == c.ebp) goto loc_0058E897;  // 0058E762 jz 0x0058E897
        Push(c, c.ebp);  // 0058E768 push ebp
        Push(c, c.eax);  // 0058E769 push eax
        Push(c, c.esi);  // 0058E76A push esi
        Push(c, c.ebp);  // 0058E76B push ebp
        Push(c, c.ebp);  // 0058E76C push ebp
        W32(c.eax, 0x7F5BA0u);  // 0058E76D mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x58E600u);  // 0058E773 mov dword ptr [eax+0x04], 0x58E600
        W32(c.eax + 0x8u, c.esi);  // 0058E77A mov [eax+0x08], esi
        Push(c, c.ebp);  // 0058E77D push ebp
        goto loc_0058EBB9;  // 0058E77E jmp 0x0058EBB9
    }
    c.edx = R32(c.esp + 0x30u);  // 0058E783 mov edx, [esp+0x30]
    if (c.edx != R32(0x921E68u)) goto loc_0058E7D3;  // 0058E78D jnz 0x0058E7D3
    c.eax = R32(0x921E54u);  // 0058E78F mov eax, [0x00921E54]
    if (c.eax != c.ebp) {  // 0058E796 jz 0x0058E79D
        c.eax = c.eax + 0x4u;  // 0058E798 add eax, 0x04
        goto loc_0058E79F;  // 0058E79B jmp 0x0058E79F
    }
    c.eax = 0u;  // 0058E79D xor eax, eax
loc_0058E79F:
    c.edi = R32(c.eax);  // 0058E79F mov edi, [eax]
    Push(c, 0xCu);  // 0058E7A1 push 0x0C
    CallAt(c, R32(0x922928u), 0x0058E7A9);  // 0058E7A3 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0058E7A9 add esp, 0x04
    if (c.eax != c.ebp) {  // 0058E7AE jz 0x0058E7C2
        W32(c.eax, 0x7F5BA0u);  // 0058E7B0 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x567480u);  // 0058E7B6 mov dword ptr [eax+0x04], 0x567480
        W32(c.eax + 0x8u, c.edi);  // 0058E7BD mov [eax+0x08], edi
        goto loc_0058E7C4;  // 0058E7C0 jmp 0x0058E7C4
    }
    c.eax = 0u;  // 0058E7C2 xor eax, eax
loc_0058E7C4:
    Push(c, c.ebp);  // 0058E7C4 push ebp
    Push(c, c.eax);  // 0058E7C5 push eax
    Push(c, c.edi);  // 0058E7C6 push edi
    Push(c, c.ebp);  // 0058E7C7 push ebp
    Push(c, c.ebp);  // 0058E7C8 push ebp
    Push(c, c.ebp);  // 0058E7C9 push ebp
    CallAt(c, R32(0x92216Cu), 0x0058E7D0);  // 0058E7CA call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0058E7D0 add esp, 0x18
loc_0058E7D3:
    Push(c, c.ecx);  // 0058E7D3 push ecx
    c.eax = c.esp;  // 0058E7D4 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 0058E7D6 mov [esp+0x34], esp
    W32(c.eax, c.esi);  // 0058E7DA mov [eax], esi
    CallAt(c, 0x0056B1B0, 0x0058E7E1);  // 0058E7DC call 0x0056B1B0
    LoadSS(c, 1, R32(c.eax));  // 0058E7E1 movss xmm1, dword ptr [eax]
    c.xmm[0].f[0] = float(int32_t(R32(c.esp + 0x14u)));  // 0058E7E5 cvtsi2ss xmm0, [esp+0x14]
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 0058E7EB subss xmm1, xmm0
    W32(c.eax, c.xmm[1].u[0]);  // 0058E7EF movss [eax], xmm1
    c.eax = c.esp;  // 0058E7F3 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 0058E7F5 mov [esp+0x34], esp
    W32(c.eax, c.esi);  // 0058E7F9 mov [eax], esi
    CallAt(c, 0x0056B1B0, 0x0058E800);  // 0058E7FB call 0x0056B1B0
    c.eax = R32(c.eax);  // 0058E800 mov eax, [eax]
    LoadSS(c, 0, R32(0x83EB20u));  // 0058E802 movss xmm0, dword ptr [0x0083EB20]
    c.esp = c.esp + 0x4u;  // 0058E80A add esp, 0x04
    W32(c.esp + 0x30u, c.eax);  // 0058E80D mov [esp+0x30], eax
    if (c.xmm[0].f[0] > F(c.esp + 0x30u)) {  // 0058E816 jbe 0x0058E81F
        c.eax = 0x1u;  // 0058E818 mov eax, 0x01
        goto loc_0058E821;  // 0058E81D jmp 0x0058E821
    }
    c.eax = 0u;  // 0058E81F xor eax, eax
loc_0058E821:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0058E821 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 0058E82C lahf
    Push(c, c.ecx);  // 0058E82D push ecx
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    c.eax = c.esp;  // 0058E831 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 0058E833 mov [esp+0x34], esp
    W32(c.eax, c.esi);  // 0058E837 mov [eax], esi
    if (!EvenParity(ua & ub)) goto loc_0058E8A4;  // 0058E839 jnp 0x0058E8A4
    CallAt(c, 0x0056BAF0, 0x0058E840);  // 0058E83B call 0x0056BAF0
    W32(c.eax, 0x4u);  // 0058E840 mov dword ptr [eax], 0x04
    c.eax = R32(0x921E54u);  // 0058E846 mov eax, [0x00921E54]
    c.edx = R32(c.eax + 0xB24u);  // 0058E84B mov edx, [eax+0xB24]
    c.esp = c.esp + 0x4u;  // 0058E851 add esp, 0x04
    c.edx = c.edx + 1u;  // 0058E854 inc edx
    W32(c.eax + 0xB24u, c.edx);  // 0058E855 mov [eax+0xB24], edx
    c.eax = R32(0x921E54u);  // 0058E85B mov eax, [0x00921E54]
    if (c.eax != c.ebp) {  // 0058E862 jz 0x0058E869
        c.eax = c.eax + 0x4u;  // 0058E864 add eax, 0x04
        goto loc_0058E86B;  // 0058E867 jmp 0x0058E86B
    }
    c.eax = 0u;  // 0058E869 xor eax, eax
loc_0058E86B:
    c.esi = R32(c.eax);  // 0058E86B mov esi, [eax]
    Push(c, 0xCu);  // 0058E86D push 0x0C
    CallAt(c, R32(0x922928u), 0x0058E875);  // 0058E86F call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0058E875 add esp, 0x04
    if (c.eax == c.ebp) goto loc_0058E897;  // 0058E87A jz 0x0058E897
    Push(c, c.ebp);  // 0058E87C push ebp
    Push(c, c.eax);  // 0058E87D push eax
    Push(c, c.esi);  // 0058E87E push esi
    Push(c, c.ebp);  // 0058E87F push ebp
    Push(c, c.ebp);  // 0058E880 push ebp
    W32(c.eax, 0x7F5BA0u);  // 0058E881 mov dword ptr [eax], 0x7F5BA0
    W32(c.eax + 0x4u, 0x589680u);  // 0058E887 mov dword ptr [eax+0x04], 0x589680
    W32(c.eax + 0x8u, c.esi);  // 0058E88E mov [eax+0x08], esi
    Push(c, c.ebp);  // 0058E891 push ebp
    goto loc_0058EBB9;  // 0058E892 jmp 0x0058EBB9
loc_0058E897:
    Push(c, c.ebp);  // 0058E897 push ebp
    c.eax = 0u;  // 0058E898 xor eax, eax
    Push(c, c.eax);  // 0058E89A push eax
    Push(c, c.esi);  // 0058E89B push esi
    Push(c, c.ebp);  // 0058E89C push ebp
    Push(c, c.ebp);  // 0058E89D push ebp
    Push(c, c.ebp);  // 0058E89E push ebp
    goto loc_0058EBB9;  // 0058E89F jmp 0x0058EBB9
loc_0058E8A4:
    CallAt(c, 0x0056B1B0, 0x0058E8A9);  // 0058E8A4 call 0x0056B1B0
    c.ecx = R32(c.esp + 0x18u);  // 0058E8A9 mov ecx, [esp+0x18]
    c.edx = R32(c.eax);  // 0058E8AD mov edx, [eax]
    W32(c.esp + 0x34u, c.ecx);  // 0058E8AF mov [esp+0x34], ecx
    LoadSS(c, 0, R32(c.esp + 0x34u));  // 0058E8B3 movss xmm0, dword ptr [esp+0x34]
    c.esp = c.esp + 0x4u;  // 0058E8B9 add esp, 0x04
    W32(c.esp + 0x1Cu, c.edx);  // 0058E8BC mov [esp+0x1C], edx
    if (c.xmm[0].f[0] > F(c.esp + 0x1Cu)) {  // 0058E8C5 jbe 0x0058E8CE
        c.eax = 0x1u;  // 0058E8C7 mov eax, 0x01
        goto loc_0058E8D0;  // 0058E8CC jmp 0x0058E8D0
    }
    c.eax = 0u;  // 0058E8CE xor eax, eax
loc_0058E8D0:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0058E8D0 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 0058E8DB lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0058E918;  // 0058E8DF jnp 0x0058E918
    Push(c, c.ecx);  // 0058E8E1 push ecx
    c.eax = c.esp;  // 0058E8E2 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 0058E8E4 mov [esp+0x34], esp
    W32(c.eax, c.esi);  // 0058E8E8 mov [eax], esi
    CallAt(c, 0x0056B1B0, 0x0058E8EF);  // 0058E8EA call 0x0056B1B0
    LoadSS(c, 0, R32(c.eax));  // 0058E8EF movss xmm0, dword ptr [eax]
    c.esp = c.esp + 0x4u;  // 0058E8F3 add esp, 0x04
    if (!(c.xmm[0].f[0] >= F(0x83EB20u))) goto loc_0058E918;  // 0058E8FD jb 0x0058E918
    Push(c, c.ecx);  // 0058E8FF push ecx
    c.eax = c.esp;  // 0058E900 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 0058E902 mov [esp+0x34], esp
    W32(c.eax, c.esi);  // 0058E906 mov [eax], esi
    CallAt(c, 0x0056BAF0, 0x0058E90D);  // 0058E908 call 0x0056BAF0
    W32(c.eax, 0x3u);  // 0058E90D mov dword ptr [eax], 0x03
    goto loc_0058EA04;  // 0058E913 jmp 0x0058EA04
loc_0058E918:
    Push(c, c.ecx);  // 0058E918 push ecx
    c.eax = c.esp;  // 0058E919 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 0058E91B mov [esp+0x34], esp
    W32(c.eax, c.esi);  // 0058E91F mov [eax], esi
    CallAt(c, 0x0056B1B0, 0x0058E926);  // 0058E921 call 0x0056B1B0
    c.ecx = R32(c.esp + 0x1Cu);  // 0058E926 mov ecx, [esp+0x1C]
    c.edx = R32(c.eax);  // 0058E92A mov edx, [eax]
    W32(c.esp + 0x34u, c.ecx);  // 0058E92C mov [esp+0x34], ecx
    LoadSS(c, 0, R32(c.esp + 0x34u));  // 0058E930 movss xmm0, dword ptr [esp+0x34]
    c.esp = c.esp + 0x4u;  // 0058E936 add esp, 0x04
    W32(c.esp + 0x1Cu, c.edx);  // 0058E939 mov [esp+0x1C], edx
    if (c.xmm[0].f[0] > F(c.esp + 0x1Cu)) {  // 0058E942 jbe 0x0058E94B
        c.eax = 0x1u;  // 0058E944 mov eax, 0x01
        goto loc_0058E94D;  // 0058E949 jmp 0x0058E94D
    }
    c.eax = 0u;  // 0058E94B xor eax, eax
loc_0058E94D:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0058E94D cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 0058E958 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0058E990;  // 0058E95C jnp 0x0058E990
    Push(c, c.ecx);  // 0058E95E push ecx
    c.eax = c.esp;  // 0058E95F mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 0058E961 mov [esp+0x34], esp
    W32(c.eax, c.esi);  // 0058E965 mov [eax], esi
    CallAt(c, 0x0056B1B0, 0x0058E96C);  // 0058E967 call 0x0056B1B0
    LoadSS(c, 0, R32(c.eax));  // 0058E96C movss xmm0, dword ptr [eax]
    c.esp = c.esp + 0x4u;  // 0058E970 add esp, 0x04
    if (!(c.xmm[0].f[0] >= F(c.esp + 0x14u))) goto loc_0058E990;  // 0058E978 jb 0x0058E990
    Push(c, c.ecx);  // 0058E97A push ecx
    c.eax = c.esp;  // 0058E97B mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 0058E97D mov [esp+0x34], esp
    W32(c.eax, c.esi);  // 0058E981 mov [eax], esi
    CallAt(c, 0x0056BAF0, 0x0058E988);  // 0058E983 call 0x0056BAF0
    W32(c.eax, 0x2u);  // 0058E988 mov dword ptr [eax], 0x02
    goto loc_0058EA04;  // 0058E98E jmp 0x0058EA04
loc_0058E990:
    Push(c, c.esi);  // 0058E990 push esi
    CallAt(c, R32(0x922C30u), 0x0058E997);  // 0058E991 call [0x00922C30]
    c.edi = c.eax;  // 0058E997 mov edi, eax
    c.eax = c.esp;  // 0058E999 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 0058E99B mov [esp+0x34], esp
    W32(c.eax, c.esi);  // 0058E99F mov [eax], esi
    CallAt(c, 0x0056B1B0, 0x0058E9A6);  // 0058E9A1 call 0x0056B1B0
    c.eax = R32(c.eax);  // 0058E9A6 mov eax, [eax]
    c.esp = c.esp + 0x4u;  // 0058E9A8 add esp, 0x04
    W32(c.esp + 0x30u, c.eax);  // 0058E9AB mov [esp+0x30], eax
    c.xmm[0].f[0] = float(int32_t(c.edi));  // 0058E9AF cvtsi2ss xmm0, edi
    if (c.xmm[0].f[0] > F(c.esp + 0x30u)) {  // 0058E9B8 jbe 0x0058E9C1
        c.eax = 0x1u;  // 0058E9BA mov eax, 0x01
        goto loc_0058E9C3;  // 0058E9BF jmp 0x0058E9C3
    }
    c.eax = 0u;  // 0058E9C1 xor eax, eax
loc_0058E9C3:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0058E9C3 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 0058E9CE lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0058EA07;  // 0058E9D2 jnp 0x0058EA07
    Push(c, c.ecx);  // 0058E9D4 push ecx
    c.eax = c.esp;  // 0058E9D5 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 0058E9D7 mov [esp+0x34], esp
    W32(c.eax, c.esi);  // 0058E9DB mov [eax], esi
    CallAt(c, 0x0056B1B0, 0x0058E9E2);  // 0058E9DD call 0x0056B1B0
    LoadSS(c, 0, R32(c.eax));  // 0058E9E2 movss xmm0, dword ptr [eax]
    c.esp = c.esp + 0x4u;  // 0058E9E6 add esp, 0x04
    if (!(c.xmm[0].f[0] >= F(c.esp + 0x18u))) goto loc_0058EA07;  // 0058E9EE jb 0x0058EA07
    Push(c, c.ecx);  // 0058E9F0 push ecx
    c.eax = c.esp;  // 0058E9F1 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 0058E9F3 mov [esp+0x34], esp
    W32(c.eax, c.esi);  // 0058E9F7 mov [eax], esi
    CallAt(c, 0x0056BAF0, 0x0058E9FE);  // 0058E9F9 call 0x0056BAF0
    W32(c.eax, 0x1u);  // 0058E9FE mov dword ptr [eax], 0x01
loc_0058EA04:
    c.esp = c.esp + 0x4u;  // 0058EA04 add esp, 0x04
loc_0058EA07:
    Push(c, c.ecx);  // 0058EA07 push ecx
    c.eax = c.esp;  // 0058EA08 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 0058EA0A mov [esp+0x34], esp
    W32(c.eax, c.esi);  // 0058EA0E mov [eax], esi
    CallAt(c, 0x0056BAF0, 0x0058EA15);  // 0058EA10 call 0x0056BAF0
    c.ecx = R32(c.eax);  // 0058EA15 mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 0058EA17 add esp, 0x04
    if (c.ebx == c.ecx) goto loc_0058EB8C;  // 0058EA1C jz 0x0058EB8C
    Push(c, 0x805F8Cu);  // 0058EA22 push 0x805F8C
    c.ecx = c.esp + 0x34u;  // 0058EA27 lea ecx, [esp+0x34]
    CallAt(c, 0x0011EB50, 0x0058EA30);  // 0058EA2B call 0x0011EB50
    Push(c, c.ebp);  // 0058EA30 push ebp
    Push(c, c.ebp);  // 0058EA31 push ebp
    Push(c, c.ebp);  // 0058EA32 push ebp
    c.ecx = c.esp + 0x3Cu;  // 0058EA33 lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 0058EA37 push ecx
    Push(c, c.esi);  // 0058EA38 push esi
    W32(c.esp + 0x3Cu, c.ebp);  // 0058EA39 mov [esp+0x3C], ebp
    CallAt(c, R32(0x9221DCu), 0x0058EA43);  // 0058EA3D call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0058EA43 add esp, 0x14
    c.ecx = c.esp + 0x30u;  // 0058EA46 lea ecx, [esp+0x30]
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 0058EA4A mov dword ptr [esp+0x28], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0058EA57);  // 0058EA52 call 0x0011D640
    Push(c, c.ecx);  // 0058EA57 push ecx
    c.eax = c.esp;  // 0058EA58 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 0058EA5A mov [esp+0x34], esp
    W32(c.eax, c.esi);  // 0058EA5E mov [eax], esi
    CallAt(c, 0x0056AED0, 0x0058EA65);  // 0058EA60 call 0x0056AED0
    c.ebp = R32(0x921E54u);  // 0058EA65 mov ebp, [0x00921E54]
    c.edi = R32(c.eax);  // 0058EA6B mov edi, [eax]
    c.eax = R32(c.ebp + 0xBD4u);  // 0058EA6D mov eax, [ebp+0xBD4]
    c.ebp = c.ebp + 0xBCCu;  // 0058EA73 add ebp, 0xBCC
    c.esp = c.esp + 0x4u;  // 0058EA79 add esp, 0x04
    if (c.edi >= c.eax) {  // 0058EA7E jb 0x0058EA8F
        c.eax = c.edi + 0x4u;  // 0058EA80 lea eax, [edi+0x04]
        Push(c, c.eax);  // 0058EA83 push eax
        c.ecx = c.edi + 0x1u;  // 0058EA84 lea ecx, [edi+0x01]
        Push(c, c.ecx);  // 0058EA87 push ecx
        c.ecx = c.ebp;  // 0058EA88 mov ecx, ebp
        CallAt(c, 0x0045CAD0, 0x0058EA8F);  // 0058EA8A call 0x0045CAD0
    }
    c.edx = R32(c.ebp);  // 0058EA8F mov edx, [ebp]
    Push(c, c.ecx);  // 0058EA92 push ecx
    c.edi = c.edx + c.edi * 4;  // 0058EA93 lea edi, [edx+edi*4]
    c.edi = R32(c.edi);  // 0058EA96 mov edi, [edi]
    c.eax = c.esp;  // 0058EA98 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 0058EA9A mov [esp+0x34], esp
    W32(c.eax, c.esi);  // 0058EA9E mov [eax], esi
    CallAt(c, 0x0056BAF0, 0x0058EAA5);  // 0058EAA0 call 0x0056BAF0
    c.eax = R32(c.eax);  // 0058EAA5 mov eax, [eax]
    Push(c, c.eax);  // 0058EAA7 push eax
    Push(c, c.edi);  // 0058EAA8 push edi
    CallAt(c, R32(0x92237Cu), 0x0058EAAF);  // 0058EAA9 call [0x0092237C]
    c.edi = R32(0x922EC0u);  // 0058EAAF mov edi, [0x00922EC0]
    c.esp = c.esp + 0x8u;  // 0058EAB5 add esp, 0x08
    c.eax = c.esp;  // 0058EAB8 mov eax, esp
    c.ebp = c.edi;  // 0058EABA mov ebp, edi
    W32(c.esp + 0x34u, c.esp);  // 0058EABC mov [esp+0x34], esp
    W32(c.eax, c.esi);  // 0058EAC0 mov [eax], esi
    CallAt(c, 0x0056BAF0, 0x0058EAC7);  // 0058EAC2 call 0x0056BAF0
    c.eax = R32(c.eax);  // 0058EAC7 mov eax, [eax]
    c.esp = c.esp + 0x4u;  // 0058EAC9 add esp, 0x04
    ua = c.eax; ub = 0x2u;
    c.eax = c.eax - 0x2u;  // 0058EACC sub eax, 0x02
    if (ua != ub) {  // 0058EACF jz 0x0058EAFE
        c.eax = c.eax - 1u;  // 0058EAD1 dec eax
        if (c.eax != 0) goto loc_0058EB23;  // 0058EAD2 jnz 0x0058EB23
        Push(c, c.ecx);  // 0058EAD4 push ecx
        c.eax = c.esp;  // 0058EAD5 mov eax, esp
        W32(c.esp + 0x34u, c.esp);  // 0058EAD7 mov [esp+0x34], esp
        W32(c.eax, c.esi);  // 0058EADB mov [eax], esi
        CallAt(c, 0x0056B770, 0x0058EAE2);  // 0058EADD call 0x0056B770
        c.ebp = R32(c.eax);  // 0058EAE2 mov ebp, [eax]
        c.eax = c.esp;  // 0058EAE4 mov eax, esp
        c.ebp = c.ebp + 0xDu;  // 0058EAE6 add ebp, 0x0D
        W32(c.esp + 0x34u, c.esp);  // 0058EAE9 mov [esp+0x34], esp
        W32(c.eax, c.esi);  // 0058EAED mov [eax], esi
        CallAt(c, 0x0056B770, 0x0058EAF4);  // 0058EAEF call 0x0056B770
        c.edi = R32(c.eax);  // 0058EAF4 mov edi, [eax]
        c.esp = c.esp + 0x4u;  // 0058EAF6 add esp, 0x04
        c.edi = c.edi + 0x18u;  // 0058EAF9 add edi, 0x18
        goto loc_0058EB23;  // 0058EAFC jmp 0x0058EB23
    }
    Push(c, c.ecx);  // 0058EAFE push ecx
    c.eax = c.esp;  // 0058EAFF mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 0058EB01 mov [esp+0x34], esp
    W32(c.eax, c.esi);  // 0058EB05 mov [eax], esi
    CallAt(c, 0x0056B770, 0x0058EB0C);  // 0058EB07 call 0x0056B770
    c.ebp = R32(c.eax);  // 0058EB0C mov ebp, [eax]
    c.eax = c.esp;  // 0058EB0E mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 0058EB10 mov [esp+0x34], esp
    W32(c.eax, c.esi);  // 0058EB14 mov [eax], esi
    CallAt(c, 0x0056B770, 0x0058EB1B);  // 0058EB16 call 0x0056B770
    c.edi = R32(c.eax);  // 0058EB1B mov edi, [eax]
    c.esp = c.esp + 0x4u;  // 0058EB1D add esp, 0x04
    c.edi = c.edi + 0xDu;  // 0058EB20 add edi, 0x0D
loc_0058EB23:
    if (c.ebp == R32(0x922EC0u)) goto loc_0058EB8C;  // 0058EB29 jz 0x0058EB8C
    c.ecx = R32(0x921E54u);  // 0058EB2B mov ecx, [0x00921E54]
    Push(c, c.edi);  // 0058EB31 push edi
    c.ecx = c.ecx + 0x944u;  // 0058EB32 add ecx, 0x944
    CallAt(c, 0x005B4D70, 0x0058EB3D);  // 0058EB38 call 0x005B4D70
    c.ebx = R32(c.eax);  // 0058EB3D mov ebx, [eax]
    if (c.ebx != 0) {  // 0058EB41 jz 0x0058EB4C
        Push(c, c.ebx);  // 0058EB43 push ebx
        CallAt(c, 0x0011B450, 0x0058EB49);  // 0058EB44 call 0x0011B450
        c.esp = c.esp + 0x4u;  // 0058EB49 add esp, 0x04
    }
    c.ecx = R32(0x921E54u);  // 0058EB4C mov ecx, [0x00921E54]
    Push(c, c.edi);  // 0058EB52 push edi
    c.ecx = c.ecx + 0xD84u;  // 0058EB53 add ecx, 0xD84
    CallAt(c, 0x0045CDB0, 0x0058EB5E);  // 0058EB59 call 0x0045CDB0
    Push(c, c.ebx);  // 0058EB5E push ebx
    Push(c, c.eax);  // 0058EB5F push eax
    Push(c, c.esi);  // 0058EB60 push esi
    CallAt(c, R32(0x922548u), 0x0058EB67);  // 0058EB61 call [0x00922548]
    c.ecx = R32(0x921E54u);  // 0058EB67 mov ecx, [0x00921E54]
    c.esp = c.esp + 0xCu;  // 0058EB6D add esp, 0x0C
    Push(c, c.ebp);  // 0058EB70 push ebp
    c.ecx = c.ecx + 0x944u;  // 0058EB71 add ecx, 0x944
    CallAt(c, 0x005B4D70, 0x0058EB7C);  // 0058EB77 call 0x005B4D70
    c.eax = R32(c.eax);  // 0058EB7C mov eax, [eax]
    if (c.eax == 0) goto loc_0058EB8C;  // 0058EB80 jz 0x0058EB8C
    Push(c, c.eax);  // 0058EB82 push eax
    CallAt(c, R32(0x9224A8u), 0x0058EB89);  // 0058EB83 call [0x009224A8]
    c.esp = c.esp + 0x4u;  // 0058EB89 add esp, 0x04
loc_0058EB8C:
    Push(c, 0xCu);  // 0058EB8C push 0x0C
    CallAt(c, R32(0x922928u), 0x0058EB94);  // 0058EB8E call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0058EB94 add esp, 0x04
    if (c.eax != 0) {  // 0058EB99 jz 0x0058EBAD
        W32(c.eax, 0x7F5BA0u);  // 0058EB9B mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x58E600u);  // 0058EBA1 mov dword ptr [eax+0x04], 0x58E600
        W32(c.eax + 0x8u, c.esi);  // 0058EBA8 mov [eax+0x08], esi
        goto loc_0058EBAF;  // 0058EBAB jmp 0x0058EBAF
    }
    c.eax = 0u;  // 0058EBAD xor eax, eax
loc_0058EBAF:
    Push(c, 0x0u);  // 0058EBAF push 0x00
    Push(c, c.eax);  // 0058EBB1 push eax
    Push(c, c.esi);  // 0058EBB2 push esi
    Push(c, 0x0u);  // 0058EBB3 push 0x00
    Push(c, 0x0u);  // 0058EBB5 push 0x00
    Push(c, 0x0u);  // 0058EBB7 push 0x00
loc_0058EBB9:
    CallAt(c, R32(0x92216Cu), 0x0058EBBF);  // 0058EBB9 call [0x0092216C]
    c.ecx = R32(c.esp + 0x38u);  // 0058EBBF mov ecx, [esp+0x38]
    c.esp = c.esp + 0x18u;  // 0058EBC3 add esp, 0x18
    c.edi = Pop(c);  // 0058EBC6 pop edi
    c.esi = Pop(c);  // 0058EBC7 pop esi
    c.ebp = Pop(c);  // 0058EBC8 pop ebp
    W32(c.fs_base, c.ecx);  // 0058EBC9 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0058EBD0 pop ebx
    c.esp = c.esp + 0x1Cu;  // 0058EBD1 add esp, 0x1C
    return Ret(c);  // 0058EBD4 ret
}

// BroLvl_liberator_BombImpacts_WaitLoop_59B390 (0059B390): the texts script_origin, impact_bomb_water, impact_bomb_lg_hit, impact_bomb_sm_hit; calls DynArray_Resize4_PROLOGUE, PtrVector_Assign_PROLOGUE_45C270, BroLvl_liberator_SpawnWithFlags, ScriptString_FromText, ScriptString_Release, Scr_Free, DynArray_Resize, Scr_CallImport221DC, Scr_AddThreadImport, BroLvl_prologue_DynArray_At_Resize, Scr_Wait, Scr_GetEntObjectOrEmpty, KeyTable_DefaultD8D2AA25, KeyTable_Default35AAF3, KeyTable_Set35AAF3; the script interface's 0x9222F0, 0x9221DC, 0x922928, 0x92216C, 0x922210, 0x922B20; a loop; an SEH frame
void BroLvl_liberator_BombImpacts_WaitLoop_59B390(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0059B390 push 0xFFFFFFFF
    Push(c, 0x34D076u);  // 0059B392 push 0x34D076
    c.eax = R32(c.fs_base);  // 0059B397 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0059B39D push eax
    W32(c.fs_base, c.esp);  // 0059B39E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xB0u;  // 0059B3A5 sub esp, 0xB0
    Push(c, c.ebx);  // 0059B3AB push ebx
    Push(c, c.ebp);  // 0059B3AC push ebp
    Push(c, c.esi);  // 0059B3AD push esi
    c.esi = 0u;  // 0059B3AE xor esi, esi
    Push(c, c.edi);  // 0059B3B0 push edi
    W32(c.esp + 0x2Cu, c.esi);  // 0059B3B1 mov [esp+0x2C], esi
    W32(c.esp + 0x30u, c.esi);  // 0059B3B5 mov [esp+0x30], esi
    W32(c.esp + 0x34u, c.esi);  // 0059B3B9 mov [esp+0x34], esi
    W32(c.esp + 0xC8u, c.esi);  // 0059B3BD mov [esp+0xC8], esi
    W32(c.esp + 0x20u, c.esi);  // 0059B3C4 mov [esp+0x20], esi
    W32(c.esp + 0x24u, c.esi);  // 0059B3C8 mov [esp+0x24], esi
    W32(c.esp + 0x28u, c.esi);  // 0059B3CC mov [esp+0x28], esi
    W32(c.esp + 0x38u, c.esi);  // 0059B3D0 mov [esp+0x38], esi
    W32(c.esp + 0x3Cu, c.esi);  // 0059B3D4 mov [esp+0x3C], esi
    W32(c.esp + 0x40u, c.esi);  // 0059B3D8 mov [esp+0x40], esi
    W32(c.esp + 0x48u, c.esi);  // 0059B3DC mov [esp+0x48], esi
    W32(c.esp + 0x4Cu, c.esi);  // 0059B3E0 mov [esp+0x4C], esi
    W32(c.esp + 0x50u, c.esi);  // 0059B3E4 mov [esp+0x50], esi
    Push(c, 0x4u);  // 0059B3E8 push 0x04
    Push(c, 0x1u);  // 0059B3EA push 0x01
    c.ecx = c.esp + 0x34u;  // 0059B3EC lea ecx, [esp+0x34]
    W8(c.esp + 0xD0u, uint8_t(0x3u));  // 0059B3F0 mov byte ptr [esp+0xD0], 0x03
    CallAt(c, 0x0045CAD0, 0x0059B3FD);  // 0059B3F8 call 0x0045CAD0
    c.edi = R32(c.esp + 0x2Cu);  // 0059B3FD mov edi, [esp+0x2C]
    Push(c, 0x4u);  // 0059B401 push 0x04
    Push(c, 0x1u);  // 0059B403 push 0x01
    c.ecx = c.esp + 0x28u;  // 0059B405 lea ecx, [esp+0x28]
    W32(c.edi, 0xEE7u);  // 0059B409 mov dword ptr [edi], 0xEE7
    CallAt(c, 0x0045CAD0, 0x0059B414);  // 0059B40F call 0x0045CAD0
    c.eax = R32(c.esp + 0x20u);  // 0059B414 mov eax, [esp+0x20]
    Push(c, 0x4u);  // 0059B418 push 0x04
    Push(c, 0x1u);  // 0059B41A push 0x01
    c.ecx = c.esp + 0x40u;  // 0059B41C lea ecx, [esp+0x40]
    W32(c.eax, 0xFFFFF56Cu);  // 0059B420 mov dword ptr [eax], 0xFFFFF56C
    CallAt(c, 0x0045CAD0, 0x0059B42B);  // 0059B426 call 0x0045CAD0
    c.ebp = R32(c.esp + 0x38u);  // 0059B42B mov ebp, [esp+0x38]
    Push(c, 0x4u);  // 0059B42F push 0x04
    Push(c, 0x1u);  // 0059B431 push 0x01
    c.ecx = c.esp + 0x50u;  // 0059B433 lea ecx, [esp+0x50]
    W32(c.ebp, 0x279u);  // 0059B437 mov dword ptr [ebp], 0x279
    CallAt(c, 0x0045CAD0, 0x0059B443);  // 0059B43E call 0x0045CAD0
    ua = R32(c.esp + 0x34u); ub = 0x1u;
    c.ebx = R32(c.esp + 0x48u);  // 0059B448 mov ebx, [esp+0x48]
    W32(c.ebx, 0xFFFFFD87u);  // 0059B44C mov dword ptr [ebx], 0xFFFFFD87
    if (ua > ub) {  // 0059B452 jbe 0x0059B459
        c.eax = c.edi + 0x4u;  // 0059B454 lea eax, [edi+0x04]
        goto loc_0059B471;  // 0059B457 jmp 0x0059B471
    }
    Push(c, 0x5u);  // 0059B459 push 0x05
    Push(c, 0x2u);  // 0059B45B push 0x02
    c.ecx = c.esp + 0x34u;  // 0059B45D lea ecx, [esp+0x34]
    CallAt(c, 0x0045CAD0, 0x0059B466);  // 0059B461 call 0x0045CAD0
    c.eax = R32(c.esp + 0x2Cu);  // 0059B466 mov eax, [esp+0x2C]
    c.edi = R32(c.esp + 0x2Cu);  // 0059B46A mov edi, [esp+0x2C]
    c.eax = c.eax + 0x4u;  // 0059B46E add eax, 0x04
loc_0059B471:
    W32(c.eax, 0xF62u);  // 0059B471 mov dword ptr [eax], 0xF62
    if (R32(c.esp + 0x28u) <= 0x1u) {  // 0059B47C jnbe 0x0059B48B
        Push(c, 0x5u);  // 0059B47E push 0x05
        Push(c, 0x2u);  // 0059B480 push 0x02
        c.ecx = c.esp + 0x28u;  // 0059B482 lea ecx, [esp+0x28]
        CallAt(c, 0x0045CAD0, 0x0059B48B);  // 0059B486 call 0x0045CAD0
    }
    c.eax = R32(c.esp + 0x20u);  // 0059B48B mov eax, [esp+0x20]
    c.eax = c.eax + 0x4u;  // 0059B48F add eax, 0x04
    W32(c.eax, 0xFFFFF272u);  // 0059B492 mov dword ptr [eax], 0xFFFFF272
    if (R32(c.esp + 0x40u) <= 0x1u) {  // 0059B49D jnbe 0x0059B4B0
        Push(c, 0x5u);  // 0059B49F push 0x05
        Push(c, 0x2u);  // 0059B4A1 push 0x02
        c.ecx = c.esp + 0x40u;  // 0059B4A3 lea ecx, [esp+0x40]
        CallAt(c, 0x0045CAD0, 0x0059B4AC);  // 0059B4A7 call 0x0045CAD0
        c.ebp = R32(c.esp + 0x38u);  // 0059B4AC mov ebp, [esp+0x38]
    }
    ua = R32(c.esp + 0x50u); ub = 0x1u;
    W32(c.ebp + 0x4u, 0x263u);  // 0059B4B5 mov dword ptr [ebp+0x04], 0x263
    if (ua <= ub) {  // 0059B4BC jnbe 0x0059B4CF
        Push(c, 0x5u);  // 0059B4BE push 0x05
        Push(c, 0x2u);  // 0059B4C0 push 0x02
        c.ecx = c.esp + 0x50u;  // 0059B4C2 lea ecx, [esp+0x50]
        CallAt(c, 0x0045CAD0, 0x0059B4CB);  // 0059B4C6 call 0x0045CAD0
        c.ebx = R32(c.esp + 0x48u);  // 0059B4CB mov ebx, [esp+0x48]
    }
    ua = R32(c.esp + 0x34u); ub = 0x2u;
    W32(c.ebx + 0x4u, 0xFFFFFD9Du);  // 0059B4D4 mov dword ptr [ebx+0x04], 0xFFFFFD9D
    if (ua <= ub) {  // 0059B4DB jnbe 0x0059B4EE
        Push(c, 0x6u);  // 0059B4DD push 0x06
        Push(c, 0x3u);  // 0059B4DF push 0x03
        c.ecx = c.esp + 0x34u;  // 0059B4E1 lea ecx, [esp+0x34]
        CallAt(c, 0x0045CAD0, 0x0059B4EA);  // 0059B4E5 call 0x0045CAD0
        c.edi = R32(c.esp + 0x2Cu);  // 0059B4EA mov edi, [esp+0x2C]
    }
    c.eax = R32(c.esp + 0x28u);  // 0059B4EE mov eax, [esp+0x28]
    c.edi = c.edi + 0x8u;  // 0059B4F2 add edi, 0x08
    ua = c.eax; ub = 0x2u;
    W32(c.edi, 0xF62u);  // 0059B4F8 mov dword ptr [edi], 0xF62
    if (ua <= ub) {  // 0059B4FE jnbe 0x0059B50D
        Push(c, 0x6u);  // 0059B500 push 0x06
        Push(c, 0x3u);  // 0059B502 push 0x03
        c.ecx = c.esp + 0x28u;  // 0059B504 lea ecx, [esp+0x28]
        CallAt(c, 0x0045CAD0, 0x0059B50D);  // 0059B508 call 0x0045CAD0
    }
    c.eax = R32(c.esp + 0x20u);  // 0059B50D mov eax, [esp+0x20]
    c.eax = c.eax + 0x8u;  // 0059B511 add eax, 0x08
    W32(c.eax, 0xFFFFF272u);  // 0059B514 mov dword ptr [eax], 0xFFFFF272
    if (R32(c.esp + 0x40u) <= 0x2u) {  // 0059B51F jnbe 0x0059B532
        Push(c, 0x6u);  // 0059B521 push 0x06
        Push(c, 0x3u);  // 0059B523 push 0x03
        c.ecx = c.esp + 0x40u;  // 0059B525 lea ecx, [esp+0x40]
        CallAt(c, 0x0045CAD0, 0x0059B52E);  // 0059B529 call 0x0045CAD0
        c.ebp = R32(c.esp + 0x38u);  // 0059B52E mov ebp, [esp+0x38]
    }
    ua = R32(c.esp + 0x50u); ub = 0x2u;
    W32(c.ebp + 0x8u, 0x263u);  // 0059B537 mov dword ptr [ebp+0x08], 0x263
    if (ua <= ub) {  // 0059B53E jnbe 0x0059B551
        Push(c, 0x6u);  // 0059B540 push 0x06
        Push(c, 0x3u);  // 0059B542 push 0x03
        c.ecx = c.esp + 0x50u;  // 0059B544 lea ecx, [esp+0x50]
        CallAt(c, 0x0045CAD0, 0x0059B54D);  // 0059B548 call 0x0045CAD0
        c.ebx = R32(c.esp + 0x48u);  // 0059B54D mov ebx, [esp+0x48]
    }
    LoadSS(c, 0, R32(0x83EBECu));  // 0059B551 movss xmm0, dword ptr [0x0083EBEC]
    W32(c.ebx + 0x8u, 0xFFFFFD9Du);  // 0059B559 mov dword ptr [ebx+0x08], 0xFFFFFD9D
    c.eax = R32(0x921E54u);  // 0059B560 mov eax, [0x00921E54]
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x98u, c.xmm[0].u[0]);  // 0059B567 movss [esp+0x98], xmm0
    if (ua != ub) {  // 0059B570 jz 0x0059B577
        c.edi = c.eax + 0x4u;  // 0059B572 lea edi, [eax+0x04]
        goto loc_0059B579;  // 0059B575 jmp 0x0059B579
    }
    c.edi = 0u;  // 0059B577 xor edi, edi
loc_0059B579:
    c.esp = c.esp - 0xCu;  // 0059B579 sub esp, 0x0C
    c.ecx = c.esp;  // 0059B57C mov ecx, esp
    c.eax = c.eax + 0xAF8u;  // 0059B57E add eax, 0xAF8
    W32(c.esp + 0x24u, c.esp);  // 0059B583 mov [esp+0x24], esp
    Push(c, c.eax);  // 0059B587 push eax
    W32(c.ecx, c.esi);  // 0059B588 mov [ecx], esi
    W32(c.ecx + 0x4u, c.esi);  // 0059B58A mov [ecx+0x04], esi
    W32(c.ecx + 0x8u, c.esi);  // 0059B58D mov [ecx+0x08], esi
    CallAt(c, 0x0045C270, 0x0059B595);  // 0059B590 call 0x0045C270
    Push(c, c.ecx);  // 0059B595 push ecx
    c.ecx = R32(c.edi);  // 0059B596 mov ecx, [edi]
    c.eax = c.esp;  // 0059B598 mov eax, esp
    c.edx = c.esp + 0x24u;  // 0059B59A lea edx, [esp+0x24]
    W32(c.esp + 0x28u, c.esp);  // 0059B59E mov [esp+0x28], esp
    Push(c, c.edx);  // 0059B5A2 push edx
    W32(c.eax, c.ecx);  // 0059B5A3 mov [eax], ecx
    CallAt(c, 0x00579240, 0x0059B5AA);  // 0059B5A5 call 0x00579240
    c.eax = R32(c.esp + 0x28u);  // 0059B5AA mov eax, [esp+0x28]
    c.ecx = R32(0x921E68u);  // 0059B5AE mov ecx, [0x00921E68]
    c.esp = c.esp + 0x14u;  // 0059B5B4 add esp, 0x14
    if (c.eax != c.ecx) goto loc_0059B6BD;  // 0059B5B9 jnz 0x0059B6BD
    Push(c, 0x83AB88u);  // 0059B5BF push 0x83AB88
    c.ecx = c.esp + 0x18u;  // 0059B5C4 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0059B5CD);  // 0059B5C8 call 0x0011EB50
    LoadSS(c, 0, R32(c.esp + 0xD4u));  // 0059B5CD movss xmm0, dword ptr [esp+0xD4]
    W32(c.esp + 0x6Cu, c.xmm[0].u[0]);  // 0059B5D6 movss [esp+0x6C], xmm0
    LoadSS(c, 0, R32(c.esp + 0xD8u));  // 0059B5DC movss xmm0, dword ptr [esp+0xD8]
    Push(c, c.esi);  // 0059B5E5 push esi
    c.ecx = c.esp + 0x70u;  // 0059B5E6 lea ecx, [esp+0x70]
    Push(c, c.ecx);  // 0059B5EA push ecx
    W32(c.esp + 0x78u, c.xmm[0].u[0]);  // 0059B5EB movss [esp+0x78], xmm0
    LoadSS(c, 0, R32(0x8075BCu));  // 0059B5F1 movss xmm0, dword ptr [0x008075BC]
    Push(c, c.eax);  // 0059B5F9 push eax
    W8(c.esp + 0xD4u, uint8_t(0x4u));  // 0059B5FA mov byte ptr [esp+0xD4], 0x04
    W32(c.esp + 0x80u, c.xmm[0].u[0]);  // 0059B602 movss [esp+0x80], xmm0
    CallAt(c, R32(0x9222F0u), 0x0059B611);  // 0059B60B call [0x009222F0]
    c.esp = c.esp + 0xCu;  // 0059B611 add esp, 0x0C
    c.ecx = c.esp + 0x14u;  // 0059B614 lea ecx, [esp+0x14]
    c.edi = c.eax;  // 0059B618 mov edi, eax
    W8(c.esp + 0xC8u, uint8_t(0x3u));  // 0059B61A mov byte ptr [esp+0xC8], 0x03
    CallAt(c, 0x0011D640, 0x0059B627);  // 0059B622 call 0x0011D640
    Push(c, 0x8075A8u);  // 0059B627 push 0x8075A8
    c.ecx = c.esp + 0x58u;  // 0059B62C lea ecx, [esp+0x58]
    CallAt(c, 0x0011EB50, 0x0059B635);  // 0059B630 call 0x0011EB50
    Push(c, c.esi);  // 0059B635 push esi
    Push(c, c.esi);  // 0059B636 push esi
    Push(c, c.esi);  // 0059B637 push esi
    c.edx = c.esp + 0x60u;  // 0059B638 lea edx, [esp+0x60]
    Push(c, c.edx);  // 0059B63C push edx
    Push(c, c.edi);  // 0059B63D push edi
    W8(c.esp + 0xDCu, uint8_t(0x5u));  // 0059B63E mov byte ptr [esp+0xDC], 0x05
    CallAt(c, R32(0x9221DCu), 0x0059B64C);  // 0059B646 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0059B64C add esp, 0x14
    c.ecx = c.esp + 0x54u;  // 0059B64F lea ecx, [esp+0x54]
    W8(c.esp + 0xC8u, uint8_t(0x3u));  // 0059B653 mov byte ptr [esp+0xC8], 0x03
    CallAt(c, 0x0011D640, 0x0059B660);  // 0059B65B call 0x0011D640
    Push(c, 0xCu);  // 0059B660 push 0x0C
    CallAt(c, R32(0x922928u), 0x0059B668);  // 0059B662 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0059B668 add esp, 0x04
    if (c.eax != c.esi) {  // 0059B66D jz 0x0059B681
        W32(c.eax, 0x7F5BA0u);  // 0059B66F mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x56BD20u);  // 0059B675 mov dword ptr [eax+0x04], 0x56BD20
        W32(c.eax + 0x8u, c.edi);  // 0059B67C mov [eax+0x08], edi
        goto loc_0059B683;  // 0059B67F jmp 0x0059B683
    }
    c.eax = 0u;  // 0059B681 xor eax, eax
loc_0059B683:
    Push(c, c.esi);  // 0059B683 push esi
    Push(c, c.eax);  // 0059B684 push eax
    Push(c, c.edi);  // 0059B685 push edi
    Push(c, c.esi);  // 0059B686 push esi
    Push(c, c.esi);  // 0059B687 push esi
    Push(c, c.esi);  // 0059B688 push esi
    CallAt(c, R32(0x92216Cu), 0x0059B68F);  // 0059B689 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0059B68F add esp, 0x18
    ua = c.ebx; ub = c.esi;
    W8(c.esp + 0xC8u, uint8_t(0x2u));  // 0059B694 mov byte ptr [esp+0xC8], 0x02
    if (ua != ub) {  // 0059B69C jz 0x0059B6A7
        Push(c, c.ebx);  // 0059B69E push ebx
        CallAt(c, 0x002F5E10, 0x0059B6A4);  // 0059B69F call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0059B6A4 add esp, 0x04
    }
    ua = c.ebp; ub = c.esi;
    W8(c.esp + 0xC8u, uint8_t(0x1u));  // 0059B6A9 mov byte ptr [esp+0xC8], 0x01
    if (ua == ub) goto loc_0059C0CF;  // 0059B6B1 jz 0x0059C0CF
    Push(c, c.ebp);  // 0059B6B7 push ebp
    goto loc_0059C0C7;  // 0059B6B8 jmp 0x0059C0C7
loc_0059B6BD:
    c.ecx = R32(0x921E54u);  // 0059B6BD mov ecx, [0x00921E54]
    c.eax = R32(c.ecx + 0xB00u);  // 0059B6C3 mov eax, [ecx+0xB00]
    c.edx = 0u;  // 0059B6C9 xor edx, edx
    c.ebp = 0u;  // 0059B6CB xor ebp, ebp
    SetLow8(c.edx, (int32_t(c.eax) > int32_t(c.esi)) ? 1u : 0u);  // 0059B6CF setnle dl
    c.eax = c.edx;  // 0059B6D2 mov eax, edx
    if (c.eax == c.esi) goto loc_0059BC46;  // 0059B6D6 jz 0x0059BC46
    c.edi = 0x1u;  // 0059B6DC mov edi, 0x01
loc_0059B6E1:
    c.eax = R32(c.ecx + 0xB00u);  // 0059B6E1 mov eax, [ecx+0xB00]
    ua = c.ebp; ub = c.eax;
    c.ebx = c.ecx + 0xAF8u;  // 0059B6E9 lea ebx, [ecx+0xAF8]
    if (ua >= ub) {  // 0059B6EF jb 0x0059B6FD
        c.eax = c.edi + 0x3u;  // 0059B6F1 lea eax, [edi+0x03]
        Push(c, c.eax);  // 0059B6F4 push eax
        Push(c, c.edi);  // 0059B6F5 push edi
        c.ecx = c.ebx;  // 0059B6F6 mov ecx, ebx
        CallAt(c, 0x00015A90, 0x0059B6FD);  // 0059B6F8 call 0x00015A90
    }
    c.eax = R32(c.ebx);  // 0059B6FD mov eax, [ebx]
    c.esi = c.ebp * 4;  // 0059B6FF lea esi, [ebp*4]
    c.eax = c.eax + c.esi;  // 0059B706 add eax, esi
    c.eax = R32(c.eax);  // 0059B708 mov eax, [eax]
    Push(c, c.eax);  // 0059B70A push eax
    CallAt(c, R32(0x922210u), 0x0059B711);  // 0059B70B call [0x00922210]
    c.esp = c.esp + 0x4u;  // 0059B711 add esp, 0x04
    if (c.eax == 0) goto loc_0059BC21;  // 0059B716 jz 0x0059BC21
    c.ebx = R32(0x921E54u);  // 0059B71C mov ebx, [0x00921E54]
    c.eax = R32(c.ebx + 0xB00u);  // 0059B722 mov eax, [ebx+0xB00]
    c.ebx = c.ebx + 0xAF8u;  // 0059B728 add ebx, 0xAF8
    if (c.ebp >= c.eax) {  // 0059B730 jb 0x0059B73E
        c.ecx = c.edi + 0x3u;  // 0059B732 lea ecx, [edi+0x03]
        Push(c, c.ecx);  // 0059B735 push ecx
        Push(c, c.edi);  // 0059B736 push edi
        c.ecx = c.ebx;  // 0059B737 mov ecx, ebx
        CallAt(c, 0x00015A90, 0x0059B73E);  // 0059B739 call 0x00015A90
    }
    c.eax = R32(c.ebx);  // 0059B73E mov eax, [ebx]
    c.ebx = R32(0x921E54u);  // 0059B740 mov ebx, [0x00921E54]
    c.edx = R32(c.eax + c.esi * 1);  // 0059B746 mov edx, [eax+esi*1]
    c.eax = c.eax + c.esi;  // 0059B749 add eax, esi
    c.eax = R32(c.ebx + 0xB00u);  // 0059B74B mov eax, [ebx+0xB00]
    c.ebx = c.ebx + 0xAF8u;  // 0059B751 add ebx, 0xAF8
    ua = c.ebp; ub = c.eax;
    W32(c.esp + 0x1Cu, c.edx);  // 0059B759 mov [esp+0x1C], edx
    if (ua >= ub) {  // 0059B75D jb 0x0059B76B
        c.eax = c.edi + 0x3u;  // 0059B75F lea eax, [edi+0x03]
        Push(c, c.eax);  // 0059B762 push eax
        Push(c, c.edi);  // 0059B763 push edi
        c.ecx = c.ebx;  // 0059B764 mov ecx, ebx
        CallAt(c, 0x00015A90, 0x0059B76B);  // 0059B766 call 0x00015A90
    }
    c.eax = R32(c.ebx);  // 0059B76B mov eax, [ebx]
    c.ecx = R32(c.eax + c.esi * 1);  // 0059B76D mov ecx, [eax+esi*1]
    c.eax = c.eax + c.esi;  // 0059B770 add eax, esi
    Push(c, c.ecx);  // 0059B772 push ecx
    c.edx = c.esp + 0xA0u;  // 0059B773 lea edx, [esp+0xA0]
    Push(c, c.edx);  // 0059B77A push edx
    CallAt(c, R32(0x922B20u), 0x0059B781);  // 0059B77B call [0x00922B20]
    c.ecx = R32(c.eax);  // 0059B781 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0059B783 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0059B786 mov eax, [eax+0x08]
    c.ebx = R32(0x921E54u);  // 0059B789 mov ebx, [0x00921E54]
    c.ebx = c.ebx + 0xAF8u;  // 0059B78F add ebx, 0xAF8
    W32(c.esp + 0x7Cu, c.eax);  // 0059B795 mov [esp+0x7C], eax
    c.eax = R32(c.ebx + 0x8u);  // 0059B799 mov eax, [ebx+0x08]
    c.esp = c.esp + 0x8u;  // 0059B79C add esp, 0x08
    ua = c.ebp; ub = c.eax;
    W32(c.esp + 0x6Cu, c.ecx);  // 0059B7A1 mov [esp+0x6C], ecx
    LoadSS(c, 0, R32(c.esp + 0x6Cu));  // 0059B7A5 movss xmm0, dword ptr [esp+0x6C]
    W32(c.esp + 0x70u, c.edx);  // 0059B7AB mov [esp+0x70], edx
    W32(c.esp + 0x68u, c.xmm[0].u[0]);  // 0059B7AF movss [esp+0x68], xmm0
    if (ua >= ub) {  // 0059B7B5 jb 0x0059B7C3
        c.ecx = c.edi + 0x3u;  // 0059B7B7 lea ecx, [edi+0x03]
        Push(c, c.ecx);  // 0059B7BA push ecx
        Push(c, c.edi);  // 0059B7BB push edi
        c.ecx = c.ebx;  // 0059B7BC mov ecx, ebx
        CallAt(c, 0x00015A90, 0x0059B7C3);  // 0059B7BE call 0x00015A90
    }
    c.eax = R32(c.ebx);  // 0059B7C3 mov eax, [ebx]
    c.edx = R32(c.eax + c.esi * 1);  // 0059B7C5 mov edx, [eax+esi*1]
    c.eax = c.eax + c.esi;  // 0059B7C8 add eax, esi
    Push(c, c.edx);  // 0059B7CA push edx
    c.eax = c.esp + 0xACu;  // 0059B7CB lea eax, [esp+0xAC]
    Push(c, c.eax);  // 0059B7D2 push eax
    CallAt(c, R32(0x922B20u), 0x0059B7D9);  // 0059B7D3 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0059B7D9 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0059B7DB mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0059B7DE mov eax, [eax+0x08]
    W32(c.esp + 0x6Cu, c.eax);  // 0059B7E1 mov [esp+0x6C], eax
    c.eax = R32(c.esp + 0x3Cu);  // 0059B7E5 mov eax, [esp+0x3C]
    c.esp = c.esp + 0x8u;  // 0059B7E9 add esp, 0x08
    ua = c.ebp; ub = c.eax;
    W32(c.esp + 0x60u, c.edx);  // 0059B7EE mov [esp+0x60], edx
    LoadSS(c, 0, R32(c.esp + 0x60u));  // 0059B7F2 movss xmm0, dword ptr [esp+0x60]
    W32(c.esp + 0x5Cu, c.ecx);  // 0059B7F8 mov [esp+0x5C], ecx
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 0059B7FC movss [esp+0x54], xmm0
    if (ua < ub) {  // 0059B802 jnb 0x0059B80D
        c.ecx = R32(c.esp + 0x2Cu);  // 0059B804 mov ecx, [esp+0x2C]
        c.eax = c.esi + c.ecx * 1;  // 0059B808 lea eax, [esi+ecx*1]
        goto loc_0059B821;  // 0059B80B jmp 0x0059B821
    }
    c.edx = c.edi + 0x3u;  // 0059B80D lea edx, [edi+0x03]
    Push(c, c.edx);  // 0059B810 push edx
    Push(c, c.edi);  // 0059B811 push edi
    c.ecx = c.esp + 0x34u;  // 0059B812 lea ecx, [esp+0x34]
    CallAt(c, 0x0045CAD0, 0x0059B81B);  // 0059B816 call 0x0045CAD0
    c.eax = R32(c.esp + 0x2Cu);  // 0059B81B mov eax, [esp+0x2C]
    c.eax = c.eax + c.esi;  // 0059B81F add eax, esi
loc_0059B821:
    c.ebx = R32(c.esp + 0x68u);  // 0059B821 mov ebx, [esp+0x68]
    W32(c.esp + 0x44u, c.eax);  // 0059B825 mov [esp+0x44], eax
    c.eax = R32(c.eax);  // 0059B829 mov eax, [eax]
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0059B82B cvtsi2ss xmm0, eax
    ua = c.ebp; ub = R32(c.esp + 0x28u);
    W32(c.esp + 0x14u, c.ebx);  // 0059B833 mov [esp+0x14], ebx
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x14u));  // 0059B837 addss xmm0, [esp+0x14]
    W32(c.esp + 0x88u, c.xmm[0].u[0]);  // 0059B83D movss [esp+0x88], xmm0
    if (ua < ub) {  // 0059B846 jnb 0x0059B851
        c.ecx = R32(c.esp + 0x20u);  // 0059B848 mov ecx, [esp+0x20]
        c.eax = c.esi + c.ecx * 1;  // 0059B84C lea eax, [esi+ecx*1]
        goto loc_0059B865;  // 0059B84F jmp 0x0059B865
    }
    c.edx = c.edi + 0x3u;  // 0059B851 lea edx, [edi+0x03]
    Push(c, c.edx);  // 0059B854 push edx
    Push(c, c.edi);  // 0059B855 push edi
    c.ecx = c.esp + 0x28u;  // 0059B856 lea ecx, [esp+0x28]
    CallAt(c, 0x0045CAD0, 0x0059B85F);  // 0059B85A call 0x0045CAD0
    c.eax = R32(c.esp + 0x20u);  // 0059B85F mov eax, [esp+0x20]
    c.eax = c.eax + c.esi;  // 0059B863 add eax, esi
loc_0059B865:
    c.eax = R32(c.eax);  // 0059B865 mov eax, [eax]
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0059B867 cvtsi2ss xmm0, eax
    ua = c.ebp; ub = R32(c.esp + 0x40u);
    W32(c.esp + 0x14u, c.ebx);  // 0059B86F mov [esp+0x14], ebx
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x14u));  // 0059B873 addss xmm0, [esp+0x14]
    W32(c.esp + 0x94u, c.xmm[0].u[0]);  // 0059B879 movss [esp+0x94], xmm0
    if (ua < ub) {  // 0059B882 jnb 0x0059B88D
        c.ecx = R32(c.esp + 0x38u);  // 0059B884 mov ecx, [esp+0x38]
        c.eax = c.esi + c.ecx * 1;  // 0059B888 lea eax, [esi+ecx*1]
        goto loc_0059B8A1;  // 0059B88B jmp 0x0059B8A1
    }
    c.edx = c.edi + 0x3u;  // 0059B88D lea edx, [edi+0x03]
    Push(c, c.edx);  // 0059B890 push edx
    Push(c, c.edi);  // 0059B891 push edi
    c.ecx = c.esp + 0x40u;  // 0059B892 lea ecx, [esp+0x40]
    CallAt(c, 0x0045CAD0, 0x0059B89B);  // 0059B896 call 0x0045CAD0
    c.eax = R32(c.esp + 0x38u);  // 0059B89B mov eax, [esp+0x38]
    c.eax = c.eax + c.esi;  // 0059B89F add eax, esi
loc_0059B8A1:
    c.eax = R32(c.eax);  // 0059B8A1 mov eax, [eax]
    c.ebx = R32(c.esp + 0x54u);  // 0059B8A3 mov ebx, [esp+0x54]
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0059B8A7 cvtsi2ss xmm0, eax
    ua = c.ebp; ub = R32(c.esp + 0x50u);
    W32(c.esp + 0x14u, c.ebx);  // 0059B8AF mov [esp+0x14], ebx
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x14u));  // 0059B8B3 addss xmm0, [esp+0x14]
    W32(c.esp + 0x90u, c.xmm[0].u[0]);  // 0059B8B9 movss [esp+0x90], xmm0
    if (ua < ub) {  // 0059B8C2 jnb 0x0059B8CD
        c.ecx = R32(c.esp + 0x48u);  // 0059B8C4 mov ecx, [esp+0x48]
        c.eax = c.esi + c.ecx * 1;  // 0059B8C8 lea eax, [esi+ecx*1]
        goto loc_0059B8E1;  // 0059B8CB jmp 0x0059B8E1
    }
    c.edx = c.edi + 0x3u;  // 0059B8CD lea edx, [edi+0x03]
    Push(c, c.edx);  // 0059B8D0 push edx
    Push(c, c.edi);  // 0059B8D1 push edi
    c.ecx = c.esp + 0x50u;  // 0059B8D2 lea ecx, [esp+0x50]
    CallAt(c, 0x0045CAD0, 0x0059B8DB);  // 0059B8D6 call 0x0045CAD0
    c.eax = R32(c.esp + 0x48u);  // 0059B8DB mov eax, [esp+0x48]
    c.eax = c.eax + c.esi;  // 0059B8DF add eax, esi
loc_0059B8E1:
    W32(c.esp + 0x14u, c.eax);  // 0059B8E1 mov [esp+0x14], eax
    c.eax = R32(c.eax);  // 0059B8E5 mov eax, [eax]
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0059B8E7 cvtsi2ss xmm0, eax
    ua = c.ebp; ub = R32(c.esp + 0x34u);
    W32(c.esp + 0x10u, c.ebx);  // 0059B8EF mov [esp+0x10], ebx
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x10u));  // 0059B8F3 addss xmm0, [esp+0x10]
    W32(c.esp + 0x78u, c.xmm[0].u[0]);  // 0059B8F9 movss [esp+0x78], xmm0
    if (ua < ub) {  // 0059B8FF jnb 0x0059B907
        c.eax = R32(c.esp + 0x44u);  // 0059B901 mov eax, [esp+0x44]
        goto loc_0059B91C;  // 0059B905 jmp 0x0059B91C
    }
    c.ecx = c.edi + 0x3u;  // 0059B907 lea ecx, [edi+0x03]
    Push(c, c.ecx);  // 0059B90A push ecx
    Push(c, c.edi);  // 0059B90B push edi
    c.ecx = c.esp + 0x34u;  // 0059B90C lea ecx, [esp+0x34]
    CallAt(c, 0x0045CAD0, 0x0059B915);  // 0059B910 call 0x0045CAD0
    c.edx = R32(c.esp + 0x2Cu);  // 0059B915 mov edx, [esp+0x2C]
    c.eax = c.esi + c.edx * 1;  // 0059B919 lea eax, [esi+edx*1]
loc_0059B91C:
    c.eax = R32(c.eax);  // 0059B91C mov eax, [eax]
    c.ecx = R32(c.esp + 0x68u);  // 0059B91E mov ecx, [esp+0x68]
    c.ebx = R32(c.esp + 0x98u);  // 0059B922 mov ebx, [esp+0x98]
    W32(c.esp + 0x10u, c.ecx);  // 0059B929 mov [esp+0x10], ecx
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0059B92D cvtsi2ss xmm0, eax
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x10u));  // 0059B931 addss xmm0, [esp+0x10]
    ua = c.ebp; ub = R32(c.esp + 0x28u);
    W32(c.esp + 0x7Cu, c.xmm[0].u[0]);  // 0059B93B movss [esp+0x7C], xmm0
    c.edx = R32(c.esp + 0x7Cu);  // 0059B941 mov edx, [esp+0x7C]
    W32(c.esp + 0x10u, c.ebx);  // 0059B945 mov [esp+0x10], ebx
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 0059B949 movss xmm0, dword ptr [esp+0x10]
    W32(c.esp + 0x44u, c.edx);  // 0059B94F mov [esp+0x44], edx
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x44u));  // 0059B953 addss xmm0, [esp+0x44]
    W32(c.esp + 0x84u, c.xmm[0].u[0]);  // 0059B959 movss [esp+0x84], xmm0
    if (ua < ub) {  // 0059B962 jnb 0x0059B96C
        c.eax = R32(c.esp + 0x20u);  // 0059B964 mov eax, [esp+0x20]
        c.eax = c.eax + c.esi;  // 0059B968 add eax, esi
        goto loc_0059B981;  // 0059B96A jmp 0x0059B981
    }
    c.ecx = c.edi + 0x3u;  // 0059B96C lea ecx, [edi+0x03]
    Push(c, c.ecx);  // 0059B96F push ecx
    Push(c, c.edi);  // 0059B970 push edi
    c.ecx = c.esp + 0x28u;  // 0059B971 lea ecx, [esp+0x28]
    CallAt(c, 0x0045CAD0, 0x0059B97A);  // 0059B975 call 0x0045CAD0
    c.edx = R32(c.esp + 0x20u);  // 0059B97A mov edx, [esp+0x20]
    c.eax = c.esi + c.edx * 1;  // 0059B97E lea eax, [esi+edx*1]
loc_0059B981:
    c.eax = R32(c.eax);  // 0059B981 mov eax, [eax]
    c.ecx = R32(c.esp + 0x68u);  // 0059B983 mov ecx, [esp+0x68]
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0059B987 cvtsi2ss xmm0, eax
    ua = c.ebp; ub = R32(c.esp + 0x40u);
    W32(c.esp + 0x10u, c.ecx);  // 0059B98F mov [esp+0x10], ecx
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x10u));  // 0059B993 addss xmm0, [esp+0x10]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EBECu);  // 0059B999 subss xmm0, [0x0083EBEC]
    W32(c.esp + 0x8Cu, c.xmm[0].u[0]);  // 0059B9A1 movss [esp+0x8C], xmm0
    if (ua < ub) {  // 0059B9AA jnb 0x0059B9B5
        c.edx = R32(c.esp + 0x38u);  // 0059B9AC mov edx, [esp+0x38]
        c.eax = c.esi + c.edx * 1;  // 0059B9B0 lea eax, [esi+edx*1]
        goto loc_0059B9CA;  // 0059B9B3 jmp 0x0059B9CA
    }
    c.eax = c.edi + 0x3u;  // 0059B9B5 lea eax, [edi+0x03]
    Push(c, c.eax);  // 0059B9B8 push eax
    Push(c, c.edi);  // 0059B9B9 push edi
    c.ecx = c.esp + 0x40u;  // 0059B9BA lea ecx, [esp+0x40]
    CallAt(c, 0x0045CAD0, 0x0059B9C3);  // 0059B9BE call 0x0045CAD0
    c.ecx = R32(c.esp + 0x38u);  // 0059B9C3 mov ecx, [esp+0x38]
    c.eax = c.esi + c.ecx * 1;  // 0059B9C7 lea eax, [esi+ecx*1]
loc_0059B9CA:
    c.eax = R32(c.eax);  // 0059B9CA mov eax, [eax]
    c.edx = R32(c.esp + 0x54u);  // 0059B9CC mov edx, [esp+0x54]
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0059B9D0 cvtsi2ss xmm0, eax
    W32(c.esp + 0x10u, c.edx);  // 0059B9D4 mov [esp+0x10], edx
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x10u));  // 0059B9D8 addss xmm0, [esp+0x10]
    W32(c.esp + 0x80u, c.xmm[0].u[0]);  // 0059B9DE movss [esp+0x80], xmm0
    c.eax = R32(c.esp + 0x80u);  // 0059B9E7 mov eax, [esp+0x80]
    W32(c.esp + 0x44u, c.eax);  // 0059B9EE mov [esp+0x44], eax
    ua = c.ebp; ub = R32(c.esp + 0x50u);
    W32(c.esp + 0x10u, c.ebx);  // 0059B9F6 mov [esp+0x10], ebx
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 0059B9FA movss xmm0, dword ptr [esp+0x10]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x44u));  // 0059BA00 addss xmm0, [esp+0x44]
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 0059BA06 movss [esp+0x58], xmm0
    if (ua < ub) {  // 0059BA0C jnb 0x0059BA18
        c.esi = R32(c.esp + 0x14u);  // 0059BA0E mov esi, [esp+0x14]
        c.ebx = R32(c.esp + 0x48u);  // 0059BA12 mov ebx, [esp+0x48]
        goto loc_0059BA2C;  // 0059BA16 jmp 0x0059BA2C
    }
    c.ecx = c.edi + 0x3u;  // 0059BA18 lea ecx, [edi+0x03]
    Push(c, c.ecx);  // 0059BA1B push ecx
    Push(c, c.edi);  // 0059BA1C push edi
    c.ecx = c.esp + 0x50u;  // 0059BA1D lea ecx, [esp+0x50]
    CallAt(c, 0x0045CAD0, 0x0059BA26);  // 0059BA21 call 0x0045CAD0
    c.ebx = R32(c.esp + 0x48u);  // 0059BA26 mov ebx, [esp+0x48]
    c.esi = c.esi + c.ebx;  // 0059BA2A add esi, ebx
loc_0059BA2C:
    c.esi = R32(c.esi);  // 0059BA2C mov esi, [esi]
    c.edx = R32(c.esp + 0x54u);  // 0059BA2E mov edx, [esp+0x54]
    c.eax = R32(c.esp + 0x1Cu);  // 0059BA32 mov eax, [esp+0x1C]
    W32(c.esp + 0x10u, c.edx);  // 0059BA36 mov [esp+0x10], edx
    c.xmm[0].f[0] = float(int32_t(c.esi));  // 0059BA3A cvtsi2ss xmm0, esi
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x10u));  // 0059BA3E addss xmm0, [esp+0x10]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EBECu);  // 0059BA44 subss xmm0, [0x0083EBEC]
    Push(c, c.eax);  // 0059BA4C push eax
    c.ecx = c.esp + 0xB8u;  // 0059BA4D lea ecx, [esp+0xB8]
    Push(c, c.ecx);  // 0059BA54 push ecx
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0059BA55 movss [esp+0x20], xmm0
    CallAt(c, R32(0x922B20u), 0x0059BA61);  // 0059BA5B call [0x00922B20]
    c.edx = R32(c.esp + 0x90u);  // 0059BA61 mov edx, [esp+0x90]
    W32(c.esp + 0x24u, c.edx);  // 0059BA68 mov [esp+0x24], edx
    c.edx = R32(c.esp + 0xDCu);  // 0059BA6C mov edx, [esp+0xDC]
    LoadSS(c, 0, R32(c.esp + 0x24u));  // 0059BA73 movss xmm0, dword ptr [esp+0x24]
    c.esp = c.esp + 0x8u;  // 0059BA79 add esp, 0x08
    W32(c.esp + 0x10u, c.edx);  // 0059BA7C mov [esp+0x10], edx
    if (c.xmm[0].f[0] > F(c.esp + 0x10u)) {  // 0059BA85 jbe 0x0059BA8E
        c.eax = 0x1u;  // 0059BA87 mov eax, 0x01
        goto loc_0059BA90;  // 0059BA8C jmp 0x0059BA90
    }
    c.eax = 0u;  // 0059BA8E xor eax, eax
loc_0059BA90:
    c.xmm[0] = X86Xmm{};  // 0059BA90 xorps xmm0, xmm0
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 0059BA93 cvtsi2ss xmm1, eax
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 0059BA9A lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0059BB42;  // 0059BA9E jnp 0x0059BB42
    c.eax = R32(c.esp + 0x94u);  // 0059BAA4 mov eax, [esp+0x94]
    W32(c.esp + 0x1Cu, c.edx);  // 0059BAAB mov [esp+0x1C], edx
    LoadSS(c, 1, R32(c.esp + 0x1Cu));  // 0059BAAF movss xmm1, dword ptr [esp+0x1C]
    W32(c.esp + 0x10u, c.eax);  // 0059BAB5 mov [esp+0x10], eax
    if (c.xmm[1].f[0] > F(c.esp + 0x10u)) {  // 0059BABE jbe 0x0059BAC7
        c.eax = 0x1u;  // 0059BAC0 mov eax, 0x01
        goto loc_0059BAC9;  // 0059BAC5 jmp 0x0059BAC9
    }
    c.eax = 0u;  // 0059BAC7 xor eax, eax
loc_0059BAC9:
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 0059BAC9 cvtsi2ss xmm1, eax
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 0059BAD0 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0059BB42;  // 0059BAD4 jnp 0x0059BB42
    c.ecx = R32(c.esp + 0x90u);  // 0059BAD6 mov ecx, [esp+0x90]
    W32(c.esp + 0x1Cu, c.ecx);  // 0059BADD mov [esp+0x1C], ecx
    c.ecx = R32(c.esp + 0xD8u);  // 0059BAE1 mov ecx, [esp+0xD8]
    LoadSS(c, 1, R32(c.esp + 0x1Cu));  // 0059BAE8 movss xmm1, dword ptr [esp+0x1C]
    W32(c.esp + 0x10u, c.ecx);  // 0059BAEE mov [esp+0x10], ecx
    if (c.xmm[1].f[0] > F(c.esp + 0x10u)) {  // 0059BAF7 jbe 0x0059BB00
        c.eax = 0x1u;  // 0059BAF9 mov eax, 0x01
        goto loc_0059BB02;  // 0059BAFE jmp 0x0059BB02
    }
    c.eax = 0u;  // 0059BB00 xor eax, eax
loc_0059BB02:
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 0059BB02 cvtsi2ss xmm1, eax
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 0059BB09 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0059BB42;  // 0059BB0D jnp 0x0059BB42
    c.eax = R32(c.esp + 0x78u);  // 0059BB0F mov eax, [esp+0x78]
    W32(c.esp + 0x1Cu, c.ecx);  // 0059BB13 mov [esp+0x1C], ecx
    LoadSS(c, 1, R32(c.esp + 0x1Cu));  // 0059BB17 movss xmm1, dword ptr [esp+0x1C]
    W32(c.esp + 0x10u, c.eax);  // 0059BB1D mov [esp+0x10], eax
    if (c.xmm[1].f[0] > F(c.esp + 0x10u)) {  // 0059BB26 jbe 0x0059BB2F
        c.eax = 0x1u;  // 0059BB28 mov eax, 0x01
        goto loc_0059BB31;  // 0059BB2D jmp 0x0059BB31
    }
    c.eax = 0u;  // 0059BB2F xor eax, eax
loc_0059BB31:
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 0059BB31 cvtsi2ss xmm1, eax
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 0059BB38 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0059BD0C;  // 0059BB3C jp 0x0059BD0C
loc_0059BB42:
    c.ecx = R32(c.esp + 0x84u);  // 0059BB42 mov ecx, [esp+0x84]
    W32(c.esp + 0x1Cu, c.ecx);  // 0059BB49 mov [esp+0x1C], ecx
    LoadSS(c, 1, R32(c.esp + 0x1Cu));  // 0059BB4D movss xmm1, dword ptr [esp+0x1C]
    W32(c.esp + 0x10u, c.edx);  // 0059BB53 mov [esp+0x10], edx
    if (c.xmm[1].f[0] > F(c.esp + 0x10u)) {  // 0059BB5C jbe 0x0059BB65
        c.eax = 0x1u;  // 0059BB5E mov eax, 0x01
        goto loc_0059BB67;  // 0059BB63 jmp 0x0059BB67
    }
    c.eax = 0u;  // 0059BB65 xor eax, eax
loc_0059BB67:
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 0059BB67 cvtsi2ss xmm1, eax
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 0059BB6E lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0059BC21;  // 0059BB72 jnp 0x0059BC21
    c.eax = R32(c.esp + 0xD4u);  // 0059BB78 mov eax, [esp+0xD4]
    c.edx = R32(c.esp + 0x8Cu);  // 0059BB7F mov edx, [esp+0x8C]
    W32(c.esp + 0x1Cu, c.eax);  // 0059BB86 mov [esp+0x1C], eax
    LoadSS(c, 1, R32(c.esp + 0x1Cu));  // 0059BB8A movss xmm1, dword ptr [esp+0x1C]
    W32(c.esp + 0x10u, c.edx);  // 0059BB90 mov [esp+0x10], edx
    if (c.xmm[1].f[0] > F(c.esp + 0x10u)) {  // 0059BB99 jbe 0x0059BBA2
        c.eax = 0x1u;  // 0059BB9B mov eax, 0x01
        goto loc_0059BBA4;  // 0059BBA0 jmp 0x0059BBA4
    }
    c.eax = 0u;  // 0059BBA2 xor eax, eax
loc_0059BBA4:
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 0059BBA4 cvtsi2ss xmm1, eax
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 0059BBAB lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0059BC21;  // 0059BBAF jnp 0x0059BC21
    c.ecx = R32(c.esp + 0x58u);  // 0059BBB1 mov ecx, [esp+0x58]
    c.edx = R32(c.esp + 0xD8u);  // 0059BBB5 mov edx, [esp+0xD8]
    W32(c.esp + 0x1Cu, c.ecx);  // 0059BBBC mov [esp+0x1C], ecx
    LoadSS(c, 1, R32(c.esp + 0x1Cu));  // 0059BBC0 movss xmm1, dword ptr [esp+0x1C]
    W32(c.esp + 0x10u, c.edx);  // 0059BBC6 mov [esp+0x10], edx
    if (c.xmm[1].f[0] > F(c.esp + 0x10u)) {  // 0059BBCF jbe 0x0059BBD8
        c.eax = 0x1u;  // 0059BBD1 mov eax, 0x01
        goto loc_0059BBDA;  // 0059BBD6 jmp 0x0059BBDA
    }
    c.eax = 0u;  // 0059BBD8 xor eax, eax
loc_0059BBDA:
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 0059BBDA cvtsi2ss xmm1, eax
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 0059BBE1 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0059BC21;  // 0059BBE5 jnp 0x0059BC21
    c.ecx = R32(c.esp + 0xD8u);  // 0059BBE7 mov ecx, [esp+0xD8]
    c.eax = R32(c.esp + 0x18u);  // 0059BBEE mov eax, [esp+0x18]
    W32(c.esp + 0x1Cu, c.ecx);  // 0059BBF2 mov [esp+0x1C], ecx
    LoadSS(c, 1, R32(c.esp + 0x1Cu));  // 0059BBF6 movss xmm1, dword ptr [esp+0x1C]
    W32(c.esp + 0x10u, c.eax);  // 0059BBFC mov [esp+0x10], eax
    if (c.xmm[1].f[0] > F(c.esp + 0x10u)) {  // 0059BC05 jbe 0x0059BC0E
        c.eax = 0x1u;  // 0059BC07 mov eax, 0x01
        goto loc_0059BC10;  // 0059BC0C jmp 0x0059BC10
    }
    c.eax = 0u;  // 0059BC0E xor eax, eax
loc_0059BC10:
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 0059BC10 cvtsi2ss xmm1, eax
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 0059BC17 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0059BEC6;  // 0059BC1B jp 0x0059BEC6
loc_0059BC21:
    c.ecx = R32(0x921E54u);  // 0059BC21 mov ecx, [0x00921E54]
    c.eax = R32(c.ecx + 0xB00u);  // 0059BC27 mov eax, [ecx+0xB00]
    c.ebp = c.ebp + 1u;  // 0059BC2D inc ebp
    c.edx = 0u;  // 0059BC2E xor edx, edx
    c.edi = c.edi + 1u;  // 0059BC30 inc edi
    SetLow8(c.edx, (int32_t(c.ebp) < int32_t(c.eax)) ? 1u : 0u);  // 0059BC33 setl dl
    c.esi = 0u;  // 0059BC36 xor esi, esi
    c.eax = c.edx;  // 0059BC38 mov eax, edx
    if (c.eax != c.esi) goto loc_0059B6E1;  // 0059BC3C jnz 0x0059B6E1
    c.ebx = R32(c.esp + 0x48u);  // 0059BC42 mov ebx, [esp+0x48]
loc_0059BC46:
    Push(c, 0x83AB88u);  // 0059BC46 push 0x83AB88
    c.ecx = c.esp + 0x1Cu;  // 0059BC4B lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0059BC54);  // 0059BC4F call 0x0011EB50
    LoadSS(c, 0, R32(c.esp + 0xD4u));  // 0059BC54 movss xmm0, dword ptr [esp+0xD4]
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 0059BC5D movss [esp+0x5C], xmm0
    LoadSS(c, 0, R32(c.esp + 0xD8u));  // 0059BC63 movss xmm0, dword ptr [esp+0xD8]
    Push(c, c.esi);  // 0059BC6C push esi
    c.ecx = c.esp + 0x60u;  // 0059BC6D lea ecx, [esp+0x60]
    Push(c, c.ecx);  // 0059BC71 push ecx
    W32(c.esp + 0x68u, c.xmm[0].u[0]);  // 0059BC72 movss [esp+0x68], xmm0
    LoadSS(c, 0, R32(0x8075BCu));  // 0059BC78 movss xmm0, dword ptr [0x008075BC]
    Push(c, c.eax);  // 0059BC80 push eax
    W8(c.esp + 0xD4u, uint8_t(0xAu));  // 0059BC81 mov byte ptr [esp+0xD4], 0x0A
    W32(c.esp + 0x70u, c.xmm[0].u[0]);  // 0059BC89 movss [esp+0x70], xmm0
    CallAt(c, R32(0x9222F0u), 0x0059BC95);  // 0059BC8F call [0x009222F0]
    c.esp = c.esp + 0xCu;  // 0059BC95 add esp, 0x0C
    c.ecx = c.esp + 0x18u;  // 0059BC98 lea ecx, [esp+0x18]
    c.edi = c.eax;  // 0059BC9C mov edi, eax
    W8(c.esp + 0xC8u, uint8_t(0x3u));  // 0059BC9E mov byte ptr [esp+0xC8], 0x03
    CallAt(c, 0x0011D640, 0x0059BCAB);  // 0059BCA6 call 0x0011D640
    Push(c, 0x8075A8u);  // 0059BCAB push 0x8075A8
    c.ecx = c.esp + 0x18u;  // 0059BCB0 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0059BCB9);  // 0059BCB4 call 0x0011EB50
    Push(c, c.esi);  // 0059BCB9 push esi
    Push(c, c.esi);  // 0059BCBA push esi
    Push(c, c.esi);  // 0059BCBB push esi
    c.edx = c.esp + 0x20u;  // 0059BCBC lea edx, [esp+0x20]
    Push(c, c.edx);  // 0059BCC0 push edx
    Push(c, c.edi);  // 0059BCC1 push edi
    W8(c.esp + 0xDCu, uint8_t(0xBu));  // 0059BCC2 mov byte ptr [esp+0xDC], 0x0B
    CallAt(c, R32(0x9221DCu), 0x0059BCD0);  // 0059BCCA call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0059BCD0 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 0059BCD3 lea ecx, [esp+0x14]
    W8(c.esp + 0xC8u, uint8_t(0x3u));  // 0059BCD7 mov byte ptr [esp+0xC8], 0x03
    CallAt(c, 0x0011D640, 0x0059BCE4);  // 0059BCDF call 0x0011D640
    Push(c, 0xCu);  // 0059BCE4 push 0x0C
    CallAt(c, R32(0x922928u), 0x0059BCEC);  // 0059BCE6 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0059BCEC add esp, 0x04
    if (c.eax == c.esi) goto loc_0059C090;  // 0059BCF1 jz 0x0059C090
    W32(c.eax, 0x7F5BA0u);  // 0059BCF7 mov dword ptr [eax], 0x7F5BA0
    W32(c.eax + 0x4u, 0x56BD20u);  // 0059BCFD mov dword ptr [eax+0x04], 0x56BD20
    W32(c.eax + 0x8u, c.edi);  // 0059BD04 mov [eax+0x08], edi
    goto loc_0059C092;  // 0059BD07 jmp 0x0059C092
loc_0059BD0C:
    Push(c, 0x83AB88u);  // 0059BD0C push 0x83AB88
    c.ecx = c.esp + 0x1Cu;  // 0059BD11 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0059BD1A);  // 0059BD15 call 0x0011EB50
    LoadSS(c, 0, R32(c.esp + 0xD4u));  // 0059BD1A movss xmm0, dword ptr [esp+0xD4]
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 0059BD23 movss [esp+0x5C], xmm0
    LoadSS(c, 0, R32(c.esp + 0xD8u));  // 0059BD29 movss xmm0, dword ptr [esp+0xD8]
    Push(c, 0x0u);  // 0059BD32 push 0x00
    c.ecx = c.esp + 0x60u;  // 0059BD34 lea ecx, [esp+0x60]
    Push(c, c.ecx);  // 0059BD38 push ecx
    W32(c.esp + 0x68u, c.xmm[0].u[0]);  // 0059BD39 movss [esp+0x68], xmm0
    LoadSS(c, 0, R32(0x8075A4u));  // 0059BD3F movss xmm0, dword ptr [0x008075A4]
    Push(c, c.eax);  // 0059BD47 push eax
    W8(c.esp + 0xD4u, uint8_t(0x6u));  // 0059BD48 mov byte ptr [esp+0xD4], 0x06
    W32(c.esp + 0x70u, c.xmm[0].u[0]);  // 0059BD50 movss [esp+0x70], xmm0
    CallAt(c, R32(0x9222F0u), 0x0059BD5C);  // 0059BD56 call [0x009222F0]
    c.esi = c.eax;  // 0059BD5C mov esi, eax
    c.esp = c.esp + 0xCu;  // 0059BD5E add esp, 0x0C
    c.ecx = c.esp + 0x18u;  // 0059BD61 lea ecx, [esp+0x18]
    W32(c.esp + 0x58u, c.esi);  // 0059BD65 mov [esp+0x58], esi
    W8(c.esp + 0xC8u, uint8_t(0x3u));  // 0059BD69 mov byte ptr [esp+0xC8], 0x03
    CallAt(c, 0x0011D640, 0x0059BD76);  // 0059BD71 call 0x0011D640
    Push(c, 0x807590u);  // 0059BD76 push 0x807590
    c.ecx = c.esp + 0x18u;  // 0059BD7B lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0059BD84);  // 0059BD7F call 0x0011EB50
    c.edx = c.esp + 0x14u;  // 0059BD84 lea edx, [esp+0x14]
    Push(c, c.edx);  // 0059BD88 push edx
    c.eax = c.esp + 0x5Cu;  // 0059BD89 lea eax, [esp+0x5C]
    Push(c, c.eax);  // 0059BD8D push eax
    W8(c.esp + 0xD0u, uint8_t(0x7u));  // 0059BD8E mov byte ptr [esp+0xD0], 0x07
    CallAt(c, 0x0011A3C0, 0x0059BD9B);  // 0059BD96 call 0x0011A3C0
    c.esp = c.esp + 0x8u;  // 0059BD9B add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 0059BD9E lea ecx, [esp+0x14]
    W8(c.esp + 0xC8u, uint8_t(0x3u));  // 0059BDA2 mov byte ptr [esp+0xC8], 0x03
    CallAt(c, 0x0011D640, 0x0059BDAF);  // 0059BDAA call 0x0011D640
    Push(c, c.ecx);  // 0059BDAF push ecx
    c.eax = c.esp;  // 0059BDB0 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0059BDB2 mov [esp+0x1C], esp
    Push(c, 0x56BD20u);  // 0059BDB6 push 0x56BD20
    Push(c, 0x0u);  // 0059BDBB push 0x00
    Push(c, 0x0u);  // 0059BDBD push 0x00
    Push(c, 0x0u);  // 0059BDBF push 0x00
    Push(c, 0x0u);  // 0059BDC1 push 0x00
    W32(c.eax, c.esi);  // 0059BDC3 mov [eax], esi
    CallAt(c, 0x0011A910, 0x0059BDCA);  // 0059BDC5 call 0x0011A910
    c.ecx = R32(0x921E54u);  // 0059BDCA mov ecx, [0x00921E54]
    c.esp = c.esp + 0x18u;  // 0059BDD0 add esp, 0x18
    Push(c, c.ebp);  // 0059BDD3 push ebp
    c.ecx = c.ecx + 0xAF8u;  // 0059BDD4 add ecx, 0xAF8
    CallAt(c, 0x0045CB70, 0x0059BDDF);  // 0059BDDA call 0x0045CB70
    c.edx = R32(c.eax);  // 0059BDDF mov edx, [eax]
    Push(c, c.ecx);  // 0059BDE1 push ecx
    c.ecx = c.esp;  // 0059BDE2 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0059BDE4 mov [esp+0x1C], esp
    Push(c, 0x59A930u);  // 0059BDE8 push 0x59A930
    Push(c, 0x0u);  // 0059BDED push 0x00
    Push(c, 0x0u);  // 0059BDEF push 0x00
    Push(c, 0x0u);  // 0059BDF1 push 0x00
    Push(c, 0x0u);  // 0059BDF3 push 0x00
    W32(c.ecx, c.edx);  // 0059BDF5 mov [ecx], edx
    CallAt(c, 0x0011A910, 0x0059BDFC);  // 0059BDF7 call 0x0011A910
    Push(c, 0x40000000u);  // 0059BDFC push 0x40000000
    CallAt(c, 0x0011E4F0, 0x0059BE06);  // 0059BE01 call 0x0011E4F0
    c.ecx = R32(0x921E54u);  // 0059BE06 mov ecx, [0x00921E54]
    c.esp = c.esp + 0x1Cu;  // 0059BE0C add esp, 0x1C
    Push(c, c.ebp);  // 0059BE0F push ebp
    c.ecx = c.ecx + 0xAF8u;  // 0059BE10 add ecx, 0xAF8
    CallAt(c, 0x0045CB70, 0x0059BE1B);  // 0059BE16 call 0x0045CB70
    c.eax = R32(c.eax);  // 0059BE1B mov eax, [eax]
    Push(c, c.eax);  // 0059BE1D push eax
    CallAt(c, R32(0x922210u), 0x0059BE24);  // 0059BE1E call [0x00922210]
    c.esp = c.esp + 0x4u;  // 0059BE24 add esp, 0x04
    if (c.eax == 0) {  // 0059BE29 jnz 0x0059BE41
        ua = c.ebx;
        W8(c.esp + 0xC8u, uint8_t(0x2u));  // 0059BE2D mov byte ptr [esp+0xC8], 0x02
        if (ua == 0) goto loc_0059C056;  // 0059BE35 jz 0x0059C056
        Push(c, c.ebx);  // 0059BE3B push ebx
        goto loc_0059C04E;  // 0059BE3C jmp 0x0059C04E
    }
    c.ecx = R32(0x921E54u);  // 0059BE41 mov ecx, [0x00921E54]
    Push(c, c.ebp);  // 0059BE47 push ebp
    c.ecx = c.ecx + 0xAF8u;  // 0059BE48 add ecx, 0xAF8
    CallAt(c, 0x0045CB70, 0x0059BE53);  // 0059BE4E call 0x0045CB70
    c.ecx = c.eax;  // 0059BE53 mov ecx, eax
    CallAt(c, 0x0011C170, 0x0059BE5A);  // 0059BE55 call 0x0011C170
    c.ecx = c.eax;  // 0059BE5A mov ecx, eax
    c.ecx = c.ecx + 0x14u;  // 0059BE5C add ecx, 0x14
    CallAt(c, 0x0011C130, 0x0059BE64);  // 0059BE5F call 0x0011C130
    if (uint32_t(R8(c.eax)) != 0x0u) {  // 0059BE67 jz 0x0059BE7F
        ua = c.ebx;
        W8(c.esp + 0xC8u, uint8_t(0x2u));  // 0059BE6B mov byte ptr [esp+0xC8], 0x02
        if (ua == 0) goto loc_0059C056;  // 0059BE73 jz 0x0059C056
        Push(c, c.ebx);  // 0059BE79 push ebx
        goto loc_0059C04E;  // 0059BE7A jmp 0x0059C04E
    }
    c.ecx = R32(0x921E54u);  // 0059BE7F mov ecx, [0x00921E54]
    if (c.ecx != 0) {  // 0059BE87 jz 0x0059BE8E
        c.ecx = c.ecx + 0x4u;  // 0059BE89 add ecx, 0x04
        goto loc_0059BE90;  // 0059BE8C jmp 0x0059BE90
    }
    c.ecx = 0u;  // 0059BE8E xor ecx, ecx
loc_0059BE90:
    Push(c, c.ecx);  // 0059BE90 push ecx
    c.ecx = R32(c.ecx);  // 0059BE91 mov ecx, [ecx]
    c.eax = c.esp;  // 0059BE93 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0059BE95 mov [esp+0x1C], esp
    Push(c, 0x599290u);  // 0059BE99 push 0x599290
    Push(c, 0x0u);  // 0059BE9E push 0x00
    Push(c, 0x0u);  // 0059BEA0 push 0x00
    Push(c, 0x0u);  // 0059BEA2 push 0x00
    Push(c, 0x0u);  // 0059BEA4 push 0x00
    W32(c.eax, c.ecx);  // 0059BEA6 mov [eax], ecx
    CallAt(c, 0x0011A910, 0x0059BEAD);  // 0059BEA8 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 0059BEAD add esp, 0x18
    ua = c.ebx;
    W8(c.esp + 0xC8u, uint8_t(0x2u));  // 0059BEB2 mov byte ptr [esp+0xC8], 0x02
    if (ua == 0) goto loc_0059C056;  // 0059BEBA jz 0x0059C056
    Push(c, c.ebx);  // 0059BEC0 push ebx
    goto loc_0059C04E;  // 0059BEC1 jmp 0x0059C04E
loc_0059BEC6:
    Push(c, 0x83AB88u);  // 0059BEC6 push 0x83AB88
    c.ecx = c.esp + 0x1Cu;  // 0059BECB lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0059BED4);  // 0059BECF call 0x0011EB50
    LoadSS(c, 0, R32(c.esp + 0xD4u));  // 0059BED4 movss xmm0, dword ptr [esp+0xD4]
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 0059BEDD movss [esp+0x5C], xmm0
    LoadSS(c, 0, R32(c.esp + 0xD8u));  // 0059BEE3 movss xmm0, dword ptr [esp+0xD8]
    Push(c, 0x0u);  // 0059BEEC push 0x00
    c.edx = c.esp + 0x60u;  // 0059BEEE lea edx, [esp+0x60]
    Push(c, c.edx);  // 0059BEF2 push edx
    W32(c.esp + 0x68u, c.xmm[0].u[0]);  // 0059BEF3 movss [esp+0x68], xmm0
    LoadSS(c, 0, R32(0x8075A4u));  // 0059BEF9 movss xmm0, dword ptr [0x008075A4]
    Push(c, c.eax);  // 0059BF01 push eax
    W8(c.esp + 0xD4u, uint8_t(0x8u));  // 0059BF02 mov byte ptr [esp+0xD4], 0x08
    W32(c.esp + 0x70u, c.xmm[0].u[0]);  // 0059BF0A movss [esp+0x70], xmm0
    CallAt(c, R32(0x9222F0u), 0x0059BF16);  // 0059BF10 call [0x009222F0]
    c.esi = c.eax;  // 0059BF16 mov esi, eax
    c.esp = c.esp + 0xCu;  // 0059BF18 add esp, 0x0C
    c.ecx = c.esp + 0x18u;  // 0059BF1B lea ecx, [esp+0x18]
    W32(c.esp + 0x58u, c.esi);  // 0059BF1F mov [esp+0x58], esi
    W8(c.esp + 0xC8u, uint8_t(0x3u));  // 0059BF23 mov byte ptr [esp+0xC8], 0x03
    CallAt(c, 0x0011D640, 0x0059BF30);  // 0059BF2B call 0x0011D640
    Push(c, 0x80757Cu);  // 0059BF30 push 0x80757C
    c.ecx = c.esp + 0x18u;  // 0059BF35 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0059BF3E);  // 0059BF39 call 0x0011EB50
    c.eax = c.esp + 0x14u;  // 0059BF3E lea eax, [esp+0x14]
    Push(c, c.eax);  // 0059BF42 push eax
    c.ecx = c.esp + 0x5Cu;  // 0059BF43 lea ecx, [esp+0x5C]
    Push(c, c.ecx);  // 0059BF47 push ecx
    W8(c.esp + 0xD0u, uint8_t(0x9u));  // 0059BF48 mov byte ptr [esp+0xD0], 0x09
    CallAt(c, 0x0011A3C0, 0x0059BF55);  // 0059BF50 call 0x0011A3C0
    c.esp = c.esp + 0x8u;  // 0059BF55 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 0059BF58 lea ecx, [esp+0x14]
    W8(c.esp + 0xC8u, uint8_t(0x3u));  // 0059BF5C mov byte ptr [esp+0xC8], 0x03
    CallAt(c, 0x0011D640, 0x0059BF69);  // 0059BF64 call 0x0011D640
    Push(c, c.ecx);  // 0059BF69 push ecx
    c.eax = c.esp;  // 0059BF6A mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0059BF6C mov [esp+0x1C], esp
    Push(c, 0x56BD20u);  // 0059BF70 push 0x56BD20
    Push(c, 0x0u);  // 0059BF75 push 0x00
    Push(c, 0x0u);  // 0059BF77 push 0x00
    Push(c, 0x0u);  // 0059BF79 push 0x00
    Push(c, 0x0u);  // 0059BF7B push 0x00
    W32(c.eax, c.esi);  // 0059BF7D mov [eax], esi
    CallAt(c, 0x0011A910, 0x0059BF84);  // 0059BF7F call 0x0011A910
    c.ecx = R32(0x921E54u);  // 0059BF84 mov ecx, [0x00921E54]
    c.esp = c.esp + 0x18u;  // 0059BF8A add esp, 0x18
    Push(c, c.ebp);  // 0059BF8D push ebp
    c.ecx = c.ecx + 0xAF8u;  // 0059BF8E add ecx, 0xAF8
    CallAt(c, 0x0045CB70, 0x0059BF99);  // 0059BF94 call 0x0045CB70
    c.ecx = c.eax;  // 0059BF99 mov ecx, eax
    CallAt(c, 0x0011C170, 0x0059BFA0);  // 0059BF9B call 0x0011C170
    c.ecx = c.eax;  // 0059BFA0 mov ecx, eax
    c.ecx = c.ecx + 0x14u;  // 0059BFA2 add ecx, 0x14
    CallAt(c, 0x0011C100, 0x0059BFAA);  // 0059BFA5 call 0x0011C100
    ua = R32(c.eax); ub = 0x0u;
    c.ecx = R32(0x921E54u);  // 0059BFAD mov ecx, [0x00921E54]
    if (ua == ub) {  // 0059BFB3 jnz 0x0059BFE1
        c.edx = c.esp + 0x18u;  // 0059BFB5 lea edx, [esp+0x18]
        Push(c, c.edx);  // 0059BFB9 push edx
        Push(c, c.ebp);  // 0059BFBA push ebp
        c.ecx = c.ecx + 0xAF8u;  // 0059BFBB add ecx, 0xAF8
        W32(c.esp + 0x20u, 0x1u);  // 0059BFC1 mov dword ptr [esp+0x20], 0x01
        CallAt(c, 0x0045CB70, 0x0059BFCE);  // 0059BFC9 call 0x0045CB70
        c.ecx = c.eax;  // 0059BFCE mov ecx, eax
        CallAt(c, 0x0011C170, 0x0059BFD5);  // 0059BFD0 call 0x0011C170
        c.ecx = c.eax;  // 0059BFD5 mov ecx, eax
        c.ecx = c.ecx + 0x14u;  // 0059BFD7 add ecx, 0x14
        CallAt(c, 0x0011C0E0, 0x0059BFDF);  // 0059BFDA call 0x0011C0E0
        goto loc_0059C03D;  // 0059BFDF jmp 0x0059C03D
    }
    c.eax = c.esp + 0x18u;  // 0059BFE1 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0059BFE5 push eax
    Push(c, c.ebp);  // 0059BFE6 push ebp
    c.ecx = c.ecx + 0xAF8u;  // 0059BFE7 add ecx, 0xAF8
    W32(c.esp + 0x20u, 0x2u);  // 0059BFED mov dword ptr [esp+0x20], 0x02
    CallAt(c, 0x0045CB70, 0x0059BFFA);  // 0059BFF5 call 0x0045CB70
    c.ecx = c.eax;  // 0059BFFA mov ecx, eax
    CallAt(c, 0x0011C170, 0x0059C001);  // 0059BFFC call 0x0011C170
    c.ecx = c.eax;  // 0059C001 mov ecx, eax
    c.ecx = c.ecx + 0x14u;  // 0059C003 add ecx, 0x14
    CallAt(c, 0x0011C0E0, 0x0059C00B);  // 0059C006 call 0x0011C0E0
    c.ecx = R32(0x921E54u);  // 0059C00B mov ecx, [0x00921E54]
    Push(c, c.ebp);  // 0059C011 push ebp
    c.ecx = c.ecx + 0xAF8u;  // 0059C012 add ecx, 0xAF8
    CallAt(c, 0x0045CB70, 0x0059C01D);  // 0059C018 call 0x0045CB70
    c.edx = R32(c.eax);  // 0059C01D mov edx, [eax]
    Push(c, c.ecx);  // 0059C01F push ecx
    c.ecx = c.esp;  // 0059C020 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0059C022 mov [esp+0x1C], esp
    Push(c, 0x59A930u);  // 0059C026 push 0x59A930
    Push(c, 0x0u);  // 0059C02B push 0x00
    Push(c, 0x0u);  // 0059C02D push 0x00
    Push(c, 0x0u);  // 0059C02F push 0x00
    Push(c, 0x0u);  // 0059C031 push 0x00
    W32(c.ecx, c.edx);  // 0059C033 mov [ecx], edx
    CallAt(c, 0x0011A910, 0x0059C03A);  // 0059C035 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 0059C03A add esp, 0x18
loc_0059C03D:
    c.eax = R32(c.esp + 0x48u);  // 0059C03D mov eax, [esp+0x48]
    ua = c.eax;
    W8(c.esp + 0xC8u, uint8_t(0x2u));  // 0059C043 mov byte ptr [esp+0xC8], 0x02
    if (ua == 0) goto loc_0059C056;  // 0059C04B jz 0x0059C056
    Push(c, c.eax);  // 0059C04D push eax
loc_0059C04E:
    CallAt(c, 0x002F5E10, 0x0059C053);  // 0059C04E call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 0059C053 add esp, 0x04
loc_0059C056:
    c.eax = R32(c.esp + 0x38u);  // 0059C056 mov eax, [esp+0x38]
    ua = c.eax;
    W8(c.esp + 0xC8u, uint8_t(0x1u));  // 0059C05C mov byte ptr [esp+0xC8], 0x01
    if (ua != 0) {  // 0059C064 jz 0x0059C06F
        Push(c, c.eax);  // 0059C066 push eax
        CallAt(c, 0x002F5E10, 0x0059C06C);  // 0059C067 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0059C06C add esp, 0x04
    }
    c.eax = R32(c.esp + 0x20u);  // 0059C06F mov eax, [esp+0x20]
    ua = c.eax;
    W8(c.esp + 0xC8u, uint8_t(0x0u));  // 0059C075 mov byte ptr [esp+0xC8], 0x00
    if (ua != 0) {  // 0059C07D jz 0x0059C088
        Push(c, c.eax);  // 0059C07F push eax
        CallAt(c, 0x002F5E10, 0x0059C085);  // 0059C080 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0059C085 add esp, 0x04
    }
    c.eax = R32(c.esp + 0x2Cu);  // 0059C088 mov eax, [esp+0x2C]
    ua = c.eax; ub = 0u;  // 0059C08C test eax, eax
    goto loc_0059C0EE;  // 0059C08E jmp 0x0059C0EE
loc_0059C090:
    c.eax = 0u;  // 0059C090 xor eax, eax
loc_0059C092:
    Push(c, c.esi);  // 0059C092 push esi
    Push(c, c.eax);  // 0059C093 push eax
    Push(c, c.edi);  // 0059C094 push edi
    Push(c, c.esi);  // 0059C095 push esi
    Push(c, c.esi);  // 0059C096 push esi
    Push(c, c.esi);  // 0059C097 push esi
    CallAt(c, R32(0x92216Cu), 0x0059C09E);  // 0059C098 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0059C09E add esp, 0x18
    ua = c.ebx; ub = c.esi;
    W8(c.esp + 0xC8u, uint8_t(0x2u));  // 0059C0A3 mov byte ptr [esp+0xC8], 0x02
    if (ua != ub) {  // 0059C0AB jz 0x0059C0B6
        Push(c, c.ebx);  // 0059C0AD push ebx
        CallAt(c, 0x002F5E10, 0x0059C0B3);  // 0059C0AE call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0059C0B3 add esp, 0x04
    }
    c.eax = R32(c.esp + 0x38u);  // 0059C0B6 mov eax, [esp+0x38]
    ua = c.eax; ub = c.esi;
    W8(c.esp + 0xC8u, uint8_t(0x1u));  // 0059C0BC mov byte ptr [esp+0xC8], 0x01
    if (ua == ub) goto loc_0059C0CF;  // 0059C0C4 jz 0x0059C0CF
    Push(c, c.eax);  // 0059C0C6 push eax
loc_0059C0C7:
    CallAt(c, 0x002F5E10, 0x0059C0CC);  // 0059C0C7 call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 0059C0CC add esp, 0x04
loc_0059C0CF:
    c.eax = R32(c.esp + 0x20u);  // 0059C0CF mov eax, [esp+0x20]
    ua = c.eax; ub = c.esi;
    W8(c.esp + 0xC8u, uint8_t(0x0u));  // 0059C0D5 mov byte ptr [esp+0xC8], 0x00
    if (ua != ub) {  // 0059C0DD jz 0x0059C0E8
        Push(c, c.eax);  // 0059C0DF push eax
        CallAt(c, 0x002F5E10, 0x0059C0E5);  // 0059C0E0 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0059C0E5 add esp, 0x04
    }
    c.eax = R32(c.esp + 0x2Cu);  // 0059C0E8 mov eax, [esp+0x2C]
    ua = c.eax; ub = c.esi;  // 0059C0EC cmp eax, esi
loc_0059C0EE:
    W32(c.esp + 0xC8u, 0xFFFFFFFFu);  // 0059C0EE mov dword ptr [esp+0xC8], 0xFFFFFFFF
    if (ua == ub) goto loc_0059C104;  // 0059C0F9 jz 0x0059C104 (the flags of the cmp or test before each way in)
    Push(c, c.eax);  // 0059C0FB push eax
    CallAt(c, 0x002F5E10, 0x0059C101);  // 0059C0FC call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 0059C101 add esp, 0x04
loc_0059C104:
    c.ecx = R32(c.esp + 0xC0u);  // 0059C104 mov ecx, [esp+0xC0]
    c.edi = Pop(c);  // 0059C10B pop edi
    c.esi = Pop(c);  // 0059C10C pop esi
    c.ebp = Pop(c);  // 0059C10D pop ebp
    W32(c.fs_base, c.ecx);  // 0059C10E mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0059C115 pop ebx
    c.esp = c.esp + 0xBCu;  // 0059C116 add esp, 0xBC
    return Ret(c);  // 0059C11C ret
}

// BroLvl_liberator_SetupBomberParts_RunOn_5A92A0 (005A92A0): a piece of BroLvl_liberator_SetupBomberParts (+0x6930); the texts IGNORING SELF DAMAGE!, ally, IGNORING FRIENDLY DAMAGE, script_origin, smk_trail_fighter_pushed_a_lc, fire_trail_fighter_pushed_a_lc; calls ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set, ScrHandle_GetString2B50, BroLvl_prologue_Scr_WaitTillOutput2_PROLOGUE_WaitTill_45CF40, ScrCall_SendGameMessageBoldCStr_KASSPASS, ScrHandle_GetString2C18, ScriptString_Equals, ScriptString_Release, ScrCall_SendGameMessageBoldCStr_LIBEATOR, ScrField_hefb05f93_LIBEATOR_56B1B0, ScrField_C51BB6D1_LIBEATOR, DynArray_Resize4_PROLOGUE, ScrField_890B89DE_LIBEATOR, DynArray_ReserveString_PROLOGUE, ScriptString_FromText, ScriptKeyTable_GetArray, DynArray_Resize, ScrVec_Call22B20, Scr_StartThread_ent_i_f_LIBEATOR, ScrField_003768B8_LIBEATOR, Scr_StartThread_ent_ent_ent_PROLOGUE, ScrField_7827B39E_LIBEATOR, ScrField_A6289AC2_LIBEATOR, Scr_StartThread_ent_f_b_KASSRINE_5656F0, Scr_AddThreadImport; the script interface's 0x922188, 0x92255C, 0x922928, 0x92216C, 0x9221A4, 0x922548, 0x9222F0, 0x9224FC, 0x9221DC; an SEH frame
void BroLvl_liberator_SetupBomberParts_RunOn_5A92A0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 005A92A0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 005A92A6 push 0xFFFFFFFF
    Push(c, 0x34DA4Fu);  // 005A92A8 push 0x34DA4F
    Push(c, c.eax);  // 005A92AD push eax
    W32(c.fs_base, c.esp);  // 005A92AE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x20u;  // 005A92B5 sub esp, 0x20
    Push(c, c.ebx);  // 005A92B8 push ebx
    Push(c, c.ebp);  // 005A92B9 push ebp
    Push(c, c.esi);  // 005A92BA push esi
    c.esi = R32(c.esp + 0x3Cu);  // 005A92BB mov esi, [esp+0x3C]
    Push(c, c.edi);  // 005A92BF push edi
    Push(c, c.esi);  // 005A92C0 push esi
    CallAt(c, 0x0011DB20, 0x005A92C6);  // 005A92C1 call 0x0011DB20
    c.edi = c.eax;  // 005A92C6 mov edi, eax
    c.ebp = 0u;  // 005A92C8 xor ebp, ebp
    c.esp = c.esp + 0x4u;  // 005A92CA add esp, 0x04
    if (c.edi == c.ebp) {  // 005A92CF jnz 0x005A92D6
        c.edi = 0x922E94u;  // 005A92D1 mov edi, 0x922E94
    }
    Push(c, 0x7827B39Eu);  // 005A92D6 push 0x7827B39E
    c.ecx = c.edi;  // 005A92DB mov ecx, edi
    CallAt(c, 0x0011DB70, 0x005A92E2);  // 005A92DD call 0x0011DB70
    if (c.eax == c.ebp) {  // 005A92E4 jnz 0x005A9300
        SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 005A92E6 mov al, byte ptr [0x00922ED0]
        W8(c.esp + 0x1Cu, uint8_t((c.eax & 0xFF)));  // 005A92EB mov byte ptr [esp+0x1C], al
        c.ecx = R32(c.esp + 0x1Cu);  // 005A92EF mov ecx, [esp+0x1C]
        Push(c, c.ecx);  // 005A92F3 push ecx
        Push(c, 0x7827B39Eu);  // 005A92F4 push 0x7827B39E
        c.ecx = c.edi;  // 005A92F9 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x005A9300);  // 005A92FB call 0x0011EA10
    }
    Push(c, c.esi);  // 005A9300 push esi
    CallAt(c, 0x0011DB20, 0x005A9306);  // 005A9301 call 0x0011DB20
    c.edi = c.eax;  // 005A9306 mov edi, eax
    c.esp = c.esp + 0x4u;  // 005A9308 add esp, 0x04
    if (c.edi == c.ebp) {  // 005A930D jnz 0x005A9314
        c.edi = 0x922E94u;  // 005A930F mov edi, 0x922E94
    }
    Push(c, 0xA6289AC2u);  // 005A9314 push 0xA6289AC2
    c.ecx = c.edi;  // 005A9319 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x005A9320);  // 005A931B call 0x0011DB70
    if (c.eax == c.ebp) {  // 005A9322 jnz 0x005A9331
        Push(c, c.ebp);  // 005A9324 push ebp
        Push(c, 0xA6289AC2u);  // 005A9325 push 0xA6289AC2
        c.ecx = c.edi;  // 005A932A mov ecx, edi
        CallAt(c, 0x0011EA10, 0x005A9331);  // 005A932C call 0x0011EA10
    }
    c.ebx = R32(c.eax);  // 005A9331 mov ebx, [eax]
    Push(c, 0x67D29A7u);  // 005A9333 push 0x67D29A7
    Push(c, c.ebx);  // 005A9338 push ebx
    CallAt(c, R32(0x922188u), 0x005A933F);  // 005A9339 call [0x00922188]
    c.edx = R32(0x922EC0u);  // 005A933F mov edx, [0x00922EC0]
    c.esp = c.esp + 0x8u;  // 005A9345 add esp, 0x08
    c.eax = c.esp + 0x10u;  // 005A9348 lea eax, [esp+0x10]
    Push(c, c.eax);  // 005A934C push eax
    c.ecx = c.esp + 0x44u;  // 005A934D lea ecx, [esp+0x44]
    W32(c.esp + 0x20u, c.edx);  // 005A9351 mov [esp+0x20], edx
    W32(c.esp + 0x18u, c.ebp);  // 005A9355 mov [esp+0x18], ebp
    CallAt(c, 0x00119EF0, 0x005A935E);  // 005A9359 call 0x00119EF0
    Push(c, c.esi);  // 005A935E push esi
    W32(c.esp + 0x3Cu, c.ebp);  // 005A935F mov [esp+0x3C], ebp
    CallAt(c, 0x0011DB20, 0x005A9368);  // 005A9363 call 0x0011DB20
    c.edi = c.eax;  // 005A9368 mov edi, eax
    c.esp = c.esp + 0x4u;  // 005A936A add esp, 0x04
    if (c.edi == c.ebp) {  // 005A936F jnz 0x005A9376
        c.edi = 0x922E94u;  // 005A9371 mov edi, 0x922E94
    }
    Push(c, 0x7827B39Eu);  // 005A9376 push 0x7827B39E
    c.ecx = c.edi;  // 005A937B mov ecx, edi
    CallAt(c, 0x0011DB70, 0x005A9382);  // 005A937D call 0x0011DB70
    if (c.eax == c.ebp) {  // 005A9384 jnz 0x005A93A1
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 005A9386 mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x18u, uint8_t((c.ecx & 0xFF)));  // 005A938C mov byte ptr [esp+0x18], cl
        c.edx = R32(c.esp + 0x18u);  // 005A9390 mov edx, [esp+0x18]
        Push(c, c.edx);  // 005A9394 push edx
        Push(c, 0x7827B39Eu);  // 005A9395 push 0x7827B39E
        c.ecx = c.edi;  // 005A939A mov ecx, edi
        CallAt(c, 0x0011EA10, 0x005A93A1);  // 005A939C call 0x0011EA10
    }
    SetLow8(c.eax, uint32_t(R8(c.eax)));  // 005A93A1 mov al, byte ptr [eax]
    if ((c.eax & 0xFF) != 0) {  // 005A93A5 jz 0x005A93AA
        Push(c, c.ebp);  // 005A93A7 push ebp
        goto loc_005A93AC;  // 005A93A8 jmp 0x005A93AC
    }
    Push(c, 0x1u);  // 005A93AA push 0x01
loc_005A93AC:
    Push(c, c.esi);  // 005A93AC push esi
    CallAt(c, R32(0x92255Cu), 0x005A93B3);  // 005A93AD call [0x0092255C]
    c.esp = c.esp + 0x8u;  // 005A93B3 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 005A93B6 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 005A93BA push ecx
    c.edx = c.esp + 0x20u;  // 005A93BB lea edx, [esp+0x20]
    Push(c, c.edx);  // 005A93BF push edx
    c.eax = 0xCE270885u;  // 005A93C0 mov eax, 0xCE270885
    Push(c, c.eax);  // 005A93C5 push eax
    Push(c, c.ecx);  // 005A93C6 push ecx
    c.eax = c.esp;  // 005A93C7 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 005A93C9 mov [esp+0x28], esp
    W32(c.eax, c.esi);  // 005A93CD mov [eax], esi
    CallAt(c, 0x0045CF40, 0x005A93D4);  // 005A93CF call 0x0045CF40
    Push(c, c.ebx);  // 005A93D4 push ebx
    CallAt(c, 0x0011DB20, 0x005A93DA);  // 005A93D5 call 0x0011DB20
    c.edi = c.eax;  // 005A93DA mov edi, eax
    c.esp = c.esp + 0x14u;  // 005A93DC add esp, 0x14
    if (c.edi == c.ebp) {  // 005A93E1 jnz 0x005A93E8
        c.edi = 0x922E94u;  // 005A93E3 mov edi, 0x922E94
    }
    Push(c, 0x49AA371Au);  // 005A93E8 push 0x49AA371A
    c.ecx = c.edi;  // 005A93ED mov ecx, edi
    CallAt(c, 0x0011DB70, 0x005A93F4);  // 005A93EF call 0x0011DB70
    if (c.eax == c.ebp) {  // 005A93F6 jnz 0x005A9405
        Push(c, c.ebp);  // 005A93F8 push ebp
        Push(c, 0x49AA371Au);  // 005A93F9 push 0x49AA371A
        c.ecx = c.edi;  // 005A93FE mov ecx, edi
        CallAt(c, 0x0011EA10, 0x005A9405);  // 005A9400 call 0x0011EA10
    }
    c.ebx = R32(c.esp + 0x14u);  // 005A9405 mov ebx, [esp+0x14]
    W32(c.eax, c.ebx);  // 005A9409 mov [eax], ebx
    if (c.ebx != R32(0x921E68u)) goto loc_005A9457;  // 005A9411 jnz 0x005A9457
    c.eax = R32(0x921E54u);  // 005A9413 mov eax, [0x00921E54]
    if (c.eax != c.ebp) {  // 005A941A jz 0x005A9421
        c.eax = c.eax + 0x4u;  // 005A941C add eax, 0x04
        goto loc_005A9423;  // 005A941F jmp 0x005A9423
    }
    c.eax = 0u;  // 005A9421 xor eax, eax
loc_005A9423:
    c.edi = R32(c.eax);  // 005A9423 mov edi, [eax]
    Push(c, 0xCu);  // 005A9425 push 0x0C
    CallAt(c, R32(0x922928u), 0x005A942D);  // 005A9427 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005A942D add esp, 0x04
    if (c.eax != c.ebp) {  // 005A9432 jz 0x005A9446
        W32(c.eax, 0x7F5BA0u);  // 005A9434 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x599C60u);  // 005A943A mov dword ptr [eax+0x04], 0x599C60
        W32(c.eax + 0x8u, c.edi);  // 005A9441 mov [eax+0x08], edi
        goto loc_005A9448;  // 005A9444 jmp 0x005A9448
    }
    c.eax = 0u;  // 005A9446 xor eax, eax
loc_005A9448:
    Push(c, c.ebp);  // 005A9448 push ebp
    Push(c, c.eax);  // 005A9449 push eax
    Push(c, c.edi);  // 005A944A push edi
    Push(c, c.ebp);  // 005A944B push ebp
    Push(c, c.ebp);  // 005A944C push ebp
    Push(c, c.ebp);  // 005A944D push ebp
    CallAt(c, R32(0x92216Cu), 0x005A9454);  // 005A944E call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 005A9454 add esp, 0x18
loc_005A9457:
    Push(c, c.ebx);  // 005A9457 push ebx
    CallAt(c, 0x0011DB20, 0x005A945D);  // 005A9458 call 0x0011DB20
    c.edi = c.eax;  // 005A945D mov edi, eax
    c.esp = c.esp + 0x4u;  // 005A945F add esp, 0x04
    if (c.edi == c.ebp) {  // 005A9464 jnz 0x005A946B
        c.edi = 0x922E94u;  // 005A9466 mov edi, 0x922E94
    }
    Push(c, 0xA6289AC2u);  // 005A946B push 0xA6289AC2
    c.ecx = c.edi;  // 005A9470 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x005A9477);  // 005A9472 call 0x0011DB70
    if (c.eax == c.ebp) {  // 005A9479 jnz 0x005A9488
        Push(c, c.ebp);  // 005A947B push ebp
        Push(c, 0xA6289AC2u);  // 005A947C push 0xA6289AC2
        c.ecx = c.edi;  // 005A9481 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x005A9488);  // 005A9483 call 0x0011EA10
    }
    if (R32(c.eax) == c.esi) {  // 005A948A jnz 0x005A94B6
        Push(c, 0x808224u);  // 005A948C push 0x808224
        CallAt(c, 0x0052CD50, 0x005A9496);  // 005A9491 call 0x0052CD50
        Push(c, 0xAC1FE084u);  // 005A9496 push 0xAC1FE084
        Push(c, c.ebx);  // 005A949B push ebx
        CallAt(c, R32(0x9221A4u), 0x005A94A2);  // 005A949C call [0x009221A4]
        Push(c, 0x3AE33FCAu);  // 005A94A2 push 0x3AE33FCA
        Push(c, c.ebx);  // 005A94A7 push ebx
        CallAt(c, R32(0x9221A4u), 0x005A94AE);  // 005A94A8 call [0x009221A4]
        c.esp = c.esp + 0x14u;  // 005A94AE add esp, 0x14
        goto loc_005A9906;  // 005A94B1 jmp 0x005A9906
    }
    c.eax = c.esp + 0x18u;  // 005A94B6 lea eax, [esp+0x18]
    Push(c, c.eax);  // 005A94BA push eax
    c.ecx = c.esp + 0x18u;  // 005A94BB lea ecx, [esp+0x18]
    CallAt(c, 0x0011A030, 0x005A94C4);  // 005A94BF call 0x0011A030
    Push(c, 0x80821Cu);  // 005A94C4 push 0x80821C
    Push(c, c.eax);  // 005A94C9 push eax
    W8(c.esp + 0x40u, uint8_t(0x1u));  // 005A94CA mov byte ptr [esp+0x40], 0x01
    CallAt(c, 0x0011D7C0, 0x005A94D4);  // 005A94CF call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 005A94D4 add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 005A94D7 lea ecx, [esp+0x18]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 005A94DB mov bl, al
    W8(c.esp + 0x38u, uint8_t(0x0u));  // 005A94DD mov byte ptr [esp+0x38], 0x00
    CallAt(c, 0x0011D640, 0x005A94E7);  // 005A94E2 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 005A94E9 jz 0x005A94FD
        Push(c, 0x808200u);  // 005A94EB push 0x808200
        CallAt(c, 0x005B45B0, 0x005A94F5);  // 005A94F0 call 0x005B45B0
        c.esp = c.esp + 0x4u;  // 005A94F5 add esp, 0x04
        goto loc_005A9906;  // 005A94F8 jmp 0x005A9906
    }
    Push(c, c.ecx);  // 005A94FD push ecx
    c.eax = c.esp;  // 005A94FE mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005A9500 mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 005A9504 mov [eax], esi
    CallAt(c, 0x0056B1B0, 0x005A950B);  // 005A9506 call 0x0056B1B0
    c.ecx = R32(c.eax);  // 005A950B mov ecx, [eax]
    c.xmm[0].f[0] = float(int32_t(R32(c.esp + 0x20u)));  // 005A950D cvtsi2ss xmm0, [esp+0x20]
    W32(c.esp + 0x1Cu, c.ecx);  // 005A9513 mov [esp+0x1C], ecx
    LoadSS(c, 1, R32(c.esp + 0x1Cu));  // 005A9517 movss xmm1, dword ptr [esp+0x1C]
    c.eax = c.esp;  // 005A951D mov eax, esp
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 005A951F subss xmm1, xmm0
    W32(c.esp + 0x1Cu, c.xmm[1].u[0]);  // 005A9523 movss [esp+0x1C], xmm1
    W32(c.esp + 0x20u, c.esp);  // 005A9529 mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 005A952D mov [eax], esi
    CallAt(c, 0x0056B1B0, 0x005A9534);  // 005A952F call 0x0056B1B0
    c.edx = R32(c.esp + 0x1Cu);  // 005A9534 mov edx, [esp+0x1C]
    W32(c.eax, c.edx);  // 005A9538 mov [eax], edx
    c.eax = c.esp;  // 005A953A mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 005A953C mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 005A9540 mov [eax], esi
    CallAt(c, 0x0056AED0, 0x005A9547);  // 005A9542 call 0x0056AED0
    c.ebp = R32(0x921E54u);  // 005A9547 mov ebp, [0x00921E54]
    c.edi = R32(c.eax);  // 005A954D mov edi, [eax]
    c.eax = R32(c.ebp + 0xB40u);  // 005A954F mov eax, [ebp+0xB40]
    c.ebp = c.ebp + 0xB38u;  // 005A9555 add ebp, 0xB38
    c.esp = c.esp + 0x4u;  // 005A955B add esp, 0x04
    if (c.edi >= c.eax) {  // 005A9560 jb 0x005A9571
        c.ecx = c.edi + 0x4u;  // 005A9562 lea ecx, [edi+0x04]
        Push(c, c.ecx);  // 005A9565 push ecx
        c.edx = c.edi + 0x1u;  // 005A9566 lea edx, [edi+0x01]
        Push(c, c.edx);  // 005A9569 push edx
        c.ecx = c.ebp;  // 005A956A mov ecx, ebp
        CallAt(c, 0x0045CAD0, 0x005A9571);  // 005A956C call 0x0045CAD0
    }
    c.eax = R32(c.ebp);  // 005A9571 mov eax, [ebp]
    Push(c, c.ecx);  // 005A9574 push ecx
    c.edi = c.eax + c.edi * 4;  // 005A9575 lea edi, [eax+edi*4]
    c.eax = c.esp;  // 005A9578 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 005A957A mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 005A957E mov [eax], esi
    CallAt(c, 0x0056B1B0, 0x005A9585);  // 005A9580 call 0x0056B1B0
    c.ecx = R32(c.eax);  // 005A9585 mov ecx, [eax]
    LoadSS(c, 0, R32(c.edi));  // 005A9587 movss xmm0, dword ptr [edi]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EB24u));  // 005A958B mulss xmm0, [0x0083EB24]
    c.esp = c.esp + 0x4u;  // 005A9593 add esp, 0x04
    W32(c.esp + 0x1Cu, c.ecx);  // 005A9596 mov [esp+0x1C], ecx
    if (c.xmm[0].f[0] > F(c.esp + 0x1Cu)) {  // 005A959F jbe 0x005A95A8
        c.eax = 0x1u;  // 005A95A1 mov eax, 0x01
        goto loc_005A95AA;  // 005A95A6 jmp 0x005A95AA
    }
    c.eax = 0u;  // 005A95A8 xor eax, eax
loc_005A95AA:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 005A95AA cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 005A95B5 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 005A95B9 jnp 0x005A9619
        Push(c, c.ecx);  // 005A95BB push ecx
        c.eax = c.esp;  // 005A95BC mov eax, esp
        W32(c.esp + 0x20u, c.esp);  // 005A95BE mov [esp+0x20], esp
        W32(c.eax, c.esi);  // 005A95C2 mov [eax], esi
        CallAt(c, 0x0056BAF0, 0x005A95C9);  // 005A95C4 call 0x0056BAF0
        W32(c.eax, 0x1u);  // 005A95C9 mov dword ptr [eax], 0x01
        c.eax = c.esp;  // 005A95CF mov eax, esp
        W32(c.esp + 0x20u, c.esp);  // 005A95D1 mov [esp+0x20], esp
        W32(c.eax, c.esi);  // 005A95D5 mov [eax], esi
        CallAt(c, 0x0056AED0, 0x005A95DC);  // 005A95D7 call 0x0056AED0
        c.eax = R32(c.eax);  // 005A95DC mov eax, [eax]
        c.ebp = R32(0x921E54u);  // 005A95DE mov ebp, [0x00921E54]
        c.ebp = c.ebp + 0xDA4u;  // 005A95E4 add ebp, 0xDA4
        c.edi = c.eax + 0xDu;  // 005A95EA lea edi, [eax+0x0D]
        c.eax = R32(c.ebp + 0x8u);  // 005A95ED mov eax, [ebp+0x08]
        c.esp = c.esp + 0x4u;  // 005A95F0 add esp, 0x04
        if (c.edi >= c.eax) {  // 005A95F5 jb 0x005A9606
            c.eax = c.edi + 0x4u;  // 005A95F7 lea eax, [edi+0x04]
            Push(c, c.eax);  // 005A95FA push eax
            c.ecx = c.edi + 0x1u;  // 005A95FB lea ecx, [edi+0x01]
            Push(c, c.ecx);  // 005A95FE push ecx
            c.ecx = c.ebp;  // 005A95FF mov ecx, ebp
            CallAt(c, 0x0045C2E0, 0x005A9606);  // 005A9601 call 0x0045C2E0
        }
        c.edx = R32(c.ebp);  // 005A9606 mov edx, [ebp]
        c.eax = c.edx + c.edi * 4;  // 005A9609 lea eax, [edx+edi*4]
        Push(c, 0x0u);  // 005A960C push 0x00
        Push(c, c.eax);  // 005A960E push eax
        Push(c, c.esi);  // 005A960F push esi
        CallAt(c, R32(0x922548u), 0x005A9616);  // 005A9610 call [0x00922548]
        c.esp = c.esp + 0xCu;  // 005A9616 add esp, 0x0C
    }
    Push(c, c.ecx);  // 005A9619 push ecx
    c.eax = c.esp;  // 005A961A mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 005A961C mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 005A9620 mov [eax], esi
    CallAt(c, 0x0056AED0, 0x005A9627);  // 005A9622 call 0x0056AED0
    c.ebp = R32(0x921E54u);  // 005A9627 mov ebp, [0x00921E54]
    c.edi = R32(c.eax);  // 005A962D mov edi, [eax]
    c.eax = R32(c.ebp + 0xB40u);  // 005A962F mov eax, [ebp+0xB40]
    c.ebp = c.ebp + 0xB38u;  // 005A9635 add ebp, 0xB38
    c.esp = c.esp + 0x4u;  // 005A963B add esp, 0x04
    if (c.edi >= c.eax) {  // 005A9640 jb 0x005A9651
        c.ecx = c.edi + 0x4u;  // 005A9642 lea ecx, [edi+0x04]
        Push(c, c.ecx);  // 005A9645 push ecx
        c.edx = c.edi + 0x1u;  // 005A9646 lea edx, [edi+0x01]
        Push(c, c.edx);  // 005A9649 push edx
        c.ecx = c.ebp;  // 005A964A mov ecx, ebp
        CallAt(c, 0x0045CAD0, 0x005A9651);  // 005A964C call 0x0045CAD0
    }
    c.eax = R32(c.ebp);  // 005A9651 mov eax, [ebp]
    Push(c, c.ecx);  // 005A9654 push ecx
    c.edi = c.eax + c.edi * 4;  // 005A9655 lea edi, [eax+edi*4]
    c.eax = c.esp;  // 005A9658 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 005A965A mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 005A965E mov [eax], esi
    CallAt(c, 0x0056B1B0, 0x005A9665);  // 005A9660 call 0x0056B1B0
    c.ecx = R32(c.eax);  // 005A9665 mov ecx, [eax]
    LoadSS(c, 0, R32(c.edi));  // 005A9667 movss xmm0, dword ptr [edi]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EC24u));  // 005A966B mulss xmm0, [0x0083EC24]
    c.esp = c.esp + 0x4u;  // 005A9673 add esp, 0x04
    W32(c.esp + 0x1Cu, c.ecx);  // 005A9676 mov [esp+0x1C], ecx
    if (c.xmm[0].f[0] > F(c.esp + 0x1Cu)) {  // 005A967F jbe 0x005A9688
        c.eax = 0x1u;  // 005A9681 mov eax, 0x01
        goto loc_005A968A;  // 005A9686 jmp 0x005A968A
    }
    c.eax = 0u;  // 005A9688 xor eax, eax
loc_005A968A:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 005A968A cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 005A9695 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_005A97AD;  // 005A9699 jnp 0x005A97AD
    Push(c, 0x83AB88u);  // 005A969F push 0x83AB88
    c.ecx = c.esp + 0x20u;  // 005A96A4 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x005A96AD);  // 005A96A8 call 0x0011EB50
    c.edx = c.esp + 0x24u;  // 005A96AD lea edx, [esp+0x24]
    Push(c, c.edx);  // 005A96B1 push edx
    Push(c, c.ecx);  // 005A96B2 push ecx
    c.eax = c.esp;  // 005A96B3 mov eax, esp
    W8(c.esp + 0x40u, uint8_t(0x2u));  // 005A96B5 mov byte ptr [esp+0x40], 0x02
    W32(c.esp + 0x20u, c.esp);  // 005A96BA mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 005A96BE mov [eax], esi
    CallAt(c, 0x0056AED0, 0x005A96C5);  // 005A96C0 call 0x0056AED0
    c.edi = R32(c.eax);  // 005A96C5 mov edi, [eax]
    Push(c, c.esi);  // 005A96C7 push esi
    CallAt(c, 0x0011DB20, 0x005A96CD);  // 005A96C8 call 0x0011DB20
    c.esp = c.esp + 0x8u;  // 005A96CD add esp, 0x08
    if (c.eax == 0) {  // 005A96D2 jnz 0x005A96D9
        c.eax = 0x922E94u;  // 005A96D4 mov eax, 0x922E94
    }
    Push(c, 0xF9364BE7u);  // 005A96D9 push 0xF9364BE7
    c.ecx = c.eax;  // 005A96DE mov ecx, eax
    CallAt(c, 0x0045CD50, 0x005A96E5);  // 005A96E0 call 0x0045CD50
    c.ebp = c.eax;  // 005A96E5 mov ebp, eax
    if (c.edi >= R32(c.ebp + 0x8u)) {  // 005A96EA jb 0x005A96FB
        c.ecx = c.edi + 0x4u;  // 005A96EC lea ecx, [edi+0x04]
        Push(c, c.ecx);  // 005A96EF push ecx
        c.edx = c.edi + 0x1u;  // 005A96F0 lea edx, [edi+0x01]
        Push(c, c.edx);  // 005A96F3 push edx
        c.ecx = c.ebp;  // 005A96F4 mov ecx, ebp
        CallAt(c, 0x00015A90, 0x005A96FB);  // 005A96F6 call 0x00015A90
    }
    c.eax = R32(c.ebp);  // 005A96FB mov eax, [ebp]
    c.ecx = c.eax + c.edi * 4;  // 005A96FE lea ecx, [eax+edi*4]
    CallAt(c, 0x00119DA0, 0x005A9706);  // 005A9701 call 0x00119DA0
    Push(c, 0x0u);  // 005A9706 push 0x00
    Push(c, c.eax);  // 005A9708 push eax
    c.ecx = c.esp + 0x24u;  // 005A9709 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 005A970D push ecx
    CallAt(c, R32(0x9222F0u), 0x005A9714);  // 005A970E call [0x009222F0]
    c.edi = c.eax;  // 005A9714 mov edi, eax
    c.esp = c.esp + 0xCu;  // 005A9716 add esp, 0x0C
    c.ecx = c.esp + 0x1Cu;  // 005A9719 lea ecx, [esp+0x1C]
    W32(c.esp + 0x18u, c.edi);  // 005A971D mov [esp+0x18], edi
    W8(c.esp + 0x38u, uint8_t(0x0u));  // 005A9721 mov byte ptr [esp+0x38], 0x00
    CallAt(c, 0x0011D640, 0x005A972B);  // 005A9726 call 0x0011D640
    Push(c, c.esi);  // 005A972B push esi
    Push(c, c.edi);  // 005A972C push edi
    CallAt(c, R32(0x9224FCu), 0x005A9733);  // 005A972D call [0x009224FC]
    c.esp = c.esp + 0x4u;  // 005A9733 add esp, 0x04
    c.ecx = c.esp;  // 005A9736 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 005A9738 mov [esp+0x20], esp
    Push(c, 0x80575Cu);  // 005A973C push 0x80575C
    CallAt(c, 0x0011EB50, 0x005A9746);  // 005A9741 call 0x0011EB50
    Push(c, c.ecx);  // 005A9746 push ecx
    c.eax = c.esp;  // 005A9747 mov eax, esp
    c.edx = c.esp + 0x28u;  // 005A9749 lea edx, [esp+0x28]
    W32(c.esp + 0x24u, c.esp);  // 005A974D mov [esp+0x24], esp
    Push(c, c.edx);  // 005A9751 push edx
    W32(c.eax, c.edi);  // 005A9752 mov [eax], edi
    CallAt(c, 0x0056F060, 0x005A9759);  // 005A9754 call 0x0056F060
    c.esp = c.esp + 0x8u;  // 005A9759 add esp, 0x08
    c.ebp = c.eax;  // 005A975C mov ebp, eax
    c.eax = c.esp;  // 005A975E mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 005A9760 mov [esp+0x20], esp
    W32(c.eax, c.edi);  // 005A9764 mov [eax], edi
    CallAt(c, 0x0056AE00, 0x005A976B);  // 005A9766 call 0x0056AE00
    c.ecx = R32(c.ebp);  // 005A976B mov ecx, [ebp]
    W32(c.eax, c.ecx);  // 005A976E mov [eax], ecx
    c.eax = R32(0x921E54u);  // 005A9770 mov eax, [0x00921E54]
    c.esp = c.esp + 0x4u;  // 005A9775 add esp, 0x04
    if (c.eax != 0) {  // 005A977A jz 0x005A9781
        c.eax = c.eax + 0x4u;  // 005A977C add eax, 0x04
        goto loc_005A9783;  // 005A977F jmp 0x005A9783
    }
    c.eax = 0u;  // 005A9781 xor eax, eax
loc_005A9783:
    c.edx = c.esp + 0x18u;  // 005A9783 lea edx, [esp+0x18]
    Push(c, c.edx);  // 005A9787 push edx
    c.edx = R32(c.eax);  // 005A9788 mov edx, [eax]
    c.ecx = c.esp + 0x44u;  // 005A978A lea ecx, [esp+0x44]
    Push(c, c.ecx);  // 005A978E push ecx
    Push(c, c.ecx);  // 005A978F push ecx
    c.ecx = c.esp;  // 005A9790 mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 005A9792 mov [esp+0x2C], esp
    Push(c, 0x56EC50u);  // 005A9796 push 0x56EC50
    Push(c, 0x0u);  // 005A979B push 0x00
    Push(c, 0x0u);  // 005A979D push 0x00
    Push(c, 0x0u);  // 005A979F push 0x00
    Push(c, 0x0u);  // 005A97A1 push 0x00
    W32(c.ecx, c.edx);  // 005A97A3 mov [ecx], edx
    CallAt(c, 0x0045A620, 0x005A97AA);  // 005A97A5 call 0x0045A620
    c.esp = c.esp + 0x20u;  // 005A97AA add esp, 0x20
loc_005A97AD:
    Push(c, c.ecx);  // 005A97AD push ecx
    c.eax = c.esp;  // 005A97AE mov eax, esp
    W32(c.esp + 0x44u, c.esp);  // 005A97B0 mov [esp+0x44], esp
    W32(c.eax, c.esi);  // 005A97B4 mov [eax], esi
    CallAt(c, 0x0056B1B0, 0x005A97BB);  // 005A97B6 call 0x0056B1B0
    c.eax = R32(c.eax);  // 005A97BB mov eax, [eax]
    LoadSS(c, 0, R32(0x83EB20u));  // 005A97BD movss xmm0, dword ptr [0x0083EB20]
    c.esp = c.esp + 0x4u;  // 005A97C5 add esp, 0x04
    W32(c.esp + 0x40u, c.eax);  // 005A97C8 mov [esp+0x40], eax
    if (c.xmm[0].f[0] > F(c.esp + 0x40u)) {  // 005A97D1 jbe 0x005A97DA
        c.eax = 0x1u;  // 005A97D3 mov eax, 0x01
        goto loc_005A97DC;  // 005A97D8 jmp 0x005A97DC
    }
    c.eax = 0u;  // 005A97DA xor eax, eax
loc_005A97DC:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 005A97DC cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 005A97E7 lahf
    Push(c, c.ecx);  // 005A97E8 push ecx
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    c.eax = c.esp;  // 005A97EC mov eax, esp
    W32(c.esp + 0x44u, c.esp);  // 005A97EE mov [esp+0x44], esp
    W32(c.eax, c.esi);  // 005A97F2 mov [eax], esi
    if (!EvenParity(ua & ub)) goto loc_005A98F1;  // 005A97F4 jnp 0x005A98F1
    CallAt(c, 0x0056A930, 0x005A97FF);  // 005A97FA call 0x0056A930
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 005A97FF mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 005A9801 add esp, 0x04
    if ((c.ecx & 0xFF) != 0) {  // 005A9806 jz 0x005A9851
        c.ecx = R32(c.esp + 0x14u);  // 005A9808 mov ecx, [esp+0x14]
        if (c.ecx != R32(0x921E68u)) goto loc_005A9906;  // 005A9812 jnz 0x005A9906
        c.eax = R32(0x921E54u);  // 005A9818 mov eax, [0x00921E54]
        if (c.eax != 0) {  // 005A981F jz 0x005A983A
            c.edx = R32(c.eax + 0x4u);  // 005A9821 mov edx, [eax+0x04]
            Push(c, c.ecx);  // 005A9824 push ecx
            c.eax = c.eax + 0x4u;  // 005A9825 add eax, 0x04
            c.ecx = c.esp;  // 005A9828 mov ecx, esp
            W32(c.esp + 0x44u, c.esp);  // 005A982A mov [esp+0x44], esp
            W32(c.ecx, c.edx);  // 005A982E mov [ecx], edx
            Push(c, 0x568930u);  // 005A9830 push 0x568930
            goto loc_005A98F6;  // 005A9835 jmp 0x005A98F6
        }
        Push(c, c.ecx);  // 005A983A push ecx
        c.eax = 0u;  // 005A983B xor eax, eax
        c.edx = R32(c.eax);  // 005A983D mov edx, [eax]
        c.ecx = c.esp;  // 005A983F mov ecx, esp
        W32(c.esp + 0x44u, c.esp);  // 005A9841 mov [esp+0x44], esp
        W32(c.ecx, c.edx);  // 005A9845 mov [ecx], edx
        Push(c, 0x568930u);  // 005A9847 push 0x568930
        goto loc_005A98F6;  // 005A984C jmp 0x005A98F6
    }
    Push(c, c.ecx);  // 005A9851 push ecx
    c.eax = c.esp;  // 005A9852 mov eax, esp
    W32(c.esp + 0x44u, c.esp);  // 005A9854 mov [esp+0x44], esp
    W32(c.eax, c.esi);  // 005A9858 mov [eax], esi
    CallAt(c, 0x0056ABD0, 0x005A985F);  // 005A985A call 0x0056ABD0
    c.esi = R32(c.eax);  // 005A985F mov esi, [eax]
    c.esp = c.esp + 0x4u;  // 005A9861 add esp, 0x04
    Push(c, 0x8061C8u);  // 005A9864 push 0x8061C8
    c.ecx = c.esp + 0x44u;  // 005A9869 lea ecx, [esp+0x44]
    W32(c.esp + 0x20u, c.esi);  // 005A986D mov [esp+0x20], esi
    CallAt(c, 0x0011EB50, 0x005A9876);  // 005A9871 call 0x0011EB50
    Push(c, c.ecx);  // 005A9876 push ecx
    c.eax = c.esp;  // 005A9877 mov eax, esp
    W8(c.esp + 0x3Cu, uint8_t(0x3u));  // 005A9879 mov byte ptr [esp+0x3C], 0x03
    W32(c.esp + 0x24u, c.esp);  // 005A987E mov [esp+0x24], esp
    W32(c.eax, c.esi);  // 005A9882 mov [eax], esi
    CallAt(c, 0x0056AE00, 0x005A9889);  // 005A9884 call 0x0056AE00
    Push(c, 0x0u);  // 005A9889 push 0x00
    Push(c, 0x0u);  // 005A988B push 0x00
    c.edi = c.eax;  // 005A988D mov edi, eax
    Push(c, 0x0u);  // 005A988F push 0x00
    c.eax = c.esp + 0x50u;  // 005A9891 lea eax, [esp+0x50]
    Push(c, c.eax);  // 005A9895 push eax
    Push(c, c.esi);  // 005A9896 push esi
    CallAt(c, R32(0x9221DCu), 0x005A989D);  // 005A9897 call [0x009221DC]
    c.esp = c.esp + 0x18u;  // 005A989D add esp, 0x18
    c.ecx = c.esp + 0x40u;  // 005A98A0 lea ecx, [esp+0x40]
    W32(c.edi, c.eax);  // 005A98A4 mov [edi], eax
    W8(c.esp + 0x38u, uint8_t(0x0u));  // 005A98A6 mov byte ptr [esp+0x38], 0x00
    CallAt(c, 0x0011D640, 0x005A98B0);  // 005A98AB call 0x0011D640
    c.eax = R32(0x921E54u);  // 005A98B0 mov eax, [0x00921E54]
    if (c.eax != 0) {  // 005A98B7 jz 0x005A98BE
        c.eax = c.eax + 0x4u;  // 005A98B9 add eax, 0x04
        goto loc_005A98C0;  // 005A98BC jmp 0x005A98C0
    }
    c.eax = 0u;  // 005A98BE xor eax, eax
loc_005A98C0:
    c.eax = R32(c.eax);  // 005A98C0 mov eax, [eax]
    c.ecx = c.esp + 0x40u;  // 005A98C2 lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 005A98C6 push ecx
    c.edx = c.esp + 0x20u;  // 005A98C7 lea edx, [esp+0x20]
    Push(c, c.edx);  // 005A98CB push edx
    Push(c, c.ecx);  // 005A98CC push ecx
    c.ecx = c.esp;  // 005A98CD mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 005A98CF mov [esp+0x2C], esp
    Push(c, 0x59D6E0u);  // 005A98D3 push 0x59D6E0
    Push(c, 0x0u);  // 005A98D8 push 0x00
    Push(c, 0x0u);  // 005A98DA push 0x00
    Push(c, 0x0u);  // 005A98DC push 0x00
    Push(c, 0x0u);  // 005A98DE push 0x00
    W8(c.esp + 0x60u, uint8_t(0x0u));  // 005A98E0 mov byte ptr [esp+0x60], 0x00
    W32(c.ecx, c.eax);  // 005A98E5 mov [ecx], eax
    CallAt(c, 0x005656F0, 0x005A98EC);  // 005A98E7 call 0x005656F0
    c.esp = c.esp + 0x20u;  // 005A98EC add esp, 0x20
    goto loc_005A9906;  // 005A98EF jmp 0x005A9906
loc_005A98F1:
    Push(c, 0x5A92A0u);  // 005A98F1 push 0x5A92A0
loc_005A98F6:
    Push(c, 0x0u);  // 005A98F6 push 0x00
    Push(c, 0x0u);  // 005A98F8 push 0x00
    Push(c, 0x0u);  // 005A98FA push 0x00
    Push(c, 0x0u);  // 005A98FC push 0x00
    CallAt(c, 0x0011A910, 0x005A9903);  // 005A98FE call 0x0011A910
    c.esp = c.esp + 0x18u;  // 005A9903 add esp, 0x18
loc_005A9906:
    c.ecx = c.esp + 0x10u;  // 005A9906 lea ecx, [esp+0x10]
    W32(c.esp + 0x38u, 0xFFFFFFFFu);  // 005A990A mov dword ptr [esp+0x38], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005A9917);  // 005A9912 call 0x0011D640
    c.ecx = R32(c.esp + 0x30u);  // 005A9917 mov ecx, [esp+0x30]
    c.edi = Pop(c);  // 005A991B pop edi
    c.esi = Pop(c);  // 005A991C pop esi
    c.ebp = Pop(c);  // 005A991D pop ebp
    W32(c.fs_base, c.ecx);  // 005A991E mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005A9925 pop ebx
    c.esp = c.esp + 0x2Cu;  // 005A9926 add esp, 0x2C
    return Ret(c);  // 005A9929 ret
}

// BroLvl_liberator_BombNotReady_WaitLoop_5B01F0 (005B01F0): a piece of BroLvl_liberator_BombNotReady (+0x1F0); the texts enemy; calls DynArray_Resize, ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set, ScrField_7827B39E_LIBEATOR, DynArray_ReserveIntNeg1_PROLOGUE, ScriptString_FromText, BroLvl_liberator_SpawnConvoyPlanes, ScrHandle_GetString2AE0, ScriptKeyTable_GetString, ScriptString_Assign, Scr_Wait, ScriptString_Release; the script interface's 0x922928, 0x92216C, 0x922AF0, 0x922AF8, 0x92222C, 0x922230; a loop; an SEH frame
void BroLvl_liberator_BombNotReady_WaitLoop_5B01F0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 005B01F0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 005B01F6 push 0xFFFFFFFF
    Push(c, 0x34DE4Fu);  // 005B01F8 push 0x34DE4F
    Push(c, c.eax);  // 005B01FD push eax
    W32(c.fs_base, c.esp);  // 005B01FE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x28u;  // 005B0205 sub esp, 0x28
    Push(c, c.ebx);  // 005B0208 push ebx
    Push(c, c.ebp);  // 005B0209 push ebp
    Push(c, c.esi);  // 005B020A push esi
    c.esi = R32(0x921E54u);  // 005B020B mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xDBCu);  // 005B0211 mov eax, [esi+0xDBC]
    c.esi = c.esi + 0xDB4u;  // 005B0217 add esi, 0xDB4
    Push(c, c.edi);  // 005B021D push edi
    c.edi = 0x4u;  // 005B021E mov edi, 0x04
    ua = c.eax; ub = c.edi;
    c.ebx = 0x5u;  // 005B0225 mov ebx, 0x05
    if (ua <= ub) {  // 005B022A jnbe 0x005B0236
        Push(c, 0x8u);  // 005B022C push 0x08
        Push(c, c.ebx);  // 005B022E push ebx
        c.ecx = c.esi;  // 005B022F mov ecx, esi
        CallAt(c, 0x00015A90, 0x005B0236);  // 005B0231 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005B0236 mov eax, [esi]
    c.eax = c.eax + 0x10u;  // 005B0238 add eax, 0x10
    c.eax = R32(c.eax);  // 005B023B mov eax, [eax]
    Push(c, c.eax);  // 005B023D push eax
    CallAt(c, 0x0011DB20, 0x005B0243);  // 005B023E call 0x0011DB20
    c.esi = c.eax;  // 005B0243 mov esi, eax
    c.esp = c.esp + 0x4u;  // 005B0245 add esp, 0x04
    if (c.esi == 0) {  // 005B024A jnz 0x005B0251
        c.esi = 0x922E94u;  // 005B024C mov esi, 0x922E94
    }
    Push(c, 0x7827B39Eu);  // 005B0251 push 0x7827B39E
    c.ecx = c.esi;  // 005B0256 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x005B025D);  // 005B0258 call 0x0011DB70
    if (c.eax == 0) {  // 005B025F jnz 0x005B027B
        SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 005B0261 mov al, byte ptr [0x00922ED0]
        W8(c.esp + 0x10u, uint8_t((c.eax & 0xFF)));  // 005B0266 mov byte ptr [esp+0x10], al
        c.ecx = R32(c.esp + 0x10u);  // 005B026A mov ecx, [esp+0x10]
        Push(c, c.ecx);  // 005B026E push ecx
        Push(c, 0x7827B39Eu);  // 005B026F push 0x7827B39E
        c.ecx = c.esi;  // 005B0274 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x005B027B);  // 005B0276 call 0x0011EA10
    }
    if (uint32_t(R8(c.eax)) != 0x0u) {  // 005B027E jz 0x005B02BC
        c.esi = R32(0x921E54u);  // 005B0280 mov esi, [0x00921E54]
        c.eax = R32(c.esi + 0xDBCu);  // 005B0286 mov eax, [esi+0xDBC]
        c.esi = c.esi + 0xDB4u;  // 005B028C add esi, 0xDB4
        if (c.eax <= c.edi) {  // 005B0294 jnbe 0x005B02A0
            Push(c, 0x8u);  // 005B0296 push 0x08
            Push(c, c.ebx);  // 005B0298 push ebx
            c.ecx = c.esi;  // 005B0299 mov ecx, esi
            CallAt(c, 0x00015A90, 0x005B02A0);  // 005B029B call 0x00015A90
        }
        c.eax = R32(c.esi);  // 005B02A0 mov eax, [esi]
        c.edx = R32(c.eax + 0x10u);  // 005B02A2 mov edx, [eax+0x10]
        Push(c, c.ecx);  // 005B02A5 push ecx
        c.eax = c.eax + 0x10u;  // 005B02A6 add eax, 0x10
        c.ecx = c.esp;  // 005B02A9 mov ecx, esp
        W32(c.esp + 0x18u, c.esp);  // 005B02AB mov [esp+0x18], esp
        W32(c.ecx, c.edx);  // 005B02AF mov [ecx], edx
        CallAt(c, 0x0056A930, 0x005B02B6);  // 005B02B1 call 0x0056A930
        c.esp = c.esp + 0x4u;  // 005B02B6 add esp, 0x04
        W8(c.eax, uint8_t(0x0u));  // 005B02B9 mov byte ptr [eax], 0x00
    }
    c.esi = R32(0x921E54u);  // 005B02BC mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xDBCu);  // 005B02C2 mov eax, [esi+0xDBC]
    c.esi = c.esi + 0xDB4u;  // 005B02C8 add esi, 0xDB4
    if (c.eax <= c.ebx) {  // 005B02D0 jnbe 0x005B02DD
        Push(c, 0x9u);  // 005B02D2 push 0x09
        Push(c, 0x6u);  // 005B02D4 push 0x06
        c.ecx = c.esi;  // 005B02D6 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005B02DD);  // 005B02D8 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005B02DD mov eax, [esi]
    c.eax = c.eax + 0x14u;  // 005B02DF add eax, 0x14
    c.eax = R32(c.eax);  // 005B02E2 mov eax, [eax]
    Push(c, c.eax);  // 005B02E4 push eax
    CallAt(c, 0x0011DB20, 0x005B02EA);  // 005B02E5 call 0x0011DB20
    c.esi = c.eax;  // 005B02EA mov esi, eax
    c.esp = c.esp + 0x4u;  // 005B02EC add esp, 0x04
    if (c.esi == 0) {  // 005B02F1 jnz 0x005B02F8
        c.esi = 0x922E94u;  // 005B02F3 mov esi, 0x922E94
    }
    Push(c, 0x7827B39Eu);  // 005B02F8 push 0x7827B39E
    c.ecx = c.esi;  // 005B02FD mov ecx, esi
    CallAt(c, 0x0011DB70, 0x005B0304);  // 005B02FF call 0x0011DB70
    if (c.eax == 0) {  // 005B0306 jnz 0x005B0322
        SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 005B0308 mov al, byte ptr [0x00922ED0]
        W8(c.esp + 0x10u, uint8_t((c.eax & 0xFF)));  // 005B030D mov byte ptr [esp+0x10], al
        c.ecx = R32(c.esp + 0x10u);  // 005B0311 mov ecx, [esp+0x10]
        Push(c, c.ecx);  // 005B0315 push ecx
        Push(c, 0x7827B39Eu);  // 005B0316 push 0x7827B39E
        c.ecx = c.esi;  // 005B031B mov ecx, esi
        CallAt(c, 0x0011EA10, 0x005B0322);  // 005B031D call 0x0011EA10
    }
    if (uint32_t(R8(c.eax)) != 0x0u) {  // 005B0325 jz 0x005B0364
        c.esi = R32(0x921E54u);  // 005B0327 mov esi, [0x00921E54]
        c.eax = R32(c.esi + 0xDBCu);  // 005B032D mov eax, [esi+0xDBC]
        c.esi = c.esi + 0xDB4u;  // 005B0333 add esi, 0xDB4
        if (c.eax <= c.ebx) {  // 005B033B jnbe 0x005B0348
            Push(c, 0x9u);  // 005B033D push 0x09
            Push(c, 0x6u);  // 005B033F push 0x06
            c.ecx = c.esi;  // 005B0341 mov ecx, esi
            CallAt(c, 0x00015A90, 0x005B0348);  // 005B0343 call 0x00015A90
        }
        c.eax = R32(c.esi);  // 005B0348 mov eax, [esi]
        c.edx = R32(c.eax + 0x14u);  // 005B034A mov edx, [eax+0x14]
        Push(c, c.ecx);  // 005B034D push ecx
        c.eax = c.eax + 0x14u;  // 005B034E add eax, 0x14
        c.ecx = c.esp;  // 005B0351 mov ecx, esp
        W32(c.esp + 0x18u, c.esp);  // 005B0353 mov [esp+0x18], esp
        W32(c.ecx, c.edx);  // 005B0357 mov [ecx], edx
        CallAt(c, 0x0056A930, 0x005B035E);  // 005B0359 call 0x0056A930
        c.esp = c.esp + 0x4u;  // 005B035E add esp, 0x04
        W8(c.eax, uint8_t(0x0u));  // 005B0361 mov byte ptr [eax], 0x00
    }
    c.eax = R32(0x921E54u);  // 005B0364 mov eax, [0x00921E54]
    if (c.eax != 0) {  // 005B036B jz 0x005B0372
        c.eax = c.eax + 0x4u;  // 005B036D add eax, 0x04
        goto loc_005B0374;  // 005B0370 jmp 0x005B0374
    }
    c.eax = 0u;  // 005B0372 xor eax, eax
loc_005B0374:
    c.esi = R32(c.eax);  // 005B0374 mov esi, [eax]
    Push(c, 0xCu);  // 005B0376 push 0x0C
    CallAt(c, R32(0x922928u), 0x005B037E);  // 005B0378 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005B037E add esp, 0x04
    if (c.eax != 0) {  // 005B0383 jz 0x005B0397
        W32(c.eax, 0x7F5BA0u);  // 005B0385 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x57F5C0u);  // 005B038B mov dword ptr [eax+0x04], 0x57F5C0
        W32(c.eax + 0x8u, c.esi);  // 005B0392 mov [eax+0x08], esi
        goto loc_005B0399;  // 005B0395 jmp 0x005B0399
    }
    c.eax = 0u;  // 005B0397 xor eax, eax
loc_005B0399:
    Push(c, 0x0u);  // 005B0399 push 0x00
    Push(c, c.eax);  // 005B039B push eax
    Push(c, c.esi);  // 005B039C push esi
    Push(c, 0x0u);  // 005B039D push 0x00
    Push(c, 0x0u);  // 005B039F push 0x00
    Push(c, 0x0u);  // 005B03A1 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005B03A9);  // 005B03A3 call [0x0092216C]
    c.eax = R32(0x921E54u);  // 005B03A9 mov eax, [0x00921E54]
    W32(c.eax + 0x9D8u, 0x0u);  // 005B03AE mov dword ptr [eax+0x9D8], 0x00
    c.eax = R32(0x921E54u);  // 005B03B8 mov eax, [0x00921E54]
    c.esp = c.esp + 0x18u;  // 005B03BD add esp, 0x18
    if (c.eax != 0) {  // 005B03C2 jz 0x005B03C9
        c.eax = c.eax + 0x4u;  // 005B03C4 add eax, 0x04
        goto loc_005B03CB;  // 005B03C7 jmp 0x005B03CB
    }
    c.eax = 0u;  // 005B03C9 xor eax, eax
loc_005B03CB:
    c.esi = R32(c.eax);  // 005B03CB mov esi, [eax]
    Push(c, 0xCu);  // 005B03CD push 0x0C
    CallAt(c, R32(0x922928u), 0x005B03D5);  // 005B03CF call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005B03D5 add esp, 0x04
    if (c.eax != 0) {  // 005B03DA jz 0x005B03EE
        W32(c.eax, 0x7F5BA0u);  // 005B03DC mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5699E0u);  // 005B03E2 mov dword ptr [eax+0x04], 0x5699E0
        W32(c.eax + 0x8u, c.esi);  // 005B03E9 mov [eax+0x08], esi
        goto loc_005B03F0;  // 005B03EC jmp 0x005B03F0
    }
    c.eax = 0u;  // 005B03EE xor eax, eax
loc_005B03F0:
    Push(c, 0x0u);  // 005B03F0 push 0x00
    Push(c, c.eax);  // 005B03F2 push eax
    Push(c, c.esi);  // 005B03F3 push esi
    Push(c, 0x0u);  // 005B03F4 push 0x00
    Push(c, 0x0u);  // 005B03F6 push 0x00
    Push(c, 0x0u);  // 005B03F8 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005B0400);  // 005B03FA call [0x0092216C]
    c.eax = R32(0x921E54u);  // 005B0400 mov eax, [0x00921E54]
    c.esp = c.esp + 0x18u;  // 005B0405 add esp, 0x18
    if (c.eax != 0) {  // 005B040A jz 0x005B0411
        c.eax = c.eax + 0x4u;  // 005B040C add eax, 0x04
        goto loc_005B0413;  // 005B040F jmp 0x005B0413
    }
    c.eax = 0u;  // 005B0411 xor eax, eax
loc_005B0413:
    c.esi = R32(c.eax);  // 005B0413 mov esi, [eax]
    Push(c, 0xCu);  // 005B0415 push 0x0C
    CallAt(c, R32(0x922928u), 0x005B041D);  // 005B0417 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005B041D add esp, 0x04
    if (c.eax != 0) {  // 005B0422 jz 0x005B0436
        W32(c.eax, 0x7F5BA0u);  // 005B0424 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5AA800u);  // 005B042A mov dword ptr [eax+0x04], 0x5AA800
        W32(c.eax + 0x8u, c.esi);  // 005B0431 mov [eax+0x08], esi
        goto loc_005B0438;  // 005B0434 jmp 0x005B0438
    }
    c.eax = 0u;  // 005B0436 xor eax, eax
loc_005B0438:
    Push(c, 0x0u);  // 005B0438 push 0x00
    Push(c, c.eax);  // 005B043A push eax
    Push(c, c.esi);  // 005B043B push esi
    Push(c, 0x0u);  // 005B043C push 0x00
    Push(c, 0x0u);  // 005B043E push 0x00
    Push(c, 0x0u);  // 005B0440 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005B0448);  // 005B0442 call [0x0092216C]
    c.ecx = R32(0x921E54u);  // 005B0448 mov ecx, [0x00921E54]
    c.eax = R32(c.ecx + 0x9E4u);  // 005B044E mov eax, [ecx+0x9E4]
    c.edx = 0u;  // 005B0454 xor edx, edx
    c.esp = c.esp + 0x18u;  // 005B0456 add esp, 0x18
    c.ebx = 0x1u;  // 005B0459 mov ebx, 0x01
    SetLow8(c.edx, (int32_t(c.eax) > int32_t(c.ebx)) ? 1u : 0u);  // 005B0460 setnle dl
    c.eax = c.edx;  // 005B0463 mov eax, edx
    if (c.eax == 0) goto loc_005B06A1;  // 005B0467 jz 0x005B06A1
    c.ecx = c.ecx;  // 005B046D lea ecx, [ecx]
loc_005B0470:
    c.eax = R32(c.ecx + 0x9E4u);  // 005B0470 mov eax, [ecx+0x9E4]
    ua = c.ebx; ub = c.eax;
    c.esi = c.ecx + 0x9DCu;  // 005B0478 lea esi, [ecx+0x9DC]
    if (ua < ub) {  // 005B047E jnb 0x005B0487
        c.eax = R32(c.esi);  // 005B0480 mov eax, [esi]
        c.eax = c.eax + c.ebx * 4;  // 005B0482 lea eax, [eax+ebx*4]
        goto loc_005B049B;  // 005B0485 jmp 0x005B049B
    }
    c.eax = c.ebx + 0x1u;  // 005B0487 lea eax, [ebx+0x01]
    c.ecx = c.eax + 0x3u;  // 005B048A lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 005B048D push ecx
    Push(c, c.eax);  // 005B048E push eax
    c.ecx = c.esi;  // 005B048F mov ecx, esi
    CallAt(c, 0x0045C4A0, 0x005B0496);  // 005B0491 call 0x0045C4A0
    c.edx = R32(c.esi);  // 005B0496 mov edx, [esi]
    c.eax = c.edx + c.ebx * 4;  // 005B0498 lea eax, [edx+ebx*4]
loc_005B049B:
    c.esi = R32(c.eax);  // 005B049B mov esi, [eax]
    c.eax = c.esp + 0x20u;  // 005B049D lea eax, [esp+0x20]
    Push(c, c.esi);  // 005B04A1 push esi
    Push(c, c.eax);  // 005B04A2 push eax
    W32(c.esp + 0x1Cu, c.esi);  // 005B04A3 mov [esp+0x1C], esi
    CallAt(c, R32(0x922AF0u), 0x005B04AD);  // 005B04A7 call [0x00922AF0]
    c.ecx = c.esp + 0x34u;  // 005B04AD lea ecx, [esp+0x34]
    Push(c, c.esi);  // 005B04B1 push esi
    Push(c, c.ecx);  // 005B04B2 push ecx
    CallAt(c, R32(0x922AF8u), 0x005B04B9);  // 005B04B3 call [0x00922AF8]
    c.eax = R32(0x921E54u);  // 005B04B9 mov eax, [0x00921E54]
    c.edx = R32(c.eax + 0xAB0u);  // 005B04BE mov edx, [eax+0xAB0]
    c.esp = c.esp + 0x10u;  // 005B04C4 add esp, 0x10
    c.edx = c.edx + 1u;  // 005B04C7 inc edx
    W32(c.eax + 0xAB0u, c.edx);  // 005B04C8 mov [eax+0xAB0], edx
    c.eax = R32(0x921E54u);  // 005B04CE mov eax, [0x00921E54]
    if (c.eax != 0) {  // 005B04D5 jz 0x005B04DC
        c.edi = c.eax + 0x4u;  // 005B04D7 lea edi, [eax+0x04]
        goto loc_005B04DE;  // 005B04DA jmp 0x005B04DE
    }
    c.edi = 0u;  // 005B04DC xor edi, edi
loc_005B04DE:
    Push(c, c.ecx);  // 005B04DE push ecx
    c.ecx = c.esp;  // 005B04DF mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005B04E1 mov [esp+0x1C], esp
    Push(c, 0x82DCBCu);  // 005B04E5 push 0x82DCBC
    CallAt(c, 0x0011EB50, 0x005B04EF);  // 005B04EA call 0x0011EB50
    Push(c, c.ecx);  // 005B04EF push ecx
    c.eax = c.esp;  // 005B04F0 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 005B04F2 mov [esp+0x20], esp
    W8(c.eax, uint8_t(0x0u));  // 005B04F6 mov byte ptr [eax], 0x00
    Push(c, c.esi);  // 005B04F9 push esi
    Push(c, c.ecx);  // 005B04FA push ecx
    c.eax = c.esp;  // 005B04FB mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 005B04FD mov [esp+0x28], esp
    W32(c.eax, 0x1u);  // 005B0501 mov dword ptr [eax], 0x01
    c.edx = R32(c.edi);  // 005B0507 mov edx, [edi]
    Push(c, c.ecx);  // 005B0509 push ecx
    c.eax = c.esp;  // 005B050A mov eax, esp
    W32(c.eax, c.edx);  // 005B050C mov [eax], edx
    c.eax = c.esp + 0x30u;  // 005B050E lea eax, [esp+0x30]
    W32(c.esp + 0x2Cu, c.esp);  // 005B0512 mov [esp+0x2C], esp
    Push(c, c.eax);  // 005B0516 push eax
    CallAt(c, 0x005A06C0, 0x005B051C);  // 005B0517 call 0x005A06C0
    c.ebp = R32(c.eax);  // 005B051C mov ebp, [eax]
    c.esp = c.esp + 0x18u;  // 005B051E add esp, 0x18
    c.ecx = c.esp + 0x10u;  // 005B0521 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 005B0525 push ecx
    c.ecx = c.esp + 0x18u;  // 005B0526 lea ecx, [esp+0x18]
    CallAt(c, 0x00119B70, 0x005B052F);  // 005B052A call 0x00119B70
    c.edx = c.esp + 0x10u;  // 005B052F lea edx, [esp+0x10]
    Push(c, c.edx);  // 005B0533 push edx
    Push(c, c.ebp);  // 005B0534 push ebp
    W32(c.esp + 0x48u, 0x0u);  // 005B0535 mov dword ptr [esp+0x48], 0x00
    CallAt(c, 0x0011DB20, 0x005B0542);  // 005B053D call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 005B0542 add esp, 0x04
    if (c.eax == 0) {  // 005B0547 jnz 0x005B054E
        c.eax = 0x922E94u;  // 005B0549 mov eax, 0x922E94
    }
    Push(c, 0x6229C1E2u);  // 005B054E push 0x6229C1E2
    c.ecx = c.eax;  // 005B0553 mov ecx, eax
    CallAt(c, 0x00458DA0, 0x005B055A);  // 005B0555 call 0x00458DA0
    c.ecx = c.eax;  // 005B055A mov ecx, eax
    CallAt(c, 0x0011D600, 0x005B0561);  // 005B055C call 0x0011D600
    Push(c, 0x5u);  // 005B0561 push 0x05
    CallAt(c, R32(0x92222Cu), 0x005B0569);  // 005B0563 call [0x0092222C]
    c.edi = R32(0x921E54u);  // 005B0569 mov edi, [0x00921E54]
    c.edi = c.edi + 0xAE0u;  // 005B056F add edi, 0xAE0
    c.esi = c.eax;  // 005B0575 mov esi, eax
    c.eax = R32(c.edi + 0x8u);  // 005B0577 mov eax, [edi+0x08]
    c.esp = c.esp + 0x4u;  // 005B057A add esp, 0x04
    if (c.esi >= c.eax) {  // 005B057F jb 0x005B0590
        c.ecx = c.esi + 0x4u;  // 005B0581 lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 005B0584 push ecx
        c.edx = c.esi + 0x1u;  // 005B0585 lea edx, [esi+0x01]
        Push(c, c.edx);  // 005B0588 push edx
        c.ecx = c.edi;  // 005B0589 mov ecx, edi
        CallAt(c, 0x00015A90, 0x005B0590);  // 005B058B call 0x00015A90
    }
    c.eax = R32(c.edi);  // 005B0590 mov eax, [edi]
    Push(c, c.ebp);  // 005B0592 push ebp
    c.edi = c.eax + c.esi * 4;  // 005B0593 lea edi, [eax+esi*4]
    CallAt(c, 0x0011DB20, 0x005B059B);  // 005B0596 call 0x0011DB20
    c.esi = c.eax;  // 005B059B mov esi, eax
    c.esp = c.esp + 0x4u;  // 005B059D add esp, 0x04
    if (c.esi == 0) {  // 005B05A2 jnz 0x005B05A9
        c.esi = 0x922E94u;  // 005B05A4 mov esi, 0x922E94
    }
    Push(c, 0xAE2893A2u);  // 005B05A9 push 0xAE2893A2
    c.ecx = c.esi;  // 005B05AE mov ecx, esi
    CallAt(c, 0x0011DB70, 0x005B05B5);  // 005B05B0 call 0x0011DB70
    if (c.eax == 0) {  // 005B05B7 jnz 0x005B05C6
        Push(c, c.eax);  // 005B05B9 push eax
        Push(c, 0xAE2893A2u);  // 005B05BA push 0xAE2893A2
        c.ecx = c.esi;  // 005B05BF mov ecx, esi
        CallAt(c, 0x0011EA10, 0x005B05C6);  // 005B05C1 call 0x0011EA10
    }
    c.ecx = R32(c.edi);  // 005B05C6 mov ecx, [edi]
    Push(c, c.ebp);  // 005B05C8 push ebp
    W32(c.eax, c.ecx);  // 005B05C9 mov [eax], ecx
    CallAt(c, 0x0011DB20, 0x005B05D0);  // 005B05CB call 0x0011DB20
    c.esi = c.eax;  // 005B05D0 mov esi, eax
    c.esp = c.esp + 0x4u;  // 005B05D2 add esp, 0x04
    if (c.esi == 0) {  // 005B05D7 jnz 0x005B05DE
        c.esi = 0x922E94u;  // 005B05D9 mov esi, 0x922E94
    }
    Push(c, 0xC44u);  // 005B05DE push 0xC44
    c.ecx = c.esi;  // 005B05E3 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x005B05EA);  // 005B05E5 call 0x0011DB70
    if (c.eax == 0) {  // 005B05EC jnz 0x005B0600
        c.eax = R32(0x922EC0u);  // 005B05EE mov eax, [0x00922EC0]
        Push(c, c.eax);  // 005B05F3 push eax
        Push(c, 0xC44u);  // 005B05F4 push 0xC44
        c.ecx = c.esi;  // 005B05F9 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x005B0600);  // 005B05FB call 0x0011EA10
    }
    Push(c, 0xCu);  // 005B0600 push 0x0C
    W32(c.eax, 0xCu);  // 005B0602 mov dword ptr [eax], 0x0C
    CallAt(c, R32(0x922928u), 0x005B060E);  // 005B0608 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005B060E add esp, 0x04
    if (c.eax != 0) {  // 005B0613 jz 0x005B0627
        W32(c.eax, 0x7F5BA0u);  // 005B0615 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x57CC20u);  // 005B061B mov dword ptr [eax+0x04], 0x57CC20
        W32(c.eax + 0x8u, c.ebp);  // 005B0622 mov [eax+0x08], ebp
        goto loc_005B0629;  // 005B0625 jmp 0x005B0629
    }
    c.eax = 0u;  // 005B0627 xor eax, eax
loc_005B0629:
    Push(c, 0x0u);  // 005B0629 push 0x00
    Push(c, c.eax);  // 005B062B push eax
    Push(c, c.ebp);  // 005B062C push ebp
    Push(c, 0x0u);  // 005B062D push 0x00
    Push(c, 0x0u);  // 005B062F push 0x00
    Push(c, 0x0u);  // 005B0631 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005B0639);  // 005B0633 call [0x0092216C]
    Push(c, 0x3E800000u);  // 005B0639 push 0x3E800000
    CallAt(c, 0x0011E4F0, 0x005B0643);  // 005B063E call 0x0011E4F0
    c.esp = c.esp + 0x1Cu;  // 005B0643 add esp, 0x1C
    if (c.ebx == 0x4u) goto loc_005B065F;  // 005B0649 jz 0x005B065F
    if (c.ebx == 0x7u) goto loc_005B065F;  // 005B064E jz 0x005B065F
    if (c.ebx == 0xEu) goto loc_005B065F;  // 005B0653 jz 0x005B065F
    if (c.ebx == 0x11u) goto loc_005B065F;  // 005B0658 jz 0x005B065F
    if (c.ebx != 0x13u) goto loc_005B067B;  // 005B065D jnz 0x005B067B
loc_005B065F:
    Push(c, 0x3F800000u);  // 005B065F push 0x3F800000
    CallAt(c, R32(0x922230u), 0x005B066A);  // 005B0664 call [0x00922230]
    { uint32_t ea = (uint32_t)(0x83EB20u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 005B066A fadd [0x0083EB20]
    FstpF(c, c.esp);  // 005B0670 fstp [esp]
    CallAt(c, 0x0011E4F0, 0x005B0678);  // 005B0673 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005B0678 add esp, 0x04
loc_005B067B:
    c.ecx = c.esp + 0x10u;  // 005B067B lea ecx, [esp+0x10]
    W32(c.esp + 0x40u, 0xFFFFFFFFu);  // 005B067F mov dword ptr [esp+0x40], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005B068C);  // 005B0687 call 0x0011D640
    c.ecx = R32(0x921E54u);  // 005B068C mov ecx, [0x00921E54]
    c.eax = R32(c.ecx + 0x9E4u);  // 005B0692 mov eax, [ecx+0x9E4]
    c.ebx = c.ebx + 1u;  // 005B0698 inc ebx
    if (int32_t(c.ebx) < int32_t(c.eax)) goto loc_005B0470;  // 005B069B jl 0x005B0470
loc_005B06A1:
    Push(c, 0x41B00000u);  // 005B06A1 push 0x41B00000
    CallAt(c, 0x0011E4F0, 0x005B06AB);  // 005B06A6 call 0x0011E4F0
    c.eax = R32(0x921E54u);  // 005B06AB mov eax, [0x00921E54]
    c.esp = c.esp + 0x4u;  // 005B06B0 add esp, 0x04
    if (c.eax != 0) {  // 005B06B5 jz 0x005B06BC
        c.eax = c.eax + 0x4u;  // 005B06B7 add eax, 0x04
        goto loc_005B06BE;  // 005B06BA jmp 0x005B06BE
    }
    c.eax = 0u;  // 005B06BC xor eax, eax
loc_005B06BE:
    c.esi = R32(c.eax);  // 005B06BE mov esi, [eax]
    Push(c, 0xCu);  // 005B06C0 push 0x0C
    CallAt(c, R32(0x922928u), 0x005B06C8);  // 005B06C2 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005B06C8 add esp, 0x04
    ua = c.eax;
    c.edi = 0x5AADD0u;  // 005B06CD mov edi, 0x5AADD0
    if (ua != 0) {  // 005B06D2 jz 0x005B06E2
        W32(c.eax, 0x7F5BA0u);  // 005B06D4 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, c.edi);  // 005B06DA mov [eax+0x04], edi
        W32(c.eax + 0x8u, c.esi);  // 005B06DD mov [eax+0x08], esi
        goto loc_005B06E4;  // 005B06E0 jmp 0x005B06E4
    }
    c.eax = 0u;  // 005B06E2 xor eax, eax
loc_005B06E4:
    Push(c, 0x0u);  // 005B06E4 push 0x00
    Push(c, c.eax);  // 005B06E6 push eax
    Push(c, c.esi);  // 005B06E7 push esi
    Push(c, 0x0u);  // 005B06E8 push 0x00
    Push(c, 0x0u);  // 005B06EA push 0x00
    Push(c, 0x0u);  // 005B06EC push 0x00
    CallAt(c, R32(0x92216Cu), 0x005B06F4);  // 005B06EE call [0x0092216C]
    c.eax = R32(0x921E54u);  // 005B06F4 mov eax, [0x00921E54]
    c.esp = c.esp + 0x18u;  // 005B06F9 add esp, 0x18
    if (c.eax != 0) {  // 005B06FE jz 0x005B0705
        c.eax = c.eax + 0x4u;  // 005B0700 add eax, 0x04
        goto loc_005B0707;  // 005B0703 jmp 0x005B0707
    }
    c.eax = 0u;  // 005B0705 xor eax, eax
loc_005B0707:
    c.esi = R32(c.eax);  // 005B0707 mov esi, [eax]
    Push(c, 0xCu);  // 005B0709 push 0x0C
    CallAt(c, R32(0x922928u), 0x005B0711);  // 005B070B call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005B0711 add esp, 0x04
    if (c.eax != 0) {  // 005B0716 jz 0x005B072A
        W32(c.eax, 0x7F5BA0u);  // 005B0718 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5ABEC0u);  // 005B071E mov dword ptr [eax+0x04], 0x5ABEC0
        W32(c.eax + 0x8u, c.esi);  // 005B0725 mov [eax+0x08], esi
        goto loc_005B072C;  // 005B0728 jmp 0x005B072C
    }
    c.eax = 0u;  // 005B072A xor eax, eax
loc_005B072C:
    Push(c, 0x0u);  // 005B072C push 0x00
    Push(c, c.eax);  // 005B072E push eax
    Push(c, c.esi);  // 005B072F push esi
    Push(c, 0x0u);  // 005B0730 push 0x00
    Push(c, 0x0u);  // 005B0732 push 0x00
    Push(c, 0x0u);  // 005B0734 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005B073C);  // 005B0736 call [0x0092216C]
    c.eax = R32(0x921E54u);  // 005B073C mov eax, [0x00921E54]
    c.esp = c.esp + 0x18u;  // 005B0741 add esp, 0x18
    if (c.eax != 0) {  // 005B0746 jz 0x005B074D
        c.eax = c.eax + 0x4u;  // 005B0748 add eax, 0x04
        goto loc_005B074F;  // 005B074B jmp 0x005B074F
    }
    c.eax = 0u;  // 005B074D xor eax, eax
loc_005B074F:
    c.esi = R32(c.eax);  // 005B074F mov esi, [eax]
    Push(c, 0xCu);  // 005B0751 push 0x0C
    CallAt(c, R32(0x922928u), 0x005B0759);  // 005B0753 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005B0759 add esp, 0x04
    if (c.eax != 0) {  // 005B075E jz 0x005B0772
        W32(c.eax, 0x7F5BA0u);  // 005B0760 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5ABDE0u);  // 005B0766 mov dword ptr [eax+0x04], 0x5ABDE0
        W32(c.eax + 0x8u, c.esi);  // 005B076D mov [eax+0x08], esi
        goto loc_005B0774;  // 005B0770 jmp 0x005B0774
    }
    c.eax = 0u;  // 005B0772 xor eax, eax
loc_005B0774:
    Push(c, 0x0u);  // 005B0774 push 0x00
    Push(c, c.eax);  // 005B0776 push eax
    Push(c, c.esi);  // 005B0777 push esi
    Push(c, 0x0u);  // 005B0778 push 0x00
    Push(c, 0x0u);  // 005B077A push 0x00
    Push(c, 0x0u);  // 005B077C push 0x00
    CallAt(c, R32(0x92216Cu), 0x005B0784);  // 005B077E call [0x0092216C]
    Push(c, 0x41F00000u);  // 005B0784 push 0x41F00000
    CallAt(c, 0x0011E4F0, 0x005B078E);  // 005B0789 call 0x0011E4F0
    c.eax = R32(0x921E54u);  // 005B078E mov eax, [0x00921E54]
    c.esp = c.esp + 0x1Cu;  // 005B0793 add esp, 0x1C
    if (c.eax != 0) {  // 005B0798 jz 0x005B079F
        c.eax = c.eax + 0x4u;  // 005B079A add eax, 0x04
        goto loc_005B07A1;  // 005B079D jmp 0x005B07A1
    }
    c.eax = 0u;  // 005B079F xor eax, eax
loc_005B07A1:
    c.esi = R32(c.eax);  // 005B07A1 mov esi, [eax]
    Push(c, 0xCu);  // 005B07A3 push 0x0C
    CallAt(c, R32(0x922928u), 0x005B07AB);  // 005B07A5 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005B07AB add esp, 0x04
    if (c.eax != 0) {  // 005B07B0 jz 0x005B07C0
        W32(c.eax, 0x7F5BA0u);  // 005B07B2 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, c.edi);  // 005B07B8 mov [eax+0x04], edi
        W32(c.eax + 0x8u, c.esi);  // 005B07BB mov [eax+0x08], esi
        goto loc_005B07C2;  // 005B07BE jmp 0x005B07C2
    }
    c.eax = 0u;  // 005B07C0 xor eax, eax
loc_005B07C2:
    Push(c, 0x0u);  // 005B07C2 push 0x00
    Push(c, c.eax);  // 005B07C4 push eax
    Push(c, c.esi);  // 005B07C5 push esi
    Push(c, 0x0u);  // 005B07C6 push 0x00
    Push(c, 0x0u);  // 005B07C8 push 0x00
    Push(c, 0x0u);  // 005B07CA push 0x00
    CallAt(c, R32(0x92216Cu), 0x005B07D2);  // 005B07CC call [0x0092216C]
    Push(c, 0x42340000u);  // 005B07D2 push 0x42340000
    CallAt(c, 0x0011E4F0, 0x005B07DC);  // 005B07D7 call 0x0011E4F0
    c.eax = R32(0x921E54u);  // 005B07DC mov eax, [0x00921E54]
    c.esp = c.esp + 0x1Cu;  // 005B07E1 add esp, 0x1C
    if (c.eax != 0) {  // 005B07E6 jz 0x005B07ED
        c.eax = c.eax + 0x4u;  // 005B07E8 add eax, 0x04
        goto loc_005B07EF;  // 005B07EB jmp 0x005B07EF
    }
    c.eax = 0u;  // 005B07ED xor eax, eax
loc_005B07EF:
    c.esi = R32(c.eax);  // 005B07EF mov esi, [eax]
    Push(c, 0xCu);  // 005B07F1 push 0x0C
    CallAt(c, R32(0x922928u), 0x005B07F9);  // 005B07F3 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005B07F9 add esp, 0x04
    if (c.eax != 0) {  // 005B07FE jz 0x005B080E
        W32(c.eax, 0x7F5BA0u);  // 005B0800 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, c.edi);  // 005B0806 mov [eax+0x04], edi
        W32(c.eax + 0x8u, c.esi);  // 005B0809 mov [eax+0x08], esi
        goto loc_005B0810;  // 005B080C jmp 0x005B0810
    }
    c.eax = 0u;  // 005B080E xor eax, eax
loc_005B0810:
    Push(c, 0x0u);  // 005B0810 push 0x00
    Push(c, c.eax);  // 005B0812 push eax
    Push(c, c.esi);  // 005B0813 push esi
    Push(c, 0x0u);  // 005B0814 push 0x00
    Push(c, 0x0u);  // 005B0816 push 0x00
    Push(c, 0x0u);  // 005B0818 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005B0820);  // 005B081A call [0x0092216C]
    c.ecx = R32(c.esp + 0x50u);  // 005B0820 mov ecx, [esp+0x50]
    c.esp = c.esp + 0x18u;  // 005B0824 add esp, 0x18
    c.edi = Pop(c);  // 005B0827 pop edi
    c.esi = Pop(c);  // 005B0828 pop esi
    c.ebp = Pop(c);  // 005B0829 pop ebp
    W32(c.fs_base, c.ecx);  // 005B082A mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005B0831 pop ebx
    c.esp = c.esp + 0x34u;  // 005B0832 add esp, 0x34
    return Ret(c);  // 005B0835 ret
}

// BroLvl_liberator_WaitFramesLoop_5B0B40 (005B0B40): a piece of FUN_005b0ac0 (+0x80); the texts ^5EVENT 4_2: 'Guns Guns' , Ace_Kill_Tail, HINT_NONE, HINT_ACTIVATE; calls ScrCall_SendGameMessageBoldCStr_LIBEATOR, Scr_WaitFrames, BroLvl_liberator_CheckNoLock, Scr_WaitTill, DynArray_Resize, Scr_Wait, BroLvl_liberator_PlayDialogArray, ScriptString_FromText, ScriptString_Release, Scr_WaitTillOutputEnt_LIBEATOR_5B4DA0; the script interface's 0x922588, 0x922928, 0x92216C, 0x9221DC, 0x9221A4, 0x922364, 0x9225B4, 0x9225C0; a loop; an SEH frame
void BroLvl_liberator_WaitFramesLoop_5B0B40(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 005B0B40 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 005B0B46 push 0xFFFFFFFF
    Push(c, 0x34DE8Bu);  // 005B0B48 push 0x34DE8B
    Push(c, c.eax);  // 005B0B4D push eax
    c.eax = R32(0x921E54u);  // 005B0B4E mov eax, [0x00921E54]
    W32(c.fs_base, c.esp);  // 005B0B53 mov fs:[0x00000000], esp
    SetLow8(c.eax, uint32_t(R8(c.eax + 0xB68u)));  // 005B0B5A mov al, byte ptr [eax+0xB68]
    c.esp = c.esp - 0x8u;  // 005B0B60 sub esp, 0x08
    ua = (c.eax & 0xFF);
    Push(c, c.ebp);  // 005B0B65 push ebp
    Push(c, c.esi);  // 005B0B66 push esi
    Push(c, c.edi);  // 005B0B67 push edi
    if (ua != 0) {  // 005B0B68 jz 0x005B0B77
        Push(c, 0x808680u);  // 005B0B6A push 0x808680
        CallAt(c, 0x005B45B0, 0x005B0B74);  // 005B0B6F call 0x005B45B0
        c.esp = c.esp + 0x4u;  // 005B0B74 add esp, 0x04
    }
    c.ecx = R32(0x921E54u);  // 005B0B77 mov ecx, [0x00921E54]
    c.eax = R32(c.ecx + 0xD7Cu);  // 005B0B7D mov eax, [ecx+0xD7C]
    Push(c, c.eax);  // 005B0B83 push eax
    CallAt(c, R32(0x922588u), 0x005B0B8A);  // 005B0B84 call [0x00922588]
    c.ecx = R32(0x921E68u);  // 005B0B8A mov ecx, [0x00921E68]
    c.esp = c.esp + 0x4u;  // 005B0B90 add esp, 0x04
    if (c.eax == c.ecx) goto loc_005B0BBE;  // 005B0B95 jz 0x005B0BBE
loc_005B0B97:
    Push(c, 0x0u);  // 005B0B97 push 0x00
    CallAt(c, 0x0011E540, 0x005B0B9E);  // 005B0B99 call 0x0011E540
    c.edx = R32(0x921E54u);  // 005B0B9E mov edx, [0x00921E54]
    c.eax = R32(c.edx + 0xD7Cu);  // 005B0BA4 mov eax, [edx+0xD7C]
    Push(c, c.eax);  // 005B0BAA push eax
    CallAt(c, R32(0x922588u), 0x005B0BB1);  // 005B0BAB call [0x00922588]
    c.ecx = R32(0x921E68u);  // 005B0BB1 mov ecx, [0x00921E68]
    c.esp = c.esp + 0x8u;  // 005B0BB7 add esp, 0x08
    if (c.eax != c.ecx) goto loc_005B0B97;  // 005B0BBC jnz 0x005B0B97
loc_005B0BBE:
    Push(c, c.ecx);  // 005B0BBE push ecx
    c.eax = c.esp;  // 005B0BBF mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 005B0BC1 mov [esp+0x10], esp
    Push(c, c.ecx);  // 005B0BC5 push ecx
    W8(c.eax, uint8_t(0x0u));  // 005B0BC6 mov byte ptr [eax], 0x00
    c.ecx = R32(0x921E68u);  // 005B0BC9 mov ecx, [0x00921E68]
    c.eax = c.esp;  // 005B0BCF mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005B0BD1 mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 005B0BD5 mov [eax], ecx
    CallAt(c, 0x0056C7F0, 0x005B0BDC);  // 005B0BD7 call 0x0056C7F0
    c.eax = R32(0x921E54u);  // 005B0BDC mov eax, [0x00921E54]
    c.esp = c.esp + 0x8u;  // 005B0BE1 add esp, 0x08
    if (c.eax != 0) {  // 005B0BE6 jz 0x005B0BED
        c.eax = c.eax + 0x4u;  // 005B0BE8 add eax, 0x04
        goto loc_005B0BEF;  // 005B0BEB jmp 0x005B0BEF
    }
    c.eax = 0u;  // 005B0BED xor eax, eax
loc_005B0BEF:
    c.esi = R32(c.eax);  // 005B0BEF mov esi, [eax]
    Push(c, 0xCu);  // 005B0BF1 push 0x0C
    CallAt(c, R32(0x922928u), 0x005B0BF9);  // 005B0BF3 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005B0BF9 add esp, 0x04
    if (c.eax != 0) {  // 005B0BFE jz 0x005B0C12
        W32(c.eax, 0x7F5BA0u);  // 005B0C00 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5B01F0u);  // 005B0C06 mov dword ptr [eax+0x04], 0x5B01F0
        W32(c.eax + 0x8u, c.esi);  // 005B0C0D mov [eax+0x08], esi
        goto loc_005B0C14;  // 005B0C10 jmp 0x005B0C14
    }
    c.eax = 0u;  // 005B0C12 xor eax, eax
loc_005B0C14:
    Push(c, 0x0u);  // 005B0C14 push 0x00
    Push(c, c.eax);  // 005B0C16 push eax
    Push(c, c.esi);  // 005B0C17 push esi
    Push(c, 0x0u);  // 005B0C18 push 0x00
    Push(c, 0x0u);  // 005B0C1A push 0x00
    Push(c, 0x0u);  // 005B0C1C push 0x00
    CallAt(c, R32(0x92216Cu), 0x005B0C24);  // 005B0C1E call [0x0092216C]
    c.eax = R32(0x921E54u);  // 005B0C24 mov eax, [0x00921E54]
    c.esp = c.esp + 0x18u;  // 005B0C29 add esp, 0x18
    if (c.eax != 0) {  // 005B0C2E jz 0x005B0C35
        c.eax = c.eax + 0x4u;  // 005B0C30 add eax, 0x04
        goto loc_005B0C37;  // 005B0C33 jmp 0x005B0C37
    }
    c.eax = 0u;  // 005B0C35 xor eax, eax
loc_005B0C37:
    c.esi = R32(c.eax);  // 005B0C37 mov esi, [eax]
    Push(c, 0xCu);  // 005B0C39 push 0x0C
    CallAt(c, R32(0x922928u), 0x005B0C41);  // 005B0C3B call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005B0C41 add esp, 0x04
    if (c.eax != 0) {  // 005B0C46 jz 0x005B0C5A
        W32(c.eax, 0x7F5BA0u);  // 005B0C48 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x59A2D0u);  // 005B0C4E mov dword ptr [eax+0x04], 0x59A2D0
        W32(c.eax + 0x8u, c.esi);  // 005B0C55 mov [eax+0x08], esi
        goto loc_005B0C5C;  // 005B0C58 jmp 0x005B0C5C
    }
    c.eax = 0u;  // 005B0C5A xor eax, eax
loc_005B0C5C:
    Push(c, 0x0u);  // 005B0C5C push 0x00
    Push(c, c.eax);  // 005B0C5E push eax
    Push(c, c.esi);  // 005B0C5F push esi
    Push(c, 0x0u);  // 005B0C60 push 0x00
    Push(c, 0x0u);  // 005B0C62 push 0x00
    Push(c, 0x0u);  // 005B0C64 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005B0C6C);  // 005B0C66 call [0x0092216C]
    c.eax = R32(0x921E54u);  // 005B0C6C mov eax, [0x00921E54]
    c.esp = c.esp + 0x18u;  // 005B0C71 add esp, 0x18
    if (c.eax != 0) {  // 005B0C76 jz 0x005B0C7D
        c.ecx = c.eax + 0x4u;  // 005B0C78 lea ecx, [eax+0x04]
        goto loc_005B0C7F;  // 005B0C7B jmp 0x005B0C7F
    }
    c.ecx = 0u;  // 005B0C7D xor ecx, ecx
loc_005B0C7F:
    c.edx = R32(c.ecx);  // 005B0C7F mov edx, [ecx]
    c.eax = 0xC3130FECu;  // 005B0C81 mov eax, 0xC3130FEC
    Push(c, c.eax);  // 005B0C86 push eax
    Push(c, c.ecx);  // 005B0C87 push ecx
    c.eax = c.esp;  // 005B0C88 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005B0C8A mov [esp+0x14], esp
    W32(c.eax, c.edx);  // 005B0C8E mov [eax], edx
    CallAt(c, 0x0011E570, 0x005B0C95);  // 005B0C90 call 0x0011E570
    c.eax = R32(0x921E54u);  // 005B0C95 mov eax, [0x00921E54]
    c.esp = c.esp + 0x8u;  // 005B0C9A add esp, 0x08
    if (c.eax != 0) {  // 005B0C9F jz 0x005B0CA6
        c.ebp = c.eax + 0x4u;  // 005B0CA1 lea ebp, [eax+0x04]
        goto loc_005B0CA8;  // 005B0CA4 jmp 0x005B0CA8
    }
    c.ebp = 0u;  // 005B0CA6 xor ebp, ebp
loc_005B0CA8:
    c.esi = c.eax + 0xAE0u;  // 005B0CA8 lea esi, [eax+0xAE0]
    c.eax = R32(c.esi + 0x8u);  // 005B0CAE mov eax, [esi+0x08]
    if (int32_t(c.eax) == 0) {  // 005B0CB3 jnbe 0x005B0CC0
        Push(c, 0x4u);  // 005B0CB5 push 0x04
        Push(c, 0x1u);  // 005B0CB7 push 0x01
        c.ecx = c.esi;  // 005B0CB9 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005B0CC0);  // 005B0CBB call 0x00015A90
    }
    c.edi = R32(c.esi);  // 005B0CC0 mov edi, [esi]
    c.esi = R32(c.ebp);  // 005B0CC2 mov esi, [ebp]
    Push(c, 0x14u);  // 005B0CC5 push 0x14
    CallAt(c, R32(0x922928u), 0x005B0CCD);  // 005B0CC7 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005B0CCD add esp, 0x04
    if (c.eax != 0) {  // 005B0CD2 jz 0x005B0CEF
        W32(c.eax, 0x802434u);  // 005B0CD4 mov dword ptr [eax], 0x802434
        W32(c.eax + 0x4u, 0x59D6E0u);  // 005B0CDA mov dword ptr [eax+0x04], 0x59D6E0
        W32(c.eax + 0x8u, c.esi);  // 005B0CE1 mov [eax+0x08], esi
        c.ecx = R32(c.edi);  // 005B0CE4 mov ecx, [edi]
        W32(c.eax + 0xCu, c.ecx);  // 005B0CE6 mov [eax+0x0C], ecx
        W8(c.eax + 0x10u, uint8_t(0x1u));  // 005B0CE9 mov byte ptr [eax+0x10], 0x01
        goto loc_005B0CF1;  // 005B0CED jmp 0x005B0CF1
    }
    c.eax = 0u;  // 005B0CEF xor eax, eax
loc_005B0CF1:
    Push(c, 0x0u);  // 005B0CF1 push 0x00
    Push(c, c.eax);  // 005B0CF3 push eax
    Push(c, c.esi);  // 005B0CF4 push esi
    Push(c, 0x0u);  // 005B0CF5 push 0x00
    Push(c, 0x0u);  // 005B0CF7 push 0x00
    Push(c, 0x0u);  // 005B0CF9 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005B0D01);  // 005B0CFB call [0x0092216C]
    Push(c, 0x40C00000u);  // 005B0D01 push 0x40C00000
    CallAt(c, 0x0011E4F0, 0x005B0D0B);  // 005B0D06 call 0x0011E4F0
    c.esi = R32(0x921E54u);  // 005B0D0B mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xC9Cu);  // 005B0D11 mov eax, [esi+0xC9C]
    c.esi = c.esi + 0xC94u;  // 005B0D17 add esi, 0xC94
    c.esp = c.esp + 0x1Cu;  // 005B0D1D add esp, 0x1C
    ua = c.eax; ub = 0x1u;
    c.edi = 0xEu;  // 005B0D23 mov edi, 0x0E
    c.ebp = 0x4u;  // 005B0D28 mov ebp, 0x04
    if (ua <= ub) {  // 005B0D2D jnbe 0x005B0D3A
        Push(c, 0x5u);  // 005B0D2F push 0x05
        Push(c, 0x2u);  // 005B0D31 push 0x02
        c.ecx = c.esi;  // 005B0D33 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005B0D3A);  // 005B0D35 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 005B0D3A mov esi, [esi]
    Push(c, c.ecx);  // 005B0D3C push ecx
    c.eax = c.esp;  // 005B0D3D mov eax, esp
    Push(c, c.edi);  // 005B0D3F push edi
    c.esi = c.esi + 0x4u;  // 005B0D40 add esi, 0x04
    c.esi = R32(c.esi);  // 005B0D43 mov esi, [esi]
    Push(c, c.ebp);  // 005B0D45 push ebp
    W8(c.eax, uint8_t(0x1u));  // 005B0D46 mov byte ptr [eax], 0x01
    Push(c, c.ecx);  // 005B0D49 push ecx
    c.eax = c.esp;  // 005B0D4A mov eax, esp
    W32(c.eax, c.esi);  // 005B0D4C mov [eax], esi
    CallAt(c, 0x00593690, 0x005B0D53);  // 005B0D4E call 0x00593690
    c.eax = R32(0x921E54u);  // 005B0D53 mov eax, [0x00921E54]
    c.esp = c.esp + 0x10u;  // 005B0D58 add esp, 0x10
    if (c.eax != 0) {  // 005B0D5D jz 0x005B0D64
        c.ecx = c.eax + 0x4u;  // 005B0D5F lea ecx, [eax+0x04]
        goto loc_005B0D66;  // 005B0D62 jmp 0x005B0D66
    }
    c.ecx = 0u;  // 005B0D64 xor ecx, ecx
loc_005B0D66:
    c.edx = R32(c.ecx);  // 005B0D66 mov edx, [ecx]
    c.eax = 0x37D9ECu;  // 005B0D68 mov eax, 0x37D9EC
    Push(c, c.eax);  // 005B0D6D push eax
    Push(c, c.ecx);  // 005B0D6E push ecx
    c.eax = c.esp;  // 005B0D6F mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005B0D71 mov [esp+0x14], esp
    W32(c.eax, c.edx);  // 005B0D75 mov [eax], edx
    CallAt(c, 0x0011E570, 0x005B0D7C);  // 005B0D77 call 0x0011E570
    Push(c, 0x3F000000u);  // 005B0D7C push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x005B0D86);  // 005B0D81 call 0x0011E4F0
    c.esi = R32(0x921E54u);  // 005B0D86 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xC9Cu);  // 005B0D8C mov eax, [esi+0xC9C]
    c.esi = c.esi + 0xC94u;  // 005B0D92 add esi, 0xC94
    c.esp = c.esp + 0xCu;  // 005B0D98 add esp, 0x0C
    ua = c.eax;
    c.edi = 0x1u;  // 005B0D9D mov edi, 0x01
    c.ebp = 0x5u;  // 005B0DA2 mov ebp, 0x05
    if (int32_t(ua) == 0) {  // 005B0DA7 jnbe 0x005B0DB3
        Push(c, 0x4u);  // 005B0DA9 push 0x04
        Push(c, c.edi);  // 005B0DAB push edi
        c.ecx = c.esi;  // 005B0DAC mov ecx, esi
        CallAt(c, 0x00015A90, 0x005B0DB3);  // 005B0DAE call 0x00015A90
    }
    c.esi = R32(c.esi);  // 005B0DB3 mov esi, [esi]
    c.eax = R32(c.esi);  // 005B0DB5 mov eax, [esi]
    Push(c, c.ecx);  // 005B0DB7 push ecx
    c.ecx = c.esp;  // 005B0DB8 mov ecx, esp
    Push(c, c.edi);  // 005B0DBA push edi
    Push(c, c.ebp);  // 005B0DBB push ebp
    W8(c.ecx, uint8_t(0x1u));  // 005B0DBC mov byte ptr [ecx], 0x01
    Push(c, c.ecx);  // 005B0DBF push ecx
    c.ecx = c.esp;  // 005B0DC0 mov ecx, esp
    W32(c.ecx, c.eax);  // 005B0DC2 mov [ecx], eax
    CallAt(c, 0x00593690, 0x005B0DC9);  // 005B0DC4 call 0x00593690
    Push(c, 0x41200000u);  // 005B0DC9 push 0x41200000
    CallAt(c, 0x0011E4F0, 0x005B0DD3);  // 005B0DCE call 0x0011E4F0
    c.ecx = R32(0x921E54u);  // 005B0DD3 mov ecx, [0x00921E54]
    c.eax = R32(c.ecx + 0x98Cu);  // 005B0DD9 mov eax, [ecx+0x98C]
    c.eax = c.eax - R32(c.ecx + 0xD24u);  // 005B0DDF sub eax, [ecx+0xD24]
    c.esp = c.esp + 0x14u;  // 005B0DE5 add esp, 0x14
    if (int32_t(c.eax) < int32_t(0x5u)) {  // 005B0DEB jnl 0x005B0E30
        c.eax = R32(c.ecx + 0xC9Cu);  // 005B0DED mov eax, [ecx+0xC9C]
        ua = c.eax;
        c.esi = c.ecx + 0xC94u;  // 005B0DF5 lea esi, [ecx+0xC94]
        c.edi = 0x29u;  // 005B0DFB mov edi, 0x29
        c.ebp = 0x4u;  // 005B0E00 mov ebp, 0x04
        if (int32_t(ua) == 0) {  // 005B0E05 jnbe 0x005B0E11
            Push(c, c.ebp);  // 005B0E07 push ebp
            Push(c, 0x1u);  // 005B0E08 push 0x01
            c.ecx = c.esi;  // 005B0E0A mov ecx, esi
            CallAt(c, 0x00015A90, 0x005B0E11);  // 005B0E0C call 0x00015A90
        }
        c.esi = R32(c.esi);  // 005B0E11 mov esi, [esi]
        c.eax = R32(c.esi);  // 005B0E13 mov eax, [esi]
        Push(c, c.ecx);  // 005B0E15 push ecx
        c.ecx = c.esp;  // 005B0E16 mov ecx, esp
        Push(c, c.edi);  // 005B0E18 push edi
        Push(c, c.ebp);  // 005B0E19 push ebp
        W8(c.ecx, uint8_t(0x1u));  // 005B0E1A mov byte ptr [ecx], 0x01
        Push(c, c.ecx);  // 005B0E1D push ecx
        c.ecx = c.esp;  // 005B0E1E mov ecx, esp
        W32(c.ecx, c.eax);  // 005B0E20 mov [ecx], eax
        CallAt(c, 0x00593690, 0x005B0E27);  // 005B0E22 call 0x00593690
        c.ecx = R32(0x921E54u);  // 005B0E27 mov ecx, [0x00921E54]
        c.esp = c.esp + 0x10u;  // 005B0E2D add esp, 0x10
    }
    if (c.ecx != 0) {  // 005B0E32 jz 0x005B0E39
        c.ecx = c.ecx + 0x4u;  // 005B0E34 add ecx, 0x04
        goto loc_005B0E3B;  // 005B0E37 jmp 0x005B0E3B
    }
    c.ecx = 0u;  // 005B0E39 xor ecx, ecx
loc_005B0E3B:
    c.eax = 0xACF0744u;  // 005B0E3B mov eax, 0xACF0744
    Push(c, c.eax);  // 005B0E40 push eax
    Push(c, c.ecx);  // 005B0E41 push ecx
    c.ecx = R32(c.ecx);  // 005B0E42 mov ecx, [ecx]
    c.eax = c.esp;  // 005B0E44 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005B0E46 mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 005B0E4A mov [eax], ecx
    CallAt(c, 0x0011E570, 0x005B0E51);  // 005B0E4C call 0x0011E570
    c.esp = c.esp + 0x8u;  // 005B0E51 add esp, 0x08
    Push(c, 0x808670u);  // 005B0E54 push 0x808670
    c.ecx = c.esp + 0x10u;  // 005B0E59 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x005B0E62);  // 005B0E5D call 0x0011EB50
    c.eax = R32(0x921E68u);  // 005B0E62 mov eax, [0x00921E68]
    Push(c, 0x0u);  // 005B0E67 push 0x00
    Push(c, 0x0u);  // 005B0E69 push 0x00
    Push(c, 0x0u);  // 005B0E6B push 0x00
    c.edx = c.esp + 0x18u;  // 005B0E6D lea edx, [esp+0x18]
    Push(c, c.edx);  // 005B0E71 push edx
    Push(c, c.eax);  // 005B0E72 push eax
    W32(c.esp + 0x30u, 0x0u);  // 005B0E73 mov dword ptr [esp+0x30], 0x00
    CallAt(c, R32(0x9221DCu), 0x005B0E81);  // 005B0E7B call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 005B0E81 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 005B0E84 lea ecx, [esp+0x0C]
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 005B0E88 mov dword ptr [esp+0x1C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005B0E95);  // 005B0E90 call 0x0011D640
    Push(c, 0x3F800000u);  // 005B0E95 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x005B0E9F);  // 005B0E9A call 0x0011E4F0
    c.eax = R32(0x921E54u);  // 005B0E9F mov eax, [0x00921E54]
    c.esp = c.esp + 0x4u;  // 005B0EA4 add esp, 0x04
    if (c.eax != 0) {  // 005B0EA9 jz 0x005B0EB0
        c.eax = c.eax + 0x4u;  // 005B0EAB add eax, 0x04
        goto loc_005B0EB2;  // 005B0EAE jmp 0x005B0EB2
    }
    c.eax = 0u;  // 005B0EB0 xor eax, eax
loc_005B0EB2:
    c.esi = R32(c.eax);  // 005B0EB2 mov esi, [eax]
    Push(c, 0xCu);  // 005B0EB4 push 0x0C
    CallAt(c, R32(0x922928u), 0x005B0EBC);  // 005B0EB6 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005B0EBC add esp, 0x04
    if (c.eax != 0) {  // 005B0EC1 jz 0x005B0ED5
        W32(c.eax, 0x7F5BA0u);  // 005B0EC3 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x583540u);  // 005B0EC9 mov dword ptr [eax+0x04], 0x583540
        W32(c.eax + 0x8u, c.esi);  // 005B0ED0 mov [eax+0x08], esi
        goto loc_005B0ED7;  // 005B0ED3 jmp 0x005B0ED7
    }
    c.eax = 0u;  // 005B0ED5 xor eax, eax
loc_005B0ED7:
    Push(c, 0x0u);  // 005B0ED7 push 0x00
    Push(c, c.eax);  // 005B0ED9 push eax
    Push(c, c.esi);  // 005B0EDA push esi
    Push(c, 0x0u);  // 005B0EDB push 0x00
    Push(c, 0x0u);  // 005B0EDD push 0x00
    Push(c, 0x0u);  // 005B0EDF push 0x00
    CallAt(c, R32(0x92216Cu), 0x005B0EE7);  // 005B0EE1 call [0x0092216C]
    c.ecx = R32(0x921E54u);  // 005B0EE7 mov ecx, [0x00921E54]
    c.esi = R32(c.ecx + 0xBA4u);  // 005B0EED mov esi, [ecx+0xBA4]
    Push(c, 0xCu);  // 005B0EF3 push 0x0C
    CallAt(c, R32(0x922928u), 0x005B0EFB);  // 005B0EF5 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 005B0EFB add esp, 0x1C
    if (c.eax != 0) {  // 005B0F00 jz 0x005B0F14
        W32(c.eax, 0x7F5BA0u);  // 005B0F02 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x58DFE0u);  // 005B0F08 mov dword ptr [eax+0x04], 0x58DFE0
        W32(c.eax + 0x8u, c.esi);  // 005B0F0F mov [eax+0x08], esi
        goto loc_005B0F16;  // 005B0F12 jmp 0x005B0F16
    }
    c.eax = 0u;  // 005B0F14 xor eax, eax
loc_005B0F16:
    Push(c, 0x0u);  // 005B0F16 push 0x00
    Push(c, c.eax);  // 005B0F18 push eax
    Push(c, c.esi);  // 005B0F19 push esi
    Push(c, 0x0u);  // 005B0F1A push 0x00
    Push(c, 0x0u);  // 005B0F1C push 0x00
    Push(c, 0x0u);  // 005B0F1E push 0x00
    CallAt(c, R32(0x92216Cu), 0x005B0F26);  // 005B0F20 call [0x0092216C]
    c.esp = c.esp + 0x14u;  // 005B0F26 add esp, 0x14
    c.eax = c.esp;  // 005B0F29 mov eax, esp
    W8(c.eax, uint8_t(0x0u));  // 005B0F2B mov byte ptr [eax], 0x00
    W32(c.esp + 0x10u, c.esp);  // 005B0F2E mov [esp+0x10], esp
    Push(c, c.ecx);  // 005B0F32 push ecx
    c.eax = c.esp;  // 005B0F33 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005B0F35 mov [esp+0x14], esp
    W32(c.eax, 0x2u);  // 005B0F39 mov dword ptr [eax], 0x02
    Push(c, c.ecx);  // 005B0F3F push ecx
    c.eax = c.esp;  // 005B0F40 mov eax, esp
    W32(c.eax, 0x5u);  // 005B0F42 mov dword ptr [eax], 0x05
    c.esi = R32(0x921E54u);  // 005B0F48 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xC9Cu);  // 005B0F4E mov eax, [esi+0xC9C]
    c.esi = c.esi + 0xC94u;  // 005B0F54 add esi, 0xC94
    c.edi = 0x3u;  // 005B0F5A mov edi, 0x03
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x18u, c.esp);  // 005B0F61 mov [esp+0x18], esp
    if (ua <= ub) {  // 005B0F65 jnbe 0x005B0F72
        Push(c, 0x7u);  // 005B0F67 push 0x07
        Push(c, 0x4u);  // 005B0F69 push 0x04
        c.ecx = c.esi;  // 005B0F6B mov ecx, esi
        CallAt(c, 0x00015A90, 0x005B0F72);  // 005B0F6D call 0x00015A90
    }
    c.esi = R32(c.esi);  // 005B0F72 mov esi, [esi]
    c.edx = R32(c.esi + 0xCu);  // 005B0F74 mov edx, [esi+0x0C]
    Push(c, c.ecx);  // 005B0F77 push ecx
    c.esi = c.esi + 0xCu;  // 005B0F78 add esi, 0x0C
    c.eax = c.esp;  // 005B0F7B mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005B0F7D mov [esp+0x1C], esp
    W32(c.eax, c.edx);  // 005B0F81 mov [eax], edx
    CallAt(c, 0x00593690, 0x005B0F88);  // 005B0F83 call 0x00593690
    c.esp = c.esp + 0xCu;  // 005B0F88 add esp, 0x0C
    c.eax = c.esp;  // 005B0F8B mov eax, esp
    W8(c.eax, uint8_t(0x0u));  // 005B0F8D mov byte ptr [eax], 0x00
    W32(c.esp + 0x10u, c.esp);  // 005B0F90 mov [esp+0x10], esp
    Push(c, c.ecx);  // 005B0F94 push ecx
    c.eax = c.esp;  // 005B0F95 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005B0F97 mov [esp+0x14], esp
    W32(c.eax, c.edi);  // 005B0F9B mov [eax], edi
    Push(c, c.ecx);  // 005B0F9D push ecx
    c.eax = c.esp;  // 005B0F9E mov eax, esp
    W32(c.eax, 0x5u);  // 005B0FA0 mov dword ptr [eax], 0x05
    c.esi = R32(0x921E54u);  // 005B0FA6 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xC9Cu);  // 005B0FAC mov eax, [esi+0xC9C]
    c.esi = c.esi + 0xC94u;  // 005B0FB2 add esi, 0xC94
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x18u, c.esp);  // 005B0FBA mov [esp+0x18], esp
    if (ua <= ub) {  // 005B0FBE jnbe 0x005B0FCB
        Push(c, 0x7u);  // 005B0FC0 push 0x07
        Push(c, 0x4u);  // 005B0FC2 push 0x04
        c.ecx = c.esi;  // 005B0FC4 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005B0FCB);  // 005B0FC6 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 005B0FCB mov esi, [esi]
    Push(c, c.ecx);  // 005B0FCD push ecx
    c.ecx = R32(c.esi + 0xCu);  // 005B0FCE mov ecx, [esi+0x0C]
    c.esi = c.esi + 0xCu;  // 005B0FD1 add esi, 0x0C
    c.eax = c.esp;  // 005B0FD4 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005B0FD6 mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 005B0FDA mov [eax], ecx
    CallAt(c, 0x00593690, 0x005B0FE1);  // 005B0FDC call 0x00593690
    c.eax = R32(0x921E54u);  // 005B0FE1 mov eax, [0x00921E54]
    c.esp = c.esp + 0x10u;  // 005B0FE6 add esp, 0x10
    if (c.eax != 0) {  // 005B0FEB jz 0x005B0FF2
        c.eax = c.eax + 0x4u;  // 005B0FED add eax, 0x04
        goto loc_005B0FF4;  // 005B0FF0 jmp 0x005B0FF4
    }
    c.eax = 0u;  // 005B0FF2 xor eax, eax
loc_005B0FF4:
    c.esi = R32(c.eax);  // 005B0FF4 mov esi, [eax]
    Push(c, 0xCu);  // 005B0FF6 push 0x0C
    CallAt(c, R32(0x922928u), 0x005B0FFE);  // 005B0FF8 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005B0FFE add esp, 0x04
    if (c.eax != 0) {  // 005B1003 jz 0x005B1017
        W32(c.eax, 0x7F5BA0u);  // 005B1005 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x576ED0u);  // 005B100B mov dword ptr [eax+0x04], 0x576ED0
        W32(c.eax + 0x8u, c.esi);  // 005B1012 mov [eax+0x08], esi
        goto loc_005B1019;  // 005B1015 jmp 0x005B1019
    }
    c.eax = 0u;  // 005B1017 xor eax, eax
loc_005B1019:
    Push(c, 0x0u);  // 005B1019 push 0x00
    Push(c, c.eax);  // 005B101B push eax
    Push(c, c.esi);  // 005B101C push esi
    Push(c, 0x0u);  // 005B101D push 0x00
    Push(c, 0x0u);  // 005B101F push 0x00
    Push(c, 0x0u);  // 005B1021 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005B1029);  // 005B1023 call [0x0092216C]
    c.esp = c.esp + 0x14u;  // 005B1029 add esp, 0x14
    c.eax = c.esp;  // 005B102C mov eax, esp
    W8(c.eax, uint8_t(0x0u));  // 005B102E mov byte ptr [eax], 0x00
    W32(c.esp + 0x10u, c.esp);  // 005B1031 mov [esp+0x10], esp
    Push(c, c.ecx);  // 005B1035 push ecx
    c.eax = c.esp;  // 005B1036 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005B1038 mov [esp+0x14], esp
    W32(c.eax, 0x4u);  // 005B103C mov dword ptr [eax], 0x04
    Push(c, c.ecx);  // 005B1042 push ecx
    c.eax = c.esp;  // 005B1043 mov eax, esp
    W32(c.eax, 0x5u);  // 005B1045 mov dword ptr [eax], 0x05
    c.esi = R32(0x921E54u);  // 005B104B mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xC9Cu);  // 005B1051 mov eax, [esi+0xC9C]
    c.esi = c.esi + 0xC94u;  // 005B1057 add esi, 0xC94
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x18u, c.esp);  // 005B105F mov [esp+0x18], esp
    if (ua <= ub) {  // 005B1063 jnbe 0x005B1070
        Push(c, 0x7u);  // 005B1065 push 0x07
        Push(c, 0x4u);  // 005B1067 push 0x04
        c.ecx = c.esi;  // 005B1069 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005B1070);  // 005B106B call 0x00015A90
    }
    c.esi = R32(c.esi);  // 005B1070 mov esi, [esi]
    c.edx = R32(c.esi + 0xCu);  // 005B1072 mov edx, [esi+0x0C]
    Push(c, c.ecx);  // 005B1075 push ecx
    c.esi = c.esi + 0xCu;  // 005B1076 add esi, 0x0C
    c.eax = c.esp;  // 005B1079 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005B107B mov [esp+0x1C], esp
    W32(c.eax, c.edx);  // 005B107F mov [eax], edx
    CallAt(c, 0x00593690, 0x005B1086);  // 005B1081 call 0x00593690
    c.esi = R32(0x921E54u);  // 005B1086 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xC9Cu);  // 005B108C mov eax, [esi+0xC9C]
    c.esi = c.esi + 0xC94u;  // 005B1092 add esi, 0xC94
    c.esp = c.esp + 0x10u;  // 005B1098 add esp, 0x10
    ua = c.eax; ub = 0x4u;
    c.edi = 0x5u;  // 005B109E mov edi, 0x05
    c.ebp = c.edi;  // 005B10A3 mov ebp, edi
    if (ua <= ub) {  // 005B10A5 jnbe 0x005B10B1
        Push(c, 0x8u);  // 005B10A7 push 0x08
        Push(c, c.edi);  // 005B10A9 push edi
        c.ecx = c.esi;  // 005B10AA mov ecx, esi
        CallAt(c, 0x00015A90, 0x005B10B1);  // 005B10AC call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005B10B1 mov eax, [esi]
    Push(c, c.ecx);  // 005B10B3 push ecx
    c.ecx = c.esp;  // 005B10B4 mov ecx, esp
    Push(c, c.edi);  // 005B10B6 push edi
    c.eax = c.eax + 0x10u;  // 005B10B7 add eax, 0x10
    c.eax = R32(c.eax);  // 005B10BA mov eax, [eax]
    Push(c, c.ebp);  // 005B10BC push ebp
    W8(c.ecx, uint8_t(0x1u));  // 005B10BD mov byte ptr [ecx], 0x01
    Push(c, c.ecx);  // 005B10C0 push ecx
    c.ecx = c.esp;  // 005B10C1 mov ecx, esp
    W32(c.ecx, c.eax);  // 005B10C3 mov [ecx], eax
    CallAt(c, 0x00593690, 0x005B10CA);  // 005B10C5 call 0x00593690
    Push(c, 0x3F19999Au);  // 005B10CA push 0x3F19999A
    CallAt(c, 0x0011E4F0, 0x005B10D4);  // 005B10CF call 0x0011E4F0
    c.esi = R32(0x921E54u);  // 005B10D4 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xC9Cu);  // 005B10DA mov eax, [esi+0xC9C]
    c.esi = c.esi + 0xC94u;  // 005B10E0 add esi, 0xC94
    c.esp = c.esp + 0x14u;  // 005B10E6 add esp, 0x14
    ua = c.eax;
    c.edi = 0x6u;  // 005B10EB mov edi, 0x06
    c.ebp = 0x5u;  // 005B10F0 mov ebp, 0x05
    if (int32_t(ua) == 0) {  // 005B10F5 jnbe 0x005B1102
        Push(c, 0x4u);  // 005B10F7 push 0x04
        Push(c, 0x1u);  // 005B10F9 push 0x01
        c.ecx = c.esi;  // 005B10FB mov ecx, esi
        CallAt(c, 0x00015A90, 0x005B1102);  // 005B10FD call 0x00015A90
    }
    c.esi = R32(c.esi);  // 005B1102 mov esi, [esi]
    c.eax = R32(c.esi);  // 005B1104 mov eax, [esi]
    Push(c, c.ecx);  // 005B1106 push ecx
    c.ecx = c.esp;  // 005B1107 mov ecx, esp
    Push(c, c.edi);  // 005B1109 push edi
    Push(c, c.ebp);  // 005B110A push ebp
    W8(c.ecx, uint8_t(0x1u));  // 005B110B mov byte ptr [ecx], 0x01
    Push(c, c.ecx);  // 005B110E push ecx
    c.ecx = c.esp;  // 005B110F mov ecx, esp
    W32(c.ecx, c.eax);  // 005B1111 mov [ecx], eax
    CallAt(c, 0x00593690, 0x005B1118);  // 005B1113 call 0x00593690
    Push(c, 0x3F19999Au);  // 005B1118 push 0x3F19999A
    CallAt(c, 0x0011E4F0, 0x005B1122);  // 005B111D call 0x0011E4F0
    c.esi = R32(0x921E54u);  // 005B1122 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xC9Cu);  // 005B1128 mov eax, [esi+0xC9C]
    c.esi = c.esi + 0xC94u;  // 005B112E add esi, 0xC94
    c.esp = c.esp + 0x14u;  // 005B1134 add esp, 0x14
    ua = c.eax; ub = 0x8u;
    c.edi = 0x7u;  // 005B113A mov edi, 0x07
    c.ebp = 0x5u;  // 005B113F mov ebp, 0x05
    if (ua <= ub) {  // 005B1144 jnbe 0x005B1151
        Push(c, 0xCu);  // 005B1146 push 0x0C
        Push(c, 0x9u);  // 005B1148 push 0x09
        c.ecx = c.esi;  // 005B114A mov ecx, esi
        CallAt(c, 0x00015A90, 0x005B1151);  // 005B114C call 0x00015A90
    }
    c.esi = R32(c.esi);  // 005B1151 mov esi, [esi]
    Push(c, c.ecx);  // 005B1153 push ecx
    c.eax = c.esp;  // 005B1154 mov eax, esp
    Push(c, c.edi);  // 005B1156 push edi
    c.esi = c.esi + 0x20u;  // 005B1157 add esi, 0x20
    c.esi = R32(c.esi);  // 005B115A mov esi, [esi]
    Push(c, c.ebp);  // 005B115C push ebp
    W8(c.eax, uint8_t(0x1u));  // 005B115D mov byte ptr [eax], 0x01
    Push(c, c.ecx);  // 005B1160 push ecx
    c.eax = c.esp;  // 005B1161 mov eax, esp
    W32(c.eax, c.esi);  // 005B1163 mov [eax], esi
    CallAt(c, 0x00593690, 0x005B116A);  // 005B1165 call 0x00593690
    Push(c, 0x3F000000u);  // 005B116A push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x005B1174);  // 005B116F call 0x0011E4F0
    c.esi = R32(0x921E54u);  // 005B1174 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xC9Cu);  // 005B117A mov eax, [esi+0xC9C]
    c.esi = c.esi + 0xC94u;  // 005B1180 add esi, 0xC94
    c.ebp = 0x8u;  // 005B1186 mov ebp, 0x08
    c.esp = c.esp + 0x14u;  // 005B118B add esp, 0x14
    ua = c.eax; ub = c.ebp;
    c.edi = 0xCu;  // 005B1190 mov edi, 0x0C
    if (ua <= ub) {  // 005B1195 jnbe 0x005B11A1
        Push(c, c.edi);  // 005B1197 push edi
        Push(c, 0x9u);  // 005B1198 push 0x09
        c.ecx = c.esi;  // 005B119A mov ecx, esi
        CallAt(c, 0x00015A90, 0x005B11A1);  // 005B119C call 0x00015A90
    }
    c.esi = R32(c.esi);  // 005B11A1 mov esi, [esi]
    Push(c, c.ecx);  // 005B11A3 push ecx
    c.eax = c.esp;  // 005B11A4 mov eax, esp
    Push(c, c.edi);  // 005B11A6 push edi
    c.esi = c.esi + 0x20u;  // 005B11A7 add esi, 0x20
    c.esi = R32(c.esi);  // 005B11AA mov esi, [esi]
    Push(c, c.ebp);  // 005B11AC push ebp
    W8(c.eax, uint8_t(0x1u));  // 005B11AD mov byte ptr [eax], 0x01
    Push(c, c.ecx);  // 005B11B0 push ecx
    c.eax = c.esp;  // 005B11B1 mov eax, esp
    W32(c.eax, c.esi);  // 005B11B3 mov [eax], esi
    CallAt(c, 0x00593690, 0x005B11BA);  // 005B11B5 call 0x00593690
    c.esi = R32(0x921E54u);  // 005B11BA mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xC9Cu);  // 005B11C0 mov eax, [esi+0xC9C]
    c.esi = c.esi + 0xC94u;  // 005B11C6 add esi, 0xC94
    c.esp = c.esp + 0x10u;  // 005B11CC add esp, 0x10
    if (int32_t(c.eax) == 0) {  // 005B11D1 jnbe 0x005B11DE
        Push(c, 0x4u);  // 005B11D3 push 0x04
        Push(c, 0x1u);  // 005B11D5 push 0x01
        c.ecx = c.esi;  // 005B11D7 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005B11DE);  // 005B11D9 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 005B11DE mov esi, [esi]
    c.esi = R32(c.esi);  // 005B11E0 mov esi, [esi]
    Push(c, 0x14u);  // 005B11E2 push 0x14
    CallAt(c, R32(0x922928u), 0x005B11EA);  // 005B11E4 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005B11EA add esp, 0x04
    if (c.eax != 0) {  // 005B11EF jz 0x005B1211
        W32(c.eax, 0x7FFB9Cu);  // 005B11F1 mov dword ptr [eax], 0x7FFB9C
        W32(c.eax + 0x4u, 0x597C00u);  // 005B11F7 mov dword ptr [eax+0x04], 0x597C00
        W32(c.eax + 0x8u, c.esi);  // 005B11FE mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0x5u);  // 005B1201 mov dword ptr [eax+0x0C], 0x05
        W32(c.eax + 0x10u, 0x8u);  // 005B1208 mov dword ptr [eax+0x10], 0x08
        goto loc_005B1213;  // 005B120F jmp 0x005B1213
    }
    c.eax = 0u;  // 005B1211 xor eax, eax
loc_005B1213:
    Push(c, 0x0u);  // 005B1213 push 0x00
    Push(c, c.eax);  // 005B1215 push eax
    Push(c, c.esi);  // 005B1216 push esi
    Push(c, 0x0u);  // 005B1217 push 0x00
    Push(c, 0x0u);  // 005B1219 push 0x00
    Push(c, 0x0u);  // 005B121B push 0x00
    CallAt(c, R32(0x92216Cu), 0x005B1223);  // 005B121D call [0x0092216C]
    c.eax = R32(0x921E54u);  // 005B1223 mov eax, [0x00921E54]
    c.esp = c.esp + 0x18u;  // 005B1228 add esp, 0x18
    if (c.eax != 0) {  // 005B122D jz 0x005B1234
        c.eax = c.eax + 0x4u;  // 005B122F add eax, 0x04
        goto loc_005B1236;  // 005B1232 jmp 0x005B1236
    }
    c.eax = 0u;  // 005B1234 xor eax, eax
loc_005B1236:
    c.eax = R32(c.eax);  // 005B1236 mov eax, [eax]
    Push(c, 0x5E498E48u);  // 005B1238 push 0x5E498E48
    Push(c, c.eax);  // 005B123D push eax
    CallAt(c, R32(0x9221A4u), 0x005B1244);  // 005B123E call [0x009221A4]
    Push(c, 0x3F000000u);  // 005B1244 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x005B124E);  // 005B1249 call 0x0011E4F0
    Push(c, 0xC5E8077Du);  // 005B124E push 0xC5E8077D
    CallAt(c, R32(0x922364u), 0x005B1259);  // 005B1253 call [0x00922364]
    c.esp = c.esp + 0xCu;  // 005B1259 add esp, 0x0C
    c.eax = c.esp;  // 005B125C mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 005B125E mov [esp+0x10], esp
    Push(c, c.ecx);  // 005B1262 push ecx
    W8(c.eax, uint8_t(0x1u));  // 005B1263 mov byte ptr [eax], 0x01
    c.ecx = R32(0x921E68u);  // 005B1266 mov ecx, [0x00921E68]
    c.eax = c.esp;  // 005B126C mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005B126E mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 005B1272 mov [eax], ecx
    CallAt(c, 0x0056C7F0, 0x005B1279);  // 005B1274 call 0x0056C7F0
    c.eax = R32(0x921E54u);  // 005B1279 mov eax, [0x00921E54]
    c.esp = c.esp + 0x8u;  // 005B127E add esp, 0x08
    if (c.eax != 0) {  // 005B1283 jz 0x005B128A
        c.eax = c.eax + 0x4u;  // 005B1285 add eax, 0x04
        goto loc_005B128C;  // 005B1288 jmp 0x005B128C
    }
    c.eax = 0u;  // 005B128A xor eax, eax
loc_005B128C:
    c.esi = R32(c.eax);  // 005B128C mov esi, [eax]
    Push(c, 0xCu);  // 005B128E push 0x0C
    CallAt(c, R32(0x922928u), 0x005B1296);  // 005B1290 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005B1296 add esp, 0x04
    if (c.eax != 0) {  // 005B129B jz 0x005B12AF
        W32(c.eax, 0x7F5BA0u);  // 005B129D mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x575530u);  // 005B12A3 mov dword ptr [eax+0x04], 0x575530
        W32(c.eax + 0x8u, c.esi);  // 005B12AA mov [eax+0x08], esi
        goto loc_005B12B1;  // 005B12AD jmp 0x005B12B1
    }
    c.eax = 0u;  // 005B12AF xor eax, eax
loc_005B12B1:
    Push(c, 0x0u);  // 005B12B1 push 0x00
    Push(c, c.eax);  // 005B12B3 push eax
    Push(c, c.esi);  // 005B12B4 push esi
    Push(c, 0x0u);  // 005B12B5 push 0x00
    Push(c, 0x0u);  // 005B12B7 push 0x00
    Push(c, 0x0u);  // 005B12B9 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005B12C1);  // 005B12BB call [0x0092216C]
    c.eax = R32(0x921E54u);  // 005B12C1 mov eax, [0x00921E54]
    c.esp = c.esp + 0x18u;  // 005B12C6 add esp, 0x18
    if (c.eax != 0) {  // 005B12CB jz 0x005B12D2
        c.ecx = c.eax + 0x4u;  // 005B12CD lea ecx, [eax+0x04]
        goto loc_005B12D4;  // 005B12D0 jmp 0x005B12D4
    }
    c.ecx = 0u;  // 005B12D2 xor ecx, ecx
loc_005B12D4:
    c.edx = R32(c.ecx);  // 005B12D4 mov edx, [ecx]
    c.eax = 0x418CF5Eu;  // 005B12D6 mov eax, 0x418CF5E
    Push(c, c.eax);  // 005B12DB push eax
    Push(c, c.ecx);  // 005B12DC push ecx
    c.eax = c.esp;  // 005B12DD mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005B12DF mov [esp+0x14], esp
    W32(c.eax, c.edx);  // 005B12E3 mov [eax], edx
    CallAt(c, 0x0011E570, 0x005B12EA);  // 005B12E5 call 0x0011E570
    Push(c, 0x2B53C51Bu);  // 005B12EA push 0x2B53C51B
    CallAt(c, R32(0x922364u), 0x005B12F5);  // 005B12EF call [0x00922364]
    c.esp = c.esp + 0xCu;  // 005B12F5 add esp, 0x0C
    Push(c, 0x83B134u);  // 005B12F8 push 0x83B134
    c.ecx = c.esp + 0x10u;  // 005B12FD lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x005B1306);  // 005B1301 call 0x0011EB50
    c.eax = R32(0x921E54u);  // 005B1306 mov eax, [0x00921E54]
    c.eax = R32(c.eax + 0xA64u);  // 005B130B mov eax, [eax+0xA64]
    c.ecx = c.esp + 0xCu;  // 005B1311 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 005B1315 push ecx
    Push(c, c.eax);  // 005B1316 push eax
    W32(c.esp + 0x24u, 0x1u);  // 005B1317 mov dword ptr [esp+0x24], 0x01
    CallAt(c, R32(0x9225B4u), 0x005B1325);  // 005B131F call [0x009225B4]
    c.edi = c.edi | 0xFFFFFFFFu;  // 005B1325 or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x8u;  // 005B1328 add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 005B132B lea ecx, [esp+0x0C]
    W32(c.esp + 0x1Cu, c.edi);  // 005B132F mov [esp+0x1C], edi
    CallAt(c, 0x0011D640, 0x005B1338);  // 005B1333 call 0x0011D640
    c.edx = R32(0x921E54u);  // 005B1338 mov edx, [0x00921E54]
    c.eax = R32(c.edx + 0xA64u);  // 005B133E mov eax, [edx+0xA64]
    Push(c, 0x2B53C51Bu);  // 005B1344 push 0x2B53C51B
    Push(c, c.eax);  // 005B1349 push eax
    CallAt(c, R32(0x9225C0u), 0x005B1350);  // 005B134A call [0x009225C0]
    c.eax = R32(0x921E54u);  // 005B1350 mov eax, [0x00921E54]
    c.eax = R32(c.eax + 0xA64u);  // 005B1355 mov eax, [eax+0xA64]
    Push(c, 0x6D65A05u);  // 005B135B push 0x6D65A05
    Push(c, c.eax);  // 005B1360 push eax
    CallAt(c, R32(0x9221A4u), 0x005B1367);  // 005B1361 call [0x009221A4]
    c.eax = R32(0x921E54u);  // 005B1367 mov eax, [0x00921E54]
    c.esp = c.esp + 0x10u;  // 005B136C add esp, 0x10
    if (c.eax != 0) {  // 005B1371 jz 0x005B1378
        c.eax = c.eax + 0x4u;  // 005B1373 add eax, 0x04
        goto loc_005B137A;  // 005B1376 jmp 0x005B137A
    }
    c.eax = 0u;  // 005B1378 xor eax, eax
loc_005B137A:
    c.esi = R32(c.eax);  // 005B137A mov esi, [eax]
    Push(c, 0xCu);  // 005B137C push 0x0C
    CallAt(c, R32(0x922928u), 0x005B1384);  // 005B137E call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005B1384 add esp, 0x04
    if (c.eax != 0) {  // 005B1389 jz 0x005B139D
        W32(c.eax, 0x7F5BA0u);  // 005B138B mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5ACEA0u);  // 005B1391 mov dword ptr [eax+0x04], 0x5ACEA0
        W32(c.eax + 0x8u, c.esi);  // 005B1398 mov [eax+0x08], esi
        goto loc_005B139F;  // 005B139B jmp 0x005B139F
    }
    c.eax = 0u;  // 005B139D xor eax, eax
loc_005B139F:
    Push(c, 0x0u);  // 005B139F push 0x00
    Push(c, c.eax);  // 005B13A1 push eax
    Push(c, c.esi);  // 005B13A2 push esi
    Push(c, 0x0u);  // 005B13A3 push 0x00
    Push(c, 0x0u);  // 005B13A5 push 0x00
    Push(c, 0x0u);  // 005B13A7 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005B13AF);  // 005B13A9 call [0x0092216C]
    c.eax = R32(0x921E54u);  // 005B13AF mov eax, [0x00921E54]
    c.ecx = R32(0x922EC0u);  // 005B13B4 mov ecx, [0x00922EC0]
    c.esp = c.esp + 0x18u;  // 005B13BA add esp, 0x18
    ua = c.eax;
    W32(c.esp + 0xCu, c.ecx);  // 005B13BF mov [esp+0x0C], ecx
    if (ua != 0) {  // 005B13C3 jz 0x005B13CA
        c.ecx = c.eax + 0x4u;  // 005B13C5 lea ecx, [eax+0x04]
        goto loc_005B13CC;  // 005B13C8 jmp 0x005B13CC
    }
    c.ecx = 0u;  // 005B13CA xor ecx, ecx
loc_005B13CC:
    c.edx = c.esp + 0xCu;  // 005B13CC lea edx, [esp+0x0C]
    Push(c, c.edx);  // 005B13D0 push edx
    c.eax = 0x6DCCBB42u;  // 005B13D1 mov eax, 0x6DCCBB42
    Push(c, c.eax);  // 005B13D6 push eax
    Push(c, c.ecx);  // 005B13D7 push ecx
    c.ecx = R32(c.ecx);  // 005B13D8 mov ecx, [ecx]
    c.eax = c.esp;  // 005B13DA mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005B13DC mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 005B13E0 mov [eax], ecx
    CallAt(c, 0x005B4DA0, 0x005B13E7);  // 005B13E2 call 0x005B4DA0
    c.esp = c.esp + 0xCu;  // 005B13E7 add esp, 0x0C
    Push(c, 0x83B124u);  // 005B13EA push 0x83B124
    c.ecx = c.esp + 0x10u;  // 005B13EF lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x005B13F8);  // 005B13F3 call 0x0011EB50
    c.edx = R32(0x921E54u);  // 005B13F8 mov edx, [0x00921E54]
    c.eax = R32(c.edx + 0xA64u);  // 005B13FE mov eax, [edx+0xA64]
    c.ecx = c.esp + 0xCu;  // 005B1404 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 005B1408 push ecx
    Push(c, c.eax);  // 005B1409 push eax
    W32(c.esp + 0x24u, 0x2u);  // 005B140A mov dword ptr [esp+0x24], 0x02
    CallAt(c, R32(0x9225B4u), 0x005B1418);  // 005B1412 call [0x009225B4]
    c.esp = c.esp + 0x8u;  // 005B1418 add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 005B141B lea ecx, [esp+0x0C]
    W32(c.esp + 0x1Cu, c.edi);  // 005B141F mov [esp+0x1C], edi
    CallAt(c, 0x0011D640, 0x005B1428);  // 005B1423 call 0x0011D640
    c.edx = R32(0x921E54u);  // 005B1428 mov edx, [0x00921E54]
    c.eax = R32(c.edx + 0xA64u);  // 005B142E mov eax, [edx+0xA64]
    Push(c, 0x69E7CC00u);  // 005B1434 push 0x69E7CC00
    Push(c, c.eax);  // 005B1439 push eax
    CallAt(c, R32(0x9225C0u), 0x005B1440);  // 005B143A call [0x009225C0]
    c.eax = R32(0x921E54u);  // 005B1440 mov eax, [0x00921E54]
    c.esp = c.esp + 0x8u;  // 005B1445 add esp, 0x08
    if (c.eax != 0) {  // 005B144A jz 0x005B1451
        c.eax = c.eax + 0x4u;  // 005B144C add eax, 0x04
        goto loc_005B1453;  // 005B144F jmp 0x005B1453
    }
    c.eax = 0u;  // 005B1451 xor eax, eax
loc_005B1453:
    c.esi = R32(c.eax);  // 005B1453 mov esi, [eax]
    Push(c, 0xCu);  // 005B1455 push 0x0C
    CallAt(c, R32(0x922928u), 0x005B145D);  // 005B1457 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005B145D add esp, 0x04
    if (c.eax != 0) {  // 005B1462 jz 0x005B1476
        W32(c.eax, 0x7F5BA0u);  // 005B1464 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x582480u);  // 005B146A mov dword ptr [eax+0x04], 0x582480
        W32(c.eax + 0x8u, c.esi);  // 005B1471 mov [eax+0x08], esi
        goto loc_005B1478;  // 005B1474 jmp 0x005B1478
    }
    c.eax = 0u;  // 005B1476 xor eax, eax
loc_005B1478:
    Push(c, 0x0u);  // 005B1478 push 0x00
    Push(c, c.eax);  // 005B147A push eax
    Push(c, c.esi);  // 005B147B push esi
    Push(c, 0x0u);  // 005B147C push 0x00
    Push(c, 0x0u);  // 005B147E push 0x00
    Push(c, 0x0u);  // 005B1480 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005B1488);  // 005B1482 call [0x0092216C]
    c.eax = R32(0x921E54u);  // 005B1488 mov eax, [0x00921E54]
    c.esp = c.esp + 0x18u;  // 005B148D add esp, 0x18
    if (c.eax != 0) {  // 005B1492 jz 0x005B1499
        c.eax = c.eax + 0x4u;  // 005B1494 add eax, 0x04
        goto loc_005B149B;  // 005B1497 jmp 0x005B149B
    }
    c.eax = 0u;  // 005B1499 xor eax, eax
loc_005B149B:
    c.eax = R32(c.eax);  // 005B149B mov eax, [eax]
    Push(c, 0x5E498E47u);  // 005B149D push 0x5E498E47
    Push(c, c.eax);  // 005B14A2 push eax
    CallAt(c, R32(0x9221A4u), 0x005B14A9);  // 005B14A3 call [0x009221A4]
    Push(c, 0x40A00000u);  // 005B14A9 push 0x40A00000
    CallAt(c, 0x0011E4F0, 0x005B14B3);  // 005B14AE call 0x0011E4F0
    c.esi = R32(0x921E54u);  // 005B14B3 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xC9Cu);  // 005B14B9 mov eax, [esi+0xC9C]
    c.esi = c.esi + 0xC94u;  // 005B14BF add esi, 0xC94
    c.esp = c.esp + 0xCu;  // 005B14C5 add esp, 0x0C
    ua = c.eax;
    c.edi = 0x1u;  // 005B14CA mov edi, 0x01
    c.ebp = 0x6u;  // 005B14CF mov ebp, 0x06
    if (int32_t(ua) == 0) {  // 005B14D4 jnbe 0x005B14E0
        Push(c, 0x4u);  // 005B14D6 push 0x04
        Push(c, c.edi);  // 005B14D8 push edi
        c.ecx = c.esi;  // 005B14D9 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005B14E0);  // 005B14DB call 0x00015A90
    }
    c.esi = R32(c.esi);  // 005B14E0 mov esi, [esi]
    c.eax = R32(c.esi);  // 005B14E2 mov eax, [esi]
    Push(c, c.ecx);  // 005B14E4 push ecx
    c.ecx = c.esp;  // 005B14E5 mov ecx, esp
    Push(c, c.edi);  // 005B14E7 push edi
    Push(c, c.ebp);  // 005B14E8 push ebp
    W8(c.ecx, uint8_t(0x1u));  // 005B14E9 mov byte ptr [ecx], 0x01
    Push(c, c.ecx);  // 005B14EC push ecx
    c.ecx = c.esp;  // 005B14ED mov ecx, esp
    W32(c.ecx, c.eax);  // 005B14EF mov [ecx], eax
    CallAt(c, 0x00593690, 0x005B14F6);  // 005B14F1 call 0x00593690
    c.eax = R32(0x921E54u);  // 005B14F6 mov eax, [0x00921E54]
    c.esp = c.esp + 0x10u;  // 005B14FB add esp, 0x10
    if (c.eax != 0) {  // 005B1500 jz 0x005B1507
        c.ecx = c.eax + 0x4u;  // 005B1502 lea ecx, [eax+0x04]
        goto loc_005B1509;  // 005B1505 jmp 0x005B1509
    }
    c.ecx = 0u;  // 005B1507 xor ecx, ecx
loc_005B1509:
    c.eax = 0x23BC8DBBu;  // 005B1509 mov eax, 0x23BC8DBB
    Push(c, c.eax);  // 005B150E push eax
    Push(c, c.ecx);  // 005B150F push ecx
    c.ecx = R32(c.ecx);  // 005B1510 mov ecx, [ecx]
    c.eax = c.esp;  // 005B1512 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 005B1514 mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 005B1518 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x005B151F);  // 005B151A call 0x0011E570
    c.esi = R32(0x921E54u);  // 005B151F mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xC9Cu);  // 005B1525 mov eax, [esi+0xC9C]
    c.esi = c.esi + 0xC94u;  // 005B152B add esi, 0xC94
    c.esp = c.esp + 0x8u;  // 005B1531 add esp, 0x08
    ua = c.eax;
    c.edi = 0x4u;  // 005B1536 mov edi, 0x04
    c.ebp = 0x6u;  // 005B153B mov ebp, 0x06
    if (int32_t(ua) == 0) {  // 005B1540 jnbe 0x005B154C
        Push(c, c.edi);  // 005B1542 push edi
        Push(c, 0x1u);  // 005B1543 push 0x01
        c.ecx = c.esi;  // 005B1545 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005B154C);  // 005B1547 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 005B154C mov esi, [esi]
    c.eax = R32(c.esi);  // 005B154E mov eax, [esi]
    Push(c, c.ecx);  // 005B1550 push ecx
    c.ecx = c.esp;  // 005B1551 mov ecx, esp
    Push(c, c.edi);  // 005B1553 push edi
    Push(c, c.ebp);  // 005B1554 push ebp
    W8(c.ecx, uint8_t(0x1u));  // 005B1555 mov byte ptr [ecx], 0x01
    Push(c, c.ecx);  // 005B1558 push ecx
    c.ecx = c.esp;  // 005B1559 mov ecx, esp
    W32(c.ecx, c.eax);  // 005B155B mov [ecx], eax
    CallAt(c, 0x00593690, 0x005B1562);  // 005B155D call 0x00593690
    c.eax = R32(0x921E54u);  // 005B1562 mov eax, [0x00921E54]
    c.esp = c.esp + 0x10u;  // 005B1567 add esp, 0x10
    if (c.eax != 0) {  // 005B156C jz 0x005B1573
        c.eax = c.eax + 0x4u;  // 005B156E add eax, 0x04
        goto loc_005B1575;  // 005B1571 jmp 0x005B1575
    }
    c.eax = 0u;  // 005B1573 xor eax, eax
loc_005B1575:
    c.eax = R32(c.eax);  // 005B1575 mov eax, [eax]
    Push(c, 0xC931C9DBu);  // 005B1577 push 0xC931C9DB
    Push(c, c.eax);  // 005B157C push eax
    CallAt(c, R32(0x9221A4u), 0x005B1583);  // 005B157D call [0x009221A4]
    Push(c, 0xC5E8077Du);  // 005B1583 push 0xC5E8077D
    CallAt(c, R32(0x922364u), 0x005B158E);  // 005B1588 call [0x00922364]
    c.esp = c.esp + 0x8u;  // 005B158E add esp, 0x08
    c.eax = c.esp;  // 005B1591 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005B1593 mov [esp+0x14], esp
    W8(c.eax, uint8_t(0x1u));  // 005B1597 mov byte ptr [eax], 0x01
    c.edx = R32(0x921E68u);  // 005B159A mov edx, [0x00921E68]
    Push(c, c.ecx);  // 005B15A0 push ecx
    c.eax = c.esp;  // 005B15A1 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 005B15A3 mov [esp+0x18], esp
    W32(c.eax, c.edx);  // 005B15A7 mov [eax], edx
    CallAt(c, 0x0056C7F0, 0x005B15AE);  // 005B15A9 call 0x0056C7F0
    c.eax = R32(0x921E54u);  // 005B15AE mov eax, [0x00921E54]
    c.esp = c.esp + 0x8u;  // 005B15B3 add esp, 0x08
    if (c.eax != 0) {  // 005B15B8 jz 0x005B15BF
        c.eax = c.eax + 0x4u;  // 005B15BA add eax, 0x04
        goto loc_005B15C1;  // 005B15BD jmp 0x005B15C1
    }
    c.eax = 0u;  // 005B15BF xor eax, eax
loc_005B15C1:
    c.esi = R32(c.eax);  // 005B15C1 mov esi, [eax]
    Push(c, 0xCu);  // 005B15C3 push 0x0C
    CallAt(c, R32(0x922928u), 0x005B15CB);  // 005B15C5 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005B15CB add esp, 0x04
    if (c.eax != 0) {  // 005B15D0 jz 0x005B15E4
        W32(c.eax, 0x7F5BA0u);  // 005B15D2 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5754D0u);  // 005B15D8 mov dword ptr [eax+0x04], 0x5754D0
        W32(c.eax + 0x8u, c.esi);  // 005B15DF mov [eax+0x08], esi
        goto loc_005B15E6;  // 005B15E2 jmp 0x005B15E6
    }
    c.eax = 0u;  // 005B15E4 xor eax, eax
loc_005B15E6:
    Push(c, 0x0u);  // 005B15E6 push 0x00
    Push(c, c.eax);  // 005B15E8 push eax
    Push(c, c.esi);  // 005B15E9 push esi
    Push(c, 0x0u);  // 005B15EA push 0x00
    Push(c, 0x0u);  // 005B15EC push 0x00
    Push(c, 0x0u);  // 005B15EE push 0x00
    CallAt(c, R32(0x92216Cu), 0x005B15F6);  // 005B15F0 call [0x0092216C]
    c.eax = R32(0x921E54u);  // 005B15F6 mov eax, [0x00921E54]
    c.esp = c.esp + 0x18u;  // 005B15FB add esp, 0x18
    if (c.eax != 0) {  // 005B1600 jz 0x005B1607
        c.eax = c.eax + 0x4u;  // 005B1602 add eax, 0x04
        goto loc_005B1609;  // 005B1605 jmp 0x005B1609
    }
    c.eax = 0u;  // 005B1607 xor eax, eax
loc_005B1609:
    c.esi = R32(c.eax);  // 005B1609 mov esi, [eax]
    Push(c, 0xCu);  // 005B160B push 0x0C
    CallAt(c, R32(0x922928u), 0x005B1613);  // 005B160D call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005B1613 add esp, 0x04
    if (c.eax != 0) {  // 005B1618 jz 0x005B162C
        W32(c.eax, 0x7F5BA0u);  // 005B161A mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x567DD0u);  // 005B1620 mov dword ptr [eax+0x04], 0x567DD0
        W32(c.eax + 0x8u, c.esi);  // 005B1627 mov [eax+0x08], esi
        goto loc_005B162E;  // 005B162A jmp 0x005B162E
    }
    c.eax = 0u;  // 005B162C xor eax, eax
loc_005B162E:
    Push(c, 0x0u);  // 005B162E push 0x00
    Push(c, c.eax);  // 005B1630 push eax
    Push(c, c.esi);  // 005B1631 push esi
    Push(c, 0x0u);  // 005B1632 push 0x00
    Push(c, 0x0u);  // 005B1634 push 0x00
    Push(c, 0x0u);  // 005B1636 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005B163E);  // 005B1638 call [0x0092216C]
    c.eax = R32(0x921E54u);  // 005B163E mov eax, [0x00921E54]
    c.esp = c.esp + 0x18u;  // 005B1643 add esp, 0x18
    if (c.eax != 0) {  // 005B1648 jz 0x005B164F
        c.ecx = c.eax + 0x4u;  // 005B164A lea ecx, [eax+0x04]
        goto loc_005B1651;  // 005B164D jmp 0x005B1651
    }
    c.ecx = 0u;  // 005B164F xor ecx, ecx
loc_005B1651:
    c.eax = 0x9573C605u;  // 005B1651 mov eax, 0x9573C605
    Push(c, c.eax);  // 005B1656 push eax
    Push(c, c.ecx);  // 005B1657 push ecx
    c.ecx = R32(c.ecx);  // 005B1658 mov ecx, [ecx]
    c.eax = c.esp;  // 005B165A mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 005B165C mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 005B1660 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x005B1667);  // 005B1662 call 0x0011E570
    c.eax = R32(0x921E54u);  // 005B1667 mov eax, [0x00921E54]
    c.esp = c.esp + 0x8u;  // 005B166C add esp, 0x08
    if (c.eax != 0) {  // 005B1671 jz 0x005B1678
        c.eax = c.eax + 0x4u;  // 005B1673 add eax, 0x04
        goto loc_005B167A;  // 005B1676 jmp 0x005B167A
    }
    c.eax = 0u;  // 005B1678 xor eax, eax
loc_005B167A:
    c.edx = R32(c.eax);  // 005B167A mov edx, [eax]
    Push(c, 0xC931C9D9u);  // 005B167C push 0xC931C9D9
    Push(c, c.edx);  // 005B1681 push edx
    CallAt(c, R32(0x9221A4u), 0x005B1688);  // 005B1682 call [0x009221A4]
    c.ecx = R32(c.esp + 0x1Cu);  // 005B1688 mov ecx, [esp+0x1C]
    c.esp = c.esp + 0x8u;  // 005B168C add esp, 0x08
    c.edi = Pop(c);  // 005B168F pop edi
    c.esi = Pop(c);  // 005B1690 pop esi
    W32(c.fs_base, c.ecx);  // 005B1691 mov fs:[0x00000000], ecx
    c.ebp = Pop(c);  // 005B1698 pop ebp
    c.esp = c.esp + 0x14u;  // 005B1699 add esp, 0x14
    return Ret(c);  // 005B169C ret
}

// BroLvl_liberator_WaitTill_5B1BD0 (005B1BD0): a piece of FUN_005b1a00 (+0x1D0); the texts HINT_ACTIVATE, HINT_NONE, ^2CHECKPOINT 1, checkpoint4; calls Scr_WaitTill, ScriptString_FromText, ScriptString_Release, BroLvl_liberator_CheckNoLock, DynArray_Resize, FUN_005b1a00, BroLvl_liberator_PlayDialogArray, Scr_Wait, ScrCall_SendGameMessageBoldCStr_LIBEATOR, BroLvl_liberator_SaveStats; the script interface's 0x9221A4, 0x922928, 0x92216C, 0x9225C0, 0x9225B4, 0x922564, 0x922568, 0x922320; an SEH frame
void BroLvl_liberator_WaitTill_5B1BD0(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 005B1BD0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 005B1BD6 push 0xFFFFFFFF
    Push(c, 0x34DED1u);  // 005B1BD8 push 0x34DED1
    Push(c, c.eax);  // 005B1BDD push eax
    c.eax = R32(0x921E54u);  // 005B1BDE mov eax, [0x00921E54]
    W32(c.fs_base, c.esp);  // 005B1BE3 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 005B1BEA sub esp, 0x08
    ua = c.eax;
    Push(c, c.ebx);  // 005B1BEF push ebx
    Push(c, c.esi);  // 005B1BF0 push esi
    Push(c, c.edi);  // 005B1BF1 push edi
    if (ua != 0) {  // 005B1BF2 jz 0x005B1BF9
        c.eax = c.eax + 0x4u;  // 005B1BF4 add eax, 0x04
        goto loc_005B1BFB;  // 005B1BF7 jmp 0x005B1BFB
    }
    c.eax = 0u;  // 005B1BF9 xor eax, eax
loc_005B1BFB:
    c.eax = R32(c.eax);  // 005B1BFB mov eax, [eax]
    Push(c, 0xB731ABACu);  // 005B1BFD push 0xB731ABAC
    Push(c, c.eax);  // 005B1C02 push eax
    CallAt(c, R32(0x9221A4u), 0x005B1C09);  // 005B1C03 call [0x009221A4]
    c.eax = R32(0x921E54u);  // 005B1C09 mov eax, [0x00921E54]
    c.eax = R32(c.eax + 0xA40u);  // 005B1C0E mov eax, [eax+0xA40]
    Push(c, 0x6D65A05u);  // 005B1C14 push 0x6D65A05
    Push(c, c.eax);  // 005B1C19 push eax
    CallAt(c, R32(0x9221A4u), 0x005B1C20);  // 005B1C1A call [0x009221A4]
    c.eax = R32(0x921E54u);  // 005B1C20 mov eax, [0x00921E54]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x9F4u)));  // 005B1C25 mov cl, byte ptr [eax+0x9F4]
    c.esp = c.esp + 0x10u;  // 005B1C2B add esp, 0x10
    if ((c.ecx & 0xFF) != 0) goto loc_005B1CE5;  // 005B1C30 jnz 0x005B1CE5
    c.esi = R32(c.eax + 0x4u);  // 005B1C36 mov esi, [eax+0x04]
    Push(c, 0xCu);  // 005B1C39 push 0x0C
    CallAt(c, R32(0x922928u), 0x005B1C41);  // 005B1C3B call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005B1C41 add esp, 0x04
    if (c.eax != 0) {  // 005B1C46 jz 0x005B1C5A
        W32(c.eax, 0x7F5BA0u);  // 005B1C48 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x59FD60u);  // 005B1C4E mov dword ptr [eax+0x04], 0x59FD60
        W32(c.eax + 0x8u, c.esi);  // 005B1C55 mov [eax+0x08], esi
        goto loc_005B1C5C;  // 005B1C58 jmp 0x005B1C5C
    }
    c.eax = 0u;  // 005B1C5A xor eax, eax
loc_005B1C5C:
    Push(c, 0x0u);  // 005B1C5C push 0x00
    Push(c, c.eax);  // 005B1C5E push eax
    Push(c, c.esi);  // 005B1C5F push esi
    Push(c, 0x0u);  // 005B1C60 push 0x00
    Push(c, 0x0u);  // 005B1C62 push 0x00
    Push(c, 0x0u);  // 005B1C64 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005B1C6C);  // 005B1C66 call [0x0092216C]
    c.eax = R32(0x921E54u);  // 005B1C6C mov eax, [0x00921E54]
    c.esp = c.esp + 0x18u;  // 005B1C71 add esp, 0x18
    if (c.eax != 0) {  // 005B1C76 jz 0x005B1C7D
        c.ecx = c.eax + 0x4u;  // 005B1C78 lea ecx, [eax+0x04]
        goto loc_005B1C7F;  // 005B1C7B jmp 0x005B1C7F
    }
    c.ecx = 0u;  // 005B1C7D xor ecx, ecx
loc_005B1C7F:
    c.eax = 0xE0FFAFE0u;  // 005B1C7F mov eax, 0xE0FFAFE0
    Push(c, c.eax);  // 005B1C84 push eax
    Push(c, c.ecx);  // 005B1C85 push ecx
    c.ecx = R32(c.ecx);  // 005B1C86 mov ecx, [ecx]
    c.eax = c.esp;  // 005B1C88 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005B1C8A mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 005B1C8E mov [eax], ecx
    CallAt(c, 0x0011E570, 0x005B1C95);  // 005B1C90 call 0x0011E570
    c.eax = R32(0x921E54u);  // 005B1C95 mov eax, [0x00921E54]
    c.esp = c.esp + 0x8u;  // 005B1C9A add esp, 0x08
    if (c.eax != 0) {  // 005B1C9F jz 0x005B1CA6
        c.eax = c.eax + 0x4u;  // 005B1CA1 add eax, 0x04
        goto loc_005B1CA8;  // 005B1CA4 jmp 0x005B1CA8
    }
    c.eax = 0u;  // 005B1CA6 xor eax, eax
loc_005B1CA8:
    c.esi = R32(c.eax);  // 005B1CA8 mov esi, [eax]
    Push(c, 0xCu);  // 005B1CAA push 0x0C
    CallAt(c, R32(0x922928u), 0x005B1CB2);  // 005B1CAC call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005B1CB2 add esp, 0x04
    if (c.eax != 0) {  // 005B1CB7 jz 0x005B1CCB
        W32(c.eax, 0x7F5BA0u);  // 005B1CB9 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x577B50u);  // 005B1CBF mov dword ptr [eax+0x04], 0x577B50
        W32(c.eax + 0x8u, c.esi);  // 005B1CC6 mov [eax+0x08], esi
        goto loc_005B1CCD;  // 005B1CC9 jmp 0x005B1CCD
    }
    c.eax = 0u;  // 005B1CCB xor eax, eax
loc_005B1CCD:
    Push(c, 0x0u);  // 005B1CCD push 0x00
    Push(c, c.eax);  // 005B1CCF push eax
    Push(c, c.esi);  // 005B1CD0 push esi
    Push(c, 0x0u);  // 005B1CD1 push 0x00
    Push(c, 0x0u);  // 005B1CD3 push 0x00
    Push(c, 0x0u);  // 005B1CD5 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005B1CDD);  // 005B1CD7 call [0x0092216C]
    c.eax = R32(0x921E54u);  // 005B1CDD mov eax, [0x00921E54]
    c.esp = c.esp + 0x18u;  // 005B1CE2 add esp, 0x18
loc_005B1CE5:
    c.eax = R32(c.eax + 0xCD8u);  // 005B1CE5 mov eax, [eax+0xCD8]
    Push(c, 0x6B97CC00u);  // 005B1CEB push 0x6B97CC00
    Push(c, c.eax);  // 005B1CF0 push eax
    CallAt(c, R32(0x9225C0u), 0x005B1CF7);  // 005B1CF1 call [0x009225C0]
    c.esp = c.esp + 0x8u;  // 005B1CF7 add esp, 0x08
    Push(c, 0x83B124u);  // 005B1CFA push 0x83B124
    c.ecx = c.esp + 0x10u;  // 005B1CFF lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x005B1D08);  // 005B1D03 call 0x0011EB50
    c.edx = R32(0x921E54u);  // 005B1D08 mov edx, [0x00921E54]
    c.eax = R32(c.edx + 0xCD8u);  // 005B1D0E mov eax, [edx+0xCD8]
    c.ecx = c.esp + 0xCu;  // 005B1D14 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 005B1D18 push ecx
    Push(c, c.eax);  // 005B1D19 push eax
    W32(c.esp + 0x24u, 0x0u);  // 005B1D1A mov dword ptr [esp+0x24], 0x00
    CallAt(c, R32(0x9225B4u), 0x005B1D28);  // 005B1D22 call [0x009225B4]
    c.esi = c.esi | 0xFFFFFFFFu;  // 005B1D28 or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x8u;  // 005B1D2B add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 005B1D2E lea ecx, [esp+0x0C]
    W32(c.esp + 0x1Cu, c.esi);  // 005B1D32 mov [esp+0x1C], esi
    CallAt(c, 0x0011D640, 0x005B1D3B);  // 005B1D36 call 0x0011D640
    c.edx = R32(0x921E54u);  // 005B1D3B mov edx, [0x00921E54]
    c.eax = R32(c.edx + 0xCD8u);  // 005B1D41 mov eax, [edx+0xCD8]
    Push(c, c.eax);  // 005B1D47 push eax
    CallAt(c, R32(0x922564u), 0x005B1D4E);  // 005B1D48 call [0x00922564]
    c.eax = R32(0x921E54u);  // 005B1D4E mov eax, [0x00921E54]
    c.eax = R32(c.eax + 0xA64u);  // 005B1D53 mov eax, [eax+0xA64]
    Push(c, 0x2B53C51Bu);  // 005B1D59 push 0x2B53C51B
    Push(c, c.eax);  // 005B1D5E push eax
    CallAt(c, R32(0x9225C0u), 0x005B1D65);  // 005B1D5F call [0x009225C0]
    c.esp = c.esp + 0xCu;  // 005B1D65 add esp, 0x0C
    Push(c, 0x83B134u);  // 005B1D68 push 0x83B134
    c.ecx = c.esp + 0x10u;  // 005B1D6D lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x005B1D76);  // 005B1D71 call 0x0011EB50
    c.ecx = R32(0x921E54u);  // 005B1D76 mov ecx, [0x00921E54]
    c.eax = R32(c.ecx + 0xA64u);  // 005B1D7C mov eax, [ecx+0xA64]
    c.edx = c.esp + 0xCu;  // 005B1D82 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 005B1D86 push edx
    Push(c, c.eax);  // 005B1D87 push eax
    W32(c.esp + 0x24u, 0x1u);  // 005B1D88 mov dword ptr [esp+0x24], 0x01
    CallAt(c, R32(0x9225B4u), 0x005B1D96);  // 005B1D90 call [0x009225B4]
    c.esp = c.esp + 0x8u;  // 005B1D96 add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 005B1D99 lea ecx, [esp+0x0C]
    W32(c.esp + 0x1Cu, c.esi);  // 005B1D9D mov [esp+0x1C], esi
    CallAt(c, 0x0011D640, 0x005B1DA6);  // 005B1DA1 call 0x0011D640
    c.eax = R32(0x921E54u);  // 005B1DA6 mov eax, [0x00921E54]
    c.eax = R32(c.eax + 0xA64u);  // 005B1DAB mov eax, [eax+0xA64]
    Push(c, c.eax);  // 005B1DB1 push eax
    CallAt(c, R32(0x922568u), 0x005B1DB8);  // 005B1DB2 call [0x00922568]
    c.eax = R32(0x921E54u);  // 005B1DB8 mov eax, [0x00921E54]
    c.esp = c.esp + 0x4u;  // 005B1DBD add esp, 0x04
    if (c.eax != 0) {  // 005B1DC2 jz 0x005B1DC9
        c.eax = c.eax + 0x4u;  // 005B1DC4 add eax, 0x04
        goto loc_005B1DCB;  // 005B1DC7 jmp 0x005B1DCB
    }
    c.eax = 0u;  // 005B1DC9 xor eax, eax
loc_005B1DCB:
    c.eax = R32(c.eax);  // 005B1DCB mov eax, [eax]
    Push(c, 0x9E36A888u);  // 005B1DCD push 0x9E36A888
    Push(c, c.eax);  // 005B1DD2 push eax
    CallAt(c, R32(0x9221A4u), 0x005B1DD9);  // 005B1DD3 call [0x009221A4]
    c.eax = R32(0x921E54u);  // 005B1DD9 mov eax, [0x00921E54]
    c.esp = c.esp + 0x8u;  // 005B1DDE add esp, 0x08
    if (c.eax != 0) {  // 005B1DE3 jz 0x005B1DEA
        c.eax = c.eax + 0x4u;  // 005B1DE5 add eax, 0x04
        goto loc_005B1DEC;  // 005B1DE8 jmp 0x005B1DEC
    }
    c.eax = 0u;  // 005B1DEA xor eax, eax
loc_005B1DEC:
    c.eax = R32(c.eax);  // 005B1DEC mov eax, [eax]
    Push(c, 0x5E498E4Cu);  // 005B1DEE push 0x5E498E4C
    Push(c, c.eax);  // 005B1DF3 push eax
    CallAt(c, R32(0x9221A4u), 0x005B1DFA);  // 005B1DF4 call [0x009221A4]
    c.esp = c.esp + 0x4u;  // 005B1DFA add esp, 0x04
    c.eax = c.esp;  // 005B1DFD mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 005B1DFF mov [esp+0x10], esp
    Push(c, c.ecx);  // 005B1E03 push ecx
    W8(c.eax, uint8_t(0x1u));  // 005B1E04 mov byte ptr [eax], 0x01
    c.ecx = R32(0x921E68u);  // 005B1E07 mov ecx, [0x00921E68]
    c.eax = c.esp;  // 005B1E0D mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005B1E0F mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 005B1E13 mov [eax], ecx
    CallAt(c, 0x0056C7F0, 0x005B1E1A);  // 005B1E15 call 0x0056C7F0
    c.esi = R32(0x921E54u);  // 005B1E1A mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xD04u);  // 005B1E20 mov eax, [esi+0xD04]
    c.esi = c.esi + 0xCFCu;  // 005B1E26 add esi, 0xCFC
    c.esp = c.esp + 0x8u;  // 005B1E2C add esp, 0x08
    if (c.eax <= 0x2u) {  // 005B1E32 jnbe 0x005B1E3F
        Push(c, 0x6u);  // 005B1E34 push 0x06
        Push(c, 0x3u);  // 005B1E36 push 0x03
        c.ecx = c.esi;  // 005B1E38 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005B1E3F);  // 005B1E3A call 0x00015A90
    }
    c.esi = R32(c.esi);  // 005B1E3F mov esi, [esi]
    c.esi = c.esi + 0x8u;  // 005B1E41 add esi, 0x08
    c.esi = R32(c.esi);  // 005B1E44 mov esi, [esi]
    Push(c, 0xCu);  // 005B1E46 push 0x0C
    CallAt(c, R32(0x922928u), 0x005B1E4E);  // 005B1E48 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005B1E4E add esp, 0x04
    if (c.eax != 0) {  // 005B1E53 jz 0x005B1E67
        W32(c.eax, 0x7F5BA0u);  // 005B1E55 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x57EC40u);  // 005B1E5B mov dword ptr [eax+0x04], 0x57EC40
        W32(c.eax + 0x8u, c.esi);  // 005B1E62 mov [eax+0x08], esi
        goto loc_005B1E69;  // 005B1E65 jmp 0x005B1E69
    }
    c.eax = 0u;  // 005B1E67 xor eax, eax
loc_005B1E69:
    Push(c, 0x0u);  // 005B1E69 push 0x00
    Push(c, c.eax);  // 005B1E6B push eax
    Push(c, c.esi);  // 005B1E6C push esi
    Push(c, 0x0u);  // 005B1E6D push 0x00
    Push(c, 0x0u);  // 005B1E6F push 0x00
    Push(c, 0x0u);  // 005B1E71 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005B1E79);  // 005B1E73 call [0x0092216C]
    c.eax = R32(0x921E54u);  // 005B1E79 mov eax, [0x00921E54]
    c.esp = c.esp + 0x18u;  // 005B1E7E add esp, 0x18
    if (c.eax != 0) {  // 005B1E83 jz 0x005B1E8A
        c.ecx = c.eax + 0x4u;  // 005B1E85 lea ecx, [eax+0x04]
        goto loc_005B1E8C;  // 005B1E88 jmp 0x005B1E8C
    }
    c.ecx = 0u;  // 005B1E8A xor ecx, ecx
loc_005B1E8C:
    c.edx = R32(c.ecx);  // 005B1E8C mov edx, [ecx]
    Push(c, c.ecx);  // 005B1E8E push ecx
    c.eax = c.esp;  // 005B1E8F mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 005B1E91 mov [esp+0x10], esp
    W32(c.eax, c.edx);  // 005B1E95 mov [eax], edx
    CallAt(c, 0x005B1A00, 0x005B1E9C);  // 005B1E97 call 0x005B1A00
    c.eax = R32(0x921E54u);  // 005B1E9C mov eax, [0x00921E54]
    c.esp = c.esp + 0x4u;  // 005B1EA1 add esp, 0x04
    if (c.eax != 0) {  // 005B1EA6 jz 0x005B1EAD
        c.ecx = c.eax + 0x4u;  // 005B1EA8 lea ecx, [eax+0x04]
        goto loc_005B1EAF;  // 005B1EAB jmp 0x005B1EAF
    }
    c.ecx = 0u;  // 005B1EAD xor ecx, ecx
loc_005B1EAF:
    c.eax = 0xB6369017u;  // 005B1EAF mov eax, 0xB6369017
    Push(c, c.eax);  // 005B1EB4 push eax
    Push(c, c.ecx);  // 005B1EB5 push ecx
    c.ecx = R32(c.ecx);  // 005B1EB6 mov ecx, [ecx]
    c.eax = c.esp;  // 005B1EB8 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005B1EBA mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 005B1EBE mov [eax], ecx
    CallAt(c, 0x0011E570, 0x005B1EC5);  // 005B1EC0 call 0x0011E570
    c.eax = R32(0x921E54u);  // 005B1EC5 mov eax, [0x00921E54]
    c.esp = c.esp + 0x8u;  // 005B1ECA add esp, 0x08
    if (c.eax != 0) {  // 005B1ECF jz 0x005B1ED6
        c.eax = c.eax + 0x4u;  // 005B1ED1 add eax, 0x04
        goto loc_005B1ED8;  // 005B1ED4 jmp 0x005B1ED8
    }
    c.eax = 0u;  // 005B1ED6 xor eax, eax
loc_005B1ED8:
    c.esi = R32(c.eax);  // 005B1ED8 mov esi, [eax]
    Push(c, 0xCu);  // 005B1EDA push 0x0C
    CallAt(c, R32(0x922928u), 0x005B1EE2);  // 005B1EDC call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005B1EE2 add esp, 0x04
    if (c.eax != 0) {  // 005B1EE7 jz 0x005B1EFB
        W32(c.eax, 0x7F5BA0u);  // 005B1EE9 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x568C90u);  // 005B1EEF mov dword ptr [eax+0x04], 0x568C90
        W32(c.eax + 0x8u, c.esi);  // 005B1EF6 mov [eax+0x08], esi
        goto loc_005B1EFD;  // 005B1EF9 jmp 0x005B1EFD
    }
    c.eax = 0u;  // 005B1EFB xor eax, eax
loc_005B1EFD:
    Push(c, 0x0u);  // 005B1EFD push 0x00
    Push(c, c.eax);  // 005B1EFF push eax
    Push(c, c.esi);  // 005B1F00 push esi
    Push(c, 0x0u);  // 005B1F01 push 0x00
    Push(c, 0x0u);  // 005B1F03 push 0x00
    Push(c, 0x0u);  // 005B1F05 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005B1F0D);  // 005B1F07 call [0x0092216C]
    c.eax = R32(0x921E54u);  // 005B1F0D mov eax, [0x00921E54]
    c.esp = c.esp + 0x18u;  // 005B1F12 add esp, 0x18
    if (c.eax != 0) {  // 005B1F17 jz 0x005B1F1E
        c.eax = c.eax + 0x4u;  // 005B1F19 add eax, 0x04
        goto loc_005B1F20;  // 005B1F1C jmp 0x005B1F20
    }
    c.eax = 0u;  // 005B1F1E xor eax, eax
loc_005B1F20:
    c.eax = R32(c.eax);  // 005B1F20 mov eax, [eax]
    Push(c, 0x5E498E4Du);  // 005B1F22 push 0x5E498E4D
    Push(c, c.eax);  // 005B1F27 push eax
    CallAt(c, R32(0x9221A4u), 0x005B1F2E);  // 005B1F28 call [0x009221A4]
    c.esi = R32(0x921E54u);  // 005B1F2E mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xC9Cu);  // 005B1F34 mov eax, [esi+0xC9C]
    c.esi = c.esi + 0xC94u;  // 005B1F3A add esi, 0xC94
    c.esp = c.esp + 0x8u;  // 005B1F40 add esp, 0x08
    ua = c.eax;
    c.edi = 0x8u;  // 005B1F45 mov edi, 0x08
    c.ebx = 0x3u;  // 005B1F4A mov ebx, 0x03
    if (int32_t(ua) == 0) {  // 005B1F4F jnbe 0x005B1F5C
        Push(c, 0x4u);  // 005B1F51 push 0x04
        Push(c, 0x1u);  // 005B1F53 push 0x01
        c.ecx = c.esi;  // 005B1F55 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005B1F5C);  // 005B1F57 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 005B1F5C mov esi, [esi]
    c.eax = R32(c.esi);  // 005B1F5E mov eax, [esi]
    Push(c, c.ecx);  // 005B1F60 push ecx
    c.ecx = c.esp;  // 005B1F61 mov ecx, esp
    Push(c, c.edi);  // 005B1F63 push edi
    Push(c, c.ebx);  // 005B1F64 push ebx
    W8(c.ecx, uint8_t(0x1u));  // 005B1F65 mov byte ptr [ecx], 0x01
    Push(c, c.ecx);  // 005B1F68 push ecx
    c.ecx = c.esp;  // 005B1F69 mov ecx, esp
    W32(c.ecx, c.eax);  // 005B1F6B mov [ecx], eax
    CallAt(c, 0x00593690, 0x005B1F72);  // 005B1F6D call 0x00593690
    c.edx = R32(0x921E68u);  // 005B1F72 mov edx, [0x00921E68]
    c.esp = c.esp + 0xCu;  // 005B1F78 add esp, 0x0C
    c.esi = c.esp;  // 005B1F7B mov esi, esp
    c.eax = 0x9u;  // 005B1F7D mov eax, 0x09
    Push(c, c.eax);  // 005B1F82 push eax
    c.ecx = 0x3u;  // 005B1F83 mov ecx, 0x03
    Push(c, c.ecx);  // 005B1F88 push ecx
    Push(c, c.ecx);  // 005B1F89 push ecx
    c.eax = c.esp;  // 005B1F8A mov eax, esp
    W8(c.esi, uint8_t(0x1u));  // 005B1F8C mov byte ptr [esi], 0x01
    W32(c.eax, c.edx);  // 005B1F8F mov [eax], edx
    CallAt(c, 0x00593690, 0x005B1F96);  // 005B1F91 call 0x00593690
    c.esi = R32(0x921E54u);  // 005B1F96 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xC9Cu);  // 005B1F9C mov eax, [esi+0xC9C]
    c.esi = c.esi + 0xC94u;  // 005B1FA2 add esi, 0xC94
    c.esp = c.esp + 0x10u;  // 005B1FA8 add esp, 0x10
    ua = c.eax;
    c.edi = 0x1u;  // 005B1FAD mov edi, 0x01
    c.ebx = 0x7u;  // 005B1FB2 mov ebx, 0x07
    if (int32_t(ua) == 0) {  // 005B1FB7 jnbe 0x005B1FC3
        Push(c, 0x4u);  // 005B1FB9 push 0x04
        Push(c, c.edi);  // 005B1FBB push edi
        c.ecx = c.esi;  // 005B1FBC mov ecx, esi
        CallAt(c, 0x00015A90, 0x005B1FC3);  // 005B1FBE call 0x00015A90
    }
    c.esi = R32(c.esi);  // 005B1FC3 mov esi, [esi]
    c.eax = R32(c.esi);  // 005B1FC5 mov eax, [esi]
    Push(c, c.ecx);  // 005B1FC7 push ecx
    c.ecx = c.esp;  // 005B1FC8 mov ecx, esp
    Push(c, c.edi);  // 005B1FCA push edi
    Push(c, c.ebx);  // 005B1FCB push ebx
    W8(c.ecx, uint8_t(0x1u));  // 005B1FCC mov byte ptr [ecx], 0x01
    Push(c, c.ecx);  // 005B1FCF push ecx
    c.ecx = c.esp;  // 005B1FD0 mov ecx, esp
    W32(c.ecx, c.eax);  // 005B1FD2 mov [ecx], eax
    CallAt(c, 0x00593690, 0x005B1FD9);  // 005B1FD4 call 0x00593690
    c.esi = R32(0x921E54u);  // 005B1FD9 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xC9Cu);  // 005B1FDF mov eax, [esi+0xC9C]
    c.esi = c.esi + 0xC94u;  // 005B1FE5 add esi, 0xC94
    c.esp = c.esp + 0x10u;  // 005B1FEB add esp, 0x10
    ua = c.eax;
    c.edi = 0x5u;  // 005B1FF0 mov edi, 0x05
    c.ebx = 0x3u;  // 005B1FF5 mov ebx, 0x03
    if (int32_t(ua) == 0) {  // 005B1FFA jnbe 0x005B2007
        Push(c, 0x4u);  // 005B1FFC push 0x04
        Push(c, 0x1u);  // 005B1FFE push 0x01
        c.ecx = c.esi;  // 005B2000 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005B2007);  // 005B2002 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 005B2007 mov esi, [esi]
    c.eax = R32(c.esi);  // 005B2009 mov eax, [esi]
    Push(c, c.ecx);  // 005B200B push ecx
    c.ecx = c.esp;  // 005B200C mov ecx, esp
    Push(c, c.edi);  // 005B200E push edi
    Push(c, c.ebx);  // 005B200F push ebx
    W8(c.ecx, uint8_t(0x1u));  // 005B2010 mov byte ptr [ecx], 0x01
    Push(c, c.ecx);  // 005B2013 push ecx
    c.ecx = c.esp;  // 005B2014 mov ecx, esp
    W32(c.ecx, c.eax);  // 005B2016 mov [ecx], eax
    CallAt(c, 0x00593690, 0x005B201D);  // 005B2018 call 0x00593690
    c.eax = R32(0x921E54u);  // 005B201D mov eax, [0x00921E54]
    c.esp = c.esp + 0x10u;  // 005B2022 add esp, 0x10
    if (c.eax != 0) {  // 005B2027 jz 0x005B202E
        c.eax = c.eax + 0x4u;  // 005B2029 add eax, 0x04
        goto loc_005B2030;  // 005B202C jmp 0x005B2030
    }
    c.eax = 0u;  // 005B202E xor eax, eax
loc_005B2030:
    c.esi = R32(c.eax);  // 005B2030 mov esi, [eax]
    Push(c, 0xCu);  // 005B2032 push 0x0C
    CallAt(c, R32(0x922928u), 0x005B203A);  // 005B2034 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005B203A add esp, 0x04
    if (c.eax != 0) {  // 005B203F jz 0x005B2053
        W32(c.eax, 0x7F5BA0u);  // 005B2041 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5773A0u);  // 005B2047 mov dword ptr [eax+0x04], 0x5773A0
        W32(c.eax + 0x8u, c.esi);  // 005B204E mov [eax+0x08], esi
        goto loc_005B2055;  // 005B2051 jmp 0x005B2055
    }
    c.eax = 0u;  // 005B2053 xor eax, eax
loc_005B2055:
    Push(c, 0x0u);  // 005B2055 push 0x00
    Push(c, c.eax);  // 005B2057 push eax
    Push(c, c.esi);  // 005B2058 push esi
    Push(c, 0x0u);  // 005B2059 push 0x00
    Push(c, 0x0u);  // 005B205B push 0x00
    Push(c, 0x0u);  // 005B205D push 0x00
    CallAt(c, R32(0x92216Cu), 0x005B2065);  // 005B205F call [0x0092216C]
    c.esi = R32(0x921E54u);  // 005B2065 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xC9Cu);  // 005B206B mov eax, [esi+0xC9C]
    c.esi = c.esi + 0xC94u;  // 005B2071 add esi, 0xC94
    c.esp = c.esp + 0x18u;  // 005B2077 add esp, 0x18
    ua = c.eax;
    c.edi = 0x6u;  // 005B207C mov edi, 0x06
    c.ebx = 0x3u;  // 005B2081 mov ebx, 0x03
    if (int32_t(ua) == 0) {  // 005B2086 jnbe 0x005B2093
        Push(c, 0x4u);  // 005B2088 push 0x04
        Push(c, 0x1u);  // 005B208A push 0x01
        c.ecx = c.esi;  // 005B208C mov ecx, esi
        CallAt(c, 0x00015A90, 0x005B2093);  // 005B208E call 0x00015A90
    }
    c.esi = R32(c.esi);  // 005B2093 mov esi, [esi]
    c.eax = R32(c.esi);  // 005B2095 mov eax, [esi]
    Push(c, c.ecx);  // 005B2097 push ecx
    c.ecx = c.esp;  // 005B2098 mov ecx, esp
    Push(c, c.edi);  // 005B209A push edi
    Push(c, c.ebx);  // 005B209B push ebx
    W8(c.ecx, uint8_t(0x1u));  // 005B209C mov byte ptr [ecx], 0x01
    Push(c, c.ecx);  // 005B209F push ecx
    c.ecx = c.esp;  // 005B20A0 mov ecx, esp
    W32(c.ecx, c.eax);  // 005B20A2 mov [ecx], eax
    CallAt(c, 0x00593690, 0x005B20A9);  // 005B20A4 call 0x00593690
    c.edx = R32(0x921E54u);  // 005B20A9 mov edx, [0x00921E54]
    Push(c, 0x40000000u);  // 005B20AF push 0x40000000
    W32(c.edx + 0x9F8u, 0x4u);  // 005B20B4 mov dword ptr [edx+0x9F8], 0x04
    CallAt(c, 0x0011E4F0, 0x005B20C3);  // 005B20BE call 0x0011E4F0
    c.eax = R32(0x921E54u);  // 005B20C3 mov eax, [0x00921E54]
    c.esp = c.esp + 0x14u;  // 005B20C8 add esp, 0x14
    if (c.eax != 0) {  // 005B20CD jz 0x005B20D4
        c.ecx = c.eax + 0x4u;  // 005B20CF lea ecx, [eax+0x04]
        goto loc_005B20D6;  // 005B20D2 jmp 0x005B20D6
    }
    c.ecx = 0u;  // 005B20D4 xor ecx, ecx
loc_005B20D6:
    c.eax = 0xC8C84A20u;  // 005B20D6 mov eax, 0xC8C84A20
    Push(c, c.eax);  // 005B20DB push eax
    Push(c, c.ecx);  // 005B20DC push ecx
    c.ecx = R32(c.ecx);  // 005B20DD mov ecx, [ecx]
    c.eax = c.esp;  // 005B20DF mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005B20E1 mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 005B20E5 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x005B20EC);  // 005B20E7 call 0x0011E570
    c.edx = R32(0x921E54u);  // 005B20EC mov edx, [0x00921E54]
    c.ebx = 0x3u;  // 005B20F2 mov ebx, 0x03
    Push(c, 0x42140000u);  // 005B20F7 push 0x42140000
    W32(c.edx + 0x9F8u, c.ebx);  // 005B20FC mov [edx+0x9F8], ebx
    CallAt(c, 0x0011E4F0, 0x005B2107);  // 005B2102 call 0x0011E4F0
    c.eax = R32(0x921E54u);  // 005B2107 mov eax, [0x00921E54]
    c.esp = c.esp + 0xCu;  // 005B210C add esp, 0x0C
    if (c.eax != 0) {  // 005B2111 jz 0x005B2118
        c.eax = c.eax + 0x4u;  // 005B2113 add eax, 0x04
        goto loc_005B211A;  // 005B2116 jmp 0x005B211A
    }
    c.eax = 0u;  // 005B2118 xor eax, eax
loc_005B211A:
    c.esi = R32(c.eax);  // 005B211A mov esi, [eax]
    Push(c, 0xCu);  // 005B211C push 0x0C
    CallAt(c, R32(0x922928u), 0x005B2124);  // 005B211E call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005B2124 add esp, 0x04
    if (c.eax != 0) {  // 005B2129 jz 0x005B213D
        W32(c.eax, 0x7F5BA0u);  // 005B212B mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x597CC0u);  // 005B2131 mov dword ptr [eax+0x04], 0x597CC0
        W32(c.eax + 0x8u, c.esi);  // 005B2138 mov [eax+0x08], esi
        goto loc_005B213F;  // 005B213B jmp 0x005B213F
    }
    c.eax = 0u;  // 005B213D xor eax, eax
loc_005B213F:
    Push(c, 0x0u);  // 005B213F push 0x00
    Push(c, c.eax);  // 005B2141 push eax
    Push(c, c.esi);  // 005B2142 push esi
    Push(c, 0x0u);  // 005B2143 push 0x00
    Push(c, 0x0u);  // 005B2145 push 0x00
    Push(c, 0x0u);  // 005B2147 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005B214F);  // 005B2149 call [0x0092216C]
    Push(c, 0x41700000u);  // 005B214F push 0x41700000
    CallAt(c, 0x0011E4F0, 0x005B2159);  // 005B2154 call 0x0011E4F0
    c.esi = R32(0x921E54u);  // 005B2159 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xC9Cu);  // 005B215F mov eax, [esi+0xC9C]
    c.esi = c.esi + 0xC94u;  // 005B2165 add esi, 0xC94
    c.esp = c.esp + 0x1Cu;  // 005B216B add esp, 0x1C
    ua = c.eax;
    c.edi = 0x12u;  // 005B2170 mov edi, 0x12
    if (int32_t(ua) == 0) {  // 005B2175 jnbe 0x005B2182
        Push(c, 0x4u);  // 005B2177 push 0x04
        Push(c, 0x1u);  // 005B2179 push 0x01
        c.ecx = c.esi;  // 005B217B mov ecx, esi
        CallAt(c, 0x00015A90, 0x005B2182);  // 005B217D call 0x00015A90
    }
    c.esi = R32(c.esi);  // 005B2182 mov esi, [esi]
    c.eax = R32(c.esi);  // 005B2184 mov eax, [esi]
    Push(c, c.ecx);  // 005B2186 push ecx
    c.ecx = c.esp;  // 005B2187 mov ecx, esp
    Push(c, c.edi);  // 005B2189 push edi
    Push(c, c.ebx);  // 005B218A push ebx
    W8(c.ecx, uint8_t(0x1u));  // 005B218B mov byte ptr [ecx], 0x01
    Push(c, c.ecx);  // 005B218E push ecx
    c.ecx = c.esp;  // 005B218F mov ecx, esp
    W32(c.ecx, c.eax);  // 005B2191 mov [ecx], eax
    CallAt(c, 0x00593690, 0x005B2198);  // 005B2193 call 0x00593690
    c.eax = R32(0x921E54u);  // 005B2198 mov eax, [0x00921E54]
    c.esp = c.esp + 0x10u;  // 005B219D add esp, 0x10
    if (c.eax != 0) {  // 005B21A2 jz 0x005B21A9
        c.ecx = c.eax + 0x4u;  // 005B21A4 lea ecx, [eax+0x04]
        goto loc_005B21AB;  // 005B21A7 jmp 0x005B21AB
    }
    c.ecx = 0u;  // 005B21A9 xor ecx, ecx
loc_005B21AB:
    c.eax = 0x1323ABCCu;  // 005B21AB mov eax, 0x1323ABCC
    Push(c, c.eax);  // 005B21B0 push eax
    Push(c, c.ecx);  // 005B21B1 push ecx
    c.ecx = R32(c.ecx);  // 005B21B2 mov ecx, [ecx]
    c.eax = c.esp;  // 005B21B4 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005B21B6 mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 005B21BA mov [eax], ecx
    CallAt(c, 0x0011E570, 0x005B21C1);  // 005B21BC call 0x0011E570
    c.eax = R32(0x921E54u);  // 005B21C1 mov eax, [0x00921E54]
    c.esp = c.esp + 0x8u;  // 005B21C6 add esp, 0x08
    if (c.eax != 0) {  // 005B21CB jz 0x005B21D2
        c.eax = c.eax + 0x4u;  // 005B21CD add eax, 0x04
        goto loc_005B21D4;  // 005B21D0 jmp 0x005B21D4
    }
    c.eax = 0u;  // 005B21D2 xor eax, eax
loc_005B21D4:
    c.esi = R32(c.eax);  // 005B21D4 mov esi, [eax]
    Push(c, 0xCu);  // 005B21D6 push 0x0C
    CallAt(c, R32(0x922928u), 0x005B21DE);  // 005B21D8 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005B21DE add esp, 0x04
    if (c.eax != 0) {  // 005B21E3 jz 0x005B21F7
        W32(c.eax, 0x7F5BA0u);  // 005B21E5 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x568A10u);  // 005B21EB mov dword ptr [eax+0x04], 0x568A10
        W32(c.eax + 0x8u, c.esi);  // 005B21F2 mov [eax+0x08], esi
        goto loc_005B21F9;  // 005B21F5 jmp 0x005B21F9
    }
    c.eax = 0u;  // 005B21F7 xor eax, eax
loc_005B21F9:
    Push(c, 0x0u);  // 005B21F9 push 0x00
    Push(c, c.eax);  // 005B21FB push eax
    Push(c, c.esi);  // 005B21FC push esi
    Push(c, 0x0u);  // 005B21FD push 0x00
    Push(c, 0x0u);  // 005B21FF push 0x00
    Push(c, 0x0u);  // 005B2201 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005B2209);  // 005B2203 call [0x0092216C]
    c.eax = R32(0x921E54u);  // 005B2209 mov eax, [0x00921E54]
    c.esp = c.esp + 0x18u;  // 005B220E add esp, 0x18
    if (c.eax != 0) {  // 005B2213 jz 0x005B221A
        c.eax = c.eax + 0x4u;  // 005B2215 add eax, 0x04
        goto loc_005B221C;  // 005B2218 jmp 0x005B221C
    }
    c.eax = 0u;  // 005B221A xor eax, eax
loc_005B221C:
    c.eax = R32(c.eax);  // 005B221C mov eax, [eax]
    Push(c, 0x90977C12u);  // 005B221E push 0x90977C12
    Push(c, c.eax);  // 005B2223 push eax
    CallAt(c, R32(0x9221A4u), 0x005B222A);  // 005B2224 call [0x009221A4]
    c.eax = R32(0x921E54u);  // 005B222A mov eax, [0x00921E54]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0xB68u)));  // 005B222F mov cl, byte ptr [eax+0xB68]
    c.esp = c.esp + 0x8u;  // 005B2235 add esp, 0x08
    if ((c.ecx & 0xFF) != 0) {  // 005B223A jz 0x005B224E
        Push(c, 0x80869Cu);  // 005B223C push 0x80869C
        CallAt(c, 0x005B45B0, 0x005B2246);  // 005B2241 call 0x005B45B0
        c.eax = R32(0x921E54u);  // 005B2246 mov eax, [0x00921E54]
        c.esp = c.esp + 0x4u;  // 005B224B add esp, 0x04
    }
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0xDB0u)));  // 005B224E mov cl, byte ptr [eax+0xDB0]
    if ((c.ecx & 0xFF) != 0) goto loc_005B22AC;  // 005B2256 jnz 0x005B22AC
    c.edx = R32(c.eax + 0x4u);  // 005B2258 mov edx, [eax+0x04]
    Push(c, c.ecx);  // 005B225B push ecx
    c.ecx = c.esp;  // 005B225C mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 005B225E mov [esp+0x10], esp
    W32(c.ecx, c.edx);  // 005B2262 mov [ecx], edx
    CallAt(c, 0x0057F850, 0x005B2269);  // 005B2264 call 0x0057F850
    c.esp = c.esp + 0x4u;  // 005B2269 add esp, 0x04
    Push(c, 0x804B50u);  // 005B226C push 0x804B50
    c.ecx = c.esp + 0x14u;  // 005B2271 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005B227A);  // 005B2275 call 0x0011EB50
    c.eax = R32(c.esp + 0x10u);  // 005B227A mov eax, [esp+0x10]
    ua = c.eax;
    W32(c.esp + 0x1Cu, 0x2u);  // 005B2280 mov dword ptr [esp+0x1C], 0x02
    if (ua != 0) {  // 005B2288 jz 0x005B228F
        c.eax = c.eax + 0x6u;  // 005B228A add eax, 0x06
        goto loc_005B2291;  // 005B228D jmp 0x005B2291
    }
    c.eax = 0u;  // 005B228F xor eax, eax
loc_005B2291:
    Push(c, c.eax);  // 005B2291 push eax
    CallAt(c, R32(0x922320u), 0x005B2298);  // 005B2292 call [0x00922320]
    c.esp = c.esp + 0x4u;  // 005B2298 add esp, 0x04
    c.ecx = c.esp + 0x10u;  // 005B229B lea ecx, [esp+0x10]
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 005B229F mov dword ptr [esp+0x1C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005B22AC);  // 005B22A7 call 0x0011D640
loc_005B22AC:
    c.ecx = R32(c.esp + 0x14u);  // 005B22AC mov ecx, [esp+0x14]
    c.edi = Pop(c);  // 005B22B0 pop edi
    c.esi = Pop(c);  // 005B22B1 pop esi
    W32(c.fs_base, c.ecx);  // 005B22B2 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005B22B9 pop ebx
    c.esp = c.esp + 0x14u;  // 005B22BA add esp, 0x14
    return Ret(c);  // 005B22BD ret
}

// BroLvl_liberator_GeneratorUse_WaitLoop_5B22C0 (005B22C0): the texts HINT_NONE, script_origin, liberator_generator_ground, HINT_ACTIVATE, cl_disable_ads, Flak_Hit; calls ScriptString_FromText, ScriptString_Release, Scr_Wait, BroLvl_liberator_CheckNoLock, BroLvl_libeator_PlayDialogArray_DynArray_Resize, Scr_WaitTill, BroLvl_liberator_SetupBombTargets, DynArray_Resize, BroLvl_liberator_PlayDialogArray; the script interface's 0x9221A4, 0x9225C0, 0x922568, 0x9225B4, 0x9222F0, 0x9221DC, 0x9221F8, 0x922928, 0x92216C, 0x922564, 0x9222E8, 0x9227FC, 0x922188; a loop; an SEH frame
void BroLvl_liberator_GeneratorUse_WaitLoop_5B22C0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 005B22C0 mov eax, fs:[0x00000000]
    SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 005B22C6 mov dl, byte ptr [0x00922ED0]
    Push(c, 0xFFFFFFFFu);  // 005B22CC push 0xFFFFFFFF
    Push(c, 0x34DF1Bu);  // 005B22CE push 0x34DF1B
    Push(c, c.eax);  // 005B22D3 push eax
    c.eax = R32(0x921E54u);  // 005B22D4 mov eax, [0x00921E54]
    W32(c.fs_base, c.esp);  // 005B22D9 mov fs:[0x00000000], esp
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0xDB0u)));  // 005B22E0 mov cl, byte ptr [eax+0xDB0]
    c.esp = c.esp - 0x10u;  // 005B22E6 sub esp, 0x10
    ua = (c.ecx & 0xFF); ub = (c.edx & 0xFF);
    Push(c, c.ebp);  // 005B22EB push ebp
    Push(c, c.esi);  // 005B22EC push esi
    Push(c, c.edi);  // 005B22ED push edi
    if (ua != ub) {  // 005B22EE jz 0x005B22F8
        if ((c.ecx & 0xFF) != 0) goto loc_005B2C8E;  // 005B22F2 jnz 0x005B2C8E
    }
    c.eax = R32(c.eax + 0x4u);  // 005B22F8 mov eax, [eax+0x04]
    Push(c, 0x7D1E69EDu);  // 005B22FB push 0x7D1E69ED
    Push(c, c.eax);  // 005B2300 push eax
    CallAt(c, R32(0x9221A4u), 0x005B2307);  // 005B2301 call [0x009221A4]
    c.eax = R32(0x921E54u);  // 005B2307 mov eax, [0x00921E54]
    c.eax = R32(c.eax + 0xA64u);  // 005B230C mov eax, [eax+0xA64]
    Push(c, 0x6D65A05u);  // 005B2312 push 0x6D65A05
    Push(c, c.eax);  // 005B2317 push eax
    CallAt(c, R32(0x9221A4u), 0x005B231E);  // 005B2318 call [0x009221A4]
    c.ecx = R32(0x921E54u);  // 005B231E mov ecx, [0x00921E54]
    c.eax = R32(c.ecx + 0xA64u);  // 005B2324 mov eax, [ecx+0xA64]
    Push(c, 0x2B53C51Bu);  // 005B232A push 0x2B53C51B
    Push(c, c.eax);  // 005B232F push eax
    CallAt(c, R32(0x9225C0u), 0x005B2336);  // 005B2330 call [0x009225C0]
    c.edx = R32(0x921E54u);  // 005B2336 mov edx, [0x00921E54]
    c.eax = R32(c.edx + 0xA64u);  // 005B233C mov eax, [edx+0xA64]
    Push(c, c.eax);  // 005B2342 push eax
    CallAt(c, R32(0x922568u), 0x005B2349);  // 005B2343 call [0x00922568]
    c.esp = c.esp + 0x1Cu;  // 005B2349 add esp, 0x1C
    Push(c, 0x83B134u);  // 005B234C push 0x83B134
    c.ecx = c.esp + 0x10u;  // 005B2351 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x005B235A);  // 005B2355 call 0x0011EB50
    c.eax = R32(0x921E54u);  // 005B235A mov eax, [0x00921E54]
    c.eax = R32(c.eax + 0xA64u);  // 005B235F mov eax, [eax+0xA64]
    c.ecx = c.esp + 0xCu;  // 005B2365 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 005B2369 push ecx
    Push(c, c.eax);  // 005B236A push eax
    W32(c.esp + 0x2Cu, 0x0u);  // 005B236B mov dword ptr [esp+0x2C], 0x00
    CallAt(c, R32(0x9225B4u), 0x005B2379);  // 005B2373 call [0x009225B4]
    c.edi = c.edi | 0xFFFFFFFFu;  // 005B2379 or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x8u;  // 005B237C add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 005B237F lea ecx, [esp+0x0C]
    W32(c.esp + 0x24u, c.edi);  // 005B2383 mov [esp+0x24], edi
    CallAt(c, 0x0011D640, 0x005B238C);  // 005B2387 call 0x0011D640
    c.edx = R32(0x921E54u);  // 005B238C mov edx, [0x00921E54]
    c.eax = R32(c.edx + 0xA6Cu);  // 005B2392 mov eax, [edx+0xA6C]
    Push(c, 0x6D65A05u);  // 005B2398 push 0x6D65A05
    Push(c, c.eax);  // 005B239D push eax
    CallAt(c, R32(0x9221A4u), 0x005B23A4);  // 005B239E call [0x009221A4]
    c.eax = R32(0x921E54u);  // 005B23A4 mov eax, [0x00921E54]
    c.eax = R32(c.eax + 0xA6Cu);  // 005B23A9 mov eax, [eax+0xA6C]
    Push(c, 0x2B53C51Bu);  // 005B23AF push 0x2B53C51B
    Push(c, c.eax);  // 005B23B4 push eax
    CallAt(c, R32(0x9225C0u), 0x005B23BB);  // 005B23B5 call [0x009225C0]
    c.ecx = R32(0x921E54u);  // 005B23BB mov ecx, [0x00921E54]
    c.eax = R32(c.ecx + 0xA6Cu);  // 005B23C1 mov eax, [ecx+0xA6C]
    Push(c, c.eax);  // 005B23C7 push eax
    CallAt(c, R32(0x922568u), 0x005B23CE);  // 005B23C8 call [0x00922568]
    c.esp = c.esp + 0x14u;  // 005B23CE add esp, 0x14
    Push(c, 0x83B134u);  // 005B23D1 push 0x83B134
    c.ecx = c.esp + 0x10u;  // 005B23D6 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x005B23DF);  // 005B23DA call 0x0011EB50
    c.edx = R32(0x921E54u);  // 005B23DF mov edx, [0x00921E54]
    c.eax = R32(c.edx + 0xA6Cu);  // 005B23E5 mov eax, [edx+0xA6C]
    c.ecx = c.esp + 0xCu;  // 005B23EB lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 005B23EF push ecx
    c.ebp = 0x1u;  // 005B23F0 mov ebp, 0x01
    Push(c, c.eax);  // 005B23F5 push eax
    W32(c.esp + 0x2Cu, c.ebp);  // 005B23F6 mov [esp+0x2C], ebp
    CallAt(c, R32(0x9225B4u), 0x005B2400);  // 005B23FA call [0x009225B4]
    c.esp = c.esp + 0x8u;  // 005B2400 add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 005B2403 lea ecx, [esp+0x0C]
    W32(c.esp + 0x24u, c.edi);  // 005B2407 mov [esp+0x24], edi
    CallAt(c, 0x0011D640, 0x005B2410);  // 005B240B call 0x0011D640
    c.edx = R32(0x921E54u);  // 005B2410 mov edx, [0x00921E54]
    c.eax = R32(c.edx + 0xA40u);  // 005B2416 mov eax, [edx+0xA40]
    Push(c, 0x6D65A05u);  // 005B241C push 0x6D65A05
    Push(c, c.eax);  // 005B2421 push eax
    CallAt(c, R32(0x9221A4u), 0x005B2428);  // 005B2422 call [0x009221A4]
    c.eax = R32(0x921E54u);  // 005B2428 mov eax, [0x00921E54]
    c.eax = R32(c.eax + 0xA40u);  // 005B242D mov eax, [eax+0xA40]
    Push(c, 0x2B53C51Bu);  // 005B2433 push 0x2B53C51B
    Push(c, c.eax);  // 005B2438 push eax
    CallAt(c, R32(0x9225C0u), 0x005B243F);  // 005B2439 call [0x009225C0]
    c.esp = c.esp + 0x10u;  // 005B243F add esp, 0x10
    Push(c, 0x83B134u);  // 005B2442 push 0x83B134
    c.ecx = c.esp + 0x10u;  // 005B2447 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x005B2450);  // 005B244B call 0x0011EB50
    c.ecx = R32(0x921E54u);  // 005B2450 mov ecx, [0x00921E54]
    c.eax = R32(c.ecx + 0xA40u);  // 005B2456 mov eax, [ecx+0xA40]
    c.edx = c.esp + 0xCu;  // 005B245C lea edx, [esp+0x0C]
    Push(c, c.edx);  // 005B2460 push edx
    Push(c, c.eax);  // 005B2461 push eax
    W32(c.esp + 0x2Cu, 0x2u);  // 005B2462 mov dword ptr [esp+0x2C], 0x02
    CallAt(c, R32(0x9225B4u), 0x005B2470);  // 005B246A call [0x009225B4]
    c.esp = c.esp + 0x8u;  // 005B2470 add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 005B2473 lea ecx, [esp+0x0C]
    W32(c.esp + 0x24u, c.edi);  // 005B2477 mov [esp+0x24], edi
    CallAt(c, 0x0011D640, 0x005B2480);  // 005B247B call 0x0011D640
    c.ecx = R32(0x921E54u);  // 005B2480 mov ecx, [0x00921E54]
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0xB28u)));  // 005B2486 mov al, byte ptr [ecx+0xB28]
    if ((c.eax & 0xFF) != 0) goto loc_005B258D;  // 005B248E jnz 0x005B258D
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0xB68u)));  // 005B2494 mov al, byte ptr [ecx+0xB68]
    if ((c.eax & 0xFF) != 0) goto loc_005B258D;  // 005B249C jnz 0x005B258D
    Push(c, 0x83AB88u);  // 005B24A2 push 0x83AB88
    c.ecx = c.esp + 0x10u;  // 005B24A7 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x005B24B0);  // 005B24AB call 0x0011EB50
    c.ecx = R32(0x921E54u);  // 005B24B0 mov ecx, [0x00921E54]
    c.ecx = R32(c.ecx + 0xCD0u);  // 005B24B6 mov ecx, [ecx+0xCD0]
    c.xmm[0] = X86Xmm{};  // 005B24BC xorps xmm0, xmm0
    Push(c, 0x0u);  // 005B24BF push 0x00
    c.edx = c.esp + 0x14u;  // 005B24C1 lea edx, [esp+0x14]
    Push(c, c.edx);  // 005B24C5 push edx
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 005B24C6 movss [esp+0x18], xmm0
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 005B24CC movss [esp+0x1C], xmm0
    c.xmm[0].f[0] = float(int32_t(c.ecx));  // 005B24D2 cvtsi2ss xmm0, ecx
    Push(c, c.eax);  // 005B24D6 push eax
    W32(c.esp + 0x30u, 0x3u);  // 005B24D7 mov dword ptr [esp+0x30], 0x03
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 005B24DF movss [esp+0x24], xmm0
    CallAt(c, R32(0x9222F0u), 0x005B24EB);  // 005B24E5 call [0x009222F0]
    c.esp = c.esp + 0xCu;  // 005B24EB add esp, 0x0C
    c.ecx = c.esp + 0xCu;  // 005B24EE lea ecx, [esp+0x0C]
    c.esi = c.eax;  // 005B24F2 mov esi, eax
    W32(c.esp + 0x24u, c.edi);  // 005B24F4 mov [esp+0x24], edi
    CallAt(c, 0x0011D640, 0x005B24FD);  // 005B24F8 call 0x0011D640
    Push(c, 0x80545Cu);  // 005B24FD push 0x80545C
    c.ecx = c.esp + 0x10u;  // 005B2502 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x005B250B);  // 005B2506 call 0x0011EB50
    Push(c, 0x0u);  // 005B250B push 0x00
    Push(c, 0x0u);  // 005B250D push 0x00
    Push(c, 0x0u);  // 005B250F push 0x00
    c.eax = c.esp + 0x18u;  // 005B2511 lea eax, [esp+0x18]
    Push(c, c.eax);  // 005B2515 push eax
    Push(c, c.esi);  // 005B2516 push esi
    W32(c.esp + 0x38u, 0x4u);  // 005B2517 mov dword ptr [esp+0x38], 0x04
    CallAt(c, R32(0x9221DCu), 0x005B2525);  // 005B251F call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 005B2525 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 005B2528 lea ecx, [esp+0x0C]
    c.esi = c.eax;  // 005B252C mov esi, eax
    W32(c.esp + 0x24u, c.edi);  // 005B252E mov [esp+0x24], edi
    CallAt(c, 0x0011D640, 0x005B2537);  // 005B2532 call 0x0011D640
    Push(c, 0x3F000000u);  // 005B2537 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x005B2541);  // 005B253C call 0x0011E4F0
    SetLow8(c.eax, uint32_t(R8(0x921EB8u)));  // 005B2541 mov al, byte ptr [0x00921EB8]
    c.esp = c.esp + 0x4u;  // 005B2546 add esp, 0x04
    if (((c.eax & 0xFF) & 0x1u) == 0) {  // 005B254B jnz 0x005B2569
        c.eax = R32(0x921EB8u);  // 005B254D mov eax, [0x00921EB8]
        LoadSS(c, 0, R32(0x83F178u));  // 005B2552 movss xmm0, dword ptr [0x0083F178]
        c.eax = c.eax | c.ebp;  // 005B255A or eax, ebp
        W32(0x921EB8u, c.eax);  // 005B255C mov [0x00921EB8], eax
        W32(0x921EB4u, c.xmm[0].u[0]);  // 005B2561 movss [0x00921EB4], xmm0
    }
    c.ecx = R32(0x921EB4u);  // 005B2569 mov ecx, [0x00921EB4]
    Push(c, c.ecx);  // 005B256F push ecx
    Push(c, c.esi);  // 005B2570 push esi
    CallAt(c, R32(0x9221F8u), 0x005B2577);  // 005B2571 call [0x009221F8]
    c.edx = R32(0x921E54u);  // 005B2577 mov edx, [0x00921E54]
    W8(c.edx + 0xB28u, uint8_t(0x1u));  // 005B257D mov byte ptr [edx+0xB28], 0x01
    c.ecx = R32(0x921E54u);  // 005B2584 mov ecx, [0x00921E54]
    c.esp = c.esp + 0x8u;  // 005B258A add esp, 0x08
loc_005B258D:
    if (c.ecx != 0) {  // 005B258F jz 0x005B2596
        c.eax = c.ecx + 0x4u;  // 005B2591 lea eax, [ecx+0x04]
        goto loc_005B2598;  // 005B2594 jmp 0x005B2598
    }
    c.eax = 0u;  // 005B2596 xor eax, eax
loc_005B2598:
    c.esi = R32(c.eax);  // 005B2598 mov esi, [eax]
    Push(c, 0xCu);  // 005B259A push 0x0C
    CallAt(c, R32(0x922928u), 0x005B25A2);  // 005B259C call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005B25A2 add esp, 0x04
    if (c.eax != 0) {  // 005B25A7 jz 0x005B25BB
        W32(c.eax, 0x7F5BA0u);  // 005B25A9 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x579DD0u);  // 005B25AF mov dword ptr [eax+0x04], 0x579DD0
        W32(c.eax + 0x8u, c.esi);  // 005B25B6 mov [eax+0x08], esi
        goto loc_005B25BD;  // 005B25B9 jmp 0x005B25BD
    }
    c.eax = 0u;  // 005B25BB xor eax, eax
loc_005B25BD:
    Push(c, 0x0u);  // 005B25BD push 0x00
    Push(c, c.eax);  // 005B25BF push eax
    Push(c, c.esi);  // 005B25C0 push esi
    Push(c, 0x0u);  // 005B25C1 push 0x00
    Push(c, 0x0u);  // 005B25C3 push 0x00
    Push(c, 0x0u);  // 005B25C5 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005B25CD);  // 005B25C7 call [0x0092216C]
    c.eax = R32(0x921E54u);  // 005B25CD mov eax, [0x00921E54]
    c.esp = c.esp + 0x18u;  // 005B25D2 add esp, 0x18
    if (c.eax != 0) {  // 005B25D7 jz 0x005B25DE
        c.eax = c.eax + 0x4u;  // 005B25D9 add eax, 0x04
        goto loc_005B25E0;  // 005B25DC jmp 0x005B25E0
    }
    c.eax = 0u;  // 005B25DE xor eax, eax
loc_005B25E0:
    c.eax = R32(c.eax);  // 005B25E0 mov eax, [eax]
    Push(c, 0x7D1E69EDu);  // 005B25E2 push 0x7D1E69ED
    Push(c, c.eax);  // 005B25E7 push eax
    CallAt(c, R32(0x9221A4u), 0x005B25EE);  // 005B25E8 call [0x009221A4]
    c.eax = R32(0x921E54u);  // 005B25EE mov eax, [0x00921E54]
    W32(c.eax + 0x9F8u, 0x2u);  // 005B25F3 mov dword ptr [eax+0x9F8], 0x02
    c.esp = c.esp + 0x4u;  // 005B25FD add esp, 0x04
    c.eax = c.esp;  // 005B2600 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 005B2602 mov [esp+0x10], esp
    Push(c, c.ecx);  // 005B2606 push ecx
    W8(c.eax, uint8_t(0x1u));  // 005B2607 mov byte ptr [eax], 0x01
    c.ecx = R32(0x921E68u);  // 005B260A mov ecx, [0x00921E68]
    c.eax = c.esp;  // 005B2610 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005B2612 mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 005B2616 mov [eax], ecx
    CallAt(c, 0x0056C7F0, 0x005B261D);  // 005B2618 call 0x0056C7F0
    c.eax = R32(0x921E54u);  // 005B261D mov eax, [0x00921E54]
    c.esp = c.esp + 0x8u;  // 005B2622 add esp, 0x08
    if (c.eax != 0) {  // 005B2627 jz 0x005B262E
        c.ecx = c.eax + 0x4u;  // 005B2629 lea ecx, [eax+0x04]
        goto loc_005B2630;  // 005B262C jmp 0x005B2630
    }
    c.ecx = 0u;  // 005B262E xor ecx, ecx
loc_005B2630:
    c.edx = R32(c.ecx);  // 005B2630 mov edx, [ecx]
    Push(c, c.ecx);  // 005B2632 push ecx
    c.eax = c.esp;  // 005B2633 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 005B2635 mov [esp+0x10], esp
    W32(c.eax, c.edx);  // 005B2639 mov [eax], edx
    CallAt(c, 0x00599580, 0x005B2640);  // 005B263B call 0x00599580
    c.eax = R32(0x921E54u);  // 005B2640 mov eax, [0x00921E54]
    c.esp = c.esp + 0x4u;  // 005B2645 add esp, 0x04
    if (c.eax != 0) {  // 005B264A jz 0x005B2651
        c.eax = c.eax + 0x4u;  // 005B264C add eax, 0x04
        goto loc_005B2653;  // 005B264F jmp 0x005B2653
    }
    c.eax = 0u;  // 005B2651 xor eax, eax
loc_005B2653:
    c.eax = R32(c.eax);  // 005B2653 mov eax, [eax]
    Push(c, 0x7D1E69EDu);  // 005B2655 push 0x7D1E69ED
    Push(c, c.eax);  // 005B265A push eax
    CallAt(c, R32(0x9221A4u), 0x005B2661);  // 005B265B call [0x009221A4]
    c.eax = R32(0x921E54u);  // 005B2661 mov eax, [0x00921E54]
    c.eax = R32(c.eax + 0xCD8u);  // 005B2666 mov eax, [eax+0xCD8]
    Push(c, 0x6B97CC00u);  // 005B266C push 0x6B97CC00
    Push(c, c.eax);  // 005B2671 push eax
    CallAt(c, R32(0x9225C0u), 0x005B2678);  // 005B2672 call [0x009225C0]
    c.ecx = R32(0x921E54u);  // 005B2678 mov ecx, [0x00921E54]
    c.eax = R32(c.ecx + 0xCD8u);  // 005B267E mov eax, [ecx+0xCD8]
    Push(c, c.eax);  // 005B2684 push eax
    CallAt(c, R32(0x922564u), 0x005B268B);  // 005B2685 call [0x00922564]
    c.esp = c.esp + 0x14u;  // 005B268B add esp, 0x14
    Push(c, 0x83B124u);  // 005B268E push 0x83B124
    c.ecx = c.esp + 0x10u;  // 005B2693 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x005B269C);  // 005B2697 call 0x0011EB50
    c.edx = R32(0x921E54u);  // 005B269C mov edx, [0x00921E54]
    c.eax = R32(c.edx + 0xCD8u);  // 005B26A2 mov eax, [edx+0xCD8]
    c.ecx = c.esp + 0xCu;  // 005B26A8 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 005B26AC push ecx
    Push(c, c.eax);  // 005B26AD push eax
    W32(c.esp + 0x2Cu, 0x5u);  // 005B26AE mov dword ptr [esp+0x2C], 0x05
    CallAt(c, R32(0x9225B4u), 0x005B26BC);  // 005B26B6 call [0x009225B4]
    c.esp = c.esp + 0x8u;  // 005B26BC add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 005B26BF lea ecx, [esp+0x0C]
    W32(c.esp + 0x24u, c.edi);  // 005B26C3 mov [esp+0x24], edi
    CallAt(c, 0x0011D640, 0x005B26CC);  // 005B26C7 call 0x0011D640
    c.eax = R32(0x921E54u);  // 005B26CC mov eax, [0x00921E54]
    if (c.eax != 0) {  // 005B26D3 jz 0x005B26DA
        c.eax = c.eax + 0x4u;  // 005B26D5 add eax, 0x04
        goto loc_005B26DC;  // 005B26D8 jmp 0x005B26DC
    }
    c.eax = 0u;  // 005B26DA xor eax, eax
loc_005B26DC:
    c.esi = R32(c.eax);  // 005B26DC mov esi, [eax]
    Push(c, 0xCu);  // 005B26DE push 0x0C
    CallAt(c, R32(0x922928u), 0x005B26E6);  // 005B26E0 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005B26E6 add esp, 0x04
    if (c.eax != 0) {  // 005B26EB jz 0x005B26FF
        W32(c.eax, 0x7F5BA0u);  // 005B26ED mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x577120u);  // 005B26F3 mov dword ptr [eax+0x04], 0x577120
        W32(c.eax + 0x8u, c.esi);  // 005B26FA mov [eax+0x08], esi
        goto loc_005B2701;  // 005B26FD jmp 0x005B2701
    }
    c.eax = 0u;  // 005B26FF xor eax, eax
loc_005B2701:
    Push(c, 0x0u);  // 005B2701 push 0x00
    Push(c, c.eax);  // 005B2703 push eax
    Push(c, c.esi);  // 005B2704 push esi
    Push(c, 0x0u);  // 005B2705 push 0x00
    Push(c, 0x0u);  // 005B2707 push 0x00
    Push(c, 0x0u);  // 005B2709 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005B2711);  // 005B270B call [0x0092216C]
    c.eax = R32(0x921E54u);  // 005B2711 mov eax, [0x00921E54]
    c.esp = c.esp + 0x18u;  // 005B2716 add esp, 0x18
    if (c.eax != 0) {  // 005B271B jz 0x005B2722
        c.ecx = c.eax + 0x4u;  // 005B271D lea ecx, [eax+0x04]
        goto loc_005B2724;  // 005B2720 jmp 0x005B2724
    }
    c.ecx = 0u;  // 005B2722 xor ecx, ecx
loc_005B2724:
    c.edx = R32(c.ecx);  // 005B2724 mov edx, [ecx]
    c.eax = 0xB6369017u;  // 005B2726 mov eax, 0xB6369017
    Push(c, c.eax);  // 005B272B push eax
    Push(c, c.ecx);  // 005B272C push ecx
    c.eax = c.esp;  // 005B272D mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005B272F mov [esp+0x14], esp
    W32(c.eax, c.edx);  // 005B2733 mov [eax], edx
    CallAt(c, 0x0011E570, 0x005B273A);  // 005B2735 call 0x0011E570
    c.eax = R32(0x921E54u);  // 005B273A mov eax, [0x00921E54]
    c.esp = c.esp + 0x8u;  // 005B273F add esp, 0x08
    if (c.eax != 0) {  // 005B2744 jz 0x005B274B
        c.eax = c.eax + 0x4u;  // 005B2746 add eax, 0x04
        goto loc_005B274D;  // 005B2749 jmp 0x005B274D
    }
    c.eax = 0u;  // 005B274B xor eax, eax
loc_005B274D:
    c.eax = R32(c.eax);  // 005B274D mov eax, [eax]
    Push(c, 0xC8DE08F3u);  // 005B274F push 0xC8DE08F3
    Push(c, c.eax);  // 005B2754 push eax
    CallAt(c, R32(0x9221A4u), 0x005B275B);  // 005B2755 call [0x009221A4]
    Push(c, 0x2u);  // 005B275B push 0x02
    Push(c, 0x834394u);  // 005B275D push 0x834394
    CallAt(c, R32(0x9222E8u), 0x005B2768);  // 005B2762 call [0x009222E8]
    c.eax = R32(0x921E54u);  // 005B2768 mov eax, [0x00921E54]
    c.esp = c.esp + 0x10u;  // 005B276D add esp, 0x10
    if (c.eax != 0) {  // 005B2772 jz 0x005B2779
        c.ecx = c.eax + 0x4u;  // 005B2774 lea ecx, [eax+0x04]
        goto loc_005B277B;  // 005B2777 jmp 0x005B277B
    }
    c.ecx = 0u;  // 005B2779 xor ecx, ecx
loc_005B277B:
    Push(c, c.ecx);  // 005B277B push ecx
    c.ecx = R32(c.ecx);  // 005B277C mov ecx, [ecx]
    c.eax = c.esp;  // 005B277E mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 005B2780 mov [esp+0x10], esp
    W32(c.eax, c.ecx);  // 005B2784 mov [eax], ecx
    CallAt(c, 0x005838F0, 0x005B278B);  // 005B2786 call 0x005838F0
    c.esi = R32(0x921E54u);  // 005B278B mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xDF0u);  // 005B2791 mov eax, [esi+0xDF0]
    c.esi = c.esi + 0xDE8u;  // 005B2797 add esi, 0xDE8
    c.esp = c.esp + 0x4u;  // 005B279D add esp, 0x04
    if (int32_t(c.eax) == 0) {  // 005B27A2 jnbe 0x005B27AE
        Push(c, 0x4u);  // 005B27A4 push 0x04
        Push(c, c.ebp);  // 005B27A6 push ebp
        c.ecx = c.esi;  // 005B27A7 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005B27AE);  // 005B27A9 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 005B27AE mov esi, [esi]
    c.esi = R32(c.esi);  // 005B27B0 mov esi, [esi]
    Push(c, 0xCu);  // 005B27B2 push 0x0C
    CallAt(c, R32(0x922928u), 0x005B27BA);  // 005B27B4 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005B27BA add esp, 0x04
    if (c.eax != 0) {  // 005B27BF jz 0x005B27D3
        W32(c.eax, 0x7F5BA0u);  // 005B27C1 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5AB670u);  // 005B27C7 mov dword ptr [eax+0x04], 0x5AB670
        W32(c.eax + 0x8u, c.esi);  // 005B27CE mov [eax+0x08], esi
        goto loc_005B27D5;  // 005B27D1 jmp 0x005B27D5
    }
    c.eax = 0u;  // 005B27D3 xor eax, eax
loc_005B27D5:
    Push(c, 0x0u);  // 005B27D5 push 0x00
    Push(c, c.eax);  // 005B27D7 push eax
    Push(c, c.esi);  // 005B27D8 push esi
    Push(c, 0x0u);  // 005B27D9 push 0x00
    Push(c, 0x0u);  // 005B27DB push 0x00
    Push(c, 0x0u);  // 005B27DD push 0x00
    CallAt(c, R32(0x92216Cu), 0x005B27E5);  // 005B27DF call [0x0092216C]
    c.eax = R32(0x921E54u);  // 005B27E5 mov eax, [0x00921E54]
    c.ecx = R32(c.eax + 0xDF0u);  // 005B27EA mov ecx, [eax+0xDF0]
    c.edx = 0u;  // 005B27F0 xor edx, edx
    c.esp = c.esp + 0x18u;  // 005B27F2 add esp, 0x18
    SetLow8(c.edx, (int32_t(c.ecx) > int32_t(c.ebp)) ? 1u : 0u);  // 005B27F7 setnle dl
    c.esi = c.ebp;  // 005B27FA mov esi, ebp
    c.ecx = c.edx;  // 005B27FC mov ecx, edx
    if (c.ecx == 0) goto loc_005B2883;  // 005B2800 jz 0x005B2883
    c.ebp = 0x56E500u;  // 005B2806 mov ebp, 0x56E500
    goto loc_005B2810;  // 005B280B jmp 0x005B2810
loc_005B2810:
    c.edi = c.eax + 0xDE8u;  // 005B2810 lea edi, [eax+0xDE8]
    if (c.esi < R32(c.edi + 0x8u)) {  // 005B2819 jnb 0x005B2822
        c.eax = R32(c.edi);  // 005B281B mov eax, [edi]
        c.eax = c.eax + c.esi * 4;  // 005B281D lea eax, [eax+esi*4]
        goto loc_005B2836;  // 005B2820 jmp 0x005B2836
    }
    c.eax = c.esi + 0x1u;  // 005B2822 lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 005B2825 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 005B2828 push ecx
    Push(c, c.eax);  // 005B2829 push eax
    c.ecx = c.edi;  // 005B282A mov ecx, edi
    CallAt(c, 0x00015A90, 0x005B2831);  // 005B282C call 0x00015A90
    c.edx = R32(c.edi);  // 005B2831 mov edx, [edi]
    c.eax = c.edx + c.esi * 4;  // 005B2833 lea eax, [edx+esi*4]
loc_005B2836:
    c.edi = R32(c.eax);  // 005B2836 mov edi, [eax]
    Push(c, 0xCu);  // 005B2838 push 0x0C
    CallAt(c, R32(0x922928u), 0x005B2840);  // 005B283A call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005B2840 add esp, 0x04
    if (c.eax != 0) {  // 005B2845 jz 0x005B2855
        W32(c.eax, 0x7F5BA0u);  // 005B2847 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, c.ebp);  // 005B284D mov [eax+0x04], ebp
        W32(c.eax + 0x8u, c.edi);  // 005B2850 mov [eax+0x08], edi
        goto loc_005B2857;  // 005B2853 jmp 0x005B2857
    }
    c.eax = 0u;  // 005B2855 xor eax, eax
loc_005B2857:
    Push(c, 0x0u);  // 005B2857 push 0x00
    Push(c, c.eax);  // 005B2859 push eax
    Push(c, c.edi);  // 005B285A push edi
    Push(c, 0x0u);  // 005B285B push 0x00
    Push(c, 0x0u);  // 005B285D push 0x00
    Push(c, 0x0u);  // 005B285F push 0x00
    CallAt(c, R32(0x92216Cu), 0x005B2867);  // 005B2861 call [0x0092216C]
    c.eax = R32(0x921E54u);  // 005B2867 mov eax, [0x00921E54]
    c.ecx = R32(c.eax + 0xDF0u);  // 005B286C mov ecx, [eax+0xDF0]
    c.esp = c.esp + 0x18u;  // 005B2872 add esp, 0x18
    c.edx = 0u;  // 005B2875 xor edx, edx
    c.esi = c.esi + 1u;  // 005B2877 inc esi
    SetLow8(c.edx, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 005B287A setl dl
    c.ecx = c.edx;  // 005B287D mov ecx, edx
    if (c.ecx != 0) goto loc_005B2810;  // 005B2881 jnz 0x005B2810
loc_005B2883:
    c.esi = R32(c.eax + 0x4u);  // 005B2883 mov esi, [eax+0x04]
    Push(c, 0xCu);  // 005B2886 push 0x0C
    CallAt(c, R32(0x922928u), 0x005B288E);  // 005B2888 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005B288E add esp, 0x04
    if (c.eax != 0) {  // 005B2893 jz 0x005B28A7
        W32(c.eax, 0x7F5BA0u);  // 005B2895 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x56DEB0u);  // 005B289B mov dword ptr [eax+0x04], 0x56DEB0
        W32(c.eax + 0x8u, c.esi);  // 005B28A2 mov [eax+0x08], esi
        goto loc_005B28A9;  // 005B28A5 jmp 0x005B28A9
    }
    c.eax = 0u;  // 005B28A7 xor eax, eax
loc_005B28A9:
    Push(c, 0x0u);  // 005B28A9 push 0x00
    Push(c, c.eax);  // 005B28AB push eax
    Push(c, c.esi);  // 005B28AC push esi
    Push(c, 0x0u);  // 005B28AD push 0x00
    Push(c, 0x0u);  // 005B28AF push 0x00
    Push(c, 0x0u);  // 005B28B1 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005B28B9);  // 005B28B3 call [0x0092216C]
    c.eax = R32(0x921E54u);  // 005B28B9 mov eax, [0x00921E54]
    c.esp = c.esp + 0x18u;  // 005B28BE add esp, 0x18
    if (c.eax != 0) {  // 005B28C3 jz 0x005B28CA
        c.eax = c.eax + 0x4u;  // 005B28C5 add eax, 0x04
        goto loc_005B28CC;  // 005B28C8 jmp 0x005B28CC
    }
    c.eax = 0u;  // 005B28CA xor eax, eax
loc_005B28CC:
    c.esi = R32(c.eax);  // 005B28CC mov esi, [eax]
    Push(c, 0xCu);  // 005B28CE push 0x0C
    CallAt(c, R32(0x922928u), 0x005B28D6);  // 005B28D0 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005B28D6 add esp, 0x04
    if (c.eax != 0) {  // 005B28DB jz 0x005B28EF
        W32(c.eax, 0x7F5BA0u);  // 005B28DD mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x56E120u);  // 005B28E3 mov dword ptr [eax+0x04], 0x56E120
        W32(c.eax + 0x8u, c.esi);  // 005B28EA mov [eax+0x08], esi
        goto loc_005B28F1;  // 005B28ED jmp 0x005B28F1
    }
    c.eax = 0u;  // 005B28EF xor eax, eax
loc_005B28F1:
    Push(c, 0x0u);  // 005B28F1 push 0x00
    Push(c, c.eax);  // 005B28F3 push eax
    Push(c, c.esi);  // 005B28F4 push esi
    Push(c, 0x0u);  // 005B28F5 push 0x00
    Push(c, 0x0u);  // 005B28F7 push 0x00
    Push(c, 0x0u);  // 005B28F9 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005B2901);  // 005B28FB call [0x0092216C]
    LoadSS(c, 0, R32(0x8086ACu));  // 005B2901 movss xmm0, dword ptr [0x008086AC]
    c.ecx = R32(0x921E68u);  // 005B2909 mov ecx, [0x00921E68]
    c.eax = c.esp + 0x28u;  // 005B290F lea eax, [esp+0x28]
    Push(c, c.eax);  // 005B2913 push eax
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 005B2914 movss [esp+0x2C], xmm0
    c.xmm[0] = X86Xmm{};  // 005B291A xorps xmm0, xmm0
    Push(c, c.ecx);  // 005B291D push ecx
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 005B291E movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 005B2924 movss [esp+0x38], xmm0
    CallAt(c, R32(0x9227FCu), 0x005B2930);  // 005B292A call [0x009227FC]
    c.eax = R32(0x921E54u);  // 005B2930 mov eax, [0x00921E54]
    c.esp = c.esp + 0x20u;  // 005B2935 add esp, 0x20
    if (c.eax != 0) {  // 005B293A jz 0x005B2941
        c.eax = c.eax + 0x4u;  // 005B293C add eax, 0x04
        goto loc_005B2943;  // 005B293F jmp 0x005B2943
    }
    c.eax = 0u;  // 005B2941 xor eax, eax
loc_005B2943:
    c.esi = R32(c.eax);  // 005B2943 mov esi, [eax]
    Push(c, 0xCu);  // 005B2945 push 0x0C
    CallAt(c, R32(0x922928u), 0x005B294D);  // 005B2947 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005B294D add esp, 0x04
    if (c.eax != 0) {  // 005B2952 jz 0x005B2966
        W32(c.eax, 0x7F5BA0u);  // 005B2954 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5B1870u);  // 005B295A mov dword ptr [eax+0x04], 0x5B1870
        W32(c.eax + 0x8u, c.esi);  // 005B2961 mov [eax+0x08], esi
        goto loc_005B2968;  // 005B2964 jmp 0x005B2968
    }
    c.eax = 0u;  // 005B2966 xor eax, eax
loc_005B2968:
    Push(c, 0x0u);  // 005B2968 push 0x00
    Push(c, c.eax);  // 005B296A push eax
    Push(c, c.esi);  // 005B296B push esi
    Push(c, 0x0u);  // 005B296C push 0x00
    Push(c, 0x0u);  // 005B296E push 0x00
    Push(c, 0x0u);  // 005B2970 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005B2978);  // 005B2972 call [0x0092216C]
    c.edx = R32(0x921E54u);  // 005B2978 mov edx, [0x00921E54]
    Push(c, 0x40400000u);  // 005B297E push 0x40400000
    W8(c.edx + 0xA14u, uint8_t(0x1u));  // 005B2983 mov byte ptr [edx+0xA14], 0x01
    CallAt(c, 0x0011E4F0, 0x005B298F);  // 005B298A call 0x0011E4F0
    c.esi = R32(0x921E54u);  // 005B298F mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xC9Cu);  // 005B2995 mov eax, [esi+0xC9C]
    c.esi = c.esi + 0xC94u;  // 005B299B add esi, 0xC94
    c.esp = c.esp + 0x1Cu;  // 005B29A1 add esp, 0x1C
    if (int32_t(c.eax) == 0) {  // 005B29A6 jnbe 0x005B29B3
        Push(c, 0x4u);  // 005B29A8 push 0x04
        Push(c, 0x1u);  // 005B29AA push 0x01
        c.ecx = c.esi;  // 005B29AC mov ecx, esi
        CallAt(c, 0x00015A90, 0x005B29B3);  // 005B29AE call 0x00015A90
    }
    c.esi = R32(c.esi);  // 005B29B3 mov esi, [esi]
    c.esi = R32(c.esi);  // 005B29B5 mov esi, [esi]
    Push(c, 0x14u);  // 005B29B7 push 0x14
    CallAt(c, R32(0x922928u), 0x005B29BF);  // 005B29B9 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005B29BF add esp, 0x04
    if (c.eax != 0) {  // 005B29C4 jz 0x005B29E6
        W32(c.eax, 0x7FFB9Cu);  // 005B29C6 mov dword ptr [eax], 0x7FFB9C
        W32(c.eax + 0x4u, 0x597C00u);  // 005B29CC mov dword ptr [eax+0x04], 0x597C00
        W32(c.eax + 0x8u, c.esi);  // 005B29D3 mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0x7u);  // 005B29D6 mov dword ptr [eax+0x0C], 0x07
        W32(c.eax + 0x10u, 0x3u);  // 005B29DD mov dword ptr [eax+0x10], 0x03
        goto loc_005B29E8;  // 005B29E4 jmp 0x005B29E8
    }
    c.eax = 0u;  // 005B29E6 xor eax, eax
loc_005B29E8:
    Push(c, 0x0u);  // 005B29E8 push 0x00
    Push(c, c.eax);  // 005B29EA push eax
    Push(c, c.esi);  // 005B29EB push esi
    Push(c, 0x0u);  // 005B29EC push 0x00
    Push(c, 0x0u);  // 005B29EE push 0x00
    Push(c, 0x0u);  // 005B29F0 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005B29F8);  // 005B29F2 call [0x0092216C]
    c.eax = R32(0x921E54u);  // 005B29F8 mov eax, [0x00921E54]
    c.esp = c.esp + 0x18u;  // 005B29FD add esp, 0x18
    if (c.eax != 0) {  // 005B2A02 jz 0x005B2A09
        c.eax = c.eax + 0x4u;  // 005B2A04 add eax, 0x04
        goto loc_005B2A0B;  // 005B2A07 jmp 0x005B2A0B
    }
    c.eax = 0u;  // 005B2A09 xor eax, eax
loc_005B2A0B:
    c.eax = R32(c.eax);  // 005B2A0B mov eax, [eax]
    Push(c, 0x8FC630C1u);  // 005B2A0D push 0x8FC630C1
    Push(c, c.eax);  // 005B2A12 push eax
    CallAt(c, R32(0x922188u), 0x005B2A19);  // 005B2A13 call [0x00922188]
    Push(c, 0x41A00000u);  // 005B2A19 push 0x41A00000
    CallAt(c, 0x0011E4F0, 0x005B2A23);  // 005B2A1E call 0x0011E4F0
    c.esi = R32(0x921E54u);  // 005B2A23 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xC9Cu);  // 005B2A29 mov eax, [esi+0xC9C]
    c.esi = c.esi + 0xC94u;  // 005B2A2F add esi, 0xC94
    c.esp = c.esp + 0xCu;  // 005B2A35 add esp, 0x0C
    ua = c.eax;
    c.edi = 0x7u;  // 005B2A3A mov edi, 0x07
    c.ebp = c.edi;  // 005B2A3F mov ebp, edi
    if (int32_t(ua) == 0) {  // 005B2A41 jnbe 0x005B2A4E
        Push(c, 0x4u);  // 005B2A43 push 0x04
        Push(c, 0x1u);  // 005B2A45 push 0x01
        c.ecx = c.esi;  // 005B2A47 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005B2A4E);  // 005B2A49 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 005B2A4E mov esi, [esi]
    c.eax = R32(c.esi);  // 005B2A50 mov eax, [esi]
    Push(c, c.ecx);  // 005B2A52 push ecx
    c.ecx = c.esp;  // 005B2A53 mov ecx, esp
    Push(c, c.edi);  // 005B2A55 push edi
    Push(c, c.ebp);  // 005B2A56 push ebp
    W8(c.ecx, uint8_t(0x1u));  // 005B2A57 mov byte ptr [ecx], 0x01
    Push(c, c.ecx);  // 005B2A5A push ecx
    c.ecx = c.esp;  // 005B2A5B mov ecx, esp
    W32(c.ecx, c.eax);  // 005B2A5D mov [ecx], eax
    CallAt(c, 0x00593690, 0x005B2A64);  // 005B2A5F call 0x00593690
    Push(c, 0x40C00000u);  // 005B2A64 push 0x40C00000
    CallAt(c, 0x0011E4F0, 0x005B2A6E);  // 005B2A69 call 0x0011E4F0
    c.esp = c.esp + 0x14u;  // 005B2A6E add esp, 0x14
    Push(c, 0x80747Cu);  // 005B2A71 push 0x80747C
    c.ecx = c.esp + 0x10u;  // 005B2A76 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x005B2A7F);  // 005B2A7A call 0x0011EB50
    c.esi = R32(0x921E54u);  // 005B2A7F mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xD04u);  // 005B2A85 mov eax, [esi+0xD04]
    c.esi = c.esi + 0xCFCu;  // 005B2A8B add esi, 0xCFC
    ua = c.eax; ub = 0x2u;
    W32(c.esp + 0x24u, 0x6u);  // 005B2A94 mov dword ptr [esp+0x24], 0x06
    if (ua <= ub) {  // 005B2A9C jnbe 0x005B2AA9
        Push(c, 0x6u);  // 005B2A9E push 0x06
        Push(c, 0x3u);  // 005B2AA0 push 0x03
        c.ecx = c.esi;  // 005B2AA2 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005B2AA9);  // 005B2AA4 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 005B2AA9 mov esi, [esi]
    Push(c, 0x0u);  // 005B2AAB push 0x00
    Push(c, 0x0u);  // 005B2AAD push 0x00
    Push(c, 0x0u);  // 005B2AAF push 0x00
    c.eax = c.esp + 0x18u;  // 005B2AB1 lea eax, [esp+0x18]
    c.esi = c.esi + 0x8u;  // 005B2AB5 add esi, 0x08
    c.esi = R32(c.esi);  // 005B2AB8 mov esi, [esi]
    Push(c, c.eax);  // 005B2ABA push eax
    Push(c, c.esi);  // 005B2ABB push esi
    CallAt(c, R32(0x9221DCu), 0x005B2AC2);  // 005B2ABC call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 005B2AC2 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 005B2AC5 lea ecx, [esp+0x0C]
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 005B2AC9 mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005B2AD6);  // 005B2AD1 call 0x0011D640
    Push(c, 0x3F800000u);  // 005B2AD6 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x005B2AE0);  // 005B2ADB call 0x0011E4F0
    c.esi = R32(0x921E54u);  // 005B2AE0 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xC9Cu);  // 005B2AE6 mov eax, [esi+0xC9C]
    c.esi = c.esi + 0xC94u;  // 005B2AEC add esi, 0xC94
    c.esp = c.esp + 0x4u;  // 005B2AF2 add esp, 0x04
    ua = c.eax;
    c.edi = 0x10u;  // 005B2AF7 mov edi, 0x10
    c.ebp = 0x3u;  // 005B2AFC mov ebp, 0x03
    if (int32_t(ua) == 0) {  // 005B2B01 jnbe 0x005B2B0E
        Push(c, 0x4u);  // 005B2B03 push 0x04
        Push(c, 0x1u);  // 005B2B05 push 0x01
        c.ecx = c.esi;  // 005B2B07 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005B2B0E);  // 005B2B09 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 005B2B0E mov esi, [esi]
    c.eax = R32(c.esi);  // 005B2B10 mov eax, [esi]
    Push(c, c.ecx);  // 005B2B12 push ecx
    c.ecx = c.esp;  // 005B2B13 mov ecx, esp
    Push(c, c.edi);  // 005B2B15 push edi
    Push(c, c.ebp);  // 005B2B16 push ebp
    W8(c.ecx, uint8_t(0x1u));  // 005B2B17 mov byte ptr [ecx], 0x01
    Push(c, c.ecx);  // 005B2B1A push ecx
    c.ecx = c.esp;  // 005B2B1B mov ecx, esp
    W32(c.ecx, c.eax);  // 005B2B1D mov [ecx], eax
    CallAt(c, 0x00593690, 0x005B2B24);  // 005B2B1F call 0x00593690
    Push(c, 0x40800000u);  // 005B2B24 push 0x40800000
    CallAt(c, 0x0011E4F0, 0x005B2B2E);  // 005B2B29 call 0x0011E4F0
    c.esp = c.esp + 0x14u;  // 005B2B2E add esp, 0x14
    Push(c, 0x80747Cu);  // 005B2B31 push 0x80747C
    c.ecx = c.esp + 0x10u;  // 005B2B36 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x005B2B3F);  // 005B2B3A call 0x0011EB50
    c.esi = R32(0x921E54u);  // 005B2B3F mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xD04u);  // 005B2B45 mov eax, [esi+0xD04]
    c.esi = c.esi + 0xCFCu;  // 005B2B4B add esi, 0xCFC
    ua = c.eax; ub = 0x2u;
    W32(c.esp + 0x24u, 0x7u);  // 005B2B54 mov dword ptr [esp+0x24], 0x07
    if (ua <= ub) {  // 005B2B5C jnbe 0x005B2B69
        Push(c, 0x6u);  // 005B2B5E push 0x06
        Push(c, 0x3u);  // 005B2B60 push 0x03
        c.ecx = c.esi;  // 005B2B62 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005B2B69);  // 005B2B64 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005B2B69 mov eax, [esi]
    Push(c, 0x0u);  // 005B2B6B push 0x00
    Push(c, 0x0u);  // 005B2B6D push 0x00
    c.eax = c.eax + 0x8u;  // 005B2B6F add eax, 0x08
    c.eax = R32(c.eax);  // 005B2B72 mov eax, [eax]
    Push(c, 0x0u);  // 005B2B74 push 0x00
    c.ecx = c.esp + 0x18u;  // 005B2B76 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 005B2B7A push ecx
    Push(c, c.eax);  // 005B2B7B push eax
    CallAt(c, R32(0x9221DCu), 0x005B2B82);  // 005B2B7C call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 005B2B82 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 005B2B85 lea ecx, [esp+0x0C]
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 005B2B89 mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005B2B96);  // 005B2B91 call 0x0011D640
    Push(c, 0x3F000000u);  // 005B2B96 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x005B2BA0);  // 005B2B9B call 0x0011E4F0
    c.eax = c.esp;  // 005B2BA0 mov eax, esp
    W8(c.eax, uint8_t(0x1u));  // 005B2BA2 mov byte ptr [eax], 0x01
    W32(c.esp + 0x10u, c.esp);  // 005B2BA5 mov [esp+0x10], esp
    Push(c, c.ecx);  // 005B2BA9 push ecx
    c.eax = c.esp;  // 005B2BAA mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005B2BAC mov [esp+0x14], esp
    W32(c.eax, 0x4u);  // 005B2BB0 mov dword ptr [eax], 0x04
    Push(c, c.ecx);  // 005B2BB6 push ecx
    c.eax = c.esp;  // 005B2BB7 mov eax, esp
    W32(c.eax, 0x7u);  // 005B2BB9 mov dword ptr [eax], 0x07
    c.esi = R32(0x921E54u);  // 005B2BBF mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xC9Cu);  // 005B2BC5 mov eax, [esi+0xC9C]
    c.esi = c.esi + 0xC94u;  // 005B2BCB add esi, 0xC94
    ua = c.eax;
    W32(c.esp + 0x18u, c.esp);  // 005B2BD3 mov [esp+0x18], esp
    if (int32_t(ua) == 0) {  // 005B2BD7 jnbe 0x005B2BE4
        Push(c, 0x4u);  // 005B2BD9 push 0x04
        Push(c, 0x1u);  // 005B2BDB push 0x01
        c.ecx = c.esi;  // 005B2BDD mov ecx, esi
        CallAt(c, 0x00015A90, 0x005B2BE4);  // 005B2BDF call 0x00015A90
    }
    c.esi = R32(c.esi);  // 005B2BE4 mov esi, [esi]
    c.edx = R32(c.esi);  // 005B2BE6 mov edx, [esi]
    Push(c, c.ecx);  // 005B2BE8 push ecx
    c.eax = c.esp;  // 005B2BE9 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005B2BEB mov [esp+0x1C], esp
    W32(c.eax, c.edx);  // 005B2BEF mov [eax], edx
    CallAt(c, 0x00593690, 0x005B2BF6);  // 005B2BF1 call 0x00593690
    Push(c, 0x3F800000u);  // 005B2BF6 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x005B2C00);  // 005B2BFB call 0x0011E4F0
    c.esi = R32(0x921E54u);  // 005B2C00 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xC9Cu);  // 005B2C06 mov eax, [esi+0xC9C]
    c.esi = c.esi + 0xC94u;  // 005B2C0C add esi, 0xC94
    c.edi = 0x5u;  // 005B2C12 mov edi, 0x05
    c.esp = c.esp + 0x14u;  // 005B2C17 add esp, 0x14
    ua = c.eax; ub = c.edi;
    c.ebp = 0x7u;  // 005B2C1C mov ebp, 0x07
    if (ua <= ub) {  // 005B2C21 jnbe 0x005B2C2E
        Push(c, 0x9u);  // 005B2C23 push 0x09
        Push(c, 0x6u);  // 005B2C25 push 0x06
        c.ecx = c.esi;  // 005B2C27 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005B2C2E);  // 005B2C29 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005B2C2E mov eax, [esi]
    Push(c, c.ecx);  // 005B2C30 push ecx
    c.ecx = c.esp;  // 005B2C31 mov ecx, esp
    Push(c, c.edi);  // 005B2C33 push edi
    c.eax = c.eax + 0x14u;  // 005B2C34 add eax, 0x14
    c.eax = R32(c.eax);  // 005B2C37 mov eax, [eax]
    Push(c, c.ebp);  // 005B2C39 push ebp
    W8(c.ecx, uint8_t(0x1u));  // 005B2C3A mov byte ptr [ecx], 0x01
    Push(c, c.ecx);  // 005B2C3D push ecx
    c.ecx = c.esp;  // 005B2C3E mov ecx, esp
    W32(c.ecx, c.eax);  // 005B2C40 mov [ecx], eax
    CallAt(c, 0x00593690, 0x005B2C47);  // 005B2C42 call 0x00593690
    c.esi = R32(0x921E54u);  // 005B2C47 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0xC9Cu);  // 005B2C4D mov eax, [esi+0xC9C]
    c.esi = c.esi + 0xC94u;  // 005B2C53 add esi, 0xC94
    c.esp = c.esp + 0x10u;  // 005B2C59 add esp, 0x10
    ua = c.eax;
    c.edi = 0x6u;  // 005B2C5E mov edi, 0x06
    c.ebp = 0x7u;  // 005B2C63 mov ebp, 0x07
    if (int32_t(ua) == 0) {  // 005B2C68 jnbe 0x005B2C75
        Push(c, 0x4u);  // 005B2C6A push 0x04
        Push(c, 0x1u);  // 005B2C6C push 0x01
        c.ecx = c.esi;  // 005B2C6E mov ecx, esi
        CallAt(c, 0x00015A90, 0x005B2C75);  // 005B2C70 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 005B2C75 mov esi, [esi]
    c.eax = R32(c.esi);  // 005B2C77 mov eax, [esi]
    Push(c, c.ecx);  // 005B2C79 push ecx
    c.ecx = c.esp;  // 005B2C7A mov ecx, esp
    Push(c, c.edi);  // 005B2C7C push edi
    Push(c, c.ebp);  // 005B2C7D push ebp
    W8(c.ecx, uint8_t(0x1u));  // 005B2C7E mov byte ptr [ecx], 0x01
    Push(c, c.ecx);  // 005B2C81 push ecx
    c.ecx = c.esp;  // 005B2C82 mov ecx, esp
    W32(c.ecx, c.eax);  // 005B2C84 mov [ecx], eax
    CallAt(c, 0x00593690, 0x005B2C8B);  // 005B2C86 call 0x00593690
    c.esp = c.esp + 0x10u;  // 005B2C8B add esp, 0x10
loc_005B2C8E:
    c.ecx = R32(c.esp + 0x1Cu);  // 005B2C8E mov ecx, [esp+0x1C]
    c.edi = Pop(c);  // 005B2C92 pop edi
    c.esi = Pop(c);  // 005B2C93 pop esi
    W32(c.fs_base, c.ecx);  // 005B2C94 mov fs:[0x00000000], ecx
    c.ebp = Pop(c);  // 005B2C9B pop ebp
    c.esp = c.esp + 0x1Cu;  // 005B2C9C add esp, 0x1C
    return Ret(c);  // 005B2C9F ret
}

// BroLvl_liberator_LevelScript_liberator_InternalMain_WaitTill_5B33A0 (005B33A0): the texts liberator_nolock, liberator_skipdialog, DebugMode, cl_disable_ads, liberator_skipto, checkpoint, SKIPPING INTRO, MX_LIB01_Intro, liberator, liberator_excludeparticles; calls DynArray_Resize4_PROLOGUE, ScriptString_FromText, ScriptString_Release, ScrValue_GetString22D8, Scr_HashScriptString, ScrCall_SendGameMessageBoldCStr_LIBEATOR, ScriptString_SetText, ScrThread_StartFunctor168, BroLvl_libeator_Thunk_24D940_SetupShipsAndTurrets_r_testshadow, BroLvl_liberator_SetupNavalTargets, BroLvl_liberator_SetupFlightDirections, BroLvl_liberator_InitAceStarts, BroLvl_liberator_InitBombTargets, BroLvl_liberator_InvisibleTurret, BroLvl_liberator_IntroDialogue, BroLvl_liberator_ThreadImport59A8D0, BroLvl_liberator_UseSettings, Scr_AddThreadImport, Scr_WaitTill, BroLvl_liberator_DeleteGarbage, FUN_0058a060, ScrField_h226a4d8b_LIBEATOR_56B8E0, BroLvl_liberator_CheckNoLock, Scr_Wait, BroLvl_liberator_ReadStringArgs, BroLvl_liberator_PlayBomberDamageSound, FUN_005b2cd0; the script interface's 0x9222DC, 0x9222E4, 0x922308, 0x922928, 0x92216C, 0x9222E8, 0x922588, 0x922568, 0x922564, 0x922BA0, 0x92252C, 0x9227FC, 0x922BA4, 0x922844; an SEH frame
void BroLvl_liberator_LevelScript_liberator_InternalMain_WaitTill_5B33A0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 005B33A0 mov eax, fs:[0x00000000]
    c.ecx = R32(0x921E68u);  // 005B33A6 mov ecx, [0x00921E68]
    Push(c, 0xFFFFFFFFu);  // 005B33AC push 0xFFFFFFFF
    Push(c, 0x34DF55u);  // 005B33AE push 0x34DF55
    Push(c, c.eax);  // 005B33B3 push eax
    c.eax = R32(0x921E54u);  // 005B33B4 mov eax, [0x00921E54]
    W32(c.fs_base, c.esp);  // 005B33B9 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x20u;  // 005B33C0 sub esp, 0x20
    Push(c, c.ebx);  // 005B33C3 push ebx
    W32(c.eax + 0x7F8u, c.ecx);  // 005B33C4 mov [eax+0x7F8], ecx
    c.edx = R32(0x921E54u);  // 005B33CA mov edx, [0x00921E54]
    Push(c, c.ebp);  // 005B33D0 push ebp
    c.ebx = 0u;  // 005B33D1 xor ebx, ebx
    Push(c, c.esi);  // 005B33D3 push esi
    W32(c.edx + 0xA44u, c.ebx);  // 005B33D4 mov [edx+0xA44], ebx
    c.esi = R32(0x921E54u);  // 005B33DA mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0x86Cu);  // 005B33E0 mov eax, [esi+0x86C]
    c.esi = c.esi + 0x864u;  // 005B33E6 add esi, 0x864
    ua = c.eax; ub = c.ebx;
    Push(c, c.edi);  // 005B33EE push edi
    c.ebp = 0x1u;  // 005B33EF mov ebp, 0x01
    if (ua <= ub) {  // 005B33F4 jnbe 0x005B3400
        Push(c, 0x4u);  // 005B33F6 push 0x04
        Push(c, c.ebp);  // 005B33F8 push ebp
        c.ecx = c.esi;  // 005B33F9 mov ecx, esi
        CallAt(c, 0x0045CAD0, 0x005B3400);  // 005B33FB call 0x0045CAD0
    }
    c.esi = R32(c.esi);  // 005B3400 mov esi, [esi]
    W32(c.esi, c.ebx);  // 005B3402 mov [esi], ebx
    c.esi = R32(0x921E54u);  // 005B3404 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0x86Cu);  // 005B340A mov eax, [esi+0x86C]
    c.esi = c.esi + 0x864u;  // 005B3410 add esi, 0x864
    ua = c.eax; ub = c.ebp;
    c.edi = 0x2u;  // 005B3418 mov edi, 0x02
    if (ua <= ub) {  // 005B341D jnbe 0x005B3429
        Push(c, 0x5u);  // 005B341F push 0x05
        Push(c, c.edi);  // 005B3421 push edi
        c.ecx = c.esi;  // 005B3422 mov ecx, esi
        CallAt(c, 0x0045CAD0, 0x005B3429);  // 005B3424 call 0x0045CAD0
    }
    c.eax = R32(c.esi);  // 005B3429 mov eax, [esi]
    c.eax = c.eax + 0x4u;  // 005B342B add eax, 0x04
    W32(c.eax, c.ebx);  // 005B342E mov [eax], ebx
    c.esi = R32(0x921E54u);  // 005B3430 mov esi, [0x00921E54]
    c.eax = R32(c.esi + 0x86Cu);  // 005B3436 mov eax, [esi+0x86C]
    c.esi = c.esi + 0x864u;  // 005B343C add esi, 0x864
    if (c.eax <= c.edi) {  // 005B3444 jnbe 0x005B3451
        Push(c, 0x6u);  // 005B3446 push 0x06
        Push(c, 0x3u);  // 005B3448 push 0x03
        c.ecx = c.esi;  // 005B344A mov ecx, esi
        CallAt(c, 0x0045CAD0, 0x005B3451);  // 005B344C call 0x0045CAD0
    }
    c.eax = R32(c.esi);  // 005B3451 mov eax, [esi]
    W32(c.eax + 0x8u, c.ebx);  // 005B3453 mov [eax+0x08], ebx
    c.eax = c.eax + 0x8u;  // 005B3456 add eax, 0x08
    c.eax = R32(0x921E54u);  // 005B3459 mov eax, [0x00921E54]
    W8(c.eax + 0xDB0u, uint8_t((c.ebx & 0xFF)));  // 005B345E mov byte ptr [eax+0xDB0], bl
    c.ecx = R32(0x921E54u);  // 005B3464 mov ecx, [0x00921E54]
    W8(c.ecx + 0xC40u, uint8_t((c.ebx & 0xFF)));  // 005B346A mov byte ptr [ecx+0xC40], bl
    c.edx = R32(0x921E54u);  // 005B3470 mov edx, [0x00921E54]
    Push(c, 0x808724u);  // 005B3476 push 0x808724
    c.ecx = c.esp + 0x20u;  // 005B347B lea ecx, [esp+0x20]
    W32(c.edx + 0xAACu, c.ebx);  // 005B347F mov [edx+0xAAC], ebx
    CallAt(c, 0x0011EB50, 0x005B348A);  // 005B3485 call 0x0011EB50
    c.eax = R32(c.eax);  // 005B348A mov eax, [eax]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x38u, c.ebx);  // 005B348E mov [esp+0x38], ebx
    if (ua != ub) {  // 005B3492 jz 0x005B3499
        c.eax = c.eax + 0x6u;  // 005B3494 add eax, 0x06
        goto loc_005B349B;  // 005B3497 jmp 0x005B349B
    }
    c.eax = 0u;  // 005B3499 xor eax, eax
loc_005B349B:
    Push(c, c.eax);  // 005B349B push eax
    CallAt(c, R32(0x9222DCu), 0x005B34A2);  // 005B349C call [0x009222DC]
    c.ecx = R32(0x921E54u);  // 005B34A2 mov ecx, [0x00921E54]
    W32(c.ecx + 0x970u, c.eax);  // 005B34A8 mov [ecx+0x970], eax
    c.esi = c.esi | 0xFFFFFFFFu;  // 005B34AE or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x4u;  // 005B34B1 add esp, 0x04
    c.ecx = c.esp + 0x1Cu;  // 005B34B4 lea ecx, [esp+0x1C]
    W32(c.esp + 0x38u, c.esi);  // 005B34B8 mov [esp+0x38], esi
    CallAt(c, 0x0011D640, 0x005B34C1);  // 005B34BC call 0x0011D640
    c.eax = R32(0x921E54u);  // 005B34C1 mov eax, [0x00921E54]
    c.ecx = R32(c.eax + 0x970u);  // 005B34C6 mov ecx, [eax+0x970]
    if (c.ecx == R32(0x922EC0u)) {  // 005B34D2 jnz 0x005B34DF
        W32(c.eax + 0x970u, c.ebx);  // 005B34D4 mov [eax+0x970], ebx
        c.eax = R32(0x921E54u);  // 005B34DA mov eax, [0x00921E54]
    }
    c.ecx = R32(c.eax + 0x970u);  // 005B34DF mov ecx, [eax+0x970]
    if (c.ecx == c.ebx) goto loc_005B34F3;  // 005B34E7 jz 0x005B34F3
    if (c.ecx == c.ebp) goto loc_005B34F3;  // 005B34EB jz 0x005B34F3
    W32(c.eax + 0x970u, c.ebx);  // 005B34ED mov [eax+0x970], ebx
loc_005B34F3:
    Push(c, 0x80870Cu);  // 005B34F3 push 0x80870C
    c.ecx = c.esp + 0x20u;  // 005B34F8 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x005B3501);  // 005B34FC call 0x0011EB50
    c.eax = R32(c.eax);  // 005B3501 mov eax, [eax]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x38u, c.ebp);  // 005B3505 mov [esp+0x38], ebp
    if (ua != ub) {  // 005B3509 jz 0x005B3510
        c.eax = c.eax + 0x6u;  // 005B350B add eax, 0x06
        goto loc_005B3512;  // 005B350E jmp 0x005B3512
    }
    c.eax = 0u;  // 005B3510 xor eax, eax
loc_005B3512:
    Push(c, c.eax);  // 005B3512 push eax
    CallAt(c, R32(0x9222DCu), 0x005B3519);  // 005B3513 call [0x009222DC]
    c.edx = R32(0x921E54u);  // 005B3519 mov edx, [0x00921E54]
    c.esp = c.esp + 0x4u;  // 005B351F add esp, 0x04
    c.ecx = c.esp + 0x1Cu;  // 005B3522 lea ecx, [esp+0x1C]
    W32(c.edx + 0xA90u, c.eax);  // 005B3526 mov [edx+0xA90], eax
    W32(c.esp + 0x38u, c.esi);  // 005B352C mov [esp+0x38], esi
    CallAt(c, 0x0011D640, 0x005B3535);  // 005B3530 call 0x0011D640
    c.ecx = R32(0x921E54u);  // 005B3535 mov ecx, [0x00921E54]
    c.eax = R32(c.ecx + 0xA90u);  // 005B353B mov eax, [ecx+0xA90]
    if (c.eax == R32(0x922EC0u)) {  // 005B3547 jnz 0x005B354F
        W32(c.ecx + 0xA90u, c.ebx);  // 005B3549 mov [ecx+0xA90], ebx
    }
    Push(c, 0x808700u);  // 005B354F push 0x808700
    c.ecx = c.esp + 0x20u;  // 005B3554 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x005B355D);  // 005B3558 call 0x0011EB50
    c.eax = R32(c.eax);  // 005B355D mov eax, [eax]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x38u, c.edi);  // 005B3561 mov [esp+0x38], edi
    if (ua != ub) {  // 005B3565 jz 0x005B356C
        c.eax = c.eax + 0x6u;  // 005B3567 add eax, 0x06
        goto loc_005B356E;  // 005B356A jmp 0x005B356E
    }
    c.eax = 0u;  // 005B356C xor eax, eax
loc_005B356E:
    Push(c, c.eax);  // 005B356E push eax
    CallAt(c, R32(0x9222DCu), 0x005B3575);  // 005B356F call [0x009222DC]
    c.ecx = R32(0x921E54u);  // 005B3575 mov ecx, [0x00921E54]
    c.esp = c.esp + 0x4u;  // 005B357B add esp, 0x04
    SetLow8(c.eax, (c.eax != c.ebx) ? 1u : 0u);  // 005B3580 setnz al
    W8(c.ecx + 0xB68u, uint8_t((c.eax & 0xFF)));  // 005B3583 mov byte ptr [ecx+0xB68], al
    c.ecx = c.esp + 0x1Cu;  // 005B3589 lea ecx, [esp+0x1C]
    W32(c.esp + 0x38u, c.esi);  // 005B358D mov [esp+0x38], esi
    CallAt(c, 0x0011D640, 0x005B3596);  // 005B3591 call 0x0011D640
    c.ecx = R32(0x921E54u);  // 005B3596 mov ecx, [0x00921E54]
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0xB68u)));  // 005B359C mov al, byte ptr [ecx+0xB68]
    if ((c.eax & 0xFF) == uint32_t(R8(0x922ED0u))) goto loc_005B35B7;  // 005B35A8 jz 0x005B35B7
    if ((c.eax & 0xFF) == (c.ebx & 0xFF)) goto loc_005B35B7;  // 005B35AC jz 0x005B35B7
    W8(c.ecx + 0xB68u, uint8_t(0x1u));  // 005B35AE mov byte ptr [ecx+0xB68], 0x01
    goto loc_005B35BD;  // 005B35B5 jmp 0x005B35BD
loc_005B35B7:
    W8(c.ecx + 0xB68u, uint8_t((c.ebx & 0xFF)));  // 005B35B7 mov byte ptr [ecx+0xB68], bl
loc_005B35BD:
    Push(c, 0x82E098u);  // 005B35BD push 0x82E098
    Push(c, 0x834394u);  // 005B35C2 push 0x834394
    CallAt(c, R32(0x9222E4u), 0x005B35CD);  // 005B35C7 call [0x009222E4]
    Push(c, 0x8086ECu);  // 005B35CD push 0x8086EC
    CallAt(c, R32(0x9222DCu), 0x005B35D8);  // 005B35D2 call [0x009222DC]
    c.edx = c.esp + 0x24u;  // 005B35D8 lea edx, [esp+0x24]
    c.edi = c.eax;  // 005B35DC mov edi, eax
    Push(c, 0x8353B8u);  // 005B35DE push 0x8353B8
    Push(c, c.edx);  // 005B35E3 push edx
    W32(c.esp + 0x24u, c.edi);  // 005B35E4 mov [esp+0x24], edi
    CallAt(c, 0x0011A6B0, 0x005B35ED);  // 005B35E8 call 0x0011A6B0
    c.esp = c.esp + 0x14u;  // 005B35ED add esp, 0x14
    ua = R32(c.esp + 0x18u); ub = c.ebx;
    W32(c.esp + 0x38u, 0x3u);  // 005B35F4 mov dword ptr [esp+0x38], 0x03
    if (ua == ub) goto loc_005B367A;  // 005B35FC jz 0x005B367A
    c.eax = c.esp + 0x18u;  // 005B35FE lea eax, [esp+0x18]
    Push(c, c.eax);  // 005B3602 push eax
    c.ecx = c.esp + 0x20u;  // 005B3603 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 005B3607 push ecx
    CallAt(c, 0x0011D8B0, 0x005B360D);  // 005B3608 call 0x0011D8B0
    c.eax = R32(c.esp + 0x24u);  // 005B360D mov eax, [esp+0x24]
    c.esp = c.esp + 0x8u;  // 005B3611 add esp, 0x08
    if (c.eax == 0x274450B1u) {  // 005B3619 jnz 0x005B3636
        c.edi = 0x3u;  // 005B361B mov edi, 0x03
        Push(c, 0x8086DCu);  // 005B3620 push 0x8086DC
        W32(c.esp + 0x14u, c.edi);  // 005B3625 mov [esp+0x14], edi
        CallAt(c, 0x005B45B0, 0x005B362E);  // 005B3629 call 0x005B45B0
        c.esp = c.esp + 0x4u;  // 005B362E add esp, 0x04
        goto loc_005B36FE;  // 005B3631 jmp 0x005B36FE
    }
    if (c.eax == 0x274450B6u) {  // 005B363B jnz 0x005B3658
        c.edi = 0x4u;  // 005B363D mov edi, 0x04
        Push(c, 0x8086DCu);  // 005B3642 push 0x8086DC
        W32(c.esp + 0x14u, c.edi);  // 005B3647 mov [esp+0x14], edi
        CallAt(c, 0x005B45B0, 0x005B3650);  // 005B364B call 0x005B45B0
        c.esp = c.esp + 0x4u;  // 005B3650 add esp, 0x04
        goto loc_005B36FE;  // 005B3653 jmp 0x005B36FE
    }
    if (c.eax != 0x274450B5u) goto loc_005B367A;  // 005B365D jnz 0x005B367A
    c.edi = 0x7u;  // 005B365F mov edi, 0x07
    Push(c, 0x8086DCu);  // 005B3664 push 0x8086DC
    W32(c.esp + 0x14u, c.edi);  // 005B3669 mov [esp+0x14], edi
    CallAt(c, 0x005B45B0, 0x005B3672);  // 005B366D call 0x005B45B0
    c.esp = c.esp + 0x4u;  // 005B3672 add esp, 0x04
    goto loc_005B36FE;  // 005B3675 jmp 0x005B36FE
loc_005B367A:
    if (c.edi != c.ebx) {  // 005B367C jz 0x005B368D
        Push(c, 0x8086DCu);  // 005B367E push 0x8086DC
        CallAt(c, 0x005B45B0, 0x005B3688);  // 005B3683 call 0x005B45B0
        c.esp = c.esp + 0x4u;  // 005B3688 add esp, 0x04
        goto loc_005B36FE;  // 005B368B jmp 0x005B36FE
    }
    Push(c, 0x8086CCu);  // 005B368D push 0x8086CC
    c.ecx = c.esp + 0x18u;  // 005B3692 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005B369B);  // 005B3696 call 0x0011EB50
    c.edx = c.esp + 0x14u;  // 005B369B lea edx, [esp+0x14]
    Push(c, c.edx);  // 005B369F push edx
    W8(c.esp + 0x3Cu, uint8_t(0x4u));  // 005B36A0 mov byte ptr [esp+0x3C], 0x04
    CallAt(c, R32(0x922308u), 0x005B36AB);  // 005B36A5 call [0x00922308]
    c.esp = c.esp + 0x4u;  // 005B36AB add esp, 0x04
    c.ecx = c.esp + 0x14u;  // 005B36AE lea ecx, [esp+0x14]
    W8(c.esp + 0x38u, uint8_t(0x3u));  // 005B36B2 mov byte ptr [esp+0x38], 0x03
    CallAt(c, 0x0011D640, 0x005B36BC);  // 005B36B7 call 0x0011D640
    c.ecx = R32(0x921E54u);  // 005B36BC mov ecx, [0x00921E54]
    Push(c, 0x82CC0Cu);  // 005B36C2 push 0x82CC0C
    c.ecx = c.ecx + 0x1C4u;  // 005B36C7 add ecx, 0x1C4
    CallAt(c, 0x0011DD20, 0x005B36D2);  // 005B36CD call 0x0011DD20
    c.eax = R32(0x921E54u);  // 005B36D2 mov eax, [0x00921E54]
    if (c.eax != c.ebx) {  // 005B36D9 jz 0x005B36E0
        c.eax = c.eax + 0x4u;  // 005B36DB add eax, 0x04
        goto loc_005B36E2;  // 005B36DE jmp 0x005B36E2
    }
    c.eax = 0u;  // 005B36E0 xor eax, eax
loc_005B36E2:
    c.eax = R32(c.eax);  // 005B36E2 mov eax, [eax]
    Push(c, c.ecx);  // 005B36E4 push ecx
    c.ecx = c.esp;  // 005B36E5 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 005B36E7 mov [esp+0x20], esp
    Push(c, 0x1373B0u);  // 005B36EB push 0x1373B0
    Push(c, c.ebx);  // 005B36F0 push ebx
    Push(c, c.ebx);  // 005B36F1 push ebx
    Push(c, c.ebx);  // 005B36F2 push ebx
    Push(c, c.ebx);  // 005B36F3 push ebx
    W32(c.ecx, c.eax);  // 005B36F4 mov [ecx], eax
    CallAt(c, 0x0011B4D0, 0x005B36FB);  // 005B36F6 call 0x0011B4D0
    c.esp = c.esp + 0x18u;  // 005B36FB add esp, 0x18
loc_005B36FE:
    CallAt(c, 0x005B0AC0, 0x005B3703);  // 005B36FE call 0x005B0AC0
    CallAt(c, 0x00582670, 0x005B3708);  // 005B3703 call 0x00582670
    CallAt(c, 0x00599300, 0x005B370D);  // 005B3708 call 0x00599300
    CallAt(c, 0x005798C0, 0x005B3712);  // 005B370D call 0x005798C0
    CallAt(c, 0x00579A70, 0x005B3717);  // 005B3712 call 0x00579A70
    CallAt(c, 0x00599830, 0x005B371C);  // 005B3717 call 0x00599830
    CallAt(c, 0x00593830, 0x005B3721);  // 005B371C call 0x00593830
    CallAt(c, 0x0059A8D0, 0x005B3726);  // 005B3721 call 0x0059A8D0
    c.eax = R32(0x921E54u);  // 005B3726 mov eax, [0x00921E54]
    if (c.eax != c.ebx) {  // 005B372D jz 0x005B3734
        c.ecx = c.eax + 0x4u;  // 005B372F lea ecx, [eax+0x04]
        goto loc_005B3736;  // 005B3732 jmp 0x005B3736
    }
    c.ecx = 0u;  // 005B3734 xor ecx, ecx
loc_005B3736:
    Push(c, c.ecx);  // 005B3736 push ecx
    c.ecx = R32(c.ecx);  // 005B3737 mov ecx, [ecx]
    c.eax = c.esp;  // 005B3739 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 005B373B mov [esp+0x20], esp
    W32(c.eax, c.ecx);  // 005B373F mov [eax], ecx
    CallAt(c, 0x005817C0, 0x005B3746);  // 005B3741 call 0x005817C0
    Push(c, 0x82E098u);  // 005B3746 push 0x82E098
    Push(c, 0x834394u);  // 005B374B push 0x834394
    CallAt(c, R32(0x9222E4u), 0x005B3756);  // 005B3750 call [0x009222E4]
    c.esp = c.esp + 0xCu;  // 005B3756 add esp, 0x0C
    if (c.edi != c.ebx) goto loc_005B379B;  // 005B375B jnz 0x005B379B
    c.esi = R32(0x921E68u);  // 005B375D mov esi, [0x00921E68]
    Push(c, 0x14u);  // 005B3763 push 0x14
    CallAt(c, R32(0x922928u), 0x005B376B);  // 005B3765 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005B376B add esp, 0x04
    if (c.eax != c.ebx) {  // 005B3770 jz 0x005B378A
        W32(c.eax, 0x7FFB9Cu);  // 005B3772 mov dword ptr [eax], 0x7FFB9C
        W32(c.eax + 0x4u, 0x597C00u);  // 005B3778 mov dword ptr [eax+0x04], 0x597C00
        W32(c.eax + 0x8u, c.esi);  // 005B377F mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ebp);  // 005B3782 mov [eax+0x0C], ebp
        W32(c.eax + 0x10u, c.ebp);  // 005B3785 mov [eax+0x10], ebp
        goto loc_005B378C;  // 005B3788 jmp 0x005B378C
    }
    c.eax = 0u;  // 005B378A xor eax, eax
loc_005B378C:
    Push(c, c.ebx);  // 005B378C push ebx
    Push(c, c.eax);  // 005B378D push eax
    Push(c, c.esi);  // 005B378E push esi
    Push(c, c.ebx);  // 005B378F push ebx
    Push(c, c.ebx);  // 005B3790 push ebx
    Push(c, c.ebx);  // 005B3791 push ebx
    CallAt(c, R32(0x92216Cu), 0x005B3798);  // 005B3792 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 005B3798 add esp, 0x18
loc_005B379B:
    Push(c, 0x8086B0u);  // 005B379B push 0x8086B0
    CallAt(c, R32(0x9222DCu), 0x005B37A6);  // 005B37A0 call [0x009222DC]
    c.ecx = R32(0x922EC0u);  // 005B37A6 mov ecx, [0x00922EC0]
    c.esp = c.esp + 0x4u;  // 005B37AC add esp, 0x04
    if (c.eax == c.ecx) {  // 005B37B1 jnz 0x005B37C4
        Push(c, c.ebx);  // 005B37B3 push ebx
        Push(c, 0x8086B0u);  // 005B37B4 push 0x8086B0
        CallAt(c, R32(0x9222E8u), 0x005B37BF);  // 005B37B9 call [0x009222E8]
        c.esp = c.esp + 0x8u;  // 005B37BF add esp, 0x08
        c.eax = 0u;  // 005B37C2 xor eax, eax
    }
    ua = c.eax; ub = c.ebx;
    c.eax = c.eax - c.ebx;  // 005B37C4 sub eax, ebx
    if (ua == ub) goto loc_005B386A;  // 005B37C6 jz 0x005B386A
    c.eax = c.eax - 1u;  // 005B37CC dec eax
    if (c.eax == 0) goto loc_005B3818;  // 005B37CD jz 0x005B3818
    c.eax = c.eax - 1u;  // 005B37CF dec eax
    if (c.eax != 0) goto loc_005B38DF;  // 005B37D0 jnz 0x005B38DF
    c.eax = R32(0x921E54u);  // 005B37D6 mov eax, [0x00921E54]
    if (c.eax != c.ebx) {  // 005B37DD jz 0x005B37E4
        c.eax = c.eax + 0x4u;  // 005B37DF add eax, 0x04
        goto loc_005B37E6;  // 005B37E2 jmp 0x005B37E6
    }
    c.eax = 0u;  // 005B37E4 xor eax, eax
loc_005B37E6:
    c.esi = R32(c.eax);  // 005B37E6 mov esi, [eax]
    Push(c, 0xCu);  // 005B37E8 push 0x0C
    CallAt(c, R32(0x922928u), 0x005B37F0);  // 005B37EA call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005B37F0 add esp, 0x04
    if (c.eax == c.ebx) goto loc_005B385A;  // 005B37F5 jz 0x005B385A
    Push(c, c.ebx);  // 005B37F7 push ebx
    Push(c, c.eax);  // 005B37F8 push eax
    Push(c, c.esi);  // 005B37F9 push esi
    Push(c, c.ebx);  // 005B37FA push ebx
    Push(c, c.ebx);  // 005B37FB push ebx
    W32(c.eax, 0x7F5BA0u);  // 005B37FC mov dword ptr [eax], 0x7F5BA0
    W32(c.eax + 0x4u, 0x574E70u);  // 005B3802 mov dword ptr [eax+0x04], 0x574E70
    Push(c, c.ebx);  // 005B3809 push ebx
    W32(c.eax + 0x8u, c.esi);  // 005B380A mov [eax+0x08], esi
    CallAt(c, R32(0x92216Cu), 0x005B3813);  // 005B380D call [0x0092216C]
    goto loc_005B38DC;  // 005B3813 jmp 0x005B38DC
loc_005B3818:
    c.eax = R32(0x921E54u);  // 005B3818 mov eax, [0x00921E54]
    if (c.eax != c.ebx) {  // 005B381F jz 0x005B3826
        c.eax = c.eax + 0x4u;  // 005B3821 add eax, 0x04
        goto loc_005B3828;  // 005B3824 jmp 0x005B3828
    }
    c.eax = 0u;  // 005B3826 xor eax, eax
loc_005B3828:
    c.esi = R32(c.eax);  // 005B3828 mov esi, [eax]
    Push(c, 0xCu);  // 005B382A push 0x0C
    CallAt(c, R32(0x922928u), 0x005B3832);  // 005B382C call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005B3832 add esp, 0x04
    if (c.eax == c.ebx) goto loc_005B385A;  // 005B3837 jz 0x005B385A
    Push(c, c.ebx);  // 005B3839 push ebx
    Push(c, c.eax);  // 005B383A push eax
    Push(c, c.esi);  // 005B383B push esi
    Push(c, c.ebx);  // 005B383C push ebx
    Push(c, c.ebx);  // 005B383D push ebx
    W32(c.eax, 0x7F5BA0u);  // 005B383E mov dword ptr [eax], 0x7F5BA0
    W32(c.eax + 0x4u, 0x574B70u);  // 005B3844 mov dword ptr [eax+0x04], 0x574B70
    Push(c, c.ebx);  // 005B384B push ebx
    W32(c.eax + 0x8u, c.esi);  // 005B384C mov [eax+0x08], esi
    CallAt(c, R32(0x92216Cu), 0x005B3855);  // 005B384F call [0x0092216C]
    goto loc_005B38DC;  // 005B3855 jmp 0x005B38DC
loc_005B385A:
    Push(c, c.ebx);  // 005B385A push ebx
    c.eax = 0u;  // 005B385B xor eax, eax
    Push(c, c.eax);  // 005B385D push eax
    Push(c, c.esi);  // 005B385E push esi
    Push(c, c.ebx);  // 005B385F push ebx
    Push(c, c.ebx);  // 005B3860 push ebx
    Push(c, c.ebx);  // 005B3861 push ebx
    CallAt(c, R32(0x92216Cu), 0x005B3868);  // 005B3862 call [0x0092216C]
    goto loc_005B38DC;  // 005B3868 jmp 0x005B38DC
loc_005B386A:
    c.eax = R32(0x921E54u);  // 005B386A mov eax, [0x00921E54]
    if (c.eax != c.ebx) {  // 005B3871 jz 0x005B3878
        c.eax = c.eax + 0x4u;  // 005B3873 add eax, 0x04
        goto loc_005B387A;  // 005B3876 jmp 0x005B387A
    }
    c.eax = 0u;  // 005B3878 xor eax, eax
loc_005B387A:
    c.esi = R32(c.eax);  // 005B387A mov esi, [eax]
    Push(c, 0xCu);  // 005B387C push 0x0C
    CallAt(c, R32(0x922928u), 0x005B3884);  // 005B387E call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005B3884 add esp, 0x04
    if (c.eax != c.ebx) {  // 005B3889 jz 0x005B389D
        W32(c.eax, 0x7F5BA0u);  // 005B388B mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x574B70u);  // 005B3891 mov dword ptr [eax+0x04], 0x574B70
        W32(c.eax + 0x8u, c.esi);  // 005B3898 mov [eax+0x08], esi
        goto loc_005B389F;  // 005B389B jmp 0x005B389F
    }
    c.eax = 0u;  // 005B389D xor eax, eax
loc_005B389F:
    Push(c, c.ebx);  // 005B389F push ebx
    Push(c, c.eax);  // 005B38A0 push eax
    Push(c, c.esi);  // 005B38A1 push esi
    Push(c, c.ebx);  // 005B38A2 push ebx
    Push(c, c.ebx);  // 005B38A3 push ebx
    Push(c, c.ebx);  // 005B38A4 push ebx
    CallAt(c, R32(0x92216Cu), 0x005B38AB);  // 005B38A5 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 005B38AB add esp, 0x18
    if (c.edi == 0x7u) goto loc_005B38DF;  // 005B38B1 jz 0x005B38DF
    c.eax = R32(0x921E54u);  // 005B38B3 mov eax, [0x00921E54]
    if (c.eax != c.ebx) {  // 005B38BA jz 0x005B38C1
        c.eax = c.eax + 0x4u;  // 005B38BC add eax, 0x04
        goto loc_005B38C3;  // 005B38BF jmp 0x005B38C3
    }
    c.eax = 0u;  // 005B38C1 xor eax, eax
loc_005B38C3:
    c.edx = R32(c.eax);  // 005B38C3 mov edx, [eax]
    Push(c, c.ecx);  // 005B38C5 push ecx
    c.ecx = c.esp;  // 005B38C6 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 005B38C8 mov [esp+0x20], esp
    Push(c, 0x574E70u);  // 005B38CC push 0x574E70
    Push(c, c.ebx);  // 005B38D1 push ebx
    Push(c, c.ebx);  // 005B38D2 push ebx
    Push(c, c.ebx);  // 005B38D3 push ebx
    Push(c, c.ebx);  // 005B38D4 push ebx
    W32(c.ecx, c.edx);  // 005B38D5 mov [ecx], edx
    CallAt(c, 0x0011A910, 0x005B38DC);  // 005B38D7 call 0x0011A910
loc_005B38DC:
    c.esp = c.esp + 0x18u;  // 005B38DC add esp, 0x18
loc_005B38DF:
    c.eax = R32(0x921E54u);  // 005B38DF mov eax, [0x00921E54]
    if (c.eax != c.ebx) {  // 005B38E6 jz 0x005B38ED
        c.ecx = c.eax + 0x4u;  // 005B38E8 lea ecx, [eax+0x04]
        goto loc_005B38EF;  // 005B38EB jmp 0x005B38EF
    }
    c.ecx = 0u;  // 005B38ED xor ecx, ecx
loc_005B38EF:
    c.eax = 0x27469FBCu;  // 005B38EF mov eax, 0x27469FBC
    Push(c, c.eax);  // 005B38F4 push eax
    Push(c, c.ecx);  // 005B38F5 push ecx
    c.ecx = R32(c.ecx);  // 005B38F6 mov ecx, [ecx]
    c.eax = c.esp;  // 005B38F8 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 005B38FA mov [esp+0x24], esp
    W32(c.eax, c.ecx);  // 005B38FE mov [eax], ecx
    CallAt(c, 0x0011E570, 0x005B3905);  // 005B3900 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 005B3905 add esp, 0x08
    CallAt(c, 0x00575140, 0x005B390D);  // 005B3908 call 0x00575140
    if (c.edi != c.ebx) goto loc_005B393F;  // 005B390F jnz 0x005B393F
    c.eax = R32(0x921E54u);  // 005B3911 mov eax, [0x00921E54]
    if (c.eax != c.ebx) {  // 005B3918 jz 0x005B391F
        c.eax = c.eax + 0x4u;  // 005B391A add eax, 0x04
        goto loc_005B3921;  // 005B391D jmp 0x005B3921
    }
    c.eax = 0u;  // 005B391F xor eax, eax
loc_005B3921:
    c.edx = R32(c.eax);  // 005B3921 mov edx, [eax]
    c.ecx = 0xCC232F0Fu;  // 005B3923 mov ecx, 0xCC232F0F
    Push(c, c.ecx);  // 005B3928 push ecx
    Push(c, c.ecx);  // 005B3929 push ecx
    c.ecx = c.esp;  // 005B392A mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 005B392C mov [esp+0x24], esp
    W32(c.ecx, c.edx);  // 005B3930 mov [ecx], edx
    CallAt(c, 0x0011E570, 0x005B3937);  // 005B3932 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 005B3937 add esp, 0x08
    goto loc_005B39F0;  // 005B393A jmp 0x005B39F0
loc_005B393F:
    c.eax = c.esp + 0x14u;  // 005B393F lea eax, [esp+0x14]
    Push(c, 0x8353B8u);  // 005B3943 push 0x8353B8
    Push(c, c.eax);  // 005B3948 push eax
    CallAt(c, 0x0011A6B0, 0x005B394E);  // 005B3949 call 0x0011A6B0
    c.esp = c.esp + 0x8u;  // 005B394E add esp, 0x08
    ua = R32(c.esp + 0x14u); ub = c.ebx;
    W8(c.esp + 0x38u, uint8_t(0x5u));  // 005B3955 mov byte ptr [esp+0x38], 0x05
    if (ua == ub) goto loc_005B39DA;  // 005B395A jz 0x005B39DA
    c.ecx = c.esp + 0x14u;  // 005B395C lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 005B3960 push ecx
    c.edx = c.esp + 0x20u;  // 005B3961 lea edx, [esp+0x20]
    Push(c, c.edx);  // 005B3965 push edx
    CallAt(c, 0x0011D8B0, 0x005B396B);  // 005B3966 call 0x0011D8B0
    c.eax = R32(c.esp + 0x24u);  // 005B396B mov eax, [esp+0x24]
    c.esp = c.esp + 0x8u;  // 005B396F add esp, 0x08
    if (c.eax != 0x274450B1u) goto loc_005B39A5;  // 005B3977 jnz 0x005B39A5
    c.eax = R32(0x921E54u);  // 005B3979 mov eax, [0x00921E54]
    ua = c.eax; ub = c.ebx;
    c.edi = 0x3u;  // 005B3980 mov edi, 0x03
    W32(c.esp + 0x10u, c.edi);  // 005B3985 mov [esp+0x10], edi
    if (ua != ub) {  // 005B3989 jz 0x005B3990
        c.eax = c.eax + 0x4u;  // 005B398B add eax, 0x04
        goto loc_005B3992;  // 005B398E jmp 0x005B3992
    }
    c.eax = 0u;  // 005B3990 xor eax, eax
loc_005B3992:
    c.eax = R32(c.eax);  // 005B3992 mov eax, [eax]
    Push(c, c.ecx);  // 005B3994 push ecx
    c.ecx = c.esp;  // 005B3995 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 005B3997 mov [esp+0x24], esp
    W32(c.ecx, c.eax);  // 005B399B mov [ecx], eax
    CallAt(c, 0x0058A060, 0x005B39A2);  // 005B399D call 0x0058A060
    c.esp = c.esp + 0x4u;  // 005B39A2 add esp, 0x04
loc_005B39A5:
    if (R32(c.esp + 0x1Cu) != 0x274450B6u) goto loc_005B39DA;  // 005B39AD jnz 0x005B39DA
    c.eax = R32(0x921E54u);  // 005B39AF mov eax, [0x00921E54]
    ua = c.eax; ub = c.ebx;
    c.edi = 0x4u;  // 005B39B6 mov edi, 0x04
    W32(c.esp + 0x10u, c.edi);  // 005B39BB mov [esp+0x10], edi
    if (ua != ub) {  // 005B39BF jz 0x005B39C5
        c.eax = c.eax + c.edi;  // 005B39C1 add eax, edi
        goto loc_005B39C7;  // 005B39C3 jmp 0x005B39C7
    }
    c.eax = 0u;  // 005B39C5 xor eax, eax
loc_005B39C7:
    c.edx = R32(c.eax);  // 005B39C7 mov edx, [eax]
    Push(c, c.ecx);  // 005B39C9 push ecx
    c.ecx = c.esp;  // 005B39CA mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 005B39CC mov [esp+0x24], esp
    W32(c.ecx, c.edx);  // 005B39D0 mov [ecx], edx
    CallAt(c, 0x0058A060, 0x005B39D7);  // 005B39D2 call 0x0058A060
    c.esp = c.esp + 0x4u;  // 005B39D7 add esp, 0x04
loc_005B39DA:
    c.ecx = c.esp + 0x14u;  // 005B39DA lea ecx, [esp+0x14]
    W8(c.esp + 0x38u, uint8_t(0x3u));  // 005B39DE mov byte ptr [esp+0x38], 0x03
    CallAt(c, 0x0011D640, 0x005B39E8);  // 005B39E3 call 0x0011D640
    if (c.edi != c.ebx) goto loc_005B3B70;  // 005B39EA jnz 0x005B3B70
loc_005B39F0:
    c.eax = R32(0x921E54u);  // 005B39F0 mov eax, [0x00921E54]
    c.eax = R32(c.eax + 0xD7Cu);  // 005B39F5 mov eax, [eax+0xD7C]
    Push(c, c.eax);  // 005B39FB push eax
    CallAt(c, R32(0x922588u), 0x005B3A02);  // 005B39FC call [0x00922588]
    c.ecx = R32(0x921E68u);  // 005B3A02 mov ecx, [0x00921E68]
    c.esp = c.esp + 0x4u;  // 005B3A08 add esp, 0x04
    if (c.eax == c.ecx) goto loc_005B3B56;  // 005B3A0D jz 0x005B3B56
    c.ecx = R32(0x921E54u);  // 005B3A13 mov ecx, [0x00921E54]
    c.eax = R32(c.ecx + 0xA7Cu);  // 005B3A19 mov eax, [ecx+0xA7C]
    Push(c, c.eax);  // 005B3A1F push eax
    CallAt(c, R32(0x922568u), 0x005B3A26);  // 005B3A20 call [0x00922568]
    c.edx = R32(0x921E54u);  // 005B3A26 mov edx, [0x00921E54]
    c.eax = R32(c.edx + 0xD7Cu);  // 005B3A2C mov eax, [edx+0xD7C]
    Push(c, c.eax);  // 005B3A32 push eax
    CallAt(c, R32(0x922564u), 0x005B3A39);  // 005B3A33 call [0x00922564]
    c.eax = R32(0x921E68u);  // 005B3A39 mov eax, [0x00921E68]
    Push(c, c.eax);  // 005B3A3E push eax
    c.ecx = c.esp + 0x30u;  // 005B3A3F lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 005B3A43 push ecx
    CallAt(c, R32(0x922BA0u), 0x005B3A4A);  // 005B3A44 call [0x00922BA0]
    c.esi = R32(c.eax);  // 005B3A4A mov esi, [eax]
    c.edi = R32(c.eax + 0x4u);  // 005B3A4C mov edi, [eax+0x04]
    c.ebp = R32(c.eax + 0x8u);  // 005B3A4F mov ebp, [eax+0x08]
    c.edx = R32(0x921E68u);  // 005B3A52 mov edx, [0x00921E68]
    c.esp = c.esp + 0xCu;  // 005B3A58 add esp, 0x0C
    c.eax = c.esp;  // 005B3A5B mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 005B3A5D mov [esp+0x24], esp
    W32(c.eax, c.edx);  // 005B3A61 mov [eax], edx
    CallAt(c, 0x0056B8E0, 0x005B3A68);  // 005B3A63 call 0x0056B8E0
    W32(c.eax, c.esi);  // 005B3A68 mov [eax], esi
    W32(c.eax + 0x4u, c.edi);  // 005B3A6A mov [eax+0x04], edi
    W32(c.eax + 0x8u, c.ebp);  // 005B3A6D mov [eax+0x08], ebp
    c.eax = R32(0x921E54u);  // 005B3A70 mov eax, [0x00921E54]
    c.ecx = R32(0x921E68u);  // 005B3A75 mov ecx, [0x00921E68]
    c.eax = R32(c.eax + 0xD7Cu);  // 005B3A7B mov eax, [eax+0xD7C]
    Push(c, c.ecx);  // 005B3A81 push ecx
    Push(c, c.eax);  // 005B3A82 push eax
    CallAt(c, R32(0x92252Cu), 0x005B3A89);  // 005B3A83 call [0x0092252C]
    c.eax = R32(0x921E68u);  // 005B3A89 mov eax, [0x00921E68]
    c.xmm[0] = X86Xmm{};  // 005B3A8E xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x83EFC8u));  // 005B3A91 movss xmm1, dword ptr [0x0083EFC8]
    c.edx = c.esp + 0x30u;  // 005B3A99 lea edx, [esp+0x30]
    Push(c, c.edx);  // 005B3A9D push edx
    Push(c, c.eax);  // 005B3A9E push eax
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 005B3A9F movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[1].u[0]);  // 005B3AA5 movss [esp+0x3C], xmm1
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 005B3AAB movss [esp+0x40], xmm0
    CallAt(c, R32(0x9227FCu), 0x005B3AB7);  // 005B3AB1 call [0x009227FC]
    c.esi = R32(0x921E68u);  // 005B3AB7 mov esi, [0x00921E68]
    Push(c, 0xCu);  // 005B3ABD push 0x0C
    CallAt(c, R32(0x922928u), 0x005B3AC5);  // 005B3ABF call [0x00922928]
    c.esp = c.esp + 0x18u;  // 005B3AC5 add esp, 0x18
    if (c.eax != c.ebx) {  // 005B3ACA jz 0x005B3ADE
        W32(c.eax, 0x7F5BA0u);  // 005B3ACC mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x575770u);  // 005B3AD2 mov dword ptr [eax+0x04], 0x575770
        W32(c.eax + 0x8u, c.esi);  // 005B3AD9 mov [eax+0x08], esi
        goto loc_005B3AE0;  // 005B3ADC jmp 0x005B3AE0
    }
    c.eax = 0u;  // 005B3ADE xor eax, eax
loc_005B3AE0:
    Push(c, c.ebx);  // 005B3AE0 push ebx
    Push(c, c.eax);  // 005B3AE1 push eax
    Push(c, c.esi);  // 005B3AE2 push esi
    Push(c, c.ebx);  // 005B3AE3 push ebx
    Push(c, c.ebx);  // 005B3AE4 push ebx
    Push(c, c.ebx);  // 005B3AE5 push ebx
    CallAt(c, R32(0x92216Cu), 0x005B3AEC);  // 005B3AE6 call [0x0092216C]
    c.esp = c.esp + 0x14u;  // 005B3AEC add esp, 0x14
    c.eax = c.esp;  // 005B3AEF mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 005B3AF1 mov [esp+0x24], esp
    Push(c, c.ecx);  // 005B3AF5 push ecx
    W8(c.eax, uint8_t((c.ebx & 0xFF)));  // 005B3AF6 mov byte ptr [eax], bl
    c.ecx = R32(0x921E68u);  // 005B3AF8 mov ecx, [0x00921E68]
    c.eax = c.esp;  // 005B3AFE mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 005B3B00 mov [esp+0x28], esp
    W32(c.eax, c.ecx);  // 005B3B04 mov [eax], ecx
    CallAt(c, 0x0056C7F0, 0x005B3B0B);  // 005B3B06 call 0x0056C7F0
    c.xmm[0] = X86Xmm{};  // 005B3B0B xorps xmm0, xmm0
    Push(c, c.ecx);  // 005B3B0E push ecx
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 005B3B0F movss [esp+0x30], xmm0
    c.eax = R32(c.esp + 0x30u);  // 005B3B15 mov eax, [esp+0x30]
    c.edx = c.esp;  // 005B3B19 mov edx, esp
    W32(c.edx, c.eax);  // 005B3B1B mov [edx], eax
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 005B3B1D movss [esp+0x34], xmm0
    c.ecx = R32(c.esp + 0x34u);  // 005B3B23 mov ecx, [esp+0x34]
    W32(c.edx + 0x4u, c.ecx);  // 005B3B27 mov [edx+0x04], ecx
    c.ecx = R32(0x921E54u);  // 005B3B2A mov ecx, [0x00921E54]
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 005B3B30 movss [esp+0x38], xmm0
    c.eax = R32(c.esp + 0x38u);  // 005B3B36 mov eax, [esp+0x38]
    W32(c.edx + 0x8u, c.eax);  // 005B3B3A mov [edx+0x08], eax
    c.edx = R32(c.ecx + 0xD7Cu);  // 005B3B3D mov edx, [ecx+0xD7C]
    Push(c, c.edx);  // 005B3B43 push edx
    CallAt(c, R32(0x922BA4u), 0x005B3B4A);  // 005B3B44 call [0x00922BA4]
    c.edi = R32(c.esp + 0x20u);  // 005B3B4A mov edi, [esp+0x20]
    c.esp = c.esp + 0x10u;  // 005B3B4E add esp, 0x10
    c.ebp = 0x1u;  // 005B3B51 mov ebp, 0x01
loc_005B3B56:
    c.eax = R32(0x921E68u);  // 005B3B56 mov eax, [0x00921E68]
    Push(c, c.ebp);  // 005B3B5B push ebp
    Push(c, c.eax);  // 005B3B5C push eax
    CallAt(c, R32(0x922844u), 0x005B3B63);  // 005B3B5D call [0x00922844]
    Push(c, 0x40000000u);  // 005B3B63 push 0x40000000
    CallAt(c, 0x0011E4F0, 0x005B3B6D);  // 005B3B68 call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 005B3B6D add esp, 0x0C
loc_005B3B70:
    CallAt(c, 0x00588E70, 0x005B3B75);  // 005B3B70 call 0x00588E70
    c.eax = R32(0x921E54u);  // 005B3B75 mov eax, [0x00921E54]
    if (c.eax != c.ebx) {  // 005B3B7C jz 0x005B3B83
        c.ecx = c.eax + 0x4u;  // 005B3B7E lea ecx, [eax+0x04]
        goto loc_005B3B85;  // 005B3B81 jmp 0x005B3B85
    }
    c.ecx = 0u;  // 005B3B83 xor ecx, ecx
loc_005B3B85:
    Push(c, c.ecx);  // 005B3B85 push ecx
    c.eax = c.esp;  // 005B3B86 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 005B3B88 mov [esp+0x24], esp
    Push(c, c.ecx);  // 005B3B8C push ecx
    W32(c.eax, c.ebx);  // 005B3B8D mov [eax], ebx
    c.ecx = R32(c.ecx);  // 005B3B8F mov ecx, [ecx]
    c.eax = c.esp;  // 005B3B91 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 005B3B93 mov [esp+0x28], esp
    W32(c.eax, c.ecx);  // 005B3B97 mov [eax], ecx
    CallAt(c, 0x00581A20, 0x005B3B9E);  // 005B3B99 call 0x00581A20
    c.eax = R32(0x921E54u);  // 005B3B9E mov eax, [0x00921E54]
    c.esp = c.esp + 0x8u;  // 005B3BA3 add esp, 0x08
    if (c.eax != c.ebx) {  // 005B3BA8 jz 0x005B3BAF
        c.eax = c.eax + 0x4u;  // 005B3BAA add eax, 0x04
        goto loc_005B3BB1;  // 005B3BAD jmp 0x005B3BB1
    }
    c.eax = 0u;  // 005B3BAF xor eax, eax
loc_005B3BB1:
    c.esi = R32(c.eax);  // 005B3BB1 mov esi, [eax]
    Push(c, 0xCu);  // 005B3BB3 push 0x0C
    CallAt(c, R32(0x922928u), 0x005B3BBB);  // 005B3BB5 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005B3BBB add esp, 0x04
    if (c.eax != c.ebx) {  // 005B3BC0 jz 0x005B3BD4
        W32(c.eax, 0x7F5BA0u);  // 005B3BC2 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5685A0u);  // 005B3BC8 mov dword ptr [eax+0x04], 0x5685A0
        W32(c.eax + 0x8u, c.esi);  // 005B3BCF mov [eax+0x08], esi
        goto loc_005B3BD6;  // 005B3BD2 jmp 0x005B3BD6
    }
    c.eax = 0u;  // 005B3BD4 xor eax, eax
loc_005B3BD6:
    Push(c, c.ebx);  // 005B3BD6 push ebx
    Push(c, c.eax);  // 005B3BD7 push eax
    Push(c, c.esi);  // 005B3BD8 push esi
    Push(c, c.ebx);  // 005B3BD9 push ebx
    Push(c, c.ebx);  // 005B3BDA push ebx
    Push(c, c.ebx);  // 005B3BDB push ebx
    CallAt(c, R32(0x92216Cu), 0x005B3BE2);  // 005B3BDC call [0x0092216C]
    c.eax = R32(0x921E54u);  // 005B3BE2 mov eax, [0x00921E54]
    c.esp = c.esp + 0x18u;  // 005B3BE7 add esp, 0x18
    if (c.eax != c.ebx) {  // 005B3BEC jz 0x005B3BF3
        c.eax = c.eax + 0x4u;  // 005B3BEE add eax, 0x04
        goto loc_005B3BF5;  // 005B3BF1 jmp 0x005B3BF5
    }
    c.eax = 0u;  // 005B3BF3 xor eax, eax
loc_005B3BF5:
    c.esi = R32(c.eax);  // 005B3BF5 mov esi, [eax]
    Push(c, 0xCu);  // 005B3BF7 push 0x0C
    CallAt(c, R32(0x922928u), 0x005B3BFF);  // 005B3BF9 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 005B3BFF add esp, 0x04
    if (c.eax != c.ebx) {  // 005B3C04 jz 0x005B3C18
        W32(c.eax, 0x7F5BA0u);  // 005B3C06 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x568310u);  // 005B3C0C mov dword ptr [eax+0x04], 0x568310
        W32(c.eax + 0x8u, c.esi);  // 005B3C13 mov [eax+0x08], esi
        goto loc_005B3C1A;  // 005B3C16 jmp 0x005B3C1A
    }
    c.eax = 0u;  // 005B3C18 xor eax, eax
loc_005B3C1A:
    Push(c, c.ebx);  // 005B3C1A push ebx
    Push(c, c.eax);  // 005B3C1B push eax
    Push(c, c.esi);  // 005B3C1C push esi
    Push(c, c.ebx);  // 005B3C1D push ebx
    Push(c, c.ebx);  // 005B3C1E push ebx
    Push(c, c.ebx);  // 005B3C1F push ebx
    CallAt(c, R32(0x92216Cu), 0x005B3C26);  // 005B3C20 call [0x0092216C]
    c.edx = R32(0x921E68u);  // 005B3C26 mov edx, [0x00921E68]
    Push(c, c.ebx);  // 005B3C2C push ebx
    Push(c, c.edx);  // 005B3C2D push edx
    CallAt(c, R32(0x922844u), 0x005B3C34);  // 005B3C2E call [0x00922844]
    Push(c, c.edi);  // 005B3C34 push edi
    CallAt(c, 0x005B2CD0, 0x005B3C3A);  // 005B3C35 call 0x005B2CD0
    c.esp = c.esp + 0x24u;  // 005B3C3A add esp, 0x24
    c.ecx = c.esp + 0x18u;  // 005B3C3D lea ecx, [esp+0x18]
    W32(c.esp + 0x38u, 0xFFFFFFFFu);  // 005B3C41 mov dword ptr [esp+0x38], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005B3C4E);  // 005B3C49 call 0x0011D640
    c.ecx = R32(c.esp + 0x30u);  // 005B3C4E mov ecx, [esp+0x30]
    c.edi = Pop(c);  // 005B3C52 pop edi
    c.esi = Pop(c);  // 005B3C53 pop esi
    c.ebp = Pop(c);  // 005B3C54 pop ebp
    W32(c.fs_base, c.ecx);  // 005B3C55 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005B3C5C pop ebx
    c.esp = c.esp + 0x2Cu;  // 005B3C5D add esp, 0x2C
    return Ret(c);  // 005B3C60 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00587D60) { decomp::BroLvl_liberator_FighterExplode_2_WaitFrames_587D60(ctx); }
DECOMP_FUNC(0058E600) { decomp::BroLvl_liberator_RunOn_58E600(ctx); }
DECOMP_FUNC(0059B390) { decomp::BroLvl_liberator_BombImpacts_WaitLoop_59B390(ctx); }
DECOMP_FUNC(005A92A0) { decomp::BroLvl_liberator_SetupBomberParts_RunOn_5A92A0(ctx); }
DECOMP_FUNC(005B01F0) { decomp::BroLvl_liberator_BombNotReady_WaitLoop_5B01F0(ctx); }
DECOMP_FUNC(005B0B40) { decomp::BroLvl_liberator_WaitFramesLoop_5B0B40(ctx); }
DECOMP_FUNC(005B1BD0) { decomp::BroLvl_liberator_WaitTill_5B1BD0(ctx); }
DECOMP_FUNC(005B22C0) { decomp::BroLvl_liberator_GeneratorUse_WaitLoop_5B22C0(ctx); }
DECOMP_FUNC(005B33A0) { decomp::BroLvl_liberator_LevelScript_liberator_InternalMain_WaitTill_5B33A0(ctx); }
