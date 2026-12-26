// renderer/shaders: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// SetRenderState_000453C0 (000453C0): (eax the state, edx its value) one of the copies of D3DDevice_SetRenderState (00047F30) in the shader code
void SetRenderState_000453C0(X86Context& c) {
    if (int32_t(c.eax) < int32_t(0x5Cu)) {  // 000453C3 jnl 0x000453D1
        c.ecx = R32(c.eax * 4 + 0x831610u);  // 000453C5 mov ecx, [eax*4+0x831610]
        return Jump(c, 0x003E89F0);  // 000453CC jmp 0x003E89F0
    }
    if (int32_t(c.eax) < int32_t(0x88u)) {  // 000453D6 jnl 0x000453ED
        c.ecx = R32(c.eax * 4 + 0x8313E0u);  // 000453D8 mov ecx, [eax*4+0x8313E0]
        W32(0x3F8320u, R32(0x3F8320u) | c.ecx);  // 000453DF or [0x003F8320], ecx
        W32(c.eax * 4 + 0x3F8328u, c.edx);  // 000453E5 mov [eax*4+0x3F8328], edx
        return Ret(c);  // 000453EC ret
    }
    if (c.eax != 0x88u) goto loc_000453F6;  // jnz 0x000453F6
    Push(c, c.edx);  // 000453EF push edx
    CallAt(c, 0x003E89C0, 0x000453F5);  // 000453F0 call 0x003E89C0
    return Ret(c);  // 000453F5 ret
loc_000453F6:
    if (c.eax == 0x89u) {  // 000453FB jnz 0x00045404
        Push(c, c.edx);  // 000453FD push edx
        CallAt(c, 0x003E8970, 0x00045403);  // 000453FE call 0x003E8970
        return Ret(c);  // 00045403 ret
    }
    if (c.eax == 0x8Au) {  // 00045409 jnz 0x00045412
        Push(c, c.edx);  // 0004540B push edx
        CallAt(c, 0x003E8090, 0x00045411);  // 0004540C call 0x003E8090
        return Ret(c);  // 00045411 ret
    }
    if (c.eax == 0x8Bu) {  // 00045417 jnz 0x00045420
        Push(c, c.edx);  // 00045419 push edx
        CallAt(c, 0x003E88A0, 0x0004541F);  // 0004541A call 0x003E88A0
        return Ret(c);  // 0004541F ret
    }
    if (c.eax == 0x8Cu) {  // 00045425 jnz 0x0004542E
        Push(c, c.edx);  // 00045427 push edx
        CallAt(c, 0x003E88F0, 0x0004542D);  // 00045428 call 0x003E88F0
        return Ret(c);  // 0004542D ret
    }
    if (c.eax == 0x8Du) {  // 00045433 jnz 0x0004543C
        Push(c, c.edx);  // 00045435 push edx
        CallAt(c, 0x003E8910, 0x0004543B);  // 00045436 call 0x003E8910
        return Ret(c);  // 0004543B ret
    }
    if (c.eax == 0x8Eu) {  // 00045441 jnz 0x0004544A
        Push(c, c.edx);  // 00045443 push edx
        CallAt(c, 0x003E81C0, 0x00045449);  // 00045444 call 0x003E81C0
        return Ret(c);  // 00045449 ret
    }
    if (c.eax == 0x8Fu) {  // 0004544F jnz 0x00045458
        Push(c, c.edx);  // 00045451 push edx
        CallAt(c, 0x003E8210, 0x00045457);  // 00045452 call 0x003E8210
        return Ret(c);  // 00045457 ret
    }
    if (c.eax == 0x90u) {  // 0004545D jnz 0x00045466
        Push(c, c.edx);  // 0004545F push edx
        CallAt(c, 0x003E82B0, 0x00045465);  // 00045460 call 0x003E82B0
        return Ret(c);  // 00045465 ret
    }
    if (c.eax == 0x91u) {  // 0004546B jnz 0x00045474
        Push(c, c.edx);  // 0004546D push edx
        CallAt(c, 0x003E8360, 0x00045473);  // 0004546E call 0x003E8360
        return Ret(c);  // 00045473 ret
    }
    if (c.eax == 0x93u) {  // 00045479 jnz 0x00045482
        Push(c, c.edx);  // 0004547B push edx
        CallAt(c, 0x003E80F0, 0x00045481);  // 0004547C call 0x003E80F0
        return Ret(c);  // 00045481 ret
    }
    if (c.eax == 0x92u) {  // 00045487 jnz 0x00045490
        Push(c, c.edx);  // 00045489 push edx
        CallAt(c, 0x003E8170, 0x0004548F);  // 0004548A call 0x003E8170
        return Ret(c);  // 0004548F ret
    }
    if (c.eax == 0x94u) {  // 00045495 jnz 0x0004549E
        Push(c, c.edx);  // 00045497 push edx
        CallAt(c, 0x003E83E0, 0x0004549D);  // 00045498 call 0x003E83E0
        return Ret(c);  // 0004549D ret
    }
    if (c.eax == 0x95u) {  // 000454A3 jnz 0x000454AC
        Push(c, c.edx);  // 000454A5 push edx
        CallAt(c, 0x003E86B0, 0x000454AB);  // 000454A6 call 0x003E86B0
        return Ret(c);  // 000454AB ret
    }
    if (c.eax == 0x96u) {  // 000454B1 jnz 0x000454BA
        Push(c, c.edx);  // 000454B3 push edx
        CallAt(c, 0x003E8840, 0x000454B9);  // 000454B4 call 0x003E8840
        return Ret(c);  // 000454B9 ret
    }
    if (c.eax == 0x97u) {  // 000454BF jnz 0x000454C8
        Push(c, c.edx);  // 000454C1 push edx
        CallAt(c, 0x003E8010, 0x000454C7);  // 000454C2 call 0x003E8010
        return Ret(c);  // 000454C7 ret
    }
    if (c.eax == 0x98u) {  // 000454CD jnz 0x000454D6
        Push(c, c.edx);  // 000454CF push edx
        CallAt(c, 0x003E87C0, 0x000454D5);  // 000454D0 call 0x003E87C0
        return Ret(c);  // 000454D5 ret
    }
    if (c.eax == 0x99u) {  // 000454DB jnz 0x000454E4
        Push(c, c.edx);  // 000454DD push edx
        CallAt(c, 0x003E8800, 0x000454E3);  // 000454DE call 0x003E8800
        return Ret(c);  // 000454E3 ret
    }
    if (c.eax == 0x9Au) {  // 000454E9 jnz 0x000454F2
        Push(c, c.edx);  // 000454EB push edx
        CallAt(c, 0x003E8760, 0x000454F1);  // 000454EC call 0x003E8760
        return Ret(c);  // 000454F1 ret
    }
    if (c.eax == 0x9Bu) {  // 000454F7 jnz 0x00045500
        Push(c, c.edx);  // 000454F9 push edx
        CallAt(c, 0x003E8790, 0x000454FF);  // 000454FA call 0x003E8790
        return Ret(c);  // 000454FF ret
    }
    if (c.eax == 0x9Cu) {  // 00045505 jnz 0x0004550E
        Push(c, c.edx);  // 00045507 push edx
        CallAt(c, 0x003E8050, 0x0004550D);  // 00045508 call 0x003E8050
        return Ret(c);  // 0004550D ret
    }
    if (c.eax == 0x9Du) {  // 00045513 jnz 0x0004551C
        Push(c, c.edx);  // 00045515 push edx
        CallAt(c, 0x003E8440, 0x0004551B);  // 00045516 call 0x003E8440
        return Ret(c);  // 0004551B ret
    }
    if (c.eax == 0x9Eu) {  // 00045521 jnz 0x0004552A
        Push(c, c.edx);  // 00045523 push edx
        CallAt(c, 0x003E8820, 0x00045529);  // 00045524 call 0x003E8820
        return Ret(c);  // 00045529 ret
    }
    if (c.eax == 0x9Fu) {  // 0004552F jnz 0x00045538
        Push(c, c.edx);  // 00045531 push edx
        CallAt(c, 0x003E84B0, 0x00045537);  // 00045532 call 0x003E84B0
        return Ret(c);  // 00045537 ret
    }
    if (c.eax == 0xA0u) {  // 0004553D jnz 0x00045546
        Push(c, c.edx);  // 0004553F push edx
        CallAt(c, 0x003E8530, 0x00045545);  // 00045540 call 0x003E8530
        return Ret(c);  // 00045545 ret
    }
    if (c.eax == 0xA1u) {  // 0004554B jnz 0x00045554
        Push(c, c.edx);  // 0004554D push edx
        CallAt(c, 0x003E8570, 0x00045553);  // 0004554E call 0x003E8570
        return Ret(c);  // 00045553 ret
    }
    if (c.eax == 0xA2u) {  // 00045559 jnz 0x00045562
        Push(c, c.edx);  // 0004555B push edx
        CallAt(c, 0x003E85E0, 0x00045561);  // 0004555C call 0x003E85E0
        return Ret(c);  // 00045561 ret
    }
    if (c.eax == 0xA3u) {  // 00045567 jnz 0x00045570
        Push(c, c.edx);  // 00045569 push edx
        CallAt(c, 0x003E8650, 0x0004556F);  // 0004556A call 0x003E8650
        return Ret(c);  // 0004556F ret
    }
    if (c.eax == 0xA4u) {  // 00045575 jnz 0x0004557E
        Push(c, c.edx);  // 00045577 push edx
        CallAt(c, 0x003E8670, 0x0004557D);  // 00045578 call 0x003E8670
        return Ret(c);  // 0004557D ret
    }
    if (c.eax == 0xA5u) {  // 00045583 jnz 0x0004558B
        Push(c, c.edx);  // 00045585 push edx
        CallAt(c, 0x003E8690, 0x0004558B);  // 00045586 call 0x003E8690
    }
    return Ret(c);  // 0004558B ret
}

// SetRenderState_00046680 (00046680): (eax the state, edx its value) one of the copies of D3DDevice_SetRenderState (00047F30) in the shader code
void SetRenderState_00046680(X86Context& c) {
    if (int32_t(c.eax) < int32_t(0x5Cu)) {  // 00046683 jnl 0x00046691
        c.ecx = R32(c.eax * 4 + 0x831610u);  // 00046685 mov ecx, [eax*4+0x831610]
        return Jump(c, 0x003E89F0);  // 0004668C jmp 0x003E89F0
    }
    if (int32_t(c.eax) < int32_t(0x88u)) {  // 00046696 jnl 0x000466AD
        c.ecx = R32(c.eax * 4 + 0x8313E0u);  // 00046698 mov ecx, [eax*4+0x8313E0]
        W32(0x3F8320u, R32(0x3F8320u) | c.ecx);  // 0004669F or [0x003F8320], ecx
        W32(c.eax * 4 + 0x3F8328u, c.edx);  // 000466A5 mov [eax*4+0x3F8328], edx
        return Ret(c);  // 000466AC ret
    }
    if (c.eax != 0x88u) goto loc_000466B6;  // jnz 0x000466B6
    Push(c, c.edx);  // 000466AF push edx
    CallAt(c, 0x003E89C0, 0x000466B5);  // 000466B0 call 0x003E89C0
    return Ret(c);  // 000466B5 ret
loc_000466B6:
    if (c.eax == 0x89u) {  // 000466BB jnz 0x000466C4
        Push(c, c.edx);  // 000466BD push edx
        CallAt(c, 0x003E8970, 0x000466C3);  // 000466BE call 0x003E8970
        return Ret(c);  // 000466C3 ret
    }
    if (c.eax == 0x8Au) {  // 000466C9 jnz 0x000466D2
        Push(c, c.edx);  // 000466CB push edx
        CallAt(c, 0x003E8090, 0x000466D1);  // 000466CC call 0x003E8090
        return Ret(c);  // 000466D1 ret
    }
    if (c.eax == 0x8Bu) {  // 000466D7 jnz 0x000466E0
        Push(c, c.edx);  // 000466D9 push edx
        CallAt(c, 0x003E88A0, 0x000466DF);  // 000466DA call 0x003E88A0
        return Ret(c);  // 000466DF ret
    }
    if (c.eax == 0x8Cu) {  // 000466E5 jnz 0x000466EE
        Push(c, c.edx);  // 000466E7 push edx
        CallAt(c, 0x003E88F0, 0x000466ED);  // 000466E8 call 0x003E88F0
        return Ret(c);  // 000466ED ret
    }
    if (c.eax == 0x8Du) {  // 000466F3 jnz 0x000466FC
        Push(c, c.edx);  // 000466F5 push edx
        CallAt(c, 0x003E8910, 0x000466FB);  // 000466F6 call 0x003E8910
        return Ret(c);  // 000466FB ret
    }
    if (c.eax == 0x8Eu) {  // 00046701 jnz 0x0004670A
        Push(c, c.edx);  // 00046703 push edx
        CallAt(c, 0x003E81C0, 0x00046709);  // 00046704 call 0x003E81C0
        return Ret(c);  // 00046709 ret
    }
    if (c.eax == 0x8Fu) {  // 0004670F jnz 0x00046718
        Push(c, c.edx);  // 00046711 push edx
        CallAt(c, 0x003E8210, 0x00046717);  // 00046712 call 0x003E8210
        return Ret(c);  // 00046717 ret
    }
    if (c.eax == 0x90u) {  // 0004671D jnz 0x00046726
        Push(c, c.edx);  // 0004671F push edx
        CallAt(c, 0x003E82B0, 0x00046725);  // 00046720 call 0x003E82B0
        return Ret(c);  // 00046725 ret
    }
    if (c.eax == 0x91u) {  // 0004672B jnz 0x00046734
        Push(c, c.edx);  // 0004672D push edx
        CallAt(c, 0x003E8360, 0x00046733);  // 0004672E call 0x003E8360
        return Ret(c);  // 00046733 ret
    }
    if (c.eax == 0x93u) {  // 00046739 jnz 0x00046742
        Push(c, c.edx);  // 0004673B push edx
        CallAt(c, 0x003E80F0, 0x00046741);  // 0004673C call 0x003E80F0
        return Ret(c);  // 00046741 ret
    }
    if (c.eax == 0x92u) {  // 00046747 jnz 0x00046750
        Push(c, c.edx);  // 00046749 push edx
        CallAt(c, 0x003E8170, 0x0004674F);  // 0004674A call 0x003E8170
        return Ret(c);  // 0004674F ret
    }
    if (c.eax == 0x94u) {  // 00046755 jnz 0x0004675E
        Push(c, c.edx);  // 00046757 push edx
        CallAt(c, 0x003E83E0, 0x0004675D);  // 00046758 call 0x003E83E0
        return Ret(c);  // 0004675D ret
    }
    if (c.eax == 0x95u) {  // 00046763 jnz 0x0004676C
        Push(c, c.edx);  // 00046765 push edx
        CallAt(c, 0x003E86B0, 0x0004676B);  // 00046766 call 0x003E86B0
        return Ret(c);  // 0004676B ret
    }
    if (c.eax == 0x96u) {  // 00046771 jnz 0x0004677A
        Push(c, c.edx);  // 00046773 push edx
        CallAt(c, 0x003E8840, 0x00046779);  // 00046774 call 0x003E8840
        return Ret(c);  // 00046779 ret
    }
    if (c.eax == 0x97u) {  // 0004677F jnz 0x00046788
        Push(c, c.edx);  // 00046781 push edx
        CallAt(c, 0x003E8010, 0x00046787);  // 00046782 call 0x003E8010
        return Ret(c);  // 00046787 ret
    }
    if (c.eax == 0x98u) {  // 0004678D jnz 0x00046796
        Push(c, c.edx);  // 0004678F push edx
        CallAt(c, 0x003E87C0, 0x00046795);  // 00046790 call 0x003E87C0
        return Ret(c);  // 00046795 ret
    }
    if (c.eax == 0x99u) {  // 0004679B jnz 0x000467A4
        Push(c, c.edx);  // 0004679D push edx
        CallAt(c, 0x003E8800, 0x000467A3);  // 0004679E call 0x003E8800
        return Ret(c);  // 000467A3 ret
    }
    if (c.eax == 0x9Au) {  // 000467A9 jnz 0x000467B2
        Push(c, c.edx);  // 000467AB push edx
        CallAt(c, 0x003E8760, 0x000467B1);  // 000467AC call 0x003E8760
        return Ret(c);  // 000467B1 ret
    }
    if (c.eax == 0x9Bu) {  // 000467B7 jnz 0x000467C0
        Push(c, c.edx);  // 000467B9 push edx
        CallAt(c, 0x003E8790, 0x000467BF);  // 000467BA call 0x003E8790
        return Ret(c);  // 000467BF ret
    }
    if (c.eax == 0x9Cu) {  // 000467C5 jnz 0x000467CE
        Push(c, c.edx);  // 000467C7 push edx
        CallAt(c, 0x003E8050, 0x000467CD);  // 000467C8 call 0x003E8050
        return Ret(c);  // 000467CD ret
    }
    if (c.eax == 0x9Du) {  // 000467D3 jnz 0x000467DC
        Push(c, c.edx);  // 000467D5 push edx
        CallAt(c, 0x003E8440, 0x000467DB);  // 000467D6 call 0x003E8440
        return Ret(c);  // 000467DB ret
    }
    if (c.eax == 0x9Eu) {  // 000467E1 jnz 0x000467EA
        Push(c, c.edx);  // 000467E3 push edx
        CallAt(c, 0x003E8820, 0x000467E9);  // 000467E4 call 0x003E8820
        return Ret(c);  // 000467E9 ret
    }
    if (c.eax == 0x9Fu) {  // 000467EF jnz 0x000467F8
        Push(c, c.edx);  // 000467F1 push edx
        CallAt(c, 0x003E84B0, 0x000467F7);  // 000467F2 call 0x003E84B0
        return Ret(c);  // 000467F7 ret
    }
    if (c.eax == 0xA0u) {  // 000467FD jnz 0x00046806
        Push(c, c.edx);  // 000467FF push edx
        CallAt(c, 0x003E8530, 0x00046805);  // 00046800 call 0x003E8530
        return Ret(c);  // 00046805 ret
    }
    if (c.eax == 0xA1u) {  // 0004680B jnz 0x00046814
        Push(c, c.edx);  // 0004680D push edx
        CallAt(c, 0x003E8570, 0x00046813);  // 0004680E call 0x003E8570
        return Ret(c);  // 00046813 ret
    }
    if (c.eax == 0xA2u) {  // 00046819 jnz 0x00046822
        Push(c, c.edx);  // 0004681B push edx
        CallAt(c, 0x003E85E0, 0x00046821);  // 0004681C call 0x003E85E0
        return Ret(c);  // 00046821 ret
    }
    if (c.eax == 0xA3u) {  // 00046827 jnz 0x00046830
        Push(c, c.edx);  // 00046829 push edx
        CallAt(c, 0x003E8650, 0x0004682F);  // 0004682A call 0x003E8650
        return Ret(c);  // 0004682F ret
    }
    if (c.eax == 0xA4u) {  // 00046835 jnz 0x0004683E
        Push(c, c.edx);  // 00046837 push edx
        CallAt(c, 0x003E8670, 0x0004683D);  // 00046838 call 0x003E8670
        return Ret(c);  // 0004683D ret
    }
    if (c.eax == 0xA5u) {  // 00046843 jnz 0x0004684B
        Push(c, c.edx);  // 00046845 push edx
        CallAt(c, 0x003E8690, 0x0004684B);  // 00046846 call 0x003E8690
    }
    return Ret(c);  // 0004684B ret
}

// SetRenderState_00046F90 (00046F90): (eax the state, edx its value) one of the copies of D3DDevice_SetRenderState (00047F30) in the shader code
void SetRenderState_00046F90(X86Context& c) {
    if (int32_t(c.eax) < int32_t(0x5Cu)) {  // 00046F93 jnl 0x00046FA1
        c.ecx = R32(c.eax * 4 + 0x831610u);  // 00046F95 mov ecx, [eax*4+0x831610]
        return Jump(c, 0x003E89F0);  // 00046F9C jmp 0x003E89F0
    }
    if (int32_t(c.eax) < int32_t(0x88u)) {  // 00046FA6 jnl 0x00046FBD
        c.ecx = R32(c.eax * 4 + 0x8313E0u);  // 00046FA8 mov ecx, [eax*4+0x8313E0]
        W32(0x3F8320u, R32(0x3F8320u) | c.ecx);  // 00046FAF or [0x003F8320], ecx
        W32(c.eax * 4 + 0x3F8328u, c.edx);  // 00046FB5 mov [eax*4+0x3F8328], edx
        return Ret(c);  // 00046FBC ret
    }
    if (c.eax != 0x88u) goto loc_00046FC6;  // jnz 0x00046FC6
    Push(c, c.edx);  // 00046FBF push edx
    CallAt(c, 0x003E89C0, 0x00046FC5);  // 00046FC0 call 0x003E89C0
    return Ret(c);  // 00046FC5 ret
loc_00046FC6:
    if (c.eax == 0x89u) {  // 00046FCB jnz 0x00046FD4
        Push(c, c.edx);  // 00046FCD push edx
        CallAt(c, 0x003E8970, 0x00046FD3);  // 00046FCE call 0x003E8970
        return Ret(c);  // 00046FD3 ret
    }
    if (c.eax == 0x8Au) {  // 00046FD9 jnz 0x00046FE2
        Push(c, c.edx);  // 00046FDB push edx
        CallAt(c, 0x003E8090, 0x00046FE1);  // 00046FDC call 0x003E8090
        return Ret(c);  // 00046FE1 ret
    }
    if (c.eax == 0x8Bu) {  // 00046FE7 jnz 0x00046FF0
        Push(c, c.edx);  // 00046FE9 push edx
        CallAt(c, 0x003E88A0, 0x00046FEF);  // 00046FEA call 0x003E88A0
        return Ret(c);  // 00046FEF ret
    }
    if (c.eax == 0x8Cu) {  // 00046FF5 jnz 0x00046FFE
        Push(c, c.edx);  // 00046FF7 push edx
        CallAt(c, 0x003E88F0, 0x00046FFD);  // 00046FF8 call 0x003E88F0
        return Ret(c);  // 00046FFD ret
    }
    if (c.eax == 0x8Du) {  // 00047003 jnz 0x0004700C
        Push(c, c.edx);  // 00047005 push edx
        CallAt(c, 0x003E8910, 0x0004700B);  // 00047006 call 0x003E8910
        return Ret(c);  // 0004700B ret
    }
    if (c.eax == 0x8Eu) {  // 00047011 jnz 0x0004701A
        Push(c, c.edx);  // 00047013 push edx
        CallAt(c, 0x003E81C0, 0x00047019);  // 00047014 call 0x003E81C0
        return Ret(c);  // 00047019 ret
    }
    if (c.eax == 0x8Fu) {  // 0004701F jnz 0x00047028
        Push(c, c.edx);  // 00047021 push edx
        CallAt(c, 0x003E8210, 0x00047027);  // 00047022 call 0x003E8210
        return Ret(c);  // 00047027 ret
    }
    if (c.eax == 0x90u) {  // 0004702D jnz 0x00047036
        Push(c, c.edx);  // 0004702F push edx
        CallAt(c, 0x003E82B0, 0x00047035);  // 00047030 call 0x003E82B0
        return Ret(c);  // 00047035 ret
    }
    if (c.eax == 0x91u) {  // 0004703B jnz 0x00047044
        Push(c, c.edx);  // 0004703D push edx
        CallAt(c, 0x003E8360, 0x00047043);  // 0004703E call 0x003E8360
        return Ret(c);  // 00047043 ret
    }
    if (c.eax == 0x93u) {  // 00047049 jnz 0x00047052
        Push(c, c.edx);  // 0004704B push edx
        CallAt(c, 0x003E80F0, 0x00047051);  // 0004704C call 0x003E80F0
        return Ret(c);  // 00047051 ret
    }
    if (c.eax == 0x92u) {  // 00047057 jnz 0x00047060
        Push(c, c.edx);  // 00047059 push edx
        CallAt(c, 0x003E8170, 0x0004705F);  // 0004705A call 0x003E8170
        return Ret(c);  // 0004705F ret
    }
    if (c.eax == 0x94u) {  // 00047065 jnz 0x0004706E
        Push(c, c.edx);  // 00047067 push edx
        CallAt(c, 0x003E83E0, 0x0004706D);  // 00047068 call 0x003E83E0
        return Ret(c);  // 0004706D ret
    }
    if (c.eax == 0x95u) {  // 00047073 jnz 0x0004707C
        Push(c, c.edx);  // 00047075 push edx
        CallAt(c, 0x003E86B0, 0x0004707B);  // 00047076 call 0x003E86B0
        return Ret(c);  // 0004707B ret
    }
    if (c.eax == 0x96u) {  // 00047081 jnz 0x0004708A
        Push(c, c.edx);  // 00047083 push edx
        CallAt(c, 0x003E8840, 0x00047089);  // 00047084 call 0x003E8840
        return Ret(c);  // 00047089 ret
    }
    if (c.eax == 0x97u) {  // 0004708F jnz 0x00047098
        Push(c, c.edx);  // 00047091 push edx
        CallAt(c, 0x003E8010, 0x00047097);  // 00047092 call 0x003E8010
        return Ret(c);  // 00047097 ret
    }
    if (c.eax == 0x98u) {  // 0004709D jnz 0x000470A6
        Push(c, c.edx);  // 0004709F push edx
        CallAt(c, 0x003E87C0, 0x000470A5);  // 000470A0 call 0x003E87C0
        return Ret(c);  // 000470A5 ret
    }
    if (c.eax == 0x99u) {  // 000470AB jnz 0x000470B4
        Push(c, c.edx);  // 000470AD push edx
        CallAt(c, 0x003E8800, 0x000470B3);  // 000470AE call 0x003E8800
        return Ret(c);  // 000470B3 ret
    }
    if (c.eax == 0x9Au) {  // 000470B9 jnz 0x000470C2
        Push(c, c.edx);  // 000470BB push edx
        CallAt(c, 0x003E8760, 0x000470C1);  // 000470BC call 0x003E8760
        return Ret(c);  // 000470C1 ret
    }
    if (c.eax == 0x9Bu) {  // 000470C7 jnz 0x000470D0
        Push(c, c.edx);  // 000470C9 push edx
        CallAt(c, 0x003E8790, 0x000470CF);  // 000470CA call 0x003E8790
        return Ret(c);  // 000470CF ret
    }
    if (c.eax == 0x9Cu) {  // 000470D5 jnz 0x000470DE
        Push(c, c.edx);  // 000470D7 push edx
        CallAt(c, 0x003E8050, 0x000470DD);  // 000470D8 call 0x003E8050
        return Ret(c);  // 000470DD ret
    }
    if (c.eax == 0x9Du) {  // 000470E3 jnz 0x000470EC
        Push(c, c.edx);  // 000470E5 push edx
        CallAt(c, 0x003E8440, 0x000470EB);  // 000470E6 call 0x003E8440
        return Ret(c);  // 000470EB ret
    }
    if (c.eax == 0x9Eu) {  // 000470F1 jnz 0x000470FA
        Push(c, c.edx);  // 000470F3 push edx
        CallAt(c, 0x003E8820, 0x000470F9);  // 000470F4 call 0x003E8820
        return Ret(c);  // 000470F9 ret
    }
    if (c.eax == 0x9Fu) {  // 000470FF jnz 0x00047108
        Push(c, c.edx);  // 00047101 push edx
        CallAt(c, 0x003E84B0, 0x00047107);  // 00047102 call 0x003E84B0
        return Ret(c);  // 00047107 ret
    }
    if (c.eax == 0xA0u) {  // 0004710D jnz 0x00047116
        Push(c, c.edx);  // 0004710F push edx
        CallAt(c, 0x003E8530, 0x00047115);  // 00047110 call 0x003E8530
        return Ret(c);  // 00047115 ret
    }
    if (c.eax == 0xA1u) {  // 0004711B jnz 0x00047124
        Push(c, c.edx);  // 0004711D push edx
        CallAt(c, 0x003E8570, 0x00047123);  // 0004711E call 0x003E8570
        return Ret(c);  // 00047123 ret
    }
    if (c.eax == 0xA2u) {  // 00047129 jnz 0x00047132
        Push(c, c.edx);  // 0004712B push edx
        CallAt(c, 0x003E85E0, 0x00047131);  // 0004712C call 0x003E85E0
        return Ret(c);  // 00047131 ret
    }
    if (c.eax == 0xA3u) {  // 00047137 jnz 0x00047140
        Push(c, c.edx);  // 00047139 push edx
        CallAt(c, 0x003E8650, 0x0004713F);  // 0004713A call 0x003E8650
        return Ret(c);  // 0004713F ret
    }
    if (c.eax == 0xA4u) {  // 00047145 jnz 0x0004714E
        Push(c, c.edx);  // 00047147 push edx
        CallAt(c, 0x003E8670, 0x0004714D);  // 00047148 call 0x003E8670
        return Ret(c);  // 0004714D ret
    }
    if (c.eax == 0xA5u) {  // 00047153 jnz 0x0004715B
        Push(c, c.edx);  // 00047155 push edx
        CallAt(c, 0x003E8690, 0x0004715B);  // 00047156 call 0x003E8690
    }
    return Ret(c);  // 0004715B ret
}

// SetRenderState_00047720 (00047720): (eax the state, edx its value) one of the copies of D3DDevice_SetRenderState (00047F30) in the shader code
void SetRenderState_00047720(X86Context& c) {
    if (int32_t(c.eax) < int32_t(0x5Cu)) {  // 00047723 jnl 0x00047731
        c.ecx = R32(c.eax * 4 + 0x831610u);  // 00047725 mov ecx, [eax*4+0x831610]
        return Jump(c, 0x003E89F0);  // 0004772C jmp 0x003E89F0
    }
    if (int32_t(c.eax) < int32_t(0x88u)) {  // 00047736 jnl 0x0004774D
        c.ecx = R32(c.eax * 4 + 0x8313E0u);  // 00047738 mov ecx, [eax*4+0x8313E0]
        W32(0x3F8320u, R32(0x3F8320u) | c.ecx);  // 0004773F or [0x003F8320], ecx
        W32(c.eax * 4 + 0x3F8328u, c.edx);  // 00047745 mov [eax*4+0x3F8328], edx
        return Ret(c);  // 0004774C ret
    }
    if (c.eax != 0x88u) goto loc_00047756;  // jnz 0x00047756
    Push(c, c.edx);  // 0004774F push edx
    CallAt(c, 0x003E89C0, 0x00047755);  // 00047750 call 0x003E89C0
    return Ret(c);  // 00047755 ret
loc_00047756:
    if (c.eax == 0x89u) {  // 0004775B jnz 0x00047764
        Push(c, c.edx);  // 0004775D push edx
        CallAt(c, 0x003E8970, 0x00047763);  // 0004775E call 0x003E8970
        return Ret(c);  // 00047763 ret
    }
    if (c.eax == 0x8Au) {  // 00047769 jnz 0x00047772
        Push(c, c.edx);  // 0004776B push edx
        CallAt(c, 0x003E8090, 0x00047771);  // 0004776C call 0x003E8090
        return Ret(c);  // 00047771 ret
    }
    if (c.eax == 0x8Bu) {  // 00047777 jnz 0x00047780
        Push(c, c.edx);  // 00047779 push edx
        CallAt(c, 0x003E88A0, 0x0004777F);  // 0004777A call 0x003E88A0
        return Ret(c);  // 0004777F ret
    }
    if (c.eax == 0x8Cu) {  // 00047785 jnz 0x0004778E
        Push(c, c.edx);  // 00047787 push edx
        CallAt(c, 0x003E88F0, 0x0004778D);  // 00047788 call 0x003E88F0
        return Ret(c);  // 0004778D ret
    }
    if (c.eax == 0x8Du) {  // 00047793 jnz 0x0004779C
        Push(c, c.edx);  // 00047795 push edx
        CallAt(c, 0x003E8910, 0x0004779B);  // 00047796 call 0x003E8910
        return Ret(c);  // 0004779B ret
    }
    if (c.eax == 0x8Eu) {  // 000477A1 jnz 0x000477AA
        Push(c, c.edx);  // 000477A3 push edx
        CallAt(c, 0x003E81C0, 0x000477A9);  // 000477A4 call 0x003E81C0
        return Ret(c);  // 000477A9 ret
    }
    if (c.eax == 0x8Fu) {  // 000477AF jnz 0x000477B8
        Push(c, c.edx);  // 000477B1 push edx
        CallAt(c, 0x003E8210, 0x000477B7);  // 000477B2 call 0x003E8210
        return Ret(c);  // 000477B7 ret
    }
    if (c.eax == 0x90u) {  // 000477BD jnz 0x000477C6
        Push(c, c.edx);  // 000477BF push edx
        CallAt(c, 0x003E82B0, 0x000477C5);  // 000477C0 call 0x003E82B0
        return Ret(c);  // 000477C5 ret
    }
    if (c.eax == 0x91u) {  // 000477CB jnz 0x000477D4
        Push(c, c.edx);  // 000477CD push edx
        CallAt(c, 0x003E8360, 0x000477D3);  // 000477CE call 0x003E8360
        return Ret(c);  // 000477D3 ret
    }
    if (c.eax == 0x93u) {  // 000477D9 jnz 0x000477E2
        Push(c, c.edx);  // 000477DB push edx
        CallAt(c, 0x003E80F0, 0x000477E1);  // 000477DC call 0x003E80F0
        return Ret(c);  // 000477E1 ret
    }
    if (c.eax == 0x92u) {  // 000477E7 jnz 0x000477F0
        Push(c, c.edx);  // 000477E9 push edx
        CallAt(c, 0x003E8170, 0x000477EF);  // 000477EA call 0x003E8170
        return Ret(c);  // 000477EF ret
    }
    if (c.eax == 0x94u) {  // 000477F5 jnz 0x000477FE
        Push(c, c.edx);  // 000477F7 push edx
        CallAt(c, 0x003E83E0, 0x000477FD);  // 000477F8 call 0x003E83E0
        return Ret(c);  // 000477FD ret
    }
    if (c.eax == 0x95u) {  // 00047803 jnz 0x0004780C
        Push(c, c.edx);  // 00047805 push edx
        CallAt(c, 0x003E86B0, 0x0004780B);  // 00047806 call 0x003E86B0
        return Ret(c);  // 0004780B ret
    }
    if (c.eax == 0x96u) {  // 00047811 jnz 0x0004781A
        Push(c, c.edx);  // 00047813 push edx
        CallAt(c, 0x003E8840, 0x00047819);  // 00047814 call 0x003E8840
        return Ret(c);  // 00047819 ret
    }
    if (c.eax == 0x97u) {  // 0004781F jnz 0x00047828
        Push(c, c.edx);  // 00047821 push edx
        CallAt(c, 0x003E8010, 0x00047827);  // 00047822 call 0x003E8010
        return Ret(c);  // 00047827 ret
    }
    if (c.eax == 0x98u) {  // 0004782D jnz 0x00047836
        Push(c, c.edx);  // 0004782F push edx
        CallAt(c, 0x003E87C0, 0x00047835);  // 00047830 call 0x003E87C0
        return Ret(c);  // 00047835 ret
    }
    if (c.eax == 0x99u) {  // 0004783B jnz 0x00047844
        Push(c, c.edx);  // 0004783D push edx
        CallAt(c, 0x003E8800, 0x00047843);  // 0004783E call 0x003E8800
        return Ret(c);  // 00047843 ret
    }
    if (c.eax == 0x9Au) {  // 00047849 jnz 0x00047852
        Push(c, c.edx);  // 0004784B push edx
        CallAt(c, 0x003E8760, 0x00047851);  // 0004784C call 0x003E8760
        return Ret(c);  // 00047851 ret
    }
    if (c.eax == 0x9Bu) {  // 00047857 jnz 0x00047860
        Push(c, c.edx);  // 00047859 push edx
        CallAt(c, 0x003E8790, 0x0004785F);  // 0004785A call 0x003E8790
        return Ret(c);  // 0004785F ret
    }
    if (c.eax == 0x9Cu) {  // 00047865 jnz 0x0004786E
        Push(c, c.edx);  // 00047867 push edx
        CallAt(c, 0x003E8050, 0x0004786D);  // 00047868 call 0x003E8050
        return Ret(c);  // 0004786D ret
    }
    if (c.eax == 0x9Du) {  // 00047873 jnz 0x0004787C
        Push(c, c.edx);  // 00047875 push edx
        CallAt(c, 0x003E8440, 0x0004787B);  // 00047876 call 0x003E8440
        return Ret(c);  // 0004787B ret
    }
    if (c.eax == 0x9Eu) {  // 00047881 jnz 0x0004788A
        Push(c, c.edx);  // 00047883 push edx
        CallAt(c, 0x003E8820, 0x00047889);  // 00047884 call 0x003E8820
        return Ret(c);  // 00047889 ret
    }
    if (c.eax == 0x9Fu) {  // 0004788F jnz 0x00047898
        Push(c, c.edx);  // 00047891 push edx
        CallAt(c, 0x003E84B0, 0x00047897);  // 00047892 call 0x003E84B0
        return Ret(c);  // 00047897 ret
    }
    if (c.eax == 0xA0u) {  // 0004789D jnz 0x000478A6
        Push(c, c.edx);  // 0004789F push edx
        CallAt(c, 0x003E8530, 0x000478A5);  // 000478A0 call 0x003E8530
        return Ret(c);  // 000478A5 ret
    }
    if (c.eax == 0xA1u) {  // 000478AB jnz 0x000478B4
        Push(c, c.edx);  // 000478AD push edx
        CallAt(c, 0x003E8570, 0x000478B3);  // 000478AE call 0x003E8570
        return Ret(c);  // 000478B3 ret
    }
    if (c.eax == 0xA2u) {  // 000478B9 jnz 0x000478C2
        Push(c, c.edx);  // 000478BB push edx
        CallAt(c, 0x003E85E0, 0x000478C1);  // 000478BC call 0x003E85E0
        return Ret(c);  // 000478C1 ret
    }
    if (c.eax == 0xA3u) {  // 000478C7 jnz 0x000478D0
        Push(c, c.edx);  // 000478C9 push edx
        CallAt(c, 0x003E8650, 0x000478CF);  // 000478CA call 0x003E8650
        return Ret(c);  // 000478CF ret
    }
    if (c.eax == 0xA4u) {  // 000478D5 jnz 0x000478DE
        Push(c, c.edx);  // 000478D7 push edx
        CallAt(c, 0x003E8670, 0x000478DD);  // 000478D8 call 0x003E8670
        return Ret(c);  // 000478DD ret
    }
    if (c.eax == 0xA5u) {  // 000478E3 jnz 0x000478EB
        Push(c, c.edx);  // 000478E5 push edx
        CallAt(c, 0x003E8690, 0x000478EB);  // 000478E6 call 0x003E8690
    }
    return Ret(c);  // 000478EB ret
}

// SetRenderState_00048690 (00048690): (eax the state, edx its value) one of the copies of D3DDevice_SetRenderState (00047F30) in the shader code
void SetRenderState_00048690(X86Context& c) {
    if (int32_t(c.eax) < int32_t(0x5Cu)) {  // 00048693 jnl 0x000486A1
        c.ecx = R32(c.eax * 4 + 0x831610u);  // 00048695 mov ecx, [eax*4+0x831610]
        return Jump(c, 0x003E89F0);  // 0004869C jmp 0x003E89F0
    }
    if (int32_t(c.eax) < int32_t(0x88u)) {  // 000486A6 jnl 0x000486BD
        c.ecx = R32(c.eax * 4 + 0x8313E0u);  // 000486A8 mov ecx, [eax*4+0x8313E0]
        W32(0x3F8320u, R32(0x3F8320u) | c.ecx);  // 000486AF or [0x003F8320], ecx
        W32(c.eax * 4 + 0x3F8328u, c.edx);  // 000486B5 mov [eax*4+0x3F8328], edx
        return Ret(c);  // 000486BC ret
    }
    if (c.eax != 0x88u) goto loc_000486C6;  // jnz 0x000486C6
    Push(c, c.edx);  // 000486BF push edx
    CallAt(c, 0x003E89C0, 0x000486C5);  // 000486C0 call 0x003E89C0
    return Ret(c);  // 000486C5 ret
loc_000486C6:
    if (c.eax == 0x89u) {  // 000486CB jnz 0x000486D4
        Push(c, c.edx);  // 000486CD push edx
        CallAt(c, 0x003E8970, 0x000486D3);  // 000486CE call 0x003E8970
        return Ret(c);  // 000486D3 ret
    }
    if (c.eax == 0x8Au) {  // 000486D9 jnz 0x000486E2
        Push(c, c.edx);  // 000486DB push edx
        CallAt(c, 0x003E8090, 0x000486E1);  // 000486DC call 0x003E8090
        return Ret(c);  // 000486E1 ret
    }
    if (c.eax == 0x8Bu) {  // 000486E7 jnz 0x000486F0
        Push(c, c.edx);  // 000486E9 push edx
        CallAt(c, 0x003E88A0, 0x000486EF);  // 000486EA call 0x003E88A0
        return Ret(c);  // 000486EF ret
    }
    if (c.eax == 0x8Cu) {  // 000486F5 jnz 0x000486FE
        Push(c, c.edx);  // 000486F7 push edx
        CallAt(c, 0x003E88F0, 0x000486FD);  // 000486F8 call 0x003E88F0
        return Ret(c);  // 000486FD ret
    }
    if (c.eax == 0x8Du) {  // 00048703 jnz 0x0004870C
        Push(c, c.edx);  // 00048705 push edx
        CallAt(c, 0x003E8910, 0x0004870B);  // 00048706 call 0x003E8910
        return Ret(c);  // 0004870B ret
    }
    if (c.eax == 0x8Eu) {  // 00048711 jnz 0x0004871A
        Push(c, c.edx);  // 00048713 push edx
        CallAt(c, 0x003E81C0, 0x00048719);  // 00048714 call 0x003E81C0
        return Ret(c);  // 00048719 ret
    }
    if (c.eax == 0x8Fu) {  // 0004871F jnz 0x00048728
        Push(c, c.edx);  // 00048721 push edx
        CallAt(c, 0x003E8210, 0x00048727);  // 00048722 call 0x003E8210
        return Ret(c);  // 00048727 ret
    }
    if (c.eax == 0x90u) {  // 0004872D jnz 0x00048736
        Push(c, c.edx);  // 0004872F push edx
        CallAt(c, 0x003E82B0, 0x00048735);  // 00048730 call 0x003E82B0
        return Ret(c);  // 00048735 ret
    }
    if (c.eax == 0x91u) {  // 0004873B jnz 0x00048744
        Push(c, c.edx);  // 0004873D push edx
        CallAt(c, 0x003E8360, 0x00048743);  // 0004873E call 0x003E8360
        return Ret(c);  // 00048743 ret
    }
    if (c.eax == 0x93u) {  // 00048749 jnz 0x00048752
        Push(c, c.edx);  // 0004874B push edx
        CallAt(c, 0x003E80F0, 0x00048751);  // 0004874C call 0x003E80F0
        return Ret(c);  // 00048751 ret
    }
    if (c.eax == 0x92u) {  // 00048757 jnz 0x00048760
        Push(c, c.edx);  // 00048759 push edx
        CallAt(c, 0x003E8170, 0x0004875F);  // 0004875A call 0x003E8170
        return Ret(c);  // 0004875F ret
    }
    if (c.eax == 0x94u) {  // 00048765 jnz 0x0004876E
        Push(c, c.edx);  // 00048767 push edx
        CallAt(c, 0x003E83E0, 0x0004876D);  // 00048768 call 0x003E83E0
        return Ret(c);  // 0004876D ret
    }
    if (c.eax == 0x95u) {  // 00048773 jnz 0x0004877C
        Push(c, c.edx);  // 00048775 push edx
        CallAt(c, 0x003E86B0, 0x0004877B);  // 00048776 call 0x003E86B0
        return Ret(c);  // 0004877B ret
    }
    if (c.eax == 0x96u) {  // 00048781 jnz 0x0004878A
        Push(c, c.edx);  // 00048783 push edx
        CallAt(c, 0x003E8840, 0x00048789);  // 00048784 call 0x003E8840
        return Ret(c);  // 00048789 ret
    }
    if (c.eax == 0x97u) {  // 0004878F jnz 0x00048798
        Push(c, c.edx);  // 00048791 push edx
        CallAt(c, 0x003E8010, 0x00048797);  // 00048792 call 0x003E8010
        return Ret(c);  // 00048797 ret
    }
    if (c.eax == 0x98u) {  // 0004879D jnz 0x000487A6
        Push(c, c.edx);  // 0004879F push edx
        CallAt(c, 0x003E87C0, 0x000487A5);  // 000487A0 call 0x003E87C0
        return Ret(c);  // 000487A5 ret
    }
    if (c.eax == 0x99u) {  // 000487AB jnz 0x000487B4
        Push(c, c.edx);  // 000487AD push edx
        CallAt(c, 0x003E8800, 0x000487B3);  // 000487AE call 0x003E8800
        return Ret(c);  // 000487B3 ret
    }
    if (c.eax == 0x9Au) {  // 000487B9 jnz 0x000487C2
        Push(c, c.edx);  // 000487BB push edx
        CallAt(c, 0x003E8760, 0x000487C1);  // 000487BC call 0x003E8760
        return Ret(c);  // 000487C1 ret
    }
    if (c.eax == 0x9Bu) {  // 000487C7 jnz 0x000487D0
        Push(c, c.edx);  // 000487C9 push edx
        CallAt(c, 0x003E8790, 0x000487CF);  // 000487CA call 0x003E8790
        return Ret(c);  // 000487CF ret
    }
    if (c.eax == 0x9Cu) {  // 000487D5 jnz 0x000487DE
        Push(c, c.edx);  // 000487D7 push edx
        CallAt(c, 0x003E8050, 0x000487DD);  // 000487D8 call 0x003E8050
        return Ret(c);  // 000487DD ret
    }
    if (c.eax == 0x9Du) {  // 000487E3 jnz 0x000487EC
        Push(c, c.edx);  // 000487E5 push edx
        CallAt(c, 0x003E8440, 0x000487EB);  // 000487E6 call 0x003E8440
        return Ret(c);  // 000487EB ret
    }
    if (c.eax == 0x9Eu) {  // 000487F1 jnz 0x000487FA
        Push(c, c.edx);  // 000487F3 push edx
        CallAt(c, 0x003E8820, 0x000487F9);  // 000487F4 call 0x003E8820
        return Ret(c);  // 000487F9 ret
    }
    if (c.eax == 0x9Fu) {  // 000487FF jnz 0x00048808
        Push(c, c.edx);  // 00048801 push edx
        CallAt(c, 0x003E84B0, 0x00048807);  // 00048802 call 0x003E84B0
        return Ret(c);  // 00048807 ret
    }
    if (c.eax == 0xA0u) {  // 0004880D jnz 0x00048816
        Push(c, c.edx);  // 0004880F push edx
        CallAt(c, 0x003E8530, 0x00048815);  // 00048810 call 0x003E8530
        return Ret(c);  // 00048815 ret
    }
    if (c.eax == 0xA1u) {  // 0004881B jnz 0x00048824
        Push(c, c.edx);  // 0004881D push edx
        CallAt(c, 0x003E8570, 0x00048823);  // 0004881E call 0x003E8570
        return Ret(c);  // 00048823 ret
    }
    if (c.eax == 0xA2u) {  // 00048829 jnz 0x00048832
        Push(c, c.edx);  // 0004882B push edx
        CallAt(c, 0x003E85E0, 0x00048831);  // 0004882C call 0x003E85E0
        return Ret(c);  // 00048831 ret
    }
    if (c.eax == 0xA3u) {  // 00048837 jnz 0x00048840
        Push(c, c.edx);  // 00048839 push edx
        CallAt(c, 0x003E8650, 0x0004883F);  // 0004883A call 0x003E8650
        return Ret(c);  // 0004883F ret
    }
    if (c.eax == 0xA4u) {  // 00048845 jnz 0x0004884E
        Push(c, c.edx);  // 00048847 push edx
        CallAt(c, 0x003E8670, 0x0004884D);  // 00048848 call 0x003E8670
        return Ret(c);  // 0004884D ret
    }
    if (c.eax == 0xA5u) {  // 00048853 jnz 0x0004885B
        Push(c, c.edx);  // 00048855 push edx
        CallAt(c, 0x003E8690, 0x0004885B);  // 00048856 call 0x003E8690
    }
    return Ret(c);  // 0004885B ret
}

// SetRenderState_000498E0 (000498E0): (eax the state, edx its value) one of the copies of D3DDevice_SetRenderState (00047F30) in the shader code
void SetRenderState_000498E0(X86Context& c) {
    if (int32_t(c.eax) < int32_t(0x5Cu)) {  // 000498E3 jnl 0x000498F1
        c.ecx = R32(c.eax * 4 + 0x831610u);  // 000498E5 mov ecx, [eax*4+0x831610]
        return Jump(c, 0x003E89F0);  // 000498EC jmp 0x003E89F0
    }
    if (int32_t(c.eax) < int32_t(0x88u)) {  // 000498F6 jnl 0x0004990D
        c.ecx = R32(c.eax * 4 + 0x8313E0u);  // 000498F8 mov ecx, [eax*4+0x8313E0]
        W32(0x3F8320u, R32(0x3F8320u) | c.ecx);  // 000498FF or [0x003F8320], ecx
        W32(c.eax * 4 + 0x3F8328u, c.edx);  // 00049905 mov [eax*4+0x3F8328], edx
        return Ret(c);  // 0004990C ret
    }
    if (c.eax != 0x88u) goto loc_00049916;  // jnz 0x00049916
    Push(c, c.edx);  // 0004990F push edx
    CallAt(c, 0x003E89C0, 0x00049915);  // 00049910 call 0x003E89C0
    return Ret(c);  // 00049915 ret
loc_00049916:
    if (c.eax == 0x89u) {  // 0004991B jnz 0x00049924
        Push(c, c.edx);  // 0004991D push edx
        CallAt(c, 0x003E8970, 0x00049923);  // 0004991E call 0x003E8970
        return Ret(c);  // 00049923 ret
    }
    if (c.eax == 0x8Au) {  // 00049929 jnz 0x00049932
        Push(c, c.edx);  // 0004992B push edx
        CallAt(c, 0x003E8090, 0x00049931);  // 0004992C call 0x003E8090
        return Ret(c);  // 00049931 ret
    }
    if (c.eax == 0x8Bu) {  // 00049937 jnz 0x00049940
        Push(c, c.edx);  // 00049939 push edx
        CallAt(c, 0x003E88A0, 0x0004993F);  // 0004993A call 0x003E88A0
        return Ret(c);  // 0004993F ret
    }
    if (c.eax == 0x8Cu) {  // 00049945 jnz 0x0004994E
        Push(c, c.edx);  // 00049947 push edx
        CallAt(c, 0x003E88F0, 0x0004994D);  // 00049948 call 0x003E88F0
        return Ret(c);  // 0004994D ret
    }
    if (c.eax == 0x8Du) {  // 00049953 jnz 0x0004995C
        Push(c, c.edx);  // 00049955 push edx
        CallAt(c, 0x003E8910, 0x0004995B);  // 00049956 call 0x003E8910
        return Ret(c);  // 0004995B ret
    }
    if (c.eax == 0x8Eu) {  // 00049961 jnz 0x0004996A
        Push(c, c.edx);  // 00049963 push edx
        CallAt(c, 0x003E81C0, 0x00049969);  // 00049964 call 0x003E81C0
        return Ret(c);  // 00049969 ret
    }
    if (c.eax == 0x8Fu) {  // 0004996F jnz 0x00049978
        Push(c, c.edx);  // 00049971 push edx
        CallAt(c, 0x003E8210, 0x00049977);  // 00049972 call 0x003E8210
        return Ret(c);  // 00049977 ret
    }
    if (c.eax == 0x90u) {  // 0004997D jnz 0x00049986
        Push(c, c.edx);  // 0004997F push edx
        CallAt(c, 0x003E82B0, 0x00049985);  // 00049980 call 0x003E82B0
        return Ret(c);  // 00049985 ret
    }
    if (c.eax == 0x91u) {  // 0004998B jnz 0x00049994
        Push(c, c.edx);  // 0004998D push edx
        CallAt(c, 0x003E8360, 0x00049993);  // 0004998E call 0x003E8360
        return Ret(c);  // 00049993 ret
    }
    if (c.eax == 0x93u) {  // 00049999 jnz 0x000499A2
        Push(c, c.edx);  // 0004999B push edx
        CallAt(c, 0x003E80F0, 0x000499A1);  // 0004999C call 0x003E80F0
        return Ret(c);  // 000499A1 ret
    }
    if (c.eax == 0x92u) {  // 000499A7 jnz 0x000499B0
        Push(c, c.edx);  // 000499A9 push edx
        CallAt(c, 0x003E8170, 0x000499AF);  // 000499AA call 0x003E8170
        return Ret(c);  // 000499AF ret
    }
    if (c.eax == 0x94u) {  // 000499B5 jnz 0x000499BE
        Push(c, c.edx);  // 000499B7 push edx
        CallAt(c, 0x003E83E0, 0x000499BD);  // 000499B8 call 0x003E83E0
        return Ret(c);  // 000499BD ret
    }
    if (c.eax == 0x95u) {  // 000499C3 jnz 0x000499CC
        Push(c, c.edx);  // 000499C5 push edx
        CallAt(c, 0x003E86B0, 0x000499CB);  // 000499C6 call 0x003E86B0
        return Ret(c);  // 000499CB ret
    }
    if (c.eax == 0x96u) {  // 000499D1 jnz 0x000499DA
        Push(c, c.edx);  // 000499D3 push edx
        CallAt(c, 0x003E8840, 0x000499D9);  // 000499D4 call 0x003E8840
        return Ret(c);  // 000499D9 ret
    }
    if (c.eax == 0x97u) {  // 000499DF jnz 0x000499E8
        Push(c, c.edx);  // 000499E1 push edx
        CallAt(c, 0x003E8010, 0x000499E7);  // 000499E2 call 0x003E8010
        return Ret(c);  // 000499E7 ret
    }
    if (c.eax == 0x98u) {  // 000499ED jnz 0x000499F6
        Push(c, c.edx);  // 000499EF push edx
        CallAt(c, 0x003E87C0, 0x000499F5);  // 000499F0 call 0x003E87C0
        return Ret(c);  // 000499F5 ret
    }
    if (c.eax == 0x99u) {  // 000499FB jnz 0x00049A04
        Push(c, c.edx);  // 000499FD push edx
        CallAt(c, 0x003E8800, 0x00049A03);  // 000499FE call 0x003E8800
        return Ret(c);  // 00049A03 ret
    }
    if (c.eax == 0x9Au) {  // 00049A09 jnz 0x00049A12
        Push(c, c.edx);  // 00049A0B push edx
        CallAt(c, 0x003E8760, 0x00049A11);  // 00049A0C call 0x003E8760
        return Ret(c);  // 00049A11 ret
    }
    if (c.eax == 0x9Bu) {  // 00049A17 jnz 0x00049A20
        Push(c, c.edx);  // 00049A19 push edx
        CallAt(c, 0x003E8790, 0x00049A1F);  // 00049A1A call 0x003E8790
        return Ret(c);  // 00049A1F ret
    }
    if (c.eax == 0x9Cu) {  // 00049A25 jnz 0x00049A2E
        Push(c, c.edx);  // 00049A27 push edx
        CallAt(c, 0x003E8050, 0x00049A2D);  // 00049A28 call 0x003E8050
        return Ret(c);  // 00049A2D ret
    }
    if (c.eax == 0x9Du) {  // 00049A33 jnz 0x00049A3C
        Push(c, c.edx);  // 00049A35 push edx
        CallAt(c, 0x003E8440, 0x00049A3B);  // 00049A36 call 0x003E8440
        return Ret(c);  // 00049A3B ret
    }
    if (c.eax == 0x9Eu) {  // 00049A41 jnz 0x00049A4A
        Push(c, c.edx);  // 00049A43 push edx
        CallAt(c, 0x003E8820, 0x00049A49);  // 00049A44 call 0x003E8820
        return Ret(c);  // 00049A49 ret
    }
    if (c.eax == 0x9Fu) {  // 00049A4F jnz 0x00049A58
        Push(c, c.edx);  // 00049A51 push edx
        CallAt(c, 0x003E84B0, 0x00049A57);  // 00049A52 call 0x003E84B0
        return Ret(c);  // 00049A57 ret
    }
    if (c.eax == 0xA0u) {  // 00049A5D jnz 0x00049A66
        Push(c, c.edx);  // 00049A5F push edx
        CallAt(c, 0x003E8530, 0x00049A65);  // 00049A60 call 0x003E8530
        return Ret(c);  // 00049A65 ret
    }
    if (c.eax == 0xA1u) {  // 00049A6B jnz 0x00049A74
        Push(c, c.edx);  // 00049A6D push edx
        CallAt(c, 0x003E8570, 0x00049A73);  // 00049A6E call 0x003E8570
        return Ret(c);  // 00049A73 ret
    }
    if (c.eax == 0xA2u) {  // 00049A79 jnz 0x00049A82
        Push(c, c.edx);  // 00049A7B push edx
        CallAt(c, 0x003E85E0, 0x00049A81);  // 00049A7C call 0x003E85E0
        return Ret(c);  // 00049A81 ret
    }
    if (c.eax == 0xA3u) {  // 00049A87 jnz 0x00049A90
        Push(c, c.edx);  // 00049A89 push edx
        CallAt(c, 0x003E8650, 0x00049A8F);  // 00049A8A call 0x003E8650
        return Ret(c);  // 00049A8F ret
    }
    if (c.eax == 0xA4u) {  // 00049A95 jnz 0x00049A9E
        Push(c, c.edx);  // 00049A97 push edx
        CallAt(c, 0x003E8670, 0x00049A9D);  // 00049A98 call 0x003E8670
        return Ret(c);  // 00049A9D ret
    }
    if (c.eax == 0xA5u) {  // 00049AA3 jnz 0x00049AAB
        Push(c, c.edx);  // 00049AA5 push edx
        CallAt(c, 0x003E8690, 0x00049AAB);  // 00049AA6 call 0x003E8690
    }
    return Ret(c);  // 00049AAB ret
}

// SetRenderState_0004A9F0 (0004A9F0): (eax the state, edx its value) one of the copies of D3DDevice_SetRenderState (00047F30) in the shader code
void SetRenderState_0004A9F0(X86Context& c) {
    if (int32_t(c.eax) < int32_t(0x5Cu)) {  // 0004A9F3 jnl 0x0004AA01
        c.ecx = R32(c.eax * 4 + 0x831610u);  // 0004A9F5 mov ecx, [eax*4+0x831610]
        return Jump(c, 0x003E89F0);  // 0004A9FC jmp 0x003E89F0
    }
    if (int32_t(c.eax) < int32_t(0x88u)) {  // 0004AA06 jnl 0x0004AA1D
        c.ecx = R32(c.eax * 4 + 0x8313E0u);  // 0004AA08 mov ecx, [eax*4+0x8313E0]
        W32(0x3F8320u, R32(0x3F8320u) | c.ecx);  // 0004AA0F or [0x003F8320], ecx
        W32(c.eax * 4 + 0x3F8328u, c.edx);  // 0004AA15 mov [eax*4+0x3F8328], edx
        return Ret(c);  // 0004AA1C ret
    }
    if (c.eax != 0x88u) goto loc_0004AA26;  // jnz 0x0004AA26
    Push(c, c.edx);  // 0004AA1F push edx
    CallAt(c, 0x003E89C0, 0x0004AA25);  // 0004AA20 call 0x003E89C0
    return Ret(c);  // 0004AA25 ret
loc_0004AA26:
    if (c.eax == 0x89u) {  // 0004AA2B jnz 0x0004AA34
        Push(c, c.edx);  // 0004AA2D push edx
        CallAt(c, 0x003E8970, 0x0004AA33);  // 0004AA2E call 0x003E8970
        return Ret(c);  // 0004AA33 ret
    }
    if (c.eax == 0x8Au) {  // 0004AA39 jnz 0x0004AA42
        Push(c, c.edx);  // 0004AA3B push edx
        CallAt(c, 0x003E8090, 0x0004AA41);  // 0004AA3C call 0x003E8090
        return Ret(c);  // 0004AA41 ret
    }
    if (c.eax == 0x8Bu) {  // 0004AA47 jnz 0x0004AA50
        Push(c, c.edx);  // 0004AA49 push edx
        CallAt(c, 0x003E88A0, 0x0004AA4F);  // 0004AA4A call 0x003E88A0
        return Ret(c);  // 0004AA4F ret
    }
    if (c.eax == 0x8Cu) {  // 0004AA55 jnz 0x0004AA5E
        Push(c, c.edx);  // 0004AA57 push edx
        CallAt(c, 0x003E88F0, 0x0004AA5D);  // 0004AA58 call 0x003E88F0
        return Ret(c);  // 0004AA5D ret
    }
    if (c.eax == 0x8Du) {  // 0004AA63 jnz 0x0004AA6C
        Push(c, c.edx);  // 0004AA65 push edx
        CallAt(c, 0x003E8910, 0x0004AA6B);  // 0004AA66 call 0x003E8910
        return Ret(c);  // 0004AA6B ret
    }
    if (c.eax == 0x8Eu) {  // 0004AA71 jnz 0x0004AA7A
        Push(c, c.edx);  // 0004AA73 push edx
        CallAt(c, 0x003E81C0, 0x0004AA79);  // 0004AA74 call 0x003E81C0
        return Ret(c);  // 0004AA79 ret
    }
    if (c.eax == 0x8Fu) {  // 0004AA7F jnz 0x0004AA88
        Push(c, c.edx);  // 0004AA81 push edx
        CallAt(c, 0x003E8210, 0x0004AA87);  // 0004AA82 call 0x003E8210
        return Ret(c);  // 0004AA87 ret
    }
    if (c.eax == 0x90u) {  // 0004AA8D jnz 0x0004AA96
        Push(c, c.edx);  // 0004AA8F push edx
        CallAt(c, 0x003E82B0, 0x0004AA95);  // 0004AA90 call 0x003E82B0
        return Ret(c);  // 0004AA95 ret
    }
    if (c.eax == 0x91u) {  // 0004AA9B jnz 0x0004AAA4
        Push(c, c.edx);  // 0004AA9D push edx
        CallAt(c, 0x003E8360, 0x0004AAA3);  // 0004AA9E call 0x003E8360
        return Ret(c);  // 0004AAA3 ret
    }
    if (c.eax == 0x93u) {  // 0004AAA9 jnz 0x0004AAB2
        Push(c, c.edx);  // 0004AAAB push edx
        CallAt(c, 0x003E80F0, 0x0004AAB1);  // 0004AAAC call 0x003E80F0
        return Ret(c);  // 0004AAB1 ret
    }
    if (c.eax == 0x92u) {  // 0004AAB7 jnz 0x0004AAC0
        Push(c, c.edx);  // 0004AAB9 push edx
        CallAt(c, 0x003E8170, 0x0004AABF);  // 0004AABA call 0x003E8170
        return Ret(c);  // 0004AABF ret
    }
    if (c.eax == 0x94u) {  // 0004AAC5 jnz 0x0004AACE
        Push(c, c.edx);  // 0004AAC7 push edx
        CallAt(c, 0x003E83E0, 0x0004AACD);  // 0004AAC8 call 0x003E83E0
        return Ret(c);  // 0004AACD ret
    }
    if (c.eax == 0x95u) {  // 0004AAD3 jnz 0x0004AADC
        Push(c, c.edx);  // 0004AAD5 push edx
        CallAt(c, 0x003E86B0, 0x0004AADB);  // 0004AAD6 call 0x003E86B0
        return Ret(c);  // 0004AADB ret
    }
    if (c.eax == 0x96u) {  // 0004AAE1 jnz 0x0004AAEA
        Push(c, c.edx);  // 0004AAE3 push edx
        CallAt(c, 0x003E8840, 0x0004AAE9);  // 0004AAE4 call 0x003E8840
        return Ret(c);  // 0004AAE9 ret
    }
    if (c.eax == 0x97u) {  // 0004AAEF jnz 0x0004AAF8
        Push(c, c.edx);  // 0004AAF1 push edx
        CallAt(c, 0x003E8010, 0x0004AAF7);  // 0004AAF2 call 0x003E8010
        return Ret(c);  // 0004AAF7 ret
    }
    if (c.eax == 0x98u) {  // 0004AAFD jnz 0x0004AB06
        Push(c, c.edx);  // 0004AAFF push edx
        CallAt(c, 0x003E87C0, 0x0004AB05);  // 0004AB00 call 0x003E87C0
        return Ret(c);  // 0004AB05 ret
    }
    if (c.eax == 0x99u) {  // 0004AB0B jnz 0x0004AB14
        Push(c, c.edx);  // 0004AB0D push edx
        CallAt(c, 0x003E8800, 0x0004AB13);  // 0004AB0E call 0x003E8800
        return Ret(c);  // 0004AB13 ret
    }
    if (c.eax == 0x9Au) {  // 0004AB19 jnz 0x0004AB22
        Push(c, c.edx);  // 0004AB1B push edx
        CallAt(c, 0x003E8760, 0x0004AB21);  // 0004AB1C call 0x003E8760
        return Ret(c);  // 0004AB21 ret
    }
    if (c.eax == 0x9Bu) {  // 0004AB27 jnz 0x0004AB30
        Push(c, c.edx);  // 0004AB29 push edx
        CallAt(c, 0x003E8790, 0x0004AB2F);  // 0004AB2A call 0x003E8790
        return Ret(c);  // 0004AB2F ret
    }
    if (c.eax == 0x9Cu) {  // 0004AB35 jnz 0x0004AB3E
        Push(c, c.edx);  // 0004AB37 push edx
        CallAt(c, 0x003E8050, 0x0004AB3D);  // 0004AB38 call 0x003E8050
        return Ret(c);  // 0004AB3D ret
    }
    if (c.eax == 0x9Du) {  // 0004AB43 jnz 0x0004AB4C
        Push(c, c.edx);  // 0004AB45 push edx
        CallAt(c, 0x003E8440, 0x0004AB4B);  // 0004AB46 call 0x003E8440
        return Ret(c);  // 0004AB4B ret
    }
    if (c.eax == 0x9Eu) {  // 0004AB51 jnz 0x0004AB5A
        Push(c, c.edx);  // 0004AB53 push edx
        CallAt(c, 0x003E8820, 0x0004AB59);  // 0004AB54 call 0x003E8820
        return Ret(c);  // 0004AB59 ret
    }
    if (c.eax == 0x9Fu) {  // 0004AB5F jnz 0x0004AB68
        Push(c, c.edx);  // 0004AB61 push edx
        CallAt(c, 0x003E84B0, 0x0004AB67);  // 0004AB62 call 0x003E84B0
        return Ret(c);  // 0004AB67 ret
    }
    if (c.eax == 0xA0u) {  // 0004AB6D jnz 0x0004AB76
        Push(c, c.edx);  // 0004AB6F push edx
        CallAt(c, 0x003E8530, 0x0004AB75);  // 0004AB70 call 0x003E8530
        return Ret(c);  // 0004AB75 ret
    }
    if (c.eax == 0xA1u) {  // 0004AB7B jnz 0x0004AB84
        Push(c, c.edx);  // 0004AB7D push edx
        CallAt(c, 0x003E8570, 0x0004AB83);  // 0004AB7E call 0x003E8570
        return Ret(c);  // 0004AB83 ret
    }
    if (c.eax == 0xA2u) {  // 0004AB89 jnz 0x0004AB92
        Push(c, c.edx);  // 0004AB8B push edx
        CallAt(c, 0x003E85E0, 0x0004AB91);  // 0004AB8C call 0x003E85E0
        return Ret(c);  // 0004AB91 ret
    }
    if (c.eax == 0xA3u) {  // 0004AB97 jnz 0x0004ABA0
        Push(c, c.edx);  // 0004AB99 push edx
        CallAt(c, 0x003E8650, 0x0004AB9F);  // 0004AB9A call 0x003E8650
        return Ret(c);  // 0004AB9F ret
    }
    if (c.eax == 0xA4u) {  // 0004ABA5 jnz 0x0004ABAE
        Push(c, c.edx);  // 0004ABA7 push edx
        CallAt(c, 0x003E8670, 0x0004ABAD);  // 0004ABA8 call 0x003E8670
        return Ret(c);  // 0004ABAD ret
    }
    if (c.eax == 0xA5u) {  // 0004ABB3 jnz 0x0004ABBB
        Push(c, c.edx);  // 0004ABB5 push edx
        CallAt(c, 0x003E8690, 0x0004ABBB);  // 0004ABB6 call 0x003E8690
    }
    return Ret(c);  // 0004ABBB ret
}

// SetRenderState_0004B170 (0004B170): (eax the state, edx its value) one of the copies of D3DDevice_SetRenderState (00047F30) in the shader code
void SetRenderState_0004B170(X86Context& c) {
    if (int32_t(c.eax) < int32_t(0x5Cu)) {  // 0004B173 jnl 0x0004B181
        c.ecx = R32(c.eax * 4 + 0x831610u);  // 0004B175 mov ecx, [eax*4+0x831610]
        return Jump(c, 0x003E89F0);  // 0004B17C jmp 0x003E89F0
    }
    if (int32_t(c.eax) < int32_t(0x88u)) {  // 0004B186 jnl 0x0004B19D
        c.ecx = R32(c.eax * 4 + 0x8313E0u);  // 0004B188 mov ecx, [eax*4+0x8313E0]
        W32(0x3F8320u, R32(0x3F8320u) | c.ecx);  // 0004B18F or [0x003F8320], ecx
        W32(c.eax * 4 + 0x3F8328u, c.edx);  // 0004B195 mov [eax*4+0x3F8328], edx
        return Ret(c);  // 0004B19C ret
    }
    if (c.eax != 0x88u) goto loc_0004B1A6;  // jnz 0x0004B1A6
    Push(c, c.edx);  // 0004B19F push edx
    CallAt(c, 0x003E89C0, 0x0004B1A5);  // 0004B1A0 call 0x003E89C0
    return Ret(c);  // 0004B1A5 ret
loc_0004B1A6:
    if (c.eax == 0x89u) {  // 0004B1AB jnz 0x0004B1B4
        Push(c, c.edx);  // 0004B1AD push edx
        CallAt(c, 0x003E8970, 0x0004B1B3);  // 0004B1AE call 0x003E8970
        return Ret(c);  // 0004B1B3 ret
    }
    if (c.eax == 0x8Au) {  // 0004B1B9 jnz 0x0004B1C2
        Push(c, c.edx);  // 0004B1BB push edx
        CallAt(c, 0x003E8090, 0x0004B1C1);  // 0004B1BC call 0x003E8090
        return Ret(c);  // 0004B1C1 ret
    }
    if (c.eax == 0x8Bu) {  // 0004B1C7 jnz 0x0004B1D0
        Push(c, c.edx);  // 0004B1C9 push edx
        CallAt(c, 0x003E88A0, 0x0004B1CF);  // 0004B1CA call 0x003E88A0
        return Ret(c);  // 0004B1CF ret
    }
    if (c.eax == 0x8Cu) {  // 0004B1D5 jnz 0x0004B1DE
        Push(c, c.edx);  // 0004B1D7 push edx
        CallAt(c, 0x003E88F0, 0x0004B1DD);  // 0004B1D8 call 0x003E88F0
        return Ret(c);  // 0004B1DD ret
    }
    if (c.eax == 0x8Du) {  // 0004B1E3 jnz 0x0004B1EC
        Push(c, c.edx);  // 0004B1E5 push edx
        CallAt(c, 0x003E8910, 0x0004B1EB);  // 0004B1E6 call 0x003E8910
        return Ret(c);  // 0004B1EB ret
    }
    if (c.eax == 0x8Eu) {  // 0004B1F1 jnz 0x0004B1FA
        Push(c, c.edx);  // 0004B1F3 push edx
        CallAt(c, 0x003E81C0, 0x0004B1F9);  // 0004B1F4 call 0x003E81C0
        return Ret(c);  // 0004B1F9 ret
    }
    if (c.eax == 0x8Fu) {  // 0004B1FF jnz 0x0004B208
        Push(c, c.edx);  // 0004B201 push edx
        CallAt(c, 0x003E8210, 0x0004B207);  // 0004B202 call 0x003E8210
        return Ret(c);  // 0004B207 ret
    }
    if (c.eax == 0x90u) {  // 0004B20D jnz 0x0004B216
        Push(c, c.edx);  // 0004B20F push edx
        CallAt(c, 0x003E82B0, 0x0004B215);  // 0004B210 call 0x003E82B0
        return Ret(c);  // 0004B215 ret
    }
    if (c.eax == 0x91u) {  // 0004B21B jnz 0x0004B224
        Push(c, c.edx);  // 0004B21D push edx
        CallAt(c, 0x003E8360, 0x0004B223);  // 0004B21E call 0x003E8360
        return Ret(c);  // 0004B223 ret
    }
    if (c.eax == 0x93u) {  // 0004B229 jnz 0x0004B232
        Push(c, c.edx);  // 0004B22B push edx
        CallAt(c, 0x003E80F0, 0x0004B231);  // 0004B22C call 0x003E80F0
        return Ret(c);  // 0004B231 ret
    }
    if (c.eax == 0x92u) {  // 0004B237 jnz 0x0004B240
        Push(c, c.edx);  // 0004B239 push edx
        CallAt(c, 0x003E8170, 0x0004B23F);  // 0004B23A call 0x003E8170
        return Ret(c);  // 0004B23F ret
    }
    if (c.eax == 0x94u) {  // 0004B245 jnz 0x0004B24E
        Push(c, c.edx);  // 0004B247 push edx
        CallAt(c, 0x003E83E0, 0x0004B24D);  // 0004B248 call 0x003E83E0
        return Ret(c);  // 0004B24D ret
    }
    if (c.eax == 0x95u) {  // 0004B253 jnz 0x0004B25C
        Push(c, c.edx);  // 0004B255 push edx
        CallAt(c, 0x003E86B0, 0x0004B25B);  // 0004B256 call 0x003E86B0
        return Ret(c);  // 0004B25B ret
    }
    if (c.eax == 0x96u) {  // 0004B261 jnz 0x0004B26A
        Push(c, c.edx);  // 0004B263 push edx
        CallAt(c, 0x003E8840, 0x0004B269);  // 0004B264 call 0x003E8840
        return Ret(c);  // 0004B269 ret
    }
    if (c.eax == 0x97u) {  // 0004B26F jnz 0x0004B278
        Push(c, c.edx);  // 0004B271 push edx
        CallAt(c, 0x003E8010, 0x0004B277);  // 0004B272 call 0x003E8010
        return Ret(c);  // 0004B277 ret
    }
    if (c.eax == 0x98u) {  // 0004B27D jnz 0x0004B286
        Push(c, c.edx);  // 0004B27F push edx
        CallAt(c, 0x003E87C0, 0x0004B285);  // 0004B280 call 0x003E87C0
        return Ret(c);  // 0004B285 ret
    }
    if (c.eax == 0x99u) {  // 0004B28B jnz 0x0004B294
        Push(c, c.edx);  // 0004B28D push edx
        CallAt(c, 0x003E8800, 0x0004B293);  // 0004B28E call 0x003E8800
        return Ret(c);  // 0004B293 ret
    }
    if (c.eax == 0x9Au) {  // 0004B299 jnz 0x0004B2A2
        Push(c, c.edx);  // 0004B29B push edx
        CallAt(c, 0x003E8760, 0x0004B2A1);  // 0004B29C call 0x003E8760
        return Ret(c);  // 0004B2A1 ret
    }
    if (c.eax == 0x9Bu) {  // 0004B2A7 jnz 0x0004B2B0
        Push(c, c.edx);  // 0004B2A9 push edx
        CallAt(c, 0x003E8790, 0x0004B2AF);  // 0004B2AA call 0x003E8790
        return Ret(c);  // 0004B2AF ret
    }
    if (c.eax == 0x9Cu) {  // 0004B2B5 jnz 0x0004B2BE
        Push(c, c.edx);  // 0004B2B7 push edx
        CallAt(c, 0x003E8050, 0x0004B2BD);  // 0004B2B8 call 0x003E8050
        return Ret(c);  // 0004B2BD ret
    }
    if (c.eax == 0x9Du) {  // 0004B2C3 jnz 0x0004B2CC
        Push(c, c.edx);  // 0004B2C5 push edx
        CallAt(c, 0x003E8440, 0x0004B2CB);  // 0004B2C6 call 0x003E8440
        return Ret(c);  // 0004B2CB ret
    }
    if (c.eax == 0x9Eu) {  // 0004B2D1 jnz 0x0004B2DA
        Push(c, c.edx);  // 0004B2D3 push edx
        CallAt(c, 0x003E8820, 0x0004B2D9);  // 0004B2D4 call 0x003E8820
        return Ret(c);  // 0004B2D9 ret
    }
    if (c.eax == 0x9Fu) {  // 0004B2DF jnz 0x0004B2E8
        Push(c, c.edx);  // 0004B2E1 push edx
        CallAt(c, 0x003E84B0, 0x0004B2E7);  // 0004B2E2 call 0x003E84B0
        return Ret(c);  // 0004B2E7 ret
    }
    if (c.eax == 0xA0u) {  // 0004B2ED jnz 0x0004B2F6
        Push(c, c.edx);  // 0004B2EF push edx
        CallAt(c, 0x003E8530, 0x0004B2F5);  // 0004B2F0 call 0x003E8530
        return Ret(c);  // 0004B2F5 ret
    }
    if (c.eax == 0xA1u) {  // 0004B2FB jnz 0x0004B304
        Push(c, c.edx);  // 0004B2FD push edx
        CallAt(c, 0x003E8570, 0x0004B303);  // 0004B2FE call 0x003E8570
        return Ret(c);  // 0004B303 ret
    }
    if (c.eax == 0xA2u) {  // 0004B309 jnz 0x0004B312
        Push(c, c.edx);  // 0004B30B push edx
        CallAt(c, 0x003E85E0, 0x0004B311);  // 0004B30C call 0x003E85E0
        return Ret(c);  // 0004B311 ret
    }
    if (c.eax == 0xA3u) {  // 0004B317 jnz 0x0004B320
        Push(c, c.edx);  // 0004B319 push edx
        CallAt(c, 0x003E8650, 0x0004B31F);  // 0004B31A call 0x003E8650
        return Ret(c);  // 0004B31F ret
    }
    if (c.eax == 0xA4u) {  // 0004B325 jnz 0x0004B32E
        Push(c, c.edx);  // 0004B327 push edx
        CallAt(c, 0x003E8670, 0x0004B32D);  // 0004B328 call 0x003E8670
        return Ret(c);  // 0004B32D ret
    }
    if (c.eax == 0xA5u) {  // 0004B333 jnz 0x0004B33B
        Push(c, c.edx);  // 0004B335 push edx
        CallAt(c, 0x003E8690, 0x0004B33B);  // 0004B336 call 0x003E8690
    }
    return Ret(c);  // 0004B33B ret
}

// SetRenderState_0004B930 (0004B930): (eax the state, edx its value) one of the copies of D3DDevice_SetRenderState (00047F30) in the shader code
void SetRenderState_0004B930(X86Context& c) {
    if (int32_t(c.eax) < int32_t(0x5Cu)) {  // 0004B933 jnl 0x0004B941
        c.ecx = R32(c.eax * 4 + 0x831610u);  // 0004B935 mov ecx, [eax*4+0x831610]
        return Jump(c, 0x003E89F0);  // 0004B93C jmp 0x003E89F0
    }
    if (int32_t(c.eax) < int32_t(0x88u)) {  // 0004B946 jnl 0x0004B95D
        c.ecx = R32(c.eax * 4 + 0x8313E0u);  // 0004B948 mov ecx, [eax*4+0x8313E0]
        W32(0x3F8320u, R32(0x3F8320u) | c.ecx);  // 0004B94F or [0x003F8320], ecx
        W32(c.eax * 4 + 0x3F8328u, c.edx);  // 0004B955 mov [eax*4+0x3F8328], edx
        return Ret(c);  // 0004B95C ret
    }
    if (c.eax != 0x88u) goto loc_0004B966;  // jnz 0x0004B966
    Push(c, c.edx);  // 0004B95F push edx
    CallAt(c, 0x003E89C0, 0x0004B965);  // 0004B960 call 0x003E89C0
    return Ret(c);  // 0004B965 ret
loc_0004B966:
    if (c.eax == 0x89u) {  // 0004B96B jnz 0x0004B974
        Push(c, c.edx);  // 0004B96D push edx
        CallAt(c, 0x003E8970, 0x0004B973);  // 0004B96E call 0x003E8970
        return Ret(c);  // 0004B973 ret
    }
    if (c.eax == 0x8Au) {  // 0004B979 jnz 0x0004B982
        Push(c, c.edx);  // 0004B97B push edx
        CallAt(c, 0x003E8090, 0x0004B981);  // 0004B97C call 0x003E8090
        return Ret(c);  // 0004B981 ret
    }
    if (c.eax == 0x8Bu) {  // 0004B987 jnz 0x0004B990
        Push(c, c.edx);  // 0004B989 push edx
        CallAt(c, 0x003E88A0, 0x0004B98F);  // 0004B98A call 0x003E88A0
        return Ret(c);  // 0004B98F ret
    }
    if (c.eax == 0x8Cu) {  // 0004B995 jnz 0x0004B99E
        Push(c, c.edx);  // 0004B997 push edx
        CallAt(c, 0x003E88F0, 0x0004B99D);  // 0004B998 call 0x003E88F0
        return Ret(c);  // 0004B99D ret
    }
    if (c.eax == 0x8Du) {  // 0004B9A3 jnz 0x0004B9AC
        Push(c, c.edx);  // 0004B9A5 push edx
        CallAt(c, 0x003E8910, 0x0004B9AB);  // 0004B9A6 call 0x003E8910
        return Ret(c);  // 0004B9AB ret
    }
    if (c.eax == 0x8Eu) {  // 0004B9B1 jnz 0x0004B9BA
        Push(c, c.edx);  // 0004B9B3 push edx
        CallAt(c, 0x003E81C0, 0x0004B9B9);  // 0004B9B4 call 0x003E81C0
        return Ret(c);  // 0004B9B9 ret
    }
    if (c.eax == 0x8Fu) {  // 0004B9BF jnz 0x0004B9C8
        Push(c, c.edx);  // 0004B9C1 push edx
        CallAt(c, 0x003E8210, 0x0004B9C7);  // 0004B9C2 call 0x003E8210
        return Ret(c);  // 0004B9C7 ret
    }
    if (c.eax == 0x90u) {  // 0004B9CD jnz 0x0004B9D6
        Push(c, c.edx);  // 0004B9CF push edx
        CallAt(c, 0x003E82B0, 0x0004B9D5);  // 0004B9D0 call 0x003E82B0
        return Ret(c);  // 0004B9D5 ret
    }
    if (c.eax == 0x91u) {  // 0004B9DB jnz 0x0004B9E4
        Push(c, c.edx);  // 0004B9DD push edx
        CallAt(c, 0x003E8360, 0x0004B9E3);  // 0004B9DE call 0x003E8360
        return Ret(c);  // 0004B9E3 ret
    }
    if (c.eax == 0x93u) {  // 0004B9E9 jnz 0x0004B9F2
        Push(c, c.edx);  // 0004B9EB push edx
        CallAt(c, 0x003E80F0, 0x0004B9F1);  // 0004B9EC call 0x003E80F0
        return Ret(c);  // 0004B9F1 ret
    }
    if (c.eax == 0x92u) {  // 0004B9F7 jnz 0x0004BA00
        Push(c, c.edx);  // 0004B9F9 push edx
        CallAt(c, 0x003E8170, 0x0004B9FF);  // 0004B9FA call 0x003E8170
        return Ret(c);  // 0004B9FF ret
    }
    if (c.eax == 0x94u) {  // 0004BA05 jnz 0x0004BA0E
        Push(c, c.edx);  // 0004BA07 push edx
        CallAt(c, 0x003E83E0, 0x0004BA0D);  // 0004BA08 call 0x003E83E0
        return Ret(c);  // 0004BA0D ret
    }
    if (c.eax == 0x95u) {  // 0004BA13 jnz 0x0004BA1C
        Push(c, c.edx);  // 0004BA15 push edx
        CallAt(c, 0x003E86B0, 0x0004BA1B);  // 0004BA16 call 0x003E86B0
        return Ret(c);  // 0004BA1B ret
    }
    if (c.eax == 0x96u) {  // 0004BA21 jnz 0x0004BA2A
        Push(c, c.edx);  // 0004BA23 push edx
        CallAt(c, 0x003E8840, 0x0004BA29);  // 0004BA24 call 0x003E8840
        return Ret(c);  // 0004BA29 ret
    }
    if (c.eax == 0x97u) {  // 0004BA2F jnz 0x0004BA38
        Push(c, c.edx);  // 0004BA31 push edx
        CallAt(c, 0x003E8010, 0x0004BA37);  // 0004BA32 call 0x003E8010
        return Ret(c);  // 0004BA37 ret
    }
    if (c.eax == 0x98u) {  // 0004BA3D jnz 0x0004BA46
        Push(c, c.edx);  // 0004BA3F push edx
        CallAt(c, 0x003E87C0, 0x0004BA45);  // 0004BA40 call 0x003E87C0
        return Ret(c);  // 0004BA45 ret
    }
    if (c.eax == 0x99u) {  // 0004BA4B jnz 0x0004BA54
        Push(c, c.edx);  // 0004BA4D push edx
        CallAt(c, 0x003E8800, 0x0004BA53);  // 0004BA4E call 0x003E8800
        return Ret(c);  // 0004BA53 ret
    }
    if (c.eax == 0x9Au) {  // 0004BA59 jnz 0x0004BA62
        Push(c, c.edx);  // 0004BA5B push edx
        CallAt(c, 0x003E8760, 0x0004BA61);  // 0004BA5C call 0x003E8760
        return Ret(c);  // 0004BA61 ret
    }
    if (c.eax == 0x9Bu) {  // 0004BA67 jnz 0x0004BA70
        Push(c, c.edx);  // 0004BA69 push edx
        CallAt(c, 0x003E8790, 0x0004BA6F);  // 0004BA6A call 0x003E8790
        return Ret(c);  // 0004BA6F ret
    }
    if (c.eax == 0x9Cu) {  // 0004BA75 jnz 0x0004BA7E
        Push(c, c.edx);  // 0004BA77 push edx
        CallAt(c, 0x003E8050, 0x0004BA7D);  // 0004BA78 call 0x003E8050
        return Ret(c);  // 0004BA7D ret
    }
    if (c.eax == 0x9Du) {  // 0004BA83 jnz 0x0004BA8C
        Push(c, c.edx);  // 0004BA85 push edx
        CallAt(c, 0x003E8440, 0x0004BA8B);  // 0004BA86 call 0x003E8440
        return Ret(c);  // 0004BA8B ret
    }
    if (c.eax == 0x9Eu) {  // 0004BA91 jnz 0x0004BA9A
        Push(c, c.edx);  // 0004BA93 push edx
        CallAt(c, 0x003E8820, 0x0004BA99);  // 0004BA94 call 0x003E8820
        return Ret(c);  // 0004BA99 ret
    }
    if (c.eax == 0x9Fu) {  // 0004BA9F jnz 0x0004BAA8
        Push(c, c.edx);  // 0004BAA1 push edx
        CallAt(c, 0x003E84B0, 0x0004BAA7);  // 0004BAA2 call 0x003E84B0
        return Ret(c);  // 0004BAA7 ret
    }
    if (c.eax == 0xA0u) {  // 0004BAAD jnz 0x0004BAB6
        Push(c, c.edx);  // 0004BAAF push edx
        CallAt(c, 0x003E8530, 0x0004BAB5);  // 0004BAB0 call 0x003E8530
        return Ret(c);  // 0004BAB5 ret
    }
    if (c.eax == 0xA1u) {  // 0004BABB jnz 0x0004BAC4
        Push(c, c.edx);  // 0004BABD push edx
        CallAt(c, 0x003E8570, 0x0004BAC3);  // 0004BABE call 0x003E8570
        return Ret(c);  // 0004BAC3 ret
    }
    if (c.eax == 0xA2u) {  // 0004BAC9 jnz 0x0004BAD2
        Push(c, c.edx);  // 0004BACB push edx
        CallAt(c, 0x003E85E0, 0x0004BAD1);  // 0004BACC call 0x003E85E0
        return Ret(c);  // 0004BAD1 ret
    }
    if (c.eax == 0xA3u) {  // 0004BAD7 jnz 0x0004BAE0
        Push(c, c.edx);  // 0004BAD9 push edx
        CallAt(c, 0x003E8650, 0x0004BADF);  // 0004BADA call 0x003E8650
        return Ret(c);  // 0004BADF ret
    }
    if (c.eax == 0xA4u) {  // 0004BAE5 jnz 0x0004BAEE
        Push(c, c.edx);  // 0004BAE7 push edx
        CallAt(c, 0x003E8670, 0x0004BAED);  // 0004BAE8 call 0x003E8670
        return Ret(c);  // 0004BAED ret
    }
    if (c.eax == 0xA5u) {  // 0004BAF3 jnz 0x0004BAFB
        Push(c, c.edx);  // 0004BAF5 push edx
        CallAt(c, 0x003E8690, 0x0004BAFB);  // 0004BAF6 call 0x003E8690
    }
    return Ret(c);  // 0004BAFB ret
}

// SetRenderState_0004C070 (0004C070): (eax the state, edx its value) one of the copies of D3DDevice_SetRenderState (00047F30) in the shader code
void SetRenderState_0004C070(X86Context& c) {
    if (int32_t(c.eax) < int32_t(0x5Cu)) {  // 0004C073 jnl 0x0004C081
        c.ecx = R32(c.eax * 4 + 0x831610u);  // 0004C075 mov ecx, [eax*4+0x831610]
        return Jump(c, 0x003E89F0);  // 0004C07C jmp 0x003E89F0
    }
    if (int32_t(c.eax) < int32_t(0x88u)) {  // 0004C086 jnl 0x0004C09D
        c.ecx = R32(c.eax * 4 + 0x8313E0u);  // 0004C088 mov ecx, [eax*4+0x8313E0]
        W32(0x3F8320u, R32(0x3F8320u) | c.ecx);  // 0004C08F or [0x003F8320], ecx
        W32(c.eax * 4 + 0x3F8328u, c.edx);  // 0004C095 mov [eax*4+0x3F8328], edx
        return Ret(c);  // 0004C09C ret
    }
    if (c.eax != 0x88u) goto loc_0004C0A6;  // jnz 0x0004C0A6
    Push(c, c.edx);  // 0004C09F push edx
    CallAt(c, 0x003E89C0, 0x0004C0A5);  // 0004C0A0 call 0x003E89C0
    return Ret(c);  // 0004C0A5 ret
loc_0004C0A6:
    if (c.eax == 0x89u) {  // 0004C0AB jnz 0x0004C0B4
        Push(c, c.edx);  // 0004C0AD push edx
        CallAt(c, 0x003E8970, 0x0004C0B3);  // 0004C0AE call 0x003E8970
        return Ret(c);  // 0004C0B3 ret
    }
    if (c.eax == 0x8Au) {  // 0004C0B9 jnz 0x0004C0C2
        Push(c, c.edx);  // 0004C0BB push edx
        CallAt(c, 0x003E8090, 0x0004C0C1);  // 0004C0BC call 0x003E8090
        return Ret(c);  // 0004C0C1 ret
    }
    if (c.eax == 0x8Bu) {  // 0004C0C7 jnz 0x0004C0D0
        Push(c, c.edx);  // 0004C0C9 push edx
        CallAt(c, 0x003E88A0, 0x0004C0CF);  // 0004C0CA call 0x003E88A0
        return Ret(c);  // 0004C0CF ret
    }
    if (c.eax == 0x8Cu) {  // 0004C0D5 jnz 0x0004C0DE
        Push(c, c.edx);  // 0004C0D7 push edx
        CallAt(c, 0x003E88F0, 0x0004C0DD);  // 0004C0D8 call 0x003E88F0
        return Ret(c);  // 0004C0DD ret
    }
    if (c.eax == 0x8Du) {  // 0004C0E3 jnz 0x0004C0EC
        Push(c, c.edx);  // 0004C0E5 push edx
        CallAt(c, 0x003E8910, 0x0004C0EB);  // 0004C0E6 call 0x003E8910
        return Ret(c);  // 0004C0EB ret
    }
    if (c.eax == 0x8Eu) {  // 0004C0F1 jnz 0x0004C0FA
        Push(c, c.edx);  // 0004C0F3 push edx
        CallAt(c, 0x003E81C0, 0x0004C0F9);  // 0004C0F4 call 0x003E81C0
        return Ret(c);  // 0004C0F9 ret
    }
    if (c.eax == 0x8Fu) {  // 0004C0FF jnz 0x0004C108
        Push(c, c.edx);  // 0004C101 push edx
        CallAt(c, 0x003E8210, 0x0004C107);  // 0004C102 call 0x003E8210
        return Ret(c);  // 0004C107 ret
    }
    if (c.eax == 0x90u) {  // 0004C10D jnz 0x0004C116
        Push(c, c.edx);  // 0004C10F push edx
        CallAt(c, 0x003E82B0, 0x0004C115);  // 0004C110 call 0x003E82B0
        return Ret(c);  // 0004C115 ret
    }
    if (c.eax == 0x91u) {  // 0004C11B jnz 0x0004C124
        Push(c, c.edx);  // 0004C11D push edx
        CallAt(c, 0x003E8360, 0x0004C123);  // 0004C11E call 0x003E8360
        return Ret(c);  // 0004C123 ret
    }
    if (c.eax == 0x93u) {  // 0004C129 jnz 0x0004C132
        Push(c, c.edx);  // 0004C12B push edx
        CallAt(c, 0x003E80F0, 0x0004C131);  // 0004C12C call 0x003E80F0
        return Ret(c);  // 0004C131 ret
    }
    if (c.eax == 0x92u) {  // 0004C137 jnz 0x0004C140
        Push(c, c.edx);  // 0004C139 push edx
        CallAt(c, 0x003E8170, 0x0004C13F);  // 0004C13A call 0x003E8170
        return Ret(c);  // 0004C13F ret
    }
    if (c.eax == 0x94u) {  // 0004C145 jnz 0x0004C14E
        Push(c, c.edx);  // 0004C147 push edx
        CallAt(c, 0x003E83E0, 0x0004C14D);  // 0004C148 call 0x003E83E0
        return Ret(c);  // 0004C14D ret
    }
    if (c.eax == 0x95u) {  // 0004C153 jnz 0x0004C15C
        Push(c, c.edx);  // 0004C155 push edx
        CallAt(c, 0x003E86B0, 0x0004C15B);  // 0004C156 call 0x003E86B0
        return Ret(c);  // 0004C15B ret
    }
    if (c.eax == 0x96u) {  // 0004C161 jnz 0x0004C16A
        Push(c, c.edx);  // 0004C163 push edx
        CallAt(c, 0x003E8840, 0x0004C169);  // 0004C164 call 0x003E8840
        return Ret(c);  // 0004C169 ret
    }
    if (c.eax == 0x97u) {  // 0004C16F jnz 0x0004C178
        Push(c, c.edx);  // 0004C171 push edx
        CallAt(c, 0x003E8010, 0x0004C177);  // 0004C172 call 0x003E8010
        return Ret(c);  // 0004C177 ret
    }
    if (c.eax == 0x98u) {  // 0004C17D jnz 0x0004C186
        Push(c, c.edx);  // 0004C17F push edx
        CallAt(c, 0x003E87C0, 0x0004C185);  // 0004C180 call 0x003E87C0
        return Ret(c);  // 0004C185 ret
    }
    if (c.eax == 0x99u) {  // 0004C18B jnz 0x0004C194
        Push(c, c.edx);  // 0004C18D push edx
        CallAt(c, 0x003E8800, 0x0004C193);  // 0004C18E call 0x003E8800
        return Ret(c);  // 0004C193 ret
    }
    if (c.eax == 0x9Au) {  // 0004C199 jnz 0x0004C1A2
        Push(c, c.edx);  // 0004C19B push edx
        CallAt(c, 0x003E8760, 0x0004C1A1);  // 0004C19C call 0x003E8760
        return Ret(c);  // 0004C1A1 ret
    }
    if (c.eax == 0x9Bu) {  // 0004C1A7 jnz 0x0004C1B0
        Push(c, c.edx);  // 0004C1A9 push edx
        CallAt(c, 0x003E8790, 0x0004C1AF);  // 0004C1AA call 0x003E8790
        return Ret(c);  // 0004C1AF ret
    }
    if (c.eax == 0x9Cu) {  // 0004C1B5 jnz 0x0004C1BE
        Push(c, c.edx);  // 0004C1B7 push edx
        CallAt(c, 0x003E8050, 0x0004C1BD);  // 0004C1B8 call 0x003E8050
        return Ret(c);  // 0004C1BD ret
    }
    if (c.eax == 0x9Du) {  // 0004C1C3 jnz 0x0004C1CC
        Push(c, c.edx);  // 0004C1C5 push edx
        CallAt(c, 0x003E8440, 0x0004C1CB);  // 0004C1C6 call 0x003E8440
        return Ret(c);  // 0004C1CB ret
    }
    if (c.eax == 0x9Eu) {  // 0004C1D1 jnz 0x0004C1DA
        Push(c, c.edx);  // 0004C1D3 push edx
        CallAt(c, 0x003E8820, 0x0004C1D9);  // 0004C1D4 call 0x003E8820
        return Ret(c);  // 0004C1D9 ret
    }
    if (c.eax == 0x9Fu) {  // 0004C1DF jnz 0x0004C1E8
        Push(c, c.edx);  // 0004C1E1 push edx
        CallAt(c, 0x003E84B0, 0x0004C1E7);  // 0004C1E2 call 0x003E84B0
        return Ret(c);  // 0004C1E7 ret
    }
    if (c.eax == 0xA0u) {  // 0004C1ED jnz 0x0004C1F6
        Push(c, c.edx);  // 0004C1EF push edx
        CallAt(c, 0x003E8530, 0x0004C1F5);  // 0004C1F0 call 0x003E8530
        return Ret(c);  // 0004C1F5 ret
    }
    if (c.eax == 0xA1u) {  // 0004C1FB jnz 0x0004C204
        Push(c, c.edx);  // 0004C1FD push edx
        CallAt(c, 0x003E8570, 0x0004C203);  // 0004C1FE call 0x003E8570
        return Ret(c);  // 0004C203 ret
    }
    if (c.eax == 0xA2u) {  // 0004C209 jnz 0x0004C212
        Push(c, c.edx);  // 0004C20B push edx
        CallAt(c, 0x003E85E0, 0x0004C211);  // 0004C20C call 0x003E85E0
        return Ret(c);  // 0004C211 ret
    }
    if (c.eax == 0xA3u) {  // 0004C217 jnz 0x0004C220
        Push(c, c.edx);  // 0004C219 push edx
        CallAt(c, 0x003E8650, 0x0004C21F);  // 0004C21A call 0x003E8650
        return Ret(c);  // 0004C21F ret
    }
    if (c.eax == 0xA4u) {  // 0004C225 jnz 0x0004C22E
        Push(c, c.edx);  // 0004C227 push edx
        CallAt(c, 0x003E8670, 0x0004C22D);  // 0004C228 call 0x003E8670
        return Ret(c);  // 0004C22D ret
    }
    if (c.eax == 0xA5u) {  // 0004C233 jnz 0x0004C23B
        Push(c, c.edx);  // 0004C235 push edx
        CallAt(c, 0x003E8690, 0x0004C23B);  // 0004C236 call 0x003E8690
    }
    return Ret(c);  // 0004C23B ret
}

// SetRenderState_0004C7E0 (0004C7E0): (eax the state, edx its value) one of the copies of D3DDevice_SetRenderState (00047F30) in the shader code
void SetRenderState_0004C7E0(X86Context& c) {
    if (int32_t(c.eax) < int32_t(0x5Cu)) {  // 0004C7E3 jnl 0x0004C7F1
        c.ecx = R32(c.eax * 4 + 0x831610u);  // 0004C7E5 mov ecx, [eax*4+0x831610]
        return Jump(c, 0x003E89F0);  // 0004C7EC jmp 0x003E89F0
    }
    if (int32_t(c.eax) < int32_t(0x88u)) {  // 0004C7F6 jnl 0x0004C80D
        c.ecx = R32(c.eax * 4 + 0x8313E0u);  // 0004C7F8 mov ecx, [eax*4+0x8313E0]
        W32(0x3F8320u, R32(0x3F8320u) | c.ecx);  // 0004C7FF or [0x003F8320], ecx
        W32(c.eax * 4 + 0x3F8328u, c.edx);  // 0004C805 mov [eax*4+0x3F8328], edx
        return Ret(c);  // 0004C80C ret
    }
    if (c.eax != 0x88u) goto loc_0004C816;  // jnz 0x0004C816
    Push(c, c.edx);  // 0004C80F push edx
    CallAt(c, 0x003E89C0, 0x0004C815);  // 0004C810 call 0x003E89C0
    return Ret(c);  // 0004C815 ret
loc_0004C816:
    if (c.eax == 0x89u) {  // 0004C81B jnz 0x0004C824
        Push(c, c.edx);  // 0004C81D push edx
        CallAt(c, 0x003E8970, 0x0004C823);  // 0004C81E call 0x003E8970
        return Ret(c);  // 0004C823 ret
    }
    if (c.eax == 0x8Au) {  // 0004C829 jnz 0x0004C832
        Push(c, c.edx);  // 0004C82B push edx
        CallAt(c, 0x003E8090, 0x0004C831);  // 0004C82C call 0x003E8090
        return Ret(c);  // 0004C831 ret
    }
    if (c.eax == 0x8Bu) {  // 0004C837 jnz 0x0004C840
        Push(c, c.edx);  // 0004C839 push edx
        CallAt(c, 0x003E88A0, 0x0004C83F);  // 0004C83A call 0x003E88A0
        return Ret(c);  // 0004C83F ret
    }
    if (c.eax == 0x8Cu) {  // 0004C845 jnz 0x0004C84E
        Push(c, c.edx);  // 0004C847 push edx
        CallAt(c, 0x003E88F0, 0x0004C84D);  // 0004C848 call 0x003E88F0
        return Ret(c);  // 0004C84D ret
    }
    if (c.eax == 0x8Du) {  // 0004C853 jnz 0x0004C85C
        Push(c, c.edx);  // 0004C855 push edx
        CallAt(c, 0x003E8910, 0x0004C85B);  // 0004C856 call 0x003E8910
        return Ret(c);  // 0004C85B ret
    }
    if (c.eax == 0x8Eu) {  // 0004C861 jnz 0x0004C86A
        Push(c, c.edx);  // 0004C863 push edx
        CallAt(c, 0x003E81C0, 0x0004C869);  // 0004C864 call 0x003E81C0
        return Ret(c);  // 0004C869 ret
    }
    if (c.eax == 0x8Fu) {  // 0004C86F jnz 0x0004C878
        Push(c, c.edx);  // 0004C871 push edx
        CallAt(c, 0x003E8210, 0x0004C877);  // 0004C872 call 0x003E8210
        return Ret(c);  // 0004C877 ret
    }
    if (c.eax == 0x90u) {  // 0004C87D jnz 0x0004C886
        Push(c, c.edx);  // 0004C87F push edx
        CallAt(c, 0x003E82B0, 0x0004C885);  // 0004C880 call 0x003E82B0
        return Ret(c);  // 0004C885 ret
    }
    if (c.eax == 0x91u) {  // 0004C88B jnz 0x0004C894
        Push(c, c.edx);  // 0004C88D push edx
        CallAt(c, 0x003E8360, 0x0004C893);  // 0004C88E call 0x003E8360
        return Ret(c);  // 0004C893 ret
    }
    if (c.eax == 0x93u) {  // 0004C899 jnz 0x0004C8A2
        Push(c, c.edx);  // 0004C89B push edx
        CallAt(c, 0x003E80F0, 0x0004C8A1);  // 0004C89C call 0x003E80F0
        return Ret(c);  // 0004C8A1 ret
    }
    if (c.eax == 0x92u) {  // 0004C8A7 jnz 0x0004C8B0
        Push(c, c.edx);  // 0004C8A9 push edx
        CallAt(c, 0x003E8170, 0x0004C8AF);  // 0004C8AA call 0x003E8170
        return Ret(c);  // 0004C8AF ret
    }
    if (c.eax == 0x94u) {  // 0004C8B5 jnz 0x0004C8BE
        Push(c, c.edx);  // 0004C8B7 push edx
        CallAt(c, 0x003E83E0, 0x0004C8BD);  // 0004C8B8 call 0x003E83E0
        return Ret(c);  // 0004C8BD ret
    }
    if (c.eax == 0x95u) {  // 0004C8C3 jnz 0x0004C8CC
        Push(c, c.edx);  // 0004C8C5 push edx
        CallAt(c, 0x003E86B0, 0x0004C8CB);  // 0004C8C6 call 0x003E86B0
        return Ret(c);  // 0004C8CB ret
    }
    if (c.eax == 0x96u) {  // 0004C8D1 jnz 0x0004C8DA
        Push(c, c.edx);  // 0004C8D3 push edx
        CallAt(c, 0x003E8840, 0x0004C8D9);  // 0004C8D4 call 0x003E8840
        return Ret(c);  // 0004C8D9 ret
    }
    if (c.eax == 0x97u) {  // 0004C8DF jnz 0x0004C8E8
        Push(c, c.edx);  // 0004C8E1 push edx
        CallAt(c, 0x003E8010, 0x0004C8E7);  // 0004C8E2 call 0x003E8010
        return Ret(c);  // 0004C8E7 ret
    }
    if (c.eax == 0x98u) {  // 0004C8ED jnz 0x0004C8F6
        Push(c, c.edx);  // 0004C8EF push edx
        CallAt(c, 0x003E87C0, 0x0004C8F5);  // 0004C8F0 call 0x003E87C0
        return Ret(c);  // 0004C8F5 ret
    }
    if (c.eax == 0x99u) {  // 0004C8FB jnz 0x0004C904
        Push(c, c.edx);  // 0004C8FD push edx
        CallAt(c, 0x003E8800, 0x0004C903);  // 0004C8FE call 0x003E8800
        return Ret(c);  // 0004C903 ret
    }
    if (c.eax == 0x9Au) {  // 0004C909 jnz 0x0004C912
        Push(c, c.edx);  // 0004C90B push edx
        CallAt(c, 0x003E8760, 0x0004C911);  // 0004C90C call 0x003E8760
        return Ret(c);  // 0004C911 ret
    }
    if (c.eax == 0x9Bu) {  // 0004C917 jnz 0x0004C920
        Push(c, c.edx);  // 0004C919 push edx
        CallAt(c, 0x003E8790, 0x0004C91F);  // 0004C91A call 0x003E8790
        return Ret(c);  // 0004C91F ret
    }
    if (c.eax == 0x9Cu) {  // 0004C925 jnz 0x0004C92E
        Push(c, c.edx);  // 0004C927 push edx
        CallAt(c, 0x003E8050, 0x0004C92D);  // 0004C928 call 0x003E8050
        return Ret(c);  // 0004C92D ret
    }
    if (c.eax == 0x9Du) {  // 0004C933 jnz 0x0004C93C
        Push(c, c.edx);  // 0004C935 push edx
        CallAt(c, 0x003E8440, 0x0004C93B);  // 0004C936 call 0x003E8440
        return Ret(c);  // 0004C93B ret
    }
    if (c.eax == 0x9Eu) {  // 0004C941 jnz 0x0004C94A
        Push(c, c.edx);  // 0004C943 push edx
        CallAt(c, 0x003E8820, 0x0004C949);  // 0004C944 call 0x003E8820
        return Ret(c);  // 0004C949 ret
    }
    if (c.eax == 0x9Fu) {  // 0004C94F jnz 0x0004C958
        Push(c, c.edx);  // 0004C951 push edx
        CallAt(c, 0x003E84B0, 0x0004C957);  // 0004C952 call 0x003E84B0
        return Ret(c);  // 0004C957 ret
    }
    if (c.eax == 0xA0u) {  // 0004C95D jnz 0x0004C966
        Push(c, c.edx);  // 0004C95F push edx
        CallAt(c, 0x003E8530, 0x0004C965);  // 0004C960 call 0x003E8530
        return Ret(c);  // 0004C965 ret
    }
    if (c.eax == 0xA1u) {  // 0004C96B jnz 0x0004C974
        Push(c, c.edx);  // 0004C96D push edx
        CallAt(c, 0x003E8570, 0x0004C973);  // 0004C96E call 0x003E8570
        return Ret(c);  // 0004C973 ret
    }
    if (c.eax == 0xA2u) {  // 0004C979 jnz 0x0004C982
        Push(c, c.edx);  // 0004C97B push edx
        CallAt(c, 0x003E85E0, 0x0004C981);  // 0004C97C call 0x003E85E0
        return Ret(c);  // 0004C981 ret
    }
    if (c.eax == 0xA3u) {  // 0004C987 jnz 0x0004C990
        Push(c, c.edx);  // 0004C989 push edx
        CallAt(c, 0x003E8650, 0x0004C98F);  // 0004C98A call 0x003E8650
        return Ret(c);  // 0004C98F ret
    }
    if (c.eax == 0xA4u) {  // 0004C995 jnz 0x0004C99E
        Push(c, c.edx);  // 0004C997 push edx
        CallAt(c, 0x003E8670, 0x0004C99D);  // 0004C998 call 0x003E8670
        return Ret(c);  // 0004C99D ret
    }
    if (c.eax == 0xA5u) {  // 0004C9A3 jnz 0x0004C9AB
        Push(c, c.edx);  // 0004C9A5 push edx
        CallAt(c, 0x003E8690, 0x0004C9AB);  // 0004C9A6 call 0x003E8690
    }
    return Ret(c);  // 0004C9AB ret
}

// SetRenderState_0004D170 (0004D170): (eax the state, edx its value) one of the copies of D3DDevice_SetRenderState (00047F30) in the shader code
void SetRenderState_0004D170(X86Context& c) {
    if (int32_t(c.eax) < int32_t(0x5Cu)) {  // 0004D173 jnl 0x0004D181
        c.ecx = R32(c.eax * 4 + 0x831610u);  // 0004D175 mov ecx, [eax*4+0x831610]
        return Jump(c, 0x003E89F0);  // 0004D17C jmp 0x003E89F0
    }
    if (int32_t(c.eax) < int32_t(0x88u)) {  // 0004D186 jnl 0x0004D19D
        c.ecx = R32(c.eax * 4 + 0x8313E0u);  // 0004D188 mov ecx, [eax*4+0x8313E0]
        W32(0x3F8320u, R32(0x3F8320u) | c.ecx);  // 0004D18F or [0x003F8320], ecx
        W32(c.eax * 4 + 0x3F8328u, c.edx);  // 0004D195 mov [eax*4+0x3F8328], edx
        return Ret(c);  // 0004D19C ret
    }
    if (c.eax != 0x88u) goto loc_0004D1A6;  // jnz 0x0004D1A6
    Push(c, c.edx);  // 0004D19F push edx
    CallAt(c, 0x003E89C0, 0x0004D1A5);  // 0004D1A0 call 0x003E89C0
    return Ret(c);  // 0004D1A5 ret
loc_0004D1A6:
    if (c.eax == 0x89u) {  // 0004D1AB jnz 0x0004D1B4
        Push(c, c.edx);  // 0004D1AD push edx
        CallAt(c, 0x003E8970, 0x0004D1B3);  // 0004D1AE call 0x003E8970
        return Ret(c);  // 0004D1B3 ret
    }
    if (c.eax == 0x8Au) {  // 0004D1B9 jnz 0x0004D1C2
        Push(c, c.edx);  // 0004D1BB push edx
        CallAt(c, 0x003E8090, 0x0004D1C1);  // 0004D1BC call 0x003E8090
        return Ret(c);  // 0004D1C1 ret
    }
    if (c.eax == 0x8Bu) {  // 0004D1C7 jnz 0x0004D1D0
        Push(c, c.edx);  // 0004D1C9 push edx
        CallAt(c, 0x003E88A0, 0x0004D1CF);  // 0004D1CA call 0x003E88A0
        return Ret(c);  // 0004D1CF ret
    }
    if (c.eax == 0x8Cu) {  // 0004D1D5 jnz 0x0004D1DE
        Push(c, c.edx);  // 0004D1D7 push edx
        CallAt(c, 0x003E88F0, 0x0004D1DD);  // 0004D1D8 call 0x003E88F0
        return Ret(c);  // 0004D1DD ret
    }
    if (c.eax == 0x8Du) {  // 0004D1E3 jnz 0x0004D1EC
        Push(c, c.edx);  // 0004D1E5 push edx
        CallAt(c, 0x003E8910, 0x0004D1EB);  // 0004D1E6 call 0x003E8910
        return Ret(c);  // 0004D1EB ret
    }
    if (c.eax == 0x8Eu) {  // 0004D1F1 jnz 0x0004D1FA
        Push(c, c.edx);  // 0004D1F3 push edx
        CallAt(c, 0x003E81C0, 0x0004D1F9);  // 0004D1F4 call 0x003E81C0
        return Ret(c);  // 0004D1F9 ret
    }
    if (c.eax == 0x8Fu) {  // 0004D1FF jnz 0x0004D208
        Push(c, c.edx);  // 0004D201 push edx
        CallAt(c, 0x003E8210, 0x0004D207);  // 0004D202 call 0x003E8210
        return Ret(c);  // 0004D207 ret
    }
    if (c.eax == 0x90u) {  // 0004D20D jnz 0x0004D216
        Push(c, c.edx);  // 0004D20F push edx
        CallAt(c, 0x003E82B0, 0x0004D215);  // 0004D210 call 0x003E82B0
        return Ret(c);  // 0004D215 ret
    }
    if (c.eax == 0x91u) {  // 0004D21B jnz 0x0004D224
        Push(c, c.edx);  // 0004D21D push edx
        CallAt(c, 0x003E8360, 0x0004D223);  // 0004D21E call 0x003E8360
        return Ret(c);  // 0004D223 ret
    }
    if (c.eax == 0x93u) {  // 0004D229 jnz 0x0004D232
        Push(c, c.edx);  // 0004D22B push edx
        CallAt(c, 0x003E80F0, 0x0004D231);  // 0004D22C call 0x003E80F0
        return Ret(c);  // 0004D231 ret
    }
    if (c.eax == 0x92u) {  // 0004D237 jnz 0x0004D240
        Push(c, c.edx);  // 0004D239 push edx
        CallAt(c, 0x003E8170, 0x0004D23F);  // 0004D23A call 0x003E8170
        return Ret(c);  // 0004D23F ret
    }
    if (c.eax == 0x94u) {  // 0004D245 jnz 0x0004D24E
        Push(c, c.edx);  // 0004D247 push edx
        CallAt(c, 0x003E83E0, 0x0004D24D);  // 0004D248 call 0x003E83E0
        return Ret(c);  // 0004D24D ret
    }
    if (c.eax == 0x95u) {  // 0004D253 jnz 0x0004D25C
        Push(c, c.edx);  // 0004D255 push edx
        CallAt(c, 0x003E86B0, 0x0004D25B);  // 0004D256 call 0x003E86B0
        return Ret(c);  // 0004D25B ret
    }
    if (c.eax == 0x96u) {  // 0004D261 jnz 0x0004D26A
        Push(c, c.edx);  // 0004D263 push edx
        CallAt(c, 0x003E8840, 0x0004D269);  // 0004D264 call 0x003E8840
        return Ret(c);  // 0004D269 ret
    }
    if (c.eax == 0x97u) {  // 0004D26F jnz 0x0004D278
        Push(c, c.edx);  // 0004D271 push edx
        CallAt(c, 0x003E8010, 0x0004D277);  // 0004D272 call 0x003E8010
        return Ret(c);  // 0004D277 ret
    }
    if (c.eax == 0x98u) {  // 0004D27D jnz 0x0004D286
        Push(c, c.edx);  // 0004D27F push edx
        CallAt(c, 0x003E87C0, 0x0004D285);  // 0004D280 call 0x003E87C0
        return Ret(c);  // 0004D285 ret
    }
    if (c.eax == 0x99u) {  // 0004D28B jnz 0x0004D294
        Push(c, c.edx);  // 0004D28D push edx
        CallAt(c, 0x003E8800, 0x0004D293);  // 0004D28E call 0x003E8800
        return Ret(c);  // 0004D293 ret
    }
    if (c.eax == 0x9Au) {  // 0004D299 jnz 0x0004D2A2
        Push(c, c.edx);  // 0004D29B push edx
        CallAt(c, 0x003E8760, 0x0004D2A1);  // 0004D29C call 0x003E8760
        return Ret(c);  // 0004D2A1 ret
    }
    if (c.eax == 0x9Bu) {  // 0004D2A7 jnz 0x0004D2B0
        Push(c, c.edx);  // 0004D2A9 push edx
        CallAt(c, 0x003E8790, 0x0004D2AF);  // 0004D2AA call 0x003E8790
        return Ret(c);  // 0004D2AF ret
    }
    if (c.eax == 0x9Cu) {  // 0004D2B5 jnz 0x0004D2BE
        Push(c, c.edx);  // 0004D2B7 push edx
        CallAt(c, 0x003E8050, 0x0004D2BD);  // 0004D2B8 call 0x003E8050
        return Ret(c);  // 0004D2BD ret
    }
    if (c.eax == 0x9Du) {  // 0004D2C3 jnz 0x0004D2CC
        Push(c, c.edx);  // 0004D2C5 push edx
        CallAt(c, 0x003E8440, 0x0004D2CB);  // 0004D2C6 call 0x003E8440
        return Ret(c);  // 0004D2CB ret
    }
    if (c.eax == 0x9Eu) {  // 0004D2D1 jnz 0x0004D2DA
        Push(c, c.edx);  // 0004D2D3 push edx
        CallAt(c, 0x003E8820, 0x0004D2D9);  // 0004D2D4 call 0x003E8820
        return Ret(c);  // 0004D2D9 ret
    }
    if (c.eax == 0x9Fu) {  // 0004D2DF jnz 0x0004D2E8
        Push(c, c.edx);  // 0004D2E1 push edx
        CallAt(c, 0x003E84B0, 0x0004D2E7);  // 0004D2E2 call 0x003E84B0
        return Ret(c);  // 0004D2E7 ret
    }
    if (c.eax == 0xA0u) {  // 0004D2ED jnz 0x0004D2F6
        Push(c, c.edx);  // 0004D2EF push edx
        CallAt(c, 0x003E8530, 0x0004D2F5);  // 0004D2F0 call 0x003E8530
        return Ret(c);  // 0004D2F5 ret
    }
    if (c.eax == 0xA1u) {  // 0004D2FB jnz 0x0004D304
        Push(c, c.edx);  // 0004D2FD push edx
        CallAt(c, 0x003E8570, 0x0004D303);  // 0004D2FE call 0x003E8570
        return Ret(c);  // 0004D303 ret
    }
    if (c.eax == 0xA2u) {  // 0004D309 jnz 0x0004D312
        Push(c, c.edx);  // 0004D30B push edx
        CallAt(c, 0x003E85E0, 0x0004D311);  // 0004D30C call 0x003E85E0
        return Ret(c);  // 0004D311 ret
    }
    if (c.eax == 0xA3u) {  // 0004D317 jnz 0x0004D320
        Push(c, c.edx);  // 0004D319 push edx
        CallAt(c, 0x003E8650, 0x0004D31F);  // 0004D31A call 0x003E8650
        return Ret(c);  // 0004D31F ret
    }
    if (c.eax == 0xA4u) {  // 0004D325 jnz 0x0004D32E
        Push(c, c.edx);  // 0004D327 push edx
        CallAt(c, 0x003E8670, 0x0004D32D);  // 0004D328 call 0x003E8670
        return Ret(c);  // 0004D32D ret
    }
    if (c.eax == 0xA5u) {  // 0004D333 jnz 0x0004D33B
        Push(c, c.edx);  // 0004D335 push edx
        CallAt(c, 0x003E8690, 0x0004D33B);  // 0004D336 call 0x003E8690
    }
    return Ret(c);  // 0004D33B ret
}

// SetRenderState_0004D970 (0004D970): (eax the state, edx its value) one of the copies of D3DDevice_SetRenderState (00047F30) in the shader code
void SetRenderState_0004D970(X86Context& c) {
    if (int32_t(c.eax) < int32_t(0x5Cu)) {  // 0004D973 jnl 0x0004D981
        c.ecx = R32(c.eax * 4 + 0x831610u);  // 0004D975 mov ecx, [eax*4+0x831610]
        return Jump(c, 0x003E89F0);  // 0004D97C jmp 0x003E89F0
    }
    if (int32_t(c.eax) < int32_t(0x88u)) {  // 0004D986 jnl 0x0004D99D
        c.ecx = R32(c.eax * 4 + 0x8313E0u);  // 0004D988 mov ecx, [eax*4+0x8313E0]
        W32(0x3F8320u, R32(0x3F8320u) | c.ecx);  // 0004D98F or [0x003F8320], ecx
        W32(c.eax * 4 + 0x3F8328u, c.edx);  // 0004D995 mov [eax*4+0x3F8328], edx
        return Ret(c);  // 0004D99C ret
    }
    if (c.eax != 0x88u) goto loc_0004D9A6;  // jnz 0x0004D9A6
    Push(c, c.edx);  // 0004D99F push edx
    CallAt(c, 0x003E89C0, 0x0004D9A5);  // 0004D9A0 call 0x003E89C0
    return Ret(c);  // 0004D9A5 ret
loc_0004D9A6:
    if (c.eax == 0x89u) {  // 0004D9AB jnz 0x0004D9B4
        Push(c, c.edx);  // 0004D9AD push edx
        CallAt(c, 0x003E8970, 0x0004D9B3);  // 0004D9AE call 0x003E8970
        return Ret(c);  // 0004D9B3 ret
    }
    if (c.eax == 0x8Au) {  // 0004D9B9 jnz 0x0004D9C2
        Push(c, c.edx);  // 0004D9BB push edx
        CallAt(c, 0x003E8090, 0x0004D9C1);  // 0004D9BC call 0x003E8090
        return Ret(c);  // 0004D9C1 ret
    }
    if (c.eax == 0x8Bu) {  // 0004D9C7 jnz 0x0004D9D0
        Push(c, c.edx);  // 0004D9C9 push edx
        CallAt(c, 0x003E88A0, 0x0004D9CF);  // 0004D9CA call 0x003E88A0
        return Ret(c);  // 0004D9CF ret
    }
    if (c.eax == 0x8Cu) {  // 0004D9D5 jnz 0x0004D9DE
        Push(c, c.edx);  // 0004D9D7 push edx
        CallAt(c, 0x003E88F0, 0x0004D9DD);  // 0004D9D8 call 0x003E88F0
        return Ret(c);  // 0004D9DD ret
    }
    if (c.eax == 0x8Du) {  // 0004D9E3 jnz 0x0004D9EC
        Push(c, c.edx);  // 0004D9E5 push edx
        CallAt(c, 0x003E8910, 0x0004D9EB);  // 0004D9E6 call 0x003E8910
        return Ret(c);  // 0004D9EB ret
    }
    if (c.eax == 0x8Eu) {  // 0004D9F1 jnz 0x0004D9FA
        Push(c, c.edx);  // 0004D9F3 push edx
        CallAt(c, 0x003E81C0, 0x0004D9F9);  // 0004D9F4 call 0x003E81C0
        return Ret(c);  // 0004D9F9 ret
    }
    if (c.eax == 0x8Fu) {  // 0004D9FF jnz 0x0004DA08
        Push(c, c.edx);  // 0004DA01 push edx
        CallAt(c, 0x003E8210, 0x0004DA07);  // 0004DA02 call 0x003E8210
        return Ret(c);  // 0004DA07 ret
    }
    if (c.eax == 0x90u) {  // 0004DA0D jnz 0x0004DA16
        Push(c, c.edx);  // 0004DA0F push edx
        CallAt(c, 0x003E82B0, 0x0004DA15);  // 0004DA10 call 0x003E82B0
        return Ret(c);  // 0004DA15 ret
    }
    if (c.eax == 0x91u) {  // 0004DA1B jnz 0x0004DA24
        Push(c, c.edx);  // 0004DA1D push edx
        CallAt(c, 0x003E8360, 0x0004DA23);  // 0004DA1E call 0x003E8360
        return Ret(c);  // 0004DA23 ret
    }
    if (c.eax == 0x93u) {  // 0004DA29 jnz 0x0004DA32
        Push(c, c.edx);  // 0004DA2B push edx
        CallAt(c, 0x003E80F0, 0x0004DA31);  // 0004DA2C call 0x003E80F0
        return Ret(c);  // 0004DA31 ret
    }
    if (c.eax == 0x92u) {  // 0004DA37 jnz 0x0004DA40
        Push(c, c.edx);  // 0004DA39 push edx
        CallAt(c, 0x003E8170, 0x0004DA3F);  // 0004DA3A call 0x003E8170
        return Ret(c);  // 0004DA3F ret
    }
    if (c.eax == 0x94u) {  // 0004DA45 jnz 0x0004DA4E
        Push(c, c.edx);  // 0004DA47 push edx
        CallAt(c, 0x003E83E0, 0x0004DA4D);  // 0004DA48 call 0x003E83E0
        return Ret(c);  // 0004DA4D ret
    }
    if (c.eax == 0x95u) {  // 0004DA53 jnz 0x0004DA5C
        Push(c, c.edx);  // 0004DA55 push edx
        CallAt(c, 0x003E86B0, 0x0004DA5B);  // 0004DA56 call 0x003E86B0
        return Ret(c);  // 0004DA5B ret
    }
    if (c.eax == 0x96u) {  // 0004DA61 jnz 0x0004DA6A
        Push(c, c.edx);  // 0004DA63 push edx
        CallAt(c, 0x003E8840, 0x0004DA69);  // 0004DA64 call 0x003E8840
        return Ret(c);  // 0004DA69 ret
    }
    if (c.eax == 0x97u) {  // 0004DA6F jnz 0x0004DA78
        Push(c, c.edx);  // 0004DA71 push edx
        CallAt(c, 0x003E8010, 0x0004DA77);  // 0004DA72 call 0x003E8010
        return Ret(c);  // 0004DA77 ret
    }
    if (c.eax == 0x98u) {  // 0004DA7D jnz 0x0004DA86
        Push(c, c.edx);  // 0004DA7F push edx
        CallAt(c, 0x003E87C0, 0x0004DA85);  // 0004DA80 call 0x003E87C0
        return Ret(c);  // 0004DA85 ret
    }
    if (c.eax == 0x99u) {  // 0004DA8B jnz 0x0004DA94
        Push(c, c.edx);  // 0004DA8D push edx
        CallAt(c, 0x003E8800, 0x0004DA93);  // 0004DA8E call 0x003E8800
        return Ret(c);  // 0004DA93 ret
    }
    if (c.eax == 0x9Au) {  // 0004DA99 jnz 0x0004DAA2
        Push(c, c.edx);  // 0004DA9B push edx
        CallAt(c, 0x003E8760, 0x0004DAA1);  // 0004DA9C call 0x003E8760
        return Ret(c);  // 0004DAA1 ret
    }
    if (c.eax == 0x9Bu) {  // 0004DAA7 jnz 0x0004DAB0
        Push(c, c.edx);  // 0004DAA9 push edx
        CallAt(c, 0x003E8790, 0x0004DAAF);  // 0004DAAA call 0x003E8790
        return Ret(c);  // 0004DAAF ret
    }
    if (c.eax == 0x9Cu) {  // 0004DAB5 jnz 0x0004DABE
        Push(c, c.edx);  // 0004DAB7 push edx
        CallAt(c, 0x003E8050, 0x0004DABD);  // 0004DAB8 call 0x003E8050
        return Ret(c);  // 0004DABD ret
    }
    if (c.eax == 0x9Du) {  // 0004DAC3 jnz 0x0004DACC
        Push(c, c.edx);  // 0004DAC5 push edx
        CallAt(c, 0x003E8440, 0x0004DACB);  // 0004DAC6 call 0x003E8440
        return Ret(c);  // 0004DACB ret
    }
    if (c.eax == 0x9Eu) {  // 0004DAD1 jnz 0x0004DADA
        Push(c, c.edx);  // 0004DAD3 push edx
        CallAt(c, 0x003E8820, 0x0004DAD9);  // 0004DAD4 call 0x003E8820
        return Ret(c);  // 0004DAD9 ret
    }
    if (c.eax == 0x9Fu) {  // 0004DADF jnz 0x0004DAE8
        Push(c, c.edx);  // 0004DAE1 push edx
        CallAt(c, 0x003E84B0, 0x0004DAE7);  // 0004DAE2 call 0x003E84B0
        return Ret(c);  // 0004DAE7 ret
    }
    if (c.eax == 0xA0u) {  // 0004DAED jnz 0x0004DAF6
        Push(c, c.edx);  // 0004DAEF push edx
        CallAt(c, 0x003E8530, 0x0004DAF5);  // 0004DAF0 call 0x003E8530
        return Ret(c);  // 0004DAF5 ret
    }
    if (c.eax == 0xA1u) {  // 0004DAFB jnz 0x0004DB04
        Push(c, c.edx);  // 0004DAFD push edx
        CallAt(c, 0x003E8570, 0x0004DB03);  // 0004DAFE call 0x003E8570
        return Ret(c);  // 0004DB03 ret
    }
    if (c.eax == 0xA2u) {  // 0004DB09 jnz 0x0004DB12
        Push(c, c.edx);  // 0004DB0B push edx
        CallAt(c, 0x003E85E0, 0x0004DB11);  // 0004DB0C call 0x003E85E0
        return Ret(c);  // 0004DB11 ret
    }
    if (c.eax == 0xA3u) {  // 0004DB17 jnz 0x0004DB20
        Push(c, c.edx);  // 0004DB19 push edx
        CallAt(c, 0x003E8650, 0x0004DB1F);  // 0004DB1A call 0x003E8650
        return Ret(c);  // 0004DB1F ret
    }
    if (c.eax == 0xA4u) {  // 0004DB25 jnz 0x0004DB2E
        Push(c, c.edx);  // 0004DB27 push edx
        CallAt(c, 0x003E8670, 0x0004DB2D);  // 0004DB28 call 0x003E8670
        return Ret(c);  // 0004DB2D ret
    }
    if (c.eax == 0xA5u) {  // 0004DB33 jnz 0x0004DB3B
        Push(c, c.edx);  // 0004DB35 push edx
        CallAt(c, 0x003E8690, 0x0004DB3B);  // 0004DB36 call 0x003E8690
    }
    return Ret(c);  // 0004DB3B ret
}

// SetRenderState_0004E060 (0004E060): (eax the state, edx its value) one of the copies of D3DDevice_SetRenderState (00047F30) in the shader code
void SetRenderState_0004E060(X86Context& c) {
    if (int32_t(c.eax) < int32_t(0x5Cu)) {  // 0004E063 jnl 0x0004E071
        c.ecx = R32(c.eax * 4 + 0x831610u);  // 0004E065 mov ecx, [eax*4+0x831610]
        return Jump(c, 0x003E89F0);  // 0004E06C jmp 0x003E89F0
    }
    if (int32_t(c.eax) < int32_t(0x88u)) {  // 0004E076 jnl 0x0004E08D
        c.ecx = R32(c.eax * 4 + 0x8313E0u);  // 0004E078 mov ecx, [eax*4+0x8313E0]
        W32(0x3F8320u, R32(0x3F8320u) | c.ecx);  // 0004E07F or [0x003F8320], ecx
        W32(c.eax * 4 + 0x3F8328u, c.edx);  // 0004E085 mov [eax*4+0x3F8328], edx
        return Ret(c);  // 0004E08C ret
    }
    if (c.eax != 0x88u) goto loc_0004E096;  // jnz 0x0004E096
    Push(c, c.edx);  // 0004E08F push edx
    CallAt(c, 0x003E89C0, 0x0004E095);  // 0004E090 call 0x003E89C0
    return Ret(c);  // 0004E095 ret
loc_0004E096:
    if (c.eax == 0x89u) {  // 0004E09B jnz 0x0004E0A4
        Push(c, c.edx);  // 0004E09D push edx
        CallAt(c, 0x003E8970, 0x0004E0A3);  // 0004E09E call 0x003E8970
        return Ret(c);  // 0004E0A3 ret
    }
    if (c.eax == 0x8Au) {  // 0004E0A9 jnz 0x0004E0B2
        Push(c, c.edx);  // 0004E0AB push edx
        CallAt(c, 0x003E8090, 0x0004E0B1);  // 0004E0AC call 0x003E8090
        return Ret(c);  // 0004E0B1 ret
    }
    if (c.eax == 0x8Bu) {  // 0004E0B7 jnz 0x0004E0C0
        Push(c, c.edx);  // 0004E0B9 push edx
        CallAt(c, 0x003E88A0, 0x0004E0BF);  // 0004E0BA call 0x003E88A0
        return Ret(c);  // 0004E0BF ret
    }
    if (c.eax == 0x8Cu) {  // 0004E0C5 jnz 0x0004E0CE
        Push(c, c.edx);  // 0004E0C7 push edx
        CallAt(c, 0x003E88F0, 0x0004E0CD);  // 0004E0C8 call 0x003E88F0
        return Ret(c);  // 0004E0CD ret
    }
    if (c.eax == 0x8Du) {  // 0004E0D3 jnz 0x0004E0DC
        Push(c, c.edx);  // 0004E0D5 push edx
        CallAt(c, 0x003E8910, 0x0004E0DB);  // 0004E0D6 call 0x003E8910
        return Ret(c);  // 0004E0DB ret
    }
    if (c.eax == 0x8Eu) {  // 0004E0E1 jnz 0x0004E0EA
        Push(c, c.edx);  // 0004E0E3 push edx
        CallAt(c, 0x003E81C0, 0x0004E0E9);  // 0004E0E4 call 0x003E81C0
        return Ret(c);  // 0004E0E9 ret
    }
    if (c.eax == 0x8Fu) {  // 0004E0EF jnz 0x0004E0F8
        Push(c, c.edx);  // 0004E0F1 push edx
        CallAt(c, 0x003E8210, 0x0004E0F7);  // 0004E0F2 call 0x003E8210
        return Ret(c);  // 0004E0F7 ret
    }
    if (c.eax == 0x90u) {  // 0004E0FD jnz 0x0004E106
        Push(c, c.edx);  // 0004E0FF push edx
        CallAt(c, 0x003E82B0, 0x0004E105);  // 0004E100 call 0x003E82B0
        return Ret(c);  // 0004E105 ret
    }
    if (c.eax == 0x91u) {  // 0004E10B jnz 0x0004E114
        Push(c, c.edx);  // 0004E10D push edx
        CallAt(c, 0x003E8360, 0x0004E113);  // 0004E10E call 0x003E8360
        return Ret(c);  // 0004E113 ret
    }
    if (c.eax == 0x93u) {  // 0004E119 jnz 0x0004E122
        Push(c, c.edx);  // 0004E11B push edx
        CallAt(c, 0x003E80F0, 0x0004E121);  // 0004E11C call 0x003E80F0
        return Ret(c);  // 0004E121 ret
    }
    if (c.eax == 0x92u) {  // 0004E127 jnz 0x0004E130
        Push(c, c.edx);  // 0004E129 push edx
        CallAt(c, 0x003E8170, 0x0004E12F);  // 0004E12A call 0x003E8170
        return Ret(c);  // 0004E12F ret
    }
    if (c.eax == 0x94u) {  // 0004E135 jnz 0x0004E13E
        Push(c, c.edx);  // 0004E137 push edx
        CallAt(c, 0x003E83E0, 0x0004E13D);  // 0004E138 call 0x003E83E0
        return Ret(c);  // 0004E13D ret
    }
    if (c.eax == 0x95u) {  // 0004E143 jnz 0x0004E14C
        Push(c, c.edx);  // 0004E145 push edx
        CallAt(c, 0x003E86B0, 0x0004E14B);  // 0004E146 call 0x003E86B0
        return Ret(c);  // 0004E14B ret
    }
    if (c.eax == 0x96u) {  // 0004E151 jnz 0x0004E15A
        Push(c, c.edx);  // 0004E153 push edx
        CallAt(c, 0x003E8840, 0x0004E159);  // 0004E154 call 0x003E8840
        return Ret(c);  // 0004E159 ret
    }
    if (c.eax == 0x97u) {  // 0004E15F jnz 0x0004E168
        Push(c, c.edx);  // 0004E161 push edx
        CallAt(c, 0x003E8010, 0x0004E167);  // 0004E162 call 0x003E8010
        return Ret(c);  // 0004E167 ret
    }
    if (c.eax == 0x98u) {  // 0004E16D jnz 0x0004E176
        Push(c, c.edx);  // 0004E16F push edx
        CallAt(c, 0x003E87C0, 0x0004E175);  // 0004E170 call 0x003E87C0
        return Ret(c);  // 0004E175 ret
    }
    if (c.eax == 0x99u) {  // 0004E17B jnz 0x0004E184
        Push(c, c.edx);  // 0004E17D push edx
        CallAt(c, 0x003E8800, 0x0004E183);  // 0004E17E call 0x003E8800
        return Ret(c);  // 0004E183 ret
    }
    if (c.eax == 0x9Au) {  // 0004E189 jnz 0x0004E192
        Push(c, c.edx);  // 0004E18B push edx
        CallAt(c, 0x003E8760, 0x0004E191);  // 0004E18C call 0x003E8760
        return Ret(c);  // 0004E191 ret
    }
    if (c.eax == 0x9Bu) {  // 0004E197 jnz 0x0004E1A0
        Push(c, c.edx);  // 0004E199 push edx
        CallAt(c, 0x003E8790, 0x0004E19F);  // 0004E19A call 0x003E8790
        return Ret(c);  // 0004E19F ret
    }
    if (c.eax == 0x9Cu) {  // 0004E1A5 jnz 0x0004E1AE
        Push(c, c.edx);  // 0004E1A7 push edx
        CallAt(c, 0x003E8050, 0x0004E1AD);  // 0004E1A8 call 0x003E8050
        return Ret(c);  // 0004E1AD ret
    }
    if (c.eax == 0x9Du) {  // 0004E1B3 jnz 0x0004E1BC
        Push(c, c.edx);  // 0004E1B5 push edx
        CallAt(c, 0x003E8440, 0x0004E1BB);  // 0004E1B6 call 0x003E8440
        return Ret(c);  // 0004E1BB ret
    }
    if (c.eax == 0x9Eu) {  // 0004E1C1 jnz 0x0004E1CA
        Push(c, c.edx);  // 0004E1C3 push edx
        CallAt(c, 0x003E8820, 0x0004E1C9);  // 0004E1C4 call 0x003E8820
        return Ret(c);  // 0004E1C9 ret
    }
    if (c.eax == 0x9Fu) {  // 0004E1CF jnz 0x0004E1D8
        Push(c, c.edx);  // 0004E1D1 push edx
        CallAt(c, 0x003E84B0, 0x0004E1D7);  // 0004E1D2 call 0x003E84B0
        return Ret(c);  // 0004E1D7 ret
    }
    if (c.eax == 0xA0u) {  // 0004E1DD jnz 0x0004E1E6
        Push(c, c.edx);  // 0004E1DF push edx
        CallAt(c, 0x003E8530, 0x0004E1E5);  // 0004E1E0 call 0x003E8530
        return Ret(c);  // 0004E1E5 ret
    }
    if (c.eax == 0xA1u) {  // 0004E1EB jnz 0x0004E1F4
        Push(c, c.edx);  // 0004E1ED push edx
        CallAt(c, 0x003E8570, 0x0004E1F3);  // 0004E1EE call 0x003E8570
        return Ret(c);  // 0004E1F3 ret
    }
    if (c.eax == 0xA2u) {  // 0004E1F9 jnz 0x0004E202
        Push(c, c.edx);  // 0004E1FB push edx
        CallAt(c, 0x003E85E0, 0x0004E201);  // 0004E1FC call 0x003E85E0
        return Ret(c);  // 0004E201 ret
    }
    if (c.eax == 0xA3u) {  // 0004E207 jnz 0x0004E210
        Push(c, c.edx);  // 0004E209 push edx
        CallAt(c, 0x003E8650, 0x0004E20F);  // 0004E20A call 0x003E8650
        return Ret(c);  // 0004E20F ret
    }
    if (c.eax == 0xA4u) {  // 0004E215 jnz 0x0004E21E
        Push(c, c.edx);  // 0004E217 push edx
        CallAt(c, 0x003E8670, 0x0004E21D);  // 0004E218 call 0x003E8670
        return Ret(c);  // 0004E21D ret
    }
    if (c.eax == 0xA5u) {  // 0004E223 jnz 0x0004E22B
        Push(c, c.edx);  // 0004E225 push edx
        CallAt(c, 0x003E8690, 0x0004E22B);  // 0004E226 call 0x003E8690
    }
    return Ret(c);  // 0004E22B ret
}

// SetRenderState_0004EC10 (0004EC10): (esi the state, edi its value) one of the copies of D3DDevice_SetRenderState (00047F30) in the shader code
void SetRenderState_0004EC10(X86Context& c) {
    if (int32_t(c.esi) < int32_t(0x5Cu)) {  // 0004EC13 jnl 0x0004EC2B
        c.ecx = R32(c.esi * 4 + 0x831610u);  // 0004EC15 mov ecx, [esi*4+0x831610]
        c.edx = c.edi;  // 0004EC1C mov edx, edi
        CallAt(c, 0x003E89F0, 0x0004EC23);  // 0004EC1E call 0x003E89F0
        W32(c.esi * 4 + 0x3F8328u, c.edi);  // 0004EC23 mov [esi*4+0x3F8328], edi
        return Ret(c);  // 0004EC2A ret
    }
    if (int32_t(c.esi) < int32_t(0x88u)) {  // 0004EC31 jnl 0x0004EC50
        c.ecx = R32(0x3F8320u);  // 0004EC33 mov ecx, [0x003F8320]
        c.eax = R32(c.esi * 4 + 0x8313E0u);  // 0004EC39 mov eax, [esi*4+0x8313E0]
        c.ecx = c.ecx | c.eax;  // 0004EC40 or ecx, eax
        W32(0x3F8320u, c.ecx);  // 0004EC42 mov [0x003F8320], ecx
        W32(c.esi * 4 + 0x3F8328u, c.edi);  // 0004EC48 mov [esi*4+0x3F8328], edi
        return Ret(c);  // 0004EC4F ret
    }
    if (c.esi != 0x88u) goto loc_0004EC59;  // jnz 0x0004EC59
    Push(c, c.edi);  // 0004EC52 push edi
    CallAt(c, 0x003E89C0, 0x0004EC58);  // 0004EC53 call 0x003E89C0
    return Ret(c);  // 0004EC58 ret
loc_0004EC59:
    if (c.esi == 0x89u) {  // 0004EC5F jnz 0x0004EC68
        Push(c, c.edi);  // 0004EC61 push edi
        CallAt(c, 0x003E8970, 0x0004EC67);  // 0004EC62 call 0x003E8970
        return Ret(c);  // 0004EC67 ret
    }
    if (c.esi == 0x8Au) {  // 0004EC6E jnz 0x0004EC77
        Push(c, c.edi);  // 0004EC70 push edi
        CallAt(c, 0x003E8090, 0x0004EC76);  // 0004EC71 call 0x003E8090
        return Ret(c);  // 0004EC76 ret
    }
    if (c.esi == 0x8Bu) {  // 0004EC7D jnz 0x0004EC86
        Push(c, c.edi);  // 0004EC7F push edi
        CallAt(c, 0x003E88A0, 0x0004EC85);  // 0004EC80 call 0x003E88A0
        return Ret(c);  // 0004EC85 ret
    }
    if (c.esi == 0x8Cu) {  // 0004EC8C jnz 0x0004EC95
        Push(c, c.edi);  // 0004EC8E push edi
        CallAt(c, 0x003E88F0, 0x0004EC94);  // 0004EC8F call 0x003E88F0
        return Ret(c);  // 0004EC94 ret
    }
    if (c.esi == 0x8Du) {  // 0004EC9B jnz 0x0004ECA4
        Push(c, c.edi);  // 0004EC9D push edi
        CallAt(c, 0x003E8910, 0x0004ECA3);  // 0004EC9E call 0x003E8910
        return Ret(c);  // 0004ECA3 ret
    }
    if (c.esi == 0x8Eu) {  // 0004ECAA jnz 0x0004ECB3
        Push(c, c.edi);  // 0004ECAC push edi
        CallAt(c, 0x003E81C0, 0x0004ECB2);  // 0004ECAD call 0x003E81C0
        return Ret(c);  // 0004ECB2 ret
    }
    if (c.esi == 0x8Fu) {  // 0004ECB9 jnz 0x0004ECC2
        Push(c, c.edi);  // 0004ECBB push edi
        CallAt(c, 0x003E8210, 0x0004ECC1);  // 0004ECBC call 0x003E8210
        return Ret(c);  // 0004ECC1 ret
    }
    if (c.esi == 0x90u) {  // 0004ECC8 jnz 0x0004ECD1
        Push(c, c.edi);  // 0004ECCA push edi
        CallAt(c, 0x003E82B0, 0x0004ECD0);  // 0004ECCB call 0x003E82B0
        return Ret(c);  // 0004ECD0 ret
    }
    if (c.esi == 0x91u) {  // 0004ECD7 jnz 0x0004ECE0
        Push(c, c.edi);  // 0004ECD9 push edi
        CallAt(c, 0x003E8360, 0x0004ECDF);  // 0004ECDA call 0x003E8360
        return Ret(c);  // 0004ECDF ret
    }
    if (c.esi == 0x93u) {  // 0004ECE6 jnz 0x0004ECEF
        Push(c, c.edi);  // 0004ECE8 push edi
        CallAt(c, 0x003E80F0, 0x0004ECEE);  // 0004ECE9 call 0x003E80F0
        return Ret(c);  // 0004ECEE ret
    }
    if (c.esi == 0x92u) {  // 0004ECF5 jnz 0x0004ECFE
        Push(c, c.edi);  // 0004ECF7 push edi
        CallAt(c, 0x003E8170, 0x0004ECFD);  // 0004ECF8 call 0x003E8170
        return Ret(c);  // 0004ECFD ret
    }
    if (c.esi == 0x94u) {  // 0004ED04 jnz 0x0004ED0D
        Push(c, c.edi);  // 0004ED06 push edi
        CallAt(c, 0x003E83E0, 0x0004ED0C);  // 0004ED07 call 0x003E83E0
        return Ret(c);  // 0004ED0C ret
    }
    if (c.esi == 0x95u) {  // 0004ED13 jnz 0x0004ED1C
        Push(c, c.edi);  // 0004ED15 push edi
        CallAt(c, 0x003E86B0, 0x0004ED1B);  // 0004ED16 call 0x003E86B0
        return Ret(c);  // 0004ED1B ret
    }
    if (c.esi == 0x96u) {  // 0004ED22 jnz 0x0004ED2B
        Push(c, c.edi);  // 0004ED24 push edi
        CallAt(c, 0x003E8840, 0x0004ED2A);  // 0004ED25 call 0x003E8840
        return Ret(c);  // 0004ED2A ret
    }
    if (c.esi == 0x97u) {  // 0004ED31 jnz 0x0004ED3A
        Push(c, c.edi);  // 0004ED33 push edi
        CallAt(c, 0x003E8010, 0x0004ED39);  // 0004ED34 call 0x003E8010
        return Ret(c);  // 0004ED39 ret
    }
    if (c.esi == 0x98u) {  // 0004ED40 jnz 0x0004ED49
        Push(c, c.edi);  // 0004ED42 push edi
        CallAt(c, 0x003E87C0, 0x0004ED48);  // 0004ED43 call 0x003E87C0
        return Ret(c);  // 0004ED48 ret
    }
    if (c.esi == 0x99u) {  // 0004ED4F jnz 0x0004ED58
        Push(c, c.edi);  // 0004ED51 push edi
        CallAt(c, 0x003E8800, 0x0004ED57);  // 0004ED52 call 0x003E8800
        return Ret(c);  // 0004ED57 ret
    }
    if (c.esi == 0x9Au) {  // 0004ED5E jnz 0x0004ED67
        Push(c, c.edi);  // 0004ED60 push edi
        CallAt(c, 0x003E8760, 0x0004ED66);  // 0004ED61 call 0x003E8760
        return Ret(c);  // 0004ED66 ret
    }
    if (c.esi == 0x9Bu) {  // 0004ED6D jnz 0x0004ED76
        Push(c, c.edi);  // 0004ED6F push edi
        CallAt(c, 0x003E8790, 0x0004ED75);  // 0004ED70 call 0x003E8790
        return Ret(c);  // 0004ED75 ret
    }
    if (c.esi == 0x9Cu) {  // 0004ED7C jnz 0x0004ED85
        Push(c, c.edi);  // 0004ED7E push edi
        CallAt(c, 0x003E8050, 0x0004ED84);  // 0004ED7F call 0x003E8050
        return Ret(c);  // 0004ED84 ret
    }
    if (c.esi == 0x9Du) {  // 0004ED8B jnz 0x0004ED94
        Push(c, c.edi);  // 0004ED8D push edi
        CallAt(c, 0x003E8440, 0x0004ED93);  // 0004ED8E call 0x003E8440
        return Ret(c);  // 0004ED93 ret
    }
    if (c.esi == 0x9Eu) {  // 0004ED9A jnz 0x0004EDA3
        Push(c, c.edi);  // 0004ED9C push edi
        CallAt(c, 0x003E8820, 0x0004EDA2);  // 0004ED9D call 0x003E8820
        return Ret(c);  // 0004EDA2 ret
    }
    if (c.esi == 0x9Fu) {  // 0004EDA9 jnz 0x0004EDB2
        Push(c, c.edi);  // 0004EDAB push edi
        CallAt(c, 0x003E84B0, 0x0004EDB1);  // 0004EDAC call 0x003E84B0
        return Ret(c);  // 0004EDB1 ret
    }
    if (c.esi == 0xA0u) {  // 0004EDB8 jnz 0x0004EDC1
        Push(c, c.edi);  // 0004EDBA push edi
        CallAt(c, 0x003E8530, 0x0004EDC0);  // 0004EDBB call 0x003E8530
        return Ret(c);  // 0004EDC0 ret
    }
    if (c.esi == 0xA1u) {  // 0004EDC7 jnz 0x0004EDD0
        Push(c, c.edi);  // 0004EDC9 push edi
        CallAt(c, 0x003E8570, 0x0004EDCF);  // 0004EDCA call 0x003E8570
        return Ret(c);  // 0004EDCF ret
    }
    if (c.esi == 0xA2u) {  // 0004EDD6 jnz 0x0004EDDF
        Push(c, c.edi);  // 0004EDD8 push edi
        CallAt(c, 0x003E85E0, 0x0004EDDE);  // 0004EDD9 call 0x003E85E0
        return Ret(c);  // 0004EDDE ret
    }
    if (c.esi == 0xA3u) {  // 0004EDE5 jnz 0x0004EDEE
        Push(c, c.edi);  // 0004EDE7 push edi
        CallAt(c, 0x003E8650, 0x0004EDED);  // 0004EDE8 call 0x003E8650
        return Ret(c);  // 0004EDED ret
    }
    if (c.esi == 0xA4u) {  // 0004EDF4 jnz 0x0004EDFD
        Push(c, c.edi);  // 0004EDF6 push edi
        CallAt(c, 0x003E8670, 0x0004EDFC);  // 0004EDF7 call 0x003E8670
        return Ret(c);  // 0004EDFC ret
    }
    if (c.esi == 0xA5u) {  // 0004EE03 jnz 0x0004EE0B
        Push(c, c.edi);  // 0004EE05 push edi
        CallAt(c, 0x003E8690, 0x0004EE0B);  // 0004EE06 call 0x003E8690
    }
    return Ret(c);  // 0004EE0B ret
}

// SetRenderState_00050DE0 (00050DE0): (eax the state, edx its value) one of the copies of D3DDevice_SetRenderState (00047F30) in the shader code
void SetRenderState_00050DE0(X86Context& c) {
    if (int32_t(c.eax) < int32_t(0x5Cu)) {  // 00050DE3 jnl 0x00050DF1
        c.ecx = R32(c.eax * 4 + 0x831610u);  // 00050DE5 mov ecx, [eax*4+0x831610]
        return Jump(c, 0x003E89F0);  // 00050DEC jmp 0x003E89F0
    }
    if (int32_t(c.eax) < int32_t(0x88u)) {  // 00050DF6 jnl 0x00050E0D
        c.ecx = R32(c.eax * 4 + 0x8313E0u);  // 00050DF8 mov ecx, [eax*4+0x8313E0]
        W32(0x3F8320u, R32(0x3F8320u) | c.ecx);  // 00050DFF or [0x003F8320], ecx
        W32(c.eax * 4 + 0x3F8328u, c.edx);  // 00050E05 mov [eax*4+0x3F8328], edx
        return Ret(c);  // 00050E0C ret
    }
    if (c.eax != 0x88u) goto loc_00050E16;  // jnz 0x00050E16
    Push(c, c.edx);  // 00050E0F push edx
    CallAt(c, 0x003E89C0, 0x00050E15);  // 00050E10 call 0x003E89C0
    return Ret(c);  // 00050E15 ret
loc_00050E16:
    if (c.eax == 0x89u) {  // 00050E1B jnz 0x00050E24
        Push(c, c.edx);  // 00050E1D push edx
        CallAt(c, 0x003E8970, 0x00050E23);  // 00050E1E call 0x003E8970
        return Ret(c);  // 00050E23 ret
    }
    if (c.eax == 0x8Au) {  // 00050E29 jnz 0x00050E32
        Push(c, c.edx);  // 00050E2B push edx
        CallAt(c, 0x003E8090, 0x00050E31);  // 00050E2C call 0x003E8090
        return Ret(c);  // 00050E31 ret
    }
    if (c.eax == 0x8Bu) {  // 00050E37 jnz 0x00050E40
        Push(c, c.edx);  // 00050E39 push edx
        CallAt(c, 0x003E88A0, 0x00050E3F);  // 00050E3A call 0x003E88A0
        return Ret(c);  // 00050E3F ret
    }
    if (c.eax == 0x8Cu) {  // 00050E45 jnz 0x00050E4E
        Push(c, c.edx);  // 00050E47 push edx
        CallAt(c, 0x003E88F0, 0x00050E4D);  // 00050E48 call 0x003E88F0
        return Ret(c);  // 00050E4D ret
    }
    if (c.eax == 0x8Du) {  // 00050E53 jnz 0x00050E5C
        Push(c, c.edx);  // 00050E55 push edx
        CallAt(c, 0x003E8910, 0x00050E5B);  // 00050E56 call 0x003E8910
        return Ret(c);  // 00050E5B ret
    }
    if (c.eax == 0x8Eu) {  // 00050E61 jnz 0x00050E6A
        Push(c, c.edx);  // 00050E63 push edx
        CallAt(c, 0x003E81C0, 0x00050E69);  // 00050E64 call 0x003E81C0
        return Ret(c);  // 00050E69 ret
    }
    if (c.eax == 0x8Fu) {  // 00050E6F jnz 0x00050E78
        Push(c, c.edx);  // 00050E71 push edx
        CallAt(c, 0x003E8210, 0x00050E77);  // 00050E72 call 0x003E8210
        return Ret(c);  // 00050E77 ret
    }
    if (c.eax == 0x90u) {  // 00050E7D jnz 0x00050E86
        Push(c, c.edx);  // 00050E7F push edx
        CallAt(c, 0x003E82B0, 0x00050E85);  // 00050E80 call 0x003E82B0
        return Ret(c);  // 00050E85 ret
    }
    if (c.eax == 0x91u) {  // 00050E8B jnz 0x00050E94
        Push(c, c.edx);  // 00050E8D push edx
        CallAt(c, 0x003E8360, 0x00050E93);  // 00050E8E call 0x003E8360
        return Ret(c);  // 00050E93 ret
    }
    if (c.eax == 0x93u) {  // 00050E99 jnz 0x00050EA2
        Push(c, c.edx);  // 00050E9B push edx
        CallAt(c, 0x003E80F0, 0x00050EA1);  // 00050E9C call 0x003E80F0
        return Ret(c);  // 00050EA1 ret
    }
    if (c.eax == 0x92u) {  // 00050EA7 jnz 0x00050EB0
        Push(c, c.edx);  // 00050EA9 push edx
        CallAt(c, 0x003E8170, 0x00050EAF);  // 00050EAA call 0x003E8170
        return Ret(c);  // 00050EAF ret
    }
    if (c.eax == 0x94u) {  // 00050EB5 jnz 0x00050EBE
        Push(c, c.edx);  // 00050EB7 push edx
        CallAt(c, 0x003E83E0, 0x00050EBD);  // 00050EB8 call 0x003E83E0
        return Ret(c);  // 00050EBD ret
    }
    if (c.eax == 0x95u) {  // 00050EC3 jnz 0x00050ECC
        Push(c, c.edx);  // 00050EC5 push edx
        CallAt(c, 0x003E86B0, 0x00050ECB);  // 00050EC6 call 0x003E86B0
        return Ret(c);  // 00050ECB ret
    }
    if (c.eax == 0x96u) {  // 00050ED1 jnz 0x00050EDA
        Push(c, c.edx);  // 00050ED3 push edx
        CallAt(c, 0x003E8840, 0x00050ED9);  // 00050ED4 call 0x003E8840
        return Ret(c);  // 00050ED9 ret
    }
    if (c.eax == 0x97u) {  // 00050EDF jnz 0x00050EE8
        Push(c, c.edx);  // 00050EE1 push edx
        CallAt(c, 0x003E8010, 0x00050EE7);  // 00050EE2 call 0x003E8010
        return Ret(c);  // 00050EE7 ret
    }
    if (c.eax == 0x98u) {  // 00050EED jnz 0x00050EF6
        Push(c, c.edx);  // 00050EEF push edx
        CallAt(c, 0x003E87C0, 0x00050EF5);  // 00050EF0 call 0x003E87C0
        return Ret(c);  // 00050EF5 ret
    }
    if (c.eax == 0x99u) {  // 00050EFB jnz 0x00050F04
        Push(c, c.edx);  // 00050EFD push edx
        CallAt(c, 0x003E8800, 0x00050F03);  // 00050EFE call 0x003E8800
        return Ret(c);  // 00050F03 ret
    }
    if (c.eax == 0x9Au) {  // 00050F09 jnz 0x00050F12
        Push(c, c.edx);  // 00050F0B push edx
        CallAt(c, 0x003E8760, 0x00050F11);  // 00050F0C call 0x003E8760
        return Ret(c);  // 00050F11 ret
    }
    if (c.eax == 0x9Bu) {  // 00050F17 jnz 0x00050F20
        Push(c, c.edx);  // 00050F19 push edx
        CallAt(c, 0x003E8790, 0x00050F1F);  // 00050F1A call 0x003E8790
        return Ret(c);  // 00050F1F ret
    }
    if (c.eax == 0x9Cu) {  // 00050F25 jnz 0x00050F2E
        Push(c, c.edx);  // 00050F27 push edx
        CallAt(c, 0x003E8050, 0x00050F2D);  // 00050F28 call 0x003E8050
        return Ret(c);  // 00050F2D ret
    }
    if (c.eax == 0x9Du) {  // 00050F33 jnz 0x00050F3C
        Push(c, c.edx);  // 00050F35 push edx
        CallAt(c, 0x003E8440, 0x00050F3B);  // 00050F36 call 0x003E8440
        return Ret(c);  // 00050F3B ret
    }
    if (c.eax == 0x9Eu) {  // 00050F41 jnz 0x00050F4A
        Push(c, c.edx);  // 00050F43 push edx
        CallAt(c, 0x003E8820, 0x00050F49);  // 00050F44 call 0x003E8820
        return Ret(c);  // 00050F49 ret
    }
    if (c.eax == 0x9Fu) {  // 00050F4F jnz 0x00050F58
        Push(c, c.edx);  // 00050F51 push edx
        CallAt(c, 0x003E84B0, 0x00050F57);  // 00050F52 call 0x003E84B0
        return Ret(c);  // 00050F57 ret
    }
    if (c.eax == 0xA0u) {  // 00050F5D jnz 0x00050F66
        Push(c, c.edx);  // 00050F5F push edx
        CallAt(c, 0x003E8530, 0x00050F65);  // 00050F60 call 0x003E8530
        return Ret(c);  // 00050F65 ret
    }
    if (c.eax == 0xA1u) {  // 00050F6B jnz 0x00050F74
        Push(c, c.edx);  // 00050F6D push edx
        CallAt(c, 0x003E8570, 0x00050F73);  // 00050F6E call 0x003E8570
        return Ret(c);  // 00050F73 ret
    }
    if (c.eax == 0xA2u) {  // 00050F79 jnz 0x00050F82
        Push(c, c.edx);  // 00050F7B push edx
        CallAt(c, 0x003E85E0, 0x00050F81);  // 00050F7C call 0x003E85E0
        return Ret(c);  // 00050F81 ret
    }
    if (c.eax == 0xA3u) {  // 00050F87 jnz 0x00050F90
        Push(c, c.edx);  // 00050F89 push edx
        CallAt(c, 0x003E8650, 0x00050F8F);  // 00050F8A call 0x003E8650
        return Ret(c);  // 00050F8F ret
    }
    if (c.eax == 0xA4u) {  // 00050F95 jnz 0x00050F9E
        Push(c, c.edx);  // 00050F97 push edx
        CallAt(c, 0x003E8670, 0x00050F9D);  // 00050F98 call 0x003E8670
        return Ret(c);  // 00050F9D ret
    }
    if (c.eax == 0xA5u) {  // 00050FA3 jnz 0x00050FAB
        Push(c, c.edx);  // 00050FA5 push edx
        CallAt(c, 0x003E8690, 0x00050FAB);  // 00050FA6 call 0x003E8690
    }
    return Ret(c);  // 00050FAB ret
}

// SetRenderState_00051600 (00051600): (eax the state, edx its value) one of the copies of D3DDevice_SetRenderState (00047F30) in the shader code
void SetRenderState_00051600(X86Context& c) {
    if (int32_t(c.eax) < int32_t(0x5Cu)) {  // 00051603 jnl 0x00051611
        c.ecx = R32(c.eax * 4 + 0x831610u);  // 00051605 mov ecx, [eax*4+0x831610]
        return Jump(c, 0x003E89F0);  // 0005160C jmp 0x003E89F0
    }
    if (int32_t(c.eax) < int32_t(0x88u)) {  // 00051616 jnl 0x0005162D
        c.ecx = R32(c.eax * 4 + 0x8313E0u);  // 00051618 mov ecx, [eax*4+0x8313E0]
        W32(0x3F8320u, R32(0x3F8320u) | c.ecx);  // 0005161F or [0x003F8320], ecx
        W32(c.eax * 4 + 0x3F8328u, c.edx);  // 00051625 mov [eax*4+0x3F8328], edx
        return Ret(c);  // 0005162C ret
    }
    if (c.eax != 0x88u) goto loc_00051636;  // jnz 0x00051636
    Push(c, c.edx);  // 0005162F push edx
    CallAt(c, 0x003E89C0, 0x00051635);  // 00051630 call 0x003E89C0
    return Ret(c);  // 00051635 ret
loc_00051636:
    if (c.eax == 0x89u) {  // 0005163B jnz 0x00051644
        Push(c, c.edx);  // 0005163D push edx
        CallAt(c, 0x003E8970, 0x00051643);  // 0005163E call 0x003E8970
        return Ret(c);  // 00051643 ret
    }
    if (c.eax == 0x8Au) {  // 00051649 jnz 0x00051652
        Push(c, c.edx);  // 0005164B push edx
        CallAt(c, 0x003E8090, 0x00051651);  // 0005164C call 0x003E8090
        return Ret(c);  // 00051651 ret
    }
    if (c.eax == 0x8Bu) {  // 00051657 jnz 0x00051660
        Push(c, c.edx);  // 00051659 push edx
        CallAt(c, 0x003E88A0, 0x0005165F);  // 0005165A call 0x003E88A0
        return Ret(c);  // 0005165F ret
    }
    if (c.eax == 0x8Cu) {  // 00051665 jnz 0x0005166E
        Push(c, c.edx);  // 00051667 push edx
        CallAt(c, 0x003E88F0, 0x0005166D);  // 00051668 call 0x003E88F0
        return Ret(c);  // 0005166D ret
    }
    if (c.eax == 0x8Du) {  // 00051673 jnz 0x0005167C
        Push(c, c.edx);  // 00051675 push edx
        CallAt(c, 0x003E8910, 0x0005167B);  // 00051676 call 0x003E8910
        return Ret(c);  // 0005167B ret
    }
    if (c.eax == 0x8Eu) {  // 00051681 jnz 0x0005168A
        Push(c, c.edx);  // 00051683 push edx
        CallAt(c, 0x003E81C0, 0x00051689);  // 00051684 call 0x003E81C0
        return Ret(c);  // 00051689 ret
    }
    if (c.eax == 0x8Fu) {  // 0005168F jnz 0x00051698
        Push(c, c.edx);  // 00051691 push edx
        CallAt(c, 0x003E8210, 0x00051697);  // 00051692 call 0x003E8210
        return Ret(c);  // 00051697 ret
    }
    if (c.eax == 0x90u) {  // 0005169D jnz 0x000516A6
        Push(c, c.edx);  // 0005169F push edx
        CallAt(c, 0x003E82B0, 0x000516A5);  // 000516A0 call 0x003E82B0
        return Ret(c);  // 000516A5 ret
    }
    if (c.eax == 0x91u) {  // 000516AB jnz 0x000516B4
        Push(c, c.edx);  // 000516AD push edx
        CallAt(c, 0x003E8360, 0x000516B3);  // 000516AE call 0x003E8360
        return Ret(c);  // 000516B3 ret
    }
    if (c.eax == 0x93u) {  // 000516B9 jnz 0x000516C2
        Push(c, c.edx);  // 000516BB push edx
        CallAt(c, 0x003E80F0, 0x000516C1);  // 000516BC call 0x003E80F0
        return Ret(c);  // 000516C1 ret
    }
    if (c.eax == 0x92u) {  // 000516C7 jnz 0x000516D0
        Push(c, c.edx);  // 000516C9 push edx
        CallAt(c, 0x003E8170, 0x000516CF);  // 000516CA call 0x003E8170
        return Ret(c);  // 000516CF ret
    }
    if (c.eax == 0x94u) {  // 000516D5 jnz 0x000516DE
        Push(c, c.edx);  // 000516D7 push edx
        CallAt(c, 0x003E83E0, 0x000516DD);  // 000516D8 call 0x003E83E0
        return Ret(c);  // 000516DD ret
    }
    if (c.eax == 0x95u) {  // 000516E3 jnz 0x000516EC
        Push(c, c.edx);  // 000516E5 push edx
        CallAt(c, 0x003E86B0, 0x000516EB);  // 000516E6 call 0x003E86B0
        return Ret(c);  // 000516EB ret
    }
    if (c.eax == 0x96u) {  // 000516F1 jnz 0x000516FA
        Push(c, c.edx);  // 000516F3 push edx
        CallAt(c, 0x003E8840, 0x000516F9);  // 000516F4 call 0x003E8840
        return Ret(c);  // 000516F9 ret
    }
    if (c.eax == 0x97u) {  // 000516FF jnz 0x00051708
        Push(c, c.edx);  // 00051701 push edx
        CallAt(c, 0x003E8010, 0x00051707);  // 00051702 call 0x003E8010
        return Ret(c);  // 00051707 ret
    }
    if (c.eax == 0x98u) {  // 0005170D jnz 0x00051716
        Push(c, c.edx);  // 0005170F push edx
        CallAt(c, 0x003E87C0, 0x00051715);  // 00051710 call 0x003E87C0
        return Ret(c);  // 00051715 ret
    }
    if (c.eax == 0x99u) {  // 0005171B jnz 0x00051724
        Push(c, c.edx);  // 0005171D push edx
        CallAt(c, 0x003E8800, 0x00051723);  // 0005171E call 0x003E8800
        return Ret(c);  // 00051723 ret
    }
    if (c.eax == 0x9Au) {  // 00051729 jnz 0x00051732
        Push(c, c.edx);  // 0005172B push edx
        CallAt(c, 0x003E8760, 0x00051731);  // 0005172C call 0x003E8760
        return Ret(c);  // 00051731 ret
    }
    if (c.eax == 0x9Bu) {  // 00051737 jnz 0x00051740
        Push(c, c.edx);  // 00051739 push edx
        CallAt(c, 0x003E8790, 0x0005173F);  // 0005173A call 0x003E8790
        return Ret(c);  // 0005173F ret
    }
    if (c.eax == 0x9Cu) {  // 00051745 jnz 0x0005174E
        Push(c, c.edx);  // 00051747 push edx
        CallAt(c, 0x003E8050, 0x0005174D);  // 00051748 call 0x003E8050
        return Ret(c);  // 0005174D ret
    }
    if (c.eax == 0x9Du) {  // 00051753 jnz 0x0005175C
        Push(c, c.edx);  // 00051755 push edx
        CallAt(c, 0x003E8440, 0x0005175B);  // 00051756 call 0x003E8440
        return Ret(c);  // 0005175B ret
    }
    if (c.eax == 0x9Eu) {  // 00051761 jnz 0x0005176A
        Push(c, c.edx);  // 00051763 push edx
        CallAt(c, 0x003E8820, 0x00051769);  // 00051764 call 0x003E8820
        return Ret(c);  // 00051769 ret
    }
    if (c.eax == 0x9Fu) {  // 0005176F jnz 0x00051778
        Push(c, c.edx);  // 00051771 push edx
        CallAt(c, 0x003E84B0, 0x00051777);  // 00051772 call 0x003E84B0
        return Ret(c);  // 00051777 ret
    }
    if (c.eax == 0xA0u) {  // 0005177D jnz 0x00051786
        Push(c, c.edx);  // 0005177F push edx
        CallAt(c, 0x003E8530, 0x00051785);  // 00051780 call 0x003E8530
        return Ret(c);  // 00051785 ret
    }
    if (c.eax == 0xA1u) {  // 0005178B jnz 0x00051794
        Push(c, c.edx);  // 0005178D push edx
        CallAt(c, 0x003E8570, 0x00051793);  // 0005178E call 0x003E8570
        return Ret(c);  // 00051793 ret
    }
    if (c.eax == 0xA2u) {  // 00051799 jnz 0x000517A2
        Push(c, c.edx);  // 0005179B push edx
        CallAt(c, 0x003E85E0, 0x000517A1);  // 0005179C call 0x003E85E0
        return Ret(c);  // 000517A1 ret
    }
    if (c.eax == 0xA3u) {  // 000517A7 jnz 0x000517B0
        Push(c, c.edx);  // 000517A9 push edx
        CallAt(c, 0x003E8650, 0x000517AF);  // 000517AA call 0x003E8650
        return Ret(c);  // 000517AF ret
    }
    if (c.eax == 0xA4u) {  // 000517B5 jnz 0x000517BE
        Push(c, c.edx);  // 000517B7 push edx
        CallAt(c, 0x003E8670, 0x000517BD);  // 000517B8 call 0x003E8670
        return Ret(c);  // 000517BD ret
    }
    if (c.eax == 0xA5u) {  // 000517C3 jnz 0x000517CB
        Push(c, c.edx);  // 000517C5 push edx
        CallAt(c, 0x003E8690, 0x000517CB);  // 000517C6 call 0x003E8690
    }
    return Ret(c);  // 000517CB ret
}

// SetRenderState_00052860 (00052860): (eax the state, edx its value) one of the copies of D3DDevice_SetRenderState (00047F30) in the shader code
void SetRenderState_00052860(X86Context& c) {
    if (int32_t(c.eax) < int32_t(0x5Cu)) {  // 00052863 jnl 0x00052871
        c.ecx = R32(c.eax * 4 + 0x831610u);  // 00052865 mov ecx, [eax*4+0x831610]
        return Jump(c, 0x003E89F0);  // 0005286C jmp 0x003E89F0
    }
    if (int32_t(c.eax) < int32_t(0x88u)) {  // 00052876 jnl 0x0005288D
        c.ecx = R32(c.eax * 4 + 0x8313E0u);  // 00052878 mov ecx, [eax*4+0x8313E0]
        W32(0x3F8320u, R32(0x3F8320u) | c.ecx);  // 0005287F or [0x003F8320], ecx
        W32(c.eax * 4 + 0x3F8328u, c.edx);  // 00052885 mov [eax*4+0x3F8328], edx
        return Ret(c);  // 0005288C ret
    }
    if (c.eax != 0x88u) goto loc_00052896;  // jnz 0x00052896
    Push(c, c.edx);  // 0005288F push edx
    CallAt(c, 0x003E89C0, 0x00052895);  // 00052890 call 0x003E89C0
    return Ret(c);  // 00052895 ret
loc_00052896:
    if (c.eax == 0x89u) {  // 0005289B jnz 0x000528A4
        Push(c, c.edx);  // 0005289D push edx
        CallAt(c, 0x003E8970, 0x000528A3);  // 0005289E call 0x003E8970
        return Ret(c);  // 000528A3 ret
    }
    if (c.eax == 0x8Au) {  // 000528A9 jnz 0x000528B2
        Push(c, c.edx);  // 000528AB push edx
        CallAt(c, 0x003E8090, 0x000528B1);  // 000528AC call 0x003E8090
        return Ret(c);  // 000528B1 ret
    }
    if (c.eax == 0x8Bu) {  // 000528B7 jnz 0x000528C0
        Push(c, c.edx);  // 000528B9 push edx
        CallAt(c, 0x003E88A0, 0x000528BF);  // 000528BA call 0x003E88A0
        return Ret(c);  // 000528BF ret
    }
    if (c.eax == 0x8Cu) {  // 000528C5 jnz 0x000528CE
        Push(c, c.edx);  // 000528C7 push edx
        CallAt(c, 0x003E88F0, 0x000528CD);  // 000528C8 call 0x003E88F0
        return Ret(c);  // 000528CD ret
    }
    if (c.eax == 0x8Du) {  // 000528D3 jnz 0x000528DC
        Push(c, c.edx);  // 000528D5 push edx
        CallAt(c, 0x003E8910, 0x000528DB);  // 000528D6 call 0x003E8910
        return Ret(c);  // 000528DB ret
    }
    if (c.eax == 0x8Eu) {  // 000528E1 jnz 0x000528EA
        Push(c, c.edx);  // 000528E3 push edx
        CallAt(c, 0x003E81C0, 0x000528E9);  // 000528E4 call 0x003E81C0
        return Ret(c);  // 000528E9 ret
    }
    if (c.eax == 0x8Fu) {  // 000528EF jnz 0x000528F8
        Push(c, c.edx);  // 000528F1 push edx
        CallAt(c, 0x003E8210, 0x000528F7);  // 000528F2 call 0x003E8210
        return Ret(c);  // 000528F7 ret
    }
    if (c.eax == 0x90u) {  // 000528FD jnz 0x00052906
        Push(c, c.edx);  // 000528FF push edx
        CallAt(c, 0x003E82B0, 0x00052905);  // 00052900 call 0x003E82B0
        return Ret(c);  // 00052905 ret
    }
    if (c.eax == 0x91u) {  // 0005290B jnz 0x00052914
        Push(c, c.edx);  // 0005290D push edx
        CallAt(c, 0x003E8360, 0x00052913);  // 0005290E call 0x003E8360
        return Ret(c);  // 00052913 ret
    }
    if (c.eax == 0x93u) {  // 00052919 jnz 0x00052922
        Push(c, c.edx);  // 0005291B push edx
        CallAt(c, 0x003E80F0, 0x00052921);  // 0005291C call 0x003E80F0
        return Ret(c);  // 00052921 ret
    }
    if (c.eax == 0x92u) {  // 00052927 jnz 0x00052930
        Push(c, c.edx);  // 00052929 push edx
        CallAt(c, 0x003E8170, 0x0005292F);  // 0005292A call 0x003E8170
        return Ret(c);  // 0005292F ret
    }
    if (c.eax == 0x94u) {  // 00052935 jnz 0x0005293E
        Push(c, c.edx);  // 00052937 push edx
        CallAt(c, 0x003E83E0, 0x0005293D);  // 00052938 call 0x003E83E0
        return Ret(c);  // 0005293D ret
    }
    if (c.eax == 0x95u) {  // 00052943 jnz 0x0005294C
        Push(c, c.edx);  // 00052945 push edx
        CallAt(c, 0x003E86B0, 0x0005294B);  // 00052946 call 0x003E86B0
        return Ret(c);  // 0005294B ret
    }
    if (c.eax == 0x96u) {  // 00052951 jnz 0x0005295A
        Push(c, c.edx);  // 00052953 push edx
        CallAt(c, 0x003E8840, 0x00052959);  // 00052954 call 0x003E8840
        return Ret(c);  // 00052959 ret
    }
    if (c.eax == 0x97u) {  // 0005295F jnz 0x00052968
        Push(c, c.edx);  // 00052961 push edx
        CallAt(c, 0x003E8010, 0x00052967);  // 00052962 call 0x003E8010
        return Ret(c);  // 00052967 ret
    }
    if (c.eax == 0x98u) {  // 0005296D jnz 0x00052976
        Push(c, c.edx);  // 0005296F push edx
        CallAt(c, 0x003E87C0, 0x00052975);  // 00052970 call 0x003E87C0
        return Ret(c);  // 00052975 ret
    }
    if (c.eax == 0x99u) {  // 0005297B jnz 0x00052984
        Push(c, c.edx);  // 0005297D push edx
        CallAt(c, 0x003E8800, 0x00052983);  // 0005297E call 0x003E8800
        return Ret(c);  // 00052983 ret
    }
    if (c.eax == 0x9Au) {  // 00052989 jnz 0x00052992
        Push(c, c.edx);  // 0005298B push edx
        CallAt(c, 0x003E8760, 0x00052991);  // 0005298C call 0x003E8760
        return Ret(c);  // 00052991 ret
    }
    if (c.eax == 0x9Bu) {  // 00052997 jnz 0x000529A0
        Push(c, c.edx);  // 00052999 push edx
        CallAt(c, 0x003E8790, 0x0005299F);  // 0005299A call 0x003E8790
        return Ret(c);  // 0005299F ret
    }
    if (c.eax == 0x9Cu) {  // 000529A5 jnz 0x000529AE
        Push(c, c.edx);  // 000529A7 push edx
        CallAt(c, 0x003E8050, 0x000529AD);  // 000529A8 call 0x003E8050
        return Ret(c);  // 000529AD ret
    }
    if (c.eax == 0x9Du) {  // 000529B3 jnz 0x000529BC
        Push(c, c.edx);  // 000529B5 push edx
        CallAt(c, 0x003E8440, 0x000529BB);  // 000529B6 call 0x003E8440
        return Ret(c);  // 000529BB ret
    }
    if (c.eax == 0x9Eu) {  // 000529C1 jnz 0x000529CA
        Push(c, c.edx);  // 000529C3 push edx
        CallAt(c, 0x003E8820, 0x000529C9);  // 000529C4 call 0x003E8820
        return Ret(c);  // 000529C9 ret
    }
    if (c.eax == 0x9Fu) {  // 000529CF jnz 0x000529D8
        Push(c, c.edx);  // 000529D1 push edx
        CallAt(c, 0x003E84B0, 0x000529D7);  // 000529D2 call 0x003E84B0
        return Ret(c);  // 000529D7 ret
    }
    if (c.eax == 0xA0u) {  // 000529DD jnz 0x000529E6
        Push(c, c.edx);  // 000529DF push edx
        CallAt(c, 0x003E8530, 0x000529E5);  // 000529E0 call 0x003E8530
        return Ret(c);  // 000529E5 ret
    }
    if (c.eax == 0xA1u) {  // 000529EB jnz 0x000529F4
        Push(c, c.edx);  // 000529ED push edx
        CallAt(c, 0x003E8570, 0x000529F3);  // 000529EE call 0x003E8570
        return Ret(c);  // 000529F3 ret
    }
    if (c.eax == 0xA2u) {  // 000529F9 jnz 0x00052A02
        Push(c, c.edx);  // 000529FB push edx
        CallAt(c, 0x003E85E0, 0x00052A01);  // 000529FC call 0x003E85E0
        return Ret(c);  // 00052A01 ret
    }
    if (c.eax == 0xA3u) {  // 00052A07 jnz 0x00052A10
        Push(c, c.edx);  // 00052A09 push edx
        CallAt(c, 0x003E8650, 0x00052A0F);  // 00052A0A call 0x003E8650
        return Ret(c);  // 00052A0F ret
    }
    if (c.eax == 0xA4u) {  // 00052A15 jnz 0x00052A1E
        Push(c, c.edx);  // 00052A17 push edx
        CallAt(c, 0x003E8670, 0x00052A1D);  // 00052A18 call 0x003E8670
        return Ret(c);  // 00052A1D ret
    }
    if (c.eax == 0xA5u) {  // 00052A23 jnz 0x00052A2B
        Push(c, c.edx);  // 00052A25 push edx
        CallAt(c, 0x003E8690, 0x00052A2B);  // 00052A26 call 0x003E8690
    }
    return Ret(c);  // 00052A2B ret
}

// SetRenderState_00052F30 (00052F30): (eax the state, edx its value) one of the copies of D3DDevice_SetRenderState (00047F30) in the shader code
void SetRenderState_00052F30(X86Context& c) {
    if (int32_t(c.eax) < int32_t(0x5Cu)) {  // 00052F33 jnl 0x00052F41
        c.ecx = R32(c.eax * 4 + 0x831610u);  // 00052F35 mov ecx, [eax*4+0x831610]
        return Jump(c, 0x003E89F0);  // 00052F3C jmp 0x003E89F0
    }
    if (int32_t(c.eax) < int32_t(0x88u)) {  // 00052F46 jnl 0x00052F5D
        c.ecx = R32(c.eax * 4 + 0x8313E0u);  // 00052F48 mov ecx, [eax*4+0x8313E0]
        W32(0x3F8320u, R32(0x3F8320u) | c.ecx);  // 00052F4F or [0x003F8320], ecx
        W32(c.eax * 4 + 0x3F8328u, c.edx);  // 00052F55 mov [eax*4+0x3F8328], edx
        return Ret(c);  // 00052F5C ret
    }
    if (c.eax != 0x88u) goto loc_00052F66;  // jnz 0x00052F66
    Push(c, c.edx);  // 00052F5F push edx
    CallAt(c, 0x003E89C0, 0x00052F65);  // 00052F60 call 0x003E89C0
    return Ret(c);  // 00052F65 ret
loc_00052F66:
    if (c.eax == 0x89u) {  // 00052F6B jnz 0x00052F74
        Push(c, c.edx);  // 00052F6D push edx
        CallAt(c, 0x003E8970, 0x00052F73);  // 00052F6E call 0x003E8970
        return Ret(c);  // 00052F73 ret
    }
    if (c.eax == 0x8Au) {  // 00052F79 jnz 0x00052F82
        Push(c, c.edx);  // 00052F7B push edx
        CallAt(c, 0x003E8090, 0x00052F81);  // 00052F7C call 0x003E8090
        return Ret(c);  // 00052F81 ret
    }
    if (c.eax == 0x8Bu) {  // 00052F87 jnz 0x00052F90
        Push(c, c.edx);  // 00052F89 push edx
        CallAt(c, 0x003E88A0, 0x00052F8F);  // 00052F8A call 0x003E88A0
        return Ret(c);  // 00052F8F ret
    }
    if (c.eax == 0x8Cu) {  // 00052F95 jnz 0x00052F9E
        Push(c, c.edx);  // 00052F97 push edx
        CallAt(c, 0x003E88F0, 0x00052F9D);  // 00052F98 call 0x003E88F0
        return Ret(c);  // 00052F9D ret
    }
    if (c.eax == 0x8Du) {  // 00052FA3 jnz 0x00052FAC
        Push(c, c.edx);  // 00052FA5 push edx
        CallAt(c, 0x003E8910, 0x00052FAB);  // 00052FA6 call 0x003E8910
        return Ret(c);  // 00052FAB ret
    }
    if (c.eax == 0x8Eu) {  // 00052FB1 jnz 0x00052FBA
        Push(c, c.edx);  // 00052FB3 push edx
        CallAt(c, 0x003E81C0, 0x00052FB9);  // 00052FB4 call 0x003E81C0
        return Ret(c);  // 00052FB9 ret
    }
    if (c.eax == 0x8Fu) {  // 00052FBF jnz 0x00052FC8
        Push(c, c.edx);  // 00052FC1 push edx
        CallAt(c, 0x003E8210, 0x00052FC7);  // 00052FC2 call 0x003E8210
        return Ret(c);  // 00052FC7 ret
    }
    if (c.eax == 0x90u) {  // 00052FCD jnz 0x00052FD6
        Push(c, c.edx);  // 00052FCF push edx
        CallAt(c, 0x003E82B0, 0x00052FD5);  // 00052FD0 call 0x003E82B0
        return Ret(c);  // 00052FD5 ret
    }
    if (c.eax == 0x91u) {  // 00052FDB jnz 0x00052FE4
        Push(c, c.edx);  // 00052FDD push edx
        CallAt(c, 0x003E8360, 0x00052FE3);  // 00052FDE call 0x003E8360
        return Ret(c);  // 00052FE3 ret
    }
    if (c.eax == 0x93u) {  // 00052FE9 jnz 0x00052FF2
        Push(c, c.edx);  // 00052FEB push edx
        CallAt(c, 0x003E80F0, 0x00052FF1);  // 00052FEC call 0x003E80F0
        return Ret(c);  // 00052FF1 ret
    }
    if (c.eax == 0x92u) {  // 00052FF7 jnz 0x00053000
        Push(c, c.edx);  // 00052FF9 push edx
        CallAt(c, 0x003E8170, 0x00052FFF);  // 00052FFA call 0x003E8170
        return Ret(c);  // 00052FFF ret
    }
    if (c.eax == 0x94u) {  // 00053005 jnz 0x0005300E
        Push(c, c.edx);  // 00053007 push edx
        CallAt(c, 0x003E83E0, 0x0005300D);  // 00053008 call 0x003E83E0
        return Ret(c);  // 0005300D ret
    }
    if (c.eax == 0x95u) {  // 00053013 jnz 0x0005301C
        Push(c, c.edx);  // 00053015 push edx
        CallAt(c, 0x003E86B0, 0x0005301B);  // 00053016 call 0x003E86B0
        return Ret(c);  // 0005301B ret
    }
    if (c.eax == 0x96u) {  // 00053021 jnz 0x0005302A
        Push(c, c.edx);  // 00053023 push edx
        CallAt(c, 0x003E8840, 0x00053029);  // 00053024 call 0x003E8840
        return Ret(c);  // 00053029 ret
    }
    if (c.eax == 0x97u) {  // 0005302F jnz 0x00053038
        Push(c, c.edx);  // 00053031 push edx
        CallAt(c, 0x003E8010, 0x00053037);  // 00053032 call 0x003E8010
        return Ret(c);  // 00053037 ret
    }
    if (c.eax == 0x98u) {  // 0005303D jnz 0x00053046
        Push(c, c.edx);  // 0005303F push edx
        CallAt(c, 0x003E87C0, 0x00053045);  // 00053040 call 0x003E87C0
        return Ret(c);  // 00053045 ret
    }
    if (c.eax == 0x99u) {  // 0005304B jnz 0x00053054
        Push(c, c.edx);  // 0005304D push edx
        CallAt(c, 0x003E8800, 0x00053053);  // 0005304E call 0x003E8800
        return Ret(c);  // 00053053 ret
    }
    if (c.eax == 0x9Au) {  // 00053059 jnz 0x00053062
        Push(c, c.edx);  // 0005305B push edx
        CallAt(c, 0x003E8760, 0x00053061);  // 0005305C call 0x003E8760
        return Ret(c);  // 00053061 ret
    }
    if (c.eax == 0x9Bu) {  // 00053067 jnz 0x00053070
        Push(c, c.edx);  // 00053069 push edx
        CallAt(c, 0x003E8790, 0x0005306F);  // 0005306A call 0x003E8790
        return Ret(c);  // 0005306F ret
    }
    if (c.eax == 0x9Cu) {  // 00053075 jnz 0x0005307E
        Push(c, c.edx);  // 00053077 push edx
        CallAt(c, 0x003E8050, 0x0005307D);  // 00053078 call 0x003E8050
        return Ret(c);  // 0005307D ret
    }
    if (c.eax == 0x9Du) {  // 00053083 jnz 0x0005308C
        Push(c, c.edx);  // 00053085 push edx
        CallAt(c, 0x003E8440, 0x0005308B);  // 00053086 call 0x003E8440
        return Ret(c);  // 0005308B ret
    }
    if (c.eax == 0x9Eu) {  // 00053091 jnz 0x0005309A
        Push(c, c.edx);  // 00053093 push edx
        CallAt(c, 0x003E8820, 0x00053099);  // 00053094 call 0x003E8820
        return Ret(c);  // 00053099 ret
    }
    if (c.eax == 0x9Fu) {  // 0005309F jnz 0x000530A8
        Push(c, c.edx);  // 000530A1 push edx
        CallAt(c, 0x003E84B0, 0x000530A7);  // 000530A2 call 0x003E84B0
        return Ret(c);  // 000530A7 ret
    }
    if (c.eax == 0xA0u) {  // 000530AD jnz 0x000530B6
        Push(c, c.edx);  // 000530AF push edx
        CallAt(c, 0x003E8530, 0x000530B5);  // 000530B0 call 0x003E8530
        return Ret(c);  // 000530B5 ret
    }
    if (c.eax == 0xA1u) {  // 000530BB jnz 0x000530C4
        Push(c, c.edx);  // 000530BD push edx
        CallAt(c, 0x003E8570, 0x000530C3);  // 000530BE call 0x003E8570
        return Ret(c);  // 000530C3 ret
    }
    if (c.eax == 0xA2u) {  // 000530C9 jnz 0x000530D2
        Push(c, c.edx);  // 000530CB push edx
        CallAt(c, 0x003E85E0, 0x000530D1);  // 000530CC call 0x003E85E0
        return Ret(c);  // 000530D1 ret
    }
    if (c.eax == 0xA3u) {  // 000530D7 jnz 0x000530E0
        Push(c, c.edx);  // 000530D9 push edx
        CallAt(c, 0x003E8650, 0x000530DF);  // 000530DA call 0x003E8650
        return Ret(c);  // 000530DF ret
    }
    if (c.eax == 0xA4u) {  // 000530E5 jnz 0x000530EE
        Push(c, c.edx);  // 000530E7 push edx
        CallAt(c, 0x003E8670, 0x000530ED);  // 000530E8 call 0x003E8670
        return Ret(c);  // 000530ED ret
    }
    if (c.eax == 0xA5u) {  // 000530F3 jnz 0x000530FB
        Push(c, c.edx);  // 000530F5 push edx
        CallAt(c, 0x003E8690, 0x000530FB);  // 000530F6 call 0x003E8690
    }
    return Ret(c);  // 000530FB ret
}

// SetRenderState_000540B0 (000540B0): (eax the state, edx its value) one of the copies of D3DDevice_SetRenderState (00047F30) in the shader code
void SetRenderState_000540B0(X86Context& c) {
    if (int32_t(c.eax) < int32_t(0x5Cu)) {  // 000540B3 jnl 0x000540C1
        c.ecx = R32(c.eax * 4 + 0x831610u);  // 000540B5 mov ecx, [eax*4+0x831610]
        return Jump(c, 0x003E89F0);  // 000540BC jmp 0x003E89F0
    }
    if (int32_t(c.eax) < int32_t(0x88u)) {  // 000540C6 jnl 0x000540DD
        c.ecx = R32(c.eax * 4 + 0x8313E0u);  // 000540C8 mov ecx, [eax*4+0x8313E0]
        W32(0x3F8320u, R32(0x3F8320u) | c.ecx);  // 000540CF or [0x003F8320], ecx
        W32(c.eax * 4 + 0x3F8328u, c.edx);  // 000540D5 mov [eax*4+0x3F8328], edx
        return Ret(c);  // 000540DC ret
    }
    if (c.eax != 0x88u) goto loc_000540E6;  // jnz 0x000540E6
    Push(c, c.edx);  // 000540DF push edx
    CallAt(c, 0x003E89C0, 0x000540E5);  // 000540E0 call 0x003E89C0
    return Ret(c);  // 000540E5 ret
loc_000540E6:
    if (c.eax == 0x89u) {  // 000540EB jnz 0x000540F4
        Push(c, c.edx);  // 000540ED push edx
        CallAt(c, 0x003E8970, 0x000540F3);  // 000540EE call 0x003E8970
        return Ret(c);  // 000540F3 ret
    }
    if (c.eax == 0x8Au) {  // 000540F9 jnz 0x00054102
        Push(c, c.edx);  // 000540FB push edx
        CallAt(c, 0x003E8090, 0x00054101);  // 000540FC call 0x003E8090
        return Ret(c);  // 00054101 ret
    }
    if (c.eax == 0x8Bu) {  // 00054107 jnz 0x00054110
        Push(c, c.edx);  // 00054109 push edx
        CallAt(c, 0x003E88A0, 0x0005410F);  // 0005410A call 0x003E88A0
        return Ret(c);  // 0005410F ret
    }
    if (c.eax == 0x8Cu) {  // 00054115 jnz 0x0005411E
        Push(c, c.edx);  // 00054117 push edx
        CallAt(c, 0x003E88F0, 0x0005411D);  // 00054118 call 0x003E88F0
        return Ret(c);  // 0005411D ret
    }
    if (c.eax == 0x8Du) {  // 00054123 jnz 0x0005412C
        Push(c, c.edx);  // 00054125 push edx
        CallAt(c, 0x003E8910, 0x0005412B);  // 00054126 call 0x003E8910
        return Ret(c);  // 0005412B ret
    }
    if (c.eax == 0x8Eu) {  // 00054131 jnz 0x0005413A
        Push(c, c.edx);  // 00054133 push edx
        CallAt(c, 0x003E81C0, 0x00054139);  // 00054134 call 0x003E81C0
        return Ret(c);  // 00054139 ret
    }
    if (c.eax == 0x8Fu) {  // 0005413F jnz 0x00054148
        Push(c, c.edx);  // 00054141 push edx
        CallAt(c, 0x003E8210, 0x00054147);  // 00054142 call 0x003E8210
        return Ret(c);  // 00054147 ret
    }
    if (c.eax == 0x90u) {  // 0005414D jnz 0x00054156
        Push(c, c.edx);  // 0005414F push edx
        CallAt(c, 0x003E82B0, 0x00054155);  // 00054150 call 0x003E82B0
        return Ret(c);  // 00054155 ret
    }
    if (c.eax == 0x91u) {  // 0005415B jnz 0x00054164
        Push(c, c.edx);  // 0005415D push edx
        CallAt(c, 0x003E8360, 0x00054163);  // 0005415E call 0x003E8360
        return Ret(c);  // 00054163 ret
    }
    if (c.eax == 0x93u) {  // 00054169 jnz 0x00054172
        Push(c, c.edx);  // 0005416B push edx
        CallAt(c, 0x003E80F0, 0x00054171);  // 0005416C call 0x003E80F0
        return Ret(c);  // 00054171 ret
    }
    if (c.eax == 0x92u) {  // 00054177 jnz 0x00054180
        Push(c, c.edx);  // 00054179 push edx
        CallAt(c, 0x003E8170, 0x0005417F);  // 0005417A call 0x003E8170
        return Ret(c);  // 0005417F ret
    }
    if (c.eax == 0x94u) {  // 00054185 jnz 0x0005418E
        Push(c, c.edx);  // 00054187 push edx
        CallAt(c, 0x003E83E0, 0x0005418D);  // 00054188 call 0x003E83E0
        return Ret(c);  // 0005418D ret
    }
    if (c.eax == 0x95u) {  // 00054193 jnz 0x0005419C
        Push(c, c.edx);  // 00054195 push edx
        CallAt(c, 0x003E86B0, 0x0005419B);  // 00054196 call 0x003E86B0
        return Ret(c);  // 0005419B ret
    }
    if (c.eax == 0x96u) {  // 000541A1 jnz 0x000541AA
        Push(c, c.edx);  // 000541A3 push edx
        CallAt(c, 0x003E8840, 0x000541A9);  // 000541A4 call 0x003E8840
        return Ret(c);  // 000541A9 ret
    }
    if (c.eax == 0x97u) {  // 000541AF jnz 0x000541B8
        Push(c, c.edx);  // 000541B1 push edx
        CallAt(c, 0x003E8010, 0x000541B7);  // 000541B2 call 0x003E8010
        return Ret(c);  // 000541B7 ret
    }
    if (c.eax == 0x98u) {  // 000541BD jnz 0x000541C6
        Push(c, c.edx);  // 000541BF push edx
        CallAt(c, 0x003E87C0, 0x000541C5);  // 000541C0 call 0x003E87C0
        return Ret(c);  // 000541C5 ret
    }
    if (c.eax == 0x99u) {  // 000541CB jnz 0x000541D4
        Push(c, c.edx);  // 000541CD push edx
        CallAt(c, 0x003E8800, 0x000541D3);  // 000541CE call 0x003E8800
        return Ret(c);  // 000541D3 ret
    }
    if (c.eax == 0x9Au) {  // 000541D9 jnz 0x000541E2
        Push(c, c.edx);  // 000541DB push edx
        CallAt(c, 0x003E8760, 0x000541E1);  // 000541DC call 0x003E8760
        return Ret(c);  // 000541E1 ret
    }
    if (c.eax == 0x9Bu) {  // 000541E7 jnz 0x000541F0
        Push(c, c.edx);  // 000541E9 push edx
        CallAt(c, 0x003E8790, 0x000541EF);  // 000541EA call 0x003E8790
        return Ret(c);  // 000541EF ret
    }
    if (c.eax == 0x9Cu) {  // 000541F5 jnz 0x000541FE
        Push(c, c.edx);  // 000541F7 push edx
        CallAt(c, 0x003E8050, 0x000541FD);  // 000541F8 call 0x003E8050
        return Ret(c);  // 000541FD ret
    }
    if (c.eax == 0x9Du) {  // 00054203 jnz 0x0005420C
        Push(c, c.edx);  // 00054205 push edx
        CallAt(c, 0x003E8440, 0x0005420B);  // 00054206 call 0x003E8440
        return Ret(c);  // 0005420B ret
    }
    if (c.eax == 0x9Eu) {  // 00054211 jnz 0x0005421A
        Push(c, c.edx);  // 00054213 push edx
        CallAt(c, 0x003E8820, 0x00054219);  // 00054214 call 0x003E8820
        return Ret(c);  // 00054219 ret
    }
    if (c.eax == 0x9Fu) {  // 0005421F jnz 0x00054228
        Push(c, c.edx);  // 00054221 push edx
        CallAt(c, 0x003E84B0, 0x00054227);  // 00054222 call 0x003E84B0
        return Ret(c);  // 00054227 ret
    }
    if (c.eax == 0xA0u) {  // 0005422D jnz 0x00054236
        Push(c, c.edx);  // 0005422F push edx
        CallAt(c, 0x003E8530, 0x00054235);  // 00054230 call 0x003E8530
        return Ret(c);  // 00054235 ret
    }
    if (c.eax == 0xA1u) {  // 0005423B jnz 0x00054244
        Push(c, c.edx);  // 0005423D push edx
        CallAt(c, 0x003E8570, 0x00054243);  // 0005423E call 0x003E8570
        return Ret(c);  // 00054243 ret
    }
    if (c.eax == 0xA2u) {  // 00054249 jnz 0x00054252
        Push(c, c.edx);  // 0005424B push edx
        CallAt(c, 0x003E85E0, 0x00054251);  // 0005424C call 0x003E85E0
        return Ret(c);  // 00054251 ret
    }
    if (c.eax == 0xA3u) {  // 00054257 jnz 0x00054260
        Push(c, c.edx);  // 00054259 push edx
        CallAt(c, 0x003E8650, 0x0005425F);  // 0005425A call 0x003E8650
        return Ret(c);  // 0005425F ret
    }
    if (c.eax == 0xA4u) {  // 00054265 jnz 0x0005426E
        Push(c, c.edx);  // 00054267 push edx
        CallAt(c, 0x003E8670, 0x0005426D);  // 00054268 call 0x003E8670
        return Ret(c);  // 0005426D ret
    }
    if (c.eax == 0xA5u) {  // 00054273 jnz 0x0005427B
        Push(c, c.edx);  // 00054275 push edx
        CallAt(c, 0x003E8690, 0x0005427B);  // 00054276 call 0x003E8690
    }
    return Ret(c);  // 0005427B ret
}

// SetRenderState_00054790 (00054790): (eax the state, edx its value) one of the copies of D3DDevice_SetRenderState (00047F30) in the shader code
void SetRenderState_00054790(X86Context& c) {
    if (int32_t(c.eax) < int32_t(0x5Cu)) {  // 00054793 jnl 0x000547A1
        c.ecx = R32(c.eax * 4 + 0x831610u);  // 00054795 mov ecx, [eax*4+0x831610]
        return Jump(c, 0x003E89F0);  // 0005479C jmp 0x003E89F0
    }
    if (int32_t(c.eax) < int32_t(0x88u)) {  // 000547A6 jnl 0x000547BD
        c.ecx = R32(c.eax * 4 + 0x8313E0u);  // 000547A8 mov ecx, [eax*4+0x8313E0]
        W32(0x3F8320u, R32(0x3F8320u) | c.ecx);  // 000547AF or [0x003F8320], ecx
        W32(c.eax * 4 + 0x3F8328u, c.edx);  // 000547B5 mov [eax*4+0x3F8328], edx
        return Ret(c);  // 000547BC ret
    }
    if (c.eax != 0x88u) goto loc_000547C6;  // jnz 0x000547C6
    Push(c, c.edx);  // 000547BF push edx
    CallAt(c, 0x003E89C0, 0x000547C5);  // 000547C0 call 0x003E89C0
    return Ret(c);  // 000547C5 ret
loc_000547C6:
    if (c.eax == 0x89u) {  // 000547CB jnz 0x000547D4
        Push(c, c.edx);  // 000547CD push edx
        CallAt(c, 0x003E8970, 0x000547D3);  // 000547CE call 0x003E8970
        return Ret(c);  // 000547D3 ret
    }
    if (c.eax == 0x8Au) {  // 000547D9 jnz 0x000547E2
        Push(c, c.edx);  // 000547DB push edx
        CallAt(c, 0x003E8090, 0x000547E1);  // 000547DC call 0x003E8090
        return Ret(c);  // 000547E1 ret
    }
    if (c.eax == 0x8Bu) {  // 000547E7 jnz 0x000547F0
        Push(c, c.edx);  // 000547E9 push edx
        CallAt(c, 0x003E88A0, 0x000547EF);  // 000547EA call 0x003E88A0
        return Ret(c);  // 000547EF ret
    }
    if (c.eax == 0x8Cu) {  // 000547F5 jnz 0x000547FE
        Push(c, c.edx);  // 000547F7 push edx
        CallAt(c, 0x003E88F0, 0x000547FD);  // 000547F8 call 0x003E88F0
        return Ret(c);  // 000547FD ret
    }
    if (c.eax == 0x8Du) {  // 00054803 jnz 0x0005480C
        Push(c, c.edx);  // 00054805 push edx
        CallAt(c, 0x003E8910, 0x0005480B);  // 00054806 call 0x003E8910
        return Ret(c);  // 0005480B ret
    }
    if (c.eax == 0x8Eu) {  // 00054811 jnz 0x0005481A
        Push(c, c.edx);  // 00054813 push edx
        CallAt(c, 0x003E81C0, 0x00054819);  // 00054814 call 0x003E81C0
        return Ret(c);  // 00054819 ret
    }
    if (c.eax == 0x8Fu) {  // 0005481F jnz 0x00054828
        Push(c, c.edx);  // 00054821 push edx
        CallAt(c, 0x003E8210, 0x00054827);  // 00054822 call 0x003E8210
        return Ret(c);  // 00054827 ret
    }
    if (c.eax == 0x90u) {  // 0005482D jnz 0x00054836
        Push(c, c.edx);  // 0005482F push edx
        CallAt(c, 0x003E82B0, 0x00054835);  // 00054830 call 0x003E82B0
        return Ret(c);  // 00054835 ret
    }
    if (c.eax == 0x91u) {  // 0005483B jnz 0x00054844
        Push(c, c.edx);  // 0005483D push edx
        CallAt(c, 0x003E8360, 0x00054843);  // 0005483E call 0x003E8360
        return Ret(c);  // 00054843 ret
    }
    if (c.eax == 0x93u) {  // 00054849 jnz 0x00054852
        Push(c, c.edx);  // 0005484B push edx
        CallAt(c, 0x003E80F0, 0x00054851);  // 0005484C call 0x003E80F0
        return Ret(c);  // 00054851 ret
    }
    if (c.eax == 0x92u) {  // 00054857 jnz 0x00054860
        Push(c, c.edx);  // 00054859 push edx
        CallAt(c, 0x003E8170, 0x0005485F);  // 0005485A call 0x003E8170
        return Ret(c);  // 0005485F ret
    }
    if (c.eax == 0x94u) {  // 00054865 jnz 0x0005486E
        Push(c, c.edx);  // 00054867 push edx
        CallAt(c, 0x003E83E0, 0x0005486D);  // 00054868 call 0x003E83E0
        return Ret(c);  // 0005486D ret
    }
    if (c.eax == 0x95u) {  // 00054873 jnz 0x0005487C
        Push(c, c.edx);  // 00054875 push edx
        CallAt(c, 0x003E86B0, 0x0005487B);  // 00054876 call 0x003E86B0
        return Ret(c);  // 0005487B ret
    }
    if (c.eax == 0x96u) {  // 00054881 jnz 0x0005488A
        Push(c, c.edx);  // 00054883 push edx
        CallAt(c, 0x003E8840, 0x00054889);  // 00054884 call 0x003E8840
        return Ret(c);  // 00054889 ret
    }
    if (c.eax == 0x97u) {  // 0005488F jnz 0x00054898
        Push(c, c.edx);  // 00054891 push edx
        CallAt(c, 0x003E8010, 0x00054897);  // 00054892 call 0x003E8010
        return Ret(c);  // 00054897 ret
    }
    if (c.eax == 0x98u) {  // 0005489D jnz 0x000548A6
        Push(c, c.edx);  // 0005489F push edx
        CallAt(c, 0x003E87C0, 0x000548A5);  // 000548A0 call 0x003E87C0
        return Ret(c);  // 000548A5 ret
    }
    if (c.eax == 0x99u) {  // 000548AB jnz 0x000548B4
        Push(c, c.edx);  // 000548AD push edx
        CallAt(c, 0x003E8800, 0x000548B3);  // 000548AE call 0x003E8800
        return Ret(c);  // 000548B3 ret
    }
    if (c.eax == 0x9Au) {  // 000548B9 jnz 0x000548C2
        Push(c, c.edx);  // 000548BB push edx
        CallAt(c, 0x003E8760, 0x000548C1);  // 000548BC call 0x003E8760
        return Ret(c);  // 000548C1 ret
    }
    if (c.eax == 0x9Bu) {  // 000548C7 jnz 0x000548D0
        Push(c, c.edx);  // 000548C9 push edx
        CallAt(c, 0x003E8790, 0x000548CF);  // 000548CA call 0x003E8790
        return Ret(c);  // 000548CF ret
    }
    if (c.eax == 0x9Cu) {  // 000548D5 jnz 0x000548DE
        Push(c, c.edx);  // 000548D7 push edx
        CallAt(c, 0x003E8050, 0x000548DD);  // 000548D8 call 0x003E8050
        return Ret(c);  // 000548DD ret
    }
    if (c.eax == 0x9Du) {  // 000548E3 jnz 0x000548EC
        Push(c, c.edx);  // 000548E5 push edx
        CallAt(c, 0x003E8440, 0x000548EB);  // 000548E6 call 0x003E8440
        return Ret(c);  // 000548EB ret
    }
    if (c.eax == 0x9Eu) {  // 000548F1 jnz 0x000548FA
        Push(c, c.edx);  // 000548F3 push edx
        CallAt(c, 0x003E8820, 0x000548F9);  // 000548F4 call 0x003E8820
        return Ret(c);  // 000548F9 ret
    }
    if (c.eax == 0x9Fu) {  // 000548FF jnz 0x00054908
        Push(c, c.edx);  // 00054901 push edx
        CallAt(c, 0x003E84B0, 0x00054907);  // 00054902 call 0x003E84B0
        return Ret(c);  // 00054907 ret
    }
    if (c.eax == 0xA0u) {  // 0005490D jnz 0x00054916
        Push(c, c.edx);  // 0005490F push edx
        CallAt(c, 0x003E8530, 0x00054915);  // 00054910 call 0x003E8530
        return Ret(c);  // 00054915 ret
    }
    if (c.eax == 0xA1u) {  // 0005491B jnz 0x00054924
        Push(c, c.edx);  // 0005491D push edx
        CallAt(c, 0x003E8570, 0x00054923);  // 0005491E call 0x003E8570
        return Ret(c);  // 00054923 ret
    }
    if (c.eax == 0xA2u) {  // 00054929 jnz 0x00054932
        Push(c, c.edx);  // 0005492B push edx
        CallAt(c, 0x003E85E0, 0x00054931);  // 0005492C call 0x003E85E0
        return Ret(c);  // 00054931 ret
    }
    if (c.eax == 0xA3u) {  // 00054937 jnz 0x00054940
        Push(c, c.edx);  // 00054939 push edx
        CallAt(c, 0x003E8650, 0x0005493F);  // 0005493A call 0x003E8650
        return Ret(c);  // 0005493F ret
    }
    if (c.eax == 0xA4u) {  // 00054945 jnz 0x0005494E
        Push(c, c.edx);  // 00054947 push edx
        CallAt(c, 0x003E8670, 0x0005494D);  // 00054948 call 0x003E8670
        return Ret(c);  // 0005494D ret
    }
    if (c.eax == 0xA5u) {  // 00054953 jnz 0x0005495B
        Push(c, c.edx);  // 00054955 push edx
        CallAt(c, 0x003E8690, 0x0005495B);  // 00054956 call 0x003E8690
    }
    return Ret(c);  // 0005495B ret
}

// SetRenderState_000630B0 (000630B0): (esi the state, edi its value) one of the copies of D3DDevice_SetRenderState (00047F30) in the shader code
void SetRenderState_000630B0(X86Context& c) {
    if (int32_t(c.esi) < int32_t(0x5Cu)) {  // 000630B3 jnl 0x000630CB
        c.ecx = R32(c.esi * 4 + 0x831610u);  // 000630B5 mov ecx, [esi*4+0x831610]
        c.edx = c.edi;  // 000630BC mov edx, edi
        CallAt(c, 0x003E89F0, 0x000630C3);  // 000630BE call 0x003E89F0
        W32(c.esi * 4 + 0x3F8328u, c.edi);  // 000630C3 mov [esi*4+0x3F8328], edi
        return Ret(c);  // 000630CA ret
    }
    if (int32_t(c.esi) < int32_t(0x88u)) {  // 000630D1 jnl 0x000630F0
        c.ecx = R32(0x3F8320u);  // 000630D3 mov ecx, [0x003F8320]
        c.eax = R32(c.esi * 4 + 0x8313E0u);  // 000630D9 mov eax, [esi*4+0x8313E0]
        c.ecx = c.ecx | c.eax;  // 000630E0 or ecx, eax
        W32(0x3F8320u, c.ecx);  // 000630E2 mov [0x003F8320], ecx
        W32(c.esi * 4 + 0x3F8328u, c.edi);  // 000630E8 mov [esi*4+0x3F8328], edi
        return Ret(c);  // 000630EF ret
    }
    if (c.esi != 0x88u) goto loc_000630F9;  // jnz 0x000630F9
    Push(c, c.edi);  // 000630F2 push edi
    CallAt(c, 0x003E89C0, 0x000630F8);  // 000630F3 call 0x003E89C0
    return Ret(c);  // 000630F8 ret
loc_000630F9:
    if (c.esi == 0x89u) {  // 000630FF jnz 0x00063108
        Push(c, c.edi);  // 00063101 push edi
        CallAt(c, 0x003E8970, 0x00063107);  // 00063102 call 0x003E8970
        return Ret(c);  // 00063107 ret
    }
    if (c.esi == 0x8Au) {  // 0006310E jnz 0x00063117
        Push(c, c.edi);  // 00063110 push edi
        CallAt(c, 0x003E8090, 0x00063116);  // 00063111 call 0x003E8090
        return Ret(c);  // 00063116 ret
    }
    if (c.esi == 0x8Bu) {  // 0006311D jnz 0x00063126
        Push(c, c.edi);  // 0006311F push edi
        CallAt(c, 0x003E88A0, 0x00063125);  // 00063120 call 0x003E88A0
        return Ret(c);  // 00063125 ret
    }
    if (c.esi == 0x8Cu) {  // 0006312C jnz 0x00063135
        Push(c, c.edi);  // 0006312E push edi
        CallAt(c, 0x003E88F0, 0x00063134);  // 0006312F call 0x003E88F0
        return Ret(c);  // 00063134 ret
    }
    if (c.esi == 0x8Du) {  // 0006313B jnz 0x00063144
        Push(c, c.edi);  // 0006313D push edi
        CallAt(c, 0x003E8910, 0x00063143);  // 0006313E call 0x003E8910
        return Ret(c);  // 00063143 ret
    }
    if (c.esi == 0x8Eu) {  // 0006314A jnz 0x00063153
        Push(c, c.edi);  // 0006314C push edi
        CallAt(c, 0x003E81C0, 0x00063152);  // 0006314D call 0x003E81C0
        return Ret(c);  // 00063152 ret
    }
    if (c.esi == 0x8Fu) {  // 00063159 jnz 0x00063162
        Push(c, c.edi);  // 0006315B push edi
        CallAt(c, 0x003E8210, 0x00063161);  // 0006315C call 0x003E8210
        return Ret(c);  // 00063161 ret
    }
    if (c.esi == 0x90u) {  // 00063168 jnz 0x00063171
        Push(c, c.edi);  // 0006316A push edi
        CallAt(c, 0x003E82B0, 0x00063170);  // 0006316B call 0x003E82B0
        return Ret(c);  // 00063170 ret
    }
    if (c.esi == 0x91u) {  // 00063177 jnz 0x00063180
        Push(c, c.edi);  // 00063179 push edi
        CallAt(c, 0x003E8360, 0x0006317F);  // 0006317A call 0x003E8360
        return Ret(c);  // 0006317F ret
    }
    if (c.esi == 0x93u) {  // 00063186 jnz 0x0006318F
        Push(c, c.edi);  // 00063188 push edi
        CallAt(c, 0x003E80F0, 0x0006318E);  // 00063189 call 0x003E80F0
        return Ret(c);  // 0006318E ret
    }
    if (c.esi == 0x92u) {  // 00063195 jnz 0x0006319E
        Push(c, c.edi);  // 00063197 push edi
        CallAt(c, 0x003E8170, 0x0006319D);  // 00063198 call 0x003E8170
        return Ret(c);  // 0006319D ret
    }
    if (c.esi == 0x94u) {  // 000631A4 jnz 0x000631AD
        Push(c, c.edi);  // 000631A6 push edi
        CallAt(c, 0x003E83E0, 0x000631AC);  // 000631A7 call 0x003E83E0
        return Ret(c);  // 000631AC ret
    }
    if (c.esi == 0x95u) {  // 000631B3 jnz 0x000631BC
        Push(c, c.edi);  // 000631B5 push edi
        CallAt(c, 0x003E86B0, 0x000631BB);  // 000631B6 call 0x003E86B0
        return Ret(c);  // 000631BB ret
    }
    if (c.esi == 0x96u) {  // 000631C2 jnz 0x000631CB
        Push(c, c.edi);  // 000631C4 push edi
        CallAt(c, 0x003E8840, 0x000631CA);  // 000631C5 call 0x003E8840
        return Ret(c);  // 000631CA ret
    }
    if (c.esi == 0x97u) {  // 000631D1 jnz 0x000631DA
        Push(c, c.edi);  // 000631D3 push edi
        CallAt(c, 0x003E8010, 0x000631D9);  // 000631D4 call 0x003E8010
        return Ret(c);  // 000631D9 ret
    }
    if (c.esi == 0x98u) {  // 000631E0 jnz 0x000631E9
        Push(c, c.edi);  // 000631E2 push edi
        CallAt(c, 0x003E87C0, 0x000631E8);  // 000631E3 call 0x003E87C0
        return Ret(c);  // 000631E8 ret
    }
    if (c.esi == 0x99u) {  // 000631EF jnz 0x000631F8
        Push(c, c.edi);  // 000631F1 push edi
        CallAt(c, 0x003E8800, 0x000631F7);  // 000631F2 call 0x003E8800
        return Ret(c);  // 000631F7 ret
    }
    if (c.esi == 0x9Au) {  // 000631FE jnz 0x00063207
        Push(c, c.edi);  // 00063200 push edi
        CallAt(c, 0x003E8760, 0x00063206);  // 00063201 call 0x003E8760
        return Ret(c);  // 00063206 ret
    }
    if (c.esi == 0x9Bu) {  // 0006320D jnz 0x00063216
        Push(c, c.edi);  // 0006320F push edi
        CallAt(c, 0x003E8790, 0x00063215);  // 00063210 call 0x003E8790
        return Ret(c);  // 00063215 ret
    }
    if (c.esi == 0x9Cu) {  // 0006321C jnz 0x00063225
        Push(c, c.edi);  // 0006321E push edi
        CallAt(c, 0x003E8050, 0x00063224);  // 0006321F call 0x003E8050
        return Ret(c);  // 00063224 ret
    }
    if (c.esi == 0x9Du) {  // 0006322B jnz 0x00063234
        Push(c, c.edi);  // 0006322D push edi
        CallAt(c, 0x003E8440, 0x00063233);  // 0006322E call 0x003E8440
        return Ret(c);  // 00063233 ret
    }
    if (c.esi == 0x9Eu) {  // 0006323A jnz 0x00063243
        Push(c, c.edi);  // 0006323C push edi
        CallAt(c, 0x003E8820, 0x00063242);  // 0006323D call 0x003E8820
        return Ret(c);  // 00063242 ret
    }
    if (c.esi == 0x9Fu) {  // 00063249 jnz 0x00063252
        Push(c, c.edi);  // 0006324B push edi
        CallAt(c, 0x003E84B0, 0x00063251);  // 0006324C call 0x003E84B0
        return Ret(c);  // 00063251 ret
    }
    if (c.esi == 0xA0u) {  // 00063258 jnz 0x00063261
        Push(c, c.edi);  // 0006325A push edi
        CallAt(c, 0x003E8530, 0x00063260);  // 0006325B call 0x003E8530
        return Ret(c);  // 00063260 ret
    }
    if (c.esi == 0xA1u) {  // 00063267 jnz 0x00063270
        Push(c, c.edi);  // 00063269 push edi
        CallAt(c, 0x003E8570, 0x0006326F);  // 0006326A call 0x003E8570
        return Ret(c);  // 0006326F ret
    }
    if (c.esi == 0xA2u) {  // 00063276 jnz 0x0006327F
        Push(c, c.edi);  // 00063278 push edi
        CallAt(c, 0x003E85E0, 0x0006327E);  // 00063279 call 0x003E85E0
        return Ret(c);  // 0006327E ret
    }
    if (c.esi == 0xA3u) {  // 00063285 jnz 0x0006328E
        Push(c, c.edi);  // 00063287 push edi
        CallAt(c, 0x003E8650, 0x0006328D);  // 00063288 call 0x003E8650
        return Ret(c);  // 0006328D ret
    }
    if (c.esi == 0xA4u) {  // 00063294 jnz 0x0006329D
        Push(c, c.edi);  // 00063296 push edi
        CallAt(c, 0x003E8670, 0x0006329C);  // 00063297 call 0x003E8670
        return Ret(c);  // 0006329C ret
    }
    if (c.esi == 0xA5u) {  // 000632A3 jnz 0x000632AB
        Push(c, c.edi);  // 000632A5 push edi
        CallAt(c, 0x003E8690, 0x000632AB);  // 000632A6 call 0x003E8690
    }
    return Ret(c);  // 000632AB ret
}

// SetRenderState_0006B8B0 (0006B8B0): (esi the state, edi its value) one of the copies of D3DDevice_SetRenderState (00047F30) in the shader code
void SetRenderState_0006B8B0(X86Context& c) {
    if (int32_t(c.esi) < int32_t(0x5Cu)) {  // 0006B8B3 jnl 0x0006B8CB
        c.ecx = R32(c.esi * 4 + 0x831610u);  // 0006B8B5 mov ecx, [esi*4+0x831610]
        c.edx = c.edi;  // 0006B8BC mov edx, edi
        CallAt(c, 0x003E89F0, 0x0006B8C3);  // 0006B8BE call 0x003E89F0
        W32(c.esi * 4 + 0x3F8328u, c.edi);  // 0006B8C3 mov [esi*4+0x3F8328], edi
        return Ret(c);  // 0006B8CA ret
    }
    if (int32_t(c.esi) < int32_t(0x88u)) {  // 0006B8D1 jnl 0x0006B8F0
        c.ecx = R32(0x3F8320u);  // 0006B8D3 mov ecx, [0x003F8320]
        c.eax = R32(c.esi * 4 + 0x8313E0u);  // 0006B8D9 mov eax, [esi*4+0x8313E0]
        c.ecx = c.ecx | c.eax;  // 0006B8E0 or ecx, eax
        W32(0x3F8320u, c.ecx);  // 0006B8E2 mov [0x003F8320], ecx
        W32(c.esi * 4 + 0x3F8328u, c.edi);  // 0006B8E8 mov [esi*4+0x3F8328], edi
        return Ret(c);  // 0006B8EF ret
    }
    if (c.esi != 0x88u) goto loc_0006B8F9;  // jnz 0x0006B8F9
    Push(c, c.edi);  // 0006B8F2 push edi
    CallAt(c, 0x003E89C0, 0x0006B8F8);  // 0006B8F3 call 0x003E89C0
    return Ret(c);  // 0006B8F8 ret
loc_0006B8F9:
    if (c.esi == 0x89u) {  // 0006B8FF jnz 0x0006B908
        Push(c, c.edi);  // 0006B901 push edi
        CallAt(c, 0x003E8970, 0x0006B907);  // 0006B902 call 0x003E8970
        return Ret(c);  // 0006B907 ret
    }
    if (c.esi == 0x8Au) {  // 0006B90E jnz 0x0006B917
        Push(c, c.edi);  // 0006B910 push edi
        CallAt(c, 0x003E8090, 0x0006B916);  // 0006B911 call 0x003E8090
        return Ret(c);  // 0006B916 ret
    }
    if (c.esi == 0x8Bu) {  // 0006B91D jnz 0x0006B926
        Push(c, c.edi);  // 0006B91F push edi
        CallAt(c, 0x003E88A0, 0x0006B925);  // 0006B920 call 0x003E88A0
        return Ret(c);  // 0006B925 ret
    }
    if (c.esi == 0x8Cu) {  // 0006B92C jnz 0x0006B935
        Push(c, c.edi);  // 0006B92E push edi
        CallAt(c, 0x003E88F0, 0x0006B934);  // 0006B92F call 0x003E88F0
        return Ret(c);  // 0006B934 ret
    }
    if (c.esi == 0x8Du) {  // 0006B93B jnz 0x0006B944
        Push(c, c.edi);  // 0006B93D push edi
        CallAt(c, 0x003E8910, 0x0006B943);  // 0006B93E call 0x003E8910
        return Ret(c);  // 0006B943 ret
    }
    if (c.esi == 0x8Eu) {  // 0006B94A jnz 0x0006B953
        Push(c, c.edi);  // 0006B94C push edi
        CallAt(c, 0x003E81C0, 0x0006B952);  // 0006B94D call 0x003E81C0
        return Ret(c);  // 0006B952 ret
    }
    if (c.esi == 0x8Fu) {  // 0006B959 jnz 0x0006B962
        Push(c, c.edi);  // 0006B95B push edi
        CallAt(c, 0x003E8210, 0x0006B961);  // 0006B95C call 0x003E8210
        return Ret(c);  // 0006B961 ret
    }
    if (c.esi == 0x90u) {  // 0006B968 jnz 0x0006B971
        Push(c, c.edi);  // 0006B96A push edi
        CallAt(c, 0x003E82B0, 0x0006B970);  // 0006B96B call 0x003E82B0
        return Ret(c);  // 0006B970 ret
    }
    if (c.esi == 0x91u) {  // 0006B977 jnz 0x0006B980
        Push(c, c.edi);  // 0006B979 push edi
        CallAt(c, 0x003E8360, 0x0006B97F);  // 0006B97A call 0x003E8360
        return Ret(c);  // 0006B97F ret
    }
    if (c.esi == 0x93u) {  // 0006B986 jnz 0x0006B98F
        Push(c, c.edi);  // 0006B988 push edi
        CallAt(c, 0x003E80F0, 0x0006B98E);  // 0006B989 call 0x003E80F0
        return Ret(c);  // 0006B98E ret
    }
    if (c.esi == 0x92u) {  // 0006B995 jnz 0x0006B99E
        Push(c, c.edi);  // 0006B997 push edi
        CallAt(c, 0x003E8170, 0x0006B99D);  // 0006B998 call 0x003E8170
        return Ret(c);  // 0006B99D ret
    }
    if (c.esi == 0x94u) {  // 0006B9A4 jnz 0x0006B9AD
        Push(c, c.edi);  // 0006B9A6 push edi
        CallAt(c, 0x003E83E0, 0x0006B9AC);  // 0006B9A7 call 0x003E83E0
        return Ret(c);  // 0006B9AC ret
    }
    if (c.esi == 0x95u) {  // 0006B9B3 jnz 0x0006B9BC
        Push(c, c.edi);  // 0006B9B5 push edi
        CallAt(c, 0x003E86B0, 0x0006B9BB);  // 0006B9B6 call 0x003E86B0
        return Ret(c);  // 0006B9BB ret
    }
    if (c.esi == 0x96u) {  // 0006B9C2 jnz 0x0006B9CB
        Push(c, c.edi);  // 0006B9C4 push edi
        CallAt(c, 0x003E8840, 0x0006B9CA);  // 0006B9C5 call 0x003E8840
        return Ret(c);  // 0006B9CA ret
    }
    if (c.esi == 0x97u) {  // 0006B9D1 jnz 0x0006B9DA
        Push(c, c.edi);  // 0006B9D3 push edi
        CallAt(c, 0x003E8010, 0x0006B9D9);  // 0006B9D4 call 0x003E8010
        return Ret(c);  // 0006B9D9 ret
    }
    if (c.esi == 0x98u) {  // 0006B9E0 jnz 0x0006B9E9
        Push(c, c.edi);  // 0006B9E2 push edi
        CallAt(c, 0x003E87C0, 0x0006B9E8);  // 0006B9E3 call 0x003E87C0
        return Ret(c);  // 0006B9E8 ret
    }
    if (c.esi == 0x99u) {  // 0006B9EF jnz 0x0006B9F8
        Push(c, c.edi);  // 0006B9F1 push edi
        CallAt(c, 0x003E8800, 0x0006B9F7);  // 0006B9F2 call 0x003E8800
        return Ret(c);  // 0006B9F7 ret
    }
    if (c.esi == 0x9Au) {  // 0006B9FE jnz 0x0006BA07
        Push(c, c.edi);  // 0006BA00 push edi
        CallAt(c, 0x003E8760, 0x0006BA06);  // 0006BA01 call 0x003E8760
        return Ret(c);  // 0006BA06 ret
    }
    if (c.esi == 0x9Bu) {  // 0006BA0D jnz 0x0006BA16
        Push(c, c.edi);  // 0006BA0F push edi
        CallAt(c, 0x003E8790, 0x0006BA15);  // 0006BA10 call 0x003E8790
        return Ret(c);  // 0006BA15 ret
    }
    if (c.esi == 0x9Cu) {  // 0006BA1C jnz 0x0006BA25
        Push(c, c.edi);  // 0006BA1E push edi
        CallAt(c, 0x003E8050, 0x0006BA24);  // 0006BA1F call 0x003E8050
        return Ret(c);  // 0006BA24 ret
    }
    if (c.esi == 0x9Du) {  // 0006BA2B jnz 0x0006BA34
        Push(c, c.edi);  // 0006BA2D push edi
        CallAt(c, 0x003E8440, 0x0006BA33);  // 0006BA2E call 0x003E8440
        return Ret(c);  // 0006BA33 ret
    }
    if (c.esi == 0x9Eu) {  // 0006BA3A jnz 0x0006BA43
        Push(c, c.edi);  // 0006BA3C push edi
        CallAt(c, 0x003E8820, 0x0006BA42);  // 0006BA3D call 0x003E8820
        return Ret(c);  // 0006BA42 ret
    }
    if (c.esi == 0x9Fu) {  // 0006BA49 jnz 0x0006BA52
        Push(c, c.edi);  // 0006BA4B push edi
        CallAt(c, 0x003E84B0, 0x0006BA51);  // 0006BA4C call 0x003E84B0
        return Ret(c);  // 0006BA51 ret
    }
    if (c.esi == 0xA0u) {  // 0006BA58 jnz 0x0006BA61
        Push(c, c.edi);  // 0006BA5A push edi
        CallAt(c, 0x003E8530, 0x0006BA60);  // 0006BA5B call 0x003E8530
        return Ret(c);  // 0006BA60 ret
    }
    if (c.esi == 0xA1u) {  // 0006BA67 jnz 0x0006BA70
        Push(c, c.edi);  // 0006BA69 push edi
        CallAt(c, 0x003E8570, 0x0006BA6F);  // 0006BA6A call 0x003E8570
        return Ret(c);  // 0006BA6F ret
    }
    if (c.esi == 0xA2u) {  // 0006BA76 jnz 0x0006BA7F
        Push(c, c.edi);  // 0006BA78 push edi
        CallAt(c, 0x003E85E0, 0x0006BA7E);  // 0006BA79 call 0x003E85E0
        return Ret(c);  // 0006BA7E ret
    }
    if (c.esi == 0xA3u) {  // 0006BA85 jnz 0x0006BA8E
        Push(c, c.edi);  // 0006BA87 push edi
        CallAt(c, 0x003E8650, 0x0006BA8D);  // 0006BA88 call 0x003E8650
        return Ret(c);  // 0006BA8D ret
    }
    if (c.esi == 0xA4u) {  // 0006BA94 jnz 0x0006BA9D
        Push(c, c.edi);  // 0006BA96 push edi
        CallAt(c, 0x003E8670, 0x0006BA9C);  // 0006BA97 call 0x003E8670
        return Ret(c);  // 0006BA9C ret
    }
    if (c.esi == 0xA5u) {  // 0006BAA3 jnz 0x0006BAAB
        Push(c, c.edi);  // 0006BAA5 push edi
        CallAt(c, 0x003E8690, 0x0006BAAB);  // 0006BAA6 call 0x003E8690
    }
    return Ret(c);  // 0006BAAB ret
}

// SetRenderState_00071030 (00071030): (esi the state, edi its value) one of the copies of D3DDevice_SetRenderState (00047F30) in the shader code
void SetRenderState_00071030(X86Context& c) {
    if (int32_t(c.esi) < int32_t(0x5Cu)) {  // 00071033 jnl 0x0007104B
        c.ecx = R32(c.esi * 4 + 0x831610u);  // 00071035 mov ecx, [esi*4+0x831610]
        c.edx = c.edi;  // 0007103C mov edx, edi
        CallAt(c, 0x003E89F0, 0x00071043);  // 0007103E call 0x003E89F0
        W32(c.esi * 4 + 0x3F8328u, c.edi);  // 00071043 mov [esi*4+0x3F8328], edi
        return Ret(c);  // 0007104A ret
    }
    if (int32_t(c.esi) < int32_t(0x88u)) {  // 00071051 jnl 0x00071070
        c.ecx = R32(0x3F8320u);  // 00071053 mov ecx, [0x003F8320]
        c.eax = R32(c.esi * 4 + 0x8313E0u);  // 00071059 mov eax, [esi*4+0x8313E0]
        c.ecx = c.ecx | c.eax;  // 00071060 or ecx, eax
        W32(0x3F8320u, c.ecx);  // 00071062 mov [0x003F8320], ecx
        W32(c.esi * 4 + 0x3F8328u, c.edi);  // 00071068 mov [esi*4+0x3F8328], edi
        return Ret(c);  // 0007106F ret
    }
    if (c.esi != 0x88u) goto loc_00071079;  // jnz 0x00071079
    Push(c, c.edi);  // 00071072 push edi
    CallAt(c, 0x003E89C0, 0x00071078);  // 00071073 call 0x003E89C0
    return Ret(c);  // 00071078 ret
loc_00071079:
    if (c.esi == 0x89u) {  // 0007107F jnz 0x00071088
        Push(c, c.edi);  // 00071081 push edi
        CallAt(c, 0x003E8970, 0x00071087);  // 00071082 call 0x003E8970
        return Ret(c);  // 00071087 ret
    }
    if (c.esi == 0x8Au) {  // 0007108E jnz 0x00071097
        Push(c, c.edi);  // 00071090 push edi
        CallAt(c, 0x003E8090, 0x00071096);  // 00071091 call 0x003E8090
        return Ret(c);  // 00071096 ret
    }
    if (c.esi == 0x8Bu) {  // 0007109D jnz 0x000710A6
        Push(c, c.edi);  // 0007109F push edi
        CallAt(c, 0x003E88A0, 0x000710A5);  // 000710A0 call 0x003E88A0
        return Ret(c);  // 000710A5 ret
    }
    if (c.esi == 0x8Cu) {  // 000710AC jnz 0x000710B5
        Push(c, c.edi);  // 000710AE push edi
        CallAt(c, 0x003E88F0, 0x000710B4);  // 000710AF call 0x003E88F0
        return Ret(c);  // 000710B4 ret
    }
    if (c.esi == 0x8Du) {  // 000710BB jnz 0x000710C4
        Push(c, c.edi);  // 000710BD push edi
        CallAt(c, 0x003E8910, 0x000710C3);  // 000710BE call 0x003E8910
        return Ret(c);  // 000710C3 ret
    }
    if (c.esi == 0x8Eu) {  // 000710CA jnz 0x000710D3
        Push(c, c.edi);  // 000710CC push edi
        CallAt(c, 0x003E81C0, 0x000710D2);  // 000710CD call 0x003E81C0
        return Ret(c);  // 000710D2 ret
    }
    if (c.esi == 0x8Fu) {  // 000710D9 jnz 0x000710E2
        Push(c, c.edi);  // 000710DB push edi
        CallAt(c, 0x003E8210, 0x000710E1);  // 000710DC call 0x003E8210
        return Ret(c);  // 000710E1 ret
    }
    if (c.esi == 0x90u) {  // 000710E8 jnz 0x000710F1
        Push(c, c.edi);  // 000710EA push edi
        CallAt(c, 0x003E82B0, 0x000710F0);  // 000710EB call 0x003E82B0
        return Ret(c);  // 000710F0 ret
    }
    if (c.esi == 0x91u) {  // 000710F7 jnz 0x00071100
        Push(c, c.edi);  // 000710F9 push edi
        CallAt(c, 0x003E8360, 0x000710FF);  // 000710FA call 0x003E8360
        return Ret(c);  // 000710FF ret
    }
    if (c.esi == 0x93u) {  // 00071106 jnz 0x0007110F
        Push(c, c.edi);  // 00071108 push edi
        CallAt(c, 0x003E80F0, 0x0007110E);  // 00071109 call 0x003E80F0
        return Ret(c);  // 0007110E ret
    }
    if (c.esi == 0x92u) {  // 00071115 jnz 0x0007111E
        Push(c, c.edi);  // 00071117 push edi
        CallAt(c, 0x003E8170, 0x0007111D);  // 00071118 call 0x003E8170
        return Ret(c);  // 0007111D ret
    }
    if (c.esi == 0x94u) {  // 00071124 jnz 0x0007112D
        Push(c, c.edi);  // 00071126 push edi
        CallAt(c, 0x003E83E0, 0x0007112C);  // 00071127 call 0x003E83E0
        return Ret(c);  // 0007112C ret
    }
    if (c.esi == 0x95u) {  // 00071133 jnz 0x0007113C
        Push(c, c.edi);  // 00071135 push edi
        CallAt(c, 0x003E86B0, 0x0007113B);  // 00071136 call 0x003E86B0
        return Ret(c);  // 0007113B ret
    }
    if (c.esi == 0x96u) {  // 00071142 jnz 0x0007114B
        Push(c, c.edi);  // 00071144 push edi
        CallAt(c, 0x003E8840, 0x0007114A);  // 00071145 call 0x003E8840
        return Ret(c);  // 0007114A ret
    }
    if (c.esi == 0x97u) {  // 00071151 jnz 0x0007115A
        Push(c, c.edi);  // 00071153 push edi
        CallAt(c, 0x003E8010, 0x00071159);  // 00071154 call 0x003E8010
        return Ret(c);  // 00071159 ret
    }
    if (c.esi == 0x98u) {  // 00071160 jnz 0x00071169
        Push(c, c.edi);  // 00071162 push edi
        CallAt(c, 0x003E87C0, 0x00071168);  // 00071163 call 0x003E87C0
        return Ret(c);  // 00071168 ret
    }
    if (c.esi == 0x99u) {  // 0007116F jnz 0x00071178
        Push(c, c.edi);  // 00071171 push edi
        CallAt(c, 0x003E8800, 0x00071177);  // 00071172 call 0x003E8800
        return Ret(c);  // 00071177 ret
    }
    if (c.esi == 0x9Au) {  // 0007117E jnz 0x00071187
        Push(c, c.edi);  // 00071180 push edi
        CallAt(c, 0x003E8760, 0x00071186);  // 00071181 call 0x003E8760
        return Ret(c);  // 00071186 ret
    }
    if (c.esi == 0x9Bu) {  // 0007118D jnz 0x00071196
        Push(c, c.edi);  // 0007118F push edi
        CallAt(c, 0x003E8790, 0x00071195);  // 00071190 call 0x003E8790
        return Ret(c);  // 00071195 ret
    }
    if (c.esi == 0x9Cu) {  // 0007119C jnz 0x000711A5
        Push(c, c.edi);  // 0007119E push edi
        CallAt(c, 0x003E8050, 0x000711A4);  // 0007119F call 0x003E8050
        return Ret(c);  // 000711A4 ret
    }
    if (c.esi == 0x9Du) {  // 000711AB jnz 0x000711B4
        Push(c, c.edi);  // 000711AD push edi
        CallAt(c, 0x003E8440, 0x000711B3);  // 000711AE call 0x003E8440
        return Ret(c);  // 000711B3 ret
    }
    if (c.esi == 0x9Eu) {  // 000711BA jnz 0x000711C3
        Push(c, c.edi);  // 000711BC push edi
        CallAt(c, 0x003E8820, 0x000711C2);  // 000711BD call 0x003E8820
        return Ret(c);  // 000711C2 ret
    }
    if (c.esi == 0x9Fu) {  // 000711C9 jnz 0x000711D2
        Push(c, c.edi);  // 000711CB push edi
        CallAt(c, 0x003E84B0, 0x000711D1);  // 000711CC call 0x003E84B0
        return Ret(c);  // 000711D1 ret
    }
    if (c.esi == 0xA0u) {  // 000711D8 jnz 0x000711E1
        Push(c, c.edi);  // 000711DA push edi
        CallAt(c, 0x003E8530, 0x000711E0);  // 000711DB call 0x003E8530
        return Ret(c);  // 000711E0 ret
    }
    if (c.esi == 0xA1u) {  // 000711E7 jnz 0x000711F0
        Push(c, c.edi);  // 000711E9 push edi
        CallAt(c, 0x003E8570, 0x000711EF);  // 000711EA call 0x003E8570
        return Ret(c);  // 000711EF ret
    }
    if (c.esi == 0xA2u) {  // 000711F6 jnz 0x000711FF
        Push(c, c.edi);  // 000711F8 push edi
        CallAt(c, 0x003E85E0, 0x000711FE);  // 000711F9 call 0x003E85E0
        return Ret(c);  // 000711FE ret
    }
    if (c.esi == 0xA3u) {  // 00071205 jnz 0x0007120E
        Push(c, c.edi);  // 00071207 push edi
        CallAt(c, 0x003E8650, 0x0007120D);  // 00071208 call 0x003E8650
        return Ret(c);  // 0007120D ret
    }
    if (c.esi == 0xA4u) {  // 00071214 jnz 0x0007121D
        Push(c, c.edi);  // 00071216 push edi
        CallAt(c, 0x003E8670, 0x0007121C);  // 00071217 call 0x003E8670
        return Ret(c);  // 0007121C ret
    }
    if (c.esi == 0xA5u) {  // 00071223 jnz 0x0007122B
        Push(c, c.edi);  // 00071225 push edi
        CallAt(c, 0x003E8690, 0x0007122B);  // 00071226 call 0x003E8690
    }
    return Ret(c);  // 0007122B ret
}

// SetRenderState_00073870 (00073870): (esi the state, edi its value) one of the copies of D3DDevice_SetRenderState (00047F30) in the shader code
void SetRenderState_00073870(X86Context& c) {
    if (int32_t(c.esi) < int32_t(0x5Cu)) {  // 00073873 jnl 0x0007388B
        c.ecx = R32(c.esi * 4 + 0x831610u);  // 00073875 mov ecx, [esi*4+0x831610]
        c.edx = c.edi;  // 0007387C mov edx, edi
        CallAt(c, 0x003E89F0, 0x00073883);  // 0007387E call 0x003E89F0
        W32(c.esi * 4 + 0x3F8328u, c.edi);  // 00073883 mov [esi*4+0x3F8328], edi
        return Ret(c);  // 0007388A ret
    }
    if (int32_t(c.esi) < int32_t(0x88u)) {  // 00073891 jnl 0x000738B0
        c.ecx = R32(0x3F8320u);  // 00073893 mov ecx, [0x003F8320]
        c.eax = R32(c.esi * 4 + 0x8313E0u);  // 00073899 mov eax, [esi*4+0x8313E0]
        c.ecx = c.ecx | c.eax;  // 000738A0 or ecx, eax
        W32(0x3F8320u, c.ecx);  // 000738A2 mov [0x003F8320], ecx
        W32(c.esi * 4 + 0x3F8328u, c.edi);  // 000738A8 mov [esi*4+0x3F8328], edi
        return Ret(c);  // 000738AF ret
    }
    if (c.esi != 0x88u) goto loc_000738B9;  // jnz 0x000738B9
    Push(c, c.edi);  // 000738B2 push edi
    CallAt(c, 0x003E89C0, 0x000738B8);  // 000738B3 call 0x003E89C0
    return Ret(c);  // 000738B8 ret
loc_000738B9:
    if (c.esi == 0x89u) {  // 000738BF jnz 0x000738C8
        Push(c, c.edi);  // 000738C1 push edi
        CallAt(c, 0x003E8970, 0x000738C7);  // 000738C2 call 0x003E8970
        return Ret(c);  // 000738C7 ret
    }
    if (c.esi == 0x8Au) {  // 000738CE jnz 0x000738D7
        Push(c, c.edi);  // 000738D0 push edi
        CallAt(c, 0x003E8090, 0x000738D6);  // 000738D1 call 0x003E8090
        return Ret(c);  // 000738D6 ret
    }
    if (c.esi == 0x8Bu) {  // 000738DD jnz 0x000738E6
        Push(c, c.edi);  // 000738DF push edi
        CallAt(c, 0x003E88A0, 0x000738E5);  // 000738E0 call 0x003E88A0
        return Ret(c);  // 000738E5 ret
    }
    if (c.esi == 0x8Cu) {  // 000738EC jnz 0x000738F5
        Push(c, c.edi);  // 000738EE push edi
        CallAt(c, 0x003E88F0, 0x000738F4);  // 000738EF call 0x003E88F0
        return Ret(c);  // 000738F4 ret
    }
    if (c.esi == 0x8Du) {  // 000738FB jnz 0x00073904
        Push(c, c.edi);  // 000738FD push edi
        CallAt(c, 0x003E8910, 0x00073903);  // 000738FE call 0x003E8910
        return Ret(c);  // 00073903 ret
    }
    if (c.esi == 0x8Eu) {  // 0007390A jnz 0x00073913
        Push(c, c.edi);  // 0007390C push edi
        CallAt(c, 0x003E81C0, 0x00073912);  // 0007390D call 0x003E81C0
        return Ret(c);  // 00073912 ret
    }
    if (c.esi == 0x8Fu) {  // 00073919 jnz 0x00073922
        Push(c, c.edi);  // 0007391B push edi
        CallAt(c, 0x003E8210, 0x00073921);  // 0007391C call 0x003E8210
        return Ret(c);  // 00073921 ret
    }
    if (c.esi == 0x90u) {  // 00073928 jnz 0x00073931
        Push(c, c.edi);  // 0007392A push edi
        CallAt(c, 0x003E82B0, 0x00073930);  // 0007392B call 0x003E82B0
        return Ret(c);  // 00073930 ret
    }
    if (c.esi == 0x91u) {  // 00073937 jnz 0x00073940
        Push(c, c.edi);  // 00073939 push edi
        CallAt(c, 0x003E8360, 0x0007393F);  // 0007393A call 0x003E8360
        return Ret(c);  // 0007393F ret
    }
    if (c.esi == 0x93u) {  // 00073946 jnz 0x0007394F
        Push(c, c.edi);  // 00073948 push edi
        CallAt(c, 0x003E80F0, 0x0007394E);  // 00073949 call 0x003E80F0
        return Ret(c);  // 0007394E ret
    }
    if (c.esi == 0x92u) {  // 00073955 jnz 0x0007395E
        Push(c, c.edi);  // 00073957 push edi
        CallAt(c, 0x003E8170, 0x0007395D);  // 00073958 call 0x003E8170
        return Ret(c);  // 0007395D ret
    }
    if (c.esi == 0x94u) {  // 00073964 jnz 0x0007396D
        Push(c, c.edi);  // 00073966 push edi
        CallAt(c, 0x003E83E0, 0x0007396C);  // 00073967 call 0x003E83E0
        return Ret(c);  // 0007396C ret
    }
    if (c.esi == 0x95u) {  // 00073973 jnz 0x0007397C
        Push(c, c.edi);  // 00073975 push edi
        CallAt(c, 0x003E86B0, 0x0007397B);  // 00073976 call 0x003E86B0
        return Ret(c);  // 0007397B ret
    }
    if (c.esi == 0x96u) {  // 00073982 jnz 0x0007398B
        Push(c, c.edi);  // 00073984 push edi
        CallAt(c, 0x003E8840, 0x0007398A);  // 00073985 call 0x003E8840
        return Ret(c);  // 0007398A ret
    }
    if (c.esi == 0x97u) {  // 00073991 jnz 0x0007399A
        Push(c, c.edi);  // 00073993 push edi
        CallAt(c, 0x003E8010, 0x00073999);  // 00073994 call 0x003E8010
        return Ret(c);  // 00073999 ret
    }
    if (c.esi == 0x98u) {  // 000739A0 jnz 0x000739A9
        Push(c, c.edi);  // 000739A2 push edi
        CallAt(c, 0x003E87C0, 0x000739A8);  // 000739A3 call 0x003E87C0
        return Ret(c);  // 000739A8 ret
    }
    if (c.esi == 0x99u) {  // 000739AF jnz 0x000739B8
        Push(c, c.edi);  // 000739B1 push edi
        CallAt(c, 0x003E8800, 0x000739B7);  // 000739B2 call 0x003E8800
        return Ret(c);  // 000739B7 ret
    }
    if (c.esi == 0x9Au) {  // 000739BE jnz 0x000739C7
        Push(c, c.edi);  // 000739C0 push edi
        CallAt(c, 0x003E8760, 0x000739C6);  // 000739C1 call 0x003E8760
        return Ret(c);  // 000739C6 ret
    }
    if (c.esi == 0x9Bu) {  // 000739CD jnz 0x000739D6
        Push(c, c.edi);  // 000739CF push edi
        CallAt(c, 0x003E8790, 0x000739D5);  // 000739D0 call 0x003E8790
        return Ret(c);  // 000739D5 ret
    }
    if (c.esi == 0x9Cu) {  // 000739DC jnz 0x000739E5
        Push(c, c.edi);  // 000739DE push edi
        CallAt(c, 0x003E8050, 0x000739E4);  // 000739DF call 0x003E8050
        return Ret(c);  // 000739E4 ret
    }
    if (c.esi == 0x9Du) {  // 000739EB jnz 0x000739F4
        Push(c, c.edi);  // 000739ED push edi
        CallAt(c, 0x003E8440, 0x000739F3);  // 000739EE call 0x003E8440
        return Ret(c);  // 000739F3 ret
    }
    if (c.esi == 0x9Eu) {  // 000739FA jnz 0x00073A03
        Push(c, c.edi);  // 000739FC push edi
        CallAt(c, 0x003E8820, 0x00073A02);  // 000739FD call 0x003E8820
        return Ret(c);  // 00073A02 ret
    }
    if (c.esi == 0x9Fu) {  // 00073A09 jnz 0x00073A12
        Push(c, c.edi);  // 00073A0B push edi
        CallAt(c, 0x003E84B0, 0x00073A11);  // 00073A0C call 0x003E84B0
        return Ret(c);  // 00073A11 ret
    }
    if (c.esi == 0xA0u) {  // 00073A18 jnz 0x00073A21
        Push(c, c.edi);  // 00073A1A push edi
        CallAt(c, 0x003E8530, 0x00073A20);  // 00073A1B call 0x003E8530
        return Ret(c);  // 00073A20 ret
    }
    if (c.esi == 0xA1u) {  // 00073A27 jnz 0x00073A30
        Push(c, c.edi);  // 00073A29 push edi
        CallAt(c, 0x003E8570, 0x00073A2F);  // 00073A2A call 0x003E8570
        return Ret(c);  // 00073A2F ret
    }
    if (c.esi == 0xA2u) {  // 00073A36 jnz 0x00073A3F
        Push(c, c.edi);  // 00073A38 push edi
        CallAt(c, 0x003E85E0, 0x00073A3E);  // 00073A39 call 0x003E85E0
        return Ret(c);  // 00073A3E ret
    }
    if (c.esi == 0xA3u) {  // 00073A45 jnz 0x00073A4E
        Push(c, c.edi);  // 00073A47 push edi
        CallAt(c, 0x003E8650, 0x00073A4D);  // 00073A48 call 0x003E8650
        return Ret(c);  // 00073A4D ret
    }
    if (c.esi == 0xA4u) {  // 00073A54 jnz 0x00073A5D
        Push(c, c.edi);  // 00073A56 push edi
        CallAt(c, 0x003E8670, 0x00073A5C);  // 00073A57 call 0x003E8670
        return Ret(c);  // 00073A5C ret
    }
    if (c.esi == 0xA5u) {  // 00073A63 jnz 0x00073A6B
        Push(c, c.edi);  // 00073A65 push edi
        CallAt(c, 0x003E8690, 0x00073A6B);  // 00073A66 call 0x003E8690
    }
    return Ret(c);  // 00073A6B ret
}

// SetRenderState_00075580 (00075580): (esi the state, edi its value) one of the copies of D3DDevice_SetRenderState (00047F30) in the shader code
void SetRenderState_00075580(X86Context& c) {
    if (int32_t(c.esi) < int32_t(0x5Cu)) {  // 00075583 jnl 0x0007559B
        c.ecx = R32(c.esi * 4 + 0x831610u);  // 00075585 mov ecx, [esi*4+0x831610]
        c.edx = c.edi;  // 0007558C mov edx, edi
        CallAt(c, 0x003E89F0, 0x00075593);  // 0007558E call 0x003E89F0
        W32(c.esi * 4 + 0x3F8328u, c.edi);  // 00075593 mov [esi*4+0x3F8328], edi
        return Ret(c);  // 0007559A ret
    }
    if (int32_t(c.esi) < int32_t(0x88u)) {  // 000755A1 jnl 0x000755C0
        c.ecx = R32(0x3F8320u);  // 000755A3 mov ecx, [0x003F8320]
        c.eax = R32(c.esi * 4 + 0x8313E0u);  // 000755A9 mov eax, [esi*4+0x8313E0]
        c.ecx = c.ecx | c.eax;  // 000755B0 or ecx, eax
        W32(0x3F8320u, c.ecx);  // 000755B2 mov [0x003F8320], ecx
        W32(c.esi * 4 + 0x3F8328u, c.edi);  // 000755B8 mov [esi*4+0x3F8328], edi
        return Ret(c);  // 000755BF ret
    }
    if (c.esi != 0x88u) goto loc_000755C9;  // jnz 0x000755C9
    Push(c, c.edi);  // 000755C2 push edi
    CallAt(c, 0x003E89C0, 0x000755C8);  // 000755C3 call 0x003E89C0
    return Ret(c);  // 000755C8 ret
loc_000755C9:
    if (c.esi == 0x89u) {  // 000755CF jnz 0x000755D8
        Push(c, c.edi);  // 000755D1 push edi
        CallAt(c, 0x003E8970, 0x000755D7);  // 000755D2 call 0x003E8970
        return Ret(c);  // 000755D7 ret
    }
    if (c.esi == 0x8Au) {  // 000755DE jnz 0x000755E7
        Push(c, c.edi);  // 000755E0 push edi
        CallAt(c, 0x003E8090, 0x000755E6);  // 000755E1 call 0x003E8090
        return Ret(c);  // 000755E6 ret
    }
    if (c.esi == 0x8Bu) {  // 000755ED jnz 0x000755F6
        Push(c, c.edi);  // 000755EF push edi
        CallAt(c, 0x003E88A0, 0x000755F5);  // 000755F0 call 0x003E88A0
        return Ret(c);  // 000755F5 ret
    }
    if (c.esi == 0x8Cu) {  // 000755FC jnz 0x00075605
        Push(c, c.edi);  // 000755FE push edi
        CallAt(c, 0x003E88F0, 0x00075604);  // 000755FF call 0x003E88F0
        return Ret(c);  // 00075604 ret
    }
    if (c.esi == 0x8Du) {  // 0007560B jnz 0x00075614
        Push(c, c.edi);  // 0007560D push edi
        CallAt(c, 0x003E8910, 0x00075613);  // 0007560E call 0x003E8910
        return Ret(c);  // 00075613 ret
    }
    if (c.esi == 0x8Eu) {  // 0007561A jnz 0x00075623
        Push(c, c.edi);  // 0007561C push edi
        CallAt(c, 0x003E81C0, 0x00075622);  // 0007561D call 0x003E81C0
        return Ret(c);  // 00075622 ret
    }
    if (c.esi == 0x8Fu) {  // 00075629 jnz 0x00075632
        Push(c, c.edi);  // 0007562B push edi
        CallAt(c, 0x003E8210, 0x00075631);  // 0007562C call 0x003E8210
        return Ret(c);  // 00075631 ret
    }
    if (c.esi == 0x90u) {  // 00075638 jnz 0x00075641
        Push(c, c.edi);  // 0007563A push edi
        CallAt(c, 0x003E82B0, 0x00075640);  // 0007563B call 0x003E82B0
        return Ret(c);  // 00075640 ret
    }
    if (c.esi == 0x91u) {  // 00075647 jnz 0x00075650
        Push(c, c.edi);  // 00075649 push edi
        CallAt(c, 0x003E8360, 0x0007564F);  // 0007564A call 0x003E8360
        return Ret(c);  // 0007564F ret
    }
    if (c.esi == 0x93u) {  // 00075656 jnz 0x0007565F
        Push(c, c.edi);  // 00075658 push edi
        CallAt(c, 0x003E80F0, 0x0007565E);  // 00075659 call 0x003E80F0
        return Ret(c);  // 0007565E ret
    }
    if (c.esi == 0x92u) {  // 00075665 jnz 0x0007566E
        Push(c, c.edi);  // 00075667 push edi
        CallAt(c, 0x003E8170, 0x0007566D);  // 00075668 call 0x003E8170
        return Ret(c);  // 0007566D ret
    }
    if (c.esi == 0x94u) {  // 00075674 jnz 0x0007567D
        Push(c, c.edi);  // 00075676 push edi
        CallAt(c, 0x003E83E0, 0x0007567C);  // 00075677 call 0x003E83E0
        return Ret(c);  // 0007567C ret
    }
    if (c.esi == 0x95u) {  // 00075683 jnz 0x0007568C
        Push(c, c.edi);  // 00075685 push edi
        CallAt(c, 0x003E86B0, 0x0007568B);  // 00075686 call 0x003E86B0
        return Ret(c);  // 0007568B ret
    }
    if (c.esi == 0x96u) {  // 00075692 jnz 0x0007569B
        Push(c, c.edi);  // 00075694 push edi
        CallAt(c, 0x003E8840, 0x0007569A);  // 00075695 call 0x003E8840
        return Ret(c);  // 0007569A ret
    }
    if (c.esi == 0x97u) {  // 000756A1 jnz 0x000756AA
        Push(c, c.edi);  // 000756A3 push edi
        CallAt(c, 0x003E8010, 0x000756A9);  // 000756A4 call 0x003E8010
        return Ret(c);  // 000756A9 ret
    }
    if (c.esi == 0x98u) {  // 000756B0 jnz 0x000756B9
        Push(c, c.edi);  // 000756B2 push edi
        CallAt(c, 0x003E87C0, 0x000756B8);  // 000756B3 call 0x003E87C0
        return Ret(c);  // 000756B8 ret
    }
    if (c.esi == 0x99u) {  // 000756BF jnz 0x000756C8
        Push(c, c.edi);  // 000756C1 push edi
        CallAt(c, 0x003E8800, 0x000756C7);  // 000756C2 call 0x003E8800
        return Ret(c);  // 000756C7 ret
    }
    if (c.esi == 0x9Au) {  // 000756CE jnz 0x000756D7
        Push(c, c.edi);  // 000756D0 push edi
        CallAt(c, 0x003E8760, 0x000756D6);  // 000756D1 call 0x003E8760
        return Ret(c);  // 000756D6 ret
    }
    if (c.esi == 0x9Bu) {  // 000756DD jnz 0x000756E6
        Push(c, c.edi);  // 000756DF push edi
        CallAt(c, 0x003E8790, 0x000756E5);  // 000756E0 call 0x003E8790
        return Ret(c);  // 000756E5 ret
    }
    if (c.esi == 0x9Cu) {  // 000756EC jnz 0x000756F5
        Push(c, c.edi);  // 000756EE push edi
        CallAt(c, 0x003E8050, 0x000756F4);  // 000756EF call 0x003E8050
        return Ret(c);  // 000756F4 ret
    }
    if (c.esi == 0x9Du) {  // 000756FB jnz 0x00075704
        Push(c, c.edi);  // 000756FD push edi
        CallAt(c, 0x003E8440, 0x00075703);  // 000756FE call 0x003E8440
        return Ret(c);  // 00075703 ret
    }
    if (c.esi == 0x9Eu) {  // 0007570A jnz 0x00075713
        Push(c, c.edi);  // 0007570C push edi
        CallAt(c, 0x003E8820, 0x00075712);  // 0007570D call 0x003E8820
        return Ret(c);  // 00075712 ret
    }
    if (c.esi == 0x9Fu) {  // 00075719 jnz 0x00075722
        Push(c, c.edi);  // 0007571B push edi
        CallAt(c, 0x003E84B0, 0x00075721);  // 0007571C call 0x003E84B0
        return Ret(c);  // 00075721 ret
    }
    if (c.esi == 0xA0u) {  // 00075728 jnz 0x00075731
        Push(c, c.edi);  // 0007572A push edi
        CallAt(c, 0x003E8530, 0x00075730);  // 0007572B call 0x003E8530
        return Ret(c);  // 00075730 ret
    }
    if (c.esi == 0xA1u) {  // 00075737 jnz 0x00075740
        Push(c, c.edi);  // 00075739 push edi
        CallAt(c, 0x003E8570, 0x0007573F);  // 0007573A call 0x003E8570
        return Ret(c);  // 0007573F ret
    }
    if (c.esi == 0xA2u) {  // 00075746 jnz 0x0007574F
        Push(c, c.edi);  // 00075748 push edi
        CallAt(c, 0x003E85E0, 0x0007574E);  // 00075749 call 0x003E85E0
        return Ret(c);  // 0007574E ret
    }
    if (c.esi == 0xA3u) {  // 00075755 jnz 0x0007575E
        Push(c, c.edi);  // 00075757 push edi
        CallAt(c, 0x003E8650, 0x0007575D);  // 00075758 call 0x003E8650
        return Ret(c);  // 0007575D ret
    }
    if (c.esi == 0xA4u) {  // 00075764 jnz 0x0007576D
        Push(c, c.edi);  // 00075766 push edi
        CallAt(c, 0x003E8670, 0x0007576C);  // 00075767 call 0x003E8670
        return Ret(c);  // 0007576C ret
    }
    if (c.esi == 0xA5u) {  // 00075773 jnz 0x0007577B
        Push(c, c.edi);  // 00075775 push edi
        CallAt(c, 0x003E8690, 0x0007577B);  // 00075776 call 0x003E8690
    }
    return Ret(c);  // 0007577B ret
}

// SetRenderState_00078300 (00078300): (esi the state, edi its value) one of the copies of D3DDevice_SetRenderState (00047F30) in the shader code
void SetRenderState_00078300(X86Context& c) {
    if (int32_t(c.esi) < int32_t(0x5Cu)) {  // 00078303 jnl 0x0007831B
        c.ecx = R32(c.esi * 4 + 0x831610u);  // 00078305 mov ecx, [esi*4+0x831610]
        c.edx = c.edi;  // 0007830C mov edx, edi
        CallAt(c, 0x003E89F0, 0x00078313);  // 0007830E call 0x003E89F0
        W32(c.esi * 4 + 0x3F8328u, c.edi);  // 00078313 mov [esi*4+0x3F8328], edi
        return Ret(c);  // 0007831A ret
    }
    if (int32_t(c.esi) < int32_t(0x88u)) {  // 00078321 jnl 0x00078340
        c.ecx = R32(0x3F8320u);  // 00078323 mov ecx, [0x003F8320]
        c.eax = R32(c.esi * 4 + 0x8313E0u);  // 00078329 mov eax, [esi*4+0x8313E0]
        c.ecx = c.ecx | c.eax;  // 00078330 or ecx, eax
        W32(0x3F8320u, c.ecx);  // 00078332 mov [0x003F8320], ecx
        W32(c.esi * 4 + 0x3F8328u, c.edi);  // 00078338 mov [esi*4+0x3F8328], edi
        return Ret(c);  // 0007833F ret
    }
    if (c.esi != 0x88u) goto loc_00078349;  // jnz 0x00078349
    Push(c, c.edi);  // 00078342 push edi
    CallAt(c, 0x003E89C0, 0x00078348);  // 00078343 call 0x003E89C0
    return Ret(c);  // 00078348 ret
loc_00078349:
    if (c.esi == 0x89u) {  // 0007834F jnz 0x00078358
        Push(c, c.edi);  // 00078351 push edi
        CallAt(c, 0x003E8970, 0x00078357);  // 00078352 call 0x003E8970
        return Ret(c);  // 00078357 ret
    }
    if (c.esi == 0x8Au) {  // 0007835E jnz 0x00078367
        Push(c, c.edi);  // 00078360 push edi
        CallAt(c, 0x003E8090, 0x00078366);  // 00078361 call 0x003E8090
        return Ret(c);  // 00078366 ret
    }
    if (c.esi == 0x8Bu) {  // 0007836D jnz 0x00078376
        Push(c, c.edi);  // 0007836F push edi
        CallAt(c, 0x003E88A0, 0x00078375);  // 00078370 call 0x003E88A0
        return Ret(c);  // 00078375 ret
    }
    if (c.esi == 0x8Cu) {  // 0007837C jnz 0x00078385
        Push(c, c.edi);  // 0007837E push edi
        CallAt(c, 0x003E88F0, 0x00078384);  // 0007837F call 0x003E88F0
        return Ret(c);  // 00078384 ret
    }
    if (c.esi == 0x8Du) {  // 0007838B jnz 0x00078394
        Push(c, c.edi);  // 0007838D push edi
        CallAt(c, 0x003E8910, 0x00078393);  // 0007838E call 0x003E8910
        return Ret(c);  // 00078393 ret
    }
    if (c.esi == 0x8Eu) {  // 0007839A jnz 0x000783A3
        Push(c, c.edi);  // 0007839C push edi
        CallAt(c, 0x003E81C0, 0x000783A2);  // 0007839D call 0x003E81C0
        return Ret(c);  // 000783A2 ret
    }
    if (c.esi == 0x8Fu) {  // 000783A9 jnz 0x000783B2
        Push(c, c.edi);  // 000783AB push edi
        CallAt(c, 0x003E8210, 0x000783B1);  // 000783AC call 0x003E8210
        return Ret(c);  // 000783B1 ret
    }
    if (c.esi == 0x90u) {  // 000783B8 jnz 0x000783C1
        Push(c, c.edi);  // 000783BA push edi
        CallAt(c, 0x003E82B0, 0x000783C0);  // 000783BB call 0x003E82B0
        return Ret(c);  // 000783C0 ret
    }
    if (c.esi == 0x91u) {  // 000783C7 jnz 0x000783D0
        Push(c, c.edi);  // 000783C9 push edi
        CallAt(c, 0x003E8360, 0x000783CF);  // 000783CA call 0x003E8360
        return Ret(c);  // 000783CF ret
    }
    if (c.esi == 0x93u) {  // 000783D6 jnz 0x000783DF
        Push(c, c.edi);  // 000783D8 push edi
        CallAt(c, 0x003E80F0, 0x000783DE);  // 000783D9 call 0x003E80F0
        return Ret(c);  // 000783DE ret
    }
    if (c.esi == 0x92u) {  // 000783E5 jnz 0x000783EE
        Push(c, c.edi);  // 000783E7 push edi
        CallAt(c, 0x003E8170, 0x000783ED);  // 000783E8 call 0x003E8170
        return Ret(c);  // 000783ED ret
    }
    if (c.esi == 0x94u) {  // 000783F4 jnz 0x000783FD
        Push(c, c.edi);  // 000783F6 push edi
        CallAt(c, 0x003E83E0, 0x000783FC);  // 000783F7 call 0x003E83E0
        return Ret(c);  // 000783FC ret
    }
    if (c.esi == 0x95u) {  // 00078403 jnz 0x0007840C
        Push(c, c.edi);  // 00078405 push edi
        CallAt(c, 0x003E86B0, 0x0007840B);  // 00078406 call 0x003E86B0
        return Ret(c);  // 0007840B ret
    }
    if (c.esi == 0x96u) {  // 00078412 jnz 0x0007841B
        Push(c, c.edi);  // 00078414 push edi
        CallAt(c, 0x003E8840, 0x0007841A);  // 00078415 call 0x003E8840
        return Ret(c);  // 0007841A ret
    }
    if (c.esi == 0x97u) {  // 00078421 jnz 0x0007842A
        Push(c, c.edi);  // 00078423 push edi
        CallAt(c, 0x003E8010, 0x00078429);  // 00078424 call 0x003E8010
        return Ret(c);  // 00078429 ret
    }
    if (c.esi == 0x98u) {  // 00078430 jnz 0x00078439
        Push(c, c.edi);  // 00078432 push edi
        CallAt(c, 0x003E87C0, 0x00078438);  // 00078433 call 0x003E87C0
        return Ret(c);  // 00078438 ret
    }
    if (c.esi == 0x99u) {  // 0007843F jnz 0x00078448
        Push(c, c.edi);  // 00078441 push edi
        CallAt(c, 0x003E8800, 0x00078447);  // 00078442 call 0x003E8800
        return Ret(c);  // 00078447 ret
    }
    if (c.esi == 0x9Au) {  // 0007844E jnz 0x00078457
        Push(c, c.edi);  // 00078450 push edi
        CallAt(c, 0x003E8760, 0x00078456);  // 00078451 call 0x003E8760
        return Ret(c);  // 00078456 ret
    }
    if (c.esi == 0x9Bu) {  // 0007845D jnz 0x00078466
        Push(c, c.edi);  // 0007845F push edi
        CallAt(c, 0x003E8790, 0x00078465);  // 00078460 call 0x003E8790
        return Ret(c);  // 00078465 ret
    }
    if (c.esi == 0x9Cu) {  // 0007846C jnz 0x00078475
        Push(c, c.edi);  // 0007846E push edi
        CallAt(c, 0x003E8050, 0x00078474);  // 0007846F call 0x003E8050
        return Ret(c);  // 00078474 ret
    }
    if (c.esi == 0x9Du) {  // 0007847B jnz 0x00078484
        Push(c, c.edi);  // 0007847D push edi
        CallAt(c, 0x003E8440, 0x00078483);  // 0007847E call 0x003E8440
        return Ret(c);  // 00078483 ret
    }
    if (c.esi == 0x9Eu) {  // 0007848A jnz 0x00078493
        Push(c, c.edi);  // 0007848C push edi
        CallAt(c, 0x003E8820, 0x00078492);  // 0007848D call 0x003E8820
        return Ret(c);  // 00078492 ret
    }
    if (c.esi == 0x9Fu) {  // 00078499 jnz 0x000784A2
        Push(c, c.edi);  // 0007849B push edi
        CallAt(c, 0x003E84B0, 0x000784A1);  // 0007849C call 0x003E84B0
        return Ret(c);  // 000784A1 ret
    }
    if (c.esi == 0xA0u) {  // 000784A8 jnz 0x000784B1
        Push(c, c.edi);  // 000784AA push edi
        CallAt(c, 0x003E8530, 0x000784B0);  // 000784AB call 0x003E8530
        return Ret(c);  // 000784B0 ret
    }
    if (c.esi == 0xA1u) {  // 000784B7 jnz 0x000784C0
        Push(c, c.edi);  // 000784B9 push edi
        CallAt(c, 0x003E8570, 0x000784BF);  // 000784BA call 0x003E8570
        return Ret(c);  // 000784BF ret
    }
    if (c.esi == 0xA2u) {  // 000784C6 jnz 0x000784CF
        Push(c, c.edi);  // 000784C8 push edi
        CallAt(c, 0x003E85E0, 0x000784CE);  // 000784C9 call 0x003E85E0
        return Ret(c);  // 000784CE ret
    }
    if (c.esi == 0xA3u) {  // 000784D5 jnz 0x000784DE
        Push(c, c.edi);  // 000784D7 push edi
        CallAt(c, 0x003E8650, 0x000784DD);  // 000784D8 call 0x003E8650
        return Ret(c);  // 000784DD ret
    }
    if (c.esi == 0xA4u) {  // 000784E4 jnz 0x000784ED
        Push(c, c.edi);  // 000784E6 push edi
        CallAt(c, 0x003E8670, 0x000784EC);  // 000784E7 call 0x003E8670
        return Ret(c);  // 000784EC ret
    }
    if (c.esi == 0xA5u) {  // 000784F3 jnz 0x000784FB
        Push(c, c.edi);  // 000784F5 push edi
        CallAt(c, 0x003E8690, 0x000784FB);  // 000784F6 call 0x003E8690
    }
    return Ret(c);  // 000784FB ret
}

// SetRenderState_00078910 (00078910): (esi the state, edi its value) one of the copies of D3DDevice_SetRenderState (00047F30) in the shader code
void SetRenderState_00078910(X86Context& c) {
    if (int32_t(c.esi) < int32_t(0x5Cu)) {  // 00078913 jnl 0x0007892B
        c.ecx = R32(c.esi * 4 + 0x831610u);  // 00078915 mov ecx, [esi*4+0x831610]
        c.edx = c.edi;  // 0007891C mov edx, edi
        CallAt(c, 0x003E89F0, 0x00078923);  // 0007891E call 0x003E89F0
        W32(c.esi * 4 + 0x3F8328u, c.edi);  // 00078923 mov [esi*4+0x3F8328], edi
        return Ret(c);  // 0007892A ret
    }
    if (int32_t(c.esi) < int32_t(0x88u)) {  // 00078931 jnl 0x00078950
        c.ecx = R32(0x3F8320u);  // 00078933 mov ecx, [0x003F8320]
        c.eax = R32(c.esi * 4 + 0x8313E0u);  // 00078939 mov eax, [esi*4+0x8313E0]
        c.ecx = c.ecx | c.eax;  // 00078940 or ecx, eax
        W32(0x3F8320u, c.ecx);  // 00078942 mov [0x003F8320], ecx
        W32(c.esi * 4 + 0x3F8328u, c.edi);  // 00078948 mov [esi*4+0x3F8328], edi
        return Ret(c);  // 0007894F ret
    }
    if (c.esi != 0x88u) goto loc_00078959;  // jnz 0x00078959
    Push(c, c.edi);  // 00078952 push edi
    CallAt(c, 0x003E89C0, 0x00078958);  // 00078953 call 0x003E89C0
    return Ret(c);  // 00078958 ret
loc_00078959:
    if (c.esi == 0x89u) {  // 0007895F jnz 0x00078968
        Push(c, c.edi);  // 00078961 push edi
        CallAt(c, 0x003E8970, 0x00078967);  // 00078962 call 0x003E8970
        return Ret(c);  // 00078967 ret
    }
    if (c.esi == 0x8Au) {  // 0007896E jnz 0x00078977
        Push(c, c.edi);  // 00078970 push edi
        CallAt(c, 0x003E8090, 0x00078976);  // 00078971 call 0x003E8090
        return Ret(c);  // 00078976 ret
    }
    if (c.esi == 0x8Bu) {  // 0007897D jnz 0x00078986
        Push(c, c.edi);  // 0007897F push edi
        CallAt(c, 0x003E88A0, 0x00078985);  // 00078980 call 0x003E88A0
        return Ret(c);  // 00078985 ret
    }
    if (c.esi == 0x8Cu) {  // 0007898C jnz 0x00078995
        Push(c, c.edi);  // 0007898E push edi
        CallAt(c, 0x003E88F0, 0x00078994);  // 0007898F call 0x003E88F0
        return Ret(c);  // 00078994 ret
    }
    if (c.esi == 0x8Du) {  // 0007899B jnz 0x000789A4
        Push(c, c.edi);  // 0007899D push edi
        CallAt(c, 0x003E8910, 0x000789A3);  // 0007899E call 0x003E8910
        return Ret(c);  // 000789A3 ret
    }
    if (c.esi == 0x8Eu) {  // 000789AA jnz 0x000789B3
        Push(c, c.edi);  // 000789AC push edi
        CallAt(c, 0x003E81C0, 0x000789B2);  // 000789AD call 0x003E81C0
        return Ret(c);  // 000789B2 ret
    }
    if (c.esi == 0x8Fu) {  // 000789B9 jnz 0x000789C2
        Push(c, c.edi);  // 000789BB push edi
        CallAt(c, 0x003E8210, 0x000789C1);  // 000789BC call 0x003E8210
        return Ret(c);  // 000789C1 ret
    }
    if (c.esi == 0x90u) {  // 000789C8 jnz 0x000789D1
        Push(c, c.edi);  // 000789CA push edi
        CallAt(c, 0x003E82B0, 0x000789D0);  // 000789CB call 0x003E82B0
        return Ret(c);  // 000789D0 ret
    }
    if (c.esi == 0x91u) {  // 000789D7 jnz 0x000789E0
        Push(c, c.edi);  // 000789D9 push edi
        CallAt(c, 0x003E8360, 0x000789DF);  // 000789DA call 0x003E8360
        return Ret(c);  // 000789DF ret
    }
    if (c.esi == 0x93u) {  // 000789E6 jnz 0x000789EF
        Push(c, c.edi);  // 000789E8 push edi
        CallAt(c, 0x003E80F0, 0x000789EE);  // 000789E9 call 0x003E80F0
        return Ret(c);  // 000789EE ret
    }
    if (c.esi == 0x92u) {  // 000789F5 jnz 0x000789FE
        Push(c, c.edi);  // 000789F7 push edi
        CallAt(c, 0x003E8170, 0x000789FD);  // 000789F8 call 0x003E8170
        return Ret(c);  // 000789FD ret
    }
    if (c.esi == 0x94u) {  // 00078A04 jnz 0x00078A0D
        Push(c, c.edi);  // 00078A06 push edi
        CallAt(c, 0x003E83E0, 0x00078A0C);  // 00078A07 call 0x003E83E0
        return Ret(c);  // 00078A0C ret
    }
    if (c.esi == 0x95u) {  // 00078A13 jnz 0x00078A1C
        Push(c, c.edi);  // 00078A15 push edi
        CallAt(c, 0x003E86B0, 0x00078A1B);  // 00078A16 call 0x003E86B0
        return Ret(c);  // 00078A1B ret
    }
    if (c.esi == 0x96u) {  // 00078A22 jnz 0x00078A2B
        Push(c, c.edi);  // 00078A24 push edi
        CallAt(c, 0x003E8840, 0x00078A2A);  // 00078A25 call 0x003E8840
        return Ret(c);  // 00078A2A ret
    }
    if (c.esi == 0x97u) {  // 00078A31 jnz 0x00078A3A
        Push(c, c.edi);  // 00078A33 push edi
        CallAt(c, 0x003E8010, 0x00078A39);  // 00078A34 call 0x003E8010
        return Ret(c);  // 00078A39 ret
    }
    if (c.esi == 0x98u) {  // 00078A40 jnz 0x00078A49
        Push(c, c.edi);  // 00078A42 push edi
        CallAt(c, 0x003E87C0, 0x00078A48);  // 00078A43 call 0x003E87C0
        return Ret(c);  // 00078A48 ret
    }
    if (c.esi == 0x99u) {  // 00078A4F jnz 0x00078A58
        Push(c, c.edi);  // 00078A51 push edi
        CallAt(c, 0x003E8800, 0x00078A57);  // 00078A52 call 0x003E8800
        return Ret(c);  // 00078A57 ret
    }
    if (c.esi == 0x9Au) {  // 00078A5E jnz 0x00078A67
        Push(c, c.edi);  // 00078A60 push edi
        CallAt(c, 0x003E8760, 0x00078A66);  // 00078A61 call 0x003E8760
        return Ret(c);  // 00078A66 ret
    }
    if (c.esi == 0x9Bu) {  // 00078A6D jnz 0x00078A76
        Push(c, c.edi);  // 00078A6F push edi
        CallAt(c, 0x003E8790, 0x00078A75);  // 00078A70 call 0x003E8790
        return Ret(c);  // 00078A75 ret
    }
    if (c.esi == 0x9Cu) {  // 00078A7C jnz 0x00078A85
        Push(c, c.edi);  // 00078A7E push edi
        CallAt(c, 0x003E8050, 0x00078A84);  // 00078A7F call 0x003E8050
        return Ret(c);  // 00078A84 ret
    }
    if (c.esi == 0x9Du) {  // 00078A8B jnz 0x00078A94
        Push(c, c.edi);  // 00078A8D push edi
        CallAt(c, 0x003E8440, 0x00078A93);  // 00078A8E call 0x003E8440
        return Ret(c);  // 00078A93 ret
    }
    if (c.esi == 0x9Eu) {  // 00078A9A jnz 0x00078AA3
        Push(c, c.edi);  // 00078A9C push edi
        CallAt(c, 0x003E8820, 0x00078AA2);  // 00078A9D call 0x003E8820
        return Ret(c);  // 00078AA2 ret
    }
    if (c.esi == 0x9Fu) {  // 00078AA9 jnz 0x00078AB2
        Push(c, c.edi);  // 00078AAB push edi
        CallAt(c, 0x003E84B0, 0x00078AB1);  // 00078AAC call 0x003E84B0
        return Ret(c);  // 00078AB1 ret
    }
    if (c.esi == 0xA0u) {  // 00078AB8 jnz 0x00078AC1
        Push(c, c.edi);  // 00078ABA push edi
        CallAt(c, 0x003E8530, 0x00078AC0);  // 00078ABB call 0x003E8530
        return Ret(c);  // 00078AC0 ret
    }
    if (c.esi == 0xA1u) {  // 00078AC7 jnz 0x00078AD0
        Push(c, c.edi);  // 00078AC9 push edi
        CallAt(c, 0x003E8570, 0x00078ACF);  // 00078ACA call 0x003E8570
        return Ret(c);  // 00078ACF ret
    }
    if (c.esi == 0xA2u) {  // 00078AD6 jnz 0x00078ADF
        Push(c, c.edi);  // 00078AD8 push edi
        CallAt(c, 0x003E85E0, 0x00078ADE);  // 00078AD9 call 0x003E85E0
        return Ret(c);  // 00078ADE ret
    }
    if (c.esi == 0xA3u) {  // 00078AE5 jnz 0x00078AEE
        Push(c, c.edi);  // 00078AE7 push edi
        CallAt(c, 0x003E8650, 0x00078AED);  // 00078AE8 call 0x003E8650
        return Ret(c);  // 00078AED ret
    }
    if (c.esi == 0xA4u) {  // 00078AF4 jnz 0x00078AFD
        Push(c, c.edi);  // 00078AF6 push edi
        CallAt(c, 0x003E8670, 0x00078AFC);  // 00078AF7 call 0x003E8670
        return Ret(c);  // 00078AFC ret
    }
    if (c.esi == 0xA5u) {  // 00078B03 jnz 0x00078B0B
        Push(c, c.edi);  // 00078B05 push edi
        CallAt(c, 0x003E8690, 0x00078B0B);  // 00078B06 call 0x003E8690
    }
    return Ret(c);  // 00078B0B ret
}

// SetRenderState_00079CE0 (00079CE0): (esi the state, edi its value) one of the copies of D3DDevice_SetRenderState (00047F30) in the shader code
void SetRenderState_00079CE0(X86Context& c) {
    if (int32_t(c.esi) < int32_t(0x5Cu)) {  // 00079CE3 jnl 0x00079CFB
        c.ecx = R32(c.esi * 4 + 0x831610u);  // 00079CE5 mov ecx, [esi*4+0x831610]
        c.edx = c.edi;  // 00079CEC mov edx, edi
        CallAt(c, 0x003E89F0, 0x00079CF3);  // 00079CEE call 0x003E89F0
        W32(c.esi * 4 + 0x3F8328u, c.edi);  // 00079CF3 mov [esi*4+0x3F8328], edi
        return Ret(c);  // 00079CFA ret
    }
    if (int32_t(c.esi) < int32_t(0x88u)) {  // 00079D01 jnl 0x00079D20
        c.ecx = R32(0x3F8320u);  // 00079D03 mov ecx, [0x003F8320]
        c.eax = R32(c.esi * 4 + 0x8313E0u);  // 00079D09 mov eax, [esi*4+0x8313E0]
        c.ecx = c.ecx | c.eax;  // 00079D10 or ecx, eax
        W32(0x3F8320u, c.ecx);  // 00079D12 mov [0x003F8320], ecx
        W32(c.esi * 4 + 0x3F8328u, c.edi);  // 00079D18 mov [esi*4+0x3F8328], edi
        return Ret(c);  // 00079D1F ret
    }
    if (c.esi != 0x88u) goto loc_00079D29;  // jnz 0x00079D29
    Push(c, c.edi);  // 00079D22 push edi
    CallAt(c, 0x003E89C0, 0x00079D28);  // 00079D23 call 0x003E89C0
    return Ret(c);  // 00079D28 ret
loc_00079D29:
    if (c.esi == 0x89u) {  // 00079D2F jnz 0x00079D38
        Push(c, c.edi);  // 00079D31 push edi
        CallAt(c, 0x003E8970, 0x00079D37);  // 00079D32 call 0x003E8970
        return Ret(c);  // 00079D37 ret
    }
    if (c.esi == 0x8Au) {  // 00079D3E jnz 0x00079D47
        Push(c, c.edi);  // 00079D40 push edi
        CallAt(c, 0x003E8090, 0x00079D46);  // 00079D41 call 0x003E8090
        return Ret(c);  // 00079D46 ret
    }
    if (c.esi == 0x8Bu) {  // 00079D4D jnz 0x00079D56
        Push(c, c.edi);  // 00079D4F push edi
        CallAt(c, 0x003E88A0, 0x00079D55);  // 00079D50 call 0x003E88A0
        return Ret(c);  // 00079D55 ret
    }
    if (c.esi == 0x8Cu) {  // 00079D5C jnz 0x00079D65
        Push(c, c.edi);  // 00079D5E push edi
        CallAt(c, 0x003E88F0, 0x00079D64);  // 00079D5F call 0x003E88F0
        return Ret(c);  // 00079D64 ret
    }
    if (c.esi == 0x8Du) {  // 00079D6B jnz 0x00079D74
        Push(c, c.edi);  // 00079D6D push edi
        CallAt(c, 0x003E8910, 0x00079D73);  // 00079D6E call 0x003E8910
        return Ret(c);  // 00079D73 ret
    }
    if (c.esi == 0x8Eu) {  // 00079D7A jnz 0x00079D83
        Push(c, c.edi);  // 00079D7C push edi
        CallAt(c, 0x003E81C0, 0x00079D82);  // 00079D7D call 0x003E81C0
        return Ret(c);  // 00079D82 ret
    }
    if (c.esi == 0x8Fu) {  // 00079D89 jnz 0x00079D92
        Push(c, c.edi);  // 00079D8B push edi
        CallAt(c, 0x003E8210, 0x00079D91);  // 00079D8C call 0x003E8210
        return Ret(c);  // 00079D91 ret
    }
    if (c.esi == 0x90u) {  // 00079D98 jnz 0x00079DA1
        Push(c, c.edi);  // 00079D9A push edi
        CallAt(c, 0x003E82B0, 0x00079DA0);  // 00079D9B call 0x003E82B0
        return Ret(c);  // 00079DA0 ret
    }
    if (c.esi == 0x91u) {  // 00079DA7 jnz 0x00079DB0
        Push(c, c.edi);  // 00079DA9 push edi
        CallAt(c, 0x003E8360, 0x00079DAF);  // 00079DAA call 0x003E8360
        return Ret(c);  // 00079DAF ret
    }
    if (c.esi == 0x93u) {  // 00079DB6 jnz 0x00079DBF
        Push(c, c.edi);  // 00079DB8 push edi
        CallAt(c, 0x003E80F0, 0x00079DBE);  // 00079DB9 call 0x003E80F0
        return Ret(c);  // 00079DBE ret
    }
    if (c.esi == 0x92u) {  // 00079DC5 jnz 0x00079DCE
        Push(c, c.edi);  // 00079DC7 push edi
        CallAt(c, 0x003E8170, 0x00079DCD);  // 00079DC8 call 0x003E8170
        return Ret(c);  // 00079DCD ret
    }
    if (c.esi == 0x94u) {  // 00079DD4 jnz 0x00079DDD
        Push(c, c.edi);  // 00079DD6 push edi
        CallAt(c, 0x003E83E0, 0x00079DDC);  // 00079DD7 call 0x003E83E0
        return Ret(c);  // 00079DDC ret
    }
    if (c.esi == 0x95u) {  // 00079DE3 jnz 0x00079DEC
        Push(c, c.edi);  // 00079DE5 push edi
        CallAt(c, 0x003E86B0, 0x00079DEB);  // 00079DE6 call 0x003E86B0
        return Ret(c);  // 00079DEB ret
    }
    if (c.esi == 0x96u) {  // 00079DF2 jnz 0x00079DFB
        Push(c, c.edi);  // 00079DF4 push edi
        CallAt(c, 0x003E8840, 0x00079DFA);  // 00079DF5 call 0x003E8840
        return Ret(c);  // 00079DFA ret
    }
    if (c.esi == 0x97u) {  // 00079E01 jnz 0x00079E0A
        Push(c, c.edi);  // 00079E03 push edi
        CallAt(c, 0x003E8010, 0x00079E09);  // 00079E04 call 0x003E8010
        return Ret(c);  // 00079E09 ret
    }
    if (c.esi == 0x98u) {  // 00079E10 jnz 0x00079E19
        Push(c, c.edi);  // 00079E12 push edi
        CallAt(c, 0x003E87C0, 0x00079E18);  // 00079E13 call 0x003E87C0
        return Ret(c);  // 00079E18 ret
    }
    if (c.esi == 0x99u) {  // 00079E1F jnz 0x00079E28
        Push(c, c.edi);  // 00079E21 push edi
        CallAt(c, 0x003E8800, 0x00079E27);  // 00079E22 call 0x003E8800
        return Ret(c);  // 00079E27 ret
    }
    if (c.esi == 0x9Au) {  // 00079E2E jnz 0x00079E37
        Push(c, c.edi);  // 00079E30 push edi
        CallAt(c, 0x003E8760, 0x00079E36);  // 00079E31 call 0x003E8760
        return Ret(c);  // 00079E36 ret
    }
    if (c.esi == 0x9Bu) {  // 00079E3D jnz 0x00079E46
        Push(c, c.edi);  // 00079E3F push edi
        CallAt(c, 0x003E8790, 0x00079E45);  // 00079E40 call 0x003E8790
        return Ret(c);  // 00079E45 ret
    }
    if (c.esi == 0x9Cu) {  // 00079E4C jnz 0x00079E55
        Push(c, c.edi);  // 00079E4E push edi
        CallAt(c, 0x003E8050, 0x00079E54);  // 00079E4F call 0x003E8050
        return Ret(c);  // 00079E54 ret
    }
    if (c.esi == 0x9Du) {  // 00079E5B jnz 0x00079E64
        Push(c, c.edi);  // 00079E5D push edi
        CallAt(c, 0x003E8440, 0x00079E63);  // 00079E5E call 0x003E8440
        return Ret(c);  // 00079E63 ret
    }
    if (c.esi == 0x9Eu) {  // 00079E6A jnz 0x00079E73
        Push(c, c.edi);  // 00079E6C push edi
        CallAt(c, 0x003E8820, 0x00079E72);  // 00079E6D call 0x003E8820
        return Ret(c);  // 00079E72 ret
    }
    if (c.esi == 0x9Fu) {  // 00079E79 jnz 0x00079E82
        Push(c, c.edi);  // 00079E7B push edi
        CallAt(c, 0x003E84B0, 0x00079E81);  // 00079E7C call 0x003E84B0
        return Ret(c);  // 00079E81 ret
    }
    if (c.esi == 0xA0u) {  // 00079E88 jnz 0x00079E91
        Push(c, c.edi);  // 00079E8A push edi
        CallAt(c, 0x003E8530, 0x00079E90);  // 00079E8B call 0x003E8530
        return Ret(c);  // 00079E90 ret
    }
    if (c.esi == 0xA1u) {  // 00079E97 jnz 0x00079EA0
        Push(c, c.edi);  // 00079E99 push edi
        CallAt(c, 0x003E8570, 0x00079E9F);  // 00079E9A call 0x003E8570
        return Ret(c);  // 00079E9F ret
    }
    if (c.esi == 0xA2u) {  // 00079EA6 jnz 0x00079EAF
        Push(c, c.edi);  // 00079EA8 push edi
        CallAt(c, 0x003E85E0, 0x00079EAE);  // 00079EA9 call 0x003E85E0
        return Ret(c);  // 00079EAE ret
    }
    if (c.esi == 0xA3u) {  // 00079EB5 jnz 0x00079EBE
        Push(c, c.edi);  // 00079EB7 push edi
        CallAt(c, 0x003E8650, 0x00079EBD);  // 00079EB8 call 0x003E8650
        return Ret(c);  // 00079EBD ret
    }
    if (c.esi == 0xA4u) {  // 00079EC4 jnz 0x00079ECD
        Push(c, c.edi);  // 00079EC6 push edi
        CallAt(c, 0x003E8670, 0x00079ECC);  // 00079EC7 call 0x003E8670
        return Ret(c);  // 00079ECC ret
    }
    if (c.esi == 0xA5u) {  // 00079ED3 jnz 0x00079EDB
        Push(c, c.edi);  // 00079ED5 push edi
        CallAt(c, 0x003E8690, 0x00079EDB);  // 00079ED6 call 0x003E8690
    }
    return Ret(c);  // 00079EDB ret
}

// SetRenderState_0007B3D0 (0007B3D0): (esi the state, edi its value) one of the copies of D3DDevice_SetRenderState (00047F30) in the shader code
void SetRenderState_0007B3D0(X86Context& c) {
    if (int32_t(c.esi) < int32_t(0x5Cu)) {  // 0007B3D3 jnl 0x0007B3EB
        c.ecx = R32(c.esi * 4 + 0x831610u);  // 0007B3D5 mov ecx, [esi*4+0x831610]
        c.edx = c.edi;  // 0007B3DC mov edx, edi
        CallAt(c, 0x003E89F0, 0x0007B3E3);  // 0007B3DE call 0x003E89F0
        W32(c.esi * 4 + 0x3F8328u, c.edi);  // 0007B3E3 mov [esi*4+0x3F8328], edi
        return Ret(c);  // 0007B3EA ret
    }
    if (int32_t(c.esi) < int32_t(0x88u)) {  // 0007B3F1 jnl 0x0007B410
        c.ecx = R32(0x3F8320u);  // 0007B3F3 mov ecx, [0x003F8320]
        c.eax = R32(c.esi * 4 + 0x8313E0u);  // 0007B3F9 mov eax, [esi*4+0x8313E0]
        c.ecx = c.ecx | c.eax;  // 0007B400 or ecx, eax
        W32(0x3F8320u, c.ecx);  // 0007B402 mov [0x003F8320], ecx
        W32(c.esi * 4 + 0x3F8328u, c.edi);  // 0007B408 mov [esi*4+0x3F8328], edi
        return Ret(c);  // 0007B40F ret
    }
    if (c.esi != 0x88u) goto loc_0007B419;  // jnz 0x0007B419
    Push(c, c.edi);  // 0007B412 push edi
    CallAt(c, 0x003E89C0, 0x0007B418);  // 0007B413 call 0x003E89C0
    return Ret(c);  // 0007B418 ret
loc_0007B419:
    if (c.esi == 0x89u) {  // 0007B41F jnz 0x0007B428
        Push(c, c.edi);  // 0007B421 push edi
        CallAt(c, 0x003E8970, 0x0007B427);  // 0007B422 call 0x003E8970
        return Ret(c);  // 0007B427 ret
    }
    if (c.esi == 0x8Au) {  // 0007B42E jnz 0x0007B437
        Push(c, c.edi);  // 0007B430 push edi
        CallAt(c, 0x003E8090, 0x0007B436);  // 0007B431 call 0x003E8090
        return Ret(c);  // 0007B436 ret
    }
    if (c.esi == 0x8Bu) {  // 0007B43D jnz 0x0007B446
        Push(c, c.edi);  // 0007B43F push edi
        CallAt(c, 0x003E88A0, 0x0007B445);  // 0007B440 call 0x003E88A0
        return Ret(c);  // 0007B445 ret
    }
    if (c.esi == 0x8Cu) {  // 0007B44C jnz 0x0007B455
        Push(c, c.edi);  // 0007B44E push edi
        CallAt(c, 0x003E88F0, 0x0007B454);  // 0007B44F call 0x003E88F0
        return Ret(c);  // 0007B454 ret
    }
    if (c.esi == 0x8Du) {  // 0007B45B jnz 0x0007B464
        Push(c, c.edi);  // 0007B45D push edi
        CallAt(c, 0x003E8910, 0x0007B463);  // 0007B45E call 0x003E8910
        return Ret(c);  // 0007B463 ret
    }
    if (c.esi == 0x8Eu) {  // 0007B46A jnz 0x0007B473
        Push(c, c.edi);  // 0007B46C push edi
        CallAt(c, 0x003E81C0, 0x0007B472);  // 0007B46D call 0x003E81C0
        return Ret(c);  // 0007B472 ret
    }
    if (c.esi == 0x8Fu) {  // 0007B479 jnz 0x0007B482
        Push(c, c.edi);  // 0007B47B push edi
        CallAt(c, 0x003E8210, 0x0007B481);  // 0007B47C call 0x003E8210
        return Ret(c);  // 0007B481 ret
    }
    if (c.esi == 0x90u) {  // 0007B488 jnz 0x0007B491
        Push(c, c.edi);  // 0007B48A push edi
        CallAt(c, 0x003E82B0, 0x0007B490);  // 0007B48B call 0x003E82B0
        return Ret(c);  // 0007B490 ret
    }
    if (c.esi == 0x91u) {  // 0007B497 jnz 0x0007B4A0
        Push(c, c.edi);  // 0007B499 push edi
        CallAt(c, 0x003E8360, 0x0007B49F);  // 0007B49A call 0x003E8360
        return Ret(c);  // 0007B49F ret
    }
    if (c.esi == 0x93u) {  // 0007B4A6 jnz 0x0007B4AF
        Push(c, c.edi);  // 0007B4A8 push edi
        CallAt(c, 0x003E80F0, 0x0007B4AE);  // 0007B4A9 call 0x003E80F0
        return Ret(c);  // 0007B4AE ret
    }
    if (c.esi == 0x92u) {  // 0007B4B5 jnz 0x0007B4BE
        Push(c, c.edi);  // 0007B4B7 push edi
        CallAt(c, 0x003E8170, 0x0007B4BD);  // 0007B4B8 call 0x003E8170
        return Ret(c);  // 0007B4BD ret
    }
    if (c.esi == 0x94u) {  // 0007B4C4 jnz 0x0007B4CD
        Push(c, c.edi);  // 0007B4C6 push edi
        CallAt(c, 0x003E83E0, 0x0007B4CC);  // 0007B4C7 call 0x003E83E0
        return Ret(c);  // 0007B4CC ret
    }
    if (c.esi == 0x95u) {  // 0007B4D3 jnz 0x0007B4DC
        Push(c, c.edi);  // 0007B4D5 push edi
        CallAt(c, 0x003E86B0, 0x0007B4DB);  // 0007B4D6 call 0x003E86B0
        return Ret(c);  // 0007B4DB ret
    }
    if (c.esi == 0x96u) {  // 0007B4E2 jnz 0x0007B4EB
        Push(c, c.edi);  // 0007B4E4 push edi
        CallAt(c, 0x003E8840, 0x0007B4EA);  // 0007B4E5 call 0x003E8840
        return Ret(c);  // 0007B4EA ret
    }
    if (c.esi == 0x97u) {  // 0007B4F1 jnz 0x0007B4FA
        Push(c, c.edi);  // 0007B4F3 push edi
        CallAt(c, 0x003E8010, 0x0007B4F9);  // 0007B4F4 call 0x003E8010
        return Ret(c);  // 0007B4F9 ret
    }
    if (c.esi == 0x98u) {  // 0007B500 jnz 0x0007B509
        Push(c, c.edi);  // 0007B502 push edi
        CallAt(c, 0x003E87C0, 0x0007B508);  // 0007B503 call 0x003E87C0
        return Ret(c);  // 0007B508 ret
    }
    if (c.esi == 0x99u) {  // 0007B50F jnz 0x0007B518
        Push(c, c.edi);  // 0007B511 push edi
        CallAt(c, 0x003E8800, 0x0007B517);  // 0007B512 call 0x003E8800
        return Ret(c);  // 0007B517 ret
    }
    if (c.esi == 0x9Au) {  // 0007B51E jnz 0x0007B527
        Push(c, c.edi);  // 0007B520 push edi
        CallAt(c, 0x003E8760, 0x0007B526);  // 0007B521 call 0x003E8760
        return Ret(c);  // 0007B526 ret
    }
    if (c.esi == 0x9Bu) {  // 0007B52D jnz 0x0007B536
        Push(c, c.edi);  // 0007B52F push edi
        CallAt(c, 0x003E8790, 0x0007B535);  // 0007B530 call 0x003E8790
        return Ret(c);  // 0007B535 ret
    }
    if (c.esi == 0x9Cu) {  // 0007B53C jnz 0x0007B545
        Push(c, c.edi);  // 0007B53E push edi
        CallAt(c, 0x003E8050, 0x0007B544);  // 0007B53F call 0x003E8050
        return Ret(c);  // 0007B544 ret
    }
    if (c.esi == 0x9Du) {  // 0007B54B jnz 0x0007B554
        Push(c, c.edi);  // 0007B54D push edi
        CallAt(c, 0x003E8440, 0x0007B553);  // 0007B54E call 0x003E8440
        return Ret(c);  // 0007B553 ret
    }
    if (c.esi == 0x9Eu) {  // 0007B55A jnz 0x0007B563
        Push(c, c.edi);  // 0007B55C push edi
        CallAt(c, 0x003E8820, 0x0007B562);  // 0007B55D call 0x003E8820
        return Ret(c);  // 0007B562 ret
    }
    if (c.esi == 0x9Fu) {  // 0007B569 jnz 0x0007B572
        Push(c, c.edi);  // 0007B56B push edi
        CallAt(c, 0x003E84B0, 0x0007B571);  // 0007B56C call 0x003E84B0
        return Ret(c);  // 0007B571 ret
    }
    if (c.esi == 0xA0u) {  // 0007B578 jnz 0x0007B581
        Push(c, c.edi);  // 0007B57A push edi
        CallAt(c, 0x003E8530, 0x0007B580);  // 0007B57B call 0x003E8530
        return Ret(c);  // 0007B580 ret
    }
    if (c.esi == 0xA1u) {  // 0007B587 jnz 0x0007B590
        Push(c, c.edi);  // 0007B589 push edi
        CallAt(c, 0x003E8570, 0x0007B58F);  // 0007B58A call 0x003E8570
        return Ret(c);  // 0007B58F ret
    }
    if (c.esi == 0xA2u) {  // 0007B596 jnz 0x0007B59F
        Push(c, c.edi);  // 0007B598 push edi
        CallAt(c, 0x003E85E0, 0x0007B59E);  // 0007B599 call 0x003E85E0
        return Ret(c);  // 0007B59E ret
    }
    if (c.esi == 0xA3u) {  // 0007B5A5 jnz 0x0007B5AE
        Push(c, c.edi);  // 0007B5A7 push edi
        CallAt(c, 0x003E8650, 0x0007B5AD);  // 0007B5A8 call 0x003E8650
        return Ret(c);  // 0007B5AD ret
    }
    if (c.esi == 0xA4u) {  // 0007B5B4 jnz 0x0007B5BD
        Push(c, c.edi);  // 0007B5B6 push edi
        CallAt(c, 0x003E8670, 0x0007B5BC);  // 0007B5B7 call 0x003E8670
        return Ret(c);  // 0007B5BC ret
    }
    if (c.esi == 0xA5u) {  // 0007B5C3 jnz 0x0007B5CB
        Push(c, c.edi);  // 0007B5C5 push edi
        CallAt(c, 0x003E8690, 0x0007B5CB);  // 0007B5C6 call 0x003E8690
    }
    return Ret(c);  // 0007B5CB ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(000453C0) { decomp::exact::SetRenderState_000453C0(ctx); }
DECOMP_FUNC(00046680) { decomp::exact::SetRenderState_00046680(ctx); }
DECOMP_FUNC(00046F90) { decomp::exact::SetRenderState_00046F90(ctx); }
DECOMP_FUNC(00047720) { decomp::exact::SetRenderState_00047720(ctx); }
DECOMP_FUNC(00048690) { decomp::exact::SetRenderState_00048690(ctx); }
DECOMP_FUNC(000498E0) { decomp::exact::SetRenderState_000498E0(ctx); }
DECOMP_FUNC(0004A9F0) { decomp::exact::SetRenderState_0004A9F0(ctx); }
DECOMP_FUNC(0004B170) { decomp::exact::SetRenderState_0004B170(ctx); }
DECOMP_FUNC(0004B930) { decomp::exact::SetRenderState_0004B930(ctx); }
DECOMP_FUNC(0004C070) { decomp::exact::SetRenderState_0004C070(ctx); }
DECOMP_FUNC(0004C7E0) { decomp::exact::SetRenderState_0004C7E0(ctx); }
DECOMP_FUNC(0004D170) { decomp::exact::SetRenderState_0004D170(ctx); }
DECOMP_FUNC(0004D970) { decomp::exact::SetRenderState_0004D970(ctx); }
DECOMP_FUNC(0004E060) { decomp::exact::SetRenderState_0004E060(ctx); }
DECOMP_FUNC(0004EC10) { decomp::exact::SetRenderState_0004EC10(ctx); }
DECOMP_FUNC(00050DE0) { decomp::exact::SetRenderState_00050DE0(ctx); }
DECOMP_FUNC(00051600) { decomp::exact::SetRenderState_00051600(ctx); }
DECOMP_FUNC(00052860) { decomp::exact::SetRenderState_00052860(ctx); }
DECOMP_FUNC(00052F30) { decomp::exact::SetRenderState_00052F30(ctx); }
DECOMP_FUNC(000540B0) { decomp::exact::SetRenderState_000540B0(ctx); }
DECOMP_FUNC(00054790) { decomp::exact::SetRenderState_00054790(ctx); }
DECOMP_FUNC(000630B0) { decomp::exact::SetRenderState_000630B0(ctx); }
DECOMP_FUNC(0006B8B0) { decomp::exact::SetRenderState_0006B8B0(ctx); }
DECOMP_FUNC(00071030) { decomp::exact::SetRenderState_00071030(ctx); }
DECOMP_FUNC(00073870) { decomp::exact::SetRenderState_00073870(ctx); }
DECOMP_FUNC(00075580) { decomp::exact::SetRenderState_00075580(ctx); }
DECOMP_FUNC(00078300) { decomp::exact::SetRenderState_00078300(ctx); }
DECOMP_FUNC(00078910) { decomp::exact::SetRenderState_00078910(ctx); }
DECOMP_FUNC(00079CE0) { decomp::exact::SetRenderState_00079CE0(ctx); }
DECOMP_FUNC(0007B3D0) { decomp::exact::SetRenderState_0007B3D0(ctx); }
