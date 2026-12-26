// collision/phys: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// Func_0002B1F0 (0002B1F0): not in the symbol list
void Func_0002B1F0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 0002B1F0 push ebp
    c.ebp = R32(c.ecx + 0xA30u);  // 0002B1F1 mov ebp, [ecx+0xA30]
    c.eax = c.eax - c.ebp;  // 0002B1F7 sub eax, ebp
    c.edx = c.eax;  // 0002B1F9 mov edx, eax
    c.eax = 0x1948B0FDu;  // 0002B1FB mov eax, 0x1948B0FD
    { const int64_t p = int64_t(int32_t(c.eax)) * int32_t(c.edx); c.eax = uint32_t(p); c.edx = uint32_t(uint64_t(p) >> 32); }  // 0002B200 imul edx
    c.eax = R32(c.ecx + 0xA34u);  // 0002B202 mov eax, [ecx+0xA34]
    Push(c, c.esi);  // 0002B208 push esi
    c.edx = uint32_t(int32_t(c.edx) >> 7u);  // 0002B209 sar edx, 0x07
    c.esi = c.edx;  // 0002B20C mov esi, edx
    c.esi = c.esi >> 31u;  // 0002B20E shr esi, 0x1F
    c.esi = c.esi + c.edx;  // 0002B211 add esi, edx
    ua = c.eax; ub = 0x1u;
    Push(c, c.edi);  // 0002B216 push edi
    c.edi = R32(c.ecx + c.esi * 4 + 0xA28u);  // 0002B217 mov edi, [ecx+esi*4+0xA28]
    if (ua == ub) {  // 0002B21E jnz 0x0002B25A
        c.eax = 0u;  // 0002B220 xor eax, eax
        W32(c.ecx + 0xA28u, c.eax);  // 0002B222 mov [ecx+0xA28], eax
        c.edx = R32(c.ecx + 0xA30u);  // 0002B228 mov edx, [ecx+0xA30]
        W32(c.ecx + 0xA20u, c.edx);  // 0002B22E mov [ecx+0xA20], edx
        W32(c.ecx + 0xA2Cu, 0x1u);  // 0002B234 mov dword ptr [ecx+0xA2C], 0x01
        c.edx = R32(c.ecx + 0xA30u);  // 0002B23E mov edx, [ecx+0xA30]
        c.edi = Pop(c);  // 0002B244 pop edi
        c.edx = c.edx + 0x510u;  // 0002B245 add edx, 0x510
        c.esi = Pop(c);  // 0002B24B pop esi
        W32(c.ecx + 0xA24u, c.edx);  // 0002B24C mov [ecx+0xA24], edx
        W32(c.ecx + 0xA34u, c.eax);  // 0002B252 mov [ecx+0xA34], eax
        c.ebp = Pop(c);  // 0002B258 pop ebp
        return Ret(c);  // 0002B259 ret
    }
    c.eax = c.eax - 1u;  // 0002B25A dec eax
    W32(c.ecx + 0xA34u, c.eax);  // 0002B25B mov [ecx+0xA34], eax
    Push(c, c.ebx);  // 0002B261 push ebx
    c.ebx = R32(c.ecx + c.eax * 4 + 0xA20u);  // 0002B262 mov ebx, [ecx+eax*4+0xA20]
    c.edx = c.ebx;  // 0002B269 mov edx, ebx
    c.edx = c.edx - c.ebp;  // 0002B26B sub edx, ebp
    c.eax = 0x1948B0FDu;  // 0002B26D mov eax, 0x1948B0FD
    { const int64_t p = int64_t(int32_t(c.eax)) * int32_t(c.edx); c.eax = uint32_t(p); c.edx = uint32_t(uint64_t(p) >> 32); }  // 0002B272 imul edx
    c.edx = uint32_t(int32_t(c.edx) >> 7u);  // 0002B274 sar edx, 0x07
    c.eax = c.edx;  // 0002B277 mov eax, edx
    c.eax = c.eax >> 31u;  // 0002B279 shr eax, 0x1F
    c.eax = c.eax + c.edx;  // 0002B27C add eax, edx
    c.edx = R32(c.ecx + c.edi * 4 + 0xA20u);  // 0002B27E mov edx, [ecx+edi*4+0xA20]
    W32(c.ecx + c.edi * 4 + 0xA20u, c.ebx);  // 0002B285 mov [ecx+edi*4+0xA20], ebx
    c.ebx = R32(c.ecx + 0xA34u);  // 0002B28C mov ebx, [ecx+0xA34]
    W32(c.ecx + c.ebx * 4 + 0xA20u, c.edx);  // 0002B292 mov [ecx+ebx*4+0xA20], edx
    c.edx = R32(c.ecx + 0xA34u);  // 0002B299 mov edx, [ecx+0xA34]
    c.ebx = Pop(c);  // 0002B29F pop ebx
    W32(c.ecx + c.esi * 4 + 0xA28u, c.edx);  // 0002B2A0 mov [ecx+esi*4+0xA28], edx
    W32(c.ecx + c.eax * 4 + 0xA28u, c.edi);  // 0002B2A7 mov [ecx+eax*4+0xA28], edi
    c.edi = Pop(c);  // 0002B2AE pop edi
    c.esi = Pop(c);  // 0002B2AF pop esi
    c.ebp = Pop(c);  // 0002B2B0 pop ebp
    return Ret(c);  // 0002B2B1 ret
}

// Func_0002BA20 (0002BA20): not in the symbol list
void Func_0002BA20(X86Context& c) {
    c.eax = 0u;  // 0002BA20 xor eax, eax
    return Ret(c, 0x8);  // 0002BA22 ret 0x08
}

// Func_0002BA30 (0002BA30): not in the symbol list
void Func_0002BA30(X86Context& c) {
    c.eax = 0x80004001u;  // 0002BA30 mov eax, 0x80004001
    return Ret(c, 0x10);  // 0002BA35 ret 0x10
}

// Func_0002BA40 (0002BA40): not in the symbol list
void Func_0002BA40(X86Context& c) {
    c.eax = 0x80004001u;  // 0002BA40 mov eax, 0x80004001
    return Ret(c, 0x14);  // 0002BA45 ret 0x14
}

// Func_0002BA50 (0002BA50): not in the symbol list
void Func_0002BA50(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0002BA50 mov eax, [esp+0x04]
    c.eax = R32(c.eax + 0x38u);  // 0002BA54 mov eax, [eax+0x38]
    return Ret(c, 0x4);  // 0002BA57 ret 0x04
}

// Func_0002BA60 (0002BA60): not in the symbol list
void Func_0002BA60(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0002BA60 mov eax, [esp+0x04]
    c.eax = c.eax + 0x10u;  // 0002BA64 add eax, 0x10
    return Ret(c, 0x4);  // 0002BA67 ret 0x04
}

// Func_0002BA70 (0002BA70): not in the symbol list
void Func_0002BA70(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0002BA70 mov eax, [esp+0x04]
    c.eax = R32(c.eax + 0x34u);  // 0002BA74 mov eax, [eax+0x34]
    return Ret(c, 0x4);  // 0002BA77 ret 0x04
}

// Func_0002BA80 (0002BA80): not in the symbol list
void Func_0002BA80(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0002BA80 mov eax, [esp+0x04]
    c.eax = c.eax + 0x4u;  // 0002BA84 add eax, 0x04
    return Ret(c, 0x4);  // 0002BA87 ret 0x04
}

// Func_000BEE30 (000BEE30): not in the symbol list
void Func_000BEE30(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 000BEE30 mov ecx, [esp+0x04]
    return Jump(c, 0x000C2A40);  // 000BEE34 jmp 0x000C2A40
}

// Func_000CBAE0 (000CBAE0): not in the symbol list
void Func_000CBAE0(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 000CBAE0 mov eax, [esp+0x04]
    c.eax = R32(c.eax);  // 000CBAE4 mov eax, [eax]
    Push(c, c.eax);  // 000CBAE6 push eax
    CallAt(c, 0x001E7B0B, 0x000CBAEC);  // 000CBAE7 call 0x001E7B0B
    c.eax = 0u - c.eax;  // 000CBAEC neg eax
    c.eax = (c.eax != 0) ? 0xFFFFFFFFu : 0u;  // 000CBAEE sbb eax, eax
    c.eax = c.eax + 1u;  // 000CBAF0 inc eax
    return Ret(c);  // 000CBAF1 ret
}

// Func_000CBBE0 (000CBBE0): not in the symbol list
void Func_000CBBE0(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 000CBBE0 mov eax, [esp+0x04]
    c.eax = R32(c.eax);  // 000CBBE4 mov eax, [eax]
    Push(c, c.eax);  // 000CBBE6 push eax
    CallAt(c, 0x001E86F2, 0x000CBBEC);  // 000CBBE7 call 0x001E86F2
    c.eax = 0u - c.eax;  // 000CBBEC neg eax
    c.eax = (c.eax != 0) ? 0xFFFFFFFFu : 0u;  // 000CBBEE sbb eax, eax
    c.eax = c.eax + 1u;  // 000CBBF0 inc eax
    return Ret(c);  // 000CBBF1 ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(0002B1F0) { decomp::exact::Func_0002B1F0(ctx); }
DECOMP_FUNC(0002BA20) { decomp::exact::Func_0002BA20(ctx); }
DECOMP_FUNC(0002BA30) { decomp::exact::Func_0002BA30(ctx); }
DECOMP_FUNC(0002BA40) { decomp::exact::Func_0002BA40(ctx); }
DECOMP_FUNC(0002BA50) { decomp::exact::Func_0002BA50(ctx); }
DECOMP_FUNC(0002BA60) { decomp::exact::Func_0002BA60(ctx); }
DECOMP_FUNC(0002BA70) { decomp::exact::Func_0002BA70(ctx); }
DECOMP_FUNC(0002BA80) { decomp::exact::Func_0002BA80(ctx); }
DECOMP_FUNC(000BEE30) { decomp::exact::Func_000BEE30(ctx); }
DECOMP_FUNC(000CBAE0) { decomp::exact::Func_000CBAE0(ctx); }
DECOMP_FUNC(000CBBE0) { decomp::exact::Func_000CBBE0(ctx); }
