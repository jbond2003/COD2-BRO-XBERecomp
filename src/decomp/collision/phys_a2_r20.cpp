// agent 2, round 20: physics island lists, drafted by tools/decomp/draft.py and reviewed against the game's listing,
// register for register (src/decomp/regs.h); checked with made-up cases (tools/decomp/tests/a2_r20.h) and
// autotest.py.
#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp {
namespace {

using namespace decomp::regs;

// PhysIslandLists_WalkA (000BC3B0): (lists): each of the eight lists (+0..+0x1c) walked to its end through +8 (a
// debug check with no effect)
void PhysIslandLists_WalkA(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 000BC3B0 mov ecx, [esp+0x04]
    c.eax = R32(c.ecx);  // 000BC3B4 mov eax, [ecx]
    if (c.eax == 0) goto loc_000BC3C7;  // 000BC3B8 jz 0x000BC3C7
    c.ebx = c.ebx;  // 000BC3BA lea ebx, [ebx]
loc_000BC3C0:
    c.eax = R32(c.eax + 0x8u);  // 000BC3C0 mov eax, [eax+0x08]
    if (c.eax != 0) goto loc_000BC3C0;  // 000BC3C5 jnz 0x000BC3C0
loc_000BC3C7:
    c.eax = R32(c.ecx + 0x4u);  // 000BC3C7 mov eax, [ecx+0x04]
    if (c.eax == 0) goto loc_000BC3D7;  // 000BC3CC jz 0x000BC3D7
    c.edi = c.edi;  // 000BC3CE mov edi, edi
loc_000BC3D0:
    c.eax = R32(c.eax + 0x8u);  // 000BC3D0 mov eax, [eax+0x08]
    if (c.eax != 0) goto loc_000BC3D0;  // 000BC3D5 jnz 0x000BC3D0
loc_000BC3D7:
    c.eax = R32(c.ecx + 0x8u);  // 000BC3D7 mov eax, [ecx+0x08]
    if (c.eax == 0) goto loc_000BC3E7;  // 000BC3DC jz 0x000BC3E7
    c.edi = c.edi;  // 000BC3DE mov edi, edi
loc_000BC3E0:
    c.eax = R32(c.eax + 0x8u);  // 000BC3E0 mov eax, [eax+0x08]
    if (c.eax != 0) goto loc_000BC3E0;  // 000BC3E5 jnz 0x000BC3E0
loc_000BC3E7:
    c.eax = R32(c.ecx + 0xCu);  // 000BC3E7 mov eax, [ecx+0x0C]
    if (c.eax == 0) goto loc_000BC3F7;  // 000BC3EC jz 0x000BC3F7
    c.edi = c.edi;  // 000BC3EE mov edi, edi
loc_000BC3F0:
    c.eax = R32(c.eax + 0x8u);  // 000BC3F0 mov eax, [eax+0x08]
    if (c.eax != 0) goto loc_000BC3F0;  // 000BC3F5 jnz 0x000BC3F0
loc_000BC3F7:
    c.eax = R32(c.ecx + 0x10u);  // 000BC3F7 mov eax, [ecx+0x10]
    if (c.eax == 0) goto loc_000BC407;  // 000BC3FC jz 0x000BC407
    c.edi = c.edi;  // 000BC3FE mov edi, edi
loc_000BC400:
    c.eax = R32(c.eax + 0x8u);  // 000BC400 mov eax, [eax+0x08]
    if (c.eax != 0) goto loc_000BC400;  // 000BC405 jnz 0x000BC400
loc_000BC407:
    c.eax = R32(c.ecx + 0x14u);  // 000BC407 mov eax, [ecx+0x14]
    if (c.eax == 0) goto loc_000BC417;  // 000BC40C jz 0x000BC417
    c.edi = c.edi;  // 000BC40E mov edi, edi
loc_000BC410:
    c.eax = R32(c.eax + 0x8u);  // 000BC410 mov eax, [eax+0x08]
    if (c.eax != 0) goto loc_000BC410;  // 000BC415 jnz 0x000BC410
loc_000BC417:
    c.eax = R32(c.ecx + 0x18u);  // 000BC417 mov eax, [ecx+0x18]
    if (c.eax == 0) goto loc_000BC427;  // 000BC41C jz 0x000BC427
    c.edi = c.edi;  // 000BC41E mov edi, edi
loc_000BC420:
    c.eax = R32(c.eax + 0x8u);  // 000BC420 mov eax, [eax+0x08]
    if (c.eax != 0) goto loc_000BC420;  // 000BC425 jnz 0x000BC420
loc_000BC427:
    c.eax = R32(c.ecx + 0x1Cu);  // 000BC427 mov eax, [ecx+0x1C]
    if (c.eax == 0) goto loc_000BC437;  // 000BC42C jz 0x000BC437
    c.edi = c.edi;  // 000BC42E mov edi, edi
loc_000BC430:
    c.eax = R32(c.eax + 0x8u);  // 000BC430 mov eax, [eax+0x08]
    if (c.eax != 0) goto loc_000BC430;  // 000BC435 jnz 0x000BC430
loc_000BC437:
    return Ret(c);  // 000BC437 ret
}

// PhysIslandLists_WalkB (000BC440): (lists): each of the eight lists (+0..+0x1c) walked to its end through +8 (a
// debug check with no effect)
void PhysIslandLists_WalkB(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 000BC440 mov ecx, [esp+0x04]
    c.eax = R32(c.ecx);  // 000BC444 mov eax, [ecx]
    if (c.eax == 0) goto loc_000BC457;  // 000BC448 jz 0x000BC457
    c.ebx = c.ebx;  // 000BC44A lea ebx, [ebx]
loc_000BC450:
    c.eax = R32(c.eax + 0x8u);  // 000BC450 mov eax, [eax+0x08]
    if (c.eax != 0) goto loc_000BC450;  // 000BC455 jnz 0x000BC450
loc_000BC457:
    c.eax = R32(c.ecx + 0x4u);  // 000BC457 mov eax, [ecx+0x04]
    if (c.eax == 0) goto loc_000BC467;  // 000BC45C jz 0x000BC467
    c.edi = c.edi;  // 000BC45E mov edi, edi
loc_000BC460:
    c.eax = R32(c.eax + 0x8u);  // 000BC460 mov eax, [eax+0x08]
    if (c.eax != 0) goto loc_000BC460;  // 000BC465 jnz 0x000BC460
loc_000BC467:
    c.eax = R32(c.ecx + 0x8u);  // 000BC467 mov eax, [ecx+0x08]
    if (c.eax == 0) goto loc_000BC477;  // 000BC46C jz 0x000BC477
    c.edi = c.edi;  // 000BC46E mov edi, edi
loc_000BC470:
    c.eax = R32(c.eax + 0x8u);  // 000BC470 mov eax, [eax+0x08]
    if (c.eax != 0) goto loc_000BC470;  // 000BC475 jnz 0x000BC470
loc_000BC477:
    c.eax = R32(c.ecx + 0xCu);  // 000BC477 mov eax, [ecx+0x0C]
    if (c.eax == 0) goto loc_000BC487;  // 000BC47C jz 0x000BC487
    c.edi = c.edi;  // 000BC47E mov edi, edi
loc_000BC480:
    c.eax = R32(c.eax + 0x8u);  // 000BC480 mov eax, [eax+0x08]
    if (c.eax != 0) goto loc_000BC480;  // 000BC485 jnz 0x000BC480
loc_000BC487:
    c.eax = R32(c.ecx + 0x10u);  // 000BC487 mov eax, [ecx+0x10]
    if (c.eax == 0) goto loc_000BC497;  // 000BC48C jz 0x000BC497
    c.edi = c.edi;  // 000BC48E mov edi, edi
loc_000BC490:
    c.eax = R32(c.eax + 0x8u);  // 000BC490 mov eax, [eax+0x08]
    if (c.eax != 0) goto loc_000BC490;  // 000BC495 jnz 0x000BC490
loc_000BC497:
    c.eax = R32(c.ecx + 0x14u);  // 000BC497 mov eax, [ecx+0x14]
    if (c.eax == 0) goto loc_000BC4A7;  // 000BC49C jz 0x000BC4A7
    c.edi = c.edi;  // 000BC49E mov edi, edi
loc_000BC4A0:
    c.eax = R32(c.eax + 0x8u);  // 000BC4A0 mov eax, [eax+0x08]
    if (c.eax != 0) goto loc_000BC4A0;  // 000BC4A5 jnz 0x000BC4A0
loc_000BC4A7:
    c.eax = R32(c.ecx + 0x18u);  // 000BC4A7 mov eax, [ecx+0x18]
    if (c.eax == 0) goto loc_000BC4B7;  // 000BC4AC jz 0x000BC4B7
    c.edi = c.edi;  // 000BC4AE mov edi, edi
loc_000BC4B0:
    c.eax = R32(c.eax + 0x8u);  // 000BC4B0 mov eax, [eax+0x08]
    if (c.eax != 0) goto loc_000BC4B0;  // 000BC4B5 jnz 0x000BC4B0
loc_000BC4B7:
    c.eax = R32(c.ecx + 0x1Cu);  // 000BC4B7 mov eax, [ecx+0x1C]
    if (c.eax == 0) goto loc_000BC4C7;  // 000BC4BC jz 0x000BC4C7
    c.edi = c.edi;  // 000BC4BE mov edi, edi
loc_000BC4C0:
    c.eax = R32(c.eax + 0x8u);  // 000BC4C0 mov eax, [eax+0x08]
    if (c.eax != 0) goto loc_000BC4C0;  // 000BC4C5 jnz 0x000BC4C0
loc_000BC4C7:
    return Ret(c);  // 000BC4C7 ret
}

// PhysIsland_Merge (000BC4D0): (a, b): b's chain (+0x24) appended after a's tail (+0x28), a's tail and count (+0x2c)
// taken over, each of b's bodies (+0x20) pointed at a (+0x154), b's tail and count cleared
void PhysIsland_Merge(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 000BC4D0 mov ecx, [esp+0x04]
    c.edx = R32(c.esp + 0x8u);  // 000BC4D4 mov edx, [esp+0x08]
    c.eax = R32(c.ecx + 0x28u);  // 000BC4D8 mov eax, [ecx+0x28]
    W32(c.eax + 0x24u, c.edx);  // 000BC4DB mov [eax+0x24], edx
    c.eax = R32(c.edx + 0x28u);  // 000BC4DE mov eax, [edx+0x28]
    Push(c, c.edi);  // 000BC4E1 push edi
    c.edi = R32(c.ecx + 0x2Cu);  // 000BC4E2 mov edi, [ecx+0x2C]
    W32(c.ecx + 0x28u, c.eax);  // 000BC4E5 mov [ecx+0x28], eax
    c.eax = R32(c.edx + 0x2Cu);  // 000BC4E8 mov eax, [edx+0x2C]
    c.edi = c.edi + c.eax;  // 000BC4EB add edi, eax
    W32(c.ecx + 0x2Cu, c.edi);  // 000BC4ED mov [ecx+0x2C], edi
    c.eax = c.edx;  // 000BC4F0 mov eax, edx
loc_000BC4F2:
    c.edi = R32(c.eax + 0x20u);  // 000BC4F2 mov edi, [eax+0x20]
    W32(c.edi + 0x154u, c.ecx);  // 000BC4F5 mov [edi+0x154], ecx
    c.eax = R32(c.eax + 0x24u);  // 000BC4FB mov eax, [eax+0x24]
    if (c.eax != 0) goto loc_000BC4F2;  // 000BC500 jnz 0x000BC4F2
    W32(c.edx + 0x28u, c.eax);  // 000BC502 mov [edx+0x28], eax
    W32(c.edx + 0x2Cu, c.eax);  // 000BC505 mov [edx+0x2C], eax
    c.edi = Pop(c);  // 000BC508 pop edi
    return Ret(c);  // 000BC509 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(000BC3B0) { decomp::PhysIslandLists_WalkA(ctx); }
DECOMP_FUNC(000BC440) { decomp::PhysIslandLists_WalkB(ctx); }
DECOMP_FUNC(000BC4D0) { decomp::PhysIsland_Merge(ctx); }
