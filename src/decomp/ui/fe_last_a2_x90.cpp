// ui/fe_last: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// st(i) of the x87 stack
inline double& ST(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }

// Crt_SqrtSlow (0033AD11): the C library's sqrt after its argument check: the zero flag at entry says that the argument is infinite or a NaN
void Crt_SqrtSlow(X86Context& c) {
    goto loc_0033AD11;
loc_001F6C76:
    if (uint32_t(R16(c.esp)) != 0x27Fu) {  // 001F6C7C jz 0x001F6C81
        { uint32_t ea = (uint32_t)(c.esp); c.fcw = kernel::G<uint16_t>(ea); }  // 001F6C7E fldcw word ptr [esp]
    }
    c.edx = Pop(c);  // 001F6C81 pop edx
    return Ret(c);  // 001F6C82 ret
loc_001F6C83:
    SetLow16(c.eax, uint32_t(R16(c.esp)));  // 001F6C83 mov ax, word ptr [esp]
    if ((c.eax & 0xFFFF) == 0x27Fu) goto loc_001F6CAB;  // 001F6C8B jz 0x001F6CAB
    SetLow16(c.eax, (c.eax & 0xFFFF) & 0x20u);  // 001F6C8D and ax, 0x20
    if ((c.eax & 0xFFFF) == 0) goto loc_001F6CA8;  // 001F6C91 jz 0x001F6CA8
    { c.eax = (c.eax & 0xFFFF0000u) | x87_status(c); }  // 001F6C94 fnstsw ax
    SetLow16(c.eax, (c.eax & 0xFFFF) & 0x20u);  // 001F6C96 and ax, 0x20
    if ((c.eax & 0xFFFF) == 0) goto loc_001F6CA8;  // 001F6C9A jz 0x001F6CA8
    c.eax = 0x8u;  // 001F6C9C mov eax, 0x08
    CallAt(c, 0x001F6B9B, 0x001F6CA6);  // 001F6CA1 call 0x001F6B9B
    c.edx = Pop(c);  // 001F6CA6 pop edx
    return Ret(c);  // 001F6CA7 ret
loc_001F6CA8:
    { uint32_t ea = (uint32_t)(c.esp); c.fcw = kernel::G<uint16_t>(ea); }  // 001F6CA8 fldcw word ptr [esp]
loc_001F6CAB:
    c.edx = Pop(c);  // 001F6CAB pop edx
    return Ret(c);  // 001F6CAC ret
loc_0033AD11:
    Push(c, c.edx);  // 0033AD11 push edx
    { uint32_t ea = (uint32_t)(c.esp); kernel::G<uint16_t>(ea) = c.fcw; }  // 0033AD13 fnstcw word ptr [esp]
    c.eax = R32(c.esp + 0xCu);  // 0033AD16 mov eax, [esp+0x0C]
    if (c.zf) goto loc_0033AD6D;  // jz 0x0033AD6D, the caller's flag
    if (uint32_t(R16(c.esp)) != 0x27Fu) {  // 0033AD22 jz 0x0033AD29
        CallAt(c, 0x001F6BED, 0x0033AD29);  // 0033AD24 call 0x001F6BED
    }
    if ((c.eax & 0x80000000u) != 0) goto loc_0033AD4F;  // 0033AD2E jnz 0x0033AD4F
    { ST(c, 0) = x87_prec(c, std::sqrt(ST(c, 0))); }  // 0033AD30 fsqrt
loc_0033AD32:
    if (R32(0x926A4Cu) != 0x0u) goto loc_001F6C76;  // 0033AD39 jnz 0x001F6C76
    c.edx = 0x5u;  // 0033AD3F mov edx, 0x05
    c.ecx = 0x8FF47Cu;  // 0033AD44 lea ecx, [0x008FF47C]
    goto loc_001F6C83;  // 0033AD4A jmp 0x001F6C83
loc_0033AD4F:
    if ((c.eax & 0x7FF00000u) != 0) goto loc_0033AD82;  // 0033AD54 jnz 0x0033AD82
    if ((c.eax & 0xFFFFFu) != 0) goto loc_0033AD82;  // 0033AD5B jnz 0x0033AD82
    if (R32(c.esp + 0x8u) != 0x0u) goto loc_0033AD82;  // 0033AD62 jnz 0x0033AD82
    goto loc_0033AD32;  // 0033AD64 jmp 0x0033AD32
loc_0033AD66:
    CallAt(c, 0x001F6C04, 0x0033AD6B);  // 0033AD66 call 0x001F6C04
    goto loc_0033AD8F;  // 0033AD6B jmp 0x0033AD8F
loc_0033AD6D:
    if ((c.eax & 0xFFFFFu) != 0) goto loc_0033AD66;  // 0033AD72 jnz 0x0033AD66
    if (R32(c.esp + 0x8u) != 0x0u) goto loc_0033AD66;  // 0033AD79 jnz 0x0033AD66
    c.eax = c.eax & 0x80000000u;  // 0033AD7B and eax, 0x80000000
    if (c.eax == 0) goto loc_0033AD32;  // 0033AD80 jz 0x0033AD32
loc_0033AD82:
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0033AD82 fstp st0
    x87_push(c, x87_load80(kernel::g_base + 0x8D19ACu));  // fld tbyte ptr [0x8D19AC]
    c.eax = 0x1u;  // 0033AD8A mov eax, 0x01
loc_0033AD8F:
    if (R32(0x926A4Cu) != 0x0u) goto loc_001F6C76;  // 0033AD96 jnz 0x001F6C76
    c.edx = 0x5u;  // 0033AD9C mov edx, 0x05
    c.ecx = 0x8FF47Cu;  // 0033ADA1 lea ecx, [0x008FF47C]
    CallAt(c, 0x001F6B9B, 0x0033ADAC);  // 0033ADA7 call 0x001F6B9B
    c.edx = Pop(c);  // 0033ADAC pop edx
    return Ret(c);  // 0033ADAD ret
}

// Crt_CosSlow (0033ADCD): the C library's cos after its argument check: the zero flag at entry says that the argument is infinite or a NaN
void Crt_CosSlow(X86Context& c) {
    goto loc_0033ADCD;
loc_001F6C76:
    if (uint32_t(R16(c.esp)) != 0x27Fu) {  // 001F6C7C jz 0x001F6C81
        { uint32_t ea = (uint32_t)(c.esp); c.fcw = kernel::G<uint16_t>(ea); }  // 001F6C7E fldcw word ptr [esp]
    }
    c.edx = Pop(c);  // 001F6C81 pop edx
    return Ret(c);  // 001F6C82 ret
loc_001F6C83:
    SetLow16(c.eax, uint32_t(R16(c.esp)));  // 001F6C83 mov ax, word ptr [esp]
    if ((c.eax & 0xFFFF) == 0x27Fu) goto loc_001F6CAB;  // 001F6C8B jz 0x001F6CAB
    SetLow16(c.eax, (c.eax & 0xFFFF) & 0x20u);  // 001F6C8D and ax, 0x20
    if ((c.eax & 0xFFFF) == 0) goto loc_001F6CA8;  // 001F6C91 jz 0x001F6CA8
    { c.eax = (c.eax & 0xFFFF0000u) | x87_status(c); }  // 001F6C94 fnstsw ax
    SetLow16(c.eax, (c.eax & 0xFFFF) & 0x20u);  // 001F6C96 and ax, 0x20
    if ((c.eax & 0xFFFF) == 0) goto loc_001F6CA8;  // 001F6C9A jz 0x001F6CA8
    c.eax = 0x8u;  // 001F6C9C mov eax, 0x08
    CallAt(c, 0x001F6B9B, 0x001F6CA6);  // 001F6CA1 call 0x001F6B9B
    c.edx = Pop(c);  // 001F6CA6 pop edx
    return Ret(c);  // 001F6CA7 ret
loc_001F6CA8:
    { uint32_t ea = (uint32_t)(c.esp); c.fcw = kernel::G<uint16_t>(ea); }  // 001F6CA8 fldcw word ptr [esp]
loc_001F6CAB:
    c.edx = Pop(c);  // 001F6CAB pop edx
    return Ret(c);  // 001F6CAC ret
loc_0033ADCD:
    Push(c, c.edx);  // 0033ADCD push edx
    { uint32_t ea = (uint32_t)(c.esp); kernel::G<uint16_t>(ea) = c.fcw; }  // 0033ADCF fnstcw word ptr [esp]
    if (c.zf) goto loc_0033AE24;  // jz 0x0033AE24, the caller's flag
    if (uint32_t(R16(c.esp)) != 0x27Fu) {  // 0033ADDA jz 0x0033ADE2
        { uint32_t ea = (uint32_t)(0x8281CCu); c.fcw = kernel::G<uint16_t>(ea); }  // 0033ADDC fldcw word ptr [0x008281CC]
    }
    { ST(c, 0) = std::cos(ST(c, 0)); c.fsw &= ~0x400; }  // 0033ADE2 fcos
    { c.eax = (c.eax & 0xFFFF0000u) | x87_status(c); }  // 0033ADE5 fnstsw ax
    if ((((c.eax >> 8) & 0xFF) & 0x4u) != 0) goto loc_0033AE07;  // 0033ADE8 jp 0x0033AE07
loc_0033ADEA:
    if (R32(0x926A4Cu) != 0x0u) goto loc_001F6C76;  // 0033ADF1 jnz 0x001F6C76
    c.edx = 0x12u;  // 0033ADF7 mov edx, 0x12
    c.ecx = 0x8FF484u;  // 0033ADFC lea ecx, [0x008FF484]
    goto loc_001F6C83;  // 0033AE02 jmp 0x001F6C83
loc_0033AE07:
    x87_push(c, x87_load80(kernel::g_base + 0x8281CEu));  // fld tbyte ptr [0x8281CE]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 0033AE0D fxch st1
loc_0033AE0F:
    { ST(c, 0) = std::remainder(ST(c, 0), ST(c, 1)); c.fsw &= ~0x400; }  // 0033AE0F fprem1
    { c.eax = (c.eax & 0xFFFF0000u) | x87_status(c); }  // 0033AE12 fnstsw ax
    if ((((c.eax >> 8) & 0xFF) & 0x4u) != 0) goto loc_0033AE0F;  // 0033AE15 jp 0x0033AE0F
    { ST(c, 1) = ST(c, 0); x87_pop(c); }  // 0033AE17 fstp st1
    { ST(c, 0) = std::cos(ST(c, 0)); c.fsw &= ~0x400; }  // 0033AE19 fcos
    goto loc_0033ADEA;  // 0033AE1B jmp 0x0033ADEA
loc_0033AE1D:
    CallAt(c, 0x001F6C04, 0x0033AE22);  // 0033AE1D call 0x001F6C04
    goto loc_0033AE3F;  // 0033AE22 jmp 0x0033AE3F
loc_0033AE24:
    if ((c.eax & 0xFFFFFu) != 0) goto loc_0033AE1D;  // 0033AE29 jnz 0x0033AE1D
    if (R32(c.esp + 0x8u) != 0x0u) goto loc_0033AE1D;  // 0033AE30 jnz 0x0033AE1D
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0033AE32 fstp st0
    x87_push(c, x87_load80(kernel::g_base + 0x8D19ACu));  // fld tbyte ptr [0x8D19AC]
    c.eax = 0x1u;  // 0033AE3A mov eax, 0x01
loc_0033AE3F:
    if (R32(0x926A4Cu) != 0x0u) goto loc_001F6C76;  // 0033AE46 jnz 0x001F6C76
    c.edx = 0x12u;  // 0033AE4C mov edx, 0x12
    c.ecx = 0x8FF484u;  // 0033AE51 lea ecx, [0x008FF484]
    CallAt(c, 0x001F6B9B, 0x0033AE5C);  // 0033AE57 call 0x001F6B9B
    c.edx = Pop(c);  // 0033AE5C pop edx
    return Ret(c);  // 0033AE5D ret
}

// Crt_SinSlow (0033AE7D): the C library's sin after its argument check: the zero flag at entry says that the argument is infinite or a NaN
void Crt_SinSlow(X86Context& c) {
    goto loc_0033AE7D;
loc_001F6C76:
    if (uint32_t(R16(c.esp)) != 0x27Fu) {  // 001F6C7C jz 0x001F6C81
        { uint32_t ea = (uint32_t)(c.esp); c.fcw = kernel::G<uint16_t>(ea); }  // 001F6C7E fldcw word ptr [esp]
    }
    c.edx = Pop(c);  // 001F6C81 pop edx
    return Ret(c);  // 001F6C82 ret
loc_001F6C83:
    SetLow16(c.eax, uint32_t(R16(c.esp)));  // 001F6C83 mov ax, word ptr [esp]
    if ((c.eax & 0xFFFF) == 0x27Fu) goto loc_001F6CAB;  // 001F6C8B jz 0x001F6CAB
    SetLow16(c.eax, (c.eax & 0xFFFF) & 0x20u);  // 001F6C8D and ax, 0x20
    if ((c.eax & 0xFFFF) == 0) goto loc_001F6CA8;  // 001F6C91 jz 0x001F6CA8
    { c.eax = (c.eax & 0xFFFF0000u) | x87_status(c); }  // 001F6C94 fnstsw ax
    SetLow16(c.eax, (c.eax & 0xFFFF) & 0x20u);  // 001F6C96 and ax, 0x20
    if ((c.eax & 0xFFFF) == 0) goto loc_001F6CA8;  // 001F6C9A jz 0x001F6CA8
    c.eax = 0x8u;  // 001F6C9C mov eax, 0x08
    CallAt(c, 0x001F6B9B, 0x001F6CA6);  // 001F6CA1 call 0x001F6B9B
    c.edx = Pop(c);  // 001F6CA6 pop edx
    return Ret(c);  // 001F6CA7 ret
loc_001F6CA8:
    { uint32_t ea = (uint32_t)(c.esp); c.fcw = kernel::G<uint16_t>(ea); }  // 001F6CA8 fldcw word ptr [esp]
loc_001F6CAB:
    c.edx = Pop(c);  // 001F6CAB pop edx
    return Ret(c);  // 001F6CAC ret
loc_0033AE7D:
    Push(c, c.edx);  // 0033AE7D push edx
    { uint32_t ea = (uint32_t)(c.esp); kernel::G<uint16_t>(ea) = c.fcw; }  // 0033AE7F fnstcw word ptr [esp]
    if (c.zf) goto loc_0033AED4;  // jz 0x0033AED4, the caller's flag
    if (uint32_t(R16(c.esp)) != 0x27Fu) {  // 0033AE8A jz 0x0033AE92
        { uint32_t ea = (uint32_t)(0x8281CCu); c.fcw = kernel::G<uint16_t>(ea); }  // 0033AE8C fldcw word ptr [0x008281CC]
    }
    { ST(c, 0) = std::sin(ST(c, 0)); c.fsw &= ~0x400; }  // 0033AE92 fsin
    { c.eax = (c.eax & 0xFFFF0000u) | x87_status(c); }  // 0033AE95 fnstsw ax
    if ((((c.eax >> 8) & 0xFF) & 0x4u) != 0) goto loc_0033AEB7;  // 0033AE98 jp 0x0033AEB7
loc_0033AE9A:
    if (R32(0x926A4Cu) != 0x0u) goto loc_001F6C76;  // 0033AEA1 jnz 0x001F6C76
    c.edx = 0x1Eu;  // 0033AEA7 mov edx, 0x1E
    c.ecx = 0x8FF488u;  // 0033AEAC lea ecx, [0x008FF488]
    goto loc_001F6C83;  // 0033AEB2 jmp 0x001F6C83
loc_0033AEB7:
    x87_push(c, x87_load80(kernel::g_base + 0x8281CEu));  // fld tbyte ptr [0x8281CE]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 0033AEBD fxch st1
loc_0033AEBF:
    { ST(c, 0) = std::remainder(ST(c, 0), ST(c, 1)); c.fsw &= ~0x400; }  // 0033AEBF fprem1
    { c.eax = (c.eax & 0xFFFF0000u) | x87_status(c); }  // 0033AEC2 fnstsw ax
    if ((((c.eax >> 8) & 0xFF) & 0x4u) != 0) goto loc_0033AEBF;  // 0033AEC5 jp 0x0033AEBF
    { ST(c, 1) = ST(c, 0); x87_pop(c); }  // 0033AEC7 fstp st1
    { ST(c, 0) = std::sin(ST(c, 0)); c.fsw &= ~0x400; }  // 0033AEC9 fsin
    goto loc_0033AE9A;  // 0033AECB jmp 0x0033AE9A
loc_0033AECD:
    CallAt(c, 0x001F6C04, 0x0033AED2);  // 0033AECD call 0x001F6C04
    goto loc_0033AEEF;  // 0033AED2 jmp 0x0033AEEF
loc_0033AED4:
    if ((c.eax & 0xFFFFFu) != 0) goto loc_0033AECD;  // 0033AED9 jnz 0x0033AECD
    if (R32(c.esp + 0x8u) != 0x0u) goto loc_0033AECD;  // 0033AEE0 jnz 0x0033AECD
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0033AEE2 fstp st0
    x87_push(c, x87_load80(kernel::g_base + 0x8D19ACu));  // fld tbyte ptr [0x8D19AC]
    c.eax = 0x1u;  // 0033AEEA mov eax, 0x01
loc_0033AEEF:
    if (R32(0x926A4Cu) != 0x0u) goto loc_001F6C76;  // 0033AEF6 jnz 0x001F6C76
    c.edx = 0x1Eu;  // 0033AEFC mov edx, 0x1E
    c.ecx = 0x8FF488u;  // 0033AF01 lea ecx, [0x008FF488]
    CallAt(c, 0x001F6B9B, 0x0033AF0C);  // 0033AF07 call 0x001F6B9B
    c.edx = Pop(c);  // 0033AF0C pop edx
    return Ret(c);  // 0033AF0D ret
}

// Crt_TanSlow (0033AF2D): the C library's tan after its argument check: the zero flag at entry says that the argument is infinite or a NaN
void Crt_TanSlow(X86Context& c) {
    goto loc_0033AF2D;
loc_001F6C76:
    if (uint32_t(R16(c.esp)) != 0x27Fu) {  // 001F6C7C jz 0x001F6C81
        { uint32_t ea = (uint32_t)(c.esp); c.fcw = kernel::G<uint16_t>(ea); }  // 001F6C7E fldcw word ptr [esp]
    }
    c.edx = Pop(c);  // 001F6C81 pop edx
    return Ret(c);  // 001F6C82 ret
loc_001F6C83:
    SetLow16(c.eax, uint32_t(R16(c.esp)));  // 001F6C83 mov ax, word ptr [esp]
    if ((c.eax & 0xFFFF) == 0x27Fu) goto loc_001F6CAB;  // 001F6C8B jz 0x001F6CAB
    SetLow16(c.eax, (c.eax & 0xFFFF) & 0x20u);  // 001F6C8D and ax, 0x20
    if ((c.eax & 0xFFFF) == 0) goto loc_001F6CA8;  // 001F6C91 jz 0x001F6CA8
    { c.eax = (c.eax & 0xFFFF0000u) | x87_status(c); }  // 001F6C94 fnstsw ax
    SetLow16(c.eax, (c.eax & 0xFFFF) & 0x20u);  // 001F6C96 and ax, 0x20
    if ((c.eax & 0xFFFF) == 0) goto loc_001F6CA8;  // 001F6C9A jz 0x001F6CA8
    c.eax = 0x8u;  // 001F6C9C mov eax, 0x08
    CallAt(c, 0x001F6B9B, 0x001F6CA6);  // 001F6CA1 call 0x001F6B9B
    c.edx = Pop(c);  // 001F6CA6 pop edx
    return Ret(c);  // 001F6CA7 ret
loc_001F6CA8:
    { uint32_t ea = (uint32_t)(c.esp); c.fcw = kernel::G<uint16_t>(ea); }  // 001F6CA8 fldcw word ptr [esp]
loc_001F6CAB:
    c.edx = Pop(c);  // 001F6CAB pop edx
    return Ret(c);  // 001F6CAC ret
loc_0033AF2D:
    Push(c, c.edx);  // 0033AF2D push edx
    { uint32_t ea = (uint32_t)(c.esp); kernel::G<uint16_t>(ea) = c.fcw; }  // 0033AF2F fnstcw word ptr [esp]
    if (c.zf) goto loc_0033AF88;  // jz 0x0033AF88, the caller's flag
    if (uint32_t(R16(c.esp)) != 0x27Fu) {  // 0033AF3A jz 0x0033AF42
        { uint32_t ea = (uint32_t)(0x8281CCu); c.fcw = kernel::G<uint16_t>(ea); }  // 0033AF3C fldcw word ptr [0x008281CC]
    }
    { ST(c, 0) = std::tan(ST(c, 0)); x87_push(c, 1.0); c.fsw &= ~0x400; }  // 0033AF42 fptan
    { c.eax = (c.eax & 0xFFFF0000u) | x87_status(c); }  // 0033AF45 fnstsw ax
    if ((((c.eax >> 8) & 0xFF) & 0x4u) != 0) goto loc_0033AF69;  // 0033AF48 jp 0x0033AF69
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0033AF4A fstp st0
loc_0033AF4C:
    if (R32(0x926A4Cu) != 0x0u) goto loc_001F6C76;  // 0033AF53 jnz 0x001F6C76
    c.edx = 0x20u;  // 0033AF59 mov edx, 0x20
    c.ecx = 0x8FF48Cu;  // 0033AF5E lea ecx, [0x008FF48C]
    goto loc_001F6C83;  // 0033AF64 jmp 0x001F6C83
loc_0033AF69:
    x87_push(c, x87_load80(kernel::g_base + 0x8281CEu));  // fld tbyte ptr [0x8281CE]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 0033AF6F fxch st1
loc_0033AF71:
    { ST(c, 0) = std::remainder(ST(c, 0), ST(c, 1)); c.fsw &= ~0x400; }  // 0033AF71 fprem1
    { c.eax = (c.eax & 0xFFFF0000u) | x87_status(c); }  // 0033AF74 fnstsw ax
    if ((((c.eax >> 8) & 0xFF) & 0x4u) != 0) goto loc_0033AF71;  // 0033AF77 jp 0x0033AF71
    { ST(c, 1) = ST(c, 0); x87_pop(c); }  // 0033AF79 fstp st1
    { ST(c, 0) = std::tan(ST(c, 0)); x87_push(c, 1.0); c.fsw &= ~0x400; }  // 0033AF7B fptan
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0033AF7D fstp st0
    goto loc_0033AF4C;  // 0033AF7F jmp 0x0033AF4C
loc_0033AF81:
    CallAt(c, 0x001F6C04, 0x0033AF86);  // 0033AF81 call 0x001F6C04
    goto loc_0033AFA3;  // 0033AF86 jmp 0x0033AFA3
loc_0033AF88:
    if ((c.eax & 0xFFFFFu) != 0) goto loc_0033AF81;  // 0033AF8D jnz 0x0033AF81
    if (R32(c.esp + 0x8u) != 0x0u) goto loc_0033AF81;  // 0033AF94 jnz 0x0033AF81
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0033AF96 fstp st0
    x87_push(c, x87_load80(kernel::g_base + 0x8D19ACu));  // fld tbyte ptr [0x8D19AC]
    c.eax = 0x1u;  // 0033AF9E mov eax, 0x01
loc_0033AFA3:
    if (R32(0x926A4Cu) != 0x0u) goto loc_001F6C76;  // 0033AFAA jnz 0x001F6C76
    c.edx = 0x20u;  // 0033AFB0 mov edx, 0x20
    c.ecx = 0x8FF48Cu;  // 0033AFB5 lea ecx, [0x008FF48C]
    CallAt(c, 0x001F6B9B, 0x0033AFC0);  // 0033AFBB call 0x001F6B9B
    c.edx = Pop(c);  // 0033AFC0 pop edx
    return Ret(c);  // 0033AFC1 ret
}

}  // namespace
}  // namespace decomp::exact

// the runtime computes these four on the host (sdk/runtime/xdk/crt_math.cpp): a flag that a call returns is not kept across
// it in the recompiled code. Its functions stay in the game; these are what the game's own code does.
DECOMP_HOOKED_FUNC(0033AD11) { decomp::exact::Crt_SqrtSlow(ctx); }
DECOMP_HOOKED_FUNC(0033ADCD) { decomp::exact::Crt_CosSlow(ctx); }
DECOMP_HOOKED_FUNC(0033AE7D) { decomp::exact::Crt_SinSlow(ctx); }
DECOMP_HOOKED_FUNC(0033AF2D) { decomp::exact::Crt_TanSlow(ctx); }
