// qcommon/qcommon_fs: functions written register for register, with the calls, the stack and the registers as the game leaves them.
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

// fstp dword [a]: st0 stored as a float and popped
inline void FstpF(X86Context& c, uint32_t a) {
    kernel::G<float>(a) = float(ST(c, 0));
    x87_pop(c);
}

inline X86Xmm& M128(uint32_t a) { return kernel::G<X86Xmm>(a); }

// Pak_SetCellMeshesForZone (00290FE0)
// Pak_ReleaseCellMeshesForZone / Pak_LoadCellMeshesForZone: every search zone list of the pak (from +0x1cc, each
// list at +4 by its number, the next number at the list's +0x3c, -1 ends) walked, and for each zone (list +0x10
// count, +0x14 addresses) whose record (+0x24) has the zone id at +0x28, each of its cell meshes (+0x30 count, +0x34
// addresses) has its mesh (+0x20) passed to 0x240750 with the flag (1 release, 0 load). eax and ecx -1, edx
// the last list number (as it came when there was none)
void Pak_SetCellMeshesForZone(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 00290FE0 push ecx
    c.ecx = R32(c.esp + 0x8u);  // 00290FE1 mov ecx, [esp+0x08]
    c.eax = R32(c.ecx + 0x1CCu);  // 00290FE5 mov eax, [ecx+0x1CC]
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp, c.eax);  // 00290FEE mov [esp], eax
    if (ua == ub) goto loc_0029107E;  // 00290FF1 jz 0x0029107E
    Push(c, c.ebx);  // 00290FF7 push ebx
    Push(c, c.ebp);  // 00290FF8 push ebp
    Push(c, c.esi);  // 00290FF9 push esi
    Push(c, c.edi);  // 00290FFA push edi
    goto loc_00291000;  // 00290FFB jmp 0x00291000
loc_00291000:
    c.eax = R32(c.esp + 0x10u);  // 00291000 mov eax, [esp+0x10]
    c.ebx = R32(c.ecx + c.eax * 4 + 0x4u);  // 00291004 mov ebx, [ecx+eax*4+0x04]
    c.eax = R32(c.ebx + 0x10u);  // 00291008 mov eax, [ebx+0x10]
    c.ebp = 0u;  // 0029100B xor ebp, ebp
    if (int32_t(c.eax) == 0) goto loc_00291066;  // 0029100F jbe 0x00291066
loc_00291011:
    ua = c.ebp; ub = R32(c.ebx + 0x10u);
    c.eax = c.ebp;  // 00291014 mov eax, ebp
    if (ua >= ub) {  // 00291016 jb 0x0029101A
        c.eax = 0u;  // 00291018 xor eax, eax
    }
    c.ecx = R32(c.ebx + 0x14u);  // 0029101A mov ecx, [ebx+0x14]
    c.esi = R32(c.ecx + c.eax * 4);  // 0029101D mov esi, [ecx+eax*4]
    c.edx = R32(c.esi + 0x24u);  // 00291020 mov edx, [esi+0x24]
    c.eax = R32(c.esp + 0x1Cu);  // 00291023 mov eax, [esp+0x1C]
    if (R32(c.edx + 0x28u) != c.eax) goto loc_0029105A;  // 0029102A jnz 0x0029105A
    c.eax = R32(c.esi + 0x30u);  // 0029102C mov eax, [esi+0x30]
    c.edi = 0u;  // 0029102F xor edi, edi
    if (int32_t(c.eax) == 0) goto loc_0029105A;  // 00291033 jbe 0x0029105A
loc_00291035:
    ua = c.edi; ub = R32(c.esi + 0x30u);
    c.eax = c.edi;  // 00291038 mov eax, edi
    if (ua >= ub) {  // 0029103A jb 0x0029103E
        c.eax = 0u;  // 0029103C xor eax, eax
    }
    c.ecx = R32(c.esi + 0x34u);  // 0029103E mov ecx, [esi+0x34]
    c.edx = R32(c.ecx + c.eax * 4);  // 00291041 mov edx, [ecx+eax*4]
    c.eax = R32(c.edx + 0x20u);  // 00291044 mov eax, [edx+0x20]
    Push(c, 0x1u);  // 00291047 push 0x01
    Push(c, c.eax);  // 00291049 push eax
    CallAt(c, 0x00240750, 0x0029104F);  // 0029104A call 0x00240750
    c.eax = R32(c.esi + 0x30u);  // 0029104F mov eax, [esi+0x30]
    c.esp = c.esp + 0x8u;  // 00291052 add esp, 0x08
    c.edi = c.edi + 1u;  // 00291055 inc edi
    if (c.edi < c.eax) goto loc_00291035;  // 00291058 jb 0x00291035
loc_0029105A:
    c.eax = R32(c.ebx + 0x10u);  // 0029105A mov eax, [ebx+0x10]
    c.ebp = c.ebp + 1u;  // 0029105D inc ebp
    if (c.ebp < c.eax) goto loc_00291011;  // 00291060 jb 0x00291011
    c.ecx = R32(c.esp + 0x18u);  // 00291062 mov ecx, [esp+0x18]
loc_00291066:
    c.edx = R32(c.esp + 0x10u);  // 00291066 mov edx, [esp+0x10]
    c.eax = R32(c.ecx + c.edx * 4 + 0x4u);  // 0029106A mov eax, [ecx+edx*4+0x04]
    c.eax = R32(c.eax + 0x3Cu);  // 0029106E mov eax, [eax+0x3C]
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x10u, c.eax);  // 00291074 mov [esp+0x10], eax
    if (ua != ub) goto loc_00291000;  // 00291078 jnz 0x00291000
    c.edi = Pop(c);  // 0029107A pop edi
    c.esi = Pop(c);  // 0029107B pop esi
    c.ebp = Pop(c);  // 0029107C pop ebp
    c.ebx = Pop(c);  // 0029107D pop ebx
loc_0029107E:
    c.ecx = Pop(c);  // 0029107E pop ecx
    return Ret(c, 0x8);  // 0029107F ret 0x08
}

// Pak_SetCellMeshesForZone_00291090 (00291090)
// Pak_ReleaseCellMeshesForZone / Pak_LoadCellMeshesForZone: every search zone list of the pak (from +0x1cc, each
// list at +4 by its number, the next number at the list's +0x3c, -1 ends) walked, and for each zone (list +0x10
// count, +0x14 addresses) whose record (+0x24) has the zone id at +0x28, each of its cell meshes (+0x30 count, +0x34
// addresses) has its mesh (+0x20) passed to 0x240750 with the flag (1 release, 0 load). eax and ecx -1, edx
// the last list number (as it came when there was none)
void Pak_SetCellMeshesForZone_00291090(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 00291090 push ecx
    c.ecx = R32(c.esp + 0x8u);  // 00291091 mov ecx, [esp+0x08]
    c.eax = R32(c.ecx + 0x1CCu);  // 00291095 mov eax, [ecx+0x1CC]
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp, c.eax);  // 0029109E mov [esp], eax
    if (ua == ub) goto loc_0029112E;  // 002910A1 jz 0x0029112E
    Push(c, c.ebx);  // 002910A7 push ebx
    Push(c, c.ebp);  // 002910A8 push ebp
    Push(c, c.esi);  // 002910A9 push esi
    Push(c, c.edi);  // 002910AA push edi
    goto loc_002910B0;  // 002910AB jmp 0x002910B0
loc_002910B0:
    c.eax = R32(c.esp + 0x10u);  // 002910B0 mov eax, [esp+0x10]
    c.ebx = R32(c.ecx + c.eax * 4 + 0x4u);  // 002910B4 mov ebx, [ecx+eax*4+0x04]
    c.eax = R32(c.ebx + 0x10u);  // 002910B8 mov eax, [ebx+0x10]
    c.ebp = 0u;  // 002910BB xor ebp, ebp
    if (int32_t(c.eax) == 0) goto loc_00291116;  // 002910BF jbe 0x00291116
loc_002910C1:
    ua = c.ebp; ub = R32(c.ebx + 0x10u);
    c.eax = c.ebp;  // 002910C4 mov eax, ebp
    if (ua >= ub) {  // 002910C6 jb 0x002910CA
        c.eax = 0u;  // 002910C8 xor eax, eax
    }
    c.ecx = R32(c.ebx + 0x14u);  // 002910CA mov ecx, [ebx+0x14]
    c.esi = R32(c.ecx + c.eax * 4);  // 002910CD mov esi, [ecx+eax*4]
    c.edx = R32(c.esi + 0x24u);  // 002910D0 mov edx, [esi+0x24]
    c.eax = R32(c.esp + 0x1Cu);  // 002910D3 mov eax, [esp+0x1C]
    if (R32(c.edx + 0x28u) != c.eax) goto loc_0029110A;  // 002910DA jnz 0x0029110A
    c.eax = R32(c.esi + 0x30u);  // 002910DC mov eax, [esi+0x30]
    c.edi = 0u;  // 002910DF xor edi, edi
    if (int32_t(c.eax) == 0) goto loc_0029110A;  // 002910E3 jbe 0x0029110A
loc_002910E5:
    ua = c.edi; ub = R32(c.esi + 0x30u);
    c.eax = c.edi;  // 002910E8 mov eax, edi
    if (ua >= ub) {  // 002910EA jb 0x002910EE
        c.eax = 0u;  // 002910EC xor eax, eax
    }
    c.ecx = R32(c.esi + 0x34u);  // 002910EE mov ecx, [esi+0x34]
    c.edx = R32(c.ecx + c.eax * 4);  // 002910F1 mov edx, [ecx+eax*4]
    c.eax = R32(c.edx + 0x20u);  // 002910F4 mov eax, [edx+0x20]
    Push(c, 0x0u);  // 002910F7 push 0x00
    Push(c, c.eax);  // 002910F9 push eax
    CallAt(c, 0x00240750, 0x002910FF);  // 002910FA call 0x00240750
    c.eax = R32(c.esi + 0x30u);  // 002910FF mov eax, [esi+0x30]
    c.esp = c.esp + 0x8u;  // 00291102 add esp, 0x08
    c.edi = c.edi + 1u;  // 00291105 inc edi
    if (c.edi < c.eax) goto loc_002910E5;  // 00291108 jb 0x002910E5
loc_0029110A:
    c.eax = R32(c.ebx + 0x10u);  // 0029110A mov eax, [ebx+0x10]
    c.ebp = c.ebp + 1u;  // 0029110D inc ebp
    if (c.ebp < c.eax) goto loc_002910C1;  // 00291110 jb 0x002910C1
    c.ecx = R32(c.esp + 0x18u);  // 00291112 mov ecx, [esp+0x18]
loc_00291116:
    c.edx = R32(c.esp + 0x10u);  // 00291116 mov edx, [esp+0x10]
    c.eax = R32(c.ecx + c.edx * 4 + 0x4u);  // 0029111A mov eax, [ecx+edx*4+0x04]
    c.eax = R32(c.eax + 0x3Cu);  // 0029111E mov eax, [eax+0x3C]
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x10u, c.eax);  // 00291124 mov [esp+0x10], eax
    if (ua != ub) goto loc_002910B0;  // 00291128 jnz 0x002910B0
    c.edi = Pop(c);  // 0029112A pop edi
    c.esi = Pop(c);  // 0029112B pop esi
    c.ebp = Pop(c);  // 0029112C pop ebp
    c.ebx = Pop(c);  // 0029112D pop ebx
loc_0029112E:
    c.ecx = Pop(c);  // 0029112E pop ecx
    return Ret(c, 0x8);  // 0029112F ret 0x08
}

// Com_SafeMode (002999E0)
// Com_SafeMode: whether a console line's command is "safe" or "cvar_restart" (that line then emptied, 1 returned),
// else the default. ecx and edx as the game leaves them
void Com_SafeMode(X86Context& c) {
    c.eax = R32(0x9403E0u);  // 002999E0 mov eax, [0x009403E0]
    Push(c, c.esi);  // 002999E5 push esi
    c.esi = 0u;  // 002999E6 xor esi, esi
    if (int32_t(c.eax) <= 0) goto loc_00299A6C;  // 002999EA jle 0x00299A6C
loc_002999F0:
    c.eax = R32(c.esi * 4 + 0x93FCF8u);  // 002999F0 mov eax, [esi*4+0x93FCF8]
    Push(c, 0x0u);  // 002999F7 push 0x00
    CallAt(c, 0x002AA8B0, 0x002999FE);  // 002999F9 call 0x002AA8B0
    c.eax = R32(0x934248u);  // 002999FE mov eax, [0x00934248]
    c.esp = c.esp + 0x4u;  // 00299A03 add esp, 0x04
    if (int32_t(c.eax) == 0) {  // 00299A08 jnbe 0x00299A11
        c.eax = 0x82DFEBu;  // 00299A0A mov eax, 0x82DFEB
        goto loc_00299A1A;  // 00299A0F jmp 0x00299A1A
    }
    c.eax = R32(0x92DF90u);  // 00299A11 mov eax, [0x0092DF90]
    if (c.eax == 0) goto loc_00299A36;  // 00299A18 jz 0x00299A36
loc_00299A1A:
    Push(c, 0x1869Fu);  // 00299A1A push 0x1869F
    Push(c, 0x837D84u);  // 00299A1F push 0x837D84
    Push(c, c.eax);  // 00299A24 push eax
    CallAt(c, 0x000441C0, 0x00299A2A);  // 00299A25 call 0x000441C0
    c.esp = c.esp + 0xCu;  // 00299A2A add esp, 0x0C
    if (c.eax == 0) goto loc_00299A73;  // 00299A2F jz 0x00299A73
    c.eax = R32(0x92DF90u);  // 00299A31 mov eax, [0x0092DF90]
loc_00299A36:
    c.ecx = R32(0x934248u);  // 00299A36 mov ecx, [0x00934248]
    if (int32_t(c.ecx) == 0) {  // 00299A3E jnbe 0x00299A47
        c.eax = 0x82DFEBu;  // 00299A40 mov eax, 0x82DFEB
        goto loc_00299A4B;  // 00299A45 jmp 0x00299A4B
    }
    if (c.eax == 0) goto loc_00299A62;  // 00299A49 jz 0x00299A62
loc_00299A4B:
    Push(c, 0x1869Fu);  // 00299A4B push 0x1869F
    Push(c, 0x837D74u);  // 00299A50 push 0x837D74
    Push(c, c.eax);  // 00299A55 push eax
    CallAt(c, 0x000441C0, 0x00299A5B);  // 00299A56 call 0x000441C0
    c.esp = c.esp + 0xCu;  // 00299A5B add esp, 0x0C
    if (c.eax == 0) goto loc_00299A73;  // 00299A60 jz 0x00299A73
loc_00299A62:
    c.eax = R32(0x9403E0u);  // 00299A62 mov eax, [0x009403E0]
    c.esi = c.esi + 1u;  // 00299A67 inc esi
    if (int32_t(c.esi) < int32_t(c.eax)) goto loc_002999F0;  // 00299A6A jl 0x002999F0
loc_00299A6C:
    c.eax = R32(0x95F594u);  // 00299A6C mov eax, [0x0095F594]
    c.esi = Pop(c);  // 00299A71 pop esi
    return Ret(c);  // 00299A72 ret
loc_00299A73:
    c.eax = R32(c.esi * 4 + 0x93FCF8u);  // 00299A73 mov eax, [esi*4+0x93FCF8]
    W8(c.eax, uint8_t(0x0u));  // 00299A7A mov byte ptr [eax], 0x00
    c.eax = 0x1u;  // 00299A7D mov eax, 0x01
    c.esi = Pop(c);  // 00299A82 pop esi
    return Ret(c);  // 00299A83 ret
}

// AnglesNormalize180 (0029A060)
// AnglesNormalize180: out = a - b by component (edi a, esi b), each wrapped into [-180, 180]; the last raw
// difference kept in out's stack slot. ecx b's last word, edx a's last word
void AnglesNormalize180(X86Context& c) {
    double da = 0, db = 0;
    Push(c, c.ecx);  // 0029A060 push ecx
    c.ecx = R32(c.edi);  // 0029A061 mov ecx, [edi]
    c.eax = R32(c.esi);  // 0029A063 mov eax, [esi]
    Push(c, c.ebx);  // 0029A065 push ebx
    c.ebx = R32(c.esp + 0xCu);  // 0029A066 mov ebx, [esp+0x0C]
    W32(c.esp + 0xCu, c.ecx);  // 0029A06A mov [esp+0x0C], ecx
    x87_push(c, double(F(c.esp + 0xCu)));  // 0029A06E fld [esp+0x0C]
    W32(c.esp + 0x4u, c.eax);  // 0029A072 mov [esp+0x04], eax
    { uint32_t ea = (uint32_t)(c.esp + 0x4u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Sub(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0029A076 fsub [esp+0x04]
    { uint32_t ea = (uint32_t)(0x83ED40u); x87_push(c, kernel::G<double>(ea)); }  // 0029A07A fld [0x0083ED40]
    CallAt(c, 0x0033ACDA, 0x0029A085);  // 0029A080 call 0x0033ACDA
    FstpF(c, c.esp + 0xCu);  // 0029A085 fstp [esp+0x0C]
    x87_push(c, double(F(c.esp + 0xCu)));  // 0029A089 fld [esp+0x0C]
    FstpF(c, c.esp + 0xCu);  // 0029A08D fstp [esp+0x0C]
    x87_push(c, double(F(0x83EB60u)));  // 0029A091 fld [0x0083EB60]
    LoadSS(c, 0, R32(c.esp + 0xCu));  // 0029A097 movss xmm0, dword ptr [esp+0x0C]
    x87_push(c, double(F(c.esp + 0xCu)));  // 0029A09D fld [esp+0x0C]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 0029A0A1 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0029A0A3 fstp st0
    if (da > db) {  // 0029A0A5 jbe 0x0029A0AF
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EBCCu);  // 0029A0A7 subss xmm0, [0x0083EBCC]
    }
    LoadSS(c, 1, R32(0x83EBD0u));  // 0029A0AF movss xmm1, dword ptr [0x0083EBD0]
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 0029A0BA jbe 0x0029A0C4
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EBCCu));  // 0029A0BC addss xmm0, [0x0083EBCC]
    }
    W32(c.ebx, c.xmm[0].u[0]);  // 0029A0C4 movss [ebx], xmm0
    c.eax = R32(c.edi + 0x4u);  // 0029A0C8 mov eax, [edi+0x04]
    c.edx = R32(c.esi + 0x4u);  // 0029A0CB mov edx, [esi+0x04]
    W32(c.esp + 0xCu, c.eax);  // 0029A0CE mov [esp+0x0C], eax
    x87_push(c, double(F(c.esp + 0xCu)));  // 0029A0D2 fld [esp+0x0C]
    W32(c.esp + 0x4u, c.edx);  // 0029A0D6 mov [esp+0x04], edx
    { uint32_t ea = (uint32_t)(c.esp + 0x4u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Sub(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0029A0DA fsub [esp+0x04]
    { uint32_t ea = (uint32_t)(0x83ED40u); x87_push(c, kernel::G<double>(ea)); }  // 0029A0DE fld [0x0083ED40]
    CallAt(c, 0x0033ACDA, 0x0029A0E9);  // 0029A0E4 call 0x0033ACDA
    FstpF(c, c.esp + 0xCu);  // 0029A0E9 fstp [esp+0x0C]
    x87_push(c, double(F(c.esp + 0xCu)));  // 0029A0ED fld [esp+0x0C]
    FstpF(c, c.esp + 0xCu);  // 0029A0F1 fstp [esp+0x0C]
    x87_push(c, double(F(0x83EB60u)));  // 0029A0F5 fld [0x0083EB60]
    LoadSS(c, 0, R32(c.esp + 0xCu));  // 0029A0FB movss xmm0, dword ptr [esp+0x0C]
    x87_push(c, double(F(c.esp + 0xCu)));  // 0029A101 fld [esp+0x0C]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 0029A105 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0029A107 fstp st0
    if (da > db) {  // 0029A109 jbe 0x0029A113
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EBCCu);  // 0029A10B subss xmm0, [0x0083EBCC]
    }
    LoadSS(c, 1, R32(0x83EBD0u));  // 0029A113 movss xmm1, dword ptr [0x0083EBD0]
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 0029A11E jbe 0x0029A128
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EBCCu));  // 0029A120 addss xmm0, [0x0083EBCC]
    }
    W32(c.ebx + 0x4u, c.xmm[0].u[0]);  // 0029A128 movss [ebx+0x04], xmm0
    c.edx = R32(c.edi + 0x8u);  // 0029A12D mov edx, [edi+0x08]
    c.ecx = R32(c.esi + 0x8u);  // 0029A130 mov ecx, [esi+0x08]
    W32(c.esp + 0xCu, c.edx);  // 0029A133 mov [esp+0x0C], edx
    x87_push(c, double(F(c.esp + 0xCu)));  // 0029A137 fld [esp+0x0C]
    W32(c.esp + 0x4u, c.ecx);  // 0029A13B mov [esp+0x04], ecx
    { uint32_t ea = (uint32_t)(c.esp + 0x4u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Sub(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0029A13F fsub [esp+0x04]
    { uint32_t ea = (uint32_t)(0x83ED40u); x87_push(c, kernel::G<double>(ea)); }  // 0029A143 fld [0x0083ED40]
    CallAt(c, 0x0033ACDA, 0x0029A14E);  // 0029A149 call 0x0033ACDA
    FstpF(c, c.esp + 0xCu);  // 0029A14E fstp [esp+0x0C]
    x87_push(c, double(F(c.esp + 0xCu)));  // 0029A152 fld [esp+0x0C]
    FstpF(c, c.esp + 0xCu);  // 0029A156 fstp [esp+0x0C]
    x87_push(c, double(F(0x83EB60u)));  // 0029A15A fld [0x0083EB60]
    LoadSS(c, 0, R32(c.esp + 0xCu));  // 0029A160 movss xmm0, dword ptr [esp+0x0C]
    x87_push(c, double(F(c.esp + 0xCu)));  // 0029A166 fld [esp+0x0C]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 0029A16A fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0029A16C fstp st0
    if (da > db) {  // 0029A16E jbe 0x0029A178
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EBCCu);  // 0029A170 subss xmm0, [0x0083EBCC]
    }
    LoadSS(c, 1, R32(0x83EBD0u));  // 0029A178 movss xmm1, dword ptr [0x0083EBD0]
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 0029A183 jbe 0x0029A18D
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EBCCu));  // 0029A185 addss xmm0, [0x0083EBCC]
    }
    W32(c.ebx + 0x8u, c.xmm[0].u[0]);  // 0029A18D movss [ebx+0x08], xmm0
    c.ebx = Pop(c);  // 0029A192 pop ebx
    c.ecx = Pop(c);  // 0029A193 pop ecx
    return Ret(c);  // 0029A194 ret
}

// Quat_ToMat44 (002BDC80)
// Quat_ToMat44: the 4x4 matrix of the quaternion q (x, y, z, w; scaled by 0x0083eba8 over its squared length) with
// the translation t (16 bytes; 0x0082e290 when there is none) as its last row; each rotation row's fourth float
// repeats its first, as the game's reused frame slots leave it. eax and edx the last row's last two words, ecx its
// address
void Quat_ToMat44(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebp);  // 002BDC80 push ebp
    c.ebp = c.esp;  // 002BDC81 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 002BDC83 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x1Cu;  // 002BDC86 sub esp, 0x1C
    c.eax = R32(c.ebp + 0x8u);  // 002BDC89 mov eax, [ebp+0x08]
    LoadSS(c, 0, R32(c.eax + 0xCu));  // 002BDC8C movss xmm0, dword ptr [eax+0x0C]
    LoadSS(c, 1, R32(c.eax));  // 002BDC91 movss xmm1, dword ptr [eax]
    LoadSS(c, 2, R32(c.eax + 0x4u));  // 002BDC95 movss xmm2, dword ptr [eax+0x04]
    LoadSS(c, 4, R32(c.eax + 0x8u));  // 002BDC9A movss xmm4, dword ptr [eax+0x08]
    LoadSS(c, 5, R32(c.eax));  // 002BDC9F movss xmm5, dword ptr [eax]
    LoadSS(c, 6, R32(c.eax));  // 002BDCA3 movss xmm6, dword ptr [eax]
    c.xmm[3] = c.xmm[0];  // 002BDCA7 movaps xmm3, xmm0
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[0].f[0]);  // 002BDCAA mulss xmm3, xmm0
    LoadSS(c, 0, R32(0x83EBA8u));  // 002BDCAE movss xmm0, dword ptr [0x0083EBA8]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[1].f[0]);  // 002BDCB6 mulss xmm1, xmm1
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[1].f[0]);  // 002BDCBA addss xmm3, xmm1
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[4].f[0]);  // 002BDCBE mulss xmm4, xmm4
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[2].f[0]);  // 002BDCC2 mulss xmm2, xmm2
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 002BDCC6 addss xmm3, xmm2
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[4].f[0]);  // 002BDCCA addss xmm3, xmm4
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[3].f[0];  // 002BDCCE divss xmm0, xmm3
    LoadSS(c, 3, R32(c.eax + 0x4u));  // 002BDCD2 movss xmm3, dword ptr [eax+0x04]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002BDCD7 mulss xmm1, xmm0
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[0].f[0]);  // 002BDCDB mulss xmm4, xmm0
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 002BDCDF mulss xmm2, xmm0
    W32(c.esp + 0x4u, c.xmm[1].u[0]);  // 002BDCE3 movss [esp+0x04], xmm1
    LoadSS(c, 1, R32(c.eax + 0x4u));  // 002BDCE9 movss xmm1, dword ptr [eax+0x04]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.eax));  // 002BDCEE mulss xmm1, [eax]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002BDCF2 mulss xmm1, xmm0
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[0].f[0]);  // 002BDCF6 mulss xmm3, xmm0
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], F(c.eax + 0xCu));  // 002BDCFA mulss xmm3, [eax+0x0C]
    c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], c.xmm[0].f[0]);  // 002BDCFF mulss xmm5, xmm0
    c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], F(c.eax + 0x8u));  // 002BDD03 mulss xmm5, [eax+0x08]
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], c.xmm[0].f[0]);  // 002BDD08 mulss xmm6, xmm0
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], F(c.eax + 0xCu));  // 002BDD0C mulss xmm6, [eax+0x0C]
    c.xmm[7] = c.xmm[2];  // 002BDD11 movaps xmm7, xmm2
    LoadSS(c, 2, R32(c.eax + 0x4u));  // 002BDD14 movss xmm2, dword ptr [eax+0x04]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 002BDD19 mulss xmm2, xmm0
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.eax + 0xCu));  // 002BDD1D mulss xmm0, [eax+0x0C]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.eax + 0x8u));  // 002BDD22 mulss xmm0, [eax+0x08]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(c.eax + 0x8u));  // 002BDD27 mulss xmm2, [eax+0x08]
    W32(c.esp, c.xmm[0].u[0]);  // 002BDD2C movss [esp], xmm0
    LoadSS(c, 0, R32(0x83EB20u));  // 002BDD31 movss xmm0, dword ptr [0x0083EB20]
    W32(c.esp + 0x8u, c.xmm[4].u[0]);  // 002BDD39 movss [esp+0x08], xmm4
    c.xmm[4].f[0] = AddSS(c.xmm[4].f[0], c.xmm[7].f[0]);  // 002BDD3F addss xmm4, xmm7
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[4].f[0];  // 002BDD43 subss xmm0, xmm4
    c.xmm[7].f[0] = AddSS(c.xmm[7].f[0], F(c.esp + 0x4u));  // 002BDD47 addss xmm7, [esp+0x04]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 002BDD4D movss [esp+0x18], xmm0
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 002BDD53 movss [esp+0x0C], xmm0
    c.xmm[4] = c.xmm[5];  // 002BDD59 movaps xmm4, xmm5
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[3].f[0];  // 002BDD5C subss xmm4, xmm3
    W32(c.esp + 0x14u, c.xmm[4].u[0]);  // 002BDD60 movss [esp+0x14], xmm4
    LoadSS(c, 4, R32(c.esp));  // 002BDD66 movss xmm4, dword ptr [esp]
    c.xmm[4].f[0] = AddSS(c.xmm[4].f[0], c.xmm[1].f[0]);  // 002BDD6B addss xmm4, xmm1
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp);  // 002BDD6F subss xmm1, [esp]
    W32(c.esp + 0x10u, c.xmm[4].u[0]);  // 002BDD74 movss [esp+0x10], xmm4
    c.xmm[0] = M128(c.esp + 0xCu);  // 002BDD7A movaps xmm0, [esp+0x0C]
    M128(c.ecx) = c.xmm[0];  // 002BDD7F movups [ecx], xmm0
    W32(c.esp + 0x18u, c.xmm[1].u[0]);  // 002BDD82 movss [esp+0x18], xmm1
    W32(c.esp, c.xmm[1].u[0]);  // 002BDD88 movss [esp], xmm1
    LoadSS(c, 1, R32(c.esp + 0x8u));  // 002BDD8D movss xmm1, dword ptr [esp+0x08]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.esp + 0x4u));  // 002BDD93 addss xmm1, [esp+0x04]
    c.xmm[0] = c.xmm[2];  // 002BDD99 movaps xmm0, xmm2
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[6].f[0]);  // 002BDD9C addss xmm0, xmm6
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 002BDDA0 movss [esp+0x14], xmm0
    LoadSS(c, 0, R32(0x83EB20u));  // 002BDDA6 movss xmm0, dword ptr [0x0083EB20]
    c.xmm[4] = c.xmm[0];  // 002BDDAE movaps xmm4, xmm0
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[1].f[0];  // 002BDDB1 subss xmm4, xmm1
    LoadSS(c, 1, R32(c.esp));  // 002BDDB5 movss xmm1, dword ptr [esp]
    Push(c, c.esi);  // 002BDDBA push esi
    W32(c.esp + 0x14u, c.xmm[4].u[0]);  // 002BDDBB movss [esp+0x14], xmm4
    W32(c.esp + 0x10u, c.xmm[1].u[0]);  // 002BDDC1 movss [esp+0x10], xmm1
    c.xmm[1] = M128(c.esp + 0x10u);  // 002BDDC7 movaps xmm1, [esp+0x10]
    M128(c.esp + 0x10u) = c.xmm[1];  // 002BDDCC movaps [esp+0x10], xmm1
    c.esi = R32(c.esp + 0x10u);  // 002BDDD1 mov esi, [esp+0x10]
    c.eax = c.ecx + 0x10u;  // 002BDDD5 lea eax, [ecx+0x10]
    W32(c.eax, c.esi);  // 002BDDD8 mov [eax], esi
    c.esi = R32(c.esp + 0x14u);  // 002BDDDA mov esi, [esp+0x14]
    W32(c.eax + 0x4u, c.esi);  // 002BDDDE mov [eax+0x04], esi
    c.esi = R32(c.esp + 0x18u);  // 002BDDE1 mov esi, [esp+0x18]
    W32(c.eax + 0x8u, c.esi);  // 002BDDE5 mov [eax+0x08], esi
    c.esi = R32(c.esp + 0x1Cu);  // 002BDDE8 mov esi, [esp+0x1C]
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[5].f[0]);  // 002BDDEC addss xmm3, xmm5
    W32(c.eax + 0xCu, c.esi);  // 002BDDF0 mov [eax+0x0C], esi
    W32(c.esp + 0x1Cu, c.xmm[3].u[0]);  // 002BDDF3 movss [esp+0x1C], xmm3
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[7].f[0];  // 002BDDF9 subss xmm0, xmm7
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 002BDDFD movss [esp+0x18], xmm0
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[6].f[0];  // 002BDE03 subss xmm2, xmm6
    W32(c.esp + 0x14u, c.xmm[2].u[0]);  // 002BDE07 movss [esp+0x14], xmm2
    W32(c.esp + 0x10u, c.xmm[3].u[0]);  // 002BDE0D movss [esp+0x10], xmm3
    c.xmm[0] = M128(c.esp + 0x10u);  // 002BDE13 movaps xmm0, [esp+0x10]
    M128(c.esp + 0x10u) = c.xmm[0];  // 002BDE18 movaps [esp+0x10], xmm0
    c.esi = R32(c.esp + 0x10u);  // 002BDE1D mov esi, [esp+0x10]
    c.eax = c.ecx + 0x20u;  // 002BDE21 lea eax, [ecx+0x20]
    W32(c.eax, c.esi);  // 002BDE24 mov [eax], esi
    c.esi = R32(c.esp + 0x14u);  // 002BDE26 mov esi, [esp+0x14]
    W32(c.eax + 0x4u, c.esi);  // 002BDE2A mov [eax+0x04], esi
    c.esi = R32(c.esp + 0x18u);  // 002BDE2D mov esi, [esp+0x18]
    W32(c.eax + 0x8u, c.esi);  // 002BDE31 mov [eax+0x08], esi
    c.esi = R32(c.esp + 0x1Cu);  // 002BDE34 mov esi, [esp+0x1C]
    c.ecx = c.ecx + 0x30u;  // 002BDE38 add ecx, 0x30
    ua = c.edx;
    W32(c.eax + 0xCu, c.esi);  // 002BDE3D mov [eax+0x0C], esi
    if (ua != 0) {  // 002BDE40 jz 0x002BDE5F
        c.eax = R32(c.edx);  // 002BDE42 mov eax, [edx]
        W32(c.ecx, c.eax);  // 002BDE44 mov [ecx], eax
        c.eax = R32(c.edx + 0x4u);  // 002BDE46 mov eax, [edx+0x04]
        W32(c.ecx + 0x4u, c.eax);  // 002BDE49 mov [ecx+0x04], eax
        c.eax = R32(c.edx + 0x8u);  // 002BDE4C mov eax, [edx+0x08]
        W32(c.ecx + 0x8u, c.eax);  // 002BDE4F mov [ecx+0x08], eax
        c.edx = R32(c.edx + 0xCu);  // 002BDE52 mov edx, [edx+0x0C]
        W32(c.ecx + 0xCu, c.edx);  // 002BDE55 mov [ecx+0x0C], edx
        c.esi = Pop(c);  // 002BDE58 pop esi
        c.esp = c.ebp;  // 002BDE59 mov esp, ebp
        c.ebp = Pop(c);  // 002BDE5B pop ebp
        return Ret(c, 0x4);  // 002BDE5C ret 0x04
    }
    c.eax = R32(0x82E290u);  // 002BDE5F mov eax, [0x0082E290]
    W32(c.ecx, c.eax);  // 002BDE64 mov [ecx], eax
    c.edx = R32(0x82E294u);  // 002BDE66 mov edx, [0x0082E294]
    W32(c.ecx + 0x4u, c.edx);  // 002BDE6C mov [ecx+0x04], edx
    c.eax = R32(0x82E298u);  // 002BDE6F mov eax, [0x0082E298]
    W32(c.ecx + 0x8u, c.eax);  // 002BDE74 mov [ecx+0x08], eax
    c.edx = R32(0x82E29Cu);  // 002BDE77 mov edx, [0x0082E29C]
    W32(c.ecx + 0xCu, c.edx);  // 002BDE7D mov [ecx+0x0C], edx
    c.esi = Pop(c);  // 002BDE80 pop esi
    c.esp = c.ebp;  // 002BDE81 mov esp, ebp
    c.ebp = Pop(c);  // 002BDE83 pop ebp
    return Ret(c, 0x4);  // 002BDE84 ret 0x04
}

// IntHashMap_FindValue (002F6320)
// IntHashMap_FindValue: the value (node +0xc) for the key whose address is key in the int hash map at 0x0095fe00, 0
// when it is absent. The lookup (0x00014e40: this in esi, the key's address in ecx, the found node written through
// eax) goes at the game's own esp, the node in the game's local below the two words it pushes. ecx the node (popped
// from that local), edx as the lookup leaves it
void IntHashMap_FindValue(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 002F6320 push ecx
    Push(c, c.esi);  // 002F6321 push esi
    c.ecx = c.esp + 0xCu;  // 002F6322 lea ecx, [esp+0x0C]
    c.eax = c.esp + 0x4u;  // 002F6326 lea eax, [esp+0x04]
    c.esi = 0x95FE00u;  // 002F632A mov esi, 0x95FE00
    CallAt(c, 0x00014E40, 0x002F6334);  // 002F632F call 0x00014E40
    c.eax = R32(c.esp + 0x4u);  // 002F6334 mov eax, [esp+0x04]
    ua = c.eax; ub = R32(0x95FE08u);
    c.esi = Pop(c);  // 002F633E pop esi
    if (ua != ub) {  // 002F633F jz 0x002F6346
        c.eax = c.eax + 0xCu;  // 002F6341 add eax, 0x0C
        c.ecx = Pop(c);  // 002F6344 pop ecx
        return Ret(c);  // 002F6345 ret
    }
    c.eax = 0u;  // 002F6346 xor eax, eax
    c.ecx = Pop(c);  // 002F6348 pop ecx
    return Ret(c);  // 002F6349 ret
}

// NameMap_Insert (00300B30)
// NameMap_Insert: a value put in the global name map (0x95fe00, std::map of 32-character names) under a name: the
// name cut to 31 characters into a fixed string on the frame, copied into the pair (value, name) beside it (its
// length written over the caller's value argument, as the game does), and the pair inserted (0x148b0)
void NameMap_Insert(X86Context& c) {
    c.esp = c.esp - 0x4Cu;  // 00300B30 sub esp, 0x4C
    c.eax = R32(c.esp + 0x54u);  // 00300B33 mov eax, [esp+0x54]
    Push(c, c.esi);  // 00300B37 push esi
    Push(c, c.eax);  // 00300B38 push eax
    Push(c, 0x1Fu);  // 00300B39 push 0x1F
    c.ecx = c.esp + 0xCu;  // 00300B3B lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 00300B3F push ecx
    c.edx = c.esp + 0x18u;  // 00300B40 lea edx, [esp+0x18]
    Push(c, c.edx);  // 00300B44 push edx
    CallAt(c, 0x000442E0, 0x00300B4A);  // 00300B45 call 0x000442E0
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x14u)));  // 00300B4A mov al, byte ptr [esp+0x14]
    c.ecx = R32(c.esp + 0x64u);  // 00300B4E mov ecx, [esp+0x64]
    c.edx = (c.eax & 0xFF);  // 00300B52 movzx edx, al
    Push(c, c.edx);  // 00300B55 push edx
    W8(c.esp + 0x3Fu, uint8_t((c.eax & 0xFF)));  // 00300B56 mov byte ptr [esp+0x3F], al
    c.eax = c.esp + 0x20u;  // 00300B5A lea eax, [esp+0x20]
    Push(c, c.eax);  // 00300B5E push eax
    W32(c.esp + 0x44u, c.ecx);  // 00300B5F mov [esp+0x44], ecx
    Push(c, 0x1Fu);  // 00300B63 push 0x1F
    c.ecx = c.esp + 0x70u;  // 00300B65 lea ecx, [esp+0x70]
    Push(c, c.ecx);  // 00300B69 push ecx
    c.edx = c.esp + 0x50u;  // 00300B6A lea edx, [esp+0x50]
    Push(c, c.edx);  // 00300B6E push edx
    CallAt(c, 0x00044370, 0x00300B74);  // 00300B6F call 0x00044370
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x78u)));  // 00300B74 mov al, byte ptr [esp+0x78]
    c.esp = c.esp + 0x24u;  // 00300B78 add esp, 0x24
    c.ecx = c.esp + 0x2Cu;  // 00300B7B lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 00300B7F push ecx
    c.edx = c.esp + 0x8u;  // 00300B80 lea edx, [esp+0x08]
    Push(c, c.edx);  // 00300B84 push edx
    c.esi = 0x95FE00u;  // 00300B85 mov esi, 0x95FE00
    W8(c.esp + 0x57u, uint8_t((c.eax & 0xFF)));  // 00300B8A mov byte ptr [esp+0x57], al
    CallAt(c, 0x000148B0, 0x00300B93);  // 00300B8E call 0x000148B0
    c.esi = Pop(c);  // 00300B93 pop esi
    c.esp = c.esp + 0x4Cu;  // 00300B94 add esp, 0x4C
    return Ret(c);  // 00300B97 ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(00290FE0) { decomp::exact::Pak_SetCellMeshesForZone(ctx); }
DECOMP_FUNC(00291090) { decomp::exact::Pak_SetCellMeshesForZone_00291090(ctx); }
DECOMP_FUNC(002999E0) { decomp::exact::Com_SafeMode(ctx); }
DECOMP_FUNC(0029A060) { decomp::exact::AnglesNormalize180(ctx); }
DECOMP_FUNC(002BDC80) { decomp::exact::Quat_ToMat44(ctx); }
DECOMP_FUNC(002F6320) { decomp::exact::IntHashMap_FindValue(ctx); }
DECOMP_FUNC(00300B30) { decomp::exact::NameMap_Insert(ctx); }
