// sound/snd: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/fpu.h"
#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// st(i) of the x87 stack
inline double& ST(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }

// lahf after ucomiss a, b (or fucomip with st0 a, st(i) b): ah from the compare's flags (zf 0x40, pf 4, cf 1;
// bit 1 is always set, sf and af clear)
inline uint32_t LahfOf(double a, double b) {
    const bool un = a != a || b != b;
    return ((un || a == b) ? 0x40u : 0u) | (un ? 0x4u : 0u) | 0x2u | ((un || a < b) ? 0x1u : 0u);
}

// the parity flag: set when the low byte of a result has an even number of bits set
inline bool EvenParity(uint32_t v) {
    v &= 0xFF;
    v ^= v >> 4;
    v ^= v >> 2;
    v ^= v >> 1;
    return !(v & 1);
}

// Func_000C3520 (000C3520): not in the symbol list
void Func_000C3520(X86Context& c) {
    c.ecx = R32(0x8BD654u);  // 000C3520 mov ecx, [0x008BD654]
    c.eax = R32(c.esp + 0x4u);  // 000C3526 mov eax, [esp+0x04]
    W32(c.eax, c.ecx);  // 000C352A mov [eax], ecx
    c.edx = R32(0x8BD658u);  // 000C352C mov edx, [0x008BD658]
    W32(c.eax + 0x4u, c.edx);  // 000C3532 mov [eax+0x04], edx
    c.ecx = R32(0x8BD65Cu);  // 000C3535 mov ecx, [0x008BD65C]
    W32(c.eax + 0x8u, c.ecx);  // 000C353B mov [eax+0x08], ecx
    c.edx = R32(0x8BD660u);  // 000C353E mov edx, [0x008BD660]
    W32(c.eax + 0xCu, c.edx);  // 000C3544 mov [eax+0x0C], edx
    return Ret(c);  // 000C3547 ret
}

// Func_000C3810 (000C3810): not in the symbol list
void Func_000C3810(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 000C3810 mov eax, [esp+0x04]
    Push(c, 0x0u);  // 000C3814 push 0x00
    Push(c, 0x40u);  // 000C3816 push 0x40
    Push(c, c.eax);  // 000C3818 push eax
    CallAt(c, 0x00093950, 0x000C381E);  // 000C3819 call 0x00093950
    c.esp = c.esp + 0xCu;  // 000C381E add esp, 0x0C
    return Ret(c);  // 000C3821 ret
}

// Func_000C3A70 (000C3A70): not in the symbol list
void Func_000C3A70(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 000C3A70 mov eax, [esp+0x08]
    c.ecx = R32(c.esp + 0x4u);  // 000C3A74 mov ecx, [esp+0x04]
    Push(c, c.eax);  // 000C3A78 push eax
    Push(c, c.ecx);  // 000C3A79 push ecx
    CallAt(c, 0x000C39A0, 0x000C3A7F);  // 000C3A7A call 0x000C39A0
    c.esp = c.esp + 0x8u;  // 000C3A7F add esp, 0x08
    return Ret(c);  // 000C3A82 ret
}

// Func_000C3A90 (000C3A90): not in the symbol list
void Func_000C3A90(X86Context& c) {
    c.eax = R32(c.ecx);  // 000C3A90 mov eax, [ecx]
    c.edx = R32(c.esp + 0x4u);  // 000C3A92 mov edx, [esp+0x04]
    c.ecx = R32(c.ecx + 0x4u);  // 000C3A96 mov ecx, [ecx+0x04]
    Push(c, c.esi);  // 000C3A99 push esi
    c.esi = R32(c.esp + 0xCu);  // 000C3A9A mov esi, [esp+0x0C]
    c.eax = c.eax & c.edx;  // 000C3A9E and eax, edx
    c.ecx = c.ecx & c.esi;  // 000C3AA0 and ecx, esi
    if (c.eax != c.edx) goto loc_000C3AB1;  // 000C3AA4 jnz 0x000C3AB1
    if (c.ecx != c.esi) goto loc_000C3AB1;  // 000C3AA8 jnz 0x000C3AB1
    c.eax = 0x1u;  // 000C3AAA mov eax, 0x01
    c.esi = Pop(c);  // 000C3AAF pop esi
    return Ret(c);  // 000C3AB0 ret
loc_000C3AB1:
    c.eax = 0u;  // 000C3AB1 xor eax, eax
    c.esi = Pop(c);  // 000C3AB3 pop esi
    return Ret(c);  // 000C3AB4 ret
}

// Func_000C3AC0 (000C3AC0): not in the symbol list
void Func_000C3AC0(X86Context& c) {
    c.edx = R32(c.esp + 0x4u);  // 000C3AC0 mov edx, [esp+0x04]
    Push(c, c.ebx);  // 000C3AC4 push ebx
    c.ebx = R32(c.esp + 0xCu);  // 000C3AC5 mov ebx, [esp+0x0C]
    Push(c, c.esi);  // 000C3AC9 push esi
    c.esi = R32(c.eax);  // 000C3ACA mov esi, [eax]
    Push(c, c.edi);  // 000C3ACC push edi
    c.edi = R32(c.eax + 0x4u);  // 000C3ACD mov edi, [eax+0x04]
    c.eax = c.esi;  // 000C3AD0 mov eax, esi
    c.ecx = c.edi;  // 000C3AD2 mov ecx, edi
    c.eax = c.eax & c.edx;  // 000C3AD4 and eax, edx
    c.ecx = c.ecx & c.ebx;  // 000C3AD6 and ecx, ebx
    if (c.eax != c.edx) goto loc_000C3B04;  // 000C3ADA jnz 0x000C3B04
    if (c.ecx != c.ebx) goto loc_000C3B04;  // 000C3ADE jnz 0x000C3B04
    Push(c, 0x0u);  // 000C3AE0 push 0x00
    Push(c, 0x2u);  // 000C3AE2 push 0x02
    Push(c, c.ebx);  // 000C3AE4 push ebx
    Push(c, c.edx);  // 000C3AE5 push edx
    CallAt(c, 0x001F1170, 0x000C3AEB);  // 000C3AE6 call 0x001F1170
    c.eax = c.eax + 0xFFFFFFFFu;  // 000C3AEB add eax, 0xFFFFFFFF
    c.edx = c.edx + 0xFFFFFFFFu + (c.eax != 0xFFFFFFFFu ? 1u : 0u);  // adc edx, 0xFFFFFFFF
    c.edx = c.edx & c.edi;  // 000C3AF1 and edx, edi
    c.eax = c.eax & c.esi;  // 000C3AF3 and eax, esi
    Push(c, c.edx);  // 000C3AF5 push edx
    Push(c, c.eax);  // 000C3AF6 push eax
    CallAt(c, 0x000C39A0, 0x000C3AFC);  // 000C3AF7 call 0x000C39A0
    c.esp = c.esp + 0x8u;  // 000C3AFC add esp, 0x08
    c.edi = Pop(c);  // 000C3AFF pop edi
    c.esi = Pop(c);  // 000C3B00 pop esi
    c.eax = c.eax - 1u;  // 000C3B01 dec eax
    c.ebx = Pop(c);  // 000C3B02 pop ebx
    return Ret(c);  // 000C3B03 ret
loc_000C3B04:
    c.edi = Pop(c);  // 000C3B04 pop edi
    c.esi = Pop(c);  // 000C3B05 pop esi
    c.eax = c.eax | 0xFFFFFFFFu;  // 000C3B06 or eax, 0xFFFFFFFF
    c.ebx = Pop(c);  // 000C3B09 pop ebx
    return Ret(c);  // 000C3B0A ret
}

// Func_000C3B10 (000C3B10): not in the symbol list
void Func_000C3B10(X86Context& c) {
    if (c.esi == 0) goto loc_000C3B34;  // 000C3B12 jz 0x000C3B34
    c.eax = R32(c.esp + 0x8u);  // 000C3B14 mov eax, [esp+0x08]
    c.ecx = R32(c.esp + 0x4u);  // 000C3B18 mov ecx, [esp+0x04]
    Push(c, c.eax);  // 000C3B1C push eax
    Push(c, c.ecx);  // 000C3B1D push ecx
    c.eax = c.esi;  // 000C3B1E mov eax, esi
    CallAt(c, 0x000C3AC0, 0x000C3B25);  // 000C3B20 call 0x000C3AC0
    c.esp = c.esp + 0x8u;  // 000C3B25 add esp, 0x08
    if (c.eax == 0xFFFFFFFFu) goto loc_000C3B34;  // 000C3B2B jz 0x000C3B34
    LoadSS(c, 0, R32(c.esi + c.eax * 4 + 0x8u));  // 000C3B2D movss xmm0, dword ptr [esi+eax*4+0x08]
    return Ret(c);  // 000C3B33 ret
loc_000C3B34:
    LoadSS(c, 0, R32(c.esp + 0xCu));  // 000C3B34 movss xmm0, dword ptr [esp+0x0C]
    return Ret(c);  // 000C3B3A ret
}

// Func_000C3EC0 (000C3EC0): not in the symbol list
void Func_000C3EC0(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 000C3EC0 mov eax, [esp+0x08]
    c.ecx = R32(c.esp + 0x4u);  // 000C3EC4 mov ecx, [esp+0x04]
    Push(c, c.eax);  // 000C3EC8 push eax
    Push(c, c.ecx);  // 000C3EC9 push ecx
    CallAt(c, 0x000C5810, 0x000C3ECF);  // 000C3ECA call 0x000C5810
    c.esp = c.esp + 0x4u;  // 000C3ECF add esp, 0x04
    Push(c, c.eax);  // 000C3ED2 push eax
    CallAt(c, 0x000C3D00, 0x000C3ED8);  // 000C3ED3 call 0x000C3D00
    c.esp = c.esp + 0x8u;  // 000C3ED8 add esp, 0x08
    return Ret(c);  // 000C3EDB ret
}

// Func_000C3EE0 (000C3EE0): not in the symbol list
void Func_000C3EE0(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 000C3EE0 mov eax, [esp+0x04]
    Push(c, c.eax);  // 000C3EE4 push eax
    Push(c, 0x90A8E4u);  // 000C3EE5 push 0x90A8E4
    CallAt(c, 0x000CB580, 0x000C3EEF);  // 000C3EEA call 0x000CB580
    c.esp = c.esp + 0x8u;  // 000C3EEF add esp, 0x08
    return Ret(c);  // 000C3EF2 ret
}

// Func_000C4030 (000C4030): not in the symbol list
void Func_000C4030(X86Context& c) {
    Push(c, c.ebp);  // 000C4030 push ebp
    Push(c, c.esi);  // 000C4031 push esi
    Push(c, 0x90A8B4u);  // 000C4032 push 0x90A8B4
    c.ebp = 0u;  // 000C4037 xor ebp, ebp
    CallAt(c, 0x000CB5E0, 0x000C403E);  // 000C4039 call 0x000CB5E0
    c.esi = c.eax;  // 000C403E mov esi, eax
    c.esp = c.esp + 0x4u;  // 000C4040 add esp, 0x04
    if (c.esi == 0xFFFFFFFFu) goto loc_000C40B4;  // 000C4046 jz 0x000C40B4
    Push(c, c.ebx);  // 000C4048 push ebx
    Push(c, c.edi);  // 000C4049 push edi
    // 000C404A lea ebx, [ebx] (filler)
loc_000C4050:
    Push(c, c.esi);  // 000C4050 push esi
    Push(c, 0x90A8B4u);  // 000C4051 push 0x90A8B4
    c.edi = c.esi;  // 000C4056 mov edi, esi
    CallAt(c, 0x000CB600, 0x000C405D);  // 000C4058 call 0x000CB600
    Push(c, c.edi);  // 000C405D push edi
    Push(c, 0x90A8B4u);  // 000C405E push 0x90A8B4
    c.esi = c.eax;  // 000C4063 mov esi, eax
    CallAt(c, 0x000CB440, 0x000C406A);  // 000C4065 call 0x000CB440
    c.esp = c.esp + 0x10u;  // 000C406A add esp, 0x10
    if (c.eax != 0xFFFFFFFFu) {  // 000C4070 jz 0x000C4084
        c.ecx = R32(0x90A8E0u);  // 000C4072 mov ecx, [0x0090A8E0]
        c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0xF8u));  // 000C4078 imul eax, eax, 0xF8
        c.eax = c.eax + c.ecx;  // 000C407E add eax, ecx
        c.ebx = c.eax;  // 000C4080 mov ebx, eax
        goto loc_000C4086;  // 000C4082 jmp 0x000C4086
    }
    c.ebx = 0u;  // 000C4084 xor ebx, ebx
loc_000C4086:
    c.eax = R32(c.esp + 0x14u);  // 000C4086 mov eax, [esp+0x14]
    if (R32(c.ebx + 0xCCu) != c.eax) goto loc_000C40AD;  // 000C4090 jnz 0x000C40AD
    c.eax = R32(c.esp + 0x18u);  // 000C4092 mov eax, [esp+0x18]
    if (c.eax != 0) {  // 000C4098 jz 0x000C40A0
        Push(c, c.edi);  // 000C409A push edi
        CallAt(c, c.eax, 0x000C409D);  // 000C409B call eax
        c.esp = c.esp + 0x4u;  // 000C409D add esp, 0x04
    }
    c.eax = uint32_t(R8(c.ebx + 0xD4u));  // 000C40A0 movzx eax, byte ptr [ebx+0xD4]
    if (c.ebp <= c.eax) goto loc_000C40AD;  // 000C40A9 jbe 0x000C40AD
    c.ebp = c.eax;  // 000C40AB mov ebp, eax
loc_000C40AD:
    if (c.esi != 0xFFFFFFFFu) goto loc_000C4050;  // 000C40B0 jnz 0x000C4050
    c.edi = Pop(c);  // 000C40B2 pop edi
    c.ebx = Pop(c);  // 000C40B3 pop ebx
loc_000C40B4:
    c.esi = Pop(c);  // 000C40B4 pop esi
    c.eax = c.ebp;  // 000C40B5 mov eax, ebp
    c.ebp = Pop(c);  // 000C40B7 pop ebp
    return Ret(c);  // 000C40B8 ret
}

// Func_000C4150 (000C4150): not in the symbol list
void Func_000C4150(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 000C4150 mov eax, [esp+0x04]
    Push(c, c.eax);  // 000C4154 push eax
    Push(c, 0x90A8B4u);  // 000C4155 push 0x90A8B4
    CallAt(c, 0x000CB440, 0x000C415F);  // 000C415A call 0x000CB440
    c.esp = c.esp + 0x8u;  // 000C415F add esp, 0x08
    if (c.eax == 0xFFFFFFFFu) goto loc_000C41AC;  // 000C4165 jz 0x000C41AC
    c.edx = R32(0x90A8E0u);  // 000C4167 mov edx, [0x0090A8E0]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0xF8u));  // 000C416D imul eax, eax, 0xF8
    c.eax = c.eax + c.edx;  // 000C4173 add eax, edx
    if (c.eax == 0) goto loc_000C41AC;  // 000C4177 jz 0x000C41AC
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x8u)));  // 000C4179 mov cl, byte ptr [esp+0x08]
    SetLow8(c.edx, uint32_t(R8(c.eax + 0xD6u)));  // 000C417D mov dl, byte ptr [eax+0xD6]
    SetLow8(c.ecx, (c.ecx & 0xFF) | 0x4u);  // 000C4183 or cl, 0x04
    SetLow8(c.edx, (c.edx & 0xFF) | (c.ecx & 0xFF));  // 000C4186 or dl, cl
    c.ecx = R32(c.esp + 0x10u);  // 000C4188 mov ecx, [esp+0x10]
    W8(c.eax + 0xD6u, uint8_t((c.edx & 0xFF)));  // 000C418C mov byte ptr [eax+0xD6], dl
    c.edx = R32(c.esp + 0xCu);  // 000C4192 mov edx, [esp+0x0C]
    W32(c.eax + 0xE8u, c.edx);  // 000C4196 mov [eax+0xE8], edx
    c.edx = R32(c.esp + 0x14u);  // 000C419C mov edx, [esp+0x14]
    W32(c.eax + 0xECu, c.ecx);  // 000C41A0 mov [eax+0xEC], ecx
    W32(c.eax + 0xF0u, c.edx);  // 000C41A6 mov [eax+0xF0], edx
loc_000C41AC:
    return Ret(c);  // 000C41AC ret
}

// Func_000C42A0 (000C42A0): not in the symbol list
void Func_000C42A0(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 000C42A0 mov eax, [esp+0x04]
    Push(c, c.eax);  // 000C42A4 push eax
    Push(c, 0x90A8B4u);  // 000C42A5 push 0x90A8B4
    CallAt(c, 0x000CB440, 0x000C42AF);  // 000C42AA call 0x000CB440
    c.esp = c.esp + 0x8u;  // 000C42AF add esp, 0x08
    if (c.eax == 0xFFFFFFFFu) goto loc_000C42D0;  // 000C42B5 jz 0x000C42D0
    c.edx = R32(0x90A8E0u);  // 000C42B7 mov edx, [0x0090A8E0]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0xF8u));  // 000C42BD imul eax, eax, 0xF8
    c.eax = c.eax + c.edx;  // 000C42C3 add eax, edx
    if (c.eax == 0) goto loc_000C42D0;  // 000C42C7 jz 0x000C42D0
    c.eax = R32(c.eax + 0xC8u);  // 000C42C9 mov eax, [eax+0xC8]
    return Ret(c);  // 000C42CF ret
loc_000C42D0:
    c.eax = c.eax | 0xFFFFFFFFu;  // 000C42D0 or eax, 0xFFFFFFFF
    return Ret(c);  // 000C42D3 ret
}

// Func_000C42E0 (000C42E0): not in the symbol list
void Func_000C42E0(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 000C42E0 mov eax, [esp+0x04]
    Push(c, c.eax);  // 000C42E4 push eax
    Push(c, 0x90A8B4u);  // 000C42E5 push 0x90A8B4
    CallAt(c, 0x000CB440, 0x000C42EF);  // 000C42EA call 0x000CB440
    c.esp = c.esp + 0x8u;  // 000C42EF add esp, 0x08
    if (c.eax == 0xFFFFFFFFu) goto loc_000C4310;  // 000C42F5 jz 0x000C4310
    c.edx = R32(0x90A8E0u);  // 000C42F7 mov edx, [0x0090A8E0]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0xF8u));  // 000C42FD imul eax, eax, 0xF8
    c.eax = c.eax + c.edx;  // 000C4303 add eax, edx
    if (c.eax == 0) goto loc_000C4310;  // 000C4307 jz 0x000C4310
    c.eax = R32(c.eax + 0xC8u);  // 000C4309 mov eax, [eax+0xC8]
    return Ret(c);  // 000C430F ret
loc_000C4310:
    c.eax = c.eax | 0xFFFFFFFFu;  // 000C4310 or eax, 0xFFFFFFFF
    return Ret(c);  // 000C4313 ret
}

// Func_000C4320 (000C4320): not in the symbol list
void Func_000C4320(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 000C4320 mov eax, [esp+0x04]
    Push(c, c.eax);  // 000C4324 push eax
    Push(c, 0x90A8B4u);  // 000C4325 push 0x90A8B4
    CallAt(c, 0x000CB440, 0x000C432F);  // 000C432A call 0x000CB440
    c.esp = c.esp + 0x8u;  // 000C432F add esp, 0x08
    if (c.eax == 0xFFFFFFFFu) goto loc_000C435C;  // 000C4335 jz 0x000C435C
    c.edx = R32(0x90A8E0u);  // 000C4337 mov edx, [0x0090A8E0]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0xF8u));  // 000C433D imul eax, eax, 0xF8
    c.eax = c.eax + c.edx;  // 000C4343 add eax, edx
    if (c.eax == 0) goto loc_000C435C;  // 000C4347 jz 0x000C435C
    c.ecx = R32(c.eax + 0xC8u);  // 000C4349 mov ecx, [eax+0xC8]
    Push(c, c.ecx);  // 000C434F push ecx
    CallAt(c, 0x000C58B0, 0x000C4355);  // 000C4350 call 0x000C58B0
    c.esp = c.esp + 0x4u;  // 000C4355 add esp, 0x04
    if (c.eax != 0) goto loc_000C435F;  // 000C435A jnz 0x000C435F
loc_000C435C:
    c.eax = 0u;  // 000C435C xor eax, eax
    return Ret(c);  // 000C435E ret
loc_000C435F:
    c.eax = R32(c.eax);  // 000C435F mov eax, [eax]
    return Ret(c);  // 000C4361 ret
}

// Func_000C4370 (000C4370): not in the symbol list
void Func_000C4370(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 000C4370 mov eax, [esp+0x04]
    Push(c, c.eax);  // 000C4374 push eax
    Push(c, 0x90A8B4u);  // 000C4375 push 0x90A8B4
    CallAt(c, 0x000CB440, 0x000C437F);  // 000C437A call 0x000CB440
    c.esp = c.esp + 0x8u;  // 000C437F add esp, 0x08
    if (c.eax == 0xFFFFFFFFu) goto loc_000C43A1;  // 000C4385 jz 0x000C43A1
    c.edx = R32(0x90A8E0u);  // 000C4387 mov edx, [0x0090A8E0]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0xF8u));  // 000C438D imul eax, eax, 0xF8
    c.eax = c.eax + c.edx;  // 000C4393 add eax, edx
    if (c.eax == 0) goto loc_000C43A1;  // 000C4397 jz 0x000C43A1
    c.eax = R32(c.eax + 0xC8u);  // 000C4399 mov eax, [eax+0xC8]
    goto loc_000C43A4;  // 000C439F jmp 0x000C43A4
loc_000C43A1:
    c.eax = c.eax | 0xFFFFFFFFu;  // 000C43A1 or eax, 0xFFFFFFFF
loc_000C43A4:
    Push(c, c.eax);  // 000C43A4 push eax
    CallAt(c, 0x000C58B0, 0x000C43AA);  // 000C43A5 call 0x000C58B0
    c.esp = c.esp + 0x4u;  // 000C43AA add esp, 0x04
    if (c.eax != 0) {  // 000C43AF jz 0x000C43BA
        c.eax = R32(c.eax + 0x10u);  // 000C43B1 mov eax, [eax+0x10]
        c.eax = c.eax + 0x108u;  // 000C43B4 add eax, 0x108
        return Ret(c);  // 000C43B9 ret
    }
    c.eax = 0u;  // 000C43BA xor eax, eax
    return Ret(c);  // 000C43BC ret
}

// Func_000C43C0 (000C43C0): not in the symbol list
void Func_000C43C0(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 000C43C0 mov eax, [esp+0x04]
    Push(c, c.eax);  // 000C43C4 push eax
    Push(c, 0x90A8B4u);  // 000C43C5 push 0x90A8B4
    CallAt(c, 0x000CB440, 0x000C43CF);  // 000C43CA call 0x000CB440
    c.esp = c.esp + 0x8u;  // 000C43CF add esp, 0x08
    if (c.eax == 0xFFFFFFFFu) goto loc_000C43F0;  // 000C43D5 jz 0x000C43F0
    c.edx = R32(0x90A8E0u);  // 000C43D7 mov edx, [0x0090A8E0]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0xF8u));  // 000C43DD imul eax, eax, 0xF8
    c.eax = c.eax + c.edx;  // 000C43E3 add eax, edx
    if (c.eax == 0) goto loc_000C43F0;  // 000C43E7 jz 0x000C43F0
    c.eax = R32(c.eax + 0xE0u);  // 000C43E9 mov eax, [eax+0xE0]
    return Ret(c);  // 000C43EF ret
loc_000C43F0:
    c.eax = 0u;  // 000C43F0 xor eax, eax
    return Ret(c);  // 000C43F2 ret
}

// Func_000C4470 (000C4470): not in the symbol list
void Func_000C4470(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 000C4470 mov eax, [esp+0x04]
    Push(c, c.eax);  // 000C4474 push eax
    Push(c, 0x90A8B4u);  // 000C4475 push 0x90A8B4
    CallAt(c, 0x000CB440, 0x000C447F);  // 000C447A call 0x000CB440
    c.esp = c.esp + 0x8u;  // 000C447F add esp, 0x08
    if (c.eax == 0xFFFFFFFFu) goto loc_000C44AA;  // 000C4485 jz 0x000C44AA
    c.edx = R32(0x90A8E0u);  // 000C4487 mov edx, [0x0090A8E0]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0xF8u));  // 000C448D imul eax, eax, 0xF8
    c.eax = c.eax + c.edx;  // 000C4493 add eax, edx
    if (c.eax == 0) goto loc_000C44AA;  // 000C4497 jz 0x000C44AA
    W8(c.eax + 0xD7u, uint8_t(uint32_t(R8(c.eax + 0xD7u)) | 0x1u));  // 000C4499 or byte ptr [eax+0xD7], 0x01
    c.ecx = R32(c.esp + 0x8u);  // 000C44A0 mov ecx, [esp+0x08]
    W32(c.eax + 0xE4u, c.ecx);  // 000C44A4 mov [eax+0xE4], ecx
loc_000C44AA:
    return Ret(c);  // 000C44AA ret
}

// Func_000C44B0 (000C44B0): not in the symbol list
void Func_000C44B0(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 000C44B0 mov eax, [esp+0x04]
    Push(c, c.eax);  // 000C44B4 push eax
    Push(c, 0x90A8B4u);  // 000C44B5 push 0x90A8B4
    CallAt(c, 0x000CB440, 0x000C44BF);  // 000C44BA call 0x000CB440
    c.esp = c.esp + 0x8u;  // 000C44BF add esp, 0x08
    if (c.eax == 0xFFFFFFFFu) goto loc_000C44E0;  // 000C44C5 jz 0x000C44E0
    c.edx = R32(0x90A8E0u);  // 000C44C7 mov edx, [0x0090A8E0]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0xF8u));  // 000C44CD imul eax, eax, 0xF8
    c.eax = c.eax + c.edx;  // 000C44D3 add eax, edx
    if (c.eax == 0) goto loc_000C44E0;  // 000C44D7 jz 0x000C44E0
    c.eax = R32(c.eax + 0xE4u);  // 000C44D9 mov eax, [eax+0xE4]
    return Ret(c);  // 000C44DF ret
loc_000C44E0:
    c.eax = 0u;  // 000C44E0 xor eax, eax
    return Ret(c);  // 000C44E2 ret
}

// Func_000C4560 (000C4560): not in the symbol list
void Func_000C4560(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.esp + 0x4u);  // 000C4560 mov eax, [esp+0x04]
    Push(c, c.eax);  // 000C4564 push eax
    Push(c, 0x90A8E4u);  // 000C4565 push 0x90A8E4
    CallAt(c, 0x000CB440, 0x000C456F);  // 000C456A call 0x000CB440
    c.esp = c.esp + 0x8u;  // 000C456F add esp, 0x08
    if (c.eax != 0xFFFFFFFFu) {  // 000C4575 jz 0x000C45C0
        c.ecx = R32(0x90A910u);  // 000C4577 mov ecx, [0x0090A910]
        c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0xC8u));  // 000C457D imul eax, eax, 0xC8
        c.eax = c.eax + c.ecx;  // 000C4583 add eax, ecx
        ua = c.eax;
        Push(c, c.esi);  // 000C4585 push esi
        c.esi = c.eax;  // 000C4586 mov esi, eax
        if (ua != 0) {  // 000C4588 jz 0x000C45BF
            Push(c, c.edi);  // 000C458A push edi
            c.edi = R32(c.esp + 0x10u);  // 000C458B mov edi, [esp+0x10]
            if (c.edi < 0x2Eu) {  // 000C4592 jnb 0x000C45BE
                c.eax = 0x1u;  // 000C4594 mov eax, 0x01
                c.edx = 0u;  // 000C4599 xor edx, edx
                c.ecx = c.edi;  // 000C459B mov ecx, edi
                CallAt(c, 0x001F1220, 0x000C45A2);  // 000C459D call 0x001F1220
                c.ecx = R32(c.esi + 0x8u);  // 000C45A2 mov ecx, [esi+0x08]
                LoadSS(c, 0, R32(c.esp + 0x14u));  // 000C45A5 movss xmm0, dword ptr [esp+0x14]
                c.ecx = c.ecx | c.eax;  // 000C45AB or ecx, eax
                c.eax = R32(c.esi + 0xCu);  // 000C45AD mov eax, [esi+0x0C]
                c.eax = c.eax | c.edx;  // 000C45B0 or eax, edx
                W32(c.esi + 0x8u, c.ecx);  // 000C45B2 mov [esi+0x08], ecx
                W32(c.esi + 0xCu, c.eax);  // 000C45B5 mov [esi+0x0C], eax
                W32(c.esi + c.edi * 4 + 0x10u, c.xmm[0].u[0]);  // 000C45B8 movss [esi+edi*4+0x10], xmm0
            }
            c.edi = Pop(c);  // 000C45BE pop edi
        }
        c.esi = Pop(c);  // 000C45BF pop esi
    }
    return Ret(c);  // 000C45C0 ret
}

// Func_000C45D0 (000C45D0): not in the symbol list
void Func_000C45D0(X86Context& c) {
    Push(c, c.ecx);  // 000C45D0 push ecx
    c.eax = R32(c.esp + 0x8u);  // 000C45D1 mov eax, [esp+0x08]
    Push(c, c.eax);  // 000C45D5 push eax
    Push(c, 0x90A8B4u);  // 000C45D6 push 0x90A8B4
    CallAt(c, 0x000CB440, 0x000C45E0);  // 000C45DB call 0x000CB440
    c.esp = c.esp + 0x8u;  // 000C45E0 add esp, 0x08
    if (c.eax == 0xFFFFFFFFu) goto loc_000C4613;  // 000C45E6 jz 0x000C4613
    c.edx = R32(0x90A8E0u);  // 000C45E8 mov edx, [0x0090A8E0]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0xF8u));  // 000C45EE imul eax, eax, 0xF8
    c.eax = c.eax + c.edx;  // 000C45F4 add eax, edx
    if (c.eax == 0) goto loc_000C4613;  // 000C45F8 jz 0x000C4613
    c.ecx = R32(c.esp + 0xCu);  // 000C45FA mov ecx, [esp+0x0C]
    if (c.ecx >= 0x2Eu) goto loc_000C4613;  // 000C4601 jnb 0x000C4613
    LoadSS(c, 0, R32(c.eax + c.ecx * 4 + 0x10u));  // 000C4603 movss xmm0, dword ptr [eax+ecx*4+0x10]
    W32(c.esp, c.xmm[0].u[0]);  // 000C4609 movss [esp], xmm0
    x87_push(c, double(F(c.esp)));  // 000C460E fld [esp]
    c.ecx = Pop(c);  // 000C4611 pop ecx
    return Ret(c);  // 000C4612 ret
loc_000C4613:
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 000C4613 movss xmm0, dword ptr [esp+0x10]
    W32(c.esp, c.xmm[0].u[0]);  // 000C4619 movss [esp], xmm0
    x87_push(c, double(F(c.esp)));  // 000C461E fld [esp]
    c.ecx = Pop(c);  // 000C4621 pop ecx
    return Ret(c);  // 000C4622 ret
}

// Func_000C4630 (000C4630): not in the symbol list
void Func_000C4630(X86Context& c) {
    Push(c, c.ecx);  // 000C4630 push ecx
    c.eax = R32(c.esp + 0x8u);  // 000C4631 mov eax, [esp+0x08]
    Push(c, c.eax);  // 000C4635 push eax
    Push(c, 0x90A8E4u);  // 000C4636 push 0x90A8E4
    CallAt(c, 0x000CB440, 0x000C4640);  // 000C463B call 0x000CB440
    c.esp = c.esp + 0x8u;  // 000C4640 add esp, 0x08
    if (c.eax == 0xFFFFFFFFu) goto loc_000C4673;  // 000C4646 jz 0x000C4673
    c.edx = R32(0x90A910u);  // 000C4648 mov edx, [0x0090A910]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0xC8u));  // 000C464E imul eax, eax, 0xC8
    c.eax = c.eax + c.edx;  // 000C4654 add eax, edx
    if (c.eax == 0) goto loc_000C4673;  // 000C4658 jz 0x000C4673
    c.ecx = R32(c.esp + 0xCu);  // 000C465A mov ecx, [esp+0x0C]
    if (c.ecx >= 0x2Eu) goto loc_000C4673;  // 000C4661 jnb 0x000C4673
    LoadSS(c, 0, R32(c.eax + c.ecx * 4 + 0x10u));  // 000C4663 movss xmm0, dword ptr [eax+ecx*4+0x10]
    W32(c.esp, c.xmm[0].u[0]);  // 000C4669 movss [esp], xmm0
    x87_push(c, double(F(c.esp)));  // 000C466E fld [esp]
    c.ecx = Pop(c);  // 000C4671 pop ecx
    return Ret(c);  // 000C4672 ret
loc_000C4673:
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 000C4673 movss xmm0, dword ptr [esp+0x10]
    W32(c.esp, c.xmm[0].u[0]);  // 000C4679 movss [esp], xmm0
    x87_push(c, double(F(c.esp)));  // 000C467E fld [esp]
    c.ecx = Pop(c);  // 000C4681 pop ecx
    return Ret(c);  // 000C4682 ret
}

// Func_000C46E0 (000C46E0): not in the symbol list
void Func_000C46E0(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 000C46E0 mov eax, [esp+0x04]
    Push(c, c.eax);  // 000C46E4 push eax
    Push(c, 0x90A8E4u);  // 000C46E5 push 0x90A8E4
    CallAt(c, 0x000CB440, 0x000C46EF);  // 000C46EA call 0x000CB440
    c.esp = c.esp + 0x8u;  // 000C46EF add esp, 0x08
    if (c.eax == 0xFFFFFFFFu) goto loc_000C472F;  // 000C46F5 jz 0x000C472F
    c.edx = R32(0x90A910u);  // 000C46F7 mov edx, [0x0090A910]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0xC8u));  // 000C46FD imul eax, eax, 0xC8
    c.eax = c.eax + c.edx;  // 000C4703 add eax, edx
    if (c.eax == 0) goto loc_000C472F;  // 000C4707 jz 0x000C472F
    c.edx = R32(c.esp + 0x8u);  // 000C4709 mov edx, [esp+0x08]
    Push(c, c.esi);  // 000C470D push esi
    c.esi = R32(c.edx);  // 000C470E mov esi, [edx]
    c.ecx = c.eax + 0x5Cu;  // 000C4710 lea ecx, [eax+0x5C]
    W32(c.ecx, c.esi);  // 000C4713 mov [ecx], esi
    c.esi = R32(c.edx + 0x4u);  // 000C4715 mov esi, [edx+0x04]
    W32(c.ecx + 0x4u, c.esi);  // 000C4718 mov [ecx+0x04], esi
    c.edx = R32(c.edx + 0x8u);  // 000C471B mov edx, [edx+0x08]
    W32(c.ecx + 0x8u, c.edx);  // 000C471E mov [ecx+0x08], edx
    W32(c.eax + 0x8u, R32(c.eax + 0x8u) | 0x380000u);  // 000C4721 or dword ptr [eax+0x08], 0x380000
    c.ecx = R32(c.eax + 0xCu);  // 000C4728 mov ecx, [eax+0x0C]
    W32(c.eax + 0xCu, c.ecx);  // 000C472B mov [eax+0x0C], ecx
    c.esi = Pop(c);  // 000C472E pop esi
loc_000C472F:
    return Ret(c);  // 000C472F ret
}

// Func_000C4730 (000C4730): not in the symbol list
void Func_000C4730(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 000C4730 mov eax, [esp+0x04]
    Push(c, c.eax);  // 000C4734 push eax
    Push(c, 0x90A8B4u);  // 000C4735 push 0x90A8B4
    CallAt(c, 0x000CB440, 0x000C473F);  // 000C473A call 0x000CB440
    c.esp = c.esp + 0x8u;  // 000C473F add esp, 0x08
    if (c.eax == 0xFFFFFFFFu) goto loc_000C4770;  // 000C4745 jz 0x000C4770
    c.edx = R32(0x90A8E0u);  // 000C4747 mov edx, [0x0090A8E0]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0xF8u));  // 000C474D imul eax, eax, 0xF8
    c.eax = c.eax + c.edx;  // 000C4753 add eax, edx
    if (c.eax == 0) goto loc_000C4770;  // 000C4757 jz 0x000C4770
    c.ecx = R32(c.esp + 0x8u);  // 000C4759 mov ecx, [esp+0x08]
    c.eax = c.eax + 0x5Cu;  // 000C475D add eax, 0x5C
    c.edx = R32(c.eax);  // 000C4760 mov edx, [eax]
    W32(c.ecx, c.edx);  // 000C4762 mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 000C4764 mov edx, [eax+0x04]
    W32(c.ecx + 0x4u, c.edx);  // 000C4767 mov [ecx+0x04], edx
    c.eax = R32(c.eax + 0x8u);  // 000C476A mov eax, [eax+0x08]
    W32(c.ecx + 0x8u, c.eax);  // 000C476D mov [ecx+0x08], eax
loc_000C4770:
    return Ret(c);  // 000C4770 ret
}

// Func_000C4780 (000C4780): not in the symbol list
void Func_000C4780(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 000C4780 mov eax, [esp+0x04]
    Push(c, c.eax);  // 000C4784 push eax
    Push(c, 0x90A8E4u);  // 000C4785 push 0x90A8E4
    CallAt(c, 0x000CB440, 0x000C478F);  // 000C478A call 0x000CB440
    c.esp = c.esp + 0x8u;  // 000C478F add esp, 0x08
    if (c.eax == 0xFFFFFFFFu) goto loc_000C47C0;  // 000C4795 jz 0x000C47C0
    c.edx = R32(0x90A910u);  // 000C4797 mov edx, [0x0090A910]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0xC8u));  // 000C479D imul eax, eax, 0xC8
    c.eax = c.eax + c.edx;  // 000C47A3 add eax, edx
    if (c.eax == 0) goto loc_000C47C0;  // 000C47A7 jz 0x000C47C0
    c.ecx = R32(c.esp + 0x8u);  // 000C47A9 mov ecx, [esp+0x08]
    c.eax = c.eax + 0x5Cu;  // 000C47AD add eax, 0x5C
    c.edx = R32(c.eax);  // 000C47B0 mov edx, [eax]
    W32(c.ecx, c.edx);  // 000C47B2 mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 000C47B4 mov edx, [eax+0x04]
    W32(c.ecx + 0x4u, c.edx);  // 000C47B7 mov [ecx+0x04], edx
    c.eax = R32(c.eax + 0x8u);  // 000C47BA mov eax, [eax+0x08]
    W32(c.ecx + 0x8u, c.eax);  // 000C47BD mov [ecx+0x08], eax
loc_000C47C0:
    return Ret(c);  // 000C47C0 ret
}

// Func_000C4820 (000C4820): not in the symbol list
void Func_000C4820(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 000C4820 mov eax, [esp+0x04]
    Push(c, c.eax);  // 000C4824 push eax
    Push(c, 0x90A8E4u);  // 000C4825 push 0x90A8E4
    CallAt(c, 0x000CB440, 0x000C482F);  // 000C482A call 0x000CB440
    c.esp = c.esp + 0x8u;  // 000C482F add esp, 0x08
    if (c.eax == 0xFFFFFFFFu) goto loc_000C486F;  // 000C4835 jz 0x000C486F
    c.edx = R32(0x90A910u);  // 000C4837 mov edx, [0x0090A910]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0xC8u));  // 000C483D imul eax, eax, 0xC8
    c.eax = c.eax + c.edx;  // 000C4843 add eax, edx
    if (c.eax == 0) goto loc_000C486F;  // 000C4847 jz 0x000C486F
    c.edx = R32(c.esp + 0x8u);  // 000C4849 mov edx, [esp+0x08]
    Push(c, c.esi);  // 000C484D push esi
    c.esi = R32(c.edx);  // 000C484E mov esi, [edx]
    c.ecx = c.eax + 0x68u;  // 000C4850 lea ecx, [eax+0x68]
    W32(c.ecx, c.esi);  // 000C4853 mov [ecx], esi
    c.esi = R32(c.edx + 0x4u);  // 000C4855 mov esi, [edx+0x04]
    W32(c.ecx + 0x4u, c.esi);  // 000C4858 mov [ecx+0x04], esi
    c.edx = R32(c.edx + 0x8u);  // 000C485B mov edx, [edx+0x08]
    W32(c.ecx + 0x8u, c.edx);  // 000C485E mov [ecx+0x08], edx
    W32(c.eax + 0x8u, R32(c.eax + 0x8u) | 0x1C00000u);  // 000C4861 or dword ptr [eax+0x08], 0x1C00000
    c.ecx = R32(c.eax + 0xCu);  // 000C4868 mov ecx, [eax+0x0C]
    W32(c.eax + 0xCu, c.ecx);  // 000C486B mov [eax+0x0C], ecx
    c.esi = Pop(c);  // 000C486E pop esi
loc_000C486F:
    return Ret(c);  // 000C486F ret
}

// Func_000C4870 (000C4870): not in the symbol list
void Func_000C4870(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 000C4870 mov eax, [esp+0x04]
    Push(c, c.eax);  // 000C4874 push eax
    Push(c, 0x90A8B4u);  // 000C4875 push 0x90A8B4
    CallAt(c, 0x000CB440, 0x000C487F);  // 000C487A call 0x000CB440
    c.esp = c.esp + 0x8u;  // 000C487F add esp, 0x08
    if (c.eax == 0xFFFFFFFFu) goto loc_000C48B0;  // 000C4885 jz 0x000C48B0
    c.edx = R32(0x90A8E0u);  // 000C4887 mov edx, [0x0090A8E0]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0xF8u));  // 000C488D imul eax, eax, 0xF8
    c.eax = c.eax + c.edx;  // 000C4893 add eax, edx
    if (c.eax == 0) goto loc_000C48B0;  // 000C4897 jz 0x000C48B0
    c.ecx = R32(c.esp + 0x8u);  // 000C4899 mov ecx, [esp+0x08]
    c.eax = c.eax + 0x68u;  // 000C489D add eax, 0x68
    c.edx = R32(c.eax);  // 000C48A0 mov edx, [eax]
    W32(c.ecx, c.edx);  // 000C48A2 mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 000C48A4 mov edx, [eax+0x04]
    W32(c.ecx + 0x4u, c.edx);  // 000C48A7 mov [ecx+0x04], edx
    c.eax = R32(c.eax + 0x8u);  // 000C48AA mov eax, [eax+0x08]
    W32(c.ecx + 0x8u, c.eax);  // 000C48AD mov [ecx+0x08], eax
loc_000C48B0:
    return Ret(c);  // 000C48B0 ret
}

// Func_000C48C0 (000C48C0): not in the symbol list
void Func_000C48C0(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 000C48C0 mov eax, [esp+0x04]
    Push(c, c.eax);  // 000C48C4 push eax
    Push(c, 0x90A8E4u);  // 000C48C5 push 0x90A8E4
    CallAt(c, 0x000CB440, 0x000C48CF);  // 000C48CA call 0x000CB440
    c.esp = c.esp + 0x8u;  // 000C48CF add esp, 0x08
    if (c.eax == 0xFFFFFFFFu) goto loc_000C4900;  // 000C48D5 jz 0x000C4900
    c.edx = R32(0x90A910u);  // 000C48D7 mov edx, [0x0090A910]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0xC8u));  // 000C48DD imul eax, eax, 0xC8
    c.eax = c.eax + c.edx;  // 000C48E3 add eax, edx
    if (c.eax == 0) goto loc_000C4900;  // 000C48E7 jz 0x000C4900
    c.ecx = R32(c.esp + 0x8u);  // 000C48E9 mov ecx, [esp+0x08]
    c.eax = c.eax + 0x68u;  // 000C48ED add eax, 0x68
    c.edx = R32(c.eax);  // 000C48F0 mov edx, [eax]
    W32(c.ecx, c.edx);  // 000C48F2 mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 000C48F4 mov edx, [eax+0x04]
    W32(c.ecx + 0x4u, c.edx);  // 000C48F7 mov [ecx+0x04], edx
    c.eax = R32(c.eax + 0x8u);  // 000C48FA mov eax, [eax+0x08]
    W32(c.ecx + 0x8u, c.eax);  // 000C48FD mov [ecx+0x08], eax
loc_000C4900:
    return Ret(c);  // 000C4900 ret
}

// Func_000C4A20 (000C4A20): not in the symbol list
void Func_000C4A20(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 000C4A20 mov eax, [esp+0x04]
    Push(c, c.eax);  // 000C4A24 push eax
    Push(c, 0x90A8B4u);  // 000C4A25 push 0x90A8B4
    CallAt(c, 0x000CB440, 0x000C4A2F);  // 000C4A2A call 0x000CB440
    c.esp = c.esp + 0x8u;  // 000C4A2F add esp, 0x08
    if (c.eax == 0xFFFFFFFFu) goto loc_000C4A50;  // 000C4A35 jz 0x000C4A50
    c.edx = R32(0x90A8E0u);  // 000C4A37 mov edx, [0x0090A8E0]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0xF8u));  // 000C4A3D imul eax, eax, 0xF8
    c.eax = c.eax + c.edx;  // 000C4A43 add eax, edx
    if (c.eax == 0) goto loc_000C4A50;  // 000C4A47 jz 0x000C4A50
    c.eax = R32(c.eax + 0xCCu);  // 000C4A49 mov eax, [eax+0xCC]
    return Ret(c);  // 000C4A4F ret
loc_000C4A50:
    c.eax = c.eax | 0xFFFFFFFFu;  // 000C4A50 or eax, 0xFFFFFFFF
    return Ret(c);  // 000C4A53 ret
}

// Func_000C4A60 (000C4A60): not in the symbol list
void Func_000C4A60(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 000C4A60 mov eax, [esp+0x04]
    c.ecx = R32(c.esp + 0x8u);  // 000C4A64 mov ecx, [esp+0x08]
    Push(c, c.eax);  // 000C4A68 push eax
    Push(c, c.ecx);  // 000C4A69 push ecx
    CallAt(c, 0x000C4910, 0x000C4A6F);  // 000C4A6A call 0x000C4910
    c.esp = c.esp + 0x8u;  // 000C4A6F add esp, 0x08
    return Ret(c);  // 000C4A72 ret
}

// Func_000C4A80 (000C4A80): not in the symbol list
void Func_000C4A80(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 000C4A80 mov eax, [esp+0x08]
    Push(c, c.esi);  // 000C4A84 push esi
    Push(c, c.eax);  // 000C4A85 push eax
    Push(c, 0x90A8B4u);  // 000C4A86 push 0x90A8B4
    CallAt(c, 0x000CB440, 0x000C4A90);  // 000C4A8B call 0x000CB440
    c.esp = c.esp + 0x8u;  // 000C4A90 add esp, 0x08
    if (c.eax != 0xFFFFFFFFu) {  // 000C4A96 jz 0x000C4AAA
        c.ecx = R32(0x90A8E0u);  // 000C4A98 mov ecx, [0x0090A8E0]
        c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0xF8u));  // 000C4A9E imul eax, eax, 0xF8
        c.eax = c.eax + c.ecx;  // 000C4AA4 add eax, ecx
        c.esi = c.eax;  // 000C4AA6 mov esi, eax
        goto loc_000C4AAC;  // 000C4AA8 jmp 0x000C4AAC
    }
    c.esi = 0u;  // 000C4AAA xor esi, esi
loc_000C4AAC:
    c.ecx = R32(c.esp + 0x8u);  // 000C4AAC mov ecx, [esp+0x08]
    Push(c, c.ecx);  // 000C4AB0 push ecx
    Push(c, 0x90A8E4u);  // 000C4AB1 push 0x90A8E4
    CallAt(c, 0x000CB440, 0x000C4ABB);  // 000C4AB6 call 0x000CB440
    c.esp = c.esp + 0x8u;  // 000C4ABB add esp, 0x08
    if (c.eax != 0xFFFFFFFFu) {  // 000C4AC1 jz 0x000C4AD3
        c.ecx = R32(0x90A910u);  // 000C4AC3 mov ecx, [0x0090A910]
        c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0xC8u));  // 000C4AC9 imul eax, eax, 0xC8
        c.eax = c.eax + c.ecx;  // 000C4ACF add eax, ecx
        goto loc_000C4AD5;  // 000C4AD1 jmp 0x000C4AD5
    }
    c.eax = 0u;  // 000C4AD3 xor eax, eax
loc_000C4AD5:
    if (c.esi == 0) goto loc_000C4AE7;  // 000C4AD7 jz 0x000C4AE7
    if (c.eax == 0) goto loc_000C4AE7;  // 000C4ADB jz 0x000C4AE7
    W32(c.esi + 0xCCu, 0xFFFFFFFFu);  // 000C4ADD mov dword ptr [esi+0xCC], 0xFFFFFFFF
loc_000C4AE7:
    c.esi = Pop(c);  // 000C4AE7 pop esi
    return Ret(c);  // 000C4AE8 ret
}

// Func_000C5180 (000C5180): not in the symbol list
void Func_000C5180(X86Context& c) {
    Push(c, 0xC41B0u);  // 000C5180 push 0xC41B0
    CallAt(c, 0x000C40C0, 0x000C518A);  // 000C5185 call 0x000C40C0
    c.ecx = Pop(c);  // 000C518A pop ecx
    return Ret(c);  // 000C518B ret
}

// Func_000C5190 (000C5190): not in the symbol list
void Func_000C5190(X86Context& c) {
    Push(c, 0xC4140u);  // 000C5190 push 0xC4140
    CallAt(c, 0x000C40C0, 0x000C519A);  // 000C5195 call 0x000C40C0
    c.ecx = Pop(c);  // 000C519A pop ecx
    return Ret(c);  // 000C519B ret
}

// Func_000C51A0 (000C51A0): not in the symbol list
void Func_000C51A0(X86Context& c) {
    Push(c, 0xC4220u);  // 000C51A0 push 0xC4220
    CallAt(c, 0x000C40C0, 0x000C51AA);  // 000C51A5 call 0x000C40C0
    c.ecx = Pop(c);  // 000C51AA pop ecx
    return Ret(c);  // 000C51AB ret
}

// Func_000C51B0 (000C51B0): not in the symbol list
void Func_000C51B0(X86Context& c) {
    Push(c, 0x0u);  // 000C51B0 push 0x00
    CallAt(c, 0x000C40C0, 0x000C51B7);  // 000C51B2 call 0x000C40C0
    c.esp = c.esp + 0x4u;  // 000C51B7 add esp, 0x04
    return Ret(c);  // 000C51BA ret
}

// Func_000C51C0 (000C51C0): not in the symbol list
void Func_000C51C0(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 000C51C0 mov eax, [esp+0x04]
    Push(c, 0xC3FB0u);  // 000C51C4 push 0xC3FB0
    Push(c, c.eax);  // 000C51C9 push eax
    CallAt(c, 0x000C4030, 0x000C51CF);  // 000C51CA call 0x000C4030
    c.esp = c.esp + 0x8u;  // 000C51CF add esp, 0x08
    return Ret(c);  // 000C51D2 ret
}

// Func_000C51E0 (000C51E0): not in the symbol list
void Func_000C51E0(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 000C51E0 mov eax, [esp+0x04]
    Push(c, 0xC3FF0u);  // 000C51E4 push 0xC3FF0
    Push(c, c.eax);  // 000C51E9 push eax
    CallAt(c, 0x000C4030, 0x000C51EF);  // 000C51EA call 0x000C4030
    c.esp = c.esp + 0x8u;  // 000C51EF add esp, 0x08
    return Ret(c);  // 000C51F2 ret
}

// Func_000C5200 (000C5200): not in the symbol list
void Func_000C5200(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 000C5200 mov eax, [esp+0x04]
    Push(c, 0xC41B0u);  // 000C5204 push 0xC41B0
    Push(c, c.eax);  // 000C5209 push eax
    CallAt(c, 0x000C4030, 0x000C520F);  // 000C520A call 0x000C4030
    c.esp = c.esp + 0x8u;  // 000C520F add esp, 0x08
    return Ret(c);  // 000C5212 ret
}

// Func_000C5220 (000C5220): not in the symbol list
void Func_000C5220(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 000C5220 mov eax, [esp+0x04]
    Push(c, 0xC4140u);  // 000C5224 push 0xC4140
    Push(c, c.eax);  // 000C5229 push eax
    CallAt(c, 0x000C4030, 0x000C522F);  // 000C522A call 0x000C4030
    c.esp = c.esp + 0x8u;  // 000C522F add esp, 0x08
    return Ret(c);  // 000C5232 ret
}

// Func_000C5240 (000C5240): not in the symbol list
void Func_000C5240(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 000C5240 mov eax, [esp+0x04]
    Push(c, 0xC4220u);  // 000C5244 push 0xC4220
    Push(c, c.eax);  // 000C5249 push eax
    CallAt(c, 0x000C4030, 0x000C524F);  // 000C524A call 0x000C4030
    c.esp = c.esp + 0x8u;  // 000C524F add esp, 0x08
    return Ret(c);  // 000C5252 ret
}

// Func_000C5260 (000C5260): not in the symbol list
void Func_000C5260(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 000C5260 mov eax, [esp+0x04]
    Push(c, 0x0u);  // 000C5264 push 0x00
    Push(c, c.eax);  // 000C5266 push eax
    CallAt(c, 0x000C4030, 0x000C526C);  // 000C5267 call 0x000C4030
    c.esp = c.esp + 0x8u;  // 000C526C add esp, 0x08
    return Ret(c);  // 000C526F ret
}

// Func_000C52F0 (000C52F0): not in the symbol list
void Func_000C52F0(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 000C52F0 mov eax, [esp+0x04]
    Push(c, c.eax);  // 000C52F4 push eax
    Push(c, 0x90A8B4u);  // 000C52F5 push 0x90A8B4
    CallAt(c, 0x000CB440, 0x000C52FF);  // 000C52FA call 0x000CB440
    c.esp = c.esp + 0x8u;  // 000C52FF add esp, 0x08
    if (c.eax == 0xFFFFFFFFu) goto loc_000C532D;  // 000C5305 jz 0x000C532D
    c.edx = R32(0x90A8E0u);  // 000C5307 mov edx, [0x0090A8E0]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0xF8u));  // 000C530D imul eax, eax, 0xF8
    c.eax = c.eax + c.edx;  // 000C5313 add eax, edx
    if (c.eax == 0) goto loc_000C532D;  // 000C5317 jz 0x000C532D
    c.ecx = R32(c.eax + 0xF4u);  // 000C5319 mov ecx, [eax+0xF4]
    if (int32_t(c.ecx) > 0) goto loc_000C532D;  // 000C5321 jnle 0x000C532D
    W32(c.eax + 0xF4u, 0xFFFFFFFFu);  // 000C5323 mov dword ptr [eax+0xF4], 0xFFFFFFFF
loc_000C532D:
    return Ret(c);  // 000C532D ret
}

// Func_000C5330 (000C5330): not in the symbol list
void Func_000C5330(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 000C5330 mov eax, [esp+0x04]
    Push(c, 0xC52F0u);  // 000C5334 push 0xC52F0
    Push(c, c.eax);  // 000C5339 push eax
    CallAt(c, 0x000C4030, 0x000C533F);  // 000C533A call 0x000C4030
    c.esp = c.esp + 0x8u;  // 000C533F add esp, 0x08
    return Ret(c);  // 000C5342 ret
}

// Func_000C5350 (000C5350): not in the symbol list
void Func_000C5350(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 000C5350 mov eax, [esp+0x04]
    Push(c, 0xC5270u);  // 000C5354 push 0xC5270
    Push(c, c.eax);  // 000C5359 push eax
    CallAt(c, 0x000C4030, 0x000C535F);  // 000C535A call 0x000C4030
    c.esp = c.esp + 0x8u;  // 000C535F add esp, 0x08
    return Ret(c);  // 000C5362 ret
}

// Func_000C5370 (000C5370): not in the symbol list
void Func_000C5370(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 000C5370 mov eax, [esp+0x04]
    Push(c, 0xC52B0u);  // 000C5374 push 0xC52B0
    Push(c, c.eax);  // 000C5379 push eax
    CallAt(c, 0x000C4030, 0x000C537F);  // 000C537A call 0x000C4030
    c.esp = c.esp + 0x8u;  // 000C537F add esp, 0x08
    return Ret(c);  // 000C5382 ret
}

// Func_000C53C0 (000C53C0): not in the symbol list
void Func_000C53C0(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 000C53C0 mov eax, [esp+0x04]
    Push(c, c.eax);  // 000C53C4 push eax
    Push(c, 0x90A8B4u);  // 000C53C5 push 0x90A8B4
    CallAt(c, 0x000CB440, 0x000C53CF);  // 000C53CA call 0x000CB440
    c.esp = c.esp + 0x8u;  // 000C53CF add esp, 0x08
    if (c.eax == 0xFFFFFFFFu) goto loc_000C53F6;  // 000C53D5 jz 0x000C53F6
    c.edx = R32(0x90A8E0u);  // 000C53D7 mov edx, [0x0090A8E0]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0xF8u));  // 000C53DD imul eax, eax, 0xF8
    c.eax = c.eax + c.edx;  // 000C53E3 add eax, edx
    if (c.eax == 0) goto loc_000C53F6;  // 000C53E7 jz 0x000C53F6
    c.ecx = R32(c.eax + 0xC8u);  // 000C53E9 mov ecx, [eax+0xC8]
    Push(c, c.ecx);  // 000C53EF push ecx
    CallAt(c, 0x000C58B0, 0x000C53F5);  // 000C53F0 call 0x000C58B0
    c.ecx = Pop(c);  // 000C53F5 pop ecx
loc_000C53F6:
    return Ret(c);  // 000C53F6 ret
}

// Func_000C5440 (000C5440): not in the symbol list
void Func_000C5440(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 000C5440 mov eax, [esp+0x04]
    Push(c, c.eax);  // 000C5444 push eax
    Push(c, 0x90A8B4u);  // 000C5445 push 0x90A8B4
    CallAt(c, 0x000CB440, 0x000C544F);  // 000C544A call 0x000CB440
    c.esp = c.esp + 0x8u;  // 000C544F add esp, 0x08
    if (c.eax == 0xFFFFFFFFu) goto loc_000C5478;  // 000C5455 jz 0x000C5478
    c.edx = R32(0x90A8E0u);  // 000C5457 mov edx, [0x0090A8E0]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0xF8u));  // 000C545D imul eax, eax, 0xF8
    c.eax = c.eax + c.edx;  // 000C5463 add eax, edx
    if (c.eax == 0) goto loc_000C5478;  // 000C5467 jz 0x000C5478
    c.ecx = R32(c.eax + 0xC8u);  // 000C5469 mov ecx, [eax+0xC8]
    W32(c.esp + 0x4u, c.ecx);  // 000C546F mov [esp+0x04], ecx
    return Jump(c, 0x000C58B0);  // 000C5473 jmp 0x000C58B0
loc_000C5478:
    return Ret(c);  // 000C5478 ret
}

// Func_000C5480 (000C5480): not in the symbol list
void Func_000C5480(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 000C5480 mov eax, [esp+0x04]
    Push(c, c.eax);  // 000C5484 push eax
    Push(c, 0x90A8B4u);  // 000C5485 push 0x90A8B4
    CallAt(c, 0x000CB440, 0x000C548F);  // 000C548A call 0x000CB440
    c.esp = c.esp + 0x8u;  // 000C548F add esp, 0x08
    if (c.eax != 0xFFFFFFFFu) {  // 000C5495 jz 0x000C54A9
        c.edx = R32(0x90A8E0u);  // 000C5497 mov edx, [0x0090A8E0]
        c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0xF8u));  // 000C549D imul eax, eax, 0xF8
        c.eax = c.eax + c.edx;  // 000C54A3 add eax, edx
        if (c.eax != 0) goto loc_000C54AC;  // 000C54A7 jnz 0x000C54AC
    }
    c.eax = 0u;  // 000C54A9 xor eax, eax
    return Ret(c);  // 000C54AB ret
loc_000C54AC:
    c.eax = uint32_t(R8(c.eax + 0xD6u));  // 000C54AC movzx eax, byte ptr [eax+0xD6]
    c.eax = c.eax >> 4u;  // 000C54B3 shr eax, 0x04
    c.eax = c.eax & 0x1u;  // 000C54B6 and eax, 0x01
    return Ret(c);  // 000C54B9 ret
}

// Func_000C54C0 (000C54C0): not in the symbol list
void Func_000C54C0(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 000C54C0 mov eax, [esp+0x04]
    Push(c, 0xC5400u);  // 000C54C4 push 0xC5400
    Push(c, c.eax);  // 000C54C9 push eax
    CallAt(c, 0x000C4030, 0x000C54CF);  // 000C54CA call 0x000C4030
    c.esp = c.esp + 0x8u;  // 000C54CF add esp, 0x08
    return Ret(c);  // 000C54D2 ret
}

// Func_000C54E0 (000C54E0): not in the symbol list
void Func_000C54E0(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 000C54E0 mov eax, [esp+0x04]
    Push(c, 0xC5440u);  // 000C54E4 push 0xC5440
    Push(c, c.eax);  // 000C54E9 push eax
    CallAt(c, 0x000C4030, 0x000C54EF);  // 000C54EA call 0x000C4030
    c.esp = c.esp + 0x8u;  // 000C54EF add esp, 0x08
    return Ret(c);  // 000C54F2 ret
}

// Func_000C5500 (000C5500): not in the symbol list
void Func_000C5500(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 000C5500 mov eax, [esp+0x04]
    Push(c, c.eax);  // 000C5504 push eax
    CallAt(c, 0x000C4400, 0x000C550A);  // 000C5505 call 0x000C4400
    c.eax = c.eax - 0x3u;  // 000C550A sub eax, 0x03
    c.esp = c.esp + 0x4u;  // 000C550D add esp, 0x04
    c.eax = 0u - c.eax;  // 000C5510 neg eax
    c.eax = (c.eax != 0) ? 0xFFFFFFFFu : 0u;  // 000C5512 sbb eax, eax
    c.eax = c.eax + 1u;  // 000C5514 inc eax
    return Ret(c);  // 000C5515 ret
}

// Func_000C5520 (000C5520): not in the symbol list
void Func_000C5520(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 000C5520 mov eax, [esp+0x04]
    Push(c, c.eax);  // 000C5524 push eax
    CallAt(c, 0x000C4400, 0x000C552A);  // 000C5525 call 0x000C4400
    c.eax = c.eax - 0x4u;  // 000C552A sub eax, 0x04
    c.esp = c.esp + 0x4u;  // 000C552D add esp, 0x04
    c.eax = 0u - c.eax;  // 000C5530 neg eax
    c.eax = (c.eax != 0) ? 0xFFFFFFFFu : 0u;  // 000C5532 sbb eax, eax
    c.eax = c.eax + 1u;  // 000C5534 inc eax
    return Ret(c);  // 000C5535 ret
}

// Func_000C5540 (000C5540): not in the symbol list
void Func_000C5540(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 000C5540 mov eax, [esp+0x04]
    Push(c, c.eax);  // 000C5544 push eax
    CallAt(c, 0x000C4400, 0x000C554A);  // 000C5545 call 0x000C4400
    c.esp = c.esp + 0x4u;  // 000C554A add esp, 0x04
    c.eax = 0u - c.eax;  // 000C554D neg eax
    c.eax = (c.eax != 0) ? 0xFFFFFFFFu : 0u;  // 000C554F sbb eax, eax
    c.eax = c.eax + 1u;  // 000C5551 inc eax
    return Ret(c);  // 000C5552 ret
}

// Func_000C5630 (000C5630): not in the symbol list
void Func_000C5630(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 000C5630 mov eax, [esp+0x08]
    c.ecx = R32(c.esp + 0x4u);  // 000C5634 mov ecx, [esp+0x04]
    Push(c, c.eax);  // 000C5638 push eax
    Push(c, c.ecx);  // 000C5639 push ecx
    CallAt(c, 0x000C5560, 0x000C563F);  // 000C563A call 0x000C5560
    c.esp = c.esp + 0x8u;  // 000C563F add esp, 0x08
    return Ret(c);  // 000C5642 ret
}

// Func_000C5650 (000C5650): not in the symbol list
void Func_000C5650(X86Context& c) {
    SetLow8(c.eax, (c.ecx & 0xFF));  // 000C5650 mov al, cl
    SetLow8(c.eax, (c.eax & 0xFF) >> 1u);  // 000C5652 shr al, 0x01
    SetLow8(c.ecx, (c.ecx & 0xFF) & 0x55u);  // 000C5654 and cl, 0x55
    SetLow8(c.eax, (c.eax & 0xFF) & 0x55u);  // 000C5657 and al, 0x55
    SetLow8(c.eax, (c.eax & 0xFF) + (c.ecx & 0xFF));  // 000C5659 add al, cl
    SetLow8(c.ecx, (c.eax & 0xFF));  // 000C565B mov cl, al
    SetLow8(c.ecx, (c.ecx & 0xFF) >> 2u);  // 000C565D shr cl, 0x02
    SetLow8(c.eax, (c.eax & 0xFF) & 0x33u);  // 000C5660 and al, 0x33
    SetLow8(c.ecx, (c.ecx & 0xFF) & 0x33u);  // 000C5662 and cl, 0x33
    SetLow8(c.ecx, (c.ecx & 0xFF) + (c.eax & 0xFF));  // 000C5665 add cl, al
    c.ecx = (c.ecx & 0xFF);  // 000C5667 movzx ecx, cl
    c.eax = c.ecx;  // 000C566A mov eax, ecx
    c.eax = c.eax >> 4u;  // 000C566C shr eax, 0x04
    c.ecx = c.ecx & 0xFu;  // 000C566F and ecx, 0x0F
    c.eax = c.eax + c.ecx;  // 000C5672 add eax, ecx
    return Ret(c);  // 000C5674 ret
}

// Func_000C5680 (000C5680): not in the symbol list
void Func_000C5680(X86Context& c) {
    c.eax = R32(c.ecx);  // 000C5680 mov eax, [ecx]
    c.edx = R32(c.esp + 0x4u);  // 000C5682 mov edx, [esp+0x04]
    c.ecx = R32(c.ecx + 0x4u);  // 000C5686 mov ecx, [ecx+0x04]
    Push(c, c.esi);  // 000C5689 push esi
    c.esi = R32(c.esp + 0xCu);  // 000C568A mov esi, [esp+0x0C]
    c.eax = c.eax & c.edx;  // 000C568E and eax, edx
    c.ecx = c.ecx & c.esi;  // 000C5690 and ecx, esi
    if (c.eax != c.edx) goto loc_000C56A1;  // 000C5694 jnz 0x000C56A1
    if (c.ecx != c.esi) goto loc_000C56A1;  // 000C5698 jnz 0x000C56A1
    c.eax = 0x1u;  // 000C569A mov eax, 0x01
    c.esi = Pop(c);  // 000C569F pop esi
    return Ret(c);  // 000C56A0 ret
loc_000C56A1:
    c.eax = 0u;  // 000C56A1 xor eax, eax
    c.esi = Pop(c);  // 000C56A3 pop esi
    return Ret(c);  // 000C56A4 ret
}

// Func_000C5910 (000C5910): not in the symbol list
void Func_000C5910(X86Context& c) {
    Push(c, c.esi);  // 000C5910 push esi
    c.esi = R32(c.esp + 0x8u);  // 000C5911 mov esi, [esp+0x08]
    c.ecx = c.esi;  // 000C5915 mov ecx, esi
    c.ecx = c.ecx | 0xFFFFu;  // 000C5917 or ecx, 0xFFFF
    c.edx = 0u;  // 000C591D xor edx, edx
    Push(c, c.edi);  // 000C591F push edi
    c.eax = c.ecx;  // 000C5920 mov eax, ecx
    c.eax = c.eax >> 16u;  // 000C5922 shr eax, 0x10
    c.edi = 0xCu;  // 000C5925 mov edi, 0x0C
    { uint64_t n = ((uint64_t)c.edx << 32) | c.eax; uint32_t d = (uint32_t)c.edi; if (!d) x86_trap(c, 0xC592A, "divide error"); uint64_t q = n / d; if (q > 0xFFFFFFFFull) x86_trap(c, 0xC592A, "divide error"); c.eax = (uint32_t)q; c.edx = (uint32_t)(n % d); }  // 000C592A div edi
    c.eax = 0u;  // 000C592C xor eax, eax
    c.edx = c.edx << 5u;  // 000C592E shl edx, 0x05
    c.edx = c.edx + 0x8BD770u;  // 000C5931 add edx, 0x8BD770
    SetLow8(c.eax, (R32(c.edx) != c.ecx) ? 1u : 0u);  // 000C5939 setnz al
    c.eax = c.eax - 1u;  // 000C593C dec eax
    c.eax = c.eax & c.edx;  // 000C593D and eax, edx
    if (c.eax == 0) goto loc_000C595C;  // 000C593F jz 0x000C595C
    if (R32(c.eax + 0x4u) != 0x3u) goto loc_000C595C;  // 000C5945 jnz 0x000C595C
    c.eax = R32(c.eax + 0x18u);  // 000C5947 mov eax, [eax+0x18]
    c.edx = R32(c.eax + 0x40u);  // 000C594A mov edx, [eax+0x40]
    c.esi = c.esi & 0xFFFFu;  // 000C594D and esi, 0xFFFF
    if (c.esi > c.edx) goto loc_000C595C;  // 000C5955 jnbe 0x000C595C
    c.edi = Pop(c);  // 000C5957 pop edi
    c.eax = c.ecx;  // 000C5958 mov eax, ecx
    c.esi = Pop(c);  // 000C595A pop esi
    return Ret(c);  // 000C595B ret
loc_000C595C:
    c.edi = Pop(c);  // 000C595C pop edi
    c.eax = c.eax | 0xFFFFFFFFu;  // 000C595D or eax, 0xFFFFFFFF
    c.esi = Pop(c);  // 000C5960 pop esi
    return Ret(c);  // 000C5961 ret
}

// Func_000C5A30 (000C5A30): not in the symbol list
void Func_000C5A30(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 000C5A30 mov eax, [esp+0x04]
    Push(c, c.eax);  // 000C5A34 push eax
    CallAt(c, 0x000C58B0, 0x000C5A3A);  // 000C5A35 call 0x000C58B0
    c.ecx = c.eax;  // 000C5A3A mov ecx, eax
    c.esp = c.esp + 0x4u;  // 000C5A3C add esp, 0x04
    if (c.ecx != 0) {  // 000C5A41 jz 0x000C5A55
        c.eax = R32(c.ecx + 0xCu);  // 000C5A43 mov eax, [ecx+0x0C]
        c.ecx = uint32_t(R16(c.ecx + 0x20u));  // 000C5A46 movzx ecx, word ptr [ecx+0x20]
        c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x3E8u));  // 000C5A4A imul eax, eax, 0x3E8
        c.edx = 0u;  // 000C5A50 xor edx, edx
        { uint64_t n = ((uint64_t)c.edx << 32) | c.eax; uint32_t d = (uint32_t)c.ecx; if (!d) x86_trap(c, 0xC5A52, "divide error"); uint64_t q = n / d; if (q > 0xFFFFFFFFull) x86_trap(c, 0xC5A52, "divide error"); c.eax = (uint32_t)q; c.edx = (uint32_t)(n % d); }  // 000C5A52 div ecx
        return Ret(c);  // 000C5A54 ret
    }
    c.eax = 0u;  // 000C5A55 xor eax, eax
    return Ret(c);  // 000C5A57 ret
}

// Func_000C5A60 (000C5A60): not in the symbol list
void Func_000C5A60(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 000C5A60 mov eax, [esp+0x04]
    Push(c, c.eax);  // 000C5A64 push eax
    CallAt(c, 0x000C58B0, 0x000C5A6A);  // 000C5A65 call 0x000C58B0
    c.esp = c.esp + 0x4u;  // 000C5A6A add esp, 0x04
    if (c.eax != 0) {  // 000C5A6F jz 0x000C5A7B
        c.eax = uint32_t(R8(c.eax + 0x5u));  // 000C5A71 movzx eax, byte ptr [eax+0x05]
        c.eax = c.eax >> 1u;  // 000C5A75 shr eax, 0x01
        c.eax = c.eax & 0x1u;  // 000C5A77 and eax, 0x01
        return Ret(c);  // 000C5A7A ret
    }
    c.eax = 0u;  // 000C5A7B xor eax, eax
    return Ret(c);  // 000C5A7D ret
}

// Func_000C5AA0 (000C5AA0): not in the symbol list
void Func_000C5AA0(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 000C5AA0 mov eax, [esp+0x04]
    Push(c, c.eax);  // 000C5AA4 push eax
    CallAt(c, 0x000C58B0, 0x000C5AAA);  // 000C5AA5 call 0x000C58B0
    c.esp = c.esp + 0x4u;  // 000C5AAA add esp, 0x04
    if (c.eax != 0) {  // 000C5AAF jz 0x000C5AE3
        SetLow8(c.ecx, uint32_t(R8(c.eax + 0x6u)));  // 000C5AB1 mov cl, byte ptr [eax+0x06]
        if ((c.ecx & 0xFF) != 0) {  // 000C5AB6 jz 0x000C5ADD
            SetLow8(c.eax, (c.ecx & 0xFF));  // 000C5AB8 mov al, cl
            SetLow8(c.eax, (c.eax & 0xFF) >> 1u);  // 000C5ABA shr al, 0x01
            SetLow8(c.ecx, (c.ecx & 0xFF) & 0x55u);  // 000C5ABC and cl, 0x55
            SetLow8(c.eax, (c.eax & 0xFF) & 0x55u);  // 000C5ABF and al, 0x55
            SetLow8(c.eax, (c.eax & 0xFF) + (c.ecx & 0xFF));  // 000C5AC1 add al, cl
            SetLow8(c.ecx, (c.eax & 0xFF));  // 000C5AC3 mov cl, al
            SetLow8(c.ecx, (c.ecx & 0xFF) >> 2u);  // 000C5AC5 shr cl, 0x02
            SetLow8(c.ecx, (c.ecx & 0xFF) & 0x33u);  // 000C5AC8 and cl, 0x33
            SetLow8(c.eax, (c.eax & 0xFF) & 0x33u);  // 000C5ACB and al, 0x33
            SetLow8(c.ecx, (c.ecx & 0xFF) + (c.eax & 0xFF));  // 000C5ACD add cl, al
            c.ecx = (c.ecx & 0xFF);  // 000C5ACF movzx ecx, cl
            c.eax = c.ecx;  // 000C5AD2 mov eax, ecx
            c.eax = c.eax >> 4u;  // 000C5AD4 shr eax, 0x04
            c.ecx = c.ecx & 0xFu;  // 000C5AD7 and ecx, 0x0F
            c.eax = c.eax + c.ecx;  // 000C5ADA add eax, ecx
            return Ret(c);  // 000C5ADC ret
        }
        c.eax = 0x1u;  // 000C5ADD mov eax, 0x01
        return Ret(c);  // 000C5AE2 ret
    }
    c.eax = 0u;  // 000C5AE3 xor eax, eax
    return Ret(c);  // 000C5AE5 ret
}

// Func_000C5AF0 (000C5AF0): not in the symbol list
void Func_000C5AF0(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 000C5AF0 mov eax, [esp+0x04]
    Push(c, c.eax);  // 000C5AF4 push eax
    CallAt(c, 0x000C58B0, 0x000C5AFA);  // 000C5AF5 call 0x000C58B0
    c.esp = c.esp + 0x4u;  // 000C5AFA add esp, 0x04
    if (c.eax != 0) {  // 000C5AFF jz 0x000C5B0C
        c.eax = uint32_t(R8(c.eax + 0x5u));  // 000C5B01 movzx eax, byte ptr [eax+0x05]
        c.eax = c.eax >> 5u;  // 000C5B05 shr eax, 0x05
        c.eax = c.eax & 0x1u;  // 000C5B08 and eax, 0x01
        return Ret(c);  // 000C5B0B ret
    }
    c.eax = 0u;  // 000C5B0C xor eax, eax
    return Ret(c);  // 000C5B0E ret
}

// Func_000C5B10 (000C5B10): not in the symbol list
void Func_000C5B10(X86Context& c) {
    c.ecx = 0x8BD774u;  // 000C5B10 mov ecx, 0x8BD774
loc_000C5B15:
    c.eax = R32(c.ecx);  // 000C5B15 mov eax, [ecx]
    if (c.eax == 0x2u) goto loc_000C5B32;  // 000C5B1A jz 0x000C5B32
    if (c.eax == 0x1u) goto loc_000C5B32;  // 000C5B1F jz 0x000C5B32
    c.ecx = c.ecx + 0x20u;  // 000C5B21 add ecx, 0x20
    if (int32_t(c.ecx) < int32_t(0x8BD8F4u)) goto loc_000C5B15;  // 000C5B2A jl 0x000C5B15
    c.eax = 0x1u;  // 000C5B2C mov eax, 0x01
    return Ret(c);  // 000C5B31 ret
loc_000C5B32:
    c.eax = 0u;  // 000C5B32 xor eax, eax
    return Ret(c);  // 000C5B34 ret
}

// Func_000C5B40 (000C5B40): not in the symbol list
void Func_000C5B40(X86Context& c) {
    c.eax = 0u;  // 000C5B40 xor eax, eax
    c.ecx = 0x8BD794u;  // 000C5B42 mov ecx, 0x8BD794
loc_000C5B47:
    c.edx = R32(c.ecx - 0x20u);  // 000C5B47 mov edx, [ecx-0x20]
    if (c.edx != 0) {  // 000C5B4C jz 0x000C5B4F
        c.eax = c.eax + 1u;  // 000C5B4E inc eax
    }
    if (R32(c.ecx) != 0x0u) {  // 000C5B52 jz 0x000C5B55
        c.eax = c.eax + 1u;  // 000C5B54 inc eax
    }
    c.edx = R32(c.ecx + 0x20u);  // 000C5B55 mov edx, [ecx+0x20]
    if (c.edx != 0) {  // 000C5B5A jz 0x000C5B5D
        c.eax = c.eax + 1u;  // 000C5B5C inc eax
    }
    c.edx = R32(c.ecx + 0x40u);  // 000C5B5D mov edx, [ecx+0x40]
    if (c.edx != 0) {  // 000C5B62 jz 0x000C5B65
        c.eax = c.eax + 1u;  // 000C5B64 inc eax
    }
    c.edx = R32(c.ecx + 0x60u);  // 000C5B65 mov edx, [ecx+0x60]
    if (c.edx != 0) {  // 000C5B6A jz 0x000C5B6D
        c.eax = c.eax + 1u;  // 000C5B6C inc eax
    }
    c.edx = R32(c.ecx + 0x80u);  // 000C5B6D mov edx, [ecx+0x80]
    if (c.edx != 0) {  // 000C5B75 jz 0x000C5B78
        c.eax = c.eax + 1u;  // 000C5B77 inc eax
    }
    c.ecx = c.ecx + 0xC0u;  // 000C5B78 add ecx, 0xC0
    if (int32_t(c.ecx) < int32_t(0x8BD914u)) goto loc_000C5B47;  // 000C5B84 jl 0x000C5B47
    return Ret(c);  // 000C5B86 ret
}

// Func_000C5C60 (000C5C60): not in the symbol list
void Func_000C5C60(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 000C5C60 mov ecx, [esp+0x04]
    c.edx = 0u;  // 000C5C64 xor edx, edx
    Push(c, c.esi);  // 000C5C66 push esi
    c.eax = c.ecx;  // 000C5C67 mov eax, ecx
    c.eax = c.eax >> 16u;  // 000C5C69 shr eax, 0x10
    c.esi = 0xCu;  // 000C5C6C mov esi, 0x0C
    { uint64_t n = ((uint64_t)c.edx << 32) | c.eax; uint32_t d = (uint32_t)c.esi; if (!d) x86_trap(c, 0xC5C71, "divide error"); uint64_t q = n / d; if (q > 0xFFFFFFFFull) x86_trap(c, 0xC5C71, "divide error"); c.eax = (uint32_t)q; c.edx = (uint32_t)(n % d); }  // 000C5C71 div esi
    c.eax = 0u;  // 000C5C73 xor eax, eax
    c.edx = c.edx << 5u;  // 000C5C75 shl edx, 0x05
    c.edx = c.edx + 0x8BD770u;  // 000C5C78 add edx, 0x8BD770
    SetLow8(c.eax, (R32(c.edx) != c.ecx) ? 1u : 0u);  // 000C5C80 setnz al
    c.esi = Pop(c);  // 000C5C83 pop esi
    c.eax = c.eax - 1u;  // 000C5C84 dec eax
    c.eax = c.eax & c.edx;  // 000C5C85 and eax, edx
    if (c.eax == 0) goto loc_000C5C93;  // 000C5C87 jz 0x000C5C93
    if (R32(c.eax + 0x4u) != 0x3u) goto loc_000C5C93;  // 000C5C8D jnz 0x000C5C93
    c.eax = R32(c.eax + 0x18u);  // 000C5C8F mov eax, [eax+0x18]
    return Ret(c);  // 000C5C92 ret
loc_000C5C93:
    c.eax = 0u;  // 000C5C93 xor eax, eax
    return Ret(c);  // 000C5C95 ret
}

// Func_000C61A0 (000C61A0): not in the symbol list
void Func_000C61A0(X86Context& c) {
    c.xmm[0] = X86Xmm{};  // 000C61A0 xorps xmm0, xmm0
    W32(c.eax, c.xmm[0].u[0]);  // 000C61A3 movss [eax], xmm0
    W32(c.eax + 0x4u, c.xmm[0].u[0]);  // 000C61A7 movss [eax+0x04], xmm0
    W32(c.eax + 0x8u, c.xmm[0].u[0]);  // 000C61AC movss [eax+0x08], xmm0
    return Ret(c);  // 000C61B1 ret
}

// Func_000C61C0 (000C61C0): not in the symbol list
void Func_000C61C0(X86Context& c) {
    c.edx = R32(c.ecx);  // 000C61C0 mov edx, [ecx]
    W32(c.eax, c.edx);  // 000C61C2 mov [eax], edx
    c.edx = R32(c.ecx + 0x4u);  // 000C61C4 mov edx, [ecx+0x04]
    W32(c.eax + 0x4u, c.edx);  // 000C61C7 mov [eax+0x04], edx
    c.ecx = R32(c.ecx + 0x8u);  // 000C61CA mov ecx, [ecx+0x08]
    W32(c.eax + 0x8u, c.ecx);  // 000C61CD mov [eax+0x08], ecx
    return Ret(c);  // 000C61D0 ret
}

// Func_000C61E0 (000C61E0): not in the symbol list
void Func_000C61E0(X86Context& c) {
    LoadSS(c, 3, R32(c.eax));  // 000C61E0 movss xmm3, dword ptr [eax]
    LoadSS(c, 2, R32(c.eax + 0x4u));  // 000C61E4 movss xmm2, dword ptr [eax+0x04]
    LoadSS(c, 1, R32(c.eax + 0x8u));  // 000C61E9 movss xmm1, dword ptr [eax+0x08]
    c.xmm[0] = c.xmm[3];  // 000C61EE movaps xmm0, xmm3
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 000C61F1 mulss xmm0, xmm3
    c.xmm[3] = c.xmm[2];  // 000C61F5 movaps xmm3, xmm2
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 000C61F8 mulss xmm3, xmm2
    c.xmm[2] = c.xmm[1];  // 000C61FC movaps xmm2, xmm1
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 000C61FF addss xmm0, xmm3
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 000C6203 mulss xmm2, xmm1
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 000C6207 addss xmm0, xmm2
    return Ret(c);  // 000C620B ret
}

// Func_000C6210 (000C6210): not in the symbol list
void Func_000C6210(X86Context& c) {
    x87_push(c, double(F(c.eax + 0x8u)));  // 000C6210 fld [eax+0x08]
    x87_push(c, double(F(c.eax + 0x4u)));  // 000C6213 fld [eax+0x04]
    x87_push(c, double(F(c.eax)));  // 000C6216 fld [eax]
    { double v = ST(c, 0); x87_push(c, v); }  // 000C6218 fld st0
    { double s = ST(c, 1); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s)); }  // 000C621A fmul st0, st1
    { double v = ST(c, 2); x87_push(c, v); }  // 000C621C fld st2
    { double s = ST(c, 3); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s)); }  // 000C621E fmul st0, st3
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, X87Add(d, s)); x87_pop(c); }  // 000C6220 faddp st1, st0
    { double v = ST(c, 3); x87_push(c, v); }  // 000C6222 fld st3
    { double s = ST(c, 4); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s)); }  // 000C6224 fmul st0, st4
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, X87Add(d, s)); x87_pop(c); }  // 000C6226 faddp st1, st0
    { ST(c, 0) = x87_prec(c, std::sqrt(ST(c, 0))); }  // 000C6228 fsqrt
    { ST(c, 3) = ST(c, 0); x87_pop(c); }  // 000C622A fstp st3
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 000C622C fstp st0
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 000C622E fstp st0
    return Ret(c);  // 000C6230 ret
}

// Func_000C62D0 (000C62D0): not in the symbol list
void Func_000C62D0(X86Context& c) {
    c.ecx = c.eax;  // 000C62D0 mov ecx, eax
    return Jump(c, 0x000C6240);  // 000C62D2 jmp 0x000C6240
}

// Func_000C63B0 (000C63B0): not in the symbol list
void Func_000C63B0(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 000C63B0 mov eax, [esp+0x04]
    Push(c, c.esi);  // 000C63B4 push esi
    Push(c, c.eax);  // 000C63B5 push eax
    CallAt(c, 0x000C62E0, 0x000C63BB);  // 000C63B6 call 0x000C62E0
    c.esi = c.eax;  // 000C63BB mov esi, eax
    c.esp = c.esp + 0x4u;  // 000C63BD add esp, 0x04
    if (c.esi != 0) {  // 000C63C2 jz 0x000C63F7
        Push(c, c.edi);  // 000C63C4 push edi
        c.edi = R32(c.esp + 0x10u);  // 000C63C5 mov edi, [esp+0x10]
        if (c.edi < 0x2Eu) {  // 000C63CC jnb 0x000C63F6
            c.eax = 0x1u;  // 000C63CE mov eax, 0x01
            c.edx = 0u;  // 000C63D3 xor edx, edx
            c.ecx = c.edi;  // 000C63D5 mov ecx, edi
            CallAt(c, 0x001F1220, 0x000C63DC);  // 000C63D7 call 0x001F1220
            c.ecx = R32(c.esi);  // 000C63DC mov ecx, [esi]
            LoadSS(c, 0, R32(c.esp + 0x14u));  // 000C63DE movss xmm0, dword ptr [esp+0x14]
            c.ecx = c.ecx | c.eax;  // 000C63E4 or ecx, eax
            c.eax = R32(c.esi + 0x4u);  // 000C63E6 mov eax, [esi+0x04]
            c.eax = c.eax | c.edx;  // 000C63E9 or eax, edx
            W32(c.esi, c.ecx);  // 000C63EB mov [esi], ecx
            W32(c.esi + 0x4u, c.eax);  // 000C63ED mov [esi+0x04], eax
            W32(c.esi + c.edi * 4 + 0x8u, c.xmm[0].u[0]);  // 000C63F0 movss [esi+edi*4+0x08], xmm0
        }
        c.edi = Pop(c);  // 000C63F6 pop edi
    }
    c.esi = Pop(c);  // 000C63F7 pop esi
    return Ret(c);  // 000C63F8 ret
}

// Func_000C6400 (000C6400): not in the symbol list
void Func_000C6400(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 000C6400 mov eax, [esp+0x04]
    Push(c, c.eax);  // 000C6404 push eax
    CallAt(c, 0x000C62E0, 0x000C640A);  // 000C6405 call 0x000C62E0
    c.esp = c.esp + 0x4u;  // 000C640A add esp, 0x04
    if (c.eax != 0) {  // 000C640F jz 0x000C641A
        c.ecx = R32(c.esp + 0x8u);  // 000C6411 mov ecx, [esp+0x08]
        if (c.ecx < 0x2Eu) goto loc_000C641F;  // 000C6418 jb 0x000C641F
    }
    x87_push(c, double(F(c.esp + 0xCu)));  // 000C641A fld [esp+0x0C]
    return Ret(c);  // 000C641E ret
loc_000C641F:
    x87_push(c, double(F(c.eax + c.ecx * 4u + 0x8u)));  // 000C641F fld [eax+ecx*4+0x08]
    return Ret(c);  // 000C6423 ret
}

// Func_000C6430 (000C6430): not in the symbol list
void Func_000C6430(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 000C6430 mov eax, [esp+0x04]
    Push(c, c.eax);  // 000C6434 push eax
    CallAt(c, 0x000C62E0, 0x000C643A);  // 000C6435 call 0x000C62E0
    c.esp = c.esp + 0x4u;  // 000C643A add esp, 0x04
    if (c.eax != 0) {  // 000C643F jz 0x000C6459
        c.ecx = R32(c.eax);  // 000C6441 mov ecx, [eax]
        LoadSS(c, 0, R32(c.esp + 0x8u));  // 000C6443 movss xmm0, dword ptr [esp+0x08]
        c.ecx = c.ecx | 0x1u;  // 000C6449 or ecx, 0x01
        W32(c.eax, c.ecx);  // 000C644C mov [eax], ecx
        c.ecx = R32(c.eax + 0x4u);  // 000C644E mov ecx, [eax+0x04]
        W32(c.eax + 0x4u, c.ecx);  // 000C6451 mov [eax+0x04], ecx
        W32(c.eax + 0x8u, c.xmm[0].u[0]);  // 000C6454 movss [eax+0x08], xmm0
    }
    return Ret(c);  // 000C6459 ret
}

// Func_000C6460 (000C6460): not in the symbol list
void Func_000C6460(X86Context& c) {
    Push(c, c.ecx);  // 000C6460 push ecx
    c.eax = R32(c.esp + 0x8u);  // 000C6461 mov eax, [esp+0x08]
    Push(c, c.eax);  // 000C6465 push eax
    CallAt(c, 0x000C62E0, 0x000C646B);  // 000C6466 call 0x000C62E0
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 000C646B movss xmm0, dword ptr [esp+0x10]
    c.esp = c.esp + 0x4u;  // 000C6471 add esp, 0x04
    if (c.eax != 0) {  // 000C6476 jz 0x000C647D
        LoadSS(c, 0, R32(c.eax + 0x8u));  // 000C6478 movss xmm0, dword ptr [eax+0x08]
    }
    W32(c.esp, c.xmm[0].u[0]);  // 000C647D movss [esp], xmm0
    x87_push(c, double(F(c.esp)));  // 000C6482 fld [esp]
    c.ecx = Pop(c);  // 000C6485 pop ecx
    return Ret(c);  // 000C6486 ret
}

// Func_000C6500 (000C6500): not in the symbol list
void Func_000C6500(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 000C6500 mov eax, [esp+0x04]
    LoadSS(c, 0, R32(c.eax + 0xCu));  // 000C6504 movss xmm0, dword ptr [eax+0x0C]
    W32(0x8BDA6Cu, c.xmm[0].u[0]);  // 000C6509 movss [0x008BDA6C], xmm0
    LoadSS(c, 0, R32(c.eax + 0x1Cu));  // 000C6511 movss xmm0, dword ptr [eax+0x1C]
    W32(0x8BDA70u, c.xmm[0].u[0]);  // 000C6516 movss [0x008BDA70], xmm0
    LoadSS(c, 0, R32(c.eax + 0x2Cu));  // 000C651E movss xmm0, dword ptr [eax+0x2C]
    W32(0x8BDA74u, c.xmm[0].u[0]);  // 000C6523 movss [0x008BDA74], xmm0
    LoadSS(c, 0, R32(c.eax + 0x10u));  // 000C652B movss xmm0, dword ptr [eax+0x10]
    W32(0x8BDAE4u, c.xmm[0].u[0]);  // 000C6530 movss [0x008BDAE4], xmm0
    LoadSS(c, 0, R32(c.eax + 0x14u));  // 000C6538 movss xmm0, dword ptr [eax+0x14]
    W32(0x8BDAE8u, c.xmm[0].u[0]);  // 000C653D movss [0x008BDAE8], xmm0
    LoadSS(c, 0, R32(c.eax + 0x18u));  // 000C6545 movss xmm0, dword ptr [eax+0x18]
    W32(0x8BDAF0u, c.xmm[0].u[0]);  // 000C654A movss [0x008BDAF0], xmm0
    LoadSS(c, 0, R32(c.eax + 0x20u));  // 000C6552 movss xmm0, dword ptr [eax+0x20]
    W32(0x8BDAD8u, c.xmm[0].u[0]);  // 000C6557 movss [0x008BDAD8], xmm0
    LoadSS(c, 0, R32(c.eax + 0x24u));  // 000C655F movss xmm0, dword ptr [eax+0x24]
    W32(0x8BDADCu, c.xmm[0].u[0]);  // 000C6564 movss [0x008BDADC], xmm0
    LoadSS(c, 0, R32(c.eax + 0x28u));  // 000C656C movss xmm0, dword ptr [eax+0x28]
    c.ecx = 0x8BDAD8u;  // 000C6571 mov ecx, 0x8BDAD8
    c.eax = c.ecx;  // 000C6576 mov eax, ecx
    W32(0x8BDAE4u, c.xmm[0].u[0]);  // 000C6578 movss [0x008BDAE4], xmm0
    CallAt(c, 0x000C6240, 0x000C6585);  // 000C6580 call 0x000C6240
    c.ecx = 0x8BDAE4u;  // 000C6585 mov ecx, 0x8BDAE4
    c.eax = c.ecx;  // 000C658A mov eax, ecx
    CallAt(c, 0x000C6240, 0x000C6591);  // 000C658C call 0x000C6240
    c.ecx = R32(0x8BDA18u);  // 000C6591 mov ecx, [0x008BDA18]
    c.eax = R32(0x8BDA1Cu);  // 000C6597 mov eax, [0x008BDA1C]
    c.ecx = c.ecx | 0x380000u;  // 000C659C or ecx, 0x380000
    c.eax = c.eax | 0xFC000u;  // 000C65A2 or eax, 0xFC000
    W32(0x8BDA18u, c.ecx);  // 000C65A7 mov [0x008BDA18], ecx
    W32(0x8BDA1Cu, c.eax);  // 000C65AD mov [0x008BDA1C], eax
    return Ret(c);  // 000C65B2 ret
}

// Func_000C6600 (000C6600): not in the symbol list
void Func_000C6600(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 000C6600 mov eax, [esp+0x04]
    c.ecx = R32(c.eax);  // 000C6604 mov ecx, [eax]
    W32(0x8BDA78u, c.ecx);  // 000C6606 mov [0x008BDA78], ecx
    c.edx = R32(c.eax + 0x4u);  // 000C660C mov edx, [eax+0x04]
    c.ecx = R32(0x8BDA1Cu);  // 000C660F mov ecx, [0x008BDA1C]
    W32(0x8BDA7Cu, c.edx);  // 000C6615 mov [0x008BDA7C], edx
    c.eax = R32(c.eax + 0x8u);  // 000C661B mov eax, [eax+0x08]
    W32(0x8BDA80u, c.eax);  // 000C661E mov [0x008BDA80], eax
    W32(0x8BDA18u, R32(0x8BDA18u) | 0x1C00000u);  // 000C6623 or dword ptr [0x008BDA18], 0x1C00000
    W32(0x8BDA1Cu, c.ecx);  // 000C662D mov [0x008BDA1C], ecx
    return Ret(c);  // 000C6633 ret
}

// Func_000C66B0 (000C66B0): not in the symbol list
void Func_000C66B0(X86Context& c) {
    SetLow8(c.eax, (c.ecx & 0xFF));  // 000C66B0 mov al, cl
    SetLow8(c.eax, (c.eax & 0xFF) >> 1u);  // 000C66B2 shr al, 0x01
    SetLow8(c.ecx, (c.ecx & 0xFF) & 0x55u);  // 000C66B4 and cl, 0x55
    SetLow8(c.eax, (c.eax & 0xFF) & 0x55u);  // 000C66B7 and al, 0x55
    SetLow8(c.eax, (c.eax & 0xFF) + (c.ecx & 0xFF));  // 000C66B9 add al, cl
    SetLow8(c.ecx, (c.eax & 0xFF));  // 000C66BB mov cl, al
    SetLow8(c.ecx, (c.ecx & 0xFF) >> 2u);  // 000C66BD shr cl, 0x02
    SetLow8(c.eax, (c.eax & 0xFF) & 0x33u);  // 000C66C0 and al, 0x33
    SetLow8(c.ecx, (c.ecx & 0xFF) & 0x33u);  // 000C66C2 and cl, 0x33
    SetLow8(c.ecx, (c.ecx & 0xFF) + (c.eax & 0xFF));  // 000C66C5 add cl, al
    c.ecx = (c.ecx & 0xFF);  // 000C66C7 movzx ecx, cl
    c.eax = c.ecx;  // 000C66CA mov eax, ecx
    c.eax = c.eax >> 4u;  // 000C66CC shr eax, 0x04
    c.ecx = c.ecx & 0xFu;  // 000C66CF and ecx, 0x0F
    c.eax = c.eax + c.ecx;  // 000C66D2 add eax, ecx
    return Ret(c);  // 000C66D4 ret
}

// Func_000C66E0 (000C66E0): not in the symbol list
void Func_000C66E0(X86Context& c) {
    if ((c.ecx & 0xFF) != 0) {  // 000C66E2 jz 0x000C6709
        SetLow8(c.eax, (c.ecx & 0xFF));  // 000C66E4 mov al, cl
        SetLow8(c.eax, (c.eax & 0xFF) >> 1u);  // 000C66E6 shr al, 0x01
        SetLow8(c.ecx, (c.ecx & 0xFF) & 0x55u);  // 000C66E8 and cl, 0x55
        SetLow8(c.eax, (c.eax & 0xFF) & 0x55u);  // 000C66EB and al, 0x55
        SetLow8(c.eax, (c.eax & 0xFF) + (c.ecx & 0xFF));  // 000C66ED add al, cl
        SetLow8(c.ecx, (c.eax & 0xFF));  // 000C66EF mov cl, al
        SetLow8(c.ecx, (c.ecx & 0xFF) >> 2u);  // 000C66F1 shr cl, 0x02
        SetLow8(c.ecx, (c.ecx & 0xFF) & 0x33u);  // 000C66F4 and cl, 0x33
        SetLow8(c.eax, (c.eax & 0xFF) & 0x33u);  // 000C66F7 and al, 0x33
        SetLow8(c.ecx, (c.ecx & 0xFF) + (c.eax & 0xFF));  // 000C66F9 add cl, al
        c.ecx = (c.ecx & 0xFF);  // 000C66FB movzx ecx, cl
        c.eax = c.ecx;  // 000C66FE mov eax, ecx
        c.eax = c.eax & 0xFu;  // 000C6700 and eax, 0x0F
        c.ecx = c.ecx >> 4u;  // 000C6703 shr ecx, 0x04
        c.eax = c.eax + c.ecx;  // 000C6706 add eax, ecx
        return Ret(c);  // 000C6708 ret
    }
    c.eax = 0x1u;  // 000C6709 mov eax, 0x01
    return Ret(c);  // 000C670E ret
}

// Func_000C6750 (000C6750): not in the symbol list
void Func_000C6750(X86Context& c) {
    LoadSS(c, 1, R32(0x83ED50u));  // 000C6750 movss xmm1, dword ptr [0x0083ED50]
    LoadSS(c, 0, R32(c.esp + 0x4u));  // 000C6758 movss xmm0, dword ptr [esp+0x04]
    if (!(c.xmm[1].f[0] > c.xmm[0].f[0])) {  // 000C6761 jnbe 0x000C6770
        LoadSS(c, 1, R32(0x83EB20u));  // 000C6763 movss xmm1, dword ptr [0x0083EB20]
        if (!(c.xmm[0].f[0] > c.xmm[1].f[0])) goto loc_000C6776;  // 000C676E jbe 0x000C6776
    }
    W32(c.esp + 0x4u, c.xmm[1].u[0]);  // 000C6770 movss [esp+0x04], xmm1
loc_000C6776:
    x87_push(c, double(F(c.esp + 0x4u)));  // 000C6776 fld [esp+0x04]
    { x87_push(c, 0.301029995663981195214); }  // 000C677A fldlg2
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 000C677C fxch st1
    { double v = ST(c, 1) * std::log2(ST(c, 0)); x87_pop(c); ST(c, 0) = v; }  // 000C677E fyl2x
    { uint32_t ea = (uint32_t)(0x83ECC8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 000C6780 fmul [0x0083ECC8]
    return Jump(c, 0x001F0BF4);  // 000C6786 jmp 0x001F0BF4
}

// Func_000C71C0 (000C71C0): not in the symbol list
void Func_000C71C0(X86Context& c) {
    c.eax = R32(c.ecx + 0x5Cu);  // 000C71C0 mov eax, [ecx+0x5C]
    if (c.eax == 0xFFFFFFFFu) goto loc_000C71ED;  // 000C71C6 jz 0x000C71ED
    c.edx = c.eax + c.eax * 2;  // 000C71C8 lea edx, [eax+eax*2]
    if (R32(c.ecx + c.edx * 4 + 0x38u) == 0x8000000Au) goto loc_000C71ED;  // 000C71D3 jz 0x000C71ED
    c.edx = c.eax + c.eax * 2 + 0xFu;  // 000C71D5 lea edx, [eax+eax*2+0x0F]
    if (R32(c.ecx + c.edx * 4) != 0x1u) goto loc_000C71ED;  // 000C71DD jnz 0x000C71ED
    c.ecx = R32(c.esp + 0x4u);  // 000C71DF mov ecx, [esp+0x04]
    W32(c.ecx, c.eax);  // 000C71E3 mov [ecx], eax
    c.eax = 0x1u;  // 000C71E5 mov eax, 0x01
    return Ret(c, 0x4);  // 000C71EA ret 0x04
loc_000C71ED:
    c.eax = 0u;  // 000C71ED xor eax, eax
    c.ecx = c.ecx + 0x38u;  // 000C71EF add ecx, 0x38
loc_000C71F2:
    if (R32(c.ecx) == 0x8000000Au) {  // 000C71F8 jnz 0x000C7208
        c.eax = c.eax + 1u;  // 000C71FA inc eax
        c.ecx = c.ecx + 0xCu;  // 000C71FB add ecx, 0x0C
        if (int32_t(c.eax) < int32_t(0x2u)) goto loc_000C71F2;  // 000C7201 jl 0x000C71F2
        c.eax = 0u;  // 000C7203 xor eax, eax
        return Ret(c, 0x4);  // 000C7205 ret 0x04
    }
    c.edx = R32(c.esp + 0x4u);  // 000C7208 mov edx, [esp+0x04]
    W32(c.edx, c.eax);  // 000C720C mov [edx], eax
    c.eax = 0x1u;  // 000C720E mov eax, 0x01
    return Ret(c, 0x4);  // 000C7213 ret 0x04
}

// Func_000C7D40 (000C7D40): not in the symbol list
void Func_000C7D40(X86Context& c) {
    c.xmm[0] = X86Xmm{};  // 000C7D40 xorps xmm0, xmm0
    W32(c.eax, c.xmm[0].u[0]);  // 000C7D43 movss [eax], xmm0
    W32(c.eax + 0x4u, c.xmm[0].u[0]);  // 000C7D47 movss [eax+0x04], xmm0
    W32(c.eax + 0x8u, c.xmm[0].u[0]);  // 000C7D4C movss [eax+0x08], xmm0
    return Ret(c);  // 000C7D51 ret
}

// Func_000C7D60 (000C7D60): not in the symbol list
void Func_000C7D60(X86Context& c) {
    c.edx = R32(c.ecx);  // 000C7D60 mov edx, [ecx]
    W32(c.eax, c.edx);  // 000C7D62 mov [eax], edx
    c.edx = R32(c.ecx + 0x4u);  // 000C7D64 mov edx, [ecx+0x04]
    W32(c.eax + 0x4u, c.edx);  // 000C7D67 mov [eax+0x04], edx
    c.ecx = R32(c.ecx + 0x8u);  // 000C7D6A mov ecx, [ecx+0x08]
    W32(c.eax + 0x8u, c.ecx);  // 000C7D6D mov [eax+0x08], ecx
    return Ret(c);  // 000C7D70 ret
}

// Func_000C7D80 (000C7D80): not in the symbol list
void Func_000C7D80(X86Context& c) {
    LoadSS(c, 0, R32(c.edx));  // 000C7D80 movss xmm0, dword ptr [edx]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.ecx);  // 000C7D84 subss xmm0, [ecx]
    W32(c.eax, c.xmm[0].u[0]);  // 000C7D88 movss [eax], xmm0
    LoadSS(c, 0, R32(c.edx + 0x4u));  // 000C7D8C movss xmm0, dword ptr [edx+0x04]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.ecx + 0x4u);  // 000C7D91 subss xmm0, [ecx+0x04]
    W32(c.eax + 0x4u, c.xmm[0].u[0]);  // 000C7D96 movss [eax+0x04], xmm0
    LoadSS(c, 0, R32(c.edx + 0x8u));  // 000C7D9B movss xmm0, dword ptr [edx+0x08]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.ecx + 0x8u);  // 000C7DA0 subss xmm0, [ecx+0x08]
    W32(c.eax + 0x8u, c.xmm[0].u[0]);  // 000C7DA5 movss [eax+0x08], xmm0
    return Ret(c);  // 000C7DAA ret
}

// Func_000C7DB0 (000C7DB0): not in the symbol list
void Func_000C7DB0(X86Context& c) {
    LoadSS(c, 0, R32(c.ecx + 0x8u));  // 000C7DB0 movss xmm0, dword ptr [ecx+0x08]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.eax + 0x8u));  // 000C7DB5 mulss xmm0, [eax+0x08]
    LoadSS(c, 1, R32(c.ecx + 0x4u));  // 000C7DBA movss xmm1, dword ptr [ecx+0x04]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.eax + 0x4u));  // 000C7DBF mulss xmm1, [eax+0x04]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 000C7DC4 addss xmm0, xmm1
    LoadSS(c, 1, R32(c.ecx));  // 000C7DC8 movss xmm1, dword ptr [ecx]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.eax));  // 000C7DCC mulss xmm1, [eax]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 000C7DD0 addss xmm0, xmm1
    return Ret(c);  // 000C7DD4 ret
}

// Func_000C7DE0 (000C7DE0): not in the symbol list
void Func_000C7DE0(X86Context& c) {
    LoadSS(c, 0, R32(c.ecx + 0x8u));  // 000C7DE0 movss xmm0, dword ptr [ecx+0x08]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.edx + 0x4u));  // 000C7DE5 mulss xmm0, [edx+0x04]
    LoadSS(c, 1, R32(c.edx + 0x8u));  // 000C7DEA movss xmm1, dword ptr [edx+0x08]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.ecx + 0x4u));  // 000C7DEF mulss xmm1, [ecx+0x04]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 000C7DF4 subss xmm0, xmm1
    W32(c.eax, c.xmm[0].u[0]);  // 000C7DF8 movss [eax], xmm0
    LoadSS(c, 0, R32(c.edx + 0x8u));  // 000C7DFC movss xmm0, dword ptr [edx+0x08]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.ecx));  // 000C7E01 mulss xmm0, [ecx]
    LoadSS(c, 1, R32(c.ecx + 0x8u));  // 000C7E05 movss xmm1, dword ptr [ecx+0x08]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.edx));  // 000C7E0A mulss xmm1, [edx]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 000C7E0E subss xmm0, xmm1
    W32(c.eax + 0x4u, c.xmm[0].u[0]);  // 000C7E12 movss [eax+0x04], xmm0
    LoadSS(c, 0, R32(c.edx));  // 000C7E17 movss xmm0, dword ptr [edx]
    LoadSS(c, 1, R32(c.ecx));  // 000C7E1B movss xmm1, dword ptr [ecx]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.ecx + 0x4u));  // 000C7E1F mulss xmm0, [ecx+0x04]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.edx + 0x4u));  // 000C7E24 mulss xmm1, [edx+0x04]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 000C7E29 subss xmm0, xmm1
    W32(c.eax + 0x8u, c.xmm[0].u[0]);  // 000C7E2D movss [eax+0x08], xmm0
    return Ret(c);  // 000C7E32 ret
}

// Func_000C7E40 (000C7E40): not in the symbol list
void Func_000C7E40(X86Context& c) {
    LoadSS(c, 3, R32(c.eax));  // 000C7E40 movss xmm3, dword ptr [eax]
    LoadSS(c, 2, R32(c.eax + 0x4u));  // 000C7E44 movss xmm2, dword ptr [eax+0x04]
    LoadSS(c, 1, R32(c.eax + 0x8u));  // 000C7E49 movss xmm1, dword ptr [eax+0x08]
    c.xmm[0] = c.xmm[3];  // 000C7E4E movaps xmm0, xmm3
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 000C7E51 mulss xmm0, xmm3
    c.xmm[3] = c.xmm[2];  // 000C7E55 movaps xmm3, xmm2
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 000C7E58 mulss xmm3, xmm2
    c.xmm[2] = c.xmm[1];  // 000C7E5C movaps xmm2, xmm1
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 000C7E5F addss xmm0, xmm3
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 000C7E63 mulss xmm2, xmm1
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 000C7E67 addss xmm0, xmm2
    return Ret(c);  // 000C7E6B ret
}

// Func_000C7E70 (000C7E70): not in the symbol list
void Func_000C7E70(X86Context& c) {
    x87_push(c, double(F(c.eax + 0x8u)));  // 000C7E70 fld [eax+0x08]
    x87_push(c, double(F(c.eax + 0x4u)));  // 000C7E73 fld [eax+0x04]
    x87_push(c, double(F(c.eax)));  // 000C7E76 fld [eax]
    { double v = ST(c, 0); x87_push(c, v); }  // 000C7E78 fld st0
    { double s = ST(c, 1); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s)); }  // 000C7E7A fmul st0, st1
    { double v = ST(c, 2); x87_push(c, v); }  // 000C7E7C fld st2
    { double s = ST(c, 3); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s)); }  // 000C7E7E fmul st0, st3
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, X87Add(d, s)); x87_pop(c); }  // 000C7E80 faddp st1, st0
    { double v = ST(c, 3); x87_push(c, v); }  // 000C7E82 fld st3
    { double s = ST(c, 4); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s)); }  // 000C7E84 fmul st0, st4
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, X87Add(d, s)); x87_pop(c); }  // 000C7E86 faddp st1, st0
    { ST(c, 0) = x87_prec(c, std::sqrt(ST(c, 0))); }  // 000C7E88 fsqrt
    { ST(c, 3) = ST(c, 0); x87_pop(c); }  // 000C7E8A fstp st3
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 000C7E8C fstp st0
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 000C7E8E fstp st0
    return Ret(c);  // 000C7E90 ret
}

// Func_000C7F30 (000C7F30): not in the symbol list
void Func_000C7F30(X86Context& c) {
    c.ecx = c.eax;  // 000C7F30 mov ecx, eax
    return Jump(c, 0x000C7EA0);  // 000C7F32 jmp 0x000C7EA0
}

// Func_000C7F40 (000C7F40): not in the symbol list
void Func_000C7F40(X86Context& c) {
    LoadSS(c, 1, R32(c.edx + 0x4u));  // 000C7F40 movss xmm1, dword ptr [edx+0x04]
    LoadSS(c, 2, R32(c.edx + 0x8u));  // 000C7F45 movss xmm2, dword ptr [edx+0x08]
    LoadSS(c, 3, R32(c.ecx + 0x18u));  // 000C7F4A movss xmm3, dword ptr [ecx+0x18]
    LoadSS(c, 4, R32(c.ecx + 0xCu));  // 000C7F4F movss xmm4, dword ptr [ecx+0x0C]
    LoadSS(c, 0, R32(c.edx));  // 000C7F54 movss xmm0, dword ptr [edx]
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 000C7F58 mulss xmm3, xmm2
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[1].f[0]);  // 000C7F5C mulss xmm4, xmm1
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[4].f[0]);  // 000C7F60 addss xmm3, xmm4
    LoadSS(c, 4, R32(c.ecx));  // 000C7F64 movss xmm4, dword ptr [ecx]
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[0].f[0]);  // 000C7F68 mulss xmm4, xmm0
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[4].f[0]);  // 000C7F6C addss xmm3, xmm4
    W32(c.eax, c.xmm[3].u[0]);  // 000C7F70 movss [eax], xmm3
    LoadSS(c, 3, R32(c.ecx + 0x1Cu));  // 000C7F74 movss xmm3, dword ptr [ecx+0x1C]
    LoadSS(c, 4, R32(c.ecx + 0x10u));  // 000C7F79 movss xmm4, dword ptr [ecx+0x10]
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 000C7F7E mulss xmm3, xmm2
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[1].f[0]);  // 000C7F82 mulss xmm4, xmm1
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[4].f[0]);  // 000C7F86 addss xmm3, xmm4
    LoadSS(c, 4, R32(c.ecx + 0x4u));  // 000C7F8A movss xmm4, dword ptr [ecx+0x04]
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[0].f[0]);  // 000C7F8F mulss xmm4, xmm0
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[4].f[0]);  // 000C7F93 addss xmm3, xmm4
    W32(c.eax + 0x4u, c.xmm[3].u[0]);  // 000C7F97 movss [eax+0x04], xmm3
    LoadSS(c, 3, R32(c.ecx + 0x20u));  // 000C7F9C movss xmm3, dword ptr [ecx+0x20]
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 000C7FA1 mulss xmm3, xmm2
    LoadSS(c, 2, R32(c.ecx + 0x14u));  // 000C7FA5 movss xmm2, dword ptr [ecx+0x14]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 000C7FAA mulss xmm2, xmm1
    LoadSS(c, 1, R32(c.ecx + 0x8u));  // 000C7FAE movss xmm1, dword ptr [ecx+0x08]
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 000C7FB3 addss xmm3, xmm2
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 000C7FB7 mulss xmm1, xmm0
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[1].f[0]);  // 000C7FBB addss xmm3, xmm1
    W32(c.eax + 0x8u, c.xmm[3].u[0]);  // 000C7FBF movss [eax+0x08], xmm3
    return Ret(c);  // 000C7FC4 ret
}

// Func_000C7FD0 (000C7FD0): not in the symbol list
void Func_000C7FD0(X86Context& c) {
    float fa = 0, fb = 0;
    c.xmm[0] = X86Xmm{};  // 000C7FD0 xorps xmm0, xmm0
    SetHigh8(c.eax, LahfOf(c.xmm[2].f[0], c.xmm[0].f[0]));  // 000C7FD6 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 000C7FDA jp 0x000C7FE9
        SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 000C7FDF lahf
        if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_000C8082;  // 000C7FE3 jnp 0x000C8082
    }
    if (!(c.xmm[1].f[0] > c.xmm[0].f[0])) goto loc_000C802A;  // 000C7FEC jbe 0x000C802A
    if (c.xmm[2].f[0] > c.xmm[0].f[0]) {  // 000C7FF1 jbe 0x000C8000
        if (!(c.xmm[2].f[0] > c.xmm[1].f[0])) goto loc_000C8009;  // 000C7FF6 jbe 0x000C8009
        c.xmm[1].f[0] = c.xmm[1].f[0] / c.xmm[2].f[0];  // 000C7FF8 divss xmm1, xmm2
        c.xmm[0] = c.xmm[1];  // 000C7FFC movaps xmm0, xmm1
        return Ret(c);  // 000C7FFF ret
    }
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[2].f[0];  // 000C8000 subss xmm0, xmm2
    if (!(c.xmm[1].f[0] > c.xmm[0].f[0])) goto loc_000C801A;  // 000C8007 jbe 0x000C801A
loc_000C8009:
    LoadSS(c, 0, R32(0x83EBA8u));  // 000C8009 movss xmm0, dword ptr [0x0083EBA8]
    c.xmm[2].f[0] = c.xmm[2].f[0] / c.xmm[1].f[0];  // 000C8011 divss xmm2, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[2].f[0];  // 000C8015 subss xmm0, xmm2
    return Ret(c);  // 000C8019 ret
loc_000C801A:
    c.xmm[1].f[0] = c.xmm[1].f[0] / c.xmm[2].f[0];  // 000C801A divss xmm1, xmm2
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(0x7BD0C8u));  // 000C801E addss xmm1, [0x007BD0C8]
    c.xmm[0] = c.xmm[1];  // 000C8026 movaps xmm0, xmm1
    return Ret(c);  // 000C8029 ret
loc_000C802A:
    fa = c.xmm[0].f[0]; fb = c.xmm[2].f[0];
    c.xmm[3] = c.xmm[0];  // 000C802D movaps xmm3, xmm0
    if (fa > fb) {  // 000C8030 jbe 0x000C804F
        c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[2].f[0];  // 000C8032 subss xmm3, xmm2
        c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 000C8036 subss xmm0, xmm1
        if (!(c.xmm[3].f[0] > c.xmm[0].f[0])) goto loc_000C8061;  // 000C803D jbe 0x000C8061
        c.xmm[1].f[0] = c.xmm[1].f[0] / c.xmm[2].f[0];  // 000C803F divss xmm1, xmm2
        c.xmm[1].f[0] = c.xmm[1].f[0] - F(0x7BD0C8u);  // 000C8043 subss xmm1, [0x007BD0C8]
        c.xmm[0] = c.xmm[1];  // 000C804B movaps xmm0, xmm1
        return Ret(c);  // 000C804E ret
    }
    c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[1].f[0];  // 000C804F subss xmm3, xmm1
    if (!(c.xmm[3].f[0] > c.xmm[2].f[0])) goto loc_000C8072;  // 000C8056 jbe 0x000C8072
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 000C805B lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_000C8082;  // 000C805F jnp 0x000C8082
loc_000C8061:
    LoadSS(c, 0, R32(0x83EC5Cu));  // 000C8061 movss xmm0, dword ptr [0x0083EC5C]
    c.xmm[2].f[0] = c.xmm[2].f[0] / c.xmm[1].f[0];  // 000C8069 divss xmm2, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[2].f[0];  // 000C806D subss xmm0, xmm2
    return Ret(c);  // 000C8071 ret
loc_000C8072:
    SetHigh8(c.eax, LahfOf(c.xmm[2].f[0], c.xmm[0].f[0]));  // 000C8075 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_000C8082;  // 000C8079 jnp 0x000C8082
    c.xmm[1].f[0] = c.xmm[1].f[0] / c.xmm[2].f[0];  // 000C807B divss xmm1, xmm2
    c.xmm[0] = c.xmm[1];  // 000C807F movaps xmm0, xmm1
loc_000C8082:
    return Ret(c);  // 000C8082 ret
}

// Func_000C8170 (000C8170): not in the symbol list
void Func_000C8170(X86Context& c) {
    c.eax = R32(0x91F650u);  // 000C8170 mov eax, [0x0091F650]
    return Ret(c);  // 000C8175 ret
}

// Func_000C8460 (000C8460): not in the symbol list
void Func_000C8460(X86Context& c) {
    c.eax = 0x100u;  // 000C8460 mov eax, 0x100
    return Ret(c);  // 000C8465 ret
}

// Func_000C8480 (000C8480): not in the symbol list
void Func_000C8480(X86Context& c) {
    c.eax = 0x2u;  // 000C8480 mov eax, 0x02
    return Ret(c);  // 000C8485 ret
}

// Func_000C8490 (000C8490): not in the symbol list
void Func_000C8490(X86Context& c) {
    c.eax = 0u;  // 000C8490 xor eax, eax
    return Ret(c);  // 000C8492 ret
}

// Func_000C84A0 (000C84A0): not in the symbol list
void Func_000C84A0(X86Context& c) {
    c.eax = 0x1u;  // 000C84A0 mov eax, 0x01
    return Ret(c);  // 000C84A5 ret
}

// Func_000C8CE0 (000C8CE0): not in the symbol list
void Func_000C8CE0(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 000C8CE0 mov eax, [esp+0x08]
    c.ecx = R32(c.esp + 0x4u);  // 000C8CE4 mov ecx, [esp+0x04]
    Push(c, c.eax);  // 000C8CE8 push eax
    Push(c, c.ecx);  // 000C8CE9 push ecx
    CallAt(c, 0x000C8C10, 0x000C8CEF);  // 000C8CEA call 0x000C8C10
    c.esp = c.esp + 0x8u;  // 000C8CEF add esp, 0x08
    return Ret(c);  // 000C8CF2 ret
}

// Func_000C8D00 (000C8D00): not in the symbol list
void Func_000C8D00(X86Context& c) {
    c.eax = R32(c.ecx);  // 000C8D00 mov eax, [ecx]
    c.edx = R32(c.esp + 0x4u);  // 000C8D02 mov edx, [esp+0x04]
    c.ecx = R32(c.ecx + 0x4u);  // 000C8D06 mov ecx, [ecx+0x04]
    Push(c, c.esi);  // 000C8D09 push esi
    c.esi = R32(c.esp + 0xCu);  // 000C8D0A mov esi, [esp+0x0C]
    c.eax = c.eax & c.edx;  // 000C8D0E and eax, edx
    c.ecx = c.ecx & c.esi;  // 000C8D10 and ecx, esi
    if (c.eax != c.edx) goto loc_000C8D21;  // 000C8D14 jnz 0x000C8D21
    if (c.ecx != c.esi) goto loc_000C8D21;  // 000C8D18 jnz 0x000C8D21
    c.eax = 0x1u;  // 000C8D1A mov eax, 0x01
    c.esi = Pop(c);  // 000C8D1F pop esi
    return Ret(c);  // 000C8D20 ret
loc_000C8D21:
    c.eax = 0u;  // 000C8D21 xor eax, eax
    c.esi = Pop(c);  // 000C8D23 pop esi
    return Ret(c);  // 000C8D24 ret
}

// Func_000C9210 (000C9210): not in the symbol list
void Func_000C9210(X86Context& c) {
    if (R32(0x8BFD80u) == 0x1u) {  // 000C9217 jnz 0x000C9226
        c.eax = R32(0x920784u);  // 000C9219 mov eax, [0x00920784]
        Push(c, 0xFFFFFFFFu);  // 000C921E push 0xFFFFFFFF
        Push(c, c.eax);  // 000C9220 push eax
        CallAt(c, 0x001E86AB, 0x000C9226);  // 000C9221 call 0x001E86AB
    }
    return Ret(c);  // 000C9226 ret
}

// Func_000CB100 (000CB100): not in the symbol list
void Func_000CB100(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 000CB100 mov eax, [esp+0x08]
    if (c.eax == 0) {  // 000CB106 jnz 0x000CB10D
        c.eax = 0x4u;  // 000CB108 mov eax, 0x04
    }
    W32(c.esp + 0x8u, c.eax);  // 000CB10D mov [esp+0x08], eax
    return Jump(c, 0x00093950);  // 000CB111 jmp 0x00093950
}

// Func_000CB120 (000CB120): not in the symbol list
void Func_000CB120(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 000CB120 mov eax, [esp+0x04]
    Push(c, 0x0u);  // 000CB124 push 0x00
    Push(c, 0x4u);  // 000CB126 push 0x04
    Push(c, c.eax);  // 000CB128 push eax
    CallAt(c, 0x00093950, 0x000CB12E);  // 000CB129 call 0x00093950
    c.esp = c.esp + 0xCu;  // 000CB12E add esp, 0x0C
    return Ret(c);  // 000CB131 ret
}

// Func_000CB140 (000CB140): not in the symbol list
void Func_000CB140(X86Context& c) {
    return Jump(c, 0x000939B0);  // 000CB140 jmp 0x000939B0
}

// Func_000CB160 (000CB160): not in the symbol list
void Func_000CB160(X86Context& c) {
    c.eax = 0u;  // 000CB160 xor eax, eax
    return Ret(c);  // 000CB162 ret
}

// Func_000CB170 (000CB170): not in the symbol list
void Func_000CB170(X86Context& c) {
    Push(c, c.ebx);  // 000CB170 push ebx
    Push(c, c.esi);  // 000CB171 push esi
    c.esi = R32(c.esp + 0x10u);  // 000CB172 mov esi, [esp+0x10]
    Push(c, 0x0u);  // 000CB176 push 0x00
    Push(c, 0x4u);  // 000CB178 push 0x04
    Push(c, c.esi);  // 000CB17A push esi
    CallAt(c, 0x00093950, 0x000CB180);  // 000CB17B call 0x00093950
    c.ebx = c.eax;  // 000CB180 mov ebx, eax
    c.esp = c.esp + 0xCu;  // 000CB182 add esp, 0x0C
    if (c.ebx != 0) {  // 000CB187 jz 0x000CB1B7
        c.eax = R32(c.esp + 0xCu);  // 000CB189 mov eax, [esp+0x0C]
        if (c.eax != 0) {  // 000CB18F jz 0x000CB1AE
            c.ecx = R32(c.esp + 0x14u);  // 000CB191 mov ecx, [esp+0x14]
            if (int32_t(c.esi) < int32_t(c.ecx)) c.ecx = c.esi;  // 000CB197 cmovl ecx, esi
            c.edx = c.ecx;  // 000CB19A mov edx, ecx
            Push(c, c.edi);  // 000CB19C push edi
            c.ecx = c.ecx >> 2u;  // 000CB19D shr ecx, 0x02
            c.esi = c.eax;  // 000CB1A0 mov esi, eax
            c.edi = c.ebx;  // 000CB1A2 mov edi, ebx
            x86_rep_movs(c, kernel::g_base, 4);  // 000CB1A4 rep movsd
            c.ecx = c.edx;  // 000CB1A6 mov ecx, edx
            c.ecx = c.ecx & 0x3u;  // 000CB1A8 and ecx, 0x03
            x86_rep_movs(c, kernel::g_base, 1);  // 000CB1AB rep movsb
            c.edi = Pop(c);  // 000CB1AD pop edi
        }
        Push(c, c.eax);  // 000CB1AE push eax
        CallAt(c, 0x000939B0, 0x000CB1B4);  // 000CB1AF call 0x000939B0
        c.esp = c.esp + 0x4u;  // 000CB1B4 add esp, 0x04
    }
    c.esi = Pop(c);  // 000CB1B7 pop esi
    c.eax = c.ebx;  // 000CB1B8 mov eax, ebx
    c.ebx = Pop(c);  // 000CB1BA pop ebx
    return Ret(c);  // 000CB1BB ret
}

// Func_000CB1C0 (000CB1C0): not in the symbol list
void Func_000CB1C0(X86Context& c) {
    goto loc_000CB1C0;
loc_000CB150:
    return Ret(c);  // 000CB150 ret
loc_000CB1C0:
    c.ecx = R32(c.esp + 0x4u);  // 000CB1C0 mov ecx, [esp+0x04]
    if (c.ecx == 0) goto loc_000CB1D7;  // 000CB1C6 jz 0x000CB1D7
    SetLow8(c.eax, uint32_t(R8(c.ecx)));  // 000CB1C8 mov al, byte ptr [ecx]
    if ((c.eax & 0xFF) == 0) goto loc_000CB1D7;  // 000CB1CC jz 0x000CB1D7
    if ((c.eax & 0xFF) < 0xFFu) {  // 000CB1D0 jnb 0x000CB1D6
        SetLow8(c.eax, (c.eax & 0xFF) + 1u);  // 000CB1D2 inc al
        W8(c.ecx, uint8_t((c.eax & 0xFF)));  // 000CB1D4 mov byte ptr [ecx], al
    }
    return Ret(c);  // 000CB1D6 ret
loc_000CB1D7:
    c.eax = R32(c.esp + 0x8u);  // 000CB1D7 mov eax, [esp+0x08]
    c.ecx = R32(c.esp + 0x14u);  // 000CB1DB mov ecx, [esp+0x14]
    c.edx = R32(c.esp + 0x10u);  // 000CB1DF mov edx, [esp+0x10]
    Push(c, c.eax);  // 000CB1E3 push eax
    c.eax = R32(c.esp + 0x10u);  // 000CB1E4 mov eax, [esp+0x10]
    Push(c, c.ecx);  // 000CB1E8 push ecx
    Push(c, c.edx);  // 000CB1E9 push edx
    Push(c, 0x7CE6F0u);  // 000CB1EA push 0x7CE6F0
    Push(c, 0x0u);  // 000CB1EF push 0x00
    Push(c, c.eax);  // 000CB1F1 push eax
    CallAt(c, 0x000CB0F0, 0x000CB1F7);  // 000CB1F2 call 0x000CB0F0
    c.esp = c.esp + 0x18u;  // 000CB1F7 add esp, 0x18
    goto loc_000CB150;  // 000CB1FA jmp 0x000CB150
}

// Func_000CB230 (000CB230): not in the symbol list
void Func_000CB230(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.esi);  // 000CB230 push esi
    c.esi = R32(c.esp + 0x8u);  // 000CB231 mov esi, [esp+0x08]
    Push(c, c.edi);  // 000CB235 push edi
    c.edi = R32(c.esp + 0x10u);  // 000CB236 mov edi, [esp+0x10]
    SetLow8(c.eax, uint32_t(R8(c.edi)));  // 000CB23A mov al, byte ptr [edi]
    if ((c.eax & 0xFF) == 0) goto loc_000CB25B;  // 000CB23E jz 0x000CB25B
loc_000CB240:
    if ((c.eax & 0xFF) == 0x2Au) goto loc_000CB267;  // 000CB242 jz 0x000CB267
    SetLow8(c.ecx, uint32_t(R8(c.esi)));  // 000CB244 mov cl, byte ptr [esi]
    if ((c.ecx & 0xFF) == 0) goto loc_000CB2C8;  // 000CB248 jz 0x000CB2C8
    if ((c.eax & 0xFF) != 0x3Fu) {  // 000CB24C jz 0x000CB252
        if ((c.eax & 0xFF) != (c.ecx & 0xFF)) goto loc_000CB2C8;  // 000CB250 jnz 0x000CB2C8
    }
    SetLow8(c.eax, uint32_t(R8(c.edi + 0x1u)));  // 000CB252 mov al, byte ptr [edi+0x01]
    c.esi = c.esi + 1u;  // 000CB255 inc esi
    c.edi = c.edi + 1u;  // 000CB256 inc edi
    if ((c.eax & 0xFF) != 0) goto loc_000CB240;  // 000CB259 jnz 0x000CB240
loc_000CB25B:
    SetLow8(c.ecx, uint32_t(R8(c.esi)));  // 000CB25B mov cl, byte ptr [esi]
    c.eax = 0u;  // 000CB25D xor eax, eax
    ua = (c.ecx & 0xFF);
    c.edi = Pop(c);  // 000CB261 pop edi
    SetLow8(c.eax, (ua == 0) ? 1u : 0u);  // 000CB262 setz al
    c.esi = Pop(c);  // 000CB265 pop esi
    return Ret(c);  // 000CB266 ret
loc_000CB267:
    SetLow8(c.eax, uint32_t(R8(c.edi + 0x1u)));  // 000CB267 mov al, byte ptr [edi+0x01]
    c.edi = c.edi + 1u;  // 000CB26A inc edi
    if ((c.eax & 0xFF) == 0) goto loc_000CB2A5;  // 000CB26D jz 0x000CB2A5
    if ((c.eax & 0xFF) == 0x3Fu) goto loc_000CB2AD;  // 000CB271 jz 0x000CB2AD
    if ((c.eax & 0xFF) == 0x2Au) goto loc_000CB2AD;  // 000CB275 jz 0x000CB2AD
    SetLow8(c.eax, uint32_t(R8(c.esi)));  // 000CB277 mov al, byte ptr [esi]
    if ((c.eax & 0xFF) == 0) goto loc_000CB2C8;  // 000CB27B jz 0x000CB2C8
    // 000CB27D lea ecx, [ecx] (filler)
loc_000CB280:
    if ((c.eax & 0xFF) == uint32_t(R8(c.edi))) {  // 000CB282 jnz 0x000CB298
        c.eax = c.edi + 0x1u;  // 000CB284 lea eax, [edi+0x01]
        Push(c, c.eax);  // 000CB287 push eax
        c.ecx = c.esi + 0x1u;  // 000CB288 lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 000CB28B push ecx
        CallAt(c, 0x000CB230, 0x000CB291);  // 000CB28C call 0x000CB230
        c.esp = c.esp + 0x8u;  // 000CB291 add esp, 0x08
        if (c.eax != 0) goto loc_000CB2A5;  // 000CB296 jnz 0x000CB2A5
    }
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x1u)));  // 000CB298 mov al, byte ptr [esi+0x01]
    c.esi = c.esi + 1u;  // 000CB29B inc esi
    if ((c.eax & 0xFF) != 0) goto loc_000CB280;  // 000CB29E jnz 0x000CB280
    c.edi = Pop(c);  // 000CB2A0 pop edi
    c.eax = 0u;  // 000CB2A1 xor eax, eax
    c.esi = Pop(c);  // 000CB2A3 pop esi
    return Ret(c);  // 000CB2A4 ret
loc_000CB2A5:
    c.edi = Pop(c);  // 000CB2A5 pop edi
    c.eax = 0x1u;  // 000CB2A6 mov eax, 0x01
    c.esi = Pop(c);  // 000CB2AB pop esi
    return Ret(c);  // 000CB2AC ret
loc_000CB2AD:
    if (uint32_t(R8(c.esi)) == 0x0u) goto loc_000CB2C8;  // 000CB2B0 jz 0x000CB2C8
loc_000CB2B2:
    Push(c, c.edi);  // 000CB2B2 push edi
    Push(c, c.esi);  // 000CB2B3 push esi
    CallAt(c, 0x000CB230, 0x000CB2B9);  // 000CB2B4 call 0x000CB230
    c.esp = c.esp + 0x8u;  // 000CB2B9 add esp, 0x08
    if (c.eax != 0) goto loc_000CB2A5;  // 000CB2BE jnz 0x000CB2A5
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x1u)));  // 000CB2C0 mov al, byte ptr [esi+0x01]
    c.esi = c.esi + 1u;  // 000CB2C3 inc esi
    if ((c.eax & 0xFF) != 0) goto loc_000CB2B2;  // 000CB2C6 jnz 0x000CB2B2
loc_000CB2C8:
    c.edi = Pop(c);  // 000CB2C8 pop edi
    c.eax = 0u;  // 000CB2C9 xor eax, eax
    c.esi = Pop(c);  // 000CB2CB pop esi
    return Ret(c);  // 000CB2CC ret
}

// Func_000CB2D0 (000CB2D0): not in the symbol list
void Func_000CB2D0(X86Context& c) {
    return Ret(c);  // 000CB2D0 ret
}

// Func_000CB2E0 (000CB2E0): not in the symbol list
void Func_000CB2E0(X86Context& c) {
    Push(c, c.ebx);  // 000CB2E0 push ebx
    c.ebx = R32(c.esp + 0x8u);  // 000CB2E1 mov ebx, [esp+0x08]
    Push(c, c.esi);  // 000CB2E5 push esi
    Push(c, c.edi);  // 000CB2E6 push edi
    c.esi = 0u;  // 000CB2E7 xor esi, esi
    c.edi = 0x22u;  // 000CB2E9 mov edi, 0x22
    c.eax = 0x11u;  // 000CB2EE mov eax, 0x11
loc_000CB2F3:
    c.ecx = R32(c.eax * 4 + 0x8BFD90u);  // 000CB2F3 mov ecx, [eax*4+0x8BFD90]
    if (c.ebx <= c.ecx) c.edi = c.eax;  // 000CB2FC cmovbe edi, eax
    if (c.ebx >= c.ecx) c.esi = c.eax;  // 000CB301 cmovnb esi, eax
    c.eax = c.edi + c.esi * 1;  // 000CB304 lea eax, [edi+esi*1]
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 000CB307 cdq
    c.eax = c.eax - c.edx;  // 000CB308 sub eax, edx
    c.eax = uint32_t(int32_t(c.eax) >> 1u);  // 000CB30A sar eax, 0x01
    if (c.esi != c.eax) goto loc_000CB2F3;  // 000CB30E jnz 0x000CB2F3
    c.eax = R32(c.esi * 4 + 0x8BFD90u);  // 000CB310 mov eax, [esi*4+0x8BFD90]
    c.edi = Pop(c);  // 000CB317 pop edi
    c.esi = Pop(c);  // 000CB318 pop esi
    c.ebx = Pop(c);  // 000CB319 pop ebx
    return Ret(c);  // 000CB31A ret
}

// Func_000CB320 (000CB320): not in the symbol list
void Func_000CB320(X86Context& c) {
    W32(c.eax, c.eax);  // 000CB320 mov [eax], eax
    W32(c.eax + 0x4u, c.eax);  // 000CB322 mov [eax+0x04], eax
    W32(c.eax + 0x8u, 0xFFFFFFFFu);  // 000CB325 mov dword ptr [eax+0x08], 0xFFFFFFFF
    return Ret(c);  // 000CB32C ret
}

// Func_000CB330 (000CB330): not in the symbol list
void Func_000CB330(X86Context& c) {
    W32(c.eax, c.ecx);  // 000CB330 mov [eax], ecx
    c.edx = R32(c.ecx + 0x4u);  // 000CB332 mov edx, [ecx+0x04]
    W32(c.eax + 0x4u, c.edx);  // 000CB335 mov [eax+0x04], edx
    c.edx = R32(c.ecx + 0x4u);  // 000CB338 mov edx, [ecx+0x04]
    W32(c.edx, c.eax);  // 000CB33B mov [edx], eax
    W32(c.ecx + 0x4u, c.eax);  // 000CB33D mov [ecx+0x04], eax
    return Ret(c);  // 000CB340 ret
}

// Func_000CB350 (000CB350): not in the symbol list
void Func_000CB350(X86Context& c) {
    c.ecx = R32(c.eax + 0x4u);  // 000CB350 mov ecx, [eax+0x04]
    c.edx = R32(c.eax);  // 000CB353 mov edx, [eax]
    W32(c.ecx, c.edx);  // 000CB355 mov [ecx], edx
    c.ecx = R32(c.eax);  // 000CB357 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 000CB359 mov edx, [eax+0x04]
    W32(c.ecx + 0x4u, c.edx);  // 000CB35C mov [ecx+0x04], edx
    return Ret(c);  // 000CB35F ret
}

// Func_000CB360 (000CB360): not in the symbol list
void Func_000CB360(X86Context& c) {
    if (int32_t(c.esi) >= 0) goto loc_000CB367;  // 000CB362 jns 0x000CB367
loc_000CB364:
    c.eax = 0u;  // 000CB364 xor eax, eax
    return Ret(c);  // 000CB366 ret
loc_000CB367:
    c.ecx = R32(c.edx + 0x24u);  // 000CB367 mov ecx, [edx+0x24]
    c.eax = R32(c.edx + 0x20u);  // 000CB36A mov eax, [edx+0x20]
    c.ecx = c.ecx & c.esi;  // 000CB36D and ecx, esi
    if (c.ecx >= c.eax) goto loc_000CB364;  // 000CB371 jnb 0x000CB364
    c.eax = R32(c.edx + 0x1Cu);  // 000CB373 mov eax, [edx+0x1C]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(c.ecx));  // 000CB376 imul eax, ecx
    c.ecx = R32(c.edx);  // 000CB379 mov ecx, [edx]
    c.edx = R32(c.eax + c.ecx * 1 + 0x8u);  // 000CB37B mov edx, [eax+ecx*1+0x08]
    c.eax = c.eax + c.ecx;  // 000CB37F add eax, ecx
    c.ecx = 0u;  // 000CB381 xor ecx, ecx
    SetLow8(c.ecx, (c.esi != c.edx) ? 1u : 0u);  // 000CB385 setnz cl
    c.ecx = c.ecx - 1u;  // 000CB388 dec ecx
    c.eax = c.eax & c.ecx;  // 000CB389 and eax, ecx
    return Ret(c);  // 000CB38B ret
}

// Func_00338EA0 (00338EA0): not in the symbol list
void Func_00338EA0(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ecx);  // 00338EA0 push ecx
    Push(c, c.esi);  // 00338EA1 push esi
    c.esi = c.ecx;  // 00338EA2 mov esi, ecx
    CallAt(c, 0x00314B20, 0x00338EA9);  // 00338EA4 call 0x00314B20
    SetLow8(c.eax, uint32_t(R8(0x95F91Au)));  // 00338EA9 mov al, byte ptr [0x0095F91A]
    if ((c.eax & 0xFF) != 0) goto loc_00338EE6;  // 00338EB0 jnz 0x00338EE6
    Push(c, 0x82CACCu);  // 00338EB2 push 0x82CACC
    CallAt(c, 0x00332030, 0x00338EBC);  // 00338EB7 call 0x00332030
    c.esp = c.esp + 0x4u;  // 00338EBC add esp, 0x04
    if ((c.eax & 0xFF) == 0) goto loc_00338EE6;  // 00338EC1 jz 0x00338EE6
    c.eax = R32(0x95F458u);  // 00338EC3 mov eax, [0x0095F458]
    Push(c, 0x43F00000u);  // 00338EC8 push 0x43F00000
    Push(c, 0x44200000u);  // 00338ECD push 0x44200000
    Push(c, 0x0u);  // 00338ED2 push 0x00
    Push(c, 0x0u);  // 00338ED4 push 0x00
    Push(c, c.eax);  // 00338ED6 push eax
    CallAt(c, 0x0005DED0, 0x00338EDC);  // 00338ED7 call 0x0005DED0
    c.esp = c.esp + 0x14u;  // 00338EDC add esp, 0x14
    W8(0x95F91Au, uint8_t(0x1u));  // 00338EDF mov byte ptr [0x0095F91A], 0x01
loc_00338EE6:
    c.edx = R32(0x948F64u);  // 00338EE6 mov edx, [0x00948F64]
    SetLow8(c.eax, (c.edx == 0) ? 1u : 0u);  // 00338EEE setz al
    W8(c.esi + 0x50u, uint8_t((c.eax & 0xFF)));  // 00338EF1 mov byte ptr [esi+0x50], al
    ua = (c.eax & 0xFF);
    c.eax = 0x82BD44u;  // 00338EF6 mov eax, 0x82BD44
    if (ua == 0) {  // 00338EFB jnz 0x00338F02
        c.eax = 0x82BD34u;  // 00338EFD mov eax, 0x82BD34
    }
    c.ecx = R32(c.esi + 0x3Cu);  // 00338F02 mov ecx, [esi+0x3C]
    c.edx = R32(c.ecx);  // 00338F05 mov edx, [ecx]
    Push(c, c.eax);  // 00338F07 push eax
    CallAt(c, R32(c.edx + 0x6Cu), 0x00338F0B);  // 00338F08 call [edx+0x6C]
    c.eax = R32(c.esi + 0x4u);  // 00338F0B mov eax, [esi+0x04]
    c.ecx = R32(c.eax);  // 00338F0E mov ecx, [eax]
    c.edx = R32(c.ecx);  // 00338F10 mov edx, [ecx]
    c.eax = c.esp + 0x4u;  // 00338F12 lea eax, [esp+0x04]
    Push(c, c.eax);  // 00338F16 push eax
    CallAt(c, R32(c.edx + 0x84u), 0x00338F1D);  // 00338F17 call [edx+0x84]
    c.ecx = R32(c.esi + 0x3Cu);  // 00338F1D mov ecx, [esi+0x3C]
    c.eax = R32(c.eax);  // 00338F20 mov eax, [eax]
    c.edx = R32(c.ecx);  // 00338F22 mov edx, [ecx]
    Push(c, c.eax);  // 00338F24 push eax
    CallAt(c, R32(c.edx + 0x90u), 0x00338F2B);  // 00338F25 call [edx+0x90]
    c.ecx = R32(c.esi + 0x4u);  // 00338F2B mov ecx, [esi+0x04]
    c.ecx = R32(c.ecx);  // 00338F2E mov ecx, [ecx]
    c.edx = R32(c.ecx);  // 00338F30 mov edx, [ecx]
    c.eax = c.esp + 0x4u;  // 00338F32 lea eax, [esp+0x04]
    Push(c, c.eax);  // 00338F36 push eax
    CallAt(c, R32(c.edx + 0x84u), 0x00338F3D);  // 00338F37 call [edx+0x84]
    c.ecx = R32(c.esi + 0x3Cu);  // 00338F3D mov ecx, [esi+0x3C]
    c.eax = R32(c.eax);  // 00338F40 mov eax, [eax]
    c.edx = R32(c.ecx);  // 00338F42 mov edx, [ecx]
    Push(c, c.eax);  // 00338F44 push eax
    CallAt(c, R32(c.edx + 0x90u), 0x00338F4B);  // 00338F45 call [edx+0x90]
    c.esi = Pop(c);  // 00338F4B pop esi
    c.ecx = Pop(c);  // 00338F4C pop ecx
    return Ret(c);  // 00338F4D ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(000C3520) { decomp::exact::Func_000C3520(ctx); }
DECOMP_FUNC(000C3810) { decomp::exact::Func_000C3810(ctx); }
DECOMP_FUNC(000C3A70) { decomp::exact::Func_000C3A70(ctx); }
DECOMP_FUNC(000C3A90) { decomp::exact::Func_000C3A90(ctx); }
DECOMP_FUNC(000C3AC0) { decomp::exact::Func_000C3AC0(ctx); }
DECOMP_FUNC(000C3B10) { decomp::exact::Func_000C3B10(ctx); }
DECOMP_FUNC(000C3EC0) { decomp::exact::Func_000C3EC0(ctx); }
DECOMP_FUNC(000C3EE0) { decomp::exact::Func_000C3EE0(ctx); }
DECOMP_FUNC(000C4030) { decomp::exact::Func_000C4030(ctx); }
DECOMP_FUNC(000C4150) { decomp::exact::Func_000C4150(ctx); }
DECOMP_FUNC(000C42A0) { decomp::exact::Func_000C42A0(ctx); }
DECOMP_FUNC(000C42E0) { decomp::exact::Func_000C42E0(ctx); }
DECOMP_FUNC(000C4320) { decomp::exact::Func_000C4320(ctx); }
DECOMP_FUNC(000C4370) { decomp::exact::Func_000C4370(ctx); }
DECOMP_FUNC(000C43C0) { decomp::exact::Func_000C43C0(ctx); }
DECOMP_FUNC(000C4470) { decomp::exact::Func_000C4470(ctx); }
DECOMP_FUNC(000C44B0) { decomp::exact::Func_000C44B0(ctx); }
DECOMP_FUNC(000C4560) { decomp::exact::Func_000C4560(ctx); }
DECOMP_FUNC(000C45D0) { decomp::exact::Func_000C45D0(ctx); }
DECOMP_FUNC(000C4630) { decomp::exact::Func_000C4630(ctx); }
DECOMP_FUNC(000C46E0) { decomp::exact::Func_000C46E0(ctx); }
DECOMP_FUNC(000C4730) { decomp::exact::Func_000C4730(ctx); }
DECOMP_FUNC(000C4780) { decomp::exact::Func_000C4780(ctx); }
DECOMP_FUNC(000C4820) { decomp::exact::Func_000C4820(ctx); }
DECOMP_FUNC(000C4870) { decomp::exact::Func_000C4870(ctx); }
DECOMP_FUNC(000C48C0) { decomp::exact::Func_000C48C0(ctx); }
DECOMP_FUNC(000C4A20) { decomp::exact::Func_000C4A20(ctx); }
DECOMP_FUNC(000C4A60) { decomp::exact::Func_000C4A60(ctx); }
DECOMP_FUNC(000C4A80) { decomp::exact::Func_000C4A80(ctx); }
DECOMP_FUNC(000C5180) { decomp::exact::Func_000C5180(ctx); }
DECOMP_FUNC(000C5190) { decomp::exact::Func_000C5190(ctx); }
DECOMP_FUNC(000C51A0) { decomp::exact::Func_000C51A0(ctx); }
DECOMP_FUNC(000C51B0) { decomp::exact::Func_000C51B0(ctx); }
DECOMP_FUNC(000C51C0) { decomp::exact::Func_000C51C0(ctx); }
DECOMP_FUNC(000C51E0) { decomp::exact::Func_000C51E0(ctx); }
DECOMP_FUNC(000C5200) { decomp::exact::Func_000C5200(ctx); }
DECOMP_FUNC(000C5220) { decomp::exact::Func_000C5220(ctx); }
DECOMP_FUNC(000C5240) { decomp::exact::Func_000C5240(ctx); }
DECOMP_FUNC(000C5260) { decomp::exact::Func_000C5260(ctx); }
DECOMP_FUNC(000C52F0) { decomp::exact::Func_000C52F0(ctx); }
DECOMP_FUNC(000C5330) { decomp::exact::Func_000C5330(ctx); }
DECOMP_FUNC(000C5350) { decomp::exact::Func_000C5350(ctx); }
DECOMP_FUNC(000C5370) { decomp::exact::Func_000C5370(ctx); }
DECOMP_FUNC(000C53C0) { decomp::exact::Func_000C53C0(ctx); }
DECOMP_FUNC(000C5440) { decomp::exact::Func_000C5440(ctx); }
DECOMP_FUNC(000C5480) { decomp::exact::Func_000C5480(ctx); }
DECOMP_FUNC(000C54C0) { decomp::exact::Func_000C54C0(ctx); }
DECOMP_FUNC(000C54E0) { decomp::exact::Func_000C54E0(ctx); }
DECOMP_FUNC(000C5500) { decomp::exact::Func_000C5500(ctx); }
DECOMP_FUNC(000C5520) { decomp::exact::Func_000C5520(ctx); }
DECOMP_FUNC(000C5540) { decomp::exact::Func_000C5540(ctx); }
DECOMP_FUNC(000C5630) { decomp::exact::Func_000C5630(ctx); }
DECOMP_FUNC(000C5650) { decomp::exact::Func_000C5650(ctx); }
DECOMP_FUNC(000C5680) { decomp::exact::Func_000C5680(ctx); }
DECOMP_FUNC(000C5910) { decomp::exact::Func_000C5910(ctx); }
DECOMP_FUNC(000C5A30) { decomp::exact::Func_000C5A30(ctx); }
DECOMP_FUNC(000C5A60) { decomp::exact::Func_000C5A60(ctx); }
DECOMP_FUNC(000C5AA0) { decomp::exact::Func_000C5AA0(ctx); }
DECOMP_FUNC(000C5AF0) { decomp::exact::Func_000C5AF0(ctx); }
DECOMP_FUNC(000C5B10) { decomp::exact::Func_000C5B10(ctx); }
DECOMP_FUNC(000C5B40) { decomp::exact::Func_000C5B40(ctx); }
DECOMP_FUNC(000C5C60) { decomp::exact::Func_000C5C60(ctx); }
DECOMP_FUNC(000C61A0) { decomp::exact::Func_000C61A0(ctx); }
DECOMP_FUNC(000C61C0) { decomp::exact::Func_000C61C0(ctx); }
DECOMP_FUNC(000C61E0) { decomp::exact::Func_000C61E0(ctx); }
DECOMP_FUNC(000C6210) { decomp::exact::Func_000C6210(ctx); }
DECOMP_FUNC(000C62D0) { decomp::exact::Func_000C62D0(ctx); }
DECOMP_FUNC(000C63B0) { decomp::exact::Func_000C63B0(ctx); }
DECOMP_FUNC(000C6400) { decomp::exact::Func_000C6400(ctx); }
DECOMP_FUNC(000C6430) { decomp::exact::Func_000C6430(ctx); }
DECOMP_FUNC(000C6460) { decomp::exact::Func_000C6460(ctx); }
DECOMP_FUNC(000C6500) { decomp::exact::Func_000C6500(ctx); }
DECOMP_FUNC(000C6600) { decomp::exact::Func_000C6600(ctx); }
DECOMP_FUNC(000C66B0) { decomp::exact::Func_000C66B0(ctx); }
DECOMP_FUNC(000C66E0) { decomp::exact::Func_000C66E0(ctx); }
DECOMP_FUNC(000C6750) { decomp::exact::Func_000C6750(ctx); }
DECOMP_FUNC(000C71C0) { decomp::exact::Func_000C71C0(ctx); }
DECOMP_FUNC(000C7D40) { decomp::exact::Func_000C7D40(ctx); }
DECOMP_FUNC(000C7D60) { decomp::exact::Func_000C7D60(ctx); }
DECOMP_FUNC(000C7D80) { decomp::exact::Func_000C7D80(ctx); }
DECOMP_FUNC(000C7DB0) { decomp::exact::Func_000C7DB0(ctx); }
DECOMP_FUNC(000C7DE0) { decomp::exact::Func_000C7DE0(ctx); }
DECOMP_FUNC(000C7E40) { decomp::exact::Func_000C7E40(ctx); }
DECOMP_FUNC(000C7E70) { decomp::exact::Func_000C7E70(ctx); }
DECOMP_FUNC(000C7F30) { decomp::exact::Func_000C7F30(ctx); }
DECOMP_FUNC(000C7F40) { decomp::exact::Func_000C7F40(ctx); }
DECOMP_FUNC(000C7FD0) { decomp::exact::Func_000C7FD0(ctx); }
DECOMP_FUNC(000C8170) { decomp::exact::Func_000C8170(ctx); }
DECOMP_FUNC(000C8460) { decomp::exact::Func_000C8460(ctx); }
DECOMP_FUNC(000C8480) { decomp::exact::Func_000C8480(ctx); }
DECOMP_FUNC(000C8490) { decomp::exact::Func_000C8490(ctx); }
DECOMP_FUNC(000C84A0) { decomp::exact::Func_000C84A0(ctx); }
DECOMP_FUNC(000C8CE0) { decomp::exact::Func_000C8CE0(ctx); }
DECOMP_FUNC(000C8D00) { decomp::exact::Func_000C8D00(ctx); }
DECOMP_FUNC(000C9210) { decomp::exact::Func_000C9210(ctx); }
DECOMP_FUNC(000CB100) { decomp::exact::Func_000CB100(ctx); }
DECOMP_FUNC(000CB120) { decomp::exact::Func_000CB120(ctx); }
DECOMP_FUNC(000CB140) { decomp::exact::Func_000CB140(ctx); }
DECOMP_FUNC(000CB160) { decomp::exact::Func_000CB160(ctx); }
DECOMP_FUNC(000CB170) { decomp::exact::Func_000CB170(ctx); }
DECOMP_FUNC(000CB1C0) { decomp::exact::Func_000CB1C0(ctx); }
DECOMP_FUNC(000CB230) { decomp::exact::Func_000CB230(ctx); }
DECOMP_FUNC(000CB2D0) { decomp::exact::Func_000CB2D0(ctx); }
DECOMP_FUNC(000CB2E0) { decomp::exact::Func_000CB2E0(ctx); }
DECOMP_FUNC(000CB320) { decomp::exact::Func_000CB320(ctx); }
DECOMP_FUNC(000CB330) { decomp::exact::Func_000CB330(ctx); }
DECOMP_FUNC(000CB350) { decomp::exact::Func_000CB350(ctx); }
DECOMP_FUNC(000CB360) { decomp::exact::Func_000CB360(ctx); }
DECOMP_FUNC(00338EA0) { decomp::exact::Func_00338EA0(ctx); }
