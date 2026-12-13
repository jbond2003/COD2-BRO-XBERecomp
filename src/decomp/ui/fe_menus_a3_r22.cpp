// ui / fe_menus, agent 3 round 22: small functions (0x32D370, 0x32D450).
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register (src/decomp/regs.h) from drafts of tools/decomp/draft.py, each reviewed against its
// listing in generated/game. Checked with autotest.py's made-up cases and the play check.
#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp {
namespace {

using namespace decomp::regs;

// FE_PauseMenuOpen (0032D370): the front end's state set to 2, its items set up, sounds resumed and the pause command
// run
void FE_PauseMenuOpen(X86Context& c) {
    c.eax = R32(0x95F8FCu);  // 0032D370 mov eax, [0x0095F8FC]
    c.ecx = R32(c.eax + 0x4u);  // 0032D375 mov ecx, [eax+0x04]
    c.edx = R32(c.ecx + 0x18u);  // 0032D378 mov edx, [ecx+0x18]
    W32(c.edx + 0x58u, 0x2u);  // 0032D37B mov dword ptr [edx+0x58], 0x02
    c.eax = R32(0x95F8FCu);  // 0032D382 mov eax, [0x0095F8FC]
    c.ecx = R32(c.eax + 0x4u);  // 0032D387 mov ecx, [eax+0x04]
    c.edx = R32(c.ecx + 0x18u);  // 0032D38A mov edx, [ecx+0x18]
    c.eax = R32(c.edx + 0x4u);  // 0032D38D mov eax, [edx+0x04]
    c.ecx = R32(c.eax);  // 0032D390 mov ecx, [eax]
    c.edx = R32(c.ecx);  // 0032D392 mov edx, [ecx]
    Push(c, 0x82AD04u);  // 0032D394 push 0x82AD04
    CallAt(c, R32(c.edx + 0x30u), 0x0032D39C);  // 0032D399 call [edx+0x30]
    c.eax = R32(0x95F8FCu);  // 0032D39C mov eax, [0x0095F8FC]
    c.ecx = R32(c.eax + 0x4u);  // 0032D3A1 mov ecx, [eax+0x04]
    c.edx = R32(c.ecx + 0x18u);  // 0032D3A4 mov edx, [ecx+0x18]
    c.eax = R32(c.edx + 0x4u);  // 0032D3A7 mov eax, [edx+0x04]
    c.ecx = R32(c.eax + 0x4u);  // 0032D3AA mov ecx, [eax+0x04]
    c.edx = R32(c.ecx);  // 0032D3AD mov edx, [ecx]
    Push(c, 0x82DFEBu);  // 0032D3AF push 0x82DFEB
    CallAt(c, R32(c.edx + 0x34u), 0x0032D3B7);  // 0032D3B4 call [edx+0x34]
    c.eax = R32(0x95F8FCu);  // 0032D3B7 mov eax, [0x0095F8FC]
    c.ecx = R32(c.eax + 0x4u);  // 0032D3BC mov ecx, [eax+0x04]
    c.edx = R32(c.ecx + 0x18u);  // 0032D3BF mov edx, [ecx+0x18]
    c.eax = R32(c.edx + 0x4u);  // 0032D3C2 mov eax, [edx+0x04]
    c.ecx = R32(c.eax + 0x8u);  // 0032D3C5 mov ecx, [eax+0x08]
    c.edx = R32(c.ecx);  // 0032D3C8 mov edx, [ecx]
    Push(c, 0x82DFEBu);  // 0032D3CA push 0x82DFEB
    CallAt(c, R32(c.edx + 0x34u), 0x0032D3D2);  // 0032D3CF call [edx+0x34]
    c.eax = R32(0x95F8FCu);  // 0032D3D2 mov eax, [0x0095F8FC]
    c.ecx = R32(c.eax + 0x4u);  // 0032D3D7 mov ecx, [eax+0x04]
    c.edx = R32(c.ecx + 0x18u);  // 0032D3DA mov edx, [ecx+0x18]
    c.eax = R32(c.edx + 0x4u);  // 0032D3DD mov eax, [edx+0x04]
    c.ecx = R32(c.eax + 0x8u);  // 0032D3E0 mov ecx, [eax+0x08]
    c.edx = R32(c.ecx);  // 0032D3E3 mov edx, [ecx]
    Push(c, 0x1u);  // 0032D3E5 push 0x01
    CallAt(c, R32(c.edx + 0x20u), 0x0032D3EA);  // 0032D3E7 call [edx+0x20]
    c.eax = R32(0x95F8FCu);  // 0032D3EA mov eax, [0x0095F8FC]
    c.ecx = R32(c.eax + 0x4u);  // 0032D3EF mov ecx, [eax+0x04]
    c.edx = R32(c.ecx + 0x18u);  // 0032D3F2 mov edx, [ecx+0x18]
    c.ecx = R32(c.edx + 0x50u);  // 0032D3F5 mov ecx, [edx+0x50]
    c.eax = R32(c.ecx);  // 0032D3F8 mov eax, [ecx]
    Push(c, 0x0u);  // 0032D3FA push 0x00
    CallAt(c, R32(c.eax + 0x7Cu), 0x0032D3FF);  // 0032D3FC call [eax+0x7C]
    c.ecx = R32(0x95F8FCu);  // 0032D3FF mov ecx, [0x0095F8FC]
    c.edx = R32(c.ecx + 0x4u);  // 0032D405 mov edx, [ecx+0x04]
    c.eax = R32(c.edx + 0x18u);  // 0032D408 mov eax, [edx+0x18]
    c.ecx = R32(c.eax + 0x38u);  // 0032D40B mov ecx, [eax+0x38]
    c.edx = R32(c.ecx);  // 0032D40E mov edx, [ecx]
    Push(c, 0x82DFEBu);  // 0032D410 push 0x82DFEB
    CallAt(c, R32(c.edx + 0x78u), 0x0032D418);  // 0032D415 call [edx+0x78]
    c.eax = R32(0x95F4C4u);  // 0032D418 mov eax, [0x0095F4C4]
    CallAt(c, 0x002B6BA0, 0x0032D422);  // 0032D41D call 0x002B6BA0
    Push(c, 0x1u);  // 0032D422 push 0x01
    Push(c, 0x82E098u);  // 0032D424 push 0x82E098
    Push(c, 0x82CA00u);  // 0032D429 push 0x82CA00
    CallAt(c, 0x0029C030, 0x0032D433);  // 0032D42E call 0x0029C030
    c.esp = c.esp + 0xCu;  // 0032D433 add esp, 0x0C
    c.eax = 0x82ABDCu;  // 0032D436 mov eax, 0x82ABDC
    CallAt(c, 0x002B1EB0, 0x0032D440);  // 0032D43B call 0x002B1EB0
    SetLow8(c.eax, 0x1u);  // 0032D440 mov al, 0x01
    return Ret(c);  // 0032D442 ret
}

// FE_PauseMenuBuild (0032D450): (ecx the screen) the 0x95F470 counters cleared and the pause menu items set up
void FE_PauseMenuBuild(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(0x95F8F0u);  // 0032D450 mov eax, [0x0095F8F0]
    Push(c, c.ebx);  // 0032D455 push ebx
    Push(c, c.esi);  // 0032D456 push esi
    Push(c, c.edi);  // 0032D457 push edi
    c.esi = c.ecx;  // 0032D458 mov esi, ecx
    c.ecx = R32(c.eax + 0x3Cu);  // 0032D45A mov ecx, [eax+0x3C]
    c.ebx = 0u;  // 0032D45D xor ebx, ebx
    c.edi = c.eax;  // 0032D45F mov edi, eax
    c.eax = R32(c.ecx);  // 0032D461 mov eax, [ecx]
    Push(c, 0x82DFEBu);  // 0032D463 push 0x82DFEB
    W32(0x95F470u, c.ebx);  // 0032D468 mov [0x0095F470], ebx
    W32(0x95F474u, c.ebx);  // 0032D46E mov [0x0095F474], ebx
    CallAt(c, R32(c.eax + 0x78u), 0x0032D477);  // 0032D474 call [eax+0x78]
    LoadSS(c, 0, R32(0x83EB34u));  // 0032D477 movss xmm0, dword ptr [0x0083EB34]
    W32(c.edi + 0x60u, c.xmm[0].u[0]);  // 0032D47F movss [edi+0x60], xmm0
    c.ecx = R32(c.esi + 0x48u);  // 0032D484 mov ecx, [esi+0x48]
    W8(c.esi + 0x54u, uint8_t((c.ebx & 0xFF)));  // 0032D487 mov byte ptr [esi+0x54], bl
    c.edx = R32(c.ecx);  // 0032D48A mov edx, [ecx]
    Push(c, 0x82DFEBu);  // 0032D48C push 0x82DFEB
    CallAt(c, R32(c.edx + 0x78u), 0x0032D494);  // 0032D491 call [edx+0x78]
    c.ecx = R32(c.esi + 0x50u);  // 0032D494 mov ecx, [esi+0x50]
    c.eax = R32(c.ecx);  // 0032D497 mov eax, [ecx]
    Push(c, c.ebx);  // 0032D499 push ebx
    CallAt(c, R32(c.eax + 0x7Cu), 0x0032D49D);  // 0032D49A call [eax+0x7C]
    W8(c.esi + 0x5Du, uint8_t((c.ebx & 0xFF)));  // 0032D49D mov byte ptr [esi+0x5D], bl
    c.ebx = R32(0x95F4C4u);  // 0032D4A0 mov ebx, [0x0095F4C4]
    CallAt(c, 0x002C8D60, 0x0032D4AB);  // 0032D4A6 call 0x002C8D60
    c.eax = R32(0x95F5C4u);  // 0032D4AB mov eax, [0x0095F5C4]
    CallAt(c, 0x00298B20, 0x0032D4B5);  // 0032D4B0 call 0x00298B20
    c.eax = R32(c.esi + 0x58u);  // 0032D4B5 mov eax, [esi+0x58]
    c.ebx = 0u;  // 0032D4B8 xor ebx, ebx
    ua = c.eax; ub = 0x2u;
    W8(c.esi + 0x5Cu, uint8_t((c.ebx & 0xFF)));  // 0032D4BD mov byte ptr [esi+0x5C], bl
    if (ua == ub) {  // 0032D4C0 jnz 0x0032D4E6
        c.ecx = R32(c.esi + 0x4u);  // 0032D4C2 mov ecx, [esi+0x04]
        c.ecx = R32(c.ecx);  // 0032D4C5 mov ecx, [ecx]
        c.edx = R32(c.ecx);  // 0032D4C7 mov edx, [ecx]
        Push(c, 0x82AD04u);  // 0032D4C9 push 0x82AD04
        CallAt(c, R32(c.edx + 0x30u), 0x0032D4D1);  // 0032D4CE call [edx+0x30]
        c.eax = R32(c.esi + 0x4u);  // 0032D4D1 mov eax, [esi+0x04]
        c.ecx = R32(c.eax + 0x4u);  // 0032D4D4 mov ecx, [eax+0x04]
        c.edx = R32(c.ecx);  // 0032D4D7 mov edx, [ecx]
        Push(c, 0x82DFEBu);  // 0032D4D9 push 0x82DFEB
        CallAt(c, R32(c.edx + 0x34u), 0x0032D4E1);  // 0032D4DE call [edx+0x34]
        goto loc_0032D5A2;  // 0032D4E1 jmp 0x0032D5A2
    }
    if (c.eax != c.ebx) goto loc_0032D536;  // 0032D4E8 jnz 0x0032D536
    if (uint32_t(R8(c.esi + 0x55u)) == (c.ebx & 0xFF)) goto loc_0032D527;  // 0032D4ED jz 0x0032D527
    c.eax = R32(0x8DCE48u);  // 0032D4EF mov eax, [0x008DCE48]
    c.ecx = R32(0x8DCE44u);  // 0032D4F4 mov ecx, [0x008DCE44]
    c.eax = c.eax + 1u;  // 0032D4FA inc eax
    ua = c.ecx; ub = c.eax;
    W32(0x8DCE48u, c.eax);  // 0032D4FD mov [0x008DCE48], eax
    if (int32_t(ua) >= int32_t(ub)) goto loc_0032D527;  // 0032D502 jnl 0x0032D527
    if (int32_t(c.eax) >= int32_t(0xEu)) {  // 0032D507 jl 0x0032D510
        W8(0x8DCE54u, uint8_t(0x1u));  // 0032D509 mov byte ptr [0x008DCE54], 0x01
    }
    ua = c.eax; ub = 0x2u;
    W32(0x8DCE44u, c.eax);  // 0032D513 mov [0x008DCE44], eax
    if (int32_t(ua) < int32_t(ub)) goto loc_0032D527;  // 0032D518 jl 0x0032D527
    c.ecx = R32(c.esi + 0x48u);  // 0032D51A mov ecx, [esi+0x48]
    c.eax = R32(c.ecx);  // 0032D51D mov eax, [ecx]
    Push(c, 0x82ACECu);  // 0032D51F push 0x82ACEC
    CallAt(c, R32(c.eax + 0x6Cu), 0x0032D527);  // 0032D524 call [eax+0x6C]
loc_0032D527:
    c.ecx = R32(c.esi + 0x4u);  // 0032D527 mov ecx, [esi+0x04]
    W8(c.esi + 0x55u, uint8_t((c.ebx & 0xFF)));  // 0032D52A mov byte ptr [esi+0x55], bl
    c.ecx = R32(c.ecx);  // 0032D52D mov ecx, [ecx]
    Push(c, 0x82ACD4u);  // 0032D52F push 0x82ACD4
    goto loc_0032D58D;  // 0032D534 jmp 0x0032D58D
loc_0032D536:
    c.ecx = R32(c.esi + 0x50u);  // 0032D536 mov ecx, [esi+0x50]
    c.eax = R32(c.ecx);  // 0032D539 mov eax, [ecx]
    Push(c, 0x3F800000u);  // 0032D53B push 0x3F800000
    CallAt(c, R32(c.eax + 0x7Cu), 0x0032D543);  // 0032D540 call [eax+0x7C]
    c.ecx = R32(0x95F4E0u);  // 0032D543 mov ecx, [0x0095F4E0]
    if (uint32_t(R8(c.ecx + 0x390u)) != (c.ebx & 0xFF)) {  // 0032D54F jz 0x0032D583
        c.edx = R32(c.esi + 0x4u);  // 0032D551 mov edx, [esi+0x04]
        c.ecx = R32(c.edx);  // 0032D554 mov ecx, [edx]
        c.eax = R32(c.ecx);  // 0032D556 mov eax, [ecx]
        Push(c, 0x82ACA8u);  // 0032D558 push 0x82ACA8
        CallAt(c, R32(c.eax + 0x30u), 0x0032D560);  // 0032D55D call [eax+0x30]
        c.ecx = R32(c.esi + 0x4u);  // 0032D560 mov ecx, [esi+0x04]
        c.ecx = R32(c.ecx + 0x4u);  // 0032D563 mov ecx, [ecx+0x04]
        c.edx = R32(c.ecx);  // 0032D566 mov edx, [ecx]
        Push(c, 0x82AC90u);  // 0032D568 push 0x82AC90
        CallAt(c, R32(c.edx + 0x30u), 0x0032D570);  // 0032D56D call [edx+0x30]
        c.eax = R32(c.esi + 0x4u);  // 0032D570 mov eax, [esi+0x04]
        c.ecx = R32(c.eax + 0x8u);  // 0032D573 mov ecx, [eax+0x08]
        c.edx = R32(c.ecx);  // 0032D576 mov edx, [ecx]
        Push(c, 0x82ACC8u);  // 0032D578 push 0x82ACC8
        CallAt(c, R32(c.edx + 0x30u), 0x0032D580);  // 0032D57D call [edx+0x30]
        Push(c, c.ebx);  // 0032D580 push ebx
        goto loc_0032D5B4;  // 0032D581 jmp 0x0032D5B4
    }
    c.eax = R32(c.esi + 0x4u);  // 0032D583 mov eax, [esi+0x04]
    c.ecx = R32(c.eax);  // 0032D586 mov ecx, [eax]
    Push(c, 0x82AC80u);  // 0032D588 push 0x82AC80
loc_0032D58D:
    c.edx = R32(c.ecx);  // 0032D58D mov edx, [ecx]
    CallAt(c, R32(c.edx + 0x30u), 0x0032D592);  // 0032D58F call [edx+0x30]
    c.eax = R32(c.esi + 0x4u);  // 0032D592 mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x4u);  // 0032D595 mov ecx, [eax+0x04]
    c.edx = R32(c.ecx);  // 0032D598 mov edx, [ecx]
    Push(c, 0x82ACC8u);  // 0032D59A push 0x82ACC8
    CallAt(c, R32(c.edx + 0x30u), 0x0032D5A2);  // 0032D59F call [edx+0x30]
loc_0032D5A2:
    c.eax = R32(c.esi + 0x4u);  // 0032D5A2 mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x8u);  // 0032D5A5 mov ecx, [eax+0x08]
    c.edx = R32(c.ecx);  // 0032D5A8 mov edx, [ecx]
    Push(c, 0x82DFEBu);  // 0032D5AA push 0x82DFEB
    CallAt(c, R32(c.edx + 0x34u), 0x0032D5B2);  // 0032D5AF call [edx+0x34]
    Push(c, 0x1u);  // 0032D5B2 push 0x01
loc_0032D5B4:
    c.eax = R32(c.esi + 0x4u);  // 0032D5B4 mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x8u);  // 0032D5B7 mov ecx, [eax+0x08]
    c.edx = R32(c.ecx);  // 0032D5BA mov edx, [ecx]
    CallAt(c, R32(c.edx + 0x20u), 0x0032D5BF);  // 0032D5BC call [edx+0x20]
    c.ecx = c.esi;  // 0032D5BF mov ecx, esi
    CallAt(c, 0x00314B20, 0x0032D5C6);  // 0032D5C1 call 0x00314B20
    c.ecx = R32(c.esi + 0x38u);  // 0032D5C6 mov ecx, [esi+0x38]
    c.eax = R32(c.ecx);  // 0032D5C9 mov eax, [ecx]
    Push(c, 0x82AC68u);  // 0032D5CB push 0x82AC68
    CallAt(c, R32(c.eax + 0x6Cu), 0x0032D5D3);  // 0032D5D0 call [eax+0x6C]
    c.edi = Pop(c);  // 0032D5D3 pop edi
    c.esi = Pop(c);  // 0032D5D4 pop esi
    W32(0x8D9D48u, c.ebx);  // 0032D5D5 mov [0x008D9D48], ebx
    c.ebx = Pop(c);  // 0032D5DB pop ebx
    return Ret(c);  // 0032D5DC ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0032D370) { decomp::FE_PauseMenuOpen(ctx); }
DECOMP_FUNC(0032D450) { decomp::FE_PauseMenuBuild(ctx); }
