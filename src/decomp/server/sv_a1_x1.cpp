// server/sv: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// FxSystem_FreeLevel (002991C0): the level's effects system (eax) emptied: its effects (components and blocks)
// freed, its +0x808 objects deleted (vtable slot 0 with 1) and the 64 script strings at +0xB1C released, last first
// (in: EAX)
void FxSystem_FreeLevel(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebx);  // 002991C0 push ebx
    Push(c, c.esi);  // 002991C1 push esi
    c.esi = c.eax;  // 002991C2 mov esi, eax
    c.eax = R32(c.esi);  // 002991C4 mov eax, [esi]
    c.ebx = 0u;  // 002991C6 xor ebx, ebx
    ua = c.eax;
    Push(c, c.edi);  // 002991CA push edi
    if (int32_t(ua) == 0) goto loc_002991F5;  // 002991CB jbe 0x002991F5
    Push(c, c.ebp);  // 002991CD push ebp
    c.ebp = c.esi + 0x4u;  // 002991CE lea ebp, [esi+0x04]
loc_002991D1:
    c.edi = R32(c.ebp);  // 002991D1 mov edi, [ebp]
    if (c.edi != 0) {  // 002991D6 jz 0x002991EA
        Push(c, c.edi);  // 002991D8 push edi
        CallAt(c, 0x00296D10, 0x002991DE);  // 002991D9 call 0x00296D10
        c.ecx = R32(0x95F5BCu);  // 002991DE mov ecx, [0x0095F5BC]
        Push(c, c.edi);  // 002991E4 push edi
        CallAt(c, 0x00044910, 0x002991EA);  // 002991E5 call 0x00044910
    }
    c.eax = R32(c.esi);  // 002991EA mov eax, [esi]
    c.ebx = c.ebx + 1u;  // 002991EC inc ebx
    c.ebp = c.ebp + 0x4u;  // 002991ED add ebp, 0x04
    if (c.ebx < c.eax) goto loc_002991D1;  // 002991F2 jb 0x002991D1
    c.ebp = Pop(c);  // 002991F4 pop ebp
loc_002991F5:
    c.eax = R32(c.esi + 0x804u);  // 002991F5 mov eax, [esi+0x804]
    c.ebx = 0u;  // 002991FB xor ebx, ebx
    if (int32_t(c.eax) == 0) goto loc_00299221;  // 002991FF jbe 0x00299221
    c.edi = c.esi + 0x808u;  // 00299201 lea edi, [esi+0x808]
loc_00299207:
    c.ecx = R32(c.edi);  // 00299207 mov ecx, [edi]
    if (c.ecx != 0) {  // 0029920B jz 0x00299213
        c.eax = R32(c.ecx);  // 0029920D mov eax, [ecx]
        Push(c, 0x1u);  // 0029920F push 0x01
        CallAt(c, R32(c.eax), 0x00299213);  // 00299211 call [eax]
    }
    c.eax = R32(c.esi + 0x804u);  // 00299213 mov eax, [esi+0x804]
    c.ebx = c.ebx + 1u;  // 00299219 inc ebx
    c.edi = c.edi + 0x4u;  // 0029921A add edi, 0x04
    if (c.ebx < c.eax) goto loc_00299207;  // 0029921F jb 0x00299207
loc_00299221:
    c.esi = c.esi + 0x8F1Cu;  // 00299221 add esi, 0x8F1C
    c.edi = 0x40u;  // 00299227 mov edi, 0x40
    // 0029922C lea esp, [esp] (filler)
loc_00299230:
    c.esi = c.esi - 0x210u;  // 00299230 sub esi, 0x210
    c.ecx = c.esi;  // 00299236 mov ecx, esi
    CallAt(c, 0x0011D640, 0x0029923D);  // 00299238 call 0x0011D640
    c.edi = c.edi - 1u;  // 0029923D dec edi
    if (c.edi != 0) goto loc_00299230;  // 0029923E jnz 0x00299230
    c.edi = Pop(c);  // 00299240 pop edi
    c.esi = Pop(c);  // 00299241 pop esi
    c.ebx = Pop(c);  // 00299242 pop ebx
    return Ret(c);  // 00299243 ret
}

// LevelPersist_Free (002C1FF0): the level's persistent data freed (in: EAX)
void LevelPersist_Free(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebx);  // 002C1FF0 push ebx
    Push(c, c.esi);  // 002C1FF1 push esi
    Push(c, c.edi);  // 002C1FF2 push edi
    c.edi = c.eax;  // 002C1FF3 mov edi, eax
    c.eax = R32(c.edi + 0x580u);  // 002C1FF5 mov eax, [edi+0x580]
    c.ebx = 0u;  // 002C1FFB xor ebx, ebx
    if (c.eax != c.ebx) {  // 002C1FFF jz 0x002C200A
        Push(c, c.eax);  // 002C2001 push eax
        CallAt(c, 0x000428D0, 0x002C2007);  // 002C2002 call 0x000428D0
        c.esp = c.esp + 0x4u;  // 002C2007 add esp, 0x04
    }
    c.esi = c.edi + 0x570u;  // 002C200A lea esi, [edi+0x570]
    W32(c.edi + 0x580u, c.ebx);  // 002C2010 mov [edi+0x580], ebx
    W32(c.edi + 0x584u, c.ebx);  // 002C2016 mov [edi+0x584], ebx
    W32(c.edi + 0x588u, c.ebx);  // 002C201C mov [edi+0x588], ebx
    CallAt(c, 0x00015810, 0x002C2027);  // 002C2022 call 0x00015810
    c.eax = R32(c.esi + 0x4u);  // 002C2027 mov eax, [esi+0x04]
    Push(c, c.eax);  // 002C202A push eax
    CallAt(c, 0x000428D0, 0x002C2030);  // 002C202B call 0x000428D0
    W32(c.esi + 0x4u, c.ebx);  // 002C2030 mov [esi+0x04], ebx
    c.eax = R32(c.edi + 0x560u);  // 002C2033 mov eax, [edi+0x560]
    c.esp = c.esp + 0x4u;  // 002C2039 add esp, 0x04
    if (c.eax != c.ebx) {  // 002C203E jz 0x002C204F
        Push(c, c.eax);  // 002C2040 push eax
        CallAt(c, 0x000939B0, 0x002C2046);  // 002C2041 call 0x000939B0
        c.esp = c.esp + 0x4u;  // 002C2046 add esp, 0x04
        W32(c.edi + 0x560u, c.ebx);  // 002C2049 mov [edi+0x560], ebx
    }
    Push(c, c.ebp);  // 002C204F push ebp
    c.ecx = c.edi + 0x55Cu;  // 002C2050 lea ecx, [edi+0x55C]
    CallAt(c, 0x0011D640, 0x002C205B);  // 002C2056 call 0x0011D640
    c.ecx = c.edi + 0x558u;  // 002C205B lea ecx, [edi+0x558]
    CallAt(c, 0x0011D640, 0x002C2066);  // 002C2061 call 0x0011D640
    c.esi = c.edi + 0x554u;  // 002C2066 lea esi, [edi+0x554]
    c.ebp = 0x10u;  // 002C206C mov ebp, 0x10
loc_002C2071:
    c.esi = c.esi - 0x1Cu;  // 002C2071 sub esi, 0x1C
    c.ecx = c.esi;  // 002C2074 mov ecx, esi
    CallAt(c, 0x0011D640, 0x002C207B);  // 002C2076 call 0x0011D640
    c.ebp = c.ebp - 1u;  // 002C207B dec ebp
    if (c.ebp != 0) goto loc_002C2071;  // 002C207C jnz 0x002C2071
    c.eax = R32(c.edi + 0x364u);  // 002C207E mov eax, [edi+0x364]
    ua = c.eax; ub = c.ebx;
    c.ebp = Pop(c);  // 002C2086 pop ebp
    if (ua != ub) {  // 002C2087 jz 0x002C2092
        Push(c, c.eax);  // 002C2089 push eax
        CallAt(c, 0x000428D0, 0x002C208F);  // 002C208A call 0x000428D0
        c.esp = c.esp + 0x4u;  // 002C208F add esp, 0x04
    }
    c.esi = c.edi + 0x354u;  // 002C2092 lea esi, [edi+0x354]
    W32(c.edi + 0x364u, c.ebx);  // 002C2098 mov [edi+0x364], ebx
    W32(c.edi + 0x368u, c.ebx);  // 002C209E mov [edi+0x368], ebx
    W32(c.edi + 0x36Cu, c.ebx);  // 002C20A4 mov [edi+0x36C], ebx
    CallAt(c, 0x00015810, 0x002C20AF);  // 002C20AA call 0x00015810
    c.ecx = R32(c.esi + 0x4u);  // 002C20AF mov ecx, [esi+0x04]
    Push(c, c.ecx);  // 002C20B2 push ecx
    CallAt(c, 0x000428D0, 0x002C20B8);  // 002C20B3 call 0x000428D0
    W32(c.esi + 0x4u, c.ebx);  // 002C20B8 mov [esi+0x04], ebx
    c.esi = c.edi + 0x20u;  // 002C20BB lea esi, [edi+0x20]
    c.esp = c.esp + 0x4u;  // 002C20BE add esp, 0x04
    c.edi = 0x6u;  // 002C20C1 mov edi, 0x06
loc_002C20C6:
    c.esi = c.esi - 0x4u;  // 002C20C6 sub esi, 0x04
    c.ecx = c.esi;  // 002C20C9 mov ecx, esi
    CallAt(c, 0x0011D640, 0x002C20D0);  // 002C20CB call 0x0011D640
    c.edi = c.edi - 1u;  // 002C20D0 dec edi
    if (c.edi != 0) goto loc_002C20C6;  // 002C20D1 jnz 0x002C20C6
    c.edi = Pop(c);  // 002C20D3 pop edi
    c.esi = Pop(c);  // 002C20D4 pop esi
    c.ebx = Pop(c);  // 002C20D5 pop ebx
    return Ret(c);  // 002C20D6 ret
}

// SetSkill (002C5140)
// the skill settings: g_player_maxhealth (0x00832ff8) and g_gameskill (0x00832fec, va("%i") 0x008325b8), and
// 0x0082c89c set to "2" while the 0x0093f800 cvar is on. eax as the game leaves it
void SetSkill(X86Context& c) {
    Push(c, 0x1u);  // 002C5140 push 0x01
    Push(c, 0x832FE0u);  // 002C5142 push 0x832FE0
    Push(c, 0x832FF8u);  // 002C5147 push 0x832FF8
    CallAt(c, 0x0029C030, 0x002C5151);  // 002C514C call 0x0029C030
    Push(c, 0x2u);  // 002C5151 push 0x02
    Push(c, 0x8325B8u);  // 002C5153 push 0x8325B8
    CallAt(c, 0x002A93D0, 0x002C515D);  // 002C5158 call 0x002A93D0
    Push(c, 0x1u);  // 002C515D push 0x01
    Push(c, c.eax);  // 002C515F push eax
    Push(c, 0x832FECu);  // 002C5160 push 0x832FEC
    CallAt(c, 0x0029C030, 0x002C516A);  // 002C5165 call 0x0029C030
    c.eax = R32(0x93F800u);  // 002C516A mov eax, [0x0093F800]
    c.ecx = R32(c.eax + 0x20u);  // 002C516F mov ecx, [eax+0x20]
    c.esp = c.esp + 0x20u;  // 002C5172 add esp, 0x20
    if (c.ecx != 0) {  // 002C5177 jz 0x002C5195
        Push(c, 0x2u);  // 002C5179 push 0x02
        Push(c, 0x8325B8u);  // 002C517B push 0x8325B8
        CallAt(c, 0x002A93D0, 0x002C5185);  // 002C5180 call 0x002A93D0
        Push(c, 0x1u);  // 002C5185 push 0x01
        Push(c, c.eax);  // 002C5187 push eax
        Push(c, 0x82C89Cu);  // 002C5188 push 0x82C89C
        CallAt(c, 0x0029C030, 0x002C5192);  // 002C518D call 0x0029C030
        c.esp = c.esp + 0x14u;  // 002C5192 add esp, 0x14
    }
    return Ret(c);  // 002C5195 ret
}

// SetSkill_002C5200 (002C5200)
// the skill settings: g_player_maxhealth (0x00832ff8) and g_gameskill (0x00832fec, va("%i") 0x008325b8), and
// 0x0082c89c set to "2" while the 0x0093f800 cvar is on. eax as the game leaves it
void SetSkill_002C5200(X86Context& c) {
    Push(c, 0x1u);  // 002C5200 push 0x01
    Push(c, 0x83300Cu);  // 002C5202 push 0x83300C
    Push(c, 0x832FF8u);  // 002C5207 push 0x832FF8
    CallAt(c, 0x0029C030, 0x002C5211);  // 002C520C call 0x0029C030
    Push(c, 0x0u);  // 002C5211 push 0x00
    Push(c, 0x8325B8u);  // 002C5213 push 0x8325B8
    CallAt(c, 0x002A93D0, 0x002C521D);  // 002C5218 call 0x002A93D0
    Push(c, 0x1u);  // 002C521D push 0x01
    Push(c, c.eax);  // 002C521F push eax
    Push(c, 0x832FECu);  // 002C5220 push 0x832FEC
    CallAt(c, 0x0029C030, 0x002C522A);  // 002C5225 call 0x0029C030
    c.eax = R32(0x93F800u);  // 002C522A mov eax, [0x0093F800]
    c.ecx = R32(c.eax + 0x20u);  // 002C522F mov ecx, [eax+0x20]
    c.esp = c.esp + 0x20u;  // 002C5232 add esp, 0x20
    if (c.ecx != 0) {  // 002C5237 jz 0x002C5255
        Push(c, 0x2u);  // 002C5239 push 0x02
        Push(c, 0x8325B8u);  // 002C523B push 0x8325B8
        CallAt(c, 0x002A93D0, 0x002C5245);  // 002C5240 call 0x002A93D0
        Push(c, 0x1u);  // 002C5245 push 0x01
        Push(c, c.eax);  // 002C5247 push eax
        Push(c, 0x82C89Cu);  // 002C5248 push 0x82C89C
        CallAt(c, 0x0029C030, 0x002C5252);  // 002C524D call 0x0029C030
        c.esp = c.esp + 0x14u;  // 002C5252 add esp, 0x14
    }
    return Ret(c);  // 002C5255 ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(002991C0) { decomp::exact::FxSystem_FreeLevel(ctx); }
DECOMP_FUNC(002C1FF0) { decomp::exact::LevelPersist_Free(ctx); }
DECOMP_FUNC(002C5140) { decomp::exact::SetSkill(ctx); }
DECOMP_FUNC(002C5200) { decomp::exact::SetSkill_002C5200(ctx); }
