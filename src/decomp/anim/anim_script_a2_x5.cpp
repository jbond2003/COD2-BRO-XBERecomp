// anim/anim_script: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// AnimScript_LoadNotetracks (0001DE20)
// AnimScript_LoadNotetracks: the script's (ecx) notetrack references (+0x30, a counted array of 0xc bytes) rebuilt
// from the clip (the argument, when it is of type 0x00903f98): the notetracks of its "notetrack" channel (0x00022be0,
// then 0x00022d10) by name hash and time over the clip's frame count (+0x44), or two empty ones; then the "end"
// note at 1.0 and a terminator at 0x0083ee54, with the allocator's flags (0x0095f5d0) off meanwhile. The clip's
// player (0x00087dd0, 0x30 bytes) in eax, or 0
void AnimScript_LoadNotetracks(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = 0x105Cu;  // 0001DE20 mov eax, 0x105C
    CallAt(c, 0x001F0FB0, 0x0001DE2A);  // 0001DE25 call 0x001F0FB0
    SetLow8(c.eax, uint32_t(R8(0x95F5D0u)));  // 0001DE2A mov al, byte ptr [0x0095F5D0]
    Push(c, c.ebx);  // 0001DE2F push ebx
    Push(c, c.ebp);  // 0001DE30 push ebp
    W8(c.esp + 0xBu, uint8_t((c.eax & 0xFF)));  // 0001DE31 mov byte ptr [esp+0x0B], al
    c.eax = R32(c.esp + 0x1068u);  // 0001DE35 mov eax, [esp+0x1068]
    c.edx = 0u;  // 0001DE3C xor edx, edx
    ua = c.eax; ub = c.edx;
    Push(c, c.esi);  // 0001DE40 push esi
    c.ebp = c.ecx;  // 0001DE41 mov ebp, ecx
    Push(c, c.edi);  // 0001DE43 push edi
    W32(c.esp + 0x18u, c.ebp);  // 0001DE44 mov [esp+0x18], ebp
    W8(0x95F5D1u, uint8_t(0x0u));  // 0001DE48 mov byte ptr [0x0095F5D1], 0x00
    W8(0x95F5D0u, uint8_t(0x0u));  // 0001DE4F mov byte ptr [0x0095F5D0], 0x00
    if (ua != ub) {  // 0001DE56 jz 0x0001DE66
        c.ecx = R32(c.eax);  // 0001DE58 mov ecx, [eax]
        ua = c.ecx; ub = R32(0x903F98u);
        W32(c.esp + 0x14u, c.eax);  // 0001DE60 mov [esp+0x14], eax
        if (ua == ub) goto loc_0001DE6A;  // 0001DE64 jz 0x0001DE6A
    }
    W32(c.esp + 0x14u, c.edx);  // 0001DE66 mov [esp+0x14], edx
loc_0001DE6A:
    c.ecx = R32(c.ebp + 0x30u);  // 0001DE6A mov ecx, [ebp+0x30]
    if (c.ecx == c.edx) goto loc_0001DE9B;  // 0001DE6F jz 0x0001DE9B
    c.eax = R32(c.ecx - 0x4u);  // 0001DE71 mov eax, [ecx-0x04]
    c.ebx = c.ecx - 0x4u;  // 0001DE74 lea ebx, [ecx-0x04]
    c.edx = c.eax + c.eax * 2;  // 0001DE77 lea edx, [eax+eax*2]
    c.eax = c.eax - 1u;  // 0001DE7A dec eax
    ua = c.eax;
    c.esi = c.ecx + c.edx * 4;  // 0001DE7B lea esi, [ecx+edx*4]
    if (int32_t(ua) < 0) goto loc_0001DE90;  // 0001DE7E js 0x0001DE90
    c.edi = c.eax + 0x1u;  // 0001DE80 lea edi, [eax+0x01]
loc_0001DE83:
    c.esi = c.esi - 0xCu;  // 0001DE83 sub esi, 0x0C
    c.ecx = c.esi;  // 0001DE86 mov ecx, esi
    CallAt(c, 0x0011D640, 0x0001DE8D);  // 0001DE88 call 0x0011D640
    c.edi = c.edi - 1u;  // 0001DE8D dec edi
    if (c.edi != 0) goto loc_0001DE83;  // 0001DE8E jnz 0x0001DE83
loc_0001DE90:
    Push(c, c.ebx);  // 0001DE90 push ebx
    CallAt(c, 0x000428D0, 0x0001DE96);  // 0001DE91 call 0x000428D0
    c.esp = c.esp + 0x4u;  // 0001DE96 add esp, 0x04
    c.edx = 0u;  // 0001DE99 xor edx, edx
loc_0001DE9B:
    Push(c, 0x832B1Cu);  // 0001DE9B push 0x832B1C
    c.ecx = c.esp + 0x50u;  // 0001DEA0 lea ecx, [esp+0x50]
    W32(c.ebp + 0x30u, c.edx);  // 0001DEA4 mov [ebp+0x30], edx
    W32(c.esp + 0x20u, c.edx);  // 0001DEA7 mov [esp+0x20], edx
    CallAt(c, 0x00011060, 0x0001DEB0);  // 0001DEAB call 0x00011060
    Push(c, 0x832B10u);  // 0001DEB0 push 0x832B10
    c.ecx = c.esp + 0x30u;  // 0001DEB5 lea ecx, [esp+0x30]
    CallAt(c, 0x00011060, 0x0001DEBE);  // 0001DEB9 call 0x00011060
    c.eax = c.esp + 0x4Cu;  // 0001DEBE lea eax, [esp+0x4C]
    Push(c, c.eax);  // 0001DEC2 push eax
    c.eax = R32(c.esp + 0x18u);  // 0001DEC3 mov eax, [esp+0x18]
    c.edi = R32(c.eax + 0x30u);  // 0001DEC7 mov edi, [eax+0x30]
    c.ecx = c.esp + 0x30u;  // 0001DECA lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 0001DECE push ecx
    c.edx = c.esp + 0x24u;  // 0001DECF lea edx, [esp+0x24]
    Push(c, c.edx);  // 0001DED3 push edx
    CallAt(c, 0x00022BE0, 0x0001DED9);  // 0001DED4 call 0x00022BE0
    c.eax = R32(c.esp + 0x1Cu);  // 0001DED9 mov eax, [esp+0x1C]
    if (c.eax == 0) {  // 0001DEDF jnz 0x0001DF24
        Push(c, 0x832B1Cu);  // 0001DEE1 push 0x832B1C
        c.ecx = c.esp + 0x30u;  // 0001DEE6 lea ecx, [esp+0x30]
        CallAt(c, 0x00011060, 0x0001DEEF);  // 0001DEEA call 0x00011060
        Push(c, 0x832B04u);  // 0001DEEF push 0x832B04
        c.ecx = c.esp + 0x50u;  // 0001DEF4 lea ecx, [esp+0x50]
        CallAt(c, 0x00011060, 0x0001DEFD);  // 0001DEF8 call 0x00011060
        c.ecx = c.esp + 0x2Cu;  // 0001DEFD lea ecx, [esp+0x2C]
        Push(c, c.ecx);  // 0001DF01 push ecx
        c.ecx = R32(c.esp + 0x18u);  // 0001DF02 mov ecx, [esp+0x18]
        c.edi = R32(c.ecx + 0x30u);  // 0001DF06 mov edi, [ecx+0x30]
        c.edx = c.esp + 0x50u;  // 0001DF09 lea edx, [esp+0x50]
        Push(c, c.edx);  // 0001DF0D push edx
        c.eax = c.esp + 0x24u;  // 0001DF0E lea eax, [esp+0x24]
        Push(c, c.eax);  // 0001DF12 push eax
        CallAt(c, 0x00022BE0, 0x0001DF18);  // 0001DF13 call 0x00022BE0
        c.eax = R32(c.esp + 0x1Cu);  // 0001DF18 mov eax, [esp+0x1C]
        if (c.eax == 0) goto loc_0001E04B;  // 0001DF1E jz 0x0001E04B
    }
    c.ebx = R32(c.esp + 0x14u);  // 0001DF24 mov ebx, [esp+0x14]
    c.edx = c.esp + 0x1Cu;  // 0001DF28 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0001DF2C push edx
    CallAt(c, 0x00022D10, 0x0001DF32);  // 0001DF2D call 0x00022D10
    c.ebx = c.eax;  // 0001DF32 mov ebx, eax
    if (c.ebx == 0) goto loc_0001E04B;  // 0001DF36 jz 0x0001E04B
    c.ebp = R32(c.ebx + 0x8u);  // 0001DF3C mov ebp, [ebx+0x08]
    c.eax = R32(c.ebx + 0x4u);  // 0001DF3F mov eax, [ebx+0x04]
    c.esi = 0u;  // 0001DF42 xor esi, esi
    ua = c.ebp;
    c.ecx = c.ebx + c.eax * 8 + 0xCu;  // 0001DF46 lea ecx, [ebx+eax*8+0x0C]
    if (int32_t(ua) <= 0) goto loc_0001DF72;  // 0001DF4A jle 0x0001DF72
    // 0001DF4C lea esp, [esp] (filler)
loc_0001DF50:
    c.eax = c.ecx;  // 0001DF50 mov eax, ecx
    W32(c.esp + c.esi * 4 + 0x6Cu, c.ecx);  // 0001DF52 mov [esp+esi*4+0x6C], ecx
    c.edi = c.eax + 0x1u;  // 0001DF56 lea edi, [eax+0x01]
    // 0001DF59 lea esp, [esp] (filler)
loc_0001DF60:
    SetLow8(c.edx, uint32_t(R8(c.eax)));  // 0001DF60 mov dl, byte ptr [eax]
    c.eax = c.eax + 1u;  // 0001DF62 inc eax
    if ((c.edx & 0xFF) != 0) goto loc_0001DF60;  // 0001DF65 jnz 0x0001DF60
    c.eax = c.eax - c.edi;  // 0001DF67 sub eax, edi
    c.esi = c.esi + 1u;  // 0001DF69 inc esi
    ua = c.esi; ub = c.ebp;
    c.ecx = c.ecx + c.eax * 1 + 0x1u;  // 0001DF6C lea ecx, [ecx+eax*1+0x01]
    if (int32_t(ua) < int32_t(ub)) goto loc_0001DF50;  // 0001DF70 jl 0x0001DF50
loc_0001DF72:
    c.edi = R32(c.ebx + 0x4u);  // 0001DF72 mov edi, [ebx+0x04]
    c.edi = c.edi + 0x2u;  // 0001DF75 add edi, 0x02
    c.eax = c.edi + c.edi * 2;  // 0001DF78 lea eax, [edi+edi*2]
    c.ecx = c.eax * 4 + 0x4u;  // 0001DF7B lea ecx, [eax*4+0x04]
    Push(c, c.ecx);  // 0001DF82 push ecx
    CallAt(c, 0x00042C30, 0x0001DF88);  // 0001DF83 call 0x00042C30
    c.esp = c.esp + 0x4u;  // 0001DF88 add esp, 0x04
    if (c.eax == 0) goto loc_0001DFB3;  // 0001DF8D jz 0x0001DFB3
    W32(c.eax, c.edi);  // 0001DF8F mov [eax], edi
    c.edi = c.edi - 1u;  // 0001DF91 dec edi
    ua = c.edi;
    c.ebp = c.eax + 0x4u;  // 0001DF92 lea ebp, [eax+0x04]
    c.esi = c.ebp;  // 0001DF95 mov esi, ebp
    if (int32_t(ua) < 0) goto loc_0001DFAF;  // 0001DF97 js 0x0001DFAF
    c.edi = c.edi + 1u;  // 0001DF99 inc edi
    // 0001DF9A lea ebx, [ebx] (filler)
loc_0001DFA0:
    Push(c, 0x0u);  // 0001DFA0 push 0x00
    c.ecx = c.esi;  // 0001DFA2 mov ecx, esi
    CallAt(c, 0x0011D5D0, 0x0001DFA9);  // 0001DFA4 call 0x0011D5D0
    c.esi = c.esi + 0xCu;  // 0001DFA9 add esi, 0x0C
    c.edi = c.edi - 1u;  // 0001DFAC dec edi
    if (c.edi != 0) goto loc_0001DFA0;  // 0001DFAD jnz 0x0001DFA0
loc_0001DFAF:
    c.esi = c.ebp;  // 0001DFAF mov esi, ebp
    goto loc_0001DFB5;  // 0001DFB1 jmp 0x0001DFB5
loc_0001DFB3:
    c.esi = 0u;  // 0001DFB3 xor esi, esi
loc_0001DFB5:
    c.edx = R32(c.esp + 0x18u);  // 0001DFB5 mov edx, [esp+0x18]
    W32(c.edx + 0x30u, c.esi);  // 0001DFB9 mov [edx+0x30], esi
    c.eax = R32(c.ebx + 0x8u);  // 0001DFBC mov eax, [ebx+0x08]
    if (c.eax == 0) goto loc_0001E078;  // 0001DFC1 jz 0x0001E078
    c.eax = R32(c.ebx + 0x4u);  // 0001DFC7 mov eax, [ebx+0x04]
    c.edi = 0u;  // 0001DFCA xor edi, edi
    if (int32_t(c.eax) <= 0) goto loc_0001E078;  // 0001DFCE jle 0x0001E078
loc_0001DFD4:
    c.eax = R32(c.ebx + c.edi * 8 + 0xCu);  // 0001DFD4 mov eax, [ebx+edi*8+0x0C]
    c.ecx = R32(c.esp + c.eax * 4 + 0x6Cu);  // 0001DFD8 mov ecx, [esp+eax*4+0x6C]
    Push(c, c.ecx);  // 0001DFDC push ecx
    c.ecx = c.esi;  // 0001DFDD mov ecx, esi
    CallAt(c, 0x0011DD20, 0x0001DFE4);  // 0001DFDF call 0x0011DD20
    c.edx = R32(c.ebx + c.edi * 8 + 0xCu);  // 0001DFE4 mov edx, [ebx+edi*8+0x0C]
    c.eax = R32(c.esp + c.edx * 4 + 0x6Cu);  // 0001DFE8 mov eax, [esp+edx*4+0x6C]
    c.ecx = 0u;  // 0001DFEC xor ecx, ecx
    if (c.eax == 0) goto loc_0001E023;  // 0001DFF0 jz 0x0001E023
    c.edx = c.eax;  // 0001DFF2 mov edx, eax
    SetLow8(c.eax, uint32_t(R8(c.eax)));  // 0001DFF4 mov al, byte ptr [eax]
    if ((c.eax & 0xFF) == 0) goto loc_0001E023;  // 0001DFF8 jz 0x0001E023
    // 0001DFFA lea ebx, [ebx] (filler)
loc_0001E000:
    if (int8_t((c.eax & 0xFF)) < int8_t(0x41u)) goto loc_0001E00A;  // 0001E002 jl 0x0001E00A
    if (int8_t((c.eax & 0xFF)) > int8_t(0x5Au)) goto loc_0001E00A;  // 0001E006 jnle 0x0001E00A
    SetLow8(c.eax, (c.eax & 0xFF) + 0x20u);  // 0001E008 add al, 0x20
loc_0001E00A:
    c.ebp = c.ecx;  // 0001E00A mov ebp, ecx
    c.ebp = c.ebp >> 27u;  // 0001E00C shr ebp, 0x1B
    c.ecx = c.ecx << 5u;  // 0001E00F shl ecx, 0x05
    c.ebp = c.ebp | c.ecx;  // 0001E012 or ebp, ecx
    c.eax = uint32_t(int32_t(int8_t((c.eax & 0xFF))));  // 0001E014 movsx eax, al
    c.ebp = c.ebp ^ c.eax;  // 0001E017 xor ebp, eax
    SetLow8(c.eax, uint32_t(R8(c.edx + 0x1u)));  // 0001E019 mov al, byte ptr [edx+0x01]
    c.edx = c.edx + 1u;  // 0001E01C inc edx
    ua = (c.eax & 0xFF);
    c.ecx = c.ebp;  // 0001E01F mov ecx, ebp
    if (ua != 0) goto loc_0001E000;  // 0001E021 jnz 0x0001E000
loc_0001E023:
    W32(c.esi + 0x4u, c.ecx);  // 0001E023 mov [esi+0x04], ecx
    c.xmm[0].f[0] = float(int32_t(R32(c.ebx + c.edi * 8 + 0x10u)));  // 0001E026 cvtsi2ss xmm0, [ebx+edi*8+0x10]
    c.ecx = R32(c.esp + 0x14u);  // 0001E02C mov ecx, [esp+0x14]
    c.xmm[1].f[0] = float(int32_t(R32(c.ecx + 0x44u)));  // 0001E030 cvtsi2ss xmm1, [ecx+0x44]
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[1].f[0];  // 0001E035 divss xmm0, xmm1
    W32(c.esi + 0x8u, c.xmm[0].u[0]);  // 0001E039 movss [esi+0x08], xmm0
    c.eax = R32(c.ebx + 0x4u);  // 0001E03E mov eax, [ebx+0x04]
    c.edi = c.edi + 1u;  // 0001E041 inc edi
    c.esi = c.esi + 0xCu;  // 0001E042 add esi, 0x0C
    if (int32_t(c.edi) < int32_t(c.eax)) goto loc_0001DFD4;  // 0001E047 jl 0x0001DFD4
    goto loc_0001E078;  // 0001E049 jmp 0x0001E078
loc_0001E04B:
    Push(c, 0x1Cu);  // 0001E04B push 0x1C
    CallAt(c, 0x00042C30, 0x0001E052);  // 0001E04D call 0x00042C30
    c.esp = c.esp + 0x4u;  // 0001E052 add esp, 0x04
    if (c.eax != 0) {  // 0001E057 jz 0x0001E073
        Push(c, 0x1DC00u);  // 0001E059 push 0x1DC00
        Push(c, 0x2u);  // 0001E05E push 0x02
        c.esi = c.eax + 0x4u;  // 0001E060 lea esi, [eax+0x04]
        Push(c, 0xCu);  // 0001E063 push 0x0C
        Push(c, c.esi);  // 0001E065 push esi
        W32(c.eax, 0x2u);  // 0001E066 mov dword ptr [eax], 0x02
        CallAt(c, 0x00011240, 0x0001E071);  // 0001E06C call 0x00011240
        goto loc_0001E075;  // 0001E071 jmp 0x0001E075
    }
    c.esi = 0u;  // 0001E073 xor esi, esi
loc_0001E075:
    W32(c.ebp + 0x30u, c.esi);  // 0001E075 mov [ebp+0x30], esi
loc_0001E078:
    Push(c, 0x832B28u);  // 0001E078 push 0x832B28
    c.ecx = c.esi;  // 0001E07D mov ecx, esi
    CallAt(c, 0x0011DD20, 0x0001E084);  // 0001E07F call 0x0011DD20
    SetLow8(c.ecx, uint32_t(R8(0x98BB70u)));  // 0001E084 mov cl, byte ptr [0x0098BB70]
    c.eax = 0x1u;  // 0001E08A mov eax, 0x01
    if (((c.eax & 0xFF) & (c.ecx & 0xFF)) != 0) goto loc_0001E0CB;  // 0001E091 jnz 0x0001E0CB
    W32(0x98BB70u, R32(0x98BB70u) | c.eax);  // 0001E093 or [0x0098BB70], eax
    c.ecx = 0u;  // 0001E099 xor ecx, ecx
    c.edx = 0x832B28u;  // 0001E09B mov edx, 0x832B28
    SetLow8(c.eax, 0x65u);  // 0001E0A0 mov al, 0x65
loc_0001E0A2:
    if (int8_t((c.eax & 0xFF)) < int8_t(0x41u)) goto loc_0001E0AC;  // 0001E0A4 jl 0x0001E0AC
    if (int8_t((c.eax & 0xFF)) > int8_t(0x5Au)) goto loc_0001E0AC;  // 0001E0A8 jnle 0x0001E0AC
    SetLow8(c.eax, (c.eax & 0xFF) + 0x20u);  // 0001E0AA add al, 0x20
loc_0001E0AC:
    c.edi = c.ecx;  // 0001E0AC mov edi, ecx
    c.edi = c.edi >> 27u;  // 0001E0AE shr edi, 0x1B
    c.ecx = c.ecx << 5u;  // 0001E0B1 shl ecx, 0x05
    c.edi = c.edi | c.ecx;  // 0001E0B4 or edi, ecx
    c.eax = uint32_t(int32_t(int8_t((c.eax & 0xFF))));  // 0001E0B6 movsx eax, al
    c.edi = c.edi ^ c.eax;  // 0001E0B9 xor edi, eax
    SetLow8(c.eax, uint32_t(R8(c.edx + 0x1u)));  // 0001E0BB mov al, byte ptr [edx+0x01]
    c.edx = c.edx + 1u;  // 0001E0BE inc edx
    ua = (c.eax & 0xFF);
    c.ecx = c.edi;  // 0001E0C1 mov ecx, edi
    if (ua != 0) goto loc_0001E0A2;  // 0001E0C3 jnz 0x0001E0A2
    W32(0x98BB6Cu, c.ecx);  // 0001E0C5 mov [0x0098BB6C], ecx
loc_0001E0CB:
    c.ecx = R32(0x98BB6Cu);  // 0001E0CB mov ecx, [0x0098BB6C]
    LoadSS(c, 0, R32(0x83EB20u));  // 0001E0D1 movss xmm0, dword ptr [0x0083EB20]
    W32(c.esi + 0x4u, c.ecx);  // 0001E0D9 mov [esi+0x04], ecx
    W32(c.esi + 0x8u, c.xmm[0].u[0]);  // 0001E0DC movss [esi+0x08], xmm0
    c.ecx = R32(c.esi + 0xCu);  // 0001E0E1 mov ecx, [esi+0x0C]
    c.esi = c.esi + 0xCu;  // 0001E0E4 add esi, 0x0C
    if (c.ecx != 0) {  // 0001E0E9 jz 0x0001E0F6
        CallAt(c, 0x0011D5B0, 0x0001E0F0);  // 0001E0EB call 0x0011D5B0
        W32(c.esi, 0x0u);  // 0001E0F0 mov dword ptr [esi], 0x00
    }
    LoadSS(c, 0, R32(0x83EE54u));  // 0001E0F6 movss xmm0, dword ptr [0x0083EE54]
    c.edi = R32(c.esp + 0x14u);  // 0001E0FE mov edi, [esp+0x14]
    Push(c, 0x0u);  // 0001E102 push 0x00
    Push(c, 0x4u);  // 0001E104 push 0x04
    W32(c.esi + 0x4u, 0x0u);  // 0001E106 mov dword ptr [esi+0x04], 0x00
    W32(c.esi + 0x8u, c.xmm[0].u[0]);  // 0001E10D movss [esi+0x08], xmm0
    c.esi = R32(c.edi + 0x30u);  // 0001E112 mov esi, [edi+0x30]
    Push(c, 0x30u);  // 0001E115 push 0x30
    CallAt(c, 0x00093950, 0x0001E11C);  // 0001E117 call 0x00093950
    c.esp = c.esp + 0xCu;  // 0001E11C add esp, 0x0C
    if (c.eax != 0) {  // 0001E121 jz 0x0001E12E
        Push(c, c.esi);  // 0001E123 push esi
        Push(c, c.edi);  // 0001E124 push edi
        c.ecx = c.eax;  // 0001E125 mov ecx, eax
        CallAt(c, 0x00087DD0, 0x0001E12C);  // 0001E127 call 0x00087DD0
        goto loc_0001E130;  // 0001E12C jmp 0x0001E130
    }
    c.eax = 0u;  // 0001E12E xor eax, eax
loc_0001E130:
    SetLow8(c.edx, uint32_t(R8(c.esp + 0x13u)));  // 0001E130 mov dl, byte ptr [esp+0x13]
    c.edi = Pop(c);  // 0001E134 pop edi
    c.esi = Pop(c);  // 0001E135 pop esi
    c.ebp = Pop(c);  // 0001E136 pop ebp
    W8(0x95F5D1u, uint8_t(0x0u));  // 0001E137 mov byte ptr [0x0095F5D1], 0x00
    W8(0x95F5D0u, uint8_t((c.edx & 0xFF)));  // 0001E13E mov byte ptr [0x0095F5D0], dl
    c.ebx = Pop(c);  // 0001E144 pop ebx
    c.esp = c.esp + 0x105Cu;  // 0001E145 add esp, 0x105C
    return Ret(c, 0x4);  // 0001E14B ret 0x04
}

// AnimScript_Destroy (0001EB40)
// AnimScript_Destroy: the script (ecx): deletes its handler (+0xc8, virtual deleting destructor), clears the
// script flags of its entity (+0x2c handle) in +0x2a4, destroys its references (+0x30, a counted array of 0xc
// bytes) and frees it; eax as the free leaves it
void AnimScript_Destroy(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebx);  // 0001EB40 push ebx
    c.ebx = c.ecx;  // 0001EB41 mov ebx, ecx
    c.ecx = R32(c.ebx + 0xC8u);  // 0001EB43 mov ecx, [ebx+0xC8]
    if (c.ecx != 0) {  // 0001EB4B jz 0x0001EB54
        c.eax = R32(c.ecx);  // 0001EB4D mov eax, [ecx]
        Push(c, 0x1u);  // 0001EB4F push 0x01
        CallAt(c, R32(c.eax + 0x4u), 0x0001EB54);  // 0001EB51 call [eax+0x04]
    }
    c.ecx = R32(c.ebx + 0x2Cu);  // 0001EB54 mov ecx, [ebx+0x2C]
    c.eax = c.ecx;  // 0001EB57 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 0001EB59 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_0001EB88;  // 0001EB63 jnl 0x0001EB88
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 0001EB65 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 0001EB6C shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_0001EB88;  // 0001EB71 jnz 0x0001EB88
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 0001EB73 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_0001EB88;  // 0001EB7C jz 0x0001EB88
    W32(c.eax + 0x2A4u, R32(c.eax + 0x2A4u) & 0x3BFFFFFFu);  // 0001EB7E and dword ptr [eax+0x2A4], 0x3BFFFFFF
loc_0001EB88:
    c.ecx = R32(c.ebx + 0x30u);  // 0001EB88 mov ecx, [ebx+0x30]
    if (c.ecx == 0) goto loc_0001EBBD;  // 0001EB8D jz 0x0001EBBD
    c.eax = R32(c.ecx - 0x4u);  // 0001EB8F mov eax, [ecx-0x04]
    Push(c, c.ebp);  // 0001EB92 push ebp
    c.ebp = c.ecx - 0x4u;  // 0001EB93 lea ebp, [ecx-0x04]
    c.edx = c.eax + c.eax * 2;  // 0001EB96 lea edx, [eax+eax*2]
    c.eax = c.eax - 1u;  // 0001EB99 dec eax
    ua = c.eax;
    Push(c, c.esi);  // 0001EB9A push esi
    c.esi = c.ecx + c.edx * 4;  // 0001EB9B lea esi, [ecx+edx*4]
    if (int32_t(ua) < 0) goto loc_0001EBB2;  // 0001EB9E js 0x0001EBB2
    Push(c, c.edi);  // 0001EBA0 push edi
    c.edi = c.eax + 0x1u;  // 0001EBA1 lea edi, [eax+0x01]
loc_0001EBA4:
    c.esi = c.esi - 0xCu;  // 0001EBA4 sub esi, 0x0C
    c.ecx = c.esi;  // 0001EBA7 mov ecx, esi
    CallAt(c, 0x0011D640, 0x0001EBAE);  // 0001EBA9 call 0x0011D640
    c.edi = c.edi - 1u;  // 0001EBAE dec edi
    if (c.edi != 0) goto loc_0001EBA4;  // 0001EBAF jnz 0x0001EBA4
    c.edi = Pop(c);  // 0001EBB1 pop edi
loc_0001EBB2:
    Push(c, c.ebp);  // 0001EBB2 push ebp
    CallAt(c, 0x000428D0, 0x0001EBB8);  // 0001EBB3 call 0x000428D0
    c.esp = c.esp + 0x4u;  // 0001EBB8 add esp, 0x04
    c.esi = Pop(c);  // 0001EBBB pop esi
    c.ebp = Pop(c);  // 0001EBBC pop ebp
loc_0001EBBD:
    Push(c, c.ebx);  // 0001EBBD push ebx
    W32(c.ebx + 0x30u, 0x0u);  // 0001EBBE mov dword ptr [ebx+0x30], 0x00
    CallAt(c, 0x000428D0, 0x0001EBCA);  // 0001EBC5 call 0x000428D0
    c.esp = c.esp + 0x4u;  // 0001EBCA add esp, 0x04
    c.ebx = Pop(c);  // 0001EBCD pop ebx
    return Ret(c);  // 0001EBCE ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(0001DE20) { decomp::exact::AnimScript_LoadNotetracks(ctx); }
DECOMP_FUNC(0001EB40) { decomp::exact::AnimScript_Destroy(ctx); }
