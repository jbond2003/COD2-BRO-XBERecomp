// game/g_main: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// G_TempEntity (002DE2D0)
// G_TempEntity: an event entity (type 0x11 + event) at an origin from the default pool: the classname
// "tempEntity" (script string 0x00984c50 into +0x25c through 0x0011d600, its configstring index through
// 0x00292fe0 into +0x260), freed after the event (+0x1a4 1, +0x1a8 level.time), the trajectory base and current
// origin at the origin with no delta, then linked (0x002d7fe0, edi) and 0x002fb310. eax is the entity; xmm0-xmm2
// the origin, xmm3 0, as the game leaves them
void G_TempEntity(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(0x95F638u);  // 002DE2D0 mov eax, [0x0095F638]
    Push(c, c.ebx);  // 002DE2D5 push ebx
    SetLow8(c.ebx, uint32_t(R8(c.esp + 0xCu)));  // 002DE2D6 mov bl, byte ptr [esp+0x0C]
    Push(c, c.esi);  // 002DE2DA push esi
    c.esi = R32(c.eax + 0x34u);  // 002DE2DB mov esi, [eax+0x34]
    ua = c.esi; ub = 0xFFFFFFFFu;
    Push(c, c.edi);  // 002DE2E1 push edi
    if (ua == ub) goto loc_002DE305;  // 002DE2E2 jz 0x002DE305
    if (int32_t(c.esi) < 0) goto loc_002DE2F3;  // 002DE2E6 jl 0x002DE2F3
    if (int32_t(c.esi) >= int32_t(0x63u)) goto loc_002DE2F3;  // 002DE2EB jnl 0x002DE2F3
    c.ecx = R32(c.eax + c.esi * 4 + 0x38u);  // 002DE2ED mov ecx, [eax+esi*4+0x38]
    goto loc_002DE2F5;  // 002DE2F1 jmp 0x002DE2F5
loc_002DE2F3:
    c.ecx = 0u;  // 002DE2F3 xor ecx, ecx
loc_002DE2F5:
    Push(c, 0x460u);  // 002DE2F5 push 0x460
    Push(c, 0x10u);  // 002DE2FA push 0x10
    CallAt(c, 0x0028C0F0, 0x002DE301);  // 002DE2FC call 0x0028C0F0
    if (c.eax != 0) goto loc_002DE318;  // 002DE303 jnz 0x002DE318
loc_002DE305:
    Push(c, 0x460u);  // 002DE305 push 0x460
    Push(c, 0x10u);  // 002DE30A push 0x10
    CallAt(c, 0x00042C50, 0x002DE311);  // 002DE30C call 0x00042C50
    c.esp = c.esp + 0x8u;  // 002DE311 add esp, 0x08
    if (c.eax == 0) goto loc_002DE322;  // 002DE316 jz 0x002DE322
loc_002DE318:
    Push(c, c.esi);  // 002DE318 push esi
    CallAt(c, 0x002D6BA0, 0x002DE31E);  // 002DE319 call 0x002D6BA0
    c.esi = c.eax;  // 002DE31E mov esi, eax
    goto loc_002DE324;  // 002DE320 jmp 0x002DE324
loc_002DE322:
    c.esi = 0u;  // 002DE322 xor esi, esi
loc_002DE324:
    W32(0x985374u, R32(0x985374u) + 1u);  // 002DE324 inc [0x00985374]
    c.edi = c.esi + 0x25Cu;  // 002DE32A lea edi, [esi+0x25C]
    SetLow8(c.ebx, (c.ebx & 0xFF) + 0x11u);  // 002DE330 add bl, 0x11
    Push(c, 0x984C50u);  // 002DE333 push 0x984C50
    c.ecx = c.edi;  // 002DE338 mov ecx, edi
    W8(c.esi, uint8_t((c.ebx & 0xFF)));  // 002DE33A mov byte ptr [esi], bl
    CallAt(c, 0x0011D600, 0x002DE341);  // 002DE33C call 0x0011D600
    c.edi = R32(c.edi);  // 002DE341 mov edi, [edi]
    if (c.edi != 0) {  // 002DE345 jz 0x002DE34C
        c.edx = c.edi + 0x6u;  // 002DE347 lea edx, [edi+0x06]
        goto loc_002DE34E;  // 002DE34A jmp 0x002DE34E
    }
    c.edx = 0u;  // 002DE34C xor edx, edx
loc_002DE34E:
    CallAt(c, 0x00292FE0, 0x002DE353);  // 002DE34E call 0x00292FE0
    c.xmm[3] = X86Xmm{};  // 002DE353 xorps xmm3, xmm3
    W32(c.esi + 0x260u, c.eax);  // 002DE356 mov [esi+0x260], eax
    W32(c.esi + 0x1A4u, 0x1u);  // 002DE35C mov dword ptr [esi+0x1A4], 0x01
    c.eax = R32(0x98540Cu);  // 002DE366 mov eax, [0x0098540C]
    W32(c.esi + 0x1A8u, c.eax);  // 002DE36B mov [esi+0x1A8], eax
    c.eax = R32(c.esp + 0x10u);  // 002DE371 mov eax, [esp+0x10]
    LoadSS(c, 0, R32(c.eax));  // 002DE375 movss xmm0, dword ptr [eax]
    LoadSS(c, 1, R32(c.eax + 0x4u));  // 002DE379 movss xmm1, dword ptr [eax+0x04]
    LoadSS(c, 2, R32(c.eax + 0x8u));  // 002DE37E movss xmm2, dword ptr [eax+0x08]
    W32(c.esi + 0x20u, c.xmm[0].u[0]);  // 002DE383 movss [esi+0x20], xmm0
    W32(c.esi + 0x24u, c.xmm[1].u[0]);  // 002DE388 movss [esi+0x24], xmm1
    W32(c.esi + 0x28u, c.xmm[2].u[0]);  // 002DE38D movss [esi+0x28], xmm2
    W32(c.esi + 0x14u, 0x0u);  // 002DE392 mov dword ptr [esi+0x14], 0x00
    W32(c.esi + 0x18u, 0x0u);  // 002DE399 mov dword ptr [esi+0x18], 0x00
    W32(c.esi + 0x1Cu, 0x0u);  // 002DE3A0 mov dword ptr [esi+0x1C], 0x00
    W32(c.esi + 0x34u, c.xmm[3].u[0]);  // 002DE3A7 movss [esi+0x34], xmm3
    W32(c.esi + 0x30u, c.xmm[3].u[0]);  // 002DE3AC movss [esi+0x30], xmm3
    W32(c.esi + 0x2Cu, c.xmm[3].u[0]);  // 002DE3B1 movss [esi+0x2C], xmm3
    W32(c.esi + 0x140u, c.xmm[0].u[0]);  // 002DE3B6 movss [esi+0x140], xmm0
    W32(c.esi + 0x144u, c.xmm[1].u[0]);  // 002DE3BE movss [esi+0x144], xmm1
    c.edi = c.esi;  // 002DE3C6 mov edi, esi
    W32(c.esi + 0x148u, c.xmm[2].u[0]);  // 002DE3C8 movss [esi+0x148], xmm2
    CallAt(c, 0x002D7FE0, 0x002DE3D5);  // 002DE3D0 call 0x002D7FE0
    CallAt(c, 0x002FB310, 0x002DE3DA);  // 002DE3D5 call 0x002FB310
    c.edi = Pop(c);  // 002DE3DA pop edi
    c.eax = c.esi;  // 002DE3DB mov eax, esi
    c.esi = Pop(c);  // 002DE3DD pop esi
    c.ebx = Pop(c);  // 002DE3DE pop ebx
    return Ret(c);  // 002DE3DF ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(002DE2D0) { decomp::exact::G_TempEntity(ctx); }
