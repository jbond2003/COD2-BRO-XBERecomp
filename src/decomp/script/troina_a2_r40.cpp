// script / TROINA mission section, agent 2 round 40: troina level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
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

// BroLvl_troina_Event1Intro (00663EF0): calls the script interface's ScrEnt_SetAnimname ("bloomfield"), the script interface's ScrEnt_SetAnimname ("Kelly"), the script interface's ScrEnt_SetAnimname ("Denley"), the script interface's G_CreateCodNote ("TroEvt1"), Scr_WaitTill, the script interface's GScr_PlayLoopSound, Scr_WaitTill, the script interface's GScr_PlayLoopSound, Scr_WaitTill, Scr_Wait, the script interface's G_StartCodNote, the script interface's GScr_StopSound (2 times), the script interface's Scr_QueueNotify, Scr_WaitTill, the script interface's Scr_QueueNotify (notify hashes 0xFFFFFFFF, 0x3F000000, 0x5B1AF321, 0x25635B90, 0x3F99999A, 0x2BE454FB, 0xF95C2FCF, 0xC40EBC9F, 0x87B6FFAC); in an SEH frame, its script strings released
void BroLvl_troina_Event1Intro(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 00663EF0 push 0xFFFFFFFF
    Push(c, 0x358C54u);  // 00663EF2 push 0x358C54
    c.eax = R32(c.fs_base);  // 00663EF7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00663EFD push eax
    W32(c.fs_base, c.esp);  // 00663EFE mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 00663F05 sub esp, 0x0C
    Push(c, c.ebx);  // 00663F08 push ebx
    Push(c, c.ebp);  // 00663F09 push ebp
    Push(c, c.esi);  // 00663F0A push esi
    Push(c, c.edi);  // 00663F0B push edi
    Push(c, 0x7F602Cu);  // 00663F0C push 0x7F602C
    c.ecx = c.esp + 0x14u;  // 00663F11 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00663F1A);  // 00663F15 call 0x0011EB50
    c.esi = R32(0x921F4Cu);  // 00663F1A mov esi, [0x00921F4C]
    Push(c, c.ecx);  // 00663F20 push ecx
    c.eax = c.esp + 0x14u;  // 00663F21 lea eax, [esp+0x14]
    c.ecx = c.esp;  // 00663F25 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00663F27 mov [esp+0x1C], esp
    Push(c, c.eax);  // 00663F2B push eax
    W32(c.esp + 0x2Cu, 0x0u);  // 00663F2C mov dword ptr [esp+0x2C], 0x00
    c.esi = c.esi + 0x854u;  // 00663F34 add esi, 0x854
    CallAt(c, 0x0011D5E0, 0x00663F3F);  // 00663F3A call 0x0011D5E0
    c.ecx = R32(c.esi);  // 00663F3F mov ecx, [esi]
    Push(c, c.ecx);  // 00663F41 push ecx
    CallAt(c, R32(0x922C44u), 0x00663F48);  // 00663F42 call [0x00922C44]
    c.ebx = c.ebx | 0xFFFFFFFFu;  // 00663F48 or ebx, 0xFFFFFFFF
    c.esp = c.esp + 0x8u;  // 00663F4B add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 00663F4E lea ecx, [esp+0x10]
    W32(c.esp + 0x24u, c.ebx);  // 00663F52 mov [esp+0x24], ebx
    CallAt(c, 0x0011D640, 0x00663F5B);  // 00663F56 call 0x0011D640
    Push(c, 0x83D3C0u);  // 00663F5B push 0x83D3C0
    c.ecx = c.esp + 0x14u;  // 00663F60 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00663F69);  // 00663F64 call 0x0011EB50
    c.esi = R32(0x921F4Cu);  // 00663F69 mov esi, [0x00921F4C]
    Push(c, c.ecx);  // 00663F6F push ecx
    c.edx = c.esp + 0x14u;  // 00663F70 lea edx, [esp+0x14]
    c.ecx = c.esp;  // 00663F74 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00663F76 mov [esp+0x1C], esp
    Push(c, c.edx);  // 00663F7A push edx
    W32(c.esp + 0x2Cu, 0x1u);  // 00663F7B mov dword ptr [esp+0x2C], 0x01
    c.esi = c.esi + 0x840u;  // 00663F83 add esi, 0x840
    CallAt(c, 0x0011D5E0, 0x00663F8E);  // 00663F89 call 0x0011D5E0
    c.eax = R32(c.esi);  // 00663F8E mov eax, [esi]
    Push(c, c.eax);  // 00663F90 push eax
    CallAt(c, R32(0x922C44u), 0x00663F97);  // 00663F91 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 00663F97 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 00663F9A lea ecx, [esp+0x10]
    W32(c.esp + 0x24u, c.ebx);  // 00663F9E mov [esp+0x24], ebx
    CallAt(c, 0x0011D640, 0x00663FA7);  // 00663FA2 call 0x0011D640
    Push(c, 0x83D3A4u);  // 00663FA7 push 0x83D3A4
    c.ecx = c.esp + 0x14u;  // 00663FAC lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00663FB5);  // 00663FB0 call 0x0011EB50
    c.esi = R32(0x921F4Cu);  // 00663FB5 mov esi, [0x00921F4C]
    Push(c, c.ecx);  // 00663FBB push ecx
    c.edx = c.esp + 0x14u;  // 00663FBC lea edx, [esp+0x14]
    c.ecx = c.esp;  // 00663FC0 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00663FC2 mov [esp+0x1C], esp
    Push(c, c.edx);  // 00663FC6 push edx
    W32(c.esp + 0x2Cu, 0x2u);  // 00663FC7 mov dword ptr [esp+0x2C], 0x02
    c.esi = c.esi + 0x898u;  // 00663FCF add esi, 0x898
    CallAt(c, 0x0011D5E0, 0x00663FDA);  // 00663FD5 call 0x0011D5E0
    c.eax = R32(c.esi);  // 00663FDA mov eax, [esi]
    Push(c, c.eax);  // 00663FDC push eax
    CallAt(c, R32(0x922C44u), 0x00663FE3);  // 00663FDD call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 00663FE3 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 00663FE6 lea ecx, [esp+0x10]
    W32(c.esp + 0x24u, c.ebx);  // 00663FEA mov [esp+0x24], ebx
    CallAt(c, 0x0011D640, 0x00663FF3);  // 00663FEE call 0x0011D640
    Push(c, 0x8138E0u);  // 00663FF3 push 0x8138E0
    c.ecx = c.esp + 0x14u;  // 00663FF8 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00664001);  // 00663FFC call 0x0011EB50
    c.eax = R32(c.esp + 0x10u);  // 00664001 mov eax, [esp+0x10]
    ua = c.eax;
    W32(c.esp + 0x24u, 0x3u);  // 00664007 mov dword ptr [esp+0x24], 0x03
    if (ua != 0) {  // 0066400F jz 0x00664016
        c.eax = c.eax + 0x6u;  // 00664011 add eax, 0x06
        goto loc_00664018;  // 00664014 jmp 0x00664018
    }
    c.eax = 0u;  // 00664016 xor eax, eax
loc_00664018:
    Push(c, 0x1u);  // 00664018 push 0x01
    Push(c, 0x3F000000u);  // 0066401A push 0x3F000000
    Push(c, 0x3F000000u);  // 0066401F push 0x3F000000
    Push(c, 0x5B1AF321u);  // 00664024 push 0x5B1AF321
    Push(c, c.eax);  // 00664029 push eax
    CallAt(c, R32(0x922A30u), 0x00664030);  // 0066402A call [0x00922A30]
    c.esp = c.esp + 0x14u;  // 00664030 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00664033 lea ecx, [esp+0x10]
    c.ebp = c.eax;  // 00664037 mov ebp, eax
    W32(c.esp + 0x24u, c.ebx);  // 00664039 mov [esp+0x24], ebx
    CallAt(c, 0x0011D640, 0x00664042);  // 0066403D call 0x0011D640
    c.eax = R32(0x921F4Cu);  // 00664042 mov eax, [0x00921F4C]
    if (c.eax != 0) {  // 00664049 jz 0x00664050
        c.ecx = c.eax + 0x4u;  // 0066404B lea ecx, [eax+0x04]
        goto loc_00664052;  // 0066404E jmp 0x00664052
    }
    c.ecx = 0u;  // 00664050 xor ecx, ecx
loc_00664052:
    c.eax = 0x5B1AF321u;  // 00664052 mov eax, 0x5B1AF321
    Push(c, c.eax);  // 00664057 push eax
    Push(c, c.ecx);  // 00664058 push ecx
    c.ecx = R32(c.ecx);  // 00664059 mov ecx, [ecx]
    c.eax = c.esp;  // 0066405B mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0066405D mov [esp+0x20], esp
    W32(c.eax, c.ecx);  // 00664061 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00664068);  // 00664063 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00664068 add esp, 0x08
    Push(c, 0x8138D4u);  // 0066406B push 0x8138D4
    c.ecx = c.esp + 0x14u;  // 00664070 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00664079);  // 00664074 call 0x0011EB50
    c.edx = R32(0x921F4Cu);  // 00664079 mov edx, [0x00921F4C]
    c.eax = R32(c.edx + 0x854u);  // 0066407F mov eax, [edx+0x854]
    Push(c, 0x0u);  // 00664085 push 0x00
    Push(c, 0x0u);  // 00664087 push 0x00
    Push(c, 0x25635B90u);  // 00664089 push 0x25635B90
    c.ecx = c.esp + 0x1Cu;  // 0066408E lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00664092 push ecx
    Push(c, c.eax);  // 00664093 push eax
    W32(c.esp + 0x38u, 0x4u);  // 00664094 mov dword ptr [esp+0x38], 0x04
    CallAt(c, R32(0x9221E4u), 0x006640A2);  // 0066409C call [0x009221E4]
    c.esp = c.esp + 0x14u;  // 006640A2 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006640A5 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 006640A9 mov esi, eax
    W32(c.esp + 0x24u, c.ebx);  // 006640AB mov [esp+0x24], ebx
    CallAt(c, 0x0011D640, 0x006640B4);  // 006640AF call 0x0011D640
    c.edx = R32(0x921F4Cu);  // 006640B4 mov edx, [0x00921F4C]
    c.eax = 0x25635B90u;  // 006640BA mov eax, 0x25635B90
    Push(c, c.eax);  // 006640BF push eax
    Push(c, c.ecx);  // 006640C0 push ecx
    c.ecx = R32(c.edx + 0x854u);  // 006640C1 mov ecx, [edx+0x854]
    c.eax = c.esp;  // 006640C7 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 006640C9 mov [esp+0x20], esp
    W32(c.eax, c.ecx);  // 006640CD mov [eax], ecx
    CallAt(c, 0x0011E570, 0x006640D4);  // 006640CF call 0x0011E570
    c.esp = c.esp + 0x8u;  // 006640D4 add esp, 0x08
    Push(c, 0x8138C8u);  // 006640D7 push 0x8138C8
    c.ecx = c.esp + 0x18u;  // 006640DC lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006640E5);  // 006640E0 call 0x0011EB50
    c.edx = R32(0x921F4Cu);  // 006640E5 mov edx, [0x00921F4C]
    c.eax = R32(c.edx + 0x8E8u);  // 006640EB mov eax, [edx+0x8E8]
    Push(c, 0x0u);  // 006640F1 push 0x00
    Push(c, 0x0u);  // 006640F3 push 0x00
    Push(c, 0x25635B90u);  // 006640F5 push 0x25635B90
    c.ecx = c.esp + 0x20u;  // 006640FA lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 006640FE push ecx
    Push(c, c.eax);  // 006640FF push eax
    W32(c.esp + 0x38u, 0x5u);  // 00664100 mov dword ptr [esp+0x38], 0x05
    CallAt(c, R32(0x9221E4u), 0x0066410E);  // 00664108 call [0x009221E4]
    c.esp = c.esp + 0x14u;  // 0066410E add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 00664111 lea ecx, [esp+0x14]
    c.edi = c.eax;  // 00664115 mov edi, eax
    W32(c.esp + 0x24u, c.ebx);  // 00664117 mov [esp+0x24], ebx
    CallAt(c, 0x0011D640, 0x00664120);  // 0066411B call 0x0011D640
    c.edx = R32(0x921F4Cu);  // 00664120 mov edx, [0x00921F4C]
    c.eax = 0x25635B90u;  // 00664126 mov eax, 0x25635B90
    Push(c, c.eax);  // 0066412B push eax
    Push(c, c.ecx);  // 0066412C push ecx
    c.ecx = R32(c.edx + 0x8E8u);  // 0066412D mov ecx, [edx+0x8E8]
    c.eax = c.esp;  // 00664133 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 00664135 mov [esp+0x20], esp
    W32(c.eax, c.ecx);  // 00664139 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00664140);  // 0066413B call 0x0011E570
    Push(c, 0x3F99999Au);  // 00664140 push 0x3F99999A
    CallAt(c, 0x0011E4F0, 0x0066414A);  // 00664145 call 0x0011E4F0
    Push(c, 0x2BE454FBu);  // 0066414A push 0x2BE454FB
    Push(c, 0xF95C2FCFu);  // 0066414F push 0xF95C2FCF
    Push(c, c.ebp);  // 00664154 push ebp
    CallAt(c, R32(0x922A34u), 0x0066415B);  // 00664155 call [0x00922A34]
    Push(c, c.esi);  // 0066415B push esi
    CallAt(c, R32(0x9221ECu), 0x00664162);  // 0066415C call [0x009221EC]
    Push(c, c.edi);  // 00664162 push edi
    CallAt(c, R32(0x9221ECu), 0x00664169);  // 00664163 call [0x009221EC]
    c.eax = R32(0x921F4Cu);  // 00664169 mov eax, [0x00921F4C]
    c.esp = c.esp + 0x20u;  // 0066416E add esp, 0x20
    if (c.eax != 0) {  // 00664173 jz 0x0066417A
        c.eax = c.eax + 0x4u;  // 00664175 add eax, 0x04
        goto loc_0066417C;  // 00664178 jmp 0x0066417C
    }
    c.eax = 0u;  // 0066417A xor eax, eax
loc_0066417C:
    c.eax = R32(c.eax);  // 0066417C mov eax, [eax]
    Push(c, 0xC40EBC9Fu);  // 0066417E push 0xC40EBC9F
    Push(c, c.eax);  // 00664183 push eax
    CallAt(c, R32(0x9221A4u), 0x0066418A);  // 00664184 call [0x009221A4]
    c.eax = R32(0x921F4Cu);  // 0066418A mov eax, [0x00921F4C]
    c.esp = c.esp + 0x8u;  // 0066418F add esp, 0x08
    if (c.eax != 0) {  // 00664194 jz 0x0066419B
        c.ecx = c.eax + 0x4u;  // 00664196 lea ecx, [eax+0x04]
        goto loc_0066419D;  // 00664199 jmp 0x0066419D
    }
    c.ecx = 0u;  // 0066419B xor ecx, ecx
loc_0066419D:
    c.edx = R32(c.ecx);  // 0066419D mov edx, [ecx]
    c.eax = 0x2BE454FBu;  // 0066419F mov eax, 0x2BE454FB
    Push(c, c.eax);  // 006641A4 push eax
    Push(c, c.ecx);  // 006641A5 push ecx
    c.eax = c.esp;  // 006641A6 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 006641A8 mov [esp+0x20], esp
    W32(c.eax, c.edx);  // 006641AC mov [eax], edx
    CallAt(c, 0x0011E570, 0x006641B3);  // 006641AE call 0x0011E570
    c.eax = R32(0x921F4Cu);  // 006641B3 mov eax, [0x00921F4C]
    c.esp = c.esp + 0x8u;  // 006641B8 add esp, 0x08
    if (c.eax != 0) {  // 006641BD jz 0x006641C4
        c.eax = c.eax + 0x4u;  // 006641BF add eax, 0x04
        goto loc_006641C6;  // 006641C2 jmp 0x006641C6
    }
    c.eax = 0u;  // 006641C4 xor eax, eax
loc_006641C6:
    c.eax = R32(c.eax);  // 006641C6 mov eax, [eax]
    Push(c, 0x87B6FFACu);  // 006641C8 push 0x87B6FFAC
    Push(c, c.eax);  // 006641CD push eax
    CallAt(c, R32(0x9221A4u), 0x006641D4);  // 006641CE call [0x009221A4]
    c.ecx = R32(c.esp + 0x24u);  // 006641D4 mov ecx, [esp+0x24]
    c.esp = c.esp + 0x8u;  // 006641D8 add esp, 0x08
    c.edi = Pop(c);  // 006641DB pop edi
    c.esi = Pop(c);  // 006641DC pop esi
    c.ebp = Pop(c);  // 006641DD pop ebp
    W32(c.fs_base, c.ecx);  // 006641DE mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006641E5 pop ebx
    c.esp = c.esp + 0x18u;  // 006641E6 add esp, 0x18
    return Ret(c);  // 006641E9 ret
}

// BroLvl_troina_DenleyShot (00667AB0): calls the script interface's GScr_GetNode ("targetname", "day_489"), Scr_Wait, the script interface's GScr_SetGoalPosFromNode, Scr_Wait, the script interface's ScrEnt_GetOrigin ("script_origin"), the script interface's GScr_Spawn, the script interface's ScrEnt_GetOrigin, the script interface's ScrEnt_SetOrigin, the script interface's Ent_PlaySoundWithNotify ("denley_flesh") (2 times), the script interface's GScr_PlaySound ("Script_KAR98_Fire"), the script interface's GScr_PlaySound ("Script_KAR98_Ring"), the script interface's ScrEnt_GetHealth, the script interface's GScr_DoDamage; sets to 1 the byte +0x54 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_troina_DenleyShot(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00667AB0 push 0xFFFFFFFF
    Push(c, 0x359024u);  // 00667AB2 push 0x359024
    c.eax = R32(c.fs_base);  // 00667AB7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00667ABD push eax
    W32(c.fs_base, c.esp);  // 00667ABE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x30u;  // 00667AC5 sub esp, 0x30
    Push(c, c.ebp);  // 00667AC8 push ebp
    Push(c, c.esi);  // 00667AC9 push esi
    Push(c, c.edi);  // 00667ACA push edi
    Push(c, 0x82DDA8u);  // 00667ACB push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 00667AD0 lea ecx, [esp+0x14]
    W32(c.esp + 0x18u, 0x0u);  // 00667AD4 mov dword ptr [esp+0x18], 0x00
    CallAt(c, 0x0011EB50, 0x00667AE1);  // 00667ADC call 0x0011EB50
    Push(c, 0x813C48u);  // 00667AE1 push 0x813C48
    c.ecx = c.esp + 0x10u;  // 00667AE6 lea ecx, [esp+0x10]
    W32(c.esp + 0x48u, 0x0u);  // 00667AEA mov dword ptr [esp+0x48], 0x00
    CallAt(c, 0x0011EB50, 0x00667AF7);  // 00667AF2 call 0x0011EB50
    Push(c, 0x0u);  // 00667AF7 push 0x00
    Push(c, 0x0u);  // 00667AF9 push 0x00
    c.eax = c.esp + 0x18u;  // 00667AFB lea eax, [esp+0x18]
    Push(c, c.eax);  // 00667AFF push eax
    c.ecx = c.esp + 0x18u;  // 00667B00 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00667B04 push ecx
    W8(c.esp + 0x54u, uint8_t(0x1u));  // 00667B05 mov byte ptr [esp+0x54], 0x01
    CallAt(c, R32(0x9221CCu), 0x00667B10);  // 00667B0A call [0x009221CC]
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 00667B10 or ebp, 0xFFFFFFFF
    c.esp = c.esp + 0x10u;  // 00667B13 add esp, 0x10
    if (c.eax == c.ebp) {  // 00667B18 jnz 0x00667B1C
        c.eax = 0u;  // 00667B1A xor eax, eax
    }
    c.ecx = c.esp + 0xCu;  // 00667B1C lea ecx, [esp+0x0C]
    W32(c.esp + 0x14u, c.eax);  // 00667B20 mov [esp+0x14], eax
    W8(c.esp + 0x44u, uint8_t(0x0u));  // 00667B24 mov byte ptr [esp+0x44], 0x00
    CallAt(c, 0x0011D640, 0x00667B2E);  // 00667B29 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 00667B2E lea ecx, [esp+0x10]
    W32(c.esp + 0x44u, c.ebp);  // 00667B32 mov [esp+0x44], ebp
    CallAt(c, 0x0011D640, 0x00667B3B);  // 00667B36 call 0x0011D640
    LoadSS(c, 0, R32(c.esp + 0x50u));  // 00667B3B movss xmm0, dword ptr [esp+0x50]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83ECE8u);  // 00667B41 subss xmm0, [0x0083ECE8]
    Push(c, c.ecx);  // 00667B49 push ecx
    W32(c.esp, c.xmm[0].u[0]);  // 00667B4A movss [esp], xmm0
    CallAt(c, 0x0011E4F0, 0x00667B54);  // 00667B4F call 0x0011E4F0
    c.edi = R32(c.esp + 0x50u);  // 00667B54 mov edi, [esp+0x50]
    c.edx = c.esp + 0x18u;  // 00667B58 lea edx, [esp+0x18]
    Push(c, c.edx);  // 00667B5C push edx
    Push(c, c.edi);  // 00667B5D push edi
    CallAt(c, R32(0x922688u), 0x00667B64);  // 00667B5E call [0x00922688]
    Push(c, 0x40A00000u);  // 00667B64 push 0x40A00000
    CallAt(c, 0x0011E4F0, 0x00667B6E);  // 00667B69 call 0x0011E4F0
    c.esp = c.esp + 0x10u;  // 00667B6E add esp, 0x10
    Push(c, 0x83AB88u);  // 00667B71 push 0x83AB88
    c.ecx = c.esp + 0x54u;  // 00667B76 lea ecx, [esp+0x54]
    CallAt(c, 0x0011EB50, 0x00667B7F);  // 00667B7A call 0x0011EB50
    c.eax = c.esp + 0x24u;  // 00667B7F lea eax, [esp+0x24]
    Push(c, c.edi);  // 00667B83 push edi
    Push(c, c.eax);  // 00667B84 push eax
    W32(c.esp + 0x4Cu, 0x2u);  // 00667B85 mov dword ptr [esp+0x4C], 0x02
    CallAt(c, R32(0x922B20u), 0x00667B93);  // 00667B8D call [0x00922B20]
    c.ecx = R32(c.eax);  // 00667B93 mov ecx, [eax]
    W32(c.esp + 0x20u, c.ecx);  // 00667B95 mov [esp+0x20], ecx
    c.edx = R32(c.eax + 0x4u);  // 00667B99 mov edx, [eax+0x04]
    W32(c.esp + 0x24u, c.edx);  // 00667B9C mov [esp+0x24], edx
    c.eax = R32(c.eax + 0x8u);  // 00667BA0 mov eax, [eax+0x08]
    Push(c, 0x0u);  // 00667BA3 push 0x00
    c.ecx = c.esp + 0x24u;  // 00667BA5 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 00667BA9 push ecx
    c.edx = c.esp + 0x60u;  // 00667BAA lea edx, [esp+0x60]
    Push(c, c.edx);  // 00667BAE push edx
    W32(c.esp + 0x34u, c.eax);  // 00667BAF mov [esp+0x34], eax
    CallAt(c, R32(0x9222F0u), 0x00667BB9);  // 00667BB3 call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 00667BB9 add esp, 0x14
    c.ecx = c.esp + 0x50u;  // 00667BBC lea ecx, [esp+0x50]
    c.esi = c.eax;  // 00667BC0 mov esi, eax
    W32(c.esp + 0x44u, c.ebp);  // 00667BC2 mov [esp+0x44], ebp
    CallAt(c, 0x0011D640, 0x00667BCB);  // 00667BC6 call 0x0011D640
    c.eax = c.esp + 0x24u;  // 00667BCB lea eax, [esp+0x24]
    Push(c, c.edi);  // 00667BCF push edi
    Push(c, c.eax);  // 00667BD0 push eax
    CallAt(c, R32(0x922B20u), 0x00667BD7);  // 00667BD1 call [0x00922B20]
    c.ecx = R32(c.eax);  // 00667BD7 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 00667BD9 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00667BDC mov eax, [eax+0x08]
    W32(c.esp + 0x20u, c.ecx);  // 00667BDF mov [esp+0x20], ecx
    LoadSS(c, 2, R32(c.esp + 0x20u));  // 00667BE3 movss xmm2, dword ptr [esp+0x20]
    Push(c, c.ecx);  // 00667BE9 push ecx
    W32(c.esp + 0x28u, c.edx);  // 00667BEA mov [esp+0x28], edx
    LoadSS(c, 1, R32(c.esp + 0x28u));  // 00667BEE movss xmm1, dword ptr [esp+0x28]
    W32(c.esp + 0x2Cu, c.eax);  // 00667BF4 mov [esp+0x2C], eax
    LoadSS(c, 0, R32(c.esp + 0x2Cu));  // 00667BF8 movss xmm0, dword ptr [esp+0x2C]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83F09Cu));  // 00667BFE addss xmm0, [0x0083F09C]
    W32(c.esp + 0x24u, c.xmm[2].u[0]);  // 00667C06 movss [esp+0x24], xmm2
    c.edx = R32(c.esp + 0x24u);  // 00667C0C mov edx, [esp+0x24]
    c.ecx = c.esp;  // 00667C10 mov ecx, esp
    W32(c.ecx, c.edx);  // 00667C12 mov [ecx], edx
    W32(c.esp + 0x28u, c.xmm[1].u[0]);  // 00667C14 movss [esp+0x28], xmm1
    c.eax = R32(c.esp + 0x28u);  // 00667C1A mov eax, [esp+0x28]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00667C1E movss [esp+0x2C], xmm0
    c.edx = R32(c.esp + 0x2Cu);  // 00667C24 mov edx, [esp+0x2C]
    W32(c.ecx + 0x4u, c.eax);  // 00667C28 mov [ecx+0x04], eax
    Push(c, c.esi);  // 00667C2B push esi
    W32(c.ecx + 0x8u, c.edx);  // 00667C2C mov [ecx+0x08], edx
    CallAt(c, R32(0x922B24u), 0x00667C35);  // 00667C2F call [0x00922B24]
    c.esp = c.esp + 0x10u;  // 00667C35 add esp, 0x10
    Push(c, 0x813C38u);  // 00667C38 push 0x813C38
    c.ecx = c.esp + 0x54u;  // 00667C3D lea ecx, [esp+0x54]
    CallAt(c, 0x0011EB50, 0x00667C46);  // 00667C41 call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 00667C46 xorps xmm0, xmm0
    W32(c.esp + 0x44u, 0x3u);  // 00667C49 mov dword ptr [esp+0x44], 0x03
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00667C51 movss [esp+0x18], xmm0
    LoadSS(c, 1, R32(0x83EB34u));  // 00667C57 movss xmm1, dword ptr [0x0083EB34]
    c.eax = R32(c.esp + 0x18u);  // 00667C5F mov eax, [esp+0x18]
    Push(c, 0x0u);  // 00667C63 push 0x00
    W32(c.esp + 0x20u, c.xmm[1].u[0]);  // 00667C65 movss [esp+0x20], xmm1
    c.ecx = R32(c.esp + 0x20u);  // 00667C6B mov ecx, [esp+0x20]
    W32(c.esp + 0x28u, c.eax);  // 00667C6F mov [esp+0x28], eax
    Push(c, 0x0u);  // 00667C73 push 0x00
    c.eax = c.esp + 0x2Cu;  // 00667C75 lea eax, [esp+0x2C]
    W32(c.esp + 0x30u, c.ecx);  // 00667C79 mov [esp+0x30], ecx
    Push(c, c.eax);  // 00667C7D push eax
    c.ecx = c.esp + 0x5Cu;  // 00667C7E lea ecx, [esp+0x5C]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00667C82 movss [esp+0x2C], xmm0
    c.edx = R32(c.esp + 0x2Cu);  // 00667C88 mov edx, [esp+0x2C]
    Push(c, c.ecx);  // 00667C8C push ecx
    Push(c, c.esi);  // 00667C8D push esi
    W32(c.esp + 0x40u, c.edx);  // 00667C8E mov [esp+0x40], edx
    CallAt(c, R32(0x9221E0u), 0x00667C98);  // 00667C92 call [0x009221E0]
    c.esp = c.esp + 0x14u;  // 00667C98 add esp, 0x14
    c.ecx = c.esp + 0x50u;  // 00667C9B lea ecx, [esp+0x50]
    W32(c.esp + 0x44u, c.ebp);  // 00667C9F mov [esp+0x44], ebp
    CallAt(c, 0x0011D640, 0x00667CA8);  // 00667CA3 call 0x0011D640
    Push(c, 0x813C38u);  // 00667CA8 push 0x813C38
    c.ecx = c.esp + 0x54u;  // 00667CAD lea ecx, [esp+0x54]
    CallAt(c, 0x0011EB50, 0x00667CB6);  // 00667CB1 call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 00667CB6 xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x83EB34u));  // 00667CB9 movss xmm1, dword ptr [0x0083EB34]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00667CC1 movss [esp+0x18], xmm0
    c.edx = R32(c.esp + 0x18u);  // 00667CC7 mov edx, [esp+0x18]
    Push(c, 0x0u);  // 00667CCB push 0x00
    W32(c.esp + 0x20u, c.xmm[1].u[0]);  // 00667CCD movss [esp+0x20], xmm1
    c.eax = R32(c.esp + 0x20u);  // 00667CD3 mov eax, [esp+0x20]
    W32(c.esp + 0x28u, c.edx);  // 00667CD7 mov [esp+0x28], edx
    Push(c, 0x0u);  // 00667CDB push 0x00
    c.edx = c.esp + 0x2Cu;  // 00667CDD lea edx, [esp+0x2C]
    W32(c.esp + 0x30u, c.eax);  // 00667CE1 mov [esp+0x30], eax
    Push(c, c.edx);  // 00667CE5 push edx
    c.eax = c.esp + 0x5Cu;  // 00667CE6 lea eax, [esp+0x5C]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00667CEA movss [esp+0x2C], xmm0
    c.ecx = R32(c.esp + 0x2Cu);  // 00667CF0 mov ecx, [esp+0x2C]
    Push(c, c.eax);  // 00667CF4 push eax
    Push(c, c.esi);  // 00667CF5 push esi
    W32(c.esp + 0x58u, 0x4u);  // 00667CF6 mov dword ptr [esp+0x58], 0x04
    W32(c.esp + 0x40u, c.ecx);  // 00667CFE mov [esp+0x40], ecx
    CallAt(c, R32(0x9221E0u), 0x00667D08);  // 00667D02 call [0x009221E0]
    c.esp = c.esp + 0x14u;  // 00667D08 add esp, 0x14
    c.ecx = c.esp + 0x50u;  // 00667D0B lea ecx, [esp+0x50]
    W32(c.esp + 0x44u, c.ebp);  // 00667D0F mov [esp+0x44], ebp
    CallAt(c, 0x0011D640, 0x00667D18);  // 00667D13 call 0x0011D640
    Push(c, 0x813C24u);  // 00667D18 push 0x813C24
    c.ecx = c.esp + 0x54u;  // 00667D1D lea ecx, [esp+0x54]
    CallAt(c, 0x0011EB50, 0x00667D26);  // 00667D21 call 0x0011EB50
    Push(c, 0x0u);  // 00667D26 push 0x00
    Push(c, 0x0u);  // 00667D28 push 0x00
    Push(c, 0x0u);  // 00667D2A push 0x00
    c.ecx = c.esp + 0x5Cu;  // 00667D2C lea ecx, [esp+0x5C]
    Push(c, c.ecx);  // 00667D30 push ecx
    Push(c, c.esi);  // 00667D31 push esi
    W32(c.esp + 0x58u, 0x5u);  // 00667D32 mov dword ptr [esp+0x58], 0x05
    CallAt(c, R32(0x9221DCu), 0x00667D40);  // 00667D3A call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00667D40 add esp, 0x14
    c.ecx = c.esp + 0x50u;  // 00667D43 lea ecx, [esp+0x50]
    W32(c.esp + 0x44u, c.ebp);  // 00667D47 mov [esp+0x44], ebp
    CallAt(c, 0x0011D640, 0x00667D50);  // 00667D4B call 0x0011D640
    Push(c, 0x813C10u);  // 00667D50 push 0x813C10
    c.ecx = c.esp + 0x54u;  // 00667D55 lea ecx, [esp+0x54]
    CallAt(c, 0x0011EB50, 0x00667D5E);  // 00667D59 call 0x0011EB50
    Push(c, 0x0u);  // 00667D5E push 0x00
    Push(c, 0x0u);  // 00667D60 push 0x00
    Push(c, 0x0u);  // 00667D62 push 0x00
    c.edx = c.esp + 0x5Cu;  // 00667D64 lea edx, [esp+0x5C]
    Push(c, c.edx);  // 00667D68 push edx
    Push(c, c.esi);  // 00667D69 push esi
    W32(c.esp + 0x58u, 0x6u);  // 00667D6A mov dword ptr [esp+0x58], 0x06
    CallAt(c, R32(0x9221DCu), 0x00667D78);  // 00667D72 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00667D78 add esp, 0x14
    c.ecx = c.esp + 0x50u;  // 00667D7B lea ecx, [esp+0x50]
    W32(c.esp + 0x44u, c.ebp);  // 00667D7F mov [esp+0x44], ebp
    CallAt(c, 0x0011D640, 0x00667D88);  // 00667D83 call 0x0011D640
    c.xmm[0] = X86Xmm{};  // 00667D88 xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x83EB34u));  // 00667D8B movss xmm1, dword ptr [0x0083EB34]
    Push(c, c.edi);  // 00667D93 push edi
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00667D94 movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[1].u[0]);  // 00667D9A movss [esp+0x38], xmm1
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00667DA0 movss [esp+0x3C], xmm0
    CallAt(c, R32(0x922B90u), 0x00667DAC);  // 00667DA6 call [0x00922B90]
    c.esp = c.esp + 0x4u;  // 00667DAC add esp, 0x04
    c.ecx = c.esp + 0x30u;  // 00667DAF lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 00667DB3 push ecx
    Push(c, c.ecx);  // 00667DB4 push ecx
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00667DB5 cvtsi2ss xmm0, eax
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EB90u));  // 00667DB9 addss xmm0, [0x0083EB90]
    W32(c.esp, c.xmm[0].u[0]);  // 00667DC1 movss [esp], xmm0
    Push(c, c.edi);  // 00667DC6 push edi
    CallAt(c, R32(0x922558u), 0x00667DCD);  // 00667DC7 call [0x00922558]
    c.ecx = R32(c.esp + 0x48u);  // 00667DCD mov ecx, [esp+0x48]
    c.esp = c.esp + 0xCu;  // 00667DD1 add esp, 0x0C
    c.edi = Pop(c);  // 00667DD4 pop edi
    c.esi = Pop(c);  // 00667DD5 pop esi
    W32(c.fs_base, c.ecx);  // 00667DD6 mov fs:[0x00000000], ecx
    c.ebp = Pop(c);  // 00667DDD pop ebp
    c.esp = c.esp + 0x3Cu;  // 00667DDE add esp, 0x3C
    return Ret(c);  // 00667DE1 ret
}

// BroLvl_troina_P47Attack (0066B2F0): calls the script interface's GScr_GetVehicleNode ("targetname"), the script interface's GScr_SpawnVehicle ("p47", "v_p47_nostripes"), the script interface's GScr_Vehicle_AttachPath, the script interface's GScr_Vehicle_StartPath, the script interface's GScr_PlaySound ("p47_attack"), the script interface's GScr_Vehicle_SetSpeed, the script interface's GScr_GetVehicleNode ("targetname"), the script interface's GScr_Vehicle_SetWaitNode, Scr_WaitTill, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_StartThread_ent_i_f_f_i_i_i_PROLOGUE, ScrWait_NotifyName ("reached_end_node"), the script interface's GScr_Delete; threads of BroScr_StukaDropBombsThread, BroScr_PlaneDropBombCall_2; in an SEH frame, its script strings released
void BroLvl_troina_P47Attack(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 0066B2F0 push 0xFFFFFFFF
    Push(c, 0x359354u);  // 0066B2F2 push 0x359354
    c.eax = R32(c.fs_base);  // 0066B2F7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0066B2FD push eax
    W32(c.fs_base, c.esp);  // 0066B2FE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x38u;  // 0066B305 sub esp, 0x38
    Push(c, c.ebx);  // 0066B308 push ebx
    Push(c, c.esi);  // 0066B309 push esi
    c.ebx = 0x2u;  // 0066B30A mov ebx, 0x02
    Push(c, 0x82DDA8u);  // 0066B30F push 0x82DDA8
    c.ecx = c.esp + 0xCu;  // 0066B314 lea ecx, [esp+0x0C]
    W32(c.esp + 0x4Cu, c.ebx);  // 0066B318 mov [esp+0x4C], ebx
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 0066B31C mov dword ptr [esp+0x14], 0xFFFFFFFF
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 0066B324 mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011EB50, 0x0066B331);  // 0066B32C call 0x0011EB50
    Push(c, 0x0u);  // 0066B331 push 0x00
    Push(c, 0x0u);  // 0066B333 push 0x00
    c.eax = c.esp + 0x10u;  // 0066B335 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0066B339 push eax
    c.ecx = c.esp + 0x60u;  // 0066B33A lea ecx, [esp+0x60]
    Push(c, c.ecx);  // 0066B33E push ecx
    W8(c.esp + 0x58u, uint8_t(0x3u));  // 0066B33F mov byte ptr [esp+0x58], 0x03
    CallAt(c, R32(0x9221D0u), 0x0066B34A);  // 0066B344 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 0066B34A add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 0066B34D lea ecx, [esp+0x08]
    W32(c.esp + 0x10u, c.eax);  // 0066B351 mov [esp+0x10], eax
    W8(c.esp + 0x48u, uint8_t((c.ebx & 0xFF)));  // 0066B355 mov byte ptr [esp+0x48], bl
    CallAt(c, 0x0011D640, 0x0066B35E);  // 0066B359 call 0x0011D640
    Push(c, 0x7F82B4u);  // 0066B35E push 0x7F82B4
    c.ecx = c.esp + 0x10u;  // 0066B363 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0066B36C);  // 0066B367 call 0x0011EB50
    Push(c, 0x813D54u);  // 0066B36C push 0x813D54
    c.ecx = c.esp + 0xCu;  // 0066B371 lea ecx, [esp+0x0C]
    W8(c.esp + 0x4Cu, uint8_t(0x4u));  // 0066B375 mov byte ptr [esp+0x4C], 0x04
    CallAt(c, 0x0011EB50, 0x0066B37F);  // 0066B37A call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 0066B37F xorps xmm0, xmm0
    c.edx = R32(0x921F4Cu);  // 0066B382 mov edx, [0x00921F4C]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0066B388 movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0066B38E movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0066B394 movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0066B39A movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0066B3A0 movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0066B3A6 movss [esp+0x3C], xmm0
    c.eax = R32(c.edx + 0x920u);  // 0066B3AC mov eax, [edx+0x920]
    Push(c, c.eax);  // 0066B3B2 push eax
    c.eax = c.esp + 0x2Cu;  // 0066B3B3 lea eax, [esp+0x2C]
    Push(c, c.eax);  // 0066B3B7 push eax
    c.ecx = c.esp + 0x3Cu;  // 0066B3B8 lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 0066B3BC push ecx
    c.edx = c.esp + 0x18u;  // 0066B3BD lea edx, [esp+0x18]
    Push(c, c.edx);  // 0066B3C1 push edx
    c.eax = c.esp + 0x68u;  // 0066B3C2 lea eax, [esp+0x68]
    Push(c, c.eax);  // 0066B3C6 push eax
    c.ecx = c.esp + 0x1Cu;  // 0066B3C7 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0066B3CB push ecx
    W8(c.esp + 0x60u, uint8_t(0x5u));  // 0066B3CC mov byte ptr [esp+0x60], 0x05
    CallAt(c, R32(0x9222FCu), 0x0066B3D7);  // 0066B3D1 call [0x009222FC]
    c.esp = c.esp + 0x18u;  // 0066B3D7 add esp, 0x18
    c.ecx = c.esp + 0x8u;  // 0066B3DA lea ecx, [esp+0x08]
    c.esi = c.eax;  // 0066B3DE mov esi, eax
    W8(c.esp + 0x48u, uint8_t(0x4u));  // 0066B3E0 mov byte ptr [esp+0x48], 0x04
    CallAt(c, 0x0011D640, 0x0066B3EA);  // 0066B3E5 call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 0066B3EA lea ecx, [esp+0x0C]
    W8(c.esp + 0x48u, uint8_t((c.ebx & 0xFF)));  // 0066B3EE mov byte ptr [esp+0x48], bl
    CallAt(c, 0x0011D640, 0x0066B3F7);  // 0066B3F2 call 0x0011D640
    c.edx = c.esp + 0x10u;  // 0066B3F7 lea edx, [esp+0x10]
    Push(c, c.edx);  // 0066B3FB push edx
    Push(c, c.esi);  // 0066B3FC push esi
    CallAt(c, R32(0x92287Cu), 0x0066B403);  // 0066B3FD call [0x0092287C]
    Push(c, c.esi);  // 0066B403 push esi
    CallAt(c, R32(0x922880u), 0x0066B40A);  // 0066B404 call [0x00922880]
    c.esp = c.esp + 0xCu;  // 0066B40A add esp, 0x0C
    Push(c, 0x813D48u);  // 0066B40D push 0x813D48
    c.ecx = c.esp + 0x10u;  // 0066B412 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0066B41B);  // 0066B416 call 0x0011EB50
    Push(c, 0x0u);  // 0066B41B push 0x00
    Push(c, 0x0u);  // 0066B41D push 0x00
    W8(c.esp + 0x50u, uint8_t(0x6u));  // 0066B41F mov byte ptr [esp+0x50], 0x06
    Push(c, 0x0u);  // 0066B424 push 0x00
    c.eax = c.esp + 0x18u;  // 0066B426 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0066B42A push eax
    Push(c, c.esi);  // 0066B42B push esi
    CallAt(c, R32(0x9221DCu), 0x0066B432);  // 0066B42C call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0066B432 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 0066B435 lea ecx, [esp+0x0C]
    W8(c.esp + 0x48u, uint8_t((c.ebx & 0xFF)));  // 0066B439 mov byte ptr [esp+0x48], bl
    CallAt(c, 0x0011D640, 0x0066B442);  // 0066B43D call 0x0011D640
    { uint32_t ea = (uint32_t)(c.esp + 0x60u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 0066B442 fild [esp+0x60]
    Push(c, 0x461C4000u);  // 0066B446 push 0x461C4000
    FstpF(c, c.esp + 0x64u);  // 0066B44B fstp [esp+0x64]
    c.ecx = R32(c.esp + 0x64u);  // 0066B44F mov ecx, [esp+0x64]
    Push(c, c.ecx);  // 0066B453 push ecx
    Push(c, c.esi);  // 0066B454 push esi
    CallAt(c, R32(0x922890u), 0x0066B45B);  // 0066B455 call [0x00922890]
    c.esp = c.esp + 0xCu;  // 0066B45B add esp, 0x0C
    Push(c, 0x82DDA8u);  // 0066B45E push 0x82DDA8
    c.ecx = c.esp + 0x64u;  // 0066B463 lea ecx, [esp+0x64]
    CallAt(c, 0x0011EB50, 0x0066B46C);  // 0066B467 call 0x0011EB50
    Push(c, 0x0u);  // 0066B46C push 0x00
    Push(c, 0x0u);  // 0066B46E push 0x00
    c.edx = c.esp + 0x68u;  // 0066B470 lea edx, [esp+0x68]
    Push(c, c.edx);  // 0066B474 push edx
    c.eax = c.esp + 0x68u;  // 0066B475 lea eax, [esp+0x68]
    Push(c, c.eax);  // 0066B479 push eax
    W8(c.esp + 0x58u, uint8_t(0x7u));  // 0066B47A mov byte ptr [esp+0x58], 0x07
    CallAt(c, R32(0x9221D0u), 0x0066B485);  // 0066B47F call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 0066B485 add esp, 0x10
    c.ecx = c.esp + 0x60u;  // 0066B488 lea ecx, [esp+0x60]
    W32(c.esp + 0x14u, c.eax);  // 0066B48C mov [esp+0x14], eax
    W8(c.esp + 0x48u, uint8_t((c.ebx & 0xFF)));  // 0066B490 mov byte ptr [esp+0x48], bl
    CallAt(c, 0x0011D640, 0x0066B499);  // 0066B494 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 0066B499 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0066B49D push ecx
    Push(c, c.esi);  // 0066B49E push esi
    CallAt(c, R32(0x922888u), 0x0066B4A5);  // 0066B49F call [0x00922888]
    c.esp = c.esp + 0x8u;  // 0066B4A5 add esp, 0x08
    c.eax = 0x1EAC1477u;  // 0066B4A8 mov eax, 0x1EAC1477
    Push(c, c.eax);  // 0066B4AD push eax
    Push(c, c.ecx);  // 0066B4AE push ecx
    c.eax = c.esp;  // 0066B4AF mov eax, esp
    W32(c.esp + 0x68u, c.esp);  // 0066B4B1 mov [esp+0x68], esp
    W32(c.eax, c.esi);  // 0066B4B5 mov [eax], esi
    CallAt(c, 0x0011E570, 0x0066B4BC);  // 0066B4B7 call 0x0011E570
    Push(c, 0x10u);  // 0066B4BC push 0x10
    CallAt(c, R32(0x922928u), 0x0066B4C4);  // 0066B4BE call [0x00922928]
    c.esp = c.esp + 0xCu;  // 0066B4C4 add esp, 0x0C
    ua = c.eax;
    c.ebx = 0x1u;  // 0066B4C9 mov ebx, 0x01
    if (ua != 0) {  // 0066B4CE jz 0x0066B4E5
        W32(c.eax, 0x7F4A1Cu);  // 0066B4D0 mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, 0x1522E0u);  // 0066B4D6 mov dword ptr [eax+0x04], 0x1522E0
        W32(c.eax + 0x8u, c.esi);  // 0066B4DD mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ebx);  // 0066B4E0 mov [eax+0x0C], ebx
        goto loc_0066B4E7;  // 0066B4E3 jmp 0x0066B4E7
    }
    c.eax = 0u;  // 0066B4E5 xor eax, eax
loc_0066B4E7:
    Push(c, 0x0u);  // 0066B4E7 push 0x00
    Push(c, c.eax);  // 0066B4E9 push eax
    Push(c, c.esi);  // 0066B4EA push esi
    Push(c, 0x0u);  // 0066B4EB push 0x00
    Push(c, 0x0u);  // 0066B4ED push 0x00
    Push(c, 0x0u);  // 0066B4EF push 0x00
    CallAt(c, R32(0x92216Cu), 0x0066B4F7);  // 0066B4F1 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0066B4F7 add esp, 0x18
    LoadSS(c, 0, R32(0x83F0E8u));  // 0066B4FA movss xmm0, dword ptr [0x0083F0E8]
    c.edx = c.esp + 0x60u;  // 0066B502 lea edx, [esp+0x60]
    Push(c, c.edx);  // 0066B506 push edx
    c.eax = c.esp + 0x10u;  // 0066B507 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0066B50B push eax
    c.ecx = c.esp + 0x10u;  // 0066B50C lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0066B510 push ecx
    c.edx = c.esp + 0x24u;  // 0066B511 lea edx, [esp+0x24]
    Push(c, c.edx);  // 0066B515 push edx
    c.eax = c.esp + 0x2Cu;  // 0066B516 lea eax, [esp+0x2C]
    Push(c, c.eax);  // 0066B51A push eax
    c.ecx = c.esp + 0x34u;  // 0066B51B lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 0066B51F push ecx
    Push(c, c.ecx);  // 0066B520 push ecx
    c.eax = c.esp;  // 0066B521 mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 0066B523 mov [esp+0x40], esp
    Push(c, 0x171920u);  // 0066B527 push 0x171920
    Push(c, 0x0u);  // 0066B52C push 0x00
    Push(c, 0x0u);  // 0066B52E push 0x00
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0066B530 movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x83EC24u));  // 0066B536 movss xmm0, dword ptr [0x0083EC24]
    Push(c, 0x0u);  // 0066B53E push 0x00
    Push(c, 0x0u);  // 0066B540 push 0x00
    W32(c.esp + 0x90u, 0x1F4u);  // 0066B542 mov dword ptr [esp+0x90], 0x1F4
    W32(c.esp + 0x3Cu, 0x78u);  // 0066B54D mov dword ptr [esp+0x3C], 0x78
    W32(c.esp + 0x38u, 0x80u);  // 0066B555 mov dword ptr [esp+0x38], 0x80
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 0066B55D movss [esp+0x4C], xmm0
    W32(c.esp + 0x50u, c.ebx);  // 0066B563 mov [esp+0x50], ebx
    W32(c.eax, c.esi);  // 0066B567 mov [eax], esi
    CallAt(c, 0x0045B8F0, 0x0066B56E);  // 0066B569 call 0x0045B8F0
    c.esp = c.esp + 0x30u;  // 0066B56E add esp, 0x30
    Push(c, 0x83ABFCu);  // 0066B571 push 0x83ABFC
    Push(c, c.ecx);  // 0066B576 push ecx
    c.eax = c.esp;  // 0066B577 mov eax, esp
    W32(c.esp + 0x68u, c.esp);  // 0066B579 mov [esp+0x68], esp
    W32(c.eax, c.esi);  // 0066B57D mov [eax], esi
    CallAt(c, 0x0011E750, 0x0066B584);  // 0066B57F call 0x0011E750
    Push(c, c.esi);  // 0066B584 push esi
    CallAt(c, R32(0x922540u), 0x0066B58B);  // 0066B585 call [0x00922540]
    c.esp = c.esp + 0xCu;  // 0066B58B add esp, 0x0C
    c.ecx = c.esp + 0x54u;  // 0066B58E lea ecx, [esp+0x54]
    W8(c.esp + 0x48u, uint8_t((c.ebx & 0xFF)));  // 0066B592 mov byte ptr [esp+0x48], bl
    CallAt(c, 0x0011D640, 0x0066B59B);  // 0066B596 call 0x0011D640
    c.ecx = c.esp + 0x58u;  // 0066B59B lea ecx, [esp+0x58]
    W8(c.esp + 0x48u, uint8_t(0x0u));  // 0066B59F mov byte ptr [esp+0x48], 0x00
    CallAt(c, 0x0011D640, 0x0066B5A9);  // 0066B5A4 call 0x0011D640
    c.ecx = c.esp + 0x5Cu;  // 0066B5A9 lea ecx, [esp+0x5C]
    W32(c.esp + 0x48u, 0xFFFFFFFFu);  // 0066B5AD mov dword ptr [esp+0x48], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0066B5BA);  // 0066B5B5 call 0x0011D640
    c.ecx = R32(c.esp + 0x40u);  // 0066B5BA mov ecx, [esp+0x40]
    c.esi = Pop(c);  // 0066B5BE pop esi
    W32(c.fs_base, c.ecx);  // 0066B5BF mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0066B5C6 pop ebx
    c.esp = c.esp + 0x44u;  // 0066B5C7 add esp, 0x44
    return Ret(c);  // 0066B5CA ret
}

// BroLvl_troina_Event6Shermans (0066CAF0): calls Scr_WaitOnObject, the script interface's GScr_GetVehicleNode ("targetname", "day_382"), the script interface's ScrVehNode_GetOrigin ("ShermanTank", "event6_sherman1", "v_sherman"), the script interface's GScr_SpawnVehicle, the script interface's ScrEnt_SetHealth, Scr_StartThread_ent_str_PROLOGUE ("no_turret"), the script interface's GScr_GetVehicleNode ("targetname", "day_908"), the script interface's ScrVehNode_GetOrigin ("ShermanTank", "event6_sherman2", "v_sherman"), the script interface's GScr_SpawnVehicle, the script interface's ScrEnt_SetHealth, Scr_StartThread_ent_str_PROLOGUE ("no_turret"), Scr_Wait, the script interface's Scr_QueueNotify (notify hashes 0xFFFFFFFF, 0x3DCCCCCD); sets to 1 the byte +0x58 of an object it holds (the level object for a notify); threads of BroScr_TankInit_2; in an SEH frame, its script strings released
void BroLvl_troina_Event6Shermans(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0066CAF0 push 0xFFFFFFFF
    Push(c, 0x3594F8u);  // 0066CAF2 push 0x3594F8
    c.eax = R32(c.fs_base);  // 0066CAF7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0066CAFD push eax
    W32(c.fs_base, c.esp);  // 0066CAFE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x34u;  // 0066CB05 sub esp, 0x34
    c.eax = R32(0x921F4Cu);  // 0066CB08 mov eax, [0x00921F4C]
    c.ecx = R32(c.eax + 0x88Cu);  // 0066CB0D mov ecx, [eax+0x88C]
    Push(c, c.ebx);  // 0066CB13 push ebx
    Push(c, c.esi);  // 0066CB14 push esi
    Push(c, c.edi);  // 0066CB15 push edi
    Push(c, c.ecx);  // 0066CB16 push ecx
    CallAt(c, 0x0011E780, 0x0066CB1C);  // 0066CB17 call 0x0011E780
    c.esp = c.esp + 0x4u;  // 0066CB1C add esp, 0x04
    Push(c, 0x82DDA8u);  // 0066CB1F push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 0066CB24 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0066CB2D);  // 0066CB28 call 0x0011EB50
    Push(c, 0x813EA0u);  // 0066CB2D push 0x813EA0
    c.ecx = c.esp + 0x10u;  // 0066CB32 lea ecx, [esp+0x10]
    W32(c.esp + 0x4Cu, 0x0u);  // 0066CB36 mov dword ptr [esp+0x4C], 0x00
    CallAt(c, 0x0011EB50, 0x0066CB43);  // 0066CB3E call 0x0011EB50
    Push(c, 0x0u);  // 0066CB43 push 0x00
    Push(c, 0x0u);  // 0066CB45 push 0x00
    c.edx = c.esp + 0x18u;  // 0066CB47 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0066CB4B push edx
    c.eax = c.esp + 0x18u;  // 0066CB4C lea eax, [esp+0x18]
    Push(c, c.eax);  // 0066CB50 push eax
    W8(c.esp + 0x58u, uint8_t(0x1u));  // 0066CB51 mov byte ptr [esp+0x58], 0x01
    CallAt(c, R32(0x9221D0u), 0x0066CB5C);  // 0066CB56 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 0066CB5C add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 0066CB5F lea ecx, [esp+0x0C]
    c.edi = c.eax;  // 0066CB63 mov edi, eax
    W8(c.esp + 0x48u, uint8_t(0x0u));  // 0066CB65 mov byte ptr [esp+0x48], 0x00
    CallAt(c, 0x0011D640, 0x0066CB6F);  // 0066CB6A call 0x0011D640
    c.esi = c.esi | 0xFFFFFFFFu;  // 0066CB6F or esi, 0xFFFFFFFF
    c.ecx = c.esp + 0x10u;  // 0066CB72 lea ecx, [esp+0x10]
    W32(c.esp + 0x48u, c.esi);  // 0066CB76 mov [esp+0x48], esi
    CallAt(c, 0x0011D640, 0x0066CB7F);  // 0066CB7A call 0x0011D640
    Push(c, 0x7F7930u);  // 0066CB7F push 0x7F7930
    c.ecx = c.esp + 0x18u;  // 0066CB84 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0066CB8D);  // 0066CB88 call 0x0011EB50
    Push(c, 0x813E90u);  // 0066CB8D push 0x813E90
    c.ecx = c.esp + 0x10u;  // 0066CB92 lea ecx, [esp+0x10]
    W32(c.esp + 0x4Cu, 0x2u);  // 0066CB96 mov dword ptr [esp+0x4C], 0x02
    CallAt(c, 0x0011EB50, 0x0066CBA3);  // 0066CB9E call 0x0011EB50
    SetLow8(c.ebx, 0x3u);  // 0066CBA3 mov bl, 0x03
    Push(c, 0x7F790Cu);  // 0066CBA5 push 0x7F790C
    c.ecx = c.esp + 0x14u;  // 0066CBAA lea ecx, [esp+0x14]
    W8(c.esp + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 0066CBAE mov byte ptr [esp+0x4C], bl
    CallAt(c, 0x0011EB50, 0x0066CBB7);  // 0066CBB2 call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 0066CBB7 xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x83EB64u));  // 0066CBBA movss xmm1, dword ptr [0x0083EB64]
    c.ecx = c.esp + 0x34u;  // 0066CBC2 lea ecx, [esp+0x34]
    Push(c, c.edi);  // 0066CBC6 push edi
    Push(c, c.ecx);  // 0066CBC7 push ecx
    W8(c.esp + 0x50u, uint8_t(0x4u));  // 0066CBC8 mov byte ptr [esp+0x50], 0x04
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0066CBCD movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[1].u[0]);  // 0066CBD3 movss [esp+0x28], xmm1
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0066CBD9 movss [esp+0x2C], xmm0
    CallAt(c, R32(0x922AF0u), 0x0066CBE5);  // 0066CBDF call [0x00922AF0]
    c.edx = R32(c.eax);  // 0066CBE5 mov edx, [eax]
    W32(c.esp + 0x30u, c.edx);  // 0066CBE7 mov [esp+0x30], edx
    c.ecx = R32(c.eax + 0x4u);  // 0066CBEB mov ecx, [eax+0x04]
    W32(c.esp + 0x34u, c.ecx);  // 0066CBEE mov [esp+0x34], ecx
    c.edx = R32(c.eax + 0x8u);  // 0066CBF2 mov edx, [eax+0x08]
    Push(c, 0x0u);  // 0066CBF5 push 0x00
    c.eax = c.esp + 0x28u;  // 0066CBF7 lea eax, [esp+0x28]
    Push(c, c.eax);  // 0066CBFB push eax
    c.ecx = c.esp + 0x38u;  // 0066CBFC lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 0066CC00 push ecx
    W32(c.esp + 0x44u, c.edx);  // 0066CC01 mov [esp+0x44], edx
    c.edx = c.esp + 0x28u;  // 0066CC05 lea edx, [esp+0x28]
    Push(c, c.edx);  // 0066CC09 push edx
    c.eax = c.esp + 0x24u;  // 0066CC0A lea eax, [esp+0x24]
    Push(c, c.eax);  // 0066CC0E push eax
    c.ecx = c.esp + 0x2Cu;  // 0066CC0F lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 0066CC13 push ecx
    CallAt(c, R32(0x9222FCu), 0x0066CC1A);  // 0066CC14 call [0x009222FC]
    c.edx = R32(0x921F4Cu);  // 0066CC1A mov edx, [0x00921F4C]
    c.esp = c.esp + 0x20u;  // 0066CC20 add esp, 0x20
    W32(c.edx + 0x944u, c.eax);  // 0066CC23 mov [edx+0x944], eax
    W8(c.esp + 0x48u, uint8_t((c.ebx & 0xFF)));  // 0066CC29 mov byte ptr [esp+0x48], bl
    c.ecx = c.esp + 0x10u;  // 0066CC2D lea ecx, [esp+0x10]
    CallAt(c, 0x0011D640, 0x0066CC36);  // 0066CC31 call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 0066CC36 lea ecx, [esp+0x0C]
    W8(c.esp + 0x48u, uint8_t(0x2u));  // 0066CC3A mov byte ptr [esp+0x48], 0x02
    CallAt(c, 0x0011D640, 0x0066CC44);  // 0066CC3F call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 0066CC44 lea ecx, [esp+0x14]
    W32(c.esp + 0x48u, c.esi);  // 0066CC48 mov [esp+0x48], esi
    CallAt(c, 0x0011D640, 0x0066CC51);  // 0066CC4C call 0x0011D640
    c.eax = R32(0x921F4Cu);  // 0066CC51 mov eax, [0x00921F4C]
    c.ecx = R32(c.eax + 0x944u);  // 0066CC56 mov ecx, [eax+0x944]
    Push(c, 0x3E8u);  // 0066CC5C push 0x3E8
    Push(c, c.ecx);  // 0066CC61 push ecx
    CallAt(c, R32(0x922B94u), 0x0066CC68);  // 0066CC62 call [0x00922B94]
    c.esp = c.esp + 0x8u;  // 0066CC68 add esp, 0x08
    Push(c, 0x7F7820u);  // 0066CC6B push 0x7F7820
    c.ecx = c.esp + 0x18u;  // 0066CC70 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0066CC79);  // 0066CC74 call 0x0011EB50
    c.edx = R32(0x921F4Cu);  // 0066CC79 mov edx, [0x00921F4C]
    Push(c, c.eax);  // 0066CC7F push eax
    Push(c, c.ecx);  // 0066CC80 push ecx
    c.ecx = R32(c.edx + 0x944u);  // 0066CC81 mov ecx, [edx+0x944]
    c.eax = c.esp;  // 0066CC87 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0066CC89 mov [esp+0x18], esp
    Push(c, 0x1673C0u);  // 0066CC8D push 0x1673C0
    Push(c, 0x0u);  // 0066CC92 push 0x00
    Push(c, 0x0u);  // 0066CC94 push 0x00
    Push(c, 0x0u);  // 0066CC96 push 0x00
    Push(c, 0x0u);  // 0066CC98 push 0x00
    W32(c.esp + 0x64u, 0x5u);  // 0066CC9A mov dword ptr [esp+0x64], 0x05
    W32(c.eax, c.ecx);  // 0066CCA2 mov [eax], ecx
    CallAt(c, 0x0045A7C0, 0x0066CCA9);  // 0066CCA4 call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 0066CCA9 add esp, 0x1C
    c.ecx = c.esp + 0x14u;  // 0066CCAC lea ecx, [esp+0x14]
    W32(c.esp + 0x48u, c.esi);  // 0066CCB0 mov [esp+0x48], esi
    CallAt(c, 0x0011D640, 0x0066CCB9);  // 0066CCB4 call 0x0011D640
    Push(c, 0x82DDA8u);  // 0066CCB9 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 0066CCBE lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0066CCC7);  // 0066CCC2 call 0x0011EB50
    c.ebx = 0x6u;  // 0066CCC7 mov ebx, 0x06
    Push(c, 0x813E88u);  // 0066CCCC push 0x813E88
    c.ecx = c.esp + 0x18u;  // 0066CCD1 lea ecx, [esp+0x18]
    W32(c.esp + 0x4Cu, c.ebx);  // 0066CCD5 mov [esp+0x4C], ebx
    CallAt(c, 0x0011EB50, 0x0066CCDE);  // 0066CCD9 call 0x0011EB50
    Push(c, 0x0u);  // 0066CCDE push 0x00
    Push(c, 0x0u);  // 0066CCE0 push 0x00
    c.edx = c.esp + 0x18u;  // 0066CCE2 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0066CCE6 push edx
    c.eax = c.esp + 0x20u;  // 0066CCE7 lea eax, [esp+0x20]
    Push(c, c.eax);  // 0066CCEB push eax
    W8(c.esp + 0x58u, uint8_t(0x7u));  // 0066CCEC mov byte ptr [esp+0x58], 0x07
    CallAt(c, R32(0x9221D0u), 0x0066CCF7);  // 0066CCF1 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 0066CCF7 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 0066CCFA lea ecx, [esp+0x14]
    c.edi = c.eax;  // 0066CCFE mov edi, eax
    W8(c.esp + 0x48u, uint8_t((c.ebx & 0xFF)));  // 0066CD00 mov byte ptr [esp+0x48], bl
    CallAt(c, 0x0011D640, 0x0066CD09);  // 0066CD04 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0066CD09 lea ecx, [esp+0x10]
    W32(c.esp + 0x48u, c.esi);  // 0066CD0D mov [esp+0x48], esi
    CallAt(c, 0x0011D640, 0x0066CD16);  // 0066CD11 call 0x0011D640
    Push(c, 0x7F7930u);  // 0066CD16 push 0x7F7930
    c.ecx = c.esp + 0x10u;  // 0066CD1B lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0066CD24);  // 0066CD1F call 0x0011EB50
    Push(c, 0x813E78u);  // 0066CD24 push 0x813E78
    c.ecx = c.esp + 0x14u;  // 0066CD29 lea ecx, [esp+0x14]
    W32(c.esp + 0x4Cu, 0x8u);  // 0066CD2D mov dword ptr [esp+0x4C], 0x08
    CallAt(c, 0x0011EB50, 0x0066CD3A);  // 0066CD35 call 0x0011EB50
    SetLow8(c.ebx, 0x9u);  // 0066CD3A mov bl, 0x09
    Push(c, 0x7F790Cu);  // 0066CD3C push 0x7F790C
    c.ecx = c.esp + 0x18u;  // 0066CD41 lea ecx, [esp+0x18]
    W8(c.esp + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 0066CD45 mov byte ptr [esp+0x4C], bl
    CallAt(c, 0x0011EB50, 0x0066CD4E);  // 0066CD49 call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 0066CD4E xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x83EDD4u));  // 0066CD51 movss xmm1, dword ptr [0x0083EDD4]
    W8(c.esp + 0x48u, uint8_t(0xAu));  // 0066CD59 mov byte ptr [esp+0x48], 0x0A
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0066CD5E movss [esp+0x28], xmm0
    c.ecx = c.esp + 0x34u;  // 0066CD64 lea ecx, [esp+0x34]
    Push(c, c.edi);  // 0066CD68 push edi
    Push(c, c.ecx);  // 0066CD69 push ecx
    W32(c.esp + 0x34u, c.xmm[1].u[0]);  // 0066CD6A movss [esp+0x34], xmm1
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0066CD70 movss [esp+0x38], xmm0
    CallAt(c, R32(0x922AF0u), 0x0066CD7C);  // 0066CD76 call [0x00922AF0]
    c.edx = R32(c.eax);  // 0066CD7C mov edx, [eax]
    W32(c.esp + 0x24u, c.edx);  // 0066CD7E mov [esp+0x24], edx
    c.ecx = R32(c.eax + 0x4u);  // 0066CD82 mov ecx, [eax+0x04]
    W32(c.esp + 0x28u, c.ecx);  // 0066CD85 mov [esp+0x28], ecx
    c.edx = R32(c.eax + 0x8u);  // 0066CD89 mov edx, [eax+0x08]
    Push(c, 0x0u);  // 0066CD8C push 0x00
    c.eax = c.esp + 0x34u;  // 0066CD8E lea eax, [esp+0x34]
    Push(c, c.eax);  // 0066CD92 push eax
    c.ecx = c.esp + 0x2Cu;  // 0066CD93 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 0066CD97 push ecx
    W32(c.esp + 0x38u, c.edx);  // 0066CD98 mov [esp+0x38], edx
    c.edx = c.esp + 0x20u;  // 0066CD9C lea edx, [esp+0x20]
    Push(c, c.edx);  // 0066CDA0 push edx
    c.eax = c.esp + 0x28u;  // 0066CDA1 lea eax, [esp+0x28]
    Push(c, c.eax);  // 0066CDA5 push eax
    c.ecx = c.esp + 0x30u;  // 0066CDA6 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 0066CDAA push ecx
    CallAt(c, R32(0x9222FCu), 0x0066CDB1);  // 0066CDAB call [0x009222FC]
    c.edx = R32(0x921F4Cu);  // 0066CDB1 mov edx, [0x00921F4C]
    c.esp = c.esp + 0x20u;  // 0066CDB7 add esp, 0x20
    c.ecx = c.esp + 0x14u;  // 0066CDBA lea ecx, [esp+0x14]
    W32(c.edx + 0x8FCu, c.eax);  // 0066CDBE mov [edx+0x8FC], eax
    W8(c.esp + 0x48u, uint8_t((c.ebx & 0xFF)));  // 0066CDC4 mov byte ptr [esp+0x48], bl
    CallAt(c, 0x0011D640, 0x0066CDCD);  // 0066CDC8 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0066CDCD lea ecx, [esp+0x10]
    W8(c.esp + 0x48u, uint8_t(0x8u));  // 0066CDD1 mov byte ptr [esp+0x48], 0x08
    CallAt(c, 0x0011D640, 0x0066CDDB);  // 0066CDD6 call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 0066CDDB lea ecx, [esp+0x0C]
    W32(c.esp + 0x48u, c.esi);  // 0066CDDF mov [esp+0x48], esi
    CallAt(c, 0x0011D640, 0x0066CDE8);  // 0066CDE3 call 0x0011D640
    c.eax = R32(0x921F4Cu);  // 0066CDE8 mov eax, [0x00921F4C]
    c.ecx = R32(c.eax + 0x8FCu);  // 0066CDED mov ecx, [eax+0x8FC]
    Push(c, 0x186A0u);  // 0066CDF3 push 0x186A0
    Push(c, c.ecx);  // 0066CDF8 push ecx
    CallAt(c, R32(0x922B94u), 0x0066CDFF);  // 0066CDF9 call [0x00922B94]
    c.esp = c.esp + 0x8u;  // 0066CDFF add esp, 0x08
    Push(c, 0x7F7820u);  // 0066CE02 push 0x7F7820
    c.ecx = c.esp + 0x1Cu;  // 0066CE07 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0066CE10);  // 0066CE0B call 0x0011EB50
    c.edx = R32(0x921F4Cu);  // 0066CE10 mov edx, [0x00921F4C]
    Push(c, c.eax);  // 0066CE16 push eax
    Push(c, c.ecx);  // 0066CE17 push ecx
    c.ecx = R32(c.edx + 0x8FCu);  // 0066CE18 mov ecx, [edx+0x8FC]
    c.eax = c.esp;  // 0066CE1E mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0066CE20 mov [esp+0x1C], esp
    Push(c, 0x1673C0u);  // 0066CE24 push 0x1673C0
    Push(c, 0x0u);  // 0066CE29 push 0x00
    Push(c, 0x0u);  // 0066CE2B push 0x00
    Push(c, 0x0u);  // 0066CE2D push 0x00
    Push(c, 0x0u);  // 0066CE2F push 0x00
    W32(c.esp + 0x64u, 0xBu);  // 0066CE31 mov dword ptr [esp+0x64], 0x0B
    W32(c.eax, c.ecx);  // 0066CE39 mov [eax], ecx
    CallAt(c, 0x0045A7C0, 0x0066CE40);  // 0066CE3B call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 0066CE40 add esp, 0x1C
    c.ecx = c.esp + 0x18u;  // 0066CE43 lea ecx, [esp+0x18]
    W32(c.esp + 0x48u, c.esi);  // 0066CE47 mov [esp+0x48], esi
    CallAt(c, 0x0011D640, 0x0066CE50);  // 0066CE4B call 0x0011D640
    Push(c, 0x3DCCCCCDu);  // 0066CE50 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x0066CE5A);  // 0066CE55 call 0x0011E4F0
    c.edx = R32(0x921F4Cu);  // 0066CE5A mov edx, [0x00921F4C]
    c.eax = R32(c.edx + 0x944u);  // 0066CE60 mov eax, [edx+0x944]
    Push(c, 0x6730AE8u);  // 0066CE66 push 0x6730AE8
    Push(c, c.eax);  // 0066CE6B push eax
    CallAt(c, R32(0x9221A4u), 0x0066CE72);  // 0066CE6C call [0x009221A4]
    c.ecx = R32(c.esp + 0x4Cu);  // 0066CE72 mov ecx, [esp+0x4C]
    c.esp = c.esp + 0xCu;  // 0066CE76 add esp, 0x0C
    c.edi = Pop(c);  // 0066CE79 pop edi
    c.esi = Pop(c);  // 0066CE7A pop esi
    W32(c.fs_base, c.ecx);  // 0066CE7B mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0066CE82 pop ebx
    c.esp = c.esp + 0x40u;  // 0066CE83 add esp, 0x40
    return Ret(c);  // 0066CE86 ret
}

// BroLvl_troina_DynArray_Resize_IsAlive (00675750): calls DynArray_Resize, the script interface's GScr_IsAlive, the script interface's ScrEnt_GetOrigin, DynArray_Resize, the script interface's ScrEnt_GetOrigin, the script interface's Scr_Abs, the script interface's Scr_Length, the script interface's Scr_VectorNormalize, DynArray_Resize, BroLvl_troina_GetTagOrigin_PhysicsLaunch_Bip01_Neck, Scr_Free; in an SEH frame, its script strings released
void BroLvl_troina_DynArray_Resize_IsAlive(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00675750 push 0xFFFFFFFF
    Push(c, 0x359F04u);  // 00675752 push 0x359F04
    c.eax = R32(c.fs_base);  // 00675757 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0067575D push eax
    W32(c.fs_base, c.esp);  // 0067575E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x64u;  // 00675765 sub esp, 0x64
    Push(c, c.ebx);  // 00675768 push ebx
    Push(c, c.ebp);  // 00675769 push ebp
    Push(c, c.esi);  // 0067576A push esi
    Push(c, c.edi);  // 0067576B push edi
    c.edx = R32(c.esp + 0x90u);  // 0067576C mov edx, [esp+0x90]
    LoadSS(c, 0, R32(0x922EB8u));  // 00675773 movss xmm0, dword ptr [0x00922EB8]
    c.ebp = R32(c.esp + 0x88u);  // 0067577B mov ebp, [esp+0x88]
    c.ebx = 0u;  // 00675782 xor ebx, ebx
    c.eax = 0u;  // 00675784 xor eax, eax
    SetLow8(c.eax, (int32_t(c.edx) > int32_t(c.ebx)) ? 1u : 0u);  // 00675788 setnle al
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0067578B movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00675791 movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00675797 movss [esp+0x28], xmm0
    LoadSS(c, 0, R32(c.esp + 0x98u));  // 0067579D movss xmm0, dword ptr [esp+0x98]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x9Cu);  // 006757A6 subss xmm0, [esp+0x9C]
    W32(c.esp + 0x7Cu, c.ebx);  // 006757AF mov [esp+0x7C], ebx
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 006757B5 movss [esp+0x18], xmm0
    if (ua == ub) goto loc_00675A24;  // 006757BB jz 0x00675A24
    c.esi = 0x1u;  // 006757C1 mov esi, 0x01
    goto loc_006757D0;  // 006757C6 jmp 0x006757D0
loc_006757D0:
    c.ecx = R32(c.esp + 0x90u);  // 006757D0 mov ecx, [esp+0x90]
    c.eax = c.esi - 0x1u;  // 006757D7 lea eax, [esi-0x01]
    if (c.eax >= c.ecx) {  // 006757DC jb 0x006757F6
        c.eax = c.esi + 0x3u;  // 006757DE lea eax, [esi+0x03]
        Push(c, c.eax);  // 006757E1 push eax
        Push(c, c.esi);  // 006757E2 push esi
        c.ecx = c.esp + 0x90u;  // 006757E3 lea ecx, [esp+0x90]
        CallAt(c, 0x00015A90, 0x006757EF);  // 006757EA call 0x00015A90
        c.ebp = R32(c.esp + 0x88u);  // 006757EF mov ebp, [esp+0x88]
    }
    c.edi = c.ebx + c.ebp * 1;  // 006757F6 lea edi, [ebx+ebp*1]
    c.eax = c.edi;  // 006757F9 mov eax, edi
    c.eax = R32(c.eax);  // 006757FB mov eax, [eax]
    Push(c, c.eax);  // 006757FD push eax
    CallAt(c, R32(0x922210u), 0x00675804);  // 006757FE call [0x00922210]
    c.esp = c.esp + 0x4u;  // 00675804 add esp, 0x04
    if (c.eax == 0) goto loc_00675A07;  // 00675809 jz 0x00675A07
    c.ecx = R32(c.esp + 0x84u);  // 0067580F mov ecx, [esp+0x84]
    Push(c, c.ecx);  // 00675816 push ecx
    c.edx = c.esp + 0x60u;  // 00675817 lea edx, [esp+0x60]
    Push(c, c.edx);  // 0067581B push edx
    CallAt(c, R32(0x922B20u), 0x00675822);  // 0067581C call [0x00922B20]
    c.ecx = R32(c.eax);  // 00675822 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 00675824 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00675827 mov eax, [eax+0x08]
    W32(c.esp + 0x4Cu, c.ecx);  // 0067582A mov [esp+0x4C], ecx
    c.ecx = R32(c.esp + 0x98u);  // 0067582E mov ecx, [esp+0x98]
    W32(c.esp + 0x54u, c.eax);  // 00675835 mov [esp+0x54], eax
    c.eax = c.esi - 0x1u;  // 00675839 lea eax, [esi-0x01]
    c.esp = c.esp + 0x8u;  // 0067583C add esp, 0x08
    ua = c.eax; ub = c.ecx;
    W32(c.esp + 0x48u, c.edx);  // 00675841 mov [esp+0x48], edx
    if (ua >= ub) {  // 00675845 jb 0x00675862
        c.ecx = c.esi + 0x3u;  // 00675847 lea ecx, [esi+0x03]
        Push(c, c.ecx);  // 0067584A push ecx
        Push(c, c.esi);  // 0067584B push esi
        c.ecx = c.esp + 0x90u;  // 0067584C lea ecx, [esp+0x90]
        CallAt(c, 0x00015A90, 0x00675858);  // 00675853 call 0x00015A90
        c.ebp = R32(c.esp + 0x88u);  // 00675858 mov ebp, [esp+0x88]
        c.edi = c.ebx + c.ebp * 1;  // 0067585F lea edi, [ebx+ebp*1]
    }
    c.eax = c.edi;  // 00675862 mov eax, edi
    c.edx = R32(c.eax);  // 00675864 mov edx, [eax]
    Push(c, c.edx);  // 00675866 push edx
    c.eax = c.esp + 0x6Cu;  // 00675867 lea eax, [esp+0x6C]
    Push(c, c.eax);  // 0067586B push eax
    CallAt(c, R32(0x922B20u), 0x00675872);  // 0067586C call [0x00922B20]
    c.ecx = R32(c.eax);  // 00675872 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 00675874 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00675877 mov eax, [eax+0x08]
    W32(c.esp + 0x48u, c.eax);  // 0067587A mov [esp+0x48], eax
    LoadSS(c, 0, R32(c.esp + 0x48u));  // 0067587E movss xmm0, dword ptr [esp+0x48]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x54u);  // 00675884 subss xmm0, [esp+0x54]
    W32(c.esp + 0x40u, c.ecx);  // 0067588A mov [esp+0x40], ecx
    LoadSS(c, 2, R32(c.esp + 0x40u));  // 0067588E movss xmm2, dword ptr [esp+0x40]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esp + 0x4Cu);  // 00675894 subss xmm2, [esp+0x4C]
    W32(c.esp + 0x44u, c.edx);  // 0067589A mov [esp+0x44], edx
    LoadSS(c, 1, R32(c.esp + 0x44u));  // 0067589E movss xmm1, dword ptr [esp+0x44]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x50u);  // 006758A4 subss xmm1, [esp+0x50]
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 006758AA movss [esp+0x60], xmm0
    c.eax = R32(c.esp + 0x60u);  // 006758B0 mov eax, [esp+0x60]
    W32(c.esp + 0x58u, c.xmm[2].u[0]);  // 006758B4 movss [esp+0x58], xmm2
    c.ecx = R32(c.esp + 0x58u);  // 006758BA mov ecx, [esp+0x58]
    W32(c.esp + 0x5Cu, c.xmm[1].u[0]);  // 006758BE movss [esp+0x5C], xmm1
    c.edx = R32(c.esp + 0x5Cu);  // 006758C4 mov edx, [esp+0x5C]
    Push(c, c.eax);  // 006758C8 push eax
    W32(c.esp + 0x2Cu, c.ecx);  // 006758C9 mov [esp+0x2C], ecx
    W32(c.esp + 0x30u, c.edx);  // 006758CD mov [esp+0x30], edx
    W32(c.esp + 0x34u, c.eax);  // 006758D1 mov [esp+0x34], eax
    CallAt(c, R32(0x922260u), 0x006758DB);  // 006758D5 call [0x00922260]
    FstpF(c, c.esp + 0x34u);  // 006758DB fstp [esp+0x34]
    c.eax = c.esp + 0x2Cu;  // 006758DF lea eax, [esp+0x2C]
    Push(c, c.eax);  // 006758E3 push eax
    CallAt(c, R32(0x922270u), 0x006758EA);  // 006758E4 call [0x00922270]
    c.ecx = R32(c.esp + 0xA4u);  // 006758EA mov ecx, [esp+0xA4]
    FstpF(c, c.esp + 0xACu);  // 006758F1 fstp [esp+0xAC]
    c.edx = R32(c.esp + 0xACu);  // 006758F8 mov edx, [esp+0xAC]
    W32(c.esp + 0x20u, c.edx);  // 006758FF mov [esp+0x20], edx
    LoadSS(c, 0, R32(c.esp + 0x20u));  // 00675903 movss xmm0, dword ptr [esp+0x20]
    c.esp = c.esp + 0x10u;  // 00675909 add esp, 0x10
    W32(c.esp + 0x14u, c.ecx);  // 0067590C mov [esp+0x14], ecx
    if (c.xmm[0].f[0] > F(c.esp + 0x14u)) {  // 00675915 jbe 0x0067591E
        c.eax = 0x1u;  // 00675917 mov eax, 0x01
        goto loc_00675920;  // 0067591C jmp 0x00675920
    }
    c.eax = 0u;  // 0067591E xor eax, eax
loc_00675920:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00675920 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 0067592B lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00675A07;  // 0067592F jp 0x00675A07
    LoadSS(c, 0, R32(0x922EB8u));  // 00675935 movss xmm0, dword ptr [0x00922EB8]
    c.eax = c.esp + 0x20u;  // 0067593D lea eax, [esp+0x20]
    Push(c, c.eax);  // 00675941 push eax
    c.ecx = c.esp + 0x30u;  // 00675942 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 00675946 push ecx
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00675947 movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0067594D movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00675953 movss [esp+0x3C], xmm0
    CallAt(c, R32(0x922280u), 0x0067595F);  // 00675959 call [0x00922280]
    c.edx = R32(c.esp + 0x34u);  // 0067595F mov edx, [esp+0x34]
    c.eax = R32(c.esp + 0x38u);  // 00675963 mov eax, [esp+0x38]
    c.ecx = R32(c.esp + 0x3Cu);  // 00675967 mov ecx, [esp+0x3C]
    LoadSS(c, 0, R32(c.esp + 0xA4u));  // 0067596B movss xmm0, dword ptr [esp+0xA4]
    c.xmm[0].f[0] = c.xmm[0].f[0] / F(c.esp + 0x9Cu);  // 00675974 divss xmm0, [esp+0x9C]
    LoadSS(c, 1, R32(c.esp + 0xA0u));  // 0067597D movss xmm1, dword ptr [esp+0xA0]
    W32(c.esp + 0x28u, c.edx);  // 00675986 mov [esp+0x28], edx
    c.edx = R32(c.esp + 0x20u);  // 0067598A mov edx, [esp+0x20]
    W32(c.esp + 0x2Cu, c.eax);  // 0067598E mov [esp+0x2C], eax
    W32(c.esp + 0x30u, c.ecx);  // 00675992 mov [esp+0x30], ecx
    c.ecx = R32(c.esp + 0x98u);  // 00675996 mov ecx, [esp+0x98]
    W32(c.esp + 0x1Cu, c.edx);  // 0067599D mov [esp+0x1C], edx
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x1Cu));  // 006759A1 mulss xmm0, [esp+0x1C]
    c.eax = c.esi - 0x1u;  // 006759A7 lea eax, [esi-0x01]
    c.esp = c.esp + 0x8u;  // 006759AA add esp, 0x08
    ua = c.eax; ub = c.ecx;
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 006759AF subss xmm1, xmm0
    W32(c.esp + 0x1Cu, c.xmm[1].u[0]);  // 006759B3 movss [esp+0x1C], xmm1
    if (ua >= ub) {  // 006759B9 jb 0x006759D6
        c.eax = c.esi + 0x3u;  // 006759BB lea eax, [esi+0x03]
        Push(c, c.eax);  // 006759BE push eax
        Push(c, c.esi);  // 006759BF push esi
        c.ecx = c.esp + 0x90u;  // 006759C0 lea ecx, [esp+0x90]
        CallAt(c, 0x00015A90, 0x006759CC);  // 006759C7 call 0x00015A90
        c.ebp = R32(c.esp + 0x88u);  // 006759CC mov ebp, [esp+0x88]
        c.edi = c.ebx + c.ebp * 1;  // 006759D3 lea edi, [ebx+ebp*1]
    }
    c.ecx = R32(c.esp + 0x1Cu);  // 006759D6 mov ecx, [esp+0x1C]
    c.eax = R32(c.esp + 0x20u);  // 006759DA mov eax, [esp+0x20]
    Push(c, c.ecx);  // 006759DE push ecx
    c.ecx = R32(c.esp + 0x28u);  // 006759DF mov ecx, [esp+0x28]
    c.esp = c.esp - 0xCu;  // 006759E3 sub esp, 0x0C
    c.edx = c.esp;  // 006759E6 mov edx, esp
    W32(c.edx, c.eax);  // 006759E8 mov [edx], eax
    c.eax = R32(c.esp + 0x38u);  // 006759EA mov eax, [esp+0x38]
    W32(c.edx + 0x4u, c.ecx);  // 006759EE mov [edx+0x04], ecx
    Push(c, c.ecx);  // 006759F1 push ecx
    c.ecx = R32(c.edi);  // 006759F2 mov ecx, [edi]
    W32(c.edx + 0x8u, c.eax);  // 006759F4 mov [edx+0x08], eax
    c.eax = c.esp;  // 006759F7 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 006759F9 mov [esp+0x28], esp
    W32(c.eax, c.ecx);  // 006759FD mov [eax], ecx
    CallAt(c, 0x006694F0, 0x00675A04);  // 006759FF call 0x006694F0
    c.esp = c.esp + 0x14u;  // 00675A04 add esp, 0x14
loc_00675A07:
    c.edi = R32(c.esp + 0x90u);  // 00675A07 mov edi, [esp+0x90]
    c.esi = c.esi + 1u;  // 00675A0E inc esi
    c.eax = 0u;  // 00675A0F xor eax, eax
    c.ebx = c.ebx + 0x4u;  // 00675A11 add ebx, 0x04
    c.edx = c.esi - 0x1u;  // 00675A14 lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.edi)) ? 1u : 0u);  // 00675A19 setl al
    if (c.eax != 0) goto loc_006757D0;  // 00675A1E jnz 0x006757D0
loc_00675A24:
    ua = c.ebp;
    W32(c.esp + 0x7Cu, 0xFFFFFFFFu);  // 00675A26 mov dword ptr [esp+0x7C], 0xFFFFFFFF
    if (ua != 0) {  // 00675A2E jz 0x00675A39
        Push(c, c.ebp);  // 00675A30 push ebp
        CallAt(c, 0x002F5E10, 0x00675A36);  // 00675A31 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00675A36 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x74u);  // 00675A39 mov ecx, [esp+0x74]
    c.edi = Pop(c);  // 00675A3D pop edi
    c.esi = Pop(c);  // 00675A3E pop esi
    c.ebp = Pop(c);  // 00675A3F pop ebp
    W32(c.fs_base, c.ecx);  // 00675A40 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00675A47 pop ebx
    c.esp = c.esp + 0x70u;  // 00675A48 add esp, 0x70
    return Ret(c);  // 00675A4B ret
}

// BroLvl_troina_ScrIface_Alloc_CreateThread_TRO_E03L02_HAW_NobodyMove (006767C0): calls the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_PlaySoundWithNotify ("TRO_E03L02_HAW_NobodyMove"), Scr_WaitFrames, Scr_Wait, BroLvl_troina_SetMgBurstTimesB, the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_GetOrigin, the script interface's GScr_AnimScriptedNoNotify, Scr_Wait, BroLvl_troina_SetMgBurstTimesA, Scr_Wait, the script interface's Scr_QueueNotify, BroLvl_troina_SetMgBurstTimesB, Scr_Wait, Scr_WaitTill, Scr_Wait, the script interface's GScr_PlaySoundWithNotify ("TRO_E03L06_HAW_YouAndKell"), Scr_WaitFrames, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Wait (notify hashes 0xFFFFFFFF, 0x3A873F32, 0x3F800000, 0xD8F46512, 0x3FC00000, 0x3F000000, 0x40000000, 0x40A00000); in an SEH frame, its script strings released
void BroLvl_troina_ScrIface_Alloc_CreateThread_TRO_E03L02_HAW_NobodyMove(X86Context& c) {
    c.eax = R32(c.fs_base);  // 006767C0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 006767C6 push 0xFFFFFFFF
    Push(c, 0x359FF2u);  // 006767C8 push 0x359FF2
    Push(c, c.eax);  // 006767CD push eax
    c.eax = R32(0x921F4Cu);  // 006767CE mov eax, [0x00921F4C]
    W32(c.fs_base, c.esp);  // 006767D3 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x34u;  // 006767DA sub esp, 0x34
    Push(c, c.esi);  // 006767DD push esi
    c.esi = R32(c.eax + 0x8E8u);  // 006767DE mov esi, [eax+0x8E8]
    Push(c, 0xCu);  // 006767E4 push 0x0C
    CallAt(c, R32(0x922928u), 0x006767EC);  // 006767E6 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006767EC add esp, 0x04
    if (c.eax != 0) {  // 006767F1 jz 0x00676805
        W32(c.eax, 0x7F5BA0u);  // 006767F3 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x663BB0u);  // 006767F9 mov dword ptr [eax+0x04], 0x663BB0
        W32(c.eax + 0x8u, c.esi);  // 00676800 mov [eax+0x08], esi
        goto loc_00676807;  // 00676803 jmp 0x00676807
    }
    c.eax = 0u;  // 00676805 xor eax, eax
loc_00676807:
    Push(c, 0x0u);  // 00676807 push 0x00
    Push(c, c.eax);  // 00676809 push eax
    Push(c, c.esi);  // 0067680A push esi
    Push(c, 0x0u);  // 0067680B push 0x00
    Push(c, 0x0u);  // 0067680D push 0x00
    Push(c, 0x0u);  // 0067680F push 0x00
    CallAt(c, R32(0x92216Cu), 0x00676817);  // 00676811 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00676817 add esp, 0x18
    Push(c, 0x814850u);  // 0067681A push 0x814850
    c.ecx = c.esp + 0x8u;  // 0067681F lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00676828);  // 00676823 call 0x0011EB50
    c.ecx = R32(0x921F4Cu);  // 00676828 mov ecx, [0x00921F4C]
    c.eax = R32(c.ecx + 0x8E8u);  // 0067682E mov eax, [ecx+0x8E8]
    Push(c, 0x0u);  // 00676834 push 0x00
    Push(c, 0x3A873F32u);  // 00676836 push 0x3A873F32
    c.edx = c.esp + 0xCu;  // 0067683B lea edx, [esp+0x0C]
    Push(c, c.edx);  // 0067683F push edx
    Push(c, c.eax);  // 00676840 push eax
    W32(c.esp + 0x50u, 0x0u);  // 00676841 mov dword ptr [esp+0x50], 0x00
    CallAt(c, R32(0x92220Cu), 0x0067684F);  // 00676849 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0067684F add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 00676852 lea ecx, [esp+0x04]
    W32(c.esp + 0x40u, 0xFFFFFFFFu);  // 00676856 mov dword ptr [esp+0x40], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00676863);  // 0067685E call 0x0011D640
    Push(c, 0x0u);  // 00676863 push 0x00
    CallAt(c, 0x0011E540, 0x0067686A);  // 00676865 call 0x0011E540
    Push(c, 0x3F800000u);  // 0067686A push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x00676874);  // 0067686F call 0x0011E4F0
    c.eax = R32(0x921F4Cu);  // 00676874 mov eax, [0x00921F4C]
    c.esp = c.esp + 0x8u;  // 00676879 add esp, 0x08
    if (c.eax != 0) {  // 0067687E jz 0x00676885
        c.ecx = c.eax + 0x4u;  // 00676880 lea ecx, [eax+0x04]
        goto loc_00676887;  // 00676883 jmp 0x00676887
    }
    c.ecx = 0u;  // 00676885 xor ecx, ecx
loc_00676887:
    Push(c, c.ecx);  // 00676887 push ecx
    c.ecx = R32(c.ecx);  // 00676888 mov ecx, [ecx]
    c.eax = c.esp;  // 0067688A mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 0067688C mov [esp+0x08], esp
    W32(c.eax, c.ecx);  // 00676890 mov [eax], ecx
    CallAt(c, 0x00665130, 0x00676897);  // 00676892 call 0x00665130
    c.edx = R32(0x921F4Cu);  // 00676897 mov edx, [0x00921F4C]
    c.eax = R32(c.edx + 0x8E8u);  // 0067689D mov eax, [edx+0x8E8]
    c.esi = R32(0x8CA4C8u);  // 006768A3 mov esi, [0x008CA4C8]
    Push(c, c.eax);  // 006768A9 push eax
    c.ecx = c.esp + 0x28u;  // 006768AA lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 006768AE push ecx
    CallAt(c, R32(0x922BA0u), 0x006768B5);  // 006768AF call [0x00922BA0]
    c.edx = R32(c.eax);  // 006768B5 mov edx, [eax]
    W32(c.esp + 0x14u, c.edx);  // 006768B7 mov [esp+0x14], edx
    c.ecx = R32(c.eax + 0x4u);  // 006768BB mov ecx, [eax+0x04]
    W32(c.esp + 0x18u, c.ecx);  // 006768BE mov [esp+0x18], ecx
    c.edx = R32(c.eax + 0x8u);  // 006768C2 mov edx, [eax+0x08]
    c.eax = R32(0x921F4Cu);  // 006768C5 mov eax, [0x00921F4C]
    W32(c.esp + 0x1Cu, c.edx);  // 006768CA mov [esp+0x1C], edx
    c.ecx = R32(c.eax + 0x8E8u);  // 006768CE mov ecx, [eax+0x8E8]
    Push(c, c.ecx);  // 006768D4 push ecx
    c.edx = c.esp + 0x3Cu;  // 006768D5 lea edx, [esp+0x3C]
    Push(c, c.edx);  // 006768D9 push edx
    CallAt(c, R32(0x922B20u), 0x006768E0);  // 006768DA call [0x00922B20]
    c.ecx = R32(c.eax);  // 006768E0 mov ecx, [eax]
    W32(c.esp + 0x28u, c.ecx);  // 006768E2 mov [esp+0x28], ecx
    c.edx = R32(c.eax + 0x4u);  // 006768E6 mov edx, [eax+0x04]
    c.ecx = R32(0x921F4Cu);  // 006768E9 mov ecx, [0x00921F4C]
    W32(c.esp + 0x2Cu, c.edx);  // 006768EF mov [esp+0x2C], edx
    c.eax = R32(c.eax + 0x8u);  // 006768F3 mov eax, [eax+0x08]
    Push(c, c.esi);  // 006768F6 push esi
    W32(c.esp + 0x34u, c.eax);  // 006768F7 mov [esp+0x34], eax
    c.eax = R32(c.ecx + 0x8E8u);  // 006768FB mov eax, [ecx+0x8E8]
    c.edx = c.esp + 0x20u;  // 00676901 lea edx, [esp+0x20]
    Push(c, c.edx);  // 00676905 push edx
    c.ecx = c.esp + 0x30u;  // 00676906 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 0067690A push ecx
    Push(c, 0xD8F46512u);  // 0067690B push 0xD8F46512
    Push(c, c.eax);  // 00676910 push eax
    CallAt(c, R32(0x9224C0u), 0x00676917);  // 00676911 call [0x009224C0]
    Push(c, 0x3F800000u);  // 00676917 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x00676921);  // 0067691C call 0x0011E4F0
    c.eax = R32(0x921F4Cu);  // 00676921 mov eax, [0x00921F4C]
    c.esp = c.esp + 0x2Cu;  // 00676926 add esp, 0x2C
    if (c.eax != 0) {  // 0067692B jz 0x00676932
        c.ecx = c.eax + 0x4u;  // 0067692D lea ecx, [eax+0x04]
        goto loc_00676934;  // 00676930 jmp 0x00676934
    }
    c.ecx = 0u;  // 00676932 xor ecx, ecx
loc_00676934:
    LoadSS(c, 0, R32(0x83EAF4u));  // 00676934 movss xmm0, dword ptr [0x0083EAF4]
    Push(c, c.ecx);  // 0067693C push ecx
    c.eax = c.esp;  // 0067693D mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 0067693F mov [esp+0x08], esp
    W32(c.eax, c.xmm[0].u[0]);  // 00676943 movss [eax], xmm0
    c.edx = R32(c.ecx);  // 00676947 mov edx, [ecx]
    Push(c, c.ecx);  // 00676949 push ecx
    c.eax = c.esp;  // 0067694A mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 0067694C mov [esp+0x0C], esp
    W32(c.eax, c.edx);  // 00676950 mov [eax], edx
    CallAt(c, 0x006650B0, 0x00676957);  // 00676952 call 0x006650B0
    Push(c, 0x3FC00000u);  // 00676957 push 0x3FC00000
    CallAt(c, 0x0011E4F0, 0x00676961);  // 0067695C call 0x0011E4F0
    c.eax = R32(0x921F4Cu);  // 00676961 mov eax, [0x00921F4C]
    c.esp = c.esp + 0xCu;  // 00676966 add esp, 0x0C
    if (c.eax != 0) {  // 0067696B jz 0x00676972
        c.eax = c.eax + 0x4u;  // 0067696D add eax, 0x04
        goto loc_00676974;  // 00676970 jmp 0x00676974
    }
    c.eax = 0u;  // 00676972 xor eax, eax
loc_00676974:
    c.eax = R32(c.eax);  // 00676974 mov eax, [eax]
    Push(c, 0xA2CE57Bu);  // 00676976 push 0xA2CE57B
    Push(c, c.eax);  // 0067697B push eax
    CallAt(c, R32(0x9221A4u), 0x00676982);  // 0067697C call [0x009221A4]
    c.eax = R32(0x921F4Cu);  // 00676982 mov eax, [0x00921F4C]
    c.esp = c.esp + 0x8u;  // 00676987 add esp, 0x08
    if (c.eax != 0) {  // 0067698C jz 0x00676993
        c.ecx = c.eax + 0x4u;  // 0067698E lea ecx, [eax+0x04]
        goto loc_00676995;  // 00676991 jmp 0x00676995
    }
    c.ecx = 0u;  // 00676993 xor ecx, ecx
loc_00676995:
    Push(c, c.ecx);  // 00676995 push ecx
    c.ecx = R32(c.ecx);  // 00676996 mov ecx, [ecx]
    c.eax = c.esp;  // 00676998 mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 0067699A mov [esp+0x08], esp
    W32(c.eax, c.ecx);  // 0067699E mov [eax], ecx
    CallAt(c, 0x00665130, 0x006769A5);  // 006769A0 call 0x00665130
    Push(c, 0x3F000000u);  // 006769A5 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x006769AF);  // 006769AA call 0x0011E4F0
    c.eax = R32(0x921F4Cu);  // 006769AF mov eax, [0x00921F4C]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x86Au)));  // 006769B4 mov cl, byte ptr [eax+0x86A]
    c.esp = c.esp + 0x8u;  // 006769BA add esp, 0x08
    if ((c.ecx & 0xFF) == 0) {  // 006769BF jnz 0x006769E5
        c.edx = R32(c.eax + 0x4u);  // 006769C1 mov edx, [eax+0x04]
        c.ecx = 0x4741D19Cu;  // 006769C4 mov ecx, 0x4741D19C
        Push(c, c.ecx);  // 006769C9 push ecx
        Push(c, c.ecx);  // 006769CA push ecx
        c.ecx = c.esp;  // 006769CB mov ecx, esp
        W32(c.esp + 0xCu, c.esp);  // 006769CD mov [esp+0x0C], esp
        W32(c.ecx, c.edx);  // 006769D1 mov [ecx], edx
        CallAt(c, 0x0011E570, 0x006769D8);  // 006769D3 call 0x0011E570
        Push(c, 0x40000000u);  // 006769D8 push 0x40000000
        CallAt(c, 0x0011E4F0, 0x006769E2);  // 006769DD call 0x0011E4F0
        c.esp = c.esp + 0xCu;  // 006769E2 add esp, 0x0C
    }
    Push(c, 0x814834u);  // 006769E5 push 0x814834
    c.ecx = c.esp + 0x8u;  // 006769EA lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x006769F3);  // 006769EE call 0x0011EB50
    c.eax = R32(0x921F4Cu);  // 006769F3 mov eax, [0x00921F4C]
    c.eax = R32(c.eax + 0x8E8u);  // 006769F8 mov eax, [eax+0x8E8]
    Push(c, 0x0u);  // 006769FE push 0x00
    Push(c, 0x3A873F32u);  // 00676A00 push 0x3A873F32
    c.ecx = c.esp + 0xCu;  // 00676A05 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 00676A09 push ecx
    Push(c, c.eax);  // 00676A0A push eax
    W32(c.esp + 0x50u, 0x1u);  // 00676A0B mov dword ptr [esp+0x50], 0x01
    CallAt(c, R32(0x92220Cu), 0x00676A19);  // 00676A13 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 00676A19 add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 00676A1C lea ecx, [esp+0x04]
    W32(c.esp + 0x40u, 0xFFFFFFFFu);  // 00676A20 mov dword ptr [esp+0x40], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00676A2D);  // 00676A28 call 0x0011D640
    Push(c, 0x0u);  // 00676A2D push 0x00
    CallAt(c, 0x0011E540, 0x00676A34);  // 00676A2F call 0x0011E540
    c.eax = R32(0x921F4Cu);  // 00676A34 mov eax, [0x00921F4C]
    c.esp = c.esp + 0x4u;  // 00676A39 add esp, 0x04
    if (c.eax != 0) {  // 00676A3E jz 0x00676A45
        c.eax = c.eax + 0x4u;  // 00676A40 add eax, 0x04
        goto loc_00676A47;  // 00676A43 jmp 0x00676A47
    }
    c.eax = 0u;  // 00676A45 xor eax, eax
loc_00676A47:
    c.esi = R32(c.eax);  // 00676A47 mov esi, [eax]
    Push(c, 0xCu);  // 00676A49 push 0x0C
    CallAt(c, R32(0x922928u), 0x00676A51);  // 00676A4B call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00676A51 add esp, 0x04
    if (c.eax != 0) {  // 00676A56 jz 0x00676A6A
        W32(c.eax, 0x7F5BA0u);  // 00676A58 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x670DF0u);  // 00676A5E mov dword ptr [eax+0x04], 0x670DF0
        W32(c.eax + 0x8u, c.esi);  // 00676A65 mov [eax+0x08], esi
        goto loc_00676A6C;  // 00676A68 jmp 0x00676A6C
    }
    c.eax = 0u;  // 00676A6A xor eax, eax
loc_00676A6C:
    Push(c, 0x0u);  // 00676A6C push 0x00
    Push(c, c.eax);  // 00676A6E push eax
    Push(c, c.esi);  // 00676A6F push esi
    Push(c, 0x0u);  // 00676A70 push 0x00
    Push(c, 0x0u);  // 00676A72 push 0x00
    Push(c, 0x0u);  // 00676A74 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00676A7C);  // 00676A76 call [0x0092216C]
    Push(c, 0x40A00000u);  // 00676A7C push 0x40A00000
    CallAt(c, 0x0011E4F0, 0x00676A86);  // 00676A81 call 0x0011E4F0
    c.ecx = R32(c.esp + 0x54u);  // 00676A86 mov ecx, [esp+0x54]
    c.esp = c.esp + 0x1Cu;  // 00676A8A add esp, 0x1C
    W32(c.fs_base, c.ecx);  // 00676A8D mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00676A94 pop esi
    c.esp = c.esp + 0x40u;  // 00676A95 add esp, 0x40
    return Ret(c);  // 00676A98 ret
}

// BroLvl_troina_Event6BelltowerGerman (0067E3A0): calls the script interface's GScr_GetEntArray ("event6_belltower_german"), the script interface's GScr_ForceSpawn, the script interface's ScrActor_SetInt_1308, the script interface's ScrActor_SetFloat_d4, the script interface's ScrSentient_SetFloat_18, the script interface's ScrEnt_SetHealth, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Wait, the script interface's GScr_PlaySoundWithNotify, the script interface's ScrEnt_GetOrigin, BroScr_ForceShoot, Scr_WaitTill, the script interface's GScr_IsAlive, Mission_Call128430_Undef, Scr_Wait, the script interface's GScr_PlaySoundWithNotify ("BAN_BLO_Ievenimpressmys"); in an SEH frame, its script strings released
void BroLvl_troina_Event6BelltowerGerman(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0067E3A0 push 0xFFFFFFFF
    Push(c, 0x35A875u);  // 0067E3A2 push 0x35A875
    c.eax = R32(c.fs_base);  // 0067E3A7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0067E3AD push eax
    W32(c.fs_base, c.esp);  // 0067E3AE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x1Cu;  // 0067E3B5 sub esp, 0x1C
    Push(c, c.esi);  // 0067E3B8 push esi
    Push(c, c.edi);  // 0067E3B9 push edi
    Push(c, 0x8150E8u);  // 0067E3BA push 0x8150E8
    c.ecx = c.esp + 0xCu;  // 0067E3BF lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0067E3C8);  // 0067E3C3 call 0x0011EB50
    Push(c, 0x0u);  // 0067E3C8 push 0x00
    Push(c, 0x0u);  // 0067E3CA push 0x00
    Push(c, 0x0u);  // 0067E3CC push 0x00
    c.eax = c.esp + 0x14u;  // 0067E3CE lea eax, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 0067E3D2 push 0xD786B4C
    Push(c, c.eax);  // 0067E3D7 push eax
    W32(c.esp + 0x40u, 0x0u);  // 0067E3D8 mov dword ptr [esp+0x40], 0x00
    CallAt(c, R32(0x9221C4u), 0x0067E3E6);  // 0067E3E0 call [0x009221C4]
    c.edi = c.edi | 0xFFFFFFFFu;  // 0067E3E6 or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 0067E3E9 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 0067E3EC lea ecx, [esp+0x08]
    c.esi = c.eax;  // 0067E3F0 mov esi, eax
    W32(c.esp + 0x2Cu, c.edi);  // 0067E3F2 mov [esp+0x2C], edi
    CallAt(c, 0x0011D640, 0x0067E3FB);  // 0067E3F6 call 0x0011D640
    Push(c, 0x0u);  // 0067E3FB push 0x00
    Push(c, c.esi);  // 0067E3FD push esi
    CallAt(c, R32(0x922520u), 0x0067E404);  // 0067E3FE call [0x00922520]
    c.esi = c.eax;  // 0067E404 mov esi, eax
    Push(c, 0x0u);  // 0067E406 push 0x00
    Push(c, c.esi);  // 0067E408 push esi
    CallAt(c, R32(0x922D24u), 0x0067E40F);  // 0067E409 call [0x00922D24]
    Push(c, 0x3F59999Au);  // 0067E40F push 0x3F59999A
    Push(c, c.esi);  // 0067E414 push esi
    CallAt(c, R32(0x922C5Cu), 0x0067E41B);  // 0067E415 call [0x00922C5C]
    Push(c, 0x42000000u);  // 0067E41B push 0x42000000
    Push(c, c.esi);  // 0067E420 push esi
    CallAt(c, R32(0x922DF4u), 0x0067E427);  // 0067E421 call [0x00922DF4]
    Push(c, 0x1u);  // 0067E427 push 0x01
    Push(c, c.esi);  // 0067E429 push esi
    CallAt(c, R32(0x922B94u), 0x0067E430);  // 0067E42A call [0x00922B94]
    Push(c, 0xCu);  // 0067E430 push 0x0C
    CallAt(c, R32(0x922928u), 0x0067E438);  // 0067E432 call [0x00922928]
    c.esp = c.esp + 0x2Cu;  // 0067E438 add esp, 0x2C
    if (c.eax != 0) {  // 0067E43D jz 0x0067E451
        W32(c.eax, 0x7F5BA0u);  // 0067E43F mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x67CA80u);  // 0067E445 mov dword ptr [eax+0x04], 0x67CA80
        W32(c.eax + 0x8u, c.esi);  // 0067E44C mov [eax+0x08], esi
        goto loc_0067E453;  // 0067E44F jmp 0x0067E453
    }
    c.eax = 0u;  // 0067E451 xor eax, eax
loc_0067E453:
    Push(c, 0x0u);  // 0067E453 push 0x00
    Push(c, c.eax);  // 0067E455 push eax
    Push(c, c.esi);  // 0067E456 push esi
    Push(c, 0x0u);  // 0067E457 push 0x00
    Push(c, 0x0u);  // 0067E459 push 0x00
    Push(c, 0x0u);  // 0067E45B push 0x00
    CallAt(c, R32(0x92216Cu), 0x0067E463);  // 0067E45D call [0x0092216C]
    Push(c, 0x40400000u);  // 0067E463 push 0x40400000
    CallAt(c, 0x0011E4F0, 0x0067E46D);  // 0067E468 call 0x0011E4F0
    c.esp = c.esp + 0x1Cu;  // 0067E46D add esp, 0x1C
    Push(c, 0x8150D8u);  // 0067E470 push 0x8150D8
    c.ecx = c.esp + 0xCu;  // 0067E475 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0067E47E);  // 0067E479 call 0x0011EB50
    c.ecx = R32(0x921F4Cu);  // 0067E47E mov ecx, [0x00921F4C]
    c.eax = R32(c.ecx + 0x854u);  // 0067E484 mov eax, [ecx+0x854]
    Push(c, 0x0u);  // 0067E48A push 0x00
    Push(c, 0x3A873F32u);  // 0067E48C push 0x3A873F32
    c.edx = c.esp + 0x10u;  // 0067E491 lea edx, [esp+0x10]
    Push(c, c.edx);  // 0067E495 push edx
    Push(c, c.eax);  // 0067E496 push eax
    W32(c.esp + 0x3Cu, 0x1u);  // 0067E497 mov dword ptr [esp+0x3C], 0x01
    CallAt(c, R32(0x92220Cu), 0x0067E4A5);  // 0067E49F call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0067E4A5 add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 0067E4A8 lea ecx, [esp+0x08]
    W32(c.esp + 0x2Cu, c.edi);  // 0067E4AC mov [esp+0x2C], edi
    CallAt(c, 0x0011D640, 0x0067E4B5);  // 0067E4B0 call 0x0011D640
    Push(c, c.ecx);  // 0067E4B5 push ecx
    c.eax = c.esp;  // 0067E4B6 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 0067E4B8 mov [esp+0x0C], esp
    Push(c, c.ecx);  // 0067E4BC push ecx
    W32(c.eax, 0x1u);  // 0067E4BD mov dword ptr [eax], 0x01
    c.ecx = R32(0x922E84u);  // 0067E4C3 mov ecx, [0x00922E84]
    c.eax = c.esp;  // 0067E4C9 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 0067E4CB mov [esp+0x10], esp
    Push(c, c.ecx);  // 0067E4CF push ecx
    W32(c.eax, c.ecx);  // 0067E4D0 mov [eax], ecx
    W32(c.esp + 0x14u, c.esp);  // 0067E4D2 mov [esp+0x14], esp
    c.eax = c.esp;  // 0067E4D6 mov eax, esp
    Push(c, c.ecx);  // 0067E4D8 push ecx
    c.ecx = c.esp;  // 0067E4D9 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 0067E4DB mov [esp+0x18], esp
    Push(c, 0x922E90u);  // 0067E4DF push 0x922E90
    W32(c.eax, 0x0u);  // 0067E4E4 mov dword ptr [eax], 0x00
    CallAt(c, 0x0011D5E0, 0x0067E4EF);  // 0067E4EA call 0x0011D5E0
    LoadSS(c, 0, R32(0x83EC9Cu));  // 0067E4EF movss xmm0, dword ptr [0x0083EC9C]
    Push(c, c.ecx);  // 0067E4F7 push ecx
    c.eax = c.esp;  // 0067E4F8 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 0067E4FA mov [esp+0x24], esp
    c.edx = c.esp + 0x2Cu;  // 0067E4FE lea edx, [esp+0x2C]
    Push(c, c.esi);  // 0067E502 push esi
    Push(c, c.edx);  // 0067E503 push edx
    W32(c.esp + 0x48u, 0x2u);  // 0067E504 mov dword ptr [esp+0x48], 0x02
    W32(c.eax, c.xmm[0].u[0]);  // 0067E50C movss [eax], xmm0
    CallAt(c, R32(0x922B20u), 0x0067E516);  // 0067E510 call [0x00922B20]
    c.edx = R32(c.eax);  // 0067E516 mov edx, [eax]
    Push(c, c.ecx);  // 0067E518 push ecx
    c.ecx = c.esp;  // 0067E519 mov ecx, esp
    W32(c.ecx, c.edx);  // 0067E51B mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 0067E51D mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0067E520 mov eax, [eax+0x08]
    W32(c.ecx + 0x4u, c.edx);  // 0067E523 mov [ecx+0x04], edx
    Push(c, c.ecx);  // 0067E526 push ecx
    W32(c.ecx + 0x8u, c.eax);  // 0067E527 mov [ecx+0x08], eax
    c.ecx = R32(0x921F4Cu);  // 0067E52A mov ecx, [0x00921F4C]
    c.edx = R32(c.ecx + 0x854u);  // 0067E530 mov edx, [ecx+0x854]
    c.eax = c.esp;  // 0067E536 mov eax, esp
    W32(c.eax, c.edx);  // 0067E538 mov [eax], edx
    c.eax = c.esp + 0x38u;  // 0067E53A lea eax, [esp+0x38]
    W32(c.esp + 0x34u, c.esp);  // 0067E53E mov [esp+0x34], esp
    Push(c, c.eax);  // 0067E542 push eax
    W32(c.esp + 0x54u, c.edi);  // 0067E543 mov [esp+0x54], edi
    CallAt(c, 0x001D5410, 0x0067E54C);  // 0067E547 call 0x001D5410
    c.eax = R32(0x921F4Cu);  // 0067E54C mov eax, [0x00921F4C]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x8E0u)));  // 0067E551 mov cl, byte ptr [eax+0x8E0]
    c.esp = c.esp + 0x28u;  // 0067E557 add esp, 0x28
    if ((c.ecx & 0xFF) == 0) {  // 0067E55C jnz 0x0067E578
        c.edx = R32(c.eax + 0x4u);  // 0067E55E mov edx, [eax+0x04]
        c.ecx = 0xCA61D10Eu;  // 0067E561 mov ecx, 0xCA61D10E
        Push(c, c.ecx);  // 0067E566 push ecx
        Push(c, c.ecx);  // 0067E567 push ecx
        c.ecx = c.esp;  // 0067E568 mov ecx, esp
        W32(c.esp + 0x1Cu, c.esp);  // 0067E56A mov [esp+0x1C], esp
        W32(c.ecx, c.edx);  // 0067E56E mov [ecx], edx
        CallAt(c, 0x0011E570, 0x0067E575);  // 0067E570 call 0x0011E570
        c.esp = c.esp + 0x8u;  // 0067E575 add esp, 0x08
    }
    Push(c, c.esi);  // 0067E578 push esi
    CallAt(c, R32(0x922210u), 0x0067E57F);  // 0067E579 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 0067E57F add esp, 0x04
    if (c.eax != 0) {  // 0067E584 jz 0x0067E5E0
        LoadSS(c, 0, R32(0x83EBF0u));  // 0067E586 movss xmm0, dword ptr [0x0083EBF0]
        LoadSS(c, 1, R32(0x83EB38u));  // 0067E58E movss xmm1, dword ptr [0x0083EB38]
        Push(c, c.ecx);  // 0067E596 push ecx
        c.eax = c.esp;  // 0067E597 mov eax, esp
        W32(c.eax, c.xmm[0].u[0]);  // 0067E599 movss [eax], xmm0
        c.xmm[0] = X86Xmm{};  // 0067E59D xorps xmm0, xmm0
        W32(c.esp + 0x18u, c.esp);  // 0067E5A0 mov [esp+0x18], esp
        c.esp = c.esp - 0xCu;  // 0067E5A4 sub esp, 0x0C
        W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0067E5A7 movss [esp+0x28], xmm0
        c.ecx = R32(c.esp + 0x28u);  // 0067E5AD mov ecx, [esp+0x28]
        c.eax = c.esp;  // 0067E5B1 mov eax, esp
        W32(c.eax, c.ecx);  // 0067E5B3 mov [eax], ecx
        W32(c.esp + 0x2Cu, c.xmm[1].u[0]);  // 0067E5B5 movss [esp+0x2C], xmm1
        c.edx = R32(c.esp + 0x2Cu);  // 0067E5BB mov edx, [esp+0x2C]
        W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0067E5BF movss [esp+0x30], xmm0
        c.ecx = R32(c.esp + 0x30u);  // 0067E5C5 mov ecx, [esp+0x30]
        W32(c.eax + 0x4u, c.edx);  // 0067E5C9 mov [eax+0x04], edx
        Push(c, c.ecx);  // 0067E5CC push ecx
        W32(c.eax + 0x8u, c.ecx);  // 0067E5CD mov [eax+0x08], ecx
        c.eax = c.esp;  // 0067E5D0 mov eax, esp
        W32(c.esp + 0x28u, c.esp);  // 0067E5D2 mov [esp+0x28], esp
        W32(c.eax, c.esi);  // 0067E5D6 mov [eax], esi
        CallAt(c, 0x00132B40, 0x0067E5DD);  // 0067E5D8 call 0x00132B40
        c.esp = c.esp + 0x14u;  // 0067E5DD add esp, 0x14
    }
    Push(c, 0x3F800000u);  // 0067E5E0 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x0067E5EA);  // 0067E5E5 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0067E5EA add esp, 0x04
    Push(c, 0x810BB4u);  // 0067E5ED push 0x810BB4
    c.ecx = c.esp + 0x10u;  // 0067E5F2 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0067E5FB);  // 0067E5F6 call 0x0011EB50
    c.edx = R32(0x921F4Cu);  // 0067E5FB mov edx, [0x00921F4C]
    c.eax = R32(c.edx + 0x854u);  // 0067E601 mov eax, [edx+0x854]
    Push(c, 0x0u);  // 0067E607 push 0x00
    Push(c, 0x3A873F32u);  // 0067E609 push 0x3A873F32
    c.ecx = c.esp + 0x14u;  // 0067E60E lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0067E612 push ecx
    Push(c, c.eax);  // 0067E613 push eax
    W32(c.esp + 0x3Cu, 0x3u);  // 0067E614 mov dword ptr [esp+0x3C], 0x03
    CallAt(c, R32(0x92220Cu), 0x0067E622);  // 0067E61C call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0067E622 add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 0067E625 lea ecx, [esp+0x0C]
    W32(c.esp + 0x2Cu, c.edi);  // 0067E629 mov [esp+0x2C], edi
    CallAt(c, 0x0011D640, 0x0067E632);  // 0067E62D call 0x0011D640
    c.ecx = R32(c.esp + 0x24u);  // 0067E632 mov ecx, [esp+0x24]
    c.edi = Pop(c);  // 0067E636 pop edi
    W32(c.fs_base, c.ecx);  // 0067E637 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0067E63E pop esi
    c.esp = c.esp + 0x28u;  // 0067E63F add esp, 0x28
    return Ret(c);  // 0067E642 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00663EF0) { decomp::BroLvl_troina_Event1Intro(ctx); }
DECOMP_FUNC(00667AB0) { decomp::BroLvl_troina_DenleyShot(ctx); }
DECOMP_FUNC(0066B2F0) { decomp::BroLvl_troina_P47Attack(ctx); }
DECOMP_FUNC(0066CAF0) { decomp::BroLvl_troina_Event6Shermans(ctx); }
DECOMP_FUNC(00675750) { decomp::BroLvl_troina_DynArray_Resize_IsAlive(ctx); }
DECOMP_FUNC(006767C0) { decomp::BroLvl_troina_ScrIface_Alloc_CreateThread_TRO_E03L02_HAW_NobodyMove(ctx); }
DECOMP_FUNC(0067E3A0) { decomp::BroLvl_troina_Event6BelltowerGerman(ctx); }
