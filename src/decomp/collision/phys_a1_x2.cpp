// collision/phys: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// PhysBody_Clear (002492F0): the physics body's script strings cleared and its fields reset (in: EDI)
void PhysBody_Clear(X86Context& c) {
    c.xmm[0] = X86Xmm{};  // 002492F0 xorps xmm0, xmm0
    Push(c, c.esi);  // 002492F3 push esi
    c.esi = c.edi + 0x38u;  // 002492F4 lea esi, [edi+0x38]
    c.ecx = c.esi;  // 002492F7 mov ecx, esi
    W16(c.edi, uint16_t(0xFFFFu));  // 002492F9 mov word ptr [edi], 0xFFFF
    W16(c.edi + 0x2u, uint16_t(0x0u));  // 002492FE mov word ptr [edi+0x02], 0x00
    W32(c.edi + 0x4u, c.xmm[0].u[0]);  // 00249304 movss [edi+0x04], xmm0
    W32(c.edi + 0x8u, c.xmm[0].u[0]);  // 00249309 movss [edi+0x08], xmm0
    W32(c.edi + 0xCu, c.xmm[0].u[0]);  // 0024930E movss [edi+0x0C], xmm0
    W32(c.edi + 0x10u, c.xmm[0].u[0]);  // 00249313 movss [edi+0x10], xmm0
    W32(c.edi + 0x1Cu, c.xmm[0].u[0]);  // 00249318 movss [edi+0x1C], xmm0
    W32(c.edi + 0x18u, c.xmm[0].u[0]);  // 0024931D movss [edi+0x18], xmm0
    W32(c.edi + 0x14u, c.xmm[0].u[0]);  // 00249322 movss [edi+0x14], xmm0
    W32(c.edi + 0x28u, c.xmm[0].u[0]);  // 00249327 movss [edi+0x28], xmm0
    W32(c.edi + 0x24u, c.xmm[0].u[0]);  // 0024932C movss [edi+0x24], xmm0
    W32(c.edi + 0x20u, c.xmm[0].u[0]);  // 00249331 movss [edi+0x20], xmm0
    W32(c.edi + 0x34u, c.xmm[0].u[0]);  // 00249336 movss [edi+0x34], xmm0
    W32(c.edi + 0x30u, c.xmm[0].u[0]);  // 0024933B movss [edi+0x30], xmm0
    W32(c.edi + 0x2Cu, c.xmm[0].u[0]);  // 00249340 movss [edi+0x2C], xmm0
    CallAt(c, 0x0011D660, 0x0024934A);  // 00249345 call 0x0011D660
    c.ecx = c.esi + 0x4u;  // 0024934A lea ecx, [esi+0x04]
    CallAt(c, 0x0011D660, 0x00249352);  // 0024934D call 0x0011D660
    c.edx = R32(c.esi + 0x3Cu);  // 00249352 mov edx, [esi+0x3C]
    LoadSS(c, 0, R32(0x83EB34u));  // 00249355 movss xmm0, dword ptr [0x0083EB34]
    W32(c.esi + 0x8u, c.xmm[0].u[0]);  // 0024935D movss [esi+0x08], xmm0
    W32(c.esi + 0xCu, c.xmm[0].u[0]);  // 00249362 movss [esi+0x0C], xmm0
    c.xmm[0] = X86Xmm{};  // 00249367 xorps xmm0, xmm0
    c.edx = c.edx & 0xCFFFFFFFu;  // 0024936A and edx, 0xCFFFFFFF
    W32(c.esi + 0x3Cu, c.edx);  // 00249370 mov [esi+0x3C], edx
    W32(c.esi + 0x1Cu, c.xmm[0].u[0]);  // 00249373 movss [esi+0x1C], xmm0
    W32(c.esi + 0x18u, c.xmm[0].u[0]);  // 00249378 movss [esi+0x18], xmm0
    W32(c.esi + 0x14u, c.xmm[0].u[0]);  // 0024937D movss [esi+0x14], xmm0
    W32(c.esi + 0x28u, c.xmm[0].u[0]);  // 00249382 movss [esi+0x28], xmm0
    W32(c.esi + 0x24u, c.xmm[0].u[0]);  // 00249387 movss [esi+0x24], xmm0
    W32(c.esi + 0x20u, c.xmm[0].u[0]);  // 0024938C movss [esi+0x20], xmm0
    LoadSS(c, 1, R32(0x8DB094u));  // 00249391 movss xmm1, dword ptr [0x008DB094]
    W32(c.esi + 0x2Cu, c.xmm[1].u[0]);  // 00249399 movss [esi+0x2C], xmm1
    LoadSS(c, 1, R32(0x8DB098u));  // 0024939E movss xmm1, dword ptr [0x008DB098]
    c.eax = c.edx;  // 002493A6 mov eax, edx
    W32(c.esi + 0x30u, c.xmm[1].u[0]);  // 002493A8 movss [esi+0x30], xmm1
    LoadSS(c, 1, R32(0x8DB09Cu));  // 002493AD movss xmm1, dword ptr [0x008DB09C]
    c.eax = c.eax | 0xFFFFFFFu;  // 002493B5 or eax, 0xFFFFFFF
    W32(c.esi + 0x34u, c.xmm[1].u[0]);  // 002493BA movss [esi+0x34], xmm1
    W32(c.esi + 0x38u, c.xmm[0].u[0]);  // 002493BF movss [esi+0x38], xmm0
    W32(c.esi + 0x3Cu, c.eax);  // 002493C4 mov [esi+0x3C], eax
    c.esi = c.edi + 0x78u;  // 002493C7 lea esi, [edi+0x78]
    c.ecx = c.esi;  // 002493CA mov ecx, esi
    CallAt(c, 0x0011D660, 0x002493D1);  // 002493CC call 0x0011D660
    c.ecx = c.esi + 0x4u;  // 002493D1 lea ecx, [esi+0x04]
    CallAt(c, 0x0011D660, 0x002493D9);  // 002493D4 call 0x0011D660
    c.edx = R32(c.esi + 0x3Cu);  // 002493D9 mov edx, [esi+0x3C]
    LoadSS(c, 0, R32(0x83EB34u));  // 002493DC movss xmm0, dword ptr [0x0083EB34]
    W32(c.esi + 0x8u, c.xmm[0].u[0]);  // 002493E4 movss [esi+0x08], xmm0
    W32(c.esi + 0xCu, c.xmm[0].u[0]);  // 002493E9 movss [esi+0x0C], xmm0
    c.xmm[0] = X86Xmm{};  // 002493EE xorps xmm0, xmm0
    c.edx = c.edx & 0xCFFFFFFFu;  // 002493F1 and edx, 0xCFFFFFFF
    W32(c.esi + 0x3Cu, c.edx);  // 002493F7 mov [esi+0x3C], edx
    W32(c.esi + 0x1Cu, c.xmm[0].u[0]);  // 002493FA movss [esi+0x1C], xmm0
    W32(c.esi + 0x18u, c.xmm[0].u[0]);  // 002493FF movss [esi+0x18], xmm0
    W32(c.esi + 0x14u, c.xmm[0].u[0]);  // 00249404 movss [esi+0x14], xmm0
    W32(c.esi + 0x28u, c.xmm[0].u[0]);  // 00249409 movss [esi+0x28], xmm0
    W32(c.esi + 0x24u, c.xmm[0].u[0]);  // 0024940E movss [esi+0x24], xmm0
    W32(c.esi + 0x20u, c.xmm[0].u[0]);  // 00249413 movss [esi+0x20], xmm0
    LoadSS(c, 1, R32(0x8DB094u));  // 00249418 movss xmm1, dword ptr [0x008DB094]
    W32(c.esi + 0x2Cu, c.xmm[1].u[0]);  // 00249420 movss [esi+0x2C], xmm1
    LoadSS(c, 1, R32(0x8DB098u));  // 00249425 movss xmm1, dword ptr [0x008DB098]
    c.eax = c.edx;  // 0024942D mov eax, edx
    W32(c.esi + 0x30u, c.xmm[1].u[0]);  // 0024942F movss [esi+0x30], xmm1
    LoadSS(c, 1, R32(0x8DB09Cu));  // 00249434 movss xmm1, dword ptr [0x008DB09C]
    c.eax = c.eax | 0xFFFFFFFu;  // 0024943C or eax, 0xFFFFFFF
    W32(c.esi + 0x34u, c.xmm[1].u[0]);  // 00249441 movss [esi+0x34], xmm1
    W32(c.esi + 0x38u, c.xmm[0].u[0]);  // 00249446 movss [esi+0x38], xmm0
    W32(c.esi + 0x3Cu, c.eax);  // 0024944B mov [esi+0x3C], eax
    c.esi = Pop(c);  // 0024944E pop esi
    return Ret(c);  // 0024944F ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(002492F0) { decomp::exact::PhysBody_Clear(ctx); }
