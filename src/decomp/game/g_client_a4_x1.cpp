// game/g_client: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/fpu.h"
#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// G_ClientImpacts (00251920): ClientImpacts with the argument, the entity's touch count (+0x7C) and list (+0x80)
// (in: EAX)
void G_ClientImpacts(X86Context& c) {
    c.edx = R32(c.eax + 0x7Cu);  // 00251920 mov edx, [eax+0x7C]
    c.ecx = c.eax + 0x80u;  // 00251923 lea ecx, [eax+0x80]
    c.eax = R32(c.esp + 0x4u);  // 00251929 mov eax, [esp+0x04]
    Push(c, c.ecx);  // 0025192D push ecx
    Push(c, c.edx);  // 0025192E push edx
    Push(c, c.eax);  // 0025192F push eax
    CallAt(c, 0x00250BF0, 0x00251935);  // 00251930 call 0x00250BF0
    c.esp = c.esp + 0xCu;  // 00251935 add esp, 0x0C
    return Ret(c);  // 00251938 ret
}

// Player_Touch (002538F0): the player touches a sentient: an actor's claimed node taken when it is at it
void Player_Touch(X86Context& c) {
    Push(c, c.ebp);  // 002538F0 push ebp
    c.ebp = R32(c.esp + 0xCu);  // 002538F1 mov ebp, [esp+0x0C]
    Push(c, c.esi);  // 002538F5 push esi
    Push(c, c.edi);  // 002538F6 push edi
    c.edi = R32(c.esp + 0x10u);  // 002538F7 mov edi, [esp+0x10]
    c.edx = c.ebp;  // 002538FB mov edx, ebp
    CallAt(c, 0x0024D3C0, 0x00253902);  // 002538FD call 0x0024D3C0
    if (c.eax == 0) {  // 00253904 jnz 0x00253918
        c.eax = R32(c.edi + 0x23Cu);  // 00253906 mov eax, [edi+0x23C]
        c.ecx = R32(0x98540Cu);  // 0025390C mov ecx, [0x0098540C]
        W32(c.eax + 0x620u, c.ecx);  // 00253912 mov [eax+0x620], ecx
    }
    c.edx = R32(c.edi + 0x23Cu);  // 00253918 mov edx, [edi+0x23C]
    c.eax = R32(0x98540Cu);  // 0025391E mov eax, [0x0098540C]
    W32(c.edx + 0x624u, c.eax);  // 00253923 mov [edx+0x624], eax
    c.esi = R32(c.ebp + 0x240u);  // 00253929 mov esi, [ebp+0x240]
    if (c.esi == 0) goto loc_002539FE;  // 00253931 jz 0x002539FE
    c.eax = R32(c.esi + 0x1390u);  // 00253937 mov eax, [esi+0x1390]
    if (c.eax != 0) goto loc_002539FE;  // 0025393F jnz 0x002539FE
    c.eax = R32(c.esi + 0x7D8u);  // 00253945 mov eax, [esi+0x7D8]
    if (c.eax != 0) goto loc_002539FE;  // 0025394D jnz 0x002539FE
    if ((R32(c.esi + 0x310u) & 0x2000000u) == 0) goto loc_002539FE;  // 0025395D jz 0x002539FE
    Push(c, c.ebx);  // 00253963 push ebx
    c.edx = c.esi;  // 00253964 mov edx, esi
    CallAt(c, 0x00201D40, 0x0025396B);  // 00253966 call 0x00201D40
    if (c.eax != 0) {  // 0025396D jz 0x002539C6
        c.eax = R32(c.edi + 0x23Cu);  // 0025396F mov eax, [edi+0x23C]
        LoadSS(c, 1, R32(c.eax + 0x5B4u));  // 00253975 movss xmm1, dword ptr [eax+0x5B4]
        c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.edi + 0x144u);  // 0025397D subss xmm1, [edi+0x144]
        LoadSS(c, 0, R32(c.eax + 0x5B0u));  // 00253985 movss xmm0, dword ptr [eax+0x5B0]
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.edi + 0x140u);  // 0025398D subss xmm0, [edi+0x140]
        c.eax = c.eax + 0x5B0u;  // 00253995 add eax, 0x5B0
        c.xmm[2] = c.xmm[1];  // 0025399A movaps xmm2, xmm1
        c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 0025399D mulss xmm2, xmm1
        c.xmm[1] = c.xmm[0];  // 002539A1 movaps xmm1, xmm0
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002539A4 mulss xmm1, xmm0
        c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 002539A8 addss xmm2, xmm1
        if (c.xmm[2].f[0] >= F(0x83EB94u)) goto loc_002539FD;  // 002539B3 jnb 0x002539FD
        c.eax = R32(c.ebp + 0x244u);  // 002539B5 mov eax, [ebp+0x244]
        c.ebx = R32(c.edi + 0x244u);  // 002539BB mov ebx, [edi+0x244]
        CallAt(c, 0x002048C0, 0x002539C6);  // 002539C1 call 0x002048C0
    }
    c.ecx = R32(c.edi + 0x244u);  // 002539C6 mov ecx, [edi+0x244]
    c.edx = R32(c.ecx + 0x4u);  // 002539CC mov edx, [ecx+0x04]
    Push(c, c.edx);  // 002539CF push edx
    CallAt(c, 0x000123D0, 0x002539D5);  // 002539D0 call 0x000123D0
    c.ecx = c.eax;  // 002539D5 mov ecx, eax
    c.eax = R32(c.ebp + 0x244u);  // 002539D7 mov eax, [ebp+0x244]
    c.edx = 0x1u;  // 002539DD mov edx, 0x01
    c.edx = c.edx << (c.ecx & 31);  // 002539E2 shl edx, cl
    c.ecx = R32(c.eax + 0x4u);  // 002539E4 mov ecx, [eax+0x04]
    c.ebx = 0x1u;  // 002539E7 mov ebx, 0x01
    c.ebx = c.ebx << (c.ecx & 31);  // 002539EC shl ebx, cl
    c.edx = ~c.edx;  // 002539EE not edx
    c.esp = c.esp + 0x4u;  // 002539F0 add esp, 0x04
    if ((c.ebx & c.edx) == 0) goto loc_002539FD;  // 002539F5 jz 0x002539FD
    W32(c.esi + 0x1390u, c.edi);  // 002539F7 mov [esi+0x1390], edi
loc_002539FD:
    c.ebx = Pop(c);  // 002539FD pop ebx
loc_002539FE:
    c.edi = Pop(c);  // 002539FE pop edi
    c.esi = Pop(c);  // 002539FF pop esi
    c.ebp = Pop(c);  // 00253A00 pop ebp
    return Ret(c);  // 00253A01 ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(00251920) { decomp::exact::G_ClientImpacts(ctx); }
DECOMP_FUNC(002538F0) { decomp::exact::Player_Touch(ctx); }
