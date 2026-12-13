// qcommon / qcommon_fs, agent 3 round 18: small functions (0x222DC0, 0x223100, 0x28C5C0, 0x295C40, 0x299A90, 0x2A2480,
// 0x2AA880, 0x2CA890).
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register (src/decomp/regs.h) from drafts of tools/decomp/draft.py, each reviewed against its
// listing in generated/game. Checked with autotest.py's made-up cases and the play check.
#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp {
namespace {

using namespace decomp::regs;

// CL_ForEachUserSlot (00222DC0): (ebx the client) 0x2219E0 run on each of its 15 used slots
void CL_ForEachUserSlot(X86Context& c) {
    Push(c, c.esi);  // 00222DC0 push esi
    Push(c, c.edi);  // 00222DC1 push edi
    c.esi = c.ebx + 0x3FD4u;  // 00222DC2 lea esi, [ebx+0x3FD4]
    c.edi = 0xFu;  // 00222DC8 mov edi, 0x0F
    c.ecx = c.ecx;  // 00222DCD lea ecx, [ecx]
loc_00222DD0:
    c.eax = R32(c.esi);  // 00222DD0 mov eax, [esi]
    c.eax = c.eax | R32(c.esi + 0x4u);  // 00222DD2 or eax, [esi+0x04]
    if (c.eax != 0) {  // 00222DD5 jz 0x00222DE0
        c.ecx = c.esi;  // 00222DD7 mov ecx, esi
        c.eax = c.ebx;  // 00222DD9 mov eax, ebx
        CallAt(c, 0x002219E0, 0x00222DE0);  // 00222DDB call 0x002219E0
    }
    c.esi = c.esi + 0x48u;  // 00222DE0 add esi, 0x48
    c.edi = c.edi - 1u;  // 00222DE3 dec edi
    if (c.edi != 0) goto loc_00222DD0;  // 00222DE4 jnz 0x00222DD0
    c.edi = Pop(c);  // 00222DE6 pop edi
    c.esi = Pop(c);  // 00222DE7 pop esi
    return Ret(c);  // 00222DE8 ret
}

// FS_FreeStringList (00223100): (edi the list) each string and the list freed (0x428D0)
void FS_FreeStringList(X86Context& c) {
    if (c.edi == 0) goto loc_0022312B;  // 00223102 jz 0x0022312B
    c.eax = R32(c.edi);  // 00223104 mov eax, [edi]
    if (c.eax == 0) goto loc_00223124;  // 00223108 jz 0x00223124
    Push(c, c.esi);  // 0022310A push esi
    c.esi = c.edi;  // 0022310B mov esi, edi
    c.ecx = c.ecx;  // 0022310D lea ecx, [ecx]
loc_00223110:
    Push(c, c.eax);  // 00223110 push eax
    CallAt(c, 0x000428D0, 0x00223116);  // 00223111 call 0x000428D0
    c.eax = R32(c.esi + 0x4u);  // 00223116 mov eax, [esi+0x04]
    c.esi = c.esi + 0x4u;  // 00223119 add esi, 0x04
    c.esp = c.esp + 0x4u;  // 0022311C add esp, 0x04
    if (c.eax != 0) goto loc_00223110;  // 00223121 jnz 0x00223110
    c.esi = Pop(c);  // 00223123 pop esi
loc_00223124:
    Push(c, c.edi);  // 00223124 push edi
    CallAt(c, 0x000428D0, 0x0022312A);  // 00223125 call 0x000428D0
    c.ecx = Pop(c);  // 0022312A pop ecx
loc_0022312B:
    return Ret(c);  // 0022312B ret
}

// Stream_FreeFileList (0028C5C0): (eax, ecx the list) its entries freed
void Stream_FreeFileList(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ecx);  // 0028C5C0 push ecx
    Push(c, c.esi);  // 0028C5C1 push esi
    c.esi = c.eax;  // 0028C5C2 mov esi, eax
    c.eax = R32(c.ecx + 0x368u);  // 0028C5C4 mov eax, [ecx+0x368]
    ua = c.eax;
    Push(c, c.edi);  // 0028C5CC push edi
    if (ua != 0) {  // 0028C5CD jz 0x0028C5D3
        c.edi = R32(c.eax);  // 0028C5CF mov edi, [eax]
        goto loc_0028C5D5;  // 0028C5D1 jmp 0x0028C5D5
    }
    c.edi = 0u;  // 0028C5D3 xor edi, edi
loc_0028C5D5:
    c.ecx = c.ecx + 0x36Cu;  // 0028C5D5 add ecx, 0x36C
    if (c.eax == c.ecx) goto loc_0028C5FC;  // 0028C5DD jz 0x0028C5FC
    if (c.edi == 0) goto loc_0028C5FC;  // 0028C5E1 jz 0x0028C5FC
loc_0028C5E3:
    c.eax = R32(c.eax + 0x74u);  // 0028C5E3 mov eax, [eax+0x74]
    c.ecx = c.esp + 0x8u;  // 0028C5E6 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0028C5EA push ecx
    W32(c.esp + 0xCu, c.eax);  // 0028C5EB mov [esp+0x0C], eax
    CallAt(c, 0x000138C0, 0x0028C5F4);  // 0028C5EF call 0x000138C0
    c.eax = c.edi;  // 0028C5F4 mov eax, edi
    c.edi = R32(c.edi);  // 0028C5F6 mov edi, [edi]
    if (c.edi != 0) goto loc_0028C5E3;  // 0028C5FA jnz 0x0028C5E3
loc_0028C5FC:
    c.edi = Pop(c);  // 0028C5FC pop edi
    c.esi = Pop(c);  // 0028C5FD pop esi
    c.ecx = Pop(c);  // 0028C5FE pop ecx
    return Ret(c);  // 0028C5FF ret
}

// FS_FindOpenFile (00295C40): the open file found in the search paths at 0x95F580
void FS_FindOpenFile(X86Context& c) {
    Push(c, c.ebx);  // 00295C40 push ebx
    Push(c, c.ebp);  // 00295C41 push ebp
    c.ebp = R32(0x95F580u);  // 00295C42 mov ebp, [0x0095F580]
    Push(c, c.esi);  // 00295C48 push esi
    Push(c, c.edi);  // 00295C49 push edi
    c.edi = 0u;  // 00295C4A xor edi, edi
    if (c.ebp == c.edi) goto loc_00295CB1;  // 00295C4E jz 0x00295CB1
loc_00295C50:
    c.eax = R32(c.ebp + 0x4u);  // 00295C50 mov eax, [ebp+0x04]
    if (c.eax == c.edi) goto loc_00295CAA;  // 00295C55 jz 0x00295CAA
    c.ecx = R32(c.eax + 0x194u);  // 00295C57 mov ecx, [eax+0x194]
    c.ebx = 0u;  // 00295C5D xor ebx, ebx
    if (int32_t(c.ecx) <= int32_t(c.edi)) goto loc_00295CAA;  // 00295C61 jle 0x00295CAA
loc_00295C63:
    c.eax = R32(c.eax + 0x198u);  // 00295C63 mov eax, [eax+0x198]
    c.esi = R32(c.eax + c.ebx * 4);  // 00295C69 mov esi, [eax+ebx*4]
    if (c.esi == c.edi) goto loc_00295C9C;  // 00295C6E jz 0x00295C9C
loc_00295C70:
    c.eax = R32(c.esi + 0x8u);  // 00295C70 mov eax, [esi+0x08]
    if (c.eax < R32(c.esp + 0x14u)) goto loc_00295C95;  // 00295C77 jb 0x00295C95
    if (c.eax >= R32(c.esp + 0x18u)) goto loc_00295C95;  // 00295C7D jnb 0x00295C95
    c.eax = R32(c.esi + 0xCu);  // 00295C7F mov eax, [esi+0x0C]
    if (c.eax != c.edi) {  // 00295C84 jz 0x00295C92
        c.ecx = c.esi + 0x4u;  // 00295C86 lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 00295C89 push ecx
        CallAt(c, c.eax, 0x00295C8C);  // 00295C8A call eax
        c.esp = c.esp + 0x4u;  // 00295C8C add esp, 0x04
        W32(c.esi + 0xCu, c.edi);  // 00295C8F mov [esi+0x0C], edi
    }
    W32(c.esi + 0x8u, c.edi);  // 00295C92 mov [esi+0x08], edi
loc_00295C95:
    c.esi = R32(c.esi + 0x14u);  // 00295C95 mov esi, [esi+0x14]
    if (c.esi != c.edi) goto loc_00295C70;  // 00295C9A jnz 0x00295C70
loc_00295C9C:
    c.eax = R32(c.ebp + 0x4u);  // 00295C9C mov eax, [ebp+0x04]
    c.ecx = R32(c.eax + 0x194u);  // 00295C9F mov ecx, [eax+0x194]
    c.ebx = c.ebx + 1u;  // 00295CA5 inc ebx
    if (int32_t(c.ebx) < int32_t(c.ecx)) goto loc_00295C63;  // 00295CA8 jl 0x00295C63
loc_00295CAA:
    c.ebp = R32(c.ebp);  // 00295CAA mov ebp, [ebp]
    if (c.ebp != c.edi) goto loc_00295C50;  // 00295CAF jnz 0x00295C50
loc_00295CB1:
    c.ebx = R32(0x95F584u);  // 00295CB1 mov ebx, [0x0095F584]
    if (c.ebx == c.edi) goto loc_00295D1E;  // 00295CB9 jz 0x00295D1E
    goto loc_00295CC0;  // 00295CBB jmp 0x00295CC0
loc_00295CC0:
    c.eax = R32(c.ebx + 0x84u);  // 00295CC0 mov eax, [ebx+0x84]
    c.ebp = 0u;  // 00295CC6 xor ebp, ebp
    if (int32_t(c.eax) <= int32_t(c.edi)) goto loc_00295D14;  // 00295CCA jle 0x00295D14
    c.esp = c.esp;  // 00295CCC lea esp, [esp]
loc_00295CD0:
    c.edx = R32(c.ebx + 0x88u);  // 00295CD0 mov edx, [ebx+0x88]
    c.esi = R32(c.edx + c.ebp * 4);  // 00295CD6 mov esi, [edx+ebp*4]
    if (c.esi == c.edi) goto loc_00295D09;  // 00295CDB jz 0x00295D09
    c.ecx = c.ecx;  // 00295CDD lea ecx, [ecx]
loc_00295CE0:
    c.eax = R32(c.esi + 0x4u);  // 00295CE0 mov eax, [esi+0x04]
    if (c.eax < R32(c.esp + 0x14u)) goto loc_00295D02;  // 00295CE7 jb 0x00295D02
    if (c.eax >= R32(c.esp + 0x18u)) goto loc_00295D02;  // 00295CED jnb 0x00295D02
    c.eax = R32(c.esi + 0x8u);  // 00295CEF mov eax, [esi+0x08]
    if (c.eax != c.edi) {  // 00295CF4 jz 0x00295CFF
        Push(c, c.esi);  // 00295CF6 push esi
        CallAt(c, c.eax, 0x00295CF9);  // 00295CF7 call eax
        c.esp = c.esp + 0x4u;  // 00295CF9 add esp, 0x04
        W32(c.esi + 0x8u, c.edi);  // 00295CFC mov [esi+0x08], edi
    }
    W32(c.esi + 0x4u, c.edi);  // 00295CFF mov [esi+0x04], edi
loc_00295D02:
    c.esi = R32(c.esi + 0xCu);  // 00295D02 mov esi, [esi+0x0C]
    if (c.esi != c.edi) goto loc_00295CE0;  // 00295D07 jnz 0x00295CE0
loc_00295D09:
    c.eax = R32(c.ebx + 0x84u);  // 00295D09 mov eax, [ebx+0x84]
    c.ebp = c.ebp + 1u;  // 00295D0F inc ebp
    if (int32_t(c.ebp) < int32_t(c.eax)) goto loc_00295CD0;  // 00295D12 jl 0x00295CD0
loc_00295D14:
    c.ebx = R32(c.ebx + 0x90u);  // 00295D14 mov ebx, [ebx+0x90]
    if (c.ebx != c.edi) goto loc_00295CC0;  // 00295D1C jnz 0x00295CC0
loc_00295D1E:
    c.edi = Pop(c);  // 00295D1E pop edi
    c.esi = Pop(c);  // 00295D1F pop esi
    c.ebp = Pop(c);  // 00295D20 pop ebp
    c.ebx = Pop(c);  // 00295D21 pop ebx
    return Ret(c);  // 00295D22 ret
}

// FS_SetBasePath (00299A90): (ebx the path) compared with and set at 0x947B00
void FS_SetBasePath(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.edx = R32(0x947B00u);  // 00299A90 mov edx, [0x00947B00]
    if (c.edx == 0) goto loc_00299AED;  // 00299A98 jz 0x00299AED
    if (c.eax == 0x4u) goto loc_00299AED;  // 00299A9D jz 0x00299AED
    Push(c, c.esi);  // 00299A9F push esi
    c.eax = c.ebx;  // 00299AA0 mov eax, ebx
    Push(c, c.edi);  // 00299AA2 push edi
    c.esi = c.eax + 0x1u;  // 00299AA3 lea esi, [eax+0x01]
loc_00299AA6:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00299AA6 mov cl, byte ptr [eax]
    c.eax = c.eax + 1u;  // 00299AA8 inc eax
    if ((c.ecx & 0xFF) != 0) goto loc_00299AA6;  // 00299AAB jnz 0x00299AA6
    c.eax = c.eax - c.esi;  // 00299AAD sub eax, esi
    c.esi = c.eax;  // 00299AAF mov esi, eax
    c.eax = c.edx;  // 00299AB1 mov eax, edx
    c.edi = c.eax + 0x1u;  // 00299AB3 lea edi, [eax+0x01]
loc_00299AB6:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00299AB6 mov cl, byte ptr [eax]
    c.eax = c.eax + 1u;  // 00299AB8 inc eax
    if ((c.ecx & 0xFF) != 0) goto loc_00299AB6;  // 00299ABB jnz 0x00299AB6
    c.ecx = R32(0x93FCB0u);  // 00299ABD mov ecx, [0x0093FCB0]
    c.eax = c.eax - c.edi;  // 00299AC3 sub eax, edi
    c.eax = c.eax + c.esi;  // 00299AC5 add eax, esi
    c.ecx = c.ecx - 1u;  // 00299AC7 dec ecx
    ua = c.eax; ub = c.ecx;
    c.edi = Pop(c);  // 00299ACA pop edi
    c.esi = Pop(c);  // 00299ACB pop esi
    if (ua > ub) {  // 00299ACC jbe 0x00299AE1
        Push(c, c.edx);  // 00299ACE push edx
        CallAt(c, R32(0x940354u), 0x00299AD5);  // 00299ACF call [0x00940354]
        c.edx = R32(0x947B00u);  // 00299AD5 mov edx, [0x00947B00]
        c.esp = c.esp + 0x4u;  // 00299ADB add esp, 0x04
        W8(c.edx, uint8_t(0x0u));  // 00299ADE mov byte ptr [edx], 0x00
    }
    c.eax = R32(0x93FCB0u);  // 00299AE1 mov eax, [0x0093FCB0]
    Push(c, c.ebx);  // 00299AE6 push ebx
    CallAt(c, 0x002B00A0, 0x00299AEC);  // 00299AE7 call 0x002B00A0
    c.ecx = Pop(c);  // 00299AEC pop ecx
loc_00299AED:
    return Ret(c);  // 00299AED ret
}

// Com_PrintVersion (002A2480): the version line printed
void Com_PrintVersion(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 002A2480 push ecx
    c.eax = R32(0x934248u);  // 002A2481 mov eax, [0x00934248]
    if (int32_t(c.eax) < int32_t(0x2u)) goto loc_002A2500;  // 002A2489 jl 0x002A2500
    if (int32_t(c.eax) > int32_t(0x3u)) goto loc_002A2500;  // 002A248E jnle 0x002A2500
    if (c.eax == 0x2u) {  // 002A2493 jnz 0x002A24A2
        c.ecx = R32(0x92DF94u);  // 002A2495 mov ecx, [0x0092DF94]
        c.eax = 0x82DFEBu;  // 002A249B mov eax, 0x82DFEB
        goto loc_002A24C1;  // 002A24A0 jmp 0x002A24C1
    }
    ua = c.eax; ub = 0x1u;
    c.ecx = 0x82DFEBu;  // 002A24A5 mov ecx, 0x82DFEB
    if (ua > ub) {  // 002A24AA jbe 0x002A24B2
        c.ecx = R32(0x92DF94u);  // 002A24AC mov ecx, [0x0092DF94]
    }
    ua = c.eax; ub = 0x2u;
    c.eax = 0x82DFEBu;  // 002A24B5 mov eax, 0x82DFEB
    if (ua <= ub) goto loc_002A24C1;  // 002A24BA jbe 0x002A24C1
    c.eax = R32(0x92DF98u);  // 002A24BC mov eax, [0x0092DF98]
loc_002A24C1:
    Push(c, c.edi);  // 002A24C1 push edi
    c.edx = c.esp + 0x4u;  // 002A24C2 lea edx, [esp+0x04]
    Push(c, c.edx);  // 002A24C6 push edx
    Push(c, 0x0u);  // 002A24C7 push 0x00
    Push(c, c.eax);  // 002A24C9 push eax
    Push(c, c.ecx);  // 002A24CA push ecx
    CallAt(c, 0x0029EA80, 0x002A24D0);  // 002A24CB call 0x0029EA80
    c.edi = c.eax;  // 002A24D0 mov edi, eax
    c.esp = c.esp + 0x10u;  // 002A24D2 add esp, 0x10
    if (c.edi == 0) goto loc_002A24FF;  // 002A24D7 jz 0x002A24FF
    c.eax = R32(c.edi);  // 002A24D9 mov eax, [edi]
    if (c.eax == 0) goto loc_002A24F6;  // 002A24DD jz 0x002A24F6
    Push(c, c.esi);  // 002A24DF push esi
    c.esi = c.edi;  // 002A24E0 mov esi, edi
loc_002A24E2:
    Push(c, c.eax);  // 002A24E2 push eax
    CallAt(c, 0x000428D0, 0x002A24E8);  // 002A24E3 call 0x000428D0
    c.eax = R32(c.esi + 0x4u);  // 002A24E8 mov eax, [esi+0x04]
    c.esi = c.esi + 0x4u;  // 002A24EB add esi, 0x04
    c.esp = c.esp + 0x4u;  // 002A24EE add esp, 0x04
    if (c.eax != 0) goto loc_002A24E2;  // 002A24F3 jnz 0x002A24E2
    c.esi = Pop(c);  // 002A24F5 pop esi
loc_002A24F6:
    Push(c, c.edi);  // 002A24F6 push edi
    CallAt(c, 0x000428D0, 0x002A24FC);  // 002A24F7 call 0x000428D0
    c.esp = c.esp + 0x4u;  // 002A24FC add esp, 0x04
loc_002A24FF:
    c.edi = Pop(c);  // 002A24FF pop edi
loc_002A2500:
    c.ecx = Pop(c);  // 002A2500 pop ecx
    return Ret(c);  // 002A2501 ret
}

// Cmd_ForEachAlias (002AA880): (edi the function) called on each alias in the list at 0x929B04
void Cmd_ForEachAlias(X86Context& c) {
    Push(c, c.esi);  // 002AA880 push esi
    c.esi = R32(0x929B04u);  // 002AA881 mov esi, [0x00929B04]
    if (c.esi == 0) goto loc_002AA89F;  // 002AA889 jz 0x002AA89F
    goto loc_002AA890;  // 002AA88B jmp 0x002AA890
loc_002AA890:
    c.eax = R32(c.esi + 0x4u);  // 002AA890 mov eax, [esi+0x04]
    Push(c, c.eax);  // 002AA893 push eax
    CallAt(c, c.edi, 0x002AA896);  // 002AA894 call edi
    c.esi = R32(c.esi);  // 002AA896 mov esi, [esi]
    c.esp = c.esp + 0x4u;  // 002AA898 add esp, 0x04
    if (c.esi != 0) goto loc_002AA890;  // 002AA89D jnz 0x002AA890
loc_002AA89F:
    c.esi = Pop(c);  // 002AA89F pop esi
    return Ret(c);  // 002AA8A0 ret
}

// FS_ResolveFileName (002CA890): (eax the name) the name resolved against the search paths
void FS_ResolveFileName(X86Context& c) {
    Push(c, c.esi);  // 002CA890 push esi
    c.esi = c.eax;  // 002CA891 mov esi, eax
    c.eax = R32(0x929B4Cu);  // 002CA893 mov eax, [0x00929B4C]
    if (c.eax == 0) goto loc_002CA8B6;  // 002CA89A jz 0x002CA8B6
    c.ecx = R32(c.eax + 0x20u);  // 002CA89C mov ecx, [eax+0x20]
    if (c.ecx == 0) goto loc_002CA8B6;  // 002CA8A1 jz 0x002CA8B6
    if (uint32_t(R8(c.esi)) == 0x0u) goto loc_002CA8B6;  // 002CA8A6 jz 0x002CA8B6
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x1u)));  // 002CA8A8 mov al, byte ptr [esi+0x01]
    if ((c.eax & 0xFF) == 0) goto loc_002CA8B6;  // 002CA8AD jz 0x002CA8B6
    CallAt(c, 0x0029D5F0, 0x002CA8B4);  // 002CA8AF call 0x0029D5F0
    goto loc_002CA8B8;  // 002CA8B4 jmp 0x002CA8B8
loc_002CA8B6:
    c.eax = c.esi;  // 002CA8B6 mov eax, esi
loc_002CA8B8:
    if (c.eax != 0) goto loc_002CA99F;  // 002CA8BA jnz 0x002CA99F
    c.eax = R32(0x93F804u);  // 002CA8C0 mov eax, [0x0093F804]
    c.ecx = R32(c.eax + 0x20u);  // 002CA8C5 mov ecx, [eax+0x20]
    if (c.ecx == 0) goto loc_002CA983;  // 002CA8CA jz 0x002CA983
    c.ecx = R32(0x927B2Cu);  // 002CA8D0 mov ecx, [0x00927B2C]
    c.eax = R32(c.ecx + 0x20u);  // 002CA8D6 mov eax, [ecx+0x20]
    if (c.eax != 0) {  // 002CA8DB jz 0x002CA8ED
        Push(c, c.esi);  // 002CA8DD push esi
        Push(c, 0x833418u);  // 002CA8DE push 0x833418
        Push(c, 0x7u);  // 002CA8E3 push 0x07
        CallAt(c, 0x002938F0, 0x002CA8EA);  // 002CA8E5 call 0x002938F0
        c.esp = c.esp + 0xCu;  // 002CA8EA add esp, 0x0C
    }
    c.eax = R32(0x833408u);  // 002CA8ED mov eax, [0x00833408]
    c.edx = R32(0x833404u);  // 002CA8F2 mov edx, [0x00833404]
    c.ecx = R32(0x83340Cu);  // 002CA8F8 mov ecx, [0x0083340C]
    W32(0x98BE24u, c.eax);  // 002CA8FE mov [0x0098BE24], eax
    SetLow8(c.eax, uint32_t(R8(0x833414u)));  // 002CA903 mov al, byte ptr [0x00833414]
    W32(0x98BE20u, c.edx);  // 002CA908 mov [0x0098BE20], edx
    c.edx = R32(0x833410u);  // 002CA90E mov edx, [0x00833410]
    W8(0x98BE30u, uint8_t((c.eax & 0xFF)));  // 002CA914 mov byte ptr [0x0098BE30], al
    c.eax = c.esi;  // 002CA919 mov eax, esi
    W32(0x98BE2Cu, c.edx);  // 002CA91B mov [0x0098BE2C], edx
    W32(0x98BE28u, c.ecx);  // 002CA921 mov [0x0098BE28], ecx
    c.edx = c.eax;  // 002CA927 mov edx, eax
    c.esp = c.esp;  // 002CA929 lea esp, [esp]
loc_002CA930:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 002CA930 mov cl, byte ptr [eax]
    c.eax = c.eax + 1u;  // 002CA932 inc eax
    if ((c.ecx & 0xFF) != 0) goto loc_002CA930;  // 002CA935 jnz 0x002CA930
    Push(c, c.edi);  // 002CA937 push edi
    c.edi = 0x98BE20u;  // 002CA938 mov edi, 0x98BE20
    c.eax = c.eax - c.edx;  // 002CA93D sub eax, edx
    c.edi = c.edi - 1u;  // 002CA93F dec edi
loc_002CA940:
    SetLow8(c.ecx, uint32_t(R8(c.edi + 0x1u)));  // 002CA940 mov cl, byte ptr [edi+0x01]
    c.edi = c.edi + 1u;  // 002CA943 inc edi
    if ((c.ecx & 0xFF) != 0) goto loc_002CA940;  // 002CA946 jnz 0x002CA940
    c.ecx = c.eax;  // 002CA948 mov ecx, eax
    c.ecx = c.ecx >> 2u;  // 002CA94A shr ecx, 0x02
    c.esi = c.edx;  // 002CA94D mov esi, edx
    x86_rep_movs(c, kernel::g_base, 4);  // 002CA94F rep movsd
    c.ecx = c.eax;  // 002CA951 mov ecx, eax
    c.ecx = c.ecx & 0x3u;  // 002CA953 and ecx, 0x03
    x86_rep_movs(c, kernel::g_base, 1);  // 002CA956 rep movsb
    c.edi = 0x98BE20u;  // 002CA958 mov edi, 0x98BE20
    c.edi = c.edi - 1u;  // 002CA95D dec edi
    c.edi = c.edi;  // 002CA95E mov edi, edi
loc_002CA960:
    SetLow8(c.eax, uint32_t(R8(c.edi + 0x1u)));  // 002CA960 mov al, byte ptr [edi+0x01]
    c.edi = c.edi + 1u;  // 002CA963 inc edi
    if ((c.eax & 0xFF) != 0) goto loc_002CA960;  // 002CA966 jnz 0x002CA960
    c.ecx = R32(0x8333FCu);  // 002CA968 mov ecx, [0x008333FC]
    SetLow16(c.edx, uint32_t(R16(0x833400u)));  // 002CA96E mov dx, word ptr [0x00833400]
    W32(c.edi, c.ecx);  // 002CA975 mov [edi], ecx
    W16(c.edi + 0x4u, uint16_t((c.edx & 0xFFFF)));  // 002CA977 mov word ptr [edi+0x04], dx
    c.edi = Pop(c);  // 002CA97B pop edi
    c.eax = 0x98BE20u;  // 002CA97C mov eax, 0x98BE20
    c.esi = Pop(c);  // 002CA981 pop esi
    return Ret(c);  // 002CA982 ret
loc_002CA983:
    c.edx = 0x98BE20u;  // 002CA983 mov edx, 0x98BE20
    c.eax = c.esi;  // 002CA988 mov eax, esi
    c.edx = c.edx - c.esi;  // 002CA98A sub edx, esi
    c.esp = c.esp;  // 002CA98C lea esp, [esp]
loc_002CA990:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 002CA990 mov cl, byte ptr [eax]
    W8(c.edx + c.eax * 1, uint8_t((c.ecx & 0xFF)));  // 002CA992 mov byte ptr [edx+eax*1], cl
    c.eax = c.eax + 1u;  // 002CA995 inc eax
    if ((c.ecx & 0xFF) != 0) goto loc_002CA990;  // 002CA998 jnz 0x002CA990
    c.eax = 0x98BE20u;  // 002CA99A mov eax, 0x98BE20
loc_002CA99F:
    c.esi = Pop(c);  // 002CA99F pop esi
    return Ret(c);  // 002CA9A0 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00222DC0) { decomp::CL_ForEachUserSlot(ctx); }
DECOMP_FUNC(00223100) { decomp::FS_FreeStringList(ctx); }
DECOMP_FUNC(0028C5C0) { decomp::Stream_FreeFileList(ctx); }
DECOMP_FUNC(00295C40) { decomp::FS_FindOpenFile(ctx); }
DECOMP_FUNC(00299A90) { decomp::FS_SetBasePath(ctx); }
DECOMP_FUNC(002A2480) { decomp::Com_PrintVersion(ctx); }
DECOMP_FUNC(002AA880) { decomp::Cmd_ForEachAlias(ctx); }
DECOMP_FUNC(002CA890) { decomp::FS_ResolveFileName(ctx); }
