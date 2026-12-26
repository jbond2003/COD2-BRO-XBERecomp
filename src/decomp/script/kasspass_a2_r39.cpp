// script / KASSPASS mission section, agent 2 round 39: kasspass level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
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
// lahf after ucomiss a, b (or fucomip with st0 a, st(i) b): ah from the compare's flags (zf 0x40, pf 4, cf 1;
// bit 1 is always set, sf and af clear)
inline uint32_t LahfOf(double a, double b) {
    const bool un = a != a || b != b;
    return ((un || a == b) ? 0x40u : 0u) | (un ? 0x4u : 0u) | 0x2u | ((un || a < b) ? 0x1u : 0u);
}
// the parity flag: set when the low byte of a result has an even number of bits set
inline bool EvenParity(uint32_t v) {
    v &= 0xFF;
    v ^= v >> 4;
    v ^= v >> 2;
    v ^= v >> 1;
    return !(v & 1);
}

// BroLvl_kasspass_GetOrigin_Spawn_script_origin (004ED870): calls the script interface's ScrEnt_GetOrigin ("script_origin"), the script interface's GScr_Spawn, the script interface's GScr_PlaySound, the script interface's GScr_Delete, the script interface's ScrEnt_GetOrigin, the script interface's GScr_Earthquake, the script interface's ScrEnt_GetOrigin, the script interface's GScr_RadiusDamage, BroScr_StukaStartNearbyDrones, Scr_WaitTill, the script interface's GScr_Delete; in an SEH frame, its script strings released
void BroLvl_kasspass_GetOrigin_Spawn_script_origin(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 004ED870 mov eax, fs:[0x00000000]
    c.edx = R32(0x921DBCu);  // 004ED876 mov edx, [0x00921DBC]
    Push(c, 0xFFFFFFFFu);  // 004ED87C push 0xFFFFFFFF
    Push(c, 0x345F68u);  // 004ED87E push 0x345F68
    Push(c, c.eax);  // 004ED883 push eax
    W32(c.fs_base, c.esp);  // 004ED884 mov fs:[0x00000000], esp
    c.eax = R32(c.edx + 0x970u);  // 004ED88B mov eax, [edx+0x970]
    c.esp = c.esp - 0x48u;  // 004ED891 sub esp, 0x48
    ua = c.eax;
    Push(c, c.ebx);  // 004ED896 push ebx
    Push(c, c.ebp);  // 004ED897 push ebp
    Push(c, c.esi);  // 004ED898 push esi
    Push(c, c.edi);  // 004ED899 push edi
    if (ua == 0) goto loc_004EDAC8;  // 004ED89A jz 0x004EDAC8
    c.ecx = R32(c.edx + 0x894u);  // 004ED8A0 mov ecx, [edx+0x894]
    LoadSS(c, 0, R32(0x922EACu));  // 004ED8A6 movss xmm0, dword ptr [0x00922EAC]
    W32(c.esp + 0x14u, c.ecx);  // 004ED8AE mov [esp+0x14], ecx
    LoadSS(c, 1, R32(c.esp + 0x14u));  // 004ED8B2 movss xmm1, dword ptr [esp+0x14]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 004ED8BB lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 004ED8BF jnp 0x004ED8C7
        W32(c.esp + 0x14u, c.ecx);  // 004ED8C1 mov [esp+0x14], ecx
        goto loc_004ED8D5;  // 004ED8C5 jmp 0x004ED8D5
    }
    LoadSS(c, 1, R32(0x83EB24u));  // 004ED8C7 movss xmm1, dword ptr [0x0083EB24]
    W32(c.esp + 0x14u, c.xmm[1].u[0]);  // 004ED8CF movss [esp+0x14], xmm1
loc_004ED8D5:
    c.ebp = R32(c.edx + 0x8F0u);  // 004ED8D5 mov ebp, [edx+0x8F0]
    W32(c.esp + 0x10u, c.ebp);  // 004ED8DB mov [esp+0x10], ebp
    LoadSS(c, 1, R32(c.esp + 0x10u));  // 004ED8DF movss xmm1, dword ptr [esp+0x10]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 004ED8E8 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 004ED8EC jp 0x004ED900
        LoadSS(c, 1, R32(0x83EBA8u));  // 004ED8EE movss xmm1, dword ptr [0x0083EBA8]
        W32(c.esp + 0x10u, c.xmm[1].u[0]);  // 004ED8F6 movss [esp+0x10], xmm1
        c.ebp = R32(c.esp + 0x10u);  // 004ED8FC mov ebp, [esp+0x10]
    }
    c.ebx = R32(c.edx + 0x8C4u);  // 004ED900 mov ebx, [edx+0x8C4]
    W32(c.esp + 0x10u, c.ebx);  // 004ED906 mov [esp+0x10], ebx
    LoadSS(c, 1, R32(c.esp + 0x10u));  // 004ED90A movss xmm1, dword ptr [esp+0x10]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 004ED913 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 004ED917 jp 0x004ED92B
        LoadSS(c, 0, R32(0x83EFF8u));  // 004ED919 movss xmm0, dword ptr [0x0083EFF8]
        W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 004ED921 movss [esp+0x10], xmm0
        c.ebx = R32(c.esp + 0x10u);  // 004ED927 mov ebx, [esp+0x10]
    }
    c.eax = R32(0x922EC0u);  // 004ED92B mov eax, [0x00922EC0]
    if (R32(c.esp + 0x70u) == c.eax) {  // 004ED934 jnz 0x004ED93E
        W32(c.esp + 0x70u, 0x300u);  // 004ED936 mov dword ptr [esp+0x70], 0x300
    }
    if (R32(c.esp + 0x74u) == c.eax) {  // 004ED942 jnz 0x004ED94C
        W32(c.esp + 0x74u, 0x190u);  // 004ED944 mov dword ptr [esp+0x74], 0x190
    }
    if (R32(c.esp + 0x78u) == c.eax) {  // 004ED950 jnz 0x004ED95A
        W32(c.esp + 0x78u, 0x19u);  // 004ED952 mov dword ptr [esp+0x78], 0x19
    }
    Push(c, 0x83AB88u);  // 004ED95A push 0x83AB88
    c.ecx = c.esp + 0x14u;  // 004ED95F lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004ED968);  // 004ED963 call 0x0011EB50
    c.edi = R32(c.esp + 0x6Cu);  // 004ED968 mov edi, [esp+0x6C]
    c.eax = c.esp + 0x40u;  // 004ED96C lea eax, [esp+0x40]
    Push(c, c.edi);  // 004ED970 push edi
    Push(c, c.eax);  // 004ED971 push eax
    W32(c.esp + 0x68u, 0x0u);  // 004ED972 mov dword ptr [esp+0x68], 0x00
    CallAt(c, R32(0x922B20u), 0x004ED980);  // 004ED97A call [0x00922B20]
    c.ecx = R32(c.eax);  // 004ED980 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 004ED982 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 004ED985 mov eax, [eax+0x08]
    W32(c.esp + 0x24u, c.ecx);  // 004ED988 mov [esp+0x24], ecx
    LoadSS(c, 2, R32(c.esp + 0x24u));  // 004ED98C movss xmm2, dword ptr [esp+0x24]
    W32(c.esp + 0x28u, c.edx);  // 004ED992 mov [esp+0x28], edx
    LoadSS(c, 1, R32(c.esp + 0x28u));  // 004ED996 movss xmm1, dword ptr [esp+0x28]
    Push(c, 0x0u);  // 004ED99C push 0x00
    c.ecx = c.esp + 0x34u;  // 004ED99E lea ecx, [esp+0x34]
    W32(c.esp + 0x30u, c.eax);  // 004ED9A2 mov [esp+0x30], eax
    LoadSS(c, 0, R32(c.esp + 0x30u));  // 004ED9A6 movss xmm0, dword ptr [esp+0x30]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EB5Cu));  // 004ED9AC addss xmm0, [0x0083EB5C]
    Push(c, c.ecx);  // 004ED9B4 push ecx
    c.edx = c.esp + 0x20u;  // 004ED9B5 lea edx, [esp+0x20]
    Push(c, c.edx);  // 004ED9B9 push edx
    W32(c.esp + 0x3Cu, c.xmm[2].u[0]);  // 004ED9BA movss [esp+0x3C], xmm2
    W32(c.esp + 0x40u, c.xmm[1].u[0]);  // 004ED9C0 movss [esp+0x40], xmm1
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 004ED9C6 movss [esp+0x44], xmm0
    CallAt(c, R32(0x9222F0u), 0x004ED9D2);  // 004ED9CC call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 004ED9D2 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 004ED9D5 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 004ED9D9 mov esi, eax
    W32(c.esp + 0x60u, 0xFFFFFFFFu);  // 004ED9DB mov dword ptr [esp+0x60], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004ED9E8);  // 004ED9E3 call 0x0011D640
    c.eax = R32(0x921DBCu);  // 004ED9E8 mov eax, [0x00921DBC]
    Push(c, 0x0u);  // 004ED9ED push 0x00
    Push(c, 0x0u);  // 004ED9EF push 0x00
    c.eax = c.eax + 0x970u;  // 004ED9F1 add eax, 0x970
    Push(c, 0xB5E367A6u);  // 004ED9F6 push 0xB5E367A6
    Push(c, c.eax);  // 004ED9FB push eax
    Push(c, c.esi);  // 004ED9FC push esi
    CallAt(c, R32(0x9221DCu), 0x004EDA03);  // 004ED9FD call [0x009221DC]
    Push(c, c.edi);  // 004EDA03 push edi
    CallAt(c, R32(0x922540u), 0x004EDA0A);  // 004EDA04 call [0x00922540]
    c.eax = c.esp + 0x58u;  // 004EDA0A lea eax, [esp+0x58]
    Push(c, c.esi);  // 004EDA0E push esi
    Push(c, c.eax);  // 004EDA0F push eax
    CallAt(c, R32(0x922B20u), 0x004EDA16);  // 004EDA10 call [0x00922B20]
    c.ecx = R32(c.eax);  // 004EDA16 mov ecx, [eax]
    W32(c.esp + 0x48u, c.ecx);  // 004EDA18 mov [esp+0x48], ecx
    c.edx = R32(c.eax + 0x4u);  // 004EDA1C mov edx, [eax+0x04]
    Push(c, c.ebx);  // 004EDA1F push ebx
    c.ecx = c.esp + 0x4Cu;  // 004EDA20 lea ecx, [esp+0x4C]
    Push(c, c.ecx);  // 004EDA24 push ecx
    W32(c.esp + 0x54u, c.edx);  // 004EDA25 mov [esp+0x54], edx
    c.edx = R32(c.esp + 0x3Cu);  // 004EDA29 mov edx, [esp+0x3C]
    c.eax = R32(c.eax + 0x8u);  // 004EDA2D mov eax, [eax+0x08]
    Push(c, c.ebp);  // 004EDA30 push ebp
    Push(c, c.edx);  // 004EDA31 push edx
    W32(c.esp + 0x60u, c.eax);  // 004EDA32 mov [esp+0x60], eax
    CallAt(c, R32(0x922444u), 0x004EDA3C);  // 004EDA36 call [0x00922444]
    c.eax = c.esp + 0x7Cu;  // 004EDA3C lea eax, [esp+0x7C]
    Push(c, c.esi);  // 004EDA40 push esi
    Push(c, c.eax);  // 004EDA41 push eax
    CallAt(c, R32(0x922B20u), 0x004EDA48);  // 004EDA42 call [0x00922B20]
    { uint32_t ea = (uint32_t)(c.esp + 0xB0u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 004EDA48 fild [esp+0xB0]
    c.ecx = R32(c.eax);  // 004EDA4F mov ecx, [eax]
    W32(c.esp + 0x6Cu, c.ecx);  // 004EDA51 mov [esp+0x6C], ecx
    c.edx = R32(c.eax + 0x4u);  // 004EDA55 mov edx, [eax+0x04]
    FstpF(c, c.esp + 0x4Cu);  // 004EDA58 fstp [esp+0x4C]
    { uint32_t ea = (uint32_t)(c.esp + 0xACu); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 004EDA5C fild [esp+0xAC]
    c.ecx = R32(c.esp + 0x4Cu);  // 004EDA63 mov ecx, [esp+0x4C]
    W32(c.esp + 0x70u, c.edx);  // 004EDA67 mov [esp+0x70], edx
    c.eax = R32(c.eax + 0x8u);  // 004EDA6B mov eax, [eax+0x08]
    FstpF(c, c.esp + 0x48u);  // 004EDA6E fstp [esp+0x48]
    c.edx = R32(c.esp + 0x48u);  // 004EDA72 mov edx, [esp+0x48]
    { uint32_t ea = (uint32_t)(c.esp + 0xA8u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 004EDA76 fild [esp+0xA8]
    Push(c, c.ecx);  // 004EDA7D push ecx
    W32(c.esp + 0x78u, c.eax);  // 004EDA7E mov [esp+0x78], eax
    Push(c, c.edx);  // 004EDA82 push edx
    FstpF(c, c.esp + 0x58u);  // 004EDA83 fstp [esp+0x58]
    c.eax = R32(c.esp + 0x58u);  // 004EDA87 mov eax, [esp+0x58]
    Push(c, c.eax);  // 004EDA8B push eax
    c.ecx = c.esp + 0x78u;  // 004EDA8C lea ecx, [esp+0x78]
    Push(c, c.ecx);  // 004EDA90 push ecx
    CallAt(c, R32(0x922428u), 0x004EDA97);  // 004EDA91 call [0x00922428]
    c.esp = c.esp + 0x44u;  // 004EDA97 add esp, 0x44
    c.eax = c.esp;  // 004EDA9A mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004EDA9C mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 004EDAA0 mov [eax], esi
    CallAt(c, 0x0016C9D0, 0x004EDAA7);  // 004EDAA2 call 0x0016C9D0
    c.esp = c.esp + 0x4u;  // 004EDAA7 add esp, 0x04
    c.eax = 0xB5E367A6u;  // 004EDAAA mov eax, 0xB5E367A6
    Push(c, c.eax);  // 004EDAAF push eax
    Push(c, c.ecx);  // 004EDAB0 push ecx
    c.eax = c.esp;  // 004EDAB1 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 004EDAB3 mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 004EDAB7 mov [eax], esi
    CallAt(c, 0x0011E570, 0x004EDABE);  // 004EDAB9 call 0x0011E570
    Push(c, c.esi);  // 004EDABE push esi
    CallAt(c, R32(0x922540u), 0x004EDAC5);  // 004EDABF call [0x00922540]
    c.esp = c.esp + 0xCu;  // 004EDAC5 add esp, 0x0C
loc_004EDAC8:
    c.ecx = R32(c.esp + 0x58u);  // 004EDAC8 mov ecx, [esp+0x58]
    c.edi = Pop(c);  // 004EDACC pop edi
    c.esi = Pop(c);  // 004EDACD pop esi
    c.ebp = Pop(c);  // 004EDACE pop ebp
    W32(c.fs_base, c.ecx);  // 004EDACF mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004EDAD6 pop ebx
    c.esp = c.esp + 0x54u;  // 004EDAD7 add esp, 0x54
    return Ret(c);  // 004EDADA ret
}

// BroLvl_kasspass_EndOn_GetOrigin (004F29E0): calls the script interface's Scr_EndOn, the script interface's ScrEnt_GetOrigin, the script interface's Objective_SetOrigin, ScrField_radius_IsDefined, ScrField_radius (2 times), the script interface's ScrEnt_GetOrigin (2 times), the script interface's Scr_DistanceSquared, Scr_Wait, ScrCall_ScrEnt_GetTarget (2 times), the script interface's GScr_GetEntArray; in an SEH frame, its script strings released
void BroLvl_kasspass_EndOn_GetOrigin(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    double da = 0, db = 0;
    c.eax = R32(c.fs_base);  // 004F29E0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 004F29E6 push 0xFFFFFFFF
    Push(c, 0x34647Eu);  // 004F29E8 push 0x34647E
    Push(c, c.eax);  // 004F29ED push eax
    c.eax = R32(0x921DBCu);  // 004F29EE mov eax, [0x00921DBC]
    W32(c.fs_base, c.esp);  // 004F29F3 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x5Cu;  // 004F29FA sub esp, 0x5C
    ua = c.eax;
    Push(c, c.ebx);  // 004F29FF push ebx
    Push(c, c.esi);  // 004F2A00 push esi
    Push(c, c.edi);  // 004F2A01 push edi
    if (ua != 0) {  // 004F2A02 jz 0x004F2A09
        c.eax = c.eax + 0x4u;  // 004F2A04 add eax, 0x04
        goto loc_004F2A0B;  // 004F2A07 jmp 0x004F2A0B
    }
    c.eax = 0u;  // 004F2A09 xor eax, eax
loc_004F2A0B:
    c.eax = R32(c.eax);  // 004F2A0B mov eax, [eax]
    Push(c, 0xD08EA204u);  // 004F2A0D push 0xD08EA204
    Push(c, c.eax);  // 004F2A12 push eax
    CallAt(c, R32(0x922188u), 0x004F2A19);  // 004F2A13 call [0x00922188]
    c.esi = R32(c.esp + 0x84u);  // 004F2A19 mov esi, [esp+0x84]
    Push(c, c.esi);  // 004F2A20 push esi
    CallAt(c, R32(0x922214u), 0x004F2A27);  // 004F2A21 call [0x00922214]
    c.esp = c.esp + 0xCu;  // 004F2A27 add esp, 0x0C
    if (c.eax == 0) goto loc_004F2BFB;  // 004F2A2C jz 0x004F2BFB
loc_004F2A32:
    c.eax = c.esp + 0x44u;  // 004F2A32 lea eax, [esp+0x44]
    Push(c, c.esi);  // 004F2A36 push esi
    Push(c, c.eax);  // 004F2A37 push eax
    CallAt(c, R32(0x922B20u), 0x004F2A3E);  // 004F2A38 call [0x00922B20]
    c.ecx = R32(c.eax);  // 004F2A3E mov ecx, [eax]
    W32(c.esp + 0x28u, c.ecx);  // 004F2A40 mov [esp+0x28], ecx
    c.edx = R32(c.eax + 0x4u);  // 004F2A44 mov edx, [eax+0x04]
    c.ecx = R32(0x921DBCu);  // 004F2A47 mov ecx, [0x00921DBC]
    W32(c.esp + 0x2Cu, c.edx);  // 004F2A4D mov [esp+0x2C], edx
    c.eax = R32(c.eax + 0x8u);  // 004F2A51 mov eax, [eax+0x08]
    c.edx = c.esp + 0x28u;  // 004F2A54 lea edx, [esp+0x28]
    W32(c.esp + 0x30u, c.eax);  // 004F2A58 mov [esp+0x30], eax
    c.eax = R32(c.ecx + 0x9E4u);  // 004F2A5C mov eax, [ecx+0x9E4]
    Push(c, c.edx);  // 004F2A62 push edx
    Push(c, c.eax);  // 004F2A63 push eax
    CallAt(c, R32(0x9222CCu), 0x004F2A6A);  // 004F2A64 call [0x009222CC]
    c.esp = c.esp + 0xCu;  // 004F2A6A add esp, 0x0C
    c.eax = c.esp;  // 004F2A6D mov eax, esp
    W32(c.eax, c.esi);  // 004F2A6F mov [eax], esi
    c.eax = c.esp + 0x13u;  // 004F2A71 lea eax, [esp+0x13]
    W32(c.esp + 0x18u, c.esp);  // 004F2A75 mov [esp+0x18], esp
    Push(c, c.eax);  // 004F2A79 push eax
    CallAt(c, 0x00192D30, 0x004F2A7F);  // 004F2A7A call 0x00192D30
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 004F2A7F mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 004F2A81 add esp, 0x08
    if ((c.ecx & 0xFF) != 0) {  // 004F2A86 jz 0x004F2AC9
        Push(c, c.ecx);  // 004F2A88 push ecx
        c.eax = c.esp;  // 004F2A89 mov eax, esp
        W32(c.esp + 0x18u, c.esp);  // 004F2A8B mov [esp+0x18], esp
        W32(c.eax, c.esi);  // 004F2A8F mov [eax], esi
        CallAt(c, 0x00192CF0, 0x004F2A96);  // 004F2A91 call 0x00192CF0
        c.edi = c.eax;  // 004F2A96 mov edi, eax
        c.eax = c.esp;  // 004F2A98 mov eax, esp
        W32(c.esp + 0x18u, c.esp);  // 004F2A9A mov [esp+0x18], esp
        W32(c.eax, c.esi);  // 004F2A9E mov [eax], esi
        CallAt(c, 0x00192CF0, 0x004F2AA5);  // 004F2AA0 call 0x00192CF0
        c.edi = R32(c.edi);  // 004F2AA5 mov edi, [edi]
        c.eax = R32(c.eax);  // 004F2AA7 mov eax, [eax]
        c.ecx = R32(0x922EC0u);  // 004F2AA9 mov ecx, [0x00922EC0]
        c.eax = uint32_t(uint32_t(c.eax) * uint32_t(c.edi));  // 004F2AAF imul eax, edi
        c.esp = c.esp + 0x4u;  // 004F2AB2 add esp, 0x04
        if (c.eax != c.ecx) {  // 004F2AB7 jz 0x004F2ABF
            c.xmm[0].f[0] = float(int32_t(c.eax));  // 004F2AB9 cvtsi2ss xmm0, eax
            goto loc_004F2AD1;  // 004F2ABD jmp 0x004F2AD1
        }
        LoadSS(c, 0, R32(0x922EACu));  // 004F2ABF movss xmm0, dword ptr [0x00922EAC]
        goto loc_004F2AD1;  // 004F2AC7 jmp 0x004F2AD1
    }
    LoadSS(c, 0, R32(0x83EB40u));  // 004F2AC9 movss xmm0, dword ptr [0x0083EB40]
loc_004F2AD1:
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 004F2AD1 movss [esp+0x10], xmm0
    c.ecx = R32(c.esp + 0x10u);  // 004F2AD7 mov ecx, [esp+0x10]
    W32(c.esp + 0x14u, c.ecx);  // 004F2ADB mov [esp+0x14], ecx
loc_004F2AE0:
    c.edx = R32(0x921DD0u);  // 004F2AE0 mov edx, [0x00921DD0]
    Push(c, c.edx);  // 004F2AE6 push edx
    c.eax = c.esp + 0x54u;  // 004F2AE7 lea eax, [esp+0x54]
    Push(c, c.eax);  // 004F2AEB push eax
    CallAt(c, R32(0x922B20u), 0x004F2AF2);  // 004F2AEC call [0x00922B20]
    c.ecx = R32(c.eax);  // 004F2AF2 mov ecx, [eax]
    W32(c.esp + 0x34u, c.ecx);  // 004F2AF4 mov [esp+0x34], ecx
    c.edx = R32(c.eax + 0x4u);  // 004F2AF8 mov edx, [eax+0x04]
    W32(c.esp + 0x38u, c.edx);  // 004F2AFB mov [esp+0x38], edx
    c.eax = R32(c.eax + 0x8u);  // 004F2AFF mov eax, [eax+0x08]
    c.ecx = c.esp + 0x64u;  // 004F2B02 lea ecx, [esp+0x64]
    Push(c, c.esi);  // 004F2B06 push esi
    Push(c, c.ecx);  // 004F2B07 push ecx
    W32(c.esp + 0x44u, c.eax);  // 004F2B08 mov [esp+0x44], eax
    CallAt(c, R32(0x922B20u), 0x004F2B12);  // 004F2B0C call [0x00922B20]
    c.edx = R32(c.eax);  // 004F2B12 mov edx, [eax]
    W32(c.esp + 0x48u, c.edx);  // 004F2B14 mov [esp+0x48], edx
    c.ecx = R32(c.eax + 0x4u);  // 004F2B18 mov ecx, [eax+0x04]
    W32(c.esp + 0x4Cu, c.ecx);  // 004F2B1B mov [esp+0x4C], ecx
    c.edx = R32(c.eax + 0x8u);  // 004F2B1F mov edx, [eax+0x08]
    c.eax = c.esp + 0x3Cu;  // 004F2B22 lea eax, [esp+0x3C]
    Push(c, c.eax);  // 004F2B26 push eax
    c.ecx = c.esp + 0x4Cu;  // 004F2B27 lea ecx, [esp+0x4C]
    Push(c, c.ecx);  // 004F2B2B push ecx
    W32(c.esp + 0x58u, c.edx);  // 004F2B2C mov [esp+0x58], edx
    CallAt(c, R32(0x92226Cu), 0x004F2B36);  // 004F2B30 call [0x0092226C]
    x87_push(c, double(F(c.esp + 0x2Cu)));  // 004F2B36 fld [esp+0x2C]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 004F2B3A fxch st1
    c.esp = c.esp + 0x18u;  // 004F2B3C add esp, 0x18
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 004F2B3F fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 004F2B41 fstp st0
    if (da > db) {  // 004F2B43 jbe 0x004F2B4C
        c.eax = 0x1u;  // 004F2B45 mov eax, 0x01
        goto loc_004F2B4E;  // 004F2B4A jmp 0x004F2B4E
    }
    c.eax = 0u;  // 004F2B4C xor eax, eax
loc_004F2B4E:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 004F2B4E cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 004F2B59 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 004F2B5D jnp 0x004F2B71
        Push(c, 0x3F000000u);  // 004F2B5F push 0x3F000000
        CallAt(c, 0x0011E4F0, 0x004F2B69);  // 004F2B64 call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 004F2B69 add esp, 0x04
        goto loc_004F2AE0;  // 004F2B6C jmp 0x004F2AE0
    }
    c.edx = c.esp + 0x18u;  // 004F2B71 lea edx, [esp+0x18]
    Push(c, c.edx);  // 004F2B75 push edx
    c.ecx = c.esp + 0x80u;  // 004F2B76 lea ecx, [esp+0x80]
    CallAt(c, 0x00119E50, 0x004F2B82);  // 004F2B7D call 0x00119E50
    ua = R32(c.eax); ub = 0x0u;
    c.ecx = c.esp + 0x18u;  // 004F2B85 lea ecx, [esp+0x18]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 004F2B89 setnz bl
    CallAt(c, 0x0011D640, 0x004F2B91);  // 004F2B8C call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 004F2B93 jz 0x004F2BDF
        c.eax = c.esp + 0x1Cu;  // 004F2B95 lea eax, [esp+0x1C]
        Push(c, c.eax);  // 004F2B99 push eax
        c.ecx = c.esp + 0x80u;  // 004F2B9A lea ecx, [esp+0x80]
        CallAt(c, 0x00119E50, 0x004F2BA6);  // 004F2BA1 call 0x00119E50
        Push(c, 0x0u);  // 004F2BA6 push 0x00
        Push(c, 0x0u);  // 004F2BA8 push 0x00
        Push(c, 0x0u);  // 004F2BAA push 0x00
        Push(c, 0xD786B4Cu);  // 004F2BAC push 0xD786B4C
        Push(c, c.eax);  // 004F2BB1 push eax
        W32(c.esp + 0x84u, 0x0u);  // 004F2BB2 mov dword ptr [esp+0x84], 0x00
        CallAt(c, R32(0x9221C4u), 0x004F2BC3);  // 004F2BBD call [0x009221C4]
        c.esi = c.eax;  // 004F2BC3 mov esi, eax
        c.esp = c.esp + 0x14u;  // 004F2BC5 add esp, 0x14
        c.ecx = c.esp + 0x1Cu;  // 004F2BC8 lea ecx, [esp+0x1C]
        W32(c.esp + 0x7Cu, c.esi);  // 004F2BCC mov [esp+0x7C], esi
        W32(c.esp + 0x70u, 0xFFFFFFFFu);  // 004F2BD0 mov dword ptr [esp+0x70], 0xFFFFFFFF
        CallAt(c, 0x0011D640, 0x004F2BDD);  // 004F2BD8 call 0x0011D640
        goto loc_004F2BE9;  // 004F2BDD jmp 0x004F2BE9
    }
    c.esi = R32(0x922E84u);  // 004F2BDF mov esi, [0x00922E84]
    W32(c.esp + 0x7Cu, c.esi);  // 004F2BE5 mov [esp+0x7C], esi
loc_004F2BE9:
    Push(c, c.esi);  // 004F2BE9 push esi
    CallAt(c, R32(0x922214u), 0x004F2BF0);  // 004F2BEA call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004F2BF0 add esp, 0x04
    if (c.eax != 0) goto loc_004F2A32;  // 004F2BF5 jnz 0x004F2A32
loc_004F2BFB:
    c.ecx = R32(c.esp + 0x68u);  // 004F2BFB mov ecx, [esp+0x68]
    c.edi = Pop(c);  // 004F2BFF pop edi
    c.esi = Pop(c);  // 004F2C00 pop esi
    W32(c.fs_base, c.ecx);  // 004F2C01 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004F2C08 pop ebx
    c.esp = c.esp + 0x68u;  // 004F2C09 add esp, 0x68
    return Ret(c);  // 004F2C0C ret
}

// BroLvl_kasspass_GetAI_RandomInt_axis (004FAE39): calls the script interface's GScr_GetAI ("axis"), the script interface's Scr_RandomInt, the script interface's 0x176B0, the script interface's ScrEnt_GetOrigin, the script interface's ScrEnt_SetOrigin, the script interface's ScrIface_Alloc, BroLvl_kasspass_ClearEntries, the script interface's Scr_CreateThread, Scr_Wait, the script interface's Scr_QueueNotify, Scr_Free (2 times) (notify hashes 0x41200000, 0x9D03D3CF, 0xFFFFFFFF); in an SEH frame, its script strings released
void BroLvl_kasspass_GetAI_RandomInt_axis(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp;  // 004FAE39 lea esp, [esp]
loc_004FAE40:
    Push(c, 0x83208Cu);  // 004FAE40 push 0x83208C
    c.ecx = c.esp + 0x14u;  // 004FAE45 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004FAE4E);  // 004FAE49 call 0x0011EB50
    c.ecx = c.esp + 0x10u;  // 004FAE4E lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 004FAE52 push ecx
    c.edx = c.esp + 0x44u;  // 004FAE53 lea edx, [esp+0x44]
    Push(c, c.edx);  // 004FAE57 push edx
    W8(c.esp + 0xBCu, uint8_t(0x5u));  // 004FAE58 mov byte ptr [esp+0xBC], 0x05
    CallAt(c, R32(0x9223D0u), 0x004FAE66);  // 004FAE60 call [0x009223D0]
    c.esp = c.esp + 0x8u;  // 004FAE66 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 004FAE69 lea ecx, [esp+0x10]
    W8(c.esp + 0xB4u, uint8_t(0x4u));  // 004FAE6D mov byte ptr [esp+0xB4], 0x04
    CallAt(c, 0x0011D640, 0x004FAE7A);  // 004FAE75 call 0x0011D640
    if (int32_t(R32(c.esp + 0x48u)) > int32_t(0xAu)) {  // 004FAE7F jle 0x004FAE8B
        W32(c.esp + 0x5Cu, 0x1u);  // 004FAE81 mov dword ptr [esp+0x5C], 0x01
        goto loc_004FAE9B;  // 004FAE89 jmp 0x004FAE9B
    }
    Push(c, 0x2u);  // 004FAE8B push 0x02
    CallAt(c, R32(0x92222Cu), 0x004FAE93);  // 004FAE8D call [0x0092222C]
    c.esp = c.esp + 0x4u;  // 004FAE93 add esp, 0x04
    c.eax = c.eax - 1u;  // 004FAE96 dec eax
    W32(c.esp + 0x5Cu, c.eax);  // 004FAE97 mov [esp+0x5C], eax
loc_004FAE9B:
    c.esi = c.esi + 1u;  // 004FAE9B inc esi
    c.eax = 0u;  // 004FAE9C xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.edi)) ? 1u : 0u);  // 004FAEA0 setl al
    if (c.eax != 0) goto loc_004FAE40;  // 004FAEA5 jnz 0x004FAE40
    c.eax = R32(c.esp + 0x50u);  // 004FAEA7 mov eax, [esp+0x50]
    Push(c, c.eax);  // 004FAEAB push eax
    CallAt(c, R32(0x922214u), 0x004FAEB2);  // 004FAEAC call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004FAEB2 add esp, 0x04
    if (c.eax == 0) {  // 004FAEB7 jnz 0x004FAECD
        c.eax = 0x1u;  // 004FAEB9 mov eax, 0x01
        W32(c.esp + 0x5Cu, c.eax);  // 004FAEBE mov [esp+0x5C], eax
        W32(c.esp + 0x70u, c.eax);  // 004FAEC2 mov [esp+0x70], eax
        W32(c.esp + 0x84u, c.eax);  // 004FAEC6 mov [esp+0x84], eax
    }
    c.edi = 0u;  // 004FAECD xor edi, edi
    if (c.ebx == 0) goto loc_004FB003;  // 004FAED1 jz 0x004FB003
    c.ebx = R32(c.esp + 0xBCu);  // 004FAED7 mov ebx, [esp+0xBC]
    c.esi = c.esp + 0x50u;  // 004FAEDE lea esi, [esp+0x50]
    W32(c.esp + 0x10u, c.esi);  // 004FAEE2 mov [esp+0x10], esi
    goto loc_004FAEF0;  // 004FAEE6 jmp 0x004FAEF0
loc_004FAEE8:
    c.esi = R32(c.esp + 0x10u);  // 004FAEE8 mov esi, [esp+0x10]
    c.esp = c.esp;  // 004FAEEC lea esp, [esp]
loc_004FAEF0:
    ua = c.edi; ub = 0x4u;
    c.eax = c.esi;  // 004FAEF3 mov eax, esi
    if (ua >= ub) {  // 004FAEF5 jb 0x004FAEFE
        c.eax = c.esp + 0x8Cu;  // 004FAEF7 lea eax, [esp+0x8C]
    }
    c.ecx = R32(c.eax);  // 004FAEFE mov ecx, [eax]
    Push(c, c.ecx);  // 004FAF00 push ecx
    CallAt(c, R32(0x922214u), 0x004FAF07);  // 004FAF01 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004FAF07 add esp, 0x04
    if (c.eax != 0) {  // 004FAF0C jz 0x004FAF68
        ua = c.edi; ub = 0x4u;
        c.eax = c.esi;  // 004FAF11 mov eax, esi
        if (ua >= ub) {  // 004FAF13 jb 0x004FAF1C
            c.eax = c.esp + 0x8Cu;  // 004FAF15 lea eax, [esp+0x8C]
        }
        c.edx = R32(c.eax);  // 004FAF1C mov edx, [eax]
        Push(c, 0x1u);  // 004FAF1E push 0x01
        Push(c, c.edx);  // 004FAF20 push edx
        CallAt(c, R32(0x922B8Cu), 0x004FAF27);  // 004FAF21 call [0x00922B8C]
        c.eax = c.esp + 0xA8u;  // 004FAF27 lea eax, [esp+0xA8]
        Push(c, c.ebp);  // 004FAF2E push ebp
        Push(c, c.eax);  // 004FAF2F push eax
        CallAt(c, R32(0x922B20u), 0x004FAF36);  // 004FAF30 call [0x00922B20]
        c.esp = c.esp + 0x10u;  // 004FAF36 add esp, 0x10
        ua = c.edi; ub = 0x4u;
        c.ecx = c.esi;  // 004FAF3C mov ecx, esi
        if (ua >= ub) {  // 004FAF3E jb 0x004FAF47
            c.ecx = c.esp + 0x8Cu;  // 004FAF40 lea ecx, [esp+0x8C]
        }
        c.esi = R32(c.eax);  // 004FAF47 mov esi, [eax]
        c.ecx = R32(c.ecx);  // 004FAF49 mov ecx, [ecx]
        c.esp = c.esp - 0xCu;  // 004FAF4B sub esp, 0x0C
        c.edx = c.esp;  // 004FAF4E mov edx, esp
        W32(c.edx, c.esi);  // 004FAF50 mov [edx], esi
        c.esi = R32(c.eax + 0x4u);  // 004FAF52 mov esi, [eax+0x04]
        c.eax = R32(c.eax + 0x8u);  // 004FAF55 mov eax, [eax+0x08]
        W32(c.edx + 0x4u, c.esi);  // 004FAF58 mov [edx+0x04], esi
        Push(c, c.ecx);  // 004FAF5B push ecx
        W32(c.edx + 0x8u, c.eax);  // 004FAF5C mov [edx+0x08], eax
        CallAt(c, R32(0x922B24u), 0x004FAF65);  // 004FAF5F call [0x00922B24]
        c.esp = c.esp + 0x10u;  // 004FAF65 add esp, 0x10
    }
    Push(c, 0x80u);  // 004FAF68 push 0x80
    CallAt(c, R32(0x922928u), 0x004FAF73);  // 004FAF6D call [0x00922928]
    c.esi = c.eax;  // 004FAF73 mov esi, eax
    c.esp = c.esp + 0x4u;  // 004FAF75 add esp, 0x04
    if (c.esi != 0) {  // 004FAF7A jz 0x004FAFCF
        c.edx = c.esp + 0x4Cu;  // 004FAF7C lea edx, [esp+0x4C]
        W32(c.esi, 0x8000CCu);  // 004FAF80 mov dword ptr [esi], 0x8000CC
        W32(c.esi + 0x4u, 0x4F3B00u);  // 004FAF86 mov dword ptr [esi+0x04], 0x4F3B00
        Push(c, c.edx);  // 004FAF8D push edx
        c.ecx = c.esi + 0xCu;  // 004FAF8E lea ecx, [esi+0x0C]
        W32(c.esi + 0x8u, c.ebx);  // 004FAF91 mov [esi+0x08], ebx
        CallAt(c, 0x0052C680, 0x004FAF99);  // 004FAF94 call 0x0052C680
        c.ecx = R32(c.esp + 0x28u);  // 004FAF99 mov ecx, [esp+0x28]
        c.edx = R32(c.esp + 0x2Cu);  // 004FAF9D mov edx, [esp+0x2C]
        c.eax = c.esi + 0x68u;  // 004FAFA1 lea eax, [esi+0x68]
        W32(c.esi + 0x60u, c.edi);  // 004FAFA4 mov [esi+0x60], edi
        W32(c.esi + 0x64u, c.ebp);  // 004FAFA7 mov [esi+0x64], ebp
        W32(c.eax, c.ecx);  // 004FAFAA mov [eax], ecx
        c.ecx = R32(c.esp + 0x30u);  // 004FAFAC mov ecx, [esp+0x30]
        W32(c.eax + 0x4u, c.edx);  // 004FAFB0 mov [eax+0x04], edx
        W32(c.eax + 0x8u, c.ecx);  // 004FAFB3 mov [eax+0x08], ecx
        c.eax = R32(c.esp + 0x34u);  // 004FAFB6 mov eax, [esp+0x34]
        c.ecx = R32(c.esp + 0x38u);  // 004FAFBA mov ecx, [esp+0x38]
        c.edx = c.esi + 0x74u;  // 004FAFBE lea edx, [esi+0x74]
        W32(c.edx, c.eax);  // 004FAFC1 mov [edx], eax
        c.eax = R32(c.esp + 0x3Cu);  // 004FAFC3 mov eax, [esp+0x3C]
        W32(c.edx + 0x4u, c.ecx);  // 004FAFC7 mov [edx+0x04], ecx
        W32(c.edx + 0x8u, c.eax);  // 004FAFCA mov [edx+0x08], eax
        goto loc_004FAFD1;  // 004FAFCD jmp 0x004FAFD1
    }
    c.esi = 0u;  // 004FAFCF xor esi, esi
loc_004FAFD1:
    Push(c, 0x0u);  // 004FAFD1 push 0x00
    Push(c, c.esi);  // 004FAFD3 push esi
    Push(c, c.ebx);  // 004FAFD4 push ebx
    Push(c, 0x0u);  // 004FAFD5 push 0x00
    Push(c, 0x0u);  // 004FAFD7 push 0x00
    Push(c, 0x0u);  // 004FAFD9 push 0x00
    CallAt(c, R32(0x92216Cu), 0x004FAFE1);  // 004FAFDB call [0x0092216C]
    c.esi = R32(c.esp + 0x28u);  // 004FAFE1 mov esi, [esp+0x28]
    c.edx = R32(c.esp + 0x64u);  // 004FAFE5 mov edx, [esp+0x64]
    c.esp = c.esp + 0x18u;  // 004FAFE9 add esp, 0x18
    c.edi = c.edi + 1u;  // 004FAFEC inc edi
    c.esi = c.esi + 0x14u;  // 004FAFED add esi, 0x14
    c.eax = 0u;  // 004FAFF0 xor eax, eax
    SetLow8(c.eax, (int32_t(c.edi) < int32_t(c.edx)) ? 1u : 0u);  // 004FAFF4 setl al
    W32(c.esp + 0x10u, c.esi);  // 004FAFF7 mov [esp+0x10], esi
    if (c.eax != 0) goto loc_004FAEE8;  // 004FAFFD jnz 0x004FAEE8
loc_004FB003:
    Push(c, 0x41200000u);  // 004FB003 push 0x41200000
    CallAt(c, 0x0011E4F0, 0x004FB00D);  // 004FB008 call 0x0011E4F0
    Push(c, 0x9D03D3CFu);  // 004FB00D push 0x9D03D3CF
    Push(c, c.ebp);  // 004FB012 push ebp
    CallAt(c, R32(0x9221A4u), 0x004FB019);  // 004FB013 call [0x009221A4]
    c.eax = R32(c.esp + 0x4Cu);  // 004FB019 mov eax, [esp+0x4C]
    c.esp = c.esp + 0xCu;  // 004FB01D add esp, 0x0C
    ua = c.eax;
    W8(c.esp + 0xB4u, uint8_t(0x0u));  // 004FB022 mov byte ptr [esp+0xB4], 0x00
    if (ua != 0) {  // 004FB02A jz 0x004FB035
        Push(c, c.eax);  // 004FB02C push eax
        CallAt(c, 0x002F5E10, 0x004FB032);  // 004FB02D call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 004FB032 add esp, 0x04
    }
    c.eax = R32(c.esp + 0x18u);  // 004FB035 mov eax, [esp+0x18]
    ua = c.eax;
    W32(c.esp + 0xB4u, 0xFFFFFFFFu);  // 004FB03B mov dword ptr [esp+0xB4], 0xFFFFFFFF
    if (ua != 0) {  // 004FB046 jz 0x004FB051
        Push(c, c.eax);  // 004FB048 push eax
        CallAt(c, 0x002F5E10, 0x004FB04E);  // 004FB049 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 004FB04E add esp, 0x04
    }
    c.ecx = R32(c.esp + 0xACu);  // 004FB051 mov ecx, [esp+0xAC]
    c.edi = Pop(c);  // 004FB058 pop edi
    c.esi = Pop(c);  // 004FB059 pop esi
    c.ebp = Pop(c);  // 004FB05A pop ebp
    W32(c.fs_base, c.ecx);  // 004FB05B mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004FB062 pop ebx
    c.esp = c.esp + 0xA8u;  // 004FB063 add esp, 0xA8
    return Ret(c);  // 004FB069 ret
}

// BroLvl_kasserine_pass_SpawnLevelJeep (004FC1D0): calls Scr_HashName ("level_jeep_origin"), the script interface's Checkpoint_GetVec, Scr_HashName ("level_jeep_angles"), the script interface's Checkpoint_GetVec, the script interface's GScr_SpawnVehicle ("willyjeep_nogun", "jeep1", "v_willysjeep_ng_desert"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Wait, Scr_HashName ("nokill"), the script interface's Scr_QueueNotify, the script interface's GScr_Vehicle_Kill (notify hash 0xFFFFFFFF); sets to 1 the bytes +0x44, +0x40 of an object it holds (the level object for a notify); threads of BroScr_WillyJeepSetup_2, BroScr_VehicleSetHealth_Jeep, BroScr_MagicBulletShieldDefault; in an SEH frame, its script strings released
void BroLvl_kasserine_pass_SpawnLevelJeep(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004FC1D0 push 0xFFFFFFFF
    Push(c, 0x346BB0u);  // 004FC1D2 push 0x346BB0
    c.eax = R32(c.fs_base);  // 004FC1D7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004FC1DD push eax
    W32(c.fs_base, c.esp);  // 004FC1DE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x34u;  // 004FC1E5 sub esp, 0x34
    LoadSS(c, 0, R32(0x922EB8u));  // 004FC1E8 movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.esi);  // 004FC1F0 push esi
    c.eax = c.esp + 0xCu;  // 004FC1F1 lea eax, [esp+0x0C]
    Push(c, 0x7FFE3Cu);  // 004FC1F5 push 0x7FFE3C
    Push(c, c.eax);  // 004FC1FA push eax
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 004FC1FB movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 004FC201 movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 004FC207 movss [esp+0x30], xmm0
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 004FC20D movss [esp+0x1C], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 004FC213 movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 004FC219 movss [esp+0x24], xmm0
    CallAt(c, 0x0011D890, 0x004FC224);  // 004FC21F call 0x0011D890
    c.eax = R32(c.eax);  // 004FC224 mov eax, [eax]
    Push(c, c.eax);  // 004FC226 push eax
    c.ecx = c.esp + 0x38u;  // 004FC227 lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 004FC22B push ecx
    CallAt(c, R32(0x922328u), 0x004FC232);  // 004FC22C call [0x00922328]
    c.edx = R32(c.eax);  // 004FC232 mov edx, [eax]
    W32(c.esp + 0x30u, c.edx);  // 004FC234 mov [esp+0x30], edx
    c.ecx = R32(c.eax + 0x4u);  // 004FC238 mov ecx, [eax+0x04]
    W32(c.esp + 0x34u, c.ecx);  // 004FC23B mov [esp+0x34], ecx
    c.edx = R32(c.eax + 0x8u);  // 004FC23F mov edx, [eax+0x08]
    c.eax = c.esp + 0x1Cu;  // 004FC242 lea eax, [esp+0x1C]
    Push(c, 0x7FFE28u);  // 004FC246 push 0x7FFE28
    Push(c, c.eax);  // 004FC24B push eax
    W32(c.esp + 0x40u, c.edx);  // 004FC24C mov [esp+0x40], edx
    CallAt(c, 0x0011D890, 0x004FC255);  // 004FC250 call 0x0011D890
    c.eax = R32(c.eax);  // 004FC255 mov eax, [eax]
    Push(c, c.eax);  // 004FC257 push eax
    c.ecx = c.esp + 0x48u;  // 004FC258 lea ecx, [esp+0x48]
    Push(c, c.ecx);  // 004FC25C push ecx
    CallAt(c, R32(0x922328u), 0x004FC263);  // 004FC25D call [0x00922328]
    c.edx = R32(c.eax);  // 004FC263 mov edx, [eax]
    W32(c.esp + 0x34u, c.edx);  // 004FC265 mov [esp+0x34], edx
    c.ecx = R32(c.eax + 0x4u);  // 004FC269 mov ecx, [eax+0x04]
    W32(c.esp + 0x38u, c.ecx);  // 004FC26C mov [esp+0x38], ecx
    c.edx = R32(c.eax + 0x8u);  // 004FC270 mov edx, [eax+0x08]
    c.esp = c.esp + 0x20u;  // 004FC273 add esp, 0x20
    Push(c, 0x800910u);  // 004FC276 push 0x800910
    c.ecx = c.esp + 0x10u;  // 004FC27B lea ecx, [esp+0x10]
    W32(c.esp + 0x20u, c.edx);  // 004FC27F mov [esp+0x20], edx
    CallAt(c, 0x0011EB50, 0x004FC288);  // 004FC283 call 0x0011EB50
    Push(c, 0x800908u);  // 004FC288 push 0x800908
    c.ecx = c.esp + 0xCu;  // 004FC28D lea ecx, [esp+0x0C]
    W32(c.esp + 0x44u, 0x0u);  // 004FC291 mov dword ptr [esp+0x44], 0x00
    CallAt(c, 0x0011EB50, 0x004FC29E);  // 004FC299 call 0x0011EB50
    Push(c, 0x8008F0u);  // 004FC29E push 0x8008F0
    c.ecx = c.esp + 0x8u;  // 004FC2A3 lea ecx, [esp+0x08]
    W8(c.esp + 0x44u, uint8_t(0x1u));  // 004FC2A7 mov byte ptr [esp+0x44], 0x01
    CallAt(c, 0x0011EB50, 0x004FC2B1);  // 004FC2AC call 0x0011EB50
    Push(c, 0x0u);  // 004FC2B1 push 0x00
    c.eax = c.esp + 0x18u;  // 004FC2B3 lea eax, [esp+0x18]
    Push(c, c.eax);  // 004FC2B7 push eax
    c.ecx = c.esp + 0x28u;  // 004FC2B8 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 004FC2BC push ecx
    c.edx = c.esp + 0x18u;  // 004FC2BD lea edx, [esp+0x18]
    Push(c, c.edx);  // 004FC2C1 push edx
    c.eax = c.esp + 0x18u;  // 004FC2C2 lea eax, [esp+0x18]
    Push(c, c.eax);  // 004FC2C6 push eax
    c.ecx = c.esp + 0x18u;  // 004FC2C7 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 004FC2CB push ecx
    W8(c.esp + 0x58u, uint8_t(0x2u));  // 004FC2CC mov byte ptr [esp+0x58], 0x02
    CallAt(c, R32(0x9222FCu), 0x004FC2D7);  // 004FC2D1 call [0x009222FC]
    c.edx = R32(0x921DBCu);  // 004FC2D7 mov edx, [0x00921DBC]
    c.esp = c.esp + 0x18u;  // 004FC2DD add esp, 0x18
    c.ecx = c.esp + 0x4u;  // 004FC2E0 lea ecx, [esp+0x04]
    W32(c.edx + 0x898u, c.eax);  // 004FC2E4 mov [edx+0x898], eax
    W8(c.esp + 0x40u, uint8_t(0x1u));  // 004FC2EA mov byte ptr [esp+0x40], 0x01
    CallAt(c, 0x0011D640, 0x004FC2F4);  // 004FC2EF call 0x0011D640
    c.ecx = c.esp + 0x8u;  // 004FC2F4 lea ecx, [esp+0x08]
    W8(c.esp + 0x40u, uint8_t(0x0u));  // 004FC2F8 mov byte ptr [esp+0x40], 0x00
    CallAt(c, 0x0011D640, 0x004FC302);  // 004FC2FD call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 004FC302 lea ecx, [esp+0x0C]
    W32(c.esp + 0x40u, 0xFFFFFFFFu);  // 004FC306 mov dword ptr [esp+0x40], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004FC313);  // 004FC30E call 0x0011D640
    c.eax = R32(0x921DBCu);  // 004FC313 mov eax, [0x00921DBC]
    c.esi = R32(c.eax + 0x898u);  // 004FC318 mov esi, [eax+0x898]
    Push(c, 0xCu);  // 004FC31E push 0x0C
    CallAt(c, R32(0x922928u), 0x004FC326);  // 004FC320 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004FC326 add esp, 0x04
    if (c.eax != 0) {  // 004FC32B jz 0x004FC33F
        W32(c.eax, 0x7F5BA0u);  // 004FC32D mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x153ED0u);  // 004FC333 mov dword ptr [eax+0x04], 0x153ED0
        W32(c.eax + 0x8u, c.esi);  // 004FC33A mov [eax+0x08], esi
        goto loc_004FC341;  // 004FC33D jmp 0x004FC341
    }
    c.eax = 0u;  // 004FC33F xor eax, eax
loc_004FC341:
    Push(c, 0x0u);  // 004FC341 push 0x00
    Push(c, c.eax);  // 004FC343 push eax
    Push(c, c.esi);  // 004FC344 push esi
    Push(c, 0x0u);  // 004FC345 push 0x00
    Push(c, 0x0u);  // 004FC347 push 0x00
    Push(c, 0x0u);  // 004FC349 push 0x00
    CallAt(c, R32(0x92216Cu), 0x004FC351);  // 004FC34B call [0x0092216C]
    c.ecx = R32(0x921DBCu);  // 004FC351 mov ecx, [0x00921DBC]
    c.esi = R32(c.ecx + 0x898u);  // 004FC357 mov esi, [ecx+0x898]
    Push(c, 0xCu);  // 004FC35D push 0x0C
    CallAt(c, R32(0x922928u), 0x004FC365);  // 004FC35F call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 004FC365 add esp, 0x1C
    if (c.eax != 0) {  // 004FC36A jz 0x004FC37E
        W32(c.eax, 0x7F5BA0u);  // 004FC36C mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x154020u);  // 004FC372 mov dword ptr [eax+0x04], 0x154020
        W32(c.eax + 0x8u, c.esi);  // 004FC379 mov [eax+0x08], esi
        goto loc_004FC380;  // 004FC37C jmp 0x004FC380
    }
    c.eax = 0u;  // 004FC37E xor eax, eax
loc_004FC380:
    Push(c, 0x0u);  // 004FC380 push 0x00
    Push(c, c.eax);  // 004FC382 push eax
    Push(c, c.esi);  // 004FC383 push esi
    Push(c, 0x0u);  // 004FC384 push 0x00
    Push(c, 0x0u);  // 004FC386 push 0x00
    Push(c, 0x0u);  // 004FC388 push 0x00
    CallAt(c, R32(0x92216Cu), 0x004FC390);  // 004FC38A call [0x0092216C]
    c.edx = R32(0x921DBCu);  // 004FC390 mov edx, [0x00921DBC]
    c.esi = R32(c.edx + 0x898u);  // 004FC396 mov esi, [edx+0x898]
    Push(c, 0xCu);  // 004FC39C push 0x0C
    CallAt(c, R32(0x922928u), 0x004FC3A4);  // 004FC39E call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 004FC3A4 add esp, 0x1C
    if (c.eax != 0) {  // 004FC3A9 jz 0x004FC3BD
        W32(c.eax, 0x7F5BA0u);  // 004FC3AB mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x1A95A0u);  // 004FC3B1 mov dword ptr [eax+0x04], 0x1A95A0
        W32(c.eax + 0x8u, c.esi);  // 004FC3B8 mov [eax+0x08], esi
        goto loc_004FC3BF;  // 004FC3BB jmp 0x004FC3BF
    }
    c.eax = 0u;  // 004FC3BD xor eax, eax
loc_004FC3BF:
    Push(c, 0x0u);  // 004FC3BF push 0x00
    Push(c, c.eax);  // 004FC3C1 push eax
    Push(c, c.esi);  // 004FC3C2 push esi
    Push(c, 0x0u);  // 004FC3C3 push 0x00
    Push(c, 0x0u);  // 004FC3C5 push 0x00
    Push(c, 0x0u);  // 004FC3C7 push 0x00
    CallAt(c, R32(0x92216Cu), 0x004FC3CF);  // 004FC3C9 call [0x0092216C]
    Push(c, 0x0u);  // 004FC3CF push 0x00
    CallAt(c, 0x0011E4F0, 0x004FC3D6);  // 004FC3D1 call 0x0011E4F0
    c.esi = R32(0x921DBCu);  // 004FC3D6 mov esi, [0x00921DBC]
    c.eax = c.esp + 0x2Cu;  // 004FC3DC lea eax, [esp+0x2C]
    Push(c, 0x8007BCu);  // 004FC3E0 push 0x8007BC
    Push(c, c.eax);  // 004FC3E5 push eax
    c.esi = c.esi + 0x898u;  // 004FC3E6 add esi, 0x898
    CallAt(c, 0x0011D890, 0x004FC3F1);  // 004FC3EC call 0x0011D890
    c.ecx = R32(c.eax);  // 004FC3F1 mov ecx, [eax]
    c.edx = R32(c.esi);  // 004FC3F3 mov edx, [esi]
    Push(c, c.ecx);  // 004FC3F5 push ecx
    Push(c, c.edx);  // 004FC3F6 push edx
    CallAt(c, R32(0x9221A4u), 0x004FC3FD);  // 004FC3F7 call [0x009221A4]
    c.eax = R32(0x921DBCu);  // 004FC3FD mov eax, [0x00921DBC]
    c.ecx = R32(c.eax + 0x898u);  // 004FC402 mov ecx, [eax+0x898]
    Push(c, c.ecx);  // 004FC408 push ecx
    CallAt(c, R32(0x92289Cu), 0x004FC40F);  // 004FC409 call [0x0092289C]
    c.ecx = R32(c.esp + 0x68u);  // 004FC40F mov ecx, [esp+0x68]
    c.esp = c.esp + 0x30u;  // 004FC413 add esp, 0x30
    c.esi = Pop(c);  // 004FC416 pop esi
    W32(c.fs_base, c.ecx);  // 004FC417 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x40u;  // 004FC41E add esp, 0x40
    return Ret(c);  // 004FC421 ret
}

// BroLvl_kasspass_Wait_DynArray_Resize4_PROLOGUE_e1_drive_explosion (004FE3F0): calls Scr_Wait, DynArray_Resize4_PROLOGUE (3 times), the script interface's GScr_GetEntArray ("e1_drive_explosion_", "_trigger"), the script interface's GScr_GetEntArray ("e1_drive_explosion_"), the script interface's GScr_GetEntArray ("e1_drive_back_explosion_"), DynArray_Resize4_PROLOGUE, DynArray_Resize, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Free; sets to 1 the bytes +0x54, +0x3C of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_kasspass_Wait_DynArray_Resize4_PROLOGUE_e1_drive_explosion(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 004FE3F0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 004FE3F6 push 0xFFFFFFFF
    Push(c, 0x346EE6u);  // 004FE3F8 push 0x346EE6
    Push(c, c.eax);  // 004FE3FD push eax
    W32(c.fs_base, c.esp);  // 004FE3FE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x24u;  // 004FE405 sub esp, 0x24
    Push(c, c.ebx);  // 004FE408 push ebx
    Push(c, c.ebp);  // 004FE409 push ebp
    Push(c, c.esi);  // 004FE40A push esi
    Push(c, c.edi);  // 004FE40B push edi
    c.esp = c.esp;  // 004FE40C lea esp, [esp]
loc_004FE410:
    c.eax = R32(0x921DBCu);  // 004FE410 mov eax, [0x00921DBC]
    c.eax = R32(c.eax + 0x930u);  // 004FE415 mov eax, [eax+0x930]
    if (c.eax != 0x2710u) {  // 004FE420 jz 0x004FE432
        c.ecx = 0u;  // 004FE422 xor ecx, ecx
        SetLow8(c.ecx, (int32_t(c.eax) < int32_t(0x2u)) ? 1u : 0u);  // 004FE427 setl cl
        c.esi = 0u;  // 004FE42A xor esi, esi
        c.eax = c.ecx;  // 004FE42C mov eax, ecx
        if (c.eax == c.esi) goto loc_004FE441;  // 004FE430 jz 0x004FE441
    }
    Push(c, 0x3F000000u);  // 004FE432 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x004FE43C);  // 004FE437 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 004FE43C add esp, 0x04
    goto loc_004FE410;  // 004FE43F jmp 0x004FE410
loc_004FE441:
    W32(c.esp + 0x28u, c.esi);  // 004FE441 mov [esp+0x28], esi
    W32(c.esp + 0x2Cu, c.esi);  // 004FE445 mov [esp+0x2C], esi
    W32(c.esp + 0x30u, c.esi);  // 004FE449 mov [esp+0x30], esi
    Push(c, 0x4u);  // 004FE44D push 0x04
    Push(c, 0x1u);  // 004FE44F push 0x01
    c.ecx = c.esp + 0x30u;  // 004FE451 lea ecx, [esp+0x30]
    W32(c.esp + 0x44u, c.esi);  // 004FE455 mov [esp+0x44], esi
    CallAt(c, 0x0045CAD0, 0x004FE45E);  // 004FE459 call 0x0045CAD0
    ua = R32(c.esp + 0x30u); ub = 0x1u;
    c.eax = R32(c.esp + 0x28u);  // 004FE463 mov eax, [esp+0x28]
    W32(c.eax, 0x1u);  // 004FE467 mov dword ptr [eax], 0x01
    if (ua <= ub) {  // 004FE46D jnbe 0x004FE480
        Push(c, 0x5u);  // 004FE46F push 0x05
        Push(c, 0x2u);  // 004FE471 push 0x02
        c.ecx = c.esp + 0x30u;  // 004FE473 lea ecx, [esp+0x30]
        CallAt(c, 0x0045CAD0, 0x004FE47C);  // 004FE477 call 0x0045CAD0
        c.eax = R32(c.esp + 0x28u);  // 004FE47C mov eax, [esp+0x28]
    }
    c.eax = c.eax + 0x4u;  // 004FE480 add eax, 0x04
    W32(c.eax, c.esi);  // 004FE483 mov [eax], esi
    if (R32(c.esp + 0x30u) <= 0x2u) {  // 004FE48A jnbe 0x004FE499
        Push(c, 0x6u);  // 004FE48C push 0x06
        Push(c, 0x3u);  // 004FE48E push 0x03
        c.ecx = c.esp + 0x30u;  // 004FE490 lea ecx, [esp+0x30]
        CallAt(c, 0x0045CAD0, 0x004FE499);  // 004FE494 call 0x0045CAD0
    }
    c.eax = R32(c.esp + 0x28u);  // 004FE499 mov eax, [esp+0x28]
    c.eax = c.eax + 0x8u;  // 004FE49D add eax, 0x08
    W32(c.eax, 0x3u);  // 004FE4A0 mov dword ptr [eax], 0x03
loc_004FE4A6:
    Push(c, c.esi);  // 004FE4A6 push esi
    c.edx = c.esp + 0x18u;  // 004FE4A7 lea edx, [esp+0x18]
    Push(c, 0x800A3Cu);  // 004FE4AB push 0x800A3C
    Push(c, c.edx);  // 004FE4B0 push edx
    CallAt(c, 0x0011A7D0, 0x004FE4B6);  // 004FE4B1 call 0x0011A7D0
    Push(c, 0x800A30u);  // 004FE4B6 push 0x800A30
    Push(c, c.eax);  // 004FE4BB push eax
    c.eax = c.esp + 0x24u;  // 004FE4BC lea eax, [esp+0x24]
    Push(c, c.eax);  // 004FE4C0 push eax
    W8(c.esp + 0x54u, uint8_t(0x1u));  // 004FE4C1 mov byte ptr [esp+0x54], 0x01
    CallAt(c, 0x0011EEC0, 0x004FE4CB);  // 004FE4C6 call 0x0011EEC0
    Push(c, 0x0u);  // 004FE4CB push 0x00
    Push(c, 0x0u);  // 004FE4CD push 0x00
    Push(c, 0x0u);  // 004FE4CF push 0x00
    Push(c, 0xD786B4Cu);  // 004FE4D1 push 0xD786B4C
    Push(c, c.eax);  // 004FE4D6 push eax
    W8(c.esp + 0x68u, uint8_t(0x2u));  // 004FE4D7 mov byte ptr [esp+0x68], 0x02
    CallAt(c, R32(0x9221C4u), 0x004FE4E2);  // 004FE4DC call [0x009221C4]
    c.esp = c.esp + 0x2Cu;  // 004FE4E2 add esp, 0x2C
    c.ecx = c.esp + 0x10u;  // 004FE4E5 lea ecx, [esp+0x10]
    c.edi = c.eax;  // 004FE4E9 mov edi, eax
    W8(c.esp + 0x3Cu, uint8_t(0x1u));  // 004FE4EB mov byte ptr [esp+0x3C], 0x01
    CallAt(c, 0x0011D640, 0x004FE4F5);  // 004FE4F0 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 004FE4F5 lea ecx, [esp+0x14]
    W8(c.esp + 0x3Cu, uint8_t(0x0u));  // 004FE4F9 mov byte ptr [esp+0x3C], 0x00
    CallAt(c, 0x0011D640, 0x004FE503);  // 004FE4FE call 0x0011D640
    Push(c, c.esi);  // 004FE503 push esi
    c.ecx = c.esp + 0x1Cu;  // 004FE504 lea ecx, [esp+0x1C]
    Push(c, 0x800A3Cu);  // 004FE508 push 0x800A3C
    Push(c, c.ecx);  // 004FE50D push ecx
    CallAt(c, 0x0011A7D0, 0x004FE513);  // 004FE50E call 0x0011A7D0
    Push(c, 0x0u);  // 004FE513 push 0x00
    Push(c, 0x0u);  // 004FE515 push 0x00
    Push(c, 0x0u);  // 004FE517 push 0x00
    Push(c, 0xD786B4Cu);  // 004FE519 push 0xD786B4C
    Push(c, c.eax);  // 004FE51E push eax
    W8(c.esp + 0x5Cu, uint8_t(0x3u));  // 004FE51F mov byte ptr [esp+0x5C], 0x03
    CallAt(c, R32(0x9221C4u), 0x004FE52A);  // 004FE524 call [0x009221C4]
    c.esp = c.esp + 0x20u;  // 004FE52A add esp, 0x20
    c.ecx = c.esp + 0x18u;  // 004FE52D lea ecx, [esp+0x18]
    W32(c.esp + 0x20u, c.eax);  // 004FE531 mov [esp+0x20], eax
    W8(c.esp + 0x3Cu, uint8_t(0x0u));  // 004FE535 mov byte ptr [esp+0x3C], 0x00
    CallAt(c, 0x0011D640, 0x004FE53F);  // 004FE53A call 0x0011D640
    Push(c, c.esi);  // 004FE53F push esi
    c.edx = c.esp + 0x20u;  // 004FE540 lea edx, [esp+0x20]
    Push(c, 0x800A14u);  // 004FE544 push 0x800A14
    Push(c, c.edx);  // 004FE549 push edx
    CallAt(c, 0x0011A7D0, 0x004FE54F);  // 004FE54A call 0x0011A7D0
    Push(c, 0x0u);  // 004FE54F push 0x00
    Push(c, 0x0u);  // 004FE551 push 0x00
    Push(c, 0x0u);  // 004FE553 push 0x00
    Push(c, 0xD786B4Cu);  // 004FE555 push 0xD786B4C
    Push(c, c.eax);  // 004FE55A push eax
    W8(c.esp + 0x5Cu, uint8_t(0x4u));  // 004FE55B mov byte ptr [esp+0x5C], 0x04
    CallAt(c, R32(0x9221C4u), 0x004FE566);  // 004FE560 call [0x009221C4]
    c.esp = c.esp + 0x20u;  // 004FE566 add esp, 0x20
    c.ecx = c.esp + 0x1Cu;  // 004FE569 lea ecx, [esp+0x1C]
    W32(c.esp + 0x24u, c.eax);  // 004FE56D mov [esp+0x24], eax
    W8(c.esp + 0x3Cu, uint8_t(0x0u));  // 004FE571 mov byte ptr [esp+0x3C], 0x00
    CallAt(c, 0x0011D640, 0x004FE57B);  // 004FE576 call 0x0011D640
    if (c.esi >= R32(c.esp + 0x30u)) {  // 004FE57F jb 0x004FE592
        c.ecx = c.esi + 0x4u;  // 004FE581 lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 004FE584 push ecx
        c.edx = c.esi + 0x1u;  // 004FE585 lea edx, [esi+0x01]
        Push(c, c.edx);  // 004FE588 push edx
        c.ecx = c.esp + 0x30u;  // 004FE589 lea ecx, [esp+0x30]
        CallAt(c, 0x0045CAD0, 0x004FE592);  // 004FE58D call 0x0045CAD0
    }
    c.eax = R32(c.esp + 0x28u);  // 004FE592 mov eax, [esp+0x28]
    c.ebx = R32(0x921DBCu);  // 004FE596 mov ebx, [0x00921DBC]
    c.ebp = R32(c.eax + c.esi * 4);  // 004FE59C mov ebp, [eax+esi*4]
    c.eax = c.eax + c.esi * 4;  // 004FE59F lea eax, [eax+esi*4]
    c.eax = R32(c.ebx + 0x890u);  // 004FE5A2 mov eax, [ebx+0x890]
    c.ebx = c.ebx + 0x888u;  // 004FE5A8 add ebx, 0x888
    if (c.ebp >= c.eax) {  // 004FE5B0 jb 0x004FE5C1
        c.edx = c.ebp + 0x4u;  // 004FE5B2 lea edx, [ebp+0x04]
        Push(c, c.edx);  // 004FE5B5 push edx
        c.eax = c.ebp + 0x1u;  // 004FE5B6 lea eax, [ebp+0x01]
        Push(c, c.eax);  // 004FE5B9 push eax
        c.ecx = c.ebx;  // 004FE5BA mov ecx, ebx
        CallAt(c, 0x00015A90, 0x004FE5C1);  // 004FE5BC call 0x00015A90
    }
    c.ecx = R32(c.ebx);  // 004FE5C1 mov ecx, [ebx]
    Push(c, 0x18u);  // 004FE5C3 push 0x18
    c.ebx = c.ecx + c.ebp * 4;  // 004FE5C5 lea ebx, [ecx+ebp*4]
    CallAt(c, R32(0x922928u), 0x004FE5CE);  // 004FE5C8 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004FE5CE add esp, 0x04
    if (c.eax != 0) {  // 004FE5D3 jz 0x004FE5FA
        c.edx = R32(c.esp + 0x20u);  // 004FE5D5 mov edx, [esp+0x20]
        c.ecx = R32(c.esp + 0x24u);  // 004FE5D9 mov ecx, [esp+0x24]
        W32(c.eax, 0x7FFB6Cu);  // 004FE5DD mov dword ptr [eax], 0x7FFB6C
        W32(c.eax + 0x4u, 0x4F4FC0u);  // 004FE5E3 mov dword ptr [eax+0x04], 0x4F4FC0
        W32(c.eax + 0x8u, c.edi);  // 004FE5EA mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.edx);  // 004FE5ED mov [eax+0x0C], edx
        W32(c.eax + 0x10u, c.ecx);  // 004FE5F0 mov [eax+0x10], ecx
        c.edx = R32(c.ebx);  // 004FE5F3 mov edx, [ebx]
        W32(c.eax + 0x14u, c.edx);  // 004FE5F5 mov [eax+0x14], edx
        goto loc_004FE5FC;  // 004FE5F8 jmp 0x004FE5FC
    }
    c.eax = 0u;  // 004FE5FA xor eax, eax
loc_004FE5FC:
    Push(c, 0x0u);  // 004FE5FC push 0x00
    Push(c, c.eax);  // 004FE5FE push eax
    Push(c, c.edi);  // 004FE5FF push edi
    Push(c, 0x0u);  // 004FE600 push 0x00
    Push(c, 0x0u);  // 004FE602 push 0x00
    Push(c, 0x0u);  // 004FE604 push 0x00
    CallAt(c, R32(0x92216Cu), 0x004FE60C);  // 004FE606 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 004FE60C add esp, 0x18
    c.esi = c.esi + 1u;  // 004FE60F inc esi
    c.eax = 0u;  // 004FE610 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(0x3u)) ? 1u : 0u);  // 004FE615 setl al
    if (c.eax != 0) goto loc_004FE4A6;  // 004FE61A jnz 0x004FE4A6
    c.eax = R32(c.esp + 0x28u);  // 004FE620 mov eax, [esp+0x28]
    ua = c.eax;
    W32(c.esp + 0x3Cu, 0xFFFFFFFFu);  // 004FE626 mov dword ptr [esp+0x3C], 0xFFFFFFFF
    if (ua != 0) {  // 004FE62E jz 0x004FE639
        Push(c, c.eax);  // 004FE630 push eax
        CallAt(c, 0x002F5E10, 0x004FE636);  // 004FE631 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 004FE636 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x34u);  // 004FE639 mov ecx, [esp+0x34]
    c.edi = Pop(c);  // 004FE63D pop edi
    c.esi = Pop(c);  // 004FE63E pop esi
    c.ebp = Pop(c);  // 004FE63F pop ebp
    W32(c.fs_base, c.ecx);  // 004FE640 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004FE647 pop ebx
    c.esp = c.esp + 0x30u;  // 004FE648 add esp, 0x30
    return Ret(c);  // 004FE64B ret
}

// BroLvl_kasserine_pass_SniperFire (005037E0): calls BroLvl_oran_Scr_WaitTillOutputStr_ORAN_WaitTill_4B14F0 ("end"), the script interface's GScr_PlayLoopSound ("sniper fire", "sniper killed", "sniper ricochet", "sniper_hit"), the script interface's ScrIface_Alloc ("sniper fire"), the script interface's Scr_BeginThread, the script interface's Scr_InThread, Scr_WaitFrames, the script interface's GScr_PlayLoopSound ("Sniper_fire"), Scr_WaitTill, the script interface's GScr_StopSound, the texts "end"; sets to 1 the byte +0x38 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_kasserine_pass_SniperFire(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005037E0 push 0xFFFFFFFF
    Push(c, 0x347410u);  // 005037E2 push 0x347410
    c.eax = R32(c.fs_base);  // 005037E7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005037ED push eax
    W32(c.fs_base, c.esp);  // 005037EE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 005037F5 sub esp, 0x10
    Push(c, c.ebx);  // 005037F8 push ebx
    Push(c, c.esi);  // 005037F9 push esi
    Push(c, c.edi);  // 005037FA push edi
    Push(c, 0x82DFEBu);  // 005037FB push 0x82DFEB
    c.ecx = c.esp + 0x10u;  // 00503800 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00503809);  // 00503804 call 0x0011EB50
    c.eax = c.esp + 0xCu;  // 00503809 lea eax, [esp+0x0C]
    Push(c, 0x832B28u);  // 0050380D push 0x832B28
    c.ebx = 0u;  // 00503812 xor ebx, ebx
    Push(c, c.eax);  // 00503814 push eax
    W32(c.esp + 0x2Cu, c.ebx);  // 00503815 mov [esp+0x2C], ebx
    CallAt(c, 0x0011D7C0, 0x0050381E);  // 00503819 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0050381E add esp, 0x08
    if ((c.eax & 0xFF) != 0) goto loc_005039BD;  // 00503823 jnz 0x005039BD
    c.edi = R32(c.esp + 0x2Cu);  // 00503829 mov edi, [esp+0x2C]
    c.ecx = c.ecx;  // 0050382D lea ecx, [ecx]
loc_00503830:
    c.ecx = c.esp + 0xCu;  // 00503830 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 00503834 push ecx
    c.eax = 0x54E3B2B6u;  // 00503835 mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 0050383A push eax
    Push(c, c.ecx);  // 0050383B push ecx
    c.eax = c.esp;  // 0050383C mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 0050383E mov [esp+0x24], esp
    W32(c.eax, c.edi);  // 00503842 mov [eax], edi
    CallAt(c, 0x004B14F0, 0x00503849);  // 00503844 call 0x004B14F0
    c.edx = c.esp + 0x18u;  // 00503849 lea edx, [esp+0x18]
    Push(c, 0x800F34u);  // 0050384D push 0x800F34
    Push(c, c.edx);  // 00503852 push edx
    CallAt(c, 0x0011D7C0, 0x00503858);  // 00503853 call 0x0011D7C0
    c.esp = c.esp + 0x14u;  // 00503858 add esp, 0x14
    if ((c.eax & 0xFF) != 0) goto loc_005038E6;  // 0050385D jnz 0x005038E6
    c.eax = c.esp + 0xCu;  // 00503863 lea eax, [esp+0x0C]
    Push(c, 0x800F24u);  // 00503867 push 0x800F24
    Push(c, c.eax);  // 0050386C push eax
    CallAt(c, 0x0011D7C0, 0x00503872);  // 0050386D call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 00503872 add esp, 0x08
    if ((c.eax & 0xFF) != 0) goto loc_005038E6;  // 00503877 jnz 0x005038E6
    c.ecx = c.esp + 0xCu;  // 00503879 lea ecx, [esp+0x0C]
    Push(c, 0x800F14u);  // 0050387D push 0x800F14
    Push(c, c.ecx);  // 00503882 push ecx
    CallAt(c, 0x0011D7C0, 0x00503888);  // 00503883 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 00503888 add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_005039A3;  // 0050388D jz 0x005039A3
    Push(c, 0x80048Cu);  // 00503893 push 0x80048C
    c.ecx = c.esp + 0x14u;  // 00503898 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005038A1);  // 0050389C call 0x0011EB50
    c.eax = R32(0x921DD0u);  // 005038A1 mov eax, [0x00921DD0]
    Push(c, c.ebx);  // 005038A6 push ebx
    Push(c, c.ebx);  // 005038A7 push ebx
    Push(c, 0xED34C1BCu);  // 005038A8 push 0xED34C1BC
    c.edx = c.esp + 0x1Cu;  // 005038AD lea edx, [esp+0x1C]
    Push(c, c.edx);  // 005038B1 push edx
    Push(c, c.eax);  // 005038B2 push eax
    W8(c.esp + 0x38u, uint8_t(0x2u));  // 005038B3 mov byte ptr [esp+0x38], 0x02
    CallAt(c, R32(0x9221E4u), 0x005038BE);  // 005038B8 call [0x009221E4]
    c.esp = c.esp + 0x14u;  // 005038BE add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 005038C1 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 005038C5 mov esi, eax
    W8(c.esp + 0x24u, uint8_t((c.ebx & 0xFF)));  // 005038C7 mov byte ptr [esp+0x24], bl
    CallAt(c, 0x0011D640, 0x005038D0);  // 005038CB call 0x0011D640
    c.eax = 0xED34C1BCu;  // 005038D0 mov eax, 0xED34C1BC
    Push(c, c.eax);  // 005038D5 push eax
    Push(c, c.ecx);  // 005038D6 push ecx
    c.ecx = R32(0x921DD0u);  // 005038D7 mov ecx, [0x00921DD0]
    c.eax = c.esp;  // 005038DD mov eax, esp
    W32(c.eax, c.ecx);  // 005038DF mov [eax], ecx
    goto loc_00503990;  // 005038E1 jmp 0x00503990
loc_005038E6:
    c.edx = c.esp + 0xCu;  // 005038E6 lea edx, [esp+0x0C]
    Push(c, 0x800F34u);  // 005038EA push 0x800F34
    Push(c, c.edx);  // 005038EF push edx
    CallAt(c, 0x0011D7C0, 0x005038F5);  // 005038F0 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 005038F5 add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_00503941;  // 005038FA jz 0x00503941
    Push(c, 0xCu);  // 005038FC push 0x0C
    CallAt(c, R32(0x922928u), 0x00503904);  // 005038FE call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00503904 add esp, 0x04
    if (c.eax != c.ebx) {  // 00503909 jz 0x0050391D
        W32(c.eax, 0x7F5BA0u);  // 0050390B mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4F1D00u);  // 00503911 mov dword ptr [eax+0x04], 0x4F1D00
        W32(c.eax + 0x8u, c.edi);  // 00503918 mov [eax+0x08], edi
        goto loc_0050391F;  // 0050391B jmp 0x0050391F
    }
    c.eax = 0u;  // 0050391D xor eax, eax
loc_0050391F:
    Push(c, c.ebx);  // 0050391F push ebx
    Push(c, c.eax);  // 00503920 push eax
    Push(c, c.edi);  // 00503921 push edi
    Push(c, c.ebx);  // 00503922 push ebx
    Push(c, c.ebx);  // 00503923 push ebx
    Push(c, c.ebx);  // 00503924 push ebx
    CallAt(c, R32(0x922168u), 0x0050392B);  // 00503925 call [0x00922168]
    c.esp = c.esp + 0x18u;  // 0050392B add esp, 0x18
    CallAt(c, R32(0x92218Cu), 0x00503934);  // 0050392E call [0x0092218C]
    if ((c.eax & 0xFF) == 0) goto loc_00503941;  // 00503936 jz 0x00503941
    Push(c, c.ebx);  // 00503938 push ebx
    CallAt(c, 0x0011E540, 0x0050393E);  // 00503939 call 0x0011E540
    c.esp = c.esp + 0x4u;  // 0050393E add esp, 0x04
loc_00503941:
    Push(c, 0x800024u);  // 00503941 push 0x800024
    c.ecx = c.esp + 0x18u;  // 00503946 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0050394F);  // 0050394A call 0x0011EB50
    c.ecx = R32(0x921DD0u);  // 0050394F mov ecx, [0x00921DD0]
    Push(c, c.ebx);  // 00503955 push ebx
    Push(c, c.ebx);  // 00503956 push ebx
    Push(c, 0xED34C1BCu);  // 00503957 push 0xED34C1BC
    c.eax = c.esp + 0x20u;  // 0050395C lea eax, [esp+0x20]
    Push(c, c.eax);  // 00503960 push eax
    Push(c, c.ecx);  // 00503961 push ecx
    W8(c.esp + 0x38u, uint8_t(0x1u));  // 00503962 mov byte ptr [esp+0x38], 0x01
    CallAt(c, R32(0x9221E4u), 0x0050396D);  // 00503967 call [0x009221E4]
    c.esp = c.esp + 0x14u;  // 0050396D add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 00503970 lea ecx, [esp+0x14]
    c.esi = c.eax;  // 00503974 mov esi, eax
    W8(c.esp + 0x24u, uint8_t((c.ebx & 0xFF)));  // 00503976 mov byte ptr [esp+0x24], bl
    CallAt(c, 0x0011D640, 0x0050397F);  // 0050397A call 0x0011D640
    c.edx = R32(0x921DD0u);  // 0050397F mov edx, [0x00921DD0]
    c.eax = 0xED34C1BCu;  // 00503985 mov eax, 0xED34C1BC
    Push(c, c.eax);  // 0050398A push eax
    Push(c, c.ecx);  // 0050398B push ecx
    c.eax = c.esp;  // 0050398C mov eax, esp
    W32(c.eax, c.edx);  // 0050398E mov [eax], edx
loc_00503990:
    W32(c.esp + 0x20u, c.esp);  // 00503990 mov [esp+0x20], esp
    CallAt(c, 0x0011E570, 0x00503999);  // 00503994 call 0x0011E570
    Push(c, c.esi);  // 00503999 push esi
    CallAt(c, R32(0x9221ECu), 0x005039A0);  // 0050399A call [0x009221EC]
    c.esp = c.esp + 0xCu;  // 005039A0 add esp, 0x0C
loc_005039A3:
    c.eax = c.esp + 0xCu;  // 005039A3 lea eax, [esp+0x0C]
    Push(c, 0x832B28u);  // 005039A7 push 0x832B28
    Push(c, c.eax);  // 005039AC push eax
    CallAt(c, 0x0011D7C0, 0x005039B2);  // 005039AD call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 005039B2 add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_00503830;  // 005039B7 jz 0x00503830
loc_005039BD:
    c.ecx = c.esp + 0xCu;  // 005039BD lea ecx, [esp+0x0C]
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 005039C1 mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005039CE);  // 005039C9 call 0x0011D640
    c.ecx = R32(c.esp + 0x1Cu);  // 005039CE mov ecx, [esp+0x1C]
    c.edi = Pop(c);  // 005039D2 pop edi
    c.esi = Pop(c);  // 005039D3 pop esi
    W32(c.fs_base, c.ecx);  // 005039D4 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005039DB pop ebx
    c.esp = c.esp + 0x1Cu;  // 005039DC add esp, 0x1C
    return Ret(c);  // 005039DF ret
}

// BroLvl_kasserine_pass_SpawnTierGuys (00506140): calls Scr_WaitTill, Scr_GetEntArray ("tier_guys_"), DynArray_Resize ("targetname"), ScrCall_ScrEnt_GetTarget, Scr_GetNodeArray, DynArray_Resize, the script interface's 0x17710, DynArray_Resize, the script interface's GScr_ForceSpawn, Scr_HashName ("finished spawning"), Scr_WaitTill, DynArray_ReserveInt0_PROLOGUE, the script interface's GScr_SetGoalPosFromNode, Scr_Free (2 times); sets to 1 the bytes +0x50, +0x3C, +0x3C of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_kasserine_pass_SpawnTierGuys(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00506140 push 0xFFFFFFFF
    Push(c, 0x3476F1u);  // 00506142 push 0x3476F1
    c.eax = R32(c.fs_base);  // 00506147 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0050614D push eax
    W32(c.fs_base, c.esp);  // 0050614E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x24u;  // 00506155 sub esp, 0x24
    Push(c, c.ebx);  // 00506158 push ebx
    Push(c, c.ebp);  // 00506159 push ebp
    Push(c, c.esi);  // 0050615A push esi
    Push(c, c.edi);  // 0050615B push edi
    c.eax = 0xB660FB48u;  // 0050615C mov eax, 0xB660FB48
    Push(c, c.eax);  // 00506161 push eax
    Push(c, c.ecx);  // 00506162 push ecx
    c.ecx = R32(c.esp + 0x4Cu);  // 00506163 mov ecx, [esp+0x4C]
    c.eax = c.esp;  // 00506167 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00506169 mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 0050616D mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00506174);  // 0050616F call 0x0011E570
    c.ebx = 0u;  // 00506174 xor ebx, ebx
    W32(c.esp + 0x24u, c.ebx);  // 00506176 mov [esp+0x24], ebx
    W32(c.esp + 0x28u, c.ebx);  // 0050617A mov [esp+0x28], ebx
    W32(c.esp + 0x2Cu, c.ebx);  // 0050617E mov [esp+0x2C], ebx
    W32(c.esp + 0x44u, c.ebx);  // 00506182 mov [esp+0x44], ebx
    W32(c.esp + 0x30u, c.ebx);  // 00506186 mov [esp+0x30], ebx
    W32(c.esp + 0x34u, c.ebx);  // 0050618A mov [esp+0x34], ebx
    W32(c.esp + 0x38u, c.ebx);  // 0050618E mov [esp+0x38], ebx
    c.edx = R32(c.esp + 0x50u);  // 00506192 mov edx, [esp+0x50]
    Push(c, c.edx);  // 00506196 push edx
    c.eax = c.esp + 0x50u;  // 00506197 lea eax, [esp+0x50]
    Push(c, 0x801204u);  // 0050619B push 0x801204
    Push(c, c.eax);  // 005061A0 push eax
    W8(c.esp + 0x50u, uint8_t(0x1u));  // 005061A1 mov byte ptr [esp+0x50], 0x01
    CallAt(c, 0x0011A7D0, 0x005061AB);  // 005061A6 call 0x0011A7D0
    Push(c, c.ebx);  // 005061AB push ebx
    c.edx = c.esp + 0x34u;  // 005061AC lea edx, [esp+0x34]
    Push(c, c.edx);  // 005061B0 push edx
    c.ecx = 0xD786B4Cu;  // 005061B1 mov ecx, 0xD786B4C
    Push(c, c.ecx);  // 005061B6 push ecx
    Push(c, c.eax);  // 005061B7 push eax
    W8(c.esp + 0x60u, uint8_t(0x2u));  // 005061B8 mov byte ptr [esp+0x60], 0x02
    CallAt(c, 0x0011F5D0, 0x005061C2);  // 005061BD call 0x0011F5D0
    c.esp = c.esp + 0x24u;  // 005061C2 add esp, 0x24
    c.ecx = c.esp + 0x44u;  // 005061C5 lea ecx, [esp+0x44]
    W8(c.esp + 0x3Cu, uint8_t(0x1u));  // 005061C9 mov byte ptr [esp+0x3C], 0x01
    CallAt(c, 0x0011D640, 0x005061D3);  // 005061CE call 0x0011D640
    c.edx = R32(c.esp + 0x24u);  // 005061D3 mov edx, [esp+0x24]
    c.eax = 0u;  // 005061D7 xor eax, eax
    c.ebp = 0u;  // 005061D9 xor ebp, ebp
    SetLow8(c.eax, (int32_t(c.edx) > int32_t(c.ebx)) ? 1u : 0u);  // 005061DD setnle al
    if (c.eax == c.ebx) goto loc_0050633E;  // 005061E2 jz 0x0050633E
    goto loc_005061F0;  // 005061E8 jmp 0x005061F0
loc_005061F0:
    Push(c, 0x82DDA8u);  // 005061F0 push 0x82DDA8
    c.ecx = c.esp + 0x48u;  // 005061F5 lea ecx, [esp+0x48]
    CallAt(c, 0x0011EB50, 0x005061FE);  // 005061F9 call 0x0011EB50
    ua = c.ebp; ub = R32(c.esp + 0x24u);
    W8(c.esp + 0x3Cu, uint8_t(0x3u));  // 00506202 mov byte ptr [esp+0x3C], 0x03
    if (ua >= ub) {  // 00506207 jb 0x0050621A
        c.ecx = c.ebp + 0x4u;  // 00506209 lea ecx, [ebp+0x04]
        Push(c, c.ecx);  // 0050620C push ecx
        c.edx = c.ebp + 0x1u;  // 0050620D lea edx, [ebp+0x01]
        Push(c, c.edx);  // 00506210 push edx
        c.ecx = c.esp + 0x24u;  // 00506211 lea ecx, [esp+0x24]
        CallAt(c, 0x00015A90, 0x0050621A);  // 00506215 call 0x00015A90
    }
    c.eax = R32(c.esp + 0x1Cu);  // 0050621A mov eax, [esp+0x1C]
    c.edx = c.esp + 0x10u;  // 0050621E lea edx, [esp+0x10]
    c.ecx = c.eax + c.ebp * 4;  // 00506222 lea ecx, [eax+ebp*4]
    Push(c, c.edx);  // 00506225 push edx
    CallAt(c, 0x00119E50, 0x0050622B);  // 00506226 call 0x00119E50
    c.ecx = c.esp + 0x28u;  // 0050622B lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 0050622F push ecx
    c.edx = c.esp + 0x48u;  // 00506230 lea edx, [esp+0x48]
    Push(c, c.edx);  // 00506234 push edx
    Push(c, c.eax);  // 00506235 push eax
    W8(c.esp + 0x48u, uint8_t(0x4u));  // 00506236 mov byte ptr [esp+0x48], 0x04
    CallAt(c, 0x0011F1B0, 0x00506240);  // 0050623B call 0x0011F1B0
    c.esp = c.esp + 0xCu;  // 00506240 add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 00506243 lea ecx, [esp+0x10]
    W8(c.esp + 0x3Cu, uint8_t(0x3u));  // 00506247 mov byte ptr [esp+0x3C], 0x03
    CallAt(c, 0x0011D640, 0x00506251);  // 0050624C call 0x0011D640
    c.ecx = c.esp + 0x44u;  // 00506251 lea ecx, [esp+0x44]
    W8(c.esp + 0x3Cu, uint8_t(0x1u));  // 00506255 mov byte ptr [esp+0x3C], 0x01
    CallAt(c, 0x0011D640, 0x0050625F);  // 0050625A call 0x0011D640
loc_0050625F:
    c.esi = 0u;  // 0050625F xor esi, esi
loc_00506261:
    if (c.ebp >= R32(c.esp + 0x24u)) {  // 00506265 jb 0x00506278
        c.ecx = c.ebp + 0x4u;  // 00506267 lea ecx, [ebp+0x04]
        Push(c, c.ecx);  // 0050626A push ecx
        c.edx = c.ebp + 0x1u;  // 0050626B lea edx, [ebp+0x01]
        Push(c, c.edx);  // 0050626E push edx
        c.ecx = c.esp + 0x24u;  // 0050626F lea ecx, [esp+0x24]
        CallAt(c, 0x00015A90, 0x00506278);  // 00506273 call 0x00015A90
    }
    c.eax = R32(c.esp + 0x1Cu);  // 00506278 mov eax, [esp+0x1C]
    c.ecx = R32(c.eax + c.ebp * 4);  // 0050627C mov ecx, [eax+ebp*4]
    c.eax = c.eax + c.ebp * 4;  // 0050627F lea eax, [eax+ebp*4]
    Push(c, c.ecx);  // 00506282 push ecx
    CallAt(c, R32(0x922B88u), 0x00506289);  // 00506283 call [0x00922B88]
    c.edx = 0u;  // 00506289 xor edx, edx
    c.esp = c.esp + 0x4u;  // 0050628B add esp, 0x04
    SetLow8(c.edx, (int32_t(c.eax) > int32_t(c.ebx)) ? 1u : 0u);  // 00506290 setnle dl
    c.eax = c.edx;  // 00506293 mov eax, edx
    if (c.eax != c.ebx) {  // 00506297 jz 0x0050632A
        if (c.ebp >= R32(c.esp + 0x24u)) {  // 005062A1 jb 0x005062B4
            c.ecx = c.ebp + 0x4u;  // 005062A3 lea ecx, [ebp+0x04]
            Push(c, c.ecx);  // 005062A6 push ecx
            c.edx = c.ebp + 0x1u;  // 005062A7 lea edx, [ebp+0x01]
            Push(c, c.edx);  // 005062AA push edx
            c.ecx = c.esp + 0x24u;  // 005062AB lea ecx, [esp+0x24]
            CallAt(c, 0x00015A90, 0x005062B4);  // 005062AF call 0x00015A90
        }
        c.eax = R32(c.esp + 0x1Cu);  // 005062B4 mov eax, [esp+0x1C]
        c.eax = c.eax + c.ebp * 4;  // 005062B8 lea eax, [eax+ebp*4]
        c.eax = R32(c.eax);  // 005062BB mov eax, [eax]
        Push(c, c.ebx);  // 005062BD push ebx
        Push(c, c.eax);  // 005062BE push eax
        CallAt(c, R32(0x922520u), 0x005062C5);  // 005062BF call [0x00922520]
        c.ecx = c.esp + 0x1Cu;  // 005062C5 lea ecx, [esp+0x1C]
        Push(c, 0x7F6000u);  // 005062C9 push 0x7F6000
        Push(c, c.ecx);  // 005062CE push ecx
        c.edi = c.eax;  // 005062CF mov edi, eax
        CallAt(c, 0x0011D890, 0x005062D6);  // 005062D1 call 0x0011D890
        c.edx = R32(c.eax);  // 005062D6 mov edx, [eax]
        c.esp = c.esp + 0x10u;  // 005062D8 add esp, 0x10
        Push(c, c.edx);  // 005062DB push edx
        Push(c, c.ecx);  // 005062DC push ecx
        c.eax = c.esp;  // 005062DD mov eax, esp
        W32(c.esp + 0x20u, c.esp);  // 005062DF mov [esp+0x20], esp
        W32(c.eax, c.edi);  // 005062E3 mov [eax], edi
        CallAt(c, 0x0011E570, 0x005062EA);  // 005062E5 call 0x0011E570
        c.eax = R32(c.esp + 0x38u);  // 005062EA mov eax, [esp+0x38]
        c.esp = c.esp + 0x8u;  // 005062EE add esp, 0x08
        if (c.esi >= c.eax) {  // 005062F3 jb 0x00506306
            c.ecx = c.esi + 0x4u;  // 005062F5 lea ecx, [esi+0x04]
            Push(c, c.ecx);  // 005062F8 push ecx
            c.edx = c.esi + 0x1u;  // 005062F9 lea edx, [esi+0x01]
            Push(c, c.edx);  // 005062FC push edx
            c.ecx = c.esp + 0x30u;  // 005062FD lea ecx, [esp+0x30]
            CallAt(c, 0x0045D480, 0x00506306);  // 00506301 call 0x0045D480
        }
        c.eax = R32(c.esp + 0x28u);  // 00506306 mov eax, [esp+0x28]
        c.eax = c.eax + c.esi * 4;  // 0050630A lea eax, [eax+esi*4]
        Push(c, c.eax);  // 0050630D push eax
        Push(c, c.edi);  // 0050630E push edi
        CallAt(c, R32(0x922688u), 0x00506315);  // 0050630F call [0x00922688]
        c.eax = R32(c.esp + 0x38u);  // 00506315 mov eax, [esp+0x38]
        c.esp = c.esp + 0x8u;  // 00506319 add esp, 0x08
        c.esi = c.esi + 1u;  // 0050631C inc esi
        if (int32_t(c.esi) <= int32_t(c.eax)) goto loc_00506261;  // 0050631F jle 0x00506261
        goto loc_0050625F;  // 00506325 jmp 0x0050625F
    }
    c.edx = R32(c.esp + 0x24u);  // 0050632A mov edx, [esp+0x24]
    c.ebp = c.ebp + 1u;  // 0050632E inc ebp
    c.eax = 0u;  // 0050632F xor eax, eax
    SetLow8(c.eax, (int32_t(c.ebp) < int32_t(c.edx)) ? 1u : 0u);  // 00506333 setl al
    if (c.eax != c.ebx) goto loc_005061F0;  // 00506338 jnz 0x005061F0
loc_0050633E:
    c.eax = R32(c.esp + 0x28u);  // 0050633E mov eax, [esp+0x28]
    ua = c.eax; ub = c.ebx;
    W8(c.esp + 0x3Cu, uint8_t((c.ebx & 0xFF)));  // 00506344 mov byte ptr [esp+0x3C], bl
    if (ua != ub) {  // 00506348 jz 0x00506353
        Push(c, c.eax);  // 0050634A push eax
        CallAt(c, 0x002F5E10, 0x00506350);  // 0050634B call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00506350 add esp, 0x04
    }
    c.eax = R32(c.esp + 0x1Cu);  // 00506353 mov eax, [esp+0x1C]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x3Cu, 0xFFFFFFFFu);  // 00506359 mov dword ptr [esp+0x3C], 0xFFFFFFFF
    if (ua != ub) {  // 00506361 jz 0x0050636C
        Push(c, c.eax);  // 00506363 push eax
        CallAt(c, 0x002F5E10, 0x00506369);  // 00506364 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00506369 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x34u);  // 0050636C mov ecx, [esp+0x34]
    c.edi = Pop(c);  // 00506370 pop edi
    c.esi = Pop(c);  // 00506371 pop esi
    c.ebp = Pop(c);  // 00506372 pop ebp
    W32(c.fs_base, c.ecx);  // 00506373 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0050637A pop ebx
    c.esp = c.esp + 0x30u;  // 0050637B add esp, 0x30
    return Ret(c);  // 0050637E ret
}

// BroLvl_kasspass_GetAI_DynArray_Resize_axis (00506460): calls the script interface's GScr_GetAI ("axis"), DynArray_Resize, the script interface's GScr_IsAlive, DynArray_Resize, the script interface's ScrEnt_GetHealth, DynArray_Resize, the script interface's GScr_DoDamage, Scr_Wait, BroScr_GetFriendlyChainNode ("e9_killed_the_deathbowl_guys_chain"), the script interface's GScr_SetGoalNode, Scr_Free; sets to 1 the byte +0x40 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_kasspass_GetAI_DynArray_Resize_axis(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00506460 push 0xFFFFFFFF
    Push(c, 0x34771Du);  // 00506462 push 0x34771D
    c.eax = R32(c.fs_base);  // 00506467 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0050646D push eax
    W32(c.fs_base, c.esp);  // 0050646E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x20u;  // 00506475 sub esp, 0x20
    Push(c, c.ebx);  // 00506478 push ebx
    Push(c, c.ebp);  // 00506479 push ebp
    c.ebp = 0u;  // 0050647A xor ebp, ebp
    Push(c, c.esi);  // 0050647C push esi
    Push(c, c.edi);  // 0050647D push edi
    W32(c.esp + 0x18u, c.ebp);  // 0050647E mov [esp+0x18], ebp
    W32(c.esp + 0x1Cu, c.ebp);  // 00506482 mov [esp+0x1C], ebp
    W32(c.esp + 0x20u, c.ebp);  // 00506486 mov [esp+0x20], ebp
    Push(c, 0x83208Cu);  // 0050648A push 0x83208C
    c.ecx = c.esp + 0x14u;  // 0050648F lea ecx, [esp+0x14]
    W32(c.esp + 0x3Cu, c.ebp);  // 00506493 mov [esp+0x3C], ebp
    CallAt(c, 0x0011EB50, 0x0050649C);  // 00506497 call 0x0011EB50
    c.eax = c.esp + 0x10u;  // 0050649C lea eax, [esp+0x10]
    Push(c, c.eax);  // 005064A0 push eax
    c.ecx = c.esp + 0x1Cu;  // 005064A1 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 005064A5 push ecx
    W8(c.esp + 0x40u, uint8_t(0x1u));  // 005064A6 mov byte ptr [esp+0x40], 0x01
    CallAt(c, R32(0x9223D0u), 0x005064B1);  // 005064AB call [0x009223D0]
    c.esp = c.esp + 0x8u;  // 005064B1 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 005064B4 lea ecx, [esp+0x10]
    W8(c.esp + 0x38u, uint8_t(0x0u));  // 005064B8 mov byte ptr [esp+0x38], 0x00
    CallAt(c, 0x0011D640, 0x005064C2);  // 005064BD call 0x0011D640
    c.ecx = R32(c.esp + 0x20u);  // 005064C2 mov ecx, [esp+0x20]
    c.eax = 0u;  // 005064C6 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebp)) ? 1u : 0u);  // 005064CA setnle al
    if (c.eax == c.ebp) goto loc_005065CD;  // 005064CF jz 0x005065CD
    c.edi = 0u;  // 005064D5 xor edi, edi
    c.esi = 0x1u;  // 005064D7 mov esi, 0x01
    c.esp = c.esp;  // 005064DC lea esp, [esp]
loc_005064E0:
    c.ebx = c.esi - 0x1u;  // 005064E0 lea ebx, [esi-0x01]
    if (c.ebx < c.ecx) {  // 005064E5 jnb 0x005064F0
        c.edx = R32(c.esp + 0x18u);  // 005064E7 mov edx, [esp+0x18]
        c.eax = c.edi + c.edx * 1;  // 005064EB lea eax, [edi+edx*1]
        goto loc_00506505;  // 005064EE jmp 0x00506505
    }
    c.eax = c.esi + 0x3u;  // 005064F0 lea eax, [esi+0x03]
    Push(c, c.eax);  // 005064F3 push eax
    Push(c, c.esi);  // 005064F4 push esi
    c.ecx = c.esp + 0x20u;  // 005064F5 lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x005064FE);  // 005064F9 call 0x00015A90
    c.ecx = R32(c.esp + 0x18u);  // 005064FE mov ecx, [esp+0x18]
    c.eax = c.edi + c.ecx * 1;  // 00506502 lea eax, [edi+ecx*1]
loc_00506505:
    c.eax = R32(c.eax);  // 00506505 mov eax, [eax]
    Push(c, c.eax);  // 00506507 push eax
    CallAt(c, R32(0x922210u), 0x0050650E);  // 00506508 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 0050650E add esp, 0x04
    if (c.eax == 0) goto loc_005065B1;  // 00506513 jz 0x005065B1
    c.xmm[0] = X86Xmm{};  // 00506519 xorps xmm0, xmm0
    ua = c.ebx; ub = R32(c.esp + 0x20u);
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00506520 movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00506526 movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0050652C movss [esp+0x2C], xmm0
    if (ua < ub) {  // 00506532 jnb 0x0050653D
        c.edx = R32(c.esp + 0x18u);  // 00506534 mov edx, [esp+0x18]
        c.eax = c.edi + c.edx * 1;  // 00506538 lea eax, [edi+edx*1]
        goto loc_00506552;  // 0050653B jmp 0x00506552
    }
    c.eax = c.esi + 0x3u;  // 0050653D lea eax, [esi+0x03]
    Push(c, c.eax);  // 00506540 push eax
    Push(c, c.esi);  // 00506541 push esi
    c.ecx = c.esp + 0x20u;  // 00506542 lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x0050654B);  // 00506546 call 0x00015A90
    c.ecx = R32(c.esp + 0x18u);  // 0050654B mov ecx, [esp+0x18]
    c.eax = c.edi + c.ecx * 1;  // 0050654F lea eax, [edi+ecx*1]
loc_00506552:
    c.edx = R32(c.eax);  // 00506552 mov edx, [eax]
    Push(c, c.edx);  // 00506554 push edx
    CallAt(c, R32(0x922B90u), 0x0050655B);  // 00506555 call [0x00922B90]
    c.ebp = c.eax;  // 0050655B mov ebp, eax
    c.eax = R32(c.esp + 0x24u);  // 0050655D mov eax, [esp+0x24]
    c.esp = c.esp + 0x4u;  // 00506561 add esp, 0x04
    if (c.ebx < c.eax) {  // 00506566 jnb 0x00506570
        c.eax = R32(c.esp + 0x18u);  // 00506568 mov eax, [esp+0x18]
        c.eax = c.eax + c.edi;  // 0050656C add eax, edi
        goto loc_00506585;  // 0050656E jmp 0x00506585
    }
    c.ecx = c.esi + 0x3u;  // 00506570 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 00506573 push ecx
    Push(c, c.esi);  // 00506574 push esi
    c.ecx = c.esp + 0x20u;  // 00506575 lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x0050657E);  // 00506579 call 0x00015A90
    c.edx = R32(c.esp + 0x18u);  // 0050657E mov edx, [esp+0x18]
    c.eax = c.edi + c.edx * 1;  // 00506582 lea eax, [edi+edx*1]
loc_00506585:
    c.eax = R32(c.eax);  // 00506585 mov eax, [eax]
    c.ebp = c.ebp - 1u;  // 00506587 dec ebp
    W32(c.esp + 0x10u, c.ebp);  // 00506588 mov [esp+0x10], ebp
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 0050658C fild [esp+0x10]
    c.ecx = c.esp + 0x24u;  // 00506590 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 00506594 push ecx
    FstpF(c, c.esp + 0x14u);  // 00506595 fstp [esp+0x14]
    c.edx = R32(c.esp + 0x14u);  // 00506599 mov edx, [esp+0x14]
    Push(c, c.edx);  // 0050659D push edx
    Push(c, c.eax);  // 0050659E push eax
    CallAt(c, R32(0x922558u), 0x005065A5);  // 0050659F call [0x00922558]
    Push(c, 0x0u);  // 005065A5 push 0x00
    CallAt(c, 0x0011E4F0, 0x005065AC);  // 005065A7 call 0x0011E4F0
    c.esp = c.esp + 0x10u;  // 005065AC add esp, 0x10
    c.ebp = 0u;  // 005065AF xor ebp, ebp
loc_005065B1:
    c.ecx = R32(c.esp + 0x20u);  // 005065B1 mov ecx, [esp+0x20]
    c.esi = c.esi + 1u;  // 005065B5 inc esi
    c.edx = 0u;  // 005065B6 xor edx, edx
    c.eax = c.esi - 0x1u;  // 005065B8 lea eax, [esi-0x01]
    c.edi = c.edi + 0x4u;  // 005065BB add edi, 0x04
    SetLow8(c.edx, (int32_t(c.eax) < int32_t(c.ecx)) ? 1u : 0u);  // 005065C0 setl dl
    c.eax = c.edx;  // 005065C3 mov eax, edx
    if (c.eax != c.ebp) goto loc_005064E0;  // 005065C7 jnz 0x005064E0
loc_005065CD:
    Push(c, c.ecx);  // 005065CD push ecx
    c.ecx = c.esp;  // 005065CE mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 005065D0 mov [esp+0x14], esp
    Push(c, 0x80122Cu);  // 005065D4 push 0x80122C
    CallAt(c, 0x0011EB50, 0x005065DE);  // 005065D9 call 0x0011EB50
    c.eax = c.esp + 0x18u;  // 005065DE lea eax, [esp+0x18]
    Push(c, c.eax);  // 005065E2 push eax
    CallAt(c, 0x001AA3B0, 0x005065E8);  // 005065E3 call 0x001AA3B0
    c.edx = R32(0x921DD0u);  // 005065E8 mov edx, [0x00921DD0]
    c.ecx = c.esp + 0x1Cu;  // 005065EE lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 005065F2 push ecx
    Push(c, c.edx);  // 005065F3 push edx
    CallAt(c, R32(0x922618u), 0x005065FA);  // 005065F4 call [0x00922618]
    c.eax = R32(c.esp + 0x28u);  // 005065FA mov eax, [esp+0x28]
    c.esp = c.esp + 0x10u;  // 005065FE add esp, 0x10
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x38u, 0xFFFFFFFFu);  // 00506603 mov dword ptr [esp+0x38], 0xFFFFFFFF
    if (ua != ub) {  // 0050660B jz 0x00506616
        Push(c, c.eax);  // 0050660D push eax
        CallAt(c, 0x002F5E10, 0x00506613);  // 0050660E call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00506613 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x30u);  // 00506616 mov ecx, [esp+0x30]
    c.edi = Pop(c);  // 0050661A pop edi
    c.esi = Pop(c);  // 0050661B pop esi
    c.ebp = Pop(c);  // 0050661C pop ebp
    W32(c.fs_base, c.ecx);  // 0050661D mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00506624 pop ebx
    c.esp = c.esp + 0x2Cu;  // 00506625 add esp, 0x2C
    return Ret(c);  // 00506628 ret
}

// BroLvl_kasserine_pass_Event5PanzerTargets (00509920): calls Scr_EndOnString ("death"), ScrCall_ScrEnt_GetScriptNoteworthy ("e5_panzeriv_target_"), the script interface's GScr_GetEntArray, Scr_Wait, 0x4F95E0, the script interface's Scr_RandomFloat, Scr_Wait, ScrCall_ScrEnt_GetTarget (2 times), the script interface's GScr_GetEntArray, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread; sets to 1 the byte +0x38 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_kasserine_pass_Event5PanzerTargets(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00509920 push 0xFFFFFFFF
    Push(c, 0x3479B3u);  // 00509922 push 0x3479B3
    c.eax = R32(c.fs_base);  // 00509927 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0050992D push eax
    W32(c.fs_base, c.esp);  // 0050992E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x18u;  // 00509935 sub esp, 0x18
    Push(c, c.ebx);  // 00509938 push ebx
    Push(c, c.esi);  // 00509939 push esi
    Push(c, c.edi);  // 0050993A push edi
    c.edi = R32(c.esp + 0x34u);  // 0050993B mov edi, [esp+0x34]
    Push(c, 0x831F60u);  // 0050993F push 0x831F60
    Push(c, c.ecx);  // 00509944 push ecx
    c.eax = c.esp;  // 00509945 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 00509947 mov [esp+0x24], esp
    W32(c.eax, c.edi);  // 0050994B mov [eax], edi
    CallAt(c, 0x0011D930, 0x00509952);  // 0050994D call 0x0011D930
    c.esp = c.esp + 0x8u;  // 00509952 add esp, 0x08
    Push(c, 0x801434u);  // 00509955 push 0x801434
    c.ecx = c.esp + 0x10u;  // 0050995A lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00509963);  // 0050995E call 0x0011EB50
    c.eax = c.esp + 0x14u;  // 00509963 lea eax, [esp+0x14]
    Push(c, c.eax);  // 00509967 push eax
    c.ecx = c.esp + 0x38u;  // 00509968 lea ecx, [esp+0x38]
    W32(c.esp + 0x30u, 0x0u);  // 0050996C mov dword ptr [esp+0x30], 0x00
    CallAt(c, 0x0011A0D0, 0x00509979);  // 00509974 call 0x0011A0D0
    Push(c, c.eax);  // 00509979 push eax
    c.ecx = c.esp + 0x10u;  // 0050997A lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0050997E push ecx
    c.edx = c.esp + 0x18u;  // 0050997F lea edx, [esp+0x18]
    Push(c, c.edx);  // 00509983 push edx
    W8(c.esp + 0x38u, uint8_t(0x1u));  // 00509984 mov byte ptr [esp+0x38], 0x01
    CallAt(c, 0x0011E340, 0x0050998E);  // 00509989 call 0x0011E340
    c.esp = c.esp + 0xCu;  // 0050998E add esp, 0x0C
    c.ecx = c.esp + 0x14u;  // 00509991 lea ecx, [esp+0x14]
    W8(c.esp + 0x2Cu, uint8_t(0x4u));  // 00509995 mov byte ptr [esp+0x2C], 0x04
    CallAt(c, 0x0011D640, 0x0050999F);  // 0050999A call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 0050999F lea ecx, [esp+0x0C]
    W8(c.esp + 0x2Cu, uint8_t(0x3u));  // 005099A3 mov byte ptr [esp+0x2C], 0x03
    CallAt(c, 0x0011D640, 0x005099AD);  // 005099A8 call 0x0011D640
    Push(c, 0x0u);  // 005099AD push 0x00
    Push(c, 0x0u);  // 005099AF push 0x00
    Push(c, 0x0u);  // 005099B1 push 0x00
    c.eax = c.esp + 0x1Cu;  // 005099B3 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 005099B7 push 0xD786B4C
    Push(c, c.eax);  // 005099BC push eax
    CallAt(c, R32(0x9221C4u), 0x005099C3);  // 005099BD call [0x009221C4]
    c.esi = c.eax;  // 005099C3 mov esi, eax
    c.esp = c.esp + 0x14u;  // 005099C5 add esp, 0x14
    W32(c.esp + 0x34u, c.esi);  // 005099C8 mov [esp+0x34], esi
    c.esp = c.esp;  // 005099CC lea esp, [esp]
loc_005099D0:
    c.ecx = R32(0x921DBCu);  // 005099D0 mov ecx, [0x00921DBC]
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x9C8u)));  // 005099D6 mov al, byte ptr [ecx+0x9C8]
    if ((c.eax & 0xFF) == 0) goto loc_005099FD;  // 005099DE jz 0x005099FD
loc_005099E0:
    Push(c, 0x3F800000u);  // 005099E0 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x005099EA);  // 005099E5 call 0x0011E4F0
    c.edx = R32(0x921DBCu);  // 005099EA mov edx, [0x00921DBC]
    SetLow8(c.eax, uint32_t(R8(c.edx + 0x9C8u)));  // 005099F0 mov al, byte ptr [edx+0x9C8]
    c.esp = c.esp + 0x4u;  // 005099F6 add esp, 0x04
    if ((c.eax & 0xFF) != 0) goto loc_005099E0;  // 005099FB jnz 0x005099E0
loc_005099FD:
    LoadSS(c, 0, R32(0x83EB90u));  // 005099FD movss xmm0, dword ptr [0x0083EB90]
    Push(c, c.ecx);  // 00509A05 push ecx
    c.eax = c.esp;  // 00509A06 mov eax, esp
    W32(c.eax, 0x3u);  // 00509A08 mov dword ptr [eax], 0x03
    W32(c.esp + 0x24u, c.esp);  // 00509A0E mov [esp+0x24], esp
    Push(c, c.ecx);  // 00509A12 push ecx
    c.eax = c.esp;  // 00509A13 mov eax, esp
    W8(c.eax, uint8_t(0x1u));  // 00509A15 mov byte ptr [eax], 0x01
    W32(c.esp + 0x28u, c.esp);  // 00509A18 mov [esp+0x28], esp
    Push(c, c.ecx);  // 00509A1C push ecx
    c.eax = c.esp;  // 00509A1D mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 00509A1F movss [eax], xmm0
    W32(c.esp + 0x2Cu, c.esp);  // 00509A23 mov [esp+0x2C], esp
    Push(c, c.ecx);  // 00509A27 push ecx
    c.eax = c.esp;  // 00509A28 mov eax, esp
    W8(c.eax, uint8_t(0x1u));  // 00509A2A mov byte ptr [eax], 0x01
    W32(c.esp + 0x30u, c.esp);  // 00509A2D mov [esp+0x30], esp
    Push(c, c.ecx);  // 00509A31 push ecx
    c.eax = c.esp;  // 00509A32 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 00509A34 mov [esp+0x34], esp
    W8(c.eax, uint8_t(0x1u));  // 00509A38 mov byte ptr [eax], 0x01
    Push(c, c.ecx);  // 00509A3B push ecx
    c.eax = c.esp;  // 00509A3C mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 00509A3E mov [esp+0x38], esp
    Push(c, c.ecx);  // 00509A42 push ecx
    W32(c.eax, c.esi);  // 00509A43 mov [eax], esi
    c.eax = c.esp;  // 00509A45 mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 00509A47 mov [esp+0x3C], esp
    W32(c.eax, c.edi);  // 00509A4B mov [eax], edi
    CallAt(c, 0x004F95E0, 0x00509A52);  // 00509A4D call 0x004F95E0
    Push(c, 0x40800000u);  // 00509A52 push 0x40800000
    CallAt(c, R32(0x922230u), 0x00509A5D);  // 00509A57 call [0x00922230]
    { uint32_t ea = (uint32_t)(0x83EC9Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00509A5D fadd [0x0083EC9C]
    c.esp = c.esp + 0x1Cu;  // 00509A63 add esp, 0x1C
    FstpF(c, c.esp);  // 00509A66 fstp [esp]
    CallAt(c, 0x0011E4F0, 0x00509A6E);  // 00509A69 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00509A6E add esp, 0x04
    c.eax = c.esp + 0x18u;  // 00509A71 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00509A75 push eax
    c.ecx = c.esp + 0x38u;  // 00509A76 lea ecx, [esp+0x38]
    CallAt(c, 0x00119E50, 0x00509A7F);  // 00509A7A call 0x00119E50
    ua = R32(c.eax); ub = 0x0u;
    c.ecx = c.esp + 0x18u;  // 00509A82 lea ecx, [esp+0x18]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 00509A86 setnz bl
    CallAt(c, 0x0011D640, 0x00509A8E);  // 00509A89 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 00509A90 jz 0x00509AD0
        c.ecx = c.esp + 0x1Cu;  // 00509A92 lea ecx, [esp+0x1C]
        Push(c, c.ecx);  // 00509A96 push ecx
        c.ecx = c.esp + 0x38u;  // 00509A97 lea ecx, [esp+0x38]
        CallAt(c, 0x00119E50, 0x00509AA0);  // 00509A9B call 0x00119E50
        Push(c, 0x0u);  // 00509AA0 push 0x00
        Push(c, 0x0u);  // 00509AA2 push 0x00
        Push(c, 0x0u);  // 00509AA4 push 0x00
        Push(c, 0xD786B4Cu);  // 00509AA6 push 0xD786B4C
        Push(c, c.eax);  // 00509AAB push eax
        W8(c.esp + 0x40u, uint8_t(0x5u));  // 00509AAC mov byte ptr [esp+0x40], 0x05
        CallAt(c, R32(0x9221C4u), 0x00509AB7);  // 00509AB1 call [0x009221C4]
        c.esi = c.eax;  // 00509AB7 mov esi, eax
        c.esp = c.esp + 0x14u;  // 00509AB9 add esp, 0x14
        c.ecx = c.esp + 0x1Cu;  // 00509ABC lea ecx, [esp+0x1C]
        W32(c.esp + 0x34u, c.esi);  // 00509AC0 mov [esp+0x34], esi
        W8(c.esp + 0x2Cu, uint8_t(0x3u));  // 00509AC4 mov byte ptr [esp+0x2C], 0x03
        CallAt(c, 0x0011D640, 0x00509ACE);  // 00509AC9 call 0x0011D640
        goto loc_00509ADA;  // 00509ACE jmp 0x00509ADA
    }
    c.esi = R32(0x922E84u);  // 00509AD0 mov esi, [0x00922E84]
    W32(c.esp + 0x34u, c.esi);  // 00509AD6 mov [esp+0x34], esi
loc_00509ADA:
    Push(c, c.esi);  // 00509ADA push esi
    CallAt(c, R32(0x922214u), 0x00509AE1);  // 00509ADB call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00509AE1 add esp, 0x04
    if (c.eax != 0) goto loc_005099D0;  // 00509AE6 jnz 0x005099D0
    Push(c, 0xCu);  // 00509AEC push 0x0C
    CallAt(c, R32(0x922928u), 0x00509AF4);  // 00509AEE call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00509AF4 add esp, 0x04
    if (c.eax != 0) {  // 00509AF9 jz 0x00509B0D
        W32(c.eax, 0x7F5BA0u);  // 00509AFB mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x502F80u);  // 00509B01 mov dword ptr [eax+0x04], 0x502F80
        W32(c.eax + 0x8u, c.edi);  // 00509B08 mov [eax+0x08], edi
        goto loc_00509B0F;  // 00509B0B jmp 0x00509B0F
    }
    c.eax = 0u;  // 00509B0D xor eax, eax
loc_00509B0F:
    Push(c, 0x0u);  // 00509B0F push 0x00
    Push(c, c.eax);  // 00509B11 push eax
    Push(c, c.edi);  // 00509B12 push edi
    Push(c, 0x0u);  // 00509B13 push 0x00
    Push(c, 0x0u);  // 00509B15 push 0x00
    Push(c, 0x0u);  // 00509B17 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00509B1F);  // 00509B19 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00509B1F add esp, 0x18
    c.ecx = c.esp + 0x10u;  // 00509B22 lea ecx, [esp+0x10]
    W32(c.esp + 0x2Cu, 0xFFFFFFFFu);  // 00509B26 mov dword ptr [esp+0x2C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00509B33);  // 00509B2E call 0x0011D640
    c.ecx = R32(c.esp + 0x24u);  // 00509B33 mov ecx, [esp+0x24]
    c.edi = Pop(c);  // 00509B37 pop edi
    c.esi = Pop(c);  // 00509B38 pop esi
    W32(c.fs_base, c.ecx);  // 00509B39 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00509B40 pop ebx
    c.esp = c.esp + 0x24u;  // 00509B41 add esp, 0x24
    return Ret(c);  // 00509B44 ret
}

// BroLvl_kasspass_DynArray_Resize_GetHealth_artillery_generic (0050CD99): calls DynArray_Resize (2 times), the script interface's ScrEnt_GetHealth, DynArray_Resize, 0x4F95E0, the script interface's GScr_PlaySound ("artillery_generic"), the script interface's ScrEnt_GetOrigin, the script interface's GScr_RadiusDamage; sets to 1 the byte +0x24 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_kasspass_DynArray_Resize_GetHealth_artillery_generic(X86Context& c) {
    c.esp = c.esp;  // 0050CD99 lea esp, [esp]
loc_0050CDA0:
    c.ebp = c.eax + 0x888u;  // 0050CDA0 lea ebp, [eax+0x888]
    if (c.esi >= R32(c.ebp + 0x8u)) {  // 0050CDA9 jb 0x0050CDB7
        c.eax = c.ebx + 0x3u;  // 0050CDAB lea eax, [ebx+0x03]
        Push(c, c.eax);  // 0050CDAE push eax
        Push(c, c.ebx);  // 0050CDAF push ebx
        c.ecx = c.ebp;  // 0050CDB0 mov ecx, ebp
        CallAt(c, 0x00015A90, 0x0050CDB7);  // 0050CDB2 call 0x00015A90
    }
    c.eax = R32(c.ebp);  // 0050CDB7 mov eax, [ebp]
    c.edi = c.esi * 4;  // 0050CDBA lea edi, [esi*4]
    c.ecx = R32(c.eax + c.edi * 1);  // 0050CDC1 mov ecx, [eax+edi*1]
    c.eax = c.eax + c.edi;  // 0050CDC4 add eax, edi
    Push(c, c.ecx);  // 0050CDC6 push ecx
    CallAt(c, R32(0x922214u), 0x0050CDCD);  // 0050CDC7 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0050CDCD add esp, 0x04
    if (c.eax != 0) {  // 0050CDD2 jz 0x0050CE14
        c.ebp = R32(0x921DBCu);  // 0050CDD4 mov ebp, [0x00921DBC]
        c.eax = R32(c.ebp + 0x890u);  // 0050CDDA mov eax, [ebp+0x890]
        c.ebp = c.ebp + 0x888u;  // 0050CDE0 add ebp, 0x888
        if (c.esi >= c.eax) {  // 0050CDE8 jb 0x0050CDF6
            c.edx = c.ebx + 0x3u;  // 0050CDEA lea edx, [ebx+0x03]
            Push(c, c.edx);  // 0050CDED push edx
            Push(c, c.ebx);  // 0050CDEE push ebx
            c.ecx = c.ebp;  // 0050CDEF mov ecx, ebp
            CallAt(c, 0x00015A90, 0x0050CDF6);  // 0050CDF1 call 0x00015A90
        }
        c.eax = R32(c.ebp);  // 0050CDF6 mov eax, [ebp]
        c.eax = c.eax + c.edi;  // 0050CDF9 add eax, edi
        c.eax = R32(c.eax);  // 0050CDFB mov eax, [eax]
        Push(c, c.eax);  // 0050CDFD push eax
        CallAt(c, R32(0x922B90u), 0x0050CE04);  // 0050CDFE call [0x00922B90]
        c.ecx = 0u;  // 0050CE04 xor ecx, ecx
        c.esp = c.esp + 0x4u;  // 0050CE06 add esp, 0x04
        SetLow8(c.ecx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 0050CE0B setnle cl
        c.eax = c.ecx;  // 0050CE0E mov eax, ecx
        if (c.eax != 0) goto loc_0050CE32;  // 0050CE12 jnz 0x0050CE32
    }
    c.eax = R32(0x921DBCu);  // 0050CE14 mov eax, [0x00921DBC]
    c.edi = R32(c.eax + 0x890u);  // 0050CE19 mov edi, [eax+0x890]
    c.esi = c.esi + 1u;  // 0050CE1F inc esi
    c.ecx = 0u;  // 0050CE20 xor ecx, ecx
    c.ebx = c.ebx + 1u;  // 0050CE22 inc ebx
    SetLow8(c.ecx, (int32_t(c.esi) < int32_t(c.edi)) ? 1u : 0u);  // 0050CE25 setl cl
    if (c.ecx != 0) goto loc_0050CDA0;  // 0050CE2A jnz 0x0050CDA0
    goto loc_0050CE62;  // 0050CE30 jmp 0x0050CE62
loc_0050CE32:
    c.edi = R32(0x921DBCu);  // 0050CE32 mov edi, [0x00921DBC]
    c.eax = R32(c.edi + 0x890u);  // 0050CE38 mov eax, [edi+0x890]
    c.edi = c.edi + 0x888u;  // 0050CE3E add edi, 0x888
    if (c.esi >= c.eax) {  // 0050CE46 jb 0x0050CE57
        c.eax = c.esi + 0x4u;  // 0050CE48 lea eax, [esi+0x04]
        Push(c, c.eax);  // 0050CE4B push eax
        c.ecx = c.esi + 0x1u;  // 0050CE4C lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 0050CE4F push ecx
        c.ecx = c.edi;  // 0050CE50 mov ecx, edi
        CallAt(c, 0x00015A90, 0x0050CE57);  // 0050CE52 call 0x00015A90
    }
    c.edx = R32(c.edi);  // 0050CE57 mov edx, [edi]
    c.eax = c.edx + c.esi * 4;  // 0050CE59 lea eax, [edx+esi*4]
    c.eax = R32(c.eax);  // 0050CE5C mov eax, [eax]
    W32(c.esp + 0x10u, c.eax);  // 0050CE5E mov [esp+0x10], eax
loc_0050CE62:
    c.esi = R32(c.esp + 0x10u);  // 0050CE62 mov esi, [esp+0x10]
    Push(c, c.esi);  // 0050CE66 push esi
    CallAt(c, R32(0x922214u), 0x0050CE6D);  // 0050CE67 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0050CE6D add esp, 0x04
    if (c.eax != 0) {  // 0050CE72 jz 0x0050CED7
        c.ecx = R32(0x921DBCu);  // 0050CE74 mov ecx, [0x00921DBC]
        c.eax = R32(c.ecx + 0x8A8u);  // 0050CE7A mov eax, [ecx+0x8A8]
        Push(c, c.ecx);  // 0050CE80 push ecx
        c.ecx = c.esp;  // 0050CE81 mov ecx, esp
        Push(c, c.ecx);  // 0050CE83 push ecx
        W32(c.ecx, 0x1u);  // 0050CE84 mov dword ptr [ecx], 0x01
        c.ecx = c.esp;  // 0050CE8A mov ecx, esp
        W8(c.ecx, uint8_t(0x0u));  // 0050CE8C mov byte ptr [ecx], 0x00
        LoadSS(c, 0, R32(0x922EACu));  // 0050CE8F movss xmm0, dword ptr [0x00922EAC]
        W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0050CE97 movss [esp+0x18], xmm0
        c.edx = R32(c.esp + 0x18u);  // 0050CE9D mov edx, [esp+0x18]
        Push(c, c.edx);  // 0050CEA1 push edx
        Push(c, c.ecx);  // 0050CEA2 push ecx
        c.ecx = c.esp;  // 0050CEA3 mov ecx, esp
        W8(c.ecx, uint8_t(0x0u));  // 0050CEA5 mov byte ptr [ecx], 0x00
        W8(c.esp + 0x24u, uint8_t(0x1u));  // 0050CEA8 mov byte ptr [esp+0x24], 0x01
        c.ecx = R32(c.esp + 0x24u);  // 0050CEAD mov ecx, [esp+0x24]
        Push(c, c.ecx);  // 0050CEB1 push ecx
        Push(c, c.ecx);  // 0050CEB2 push ecx
        c.ecx = c.esp;  // 0050CEB3 mov ecx, esp
        W32(c.ecx, c.eax);  // 0050CEB5 mov [ecx], eax
        Push(c, c.ecx);  // 0050CEB7 push ecx
        c.eax = c.esp;  // 0050CEB8 mov eax, esp
        W32(c.eax, c.esi);  // 0050CEBA mov [eax], esi
        CallAt(c, 0x004F95E0, 0x0050CEC1);  // 0050CEBC call 0x004F95E0
        c.esp = c.esp + 0x1Cu;  // 0050CEC1 add esp, 0x1C
        c.ecx = R32(c.esp + 0x3Cu);  // 0050CEC4 mov ecx, [esp+0x3C]
        W32(c.fs_base, c.ecx);  // 0050CEC8 mov fs:[0x00000000], ecx
        c.edi = Pop(c);  // 0050CECF pop edi
        c.esi = Pop(c);  // 0050CED0 pop esi
        c.ebp = Pop(c);  // 0050CED1 pop ebp
        c.ebx = Pop(c);  // 0050CED2 pop ebx
        c.esp = c.esp + 0x38u;  // 0050CED3 add esp, 0x38
        return Ret(c);  // 0050CED6 ret
    }
    Push(c, 0x7F50F0u);  // 0050CED7 push 0x7F50F0
    c.ecx = c.esp + 0x14u;  // 0050CEDC lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0050CEE5);  // 0050CEE0 call 0x0011EB50
    c.edx = R32(0x921DBCu);  // 0050CEE5 mov edx, [0x00921DBC]
    c.eax = R32(c.edx + 0x8A8u);  // 0050CEEB mov eax, [edx+0x8A8]
    Push(c, 0x0u);  // 0050CEF1 push 0x00
    Push(c, 0x0u);  // 0050CEF3 push 0x00
    Push(c, 0x0u);  // 0050CEF5 push 0x00
    c.ecx = c.esp + 0x1Cu;  // 0050CEF7 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0050CEFB push ecx
    Push(c, c.eax);  // 0050CEFC push eax
    W32(c.esp + 0x58u, 0x1u);  // 0050CEFD mov dword ptr [esp+0x58], 0x01
    CallAt(c, R32(0x9221DCu), 0x0050CF0B);  // 0050CF05 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0050CF0B add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0050CF0E lea ecx, [esp+0x10]
    W32(c.esp + 0x44u, 0xFFFFFFFFu);  // 0050CF12 mov dword ptr [esp+0x44], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0050CF1F);  // 0050CF1A call 0x0011D640
    c.edx = R32(0x921DBCu);  // 0050CF1F mov edx, [0x00921DBC]
    c.eax = R32(c.edx + 0x8A8u);  // 0050CF25 mov eax, [edx+0x8A8]
    Push(c, c.eax);  // 0050CF2B push eax
    c.ecx = c.esp + 0x34u;  // 0050CF2C lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 0050CF30 push ecx
    CallAt(c, R32(0x922B20u), 0x0050CF37);  // 0050CF31 call [0x00922B20]
    c.edx = R32(c.eax);  // 0050CF37 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 0050CF39 mov ecx, [eax+0x04]
    W32(c.esp + 0x20u, c.edx);  // 0050CF3C mov [esp+0x20], edx
    c.edx = R32(c.eax + 0x8u);  // 0050CF40 mov edx, [eax+0x08]
    LoadSS(c, 0, R32(c.esp + 0x20u));  // 0050CF43 movss xmm0, dword ptr [esp+0x20]
    Push(c, 0x43FA8000u);  // 0050CF49 push 0x43FA8000
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0050CF4E movss [esp+0x30], xmm0
    W32(c.esp + 0x28u, c.ecx);  // 0050CF54 mov [esp+0x28], ecx
    LoadSS(c, 0, R32(c.esp + 0x28u));  // 0050CF58 movss xmm0, dword ptr [esp+0x28]
    Push(c, 0x43FA8000u);  // 0050CF5E push 0x43FA8000
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0050CF63 movss [esp+0x38], xmm0
    W32(c.esp + 0x30u, c.edx);  // 0050CF69 mov [esp+0x30], edx
    LoadSS(c, 0, R32(c.esp + 0x30u));  // 0050CF6D movss xmm0, dword ptr [esp+0x30]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EB98u));  // 0050CF73 addss xmm0, [0x0083EB98]
    c.eax = c.esp + 0x34u;  // 0050CF7B lea eax, [esp+0x34]
    Push(c, 0x43FA0000u);  // 0050CF7F push 0x43FA0000
    Push(c, c.eax);  // 0050CF84 push eax
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0050CF85 movss [esp+0x44], xmm0
    CallAt(c, R32(0x922428u), 0x0050CF91);  // 0050CF8B call [0x00922428]
    c.ecx = R32(c.esp + 0x54u);  // 0050CF91 mov ecx, [esp+0x54]
    c.esp = c.esp + 0x18u;  // 0050CF95 add esp, 0x18
    c.edi = Pop(c);  // 0050CF98 pop edi
    c.esi = Pop(c);  // 0050CF99 pop esi
    c.ebp = Pop(c);  // 0050CF9A pop ebp
    W32(c.fs_base, c.ecx);  // 0050CF9B mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0050CFA2 pop ebx
    c.esp = c.esp + 0x38u;  // 0050CFA3 add esp, 0x38
    return Ret(c);  // 0050CFA6 ret
}

// BroLvl_kasserine_pass_DestroyTanksPanzerschreckDone (0050D290): calls Scr_WaitTill, Scr_Wait (2 times), BroLvl_kasserine_pass_PlayDialogWithNotify_WaitTill_4F4900 ("KPA_ADDL21_DEN_Wegottatak"), the script interface's ScrEnt_SetHealth, Scr_WaitTill, Scr_Wait, Scr_HashName ("destroy tanks with panzerschreck objective complete"), the script interface's Scr_QueueNotify, BroLvl_kasserine_pass_PlayDialogWithNotify_WaitTill_4F4900 ("KPA_E05L03_HAS_YouGuysSur"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, BroScr_GetFriendlyChainNode ("molloy2817"), the script interface's GScr_SetGoalNode, the script interface's GScr_SetGoalEntity (2 times) (notify hashes 0x3F800000, 0x40000000, 0x40133333)
void BroLvl_kasserine_pass_DestroyTanksPanzerschreckDone(X86Context& c) {
    c.esp = c.esp - 0x8u;  // 0050D290 sub esp, 0x08
    Push(c, c.esi);  // 0050D293 push esi
    c.eax = 0x485DE552u;  // 0050D294 mov eax, 0x485DE552
    Push(c, c.eax);  // 0050D299 push eax
    Push(c, c.ecx);  // 0050D29A push ecx
    c.ecx = R32(0x921DBCu);  // 0050D29B mov ecx, [0x00921DBC]
    W32(c.esp + 0xCu, c.esp);  // 0050D2A1 mov [esp+0x0C], esp
    c.edx = R32(c.ecx + 0x8BCu);  // 0050D2A5 mov edx, [ecx+0x8BC]
    c.eax = c.esp;  // 0050D2AB mov eax, esp
    W32(c.eax, c.edx);  // 0050D2AD mov [eax], edx
    CallAt(c, 0x0011E570, 0x0050D2B4);  // 0050D2AF call 0x0011E570
    c.eax = R32(0x921DBCu);  // 0050D2B4 mov eax, [0x00921DBC]
    c.eax = R32(c.eax + 0x930u);  // 0050D2B9 mov eax, [eax+0x930]
    c.ecx = 0u;  // 0050D2BF xor ecx, ecx
    c.esp = c.esp + 0x8u;  // 0050D2C1 add esp, 0x08
    SetLow8(c.ecx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 0050D2C6 setnle cl
    c.eax = c.ecx;  // 0050D2C9 mov eax, ecx
    if (c.eax == 0) goto loc_0050D2F6;  // 0050D2CD jz 0x0050D2F6
loc_0050D2D0:
    Push(c, 0x3F800000u);  // 0050D2D0 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x0050D2DA);  // 0050D2D5 call 0x0011E4F0
    c.edx = R32(0x921DBCu);  // 0050D2DA mov edx, [0x00921DBC]
    c.eax = R32(c.edx + 0x930u);  // 0050D2E0 mov eax, [edx+0x930]
    c.ecx = 0u;  // 0050D2E6 xor ecx, ecx
    c.esp = c.esp + 0x4u;  // 0050D2E8 add esp, 0x04
    SetLow8(c.ecx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 0050D2ED setnle cl
    c.eax = c.ecx;  // 0050D2F0 mov eax, ecx
    if (c.eax != 0) goto loc_0050D2D0;  // 0050D2F4 jnz 0x0050D2D0
loc_0050D2F6:
    Push(c, 0x40000000u);  // 0050D2F6 push 0x40000000
    CallAt(c, 0x0011E4F0, 0x0050D300);  // 0050D2FB call 0x0011E4F0
    W32(c.esp + 0xCu, c.esp);  // 0050D300 mov [esp+0x0C], esp
    c.eax = c.esp;  // 0050D304 mov eax, esp
    Push(c, c.ecx);  // 0050D306 push ecx
    c.ecx = c.esp;  // 0050D307 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 0050D309 mov [esp+0x10], esp
    Push(c, 0x801654u);  // 0050D30D push 0x801654
    W8(c.eax, uint8_t(0x0u));  // 0050D312 mov byte ptr [eax], 0x00
    CallAt(c, 0x0011EB50, 0x0050D31A);  // 0050D315 call 0x0011EB50
    c.edx = R32(0x921DBCu);  // 0050D31A mov edx, [0x00921DBC]
    Push(c, c.ecx);  // 0050D320 push ecx
    c.ecx = R32(c.edx + 0x974u);  // 0050D321 mov ecx, [edx+0x974]
    c.eax = c.esp;  // 0050D327 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0050D329 mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 0050D32D mov [eax], ecx
    CallAt(c, 0x004F4900, 0x0050D334);  // 0050D32F call 0x004F4900
    c.edx = R32(0x921DBCu);  // 0050D334 mov edx, [0x00921DBC]
    c.eax = R32(c.edx + 0x8BCu);  // 0050D33A mov eax, [edx+0x8BC]
    Push(c, 0x96u);  // 0050D340 push 0x96
    Push(c, c.eax);  // 0050D345 push eax
    CallAt(c, R32(0x922B94u), 0x0050D34C);  // 0050D346 call [0x00922B94]
    c.esp = c.esp + 0x14u;  // 0050D34C add esp, 0x14
    c.eax = 0x6730AE8u;  // 0050D34F mov eax, 0x6730AE8
    Push(c, c.eax);  // 0050D354 push eax
    Push(c, c.ecx);  // 0050D355 push ecx
    c.ecx = R32(0x921DBCu);  // 0050D356 mov ecx, [0x00921DBC]
    c.edx = R32(c.ecx + 0x8BCu);  // 0050D35C mov edx, [ecx+0x8BC]
    c.eax = c.esp;  // 0050D362 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 0050D364 mov [esp+0x10], esp
    W32(c.eax, c.edx);  // 0050D368 mov [eax], edx
    CallAt(c, 0x0011E570, 0x0050D36F);  // 0050D36A call 0x0011E570
    Push(c, 0x40133333u);  // 0050D36F push 0x40133333
    CallAt(c, 0x0011E4F0, 0x0050D379);  // 0050D374 call 0x0011E4F0
    c.eax = R32(0x921DBCu);  // 0050D379 mov eax, [0x00921DBC]
    c.esp = c.esp + 0xCu;  // 0050D37E add esp, 0x0C
    if (c.eax != 0) {  // 0050D383 jz 0x0050D38A
        c.esi = c.eax + 0x4u;  // 0050D385 lea esi, [eax+0x04]
        goto loc_0050D38C;  // 0050D388 jmp 0x0050D38C
    }
    c.esi = 0u;  // 0050D38A xor esi, esi
loc_0050D38C:
    c.eax = c.esp + 0x8u;  // 0050D38C lea eax, [esp+0x08]
    Push(c, 0x7FF99Cu);  // 0050D390 push 0x7FF99C
    Push(c, c.eax);  // 0050D395 push eax
    CallAt(c, 0x0011D890, 0x0050D39B);  // 0050D396 call 0x0011D890
    c.eax = R32(c.eax);  // 0050D39B mov eax, [eax]
    c.ecx = R32(c.esi);  // 0050D39D mov ecx, [esi]
    Push(c, c.eax);  // 0050D39F push eax
    Push(c, c.ecx);  // 0050D3A0 push ecx
    CallAt(c, R32(0x9221A4u), 0x0050D3A7);  // 0050D3A1 call [0x009221A4]
    c.esp = c.esp + 0xCu;  // 0050D3A7 add esp, 0x0C
    W32(c.esp + 0xCu, c.esp);  // 0050D3AA mov [esp+0x0C], esp
    c.eax = c.esp;  // 0050D3AE mov eax, esp
    Push(c, c.ecx);  // 0050D3B0 push ecx
    c.ecx = c.esp;  // 0050D3B1 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 0050D3B3 mov [esp+0x10], esp
    Push(c, 0x801638u);  // 0050D3B7 push 0x801638
    W8(c.eax, uint8_t(0x0u));  // 0050D3BC mov byte ptr [eax], 0x00
    CallAt(c, 0x0011EB50, 0x0050D3C4);  // 0050D3BF call 0x0011EB50
    Push(c, c.ecx);  // 0050D3C4 push ecx
    c.ecx = R32(0x921DBCu);  // 0050D3C5 mov ecx, [0x00921DBC]
    c.edx = R32(c.ecx + 0x848u);  // 0050D3CB mov edx, [ecx+0x848]
    c.eax = c.esp;  // 0050D3D1 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0050D3D3 mov [esp+0x14], esp
    W32(c.eax, c.edx);  // 0050D3D7 mov [eax], edx
    CallAt(c, 0x004F4900, 0x0050D3DE);  // 0050D3D9 call 0x004F4900
    c.eax = R32(0x921DBCu);  // 0050D3DE mov eax, [0x00921DBC]
    c.esp = c.esp + 0xCu;  // 0050D3E3 add esp, 0x0C
    if (c.eax != 0) {  // 0050D3E8 jz 0x0050D3EF
        c.eax = c.eax + 0x4u;  // 0050D3EA add eax, 0x04
        goto loc_0050D3F1;  // 0050D3ED jmp 0x0050D3F1
    }
    c.eax = 0u;  // 0050D3EF xor eax, eax
loc_0050D3F1:
    c.esi = R32(c.eax);  // 0050D3F1 mov esi, [eax]
    Push(c, 0xCu);  // 0050D3F3 push 0x0C
    CallAt(c, R32(0x922928u), 0x0050D3FB);  // 0050D3F5 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0050D3FB add esp, 0x04
    if (c.eax != 0) {  // 0050D400 jz 0x0050D414
        W32(c.eax, 0x7F5BA0u);  // 0050D402 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x509BC0u);  // 0050D408 mov dword ptr [eax+0x04], 0x509BC0
        W32(c.eax + 0x8u, c.esi);  // 0050D40F mov [eax+0x08], esi
        goto loc_0050D416;  // 0050D412 jmp 0x0050D416
    }
    c.eax = 0u;  // 0050D414 xor eax, eax
loc_0050D416:
    Push(c, 0x0u);  // 0050D416 push 0x00
    Push(c, c.eax);  // 0050D418 push eax
    Push(c, c.esi);  // 0050D419 push esi
    Push(c, 0x0u);  // 0050D41A push 0x00
    Push(c, 0x0u);  // 0050D41C push 0x00
    Push(c, 0x0u);  // 0050D41E push 0x00
    CallAt(c, R32(0x92216Cu), 0x0050D426);  // 0050D420 call [0x0092216C]
    c.esp = c.esp + 0x14u;  // 0050D426 add esp, 0x14
    c.ecx = c.esp;  // 0050D429 mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 0050D42B mov [esp+0x0C], esp
    Push(c, 0x80162Cu);  // 0050D42F push 0x80162C
    CallAt(c, 0x0011EB50, 0x0050D439);  // 0050D434 call 0x0011EB50
    c.eax = c.esp + 0x8u;  // 0050D439 lea eax, [esp+0x08]
    Push(c, c.eax);  // 0050D43D push eax
    CallAt(c, 0x001AA3B0, 0x0050D443);  // 0050D43E call 0x001AA3B0
    c.edx = R32(0x921DD0u);  // 0050D443 mov edx, [0x00921DD0]
    c.ecx = c.esp + 0xCu;  // 0050D449 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0050D44D push ecx
    Push(c, c.edx);  // 0050D44E push edx
    CallAt(c, R32(0x922618u), 0x0050D455);  // 0050D44F call [0x00922618]
    c.eax = R32(0x921DD0u);  // 0050D455 mov eax, [0x00921DD0]
    c.ecx = R32(0x921DBCu);  // 0050D45A mov ecx, [0x00921DBC]
    c.edx = R32(c.ecx + 0x848u);  // 0050D460 mov edx, [ecx+0x848]
    Push(c, c.eax);  // 0050D466 push eax
    Push(c, c.edx);  // 0050D467 push edx
    CallAt(c, R32(0x92268Cu), 0x0050D46E);  // 0050D468 call [0x0092268C]
    c.eax = R32(0x921DD0u);  // 0050D46E mov eax, [0x00921DD0]
    c.ecx = R32(0x921DBCu);  // 0050D473 mov ecx, [0x00921DBC]
    c.edx = R32(c.ecx + 0x974u);  // 0050D479 mov edx, [ecx+0x974]
    Push(c, c.eax);  // 0050D47F push eax
    Push(c, c.edx);  // 0050D480 push edx
    CallAt(c, R32(0x92268Cu), 0x0050D487);  // 0050D481 call [0x0092268C]
    c.esp = c.esp + 0x20u;  // 0050D487 add esp, 0x20
    c.esi = Pop(c);  // 0050D48A pop esi
    c.esp = c.esp + 0x8u;  // 0050D48B add esp, 0x08
    return Ret(c);  // 0050D48E ret
}

// BroLvl_kasserine_pass_JeepPassengerUntilEnd (0050F4A0): calls Scr_EndOnString ("end jeep"), the script interface's GScr_GetTagOrigin ("tag_origin"), ScrIface_Jump9E8 ("tag_passenger", "tag_passenger"), KasserinePass_Call52F900, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, the script interface's GScr_GetTagAngles, the script interface's GScr_GetTagOrigin, the script interface's GScr_AnimScriptedNoNotify, HashMap_Dtor_PROLOGUE_2, Scr_WaitTill, the script interface's GScr_Delete; sets to 1 the byte +0xAC of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_kasserine_pass_JeepPassengerUntilEnd(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0050F4A0 push 0xFFFFFFFF
    Push(c, 0x347E7Au);  // 0050F4A2 push 0x347E7A
    c.eax = R32(c.fs_base);  // 0050F4A7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0050F4AD push eax
    W32(c.fs_base, c.esp);  // 0050F4AE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x94u;  // 0050F4B5 sub esp, 0x94
    Push(c, c.ebx);  // 0050F4BB push ebx
    Push(c, c.ebp);  // 0050F4BC push ebp
    c.ebp = R32(c.esp + 0xACu);  // 0050F4BD mov ebp, [esp+0xAC]
    Push(c, c.esi);  // 0050F4C4 push esi
    Push(c, c.edi);  // 0050F4C5 push edi
    Push(c, 0x801790u);  // 0050F4C6 push 0x801790
    Push(c, c.ecx);  // 0050F4CB push ecx
    c.eax = c.esp;  // 0050F4CC mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0050F4CE mov [esp+0x18], esp
    W32(c.eax, c.ebp);  // 0050F4D2 mov [eax], ebp
    CallAt(c, 0x0011D930, 0x0050F4D9);  // 0050F4D4 call 0x0011D930
    c.edi = R32(c.esp + 0xC0u);  // 0050F4D9 mov edi, [esp+0xC0]
    SetLow8(c.ebx, 0x2u);  // 0050F4E0 mov bl, 0x02
loc_0050F4E2:
    c.esp = c.esp + 0x8u;  // 0050F4E2 add esp, 0x08
    Push(c, 0x832B04u);  // 0050F4E5 push 0x832B04
    c.ecx = c.esp + 0x20u;  // 0050F4EA lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0050F4F3);  // 0050F4EE call 0x0011EB50
    LoadSS(c, 0, R32(0x922EB8u));  // 0050F4F3 movss xmm0, dword ptr [0x00922EB8]
    c.eax = c.esp + 0x1Cu;  // 0050F4FB lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0050F4FF push eax
    c.ecx = c.esp + 0x34u;  // 0050F500 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 0050F504 push ecx
    Push(c, c.edi);  // 0050F505 push edi
    W32(c.esp + 0xB8u, 0x0u);  // 0050F506 mov dword ptr [esp+0xB8], 0x00
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0050F511 movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0050F517 movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0050F51D movss [esp+0x44], xmm0
    CallAt(c, R32(0x92261Cu), 0x0050F529);  // 0050F523 call [0x0092261C]
    c.ecx = R32(c.esp + 0x44u);  // 0050F529 mov ecx, [esp+0x44]
    c.edx = R32(c.esp + 0x3Cu);  // 0050F52D mov edx, [esp+0x3C]
    c.eax = R32(c.esp + 0x40u);  // 0050F531 mov eax, [esp+0x40]
    W32(c.esp + 0x5Cu, c.ecx);  // 0050F535 mov [esp+0x5C], ecx
    c.esp = c.esp + 0xCu;  // 0050F539 add esp, 0x0C
    c.ecx = c.esp + 0x1Cu;  // 0050F53C lea ecx, [esp+0x1C]
    W32(c.esp + 0x48u, c.edx);  // 0050F540 mov [esp+0x48], edx
    W32(c.esp + 0x4Cu, c.eax);  // 0050F544 mov [esp+0x4C], eax
    W32(c.esp + 0xACu, 0xFFFFFFFFu);  // 0050F548 mov dword ptr [esp+0xAC], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0050F558);  // 0050F553 call 0x0011D640
    LoadSS(c, 1, R32(c.esp + 0x48u));  // 0050F558 movss xmm1, dword ptr [esp+0x48]
    LoadSS(c, 0, R32(0x922EB8u));  // 0050F55E movss xmm0, dword ptr [0x00922EB8]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 0050F569 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0050F591;  // 0050F56D jp 0x0050F591
    LoadSS(c, 1, R32(c.esp + 0x4Cu));  // 0050F56F movss xmm1, dword ptr [esp+0x4C]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 0050F578 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0050F591;  // 0050F57C jp 0x0050F591
    LoadSS(c, 1, R32(c.esp + 0x50u));  // 0050F57E movss xmm1, dword ptr [esp+0x50]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 0050F587 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0050F739;  // 0050F58B jnp 0x0050F739
loc_0050F591:
    Push(c, 0x7F5C18u);  // 0050F591 push 0x7F5C18
    c.ecx = c.esp + 0x1Cu;  // 0050F596 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0050F59F);  // 0050F59A call 0x0011EB50
    Push(c, 0x7F5C18u);  // 0050F59F push 0x7F5C18
    c.ecx = c.esp + 0x24u;  // 0050F5A4 lea ecx, [esp+0x24]
    W32(c.esp + 0xB0u, 0x1u);  // 0050F5A8 mov dword ptr [esp+0xB0], 0x01
    CallAt(c, 0x0011EB50, 0x0050F5B8);  // 0050F5B3 call 0x0011EB50
    c.edx = R32(0x921DBCu);  // 0050F5B8 mov edx, [0x00921DBC]
    c.eax = R32(c.edx + 0x4u);  // 0050F5BE mov eax, [edx+0x04]
    Push(c, c.eax);  // 0050F5C1 push eax
    W8(c.esp + 0xB0u, uint8_t((c.ebx & 0xFF)));  // 0050F5C2 mov byte ptr [esp+0xB0], bl
    CallAt(c, 0x0011DB20, 0x0050F5CE);  // 0050F5C9 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0050F5CE add esp, 0x04
    if (c.eax == 0) {  // 0050F5D3 jnz 0x0050F5DA
        c.eax = 0x922E94u;  // 0050F5D5 mov eax, 0x922E94
    }
    c.ecx = c.esp + 0x7Cu;  // 0050F5DA lea ecx, [esp+0x7C]
    Push(c, c.ecx);  // 0050F5DE push ecx
    c.ecx = c.eax + 0x14u;  // 0050F5DF lea ecx, [eax+0x14]
    CallAt(c, 0x0011BDC0, 0x0050F5E7);  // 0050F5E2 call 0x0011BDC0
    c.esi = c.eax;  // 0050F5E7 mov esi, eax
    c.edx = c.esp + 0x10u;  // 0050F5E9 lea edx, [esp+0x10]
    Push(c, c.edx);  // 0050F5ED push edx
    c.eax = c.esp + 0x18u;  // 0050F5EE lea eax, [esp+0x18]
    Push(c, c.eax);  // 0050F5F2 push eax
    c.ecx = c.esi;  // 0050F5F3 mov ecx, esi
    W8(c.esp + 0xB4u, uint8_t(0x3u));  // 0050F5F5 mov byte ptr [esp+0xB4], 0x03
    W32(c.esp + 0x18u, 0x94CFE0D8u);  // 0050F5FD mov dword ptr [esp+0x18], 0x94CFE0D8
    CallAt(c, 0x0045E6D0, 0x0050F60A);  // 0050F605 call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 0050F60A mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0x14u);  // 0050F60D mov eax, [esp+0x14]
    if (c.eax == c.ecx) {  // 0050F613 jnz 0x0050F63C
        c.ecx = c.esp + 0x54u;  // 0050F615 lea ecx, [esp+0x54]
        Push(c, c.ecx);  // 0050F619 push ecx
        c.edx = c.esp + 0x78u;  // 0050F61A lea edx, [esp+0x78]
        Push(c, c.edx);  // 0050F61E push edx
        c.ecx = c.esi;  // 0050F61F mov ecx, esi
        W32(c.esp + 0x5Cu, 0x94CFE0D8u);  // 0050F621 mov dword ptr [esp+0x5C], 0x94CFE0D8
        W32(c.esp + 0x60u, 0x0u);  // 0050F629 mov dword ptr [esp+0x60], 0x00
        CallAt(c, 0x004608A0, 0x0050F636);  // 0050F631 call 0x004608A0
        c.eax = R32(c.eax);  // 0050F636 mov eax, [eax]
        W32(c.esp + 0x14u, c.eax);  // 0050F638 mov [esp+0x14], eax
    }
    c.esi = R32(c.eax + 0xCu);  // 0050F63C mov esi, [eax+0x0C]
    LoadSS(c, 0, R32(0x922EB8u));  // 0050F63F movss xmm0, dword ptr [0x00922EB8]
    c.eax = c.esp + 0x18u;  // 0050F647 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0050F64B push eax
    c.ecx = c.esp + 0x40u;  // 0050F64C lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 0050F650 push ecx
    Push(c, c.edi);  // 0050F651 push edi
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0050F652 movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 0050F658 movss [esp+0x4C], xmm0
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 0050F65E movss [esp+0x50], xmm0
    CallAt(c, R32(0x922620u), 0x0050F66A);  // 0050F664 call [0x00922620]
    c.edx = R32(c.esp + 0x48u);  // 0050F66A mov edx, [esp+0x48]
    c.eax = R32(c.esp + 0x4Cu);  // 0050F66E mov eax, [esp+0x4C]
    LoadSS(c, 0, R32(0x922EB8u));  // 0050F672 movss xmm0, dword ptr [0x00922EB8]
    c.ecx = R32(c.esp + 0x50u);  // 0050F67A mov ecx, [esp+0x50]
    W32(c.esp + 0x74u, c.edx);  // 0050F67E mov [esp+0x74], edx
    c.edx = c.esp + 0x2Cu;  // 0050F682 lea edx, [esp+0x2C]
    W32(c.esp + 0x78u, c.eax);  // 0050F686 mov [esp+0x78], eax
    Push(c, c.edx);  // 0050F68A push edx
    c.eax = c.esp + 0x34u;  // 0050F68B lea eax, [esp+0x34]
    Push(c, c.eax);  // 0050F68F push eax
    Push(c, c.edi);  // 0050F690 push edi
    W32(c.esp + 0x88u, c.ecx);  // 0050F691 mov [esp+0x88], ecx
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0050F698 movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0050F69E movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0050F6A4 movss [esp+0x44], xmm0
    CallAt(c, R32(0x92261Cu), 0x0050F6B0);  // 0050F6AA call [0x0092261C]
    c.ecx = R32(c.esp + 0x3Cu);  // 0050F6B0 mov ecx, [esp+0x3C]
    c.edx = R32(c.esp + 0x40u);  // 0050F6B4 mov edx, [esp+0x40]
    c.eax = R32(c.esp + 0x44u);  // 0050F6B8 mov eax, [esp+0x44]
    Push(c, c.esi);  // 0050F6BC push esi
    W32(c.esp + 0x78u, c.ecx);  // 0050F6BD mov [esp+0x78], ecx
    c.ecx = c.esp + 0x84u;  // 0050F6C1 lea ecx, [esp+0x84]
    Push(c, c.ecx);  // 0050F6C8 push ecx
    W32(c.esp + 0x80u, c.edx);  // 0050F6C9 mov [esp+0x80], edx
    c.edx = c.esp + 0x7Cu;  // 0050F6D0 lea edx, [esp+0x7C]
    Push(c, c.edx);  // 0050F6D4 push edx
    Push(c, 0x54E3B2B6u);  // 0050F6D5 push 0x54E3B2B6
    Push(c, c.ebp);  // 0050F6DA push ebp
    W32(c.esp + 0x90u, c.eax);  // 0050F6DB mov [esp+0x90], eax
    CallAt(c, R32(0x9224C0u), 0x0050F6E8);  // 0050F6E2 call [0x009224C0]
    c.esp = c.esp + 0x2Cu;  // 0050F6E8 add esp, 0x2C
    c.ecx = c.esp + 0x7Cu;  // 0050F6EB lea ecx, [esp+0x7C]
    W8(c.esp + 0xACu, uint8_t((c.ebx & 0xFF)));  // 0050F6EF mov byte ptr [esp+0xAC], bl
    CallAt(c, 0x0045EC50, 0x0050F6FB);  // 0050F6F6 call 0x0045EC50
    c.ecx = c.esp + 0x20u;  // 0050F6FB lea ecx, [esp+0x20]
    W8(c.esp + 0xACu, uint8_t(0x1u));  // 0050F6FF mov byte ptr [esp+0xAC], 0x01
    CallAt(c, 0x0011D640, 0x0050F70C);  // 0050F707 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 0050F70C lea ecx, [esp+0x18]
    W32(c.esp + 0xACu, 0xFFFFFFFFu);  // 0050F710 mov dword ptr [esp+0xAC], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0050F720);  // 0050F71B call 0x0011D640
    c.eax = 0x54E3B2B6u;  // 0050F720 mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 0050F725 push eax
    Push(c, c.ecx);  // 0050F726 push ecx
    c.eax = c.esp;  // 0050F727 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0050F729 mov [esp+0x18], esp
    W32(c.eax, c.ebp);  // 0050F72D mov [eax], ebp
    CallAt(c, 0x0011E570, 0x0050F734);  // 0050F72F call 0x0011E570
    goto loc_0050F4E2;  // 0050F734 jmp 0x0050F4E2
loc_0050F739:
    Push(c, c.ebp);  // 0050F739 push ebp
    CallAt(c, R32(0x922540u), 0x0050F740);  // 0050F73A call [0x00922540]
    c.ecx = R32(c.esp + 0xA8u);  // 0050F740 mov ecx, [esp+0xA8]
    c.esp = c.esp + 0x4u;  // 0050F747 add esp, 0x04
    c.edi = Pop(c);  // 0050F74A pop edi
    c.esi = Pop(c);  // 0050F74B pop esi
    c.ebp = Pop(c);  // 0050F74C pop ebp
    W32(c.fs_base, c.ecx);  // 0050F74D mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0050F754 pop ebx
    c.esp = c.esp + 0xA0u;  // 0050F755 add esp, 0xA0
    return Ret(c);  // 0050F75B ret
}

// BroLvl_kasserine_pass_JeepPassengerUntilEnd_KASSPASS_50F760 (0050F760): calls Scr_EndOnString ("end jeep"), the script interface's GScr_GetTagOrigin ("tag_origin"), ScrIface_Jump9E8 ("tag_driver", "tag_driver"), KasserinePass_Call52F900, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, the script interface's GScr_GetTagAngles, the script interface's GScr_GetTagOrigin, the script interface's GScr_AnimScriptedNoNotify, HashMap_Dtor_PROLOGUE_2, Scr_WaitTill, the script interface's GScr_Delete; sets to 1 the byte +0xAC of an object it holds (the level object for a notify); in an SEH frame, its script strings released (the same code as BroLvl_kasserine_pass_JeepPassengerUntilEnd, 0x0050F4A0, of KASSPASS)
void BroLvl_kasserine_pass_JeepPassengerUntilEnd_KASSPASS_50F760(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0050F760 push 0xFFFFFFFF
    Push(c, 0x347EADu);  // 0050F762 push 0x347EAD
    c.eax = R32(c.fs_base);  // 0050F767 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0050F76D push eax
    W32(c.fs_base, c.esp);  // 0050F76E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x94u;  // 0050F775 sub esp, 0x94
    Push(c, c.ebx);  // 0050F77B push ebx
    Push(c, c.ebp);  // 0050F77C push ebp
    c.ebp = R32(c.esp + 0xACu);  // 0050F77D mov ebp, [esp+0xAC]
    Push(c, c.esi);  // 0050F784 push esi
    Push(c, c.edi);  // 0050F785 push edi
    Push(c, 0x801790u);  // 0050F786 push 0x801790
    Push(c, c.ecx);  // 0050F78B push ecx
    c.eax = c.esp;  // 0050F78C mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0050F78E mov [esp+0x18], esp
    W32(c.eax, c.ebp);  // 0050F792 mov [eax], ebp
    CallAt(c, 0x0011D930, 0x0050F799);  // 0050F794 call 0x0011D930
    c.edi = R32(c.esp + 0xC0u);  // 0050F799 mov edi, [esp+0xC0]
    SetLow8(c.ebx, 0x2u);  // 0050F7A0 mov bl, 0x02
loc_0050F7A2:
    c.esp = c.esp + 0x8u;  // 0050F7A2 add esp, 0x08
    Push(c, 0x832B04u);  // 0050F7A5 push 0x832B04
    c.ecx = c.esp + 0x20u;  // 0050F7AA lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0050F7B3);  // 0050F7AE call 0x0011EB50
    LoadSS(c, 0, R32(0x922EB8u));  // 0050F7B3 movss xmm0, dword ptr [0x00922EB8]
    c.eax = c.esp + 0x1Cu;  // 0050F7BB lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0050F7BF push eax
    c.ecx = c.esp + 0x34u;  // 0050F7C0 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 0050F7C4 push ecx
    Push(c, c.edi);  // 0050F7C5 push edi
    W32(c.esp + 0xB8u, 0x0u);  // 0050F7C6 mov dword ptr [esp+0xB8], 0x00
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0050F7D1 movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0050F7D7 movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0050F7DD movss [esp+0x44], xmm0
    CallAt(c, R32(0x92261Cu), 0x0050F7E9);  // 0050F7E3 call [0x0092261C]
    c.ecx = R32(c.esp + 0x44u);  // 0050F7E9 mov ecx, [esp+0x44]
    c.edx = R32(c.esp + 0x3Cu);  // 0050F7ED mov edx, [esp+0x3C]
    c.eax = R32(c.esp + 0x40u);  // 0050F7F1 mov eax, [esp+0x40]
    W32(c.esp + 0x5Cu, c.ecx);  // 0050F7F5 mov [esp+0x5C], ecx
    c.esp = c.esp + 0xCu;  // 0050F7F9 add esp, 0x0C
    c.ecx = c.esp + 0x1Cu;  // 0050F7FC lea ecx, [esp+0x1C]
    W32(c.esp + 0x48u, c.edx);  // 0050F800 mov [esp+0x48], edx
    W32(c.esp + 0x4Cu, c.eax);  // 0050F804 mov [esp+0x4C], eax
    W32(c.esp + 0xACu, 0xFFFFFFFFu);  // 0050F808 mov dword ptr [esp+0xAC], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0050F818);  // 0050F813 call 0x0011D640
    LoadSS(c, 1, R32(c.esp + 0x48u));  // 0050F818 movss xmm1, dword ptr [esp+0x48]
    LoadSS(c, 0, R32(0x922EB8u));  // 0050F81E movss xmm0, dword ptr [0x00922EB8]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 0050F829 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0050F851;  // 0050F82D jp 0x0050F851
    LoadSS(c, 1, R32(c.esp + 0x4Cu));  // 0050F82F movss xmm1, dword ptr [esp+0x4C]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 0050F838 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0050F851;  // 0050F83C jp 0x0050F851
    LoadSS(c, 1, R32(c.esp + 0x50u));  // 0050F83E movss xmm1, dword ptr [esp+0x50]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 0050F847 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0050F9F9;  // 0050F84B jnp 0x0050F9F9
loc_0050F851:
    Push(c, 0x7F5C28u);  // 0050F851 push 0x7F5C28
    c.ecx = c.esp + 0x1Cu;  // 0050F856 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0050F85F);  // 0050F85A call 0x0011EB50
    Push(c, 0x7F5C28u);  // 0050F85F push 0x7F5C28
    c.ecx = c.esp + 0x24u;  // 0050F864 lea ecx, [esp+0x24]
    W32(c.esp + 0xB0u, 0x1u);  // 0050F868 mov dword ptr [esp+0xB0], 0x01
    CallAt(c, 0x0011EB50, 0x0050F878);  // 0050F873 call 0x0011EB50
    c.edx = R32(0x921DBCu);  // 0050F878 mov edx, [0x00921DBC]
    c.eax = R32(c.edx + 0x4u);  // 0050F87E mov eax, [edx+0x04]
    Push(c, c.eax);  // 0050F881 push eax
    W8(c.esp + 0xB0u, uint8_t((c.ebx & 0xFF)));  // 0050F882 mov byte ptr [esp+0xB0], bl
    CallAt(c, 0x0011DB20, 0x0050F88E);  // 0050F889 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0050F88E add esp, 0x04
    if (c.eax == 0) {  // 0050F893 jnz 0x0050F89A
        c.eax = 0x922E94u;  // 0050F895 mov eax, 0x922E94
    }
    c.ecx = c.esp + 0x7Cu;  // 0050F89A lea ecx, [esp+0x7C]
    Push(c, c.ecx);  // 0050F89E push ecx
    c.ecx = c.eax + 0x14u;  // 0050F89F lea ecx, [eax+0x14]
    CallAt(c, 0x0011BDC0, 0x0050F8A7);  // 0050F8A2 call 0x0011BDC0
    c.esi = c.eax;  // 0050F8A7 mov esi, eax
    c.edx = c.esp + 0x10u;  // 0050F8A9 lea edx, [esp+0x10]
    Push(c, c.edx);  // 0050F8AD push edx
    c.eax = c.esp + 0x18u;  // 0050F8AE lea eax, [esp+0x18]
    Push(c, c.eax);  // 0050F8B2 push eax
    c.ecx = c.esi;  // 0050F8B3 mov ecx, esi
    W8(c.esp + 0xB4u, uint8_t(0x3u));  // 0050F8B5 mov byte ptr [esp+0xB4], 0x03
    W32(c.esp + 0x18u, 0x671D0A9Bu);  // 0050F8BD mov dword ptr [esp+0x18], 0x671D0A9B
    CallAt(c, 0x0045E6D0, 0x0050F8CA);  // 0050F8C5 call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 0050F8CA mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0x14u);  // 0050F8CD mov eax, [esp+0x14]
    if (c.eax == c.ecx) {  // 0050F8D3 jnz 0x0050F8FC
        c.ecx = c.esp + 0x54u;  // 0050F8D5 lea ecx, [esp+0x54]
        Push(c, c.ecx);  // 0050F8D9 push ecx
        c.edx = c.esp + 0x78u;  // 0050F8DA lea edx, [esp+0x78]
        Push(c, c.edx);  // 0050F8DE push edx
        c.ecx = c.esi;  // 0050F8DF mov ecx, esi
        W32(c.esp + 0x5Cu, 0x671D0A9Bu);  // 0050F8E1 mov dword ptr [esp+0x5C], 0x671D0A9B
        W32(c.esp + 0x60u, 0x0u);  // 0050F8E9 mov dword ptr [esp+0x60], 0x00
        CallAt(c, 0x004608A0, 0x0050F8F6);  // 0050F8F1 call 0x004608A0
        c.eax = R32(c.eax);  // 0050F8F6 mov eax, [eax]
        W32(c.esp + 0x14u, c.eax);  // 0050F8F8 mov [esp+0x14], eax
    }
    c.esi = R32(c.eax + 0xCu);  // 0050F8FC mov esi, [eax+0x0C]
    LoadSS(c, 0, R32(0x922EB8u));  // 0050F8FF movss xmm0, dword ptr [0x00922EB8]
    c.eax = c.esp + 0x18u;  // 0050F907 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0050F90B push eax
    c.ecx = c.esp + 0x40u;  // 0050F90C lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 0050F910 push ecx
    Push(c, c.edi);  // 0050F911 push edi
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0050F912 movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 0050F918 movss [esp+0x4C], xmm0
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 0050F91E movss [esp+0x50], xmm0
    CallAt(c, R32(0x922620u), 0x0050F92A);  // 0050F924 call [0x00922620]
    c.edx = R32(c.esp + 0x48u);  // 0050F92A mov edx, [esp+0x48]
    c.eax = R32(c.esp + 0x4Cu);  // 0050F92E mov eax, [esp+0x4C]
    LoadSS(c, 0, R32(0x922EB8u));  // 0050F932 movss xmm0, dword ptr [0x00922EB8]
    c.ecx = R32(c.esp + 0x50u);  // 0050F93A mov ecx, [esp+0x50]
    W32(c.esp + 0x74u, c.edx);  // 0050F93E mov [esp+0x74], edx
    c.edx = c.esp + 0x2Cu;  // 0050F942 lea edx, [esp+0x2C]
    W32(c.esp + 0x78u, c.eax);  // 0050F946 mov [esp+0x78], eax
    Push(c, c.edx);  // 0050F94A push edx
    c.eax = c.esp + 0x34u;  // 0050F94B lea eax, [esp+0x34]
    Push(c, c.eax);  // 0050F94F push eax
    Push(c, c.edi);  // 0050F950 push edi
    W32(c.esp + 0x88u, c.ecx);  // 0050F951 mov [esp+0x88], ecx
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0050F958 movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0050F95E movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0050F964 movss [esp+0x44], xmm0
    CallAt(c, R32(0x92261Cu), 0x0050F970);  // 0050F96A call [0x0092261C]
    c.ecx = R32(c.esp + 0x3Cu);  // 0050F970 mov ecx, [esp+0x3C]
    c.edx = R32(c.esp + 0x40u);  // 0050F974 mov edx, [esp+0x40]
    c.eax = R32(c.esp + 0x44u);  // 0050F978 mov eax, [esp+0x44]
    Push(c, c.esi);  // 0050F97C push esi
    W32(c.esp + 0x78u, c.ecx);  // 0050F97D mov [esp+0x78], ecx
    c.ecx = c.esp + 0x84u;  // 0050F981 lea ecx, [esp+0x84]
    Push(c, c.ecx);  // 0050F988 push ecx
    W32(c.esp + 0x80u, c.edx);  // 0050F989 mov [esp+0x80], edx
    c.edx = c.esp + 0x7Cu;  // 0050F990 lea edx, [esp+0x7C]
    Push(c, c.edx);  // 0050F994 push edx
    Push(c, 0x54E3B2B6u);  // 0050F995 push 0x54E3B2B6
    Push(c, c.ebp);  // 0050F99A push ebp
    W32(c.esp + 0x90u, c.eax);  // 0050F99B mov [esp+0x90], eax
    CallAt(c, R32(0x9224C0u), 0x0050F9A8);  // 0050F9A2 call [0x009224C0]
    c.esp = c.esp + 0x2Cu;  // 0050F9A8 add esp, 0x2C
    c.ecx = c.esp + 0x7Cu;  // 0050F9AB lea ecx, [esp+0x7C]
    W8(c.esp + 0xACu, uint8_t((c.ebx & 0xFF)));  // 0050F9AF mov byte ptr [esp+0xAC], bl
    CallAt(c, 0x0045EC50, 0x0050F9BB);  // 0050F9B6 call 0x0045EC50
    c.ecx = c.esp + 0x20u;  // 0050F9BB lea ecx, [esp+0x20]
    W8(c.esp + 0xACu, uint8_t(0x1u));  // 0050F9BF mov byte ptr [esp+0xAC], 0x01
    CallAt(c, 0x0011D640, 0x0050F9CC);  // 0050F9C7 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 0050F9CC lea ecx, [esp+0x18]
    W32(c.esp + 0xACu, 0xFFFFFFFFu);  // 0050F9D0 mov dword ptr [esp+0xAC], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0050F9E0);  // 0050F9DB call 0x0011D640
    c.eax = 0x54E3B2B6u;  // 0050F9E0 mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 0050F9E5 push eax
    Push(c, c.ecx);  // 0050F9E6 push ecx
    c.eax = c.esp;  // 0050F9E7 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0050F9E9 mov [esp+0x18], esp
    W32(c.eax, c.ebp);  // 0050F9ED mov [eax], ebp
    CallAt(c, 0x0011E570, 0x0050F9F4);  // 0050F9EF call 0x0011E570
    goto loc_0050F7A2;  // 0050F9F4 jmp 0x0050F7A2
loc_0050F9F9:
    Push(c, c.ebp);  // 0050F9F9 push ebp
    CallAt(c, R32(0x922540u), 0x0050FA00);  // 0050F9FA call [0x00922540]
    c.ecx = R32(c.esp + 0xA8u);  // 0050FA00 mov ecx, [esp+0xA8]
    c.esp = c.esp + 0x4u;  // 0050FA07 add esp, 0x04
    c.edi = Pop(c);  // 0050FA0A pop edi
    c.esi = Pop(c);  // 0050FA0B pop esi
    c.ebp = Pop(c);  // 0050FA0C pop ebp
    W32(c.fs_base, c.ecx);  // 0050FA0D mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0050FA14 pop ebx
    c.esp = c.esp + 0xA0u;  // 0050FA15 add esp, 0xA0
    return Ret(c);  // 0050FA1B ret
}

// BroLvl_kasserine_pass_JeepPassengerUntilEnd_KASSPASS_50FA20 (0050FA20): calls Scr_EndOnString ("end jeep"), the script interface's GScr_GetTagOrigin ("tag_origin"), ScrIface_Jump9E8 ("tag_passenger2", "tag_passenger2"), KasserinePass_Call52F900, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, the script interface's GScr_GetTagAngles, the script interface's GScr_GetTagOrigin, the script interface's GScr_AnimScriptedNoNotify, HashMap_Dtor_PROLOGUE_2, Scr_WaitTill, the script interface's GScr_Delete; sets to 1 the byte +0xAC of an object it holds (the level object for a notify); in an SEH frame, its script strings released (the same code as BroLvl_kasserine_pass_JeepPassengerUntilEnd, 0x0050F4A0, of KASSPASS)
void BroLvl_kasserine_pass_JeepPassengerUntilEnd_KASSPASS_50FA20(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0050FA20 push 0xFFFFFFFF
    Push(c, 0x347EE0u);  // 0050FA22 push 0x347EE0
    c.eax = R32(c.fs_base);  // 0050FA27 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0050FA2D push eax
    W32(c.fs_base, c.esp);  // 0050FA2E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x94u;  // 0050FA35 sub esp, 0x94
    Push(c, c.ebx);  // 0050FA3B push ebx
    Push(c, c.ebp);  // 0050FA3C push ebp
    c.ebp = R32(c.esp + 0xACu);  // 0050FA3D mov ebp, [esp+0xAC]
    Push(c, c.esi);  // 0050FA44 push esi
    Push(c, c.edi);  // 0050FA45 push edi
    Push(c, 0x801790u);  // 0050FA46 push 0x801790
    Push(c, c.ecx);  // 0050FA4B push ecx
    c.eax = c.esp;  // 0050FA4C mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0050FA4E mov [esp+0x18], esp
    W32(c.eax, c.ebp);  // 0050FA52 mov [eax], ebp
    CallAt(c, 0x0011D930, 0x0050FA59);  // 0050FA54 call 0x0011D930
    c.edi = R32(c.esp + 0xC0u);  // 0050FA59 mov edi, [esp+0xC0]
    SetLow8(c.ebx, 0x2u);  // 0050FA60 mov bl, 0x02
loc_0050FA62:
    c.esp = c.esp + 0x8u;  // 0050FA62 add esp, 0x08
    Push(c, 0x832B04u);  // 0050FA65 push 0x832B04
    c.ecx = c.esp + 0x20u;  // 0050FA6A lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0050FA73);  // 0050FA6E call 0x0011EB50
    LoadSS(c, 0, R32(0x922EB8u));  // 0050FA73 movss xmm0, dword ptr [0x00922EB8]
    c.eax = c.esp + 0x1Cu;  // 0050FA7B lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0050FA7F push eax
    c.ecx = c.esp + 0x34u;  // 0050FA80 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 0050FA84 push ecx
    Push(c, c.edi);  // 0050FA85 push edi
    W32(c.esp + 0xB8u, 0x0u);  // 0050FA86 mov dword ptr [esp+0xB8], 0x00
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0050FA91 movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0050FA97 movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0050FA9D movss [esp+0x44], xmm0
    CallAt(c, R32(0x92261Cu), 0x0050FAA9);  // 0050FAA3 call [0x0092261C]
    c.ecx = R32(c.esp + 0x44u);  // 0050FAA9 mov ecx, [esp+0x44]
    c.edx = R32(c.esp + 0x3Cu);  // 0050FAAD mov edx, [esp+0x3C]
    c.eax = R32(c.esp + 0x40u);  // 0050FAB1 mov eax, [esp+0x40]
    W32(c.esp + 0x5Cu, c.ecx);  // 0050FAB5 mov [esp+0x5C], ecx
    c.esp = c.esp + 0xCu;  // 0050FAB9 add esp, 0x0C
    c.ecx = c.esp + 0x1Cu;  // 0050FABC lea ecx, [esp+0x1C]
    W32(c.esp + 0x48u, c.edx);  // 0050FAC0 mov [esp+0x48], edx
    W32(c.esp + 0x4Cu, c.eax);  // 0050FAC4 mov [esp+0x4C], eax
    W32(c.esp + 0xACu, 0xFFFFFFFFu);  // 0050FAC8 mov dword ptr [esp+0xAC], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0050FAD8);  // 0050FAD3 call 0x0011D640
    LoadSS(c, 1, R32(c.esp + 0x48u));  // 0050FAD8 movss xmm1, dword ptr [esp+0x48]
    LoadSS(c, 0, R32(0x922EB8u));  // 0050FADE movss xmm0, dword ptr [0x00922EB8]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 0050FAE9 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0050FB11;  // 0050FAED jp 0x0050FB11
    LoadSS(c, 1, R32(c.esp + 0x4Cu));  // 0050FAEF movss xmm1, dword ptr [esp+0x4C]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 0050FAF8 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0050FB11;  // 0050FAFC jp 0x0050FB11
    LoadSS(c, 1, R32(c.esp + 0x50u));  // 0050FAFE movss xmm1, dword ptr [esp+0x50]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 0050FB07 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0050FCB9;  // 0050FB0B jnp 0x0050FCB9
loc_0050FB11:
    Push(c, 0x7F5C08u);  // 0050FB11 push 0x7F5C08
    c.ecx = c.esp + 0x1Cu;  // 0050FB16 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0050FB1F);  // 0050FB1A call 0x0011EB50
    Push(c, 0x7F5C08u);  // 0050FB1F push 0x7F5C08
    c.ecx = c.esp + 0x24u;  // 0050FB24 lea ecx, [esp+0x24]
    W32(c.esp + 0xB0u, 0x1u);  // 0050FB28 mov dword ptr [esp+0xB0], 0x01
    CallAt(c, 0x0011EB50, 0x0050FB38);  // 0050FB33 call 0x0011EB50
    c.edx = R32(0x921DBCu);  // 0050FB38 mov edx, [0x00921DBC]
    c.eax = R32(c.edx + 0x4u);  // 0050FB3E mov eax, [edx+0x04]
    Push(c, c.eax);  // 0050FB41 push eax
    W8(c.esp + 0xB0u, uint8_t((c.ebx & 0xFF)));  // 0050FB42 mov byte ptr [esp+0xB0], bl
    CallAt(c, 0x0011DB20, 0x0050FB4E);  // 0050FB49 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0050FB4E add esp, 0x04
    if (c.eax == 0) {  // 0050FB53 jnz 0x0050FB5A
        c.eax = 0x922E94u;  // 0050FB55 mov eax, 0x922E94
    }
    c.ecx = c.esp + 0x7Cu;  // 0050FB5A lea ecx, [esp+0x7C]
    Push(c, c.ecx);  // 0050FB5E push ecx
    c.ecx = c.eax + 0x14u;  // 0050FB5F lea ecx, [eax+0x14]
    CallAt(c, 0x0011BDC0, 0x0050FB67);  // 0050FB62 call 0x0011BDC0
    c.esi = c.eax;  // 0050FB67 mov esi, eax
    c.edx = c.esp + 0x10u;  // 0050FB69 lea edx, [esp+0x10]
    Push(c, c.edx);  // 0050FB6D push edx
    c.eax = c.esp + 0x18u;  // 0050FB6E lea eax, [esp+0x18]
    Push(c, c.eax);  // 0050FB72 push eax
    c.ecx = c.esi;  // 0050FB73 mov ecx, esi
    W8(c.esp + 0xB4u, uint8_t(0x3u));  // 0050FB75 mov byte ptr [esp+0xB4], 0x03
    W32(c.esp + 0x18u, 0x66022405u);  // 0050FB7D mov dword ptr [esp+0x18], 0x66022405
    CallAt(c, 0x0045E6D0, 0x0050FB8A);  // 0050FB85 call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 0050FB8A mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0x14u);  // 0050FB8D mov eax, [esp+0x14]
    if (c.eax == c.ecx) {  // 0050FB93 jnz 0x0050FBBC
        c.ecx = c.esp + 0x54u;  // 0050FB95 lea ecx, [esp+0x54]
        Push(c, c.ecx);  // 0050FB99 push ecx
        c.edx = c.esp + 0x78u;  // 0050FB9A lea edx, [esp+0x78]
        Push(c, c.edx);  // 0050FB9E push edx
        c.ecx = c.esi;  // 0050FB9F mov ecx, esi
        W32(c.esp + 0x5Cu, 0x66022405u);  // 0050FBA1 mov dword ptr [esp+0x5C], 0x66022405
        W32(c.esp + 0x60u, 0x0u);  // 0050FBA9 mov dword ptr [esp+0x60], 0x00
        CallAt(c, 0x004608A0, 0x0050FBB6);  // 0050FBB1 call 0x004608A0
        c.eax = R32(c.eax);  // 0050FBB6 mov eax, [eax]
        W32(c.esp + 0x14u, c.eax);  // 0050FBB8 mov [esp+0x14], eax
    }
    c.esi = R32(c.eax + 0xCu);  // 0050FBBC mov esi, [eax+0x0C]
    LoadSS(c, 0, R32(0x922EB8u));  // 0050FBBF movss xmm0, dword ptr [0x00922EB8]
    c.eax = c.esp + 0x18u;  // 0050FBC7 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0050FBCB push eax
    c.ecx = c.esp + 0x40u;  // 0050FBCC lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 0050FBD0 push ecx
    Push(c, c.edi);  // 0050FBD1 push edi
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0050FBD2 movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 0050FBD8 movss [esp+0x4C], xmm0
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 0050FBDE movss [esp+0x50], xmm0
    CallAt(c, R32(0x922620u), 0x0050FBEA);  // 0050FBE4 call [0x00922620]
    c.edx = R32(c.esp + 0x48u);  // 0050FBEA mov edx, [esp+0x48]
    c.eax = R32(c.esp + 0x4Cu);  // 0050FBEE mov eax, [esp+0x4C]
    LoadSS(c, 0, R32(0x922EB8u));  // 0050FBF2 movss xmm0, dword ptr [0x00922EB8]
    c.ecx = R32(c.esp + 0x50u);  // 0050FBFA mov ecx, [esp+0x50]
    W32(c.esp + 0x74u, c.edx);  // 0050FBFE mov [esp+0x74], edx
    c.edx = c.esp + 0x2Cu;  // 0050FC02 lea edx, [esp+0x2C]
    W32(c.esp + 0x78u, c.eax);  // 0050FC06 mov [esp+0x78], eax
    Push(c, c.edx);  // 0050FC0A push edx
    c.eax = c.esp + 0x34u;  // 0050FC0B lea eax, [esp+0x34]
    Push(c, c.eax);  // 0050FC0F push eax
    Push(c, c.edi);  // 0050FC10 push edi
    W32(c.esp + 0x88u, c.ecx);  // 0050FC11 mov [esp+0x88], ecx
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0050FC18 movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0050FC1E movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0050FC24 movss [esp+0x44], xmm0
    CallAt(c, R32(0x92261Cu), 0x0050FC30);  // 0050FC2A call [0x0092261C]
    c.ecx = R32(c.esp + 0x3Cu);  // 0050FC30 mov ecx, [esp+0x3C]
    c.edx = R32(c.esp + 0x40u);  // 0050FC34 mov edx, [esp+0x40]
    c.eax = R32(c.esp + 0x44u);  // 0050FC38 mov eax, [esp+0x44]
    Push(c, c.esi);  // 0050FC3C push esi
    W32(c.esp + 0x78u, c.ecx);  // 0050FC3D mov [esp+0x78], ecx
    c.ecx = c.esp + 0x84u;  // 0050FC41 lea ecx, [esp+0x84]
    Push(c, c.ecx);  // 0050FC48 push ecx
    W32(c.esp + 0x80u, c.edx);  // 0050FC49 mov [esp+0x80], edx
    c.edx = c.esp + 0x7Cu;  // 0050FC50 lea edx, [esp+0x7C]
    Push(c, c.edx);  // 0050FC54 push edx
    Push(c, 0x54E3B2B6u);  // 0050FC55 push 0x54E3B2B6
    Push(c, c.ebp);  // 0050FC5A push ebp
    W32(c.esp + 0x90u, c.eax);  // 0050FC5B mov [esp+0x90], eax
    CallAt(c, R32(0x9224C0u), 0x0050FC68);  // 0050FC62 call [0x009224C0]
    c.esp = c.esp + 0x2Cu;  // 0050FC68 add esp, 0x2C
    c.ecx = c.esp + 0x7Cu;  // 0050FC6B lea ecx, [esp+0x7C]
    W8(c.esp + 0xACu, uint8_t((c.ebx & 0xFF)));  // 0050FC6F mov byte ptr [esp+0xAC], bl
    CallAt(c, 0x0045EC50, 0x0050FC7B);  // 0050FC76 call 0x0045EC50
    c.ecx = c.esp + 0x20u;  // 0050FC7B lea ecx, [esp+0x20]
    W8(c.esp + 0xACu, uint8_t(0x1u));  // 0050FC7F mov byte ptr [esp+0xAC], 0x01
    CallAt(c, 0x0011D640, 0x0050FC8C);  // 0050FC87 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 0050FC8C lea ecx, [esp+0x18]
    W32(c.esp + 0xACu, 0xFFFFFFFFu);  // 0050FC90 mov dword ptr [esp+0xAC], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0050FCA0);  // 0050FC9B call 0x0011D640
    c.eax = 0x54E3B2B6u;  // 0050FCA0 mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 0050FCA5 push eax
    Push(c, c.ecx);  // 0050FCA6 push ecx
    c.eax = c.esp;  // 0050FCA7 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0050FCA9 mov [esp+0x18], esp
    W32(c.eax, c.ebp);  // 0050FCAD mov [eax], ebp
    CallAt(c, 0x0011E570, 0x0050FCB4);  // 0050FCAF call 0x0011E570
    goto loc_0050FA62;  // 0050FCB4 jmp 0x0050FA62
loc_0050FCB9:
    Push(c, c.ebp);  // 0050FCB9 push ebp
    CallAt(c, R32(0x922540u), 0x0050FCC0);  // 0050FCBA call [0x00922540]
    c.ecx = R32(c.esp + 0xA8u);  // 0050FCC0 mov ecx, [esp+0xA8]
    c.esp = c.esp + 0x4u;  // 0050FCC7 add esp, 0x04
    c.edi = Pop(c);  // 0050FCCA pop edi
    c.esi = Pop(c);  // 0050FCCB pop esi
    c.ebp = Pop(c);  // 0050FCCC pop ebp
    W32(c.fs_base, c.ecx);  // 0050FCCD mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0050FCD4 pop ebx
    c.esp = c.esp + 0xA0u;  // 0050FCD5 add esp, 0xA0
    return Ret(c);  // 0050FCDB ret
}

// BroLvl_kasserine_pass_Event1JeepReturn (00524F80): calls Scr_WaitTill, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's GScr_GetVehicleNode ("targetname", "e1_jeep_return_path"), the script interface's GScr_Vehicle_AttachPath, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_Vehicle_StartPath, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread; sets to 1 the byte +0x28 of an object it holds (the level object for a notify); threads of BroLvl_kasserine_pass_JeepToEndNode, BroLvl_kasserine_pass_Event3ManTheGun; in an SEH frame, its script strings released
void BroLvl_kasserine_pass_Event1JeepReturn(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00524F80 push 0xFFFFFFFF
    Push(c, 0x348C46u);  // 00524F82 push 0x348C46
    c.eax = R32(c.fs_base);  // 00524F87 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00524F8D push eax
    W32(c.fs_base, c.esp);  // 00524F8E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00524F95 sub esp, 0x08
    Push(c, c.ebp);  // 00524F98 push ebp
    c.ebp = R32(c.esp + 0x1Cu);  // 00524F99 mov ebp, [esp+0x1C]
    Push(c, c.esi);  // 00524F9D push esi
    c.eax = 0x485DE552u;  // 00524F9E mov eax, 0x485DE552
    Push(c, c.eax);  // 00524FA3 push eax
    Push(c, c.ecx);  // 00524FA4 push ecx
    c.eax = c.esp;  // 00524FA5 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 00524FA7 mov [esp+0x14], esp
    W32(c.eax, c.ebp);  // 00524FAB mov [eax], ebp
    CallAt(c, 0x0011E570, 0x00524FB2);  // 00524FAD call 0x0011E570
    c.eax = R32(0x921DBCu);  // 00524FB2 mov eax, [0x00921DBC]
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 00524FB7 mov dword ptr [esp+0x28], 0xFFFFFFFF
    c.eax = R32(c.eax + 0x880u);  // 00524FBF mov eax, [eax+0x880]
    Push(c, c.eax);  // 00524FC5 push eax
    CallAt(c, 0x0011DB20, 0x00524FCB);  // 00524FC6 call 0x0011DB20
    c.esi = c.eax;  // 00524FCB mov esi, eax
    c.esp = c.esp + 0xCu;  // 00524FCD add esp, 0x0C
    if (c.esi == 0) {  // 00524FD2 jnz 0x00524FD9
        c.esi = 0x922E94u;  // 00524FD4 mov esi, 0x922E94
    }
    Push(c, 0x65A4B507u);  // 00524FD9 push 0x65A4B507
    c.ecx = c.esi;  // 00524FDE mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00524FE5);  // 00524FE0 call 0x0011DB70
    if (c.eax == 0) {  // 00524FE7 jnz 0x00524FFB
        c.eax = R32(0x922EB4u);  // 00524FE9 mov eax, [0x00922EB4]
        Push(c, c.eax);  // 00524FEE push eax
        Push(c, 0x65A4B507u);  // 00524FEF push 0x65A4B507
        c.ecx = c.esi;  // 00524FF4 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00524FFB);  // 00524FF6 call 0x0011EA10
    }
    W32(c.eax, 0xD44A3472u);  // 00524FFB mov dword ptr [eax], 0xD44A3472
    c.ecx = R32(0x921DBCu);  // 00525001 mov ecx, [0x00921DBC]
    c.eax = R32(c.ecx + 0x974u);  // 00525007 mov eax, [ecx+0x974]
    Push(c, c.eax);  // 0052500D push eax
    CallAt(c, 0x0011DB20, 0x00525013);  // 0052500E call 0x0011DB20
    c.esi = c.eax;  // 00525013 mov esi, eax
    c.esp = c.esp + 0x4u;  // 00525015 add esp, 0x04
    if (c.esi == 0) {  // 0052501A jnz 0x00525021
        c.esi = 0x922E94u;  // 0052501C mov esi, 0x922E94
    }
    Push(c, 0x65A4B507u);  // 00525021 push 0x65A4B507
    c.ecx = c.esi;  // 00525026 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0052502D);  // 00525028 call 0x0011DB70
    if (c.eax == 0) {  // 0052502F jnz 0x00525043
        c.eax = R32(0x922EB4u);  // 00525031 mov eax, [0x00922EB4]
        Push(c, c.eax);  // 00525036 push eax
        Push(c, 0x65A4B507u);  // 00525037 push 0x65A4B507
        c.ecx = c.esi;  // 0052503C mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00525043);  // 0052503E call 0x0011EA10
    }
    Push(c, 0x82DDA8u);  // 00525043 push 0x82DDA8
    c.ecx = c.esp + 0x10u;  // 00525048 lea ecx, [esp+0x10]
    W32(c.eax, 0xA8D587E7u);  // 0052504C mov dword ptr [eax], 0xA8D587E7
    CallAt(c, 0x0011EB50, 0x00525057);  // 00525052 call 0x0011EB50
    Push(c, 0x802098u);  // 00525057 push 0x802098
    c.ecx = c.esp + 0xCu;  // 0052505C lea ecx, [esp+0x0C]
    W32(c.esp + 0x1Cu, 0x0u);  // 00525060 mov dword ptr [esp+0x1C], 0x00
    CallAt(c, 0x0011EB50, 0x0052506D);  // 00525068 call 0x0011EB50
    Push(c, 0x0u);  // 0052506D push 0x00
    Push(c, 0x0u);  // 0052506F push 0x00
    c.edx = c.esp + 0x14u;  // 00525071 lea edx, [esp+0x14]
    Push(c, c.edx);  // 00525075 push edx
    c.eax = c.esp + 0x14u;  // 00525076 lea eax, [esp+0x14]
    Push(c, c.eax);  // 0052507A push eax
    W8(c.esp + 0x28u, uint8_t(0x1u));  // 0052507B mov byte ptr [esp+0x28], 0x01
    CallAt(c, R32(0x9221D0u), 0x00525086);  // 00525080 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 00525086 add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 00525089 lea ecx, [esp+0x08]
    W32(c.esp + 0x20u, c.eax);  // 0052508D mov [esp+0x20], eax
    W8(c.esp + 0x18u, uint8_t(0x0u));  // 00525091 mov byte ptr [esp+0x18], 0x00
    CallAt(c, 0x0011D640, 0x0052509B);  // 00525096 call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 0052509B lea ecx, [esp+0x0C]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 0052509F mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005250AC);  // 005250A7 call 0x0011D640
    c.edx = R32(0x921DBCu);  // 005250AC mov edx, [0x00921DBC]
    c.eax = R32(c.edx + 0x898u);  // 005250B2 mov eax, [edx+0x898]
    c.ecx = c.esp + 0x20u;  // 005250B8 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 005250BC push ecx
    Push(c, c.eax);  // 005250BD push eax
    CallAt(c, R32(0x92287Cu), 0x005250C4);  // 005250BE call [0x0092287C]
    c.ecx = R32(0x921DBCu);  // 005250C4 mov ecx, [0x00921DBC]
    c.eax = R32(c.ecx + 0x898u);  // 005250CA mov eax, [ecx+0x898]
    Push(c, c.eax);  // 005250D0 push eax
    CallAt(c, 0x0011DB20, 0x005250D6);  // 005250D1 call 0x0011DB20
    c.esi = c.eax;  // 005250D6 mov esi, eax
    c.esp = c.esp + 0xCu;  // 005250D8 add esp, 0x0C
    if (c.esi == 0) {  // 005250DD jnz 0x005250E4
        c.esi = 0x922E94u;  // 005250DF mov esi, 0x922E94
    }
    Push(c, 0xFD2768EAu);  // 005250E4 push 0xFD2768EA
    c.ecx = c.esi;  // 005250E9 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x005250F0);  // 005250EB call 0x0011DB70
    if (c.eax == 0) {  // 005250F2 jnz 0x00525102
        Push(c, 0xFFFFFFFFu);  // 005250F4 push 0xFFFFFFFF
        Push(c, 0xFD2768EAu);  // 005250F6 push 0xFD2768EA
        c.ecx = c.esi;  // 005250FB mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00525102);  // 005250FD call 0x0011EA10
    }
    c.edx = R32(c.esp + 0x20u);  // 00525102 mov edx, [esp+0x20]
    W32(c.eax, c.edx);  // 00525106 mov [eax], edx
    c.eax = R32(0x921DBCu);  // 00525108 mov eax, [0x00921DBC]
    c.esi = R32(c.eax + 0x898u);  // 0052510D mov esi, [eax+0x898]
    Push(c, 0xCu);  // 00525113 push 0x0C
    CallAt(c, R32(0x922928u), 0x0052511B);  // 00525115 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0052511B add esp, 0x04
    if (c.eax != 0) {  // 00525120 jz 0x00525134
        W32(c.eax, 0x7F5BA0u);  // 00525122 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x5245C0u);  // 00525128 mov dword ptr [eax+0x04], 0x5245C0
        W32(c.eax + 0x8u, c.esi);  // 0052512F mov [eax+0x08], esi
        goto loc_00525136;  // 00525132 jmp 0x00525136
    }
    c.eax = 0u;  // 00525134 xor eax, eax
loc_00525136:
    Push(c, 0x0u);  // 00525136 push 0x00
    Push(c, c.eax);  // 00525138 push eax
    Push(c, c.esi);  // 00525139 push esi
    Push(c, 0x0u);  // 0052513A push 0x00
    Push(c, 0x0u);  // 0052513C push 0x00
    Push(c, 0x0u);  // 0052513E push 0x00
    CallAt(c, R32(0x92216Cu), 0x00525146);  // 00525140 call [0x0092216C]
    c.ecx = R32(0x921DBCu);  // 00525146 mov ecx, [0x00921DBC]
    c.esi = R32(c.ecx + 0x898u);  // 0052514C mov esi, [ecx+0x898]
    Push(c, 0x10u);  // 00525152 push 0x10
    CallAt(c, R32(0x922928u), 0x0052515A);  // 00525154 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 0052515A add esp, 0x1C
    if (c.eax != 0) {  // 0052515F jz 0x00525177
        W32(c.eax, 0x7F4ADCu);  // 00525161 mov dword ptr [eax], 0x7F4ADC
        W32(c.eax + 0x4u, 0x4F7890u);  // 00525167 mov dword ptr [eax+0x04], 0x4F7890
        W32(c.eax + 0x8u, c.esi);  // 0052516E mov [eax+0x08], esi
        W8(c.eax + 0xCu, uint8_t(0x0u));  // 00525171 mov byte ptr [eax+0x0C], 0x00
        goto loc_00525179;  // 00525175 jmp 0x00525179
    }
    c.eax = 0u;  // 00525177 xor eax, eax
loc_00525179:
    Push(c, 0x0u);  // 00525179 push 0x00
    Push(c, c.eax);  // 0052517B push eax
    Push(c, c.esi);  // 0052517C push esi
    Push(c, 0x0u);  // 0052517D push 0x00
    Push(c, 0x0u);  // 0052517F push 0x00
    Push(c, 0x0u);  // 00525181 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00525189);  // 00525183 call [0x0092216C]
    c.edx = R32(0x921DBCu);  // 00525189 mov edx, [0x00921DBC]
    c.eax = R32(c.edx + 0x898u);  // 0052518F mov eax, [edx+0x898]
    Push(c, c.eax);  // 00525195 push eax
    CallAt(c, R32(0x922880u), 0x0052519C);  // 00525196 call [0x00922880]
    Push(c, 0xCu);  // 0052519C push 0x0C
    CallAt(c, R32(0x922928u), 0x005251A4);  // 0052519E call [0x00922928]
    c.esp = c.esp + 0x20u;  // 005251A4 add esp, 0x20
    if (c.eax != 0) {  // 005251A9 jz 0x005251BD
        W32(c.eax, 0x7F5BA0u);  // 005251AB mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x51DE00u);  // 005251B1 mov dword ptr [eax+0x04], 0x51DE00
        W32(c.eax + 0x8u, c.ebp);  // 005251B8 mov [eax+0x08], ebp
        goto loc_005251BF;  // 005251BB jmp 0x005251BF
    }
    c.eax = 0u;  // 005251BD xor eax, eax
loc_005251BF:
    Push(c, 0x0u);  // 005251BF push 0x00
    Push(c, c.eax);  // 005251C1 push eax
    Push(c, c.ebp);  // 005251C2 push ebp
    Push(c, 0x0u);  // 005251C3 push 0x00
    Push(c, 0x0u);  // 005251C5 push 0x00
    Push(c, 0x0u);  // 005251C7 push 0x00
    CallAt(c, R32(0x92216Cu), 0x005251CF);  // 005251C9 call [0x0092216C]
    c.ecx = R32(c.esp + 0x28u);  // 005251CF mov ecx, [esp+0x28]
    c.esp = c.esp + 0x18u;  // 005251D3 add esp, 0x18
    c.esi = Pop(c);  // 005251D6 pop esi
    W32(c.fs_base, c.ecx);  // 005251D7 mov fs:[0x00000000], ecx
    c.ebp = Pop(c);  // 005251DE pop ebp
    c.esp = c.esp + 0x14u;  // 005251DF add esp, 0x14
    return Ret(c);  // 005251E2 ret
}

// BroLvl_kasspass_DynArray_Resize_ScrIface_Alloc_KPA_E02L01_HAW_ManThatGun (00527027): calls DynArray_Resize, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Wait, the script interface's GScr_PlaySoundWithNotify ("KPA_E02L01_HAW_ManThatGun"), the script interface's GScr_GetEntArray ("destroyme_stuart"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetEntArray ("destroyme_halftrack"), the script interface's GScr_Vehicle_Clear200, ScrField_Slot_D6EAFAD9 ("v_M3A1_Halftrack_75mm_d1"), ScrField_Slot_D6EAFAD9, the script interface's GScr_SetModel, BroLvl_kasserine_pass_ActivateDestroyTanksObjective; threads of BroScr_TurretStutterCall, BroLvl_kasserine_pass_EmplacedStuartCoax; in an SEH frame, its script strings released
void BroLvl_kasspass_DynArray_Resize_ScrIface_Alloc_KPA_E02L01_HAW_ManThatGun(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp;  // 00527027 lea esp, [esp]
    c.edi = c.edi;  // 0052702E mov edi, edi
loc_00527030:
    c.eax = R32(c.ecx + 0x890u);  // 00527030 mov eax, [ecx+0x890]
    ua = c.esi; ub = c.eax;
    c.edi = c.ecx + 0x888u;  // 00527038 lea edi, [ecx+0x888]
    if (ua < ub) {  // 0052703E jnb 0x00527047
        c.eax = R32(c.edi);  // 00527040 mov eax, [edi]
        c.eax = c.eax + c.esi * 4;  // 00527042 lea eax, [eax+esi*4]
        goto loc_0052705B;  // 00527045 jmp 0x0052705B
    }
    c.eax = c.esi + 0x1u;  // 00527047 lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 0052704A lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 0052704D push ecx
    Push(c, c.eax);  // 0052704E push eax
    c.ecx = c.edi;  // 0052704F mov ecx, edi
    CallAt(c, 0x00015A90, 0x00527056);  // 00527051 call 0x00015A90
    c.edx = R32(c.edi);  // 00527056 mov edx, [edi]
    c.eax = c.edx + c.esi * 4;  // 00527058 lea eax, [edx+esi*4]
loc_0052705B:
    c.edi = R32(c.eax);  // 0052705B mov edi, [eax]
    Push(c, 0x14u);  // 0052705D push 0x14
    CallAt(c, R32(0x922928u), 0x00527065);  // 0052705F call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00527065 add esp, 0x04
    if (c.eax != 0) {  // 0052706A jz 0x00527084
        W32(c.eax, 0x7F4A64u);  // 0052706C mov dword ptr [eax], 0x7F4A64
        W32(c.eax + 0x4u, 0x13F550u);  // 00527072 mov dword ptr [eax+0x04], 0x13F550
        W32(c.eax + 0x8u, c.edi);  // 00527079 mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.ebx);  // 0052707C mov [eax+0x0C], ebx
        W32(c.eax + 0x10u, c.ebp);  // 0052707F mov [eax+0x10], ebp
        goto loc_00527086;  // 00527082 jmp 0x00527086
    }
    c.eax = 0u;  // 00527084 xor eax, eax
loc_00527086:
    Push(c, 0x0u);  // 00527086 push 0x00
    Push(c, c.eax);  // 00527088 push eax
    Push(c, c.edi);  // 00527089 push edi
    Push(c, 0x0u);  // 0052708A push 0x00
    Push(c, 0x0u);  // 0052708C push 0x00
    Push(c, 0x0u);  // 0052708E push 0x00
    CallAt(c, R32(0x92216Cu), 0x00527096);  // 00527090 call [0x0092216C]
    Push(c, 0x0u);  // 00527096 push 0x00
    CallAt(c, 0x0011E4F0, 0x0052709D);  // 00527098 call 0x0011E4F0
    c.ecx = R32(0x921DBCu);  // 0052709D mov ecx, [0x00921DBC]
    c.eax = R32(c.ecx + 0x890u);  // 005270A3 mov eax, [ecx+0x890]
    c.esp = c.esp + 0x1Cu;  // 005270A9 add esp, 0x1C
    c.edx = 0u;  // 005270AC xor edx, edx
    c.esi = c.esi + 1u;  // 005270AE inc esi
    SetLow8(c.edx, (int32_t(c.esi) < int32_t(c.eax)) ? 1u : 0u);  // 005270B1 setl dl
    c.eax = c.edx;  // 005270B4 mov eax, edx
    if (c.eax != 0) goto loc_00527030;  // 005270B8 jnz 0x00527030
    Push(c, 0x801D0Cu);  // 005270BE push 0x801D0C
    c.ecx = c.esp + 0x2Cu;  // 005270C3 lea ecx, [esp+0x2C]
    CallAt(c, 0x0011EB50, 0x005270CC);  // 005270C7 call 0x0011EB50
    c.eax = R32(0x921DBCu);  // 005270CC mov eax, [0x00921DBC]
    c.eax = R32(c.eax + 0x880u);  // 005270D1 mov eax, [eax+0x880]
    Push(c, 0x0u);  // 005270D7 push 0x00
    Push(c, 0xF7458E42u);  // 005270D9 push 0xF7458E42
    c.ecx = c.esp + 0x30u;  // 005270DE lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 005270E2 push ecx
    Push(c, c.eax);  // 005270E3 push eax
    W32(c.esp + 0x58u, 0xBu);  // 005270E4 mov dword ptr [esp+0x58], 0x0B
    CallAt(c, R32(0x92220Cu), 0x005270F2);  // 005270EC call [0x0092220C]
    c.edi = c.edi | 0xFFFFFFFFu;  // 005270F2 or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x10u;  // 005270F5 add esp, 0x10
    c.ecx = c.esp + 0x28u;  // 005270F8 lea ecx, [esp+0x28]
    W32(c.esp + 0x48u, c.edi);  // 005270FC mov [esp+0x48], edi
    CallAt(c, 0x0011D640, 0x00527105);  // 00527100 call 0x0011D640
    Push(c, 0x800120u);  // 00527105 push 0x800120
    c.ecx = c.esp + 0x2Cu;  // 0052710A lea ecx, [esp+0x2C]
    CallAt(c, 0x0011EB50, 0x00527113);  // 0052710E call 0x0011EB50
    Push(c, 0x0u);  // 00527113 push 0x00
    Push(c, 0x0u);  // 00527115 push 0x00
    Push(c, 0x0u);  // 00527117 push 0x00
    c.edx = c.esp + 0x34u;  // 00527119 lea edx, [esp+0x34]
    Push(c, 0xD786B4Cu);  // 0052711D push 0xD786B4C
    Push(c, c.edx);  // 00527122 push edx
    W32(c.esp + 0x5Cu, 0xCu);  // 00527123 mov dword ptr [esp+0x5C], 0x0C
    CallAt(c, R32(0x9221C4u), 0x00527131);  // 0052712B call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00527131 add esp, 0x14
    c.ecx = c.esp + 0x28u;  // 00527134 lea ecx, [esp+0x28]
    c.esi = c.eax;  // 00527138 mov esi, eax
    W32(c.esp + 0x48u, c.edi);  // 0052713A mov [esp+0x48], edi
    CallAt(c, 0x0011D640, 0x00527143);  // 0052713E call 0x0011D640
    Push(c, 0xCu);  // 00527143 push 0x0C
    CallAt(c, R32(0x922928u), 0x0052714B);  // 00527145 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0052714B add esp, 0x04
    if (c.eax != 0) {  // 00527150 jz 0x00527164
        W32(c.eax, 0x7F5BA0u);  // 00527152 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x500850u);  // 00527158 mov dword ptr [eax+0x04], 0x500850
        W32(c.eax + 0x8u, c.esi);  // 0052715F mov [eax+0x08], esi
        goto loc_00527166;  // 00527162 jmp 0x00527166
    }
    c.eax = 0u;  // 00527164 xor eax, eax
loc_00527166:
    Push(c, 0x0u);  // 00527166 push 0x00
    Push(c, c.eax);  // 00527168 push eax
    Push(c, c.esi);  // 00527169 push esi
    Push(c, 0x0u);  // 0052716A push 0x00
    Push(c, 0x0u);  // 0052716C push 0x00
    Push(c, 0x0u);  // 0052716E push 0x00
    CallAt(c, R32(0x92216Cu), 0x00527176);  // 00527170 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00527176 add esp, 0x18
    Push(c, 0x800150u);  // 00527179 push 0x800150
    c.ecx = c.esp + 0x20u;  // 0052717E lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x00527187);  // 00527182 call 0x0011EB50
    Push(c, 0x0u);  // 00527187 push 0x00
    Push(c, 0x0u);  // 00527189 push 0x00
    Push(c, 0x0u);  // 0052718B push 0x00
    c.eax = c.esp + 0x28u;  // 0052718D lea eax, [esp+0x28]
    Push(c, 0xD786B4Cu);  // 00527191 push 0xD786B4C
    Push(c, c.eax);  // 00527196 push eax
    W32(c.esp + 0x5Cu, 0xDu);  // 00527197 mov dword ptr [esp+0x5C], 0x0D
    CallAt(c, R32(0x9221C4u), 0x005271A5);  // 0052719F call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005271A5 add esp, 0x14
    c.ecx = c.esp + 0x1Cu;  // 005271A8 lea ecx, [esp+0x1C]
    c.esi = c.eax;  // 005271AC mov esi, eax
    W32(c.esp + 0x48u, c.edi);  // 005271AE mov [esp+0x48], edi
    CallAt(c, 0x0011D640, 0x005271B7);  // 005271B2 call 0x0011D640
    Push(c, c.esi);  // 005271B7 push esi
    CallAt(c, R32(0x9228B0u), 0x005271BE);  // 005271B8 call [0x009228B0]
    c.esp = c.esp + 0x4u;  // 005271BE add esp, 0x04
    Push(c, 0x7FA26Cu);  // 005271C1 push 0x7FA26C
    Push(c, c.ecx);  // 005271C6 push ecx
    c.eax = c.esp;  // 005271C7 mov eax, esp
    W32(c.esp + 0x44u, c.esp);  // 005271C9 mov [esp+0x44], esp
    W32(c.eax, c.esi);  // 005271CD mov [eax], esi
    CallAt(c, 0x0012CF80, 0x005271D4);  // 005271CF call 0x0012CF80
    c.esp = c.esp + 0x4u;  // 005271D4 add esp, 0x04
    c.ecx = c.eax;  // 005271D7 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x005271DE);  // 005271D9 call 0x0011DD20
    Push(c, c.ecx);  // 005271DE push ecx
    c.eax = c.esp;  // 005271DF mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 005271E1 mov [esp+0x40], esp
    W32(c.eax, c.esi);  // 005271E5 mov [eax], esi
    CallAt(c, 0x0012CF80, 0x005271EC);  // 005271E7 call 0x0012CF80
    Push(c, 0x0u);  // 005271EC push 0x00
    Push(c, c.eax);  // 005271EE push eax
    Push(c, c.esi);  // 005271EF push esi
    CallAt(c, R32(0x922548u), 0x005271F6);  // 005271F0 call [0x00922548]
    c.eax = R32(0x921DBCu);  // 005271F6 mov eax, [0x00921DBC]
    c.esp = c.esp + 0x10u;  // 005271FB add esp, 0x10
    if (c.eax != 0) {  // 00527200 jz 0x00527207
        c.eax = c.eax + 0x4u;  // 00527202 add eax, 0x04
        goto loc_00527209;  // 00527205 jmp 0x00527209
    }
    c.eax = 0u;  // 00527207 xor eax, eax
loc_00527209:
    c.edx = R32(c.eax);  // 00527209 mov edx, [eax]
    Push(c, c.ecx);  // 0052720B push ecx
    c.ecx = c.esp;  // 0052720C mov ecx, esp
    W32(c.esp + 0x40u, c.esp);  // 0052720E mov [esp+0x40], esp
    W32(c.ecx, c.edx);  // 00527212 mov [ecx], edx
    CallAt(c, 0x004EE9D0, 0x00527219);  // 00527214 call 0x004EE9D0
    c.ecx = R32(c.esp + 0x44u);  // 00527219 mov ecx, [esp+0x44]
    c.esp = c.esp + 0x4u;  // 0052721D add esp, 0x04
    c.edi = Pop(c);  // 00527220 pop edi
    c.esi = Pop(c);  // 00527221 pop esi
    c.ebp = Pop(c);  // 00527222 pop ebp
    W32(c.fs_base, c.ecx);  // 00527223 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0052722A pop ebx
    c.esp = c.esp + 0x3Cu;  // 0052722B add esp, 0x3C
    return Ret(c);  // 0052722E ret
}

// BroLvl_kasserine_pass_Event6Snipers (005284C0): calls Scr_GetEntArray ("e6_german_snipers"), DynArray_Resize, the script interface's GScr_IsAlive, DynArray_Resize ("e6_german_snipers"), the script interface's ScrEnt_SetTargetname, BroLvl_kasserine_pass_RunOn_5158C0 ("e6_german_snipers"), the script interface's GScr_GetEntArray ("e6_sniper_kill_player"), the script interface's GScr_Delete, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Free; sets to 1 the byte +0x3C of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_kasserine_pass_Event6Snipers(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 005284C0 push 0xFFFFFFFF
    Push(c, 0x348ED9u);  // 005284C2 push 0x348ED9
    c.eax = R32(c.fs_base);  // 005284C7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005284CD push eax
    W32(c.fs_base, c.esp);  // 005284CE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 005284D5 sub esp, 0x14
    Push(c, c.ebx);  // 005284D8 push ebx
    Push(c, c.ebp);  // 005284D9 push ebp
    c.ebx = 0u;  // 005284DA xor ebx, ebx
    Push(c, c.esi);  // 005284DC push esi
    Push(c, c.edi);  // 005284DD push edi
    W32(c.esp + 0x18u, c.ebx);  // 005284DE mov [esp+0x18], ebx
    W32(c.esp + 0x1Cu, c.ebx);  // 005284E2 mov [esp+0x1C], ebx
    W32(c.esp + 0x20u, c.ebx);  // 005284E6 mov [esp+0x20], ebx
    Push(c, 0x8021DCu);  // 005284EA push 0x8021DC
    c.ecx = c.esp + 0x14u;  // 005284EF lea ecx, [esp+0x14]
    W32(c.esp + 0x30u, c.ebx);  // 005284F3 mov [esp+0x30], ebx
    CallAt(c, 0x0011EB50, 0x005284FC);  // 005284F7 call 0x0011EB50
    Push(c, c.ebx);  // 005284FC push ebx
    c.ecx = c.esp + 0x1Cu;  // 005284FD lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00528501 push ecx
    c.eax = 0x2D36ED4Eu;  // 00528502 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 00528507 push eax
    c.edx = c.esp + 0x1Cu;  // 00528508 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0052850C push edx
    W8(c.esp + 0x3Cu, uint8_t(0x1u));  // 0052850D mov byte ptr [esp+0x3C], 0x01
    CallAt(c, 0x0011F5D0, 0x00528517);  // 00528512 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 00528517 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 0052851A lea ecx, [esp+0x10]
    W8(c.esp + 0x2Cu, uint8_t((c.ebx & 0xFF)));  // 0052851E mov byte ptr [esp+0x2C], bl
    CallAt(c, 0x0011D640, 0x00528527);  // 00528522 call 0x0011D640
    c.ecx = R32(c.esp + 0x20u);  // 00528527 mov ecx, [esp+0x20]
    c.eax = 0u;  // 0052852B xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 0052852F setnle al
    if (c.eax == c.ebx) goto loc_005285F1;  // 00528534 jz 0x005285F1
    c.edi = 0u;  // 0052853A xor edi, edi
    c.esi = 0x1u;  // 0052853C mov esi, 0x01
loc_00528541:
    c.ebp = c.esi - 0x1u;  // 00528541 lea ebp, [esi-0x01]
    if (c.ebp < c.ecx) {  // 00528546 jnb 0x00528550
        c.eax = R32(c.esp + 0x18u);  // 00528548 mov eax, [esp+0x18]
        c.eax = c.eax + c.edi;  // 0052854C add eax, edi
        goto loc_00528565;  // 0052854E jmp 0x00528565
    }
    c.ecx = c.esi + 0x3u;  // 00528550 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 00528553 push ecx
    Push(c, c.esi);  // 00528554 push esi
    c.ecx = c.esp + 0x20u;  // 00528555 lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x0052855E);  // 00528559 call 0x00015A90
    c.edx = R32(c.esp + 0x18u);  // 0052855E mov edx, [esp+0x18]
    c.eax = c.edi + c.edx * 1;  // 00528562 lea eax, [edi+edx*1]
loc_00528565:
    c.eax = R32(c.eax);  // 00528565 mov eax, [eax]
    Push(c, c.eax);  // 00528567 push eax
    CallAt(c, R32(0x922210u), 0x0052856E);  // 00528568 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 0052856E add esp, 0x04
    if (c.eax == 0) goto loc_005285D7;  // 00528573 jz 0x005285D7
    Push(c, 0x8021DCu);  // 00528575 push 0x8021DC
    c.ecx = c.esp + 0x14u;  // 0052857A lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00528583);  // 0052857E call 0x0011EB50
    ua = c.ebp; ub = R32(c.esp + 0x20u);
    W8(c.esp + 0x2Cu, uint8_t(0x2u));  // 00528587 mov byte ptr [esp+0x2C], 0x02
    if (ua < ub) {  // 0052858C jnb 0x00528597
        c.eax = R32(c.esp + 0x18u);  // 0052858E mov eax, [esp+0x18]
        c.ebp = c.edi + c.eax * 1;  // 00528592 lea ebp, [edi+eax*1]
        goto loc_005285AC;  // 00528595 jmp 0x005285AC
    }
    c.ecx = c.esi + 0x3u;  // 00528597 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 0052859A push ecx
    Push(c, c.esi);  // 0052859B push esi
    c.ecx = c.esp + 0x20u;  // 0052859C lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x005285A5);  // 005285A0 call 0x00015A90
    c.edx = R32(c.esp + 0x18u);  // 005285A5 mov edx, [esp+0x18]
    c.ebp = c.edi + c.edx * 1;  // 005285A9 lea ebp, [edi+edx*1]
loc_005285AC:
    Push(c, c.ecx);  // 005285AC push ecx
    c.eax = c.esp + 0x14u;  // 005285AD lea eax, [esp+0x14]
    c.ecx = c.esp;  // 005285B1 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 005285B3 mov [esp+0x18], esp
    Push(c, c.eax);  // 005285B7 push eax
    CallAt(c, 0x0011D5E0, 0x005285BD);  // 005285B8 call 0x0011D5E0
    c.ecx = R32(c.ebp);  // 005285BD mov ecx, [ebp]
    Push(c, c.ecx);  // 005285C0 push ecx
    CallAt(c, R32(0x922B54u), 0x005285C7);  // 005285C1 call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 005285C7 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 005285CA lea ecx, [esp+0x10]
    W8(c.esp + 0x2Cu, uint8_t((c.ebx & 0xFF)));  // 005285CE mov byte ptr [esp+0x2C], bl
    CallAt(c, 0x0011D640, 0x005285D7);  // 005285D2 call 0x0011D640
loc_005285D7:
    c.ecx = R32(c.esp + 0x20u);  // 005285D7 mov ecx, [esp+0x20]
    c.esi = c.esi + 1u;  // 005285DB inc esi
    c.eax = 0u;  // 005285DC xor eax, eax
    c.edi = c.edi + 0x4u;  // 005285DE add edi, 0x04
    c.edx = c.esi - 0x1u;  // 005285E1 lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ecx)) ? 1u : 0u);  // 005285E6 setl al
    if (c.eax != c.ebx) goto loc_00528541;  // 005285EB jnz 0x00528541
loc_005285F1:
    c.eax = R32(0x921DBCu);  // 005285F1 mov eax, [0x00921DBC]
    if (c.eax != c.ebx) {  // 005285F8 jz 0x005285FF
        c.esi = c.eax + 0x4u;  // 005285FA lea esi, [eax+0x04]
        goto loc_00528601;  // 005285FD jmp 0x00528601
    }
    c.esi = 0u;  // 005285FF xor esi, esi
loc_00528601:
    c.eax = R32(0x922EC0u);  // 00528601 mov eax, [0x00922EC0]
    Push(c, c.eax);  // 00528606 push eax
    Push(c, c.ecx);  // 00528607 push ecx
    c.ecx = c.esp;  // 00528608 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0052860A mov [esp+0x1C], esp
    Push(c, 0x8021DCu);  // 0052860E push 0x8021DC
    CallAt(c, 0x0011EB50, 0x00528618);  // 00528613 call 0x0011EB50
    Push(c, c.ecx);  // 00528618 push ecx
    c.ecx = R32(c.esi);  // 00528619 mov ecx, [esi]
    c.eax = c.esp;  // 0052861B mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0052861D mov [esp+0x20], esp
    W32(c.eax, c.ecx);  // 00528621 mov [eax], ecx
    CallAt(c, 0x005158C0, 0x00528628);  // 00528623 call 0x005158C0
    c.esp = c.esp + 0xCu;  // 00528628 add esp, 0x0C
    Push(c, 0x800E80u);  // 0052862B push 0x800E80
    c.ecx = c.esp + 0x14u;  // 00528630 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00528639);  // 00528634 call 0x0011EB50
    Push(c, c.ebx);  // 00528639 push ebx
    Push(c, c.ebx);  // 0052863A push ebx
    Push(c, c.ebx);  // 0052863B push ebx
    c.edx = c.esp + 0x1Cu;  // 0052863C lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00528640 push 0xD786B4C
    Push(c, c.edx);  // 00528645 push edx
    W8(c.esp + 0x40u, uint8_t(0x3u));  // 00528646 mov byte ptr [esp+0x40], 0x03
    CallAt(c, R32(0x9221C4u), 0x00528651);  // 0052864B call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00528651 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00528654 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 00528658 mov esi, eax
    W8(c.esp + 0x2Cu, uint8_t((c.ebx & 0xFF)));  // 0052865A mov byte ptr [esp+0x2C], bl
    CallAt(c, 0x0011D640, 0x00528663);  // 0052865E call 0x0011D640
    Push(c, c.esi);  // 00528663 push esi
    CallAt(c, R32(0x922540u), 0x0052866A);  // 00528664 call [0x00922540]
    c.eax = R32(0x921DBCu);  // 0052866A mov eax, [0x00921DBC]
    c.esp = c.esp + 0x4u;  // 0052866F add esp, 0x04
    if (c.eax != c.ebx) {  // 00528674 jz 0x0052867B
        c.eax = c.eax + 0x4u;  // 00528676 add eax, 0x04
        goto loc_0052867D;  // 00528679 jmp 0x0052867D
    }
    c.eax = 0u;  // 0052867B xor eax, eax
loc_0052867D:
    c.esi = R32(c.eax);  // 0052867D mov esi, [eax]
    Push(c, 0xCu);  // 0052867F push 0x0C
    CallAt(c, R32(0x922928u), 0x00528687);  // 00528681 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00528687 add esp, 0x04
    if (c.eax != c.ebx) {  // 0052868C jz 0x005286A0
        W32(c.eax, 0x7F5BA0u);  // 0052868E mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x527DD0u);  // 00528694 mov dword ptr [eax+0x04], 0x527DD0
        W32(c.eax + 0x8u, c.esi);  // 0052869B mov [eax+0x08], esi
        goto loc_005286A2;  // 0052869E jmp 0x005286A2
    }
    c.eax = 0u;  // 005286A0 xor eax, eax
loc_005286A2:
    Push(c, c.ebx);  // 005286A2 push ebx
    Push(c, c.eax);  // 005286A3 push eax
    Push(c, c.esi);  // 005286A4 push esi
    Push(c, c.ebx);  // 005286A5 push ebx
    Push(c, c.ebx);  // 005286A6 push ebx
    Push(c, c.ebx);  // 005286A7 push ebx
    CallAt(c, R32(0x92216Cu), 0x005286AE);  // 005286A8 call [0x0092216C]
    c.eax = R32(c.esp + 0x30u);  // 005286AE mov eax, [esp+0x30]
    c.esp = c.esp + 0x18u;  // 005286B2 add esp, 0x18
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x2Cu, 0xFFFFFFFFu);  // 005286B7 mov dword ptr [esp+0x2C], 0xFFFFFFFF
    if (ua != ub) {  // 005286BF jz 0x005286CA
        Push(c, c.eax);  // 005286C1 push eax
        CallAt(c, 0x002F5E10, 0x005286C7);  // 005286C2 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 005286C7 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x24u);  // 005286CA mov ecx, [esp+0x24]
    c.edi = Pop(c);  // 005286CE pop edi
    c.esi = Pop(c);  // 005286CF pop esi
    c.ebp = Pop(c);  // 005286D0 pop ebp
    W32(c.fs_base, c.ecx);  // 005286D1 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005286D8 pop ebx
    c.esp = c.esp + 0x20u;  // 005286D9 add esp, 0x20
    return Ret(c);  // 005286DC ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(004ED870) { decomp::BroLvl_kasspass_GetOrigin_Spawn_script_origin(ctx); }
DECOMP_FUNC(004F29E0) { decomp::BroLvl_kasspass_EndOn_GetOrigin(ctx); }
DECOMP_FUNC(004FAE39) { decomp::BroLvl_kasspass_GetAI_RandomInt_axis(ctx); }
DECOMP_FUNC(004FC1D0) { decomp::BroLvl_kasserine_pass_SpawnLevelJeep(ctx); }
DECOMP_FUNC(004FE3F0) { decomp::BroLvl_kasspass_Wait_DynArray_Resize4_PROLOGUE_e1_drive_explosion(ctx); }
DECOMP_FUNC(005037E0) { decomp::BroLvl_kasserine_pass_SniperFire(ctx); }
DECOMP_FUNC(00506140) { decomp::BroLvl_kasserine_pass_SpawnTierGuys(ctx); }
DECOMP_FUNC(00506460) { decomp::BroLvl_kasspass_GetAI_DynArray_Resize_axis(ctx); }
DECOMP_FUNC(00509920) { decomp::BroLvl_kasserine_pass_Event5PanzerTargets(ctx); }
DECOMP_FUNC(0050CD99) { decomp::BroLvl_kasspass_DynArray_Resize_GetHealth_artillery_generic(ctx); }
DECOMP_FUNC(0050D290) { decomp::BroLvl_kasserine_pass_DestroyTanksPanzerschreckDone(ctx); }
DECOMP_FUNC(0050F4A0) { decomp::BroLvl_kasserine_pass_JeepPassengerUntilEnd(ctx); }
DECOMP_FUNC(0050F760) { decomp::BroLvl_kasserine_pass_JeepPassengerUntilEnd_KASSPASS_50F760(ctx); }
DECOMP_FUNC(0050FA20) { decomp::BroLvl_kasserine_pass_JeepPassengerUntilEnd_KASSPASS_50FA20(ctx); }
DECOMP_FUNC(00524F80) { decomp::BroLvl_kasserine_pass_Event1JeepReturn(ctx); }
DECOMP_FUNC(00527027) { decomp::BroLvl_kasspass_DynArray_Resize_ScrIface_Alloc_KPA_E02L01_HAW_ManThatGun(ctx); }
DECOMP_FUNC(005284C0) { decomp::BroLvl_kasserine_pass_Event6Snipers(ctx); }
