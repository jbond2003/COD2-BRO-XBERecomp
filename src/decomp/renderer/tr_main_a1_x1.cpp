// renderer/tr_main: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// RE_ParseButtonToken (00296350)
// RE_ParseButtonToken: a "{name}" token in text: the name (out, ebx) looked up as a button (Key_TranslateButtonName
// 0x292ee0, its text written to the first argument's buffer) into *button, the text before the token copied to out
// and *next set past it; true when found. Otherwise out empty, *next the text and *button 0. The end of the token
// goes through the text argument's slot
void RE_ParseButtonToken(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebp);  // 00296350 push ebp
    c.ebp = R32(c.esp + 0xCu);  // 00296351 mov ebp, [esp+0x0C]
    ua = c.ebp;
    Push(c, c.esi);  // 00296357 push esi
    Push(c, c.edi);  // 00296358 push edi
    if (ua == 0) goto loc_002963D4;  // 00296359 jz 0x002963D4
    Push(c, 0x7Bu);  // 0029635B push 0x7B
    Push(c, c.ebp);  // 0029635D push ebp
    CallAt(c, 0x001EF5E0, 0x00296363);  // 0029635E call 0x001EF5E0
    c.esi = c.eax;  // 00296363 mov esi, eax
    c.esp = c.esp + 0x8u;  // 00296365 add esp, 0x08
    if (c.esi == 0) goto loc_002963D4;  // 0029636A jz 0x002963D4
    Push(c, 0x7Du);  // 0029636C push 0x7D
    Push(c, c.esi);  // 0029636E push esi
    CallAt(c, 0x001EF5E0, 0x00296374);  // 0029636F call 0x001EF5E0
    c.esp = c.esp + 0x8u;  // 00296374 add esp, 0x08
    ua = c.eax;
    W32(c.esp + 0x14u, c.eax);  // 00296379 mov [esp+0x14], eax
    if (ua == 0) goto loc_002963D4;  // 0029637D jz 0x002963D4
    c.edi = c.eax;  // 0029637F mov edi, eax
    c.edi = c.edi - c.esi;  // 00296381 sub edi, esi
    if (c.edi <= 0x1u) goto loc_002963D4;  // 00296386 jbe 0x002963D4
    c.edi = c.edi - 1u;  // 00296388 dec edi
    Push(c, c.edi);  // 00296389 push edi
    c.eax = c.esi + 0x1u;  // 0029638A lea eax, [esi+0x01]
    Push(c, c.eax);  // 0029638D push eax
    Push(c, c.ebx);  // 0029638E push ebx
    CallAt(c, 0x001EED80, 0x00296394);  // 0029638F call 0x001EED80
    c.ecx = R32(c.esp + 0x1Cu);  // 00296394 mov ecx, [esp+0x1C]
    c.esp = c.esp + 0xCu;  // 00296398 add esp, 0x0C
    c.eax = c.ebx;  // 0029639B mov eax, ebx
    W8(c.edi + c.ebx * 1, uint8_t(0x0u));  // 0029639D mov byte ptr [edi+ebx*1], 0x00
    CallAt(c, 0x00292EE0, 0x002963A6);  // 002963A1 call 0x00292EE0
    ua = c.eax;
    c.ecx = R32(c.esp + 0x1Cu);  // 002963A8 mov ecx, [esp+0x1C]
    W32(c.ecx, c.eax);  // 002963AC mov [ecx], eax
    if (ua == 0) goto loc_002963D4;  // 002963AE jz 0x002963D4
    c.esi = c.esi - c.ebp;  // 002963B0 sub esi, ebp
    Push(c, c.esi);  // 002963B2 push esi
    Push(c, c.ebp);  // 002963B3 push ebp
    Push(c, c.ebx);  // 002963B4 push ebx
    CallAt(c, 0x001EED80, 0x002963BA);  // 002963B5 call 0x001EED80
    c.edx = R32(c.esp + 0x20u);  // 002963BA mov edx, [esp+0x20]
    c.eax = R32(c.esp + 0x24u);  // 002963BE mov eax, [esp+0x24]
    c.esp = c.esp + 0xCu;  // 002963C2 add esp, 0x0C
    c.edi = Pop(c);  // 002963C5 pop edi
    W8(c.esi + c.ebx * 1, uint8_t(0x0u));  // 002963C6 mov byte ptr [esi+ebx*1], 0x00
    c.edx = c.edx + 1u;  // 002963CA inc edx
    c.esi = Pop(c);  // 002963CB pop esi
    W32(c.eax, c.edx);  // 002963CC mov [eax], edx
    SetLow8(c.eax, 0x1u);  // 002963CE mov al, 0x01
    c.ebp = Pop(c);  // 002963D0 pop ebp
    return Ret(c, 0x10);  // 002963D1 ret 0x10
loc_002963D4:
    c.ecx = R32(c.esp + 0x18u);  // 002963D4 mov ecx, [esp+0x18]
    c.edx = R32(c.esp + 0x1Cu);  // 002963D8 mov edx, [esp+0x1C]
    c.edi = Pop(c);  // 002963DC pop edi
    W8(c.ebx, uint8_t(0x0u));  // 002963DD mov byte ptr [ebx], 0x00
    W32(c.ecx, c.ebp);  // 002963E0 mov [ecx], ebp
    c.esi = Pop(c);  // 002963E2 pop esi
    W32(c.edx, 0x0u);  // 002963E3 mov dword ptr [edx], 0x00
    SetLow8(c.eax, 0u);  // 002963E9 xor al, al
    c.ebp = Pop(c);  // 002963EB pop ebp
    return Ret(c, 0x10);  // 002963EC ret 0x10
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(00296350) { decomp::exact::RE_ParseButtonToken(ctx); }
