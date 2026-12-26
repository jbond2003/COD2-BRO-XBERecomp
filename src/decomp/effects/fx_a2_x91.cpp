// effects/fx: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// SetRenderState_0009D330 (0009D330): (eax the state, edx its value) one of the copies of D3DDevice_SetRenderState (00047F30) in the shader code
void SetRenderState_0009D330(X86Context& c) {
    if (int32_t(c.eax) < int32_t(0x5Cu)) {  // 0009D333 jnl 0x0009D341
        c.ecx = R32(c.eax * 4 + 0x831610u);  // 0009D335 mov ecx, [eax*4+0x831610]
        return Jump(c, 0x003E89F0);  // 0009D33C jmp 0x003E89F0
    }
    if (int32_t(c.eax) < int32_t(0x88u)) {  // 0009D346 jnl 0x0009D35D
        c.ecx = R32(c.eax * 4 + 0x8313E0u);  // 0009D348 mov ecx, [eax*4+0x8313E0]
        W32(0x3F8320u, R32(0x3F8320u) | c.ecx);  // 0009D34F or [0x003F8320], ecx
        W32(c.eax * 4 + 0x3F8328u, c.edx);  // 0009D355 mov [eax*4+0x3F8328], edx
        return Ret(c);  // 0009D35C ret
    }
    if (c.eax != 0x88u) goto loc_0009D366;  // jnz 0x0009D366
    Push(c, c.edx);  // 0009D35F push edx
    CallAt(c, 0x003E89C0, 0x0009D365);  // 0009D360 call 0x003E89C0
    return Ret(c);  // 0009D365 ret
loc_0009D366:
    if (c.eax == 0x89u) {  // 0009D36B jnz 0x0009D374
        Push(c, c.edx);  // 0009D36D push edx
        CallAt(c, 0x003E8970, 0x0009D373);  // 0009D36E call 0x003E8970
        return Ret(c);  // 0009D373 ret
    }
    if (c.eax == 0x8Au) {  // 0009D379 jnz 0x0009D382
        Push(c, c.edx);  // 0009D37B push edx
        CallAt(c, 0x003E8090, 0x0009D381);  // 0009D37C call 0x003E8090
        return Ret(c);  // 0009D381 ret
    }
    if (c.eax == 0x8Bu) {  // 0009D387 jnz 0x0009D390
        Push(c, c.edx);  // 0009D389 push edx
        CallAt(c, 0x003E88A0, 0x0009D38F);  // 0009D38A call 0x003E88A0
        return Ret(c);  // 0009D38F ret
    }
    if (c.eax == 0x8Cu) {  // 0009D395 jnz 0x0009D39E
        Push(c, c.edx);  // 0009D397 push edx
        CallAt(c, 0x003E88F0, 0x0009D39D);  // 0009D398 call 0x003E88F0
        return Ret(c);  // 0009D39D ret
    }
    if (c.eax == 0x8Du) {  // 0009D3A3 jnz 0x0009D3AC
        Push(c, c.edx);  // 0009D3A5 push edx
        CallAt(c, 0x003E8910, 0x0009D3AB);  // 0009D3A6 call 0x003E8910
        return Ret(c);  // 0009D3AB ret
    }
    if (c.eax == 0x8Eu) {  // 0009D3B1 jnz 0x0009D3BA
        Push(c, c.edx);  // 0009D3B3 push edx
        CallAt(c, 0x003E81C0, 0x0009D3B9);  // 0009D3B4 call 0x003E81C0
        return Ret(c);  // 0009D3B9 ret
    }
    if (c.eax == 0x8Fu) {  // 0009D3BF jnz 0x0009D3C8
        Push(c, c.edx);  // 0009D3C1 push edx
        CallAt(c, 0x003E8210, 0x0009D3C7);  // 0009D3C2 call 0x003E8210
        return Ret(c);  // 0009D3C7 ret
    }
    if (c.eax == 0x90u) {  // 0009D3CD jnz 0x0009D3D6
        Push(c, c.edx);  // 0009D3CF push edx
        CallAt(c, 0x003E82B0, 0x0009D3D5);  // 0009D3D0 call 0x003E82B0
        return Ret(c);  // 0009D3D5 ret
    }
    if (c.eax == 0x91u) {  // 0009D3DB jnz 0x0009D3E4
        Push(c, c.edx);  // 0009D3DD push edx
        CallAt(c, 0x003E8360, 0x0009D3E3);  // 0009D3DE call 0x003E8360
        return Ret(c);  // 0009D3E3 ret
    }
    if (c.eax == 0x93u) {  // 0009D3E9 jnz 0x0009D3F2
        Push(c, c.edx);  // 0009D3EB push edx
        CallAt(c, 0x003E80F0, 0x0009D3F1);  // 0009D3EC call 0x003E80F0
        return Ret(c);  // 0009D3F1 ret
    }
    if (c.eax == 0x92u) {  // 0009D3F7 jnz 0x0009D400
        Push(c, c.edx);  // 0009D3F9 push edx
        CallAt(c, 0x003E8170, 0x0009D3FF);  // 0009D3FA call 0x003E8170
        return Ret(c);  // 0009D3FF ret
    }
    if (c.eax == 0x94u) {  // 0009D405 jnz 0x0009D40E
        Push(c, c.edx);  // 0009D407 push edx
        CallAt(c, 0x003E83E0, 0x0009D40D);  // 0009D408 call 0x003E83E0
        return Ret(c);  // 0009D40D ret
    }
    if (c.eax == 0x95u) {  // 0009D413 jnz 0x0009D41C
        Push(c, c.edx);  // 0009D415 push edx
        CallAt(c, 0x003E86B0, 0x0009D41B);  // 0009D416 call 0x003E86B0
        return Ret(c);  // 0009D41B ret
    }
    if (c.eax == 0x96u) {  // 0009D421 jnz 0x0009D42A
        Push(c, c.edx);  // 0009D423 push edx
        CallAt(c, 0x003E8840, 0x0009D429);  // 0009D424 call 0x003E8840
        return Ret(c);  // 0009D429 ret
    }
    if (c.eax == 0x97u) {  // 0009D42F jnz 0x0009D438
        Push(c, c.edx);  // 0009D431 push edx
        CallAt(c, 0x003E8010, 0x0009D437);  // 0009D432 call 0x003E8010
        return Ret(c);  // 0009D437 ret
    }
    if (c.eax == 0x98u) {  // 0009D43D jnz 0x0009D446
        Push(c, c.edx);  // 0009D43F push edx
        CallAt(c, 0x003E87C0, 0x0009D445);  // 0009D440 call 0x003E87C0
        return Ret(c);  // 0009D445 ret
    }
    if (c.eax == 0x99u) {  // 0009D44B jnz 0x0009D454
        Push(c, c.edx);  // 0009D44D push edx
        CallAt(c, 0x003E8800, 0x0009D453);  // 0009D44E call 0x003E8800
        return Ret(c);  // 0009D453 ret
    }
    if (c.eax == 0x9Au) {  // 0009D459 jnz 0x0009D462
        Push(c, c.edx);  // 0009D45B push edx
        CallAt(c, 0x003E8760, 0x0009D461);  // 0009D45C call 0x003E8760
        return Ret(c);  // 0009D461 ret
    }
    if (c.eax == 0x9Bu) {  // 0009D467 jnz 0x0009D470
        Push(c, c.edx);  // 0009D469 push edx
        CallAt(c, 0x003E8790, 0x0009D46F);  // 0009D46A call 0x003E8790
        return Ret(c);  // 0009D46F ret
    }
    if (c.eax == 0x9Cu) {  // 0009D475 jnz 0x0009D47E
        Push(c, c.edx);  // 0009D477 push edx
        CallAt(c, 0x003E8050, 0x0009D47D);  // 0009D478 call 0x003E8050
        return Ret(c);  // 0009D47D ret
    }
    if (c.eax == 0x9Du) {  // 0009D483 jnz 0x0009D48C
        Push(c, c.edx);  // 0009D485 push edx
        CallAt(c, 0x003E8440, 0x0009D48B);  // 0009D486 call 0x003E8440
        return Ret(c);  // 0009D48B ret
    }
    if (c.eax == 0x9Eu) {  // 0009D491 jnz 0x0009D49A
        Push(c, c.edx);  // 0009D493 push edx
        CallAt(c, 0x003E8820, 0x0009D499);  // 0009D494 call 0x003E8820
        return Ret(c);  // 0009D499 ret
    }
    if (c.eax == 0x9Fu) {  // 0009D49F jnz 0x0009D4A8
        Push(c, c.edx);  // 0009D4A1 push edx
        CallAt(c, 0x003E84B0, 0x0009D4A7);  // 0009D4A2 call 0x003E84B0
        return Ret(c);  // 0009D4A7 ret
    }
    if (c.eax == 0xA0u) {  // 0009D4AD jnz 0x0009D4B6
        Push(c, c.edx);  // 0009D4AF push edx
        CallAt(c, 0x003E8530, 0x0009D4B5);  // 0009D4B0 call 0x003E8530
        return Ret(c);  // 0009D4B5 ret
    }
    if (c.eax == 0xA1u) {  // 0009D4BB jnz 0x0009D4C4
        Push(c, c.edx);  // 0009D4BD push edx
        CallAt(c, 0x003E8570, 0x0009D4C3);  // 0009D4BE call 0x003E8570
        return Ret(c);  // 0009D4C3 ret
    }
    if (c.eax == 0xA2u) {  // 0009D4C9 jnz 0x0009D4D2
        Push(c, c.edx);  // 0009D4CB push edx
        CallAt(c, 0x003E85E0, 0x0009D4D1);  // 0009D4CC call 0x003E85E0
        return Ret(c);  // 0009D4D1 ret
    }
    if (c.eax == 0xA3u) {  // 0009D4D7 jnz 0x0009D4E0
        Push(c, c.edx);  // 0009D4D9 push edx
        CallAt(c, 0x003E8650, 0x0009D4DF);  // 0009D4DA call 0x003E8650
        return Ret(c);  // 0009D4DF ret
    }
    if (c.eax == 0xA4u) {  // 0009D4E5 jnz 0x0009D4EE
        Push(c, c.edx);  // 0009D4E7 push edx
        CallAt(c, 0x003E8670, 0x0009D4ED);  // 0009D4E8 call 0x003E8670
        return Ret(c);  // 0009D4ED ret
    }
    if (c.eax == 0xA5u) {  // 0009D4F3 jnz 0x0009D4FB
        Push(c, c.edx);  // 0009D4F5 push edx
        CallAt(c, 0x003E8690, 0x0009D4FB);  // 0009D4F6 call 0x003E8690
    }
    return Ret(c);  // 0009D4FB ret
}

// SetRenderState_000A6440 (000A6440): (eax the state, edx its value) one of the copies of D3DDevice_SetRenderState (00047F30) in the shader code
void SetRenderState_000A6440(X86Context& c) {
    if (int32_t(c.eax) < int32_t(0x5Cu)) {  // 000A6443 jnl 0x000A6451
        c.ecx = R32(c.eax * 4 + 0x831610u);  // 000A6445 mov ecx, [eax*4+0x831610]
        return Jump(c, 0x003E89F0);  // 000A644C jmp 0x003E89F0
    }
    if (int32_t(c.eax) < int32_t(0x88u)) {  // 000A6456 jnl 0x000A646D
        c.ecx = R32(c.eax * 4 + 0x8313E0u);  // 000A6458 mov ecx, [eax*4+0x8313E0]
        W32(0x3F8320u, R32(0x3F8320u) | c.ecx);  // 000A645F or [0x003F8320], ecx
        W32(c.eax * 4 + 0x3F8328u, c.edx);  // 000A6465 mov [eax*4+0x3F8328], edx
        return Ret(c);  // 000A646C ret
    }
    if (c.eax != 0x88u) goto loc_000A6476;  // jnz 0x000A6476
    Push(c, c.edx);  // 000A646F push edx
    CallAt(c, 0x003E89C0, 0x000A6475);  // 000A6470 call 0x003E89C0
    return Ret(c);  // 000A6475 ret
loc_000A6476:
    if (c.eax == 0x89u) {  // 000A647B jnz 0x000A6484
        Push(c, c.edx);  // 000A647D push edx
        CallAt(c, 0x003E8970, 0x000A6483);  // 000A647E call 0x003E8970
        return Ret(c);  // 000A6483 ret
    }
    if (c.eax == 0x8Au) {  // 000A6489 jnz 0x000A6492
        Push(c, c.edx);  // 000A648B push edx
        CallAt(c, 0x003E8090, 0x000A6491);  // 000A648C call 0x003E8090
        return Ret(c);  // 000A6491 ret
    }
    if (c.eax == 0x8Bu) {  // 000A6497 jnz 0x000A64A0
        Push(c, c.edx);  // 000A6499 push edx
        CallAt(c, 0x003E88A0, 0x000A649F);  // 000A649A call 0x003E88A0
        return Ret(c);  // 000A649F ret
    }
    if (c.eax == 0x8Cu) {  // 000A64A5 jnz 0x000A64AE
        Push(c, c.edx);  // 000A64A7 push edx
        CallAt(c, 0x003E88F0, 0x000A64AD);  // 000A64A8 call 0x003E88F0
        return Ret(c);  // 000A64AD ret
    }
    if (c.eax == 0x8Du) {  // 000A64B3 jnz 0x000A64BC
        Push(c, c.edx);  // 000A64B5 push edx
        CallAt(c, 0x003E8910, 0x000A64BB);  // 000A64B6 call 0x003E8910
        return Ret(c);  // 000A64BB ret
    }
    if (c.eax == 0x8Eu) {  // 000A64C1 jnz 0x000A64CA
        Push(c, c.edx);  // 000A64C3 push edx
        CallAt(c, 0x003E81C0, 0x000A64C9);  // 000A64C4 call 0x003E81C0
        return Ret(c);  // 000A64C9 ret
    }
    if (c.eax == 0x8Fu) {  // 000A64CF jnz 0x000A64D8
        Push(c, c.edx);  // 000A64D1 push edx
        CallAt(c, 0x003E8210, 0x000A64D7);  // 000A64D2 call 0x003E8210
        return Ret(c);  // 000A64D7 ret
    }
    if (c.eax == 0x90u) {  // 000A64DD jnz 0x000A64E6
        Push(c, c.edx);  // 000A64DF push edx
        CallAt(c, 0x003E82B0, 0x000A64E5);  // 000A64E0 call 0x003E82B0
        return Ret(c);  // 000A64E5 ret
    }
    if (c.eax == 0x91u) {  // 000A64EB jnz 0x000A64F4
        Push(c, c.edx);  // 000A64ED push edx
        CallAt(c, 0x003E8360, 0x000A64F3);  // 000A64EE call 0x003E8360
        return Ret(c);  // 000A64F3 ret
    }
    if (c.eax == 0x93u) {  // 000A64F9 jnz 0x000A6502
        Push(c, c.edx);  // 000A64FB push edx
        CallAt(c, 0x003E80F0, 0x000A6501);  // 000A64FC call 0x003E80F0
        return Ret(c);  // 000A6501 ret
    }
    if (c.eax == 0x92u) {  // 000A6507 jnz 0x000A6510
        Push(c, c.edx);  // 000A6509 push edx
        CallAt(c, 0x003E8170, 0x000A650F);  // 000A650A call 0x003E8170
        return Ret(c);  // 000A650F ret
    }
    if (c.eax == 0x94u) {  // 000A6515 jnz 0x000A651E
        Push(c, c.edx);  // 000A6517 push edx
        CallAt(c, 0x003E83E0, 0x000A651D);  // 000A6518 call 0x003E83E0
        return Ret(c);  // 000A651D ret
    }
    if (c.eax == 0x95u) {  // 000A6523 jnz 0x000A652C
        Push(c, c.edx);  // 000A6525 push edx
        CallAt(c, 0x003E86B0, 0x000A652B);  // 000A6526 call 0x003E86B0
        return Ret(c);  // 000A652B ret
    }
    if (c.eax == 0x96u) {  // 000A6531 jnz 0x000A653A
        Push(c, c.edx);  // 000A6533 push edx
        CallAt(c, 0x003E8840, 0x000A6539);  // 000A6534 call 0x003E8840
        return Ret(c);  // 000A6539 ret
    }
    if (c.eax == 0x97u) {  // 000A653F jnz 0x000A6548
        Push(c, c.edx);  // 000A6541 push edx
        CallAt(c, 0x003E8010, 0x000A6547);  // 000A6542 call 0x003E8010
        return Ret(c);  // 000A6547 ret
    }
    if (c.eax == 0x98u) {  // 000A654D jnz 0x000A6556
        Push(c, c.edx);  // 000A654F push edx
        CallAt(c, 0x003E87C0, 0x000A6555);  // 000A6550 call 0x003E87C0
        return Ret(c);  // 000A6555 ret
    }
    if (c.eax == 0x99u) {  // 000A655B jnz 0x000A6564
        Push(c, c.edx);  // 000A655D push edx
        CallAt(c, 0x003E8800, 0x000A6563);  // 000A655E call 0x003E8800
        return Ret(c);  // 000A6563 ret
    }
    if (c.eax == 0x9Au) {  // 000A6569 jnz 0x000A6572
        Push(c, c.edx);  // 000A656B push edx
        CallAt(c, 0x003E8760, 0x000A6571);  // 000A656C call 0x003E8760
        return Ret(c);  // 000A6571 ret
    }
    if (c.eax == 0x9Bu) {  // 000A6577 jnz 0x000A6580
        Push(c, c.edx);  // 000A6579 push edx
        CallAt(c, 0x003E8790, 0x000A657F);  // 000A657A call 0x003E8790
        return Ret(c);  // 000A657F ret
    }
    if (c.eax == 0x9Cu) {  // 000A6585 jnz 0x000A658E
        Push(c, c.edx);  // 000A6587 push edx
        CallAt(c, 0x003E8050, 0x000A658D);  // 000A6588 call 0x003E8050
        return Ret(c);  // 000A658D ret
    }
    if (c.eax == 0x9Du) {  // 000A6593 jnz 0x000A659C
        Push(c, c.edx);  // 000A6595 push edx
        CallAt(c, 0x003E8440, 0x000A659B);  // 000A6596 call 0x003E8440
        return Ret(c);  // 000A659B ret
    }
    if (c.eax == 0x9Eu) {  // 000A65A1 jnz 0x000A65AA
        Push(c, c.edx);  // 000A65A3 push edx
        CallAt(c, 0x003E8820, 0x000A65A9);  // 000A65A4 call 0x003E8820
        return Ret(c);  // 000A65A9 ret
    }
    if (c.eax == 0x9Fu) {  // 000A65AF jnz 0x000A65B8
        Push(c, c.edx);  // 000A65B1 push edx
        CallAt(c, 0x003E84B0, 0x000A65B7);  // 000A65B2 call 0x003E84B0
        return Ret(c);  // 000A65B7 ret
    }
    if (c.eax == 0xA0u) {  // 000A65BD jnz 0x000A65C6
        Push(c, c.edx);  // 000A65BF push edx
        CallAt(c, 0x003E8530, 0x000A65C5);  // 000A65C0 call 0x003E8530
        return Ret(c);  // 000A65C5 ret
    }
    if (c.eax == 0xA1u) {  // 000A65CB jnz 0x000A65D4
        Push(c, c.edx);  // 000A65CD push edx
        CallAt(c, 0x003E8570, 0x000A65D3);  // 000A65CE call 0x003E8570
        return Ret(c);  // 000A65D3 ret
    }
    if (c.eax == 0xA2u) {  // 000A65D9 jnz 0x000A65E2
        Push(c, c.edx);  // 000A65DB push edx
        CallAt(c, 0x003E85E0, 0x000A65E1);  // 000A65DC call 0x003E85E0
        return Ret(c);  // 000A65E1 ret
    }
    if (c.eax == 0xA3u) {  // 000A65E7 jnz 0x000A65F0
        Push(c, c.edx);  // 000A65E9 push edx
        CallAt(c, 0x003E8650, 0x000A65EF);  // 000A65EA call 0x003E8650
        return Ret(c);  // 000A65EF ret
    }
    if (c.eax == 0xA4u) {  // 000A65F5 jnz 0x000A65FE
        Push(c, c.edx);  // 000A65F7 push edx
        CallAt(c, 0x003E8670, 0x000A65FD);  // 000A65F8 call 0x003E8670
        return Ret(c);  // 000A65FD ret
    }
    if (c.eax == 0xA5u) {  // 000A6603 jnz 0x000A660B
        Push(c, c.edx);  // 000A6605 push edx
        CallAt(c, 0x003E8690, 0x000A660B);  // 000A6606 call 0x003E8690
    }
    return Ret(c);  // 000A660B ret
}

// SetRenderState_000A7730 (000A7730): (eax the state, edx its value) one of the copies of D3DDevice_SetRenderState (00047F30) in the shader code
void SetRenderState_000A7730(X86Context& c) {
    if (int32_t(c.eax) < int32_t(0x5Cu)) {  // 000A7733 jnl 0x000A7741
        c.ecx = R32(c.eax * 4 + 0x831610u);  // 000A7735 mov ecx, [eax*4+0x831610]
        return Jump(c, 0x003E89F0);  // 000A773C jmp 0x003E89F0
    }
    if (int32_t(c.eax) < int32_t(0x88u)) {  // 000A7746 jnl 0x000A775D
        c.ecx = R32(c.eax * 4 + 0x8313E0u);  // 000A7748 mov ecx, [eax*4+0x8313E0]
        W32(0x3F8320u, R32(0x3F8320u) | c.ecx);  // 000A774F or [0x003F8320], ecx
        W32(c.eax * 4 + 0x3F8328u, c.edx);  // 000A7755 mov [eax*4+0x3F8328], edx
        return Ret(c);  // 000A775C ret
    }
    if (c.eax != 0x88u) goto loc_000A7766;  // jnz 0x000A7766
    Push(c, c.edx);  // 000A775F push edx
    CallAt(c, 0x003E89C0, 0x000A7765);  // 000A7760 call 0x003E89C0
    return Ret(c);  // 000A7765 ret
loc_000A7766:
    if (c.eax == 0x89u) {  // 000A776B jnz 0x000A7774
        Push(c, c.edx);  // 000A776D push edx
        CallAt(c, 0x003E8970, 0x000A7773);  // 000A776E call 0x003E8970
        return Ret(c);  // 000A7773 ret
    }
    if (c.eax == 0x8Au) {  // 000A7779 jnz 0x000A7782
        Push(c, c.edx);  // 000A777B push edx
        CallAt(c, 0x003E8090, 0x000A7781);  // 000A777C call 0x003E8090
        return Ret(c);  // 000A7781 ret
    }
    if (c.eax == 0x8Bu) {  // 000A7787 jnz 0x000A7790
        Push(c, c.edx);  // 000A7789 push edx
        CallAt(c, 0x003E88A0, 0x000A778F);  // 000A778A call 0x003E88A0
        return Ret(c);  // 000A778F ret
    }
    if (c.eax == 0x8Cu) {  // 000A7795 jnz 0x000A779E
        Push(c, c.edx);  // 000A7797 push edx
        CallAt(c, 0x003E88F0, 0x000A779D);  // 000A7798 call 0x003E88F0
        return Ret(c);  // 000A779D ret
    }
    if (c.eax == 0x8Du) {  // 000A77A3 jnz 0x000A77AC
        Push(c, c.edx);  // 000A77A5 push edx
        CallAt(c, 0x003E8910, 0x000A77AB);  // 000A77A6 call 0x003E8910
        return Ret(c);  // 000A77AB ret
    }
    if (c.eax == 0x8Eu) {  // 000A77B1 jnz 0x000A77BA
        Push(c, c.edx);  // 000A77B3 push edx
        CallAt(c, 0x003E81C0, 0x000A77B9);  // 000A77B4 call 0x003E81C0
        return Ret(c);  // 000A77B9 ret
    }
    if (c.eax == 0x8Fu) {  // 000A77BF jnz 0x000A77C8
        Push(c, c.edx);  // 000A77C1 push edx
        CallAt(c, 0x003E8210, 0x000A77C7);  // 000A77C2 call 0x003E8210
        return Ret(c);  // 000A77C7 ret
    }
    if (c.eax == 0x90u) {  // 000A77CD jnz 0x000A77D6
        Push(c, c.edx);  // 000A77CF push edx
        CallAt(c, 0x003E82B0, 0x000A77D5);  // 000A77D0 call 0x003E82B0
        return Ret(c);  // 000A77D5 ret
    }
    if (c.eax == 0x91u) {  // 000A77DB jnz 0x000A77E4
        Push(c, c.edx);  // 000A77DD push edx
        CallAt(c, 0x003E8360, 0x000A77E3);  // 000A77DE call 0x003E8360
        return Ret(c);  // 000A77E3 ret
    }
    if (c.eax == 0x93u) {  // 000A77E9 jnz 0x000A77F2
        Push(c, c.edx);  // 000A77EB push edx
        CallAt(c, 0x003E80F0, 0x000A77F1);  // 000A77EC call 0x003E80F0
        return Ret(c);  // 000A77F1 ret
    }
    if (c.eax == 0x92u) {  // 000A77F7 jnz 0x000A7800
        Push(c, c.edx);  // 000A77F9 push edx
        CallAt(c, 0x003E8170, 0x000A77FF);  // 000A77FA call 0x003E8170
        return Ret(c);  // 000A77FF ret
    }
    if (c.eax == 0x94u) {  // 000A7805 jnz 0x000A780E
        Push(c, c.edx);  // 000A7807 push edx
        CallAt(c, 0x003E83E0, 0x000A780D);  // 000A7808 call 0x003E83E0
        return Ret(c);  // 000A780D ret
    }
    if (c.eax == 0x95u) {  // 000A7813 jnz 0x000A781C
        Push(c, c.edx);  // 000A7815 push edx
        CallAt(c, 0x003E86B0, 0x000A781B);  // 000A7816 call 0x003E86B0
        return Ret(c);  // 000A781B ret
    }
    if (c.eax == 0x96u) {  // 000A7821 jnz 0x000A782A
        Push(c, c.edx);  // 000A7823 push edx
        CallAt(c, 0x003E8840, 0x000A7829);  // 000A7824 call 0x003E8840
        return Ret(c);  // 000A7829 ret
    }
    if (c.eax == 0x97u) {  // 000A782F jnz 0x000A7838
        Push(c, c.edx);  // 000A7831 push edx
        CallAt(c, 0x003E8010, 0x000A7837);  // 000A7832 call 0x003E8010
        return Ret(c);  // 000A7837 ret
    }
    if (c.eax == 0x98u) {  // 000A783D jnz 0x000A7846
        Push(c, c.edx);  // 000A783F push edx
        CallAt(c, 0x003E87C0, 0x000A7845);  // 000A7840 call 0x003E87C0
        return Ret(c);  // 000A7845 ret
    }
    if (c.eax == 0x99u) {  // 000A784B jnz 0x000A7854
        Push(c, c.edx);  // 000A784D push edx
        CallAt(c, 0x003E8800, 0x000A7853);  // 000A784E call 0x003E8800
        return Ret(c);  // 000A7853 ret
    }
    if (c.eax == 0x9Au) {  // 000A7859 jnz 0x000A7862
        Push(c, c.edx);  // 000A785B push edx
        CallAt(c, 0x003E8760, 0x000A7861);  // 000A785C call 0x003E8760
        return Ret(c);  // 000A7861 ret
    }
    if (c.eax == 0x9Bu) {  // 000A7867 jnz 0x000A7870
        Push(c, c.edx);  // 000A7869 push edx
        CallAt(c, 0x003E8790, 0x000A786F);  // 000A786A call 0x003E8790
        return Ret(c);  // 000A786F ret
    }
    if (c.eax == 0x9Cu) {  // 000A7875 jnz 0x000A787E
        Push(c, c.edx);  // 000A7877 push edx
        CallAt(c, 0x003E8050, 0x000A787D);  // 000A7878 call 0x003E8050
        return Ret(c);  // 000A787D ret
    }
    if (c.eax == 0x9Du) {  // 000A7883 jnz 0x000A788C
        Push(c, c.edx);  // 000A7885 push edx
        CallAt(c, 0x003E8440, 0x000A788B);  // 000A7886 call 0x003E8440
        return Ret(c);  // 000A788B ret
    }
    if (c.eax == 0x9Eu) {  // 000A7891 jnz 0x000A789A
        Push(c, c.edx);  // 000A7893 push edx
        CallAt(c, 0x003E8820, 0x000A7899);  // 000A7894 call 0x003E8820
        return Ret(c);  // 000A7899 ret
    }
    if (c.eax == 0x9Fu) {  // 000A789F jnz 0x000A78A8
        Push(c, c.edx);  // 000A78A1 push edx
        CallAt(c, 0x003E84B0, 0x000A78A7);  // 000A78A2 call 0x003E84B0
        return Ret(c);  // 000A78A7 ret
    }
    if (c.eax == 0xA0u) {  // 000A78AD jnz 0x000A78B6
        Push(c, c.edx);  // 000A78AF push edx
        CallAt(c, 0x003E8530, 0x000A78B5);  // 000A78B0 call 0x003E8530
        return Ret(c);  // 000A78B5 ret
    }
    if (c.eax == 0xA1u) {  // 000A78BB jnz 0x000A78C4
        Push(c, c.edx);  // 000A78BD push edx
        CallAt(c, 0x003E8570, 0x000A78C3);  // 000A78BE call 0x003E8570
        return Ret(c);  // 000A78C3 ret
    }
    if (c.eax == 0xA2u) {  // 000A78C9 jnz 0x000A78D2
        Push(c, c.edx);  // 000A78CB push edx
        CallAt(c, 0x003E85E0, 0x000A78D1);  // 000A78CC call 0x003E85E0
        return Ret(c);  // 000A78D1 ret
    }
    if (c.eax == 0xA3u) {  // 000A78D7 jnz 0x000A78E0
        Push(c, c.edx);  // 000A78D9 push edx
        CallAt(c, 0x003E8650, 0x000A78DF);  // 000A78DA call 0x003E8650
        return Ret(c);  // 000A78DF ret
    }
    if (c.eax == 0xA4u) {  // 000A78E5 jnz 0x000A78EE
        Push(c, c.edx);  // 000A78E7 push edx
        CallAt(c, 0x003E8670, 0x000A78ED);  // 000A78E8 call 0x003E8670
        return Ret(c);  // 000A78ED ret
    }
    if (c.eax == 0xA5u) {  // 000A78F3 jnz 0x000A78FB
        Push(c, c.edx);  // 000A78F5 push edx
        CallAt(c, 0x003E8690, 0x000A78FB);  // 000A78F6 call 0x003E8690
    }
    return Ret(c);  // 000A78FB ret
}

// SetRenderState_000A8190 (000A8190): (eax the state, edx its value) one of the copies of D3DDevice_SetRenderState (00047F30) in the shader code
void SetRenderState_000A8190(X86Context& c) {
    if (int32_t(c.eax) < int32_t(0x5Cu)) {  // 000A8193 jnl 0x000A81A1
        c.ecx = R32(c.eax * 4 + 0x831610u);  // 000A8195 mov ecx, [eax*4+0x831610]
        return Jump(c, 0x003E89F0);  // 000A819C jmp 0x003E89F0
    }
    if (int32_t(c.eax) < int32_t(0x88u)) {  // 000A81A6 jnl 0x000A81BD
        c.ecx = R32(c.eax * 4 + 0x8313E0u);  // 000A81A8 mov ecx, [eax*4+0x8313E0]
        W32(0x3F8320u, R32(0x3F8320u) | c.ecx);  // 000A81AF or [0x003F8320], ecx
        W32(c.eax * 4 + 0x3F8328u, c.edx);  // 000A81B5 mov [eax*4+0x3F8328], edx
        return Ret(c);  // 000A81BC ret
    }
    if (c.eax != 0x88u) goto loc_000A81C6;  // jnz 0x000A81C6
    Push(c, c.edx);  // 000A81BF push edx
    CallAt(c, 0x003E89C0, 0x000A81C5);  // 000A81C0 call 0x003E89C0
    return Ret(c);  // 000A81C5 ret
loc_000A81C6:
    if (c.eax == 0x89u) {  // 000A81CB jnz 0x000A81D4
        Push(c, c.edx);  // 000A81CD push edx
        CallAt(c, 0x003E8970, 0x000A81D3);  // 000A81CE call 0x003E8970
        return Ret(c);  // 000A81D3 ret
    }
    if (c.eax == 0x8Au) {  // 000A81D9 jnz 0x000A81E2
        Push(c, c.edx);  // 000A81DB push edx
        CallAt(c, 0x003E8090, 0x000A81E1);  // 000A81DC call 0x003E8090
        return Ret(c);  // 000A81E1 ret
    }
    if (c.eax == 0x8Bu) {  // 000A81E7 jnz 0x000A81F0
        Push(c, c.edx);  // 000A81E9 push edx
        CallAt(c, 0x003E88A0, 0x000A81EF);  // 000A81EA call 0x003E88A0
        return Ret(c);  // 000A81EF ret
    }
    if (c.eax == 0x8Cu) {  // 000A81F5 jnz 0x000A81FE
        Push(c, c.edx);  // 000A81F7 push edx
        CallAt(c, 0x003E88F0, 0x000A81FD);  // 000A81F8 call 0x003E88F0
        return Ret(c);  // 000A81FD ret
    }
    if (c.eax == 0x8Du) {  // 000A8203 jnz 0x000A820C
        Push(c, c.edx);  // 000A8205 push edx
        CallAt(c, 0x003E8910, 0x000A820B);  // 000A8206 call 0x003E8910
        return Ret(c);  // 000A820B ret
    }
    if (c.eax == 0x8Eu) {  // 000A8211 jnz 0x000A821A
        Push(c, c.edx);  // 000A8213 push edx
        CallAt(c, 0x003E81C0, 0x000A8219);  // 000A8214 call 0x003E81C0
        return Ret(c);  // 000A8219 ret
    }
    if (c.eax == 0x8Fu) {  // 000A821F jnz 0x000A8228
        Push(c, c.edx);  // 000A8221 push edx
        CallAt(c, 0x003E8210, 0x000A8227);  // 000A8222 call 0x003E8210
        return Ret(c);  // 000A8227 ret
    }
    if (c.eax == 0x90u) {  // 000A822D jnz 0x000A8236
        Push(c, c.edx);  // 000A822F push edx
        CallAt(c, 0x003E82B0, 0x000A8235);  // 000A8230 call 0x003E82B0
        return Ret(c);  // 000A8235 ret
    }
    if (c.eax == 0x91u) {  // 000A823B jnz 0x000A8244
        Push(c, c.edx);  // 000A823D push edx
        CallAt(c, 0x003E8360, 0x000A8243);  // 000A823E call 0x003E8360
        return Ret(c);  // 000A8243 ret
    }
    if (c.eax == 0x93u) {  // 000A8249 jnz 0x000A8252
        Push(c, c.edx);  // 000A824B push edx
        CallAt(c, 0x003E80F0, 0x000A8251);  // 000A824C call 0x003E80F0
        return Ret(c);  // 000A8251 ret
    }
    if (c.eax == 0x92u) {  // 000A8257 jnz 0x000A8260
        Push(c, c.edx);  // 000A8259 push edx
        CallAt(c, 0x003E8170, 0x000A825F);  // 000A825A call 0x003E8170
        return Ret(c);  // 000A825F ret
    }
    if (c.eax == 0x94u) {  // 000A8265 jnz 0x000A826E
        Push(c, c.edx);  // 000A8267 push edx
        CallAt(c, 0x003E83E0, 0x000A826D);  // 000A8268 call 0x003E83E0
        return Ret(c);  // 000A826D ret
    }
    if (c.eax == 0x95u) {  // 000A8273 jnz 0x000A827C
        Push(c, c.edx);  // 000A8275 push edx
        CallAt(c, 0x003E86B0, 0x000A827B);  // 000A8276 call 0x003E86B0
        return Ret(c);  // 000A827B ret
    }
    if (c.eax == 0x96u) {  // 000A8281 jnz 0x000A828A
        Push(c, c.edx);  // 000A8283 push edx
        CallAt(c, 0x003E8840, 0x000A8289);  // 000A8284 call 0x003E8840
        return Ret(c);  // 000A8289 ret
    }
    if (c.eax == 0x97u) {  // 000A828F jnz 0x000A8298
        Push(c, c.edx);  // 000A8291 push edx
        CallAt(c, 0x003E8010, 0x000A8297);  // 000A8292 call 0x003E8010
        return Ret(c);  // 000A8297 ret
    }
    if (c.eax == 0x98u) {  // 000A829D jnz 0x000A82A6
        Push(c, c.edx);  // 000A829F push edx
        CallAt(c, 0x003E87C0, 0x000A82A5);  // 000A82A0 call 0x003E87C0
        return Ret(c);  // 000A82A5 ret
    }
    if (c.eax == 0x99u) {  // 000A82AB jnz 0x000A82B4
        Push(c, c.edx);  // 000A82AD push edx
        CallAt(c, 0x003E8800, 0x000A82B3);  // 000A82AE call 0x003E8800
        return Ret(c);  // 000A82B3 ret
    }
    if (c.eax == 0x9Au) {  // 000A82B9 jnz 0x000A82C2
        Push(c, c.edx);  // 000A82BB push edx
        CallAt(c, 0x003E8760, 0x000A82C1);  // 000A82BC call 0x003E8760
        return Ret(c);  // 000A82C1 ret
    }
    if (c.eax == 0x9Bu) {  // 000A82C7 jnz 0x000A82D0
        Push(c, c.edx);  // 000A82C9 push edx
        CallAt(c, 0x003E8790, 0x000A82CF);  // 000A82CA call 0x003E8790
        return Ret(c);  // 000A82CF ret
    }
    if (c.eax == 0x9Cu) {  // 000A82D5 jnz 0x000A82DE
        Push(c, c.edx);  // 000A82D7 push edx
        CallAt(c, 0x003E8050, 0x000A82DD);  // 000A82D8 call 0x003E8050
        return Ret(c);  // 000A82DD ret
    }
    if (c.eax == 0x9Du) {  // 000A82E3 jnz 0x000A82EC
        Push(c, c.edx);  // 000A82E5 push edx
        CallAt(c, 0x003E8440, 0x000A82EB);  // 000A82E6 call 0x003E8440
        return Ret(c);  // 000A82EB ret
    }
    if (c.eax == 0x9Eu) {  // 000A82F1 jnz 0x000A82FA
        Push(c, c.edx);  // 000A82F3 push edx
        CallAt(c, 0x003E8820, 0x000A82F9);  // 000A82F4 call 0x003E8820
        return Ret(c);  // 000A82F9 ret
    }
    if (c.eax == 0x9Fu) {  // 000A82FF jnz 0x000A8308
        Push(c, c.edx);  // 000A8301 push edx
        CallAt(c, 0x003E84B0, 0x000A8307);  // 000A8302 call 0x003E84B0
        return Ret(c);  // 000A8307 ret
    }
    if (c.eax == 0xA0u) {  // 000A830D jnz 0x000A8316
        Push(c, c.edx);  // 000A830F push edx
        CallAt(c, 0x003E8530, 0x000A8315);  // 000A8310 call 0x003E8530
        return Ret(c);  // 000A8315 ret
    }
    if (c.eax == 0xA1u) {  // 000A831B jnz 0x000A8324
        Push(c, c.edx);  // 000A831D push edx
        CallAt(c, 0x003E8570, 0x000A8323);  // 000A831E call 0x003E8570
        return Ret(c);  // 000A8323 ret
    }
    if (c.eax == 0xA2u) {  // 000A8329 jnz 0x000A8332
        Push(c, c.edx);  // 000A832B push edx
        CallAt(c, 0x003E85E0, 0x000A8331);  // 000A832C call 0x003E85E0
        return Ret(c);  // 000A8331 ret
    }
    if (c.eax == 0xA3u) {  // 000A8337 jnz 0x000A8340
        Push(c, c.edx);  // 000A8339 push edx
        CallAt(c, 0x003E8650, 0x000A833F);  // 000A833A call 0x003E8650
        return Ret(c);  // 000A833F ret
    }
    if (c.eax == 0xA4u) {  // 000A8345 jnz 0x000A834E
        Push(c, c.edx);  // 000A8347 push edx
        CallAt(c, 0x003E8670, 0x000A834D);  // 000A8348 call 0x003E8670
        return Ret(c);  // 000A834D ret
    }
    if (c.eax == 0xA5u) {  // 000A8353 jnz 0x000A835B
        Push(c, c.edx);  // 000A8355 push edx
        CallAt(c, 0x003E8690, 0x000A835B);  // 000A8356 call 0x003E8690
    }
    return Ret(c);  // 000A835B ret
}

// SetRenderState_000A8BB0 (000A8BB0): (eax the state, edx its value) one of the copies of D3DDevice_SetRenderState (00047F30) in the shader code
void SetRenderState_000A8BB0(X86Context& c) {
    if (int32_t(c.eax) < int32_t(0x5Cu)) {  // 000A8BB3 jnl 0x000A8BC1
        c.ecx = R32(c.eax * 4 + 0x831610u);  // 000A8BB5 mov ecx, [eax*4+0x831610]
        return Jump(c, 0x003E89F0);  // 000A8BBC jmp 0x003E89F0
    }
    if (int32_t(c.eax) < int32_t(0x88u)) {  // 000A8BC6 jnl 0x000A8BDD
        c.ecx = R32(c.eax * 4 + 0x8313E0u);  // 000A8BC8 mov ecx, [eax*4+0x8313E0]
        W32(0x3F8320u, R32(0x3F8320u) | c.ecx);  // 000A8BCF or [0x003F8320], ecx
        W32(c.eax * 4 + 0x3F8328u, c.edx);  // 000A8BD5 mov [eax*4+0x3F8328], edx
        return Ret(c);  // 000A8BDC ret
    }
    if (c.eax != 0x88u) goto loc_000A8BE6;  // jnz 0x000A8BE6
    Push(c, c.edx);  // 000A8BDF push edx
    CallAt(c, 0x003E89C0, 0x000A8BE5);  // 000A8BE0 call 0x003E89C0
    return Ret(c);  // 000A8BE5 ret
loc_000A8BE6:
    if (c.eax == 0x89u) {  // 000A8BEB jnz 0x000A8BF4
        Push(c, c.edx);  // 000A8BED push edx
        CallAt(c, 0x003E8970, 0x000A8BF3);  // 000A8BEE call 0x003E8970
        return Ret(c);  // 000A8BF3 ret
    }
    if (c.eax == 0x8Au) {  // 000A8BF9 jnz 0x000A8C02
        Push(c, c.edx);  // 000A8BFB push edx
        CallAt(c, 0x003E8090, 0x000A8C01);  // 000A8BFC call 0x003E8090
        return Ret(c);  // 000A8C01 ret
    }
    if (c.eax == 0x8Bu) {  // 000A8C07 jnz 0x000A8C10
        Push(c, c.edx);  // 000A8C09 push edx
        CallAt(c, 0x003E88A0, 0x000A8C0F);  // 000A8C0A call 0x003E88A0
        return Ret(c);  // 000A8C0F ret
    }
    if (c.eax == 0x8Cu) {  // 000A8C15 jnz 0x000A8C1E
        Push(c, c.edx);  // 000A8C17 push edx
        CallAt(c, 0x003E88F0, 0x000A8C1D);  // 000A8C18 call 0x003E88F0
        return Ret(c);  // 000A8C1D ret
    }
    if (c.eax == 0x8Du) {  // 000A8C23 jnz 0x000A8C2C
        Push(c, c.edx);  // 000A8C25 push edx
        CallAt(c, 0x003E8910, 0x000A8C2B);  // 000A8C26 call 0x003E8910
        return Ret(c);  // 000A8C2B ret
    }
    if (c.eax == 0x8Eu) {  // 000A8C31 jnz 0x000A8C3A
        Push(c, c.edx);  // 000A8C33 push edx
        CallAt(c, 0x003E81C0, 0x000A8C39);  // 000A8C34 call 0x003E81C0
        return Ret(c);  // 000A8C39 ret
    }
    if (c.eax == 0x8Fu) {  // 000A8C3F jnz 0x000A8C48
        Push(c, c.edx);  // 000A8C41 push edx
        CallAt(c, 0x003E8210, 0x000A8C47);  // 000A8C42 call 0x003E8210
        return Ret(c);  // 000A8C47 ret
    }
    if (c.eax == 0x90u) {  // 000A8C4D jnz 0x000A8C56
        Push(c, c.edx);  // 000A8C4F push edx
        CallAt(c, 0x003E82B0, 0x000A8C55);  // 000A8C50 call 0x003E82B0
        return Ret(c);  // 000A8C55 ret
    }
    if (c.eax == 0x91u) {  // 000A8C5B jnz 0x000A8C64
        Push(c, c.edx);  // 000A8C5D push edx
        CallAt(c, 0x003E8360, 0x000A8C63);  // 000A8C5E call 0x003E8360
        return Ret(c);  // 000A8C63 ret
    }
    if (c.eax == 0x93u) {  // 000A8C69 jnz 0x000A8C72
        Push(c, c.edx);  // 000A8C6B push edx
        CallAt(c, 0x003E80F0, 0x000A8C71);  // 000A8C6C call 0x003E80F0
        return Ret(c);  // 000A8C71 ret
    }
    if (c.eax == 0x92u) {  // 000A8C77 jnz 0x000A8C80
        Push(c, c.edx);  // 000A8C79 push edx
        CallAt(c, 0x003E8170, 0x000A8C7F);  // 000A8C7A call 0x003E8170
        return Ret(c);  // 000A8C7F ret
    }
    if (c.eax == 0x94u) {  // 000A8C85 jnz 0x000A8C8E
        Push(c, c.edx);  // 000A8C87 push edx
        CallAt(c, 0x003E83E0, 0x000A8C8D);  // 000A8C88 call 0x003E83E0
        return Ret(c);  // 000A8C8D ret
    }
    if (c.eax == 0x95u) {  // 000A8C93 jnz 0x000A8C9C
        Push(c, c.edx);  // 000A8C95 push edx
        CallAt(c, 0x003E86B0, 0x000A8C9B);  // 000A8C96 call 0x003E86B0
        return Ret(c);  // 000A8C9B ret
    }
    if (c.eax == 0x96u) {  // 000A8CA1 jnz 0x000A8CAA
        Push(c, c.edx);  // 000A8CA3 push edx
        CallAt(c, 0x003E8840, 0x000A8CA9);  // 000A8CA4 call 0x003E8840
        return Ret(c);  // 000A8CA9 ret
    }
    if (c.eax == 0x97u) {  // 000A8CAF jnz 0x000A8CB8
        Push(c, c.edx);  // 000A8CB1 push edx
        CallAt(c, 0x003E8010, 0x000A8CB7);  // 000A8CB2 call 0x003E8010
        return Ret(c);  // 000A8CB7 ret
    }
    if (c.eax == 0x98u) {  // 000A8CBD jnz 0x000A8CC6
        Push(c, c.edx);  // 000A8CBF push edx
        CallAt(c, 0x003E87C0, 0x000A8CC5);  // 000A8CC0 call 0x003E87C0
        return Ret(c);  // 000A8CC5 ret
    }
    if (c.eax == 0x99u) {  // 000A8CCB jnz 0x000A8CD4
        Push(c, c.edx);  // 000A8CCD push edx
        CallAt(c, 0x003E8800, 0x000A8CD3);  // 000A8CCE call 0x003E8800
        return Ret(c);  // 000A8CD3 ret
    }
    if (c.eax == 0x9Au) {  // 000A8CD9 jnz 0x000A8CE2
        Push(c, c.edx);  // 000A8CDB push edx
        CallAt(c, 0x003E8760, 0x000A8CE1);  // 000A8CDC call 0x003E8760
        return Ret(c);  // 000A8CE1 ret
    }
    if (c.eax == 0x9Bu) {  // 000A8CE7 jnz 0x000A8CF0
        Push(c, c.edx);  // 000A8CE9 push edx
        CallAt(c, 0x003E8790, 0x000A8CEF);  // 000A8CEA call 0x003E8790
        return Ret(c);  // 000A8CEF ret
    }
    if (c.eax == 0x9Cu) {  // 000A8CF5 jnz 0x000A8CFE
        Push(c, c.edx);  // 000A8CF7 push edx
        CallAt(c, 0x003E8050, 0x000A8CFD);  // 000A8CF8 call 0x003E8050
        return Ret(c);  // 000A8CFD ret
    }
    if (c.eax == 0x9Du) {  // 000A8D03 jnz 0x000A8D0C
        Push(c, c.edx);  // 000A8D05 push edx
        CallAt(c, 0x003E8440, 0x000A8D0B);  // 000A8D06 call 0x003E8440
        return Ret(c);  // 000A8D0B ret
    }
    if (c.eax == 0x9Eu) {  // 000A8D11 jnz 0x000A8D1A
        Push(c, c.edx);  // 000A8D13 push edx
        CallAt(c, 0x003E8820, 0x000A8D19);  // 000A8D14 call 0x003E8820
        return Ret(c);  // 000A8D19 ret
    }
    if (c.eax == 0x9Fu) {  // 000A8D1F jnz 0x000A8D28
        Push(c, c.edx);  // 000A8D21 push edx
        CallAt(c, 0x003E84B0, 0x000A8D27);  // 000A8D22 call 0x003E84B0
        return Ret(c);  // 000A8D27 ret
    }
    if (c.eax == 0xA0u) {  // 000A8D2D jnz 0x000A8D36
        Push(c, c.edx);  // 000A8D2F push edx
        CallAt(c, 0x003E8530, 0x000A8D35);  // 000A8D30 call 0x003E8530
        return Ret(c);  // 000A8D35 ret
    }
    if (c.eax == 0xA1u) {  // 000A8D3B jnz 0x000A8D44
        Push(c, c.edx);  // 000A8D3D push edx
        CallAt(c, 0x003E8570, 0x000A8D43);  // 000A8D3E call 0x003E8570
        return Ret(c);  // 000A8D43 ret
    }
    if (c.eax == 0xA2u) {  // 000A8D49 jnz 0x000A8D52
        Push(c, c.edx);  // 000A8D4B push edx
        CallAt(c, 0x003E85E0, 0x000A8D51);  // 000A8D4C call 0x003E85E0
        return Ret(c);  // 000A8D51 ret
    }
    if (c.eax == 0xA3u) {  // 000A8D57 jnz 0x000A8D60
        Push(c, c.edx);  // 000A8D59 push edx
        CallAt(c, 0x003E8650, 0x000A8D5F);  // 000A8D5A call 0x003E8650
        return Ret(c);  // 000A8D5F ret
    }
    if (c.eax == 0xA4u) {  // 000A8D65 jnz 0x000A8D6E
        Push(c, c.edx);  // 000A8D67 push edx
        CallAt(c, 0x003E8670, 0x000A8D6D);  // 000A8D68 call 0x003E8670
        return Ret(c);  // 000A8D6D ret
    }
    if (c.eax == 0xA5u) {  // 000A8D73 jnz 0x000A8D7B
        Push(c, c.edx);  // 000A8D75 push edx
        CallAt(c, 0x003E8690, 0x000A8D7B);  // 000A8D76 call 0x003E8690
    }
    return Ret(c);  // 000A8D7B ret
}

// SetRenderState_000A96B0 (000A96B0): (eax the state, edx its value) one of the copies of D3DDevice_SetRenderState (00047F30) in the shader code
void SetRenderState_000A96B0(X86Context& c) {
    if (int32_t(c.eax) < int32_t(0x5Cu)) {  // 000A96B3 jnl 0x000A96C1
        c.ecx = R32(c.eax * 4 + 0x831610u);  // 000A96B5 mov ecx, [eax*4+0x831610]
        return Jump(c, 0x003E89F0);  // 000A96BC jmp 0x003E89F0
    }
    if (int32_t(c.eax) < int32_t(0x88u)) {  // 000A96C6 jnl 0x000A96DD
        c.ecx = R32(c.eax * 4 + 0x8313E0u);  // 000A96C8 mov ecx, [eax*4+0x8313E0]
        W32(0x3F8320u, R32(0x3F8320u) | c.ecx);  // 000A96CF or [0x003F8320], ecx
        W32(c.eax * 4 + 0x3F8328u, c.edx);  // 000A96D5 mov [eax*4+0x3F8328], edx
        return Ret(c);  // 000A96DC ret
    }
    if (c.eax != 0x88u) goto loc_000A96E6;  // jnz 0x000A96E6
    Push(c, c.edx);  // 000A96DF push edx
    CallAt(c, 0x003E89C0, 0x000A96E5);  // 000A96E0 call 0x003E89C0
    return Ret(c);  // 000A96E5 ret
loc_000A96E6:
    if (c.eax == 0x89u) {  // 000A96EB jnz 0x000A96F4
        Push(c, c.edx);  // 000A96ED push edx
        CallAt(c, 0x003E8970, 0x000A96F3);  // 000A96EE call 0x003E8970
        return Ret(c);  // 000A96F3 ret
    }
    if (c.eax == 0x8Au) {  // 000A96F9 jnz 0x000A9702
        Push(c, c.edx);  // 000A96FB push edx
        CallAt(c, 0x003E8090, 0x000A9701);  // 000A96FC call 0x003E8090
        return Ret(c);  // 000A9701 ret
    }
    if (c.eax == 0x8Bu) {  // 000A9707 jnz 0x000A9710
        Push(c, c.edx);  // 000A9709 push edx
        CallAt(c, 0x003E88A0, 0x000A970F);  // 000A970A call 0x003E88A0
        return Ret(c);  // 000A970F ret
    }
    if (c.eax == 0x8Cu) {  // 000A9715 jnz 0x000A971E
        Push(c, c.edx);  // 000A9717 push edx
        CallAt(c, 0x003E88F0, 0x000A971D);  // 000A9718 call 0x003E88F0
        return Ret(c);  // 000A971D ret
    }
    if (c.eax == 0x8Du) {  // 000A9723 jnz 0x000A972C
        Push(c, c.edx);  // 000A9725 push edx
        CallAt(c, 0x003E8910, 0x000A972B);  // 000A9726 call 0x003E8910
        return Ret(c);  // 000A972B ret
    }
    if (c.eax == 0x8Eu) {  // 000A9731 jnz 0x000A973A
        Push(c, c.edx);  // 000A9733 push edx
        CallAt(c, 0x003E81C0, 0x000A9739);  // 000A9734 call 0x003E81C0
        return Ret(c);  // 000A9739 ret
    }
    if (c.eax == 0x8Fu) {  // 000A973F jnz 0x000A9748
        Push(c, c.edx);  // 000A9741 push edx
        CallAt(c, 0x003E8210, 0x000A9747);  // 000A9742 call 0x003E8210
        return Ret(c);  // 000A9747 ret
    }
    if (c.eax == 0x90u) {  // 000A974D jnz 0x000A9756
        Push(c, c.edx);  // 000A974F push edx
        CallAt(c, 0x003E82B0, 0x000A9755);  // 000A9750 call 0x003E82B0
        return Ret(c);  // 000A9755 ret
    }
    if (c.eax == 0x91u) {  // 000A975B jnz 0x000A9764
        Push(c, c.edx);  // 000A975D push edx
        CallAt(c, 0x003E8360, 0x000A9763);  // 000A975E call 0x003E8360
        return Ret(c);  // 000A9763 ret
    }
    if (c.eax == 0x93u) {  // 000A9769 jnz 0x000A9772
        Push(c, c.edx);  // 000A976B push edx
        CallAt(c, 0x003E80F0, 0x000A9771);  // 000A976C call 0x003E80F0
        return Ret(c);  // 000A9771 ret
    }
    if (c.eax == 0x92u) {  // 000A9777 jnz 0x000A9780
        Push(c, c.edx);  // 000A9779 push edx
        CallAt(c, 0x003E8170, 0x000A977F);  // 000A977A call 0x003E8170
        return Ret(c);  // 000A977F ret
    }
    if (c.eax == 0x94u) {  // 000A9785 jnz 0x000A978E
        Push(c, c.edx);  // 000A9787 push edx
        CallAt(c, 0x003E83E0, 0x000A978D);  // 000A9788 call 0x003E83E0
        return Ret(c);  // 000A978D ret
    }
    if (c.eax == 0x95u) {  // 000A9793 jnz 0x000A979C
        Push(c, c.edx);  // 000A9795 push edx
        CallAt(c, 0x003E86B0, 0x000A979B);  // 000A9796 call 0x003E86B0
        return Ret(c);  // 000A979B ret
    }
    if (c.eax == 0x96u) {  // 000A97A1 jnz 0x000A97AA
        Push(c, c.edx);  // 000A97A3 push edx
        CallAt(c, 0x003E8840, 0x000A97A9);  // 000A97A4 call 0x003E8840
        return Ret(c);  // 000A97A9 ret
    }
    if (c.eax == 0x97u) {  // 000A97AF jnz 0x000A97B8
        Push(c, c.edx);  // 000A97B1 push edx
        CallAt(c, 0x003E8010, 0x000A97B7);  // 000A97B2 call 0x003E8010
        return Ret(c);  // 000A97B7 ret
    }
    if (c.eax == 0x98u) {  // 000A97BD jnz 0x000A97C6
        Push(c, c.edx);  // 000A97BF push edx
        CallAt(c, 0x003E87C0, 0x000A97C5);  // 000A97C0 call 0x003E87C0
        return Ret(c);  // 000A97C5 ret
    }
    if (c.eax == 0x99u) {  // 000A97CB jnz 0x000A97D4
        Push(c, c.edx);  // 000A97CD push edx
        CallAt(c, 0x003E8800, 0x000A97D3);  // 000A97CE call 0x003E8800
        return Ret(c);  // 000A97D3 ret
    }
    if (c.eax == 0x9Au) {  // 000A97D9 jnz 0x000A97E2
        Push(c, c.edx);  // 000A97DB push edx
        CallAt(c, 0x003E8760, 0x000A97E1);  // 000A97DC call 0x003E8760
        return Ret(c);  // 000A97E1 ret
    }
    if (c.eax == 0x9Bu) {  // 000A97E7 jnz 0x000A97F0
        Push(c, c.edx);  // 000A97E9 push edx
        CallAt(c, 0x003E8790, 0x000A97EF);  // 000A97EA call 0x003E8790
        return Ret(c);  // 000A97EF ret
    }
    if (c.eax == 0x9Cu) {  // 000A97F5 jnz 0x000A97FE
        Push(c, c.edx);  // 000A97F7 push edx
        CallAt(c, 0x003E8050, 0x000A97FD);  // 000A97F8 call 0x003E8050
        return Ret(c);  // 000A97FD ret
    }
    if (c.eax == 0x9Du) {  // 000A9803 jnz 0x000A980C
        Push(c, c.edx);  // 000A9805 push edx
        CallAt(c, 0x003E8440, 0x000A980B);  // 000A9806 call 0x003E8440
        return Ret(c);  // 000A980B ret
    }
    if (c.eax == 0x9Eu) {  // 000A9811 jnz 0x000A981A
        Push(c, c.edx);  // 000A9813 push edx
        CallAt(c, 0x003E8820, 0x000A9819);  // 000A9814 call 0x003E8820
        return Ret(c);  // 000A9819 ret
    }
    if (c.eax == 0x9Fu) {  // 000A981F jnz 0x000A9828
        Push(c, c.edx);  // 000A9821 push edx
        CallAt(c, 0x003E84B0, 0x000A9827);  // 000A9822 call 0x003E84B0
        return Ret(c);  // 000A9827 ret
    }
    if (c.eax == 0xA0u) {  // 000A982D jnz 0x000A9836
        Push(c, c.edx);  // 000A982F push edx
        CallAt(c, 0x003E8530, 0x000A9835);  // 000A9830 call 0x003E8530
        return Ret(c);  // 000A9835 ret
    }
    if (c.eax == 0xA1u) {  // 000A983B jnz 0x000A9844
        Push(c, c.edx);  // 000A983D push edx
        CallAt(c, 0x003E8570, 0x000A9843);  // 000A983E call 0x003E8570
        return Ret(c);  // 000A9843 ret
    }
    if (c.eax == 0xA2u) {  // 000A9849 jnz 0x000A9852
        Push(c, c.edx);  // 000A984B push edx
        CallAt(c, 0x003E85E0, 0x000A9851);  // 000A984C call 0x003E85E0
        return Ret(c);  // 000A9851 ret
    }
    if (c.eax == 0xA3u) {  // 000A9857 jnz 0x000A9860
        Push(c, c.edx);  // 000A9859 push edx
        CallAt(c, 0x003E8650, 0x000A985F);  // 000A985A call 0x003E8650
        return Ret(c);  // 000A985F ret
    }
    if (c.eax == 0xA4u) {  // 000A9865 jnz 0x000A986E
        Push(c, c.edx);  // 000A9867 push edx
        CallAt(c, 0x003E8670, 0x000A986D);  // 000A9868 call 0x003E8670
        return Ret(c);  // 000A986D ret
    }
    if (c.eax == 0xA5u) {  // 000A9873 jnz 0x000A987B
        Push(c, c.edx);  // 000A9875 push edx
        CallAt(c, 0x003E8690, 0x000A987B);  // 000A9876 call 0x003E8690
    }
    return Ret(c);  // 000A987B ret
}

// SetRenderState_000AA180 (000AA180): (eax the state, edx its value) one of the copies of D3DDevice_SetRenderState (00047F30) in the shader code
void SetRenderState_000AA180(X86Context& c) {
    if (int32_t(c.eax) < int32_t(0x5Cu)) {  // 000AA183 jnl 0x000AA191
        c.ecx = R32(c.eax * 4 + 0x831610u);  // 000AA185 mov ecx, [eax*4+0x831610]
        return Jump(c, 0x003E89F0);  // 000AA18C jmp 0x003E89F0
    }
    if (int32_t(c.eax) < int32_t(0x88u)) {  // 000AA196 jnl 0x000AA1AD
        c.ecx = R32(c.eax * 4 + 0x8313E0u);  // 000AA198 mov ecx, [eax*4+0x8313E0]
        W32(0x3F8320u, R32(0x3F8320u) | c.ecx);  // 000AA19F or [0x003F8320], ecx
        W32(c.eax * 4 + 0x3F8328u, c.edx);  // 000AA1A5 mov [eax*4+0x3F8328], edx
        return Ret(c);  // 000AA1AC ret
    }
    if (c.eax != 0x88u) goto loc_000AA1B6;  // jnz 0x000AA1B6
    Push(c, c.edx);  // 000AA1AF push edx
    CallAt(c, 0x003E89C0, 0x000AA1B5);  // 000AA1B0 call 0x003E89C0
    return Ret(c);  // 000AA1B5 ret
loc_000AA1B6:
    if (c.eax == 0x89u) {  // 000AA1BB jnz 0x000AA1C4
        Push(c, c.edx);  // 000AA1BD push edx
        CallAt(c, 0x003E8970, 0x000AA1C3);  // 000AA1BE call 0x003E8970
        return Ret(c);  // 000AA1C3 ret
    }
    if (c.eax == 0x8Au) {  // 000AA1C9 jnz 0x000AA1D2
        Push(c, c.edx);  // 000AA1CB push edx
        CallAt(c, 0x003E8090, 0x000AA1D1);  // 000AA1CC call 0x003E8090
        return Ret(c);  // 000AA1D1 ret
    }
    if (c.eax == 0x8Bu) {  // 000AA1D7 jnz 0x000AA1E0
        Push(c, c.edx);  // 000AA1D9 push edx
        CallAt(c, 0x003E88A0, 0x000AA1DF);  // 000AA1DA call 0x003E88A0
        return Ret(c);  // 000AA1DF ret
    }
    if (c.eax == 0x8Cu) {  // 000AA1E5 jnz 0x000AA1EE
        Push(c, c.edx);  // 000AA1E7 push edx
        CallAt(c, 0x003E88F0, 0x000AA1ED);  // 000AA1E8 call 0x003E88F0
        return Ret(c);  // 000AA1ED ret
    }
    if (c.eax == 0x8Du) {  // 000AA1F3 jnz 0x000AA1FC
        Push(c, c.edx);  // 000AA1F5 push edx
        CallAt(c, 0x003E8910, 0x000AA1FB);  // 000AA1F6 call 0x003E8910
        return Ret(c);  // 000AA1FB ret
    }
    if (c.eax == 0x8Eu) {  // 000AA201 jnz 0x000AA20A
        Push(c, c.edx);  // 000AA203 push edx
        CallAt(c, 0x003E81C0, 0x000AA209);  // 000AA204 call 0x003E81C0
        return Ret(c);  // 000AA209 ret
    }
    if (c.eax == 0x8Fu) {  // 000AA20F jnz 0x000AA218
        Push(c, c.edx);  // 000AA211 push edx
        CallAt(c, 0x003E8210, 0x000AA217);  // 000AA212 call 0x003E8210
        return Ret(c);  // 000AA217 ret
    }
    if (c.eax == 0x90u) {  // 000AA21D jnz 0x000AA226
        Push(c, c.edx);  // 000AA21F push edx
        CallAt(c, 0x003E82B0, 0x000AA225);  // 000AA220 call 0x003E82B0
        return Ret(c);  // 000AA225 ret
    }
    if (c.eax == 0x91u) {  // 000AA22B jnz 0x000AA234
        Push(c, c.edx);  // 000AA22D push edx
        CallAt(c, 0x003E8360, 0x000AA233);  // 000AA22E call 0x003E8360
        return Ret(c);  // 000AA233 ret
    }
    if (c.eax == 0x93u) {  // 000AA239 jnz 0x000AA242
        Push(c, c.edx);  // 000AA23B push edx
        CallAt(c, 0x003E80F0, 0x000AA241);  // 000AA23C call 0x003E80F0
        return Ret(c);  // 000AA241 ret
    }
    if (c.eax == 0x92u) {  // 000AA247 jnz 0x000AA250
        Push(c, c.edx);  // 000AA249 push edx
        CallAt(c, 0x003E8170, 0x000AA24F);  // 000AA24A call 0x003E8170
        return Ret(c);  // 000AA24F ret
    }
    if (c.eax == 0x94u) {  // 000AA255 jnz 0x000AA25E
        Push(c, c.edx);  // 000AA257 push edx
        CallAt(c, 0x003E83E0, 0x000AA25D);  // 000AA258 call 0x003E83E0
        return Ret(c);  // 000AA25D ret
    }
    if (c.eax == 0x95u) {  // 000AA263 jnz 0x000AA26C
        Push(c, c.edx);  // 000AA265 push edx
        CallAt(c, 0x003E86B0, 0x000AA26B);  // 000AA266 call 0x003E86B0
        return Ret(c);  // 000AA26B ret
    }
    if (c.eax == 0x96u) {  // 000AA271 jnz 0x000AA27A
        Push(c, c.edx);  // 000AA273 push edx
        CallAt(c, 0x003E8840, 0x000AA279);  // 000AA274 call 0x003E8840
        return Ret(c);  // 000AA279 ret
    }
    if (c.eax == 0x97u) {  // 000AA27F jnz 0x000AA288
        Push(c, c.edx);  // 000AA281 push edx
        CallAt(c, 0x003E8010, 0x000AA287);  // 000AA282 call 0x003E8010
        return Ret(c);  // 000AA287 ret
    }
    if (c.eax == 0x98u) {  // 000AA28D jnz 0x000AA296
        Push(c, c.edx);  // 000AA28F push edx
        CallAt(c, 0x003E87C0, 0x000AA295);  // 000AA290 call 0x003E87C0
        return Ret(c);  // 000AA295 ret
    }
    if (c.eax == 0x99u) {  // 000AA29B jnz 0x000AA2A4
        Push(c, c.edx);  // 000AA29D push edx
        CallAt(c, 0x003E8800, 0x000AA2A3);  // 000AA29E call 0x003E8800
        return Ret(c);  // 000AA2A3 ret
    }
    if (c.eax == 0x9Au) {  // 000AA2A9 jnz 0x000AA2B2
        Push(c, c.edx);  // 000AA2AB push edx
        CallAt(c, 0x003E8760, 0x000AA2B1);  // 000AA2AC call 0x003E8760
        return Ret(c);  // 000AA2B1 ret
    }
    if (c.eax == 0x9Bu) {  // 000AA2B7 jnz 0x000AA2C0
        Push(c, c.edx);  // 000AA2B9 push edx
        CallAt(c, 0x003E8790, 0x000AA2BF);  // 000AA2BA call 0x003E8790
        return Ret(c);  // 000AA2BF ret
    }
    if (c.eax == 0x9Cu) {  // 000AA2C5 jnz 0x000AA2CE
        Push(c, c.edx);  // 000AA2C7 push edx
        CallAt(c, 0x003E8050, 0x000AA2CD);  // 000AA2C8 call 0x003E8050
        return Ret(c);  // 000AA2CD ret
    }
    if (c.eax == 0x9Du) {  // 000AA2D3 jnz 0x000AA2DC
        Push(c, c.edx);  // 000AA2D5 push edx
        CallAt(c, 0x003E8440, 0x000AA2DB);  // 000AA2D6 call 0x003E8440
        return Ret(c);  // 000AA2DB ret
    }
    if (c.eax == 0x9Eu) {  // 000AA2E1 jnz 0x000AA2EA
        Push(c, c.edx);  // 000AA2E3 push edx
        CallAt(c, 0x003E8820, 0x000AA2E9);  // 000AA2E4 call 0x003E8820
        return Ret(c);  // 000AA2E9 ret
    }
    if (c.eax == 0x9Fu) {  // 000AA2EF jnz 0x000AA2F8
        Push(c, c.edx);  // 000AA2F1 push edx
        CallAt(c, 0x003E84B0, 0x000AA2F7);  // 000AA2F2 call 0x003E84B0
        return Ret(c);  // 000AA2F7 ret
    }
    if (c.eax == 0xA0u) {  // 000AA2FD jnz 0x000AA306
        Push(c, c.edx);  // 000AA2FF push edx
        CallAt(c, 0x003E8530, 0x000AA305);  // 000AA300 call 0x003E8530
        return Ret(c);  // 000AA305 ret
    }
    if (c.eax == 0xA1u) {  // 000AA30B jnz 0x000AA314
        Push(c, c.edx);  // 000AA30D push edx
        CallAt(c, 0x003E8570, 0x000AA313);  // 000AA30E call 0x003E8570
        return Ret(c);  // 000AA313 ret
    }
    if (c.eax == 0xA2u) {  // 000AA319 jnz 0x000AA322
        Push(c, c.edx);  // 000AA31B push edx
        CallAt(c, 0x003E85E0, 0x000AA321);  // 000AA31C call 0x003E85E0
        return Ret(c);  // 000AA321 ret
    }
    if (c.eax == 0xA3u) {  // 000AA327 jnz 0x000AA330
        Push(c, c.edx);  // 000AA329 push edx
        CallAt(c, 0x003E8650, 0x000AA32F);  // 000AA32A call 0x003E8650
        return Ret(c);  // 000AA32F ret
    }
    if (c.eax == 0xA4u) {  // 000AA335 jnz 0x000AA33E
        Push(c, c.edx);  // 000AA337 push edx
        CallAt(c, 0x003E8670, 0x000AA33D);  // 000AA338 call 0x003E8670
        return Ret(c);  // 000AA33D ret
    }
    if (c.eax == 0xA5u) {  // 000AA343 jnz 0x000AA34B
        Push(c, c.edx);  // 000AA345 push edx
        CallAt(c, 0x003E8690, 0x000AA34B);  // 000AA346 call 0x003E8690
    }
    return Ret(c);  // 000AA34B ret
}

// SetRenderState_000AAC90 (000AAC90): (eax the state, edx its value) one of the copies of D3DDevice_SetRenderState (00047F30) in the shader code
void SetRenderState_000AAC90(X86Context& c) {
    if (int32_t(c.eax) < int32_t(0x5Cu)) {  // 000AAC93 jnl 0x000AACA1
        c.ecx = R32(c.eax * 4 + 0x831610u);  // 000AAC95 mov ecx, [eax*4+0x831610]
        return Jump(c, 0x003E89F0);  // 000AAC9C jmp 0x003E89F0
    }
    if (int32_t(c.eax) < int32_t(0x88u)) {  // 000AACA6 jnl 0x000AACBD
        c.ecx = R32(c.eax * 4 + 0x8313E0u);  // 000AACA8 mov ecx, [eax*4+0x8313E0]
        W32(0x3F8320u, R32(0x3F8320u) | c.ecx);  // 000AACAF or [0x003F8320], ecx
        W32(c.eax * 4 + 0x3F8328u, c.edx);  // 000AACB5 mov [eax*4+0x3F8328], edx
        return Ret(c);  // 000AACBC ret
    }
    if (c.eax != 0x88u) goto loc_000AACC6;  // jnz 0x000AACC6
    Push(c, c.edx);  // 000AACBF push edx
    CallAt(c, 0x003E89C0, 0x000AACC5);  // 000AACC0 call 0x003E89C0
    return Ret(c);  // 000AACC5 ret
loc_000AACC6:
    if (c.eax == 0x89u) {  // 000AACCB jnz 0x000AACD4
        Push(c, c.edx);  // 000AACCD push edx
        CallAt(c, 0x003E8970, 0x000AACD3);  // 000AACCE call 0x003E8970
        return Ret(c);  // 000AACD3 ret
    }
    if (c.eax == 0x8Au) {  // 000AACD9 jnz 0x000AACE2
        Push(c, c.edx);  // 000AACDB push edx
        CallAt(c, 0x003E8090, 0x000AACE1);  // 000AACDC call 0x003E8090
        return Ret(c);  // 000AACE1 ret
    }
    if (c.eax == 0x8Bu) {  // 000AACE7 jnz 0x000AACF0
        Push(c, c.edx);  // 000AACE9 push edx
        CallAt(c, 0x003E88A0, 0x000AACEF);  // 000AACEA call 0x003E88A0
        return Ret(c);  // 000AACEF ret
    }
    if (c.eax == 0x8Cu) {  // 000AACF5 jnz 0x000AACFE
        Push(c, c.edx);  // 000AACF7 push edx
        CallAt(c, 0x003E88F0, 0x000AACFD);  // 000AACF8 call 0x003E88F0
        return Ret(c);  // 000AACFD ret
    }
    if (c.eax == 0x8Du) {  // 000AAD03 jnz 0x000AAD0C
        Push(c, c.edx);  // 000AAD05 push edx
        CallAt(c, 0x003E8910, 0x000AAD0B);  // 000AAD06 call 0x003E8910
        return Ret(c);  // 000AAD0B ret
    }
    if (c.eax == 0x8Eu) {  // 000AAD11 jnz 0x000AAD1A
        Push(c, c.edx);  // 000AAD13 push edx
        CallAt(c, 0x003E81C0, 0x000AAD19);  // 000AAD14 call 0x003E81C0
        return Ret(c);  // 000AAD19 ret
    }
    if (c.eax == 0x8Fu) {  // 000AAD1F jnz 0x000AAD28
        Push(c, c.edx);  // 000AAD21 push edx
        CallAt(c, 0x003E8210, 0x000AAD27);  // 000AAD22 call 0x003E8210
        return Ret(c);  // 000AAD27 ret
    }
    if (c.eax == 0x90u) {  // 000AAD2D jnz 0x000AAD36
        Push(c, c.edx);  // 000AAD2F push edx
        CallAt(c, 0x003E82B0, 0x000AAD35);  // 000AAD30 call 0x003E82B0
        return Ret(c);  // 000AAD35 ret
    }
    if (c.eax == 0x91u) {  // 000AAD3B jnz 0x000AAD44
        Push(c, c.edx);  // 000AAD3D push edx
        CallAt(c, 0x003E8360, 0x000AAD43);  // 000AAD3E call 0x003E8360
        return Ret(c);  // 000AAD43 ret
    }
    if (c.eax == 0x93u) {  // 000AAD49 jnz 0x000AAD52
        Push(c, c.edx);  // 000AAD4B push edx
        CallAt(c, 0x003E80F0, 0x000AAD51);  // 000AAD4C call 0x003E80F0
        return Ret(c);  // 000AAD51 ret
    }
    if (c.eax == 0x92u) {  // 000AAD57 jnz 0x000AAD60
        Push(c, c.edx);  // 000AAD59 push edx
        CallAt(c, 0x003E8170, 0x000AAD5F);  // 000AAD5A call 0x003E8170
        return Ret(c);  // 000AAD5F ret
    }
    if (c.eax == 0x94u) {  // 000AAD65 jnz 0x000AAD6E
        Push(c, c.edx);  // 000AAD67 push edx
        CallAt(c, 0x003E83E0, 0x000AAD6D);  // 000AAD68 call 0x003E83E0
        return Ret(c);  // 000AAD6D ret
    }
    if (c.eax == 0x95u) {  // 000AAD73 jnz 0x000AAD7C
        Push(c, c.edx);  // 000AAD75 push edx
        CallAt(c, 0x003E86B0, 0x000AAD7B);  // 000AAD76 call 0x003E86B0
        return Ret(c);  // 000AAD7B ret
    }
    if (c.eax == 0x96u) {  // 000AAD81 jnz 0x000AAD8A
        Push(c, c.edx);  // 000AAD83 push edx
        CallAt(c, 0x003E8840, 0x000AAD89);  // 000AAD84 call 0x003E8840
        return Ret(c);  // 000AAD89 ret
    }
    if (c.eax == 0x97u) {  // 000AAD8F jnz 0x000AAD98
        Push(c, c.edx);  // 000AAD91 push edx
        CallAt(c, 0x003E8010, 0x000AAD97);  // 000AAD92 call 0x003E8010
        return Ret(c);  // 000AAD97 ret
    }
    if (c.eax == 0x98u) {  // 000AAD9D jnz 0x000AADA6
        Push(c, c.edx);  // 000AAD9F push edx
        CallAt(c, 0x003E87C0, 0x000AADA5);  // 000AADA0 call 0x003E87C0
        return Ret(c);  // 000AADA5 ret
    }
    if (c.eax == 0x99u) {  // 000AADAB jnz 0x000AADB4
        Push(c, c.edx);  // 000AADAD push edx
        CallAt(c, 0x003E8800, 0x000AADB3);  // 000AADAE call 0x003E8800
        return Ret(c);  // 000AADB3 ret
    }
    if (c.eax == 0x9Au) {  // 000AADB9 jnz 0x000AADC2
        Push(c, c.edx);  // 000AADBB push edx
        CallAt(c, 0x003E8760, 0x000AADC1);  // 000AADBC call 0x003E8760
        return Ret(c);  // 000AADC1 ret
    }
    if (c.eax == 0x9Bu) {  // 000AADC7 jnz 0x000AADD0
        Push(c, c.edx);  // 000AADC9 push edx
        CallAt(c, 0x003E8790, 0x000AADCF);  // 000AADCA call 0x003E8790
        return Ret(c);  // 000AADCF ret
    }
    if (c.eax == 0x9Cu) {  // 000AADD5 jnz 0x000AADDE
        Push(c, c.edx);  // 000AADD7 push edx
        CallAt(c, 0x003E8050, 0x000AADDD);  // 000AADD8 call 0x003E8050
        return Ret(c);  // 000AADDD ret
    }
    if (c.eax == 0x9Du) {  // 000AADE3 jnz 0x000AADEC
        Push(c, c.edx);  // 000AADE5 push edx
        CallAt(c, 0x003E8440, 0x000AADEB);  // 000AADE6 call 0x003E8440
        return Ret(c);  // 000AADEB ret
    }
    if (c.eax == 0x9Eu) {  // 000AADF1 jnz 0x000AADFA
        Push(c, c.edx);  // 000AADF3 push edx
        CallAt(c, 0x003E8820, 0x000AADF9);  // 000AADF4 call 0x003E8820
        return Ret(c);  // 000AADF9 ret
    }
    if (c.eax == 0x9Fu) {  // 000AADFF jnz 0x000AAE08
        Push(c, c.edx);  // 000AAE01 push edx
        CallAt(c, 0x003E84B0, 0x000AAE07);  // 000AAE02 call 0x003E84B0
        return Ret(c);  // 000AAE07 ret
    }
    if (c.eax == 0xA0u) {  // 000AAE0D jnz 0x000AAE16
        Push(c, c.edx);  // 000AAE0F push edx
        CallAt(c, 0x003E8530, 0x000AAE15);  // 000AAE10 call 0x003E8530
        return Ret(c);  // 000AAE15 ret
    }
    if (c.eax == 0xA1u) {  // 000AAE1B jnz 0x000AAE24
        Push(c, c.edx);  // 000AAE1D push edx
        CallAt(c, 0x003E8570, 0x000AAE23);  // 000AAE1E call 0x003E8570
        return Ret(c);  // 000AAE23 ret
    }
    if (c.eax == 0xA2u) {  // 000AAE29 jnz 0x000AAE32
        Push(c, c.edx);  // 000AAE2B push edx
        CallAt(c, 0x003E85E0, 0x000AAE31);  // 000AAE2C call 0x003E85E0
        return Ret(c);  // 000AAE31 ret
    }
    if (c.eax == 0xA3u) {  // 000AAE37 jnz 0x000AAE40
        Push(c, c.edx);  // 000AAE39 push edx
        CallAt(c, 0x003E8650, 0x000AAE3F);  // 000AAE3A call 0x003E8650
        return Ret(c);  // 000AAE3F ret
    }
    if (c.eax == 0xA4u) {  // 000AAE45 jnz 0x000AAE4E
        Push(c, c.edx);  // 000AAE47 push edx
        CallAt(c, 0x003E8670, 0x000AAE4D);  // 000AAE48 call 0x003E8670
        return Ret(c);  // 000AAE4D ret
    }
    if (c.eax == 0xA5u) {  // 000AAE53 jnz 0x000AAE5B
        Push(c, c.edx);  // 000AAE55 push edx
        CallAt(c, 0x003E8690, 0x000AAE5B);  // 000AAE56 call 0x003E8690
    }
    return Ret(c);  // 000AAE5B ret
}

// SetRenderState_000AB6F0 (000AB6F0): (eax the state, edx its value) one of the copies of D3DDevice_SetRenderState (00047F30) in the shader code
void SetRenderState_000AB6F0(X86Context& c) {
    if (int32_t(c.eax) < int32_t(0x5Cu)) {  // 000AB6F3 jnl 0x000AB701
        c.ecx = R32(c.eax * 4 + 0x831610u);  // 000AB6F5 mov ecx, [eax*4+0x831610]
        return Jump(c, 0x003E89F0);  // 000AB6FC jmp 0x003E89F0
    }
    if (int32_t(c.eax) < int32_t(0x88u)) {  // 000AB706 jnl 0x000AB71D
        c.ecx = R32(c.eax * 4 + 0x8313E0u);  // 000AB708 mov ecx, [eax*4+0x8313E0]
        W32(0x3F8320u, R32(0x3F8320u) | c.ecx);  // 000AB70F or [0x003F8320], ecx
        W32(c.eax * 4 + 0x3F8328u, c.edx);  // 000AB715 mov [eax*4+0x3F8328], edx
        return Ret(c);  // 000AB71C ret
    }
    if (c.eax != 0x88u) goto loc_000AB726;  // jnz 0x000AB726
    Push(c, c.edx);  // 000AB71F push edx
    CallAt(c, 0x003E89C0, 0x000AB725);  // 000AB720 call 0x003E89C0
    return Ret(c);  // 000AB725 ret
loc_000AB726:
    if (c.eax == 0x89u) {  // 000AB72B jnz 0x000AB734
        Push(c, c.edx);  // 000AB72D push edx
        CallAt(c, 0x003E8970, 0x000AB733);  // 000AB72E call 0x003E8970
        return Ret(c);  // 000AB733 ret
    }
    if (c.eax == 0x8Au) {  // 000AB739 jnz 0x000AB742
        Push(c, c.edx);  // 000AB73B push edx
        CallAt(c, 0x003E8090, 0x000AB741);  // 000AB73C call 0x003E8090
        return Ret(c);  // 000AB741 ret
    }
    if (c.eax == 0x8Bu) {  // 000AB747 jnz 0x000AB750
        Push(c, c.edx);  // 000AB749 push edx
        CallAt(c, 0x003E88A0, 0x000AB74F);  // 000AB74A call 0x003E88A0
        return Ret(c);  // 000AB74F ret
    }
    if (c.eax == 0x8Cu) {  // 000AB755 jnz 0x000AB75E
        Push(c, c.edx);  // 000AB757 push edx
        CallAt(c, 0x003E88F0, 0x000AB75D);  // 000AB758 call 0x003E88F0
        return Ret(c);  // 000AB75D ret
    }
    if (c.eax == 0x8Du) {  // 000AB763 jnz 0x000AB76C
        Push(c, c.edx);  // 000AB765 push edx
        CallAt(c, 0x003E8910, 0x000AB76B);  // 000AB766 call 0x003E8910
        return Ret(c);  // 000AB76B ret
    }
    if (c.eax == 0x8Eu) {  // 000AB771 jnz 0x000AB77A
        Push(c, c.edx);  // 000AB773 push edx
        CallAt(c, 0x003E81C0, 0x000AB779);  // 000AB774 call 0x003E81C0
        return Ret(c);  // 000AB779 ret
    }
    if (c.eax == 0x8Fu) {  // 000AB77F jnz 0x000AB788
        Push(c, c.edx);  // 000AB781 push edx
        CallAt(c, 0x003E8210, 0x000AB787);  // 000AB782 call 0x003E8210
        return Ret(c);  // 000AB787 ret
    }
    if (c.eax == 0x90u) {  // 000AB78D jnz 0x000AB796
        Push(c, c.edx);  // 000AB78F push edx
        CallAt(c, 0x003E82B0, 0x000AB795);  // 000AB790 call 0x003E82B0
        return Ret(c);  // 000AB795 ret
    }
    if (c.eax == 0x91u) {  // 000AB79B jnz 0x000AB7A4
        Push(c, c.edx);  // 000AB79D push edx
        CallAt(c, 0x003E8360, 0x000AB7A3);  // 000AB79E call 0x003E8360
        return Ret(c);  // 000AB7A3 ret
    }
    if (c.eax == 0x93u) {  // 000AB7A9 jnz 0x000AB7B2
        Push(c, c.edx);  // 000AB7AB push edx
        CallAt(c, 0x003E80F0, 0x000AB7B1);  // 000AB7AC call 0x003E80F0
        return Ret(c);  // 000AB7B1 ret
    }
    if (c.eax == 0x92u) {  // 000AB7B7 jnz 0x000AB7C0
        Push(c, c.edx);  // 000AB7B9 push edx
        CallAt(c, 0x003E8170, 0x000AB7BF);  // 000AB7BA call 0x003E8170
        return Ret(c);  // 000AB7BF ret
    }
    if (c.eax == 0x94u) {  // 000AB7C5 jnz 0x000AB7CE
        Push(c, c.edx);  // 000AB7C7 push edx
        CallAt(c, 0x003E83E0, 0x000AB7CD);  // 000AB7C8 call 0x003E83E0
        return Ret(c);  // 000AB7CD ret
    }
    if (c.eax == 0x95u) {  // 000AB7D3 jnz 0x000AB7DC
        Push(c, c.edx);  // 000AB7D5 push edx
        CallAt(c, 0x003E86B0, 0x000AB7DB);  // 000AB7D6 call 0x003E86B0
        return Ret(c);  // 000AB7DB ret
    }
    if (c.eax == 0x96u) {  // 000AB7E1 jnz 0x000AB7EA
        Push(c, c.edx);  // 000AB7E3 push edx
        CallAt(c, 0x003E8840, 0x000AB7E9);  // 000AB7E4 call 0x003E8840
        return Ret(c);  // 000AB7E9 ret
    }
    if (c.eax == 0x97u) {  // 000AB7EF jnz 0x000AB7F8
        Push(c, c.edx);  // 000AB7F1 push edx
        CallAt(c, 0x003E8010, 0x000AB7F7);  // 000AB7F2 call 0x003E8010
        return Ret(c);  // 000AB7F7 ret
    }
    if (c.eax == 0x98u) {  // 000AB7FD jnz 0x000AB806
        Push(c, c.edx);  // 000AB7FF push edx
        CallAt(c, 0x003E87C0, 0x000AB805);  // 000AB800 call 0x003E87C0
        return Ret(c);  // 000AB805 ret
    }
    if (c.eax == 0x99u) {  // 000AB80B jnz 0x000AB814
        Push(c, c.edx);  // 000AB80D push edx
        CallAt(c, 0x003E8800, 0x000AB813);  // 000AB80E call 0x003E8800
        return Ret(c);  // 000AB813 ret
    }
    if (c.eax == 0x9Au) {  // 000AB819 jnz 0x000AB822
        Push(c, c.edx);  // 000AB81B push edx
        CallAt(c, 0x003E8760, 0x000AB821);  // 000AB81C call 0x003E8760
        return Ret(c);  // 000AB821 ret
    }
    if (c.eax == 0x9Bu) {  // 000AB827 jnz 0x000AB830
        Push(c, c.edx);  // 000AB829 push edx
        CallAt(c, 0x003E8790, 0x000AB82F);  // 000AB82A call 0x003E8790
        return Ret(c);  // 000AB82F ret
    }
    if (c.eax == 0x9Cu) {  // 000AB835 jnz 0x000AB83E
        Push(c, c.edx);  // 000AB837 push edx
        CallAt(c, 0x003E8050, 0x000AB83D);  // 000AB838 call 0x003E8050
        return Ret(c);  // 000AB83D ret
    }
    if (c.eax == 0x9Du) {  // 000AB843 jnz 0x000AB84C
        Push(c, c.edx);  // 000AB845 push edx
        CallAt(c, 0x003E8440, 0x000AB84B);  // 000AB846 call 0x003E8440
        return Ret(c);  // 000AB84B ret
    }
    if (c.eax == 0x9Eu) {  // 000AB851 jnz 0x000AB85A
        Push(c, c.edx);  // 000AB853 push edx
        CallAt(c, 0x003E8820, 0x000AB859);  // 000AB854 call 0x003E8820
        return Ret(c);  // 000AB859 ret
    }
    if (c.eax == 0x9Fu) {  // 000AB85F jnz 0x000AB868
        Push(c, c.edx);  // 000AB861 push edx
        CallAt(c, 0x003E84B0, 0x000AB867);  // 000AB862 call 0x003E84B0
        return Ret(c);  // 000AB867 ret
    }
    if (c.eax == 0xA0u) {  // 000AB86D jnz 0x000AB876
        Push(c, c.edx);  // 000AB86F push edx
        CallAt(c, 0x003E8530, 0x000AB875);  // 000AB870 call 0x003E8530
        return Ret(c);  // 000AB875 ret
    }
    if (c.eax == 0xA1u) {  // 000AB87B jnz 0x000AB884
        Push(c, c.edx);  // 000AB87D push edx
        CallAt(c, 0x003E8570, 0x000AB883);  // 000AB87E call 0x003E8570
        return Ret(c);  // 000AB883 ret
    }
    if (c.eax == 0xA2u) {  // 000AB889 jnz 0x000AB892
        Push(c, c.edx);  // 000AB88B push edx
        CallAt(c, 0x003E85E0, 0x000AB891);  // 000AB88C call 0x003E85E0
        return Ret(c);  // 000AB891 ret
    }
    if (c.eax == 0xA3u) {  // 000AB897 jnz 0x000AB8A0
        Push(c, c.edx);  // 000AB899 push edx
        CallAt(c, 0x003E8650, 0x000AB89F);  // 000AB89A call 0x003E8650
        return Ret(c);  // 000AB89F ret
    }
    if (c.eax == 0xA4u) {  // 000AB8A5 jnz 0x000AB8AE
        Push(c, c.edx);  // 000AB8A7 push edx
        CallAt(c, 0x003E8670, 0x000AB8AD);  // 000AB8A8 call 0x003E8670
        return Ret(c);  // 000AB8AD ret
    }
    if (c.eax == 0xA5u) {  // 000AB8B3 jnz 0x000AB8BB
        Push(c, c.edx);  // 000AB8B5 push edx
        CallAt(c, 0x003E8690, 0x000AB8BB);  // 000AB8B6 call 0x003E8690
    }
    return Ret(c);  // 000AB8BB ret
}

// SetRenderState_000AC1B0 (000AC1B0): (eax the state, edx its value) one of the copies of D3DDevice_SetRenderState (00047F30) in the shader code
void SetRenderState_000AC1B0(X86Context& c) {
    if (int32_t(c.eax) < int32_t(0x5Cu)) {  // 000AC1B3 jnl 0x000AC1C1
        c.ecx = R32(c.eax * 4 + 0x831610u);  // 000AC1B5 mov ecx, [eax*4+0x831610]
        return Jump(c, 0x003E89F0);  // 000AC1BC jmp 0x003E89F0
    }
    if (int32_t(c.eax) < int32_t(0x88u)) {  // 000AC1C6 jnl 0x000AC1DD
        c.ecx = R32(c.eax * 4 + 0x8313E0u);  // 000AC1C8 mov ecx, [eax*4+0x8313E0]
        W32(0x3F8320u, R32(0x3F8320u) | c.ecx);  // 000AC1CF or [0x003F8320], ecx
        W32(c.eax * 4 + 0x3F8328u, c.edx);  // 000AC1D5 mov [eax*4+0x3F8328], edx
        return Ret(c);  // 000AC1DC ret
    }
    if (c.eax != 0x88u) goto loc_000AC1E6;  // jnz 0x000AC1E6
    Push(c, c.edx);  // 000AC1DF push edx
    CallAt(c, 0x003E89C0, 0x000AC1E5);  // 000AC1E0 call 0x003E89C0
    return Ret(c);  // 000AC1E5 ret
loc_000AC1E6:
    if (c.eax == 0x89u) {  // 000AC1EB jnz 0x000AC1F4
        Push(c, c.edx);  // 000AC1ED push edx
        CallAt(c, 0x003E8970, 0x000AC1F3);  // 000AC1EE call 0x003E8970
        return Ret(c);  // 000AC1F3 ret
    }
    if (c.eax == 0x8Au) {  // 000AC1F9 jnz 0x000AC202
        Push(c, c.edx);  // 000AC1FB push edx
        CallAt(c, 0x003E8090, 0x000AC201);  // 000AC1FC call 0x003E8090
        return Ret(c);  // 000AC201 ret
    }
    if (c.eax == 0x8Bu) {  // 000AC207 jnz 0x000AC210
        Push(c, c.edx);  // 000AC209 push edx
        CallAt(c, 0x003E88A0, 0x000AC20F);  // 000AC20A call 0x003E88A0
        return Ret(c);  // 000AC20F ret
    }
    if (c.eax == 0x8Cu) {  // 000AC215 jnz 0x000AC21E
        Push(c, c.edx);  // 000AC217 push edx
        CallAt(c, 0x003E88F0, 0x000AC21D);  // 000AC218 call 0x003E88F0
        return Ret(c);  // 000AC21D ret
    }
    if (c.eax == 0x8Du) {  // 000AC223 jnz 0x000AC22C
        Push(c, c.edx);  // 000AC225 push edx
        CallAt(c, 0x003E8910, 0x000AC22B);  // 000AC226 call 0x003E8910
        return Ret(c);  // 000AC22B ret
    }
    if (c.eax == 0x8Eu) {  // 000AC231 jnz 0x000AC23A
        Push(c, c.edx);  // 000AC233 push edx
        CallAt(c, 0x003E81C0, 0x000AC239);  // 000AC234 call 0x003E81C0
        return Ret(c);  // 000AC239 ret
    }
    if (c.eax == 0x8Fu) {  // 000AC23F jnz 0x000AC248
        Push(c, c.edx);  // 000AC241 push edx
        CallAt(c, 0x003E8210, 0x000AC247);  // 000AC242 call 0x003E8210
        return Ret(c);  // 000AC247 ret
    }
    if (c.eax == 0x90u) {  // 000AC24D jnz 0x000AC256
        Push(c, c.edx);  // 000AC24F push edx
        CallAt(c, 0x003E82B0, 0x000AC255);  // 000AC250 call 0x003E82B0
        return Ret(c);  // 000AC255 ret
    }
    if (c.eax == 0x91u) {  // 000AC25B jnz 0x000AC264
        Push(c, c.edx);  // 000AC25D push edx
        CallAt(c, 0x003E8360, 0x000AC263);  // 000AC25E call 0x003E8360
        return Ret(c);  // 000AC263 ret
    }
    if (c.eax == 0x93u) {  // 000AC269 jnz 0x000AC272
        Push(c, c.edx);  // 000AC26B push edx
        CallAt(c, 0x003E80F0, 0x000AC271);  // 000AC26C call 0x003E80F0
        return Ret(c);  // 000AC271 ret
    }
    if (c.eax == 0x92u) {  // 000AC277 jnz 0x000AC280
        Push(c, c.edx);  // 000AC279 push edx
        CallAt(c, 0x003E8170, 0x000AC27F);  // 000AC27A call 0x003E8170
        return Ret(c);  // 000AC27F ret
    }
    if (c.eax == 0x94u) {  // 000AC285 jnz 0x000AC28E
        Push(c, c.edx);  // 000AC287 push edx
        CallAt(c, 0x003E83E0, 0x000AC28D);  // 000AC288 call 0x003E83E0
        return Ret(c);  // 000AC28D ret
    }
    if (c.eax == 0x95u) {  // 000AC293 jnz 0x000AC29C
        Push(c, c.edx);  // 000AC295 push edx
        CallAt(c, 0x003E86B0, 0x000AC29B);  // 000AC296 call 0x003E86B0
        return Ret(c);  // 000AC29B ret
    }
    if (c.eax == 0x96u) {  // 000AC2A1 jnz 0x000AC2AA
        Push(c, c.edx);  // 000AC2A3 push edx
        CallAt(c, 0x003E8840, 0x000AC2A9);  // 000AC2A4 call 0x003E8840
        return Ret(c);  // 000AC2A9 ret
    }
    if (c.eax == 0x97u) {  // 000AC2AF jnz 0x000AC2B8
        Push(c, c.edx);  // 000AC2B1 push edx
        CallAt(c, 0x003E8010, 0x000AC2B7);  // 000AC2B2 call 0x003E8010
        return Ret(c);  // 000AC2B7 ret
    }
    if (c.eax == 0x98u) {  // 000AC2BD jnz 0x000AC2C6
        Push(c, c.edx);  // 000AC2BF push edx
        CallAt(c, 0x003E87C0, 0x000AC2C5);  // 000AC2C0 call 0x003E87C0
        return Ret(c);  // 000AC2C5 ret
    }
    if (c.eax == 0x99u) {  // 000AC2CB jnz 0x000AC2D4
        Push(c, c.edx);  // 000AC2CD push edx
        CallAt(c, 0x003E8800, 0x000AC2D3);  // 000AC2CE call 0x003E8800
        return Ret(c);  // 000AC2D3 ret
    }
    if (c.eax == 0x9Au) {  // 000AC2D9 jnz 0x000AC2E2
        Push(c, c.edx);  // 000AC2DB push edx
        CallAt(c, 0x003E8760, 0x000AC2E1);  // 000AC2DC call 0x003E8760
        return Ret(c);  // 000AC2E1 ret
    }
    if (c.eax == 0x9Bu) {  // 000AC2E7 jnz 0x000AC2F0
        Push(c, c.edx);  // 000AC2E9 push edx
        CallAt(c, 0x003E8790, 0x000AC2EF);  // 000AC2EA call 0x003E8790
        return Ret(c);  // 000AC2EF ret
    }
    if (c.eax == 0x9Cu) {  // 000AC2F5 jnz 0x000AC2FE
        Push(c, c.edx);  // 000AC2F7 push edx
        CallAt(c, 0x003E8050, 0x000AC2FD);  // 000AC2F8 call 0x003E8050
        return Ret(c);  // 000AC2FD ret
    }
    if (c.eax == 0x9Du) {  // 000AC303 jnz 0x000AC30C
        Push(c, c.edx);  // 000AC305 push edx
        CallAt(c, 0x003E8440, 0x000AC30B);  // 000AC306 call 0x003E8440
        return Ret(c);  // 000AC30B ret
    }
    if (c.eax == 0x9Eu) {  // 000AC311 jnz 0x000AC31A
        Push(c, c.edx);  // 000AC313 push edx
        CallAt(c, 0x003E8820, 0x000AC319);  // 000AC314 call 0x003E8820
        return Ret(c);  // 000AC319 ret
    }
    if (c.eax == 0x9Fu) {  // 000AC31F jnz 0x000AC328
        Push(c, c.edx);  // 000AC321 push edx
        CallAt(c, 0x003E84B0, 0x000AC327);  // 000AC322 call 0x003E84B0
        return Ret(c);  // 000AC327 ret
    }
    if (c.eax == 0xA0u) {  // 000AC32D jnz 0x000AC336
        Push(c, c.edx);  // 000AC32F push edx
        CallAt(c, 0x003E8530, 0x000AC335);  // 000AC330 call 0x003E8530
        return Ret(c);  // 000AC335 ret
    }
    if (c.eax == 0xA1u) {  // 000AC33B jnz 0x000AC344
        Push(c, c.edx);  // 000AC33D push edx
        CallAt(c, 0x003E8570, 0x000AC343);  // 000AC33E call 0x003E8570
        return Ret(c);  // 000AC343 ret
    }
    if (c.eax == 0xA2u) {  // 000AC349 jnz 0x000AC352
        Push(c, c.edx);  // 000AC34B push edx
        CallAt(c, 0x003E85E0, 0x000AC351);  // 000AC34C call 0x003E85E0
        return Ret(c);  // 000AC351 ret
    }
    if (c.eax == 0xA3u) {  // 000AC357 jnz 0x000AC360
        Push(c, c.edx);  // 000AC359 push edx
        CallAt(c, 0x003E8650, 0x000AC35F);  // 000AC35A call 0x003E8650
        return Ret(c);  // 000AC35F ret
    }
    if (c.eax == 0xA4u) {  // 000AC365 jnz 0x000AC36E
        Push(c, c.edx);  // 000AC367 push edx
        CallAt(c, 0x003E8670, 0x000AC36D);  // 000AC368 call 0x003E8670
        return Ret(c);  // 000AC36D ret
    }
    if (c.eax == 0xA5u) {  // 000AC373 jnz 0x000AC37B
        Push(c, c.edx);  // 000AC375 push edx
        CallAt(c, 0x003E8690, 0x000AC37B);  // 000AC376 call 0x003E8690
    }
    return Ret(c);  // 000AC37B ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(0009D330) { decomp::exact::SetRenderState_0009D330(ctx); }
DECOMP_FUNC(000A6440) { decomp::exact::SetRenderState_000A6440(ctx); }
DECOMP_FUNC(000A7730) { decomp::exact::SetRenderState_000A7730(ctx); }
DECOMP_FUNC(000A8190) { decomp::exact::SetRenderState_000A8190(ctx); }
DECOMP_FUNC(000A8BB0) { decomp::exact::SetRenderState_000A8BB0(ctx); }
DECOMP_FUNC(000A96B0) { decomp::exact::SetRenderState_000A96B0(ctx); }
DECOMP_FUNC(000AA180) { decomp::exact::SetRenderState_000AA180(ctx); }
DECOMP_FUNC(000AAC90) { decomp::exact::SetRenderState_000AAC90(ctx); }
DECOMP_FUNC(000AB6F0) { decomp::exact::SetRenderState_000AB6F0(ctx); }
DECOMP_FUNC(000AC1B0) { decomp::exact::SetRenderState_000AC1B0(ctx); }
