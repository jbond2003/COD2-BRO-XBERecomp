// cgame/cg_hud: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/fpu.h"
#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// HudCompIconCount_Draw (00310B80)
// an icon with a count: its count (+0x10, one more with the extra icon +0x14) of icons in rows of 8 leftwards and
// upwards from (580, 410), 24 pixels apart; the extra one (+0x18 its place) drawn with the second picture (+0xc),
// the others with the first (+8); nothing when hidden or without the second picture
void HudCompIconCount_Draw(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0x8u;  // 00310B80 sub esp, 0x08
    Push(c, c.esi);  // 00310B83 push esi
    c.esi = c.ecx;  // 00310B84 mov esi, ecx
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x4u)));  // 00310B86 mov al, byte ptr [esi+0x04]
    if ((c.eax & 0xFF) == 0) goto loc_00310C3F;  // 00310B8B jz 0x00310C3F
    c.eax = R32(c.esi + 0xCu);  // 00310B91 mov eax, [esi+0x0C]
    if (c.eax == 0) goto loc_00310C3F;  // 00310B96 jz 0x00310C3F
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x14u)));  // 00310B9C mov al, byte ptr [esi+0x14]
    ua = (c.eax & 0xFF);
    Push(c, c.ebx);  // 00310BA1 push ebx
    c.ebx = R32(c.esi + 0x10u);  // 00310BA2 mov ebx, [esi+0x10]
    if (ua != 0) {  // 00310BA5 jz 0x00310BA8
        c.ebx = c.ebx + 1u;  // 00310BA7 inc ebx
    }
    Push(c, c.edi);  // 00310BA8 push edi
    c.edi = 0u;  // 00310BA9 xor edi, edi
    if (int32_t(c.ebx) <= 0) goto loc_00310C3D;  // 00310BAD jle 0x00310C3D
loc_00310BB3:
    c.edx = 0u;  // 00310BB3 xor edx, edx
    c.ecx = 0x8u;  // 00310BB5 mov ecx, 0x08
    c.eax = c.edi;  // 00310BBA mov eax, edi
    { uint64_t n = ((uint64_t)c.edx << 32) | c.eax; uint32_t d = (uint32_t)c.ecx; if (!d) x86_trap(c, 0x310BBC, "divide error"); uint64_t q = n / d; if (q > 0xFFFFFFFFull) x86_trap(c, 0x310BBC, "divide error"); c.eax = (uint32_t)q; c.edx = (uint32_t)(n % d); }  // 00310BBC div ecx
    c.ecx = 0x244u;  // 00310BBE mov ecx, 0x244
    c.edx = c.edx + c.edx * 2;  // 00310BC3 lea edx, [edx+edx*2]
    c.edx = c.edx << 3u;  // 00310BC6 shl edx, 0x03
    c.ecx = c.ecx - c.edx;  // 00310BC9 sub ecx, edx
    c.edx = c.eax + c.eax * 2;  // 00310BCB lea edx, [eax+eax*2]
    c.edx = c.edx << 3u;  // 00310BCE shl edx, 0x03
    c.eax = 0x19Au;  // 00310BD1 mov eax, 0x19A
    c.eax = c.eax - c.edx;  // 00310BD6 sub eax, edx
    c.xmm[0].f[0] = float(int32_t(c.ecx));  // 00310BD8 cvtsi2ss xmm0, ecx
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00310BDC movss [esp+0x10], xmm0
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00310BE2 cvtsi2ss xmm0, eax
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x14u)));  // 00310BE6 mov al, byte ptr [esi+0x14]
    ua = (c.eax & 0xFF);
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 00310BEB movss [esp+0x0C], xmm0
    if (ua == 0) goto loc_00310C17;  // 00310BF1 jz 0x00310C17
    if (c.edi != R32(c.esi + 0x18u)) goto loc_00310C17;  // 00310BF6 jnz 0x00310C17
    c.eax = R32(c.esp + 0xCu);  // 00310BF8 mov eax, [esp+0x0C]
    c.ecx = R32(c.esi + 0xCu);  // 00310BFC mov ecx, [esi+0x0C]
    c.edx = R32(c.ecx);  // 00310BFF mov edx, [ecx]
    Push(c, c.eax);  // 00310C01 push eax
    c.eax = R32(c.esp + 0x14u);  // 00310C02 mov eax, [esp+0x14]
    Push(c, c.eax);  // 00310C06 push eax
    CallAt(c, R32(c.edx + 0x8Cu), 0x00310C0D);  // 00310C07 call [edx+0x8C]
    c.ecx = R32(c.esi + 0xCu);  // 00310C0D mov ecx, [esi+0x0C]
    c.edx = R32(c.ecx);  // 00310C10 mov edx, [ecx]
    CallAt(c, R32(c.edx + 0x44u), 0x00310C15);  // 00310C12 call [edx+0x44]
    goto loc_00310C34;  // 00310C15 jmp 0x00310C34
loc_00310C17:
    c.edx = R32(c.esp + 0xCu);  // 00310C17 mov edx, [esp+0x0C]
    c.ecx = R32(c.esi + 0x8u);  // 00310C1B mov ecx, [esi+0x08]
    c.eax = R32(c.ecx);  // 00310C1E mov eax, [ecx]
    Push(c, c.edx);  // 00310C20 push edx
    c.edx = R32(c.esp + 0x14u);  // 00310C21 mov edx, [esp+0x14]
    Push(c, c.edx);  // 00310C25 push edx
    CallAt(c, R32(c.eax + 0x8Cu), 0x00310C2C);  // 00310C26 call [eax+0x8C]
    c.ecx = R32(c.esi + 0x8u);  // 00310C2C mov ecx, [esi+0x08]
    c.eax = R32(c.ecx);  // 00310C2F mov eax, [ecx]
    CallAt(c, R32(c.eax + 0x44u), 0x00310C34);  // 00310C31 call [eax+0x44]
loc_00310C34:
    c.edi = c.edi + 1u;  // 00310C34 inc edi
    if (int32_t(c.edi) < int32_t(c.ebx)) goto loc_00310BB3;  // 00310C37 jl 0x00310BB3
loc_00310C3D:
    c.edi = Pop(c);  // 00310C3D pop edi
    c.ebx = Pop(c);  // 00310C3E pop ebx
loc_00310C3F:
    c.esi = Pop(c);  // 00310C3F pop esi
    c.esp = c.esp + 0x8u;  // 00310C40 add esp, 0x08
    return Ret(c);  // 00310C43 ret
}

// HudCompBomberMap_Draw (00310D60)
// HudCompBomberMap_Draw (thiscall): while shown (+4) and with its map (+0x30): the map, then its ten markers (+8..)
// drawn (+0x44), the draw state popped (0x5e730); then its three overlay pictures (+0x34, +0x38, +0x3c) the same
// way. eax the last call's, else as the tests leave it
void HudCompBomberMap_Draw(X86Context& c) {
    Push(c, c.esi);  // 00310D60 push esi
    c.esi = c.ecx;  // 00310D61 mov esi, ecx
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x4u)));  // 00310D63 mov al, byte ptr [esi+0x04]
    if ((c.eax & 0xFF) == 0) goto loc_00310E01;  // 00310D68 jz 0x00310E01
    c.eax = R32(c.esi + 0x30u);  // 00310D6E mov eax, [esi+0x30]
    if (c.eax == 0) goto loc_00310E01;  // 00310D73 jz 0x00310E01
    Push(c, c.ebx);  // 00310D79 push ebx
    Push(c, c.edi);  // 00310D7A push edi
    Push(c, 0x0u);  // 00310D7B push 0x00
    CallAt(c, 0x00062FC0, 0x00310D82);  // 00310D7D call 0x00062FC0
    Push(c, 0x0u);  // 00310D82 push 0x00
    CallAt(c, 0x0005E430, 0x00310D89);  // 00310D84 call 0x0005E430
    Push(c, 0x0u);  // 00310D89 push 0x00
    CallAt(c, 0x0005E4B0, 0x00310D90);  // 00310D8B call 0x0005E4B0
    Push(c, 0x0u);  // 00310D90 push 0x00
    CallAt(c, 0x0005E490, 0x00310D97);  // 00310D92 call 0x0005E490
    c.ecx = R32(c.esi + 0x30u);  // 00310D97 mov ecx, [esi+0x30]
    c.eax = R32(c.ecx);  // 00310D9A mov eax, [ecx]
    c.esp = c.esp + 0x10u;  // 00310D9C add esp, 0x10
    CallAt(c, R32(c.eax + 0x44u), 0x00310DA2);  // 00310D9F call [eax+0x44]
    c.edi = c.esi + 0x8u;  // 00310DA2 lea edi, [esi+0x08]
    c.ebx = 0xAu;  // 00310DA5 mov ebx, 0x0A
    // 00310DAA lea ebx, [ebx] (filler)
loc_00310DB0:
    c.ecx = R32(c.edi);  // 00310DB0 mov ecx, [edi]
    c.edx = R32(c.ecx);  // 00310DB2 mov edx, [ecx]
    CallAt(c, R32(c.edx + 0x44u), 0x00310DB7);  // 00310DB4 call [edx+0x44]
    c.edi = c.edi + 0x4u;  // 00310DB7 add edi, 0x04
    c.ebx = c.ebx - 1u;  // 00310DBA dec ebx
    if (c.ebx != 0) goto loc_00310DB0;  // 00310DBB jnz 0x00310DB0
    CallAt(c, 0x0005E730, 0x00310DC2);  // 00310DBD call 0x0005E730
    Push(c, 0x0u);  // 00310DC2 push 0x00
    CallAt(c, 0x00062FC0, 0x00310DC9);  // 00310DC4 call 0x00062FC0
    Push(c, 0x0u);  // 00310DC9 push 0x00
    CallAt(c, 0x0005E430, 0x00310DD0);  // 00310DCB call 0x0005E430
    Push(c, 0x0u);  // 00310DD0 push 0x00
    CallAt(c, 0x0005E4B0, 0x00310DD7);  // 00310DD2 call 0x0005E4B0
    Push(c, 0x0u);  // 00310DD7 push 0x00
    CallAt(c, 0x0005E490, 0x00310DDE);  // 00310DD9 call 0x0005E490
    c.ecx = R32(c.esi + 0x34u);  // 00310DDE mov ecx, [esi+0x34]
    c.eax = R32(c.ecx);  // 00310DE1 mov eax, [ecx]
    c.esp = c.esp + 0x10u;  // 00310DE3 add esp, 0x10
    CallAt(c, R32(c.eax + 0x44u), 0x00310DE9);  // 00310DE6 call [eax+0x44]
    c.ecx = R32(c.esi + 0x38u);  // 00310DE9 mov ecx, [esi+0x38]
    c.edx = R32(c.ecx);  // 00310DEC mov edx, [ecx]
    CallAt(c, R32(c.edx + 0x44u), 0x00310DF1);  // 00310DEE call [edx+0x44]
    c.ecx = R32(c.esi + 0x3Cu);  // 00310DF1 mov ecx, [esi+0x3C]
    c.eax = R32(c.ecx);  // 00310DF4 mov eax, [ecx]
    CallAt(c, R32(c.eax + 0x44u), 0x00310DF9);  // 00310DF6 call [eax+0x44]
    c.edi = Pop(c);  // 00310DF9 pop edi
    c.ebx = Pop(c);  // 00310DFA pop ebx
    c.esi = Pop(c);  // 00310DFB pop esi
    return Jump(c, 0x0005E730);  // 00310DFC jmp 0x0005E730
loc_00310E01:
    c.esi = Pop(c);  // 00310E01 pop esi
    return Ret(c);  // 00310E02 ret
}

// HudCompMeter_SetCount (00311090)
// a meter of 12 pips (pairs of on and off pictures from +0xc): the first `count` on (vtable +0x34 with 1 on the first,
// 0 on the second), the rest off. The game stores each flag byte into the count's own argument word (arg) and passes
// the whole word, so the upper bytes are the count's.
void HudCompMeter_SetCount(X86Context& c) {
    Push(c, c.ebp);  // 00311090 push ebp
    c.ebp = R32(c.esp + 0x8u);  // 00311091 mov ebp, [esp+0x08]
    Push(c, c.edi);  // 00311095 push edi
    c.edi = c.eax;  // 00311096 mov edi, eax
    c.eax = R32(c.edi + 0x8u);  // 00311098 mov eax, [edi+0x08]
    if (c.eax == 0) goto loc_003110D4;  // 0031109D jz 0x003110D4
    Push(c, c.ebx);  // 0031109F push ebx
    Push(c, c.esi);  // 003110A0 push esi
    c.esi = 0u;  // 003110A1 xor esi, esi
    c.edi = c.edi + 0x10u;  // 003110A3 add edi, 0x10
loc_003110A6:
    c.ecx = R32(c.edi - 0x4u);  // 003110A6 mov ecx, [edi-0x04]
    c.eax = R32(c.ecx);  // 003110A9 mov eax, [ecx]
    SetLow8(c.ebx, (int32_t(c.esi) < int32_t(c.ebp)) ? 1u : 0u);  // 003110AD setl bl
    W8(c.esp + 0x14u, uint8_t((c.ebx & 0xFF)));  // 003110B0 mov byte ptr [esp+0x14], bl
    c.edx = R32(c.esp + 0x14u);  // 003110B4 mov edx, [esp+0x14]
    Push(c, c.edx);  // 003110B8 push edx
    CallAt(c, R32(c.eax + 0x34u), 0x003110BC);  // 003110B9 call [eax+0x34]
    c.ecx = R32(c.edi);  // 003110BC mov ecx, [edi]
    c.eax = R32(c.ecx);  // 003110BE mov eax, [ecx]
    SetLow8(c.edx, ((c.ebx & 0xFF) == 0) ? 1u : 0u);  // 003110C2 setz dl
    Push(c, c.edx);  // 003110C5 push edx
    CallAt(c, R32(c.eax + 0x34u), 0x003110C9);  // 003110C6 call [eax+0x34]
    c.esi = c.esi + 1u;  // 003110C9 inc esi
    c.edi = c.edi + 0x8u;  // 003110CA add edi, 0x08
    if (int32_t(c.esi) < int32_t(0xCu)) goto loc_003110A6;  // 003110D0 jl 0x003110A6
    c.esi = Pop(c);  // 003110D2 pop esi
    c.ebx = Pop(c);  // 003110D3 pop ebx
loc_003110D4:
    c.edi = Pop(c);  // 003110D4 pop edi
    c.ebp = Pop(c);  // 003110D5 pop ebp
    return Ret(c, 0x4);  // 003110D6 ret 0x04
}

// HudCompHint_Draw (003110E0)
// the hint: the button's picture (+0x21c, one of 0x84 from +8) and the hint's text (+0x218), while shown and not
// hidden by +0x224
void HudCompHint_Draw(X86Context& c) {
    Push(c, c.esi);  // 003110E0 push esi
    c.esi = c.ecx;  // 003110E1 mov esi, ecx
    c.eax = R32(c.esi);  // 003110E3 mov eax, [esi]
    CallAt(c, R32(c.eax + 0x10u), 0x003110E8);  // 003110E5 call [eax+0x10]
    if ((c.eax & 0xFF) == 0) goto loc_0031111E;  // 003110EA jz 0x0031111E
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x224u)));  // 003110EC mov al, byte ptr [esi+0x224]
    if ((c.eax & 0xFF) != 0) goto loc_0031111E;  // 003110F4 jnz 0x0031111E
    c.eax = R32(c.esi + 0x21Cu);  // 003110F6 mov eax, [esi+0x21C]
    if (int32_t(c.eax) < 0) goto loc_00311112;  // 003110FE jl 0x00311112
    if (int32_t(c.eax) >= int32_t(0x84u)) goto loc_00311112;  // 00311105 jnl 0x00311112
    c.ecx = c.eax;  // 00311107 mov ecx, eax
    c.ecx = R32(c.esi + c.ecx * 4 + 0x8u);  // 00311109 mov ecx, [esi+ecx*4+0x08]
    c.edx = R32(c.ecx);  // 0031110D mov edx, [ecx]
    CallAt(c, R32(c.edx + 0x44u), 0x00311112);  // 0031110F call [edx+0x44]
loc_00311112:
    c.ecx = R32(c.esi + 0x218u);  // 00311112 mov ecx, [esi+0x218]
    c.eax = R32(c.ecx);  // 00311118 mov eax, [ecx]
    c.esi = Pop(c);  // 0031111A pop esi
    return Jump(c, R32(c.eax + 0x3Cu));  // 0031111B jmp [eax+0x3C]
loc_0031111E:
    c.esi = Pop(c);  // 0031111E pop esi
    return Ret(c);  // 0031111F ret
}

// HudCompCompass_DrawMarkerList (00311270)
// the objective markers (+0x1210, 16 of 0x1c bytes: +0 x, +4 y, +8 alpha, +0xc shown, +0x10 the arrow's alpha, +0x14
// its angle, +0x18 the arrow shown, +0x19 and +0x1a the kind): each placed and drawn with the picture of its kind (+0x20,
// +0x24, else +0x28), then with the arrow shown the arrow picture (+0x1c) reset, faded, placed, turned (+0x5c with 1)
// and drawn
void HudCompCompass_DrawMarkerList(X86Context& c) {
    Push(c, c.ebx);  // 00311270 push ebx
    Push(c, c.ebp);  // 00311271 push ebp
    Push(c, c.esi);  // 00311272 push esi
    c.esi = c.edi + 0x1229u;  // 00311273 lea esi, [edi+0x1229]
    c.ebp = 0x10u;  // 00311279 mov ebp, 0x10
    // 0031127E mov edi, edi (filler)
loc_00311280:
    SetLow8(c.eax, uint32_t(R8(c.esi - 0xDu)));  // 00311280 mov al, byte ptr [esi-0x0D]
    if ((c.eax & 0xFF) == 0) goto loc_00311313;  // 00311285 jz 0x00311313
    if (uint32_t(R8(c.esi)) != 0x0u) {  // 0031128E jz 0x00311295
        c.ebx = R32(c.edi + 0x20u);  // 00311290 mov ebx, [edi+0x20]
        goto loc_003112A4;  // 00311293 jmp 0x003112A4
    }
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x1u)));  // 00311295 mov al, byte ptr [esi+0x01]
    if ((c.eax & 0xFF) != 0) {  // 0031129A jz 0x003112A1
        c.ebx = R32(c.edi + 0x24u);  // 0031129C mov ebx, [edi+0x24]
        goto loc_003112A4;  // 0031129F jmp 0x003112A4
    }
    c.ebx = R32(c.edi + 0x28u);  // 003112A1 mov ebx, [edi+0x28]
loc_003112A4:
    if (c.ebx != 0) {  // 003112A6 jz 0x003112CC
        c.ecx = R32(c.esi - 0x15u);  // 003112A8 mov ecx, [esi-0x15]
        c.edx = R32(c.esi - 0x19u);  // 003112AB mov edx, [esi-0x19]
        c.eax = R32(c.ebx);  // 003112AE mov eax, [ebx]
        Push(c, c.ecx);  // 003112B0 push ecx
        Push(c, c.edx);  // 003112B1 push edx
        c.ecx = c.ebx;  // 003112B2 mov ecx, ebx
        CallAt(c, R32(c.eax + 0x8Cu), 0x003112BA);  // 003112B4 call [eax+0x8C]
        c.ecx = R32(c.esi - 0x11u);  // 003112BA mov ecx, [esi-0x11]
        c.eax = R32(c.ebx);  // 003112BD mov eax, [ebx]
        Push(c, c.ecx);  // 003112BF push ecx
        c.ecx = c.ebx;  // 003112C0 mov ecx, ebx
        CallAt(c, R32(c.eax + 0x78u), 0x003112C5);  // 003112C2 call [eax+0x78]
        c.edx = R32(c.ebx);  // 003112C5 mov edx, [ebx]
        c.ecx = c.ebx;  // 003112C7 mov ecx, ebx
        CallAt(c, R32(c.edx + 0x44u), 0x003112CC);  // 003112C9 call [edx+0x44]
    }
    SetLow8(c.eax, uint32_t(R8(c.esi - 0x1u)));  // 003112CC mov al, byte ptr [esi-0x01]
    if ((c.eax & 0xFF) == 0) goto loc_00311313;  // 003112D1 jz 0x00311313
    c.ecx = R32(c.edi + 0x1Cu);  // 003112D3 mov ecx, [edi+0x1C]
    c.eax = R32(c.ecx);  // 003112D6 mov eax, [ecx]
    CallAt(c, R32(c.eax + 0x90u), 0x003112DE);  // 003112D8 call [eax+0x90]
    c.ecx = R32(c.edi + 0x1Cu);  // 003112DE mov ecx, [edi+0x1C]
    c.eax = R32(c.esi - 0x9u);  // 003112E1 mov eax, [esi-0x09]
    c.edx = R32(c.ecx);  // 003112E4 mov edx, [ecx]
    Push(c, c.eax);  // 003112E6 push eax
    CallAt(c, R32(c.edx + 0x78u), 0x003112EA);  // 003112E7 call [edx+0x78]
    c.eax = R32(c.esi - 0x15u);  // 003112EA mov eax, [esi-0x15]
    c.ecx = R32(c.edi + 0x1Cu);  // 003112ED mov ecx, [edi+0x1C]
    c.edx = R32(c.ecx);  // 003112F0 mov edx, [ecx]
    Push(c, c.eax);  // 003112F2 push eax
    c.eax = R32(c.esi - 0x19u);  // 003112F3 mov eax, [esi-0x19]
    Push(c, c.eax);  // 003112F6 push eax
    CallAt(c, R32(c.edx + 0x8Cu), 0x003112FD);  // 003112F7 call [edx+0x8C]
    c.ecx = R32(c.edi + 0x1Cu);  // 003112FD mov ecx, [edi+0x1C]
    c.eax = R32(c.esi - 0x5u);  // 00311300 mov eax, [esi-0x05]
    c.edx = R32(c.ecx);  // 00311303 mov edx, [ecx]
    Push(c, 0x1u);  // 00311305 push 0x01
    Push(c, c.eax);  // 00311307 push eax
    CallAt(c, R32(c.edx + 0x5Cu), 0x0031130B);  // 00311308 call [edx+0x5C]
    c.ecx = R32(c.edi + 0x1Cu);  // 0031130B mov ecx, [edi+0x1C]
    c.edx = R32(c.ecx);  // 0031130E mov edx, [ecx]
    CallAt(c, R32(c.edx + 0x44u), 0x00311313);  // 00311310 call [edx+0x44]
loc_00311313:
    c.esi = c.esi + 0x1Cu;  // 00311313 add esi, 0x1C
    c.ebp = c.ebp - 1u;  // 00311316 dec ebp
    if (c.ebp != 0) goto loc_00311280;  // 00311317 jnz 0x00311280
    c.esi = Pop(c);  // 0031131D pop esi
    c.ebp = Pop(c);  // 0031131E pop ebp
    c.ebx = Pop(c);  // 0031131F pop ebx
    return Ret(c);  // 00311320 ret
}

// HudCompTankReticle_Draw (00311350)
// the tank's reticle (+8) while the player is in a vehicle (pm_flags 0x972610 bit 0x100000) and not in its third
// person view (0x972a38 == 1); with a lock (+0x40 >= 0) the four corner pictures (+0xc..+0x18) too
void HudCompTankReticle_Draw(X86Context& c) {
    Push(c, c.esi);  // 00311350 push esi
    c.esi = c.ecx;  // 00311351 mov esi, ecx
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x4u)));  // 00311353 mov al, byte ptr [esi+0x04]
    if ((c.eax & 0xFF) == 0) goto loc_0031139E;  // 00311358 jz 0x0031139E
    c.eax = R32(c.esi + 0x8u);  // 0031135A mov eax, [esi+0x08]
    if (c.eax == 0) goto loc_0031139E;  // 0031135F jz 0x0031139E
    if ((R32(0x972610u) & 0x100000u) == 0) goto loc_0031139E;  // 0031136B jz 0x0031139E
    if (R32(0x972A38u) == 0x1u) goto loc_0031139E;  // 00311374 jz 0x0031139E
    c.ecx = R32(c.esi + 0x8u);  // 00311376 mov ecx, [esi+0x08]
    c.eax = R32(c.ecx);  // 00311379 mov eax, [ecx]
    CallAt(c, R32(c.eax + 0x44u), 0x0031137E);  // 0031137B call [eax+0x44]
    c.eax = R32(c.esi + 0x40u);  // 0031137E mov eax, [esi+0x40]
    if (int32_t(c.eax) < 0) goto loc_0031139E;  // 00311383 jl 0x0031139E
    Push(c, c.edi);  // 00311385 push edi
    c.esi = c.esi + 0xCu;  // 00311386 add esi, 0x0C
    c.edi = 0x4u;  // 00311389 mov edi, 0x04
    // 0031138E mov edi, edi (filler)
loc_00311390:
    c.ecx = R32(c.esi);  // 00311390 mov ecx, [esi]
    c.edx = R32(c.ecx);  // 00311392 mov edx, [ecx]
    CallAt(c, R32(c.edx + 0x44u), 0x00311397);  // 00311394 call [edx+0x44]
    c.esi = c.esi + 0x4u;  // 00311397 add esi, 0x04
    c.edi = c.edi - 1u;  // 0031139A dec edi
    if (c.edi != 0) goto loc_00311390;  // 0031139B jnz 0x00311390
    c.edi = Pop(c);  // 0031139D pop edi
loc_0031139E:
    c.esi = Pop(c);  // 0031139E pop esi
    return Ret(c);  // 0031139F ret
}

// HudCompTankShells_Draw (003113A0)
// the tank's shells: the loaded picture (+8) while +0x10 is set, else the empty one (+0xc); nothing without +8
void HudCompTankShells_Draw(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x4u)));  // 003113A0 mov al, byte ptr [ecx+0x04]
    if ((c.eax & 0xFF) == 0) goto loc_003113C5;  // 003113A5 jz 0x003113C5
    c.eax = R32(c.ecx + 0x8u);  // 003113A7 mov eax, [ecx+0x08]
    if (c.eax == 0) goto loc_003113C5;  // 003113AC jz 0x003113C5
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x10u)));  // 003113AE mov al, byte ptr [ecx+0x10]
    if ((c.eax & 0xFF) != 0) {  // 003113B3 jz 0x003113BD
        c.ecx = R32(c.ecx + 0x8u);  // 003113B5 mov ecx, [ecx+0x08]
        c.eax = R32(c.ecx);  // 003113B8 mov eax, [ecx]
        return Jump(c, R32(c.eax + 0x44u));  // 003113BA jmp [eax+0x44]
    }
    c.ecx = R32(c.ecx + 0xCu);  // 003113BD mov ecx, [ecx+0x0C]
    c.edx = R32(c.ecx);  // 003113C0 mov edx, [ecx]
    return Jump(c, R32(c.edx + 0x44u));  // 003113C2 jmp [edx+0x44]
loc_003113C5:
    return Ret(c);  // 003113C5 ret
}

// HudCompTankHealth_Draw (003113D0)
// the tank's health: the bar's back (+0xc), the bar (+8), the frame (+0x10); nothing without +0xc
void HudCompTankHealth_Draw(X86Context& c) {
    Push(c, c.esi);  // 003113D0 push esi
    c.esi = c.ecx;  // 003113D1 mov esi, ecx
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x4u)));  // 003113D3 mov al, byte ptr [esi+0x04]
    if ((c.eax & 0xFF) == 0) goto loc_003113F9;  // 003113D8 jz 0x003113F9
    c.eax = R32(c.esi + 0xCu);  // 003113DA mov eax, [esi+0x0C]
    if (c.eax == 0) goto loc_003113F9;  // 003113DF jz 0x003113F9
    c.ecx = c.eax;  // 003113E1 mov ecx, eax
    c.eax = R32(c.ecx);  // 003113E3 mov eax, [ecx]
    CallAt(c, R32(c.eax + 0x44u), 0x003113E8);  // 003113E5 call [eax+0x44]
    c.ecx = R32(c.esi + 0x8u);  // 003113E8 mov ecx, [esi+0x08]
    c.edx = R32(c.ecx);  // 003113EB mov edx, [ecx]
    CallAt(c, R32(c.edx + 0x44u), 0x003113F0);  // 003113ED call [edx+0x44]
    c.ecx = R32(c.esi + 0x10u);  // 003113F0 mov ecx, [esi+0x10]
    c.eax = R32(c.ecx);  // 003113F3 mov eax, [ecx]
    c.esi = Pop(c);  // 003113F5 pop esi
    return Jump(c, R32(c.eax + 0x44u));  // 003113F6 jmp [eax+0x44]
loc_003113F9:
    c.esi = Pop(c);  // 003113F9 pop esi
    return Ret(c);  // 003113FA ret
}

// HudCompWeaponName_Draw (00311400)
// the weapon's name (a text, +8) and its picture (+0xc) while shown and not hidden by +0x14
void HudCompWeaponName_Draw(X86Context& c) {
    Push(c, c.esi);  // 00311400 push esi
    c.esi = c.ecx;  // 00311401 mov esi, ecx
    c.eax = R32(c.esi);  // 00311403 mov eax, [esi]
    CallAt(c, R32(c.eax + 0x10u), 0x00311408);  // 00311405 call [eax+0x10]
    if ((c.eax & 0xFF) == 0) goto loc_00311424;  // 0031140A jz 0x00311424
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x14u)));  // 0031140C mov al, byte ptr [esi+0x14]
    if ((c.eax & 0xFF) != 0) goto loc_00311424;  // 00311411 jnz 0x00311424
    c.ecx = R32(c.esi + 0x8u);  // 00311413 mov ecx, [esi+0x08]
    c.edx = R32(c.ecx);  // 00311416 mov edx, [ecx]
    CallAt(c, R32(c.edx + 0x3Cu), 0x0031141B);  // 00311418 call [edx+0x3C]
    c.ecx = R32(c.esi + 0xCu);  // 0031141B mov ecx, [esi+0x0C]
    c.eax = R32(c.ecx);  // 0031141E mov eax, [ecx]
    c.esi = Pop(c);  // 00311420 pop esi
    return Jump(c, R32(c.eax + 0x44u));  // 00311421 jmp [eax+0x44]
loc_00311424:
    c.esi = Pop(c);  // 00311424 pop esi
    return Ret(c);  // 00311425 ret
}

// HudCompGrenadeCook_Draw (003115B0)
// the grenade cooking meter: six pictures (+8..+0x1c) and the grenade (+0x20), unless hidden by +0x2d
void HudCompGrenadeCook_Draw(X86Context& c) {
    Push(c, c.ebx);  // 003115B0 push ebx
    c.ebx = c.ecx;  // 003115B1 mov ebx, ecx
    SetLow8(c.eax, uint32_t(R8(c.ebx + 0x4u)));  // 003115B3 mov al, byte ptr [ebx+0x04]
    if ((c.eax & 0xFF) == 0) goto loc_003115E8;  // 003115B8 jz 0x003115E8
    SetLow8(c.eax, uint32_t(R8(c.ebx + 0x2Du)));  // 003115BA mov al, byte ptr [ebx+0x2D]
    if ((c.eax & 0xFF) != 0) goto loc_003115E8;  // 003115BF jnz 0x003115E8
    Push(c, c.esi);  // 003115C1 push esi
    Push(c, c.edi);  // 003115C2 push edi
    c.esi = c.ebx + 0x8u;  // 003115C3 lea esi, [ebx+0x08]
    c.edi = 0x6u;  // 003115C6 mov edi, 0x06
    goto loc_003115D0;  // 003115CB jmp 0x003115D0
loc_003115D0:
    c.ecx = R32(c.esi);  // 003115D0 mov ecx, [esi]
    c.eax = R32(c.ecx);  // 003115D2 mov eax, [ecx]
    CallAt(c, R32(c.eax + 0x44u), 0x003115D7);  // 003115D4 call [eax+0x44]
    c.esi = c.esi + 0x4u;  // 003115D7 add esi, 0x04
    c.edi = c.edi - 1u;  // 003115DA dec edi
    if (c.edi != 0) goto loc_003115D0;  // 003115DB jnz 0x003115D0
    c.ecx = R32(c.ebx + 0x20u);  // 003115DD mov ecx, [ebx+0x20]
    c.edx = R32(c.ecx);  // 003115E0 mov edx, [ecx]
    c.edi = Pop(c);  // 003115E2 pop edi
    c.esi = Pop(c);  // 003115E3 pop esi
    c.ebx = Pop(c);  // 003115E4 pop ebx
    return Jump(c, R32(c.edx + 0x44u));  // 003115E5 jmp [edx+0x44]
loc_003115E8:
    c.ebx = Pop(c);  // 003115E8 pop ebx
    return Ret(c);  // 003115E9 ret
}

// HudCompGrenades_Draw (00311610)
// the grenades: two pictures (+8, +0xc) and the count (a text, +0x10), unless hidden by +0x18
void HudCompGrenades_Draw(X86Context& c) {
    Push(c, c.esi);  // 00311610 push esi
    c.esi = c.ecx;  // 00311611 mov esi, ecx
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x4u)));  // 00311613 mov al, byte ptr [esi+0x04]
    if ((c.eax & 0xFF) == 0) goto loc_0031163A;  // 00311618 jz 0x0031163A
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x18u)));  // 0031161A mov al, byte ptr [esi+0x18]
    if ((c.eax & 0xFF) != 0) goto loc_0031163A;  // 0031161F jnz 0x0031163A
    c.ecx = R32(c.esi + 0x8u);  // 00311621 mov ecx, [esi+0x08]
    c.eax = R32(c.ecx);  // 00311624 mov eax, [ecx]
    CallAt(c, R32(c.eax + 0x44u), 0x00311629);  // 00311626 call [eax+0x44]
    c.ecx = R32(c.esi + 0xCu);  // 00311629 mov ecx, [esi+0x0C]
    c.edx = R32(c.ecx);  // 0031162C mov edx, [ecx]
    CallAt(c, R32(c.edx + 0x44u), 0x00311631);  // 0031162E call [edx+0x44]
    c.ecx = R32(c.esi + 0x10u);  // 00311631 mov ecx, [esi+0x10]
    c.eax = R32(c.ecx);  // 00311634 mov eax, [ecx]
    c.esi = Pop(c);  // 00311636 pop esi
    return Jump(c, R32(c.eax + 0x3Cu));  // 00311637 jmp [eax+0x3C]
loc_0031163A:
    c.esi = Pop(c);  // 0031163A pop esi
    return Ret(c);  // 0031163B ret
}

// HudCompAmmo_Draw (00311640)
// the ammo: its picture (+8) and the two counts (texts, +0xc and +0x10), unless hidden by +0x1c
void HudCompAmmo_Draw(X86Context& c) {
    Push(c, c.esi);  // 00311640 push esi
    c.esi = c.ecx;  // 00311641 mov esi, ecx
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x4u)));  // 00311643 mov al, byte ptr [esi+0x04]
    if ((c.eax & 0xFF) == 0) goto loc_0031166A;  // 00311648 jz 0x0031166A
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x1Cu)));  // 0031164A mov al, byte ptr [esi+0x1C]
    if ((c.eax & 0xFF) != 0) goto loc_0031166A;  // 0031164F jnz 0x0031166A
    c.ecx = R32(c.esi + 0x8u);  // 00311651 mov ecx, [esi+0x08]
    c.eax = R32(c.ecx);  // 00311654 mov eax, [ecx]
    CallAt(c, R32(c.eax + 0x44u), 0x00311659);  // 00311656 call [eax+0x44]
    c.ecx = R32(c.esi + 0xCu);  // 00311659 mov ecx, [esi+0x0C]
    c.edx = R32(c.ecx);  // 0031165C mov edx, [ecx]
    CallAt(c, R32(c.edx + 0x3Cu), 0x00311661);  // 0031165E call [edx+0x3C]
    c.ecx = R32(c.esi + 0x10u);  // 00311661 mov ecx, [esi+0x10]
    c.eax = R32(c.ecx);  // 00311664 mov eax, [ecx]
    c.esi = Pop(c);  // 00311666 pop esi
    return Jump(c, R32(c.eax + 0x3Cu));  // 00311667 jmp [eax+0x3C]
loc_0031166A:
    c.esi = Pop(c);  // 0031166A pop esi
    return Ret(c);  // 0031166B ret
}

// HudCompHealth_Draw (00311670)
// the health: the damage overlay (+8) while the damage (+0x18) is above 0 ([0x83eafc]), the two bar pictures (+0xc,
// +0x10), the flash (+0x14) while +0x20 is set
void HudCompHealth_Draw(X86Context& c) {
    Push(c, c.esi);  // 00311670 push esi
    c.esi = c.ecx;  // 00311671 mov esi, ecx
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x4u)));  // 00311673 mov al, byte ptr [esi+0x04]
    if ((c.eax & 0xFF) == 0) goto loc_003116B0;  // 00311678 jz 0x003116B0
    LoadSS(c, 0, R32(c.esi + 0x18u));  // 0031167A movss xmm0, dword ptr [esi+0x18]
    if (c.xmm[0].f[0] > F(0x83EAFCu)) {  // 00311686 jbe 0x00311690
        c.ecx = R32(c.esi + 0x8u);  // 00311688 mov ecx, [esi+0x08]
        c.eax = R32(c.ecx);  // 0031168B mov eax, [ecx]
        CallAt(c, R32(c.eax + 0x44u), 0x00311690);  // 0031168D call [eax+0x44]
    }
    c.ecx = R32(c.esi + 0xCu);  // 00311690 mov ecx, [esi+0x0C]
    c.edx = R32(c.ecx);  // 00311693 mov edx, [ecx]
    CallAt(c, R32(c.edx + 0x44u), 0x00311698);  // 00311695 call [edx+0x44]
    c.ecx = R32(c.esi + 0x10u);  // 00311698 mov ecx, [esi+0x10]
    c.eax = R32(c.ecx);  // 0031169B mov eax, [ecx]
    CallAt(c, R32(c.eax + 0x44u), 0x003116A0);  // 0031169D call [eax+0x44]
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x20u)));  // 003116A0 mov al, byte ptr [esi+0x20]
    if ((c.eax & 0xFF) == 0) goto loc_003116B0;  // 003116A5 jz 0x003116B0
    c.ecx = R32(c.esi + 0x14u);  // 003116A7 mov ecx, [esi+0x14]
    c.edx = R32(c.ecx);  // 003116AA mov edx, [ecx]
    c.esi = Pop(c);  // 003116AC pop esi
    return Jump(c, R32(c.edx + 0x44u));  // 003116AD jmp [edx+0x44]
loc_003116B0:
    c.esi = Pop(c);  // 003116B0 pop esi
    return Ret(c);  // 003116B1 ret
}

// HudCompStance_Draw (003116C0)
// the stance: the picture pair of the current stance (+0x24, 8 bytes a stance from +8), its second picture only
// while +0x30 is set
void HudCompStance_Draw(X86Context& c) {
    Push(c, c.esi);  // 003116C0 push esi
    c.esi = c.ecx;  // 003116C1 mov esi, ecx
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x4u)));  // 003116C3 mov al, byte ptr [esi+0x04]
    if ((c.eax & 0xFF) == 0) goto loc_003116EA;  // 003116C8 jz 0x003116EA
    c.eax = R32(c.esi + 0x24u);  // 003116CA mov eax, [esi+0x24]
    c.ecx = R32(c.esi + c.eax * 8 + 0x8u);  // 003116CD mov ecx, [esi+eax*8+0x08]
    c.edx = R32(c.ecx);  // 003116D1 mov edx, [ecx]
    CallAt(c, R32(c.edx + 0x44u), 0x003116D6);  // 003116D3 call [edx+0x44]
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x30u)));  // 003116D6 mov al, byte ptr [esi+0x30]
    if ((c.eax & 0xFF) == 0) goto loc_003116EA;  // 003116DB jz 0x003116EA
    c.eax = R32(c.esi + 0x24u);  // 003116DD mov eax, [esi+0x24]
    c.ecx = R32(c.esi + c.eax * 8 + 0xCu);  // 003116E0 mov ecx, [esi+eax*8+0x0C]
    c.edx = R32(c.ecx);  // 003116E4 mov edx, [ecx]
    c.esi = Pop(c);  // 003116E6 pop esi
    return Jump(c, R32(c.edx + 0x44u));  // 003116E7 jmp [edx+0x44]
loc_003116EA:
    c.esi = Pop(c);  // 003116EA pop esi
    return Ret(c);  // 003116EB ret
}

// HudCompStance_Update (003116F0)
// the stance icon (this: +0x04 shown, +0x0c its three pictures 8 bytes apart, +0x24 the stance, +0x28 the time it
// changed, +0x2c the last flags, +0x30 fading): the stance from the player's flags (0x0097257c & 0x10003: 1 prone 2,
// 2 crouched 1, else standing 0), the change time reset to cg.time (0x0097253c) when the flags change or it lies
// ahead; for a second after a change the stance's picture faded by its virtual +0x78 (the ms left times 0.001 and
// 0.8, 0x0083eb4c and 0x0083ebc0). eax, ecx and edx as the game's code leaves them where no call follows
void HudCompStance_Update(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 003116F0 push esi
    c.esi = c.ecx;  // 003116F1 mov esi, ecx
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x4u)));  // 003116F3 mov al, byte ptr [esi+0x04]
    c.ecx = 0u;  // 003116F6 xor ecx, ecx
    if ((c.eax & 0xFF) == (c.ecx & 0xFF)) goto loc_00311798;  // 003116FA jz 0x00311798
    c.eax = R32(0x97253Cu);  // 00311700 mov eax, [0x0097253C]
    ua = R32(c.esi + 0x28u); ub = c.eax;
    Push(c, c.edi);  // 00311708 push edi
    if (int32_t(ua) <= int32_t(ub)) {  // 00311709 jnle 0x0031171E
        c.edx = R32(0x97257Cu);  // 0031170B mov edx, [0x0097257C]
        c.edi = R32(c.esi + 0x2Cu);  // 00311711 mov edi, [esi+0x2C]
        c.edx = c.edx & 0x10003u;  // 00311714 and edx, 0x10003
        if (c.edi == c.edx) goto loc_00311721;  // 0031171C jz 0x00311721
    }
    W32(c.esi + 0x28u, c.eax);  // 0031171E mov [esi+0x28], eax
loc_00311721:
    c.eax = R32(0x97257Cu);  // 00311721 mov eax, [0x0097257C]
    c.eax = c.eax & 0x10003u;  // 00311726 and eax, 0x10003
    ua = (c.eax & 0xFF); ub = 0x1u;
    W32(c.esi + 0x2Cu, c.eax);  // 0031172D mov [esi+0x2C], eax
    if ((ua & ub) != 0) {  // 00311730 jz 0x0031173B
        W32(c.esi + 0x24u, 0x2u);  // 00311732 mov dword ptr [esi+0x24], 0x02
        goto loc_0031174B;  // 00311739 jmp 0x0031174B
    }
    if (((c.eax & 0xFF) & 0x2u) != 0) {  // 0031173D jz 0x00311748
        W32(c.esi + 0x24u, 0x1u);  // 0031173F mov dword ptr [esi+0x24], 0x01
        goto loc_0031174B;  // 00311746 jmp 0x0031174B
    }
    W32(c.esi + 0x24u, c.ecx);  // 00311748 mov [esi+0x24], ecx
loc_0031174B:
    c.eax = R32(c.esi + 0x28u);  // 0031174B mov eax, [esi+0x28]
    c.edx = R32(0x97253Cu);  // 0031174E mov edx, [0x0097253C]
    c.edi = c.eax + 0x3E8u;  // 00311754 lea edi, [eax+0x3E8]
    if (int32_t(c.edi) > int32_t(c.edx)) {  // 0031175C jle 0x00311794
        c.ecx = R32(c.esi + 0x24u);  // 0031175E mov ecx, [esi+0x24]
        c.ecx = R32(c.esi + c.ecx * 8 + 0xCu);  // 00311761 mov ecx, [esi+ecx*8+0x0C]
        c.edi = R32(c.ecx);  // 00311765 mov edi, [ecx]
        c.eax = c.eax - c.edx;  // 00311767 sub eax, edx
        c.eax = c.eax + 0x3E8u;  // 00311769 add eax, 0x3E8
        c.xmm[0].f[0] = float(int32_t(c.eax));  // 0031176E cvtsi2ss xmm0, eax
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EB4Cu));  // 00311772 mulss xmm0, [0x0083EB4C]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EBC0u));  // 0031177A mulss xmm0, [0x0083EBC0]
        Push(c, c.ecx);  // 00311782 push ecx
        W32(c.esp, c.xmm[0].u[0]);  // 00311783 movss [esp], xmm0
        CallAt(c, R32(c.edi + 0x78u), 0x0031178B);  // 00311788 call [edi+0x78]
        c.edi = Pop(c);  // 0031178B pop edi
        W8(c.esi + 0x30u, uint8_t(0x1u));  // 0031178C mov byte ptr [esi+0x30], 0x01
        c.esi = Pop(c);  // 00311790 pop esi
        return Ret(c, 0x4);  // 00311791 ret 0x04
    }
    W8(c.esi + 0x30u, uint8_t((c.ecx & 0xFF)));  // 00311794 mov byte ptr [esi+0x30], cl
    c.edi = Pop(c);  // 00311797 pop edi
loc_00311798:
    c.esi = Pop(c);  // 00311798 pop esi
    return Ret(c, 0x4);  // 00311799 ret 0x04
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(00310B80) { decomp::exact::HudCompIconCount_Draw(ctx); }
DECOMP_FUNC(00310D60) { decomp::exact::HudCompBomberMap_Draw(ctx); }
DECOMP_FUNC(00311090) { decomp::exact::HudCompMeter_SetCount(ctx); }
DECOMP_FUNC(003110E0) { decomp::exact::HudCompHint_Draw(ctx); }
DECOMP_FUNC(00311270) { decomp::exact::HudCompCompass_DrawMarkerList(ctx); }
DECOMP_FUNC(00311350) { decomp::exact::HudCompTankReticle_Draw(ctx); }
DECOMP_FUNC(003113A0) { decomp::exact::HudCompTankShells_Draw(ctx); }
DECOMP_FUNC(003113D0) { decomp::exact::HudCompTankHealth_Draw(ctx); }
DECOMP_FUNC(00311400) { decomp::exact::HudCompWeaponName_Draw(ctx); }
DECOMP_FUNC(003115B0) { decomp::exact::HudCompGrenadeCook_Draw(ctx); }
DECOMP_FUNC(00311610) { decomp::exact::HudCompGrenades_Draw(ctx); }
DECOMP_FUNC(00311640) { decomp::exact::HudCompAmmo_Draw(ctx); }
DECOMP_FUNC(00311670) { decomp::exact::HudCompHealth_Draw(ctx); }
DECOMP_FUNC(003116C0) { decomp::exact::HudCompStance_Draw(ctx); }
DECOMP_FUNC(003116F0) { decomp::exact::HudCompStance_Update(ctx); }
