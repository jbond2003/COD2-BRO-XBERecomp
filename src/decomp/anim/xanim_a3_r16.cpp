// anim / xanim, agent 3 round 16: small functions (0x237D70).
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register (src/decomp/regs.h) from drafts of tools/decomp/draft.py, each reviewed against its
// listing in generated/game. Checked with autotest.py's made-up cases and the play check.
#include "decomp/fpu.h"
#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp {
namespace {

using namespace decomp::regs;

// XAnim_CopyNotetracks (00237D70): (eax, ecx, edi; the source) an animation's parts copied
void XAnim_CopyNotetracks(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ecx);  // 00237D70 push ecx
    Push(c, c.ebx);  // 00237D71 push ebx
    Push(c, c.ebp);  // 00237D72 push ebp
    c.ebp = R32(c.esp + 0x14u);  // 00237D73 mov ebp, [esp+0x14]
    Push(c, c.esi);  // 00237D77 push esi
    Push(c, c.edi);  // 00237D78 push edi
    c.edi = c.eax;  // 00237D79 mov edi, eax
    ua = c.edi;
    c.eax = R32(c.esp + 0x18u);  // 00237D7D mov eax, [esp+0x18]
    c.edx = R32(c.eax + 0x20u);  // 00237D81 mov edx, [eax+0x20]
    c.ebx = c.ecx;  // 00237D84 mov ebx, ecx
    c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.eax + 0x6u)))));  // 00237D86 movsx ecx, word ptr [eax+0x06]
    W32(c.esp + 0x10u, c.ecx);  // 00237D8A mov [esp+0x10], ecx
    if (ua != 0) {  // 00237D8E jz 0x00237DB0
        c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.eax + 0x2u)))));  // 00237D90 movsx ecx, word ptr [eax+0x02]
        c.esi = R32(c.eax + 0x24u);  // 00237D94 mov esi, [eax+0x24]
        c.ecx = c.ecx << 3u;  // 00237D97 shl ecx, 0x03
        c.eax = c.ecx;  // 00237D9A mov eax, ecx
        c.ecx = c.ecx >> 2u;  // 00237D9C shr ecx, 0x02
        x86_rep_movs(c, kernel::g_base, 4);  // 00237D9F rep movsd
        c.ecx = c.eax;  // 00237DA1 mov ecx, eax
        c.eax = R32(c.esp + 0x18u);  // 00237DA3 mov eax, [esp+0x18]
        c.ecx = c.ecx & 0x3u;  // 00237DA7 and ecx, 0x03
        x86_rep_movs(c, kernel::g_base, 1);  // 00237DAA rep movsb
        c.ecx = R32(c.esp + 0x10u);  // 00237DAC mov ecx, [esp+0x10]
    }
    if (c.ecx == 0xFFFFFFFFu) goto loc_00237F15;  // 00237DB3 jz 0x00237F15
    c.edi = uint32_t(int32_t(int16_t(uint32_t(R16(c.eax + 0x2u)))));  // 00237DB9 movsx edi, word ptr [eax+0x02]
    if (c.edi == 0) goto loc_0023816C;  // 00237DBF jz 0x0023816C
    c.eax = c.edx + 0x10u;  // 00237DC5 lea eax, [edx+0x10]
    goto loc_00237DD0;  // 00237DC8 jmp 0x00237DD0
loc_00237DD0:
    c.esi = R32(c.esp + 0x20u);  // 00237DD0 mov esi, [esp+0x20]
    if (c.esi != 0) {  // 00237DD6 jz 0x00237E68
        LoadSS(c, 0, R32(c.ecx + c.ebp * 1 + 0x10u));  // 00237DDC movss xmm0, dword ptr [ecx+ebp*1+0x10]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.eax - 0xCu));  // 00237DE2 mulss xmm0, [eax-0x0C]
        LoadSS(c, 1, R32(c.edx));  // 00237DE7 movss xmm1, dword ptr [edx]
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.ecx + c.ebp * 1));  // 00237DEB mulss xmm1, [ecx+ebp*1]
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00237DF0 addss xmm0, xmm1
        LoadSS(c, 1, R32(c.ecx + c.ebp * 1 + 0x20u));  // 00237DF4 movss xmm1, dword ptr [ecx+ebp*1+0x20]
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.eax - 0x8u));  // 00237DFA mulss xmm1, [eax-0x08]
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00237DFF addss xmm0, xmm1
        W32(c.esi, c.xmm[0].u[0]);  // 00237E03 movss [esi], xmm0
        LoadSS(c, 0, R32(c.ecx + c.ebp * 1 + 0x24u));  // 00237E07 movss xmm0, dword ptr [ecx+ebp*1+0x24]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.eax - 0x8u));  // 00237E0D mulss xmm0, [eax-0x08]
        LoadSS(c, 1, R32(c.ecx + c.ebp * 1 + 0x14u));  // 00237E12 movss xmm1, dword ptr [ecx+ebp*1+0x14]
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.eax - 0xCu));  // 00237E18 mulss xmm1, [eax-0x0C]
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00237E1D addss xmm0, xmm1
        LoadSS(c, 1, R32(c.ecx + c.ebp * 1 + 0x4u));  // 00237E21 movss xmm1, dword ptr [ecx+ebp*1+0x04]
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.edx));  // 00237E27 mulss xmm1, [edx]
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00237E2B addss xmm0, xmm1
        W32(c.esi + 0x4u, c.xmm[0].u[0]);  // 00237E2F movss [esi+0x04], xmm0
        LoadSS(c, 0, R32(c.ecx + c.ebp * 1 + 0x28u));  // 00237E34 movss xmm0, dword ptr [ecx+ebp*1+0x28]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.eax - 0x8u));  // 00237E3A mulss xmm0, [eax-0x08]
        LoadSS(c, 1, R32(c.ecx + c.ebp * 1 + 0x18u));  // 00237E3F movss xmm1, dword ptr [ecx+ebp*1+0x18]
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.eax - 0xCu));  // 00237E45 mulss xmm1, [eax-0x0C]
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00237E4A addss xmm0, xmm1
        LoadSS(c, 1, R32(c.ecx + c.ebp * 1 + 0x8u));  // 00237E4E movss xmm1, dword ptr [ecx+ebp*1+0x08]
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.edx));  // 00237E54 mulss xmm1, [edx]
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00237E58 addss xmm0, xmm1
        W32(c.esi + 0x8u, c.xmm[0].u[0]);  // 00237E5C movss [esi+0x08], xmm0
        c.esi = c.esi + 0xCu;  // 00237E61 add esi, 0x0C
        W32(c.esp + 0x20u, c.esi);  // 00237E64 mov [esp+0x20], esi
    }
    LoadSS(c, 1, R32(c.eax + 0x4u));  // 00237E68 movss xmm1, dword ptr [eax+0x04]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.ecx + c.ebp * 1 + 0x20u));  // 00237E6D mulss xmm1, [ecx+ebp*1+0x20]
    LoadSS(c, 0, R32(c.ecx + c.ebp * 1 + 0x10u));  // 00237E73 movss xmm0, dword ptr [ecx+ebp*1+0x10]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.eax));  // 00237E79 mulss xmm0, [eax]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00237E7D addss xmm0, xmm1
    LoadSS(c, 1, R32(c.eax - 0x4u));  // 00237E81 movss xmm1, dword ptr [eax-0x04]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.ecx + c.ebp * 1));  // 00237E86 mulss xmm1, [ecx+ebp*1]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00237E8B addss xmm0, xmm1
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.ecx + c.ebp * 1 + 0x30u));  // 00237E8F addss xmm0, [ecx+ebp*1+0x30]
    W32(c.ebx, c.xmm[0].u[0]);  // 00237E95 movss [ebx], xmm0
    LoadSS(c, 0, R32(c.ecx + c.ebp * 1 + 0x4u));  // 00237E99 movss xmm0, dword ptr [ecx+ebp*1+0x04]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.eax - 0x4u));  // 00237E9F mulss xmm0, [eax-0x04]
    LoadSS(c, 1, R32(c.ecx + c.ebp * 1 + 0x24u));  // 00237EA4 movss xmm1, dword ptr [ecx+ebp*1+0x24]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.eax + 0x4u));  // 00237EAA mulss xmm1, [eax+0x04]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00237EAF addss xmm0, xmm1
    LoadSS(c, 1, R32(c.ecx + c.ebp * 1 + 0x14u));  // 00237EB3 movss xmm1, dword ptr [ecx+ebp*1+0x14]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.eax));  // 00237EB9 mulss xmm1, [eax]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00237EBD addss xmm0, xmm1
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.ecx + c.ebp * 1 + 0x34u));  // 00237EC1 addss xmm0, [ecx+ebp*1+0x34]
    W32(c.ebx + 0x4u, c.xmm[0].u[0]);  // 00237EC7 movss [ebx+0x04], xmm0
    LoadSS(c, 0, R32(c.ecx + c.ebp * 1 + 0x8u));  // 00237ECC movss xmm0, dword ptr [ecx+ebp*1+0x08]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.eax - 0x4u));  // 00237ED2 mulss xmm0, [eax-0x04]
    LoadSS(c, 1, R32(c.ecx + c.ebp * 1 + 0x28u));  // 00237ED7 movss xmm1, dword ptr [ecx+ebp*1+0x28]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.eax + 0x4u));  // 00237EDD mulss xmm1, [eax+0x04]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00237EE2 addss xmm0, xmm1
    LoadSS(c, 1, R32(c.ecx + c.ebp * 1 + 0x18u));  // 00237EE6 movss xmm1, dword ptr [ecx+ebp*1+0x18]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.eax));  // 00237EEC mulss xmm1, [eax]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00237EF0 addss xmm0, xmm1
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.ecx + c.ebp * 1 + 0x38u));  // 00237EF4 addss xmm0, [ecx+ebp*1+0x38]
    W32(c.ebx + 0x8u, c.xmm[0].u[0]);  // 00237EFA movss [ebx+0x08], xmm0
    c.edx = c.edx + 0x18u;  // 00237EFF add edx, 0x18
    c.eax = c.eax + 0x18u;  // 00237F02 add eax, 0x18
    c.ebx = c.ebx + 0xCu;  // 00237F05 add ebx, 0x0C
    c.edi = c.edi - 1u;  // 00237F08 dec edi
    if (c.edi != 0) goto loc_00237DD0;  // 00237F09 jnz 0x00237DD0
    c.edi = Pop(c);  // 00237F0F pop edi
    c.esi = Pop(c);  // 00237F10 pop esi
    c.ebp = Pop(c);  // 00237F11 pop ebp
    c.ebx = Pop(c);  // 00237F12 pop ebx
    c.ecx = Pop(c);  // 00237F13 pop ecx
    return Ret(c);  // 00237F14 ret
loc_00237F15:
    c.ecx = R32(c.eax + 0x18u);  // 00237F15 mov ecx, [eax+0x18]
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.eax + 0x2u)))));  // 00237F18 movsx eax, word ptr [eax+0x02]
    if (c.eax == 0) goto loc_0023816C;  // 00237F1E jz 0x0023816C
    c.edi = c.eax;  // 00237F24 mov edi, eax
    goto loc_00237F30;  // 00237F26 jmp 0x00237F30
loc_00237F30:
    c.esi = R32(c.esp + 0x20u);  // 00237F30 mov esi, [esp+0x20]
    if (c.esi != 0) {  // 00237F36 jz 0x00237FC7
        c.eax = R32(c.edx + 0x1Cu);  // 00237F3C mov eax, [edx+0x1C]
        LoadSS(c, 0, R32(c.eax + c.ebp * 1 + 0x20u));  // 00237F3F movss xmm0, dword ptr [eax+ebp*1+0x20]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.edx + 0x8u));  // 00237F45 mulss xmm0, [edx+0x08]
        LoadSS(c, 1, R32(c.eax + c.ebp * 1 + 0x10u));  // 00237F4A movss xmm1, dword ptr [eax+ebp*1+0x10]
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.edx + 0x4u));  // 00237F50 mulss xmm1, [edx+0x04]
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00237F55 addss xmm0, xmm1
        LoadSS(c, 1, R32(c.edx));  // 00237F59 movss xmm1, dword ptr [edx]
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.eax + c.ebp * 1));  // 00237F5D mulss xmm1, [eax+ebp*1]
        c.eax = c.eax + c.ebp;  // 00237F62 add eax, ebp
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00237F64 addss xmm0, xmm1
        W32(c.esi, c.xmm[0].u[0]);  // 00237F68 movss [esi], xmm0
        LoadSS(c, 0, R32(c.eax + 0x24u));  // 00237F6C movss xmm0, dword ptr [eax+0x24]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.edx + 0x8u));  // 00237F71 mulss xmm0, [edx+0x08]
        LoadSS(c, 1, R32(c.eax + 0x4u));  // 00237F76 movss xmm1, dword ptr [eax+0x04]
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.edx));  // 00237F7B mulss xmm1, [edx]
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00237F7F addss xmm0, xmm1
        LoadSS(c, 1, R32(c.eax + 0x14u));  // 00237F83 movss xmm1, dword ptr [eax+0x14]
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.edx + 0x4u));  // 00237F88 mulss xmm1, [edx+0x04]
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00237F8D addss xmm0, xmm1
        W32(c.esi + 0x4u, c.xmm[0].u[0]);  // 00237F91 movss [esi+0x04], xmm0
        LoadSS(c, 0, R32(c.eax + 0x28u));  // 00237F96 movss xmm0, dword ptr [eax+0x28]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.edx + 0x8u));  // 00237F9B mulss xmm0, [edx+0x08]
        LoadSS(c, 1, R32(c.eax + 0x8u));  // 00237FA0 movss xmm1, dword ptr [eax+0x08]
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.edx));  // 00237FA5 mulss xmm1, [edx]
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00237FA9 addss xmm0, xmm1
        LoadSS(c, 1, R32(c.eax + 0x18u));  // 00237FAD movss xmm1, dword ptr [eax+0x18]
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.edx + 0x4u));  // 00237FB2 mulss xmm1, [edx+0x04]
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00237FB7 addss xmm0, xmm1
        W32(c.esi + 0x8u, c.xmm[0].u[0]);  // 00237FBB movss [esi+0x08], xmm0
        c.esi = c.esi + 0xCu;  // 00237FC0 add esi, 0x0C
        W32(c.esp + 0x20u, c.esi);  // 00237FC3 mov [esp+0x20], esi
    }
    c.eax = R32(c.edx + 0x1Cu);  // 00237FC7 mov eax, [edx+0x1C]
    LoadSS(c, 0, R32(c.eax + c.ebp * 1 + 0x20u));  // 00237FCA movss xmm0, dword ptr [eax+ebp*1+0x20]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.edx + 0x18u));  // 00237FD0 mulss xmm0, [edx+0x18]
    LoadSS(c, 1, R32(c.eax + c.ebp * 1 + 0x10u));  // 00237FD5 movss xmm1, dword ptr [eax+ebp*1+0x10]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.edx + 0x14u));  // 00237FDB mulss xmm1, [edx+0x14]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00237FE0 addss xmm0, xmm1
    LoadSS(c, 1, R32(c.edx + 0x10u));  // 00237FE4 movss xmm1, dword ptr [edx+0x10]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.eax + c.ebp * 1));  // 00237FE9 mulss xmm1, [eax+ebp*1]
    c.eax = c.eax + c.ebp;  // 00237FEE add eax, ebp
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00237FF0 addss xmm0, xmm1
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.eax + 0x30u));  // 00237FF4 addss xmm0, [eax+0x30]
    W32(c.ebx, c.xmm[0].u[0]);  // 00237FF9 movss [ebx], xmm0
    LoadSS(c, 0, R32(c.eax + 0x4u));  // 00237FFD movss xmm0, dword ptr [eax+0x04]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.edx + 0x10u));  // 00238002 mulss xmm0, [edx+0x10]
    LoadSS(c, 1, R32(c.eax + 0x24u));  // 00238007 movss xmm1, dword ptr [eax+0x24]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.edx + 0x18u));  // 0023800C mulss xmm1, [edx+0x18]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00238011 addss xmm0, xmm1
    LoadSS(c, 1, R32(c.eax + 0x14u));  // 00238015 movss xmm1, dword ptr [eax+0x14]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.edx + 0x14u));  // 0023801A mulss xmm1, [edx+0x14]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0023801F addss xmm0, xmm1
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.eax + 0x34u));  // 00238023 addss xmm0, [eax+0x34]
    W32(c.ebx + 0x4u, c.xmm[0].u[0]);  // 00238028 movss [ebx+0x04], xmm0
    LoadSS(c, 0, R32(c.eax + 0x8u));  // 0023802D movss xmm0, dword ptr [eax+0x08]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.edx + 0x10u));  // 00238032 mulss xmm0, [edx+0x10]
    LoadSS(c, 1, R32(c.eax + 0x28u));  // 00238037 movss xmm1, dword ptr [eax+0x28]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.edx + 0x18u));  // 0023803C mulss xmm1, [edx+0x18]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00238041 addss xmm0, xmm1
    LoadSS(c, 1, R32(c.eax + 0x18u));  // 00238045 movss xmm1, dword ptr [eax+0x18]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.edx + 0x14u));  // 0023804A mulss xmm1, [edx+0x14]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0023804F addss xmm0, xmm1
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.eax + 0x38u));  // 00238053 addss xmm0, [eax+0x38]
    W32(c.ebx + 0x8u, c.xmm[0].u[0]);  // 00238058 movss [ebx+0x08], xmm0
    c.esi = R32(c.edx + 0xCu);  // 0023805D mov esi, [edx+0x0C]
    if (c.esi == 0) {  // 00238062 jnz 0x0023806C
        c.edx = c.edx + 0x20u;  // 00238064 add edx, 0x20
        goto loc_00238162;  // 00238067 jmp 0x00238162
    }
    LoadSS(c, 0, R32(c.edx + 0x20u));  // 0023806C movss xmm0, dword ptr [edx+0x20]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.ebx));  // 00238071 mulss xmm0, [ebx]
    W32(c.ebx, c.xmm[0].u[0]);  // 00238075 movss [ebx], xmm0
    LoadSS(c, 0, R32(c.edx + 0x20u));  // 00238079 movss xmm0, dword ptr [edx+0x20]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.ebx + 0x4u));  // 0023807E mulss xmm0, [ebx+0x04]
    W32(c.ebx + 0x4u, c.xmm[0].u[0]);  // 00238083 movss [ebx+0x04], xmm0
    LoadSS(c, 0, R32(c.edx + 0x20u));  // 00238088 movss xmm0, dword ptr [edx+0x20]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.ebx + 0x8u));  // 0023808D mulss xmm0, [ebx+0x08]
    W32(c.ebx + 0x8u, c.xmm[0].u[0]);  // 00238092 movss [ebx+0x08], xmm0
    goto loc_002380A0;  // 00238097 jmp 0x002380A0
loc_002380A0:
    c.eax = R32(c.ecx + 0xCu);  // 002380A0 mov eax, [ecx+0x0C]
    LoadSS(c, 1, R32(c.eax + c.ebp * 1 + 0x10u));  // 002380A3 movss xmm1, dword ptr [eax+ebp*1+0x10]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.ecx + 0x4u));  // 002380A9 mulss xmm1, [ecx+0x04]
    LoadSS(c, 2, R32(c.eax + c.ebp * 1 + 0x20u));  // 002380AE movss xmm2, dword ptr [eax+ebp*1+0x20]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(c.ecx + 0x8u));  // 002380B4 mulss xmm2, [ecx+0x08]
    LoadSS(c, 0, R32(c.ecx + 0x10u));  // 002380B9 movss xmm0, dword ptr [ecx+0x10]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 002380BE addss xmm1, xmm2
    LoadSS(c, 2, R32(c.ecx));  // 002380C2 movss xmm2, dword ptr [ecx]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(c.eax + c.ebp * 1));  // 002380C6 mulss xmm2, [eax+ebp*1]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 002380CB addss xmm1, xmm2
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.eax + c.ebp * 1 + 0x30u));  // 002380CF addss xmm1, [eax+ebp*1+0x30]
    c.eax = c.eax + c.ebp;  // 002380D5 add eax, ebp
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002380D7 mulss xmm1, xmm0
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.ebx));  // 002380DB addss xmm1, [ebx]
    W32(c.ebx, c.xmm[1].u[0]);  // 002380DF movss [ebx], xmm1
    LoadSS(c, 1, R32(c.eax + 0x14u));  // 002380E3 movss xmm1, dword ptr [eax+0x14]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.ecx + 0x4u));  // 002380E8 mulss xmm1, [ecx+0x04]
    LoadSS(c, 2, R32(c.eax + 0x4u));  // 002380ED movss xmm2, dword ptr [eax+0x04]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(c.ecx));  // 002380F2 mulss xmm2, [ecx]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 002380F6 addss xmm1, xmm2
    LoadSS(c, 2, R32(c.eax + 0x24u));  // 002380FA movss xmm2, dword ptr [eax+0x24]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(c.ecx + 0x8u));  // 002380FF mulss xmm2, [ecx+0x08]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 00238104 addss xmm1, xmm2
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.eax + 0x34u));  // 00238108 addss xmm1, [eax+0x34]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0023810D mulss xmm1, xmm0
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.ebx + 0x4u));  // 00238111 addss xmm1, [ebx+0x04]
    W32(c.ebx + 0x4u, c.xmm[1].u[0]);  // 00238116 movss [ebx+0x04], xmm1
    LoadSS(c, 1, R32(c.eax + 0x18u));  // 0023811B movss xmm1, dword ptr [eax+0x18]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.ecx + 0x4u));  // 00238120 mulss xmm1, [ecx+0x04]
    LoadSS(c, 2, R32(c.eax + 0x8u));  // 00238125 movss xmm2, dword ptr [eax+0x08]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(c.ecx));  // 0023812A mulss xmm2, [ecx]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 0023812E addss xmm1, xmm2
    LoadSS(c, 2, R32(c.eax + 0x28u));  // 00238132 movss xmm2, dword ptr [eax+0x28]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(c.ecx + 0x8u));  // 00238137 mulss xmm2, [ecx+0x08]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 0023813C addss xmm1, xmm2
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.eax + 0x38u));  // 00238140 addss xmm1, [eax+0x38]
    c.esi = c.esi - 1u;  // 00238145 dec esi
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 00238146 mulss xmm1, xmm0
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.ebx + 0x8u));  // 0023814A addss xmm1, [ebx+0x08]
    c.ecx = c.ecx + 0x14u;  // 0023814F add ecx, 0x14
    ua = c.esi;
    W32(c.ebx + 0x8u, c.xmm[1].u[0]);  // 00238154 movss [ebx+0x08], xmm1
    if (ua != 0) goto loc_002380A0;  // 00238159 jnz 0x002380A0
    c.edx = c.edx + 0x24u;  // 0023815F add edx, 0x24
loc_00238162:
    c.ebx = c.ebx + 0xCu;  // 00238162 add ebx, 0x0C
    c.edi = c.edi - 1u;  // 00238165 dec edi
    if (c.edi != 0) goto loc_00237F30;  // 00238166 jnz 0x00237F30
loc_0023816C:
    c.edi = Pop(c);  // 0023816C pop edi
    c.esi = Pop(c);  // 0023816D pop esi
    c.ebp = Pop(c);  // 0023816E pop ebp
    c.ebx = Pop(c);  // 0023816F pop ebx
    c.ecx = Pop(c);  // 00238170 pop ecx
    return Ret(c);  // 00238171 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00237D70) { decomp::XAnim_CopyNotetracks(ctx); }
