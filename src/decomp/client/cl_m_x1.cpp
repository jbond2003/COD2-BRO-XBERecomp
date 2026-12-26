// client/cl: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/fpu.h"
#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// IN_CenterView_2ABE80 (002ABE80): centerview; as CL_COMMAND(002ABE80, IN_CenterView()) was
void IN_CenterView_2ABE80(X86Context& c) {
    c.eax = R32(0x929C28u);  // 002ABE80 mov eax, [0x00929C28]
    c.ecx = R32(c.eax + 0x20u);  // 002ABE85 mov ecx, [eax+0x20]
    if (c.ecx == 0) {  // 002ABE8A jnz 0x002ABEAB
        c.xmm[0].f[0] = float(int32_t(R32(0x9601D4u)));  // 002ABE8C cvtsi2ss xmm0, [0x009601D4]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EBD4u));  // 002ABE94 mulss xmm0, [0x0083EBD4]
        c.xmm[1] = X86Xmm{};  // 002ABE9C xorps xmm1, xmm1
        c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 002ABE9F subss xmm1, xmm0
        W32(0x961798u, c.xmm[1].u[0]);  // 002ABEA3 movss [0x00961798], xmm1
    }
    return Ret(c);  // 002ABEAB ret
}

// IN_MLookUp_2AC060 (002AC060): -mlook; as CL_COMMAND(002AC060, IN_MLookUp()) was
void IN_MLookUp_2AC060(X86Context& c) {
    c.eax = R32(0x93F808u);  // 002AC060 mov eax, [0x0093F808]
    W32(0x9341B0u, 0x0u);  // 002AC065 mov dword ptr [0x009341B0], 0x00
    c.ecx = R32(c.eax + 0x20u);  // 002AC06F mov ecx, [eax+0x20]
    if (c.ecx != 0) goto loc_002AC0A2;  // 002AC074 jnz 0x002AC0A2
    c.ecx = R32(0x929C28u);  // 002AC076 mov ecx, [0x00929C28]
    c.eax = R32(c.ecx + 0x20u);  // 002AC07C mov eax, [ecx+0x20]
    if (c.eax != 0) goto loc_002AC0A2;  // 002AC081 jnz 0x002AC0A2
    c.xmm[0].f[0] = float(int32_t(R32(0x9601D4u)));  // 002AC083 cvtsi2ss xmm0, [0x009601D4]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EBD4u));  // 002AC08B mulss xmm0, [0x0083EBD4]
    c.xmm[1] = X86Xmm{};  // 002AC093 xorps xmm1, xmm1
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 002AC096 subss xmm1, xmm0
    W32(0x961798u, c.xmm[1].u[0]);  // 002AC09A movss [0x00961798], xmm1
loc_002AC0A2:
    return Ret(c);  // 002AC0A2 ret
}

// IN_UpUp_2B45F0 (002B45F0): -gostand; as CL_COMMAND(002B45F0, IN_UpUp()) was
void IN_UpUp_2B45F0(X86Context& c) {
    Push(c, c.esi);  // 002B45F0 push esi
    c.esi = 0x934008u;  // 002B45F1 mov esi, 0x934008
    CallAt(c, 0x002ABF50, 0x002B45FB);  // 002B45F6 call 0x002ABF50
    c.esi = 0x933FD8u;  // 002B45FB mov esi, 0x933FD8
    CallAt(c, 0x002ABF50, 0x002B4605);  // 002B4600 call 0x002ABF50
    c.esi = Pop(c);  // 002B4605 pop esi
    return Ret(c);  // 002B4606 ret
}

// IN_ReloadUp_2B4690 (002B4690): IN_ReloadUp; as KEY_COMMAND(002B4690, 0x00934128, IN_KeyUp) was
void IN_ReloadUp_2B4690(X86Context& c) {
    Push(c, c.esi);  // 002B4690 push esi
    c.esi = 0x934128u;  // 002B4691 mov esi, 0x934128
    CallAt(c, 0x002ABF50, 0x002B469B);  // 002B4696 call 0x002ABF50
    c.esi = Pop(c);  // 002B469B pop esi
    return Ret(c);  // 002B469C ret
}

// IN_ReloadDown_2B46A0 (002B46A0): IN_ReloadDown; as KEY_COMMAND(002B46A0, 0x00934128, IN_KeyDown) was
void IN_ReloadDown_2B46A0(X86Context& c) {
    Push(c, c.esi);  // 002B46A0 push esi
    c.esi = 0x934128u;  // 002B46A1 mov esi, 0x934128
    CallAt(c, 0x002ABFE0, 0x002B46AB);  // 002B46A6 call 0x002ABFE0
    c.esi = Pop(c);  // 002B46AB pop esi
    return Ret(c);  // 002B46AC ret
}

// IN_Button934110Up_2B46B0 (002B46B0): IN_Button934110Up; as KEY_COMMAND(002B46B0, 0x00934110, IN_KeyUp) was
void IN_Button934110Up_2B46B0(X86Context& c) {
    Push(c, c.esi);  // 002B46B0 push esi
    c.esi = 0x934110u;  // 002B46B1 mov esi, 0x934110
    CallAt(c, 0x002ABF50, 0x002B46BB);  // 002B46B6 call 0x002ABF50
    c.esi = Pop(c);  // 002B46BB pop esi
    return Ret(c);  // 002B46BC ret
}

// IN_Button934110Down_2B46C0 (002B46C0): IN_Button934110Down; as KEY_COMMAND(002B46C0, 0x00934110, IN_KeyDown) was
void IN_Button934110Down_2B46C0(X86Context& c) {
    Push(c, c.esi);  // 002B46C0 push esi
    c.esi = 0x934110u;  // 002B46C1 mov esi, 0x934110
    CallAt(c, 0x002ABFE0, 0x002B46CB);  // 002B46C6 call 0x002ABFE0
    c.esi = Pop(c);  // 002B46CB pop esi
    return Ret(c);  // 002B46CC ret
}

// IN_Button9340E0Up_2B46D0 (002B46D0): IN_Button9340E0Up; as KEY_COMMAND(002B46D0, 0x009340e0, IN_KeyUp) was
void IN_Button9340E0Up_2B46D0(X86Context& c) {
    Push(c, c.esi);  // 002B46D0 push esi
    c.esi = 0x9340E0u;  // 002B46D1 mov esi, 0x9340E0
    CallAt(c, 0x002ABF50, 0x002B46DB);  // 002B46D6 call 0x002ABF50
    c.esi = Pop(c);  // 002B46DB pop esi
    return Ret(c);  // 002B46DC ret
}

// IN_Button9340E0Down_2B46E0 (002B46E0): IN_Button9340E0Down; as KEY_COMMAND(002B46E0, 0x009340e0, IN_KeyDown) was
void IN_Button9340E0Down_2B46E0(X86Context& c) {
    Push(c, c.esi);  // 002B46E0 push esi
    c.esi = 0x9340E0u;  // 002B46E1 mov esi, 0x9340E0
    CallAt(c, 0x002ABFE0, 0x002B46EB);  // 002B46E6 call 0x002ABFE0
    c.esi = Pop(c);  // 002B46EB pop esi
    return Ret(c);  // 002B46EC ret
}

// IN_ActivateUp_2B46F0 (002B46F0): IN_ActivateUp; as KEY_COMMAND(002B46F0, 0x009340b0, IN_KeyUp) was
void IN_ActivateUp_2B46F0(X86Context& c) {
    Push(c, c.esi);  // 002B46F0 push esi
    c.esi = 0x9340B0u;  // 002B46F1 mov esi, 0x9340B0
    CallAt(c, 0x002ABF50, 0x002B46FB);  // 002B46F6 call 0x002ABF50
    c.esi = Pop(c);  // 002B46FB pop esi
    return Ret(c);  // 002B46FC ret
}

// IN_ActivateDown_2B4700 (002B4700): IN_ActivateDown; as KEY_COMMAND(002B4700, 0x009340b0, IN_KeyDown) was
void IN_ActivateDown_2B4700(X86Context& c) {
    Push(c, c.esi);  // 002B4700 push esi
    c.esi = 0x9340B0u;  // 002B4701 mov esi, 0x9340B0
    CallAt(c, 0x002ABFE0, 0x002B470B);  // 002B4706 call 0x002ABFE0
    c.esi = Pop(c);  // 002B470B pop esi
    return Ret(c);  // 002B470C ret
}

// IN_MeleeUp_2B4710 (002B4710): IN_MeleeUp; as KEY_COMMAND(002B4710, 0x00934098, IN_KeyUp) was
void IN_MeleeUp_2B4710(X86Context& c) {
    Push(c, c.esi);  // 002B4710 push esi
    c.esi = 0x934098u;  // 002B4711 mov esi, 0x934098
    CallAt(c, 0x002ABF50, 0x002B471B);  // 002B4716 call 0x002ABF50
    c.esi = Pop(c);  // 002B471B pop esi
    return Ret(c);  // 002B471C ret
}

// IN_MeleeDown_2B4720 (002B4720): IN_MeleeDown; as KEY_COMMAND(002B4720, 0x00934098, IN_KeyDown) was
void IN_MeleeDown_2B4720(X86Context& c) {
    Push(c, c.esi);  // 002B4720 push esi
    c.esi = 0x934098u;  // 002B4721 mov esi, 0x934098
    CallAt(c, 0x002ABFE0, 0x002B472B);  // 002B4726 call 0x002ABFE0
    c.esi = Pop(c);  // 002B472B pop esi
    return Ret(c);  // 002B472C ret
}

// IN_Button934080Up_2B4730 (002B4730): IN_Button934080Up; as KEY_COMMAND(002B4730, 0x00934080, IN_KeyUp) was
void IN_Button934080Up_2B4730(X86Context& c) {
    Push(c, c.esi);  // 002B4730 push esi
    c.esi = 0x934080u;  // 002B4731 mov esi, 0x934080
    CallAt(c, 0x002ABF50, 0x002B473B);  // 002B4736 call 0x002ABF50
    c.esi = Pop(c);  // 002B473B pop esi
    return Ret(c);  // 002B473C ret
}

// IN_Button934080Down_2B4740 (002B4740): IN_Button934080Down; as KEY_COMMAND(002B4740, 0x00934080, IN_KeyDown) was
void IN_Button934080Down_2B4740(X86Context& c) {
    Push(c, c.esi);  // 002B4740 push esi
    c.esi = 0x934080u;  // 002B4741 mov esi, 0x934080
    CallAt(c, 0x002ABFE0, 0x002B474B);  // 002B4746 call 0x002ABFE0
    c.esi = Pop(c);  // 002B474B pop esi
    return Ret(c);  // 002B474C ret
}

// IN_Button934050Up_2B4750 (002B4750): IN_Button934050Up; as KEY_COMMAND(002B4750, 0x00934050, IN_KeyUp) was
void IN_Button934050Up_2B4750(X86Context& c) {
    Push(c, c.esi);  // 002B4750 push esi
    c.esi = 0x934050u;  // 002B4751 mov esi, 0x934050
    CallAt(c, 0x002ABF50, 0x002B475B);  // 002B4756 call 0x002ABF50
    c.esi = Pop(c);  // 002B475B pop esi
    return Ret(c);  // 002B475C ret
}

// IN_Button934050Down_2B4760 (002B4760): IN_Button934050Down; as KEY_COMMAND(002B4760, 0x00934050, IN_KeyDown) was
void IN_Button934050Down_2B4760(X86Context& c) {
    Push(c, c.esi);  // 002B4760 push esi
    c.esi = 0x934050u;  // 002B4761 mov esi, 0x934050
    CallAt(c, 0x002ABFE0, 0x002B476B);  // 002B4766 call 0x002ABFE0
    c.esi = Pop(c);  // 002B476B pop esi
    return Ret(c);  // 002B476C ret
}

// IN_Button934038Up_2B4770 (002B4770): IN_Button934038Up; as KEY_COMMAND(002B4770, 0x00934038, IN_KeyUp) was
void IN_Button934038Up_2B4770(X86Context& c) {
    Push(c, c.esi);  // 002B4770 push esi
    c.esi = 0x934038u;  // 002B4771 mov esi, 0x934038
    CallAt(c, 0x002ABF50, 0x002B477B);  // 002B4776 call 0x002ABF50
    c.esi = Pop(c);  // 002B477B pop esi
    return Ret(c);  // 002B477C ret
}

// IN_Button934038Down_2B4780 (002B4780): IN_Button934038Down; as KEY_COMMAND(002B4780, 0x00934038, IN_KeyDown) was
void IN_Button934038Down_2B4780(X86Context& c) {
    Push(c, c.esi);  // 002B4780 push esi
    c.esi = 0x934038u;  // 002B4781 mov esi, 0x934038
    CallAt(c, 0x002ABFE0, 0x002B478B);  // 002B4786 call 0x002ABFE0
    c.esi = Pop(c);  // 002B478B pop esi
    return Ret(c);  // 002B478C ret
}

// IN_Button0Up_2B4790 (002B4790): IN_Button0Up; as KEY_COMMAND(002B4790, 0x00934020, IN_KeyUp) was
void IN_Button0Up_2B4790(X86Context& c) {
    Push(c, c.esi);  // 002B4790 push esi
    c.esi = 0x934020u;  // 002B4791 mov esi, 0x934020
    CallAt(c, 0x002ABF50, 0x002B479B);  // 002B4796 call 0x002ABF50
    c.esi = Pop(c);  // 002B479B pop esi
    return Ret(c);  // 002B479C ret
}

// IN_Button0Down_2B47A0 (002B47A0): IN_Button0Down; as KEY_COMMAND(002B47A0, 0x00934020, IN_KeyDown) was
void IN_Button0Down_2B47A0(X86Context& c) {
    Push(c, c.esi);  // 002B47A0 push esi
    c.esi = 0x934020u;  // 002B47A1 mov esi, 0x934020
    CallAt(c, 0x002ABFE0, 0x002B47AB);  // 002B47A6 call 0x002ABFE0
    c.esi = Pop(c);  // 002B47AB pop esi
    return Ret(c);  // 002B47AC ret
}

// IN_StrafeUp_2B47B0 (002B47B0): IN_StrafeUp; as KEY_COMMAND(002B47B0, 0x00933fa8, IN_KeyUp) was
void IN_StrafeUp_2B47B0(X86Context& c) {
    Push(c, c.esi);  // 002B47B0 push esi
    c.esi = 0x933FA8u;  // 002B47B1 mov esi, 0x933FA8
    CallAt(c, 0x002ABF50, 0x002B47BB);  // 002B47B6 call 0x002ABF50
    c.esi = Pop(c);  // 002B47BB pop esi
    return Ret(c);  // 002B47BC ret
}

// IN_StrafeDown_2B47C0 (002B47C0): IN_StrafeDown; as KEY_COMMAND(002B47C0, 0x00933fa8, IN_KeyDown) was
void IN_StrafeDown_2B47C0(X86Context& c) {
    Push(c, c.esi);  // 002B47C0 push esi
    c.esi = 0x933FA8u;  // 002B47C1 mov esi, 0x933FA8
    CallAt(c, 0x002ABFE0, 0x002B47CB);  // 002B47C6 call 0x002ABFE0
    c.esi = Pop(c);  // 002B47CB pop esi
    return Ret(c);  // 002B47CC ret
}

// IN_SpeedUp_2B47D0 (002B47D0): IN_SpeedUp; as KEY_COMMAND(002B47D0, 0x00933fc0, IN_KeyUp) was
void IN_SpeedUp_2B47D0(X86Context& c) {
    Push(c, c.esi);  // 002B47D0 push esi
    c.esi = 0x933FC0u;  // 002B47D1 mov esi, 0x933FC0
    CallAt(c, 0x002ABF50, 0x002B47DB);  // 002B47D6 call 0x002ABF50
    c.esi = Pop(c);  // 002B47DB pop esi
    return Ret(c);  // 002B47DC ret
}

// IN_SpeedDown_2B47E0 (002B47E0): IN_SpeedDown; as KEY_COMMAND(002B47E0, 0x00933fc0, IN_KeyDown) was
void IN_SpeedDown_2B47E0(X86Context& c) {
    Push(c, c.esi);  // 002B47E0 push esi
    c.esi = 0x933FC0u;  // 002B47E1 mov esi, 0x933FC0
    CallAt(c, 0x002ABFE0, 0x002B47EB);  // 002B47E6 call 0x002ABFE0
    c.esi = Pop(c);  // 002B47EB pop esi
    return Ret(c);  // 002B47EC ret
}

// IN_MoverightUp_2B47F0 (002B47F0): IN_MoverightUp; as KEY_COMMAND(002B47F0, 0x00933f90, IN_KeyUp) was
void IN_MoverightUp_2B47F0(X86Context& c) {
    Push(c, c.esi);  // 002B47F0 push esi
    c.esi = 0x933F90u;  // 002B47F1 mov esi, 0x933F90
    CallAt(c, 0x002ABF50, 0x002B47FB);  // 002B47F6 call 0x002ABF50
    c.esi = Pop(c);  // 002B47FB pop esi
    return Ret(c);  // 002B47FC ret
}

// IN_MoverightDown_2B4800 (002B4800): IN_MoverightDown; as KEY_COMMAND(002B4800, 0x00933f90, IN_KeyDown) was
void IN_MoverightDown_2B4800(X86Context& c) {
    Push(c, c.esi);  // 002B4800 push esi
    c.esi = 0x933F90u;  // 002B4801 mov esi, 0x933F90
    CallAt(c, 0x002ABFE0, 0x002B480B);  // 002B4806 call 0x002ABFE0
    c.esi = Pop(c);  // 002B480B pop esi
    return Ret(c);  // 002B480C ret
}

// IN_MoveleftUp_2B4810 (002B4810): IN_MoveleftUp; as KEY_COMMAND(002B4810, 0x00933f78, IN_KeyUp) was
void IN_MoveleftUp_2B4810(X86Context& c) {
    Push(c, c.esi);  // 002B4810 push esi
    c.esi = 0x933F78u;  // 002B4811 mov esi, 0x933F78
    CallAt(c, 0x002ABF50, 0x002B481B);  // 002B4816 call 0x002ABF50
    c.esi = Pop(c);  // 002B481B pop esi
    return Ret(c);  // 002B481C ret
}

// IN_MoveleftDown_2B4820 (002B4820): IN_MoveleftDown; as KEY_COMMAND(002B4820, 0x00933f78, IN_KeyDown) was
void IN_MoveleftDown_2B4820(X86Context& c) {
    Push(c, c.esi);  // 002B4820 push esi
    c.esi = 0x933F78u;  // 002B4821 mov esi, 0x933F78
    CallAt(c, 0x002ABFE0, 0x002B482B);  // 002B4826 call 0x002ABFE0
    c.esi = Pop(c);  // 002B482B pop esi
    return Ret(c);  // 002B482C ret
}

// IN_LookdownUp_2B4830 (002B4830): IN_LookdownUp; as KEY_COMMAND(002B4830, 0x00933f60, IN_KeyUp) was
void IN_LookdownUp_2B4830(X86Context& c) {
    Push(c, c.esi);  // 002B4830 push esi
    c.esi = 0x933F60u;  // 002B4831 mov esi, 0x933F60
    CallAt(c, 0x002ABF50, 0x002B483B);  // 002B4836 call 0x002ABF50
    c.esi = Pop(c);  // 002B483B pop esi
    return Ret(c);  // 002B483C ret
}

// IN_LookdownDown_2B4840 (002B4840): IN_LookdownDown; as KEY_COMMAND(002B4840, 0x00933f60, IN_KeyDown) was
void IN_LookdownDown_2B4840(X86Context& c) {
    Push(c, c.esi);  // 002B4840 push esi
    c.esi = 0x933F60u;  // 002B4841 mov esi, 0x933F60
    CallAt(c, 0x002ABFE0, 0x002B484B);  // 002B4846 call 0x002ABFE0
    c.esi = Pop(c);  // 002B484B pop esi
    return Ret(c);  // 002B484C ret
}

// IN_LookupUp_2B4850 (002B4850): IN_LookupUp; as KEY_COMMAND(002B4850, 0x00933f48, IN_KeyUp) was
void IN_LookupUp_2B4850(X86Context& c) {
    Push(c, c.esi);  // 002B4850 push esi
    c.esi = 0x933F48u;  // 002B4851 mov esi, 0x933F48
    CallAt(c, 0x002ABF50, 0x002B485B);  // 002B4856 call 0x002ABF50
    c.esi = Pop(c);  // 002B485B pop esi
    return Ret(c);  // 002B485C ret
}

// IN_LookupDown_2B4860 (002B4860): IN_LookupDown; as KEY_COMMAND(002B4860, 0x00933f48, IN_KeyDown) was
void IN_LookupDown_2B4860(X86Context& c) {
    Push(c, c.esi);  // 002B4860 push esi
    c.esi = 0x933F48u;  // 002B4861 mov esi, 0x933F48
    CallAt(c, 0x002ABFE0, 0x002B486B);  // 002B4866 call 0x002ABFE0
    c.esi = Pop(c);  // 002B486B pop esi
    return Ret(c);  // 002B486C ret
}

// IN_BackUp_2B4870 (002B4870): IN_BackUp; as KEY_COMMAND(002B4870, 0x00933f30, IN_KeyUp) was
void IN_BackUp_2B4870(X86Context& c) {
    Push(c, c.esi);  // 002B4870 push esi
    c.esi = 0x933F30u;  // 002B4871 mov esi, 0x933F30
    CallAt(c, 0x002ABF50, 0x002B487B);  // 002B4876 call 0x002ABF50
    c.esi = Pop(c);  // 002B487B pop esi
    return Ret(c);  // 002B487C ret
}

// IN_BackDown_2B4880 (002B4880): IN_BackDown; as KEY_COMMAND(002B4880, 0x00933f30, IN_KeyDown) was
void IN_BackDown_2B4880(X86Context& c) {
    Push(c, c.esi);  // 002B4880 push esi
    c.esi = 0x933F30u;  // 002B4881 mov esi, 0x933F30
    CallAt(c, 0x002ABFE0, 0x002B488B);  // 002B4886 call 0x002ABFE0
    c.esi = Pop(c);  // 002B488B pop esi
    return Ret(c);  // 002B488C ret
}

// IN_ForwardUp_2B4890 (002B4890): IN_ForwardUp; as KEY_COMMAND(002B4890, 0x00933f18, IN_KeyUp) was
void IN_ForwardUp_2B4890(X86Context& c) {
    Push(c, c.esi);  // 002B4890 push esi
    c.esi = 0x933F18u;  // 002B4891 mov esi, 0x933F18
    CallAt(c, 0x002ABF50, 0x002B489B);  // 002B4896 call 0x002ABF50
    c.esi = Pop(c);  // 002B489B pop esi
    return Ret(c);  // 002B489C ret
}

// IN_ForwardDown_2B48A0 (002B48A0): IN_ForwardDown; as KEY_COMMAND(002B48A0, 0x00933f18, IN_KeyDown) was
void IN_ForwardDown_2B48A0(X86Context& c) {
    Push(c, c.esi);  // 002B48A0 push esi
    c.esi = 0x933F18u;  // 002B48A1 mov esi, 0x933F18
    CallAt(c, 0x002ABFE0, 0x002B48AB);  // 002B48A6 call 0x002ABFE0
    c.esi = Pop(c);  // 002B48AB pop esi
    return Ret(c);  // 002B48AC ret
}

// IN_RightUp_2B48B0 (002B48B0): IN_RightUp; as KEY_COMMAND(002B48B0, 0x00933f00, IN_KeyUp) was
void IN_RightUp_2B48B0(X86Context& c) {
    Push(c, c.esi);  // 002B48B0 push esi
    c.esi = 0x933F00u;  // 002B48B1 mov esi, 0x933F00
    CallAt(c, 0x002ABF50, 0x002B48BB);  // 002B48B6 call 0x002ABF50
    c.esi = Pop(c);  // 002B48BB pop esi
    return Ret(c);  // 002B48BC ret
}

// IN_RightDown_2B48C0 (002B48C0): IN_RightDown; as KEY_COMMAND(002B48C0, 0x00933f00, IN_KeyDown) was
void IN_RightDown_2B48C0(X86Context& c) {
    Push(c, c.esi);  // 002B48C0 push esi
    c.esi = 0x933F00u;  // 002B48C1 mov esi, 0x933F00
    CallAt(c, 0x002ABFE0, 0x002B48CB);  // 002B48C6 call 0x002ABFE0
    c.esi = Pop(c);  // 002B48CB pop esi
    return Ret(c);  // 002B48CC ret
}

// IN_LeftUp_2B48D0 (002B48D0): IN_LeftUp; as KEY_COMMAND(002B48D0, 0x00933ee8, IN_KeyUp) was
void IN_LeftUp_2B48D0(X86Context& c) {
    Push(c, c.esi);  // 002B48D0 push esi
    c.esi = 0x933EE8u;  // 002B48D1 mov esi, 0x933EE8
    CallAt(c, 0x002ABF50, 0x002B48DB);  // 002B48D6 call 0x002ABF50
    c.esi = Pop(c);  // 002B48DB pop esi
    return Ret(c);  // 002B48DC ret
}

// IN_LeftDown_2B48E0 (002B48E0): IN_LeftDown; as KEY_COMMAND(002B48E0, 0x00933ee8, IN_KeyDown) was
void IN_LeftDown_2B48E0(X86Context& c) {
    Push(c, c.esi);  // 002B48E0 push esi
    c.esi = 0x933EE8u;  // 002B48E1 mov esi, 0x933EE8
    CallAt(c, 0x002ABFE0, 0x002B48EB);  // 002B48E6 call 0x002ABFE0
    c.esi = Pop(c);  // 002B48EB pop esi
    return Ret(c);  // 002B48EC ret
}

// IN_UpUp_2B48F0 (002B48F0): -moveup; as CL_COMMAND(002B48F0, IN_UpUp()) was
void IN_UpUp_2B48F0(X86Context& c) {
    Push(c, c.esi);  // 002B48F0 push esi
    c.esi = 0x934008u;  // 002B48F1 mov esi, 0x934008
    CallAt(c, 0x002ABF50, 0x002B48FB);  // 002B48F6 call 0x002ABF50
    c.esi = 0x933FD8u;  // 002B48FB mov esi, 0x933FD8
    CallAt(c, 0x002ABF50, 0x002B4905);  // 002B4900 call 0x002ABF50
    c.esi = Pop(c);  // 002B4905 pop esi
    return Ret(c);  // 002B4906 ret
}

// IN_GoStandDown_2C7BC0 (002C7BC0): +gostand; as CL_COMMAND(002C7BC0, IN_GoStandDown()) was
void IN_GoStandDown_2C7BC0(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.esi);  // 002C7BC0 push esi
    c.esi = 0x934008u;  // 002C7BC1 mov esi, 0x934008
    CallAt(c, 0x002ABFE0, 0x002C7BCB);  // 002C7BC6 call 0x002ABFE0
    c.eax = R32(0x927DDCu);  // 002C7BCB mov eax, [0x00927DDC]
    c.eax = R32(c.eax + 0x20u);  // 002C7BD0 mov eax, [eax+0x20]
    ua = c.eax;
    c.ecx = R32(0x947710u);  // 002C7BD5 mov ecx, [0x00947710]
    if (int32_t(ua) > 0) goto loc_002C7C00;  // 002C7BDB jnle 0x002C7C00
    c.edx = R32(0x927B20u);  // 002C7BDD mov edx, [0x00927B20]
    c.eax = R32(c.edx + 0x20u);  // 002C7BE3 mov eax, [edx+0x20]
    if (c.eax != 0) goto loc_002C7C0E;  // 002C7BE8 jnz 0x002C7C0E
loc_002C7BEA:
    c.esi = 0x933FD8u;  // 002C7BEA mov esi, 0x933FD8
    CallAt(c, 0x002ABFE0, 0x002C7BF4);  // 002C7BEF call 0x002ABFE0
    W32(0x98AD34u, 0x0u);  // 002C7BF4 mov dword ptr [0x0098AD34], 0x00
    c.esi = Pop(c);  // 002C7BFE pop esi
    return Ret(c);  // 002C7BFF ret
loc_002C7C00:
    c.esi = R32(0x98AD34u);  // 002C7C00 mov esi, [0x0098AD34]
    c.edx = c.ecx;  // 002C7C06 mov edx, ecx
    c.edx = c.edx - c.esi;  // 002C7C08 sub edx, esi
    if (int32_t(c.edx) < int32_t(c.eax)) goto loc_002C7BEA;  // 002C7C0C jl 0x002C7BEA
loc_002C7C0E:
    c.eax = R32(0x934180u);  // 002C7C0E mov eax, [0x00934180]
    ua = c.eax;
    W32(0x98AD34u, c.ecx);  // 002C7C15 mov [0x0098AD34], ecx
    if (ua != 0) goto loc_002C7C3A;  // 002C7C1B jnz 0x002C7C3A
    c.eax = R32(0x934000u);  // 002C7C1D mov eax, [0x00934000]
    if (c.eax != 0) goto loc_002C7C3A;  // 002C7C24 jnz 0x002C7C3A
    Push(c, 0x1u);  // 002C7C26 push 0x01
    Push(c, 0x82E098u);  // 002C7C28 push 0x82E098
    Push(c, 0x8351C0u);  // 002C7C2D push 0x8351C0
    CallAt(c, 0x0029C030, 0x002C7C37);  // 002C7C32 call 0x0029C030
    c.esp = c.esp + 0xCu;  // 002C7C37 add esp, 0x0C
loc_002C7C3A:
    c.esi = Pop(c);  // 002C7C3A pop esi
    return Ret(c);  // 002C7C3B ret
}

// CL_GoStance_2C7C40 (002C7C40): gocrouch; as CL_COMMAND(002C7C40, CL_GoStance(0x0082E058)) was
void CL_GoStance_2C7C40(X86Context& c) {
    c.eax = R32(0x934180u);  // 002C7C40 mov eax, [0x00934180]
    if (c.eax != 0) goto loc_002C7C66;  // 002C7C47 jnz 0x002C7C66
    c.eax = R32(0x934000u);  // 002C7C49 mov eax, [0x00934000]
    if (c.eax != 0) goto loc_002C7C66;  // 002C7C50 jnz 0x002C7C66
    Push(c, 0x1u);  // 002C7C52 push 0x01
    Push(c, 0x82E058u);  // 002C7C54 push 0x82E058
    Push(c, 0x8351C0u);  // 002C7C59 push 0x8351C0
    CallAt(c, 0x0029C030, 0x002C7C63);  // 002C7C5E call 0x0029C030
    c.esp = c.esp + 0xCu;  // 002C7C63 add esp, 0x0C
loc_002C7C66:
    return Ret(c);  // 002C7C66 ret
}

// CL_GoStance_2C7C70 (002C7C70): goprone; as CL_COMMAND(002C7C70, CL_GoStance(0x008351BC)) was
void CL_GoStance_2C7C70(X86Context& c) {
    c.eax = R32(0x934180u);  // 002C7C70 mov eax, [0x00934180]
    if (c.eax != 0) goto loc_002C7C96;  // 002C7C77 jnz 0x002C7C96
    c.eax = R32(0x934000u);  // 002C7C79 mov eax, [0x00934000]
    if (c.eax != 0) goto loc_002C7C96;  // 002C7C80 jnz 0x002C7C96
    Push(c, 0x1u);  // 002C7C82 push 0x01
    Push(c, 0x8351BCu);  // 002C7C84 push 0x8351BC
    Push(c, 0x8351C0u);  // 002C7C89 push 0x8351C0
    CallAt(c, 0x0029C030, 0x002C7C93);  // 002C7C8E call 0x0029C030
    c.esp = c.esp + 0xCu;  // 002C7C93 add esp, 0x0C
loc_002C7C96:
    return Ret(c);  // 002C7C96 ret
}

// CL_ToggleStance_2C7CA0 (002C7CA0): toggleprone; as CL_COMMAND(002C7CA0, CL_ToggleStance(2, 0x008351BC)) was
void CL_ToggleStance_2C7CA0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(0x934180u);  // 002C7CA0 mov eax, [0x00934180]
    if (c.eax != 0) goto loc_002C7CE4;  // 002C7CA7 jnz 0x002C7CE4
    c.eax = R32(0x934000u);  // 002C7CA9 mov eax, [0x00934000]
    if (c.eax != 0) goto loc_002C7CE4;  // 002C7CB0 jnz 0x002C7CE4
    c.eax = R32(0x927B20u);  // 002C7CB2 mov eax, [0x00927B20]
    ua = R32(c.eax + 0x20u); ub = 0x2u;
    Push(c, 0x1u);  // 002C7CBB push 0x01
    if (ua != ub) {  // 002C7CBD jz 0x002C7CD2
        Push(c, 0x8351BCu);  // 002C7CBF push 0x8351BC
        Push(c, 0x8351C0u);  // 002C7CC4 push 0x8351C0
        CallAt(c, 0x0029C030, 0x002C7CCE);  // 002C7CC9 call 0x0029C030
        c.esp = c.esp + 0xCu;  // 002C7CCE add esp, 0x0C
        return Ret(c);  // 002C7CD1 ret
    }
    Push(c, 0x82E098u);  // 002C7CD2 push 0x82E098
    Push(c, 0x8351C0u);  // 002C7CD7 push 0x8351C0
    CallAt(c, 0x0029C030, 0x002C7CE1);  // 002C7CDC call 0x0029C030
    c.esp = c.esp + 0xCu;  // 002C7CE1 add esp, 0x0C
loc_002C7CE4:
    return Ret(c);  // 002C7CE4 ret
}

// CL_ToggleStance_2C7CF0 (002C7CF0): togglecrouch; as CL_COMMAND(002C7CF0, CL_ToggleStance(1, 0x0082E058)) was
void CL_ToggleStance_2C7CF0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(0x934180u);  // 002C7CF0 mov eax, [0x00934180]
    if (c.eax != 0) goto loc_002C7D34;  // 002C7CF7 jnz 0x002C7D34
    c.eax = R32(0x934000u);  // 002C7CF9 mov eax, [0x00934000]
    if (c.eax != 0) goto loc_002C7D34;  // 002C7D00 jnz 0x002C7D34
    c.eax = R32(0x927B20u);  // 002C7D02 mov eax, [0x00927B20]
    ua = R32(c.eax + 0x20u); ub = 0x1u;
    Push(c, 0x1u);  // 002C7D0B push 0x01
    if (ua != ub) {  // 002C7D0D jz 0x002C7D22
        Push(c, 0x82E058u);  // 002C7D0F push 0x82E058
        Push(c, 0x8351C0u);  // 002C7D14 push 0x8351C0
        CallAt(c, 0x0029C030, 0x002C7D1E);  // 002C7D19 call 0x0029C030
        c.esp = c.esp + 0xCu;  // 002C7D1E add esp, 0x0C
        return Ret(c);  // 002C7D21 ret
    }
    Push(c, 0x82E098u);  // 002C7D22 push 0x82E098
    Push(c, 0x8351C0u);  // 002C7D27 push 0x8351C0
    CallAt(c, 0x0029C030, 0x002C7D31);  // 002C7D2C call 0x0029C030
    c.esp = c.esp + 0xCu;  // 002C7D31 add esp, 0x0C
loc_002C7D34:
    return Ret(c);  // 002C7D34 ret
}

// CL_RaiseStance_2C7D40 (002C7D40): raisestance; as CL_COMMAND(002C7D40, CL_RaiseStance()) was
void CL_RaiseStance_2C7D40(X86Context& c) {
    c.eax = R32(0x934180u);  // 002C7D40 mov eax, [0x00934180]
    if (c.eax != 0) goto loc_002C7D8C;  // 002C7D47 jnz 0x002C7D8C
    c.eax = R32(0x934000u);  // 002C7D49 mov eax, [0x00934000]
    if (c.eax != 0) goto loc_002C7D8C;  // 002C7D50 jnz 0x002C7D8C
    c.eax = R32(0x927B20u);  // 002C7D52 mov eax, [0x00927B20]
    c.eax = R32(c.eax + 0x20u);  // 002C7D57 mov eax, [eax+0x20]
    if (int32_t(c.eax) > int32_t(0x1u)) {  // 002C7D5D jle 0x002C7D74
        Push(c, 0x1u);  // 002C7D5F push 0x01
        Push(c, 0x82E058u);  // 002C7D61 push 0x82E058
        Push(c, 0x8351C0u);  // 002C7D66 push 0x8351C0
        CallAt(c, 0x0029C030, 0x002C7D70);  // 002C7D6B call 0x0029C030
        c.esp = c.esp + 0xCu;  // 002C7D70 add esp, 0x0C
        return Ret(c);  // 002C7D73 ret
    }
    if (int32_t(c.eax) <= 0) goto loc_002C7D8C;  // 002C7D76 jle 0x002C7D8C
    Push(c, 0x1u);  // 002C7D78 push 0x01
    Push(c, 0x82E098u);  // 002C7D7A push 0x82E098
    Push(c, 0x8351C0u);  // 002C7D7F push 0x8351C0
    CallAt(c, 0x0029C030, 0x002C7D89);  // 002C7D84 call 0x0029C030
    c.esp = c.esp + 0xCu;  // 002C7D89 add esp, 0x0C
loc_002C7D8C:
    return Ret(c);  // 002C7D8C ret
}

// CL_LowerStance_2C7D90 (002C7D90): lowerstance; as CL_COMMAND(002C7D90, CL_LowerStance()) was
void CL_LowerStance_2C7D90(X86Context& c) {
    c.eax = R32(0x934180u);  // 002C7D90 mov eax, [0x00934180]
    if (c.eax != 0) goto loc_002C7DDD;  // 002C7D97 jnz 0x002C7DDD
    c.eax = R32(0x934000u);  // 002C7D99 mov eax, [0x00934000]
    if (c.eax != 0) goto loc_002C7DDD;  // 002C7DA0 jnz 0x002C7DDD
    c.eax = R32(0x927B20u);  // 002C7DA2 mov eax, [0x00927B20]
    c.eax = R32(c.eax + 0x20u);  // 002C7DA7 mov eax, [eax+0x20]
    if (int32_t(c.eax) < int32_t(0x1u)) {  // 002C7DAD jnl 0x002C7DC4
        Push(c, 0x1u);  // 002C7DAF push 0x01
        Push(c, 0x82E058u);  // 002C7DB1 push 0x82E058
        Push(c, 0x8351C0u);  // 002C7DB6 push 0x8351C0
        CallAt(c, 0x0029C030, 0x002C7DC0);  // 002C7DBB call 0x0029C030
        c.esp = c.esp + 0xCu;  // 002C7DC0 add esp, 0x0C
        return Ret(c);  // 002C7DC3 ret
    }
    if (int32_t(c.eax) >= int32_t(0x2u)) goto loc_002C7DDD;  // 002C7DC7 jnl 0x002C7DDD
    Push(c, 0x1u);  // 002C7DC9 push 0x01
    Push(c, 0x8351BCu);  // 002C7DCB push 0x8351BC
    Push(c, 0x8351C0u);  // 002C7DD0 push 0x8351C0
    CallAt(c, 0x0029C030, 0x002C7DDA);  // 002C7DD5 call 0x0029C030
    c.esp = c.esp + 0xCu;  // 002C7DDA add esp, 0x0C
loc_002C7DDD:
    return Ret(c);  // 002C7DDD ret
}

// IN_UpDown_2C7DE0 (002C7DE0): +moveup; as CL_COMMAND(002C7DE0, IN_UpDown()) was
void IN_UpDown_2C7DE0(X86Context& c) {
    Push(c, c.esi);  // 002C7DE0 push esi
    c.esi = 0x934008u;  // 002C7DE1 mov esi, 0x934008
    CallAt(c, 0x002ABFE0, 0x002C7DEB);  // 002C7DE6 call 0x002ABFE0
    c.eax = R32(0x934180u);  // 002C7DEB mov eax, [0x00934180]
    if (c.eax != 0) goto loc_002C7E44;  // 002C7DF2 jnz 0x002C7E44
    c.eax = R32(0x934000u);  // 002C7DF4 mov eax, [0x00934000]
    if (c.eax != 0) goto loc_002C7E44;  // 002C7DFB jnz 0x002C7E44
    c.eax = R32(0x927B20u);  // 002C7DFD mov eax, [0x00927B20]
    c.eax = R32(c.eax + 0x20u);  // 002C7E02 mov eax, [eax+0x20]
    if (int32_t(c.eax) > int32_t(0x1u)) {  // 002C7E08 jle 0x002C7E20
        Push(c, 0x1u);  // 002C7E0A push 0x01
        Push(c, 0x82E058u);  // 002C7E0C push 0x82E058
        Push(c, 0x8351C0u);  // 002C7E11 push 0x8351C0
        CallAt(c, 0x0029C030, 0x002C7E1B);  // 002C7E16 call 0x0029C030
        c.esp = c.esp + 0xCu;  // 002C7E1B add esp, 0x0C
        c.esi = Pop(c);  // 002C7E1E pop esi
        return Ret(c);  // 002C7E1F ret
    }
    if (int32_t(c.eax) > 0) {  // 002C7E22 jle 0x002C7E3A
        Push(c, 0x1u);  // 002C7E24 push 0x01
        Push(c, 0x82E098u);  // 002C7E26 push 0x82E098
        Push(c, 0x8351C0u);  // 002C7E2B push 0x8351C0
        CallAt(c, 0x0029C030, 0x002C7E35);  // 002C7E30 call 0x0029C030
        c.esp = c.esp + 0xCu;  // 002C7E35 add esp, 0x0C
        c.esi = Pop(c);  // 002C7E38 pop esi
        return Ret(c);  // 002C7E39 ret
    }
    c.esi = 0x933FD8u;  // 002C7E3A mov esi, 0x933FD8
    CallAt(c, 0x002ABFE0, 0x002C7E44);  // 002C7E3F call 0x002ABFE0
loc_002C7E44:
    c.esi = Pop(c);  // 002C7E44 pop esi
    return Ret(c);  // 002C7E45 ret
}

// IN_StanceTempKey_2CD550 (002CD550): -prone; as CL_COMMAND(002CD550, IN_StanceTempKey(0x00934170, false)) was
void IN_StanceTempKey_2CD550(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.esi);  // 002CD550 push esi
    c.esi = 0x934170u;  // 002CD551 mov esi, 0x934170
    CallAt(c, 0x002ABF50, 0x002CD55B);  // 002CD556 call 0x002ABF50
    c.eax = R32(0x934180u);  // 002CD55B mov eax, [0x00934180]
    ua = c.eax;
    c.esi = Pop(c);  // 002CD562 pop esi
    if (ua != 0) goto loc_002CD583;  // 002CD563 jnz 0x002CD583
    c.eax = R32(0x934000u);  // 002CD565 mov eax, [0x00934000]
    if (c.eax != 0) goto loc_002CD583;  // 002CD56C jnz 0x002CD583
    Push(c, 0x1u);  // 002CD56E push 0x01
    Push(c, 0x82E098u);  // 002CD570 push 0x82E098
    Push(c, 0x8351CCu);  // 002CD575 push 0x8351CC
    CallAt(c, 0x0029C030, 0x002CD57F);  // 002CD57A call 0x0029C030
    c.esp = c.esp + 0xCu;  // 002CD57F add esp, 0x0C
    return Ret(c);  // 002CD582 ret
loc_002CD583:
    Push(c, 0x1u);  // 002CD583 push 0x01
    Push(c, 0x82E058u);  // 002CD585 push 0x82E058
    Push(c, 0x8351CCu);  // 002CD58A push 0x8351CC
    CallAt(c, 0x0029C030, 0x002CD594);  // 002CD58F call 0x0029C030
    c.esp = c.esp + 0xCu;  // 002CD594 add esp, 0x0C
    return Ret(c);  // 002CD597 ret
}

// IN_StanceTempKey_2CD5A0 (002CD5A0): +prone; as CL_COMMAND(002CD5A0, IN_StanceTempKey(0x00934170, true)) was
void IN_StanceTempKey_2CD5A0(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.esi);  // 002CD5A0 push esi
    c.esi = 0x934170u;  // 002CD5A1 mov esi, 0x934170
    CallAt(c, 0x002ABFE0, 0x002CD5AB);  // 002CD5A6 call 0x002ABFE0
    c.eax = R32(0x934180u);  // 002CD5AB mov eax, [0x00934180]
    ua = c.eax;
    c.esi = Pop(c);  // 002CD5B2 pop esi
    if (ua != 0) goto loc_002CD5D3;  // 002CD5B3 jnz 0x002CD5D3
    c.eax = R32(0x934000u);  // 002CD5B5 mov eax, [0x00934000]
    if (c.eax != 0) goto loc_002CD5D3;  // 002CD5BC jnz 0x002CD5D3
    Push(c, 0x1u);  // 002CD5BE push 0x01
    Push(c, 0x82E098u);  // 002CD5C0 push 0x82E098
    Push(c, 0x8351CCu);  // 002CD5C5 push 0x8351CC
    CallAt(c, 0x0029C030, 0x002CD5CF);  // 002CD5CA call 0x0029C030
    c.esp = c.esp + 0xCu;  // 002CD5CF add esp, 0x0C
    return Ret(c);  // 002CD5D2 ret
loc_002CD5D3:
    Push(c, 0x1u);  // 002CD5D3 push 0x01
    Push(c, 0x82E058u);  // 002CD5D5 push 0x82E058
    Push(c, 0x8351CCu);  // 002CD5DA push 0x8351CC
    CallAt(c, 0x0029C030, 0x002CD5E4);  // 002CD5DF call 0x0029C030
    c.esp = c.esp + 0xCu;  // 002CD5E4 add esp, 0x0C
    return Ret(c);  // 002CD5E7 ret
}

// IN_StanceTempKey_2CD5F0 (002CD5F0): -movedown; as CL_COMMAND(002CD5F0, IN_StanceTempKey(0x00933FF0, false)) was
void IN_StanceTempKey_2CD5F0(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.esi);  // 002CD5F0 push esi
    c.esi = 0x933FF0u;  // 002CD5F1 mov esi, 0x933FF0
    CallAt(c, 0x002ABF50, 0x002CD5FB);  // 002CD5F6 call 0x002ABF50
    c.eax = R32(0x934180u);  // 002CD5FB mov eax, [0x00934180]
    ua = c.eax;
    c.esi = Pop(c);  // 002CD602 pop esi
    if (ua != 0) goto loc_002CD623;  // 002CD603 jnz 0x002CD623
    c.eax = R32(0x934000u);  // 002CD605 mov eax, [0x00934000]
    if (c.eax != 0) goto loc_002CD623;  // 002CD60C jnz 0x002CD623
    Push(c, 0x1u);  // 002CD60E push 0x01
    Push(c, 0x82E098u);  // 002CD610 push 0x82E098
    Push(c, 0x8351CCu);  // 002CD615 push 0x8351CC
    CallAt(c, 0x0029C030, 0x002CD61F);  // 002CD61A call 0x0029C030
    c.esp = c.esp + 0xCu;  // 002CD61F add esp, 0x0C
    return Ret(c);  // 002CD622 ret
loc_002CD623:
    Push(c, 0x1u);  // 002CD623 push 0x01
    Push(c, 0x82E058u);  // 002CD625 push 0x82E058
    Push(c, 0x8351CCu);  // 002CD62A push 0x8351CC
    CallAt(c, 0x0029C030, 0x002CD634);  // 002CD62F call 0x0029C030
    c.esp = c.esp + 0xCu;  // 002CD634 add esp, 0x0C
    return Ret(c);  // 002CD637 ret
}

// IN_StanceTempKey_2CD640 (002CD640): +movedown; as CL_COMMAND(002CD640, IN_StanceTempKey(0x00933FF0, true)) was
void IN_StanceTempKey_2CD640(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.esi);  // 002CD640 push esi
    c.esi = 0x933FF0u;  // 002CD641 mov esi, 0x933FF0
    CallAt(c, 0x002ABFE0, 0x002CD64B);  // 002CD646 call 0x002ABFE0
    c.eax = R32(0x934180u);  // 002CD64B mov eax, [0x00934180]
    ua = c.eax;
    c.esi = Pop(c);  // 002CD652 pop esi
    if (ua != 0) goto loc_002CD673;  // 002CD653 jnz 0x002CD673
    c.eax = R32(0x934000u);  // 002CD655 mov eax, [0x00934000]
    if (c.eax != 0) goto loc_002CD673;  // 002CD65C jnz 0x002CD673
    Push(c, 0x1u);  // 002CD65E push 0x01
    Push(c, 0x82E098u);  // 002CD660 push 0x82E098
    Push(c, 0x8351CCu);  // 002CD665 push 0x8351CC
    CallAt(c, 0x0029C030, 0x002CD66F);  // 002CD66A call 0x0029C030
    c.esp = c.esp + 0xCu;  // 002CD66F add esp, 0x0C
    return Ret(c);  // 002CD672 ret
loc_002CD673:
    Push(c, 0x1u);  // 002CD673 push 0x01
    Push(c, 0x82E058u);  // 002CD675 push 0x82E058
    Push(c, 0x8351CCu);  // 002CD67A push 0x8351CC
    CallAt(c, 0x0029C030, 0x002CD684);  // 002CD67F call 0x0029C030
    c.esp = c.esp + 0xCu;  // 002CD684 add esp, 0x0C
    return Ret(c);  // 002CD687 ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(002ABE80) { decomp::exact::IN_CenterView_2ABE80(ctx); }
DECOMP_FUNC(002AC060) { decomp::exact::IN_MLookUp_2AC060(ctx); }
DECOMP_FUNC(002B45F0) { decomp::exact::IN_UpUp_2B45F0(ctx); }
DECOMP_FUNC(002B4690) { decomp::exact::IN_ReloadUp_2B4690(ctx); }
DECOMP_FUNC(002B46A0) { decomp::exact::IN_ReloadDown_2B46A0(ctx); }
DECOMP_FUNC(002B46B0) { decomp::exact::IN_Button934110Up_2B46B0(ctx); }
DECOMP_FUNC(002B46C0) { decomp::exact::IN_Button934110Down_2B46C0(ctx); }
DECOMP_FUNC(002B46D0) { decomp::exact::IN_Button9340E0Up_2B46D0(ctx); }
DECOMP_FUNC(002B46E0) { decomp::exact::IN_Button9340E0Down_2B46E0(ctx); }
DECOMP_FUNC(002B46F0) { decomp::exact::IN_ActivateUp_2B46F0(ctx); }
DECOMP_FUNC(002B4700) { decomp::exact::IN_ActivateDown_2B4700(ctx); }
DECOMP_FUNC(002B4710) { decomp::exact::IN_MeleeUp_2B4710(ctx); }
DECOMP_FUNC(002B4720) { decomp::exact::IN_MeleeDown_2B4720(ctx); }
DECOMP_FUNC(002B4730) { decomp::exact::IN_Button934080Up_2B4730(ctx); }
DECOMP_FUNC(002B4740) { decomp::exact::IN_Button934080Down_2B4740(ctx); }
DECOMP_FUNC(002B4750) { decomp::exact::IN_Button934050Up_2B4750(ctx); }
DECOMP_FUNC(002B4760) { decomp::exact::IN_Button934050Down_2B4760(ctx); }
DECOMP_FUNC(002B4770) { decomp::exact::IN_Button934038Up_2B4770(ctx); }
DECOMP_FUNC(002B4780) { decomp::exact::IN_Button934038Down_2B4780(ctx); }
DECOMP_FUNC(002B4790) { decomp::exact::IN_Button0Up_2B4790(ctx); }
DECOMP_FUNC(002B47A0) { decomp::exact::IN_Button0Down_2B47A0(ctx); }
DECOMP_FUNC(002B47B0) { decomp::exact::IN_StrafeUp_2B47B0(ctx); }
DECOMP_FUNC(002B47C0) { decomp::exact::IN_StrafeDown_2B47C0(ctx); }
DECOMP_FUNC(002B47D0) { decomp::exact::IN_SpeedUp_2B47D0(ctx); }
DECOMP_FUNC(002B47E0) { decomp::exact::IN_SpeedDown_2B47E0(ctx); }
DECOMP_FUNC(002B47F0) { decomp::exact::IN_MoverightUp_2B47F0(ctx); }
DECOMP_FUNC(002B4800) { decomp::exact::IN_MoverightDown_2B4800(ctx); }
DECOMP_FUNC(002B4810) { decomp::exact::IN_MoveleftUp_2B4810(ctx); }
DECOMP_FUNC(002B4820) { decomp::exact::IN_MoveleftDown_2B4820(ctx); }
DECOMP_FUNC(002B4830) { decomp::exact::IN_LookdownUp_2B4830(ctx); }
DECOMP_FUNC(002B4840) { decomp::exact::IN_LookdownDown_2B4840(ctx); }
DECOMP_FUNC(002B4850) { decomp::exact::IN_LookupUp_2B4850(ctx); }
DECOMP_FUNC(002B4860) { decomp::exact::IN_LookupDown_2B4860(ctx); }
DECOMP_FUNC(002B4870) { decomp::exact::IN_BackUp_2B4870(ctx); }
DECOMP_FUNC(002B4880) { decomp::exact::IN_BackDown_2B4880(ctx); }
DECOMP_FUNC(002B4890) { decomp::exact::IN_ForwardUp_2B4890(ctx); }
DECOMP_FUNC(002B48A0) { decomp::exact::IN_ForwardDown_2B48A0(ctx); }
DECOMP_FUNC(002B48B0) { decomp::exact::IN_RightUp_2B48B0(ctx); }
DECOMP_FUNC(002B48C0) { decomp::exact::IN_RightDown_2B48C0(ctx); }
DECOMP_FUNC(002B48D0) { decomp::exact::IN_LeftUp_2B48D0(ctx); }
DECOMP_FUNC(002B48E0) { decomp::exact::IN_LeftDown_2B48E0(ctx); }
DECOMP_FUNC(002B48F0) { decomp::exact::IN_UpUp_2B48F0(ctx); }
DECOMP_FUNC(002C7BC0) { decomp::exact::IN_GoStandDown_2C7BC0(ctx); }
DECOMP_FUNC(002C7C40) { decomp::exact::CL_GoStance_2C7C40(ctx); }
DECOMP_FUNC(002C7C70) { decomp::exact::CL_GoStance_2C7C70(ctx); }
DECOMP_FUNC(002C7CA0) { decomp::exact::CL_ToggleStance_2C7CA0(ctx); }
DECOMP_FUNC(002C7CF0) { decomp::exact::CL_ToggleStance_2C7CF0(ctx); }
DECOMP_FUNC(002C7D40) { decomp::exact::CL_RaiseStance_2C7D40(ctx); }
DECOMP_FUNC(002C7D90) { decomp::exact::CL_LowerStance_2C7D90(ctx); }
DECOMP_FUNC(002C7DE0) { decomp::exact::IN_UpDown_2C7DE0(ctx); }
DECOMP_FUNC(002CD550) { decomp::exact::IN_StanceTempKey_2CD550(ctx); }
DECOMP_FUNC(002CD5A0) { decomp::exact::IN_StanceTempKey_2CD5A0(ctx); }
DECOMP_FUNC(002CD5F0) { decomp::exact::IN_StanceTempKey_2CD5F0(ctx); }
DECOMP_FUNC(002CD640) { decomp::exact::IN_StanceTempKey_2CD640(ctx); }
