// qcommon/files: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// Func_000C9A60 (000C9A60): not in the symbol list
void Func_000C9A60(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 000C9A60 mov eax, [esp+0x04]
    if (c.eax == 0) c.eax = R32(0x8BFD6Cu);  // 000C9A66 cmovz eax, [0x008BFD6C]
    Push(c, c.eax);  // 000C9A6D push eax
    Push(c, 0x9207C0u);  // 000C9A6E push 0x9207C0
    CallAt(c, 0x000CB440, 0x000C9A78);  // 000C9A73 call 0x000CB440
    c.esp = c.esp + 0x8u;  // 000C9A78 add esp, 0x08
    if (c.eax == 0xFFFFFFFFu) goto loc_000C9A93;  // 000C9A7E jz 0x000C9A93
    c.edx = R32(0x92081Cu);  // 000C9A80 mov edx, [0x0092081C]
    c.eax = c.eax << 4u;  // 000C9A86 shl eax, 0x04
    c.eax = c.eax + c.edx;  // 000C9A89 add eax, edx
    if (c.eax == 0) goto loc_000C9A93;  // 000C9A8D jz 0x000C9A93
    c.eax = R32(c.eax + 0xCu);  // 000C9A8F mov eax, [eax+0x0C]
    return Ret(c);  // 000C9A92 ret
loc_000C9A93:
    c.eax = c.eax | 0xFFFFFFFFu;  // 000C9A93 or eax, 0xFFFFFFFF
    return Ret(c);  // 000C9A96 ret
}

// Func_000C9E60 (000C9E60): not in the symbol list
void Func_000C9E60(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 000C9E60 mov eax, [esp+0x04]
    Push(c, c.eax);  // 000C9E64 push eax
    Push(c, 0x920798u);  // 000C9E65 push 0x920798
    CallAt(c, 0x000CB440, 0x000C9E6F);  // 000C9E6A call 0x000CB440
    c.esp = c.esp + 0x8u;  // 000C9E6F add esp, 0x08
    if (c.eax == 0xFFFFFFFFu) goto loc_000C9E8F;  // 000C9E75 jz 0x000C9E8F
    c.edx = R32(0x920810u);  // 000C9E77 mov edx, [0x00920810]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x44u));  // 000C9E7D imul eax, eax, 0x44
    c.eax = c.eax + c.edx;  // 000C9E80 add eax, edx
    if (c.eax == 0) goto loc_000C9E8F;  // 000C9E84 jz 0x000C9E8F
    c.eax = R32(c.eax + 0x20u);  // 000C9E86 mov eax, [eax+0x20]
    c.eax = c.eax & 0xFFu;  // 000C9E89 and eax, 0xFF
    return Ret(c);  // 000C9E8E ret
loc_000C9E8F:
    c.eax = c.eax | 0xFFFFFFFFu;  // 000C9E8F or eax, 0xFFFFFFFF
    return Ret(c);  // 000C9E92 ret
}

// Func_000CA4B0 (000CA4B0): not in the symbol list
void Func_000CA4B0(X86Context& c) {
    if (c.esi == 0) {  // 000CA4B2 jnz 0x000CA4BB
        c.eax = R32(c.edx + 0x10u);  // 000CA4B4 mov eax, [edx+0x10]
        if (c.eax == 0) goto loc_000CA4F3;  // 000CA4B9 jz 0x000CA4F3
    }
    c.eax = R32(0x920814u);  // 000CA4BB mov eax, [0x00920814]
    c.ecx = c.eax + c.eax * 4;  // 000CA4C0 lea ecx, [eax+eax*4]
    c.eax = c.eax + 1u;  // 000CA4C3 inc eax
    Push(c, c.edi);  // 000CA4C4 push edi
    c.edi = R32(0x920818u);  // 000CA4C5 mov edi, [0x00920818]
    W32(0x920814u, c.eax);  // 000CA4CB mov [0x00920814], eax
    c.eax = R32(c.edx + 0x2Cu);  // 000CA4D0 mov eax, [edx+0x2C]
    c.ecx = c.edi + c.ecx * 4;  // 000CA4D3 lea ecx, [edi+ecx*4]
    CallAt(c, 0x000C9490, 0x000CA4DB);  // 000CA4D6 call 0x000C9490
    W32(c.ecx, c.eax);  // 000CA4DB mov [ecx], eax
    c.eax = R32(c.edx + 0x40u);  // 000CA4DD mov eax, [edx+0x40]
    W32(c.ecx + 0x8u, c.eax);  // 000CA4E0 mov [ecx+0x08], eax
    c.eax = R32(c.edx + 0x10u);  // 000CA4E3 mov eax, [edx+0x10]
    W32(c.ecx + 0x4u, c.eax);  // 000CA4E6 mov [ecx+0x04], eax
    c.edx = R32(c.edx + 0x14u);  // 000CA4E9 mov edx, [edx+0x14]
    W32(c.ecx + 0xCu, c.edx);  // 000CA4EC mov [ecx+0x0C], edx
    W32(c.ecx + 0x10u, c.esi);  // 000CA4EF mov [ecx+0x10], esi
    c.edi = Pop(c);  // 000CA4F2 pop edi
loc_000CA4F3:
    return Ret(c);  // 000CA4F3 ret
}

// Func_000CAA00 (000CAA00): not in the symbol list
void Func_000CAA00(X86Context& c) {
    Push(c, c.edi);  // 000CAA00 push edi
    c.edi = R32(0x8BFE7Cu);  // 000CAA01 mov edi, [0x008BFE7C]
    c.eax = c.eax | 0xFFFFFFFFu;  // 000CAA07 or eax, 0xFFFFFFFF
    c.edx = 0u;  // 000CAA0A xor edx, edx
    if (int32_t(c.edi) <= 0) goto loc_000CAA4D;  // 000CAA0E jle 0x000CAA4D
    Push(c, c.esi);  // 000CAA10 push esi
    c.esi = R32(0x8BFE80u);  // 000CAA11 mov esi, [0x008BFE80]
loc_000CAA17:
    c.ecx = R32(c.esi + c.edx * 4);  // 000CAA17 mov ecx, [esi+edx*4]
    c.ecx = R32(c.ecx + 0x40u);  // 000CAA1A mov ecx, [ecx+0x40]
    if (c.ecx > 0x5u) goto loc_000CAA47;  // 000CAA20 jnbe 0x000CAA47
    switch (R32(c.ecx * 4 + 0xCAA50u)) {  // 000CAA22 jmp [ecx*4+0xCAA50]
    case 0xCAA29u: goto loc_000CAA29;
    case 0xCAA32u: goto loc_000CAA32;
    case 0xCAA42u: goto loc_000CAA42;
    default: return Jump(c, R32(c.ecx * 4 + 0xCAA50u));
    }
loc_000CAA29:
    if (c.eax != 0xFFFFFFFFu) goto loc_000CAA47;  // 000CAA2C jnz 0x000CAA47
    c.eax = 0u;  // 000CAA2E xor eax, eax
    goto loc_000CAA47;  // 000CAA30 jmp 0x000CAA47
loc_000CAA32:
    if (c.eax != 0xFFFFFFFFu) {  // 000CAA35 jz 0x000CAA3B
        if (c.eax != 0) goto loc_000CAA47;  // 000CAA39 jnz 0x000CAA47
    }
    c.eax = 0x1u;  // 000CAA3B mov eax, 0x01
    goto loc_000CAA47;  // 000CAA40 jmp 0x000CAA47
loc_000CAA42:
    c.eax = 0x2u;  // 000CAA42 mov eax, 0x02
loc_000CAA47:
    c.edx = c.edx + 1u;  // 000CAA47 inc edx
    if (int32_t(c.edx) < int32_t(c.edi)) goto loc_000CAA17;  // 000CAA4A jl 0x000CAA17
    c.esi = Pop(c);  // 000CAA4C pop esi
loc_000CAA4D:
    c.edi = Pop(c);  // 000CAA4D pop edi
    return Ret(c);  // 000CAA4E ret
}

// Func_000CAA70 (000CAA70): not in the symbol list
void Func_000CAA70(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 000CAA70 mov eax, [esp+0x04]
    c.eax = c.eax + 1u;  // 000CAA74 inc eax
    if (c.eax > 0x3u) goto loc_000CAA99;  // 000CAA78 jnbe 0x000CAA99
    switch (R32(c.eax * 4 + 0xCAAA0u)) {  // 000CAA7A jmp [eax*4+0xCAAA0]
    case 0xCAA81u: goto loc_000CAA81;
    case 0xCAA87u: goto loc_000CAA87;
    case 0xCAA8Du: goto loc_000CAA8D;
    case 0xCAA93u: goto loc_000CAA93;
    default: return Jump(c, R32(c.eax * 4 + 0xCAAA0u));
    }
loc_000CAA81:
    c.eax = 0x417FE4u;  // 000CAA81 mov eax, 0x417FE4
    return Ret(c);  // 000CAA86 ret
loc_000CAA87:
    c.eax = 0x7CE6E8u;  // 000CAA87 mov eax, 0x7CE6E8
    return Ret(c);  // 000CAA8C ret
loc_000CAA8D:
    c.eax = 0x7CE6E0u;  // 000CAA8D mov eax, 0x7CE6E0
    return Ret(c);  // 000CAA92 ret
loc_000CAA93:
    c.eax = 0x7CE6D8u;  // 000CAA93 mov eax, 0x7CE6D8
    return Ret(c);  // 000CAA98 ret
loc_000CAA99:
    c.eax = 0x4172DCu;  // 000CAA99 mov eax, 0x4172DC
    return Ret(c);  // 000CAA9E ret
}

// Func_000CAAB0 (000CAAB0): not in the symbol list
void Func_000CAAB0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    if (R32(0x8BFD80u) == 0x1u) {  // 000CAAB7 jnz 0x000CAAC6
        c.eax = R32(0x920784u);  // 000CAAB9 mov eax, [0x00920784]
        Push(c, 0xFFFFFFFFu);  // 000CAABE push 0xFFFFFFFF
        Push(c, c.eax);  // 000CAAC0 push eax
        CallAt(c, 0x001E86AB, 0x000CAAC6);  // 000CAAC1 call 0x001E86AB
    }
    c.eax = R32(0x8BFE7Cu);  // 000CAAC6 mov eax, [0x008BFE7C]
    Push(c, c.ebx);  // 000CAACB push ebx
    Push(c, c.edi);  // 000CAACC push edi
    c.ebx = 0u;  // 000CAACD xor ebx, ebx
    c.edi = 0u;  // 000CAACF xor edi, edi
    if (int32_t(c.eax) <= int32_t(c.ebx)) goto loc_000CAB47;  // 000CAAD3 jle 0x000CAB47
    Push(c, c.esi);  // 000CAAD5 push esi
    goto loc_000CAAE0;  // 000CAAD6 jmp 0x000CAAE0
loc_000CAAE0:
    c.ecx = R32(0x8BFE80u);  // 000CAAE0 mov ecx, [0x008BFE80]
    c.esi = R32(c.ecx + c.edi * 4);  // 000CAAE6 mov esi, [ecx+edi*4]
    if (R32(c.esi + 0x40u) != 0x5u) goto loc_000CAB3C;  // 000CAAED jnz 0x000CAB3C
    c.eax = R32(c.esi + 0x30u);  // 000CAAEF mov eax, [esi+0x30]
    Push(c, c.eax);  // 000CAAF2 push eax
    Push(c, 0x920798u);  // 000CAAF3 push 0x920798
    CallAt(c, 0x000CB440, 0x000CAAFD);  // 000CAAF8 call 0x000CB440
    c.esp = c.esp + 0x8u;  // 000CAAFD add esp, 0x08
    if (c.eax == 0xFFFFFFFFu) goto loc_000CAB24;  // 000CAB03 jz 0x000CAB24
    c.edx = R32(0x920810u);  // 000CAB05 mov edx, [0x00920810]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x44u));  // 000CAB0B imul eax, eax, 0x44
    c.eax = c.eax + c.edx;  // 000CAB0E add eax, edx
    if (c.eax == c.ebx) goto loc_000CAB24;  // 000CAB12 jz 0x000CAB24
    c.ecx = R32(c.eax + 0x2Cu);  // 000CAB14 mov ecx, [eax+0x2C]
    if (c.ecx != 0x6u) {  // 000CAB1A jz 0x000CAB21
        if (c.ecx != 0x7u) goto loc_000CAB24;  // 000CAB1F jnz 0x000CAB24
    }
    W32(c.eax + 0x2Cu, c.ebx);  // 000CAB21 mov [eax+0x2C], ebx
loc_000CAB24:
    W32(c.esi + 0x40u, c.ebx);  // 000CAB24 mov [esi+0x40], ebx
    if (R32(0x8BFD80u) != 0x1u) goto loc_000CAB3C;  // 000CAB2E jnz 0x000CAB3C
    c.edx = R32(0x920788u);  // 000CAB30 mov edx, [0x00920788]
    Push(c, c.edx);  // 000CAB36 push edx
    CallAt(c, 0x001E857D, 0x000CAB3C);  // 000CAB37 call 0x001E857D
loc_000CAB3C:
    c.eax = R32(0x8BFE7Cu);  // 000CAB3C mov eax, [0x008BFE7C]
    c.edi = c.edi + 1u;  // 000CAB41 inc edi
    if (int32_t(c.edi) < int32_t(c.eax)) goto loc_000CAAE0;  // 000CAB44 jl 0x000CAAE0
    c.esi = Pop(c);  // 000CAB46 pop esi
loc_000CAB47:
    ua = R32(0x8BFD80u); ub = 0x1u;
    c.edi = Pop(c);  // 000CAB4E pop edi
    c.ebx = Pop(c);  // 000CAB4F pop ebx
    if (ua == ub) {  // 000CAB50 jnz 0x000CAB5D
        c.eax = R32(0x920784u);  // 000CAB52 mov eax, [0x00920784]
        Push(c, c.eax);  // 000CAB57 push eax
        CallAt(c, 0x001E85F5, 0x000CAB5D);  // 000CAB58 call 0x001E85F5
    }
    return Ret(c);  // 000CAB5D ret
}

// Func_000CAB60 (000CAB60): not in the symbol list
void Func_000CAB60(X86Context& c) {
    Push(c, c.esi);  // 000CAB60 push esi
    Push(c, 0x9207C0u);  // 000CAB61 push 0x9207C0
    CallAt(c, 0x000CB510, 0x000CAB6B);  // 000CAB66 call 0x000CB510
    c.esi = c.eax;  // 000CAB6B mov esi, eax
    c.eax = R32(c.esp + 0xCu);  // 000CAB6D mov eax, [esp+0x0C]
    c.ecx = R32(c.eax);  // 000CAB71 mov ecx, [eax]
    Push(c, c.ecx);  // 000CAB73 push ecx
    Push(c, c.esi);  // 000CAB74 push esi
    CallAt(c, 0x000C9980, 0x000CAB7A);  // 000CAB75 call 0x000C9980
    c.esp = c.esp + 0xCu;  // 000CAB7A add esp, 0x0C
    c.eax = c.esi;  // 000CAB7D mov eax, esi
    c.esi = Pop(c);  // 000CAB7F pop esi
    return Ret(c);  // 000CAB80 ret
}

// Func_000CAB90 (000CAB90): not in the symbol list
void Func_000CAB90(X86Context& c) {
    Push(c, c.esi);  // 000CAB90 push esi
    Push(c, 0x920798u);  // 000CAB91 push 0x920798
    CallAt(c, 0x000CB5E0, 0x000CAB9B);  // 000CAB96 call 0x000CB5E0
    c.esi = c.eax;  // 000CAB9B mov esi, eax
    c.esp = c.esp + 0x4u;  // 000CAB9D add esp, 0x04
    if (c.esi == 0xFFFFFFFFu) goto loc_000CABFE;  // 000CABA3 jz 0x000CABFE
    Push(c, c.ebx);  // 000CABA5 push ebx
    Push(c, c.ebp);  // 000CABA6 push ebp
    c.ebp = R32(c.esp + 0x10u);  // 000CABA7 mov ebp, [esp+0x10]
    Push(c, c.edi);  // 000CABAB push edi
    // 000CABAC lea esp, [esp] (filler)
loc_000CABB0:
    Push(c, c.esi);  // 000CABB0 push esi
    Push(c, 0x920798u);  // 000CABB1 push 0x920798
    c.ebx = c.esi;  // 000CABB6 mov ebx, esi
    CallAt(c, 0x000CB440, 0x000CABBD);  // 000CABB8 call 0x000CB440
    c.esp = c.esp + 0x8u;  // 000CABBD add esp, 0x08
    if (c.eax != 0xFFFFFFFFu) {  // 000CABC3 jz 0x000CABD4
        c.ecx = R32(0x920810u);  // 000CABC5 mov ecx, [0x00920810]
        c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x44u));  // 000CABCB imul eax, eax, 0x44
        c.eax = c.eax + c.ecx;  // 000CABCE add eax, ecx
        c.edi = c.eax;  // 000CABD0 mov edi, eax
        goto loc_000CABD6;  // 000CABD2 jmp 0x000CABD6
    }
    c.edi = 0u;  // 000CABD4 xor edi, edi
loc_000CABD6:
    Push(c, c.esi);  // 000CABD6 push esi
    Push(c, 0x920798u);  // 000CABD7 push 0x920798
    CallAt(c, 0x000CB600, 0x000CABE1);  // 000CABDC call 0x000CB600
    c.esi = c.eax;  // 000CABE1 mov esi, eax
    c.eax = R32(c.edi + 0x8u);  // 000CABE3 mov eax, [edi+0x08]
    c.esp = c.esp + 0x8u;  // 000CABE6 add esp, 0x08
    if (c.eax == c.ebp) {  // 000CABEB jnz 0x000CABF6
        Push(c, c.ebx);  // 000CABED push ebx
        CallAt(c, 0x000CA0E0, 0x000CABF3);  // 000CABEE call 0x000CA0E0
        c.esp = c.esp + 0x4u;  // 000CABF3 add esp, 0x04
    }
    if (c.esi != 0xFFFFFFFFu) goto loc_000CABB0;  // 000CABF9 jnz 0x000CABB0
    c.edi = Pop(c);  // 000CABFB pop edi
    c.ebp = Pop(c);  // 000CABFC pop ebp
    c.ebx = Pop(c);  // 000CABFD pop ebx
loc_000CABFE:
    c.esi = Pop(c);  // 000CABFE pop esi
    return Ret(c);  // 000CABFF ret
}

// Func_000CAC00 (000CAC00): not in the symbol list
void Func_000CAC00(X86Context& c) {
    Push(c, c.esi);  // 000CAC00 push esi
    c.esi = R32(c.esp + 0x8u);  // 000CAC01 mov esi, [esp+0x08]
    Push(c, c.esi);  // 000CAC05 push esi
    CallAt(c, 0x000CAB90, 0x000CAC0B);  // 000CAC06 call 0x000CAB90
    Push(c, c.esi);  // 000CAC0B push esi
    Push(c, 0x9207C0u);  // 000CAC0C push 0x9207C0
    CallAt(c, 0x000CB580, 0x000CAC16);  // 000CAC11 call 0x000CB580
    c.esp = c.esp + 0xCu;  // 000CAC16 add esp, 0x0C
    c.esi = Pop(c);  // 000CAC19 pop esi
    return Ret(c);  // 000CAC1A ret
}

// Func_000CB0D0 (000CB0D0): not in the symbol list
void Func_000CB0D0(X86Context& c) {
    c.eax = 0x10200u;  // 000CB0D0 mov eax, 0x10200
    return Ret(c);  // 000CB0D5 ret
}

// Func_000CB0E0 (000CB0E0): not in the symbol list
void Func_000CB0E0(X86Context& c) {
    return Ret(c);  // 000CB0E0 ret
}

// Func_000CB9A0 (000CB9A0): not in the symbol list
void Func_000CB9A0(X86Context& c) {
    return Ret(c);  // 000CB9A0 ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(000C9A60) { decomp::exact::Func_000C9A60(ctx); }
DECOMP_FUNC(000C9E60) { decomp::exact::Func_000C9E60(ctx); }
DECOMP_FUNC(000CA4B0) { decomp::exact::Func_000CA4B0(ctx); }
DECOMP_FUNC(000CAA00) { decomp::exact::Func_000CAA00(ctx); }
DECOMP_FUNC(000CAA70) { decomp::exact::Func_000CAA70(ctx); }
DECOMP_FUNC(000CAAB0) { decomp::exact::Func_000CAAB0(ctx); }
DECOMP_FUNC(000CAB60) { decomp::exact::Func_000CAB60(ctx); }
DECOMP_FUNC(000CAB90) { decomp::exact::Func_000CAB90(ctx); }
DECOMP_FUNC(000CAC00) { decomp::exact::Func_000CAC00(ctx); }
DECOMP_FUNC(000CB0D0) { decomp::exact::Func_000CB0D0(ctx); }
DECOMP_FUNC(000CB0E0) { decomp::exact::Func_000CB0E0(ctx); }
DECOMP_FUNC(000CB9A0) { decomp::exact::Func_000CB9A0(ctx); }
