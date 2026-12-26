// script/g_scr_runtime: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// G_SetSoundDoneNotify (002BE3E0)
// sends the entity's pending sound-done notify (+0x3c4, Scr_Notify) and makes notify the pending one (+0x3c8 cleared)
void G_SetSoundDoneNotify(X86Context& c) {
    Push(c, c.esi);  // 002BE3E0 push esi
    Push(c, c.edi);  // 002BE3E1 push edi
    c.esi = c.eax;  // 002BE3E2 mov esi, eax
    c.edi = 0u;  // 002BE3E4 xor edi, edi
    if (c.esi == c.edi) goto loc_002BE406;  // 002BE3E8 jz 0x002BE406
    c.eax = R32(c.esi + 0x3C4u);  // 002BE3EA mov eax, [esi+0x3C4]
    if (c.eax == c.edi) goto loc_002BE406;  // 002BE3F2 jz 0x002BE406
    Push(c, c.eax);  // 002BE3F4 push eax
    CallAt(c, 0x002B75C0, 0x002BE3FA);  // 002BE3F5 call 0x002B75C0
    W32(c.esi + 0x3C4u, c.edi);  // 002BE3FA mov [esi+0x3C4], edi
    W32(c.esi + 0x3C8u, c.edi);  // 002BE400 mov [esi+0x3C8], edi
loc_002BE406:
    W32(c.esi + 0x3C8u, c.edi);  // 002BE406 mov [esi+0x3C8], edi
    c.edi = Pop(c);  // 002BE40C pop edi
    W32(c.esi + 0x3C4u, c.ebx);  // 002BE40D mov [esi+0x3C4], ebx
    c.esi = Pop(c);  // 002BE413 pop esi
    return Ret(c);  // 002BE414 ret
}

// Scr_TeamFromString (002F5250)
// the team mask of a team name (the script strings at 0x00984cd0, 0x00984cd4, 0x00984cd8 -> 2, 4, 8); anything else
// goes to the game's break (0x00042460) and gives 0
void Scr_TeamFromString(X86Context& c) {
    Push(c, c.edi);  // 002F5250 push edi
    Push(c, 0x984CD0u);  // 002F5251 push 0x984CD0
    Push(c, c.esi);  // 002F5256 push esi
    c.edi = 0u;  // 002F5257 xor edi, edi
    CallAt(c, 0x0011D820, 0x002F525E);  // 002F5259 call 0x0011D820
    c.esp = c.esp + 0x8u;  // 002F525E add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 002F5263 jz 0x002F526C
        c.eax = 0x2u;  // 002F5265 mov eax, 0x02
        c.edi = Pop(c);  // 002F526A pop edi
        return Ret(c);  // 002F526B ret
    }
    Push(c, 0x984CD4u);  // 002F526C push 0x984CD4
    Push(c, c.esi);  // 002F5271 push esi
    CallAt(c, 0x0011D820, 0x002F5277);  // 002F5272 call 0x0011D820
    c.esp = c.esp + 0x8u;  // 002F5277 add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 002F527C jz 0x002F5285
        c.eax = 0x4u;  // 002F527E mov eax, 0x04
        c.edi = Pop(c);  // 002F5283 pop edi
        return Ret(c);  // 002F5284 ret
    }
    Push(c, 0x984CD8u);  // 002F5285 push 0x984CD8
    Push(c, c.esi);  // 002F528A push esi
    CallAt(c, 0x0011D820, 0x002F5290);  // 002F528B call 0x0011D820
    c.esp = c.esp + 0x8u;  // 002F5290 add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 002F5295 jz 0x002F529E
        c.eax = 0x8u;  // 002F5297 mov eax, 0x08
        c.edi = Pop(c);  // 002F529C pop edi
        return Ret(c);  // 002F529D ret
    }
    CallAt(c, 0x00042460, 0x002F52A3);  // 002F529E call 0x00042460
    c.eax = c.edi;  // 002F52A3 mov eax, edi
    c.edi = Pop(c);  // 002F52A5 pop edi
    return Ret(c);  // 002F52A6 ret
}

// Scr_Free (002F5E10)
// frees script memory to the heap that owns it (the small-block heap's Owns, 0x00044960)
void Scr_Free(X86Context& c) {
    uint32_t ua = 0;
    c.ecx = R32(0x95F4A4u);  // 002F5E10 mov ecx, [0x0095F4A4]
    Push(c, c.esi);  // 002F5E16 push esi
    c.esi = R32(c.esp + 0x8u);  // 002F5E17 mov esi, [esp+0x08]
    Push(c, c.esi);  // 002F5E1B push esi
    CallAt(c, 0x00044960, 0x002F5E21);  // 002F5E1C call 0x00044960
    ua = (c.eax & 0xFF);
    Push(c, c.esi);  // 002F5E23 push esi
    if (ua != 0) {  // 002F5E24 jz 0x002F5E33
        c.ecx = R32(0x95F4A4u);  // 002F5E26 mov ecx, [0x0095F4A4]
        CallAt(c, 0x00044910, 0x002F5E31);  // 002F5E2C call 0x00044910
        c.esi = Pop(c);  // 002F5E31 pop esi
        return Ret(c);  // 002F5E32 ret
    }
    c.ecx = R32(0x95F4A0u);  // 002F5E33 mov ecx, [0x0095F4A0]
    CallAt(c, 0x00042E30, 0x002F5E3E);  // 002F5E39 call 0x00042E30
    c.esi = Pop(c);  // 002F5E3E pop esi
    return Ret(c);  // 002F5E3F ret
}

// Scr_TerminateThread (002F6220)
// flags the live thread a handle names (+0x10) to end: 8, 0x40 and 4
void Scr_TerminateThread(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002F6220 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002F6224 mov eax, ecx
    c.eax = c.eax & 0xFFu;  // 002F6226 and eax, 0xFF
    if (int32_t(c.eax) >= int32_t(0x100u)) goto loc_002F6264;  // 002F6230 jnl 0x002F6264
    c.edx = R32(c.eax * 8 + 0x8DD22Cu);  // 002F6232 mov edx, [eax*8+0x8DD22C]
    c.ecx = c.ecx >> 8u;  // 002F6239 shr ecx, 0x08
    if (c.ecx != c.edx) goto loc_002F6264;  // 002F623E jnz 0x002F6264
    c.eax = R32(c.eax * 8 + 0x8DD228u);  // 002F6240 mov eax, [eax*8+0x8DD228]
    if (c.eax == 0) goto loc_002F6264;  // 002F6249 jz 0x002F6264
    c.ecx = R32(c.eax + 0x10u);  // 002F624B mov ecx, [eax+0x10]
    c.ecx = c.ecx | 0x8u;  // 002F624E or ecx, 0x08
    c.edx = c.ecx;  // 002F6251 mov edx, ecx
    W32(c.eax + 0x10u, c.ecx);  // 002F6253 mov [eax+0x10], ecx
    c.edx = c.edx | 0x40u;  // 002F6256 or edx, 0x40
    c.ecx = c.edx;  // 002F6259 mov ecx, edx
    c.ecx = c.ecx | 0x4u;  // 002F625B or ecx, 0x04
    W32(c.eax + 0x10u, c.edx);  // 002F625E mov [eax+0x10], edx
    W32(c.eax + 0x10u, c.ecx);  // 002F6261 mov [eax+0x10], ecx
loc_002F6264:
    return Ret(c);  // 002F6264 ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(002BE3E0) { decomp::exact::G_SetSoundDoneNotify(ctx); }
DECOMP_FUNC(002F5250) { decomp::exact::Scr_TeamFromString(ctx); }
DECOMP_FUNC(002F5E10) { decomp::exact::Scr_Free(ctx); }
DECOMP_FUNC(002F6220) { decomp::exact::Scr_TerminateThread(ctx); }
