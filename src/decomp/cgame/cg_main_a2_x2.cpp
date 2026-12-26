// cgame/cg_main: functions written register for register, with the calls, the stack and the registers as the game leaves them.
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

// CG_SelectWeapon (002CDE20)
// CG_SelectWeapon: unless weapon changes are locked (0x0095f91f), cg_weaponCycleDelay's stamp (the vmCvar 0x0094c230)
// set to cg.time; then, for a weapon other than the current one (0x00947fa4), the weapon vmCvar (0x00947f98) set to
// it and, unless it is the current weapon's alternate (def +0x718), the vmCvar 0x0094a3b8 set to "0". eax: 1 when it
// was selected
void CG_SelectWeapon(X86Context& c) {
    uint32_t ua = 0;
    SetLow8(c.eax, uint32_t(R8(0x95F91Fu)));  // 002CDE20 mov al, byte ptr [0x0095F91F]
    if ((c.eax & 0xFF) != 0) {  // 002CDE27 jz 0x002CDE2C
        c.eax = 0u;  // 002CDE29 xor eax, eax
        return Ret(c);  // 002CDE2B ret
    }
    c.eax = R32(0x97253Cu);  // 002CDE2C mov eax, [0x0097253C]
    Push(c, c.ebx);  // 002CDE31 push ebx
    Push(c, c.eax);  // 002CDE32 push eax
    Push(c, 0x82DED4u);  // 002CDE33 push 0x82DED4
    CallAt(c, 0x002A93D0, 0x002CDE3D);  // 002CDE38 call 0x002A93D0
    c.ecx = R32(0x94C230u);  // 002CDE3D mov ecx, [0x0094C230]
    c.ecx = uint32_t(uint32_t(c.ecx) * uint32_t(0x2Cu));  // 002CDE43 imul ecx, ecx, 0x2C
    c.edx = R32(c.ecx + 0x940A10u);  // 002CDE46 mov edx, [ecx+0x940A10]
    Push(c, 0x1u);  // 002CDE4C push 0x01
    Push(c, c.eax);  // 002CDE4E push eax
    Push(c, c.edx);  // 002CDE4F push edx
    CallAt(c, 0x0029C030, 0x002CDE55);  // 002CDE50 call 0x0029C030
    c.esp = c.esp + 0x14u;  // 002CDE55 add esp, 0x14
    c.ebx = 0x94C230u;  // 002CDE58 mov ebx, 0x94C230
    CallAt(c, 0x00296EC0, 0x002CDE62);  // 002CDE5D call 0x00296EC0
    c.eax = R32(0x947FA4u);  // 002CDE62 mov eax, [0x00947FA4]
    if (c.eax == c.esi) {  // 002CDE69 jnz 0x002CDE6F
        c.eax = 0u;  // 002CDE6B xor eax, eax
        c.ebx = Pop(c);  // 002CDE6D pop ebx
        return Ret(c);  // 002CDE6E ret
    }
    ua = c.esi;
    Push(c, c.edi);  // 002CDE71 push edi
    if (ua == 0) goto loc_002CDE8C;  // 002CDE72 jz 0x002CDE8C
    c.ecx = R32(0x95F4D8u);  // 002CDE74 mov ecx, [0x0095F4D8]
    c.edx = R32(c.ecx + c.eax * 4);  // 002CDE7A mov edx, [ecx+eax*4]
    if (c.esi != R32(c.edx + 0x718u)) goto loc_002CDE8C;  // 002CDE83 jnz 0x002CDE8C
    c.edi = 0x1u;  // 002CDE85 mov edi, 0x01
    goto loc_002CDE8E;  // 002CDE8A jmp 0x002CDE8E
loc_002CDE8C:
    c.edi = 0u;  // 002CDE8C xor edi, edi
loc_002CDE8E:
    Push(c, c.esi);  // 002CDE8E push esi
    Push(c, 0x82DED4u);  // 002CDE8F push 0x82DED4
    CallAt(c, 0x002A93D0, 0x002CDE99);  // 002CDE94 call 0x002A93D0
    Push(c, 0x1u);  // 002CDE99 push 0x01
    Push(c, c.eax);  // 002CDE9B push eax
    c.eax = R32(0x947F98u);  // 002CDE9C mov eax, [0x00947F98]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x2Cu));  // 002CDEA1 imul eax, eax, 0x2C
    c.ecx = R32(c.eax + 0x940A10u);  // 002CDEA4 mov ecx, [eax+0x940A10]
    Push(c, c.ecx);  // 002CDEAA push ecx
    CallAt(c, 0x0029C030, 0x002CDEB0);  // 002CDEAB call 0x0029C030
    c.esp = c.esp + 0x14u;  // 002CDEB0 add esp, 0x14
    c.ebx = 0x947F98u;  // 002CDEB3 mov ebx, 0x947F98
    CallAt(c, 0x00296EC0, 0x002CDEBD);  // 002CDEB8 call 0x00296EC0
    ua = c.edi;
    c.edi = Pop(c);  // 002CDEBF pop edi
    if (ua == 0) {  // 002CDEC0 jnz 0x002CDEEB
        c.edx = R32(0x94A3B8u);  // 002CDEC2 mov edx, [0x0094A3B8]
        c.edx = uint32_t(uint32_t(c.edx) * uint32_t(0x2Cu));  // 002CDEC8 imul edx, edx, 0x2C
        c.eax = R32(c.edx + 0x940A10u);  // 002CDECB mov eax, [edx+0x940A10]
        Push(c, 0x1u);  // 002CDED1 push 0x01
        Push(c, 0x82E058u);  // 002CDED3 push 0x82E058
        Push(c, c.eax);  // 002CDED8 push eax
        CallAt(c, 0x0029C030, 0x002CDEDE);  // 002CDED9 call 0x0029C030
        c.esp = c.esp + 0xCu;  // 002CDEDE add esp, 0x0C
        c.ebx = 0x94A3B8u;  // 002CDEE1 mov ebx, 0x94A3B8
        CallAt(c, 0x00296EC0, 0x002CDEEB);  // 002CDEE6 call 0x00296EC0
    }
    c.eax = 0x1u;  // 002CDEEB mov eax, 0x01
    c.ebx = Pop(c);  // 002CDEF0 pop ebx
    return Ret(c);  // 002CDEF1 ret
}

// HudElem_SetShaderTimer (00301D30)
// HudElem_SetShaderTimer: hud element index becomes a timer of a kind drawn with a shader (RE_RegisterShader of name,
// +0x38) of width and height (+0x30, +0x34): it runs for seconds (its time +0x5c, cg.time 0x98540c plus them) and
// fades over fade seconds (+0x60); its other fields cleared. eax, ecx, edx and xmm0 as the game leaves them
void HudElem_SetShaderTimer(X86Context& c) {
    x87_push(c, double(F(c.esp + 0xCu)));  // 00301D30 fld [esp+0x0C]
    Push(c, c.ebx);  // 00301D34 push ebx
    { uint32_t ea = (uint32_t)(0x83EB9Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00301D35 fmul [0x0083EB9C]
    Push(c, c.esi);  // 00301D3B push esi
    c.esi = c.eax;  // 00301D3C mov esi, eax
    c.esi = uint32_t(uint32_t(c.esi) * uint32_t(0x7Cu));  // 00301D3E imul esi, esi, 0x7C
    Push(c, c.edi);  // 00301D41 push edi
    c.esp = c.esp - 0x8u;  // 00301D42 sub esp, 0x08
    c.esi = c.esi + 0x94CC88u;  // 00301D45 add esi, 0x94CC88
    { uint32_t ea = (uint32_t)(c.esp); kernel::G<double>(ea) = ST(c, 0); x87_pop(c); }  // 00301D4B fstp [esp]
    CallAt(c, 0x001EF3FD, 0x00301D53);  // 00301D4E call 0x001EF3FD
    CallAt(c, 0x001F0BF4, 0x00301D58);  // 00301D53 call 0x001F0BF4
    x87_push(c, double(F(c.esp + 0x24u)));  // 00301D58 fld [esp+0x24]
    { uint32_t ea = (uint32_t)(0x83EB9Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00301D5C fmul [0x0083EB9C]
    c.edi = c.eax;  // 00301D62 mov edi, eax
    { uint32_t ea = (uint32_t)(c.esp); kernel::G<double>(ea) = ST(c, 0); x87_pop(c); }  // 00301D64 fstp [esp]
    CallAt(c, 0x001EF3FD, 0x00301D6C);  // 00301D67 call 0x001EF3FD
    c.esp = c.esp + 0x8u;  // 00301D6C add esp, 0x08
    CallAt(c, 0x001F0BF4, 0x00301D74);  // 00301D6F call 0x001F0BF4
    c.edx = R32(c.esp + 0x14u);  // 00301D74 mov edx, [esp+0x14]
    c.ebx = c.eax;  // 00301D78 mov ebx, eax
    CallAt(c, 0x0023EC30, 0x00301D7F);  // 00301D7A call 0x0023EC30
    c.edx = R32(0x98540Cu);  // 00301D7F mov edx, [0x0098540C]
    c.xmm[0] = X86Xmm{};  // 00301D85 xorps xmm0, xmm0
    c.ecx = 0u;  // 00301D88 xor ecx, ecx
    W32(c.esi + 0x3Cu, c.ecx);  // 00301D8A mov [esi+0x3C], ecx
    W32(c.esi + 0x40u, c.ecx);  // 00301D8D mov [esi+0x40], ecx
    W32(c.esi + 0x44u, c.ecx);  // 00301D90 mov [esi+0x44], ecx
    W32(c.esi + 0x48u, c.ecx);  // 00301D93 mov [esi+0x48], ecx
    W32(c.esi + 0x68u, c.ecx);  // 00301D96 mov [esi+0x68], ecx
    c.ecx = R32(c.esp + 0x10u);  // 00301D99 mov ecx, [esp+0x10]
    W32(c.esi, c.ecx);  // 00301D9D mov [esi], ecx
    c.ecx = R32(c.esp + 0x24u);  // 00301D9F mov ecx, [esp+0x24]
    W32(c.esi + 0x38u, c.eax);  // 00301DA3 mov [esi+0x38], eax
    c.eax = R32(c.esp + 0x20u);  // 00301DA6 mov eax, [esp+0x20]
    c.edx = c.edx + c.edi;  // 00301DAA add edx, edi
    c.edi = Pop(c);  // 00301DAC pop edi
    W32(c.esi + 0x60u, c.ebx);  // 00301DAD mov [esi+0x60], ebx
    W32(c.esi + 0x64u, c.xmm[0].u[0]);  // 00301DB0 movss [esi+0x64], xmm0
    W32(c.esi + 0x5Cu, c.edx);  // 00301DB5 mov [esi+0x5C], edx
    W32(c.esi + 0x30u, c.eax);  // 00301DB8 mov [esi+0x30], eax
    W32(c.esi + 0x34u, c.ecx);  // 00301DBB mov [esi+0x34], ecx
    c.esi = Pop(c);  // 00301DBE pop esi
    c.ebx = Pop(c);  // 00301DBF pop ebx
    return Ret(c);  // 00301DC0 ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(002CDE20) { decomp::exact::CG_SelectWeapon(ctx); }
DECOMP_FUNC(00301D30) { decomp::exact::HudElem_SetShaderTimer(ctx); }
