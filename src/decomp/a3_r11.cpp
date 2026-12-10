// Empty functions (ret only) that nothing in the game refers to, in 0x220000-0x2F3FFF (batch r11),
// decompiled from drafts of tools/decomp/draft.py.
// Checked against the original with made-up cases (tools/decomp/tests/a3_r11.h, autotest.py) and in play where reached.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written register for register (src/decomp/regs.h): callers and callees see eax, ecx, edx, the SSE registers and
// the guest stack as the game leaves them, pushes land where the game's do, and calls are made at the game's stack
// depth with its return addresses. Each function ends with the game's own ret (or its jump into the next function,
// which returns to the caller).
//
// Every function here is a bare ret: an empty function that nothing in the game's code or data refers to (no call,
// no jump, no table entry holds its address), left over from the libraries and source files linked in. Its role
// cannot be told, so each is named by its module (from the decompiled functions around it) and its address.
#include "decomp/regs.h"

namespace decomp {
namespace {

using namespace decomp::regs;

// Live_EmptyUnused_220D90 (00220D90)
void Live_EmptyUnused_220D90(X86Context& c) {
    return Ret(c);
}

// Live_EmptyUnused_220DA0 (00220DA0)
void Live_EmptyUnused_220DA0(X86Context& c) {
    return Ret(c);
}

// Live_EmptyUnused_220DB0 (00220DB0)
void Live_EmptyUnused_220DB0(X86Context& c) {
    return Ret(c);
}

// Live_EmptyUnused_220F20 (00220F20)
void Live_EmptyUnused_220F20(X86Context& c) {
    return Ret(c);
}

// Live_EmptyUnused_220F30 (00220F30)
void Live_EmptyUnused_220F30(X86Context& c) {
    return Ret(c);
}

// Live_EmptyUnused_220F60 (00220F60)
void Live_EmptyUnused_220F60(X86Context& c) {
    return Ret(c);
}

// Pad_EmptyUnused_221170 (00221170)
void Pad_EmptyUnused_221170(X86Context& c) {
    return Ret(c);
}

// Pad_EmptyUnused_221180 (00221180)
void Pad_EmptyUnused_221180(X86Context& c) {
    return Ret(c);
}

// Live_EmptyUnused_2211A0 (002211A0)
void Live_EmptyUnused_2211A0(X86Context& c) {
    return Ret(c);
}

// Live_EmptyUnused_2211C0 (002211C0)
void Live_EmptyUnused_2211C0(X86Context& c) {
    return Ret(c);
}

// Live_EmptyUnused_2211D0 (002211D0)
void Live_EmptyUnused_2211D0(X86Context& c) {
    return Ret(c);
}

// Live_EmptyUnused_2211F0 (002211F0)
void Live_EmptyUnused_2211F0(X86Context& c) {
    return Ret(c);
}

// Live_EmptyUnused_221210 (00221210)
void Live_EmptyUnused_221210(X86Context& c) {
    return Ret(c);
}

// Live_EmptyUnused_221220 (00221220)
void Live_EmptyUnused_221220(X86Context& c) {
    return Ret(c);
}

// Live_EmptyUnused_221280 (00221280)
void Live_EmptyUnused_221280(X86Context& c) {
    return Ret(c);
}

// Live_EmptyUnused_222140 (00222140)
void Live_EmptyUnused_222140(X86Context& c) {
    return Ret(c);
}

// Vehicle_EmptyUnused_224EA0 (00224EA0): an empty function (ret only); nothing in the game's code or data refers to
// it (no caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void Vehicle_EmptyUnused_224EA0(X86Context& c) {
    return Ret(c);
}

// Vehicle_EmptyUnused_224F70 (00224F70): an empty function (ret only); nothing in the game's code or data refers to
// it (no caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void Vehicle_EmptyUnused_224F70(X86Context& c) {
    return Ret(c);
}

// Vehicle_EmptyUnused_224F80 (00224F80): an empty function (ret only); nothing in the game's code or data refers to
// it (no caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void Vehicle_EmptyUnused_224F80(X86Context& c) {
    return Ret(c);
}

// Vehicle_EmptyUnused_224F90 (00224F90): an empty function (ret only); nothing in the game's code or data refers to
// it (no caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void Vehicle_EmptyUnused_224F90(X86Context& c) {
    return Ret(c);
}

// Phys_EmptyUnused_2250C0 (002250C0)
void Phys_EmptyUnused_2250C0(X86Context& c) {
    return Ret(c);
}

// Ragdoll_EmptyUnused_225360 (00225360): an empty function (ret only); nothing in the game's code or data refers to
// it (no caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void Ragdoll_EmptyUnused_225360(X86Context& c) {
    return Ret(c);
}

// Ragdoll_EmptyUnused_225410 (00225410): an empty function (ret only); nothing in the game's code or data refers to
// it (no caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void Ragdoll_EmptyUnused_225410(X86Context& c) {
    return Ret(c);
}

// Phys_EmptyUnused_2259C0 (002259C0)
void Phys_EmptyUnused_2259C0(X86Context& c) {
    return Ret(c);
}

// R_EmptyUnused_2349D0 (002349D0): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_2349D0(X86Context& c) {
    return Ret(c);
}

// R_EmptyUnused_2349E0 (002349E0): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_2349E0(X86Context& c) {
    return Ret(c);
}

// R_EmptyUnused_2349F0 (002349F0): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_2349F0(X86Context& c) {
    return Ret(c);
}

// Com_EmptyUnused_234AC0 (00234AC0)
void Com_EmptyUnused_234AC0(X86Context& c) {
    return Ret(c);
}

// FX_EmptyUnused_234BB0 (00234BB0)
void FX_EmptyUnused_234BB0(X86Context& c) {
    return Ret(c);
}

// R_EmptyUnused_234CA0 (00234CA0): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_234CA0(X86Context& c) {
    return Ret(c);
}

// R_EmptyUnused_234CB0 (00234CB0): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_234CB0(X86Context& c) {
    return Ret(c);
}

// R_EmptyUnused_235A30 (00235A30): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_235A30(X86Context& c) {
    return Ret(c);
}

// R_EmptyUnused_235A40 (00235A40): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_235A40(X86Context& c) {
    return Ret(c);
}

// R_EmptyUnused_235A50 (00235A50): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_235A50(X86Context& c) {
    return Ret(c);
}

// R_EmptyUnused_235A60 (00235A60): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_235A60(X86Context& c) {
    return Ret(c);
}

// R_EmptyUnused_235AC0 (00235AC0): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_235AC0(X86Context& c) {
    return Ret(c);
}

// GLimp_EmptyUnused_235BF0 (00235BF0)
void GLimp_EmptyUnused_235BF0(X86Context& c) {
    return Ret(c);
}

// GLimp_EmptyUnused_235C00 (00235C00)
void GLimp_EmptyUnused_235C00(X86Context& c) {
    return Ret(c);
}

// GLimp_EmptyUnused_235C10 (00235C10)
void GLimp_EmptyUnused_235C10(X86Context& c) {
    return Ret(c);
}

// R_EmptyUnused_235C70 (00235C70): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_235C70(X86Context& c) {
    return Ret(c);
}

// R_EmptyUnused_235C80 (00235C80): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_235C80(X86Context& c) {
    return Ret(c);
}

// R_EmptyUnused_235C90 (00235C90): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_235C90(X86Context& c) {
    return Ret(c);
}

// R_EmptyUnused_235CA0 (00235CA0): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_235CA0(X86Context& c) {
    return Ret(c);
}

// R_EmptyUnused_235CB0 (00235CB0): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_235CB0(X86Context& c) {
    return Ret(c);
}

// R_EmptyUnused_235D20 (00235D20): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_235D20(X86Context& c) {
    return Ret(c);
}

// R_EmptyUnused_235D30 (00235D30): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_235D30(X86Context& c) {
    return Ret(c);
}

// R_EmptyUnused_235F80 (00235F80): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_235F80(X86Context& c) {
    return Ret(c);
}

// R_EmptyUnused_235F90 (00235F90): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_235F90(X86Context& c) {
    return Ret(c);
}

// R_EmptyUnused_235FA0 (00235FA0): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_235FA0(X86Context& c) {
    return Ret(c);
}

// R_EmptyUnused_235FB0 (00235FB0): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_235FB0(X86Context& c) {
    return Ret(c);
}

// R_EmptyUnused_235FC0 (00235FC0): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_235FC0(X86Context& c) {
    return Ret(c);
}

// R_EmptyUnused_236210 (00236210): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_236210(X86Context& c) {
    return Ret(c);
}

// R_EmptyUnused_236220 (00236220): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_236220(X86Context& c) {
    return Ret(c);
}

// R_EmptyUnused_236260 (00236260): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_236260(X86Context& c) {
    return Ret(c);
}

// R_EmptyUnused_2363D0 (002363D0): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_2363D0(X86Context& c) {
    return Ret(c);
}

// R_EmptyUnused_2364D0 (002364D0): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_2364D0(X86Context& c) {
    return Ret(c);
}

// R_EmptyUnused_2364E0 (002364E0): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_2364E0(X86Context& c) {
    return Ret(c);
}

// R_EmptyUnused_2364F0 (002364F0): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_2364F0(X86Context& c) {
    return Ret(c);
}

// R_EmptyUnused_236520 (00236520): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_236520(X86Context& c) {
    return Ret(c);
}

// R_EmptyUnused_236530 (00236530): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_236530(X86Context& c) {
    return Ret(c);
}

// R_EmptyUnused_236540 (00236540): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_236540(X86Context& c) {
    return Ret(c);
}

// R_EmptyUnused_2366D0 (002366D0): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_2366D0(X86Context& c) {
    return Ret(c);
}

// R_EmptyUnused_2366E0 (002366E0): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_2366E0(X86Context& c) {
    return Ret(c);
}

// R_EmptyUnused_2366F0 (002366F0): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_2366F0(X86Context& c) {
    return Ret(c);
}

// R_EmptyUnused_236700 (00236700): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_236700(X86Context& c) {
    return Ret(c);
}

// R_EmptyUnused_236710 (00236710): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_236710(X86Context& c) {
    return Ret(c);
}

// R_EmptyUnused_236720 (00236720): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_236720(X86Context& c) {
    return Ret(c);
}

// R_EmptyUnused_236730 (00236730): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_236730(X86Context& c) {
    return Ret(c);
}

// R_EmptyUnused_236740 (00236740): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_236740(X86Context& c) {
    return Ret(c);
}

// R_EmptyUnused_236750 (00236750): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_236750(X86Context& c) {
    return Ret(c);
}

// R_EmptyUnused_236760 (00236760): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_236760(X86Context& c) {
    return Ret(c);
}

// R_EmptyUnused_236770 (00236770): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_236770(X86Context& c) {
    return Ret(c);
}

// R_EmptyUnused_236780 (00236780): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_236780(X86Context& c) {
    return Ret(c);
}

// R_EmptyUnused_236790 (00236790): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_236790(X86Context& c) {
    return Ret(c);
}

// R_EmptyUnused_2367A0 (002367A0): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_2367A0(X86Context& c) {
    return Ret(c);
}

// R_EmptyUnused_2367B0 (002367B0): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_2367B0(X86Context& c) {
    return Ret(c);
}

// R_EmptyUnused_2367C0 (002367C0): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_2367C0(X86Context& c) {
    return Ret(c);
}

// R_EmptyUnused_236820 (00236820): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_236820(X86Context& c) {
    return Ret(c);
}

// R_EmptyUnused_236830 (00236830): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_236830(X86Context& c) {
    return Ret(c);
}

// R_EmptyUnused_236840 (00236840): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_236840(X86Context& c) {
    return Ret(c);
}

// R_EmptyUnused_236850 (00236850): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_236850(X86Context& c) {
    return Ret(c);
}

// R_EmptyUnused_237CC0 (00237CC0): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_237CC0(X86Context& c) {
    return Ret(c);
}

// FX_EmptyUnused_238530 (00238530)
void FX_EmptyUnused_238530(X86Context& c) {
    return Ret(c);
}

// R_EmptyUnused_23A1A0 (0023A1A0): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_23A1A0(X86Context& c) {
    return Ret(c);
}

// R_EmptyUnused_247B10 (00247B10): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_247B10(X86Context& c) {
    return Ret(c);
}

// R_EmptyUnused_247B20 (00247B20): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_247B20(X86Context& c) {
    return Ret(c);
}

// FX_EmptyUnused_247BB0 (00247BB0)
void FX_EmptyUnused_247BB0(X86Context& c) {
    return Ret(c);
}

// G_EmptyUnused_2481C0 (002481C0): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void G_EmptyUnused_2481C0(X86Context& c) {
    return Ret(c);
}

// R_EmptyUnused_2483B0 (002483B0): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_2483B0(X86Context& c) {
    return Ret(c);
}

// R_EmptyUnused_2483C0 (002483C0): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_2483C0(X86Context& c) {
    return Ret(c);
}

// R_EmptyUnused_2483D0 (002483D0): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_2483D0(X86Context& c) {
    return Ret(c);
}

// R_EmptyUnused_2483E0 (002483E0): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_2483E0(X86Context& c) {
    return Ret(c);
}

// R_EmptyUnused_2483F0 (002483F0): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_2483F0(X86Context& c) {
    return Ret(c);
}

// R_EmptyUnused_248400 (00248400): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_248400(X86Context& c) {
    return Ret(c);
}

// G_EmptyUnused_248420 (00248420): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void G_EmptyUnused_248420(X86Context& c) {
    return Ret(c);
}

// G_EmptyUnused_248430 (00248430): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void G_EmptyUnused_248430(X86Context& c) {
    return Ret(c);
}

// G_EmptyUnused_248440 (00248440): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void G_EmptyUnused_248440(X86Context& c) {
    return Ret(c);
}

// R_EmptyUnused_248560 (00248560): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void R_EmptyUnused_248560(X86Context& c) {
    return Ret(c);
}

// Vehicle_EmptyUnused_248820 (00248820): an empty function (ret only); nothing in the game's code or data refers to
// it (no caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void Vehicle_EmptyUnused_248820(X86Context& c) {
    return Ret(c);
}

// Q_EmptyUnused_248880 (00248880): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void Q_EmptyUnused_248880(X86Context& c) {
    return Ret(c);
}

// Q_EmptyUnused_248890 (00248890): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void Q_EmptyUnused_248890(X86Context& c) {
    return Ret(c);
}

// Q_EmptyUnused_2488A0 (002488A0): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void Q_EmptyUnused_2488A0(X86Context& c) {
    return Ret(c);
}

// Q_EmptyUnused_2488B0 (002488B0): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void Q_EmptyUnused_2488B0(X86Context& c) {
    return Ret(c);
}

// G_EmptyUnused_248B20 (00248B20): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void G_EmptyUnused_248B20(X86Context& c) {
    return Ret(c);
}

// G_EmptyUnused_248B30 (00248B30): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void G_EmptyUnused_248B30(X86Context& c) {
    return Ret(c);
}

// G_EmptyUnused_248BC0 (00248BC0): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void G_EmptyUnused_248BC0(X86Context& c) {
    return Ret(c);
}

// G_EmptyUnused_248BD0 (00248BD0): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void G_EmptyUnused_248BD0(X86Context& c) {
    return Ret(c);
}

// G_EmptyUnused_248BE0 (00248BE0): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void G_EmptyUnused_248BE0(X86Context& c) {
    return Ret(c);
}

// G_EmptyUnused_248BF0 (00248BF0): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void G_EmptyUnused_248BF0(X86Context& c) {
    return Ret(c);
}

// G_EmptyUnused_248C00 (00248C00): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void G_EmptyUnused_248C00(X86Context& c) {
    return Ret(c);
}

// Cmd_EmptyUnused_248C20 (00248C20)
void Cmd_EmptyUnused_248C20(X86Context& c) {
    return Ret(c);
}

// G_EmptyUnused_248E70 (00248E70): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void G_EmptyUnused_248E70(X86Context& c) {
    return Ret(c);
}

// G_EmptyUnused_248E80 (00248E80): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void G_EmptyUnused_248E80(X86Context& c) {
    return Ret(c);
}

// G_EmptyUnused_248E90 (00248E90): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void G_EmptyUnused_248E90(X86Context& c) {
    return Ret(c);
}

// Vehicle_EmptyUnused_248ED0 (00248ED0): an empty function (ret only); nothing in the game's code or data refers to
// it (no caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void Vehicle_EmptyUnused_248ED0(X86Context& c) {
    return Ret(c);
}

// Vehicle_EmptyUnused_248F50 (00248F50): an empty function (ret only); nothing in the game's code or data refers to
// it (no caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void Vehicle_EmptyUnused_248F50(X86Context& c) {
    return Ret(c);
}

// Vehicle_EmptyUnused_248F60 (00248F60): an empty function (ret only); nothing in the game's code or data refers to
// it (no caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void Vehicle_EmptyUnused_248F60(X86Context& c) {
    return Ret(c);
}

// G_EmptyUnused_24A040 (0024A040): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void G_EmptyUnused_24A040(X86Context& c) {
    return Ret(c);
}

// G_EmptyUnused_24B8F0 (0024B8F0): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void G_EmptyUnused_24B8F0(X86Context& c) {
    return Ret(c);
}

// Vehicle_EmptyUnused_24BEB0 (0024BEB0): an empty function (ret only); nothing in the game's code or data refers to
// it (no caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void Vehicle_EmptyUnused_24BEB0(X86Context& c) {
    return Ret(c);
}

// CG_EmptyUnused_275780 (00275780)
void CG_EmptyUnused_275780(X86Context& c) {
    return Ret(c);
}

// CG_EmptyUnused_275880 (00275880)
void CG_EmptyUnused_275880(X86Context& c) {
    return Ret(c);
}

// CG_EmptyUnused_275890 (00275890)
void CG_EmptyUnused_275890(X86Context& c) {
    return Ret(c);
}

// CG_EmptyUnused_275910 (00275910)
void CG_EmptyUnused_275910(X86Context& c) {
    return Ret(c);
}

// CG_EmptyUnused_275920 (00275920)
void CG_EmptyUnused_275920(X86Context& c) {
    return Ret(c);
}

// CG_EmptyUnused_275930 (00275930)
void CG_EmptyUnused_275930(X86Context& c) {
    return Ret(c);
}

// CG_EmptyUnused_275940 (00275940)
void CG_EmptyUnused_275940(X86Context& c) {
    return Ret(c);
}

// CG_EmptyUnused_275980 (00275980)
void CG_EmptyUnused_275980(X86Context& c) {
    return Ret(c);
}

// CG_EmptyUnused_275990 (00275990)
void CG_EmptyUnused_275990(X86Context& c) {
    return Ret(c);
}

// CG_EmptyUnused_2759B0 (002759B0)
void CG_EmptyUnused_2759B0(X86Context& c) {
    return Ret(c);
}

// CG_EmptyUnused_2759E0 (002759E0)
void CG_EmptyUnused_2759E0(X86Context& c) {
    return Ret(c);
}

// CG_EmptyUnused_2759F0 (002759F0)
void CG_EmptyUnused_2759F0(X86Context& c) {
    return Ret(c);
}

// CG_EmptyUnused_275D70 (00275D70)
void CG_EmptyUnused_275D70(X86Context& c) {
    return Ret(c);
}

// CG_EmptyUnused_275D80 (00275D80)
void CG_EmptyUnused_275D80(X86Context& c) {
    return Ret(c);
}

// CG_EmptyUnused_275D90 (00275D90)
void CG_EmptyUnused_275D90(X86Context& c) {
    return Ret(c);
}

// CG_EmptyUnused_275DA0 (00275DA0)
void CG_EmptyUnused_275DA0(X86Context& c) {
    return Ret(c);
}

// CG_EmptyUnused_275E00 (00275E00)
void CG_EmptyUnused_275E00(X86Context& c) {
    return Ret(c);
}

// CG_EmptyUnused_275E10 (00275E10)
void CG_EmptyUnused_275E10(X86Context& c) {
    return Ret(c);
}

// CG_EmptyUnused_275E20 (00275E20)
void CG_EmptyUnused_275E20(X86Context& c) {
    return Ret(c);
}

// CG_EmptyUnused_275E30 (00275E30)
void CG_EmptyUnused_275E30(X86Context& c) {
    return Ret(c);
}

// CG_EmptyUnused_275E40 (00275E40)
void CG_EmptyUnused_275E40(X86Context& c) {
    return Ret(c);
}

// CG_EmptyUnused_275EC0 (00275EC0)
void CG_EmptyUnused_275EC0(X86Context& c) {
    return Ret(c);
}

// CG_EmptyUnused_276490 (00276490)
void CG_EmptyUnused_276490(X86Context& c) {
    return Ret(c);
}

// CG_EmptyUnused_2764A0 (002764A0)
void CG_EmptyUnused_2764A0(X86Context& c) {
    return Ret(c);
}

// CG_EmptyUnused_2764B0 (002764B0)
void CG_EmptyUnused_2764B0(X86Context& c) {
    return Ret(c);
}

// CG_EmptyUnused_2765A0 (002765A0)
void CG_EmptyUnused_2765A0(X86Context& c) {
    return Ret(c);
}

// CG_EmptyUnused_2766C0 (002766C0)
void CG_EmptyUnused_2766C0(X86Context& c) {
    return Ret(c);
}

// CG_EmptyUnused_277960 (00277960)
void CG_EmptyUnused_277960(X86Context& c) {
    return Ret(c);
}

// CG_EmptyUnused_279FF0 (00279FF0)
void CG_EmptyUnused_279FF0(X86Context& c) {
    return Ret(c);
}

// CG_EmptyUnused_28BB20 (0028BB20)
void CG_EmptyUnused_28BB20(X86Context& c) {
    return Ret(c);
}

// CG_EmptyUnused_28BB30 (0028BB30)
void CG_EmptyUnused_28BB30(X86Context& c) {
    return Ret(c);
}

// CG_EmptyUnused_28BB40 (0028BB40)
void CG_EmptyUnused_28BB40(X86Context& c) {
    return Ret(c);
}

// Stream_EmptyUnused_28BC40 (0028BC40): an empty function (ret only); nothing in the game's code or data refers to
// it (no caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void Stream_EmptyUnused_28BC40(X86Context& c) {
    return Ret(c);
}

// Stream_EmptyUnused_28BD90 (0028BD90): an empty function (ret only); nothing in the game's code or data refers to
// it (no caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void Stream_EmptyUnused_28BD90(X86Context& c) {
    return Ret(c);
}

// Stream_EmptyUnused_28BE00 (0028BE00): an empty function (ret only); nothing in the game's code or data refers to
// it (no caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void Stream_EmptyUnused_28BE00(X86Context& c) {
    return Ret(c);
}

// Stream_EmptyUnused_28C230 (0028C230): an empty function (ret only); nothing in the game's code or data refers to
// it (no caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void Stream_EmptyUnused_28C230(X86Context& c) {
    return Ret(c);
}

// Cmd_EmptyUnused_28CCE0 (0028CCE0)
void Cmd_EmptyUnused_28CCE0(X86Context& c) {
    return Ret(c);
}

// Stream_EmptyUnused_28D040 (0028D040): an empty function (ret only); nothing in the game's code or data refers to
// it (no caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void Stream_EmptyUnused_28D040(X86Context& c) {
    return Ret(c);
}

// Com_EmptyUnused_292F70 (00292F70)
void Com_EmptyUnused_292F70(X86Context& c) {
    return Ret(c);
}

// Com_EmptyUnused_292F80 (00292F80)
void Com_EmptyUnused_292F80(X86Context& c) {
    return Ret(c);
}

// Com_EmptyUnused_2935C0 (002935C0)
void Com_EmptyUnused_2935C0(X86Context& c) {
    return Ret(c);
}

// Com_EmptyUnused_2935D0 (002935D0)
void Com_EmptyUnused_2935D0(X86Context& c) {
    return Ret(c);
}

// Com_EmptyUnused_2935E0 (002935E0)
void Com_EmptyUnused_2935E0(X86Context& c) {
    return Ret(c);
}

// Com_EmptyUnused_293660 (00293660)
void Com_EmptyUnused_293660(X86Context& c) {
    return Ret(c);
}

// Com_EmptyUnused_293670 (00293670)
void Com_EmptyUnused_293670(X86Context& c) {
    return Ret(c);
}

// Sys_EmptyUnused_293830 (00293830)
void Sys_EmptyUnused_293830(X86Context& c) {
    return Ret(c);
}

// Sys_EmptyUnused_293840 (00293840)
void Sys_EmptyUnused_293840(X86Context& c) {
    return Ret(c);
}

// Com_EmptyUnused_293880 (00293880)
void Com_EmptyUnused_293880(X86Context& c) {
    return Ret(c);
}

// Com_EmptyUnused_2938F1 (002938F1)
void Com_EmptyUnused_2938F1(X86Context& c) {
    return Ret(c);
}

// Com_EmptyUnused_293920 (00293920)
void Com_EmptyUnused_293920(X86Context& c) {
    return Ret(c);
}

// Com_EmptyUnused_293930 (00293930)
void Com_EmptyUnused_293930(X86Context& c) {
    return Ret(c);
}

// Com_EmptyUnused_293940 (00293940)
void Com_EmptyUnused_293940(X86Context& c) {
    return Ret(c);
}

// Com_EmptyUnused_293950 (00293950)
void Com_EmptyUnused_293950(X86Context& c) {
    return Ret(c);
}

// Com_EmptyUnused_293C70 (00293C70)
void Com_EmptyUnused_293C70(X86Context& c) {
    return Ret(c);
}

// FS_EmptyUnused_295EA0 (00295EA0)
void FS_EmptyUnused_295EA0(X86Context& c) {
    return Ret(c);
}

// FS_EmptyUnused_296030 (00296030)
void FS_EmptyUnused_296030(X86Context& c) {
    return Ret(c);
}

// Com_EmptyUnused_296761 (00296761)
void Com_EmptyUnused_296761(X86Context& c) {
    return Ret(c);
}

// FX_EmptyUnused_2A7FB0 (002A7FB0)
void FX_EmptyUnused_2A7FB0(X86Context& c) {
    return Ret(c);
}

// FX_EmptyUnused_2A7FE0 (002A7FE0)
void FX_EmptyUnused_2A7FE0(X86Context& c) {
    return Ret(c);
}

// G_EmptyUnused_2A8090 (002A8090): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void G_EmptyUnused_2A8090(X86Context& c) {
    return Ret(c);
}

// G_EmptyUnused_2A80A0 (002A80A0): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void G_EmptyUnused_2A80A0(X86Context& c) {
    return Ret(c);
}

// Com_EmptyUnused_2A81C0 (002A81C0)
void Com_EmptyUnused_2A81C0(X86Context& c) {
    return Ret(c);
}

// Com_EmptyUnused_2A81D0 (002A81D0)
void Com_EmptyUnused_2A81D0(X86Context& c) {
    return Ret(c);
}

// Com_EmptyUnused_2A81F0 (002A81F0)
void Com_EmptyUnused_2A81F0(X86Context& c) {
    return Ret(c);
}

// G_EmptyUnused_2A8280 (002A8280): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void G_EmptyUnused_2A8280(X86Context& c) {
    return Ret(c);
}

// Com_EmptyUnused_2A83B0 (002A83B0)
void Com_EmptyUnused_2A83B0(X86Context& c) {
    return Ret(c);
}

// Com_EmptyUnused_2A83C0 (002A83C0)
void Com_EmptyUnused_2A83C0(X86Context& c) {
    return Ret(c);
}

// Com_EmptyUnused_2A83D0 (002A83D0)
void Com_EmptyUnused_2A83D0(X86Context& c) {
    return Ret(c);
}

// Com_EmptyUnused_2A83F0 (002A83F0)
void Com_EmptyUnused_2A83F0(X86Context& c) {
    return Ret(c);
}

// Com_EmptyUnused_2A8400 (002A8400)
void Com_EmptyUnused_2A8400(X86Context& c) {
    return Ret(c);
}

// VM_EmptyUnused_2A85A0 (002A85A0)
void VM_EmptyUnused_2A85A0(X86Context& c) {
    return Ret(c);
}

// VM_EmptyUnused_2A85B0 (002A85B0)
void VM_EmptyUnused_2A85B0(X86Context& c) {
    return Ret(c);
}

// SV_EmptyUnused_2A87D0 (002A87D0)
void SV_EmptyUnused_2A87D0(X86Context& c) {
    return Ret(c);
}

// SV_EmptyUnused_2A8830 (002A8830)
void SV_EmptyUnused_2A8830(X86Context& c) {
    return Ret(c);
}

// Com_EmptyUnused_2A8DA0 (002A8DA0)
void Com_EmptyUnused_2A8DA0(X86Context& c) {
    return Ret(c);
}

// Com_EmptyUnused_2A8DB0 (002A8DB0)
void Com_EmptyUnused_2A8DB0(X86Context& c) {
    return Ret(c);
}

// Com_EmptyUnused_2A8DC0 (002A8DC0)
void Com_EmptyUnused_2A8DC0(X86Context& c) {
    return Ret(c);
}

// Q_EmptyUnused_2A9480 (002A9480): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void Q_EmptyUnused_2A9480(X86Context& c) {
    return Ret(c);
}

// Com_EmptyUnused_2AA150 (002AA150)
void Com_EmptyUnused_2AA150(X86Context& c) {
    return Ret(c);
}

// Msg_EmptyUnused_2AA840 (002AA840)
void Msg_EmptyUnused_2AA840(X86Context& c) {
    return Ret(c);
}

// Msg_EmptyUnused_2AA850 (002AA850)
void Msg_EmptyUnused_2AA850(X86Context& c) {
    return Ret(c);
}

// Msg_EmptyUnused_2AA860 (002AA860)
void Msg_EmptyUnused_2AA860(X86Context& c) {
    return Ret(c);
}

// CM_EmptyUnused_2AB0A0 (002AB0A0)
void CM_EmptyUnused_2AB0A0(X86Context& c) {
    return Ret(c);
}

// CL_EmptyUnused_2AB3A0 (002AB3A0)
void CL_EmptyUnused_2AB3A0(X86Context& c) {
    return Ret(c);
}

// CL_EmptyUnused_2AB3D0 (002AB3D0)
void CL_EmptyUnused_2AB3D0(X86Context& c) {
    return Ret(c);
}

// CL_EmptyUnused_2AB3E0 (002AB3E0)
void CL_EmptyUnused_2AB3E0(X86Context& c) {
    return Ret(c);
}

// SCR_EmptyUnused_2AB4F0 (002AB4F0)
void SCR_EmptyUnused_2AB4F0(X86Context& c) {
    return Ret(c);
}

// CL_EmptyUnused_2AB540 (002AB540)
void CL_EmptyUnused_2AB540(X86Context& c) {
    return Ret(c);
}

// CL_EmptyUnused_2AB550 (002AB550)
void CL_EmptyUnused_2AB550(X86Context& c) {
    return Ret(c);
}

// CL_EmptyUnused_2AB700 (002AB700)
void CL_EmptyUnused_2AB700(X86Context& c) {
    return Ret(c);
}

// CL_EmptyUnused_2AB790 (002AB790)
void CL_EmptyUnused_2AB790(X86Context& c) {
    return Ret(c);
}

// UI_EmptyUnused_2AB950 (002AB950)
void UI_EmptyUnused_2AB950(X86Context& c) {
    return Ret(c);
}

// CL_EmptyUnused_2ABAD0 (002ABAD0)
void CL_EmptyUnused_2ABAD0(X86Context& c) {
    return Ret(c);
}

// CL_EmptyUnused_2ABAE0 (002ABAE0)
void CL_EmptyUnused_2ABAE0(X86Context& c) {
    return Ret(c);
}

// UI_EmptyUnused_2AC400 (002AC400)
void UI_EmptyUnused_2AC400(X86Context& c) {
    return Ret(c);
}

// UI_EmptyUnused_2AC410 (002AC410)
void UI_EmptyUnused_2AC410(X86Context& c) {
    return Ret(c);
}

// Com_EmptyUnused_2AC440 (002AC440)
void Com_EmptyUnused_2AC440(X86Context& c) {
    return Ret(c);
}

// CG_EmptyUnused_2AD870 (002AD870)
void CG_EmptyUnused_2AD870(X86Context& c) {
    return Ret(c);
}

// CG_EmptyUnused_2AD880 (002AD880)
void CG_EmptyUnused_2AD880(X86Context& c) {
    return Ret(c);
}

// CG_EmptyUnused_2AD890 (002AD890)
void CG_EmptyUnused_2AD890(X86Context& c) {
    return Ret(c);
}

// Snd_EmptyUnused_2AD8F0 (002AD8F0)
void Snd_EmptyUnused_2AD8F0(X86Context& c) {
    return Ret(c);
}

// G_EmptyUnused_2AF660 (002AF660): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void G_EmptyUnused_2AF660(X86Context& c) {
    return Ret(c);
}

// G_EmptyUnused_2AF690 (002AF690): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void G_EmptyUnused_2AF690(X86Context& c) {
    return Ret(c);
}

// G_EmptyUnused_2C0033 (002C0033): an empty function (ret only); nothing in the game's code or data refers to it (no
// caller, no table entry), so its role cannot be told: named by its module (from the functions around it) and
// address
void G_EmptyUnused_2C0033(X86Context& c) {
    return Ret(c);
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00220D90) { decomp::Live_EmptyUnused_220D90(ctx); }
DECOMP_FUNC(00220DA0) { decomp::Live_EmptyUnused_220DA0(ctx); }
DECOMP_FUNC(00220DB0) { decomp::Live_EmptyUnused_220DB0(ctx); }
DECOMP_FUNC(00220F20) { decomp::Live_EmptyUnused_220F20(ctx); }
DECOMP_FUNC(00220F30) { decomp::Live_EmptyUnused_220F30(ctx); }
DECOMP_FUNC(00220F60) { decomp::Live_EmptyUnused_220F60(ctx); }
DECOMP_FUNC(00221170) { decomp::Pad_EmptyUnused_221170(ctx); }
DECOMP_FUNC(00221180) { decomp::Pad_EmptyUnused_221180(ctx); }
DECOMP_FUNC(002211A0) { decomp::Live_EmptyUnused_2211A0(ctx); }
DECOMP_FUNC(002211C0) { decomp::Live_EmptyUnused_2211C0(ctx); }
DECOMP_FUNC(002211D0) { decomp::Live_EmptyUnused_2211D0(ctx); }
DECOMP_FUNC(002211F0) { decomp::Live_EmptyUnused_2211F0(ctx); }
DECOMP_FUNC(00221210) { decomp::Live_EmptyUnused_221210(ctx); }
DECOMP_FUNC(00221220) { decomp::Live_EmptyUnused_221220(ctx); }
DECOMP_FUNC(00221280) { decomp::Live_EmptyUnused_221280(ctx); }
DECOMP_FUNC(00222140) { decomp::Live_EmptyUnused_222140(ctx); }
DECOMP_FUNC(00224EA0) { decomp::Vehicle_EmptyUnused_224EA0(ctx); }
DECOMP_FUNC(00224F70) { decomp::Vehicle_EmptyUnused_224F70(ctx); }
DECOMP_FUNC(00224F80) { decomp::Vehicle_EmptyUnused_224F80(ctx); }
DECOMP_FUNC(00224F90) { decomp::Vehicle_EmptyUnused_224F90(ctx); }
DECOMP_FUNC(002250C0) { decomp::Phys_EmptyUnused_2250C0(ctx); }
DECOMP_FUNC(00225360) { decomp::Ragdoll_EmptyUnused_225360(ctx); }
DECOMP_FUNC(00225410) { decomp::Ragdoll_EmptyUnused_225410(ctx); }
DECOMP_FUNC(002259C0) { decomp::Phys_EmptyUnused_2259C0(ctx); }
DECOMP_FUNC(002349D0) { decomp::R_EmptyUnused_2349D0(ctx); }
DECOMP_FUNC(002349E0) { decomp::R_EmptyUnused_2349E0(ctx); }
DECOMP_FUNC(002349F0) { decomp::R_EmptyUnused_2349F0(ctx); }
DECOMP_FUNC(00234AC0) { decomp::Com_EmptyUnused_234AC0(ctx); }
DECOMP_FUNC(00234BB0) { decomp::FX_EmptyUnused_234BB0(ctx); }
DECOMP_FUNC(00234CA0) { decomp::R_EmptyUnused_234CA0(ctx); }
DECOMP_FUNC(00234CB0) { decomp::R_EmptyUnused_234CB0(ctx); }
DECOMP_FUNC(00235A30) { decomp::R_EmptyUnused_235A30(ctx); }
DECOMP_FUNC(00235A40) { decomp::R_EmptyUnused_235A40(ctx); }
DECOMP_FUNC(00235A50) { decomp::R_EmptyUnused_235A50(ctx); }
DECOMP_FUNC(00235A60) { decomp::R_EmptyUnused_235A60(ctx); }
DECOMP_FUNC(00235AC0) { decomp::R_EmptyUnused_235AC0(ctx); }
DECOMP_FUNC(00235BF0) { decomp::GLimp_EmptyUnused_235BF0(ctx); }
DECOMP_FUNC(00235C00) { decomp::GLimp_EmptyUnused_235C00(ctx); }
DECOMP_FUNC(00235C10) { decomp::GLimp_EmptyUnused_235C10(ctx); }
DECOMP_FUNC(00235C70) { decomp::R_EmptyUnused_235C70(ctx); }
DECOMP_FUNC(00235C80) { decomp::R_EmptyUnused_235C80(ctx); }
DECOMP_FUNC(00235C90) { decomp::R_EmptyUnused_235C90(ctx); }
DECOMP_FUNC(00235CA0) { decomp::R_EmptyUnused_235CA0(ctx); }
DECOMP_FUNC(00235CB0) { decomp::R_EmptyUnused_235CB0(ctx); }
DECOMP_FUNC(00235D20) { decomp::R_EmptyUnused_235D20(ctx); }
DECOMP_FUNC(00235D30) { decomp::R_EmptyUnused_235D30(ctx); }
DECOMP_FUNC(00235F80) { decomp::R_EmptyUnused_235F80(ctx); }
DECOMP_FUNC(00235F90) { decomp::R_EmptyUnused_235F90(ctx); }
DECOMP_FUNC(00235FA0) { decomp::R_EmptyUnused_235FA0(ctx); }
DECOMP_FUNC(00235FB0) { decomp::R_EmptyUnused_235FB0(ctx); }
DECOMP_FUNC(00235FC0) { decomp::R_EmptyUnused_235FC0(ctx); }
DECOMP_FUNC(00236210) { decomp::R_EmptyUnused_236210(ctx); }
DECOMP_FUNC(00236220) { decomp::R_EmptyUnused_236220(ctx); }
DECOMP_FUNC(00236260) { decomp::R_EmptyUnused_236260(ctx); }
DECOMP_FUNC(002363D0) { decomp::R_EmptyUnused_2363D0(ctx); }
DECOMP_FUNC(002364D0) { decomp::R_EmptyUnused_2364D0(ctx); }
DECOMP_FUNC(002364E0) { decomp::R_EmptyUnused_2364E0(ctx); }
DECOMP_FUNC(002364F0) { decomp::R_EmptyUnused_2364F0(ctx); }
DECOMP_FUNC(00236520) { decomp::R_EmptyUnused_236520(ctx); }
DECOMP_FUNC(00236530) { decomp::R_EmptyUnused_236530(ctx); }
DECOMP_FUNC(00236540) { decomp::R_EmptyUnused_236540(ctx); }
DECOMP_FUNC(002366D0) { decomp::R_EmptyUnused_2366D0(ctx); }
DECOMP_FUNC(002366E0) { decomp::R_EmptyUnused_2366E0(ctx); }
DECOMP_FUNC(002366F0) { decomp::R_EmptyUnused_2366F0(ctx); }
DECOMP_FUNC(00236700) { decomp::R_EmptyUnused_236700(ctx); }
DECOMP_FUNC(00236710) { decomp::R_EmptyUnused_236710(ctx); }
DECOMP_FUNC(00236720) { decomp::R_EmptyUnused_236720(ctx); }
DECOMP_FUNC(00236730) { decomp::R_EmptyUnused_236730(ctx); }
DECOMP_FUNC(00236740) { decomp::R_EmptyUnused_236740(ctx); }
DECOMP_FUNC(00236750) { decomp::R_EmptyUnused_236750(ctx); }
DECOMP_FUNC(00236760) { decomp::R_EmptyUnused_236760(ctx); }
DECOMP_FUNC(00236770) { decomp::R_EmptyUnused_236770(ctx); }
DECOMP_FUNC(00236780) { decomp::R_EmptyUnused_236780(ctx); }
DECOMP_FUNC(00236790) { decomp::R_EmptyUnused_236790(ctx); }
DECOMP_FUNC(002367A0) { decomp::R_EmptyUnused_2367A0(ctx); }
DECOMP_FUNC(002367B0) { decomp::R_EmptyUnused_2367B0(ctx); }
DECOMP_FUNC(002367C0) { decomp::R_EmptyUnused_2367C0(ctx); }
DECOMP_FUNC(00236820) { decomp::R_EmptyUnused_236820(ctx); }
DECOMP_FUNC(00236830) { decomp::R_EmptyUnused_236830(ctx); }
DECOMP_FUNC(00236840) { decomp::R_EmptyUnused_236840(ctx); }
DECOMP_FUNC(00236850) { decomp::R_EmptyUnused_236850(ctx); }
DECOMP_FUNC(00237CC0) { decomp::R_EmptyUnused_237CC0(ctx); }
DECOMP_FUNC(00238530) { decomp::FX_EmptyUnused_238530(ctx); }
DECOMP_FUNC(0023A1A0) { decomp::R_EmptyUnused_23A1A0(ctx); }
DECOMP_FUNC(00247B10) { decomp::R_EmptyUnused_247B10(ctx); }
DECOMP_FUNC(00247B20) { decomp::R_EmptyUnused_247B20(ctx); }
DECOMP_FUNC(00247BB0) { decomp::FX_EmptyUnused_247BB0(ctx); }
DECOMP_FUNC(002481C0) { decomp::G_EmptyUnused_2481C0(ctx); }
DECOMP_FUNC(002483B0) { decomp::R_EmptyUnused_2483B0(ctx); }
DECOMP_FUNC(002483C0) { decomp::R_EmptyUnused_2483C0(ctx); }
DECOMP_FUNC(002483D0) { decomp::R_EmptyUnused_2483D0(ctx); }
DECOMP_FUNC(002483E0) { decomp::R_EmptyUnused_2483E0(ctx); }
DECOMP_FUNC(002483F0) { decomp::R_EmptyUnused_2483F0(ctx); }
DECOMP_FUNC(00248400) { decomp::R_EmptyUnused_248400(ctx); }
DECOMP_FUNC(00248420) { decomp::G_EmptyUnused_248420(ctx); }
DECOMP_FUNC(00248430) { decomp::G_EmptyUnused_248430(ctx); }
DECOMP_FUNC(00248440) { decomp::G_EmptyUnused_248440(ctx); }
DECOMP_FUNC(00248560) { decomp::R_EmptyUnused_248560(ctx); }
DECOMP_FUNC(00248820) { decomp::Vehicle_EmptyUnused_248820(ctx); }
DECOMP_FUNC(00248880) { decomp::Q_EmptyUnused_248880(ctx); }
DECOMP_FUNC(00248890) { decomp::Q_EmptyUnused_248890(ctx); }
DECOMP_FUNC(002488A0) { decomp::Q_EmptyUnused_2488A0(ctx); }
DECOMP_FUNC(002488B0) { decomp::Q_EmptyUnused_2488B0(ctx); }
DECOMP_FUNC(00248B20) { decomp::G_EmptyUnused_248B20(ctx); }
DECOMP_FUNC(00248B30) { decomp::G_EmptyUnused_248B30(ctx); }
DECOMP_FUNC(00248BC0) { decomp::G_EmptyUnused_248BC0(ctx); }
DECOMP_FUNC(00248BD0) { decomp::G_EmptyUnused_248BD0(ctx); }
DECOMP_FUNC(00248BE0) { decomp::G_EmptyUnused_248BE0(ctx); }
DECOMP_FUNC(00248BF0) { decomp::G_EmptyUnused_248BF0(ctx); }
DECOMP_FUNC(00248C00) { decomp::G_EmptyUnused_248C00(ctx); }
DECOMP_FUNC(00248C20) { decomp::Cmd_EmptyUnused_248C20(ctx); }
DECOMP_FUNC(00248E70) { decomp::G_EmptyUnused_248E70(ctx); }
DECOMP_FUNC(00248E80) { decomp::G_EmptyUnused_248E80(ctx); }
DECOMP_FUNC(00248E90) { decomp::G_EmptyUnused_248E90(ctx); }
DECOMP_FUNC(00248ED0) { decomp::Vehicle_EmptyUnused_248ED0(ctx); }
DECOMP_FUNC(00248F50) { decomp::Vehicle_EmptyUnused_248F50(ctx); }
DECOMP_FUNC(00248F60) { decomp::Vehicle_EmptyUnused_248F60(ctx); }
DECOMP_FUNC(0024A040) { decomp::G_EmptyUnused_24A040(ctx); }
DECOMP_FUNC(0024B8F0) { decomp::G_EmptyUnused_24B8F0(ctx); }
DECOMP_FUNC(0024BEB0) { decomp::Vehicle_EmptyUnused_24BEB0(ctx); }
DECOMP_FUNC(00275780) { decomp::CG_EmptyUnused_275780(ctx); }
DECOMP_FUNC(00275880) { decomp::CG_EmptyUnused_275880(ctx); }
DECOMP_FUNC(00275890) { decomp::CG_EmptyUnused_275890(ctx); }
DECOMP_FUNC(00275910) { decomp::CG_EmptyUnused_275910(ctx); }
DECOMP_FUNC(00275920) { decomp::CG_EmptyUnused_275920(ctx); }
DECOMP_FUNC(00275930) { decomp::CG_EmptyUnused_275930(ctx); }
DECOMP_FUNC(00275940) { decomp::CG_EmptyUnused_275940(ctx); }
DECOMP_FUNC(00275980) { decomp::CG_EmptyUnused_275980(ctx); }
DECOMP_FUNC(00275990) { decomp::CG_EmptyUnused_275990(ctx); }
DECOMP_FUNC(002759B0) { decomp::CG_EmptyUnused_2759B0(ctx); }
DECOMP_FUNC(002759E0) { decomp::CG_EmptyUnused_2759E0(ctx); }
DECOMP_FUNC(002759F0) { decomp::CG_EmptyUnused_2759F0(ctx); }
DECOMP_FUNC(00275D70) { decomp::CG_EmptyUnused_275D70(ctx); }
DECOMP_FUNC(00275D80) { decomp::CG_EmptyUnused_275D80(ctx); }
DECOMP_FUNC(00275D90) { decomp::CG_EmptyUnused_275D90(ctx); }
DECOMP_FUNC(00275DA0) { decomp::CG_EmptyUnused_275DA0(ctx); }
DECOMP_FUNC(00275E00) { decomp::CG_EmptyUnused_275E00(ctx); }
DECOMP_FUNC(00275E10) { decomp::CG_EmptyUnused_275E10(ctx); }
DECOMP_FUNC(00275E20) { decomp::CG_EmptyUnused_275E20(ctx); }
DECOMP_FUNC(00275E30) { decomp::CG_EmptyUnused_275E30(ctx); }
DECOMP_FUNC(00275E40) { decomp::CG_EmptyUnused_275E40(ctx); }
DECOMP_FUNC(00275EC0) { decomp::CG_EmptyUnused_275EC0(ctx); }
DECOMP_FUNC(00276490) { decomp::CG_EmptyUnused_276490(ctx); }
DECOMP_FUNC(002764A0) { decomp::CG_EmptyUnused_2764A0(ctx); }
DECOMP_FUNC(002764B0) { decomp::CG_EmptyUnused_2764B0(ctx); }
DECOMP_FUNC(002765A0) { decomp::CG_EmptyUnused_2765A0(ctx); }
DECOMP_FUNC(002766C0) { decomp::CG_EmptyUnused_2766C0(ctx); }
DECOMP_FUNC(00277960) { decomp::CG_EmptyUnused_277960(ctx); }
DECOMP_FUNC(00279FF0) { decomp::CG_EmptyUnused_279FF0(ctx); }
DECOMP_FUNC(0028BB20) { decomp::CG_EmptyUnused_28BB20(ctx); }
DECOMP_FUNC(0028BB30) { decomp::CG_EmptyUnused_28BB30(ctx); }
DECOMP_FUNC(0028BB40) { decomp::CG_EmptyUnused_28BB40(ctx); }
DECOMP_FUNC(0028BC40) { decomp::Stream_EmptyUnused_28BC40(ctx); }
DECOMP_FUNC(0028BD90) { decomp::Stream_EmptyUnused_28BD90(ctx); }
DECOMP_FUNC(0028BE00) { decomp::Stream_EmptyUnused_28BE00(ctx); }
DECOMP_FUNC(0028C230) { decomp::Stream_EmptyUnused_28C230(ctx); }
DECOMP_FUNC(0028CCE0) { decomp::Cmd_EmptyUnused_28CCE0(ctx); }
DECOMP_FUNC(0028D040) { decomp::Stream_EmptyUnused_28D040(ctx); }
DECOMP_FUNC(00292F70) { decomp::Com_EmptyUnused_292F70(ctx); }
DECOMP_FUNC(00292F80) { decomp::Com_EmptyUnused_292F80(ctx); }
DECOMP_FUNC(002935C0) { decomp::Com_EmptyUnused_2935C0(ctx); }
DECOMP_FUNC(002935D0) { decomp::Com_EmptyUnused_2935D0(ctx); }
DECOMP_FUNC(002935E0) { decomp::Com_EmptyUnused_2935E0(ctx); }
DECOMP_FUNC(00293660) { decomp::Com_EmptyUnused_293660(ctx); }
DECOMP_FUNC(00293670) { decomp::Com_EmptyUnused_293670(ctx); }
DECOMP_FUNC(00293830) { decomp::Sys_EmptyUnused_293830(ctx); }
DECOMP_FUNC(00293840) { decomp::Sys_EmptyUnused_293840(ctx); }
DECOMP_FUNC(00293880) { decomp::Com_EmptyUnused_293880(ctx); }
DECOMP_FUNC(002938F1) { decomp::Com_EmptyUnused_2938F1(ctx); }
DECOMP_FUNC(00293920) { decomp::Com_EmptyUnused_293920(ctx); }
DECOMP_FUNC(00293930) { decomp::Com_EmptyUnused_293930(ctx); }
DECOMP_FUNC(00293940) { decomp::Com_EmptyUnused_293940(ctx); }
DECOMP_FUNC(00293950) { decomp::Com_EmptyUnused_293950(ctx); }
DECOMP_FUNC(00293C70) { decomp::Com_EmptyUnused_293C70(ctx); }
DECOMP_FUNC(00295EA0) { decomp::FS_EmptyUnused_295EA0(ctx); }
DECOMP_FUNC(00296030) { decomp::FS_EmptyUnused_296030(ctx); }
DECOMP_FUNC(00296761) { decomp::Com_EmptyUnused_296761(ctx); }
DECOMP_FUNC(002A7FB0) { decomp::FX_EmptyUnused_2A7FB0(ctx); }
DECOMP_FUNC(002A7FE0) { decomp::FX_EmptyUnused_2A7FE0(ctx); }
DECOMP_FUNC(002A8090) { decomp::G_EmptyUnused_2A8090(ctx); }
DECOMP_FUNC(002A80A0) { decomp::G_EmptyUnused_2A80A0(ctx); }
DECOMP_FUNC(002A81C0) { decomp::Com_EmptyUnused_2A81C0(ctx); }
DECOMP_FUNC(002A81D0) { decomp::Com_EmptyUnused_2A81D0(ctx); }
DECOMP_FUNC(002A81F0) { decomp::Com_EmptyUnused_2A81F0(ctx); }
DECOMP_FUNC(002A8280) { decomp::G_EmptyUnused_2A8280(ctx); }
DECOMP_FUNC(002A83B0) { decomp::Com_EmptyUnused_2A83B0(ctx); }
DECOMP_FUNC(002A83C0) { decomp::Com_EmptyUnused_2A83C0(ctx); }
DECOMP_FUNC(002A83D0) { decomp::Com_EmptyUnused_2A83D0(ctx); }
DECOMP_FUNC(002A83F0) { decomp::Com_EmptyUnused_2A83F0(ctx); }
DECOMP_FUNC(002A8400) { decomp::Com_EmptyUnused_2A8400(ctx); }
DECOMP_FUNC(002A85A0) { decomp::VM_EmptyUnused_2A85A0(ctx); }
DECOMP_FUNC(002A85B0) { decomp::VM_EmptyUnused_2A85B0(ctx); }
DECOMP_FUNC(002A87D0) { decomp::SV_EmptyUnused_2A87D0(ctx); }
DECOMP_FUNC(002A8830) { decomp::SV_EmptyUnused_2A8830(ctx); }
DECOMP_FUNC(002A8DA0) { decomp::Com_EmptyUnused_2A8DA0(ctx); }
DECOMP_FUNC(002A8DB0) { decomp::Com_EmptyUnused_2A8DB0(ctx); }
DECOMP_FUNC(002A8DC0) { decomp::Com_EmptyUnused_2A8DC0(ctx); }
DECOMP_FUNC(002A9480) { decomp::Q_EmptyUnused_2A9480(ctx); }
DECOMP_FUNC(002AA150) { decomp::Com_EmptyUnused_2AA150(ctx); }
DECOMP_FUNC(002AA840) { decomp::Msg_EmptyUnused_2AA840(ctx); }
DECOMP_FUNC(002AA850) { decomp::Msg_EmptyUnused_2AA850(ctx); }
DECOMP_FUNC(002AA860) { decomp::Msg_EmptyUnused_2AA860(ctx); }
DECOMP_FUNC(002AB0A0) { decomp::CM_EmptyUnused_2AB0A0(ctx); }
DECOMP_FUNC(002AB3A0) { decomp::CL_EmptyUnused_2AB3A0(ctx); }
DECOMP_FUNC(002AB3D0) { decomp::CL_EmptyUnused_2AB3D0(ctx); }
DECOMP_FUNC(002AB3E0) { decomp::CL_EmptyUnused_2AB3E0(ctx); }
DECOMP_FUNC(002AB4F0) { decomp::SCR_EmptyUnused_2AB4F0(ctx); }
DECOMP_FUNC(002AB540) { decomp::CL_EmptyUnused_2AB540(ctx); }
DECOMP_FUNC(002AB550) { decomp::CL_EmptyUnused_2AB550(ctx); }
DECOMP_FUNC(002AB700) { decomp::CL_EmptyUnused_2AB700(ctx); }
DECOMP_FUNC(002AB790) { decomp::CL_EmptyUnused_2AB790(ctx); }
DECOMP_FUNC(002AB950) { decomp::UI_EmptyUnused_2AB950(ctx); }
DECOMP_FUNC(002ABAD0) { decomp::CL_EmptyUnused_2ABAD0(ctx); }
DECOMP_FUNC(002ABAE0) { decomp::CL_EmptyUnused_2ABAE0(ctx); }
DECOMP_FUNC(002AC400) { decomp::UI_EmptyUnused_2AC400(ctx); }
DECOMP_FUNC(002AC410) { decomp::UI_EmptyUnused_2AC410(ctx); }
DECOMP_FUNC(002AC440) { decomp::Com_EmptyUnused_2AC440(ctx); }
DECOMP_FUNC(002AD870) { decomp::CG_EmptyUnused_2AD870(ctx); }
DECOMP_FUNC(002AD880) { decomp::CG_EmptyUnused_2AD880(ctx); }
DECOMP_FUNC(002AD890) { decomp::CG_EmptyUnused_2AD890(ctx); }
DECOMP_FUNC(002AD8F0) { decomp::Snd_EmptyUnused_2AD8F0(ctx); }
DECOMP_FUNC(002AF660) { decomp::G_EmptyUnused_2AF660(ctx); }
DECOMP_FUNC(002AF690) { decomp::G_EmptyUnused_2AF690(ctx); }
DECOMP_FUNC(002C0033) { decomp::G_EmptyUnused_2C0033(ctx); }
