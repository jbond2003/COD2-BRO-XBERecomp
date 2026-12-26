// crt / crt: decompiled functions of this engine module, gathered from the batches they were done in
// (each part below keeps its batch's notes). Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine
// (GPL-2.0-or-later, used here under GPL-3.0); the code is rebuilt from the game's own code.
#include "decomp/fpu.h"
#include "decomp/decomp.h"
#include <cmath>
#include <utility>
#include "decomp/regs.h"

// ---- from actor.cpp ----
// The AI soldiers (actors) and their sentients: the per-sentient records an actor keeps (positions, attack and
// last-known times), the state stack's transitions and a few state callbacks, the anim scripts to run, the path
// copies and lookahead, the actor and sentient lists by team and the path node handles.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
namespace decomp {

// flag 0x10 of the path's +0x3bc, as 0 or 1
uint32_t Path_Flag10(uint32_t path) { return (at<uint32_t>(path, 0x3BC) >> 4) & 1; }

// flag 0x40 of the path's +0x3bc, as 0 or 1
uint32_t Path_Flag40(uint32_t path) { return (at<uint32_t>(path, 0x3BC) >> 6) & 1; }

// flag 1 of the path's +0x3bc
uint32_t Path_Flag1(uint32_t path) { return at<uint32_t>(path, 0x3BC) & 1; }

// the path's current corner (+0x386) is past the first
uint32_t Path_PastFirstCorner(uint32_t path) { return at<int16_t>(path, 0x386) > 0 ? 1 : 0; }

// the path has corners (+0x380)
uint32_t Path_HasCorners(uint32_t path) { return at<int16_t>(path, 0x380) > 0 ? 1 : 0; }

// keeps value at 0x00926d4c
uint32_t AI_SetGlobal926D4C(uint32_t value) {
    title_global<uint32_t>(0x00926D4C) = value;
    return value;
}

// the entry of the table at 0x008ff02c
uint32_t AI_TableEntry8FF02C(uint32_t index) { return title_global<uint32_t>(0x008FF02C + index * 4); }

// a sort compare by +4, highest first: b's +4 less a's
uint32_t AI_CompareField4Descending(uint32_t a, uint32_t b) { return uint32_t(Wrap(at<uint32_t>(b, 4) - at<uint32_t>(a, 4))); }
}  // namespace

using decomp::Arg;

// the path in eax; the flag in eax
namespace decomp::exact {
using regs::R32, regs::W32, regs::R16, regs::W16, regs::R8, regs::W8, regs::F, regs::Push, regs::Pop, regs::CallAt, regs::Jump, regs::Ret,
    regs::LoadSS, regs::SetLow8, regs::SetHigh8, regs::SetLow16;
static void Path_Flag10(X86Context& c) {
    c.eax = R32(c.eax + 0x3BCu);  // 001FB000 mov eax, [eax+0x3BC]
    c.eax = c.eax >> 4u;  // 001FB006 shr eax, 0x04
    c.eax = c.eax & 0x1u;  // 001FB009 and eax, 0x01
    return Ret(c);  // 001FB00C ret
}
}  // namespace decomp::exact
DECOMP_FUNC(001FB000) { decomp::exact::Path_Flag10(ctx); }

// the path in ecx; the answer in eax
namespace decomp::exact {
static void Path_PastFirstCorner(X86Context& c) {
    c.eax = 0u;  // 001FB010 xor eax, eax
    SetLow8(c.eax, (int16_t(uint32_t(R16(c.ecx + 0x386u))) > int16_t((c.eax & 0xFFFF))) ? 1u : 0u);  // 001FB019 setnle al
    return Ret(c);  // 001FB01C ret
}
}  // namespace decomp::exact
DECOMP_FUNC(001FB010) { decomp::exact::Path_PastFirstCorner(ctx); }

// the path in eax; the flag in eax
namespace decomp::exact {
static void Path_Flag40(X86Context& c) {
    c.eax = R32(c.eax + 0x3BCu);  // 001FB020 mov eax, [eax+0x3BC]
    c.eax = c.eax >> 6u;  // 001FB026 shr eax, 0x06
    c.eax = c.eax & 0x1u;  // 001FB029 and eax, 0x01
    return Ret(c);  // 001FB02C ret
}
}  // namespace decomp::exact
DECOMP_FUNC(001FB020) { decomp::exact::Path_Flag40(ctx); }

// the path in eax; the flag in eax
namespace decomp::exact {
static void Path_Flag1(X86Context& c) {
    c.eax = R32(c.eax + 0x3BCu);  // 001FB030 mov eax, [eax+0x3BC]
    c.eax = c.eax & 0x1u;  // 001FB036 and eax, 0x01
    return Ret(c);  // 001FB039 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(001FB030) { decomp::exact::Path_Flag1(ctx); }

// the path in ecx; the answer in eax
namespace decomp::exact {
static void Path_HasCorners(X86Context& c) {
    c.eax = 0u;  // 001FB040 xor eax, eax
    SetLow8(c.eax, (int16_t(uint32_t(R16(c.ecx + 0x380u))) > int16_t((c.eax & 0xFFFF))) ? 1u : 0u);  // 001FB049 setnle al
    return Ret(c);  // 001FB04C ret
}
}  // namespace decomp::exact
DECOMP_FUNC(001FB040) { decomp::exact::Path_HasCorners(ctx); }

// the path in ecx, out in eax; the answer in eax
namespace decomp::exact {
// for a path with corners: out gets the corner count plus one and -2, and the answer is 1; else 0
static void Path_GetCornerRange(X86Context& c) {
    if (uint32_t(R16(c.ecx + 0x380u)) == 0x0u) {  // 001FB0B8 jnz 0x001FB0BD
        c.eax = 0u;  // 001FB0BA xor eax, eax
        return Ret(c);  // 001FB0BC ret
    }
    W32(c.eax + 0x4u, 0xFFFFFFFEu);  // 001FB0BD mov dword ptr [eax+0x04], 0xFFFFFFFE
    c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.ecx + 0x380u)))));  // 001FB0C4 movsx ecx, word ptr [ecx+0x380]
    c.ecx = c.ecx + 1u;  // 001FB0CB inc ecx
    W32(c.eax, c.ecx);  // 001FB0CC mov [eax], ecx
    c.eax = 0x1u;  // 001FB0CE mov eax, 0x01
    return Ret(c);  // 001FB0D3 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(001FB0B0) { decomp::exact::Path_GetCornerRange(ctx); }

// the value on the stack, also in eax
DECOMP_FUNC(001FA100) {
    ctx.eax = decomp::AI_SetGlobal926D4C(decomp::Arg(ctx, 0));
    decomp::ReturnCdecl(ctx);
}

// the index in eax; the entry in eax
namespace decomp::exact {
using regs::R32, regs::W32, regs::R16, regs::W16, regs::R8, regs::W8, regs::F, regs::Push, regs::Pop, regs::CallAt, regs::Jump, regs::Ret,
    regs::LoadSS, regs::SetLow8, regs::SetHigh8, regs::SetLow16;
static void AI_TableEntry8FF02C(X86Context& c) {
    c.eax = R32(c.eax * 4 + 0x8FF02Cu);  // 001FA500 mov eax, [eax*4+0x8FF02C]
    return Ret(c);  // 001FA507 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(001FA500) { decomp::exact::AI_TableEntry8FF02C(ctx); }

// the object in eax, the value in edx
namespace decomp::exact {
// clears +8 of the object when it is value; ecx as the game leaves it
static void AI_ClearField8If(X86Context& c) {
    c.ecx = R32(c.eax + 0x8u);  // 001FA620 mov ecx, [eax+0x08]
    if (c.ecx == c.edx) {  // 001FA625 jnz 0x001FA62E
        W32(c.eax + 0x8u, 0x0u);  // 001FA627 mov dword ptr [eax+0x08], 0x00
    }
    return Ret(c);  // 001FA62E ret
}
}  // namespace decomp::exact
DECOMP_FUNC(001FA620) { decomp::exact::AI_ClearField8If(ctx); }

// the object in eax, the value in edx, the other on the stack
namespace decomp::exact {
// +8 of the object becomes +8 of other when its +4 is value, else 0
static void AI_CopyField8If(X86Context& c) {
    c.ecx = R32(c.eax + 0x4u);  // 001FA630 mov ecx, [eax+0x04]
    if (c.ecx == c.edx) {  // 001FA635 jnz 0x001FA642
        c.edx = R32(c.esp + 0x4u);  // 001FA637 mov edx, [esp+0x04]
        c.ecx = R32(c.edx + 0x8u);  // 001FA63B mov ecx, [edx+0x08]
        W32(c.eax + 0x8u, c.ecx);  // 001FA63E mov [eax+0x08], ecx
        return Ret(c);  // 001FA641 ret
    }
    W32(c.eax + 0x8u, 0x0u);  // 001FA642 mov dword ptr [eax+0x08], 0x00
    return Ret(c);  // 001FA649 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(001FA630) { decomp::exact::AI_CopyField8If(ctx); }

// the value in xmm0; the integer in eax
namespace decomp::exact {
// xmm0 times 0x0083eb38 as an integer from -500 to 1000; xmm0 as the game leaves it
static void AI_ScaleToClampedInt(X86Context& c) {
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EB38u));  // 001FA650 mulss xmm0, [0x0083EB38]
    c.eax = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 001FA658 cvttss2si eax, xmm0
    if (int32_t(c.eax) < int32_t(0xFFFFFE0Cu)) {  // 001FA661 jnl 0x001FA669
        c.eax = 0xFFFFFE0Cu;  // 001FA663 mov eax, 0xFFFFFE0C
        return Ret(c);  // 001FA668 ret
    }
    if (int32_t(c.eax) > int32_t(0x3E8u)) {  // 001FA66E jle 0x001FA675
        c.eax = 0x3E8u;  // 001FA670 mov eax, 0x3E8
    }
    return Ret(c);  // 001FA675 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(001FA650) { decomp::exact::AI_ScaleToClampedInt(ctx); }

// a and b on the stack; the difference in eax, a in ecx
DECOMP_FUNC(001FA990) {
    ctx.eax = decomp::AI_CompareField4Descending(decomp::Arg(ctx, 0), decomp::Arg(ctx, 1));
    ctx.ecx = decomp::Arg(ctx, 0);
    decomp::ReturnCdecl(ctx);
}

// ---- from crt_hand.cpp ----
// CRT functions whose flags cross a label or come from a carry (_ftol2, _control87, wcsncpy, wcscmp, the C locale's
// CompareStringA, the exception type match, the 12-byte long double multiply) and a wide string hash (a1).
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written instruction for instruction (each line has the instruction it comes from): every register the game's code
// sets is set the same way, pushes land where the game's do, calls are made with the game's return addresses, and the
// branches are the game's. A carry an adc or sbb reads is worked out from the instruction that set it (each such line
// says which), as is a jump whose compare comes before a label.
namespace decomp {
namespace {
using namespace regs;

// st(i) of the x87 stack
inline double& ST(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }
// fstp dword [a]: st0 stored as a float and popped
inline void FstpF(X86Context& c, uint32_t a) {
    kernel::G<float>(a) = float(ST(c, 0));
    x87_pop(c);
}

// CRT_ftol2: _ftol2's x87 path: st0 to a 64-bit integer in edx:eax, truncated whatever the rounding mode: rounded by fistp, then the difference from st0 (as a float) moves the result by one toward zero when the rounding went the other way; st0 is popped
void CRT_ftol2(X86Context& c) {
    uint32_t cf = 0;
    Push(c, c.ebp);  // 001F0BF4 push ebp
    c.ebp = c.esp;  // 001F0BF5 mov ebp, esp
    c.esp = c.esp - 0x20u;  // 001F0BF7 sub esp, 0x20
    c.esp = c.esp & 0xFFFFFFF0u;  // 001F0BFA and esp, 0xFFFFFFF0
    { double v = ST(c, 0); x87_push(c, v); }  // 001F0BFD fld st0
    { uint32_t ea = (uint32_t)(c.esp + 0x18u); kernel::G<float>(ea) = (float)ST(c, 0); }  // 001F0BFF fst [esp+0x18]
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<uint64_t>(ea) = (uint64_t)x87_to_i64(c, ST(c, 0)); x87_pop(c); }  // 001F0C03 fistp [esp+0x10]
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); x87_push(c, (double)(int64_t)kernel::G<uint64_t>(ea)); }  // 001F0C07 fild [esp+0x10]
    c.edx = R32(c.esp + 0x18u);  // 001F0C0B mov edx, [esp+0x18]
    c.eax = R32(c.esp + 0x10u);  // 001F0C0F mov eax, [esp+0x10]
    if (c.eax == 0) goto loc_001F0C53;  // 001F0C15 jz 0x001F0C53
loc_001F0C17:
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, X87Sub(d, s)); x87_pop(c); }  // 001F0C17 fsubp st1, st0
    if (int32_t(c.edx) < 0) {  // 001F0C1B jns 0x001F0C3B
        FstpF(c, c.esp);  // 001F0C1D fstp [esp]
        c.ecx = R32(c.esp);  // 001F0C20 mov ecx, [esp]
        c.ecx = c.ecx ^ 0x80000000u;  // 001F0C23 xor ecx, 0x80000000
        cf = c.ecx >= 0x80000001u;  // the carry of the add below
        c.ecx = c.ecx + 0x7FFFFFFFu;  // 001F0C29 add ecx, 0x7FFFFFFF
        c.eax = c.eax + cf;  // 001F0C2F adc eax, 0x00
        cf = cf && c.eax == 0u;  // its carry
        c.edx = R32(c.esp + 0x14u);  // 001F0C32 mov edx, [esp+0x14]
        c.edx = c.edx + cf;  // 001F0C36 adc edx, 0x00
        goto loc_001F0C67;  // 001F0C39 jmp 0x001F0C67
    }
    FstpF(c, c.esp);  // 001F0C3B fstp [esp]
    c.ecx = R32(c.esp);  // 001F0C3E mov ecx, [esp]
    cf = c.ecx >= 0x80000001u;  // the carry of the add below
    c.ecx = c.ecx + 0x7FFFFFFFu;  // 001F0C41 add ecx, 0x7FFFFFFF
    { const uint32_t borrow = cf && c.eax == 0u; c.eax = c.eax - cf; cf = borrow; }  // 001F0C47 sbb eax, 0x00
    c.edx = R32(c.esp + 0x14u);  // 001F0C4A mov edx, [esp+0x14]
    c.edx = c.edx - cf;  // 001F0C4E sbb edx, 0x00
    goto loc_001F0C67;  // 001F0C51 jmp 0x001F0C67
loc_001F0C53:
    c.edx = R32(c.esp + 0x14u);  // 001F0C53 mov edx, [esp+0x14]
    if ((c.edx & 0x7FFFFFFFu) != 0) goto loc_001F0C17;  // 001F0C5D jnz 0x001F0C17
    FstpF(c, c.esp + 0x18u);  // 001F0C5F fstp [esp+0x18]
    FstpF(c, c.esp + 0x18u);  // 001F0C63 fstp [esp+0x18]
loc_001F0C67:
    c.esp = c.ebp; c.ebp = Pop(c);  // 001F0C67 leave
    return Ret(c);  // 001F0C68 ret
}

// WStr_HashToHex12: the hash of a wide string (first argument): for each character h = (h * 0x10000 + ch) mod 0xFFFFFFFFFFC5 (CRT_allmul, CRT_aullrem), written as 12 hex digits at the second argument, most significant first, then a 0 (ret 0xC)
void WStr_HashToHex12(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebp);  // 001E8B82 push ebp
    c.ebp = c.esp;  // 001E8B83 mov ebp, esp
    Push(c, c.ecx);  // 001E8B85 push ecx
    Push(c, c.ecx);  // 001E8B86 push ecx
    W32(c.ebp - 0x8u, R32(c.ebp - 0x8u) & 0x0u);  // 001E8B87 and dword ptr [ebp-0x08], 0x00
    W32(c.ebp - 0x4u, R32(c.ebp - 0x4u) & 0x0u);  // 001E8B8B and dword ptr [ebp-0x04], 0x00
    Push(c, c.ebx);  // 001E8B8F push ebx
    Push(c, c.esi);  // 001E8B90 push esi
    c.esi = R32(c.ebp + 0x8u);  // 001E8B91 mov esi, [ebp+0x08]
    c.eax = 0u;  // 001E8B94 xor eax, eax
    SetLow16(c.eax, uint32_t(R16(c.esi)));  // 001E8B96 mov ax, word ptr [esi]
    ua = (c.eax & 0xFFFF);
    Push(c, c.edi);  // 001E8B9C push edi
    if (ua == 0) goto loc_001E8BDF;  // 001E8B9D jz 0x001E8BDF
    c.edi = c.eax;  // 001E8B9F mov edi, eax
loc_001E8BA1:
    Push(c, 0x0u);  // 001E8BA1 push 0x00
    Push(c, 0x10000u);  // 001E8BA3 push 0x10000
    Push(c, R32(c.ebp - 0x4u));  // 001E8BA8 push [ebp-0x04]
    Push(c, R32(c.ebp - 0x8u));  // 001E8BAB push [ebp-0x08]
    CallAt(c, 0x001F1170, 0x001E8BB3);  // 001E8BAE call 0x001F1170
    c.ecx = c.eax;  // 001E8BB3 mov ecx, eax
    c.eax = (c.edi & 0xFFFF);  // 001E8BB5 movzx eax, di
    c.ebx = c.edx;  // 001E8BB8 mov ebx, edx
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 001E8BBA cdq
    Push(c, 0xFFFFu);  // 001E8BBB push 0xFFFF
    c.ecx = c.ecx + c.eax;  // 001E8BC0 add ecx, eax
    Push(c, 0xFFFFFFC5u);  // 001E8BC2 push 0xFFFFFFC5
    c.ebx = c.ebx + c.edx + (c.ecx < c.eax ? 1u : 0u);  // 001E8BC4 adc ebx, edx (the carry of add ecx, eax)
    Push(c, c.ebx);  // 001E8BC6 push ebx
    Push(c, c.ecx);  // 001E8BC7 push ecx
    CallAt(c, 0x001F1730, 0x001E8BCD);  // 001E8BC8 call 0x001F1730
    c.esi = c.esi + 1u;  // 001E8BCD inc esi
    c.esi = c.esi + 1u;  // 001E8BCE inc esi
    c.edi = 0u;  // 001E8BCF xor edi, edi
    SetLow16(c.edi, uint32_t(R16(c.esi)));  // 001E8BD1 mov di, word ptr [esi]
    ua = (c.edi & 0xFFFF);
    W32(c.ebp - 0x8u, c.eax);  // 001E8BD7 mov [ebp-0x08], eax
    W32(c.ebp - 0x4u, c.edx);  // 001E8BDA mov [ebp-0x04], edx
    if (ua != 0) goto loc_001E8BA1;  // 001E8BDD jnz 0x001E8BA1
loc_001E8BDF:
    c.edi = R32(c.ebp + 0xCu);  // 001E8BDF mov edi, [ebp+0x0C]
    Push(c, 0xBu);  // 001E8BE2 push 0x0B
    c.esi = Pop(c);  // 001E8BE4 pop esi
    c.ebx = 0u;  // 001E8BE5 xor ebx, ebx
loc_001E8BE7:
    c.eax = R32(c.ebp - 0x8u);  // 001E8BE7 mov eax, [ebp-0x08]
    c.edx = R32(c.ebp - 0x4u);  // 001E8BEA mov edx, [ebp-0x04]
    c.ecx = c.ebx;  // 001E8BED mov ecx, ebx
    CallAt(c, 0x001F2470, 0x001E8BF4);  // 001E8BEF call 0x001F2470
    c.eax = c.eax & 0xFu;  // 001E8BF4 and eax, 0x0F
    Push(c, c.eax);  // 001E8BF7 push eax
    CallAt(c, 0x001E8B6E, 0x001E8BFD);  // 001E8BF8 call 0x001E8B6E
    W8(c.esi + c.edi * 1, uint8_t((c.eax & 0xFF)));  // 001E8BFD mov byte ptr [esi+edi*1], al
    c.ebx = c.ebx + 0x4u;  // 001E8C00 add ebx, 0x04
    c.esi = c.esi - 1u;  // 001E8C03 dec esi
    if (int32_t(c.ebx) <= int32_t(0x2Cu)) goto loc_001E8BE7;  // 001E8C07 jle 0x001E8BE7
    W8(c.edi + 0xCu, uint8_t(0x0u));  // 001E8C09 mov byte ptr [edi+0x0C], 0x00
    c.edi = Pop(c);  // 001E8C0D pop edi
    c.esi = Pop(c);  // 001E8C0E pop esi
    c.ebx = Pop(c);  // 001E8C0F pop ebx
    c.esp = c.ebp; c.ebp = Pop(c);  // 001E8C10 leave
    return Ret(c, 0xC);  // 001E8C11 ret 0x0C
}

// CRT_CompareStringA: the C locale's CompareStringA (flags, string 1, length 1, string 2, length 2; ret 0x14): 1, 2 or 3 for less, equal or greater, by the character class table 0x8CFF18 and the flags 1, 4 and 0x1000 (the result through the table 0x8D0318); 0 and error 0x57 (0x1E7CAC) for a null string or a length below -1
void CRT_CompareStringA(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 001EE4F6 push ebp
    c.ebp = c.esp;  // 001EE4F7 mov ebp, esp
    Push(c, c.ecx);  // 001EE4F9 push ecx
    Push(c, c.ecx);  // 001EE4FA push ecx
    c.ecx = R32(c.ebp + 0x8u);  // 001EE4FB mov ecx, [ebp+0x08]
    c.eax = c.ecx;  // 001EE4FE mov eax, ecx
    c.eax = c.eax >> 12u;  // 001EE500 shr eax, 0x0C
    Push(c, c.ebx);  // 001EE503 push ebx
    Push(c, c.esi);  // 001EE504 push esi
    c.edx = c.ecx;  // 001EE505 mov edx, ecx
    c.esi = 0u;  // 001EE507 xor esi, esi
    c.eax = ~c.eax;  // 001EE509 not eax
    c.edx = c.edx & 0x1u;  // 001EE50B and edx, 0x01
    c.ecx = c.ecx & 0x4u;  // 001EE50E and ecx, 0x04
    c.eax = c.eax & 0x1u;  // 001EE511 and eax, 0x01
    ua = R32(c.ebp + 0xCu); ub = c.esi;
    Push(c, c.edi);  // 001EE517 push edi
    W32(c.ebp - 0x4u, c.esi);  // 001EE518 mov [ebp-0x04], esi
    W32(c.ebp - 0x8u, c.edx);  // 001EE51B mov [ebp-0x08], edx
    W32(c.ebp + 0x8u, c.ecx);  // 001EE51E mov [ebp+0x08], ecx
    if (ua == ub) goto loc_001EE66F;  // 001EE521 jz 0x001EE66F
    if (R32(c.ebp + 0x14u) == c.esi) goto loc_001EE66F;  // 001EE52A jz 0x001EE66F
    if (int32_t(R32(c.ebp + 0x10u)) < int32_t(0xFFFFFFFFu)) goto loc_001EE66F;  // 001EE534 jl 0x001EE66F
    if (int32_t(R32(c.ebp + 0x18u)) < int32_t(0xFFFFFFFFu)) goto loc_001EE66F;  // 001EE53E jl 0x001EE66F
loc_001EE547:
    if (R32(c.ebp + 0x10u) == c.esi) goto loc_001EE650;  // 001EE547 jz 0x001EE650 (001EE544 and 001EE631 cmp [ebp+0x10], esi)
    ua = R32(c.ebp + 0x18u); ub = c.esi;
    c.ecx = 0x10000u;  // 001EE550 mov ecx, 0x10000
    if (ua == ub) goto loc_001EE64B;  // 001EE555 jz 0x001EE64B
    c.edx = R32(c.ebp + 0xCu);  // 001EE55B mov edx, [ebp+0x0C]
    SetLow8(c.edx, uint32_t(R8(c.edx)));  // 001EE55E mov dl, byte ptr [edx]
    if ((c.edx & 0xFF) == 0) goto loc_001EE639;  // 001EE562 jz 0x001EE639
    c.esi = R32(c.ebp + 0x14u);  // 001EE568 mov esi, [ebp+0x14]
    SetLow8(c.ebx, uint32_t(R8(c.esi)));  // 001EE56B mov bl, byte ptr [esi]
    if ((c.ebx & 0xFF) == 0) goto loc_001EE646;  // 001EE56F jz 0x001EE646
    ua = c.eax;
    SetLow16(c.edx, (c.edx & 0xFF));  // 001EE577 movzx dx, dl
    SetLow16(c.ebx, (c.ebx & 0xFF));  // 001EE57B movzx bx, bl
    c.edi = (c.edx & 0xFFFF);  // 001EE57F movzx edi, dx
    c.esi = R32(c.edi * 4 + 0x8CFF18u);  // 001EE582 mov esi, [edi*4+0x8CFF18]
    c.ebx = (c.ebx & 0xFFFF);  // 001EE589 movzx ebx, bx
    c.edx = R32(c.ebx * 4 + 0x8CFF18u);  // 001EE58C mov edx, [ebx*4+0x8CFF18]
    if (ua == 0) goto loc_001EE5E5;  // 001EE593 jz 0x001EE5E5
    if ((c.ecx & c.esi) == 0) goto loc_001EE5CE;  // 001EE597 jz 0x001EE5CE
    if ((c.ecx & c.edx) != 0) {  // 001EE59B jz 0x001EE5B5
        if (c.esi < c.edx) {  // 001EE59F jnb 0x001EE5AA
            W32(c.ebp - 0x4u, 0x7u);  // 001EE5A1 mov dword ptr [ebp-0x04], 0x07
            goto loc_001EE623;  // 001EE5A8 jmp 0x001EE623
        }
        if (c.esi <= c.edx) goto loc_001EE623;  // 001EE5AA jbe 0x001EE623 (001EE59D cmp esi, edx)
        W32(c.ebp - 0x4u, 0xBu);  // 001EE5AC mov dword ptr [ebp-0x04], 0x0B
        goto loc_001EE623;  // 001EE5B3 jmp 0x001EE623
    }
    if (R32(c.ebp - 0x4u) == 0x0u) {  // 001EE5B9 jnz 0x001EE5C2
        W32(c.ebp - 0x4u, 0x4u);  // 001EE5BB mov dword ptr [ebp-0x04], 0x04
    }
    W32(c.ebp - 0x4u, R32(c.ebp - 0x4u) | 0x1u);  // 001EE5C2 or dword ptr [ebp-0x04], 0x01
loc_001EE5C6:
    W32(c.ebp + 0xCu, R32(c.ebp + 0xCu) + 1u);  // 001EE5C6 inc [ebp+0x0C]
    W32(c.ebp + 0x10u, R32(c.ebp + 0x10u) - 1u);  // 001EE5C9 dec [ebp+0x10]
    goto loc_001EE62F;  // 001EE5CC jmp 0x001EE62F
loc_001EE5CE:
    if ((c.ecx & c.edx) == 0) goto loc_001EE5E5;  // 001EE5D0 jz 0x001EE5E5
    if (R32(c.ebp - 0x4u) == 0x0u) {  // 001EE5D6 jnz 0x001EE5DF
        W32(c.ebp - 0x4u, 0x8u);  // 001EE5D8 mov dword ptr [ebp-0x04], 0x08
    }
    W32(c.ebp - 0x4u, R32(c.ebp - 0x4u) | 0x2u);  // 001EE5DF or dword ptr [ebp-0x04], 0x02
    goto loc_001EE629;  // 001EE5E3 jmp 0x001EE629
loc_001EE5E5:
    if (R32(c.ebp + 0x8u) != 0x0u) {  // 001EE5E9 jz 0x001EE5F8
        c.ecx = 0x20000u;  // 001EE5EB mov ecx, 0x20000
        if ((c.ecx & c.esi) != 0) goto loc_001EE5C6;  // 001EE5F2 jnz 0x001EE5C6
        if ((c.ecx & c.edx) != 0) goto loc_001EE629;  // 001EE5F6 jnz 0x001EE629
    }
    if (R32(c.ebp - 0x8u) == 0x0u) goto loc_001EE61D;  // 001EE5FC jz 0x001EE61D
    c.ecx = 0x100000u;  // 001EE5FE mov ecx, 0x100000
    if ((c.ecx & c.esi) != 0) {  // 001EE605 jz 0x001EE610
        c.esi = c.edi + 0x20u;  // 001EE607 lea esi, [edi+0x20]
        c.esi = c.esi | 0x80000u;  // 001EE60A or esi, 0x80000
    }
    if ((c.ecx & c.edx) == 0) goto loc_001EE61D;  // 001EE612 jz 0x001EE61D
    c.edx = c.ebx + 0x20u;  // 001EE614 lea edx, [ebx+0x20]
    c.edx = c.edx | 0x80000u;  // 001EE617 or edx, 0x80000
loc_001EE61D:
    if (c.esi < c.edx) goto loc_001EE641;  // 001EE61F jb 0x001EE641
    if (c.esi > c.edx) goto loc_001EE646;  // 001EE621 jnbe 0x001EE646
loc_001EE623:
    W32(c.ebp + 0xCu, R32(c.ebp + 0xCu) + 1u);  // 001EE623 inc [ebp+0x0C]
    W32(c.ebp + 0x10u, R32(c.ebp + 0x10u) - 1u);  // 001EE626 dec [ebp+0x10]
loc_001EE629:
    W32(c.ebp + 0x14u, R32(c.ebp + 0x14u) + 1u);  // 001EE629 inc [ebp+0x14]
    W32(c.ebp + 0x18u, R32(c.ebp + 0x18u) - 1u);  // 001EE62C dec [ebp+0x18]
loc_001EE62F:
    c.esi = 0u;  // 001EE62F xor esi, esi
    goto loc_001EE547;  // 001EE634 jmp 0x001EE547
loc_001EE639:
    c.eax = R32(c.ebp + 0x14u);  // 001EE639 mov eax, [ebp+0x14]
    if (uint32_t(R8(c.eax)) == 0x0u) goto loc_001EE655;  // 001EE63F jz 0x001EE655
loc_001EE641:
    c.eax = 0u;  // 001EE641 xor eax, eax
    c.eax = c.eax + 1u;  // 001EE643 inc eax
    goto loc_001EE678;  // 001EE644 jmp 0x001EE678
loc_001EE646:
    Push(c, 0x3u);  // 001EE646 push 0x03
    c.eax = Pop(c);  // 001EE648 pop eax
    goto loc_001EE678;  // 001EE649 jmp 0x001EE678
loc_001EE64B:
    if (R32(c.ebp + 0x10u) != c.esi) goto loc_001EE661;  // 001EE64E jnz 0x001EE661
loc_001EE650:
    if (R32(c.ebp + 0x18u) != c.esi) goto loc_001EE661;  // 001EE653 jnz 0x001EE661
loc_001EE655:
    c.eax = R32(c.ebp - 0x4u);  // 001EE655 mov eax, [ebp-0x04]
    c.eax = R32(c.eax * 4 + 0x8D0318u);  // 001EE658 mov eax, [eax*4+0x8D0318]
    goto loc_001EE678;  // 001EE65F jmp 0x001EE678
loc_001EE661:
    c.eax = 0u;  // 001EE661 xor eax, eax
    SetLow8(c.eax, (R32(c.ebp + 0x10u) == c.esi) ? 1u : 0u);  // 001EE666 setz al
    c.eax = c.eax + c.eax * 1 + 0x1u;  // 001EE669 lea eax, [eax+eax*1+0x01]
    goto loc_001EE678;  // 001EE66D jmp 0x001EE678
loc_001EE66F:
    Push(c, 0x57u);  // 001EE66F push 0x57
    CallAt(c, 0x001E7CAC, 0x001EE676);  // 001EE671 call 0x001E7CAC
    c.eax = 0u;  // 001EE676 xor eax, eax
loc_001EE678:
    c.edi = Pop(c);  // 001EE678 pop edi
    c.esi = Pop(c);  // 001EE679 pop esi
    c.ebx = Pop(c);  // 001EE67A pop ebx
    c.esp = c.ebp; c.ebp = Pop(c);  // 001EE67B leave
    return Ret(c, 0x14);  // 001EE67C ret 0x14
}

// CRT_control87: _control87(new, mask): the x87 control word turned into the abstract one, its masked bits replaced by those of new, turned back and loaded; returns the new abstract word
void CRT_control87(X86Context& c) {
    Push(c, c.ebp);  // 001F0A0E push ebp
    c.ebp = c.esp;  // 001F0A0F mov ebp, esp
    Push(c, c.ecx);  // 001F0A11 push ecx
    Push(c, c.ebx);  // 001F0A12 push ebx
    { uint32_t ea = (uint32_t)(c.ebp + 0xFFFFFFFCu); kernel::G<uint16_t>(ea) = c.fcw; }  // 001F0A14 fnstcw word ptr [ebp-0x04]
    c.ebx = R32(c.ebp - 0x4u);  // 001F0A17 mov ebx, [ebp-0x04]
    CallAt(c, 0x001F08EE, 0x001F0A1F);  // 001F0A1A call 0x001F08EE
    c.ebx = c.eax;  // 001F0A1F mov ebx, eax
    c.eax = R32(c.ebp + 0xCu);  // 001F0A21 mov eax, [ebp+0x0C]
    c.eax = ~c.eax;  // 001F0A24 not eax
    c.ebx = c.ebx & c.eax;  // 001F0A26 and ebx, eax
    c.eax = R32(c.ebp + 0x8u);  // 001F0A28 mov eax, [ebp+0x08]
    c.eax = c.eax & R32(c.ebp + 0xCu);  // 001F0A2B and eax, [ebp+0x0C]
    c.ebx = c.ebx | c.eax;  // 001F0A2E or ebx, eax
    CallAt(c, 0x001F0980, 0x001F0A35);  // 001F0A30 call 0x001F0980
    W32(c.ebp + 0xCu, c.eax);  // 001F0A35 mov [ebp+0x0C], eax
    { uint32_t ea = (uint32_t)(c.ebp + 0xCu); c.fcw = kernel::G<uint16_t>(ea); }  // 001F0A38 fldcw word ptr [ebp+0x0C]
    c.eax = c.ebx;  // 001F0A3B mov eax, ebx
    c.ebx = Pop(c);  // 001F0A3D pop ebx
    c.esp = c.ebp; c.ebp = Pop(c);  // 001F0A3E leave
    return Ret(c);  // 001F0A3F ret
}

// CRT_wcsncpy: wcsncpy: up to count wide characters copied from the second argument to the first, the rest of count filled with 0 (rep stosd, then one rep stosw for an odd one); returns the destination
void CRT_wcsncpy(X86Context& c) {
    uint32_t cf = 0;
    uint32_t ua = 0;
    c.ecx = R32(c.esp + 0xCu);  // 001F1397 mov ecx, [esp+0x0C]
    ua = c.ecx;
    Push(c, c.esi);  // 001F139D push esi
    Push(c, c.edi);  // 001F139E push edi
    c.edi = R32(c.esp + 0xCu);  // 001F139F mov edi, [esp+0x0C]
    c.esi = c.edi;  // 001F13A3 mov esi, edi
    if (ua == 0) goto loc_001F13CF;  // 001F13A5 jz 0x001F13CF
    c.edx = R32(c.esp + 0x10u);  // 001F13A7 mov edx, [esp+0x10]
loc_001F13AB:
    SetLow16(c.eax, uint32_t(R16(c.edx)));  // 001F13AB mov ax, word ptr [edx]
    W16(c.edi, uint16_t((c.eax & 0xFFFF)));  // 001F13AE mov word ptr [edi], ax
    c.edi = c.edi + 1u;  // 001F13B1 inc edi
    c.edi = c.edi + 1u;  // 001F13B2 inc edi
    c.edx = c.edx + 1u;  // 001F13B3 inc edx
    c.edx = c.edx + 1u;  // 001F13B4 inc edx
    if ((c.eax & 0xFFFF) != 0) {  // 001F13B8 jz 0x001F13BD
        c.ecx = c.ecx - 1u;  // 001F13BA dec ecx
        if (c.ecx != 0) goto loc_001F13AB;  // 001F13BB jnz 0x001F13AB
    }
    if (c.ecx == 0) goto loc_001F13CF;  // 001F13BF jz 0x001F13CF
    c.ecx = c.ecx - 1u;  // 001F13C1 dec ecx
    if (c.ecx == 0) goto loc_001F13CF;  // 001F13C2 jz 0x001F13CF
    c.eax = 0u;  // 001F13C4 xor eax, eax
    cf = c.ecx & 1u;  // the bit shifted out
    c.ecx = c.ecx >> 1u;  // 001F13C6 shr ecx, 0x01
    x86_rep_stos(c, kernel::g_base, 4);  // 001F13C8 rep stosd
    c.ecx = c.ecx + c.ecx + cf;  // 001F13CA adc ecx, ecx
    x86_rep_stos(c, kernel::g_base, 2);  // 001F13CC rep stosw
loc_001F13CF:
    c.edi = Pop(c);  // 001F13CF pop edi
    c.eax = c.esi;  // 001F13D0 mov eax, esi
    c.esi = Pop(c);  // 001F13D2 pop esi
    return Ret(c);  // 001F13D3 ret
}

// CRT_wcscmp: wcscmp: the two wide strings compared: -1, 0 or 1
void CRT_wcscmp(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.edx = R32(c.esp + 0x4u);  // 001F24ED mov edx, [esp+0x04]
    Push(c, c.esi);  // 001F24F1 push esi
    c.esi = R32(c.esp + 0xCu);  // 001F24F2 mov esi, [esp+0x0C]
    Push(c, c.edi);  // 001F24F6 push edi
    goto loc_001F2502;  // 001F24F7 jmp 0x001F2502
loc_001F24F9:
    if ((c.ecx & 0xFFFF) == 0) goto loc_001F250F;  // 001F24FC jz 0x001F250F
    c.edx = c.edx + 1u;  // 001F24FE inc edx
    c.edx = c.edx + 1u;  // 001F24FF inc edx
    c.esi = c.esi + 1u;  // 001F2500 inc esi
    c.esi = c.esi + 1u;  // 001F2501 inc esi
loc_001F2502:
    SetLow16(c.ecx, uint32_t(R16(c.esi)));  // 001F2502 mov cx, word ptr [esi]
    c.eax = uint32_t(R16(c.edx));  // 001F2505 movzx eax, word ptr [edx]
    c.edi = (c.ecx & 0xFFFF);  // 001F2508 movzx edi, cx
    ua = c.eax; ub = c.edi;
    c.eax = c.eax - c.edi;  // 001F250B sub eax, edi
    if (ua == ub) goto loc_001F24F9;  // 001F250D jz 0x001F24F9
loc_001F250F:
    ua = c.eax;
    c.edi = Pop(c);  // 001F2511 pop edi
    c.esi = Pop(c);  // 001F2512 pop esi
    if (int32_t(ua) < 0) {  // 001F2513 jnl 0x001F2519
        c.eax = c.eax | 0xFFFFFFFFu;  // 001F2515 or eax, 0xFFFFFFFF
        return Ret(c);  // 001F2518 ret
    }
    if (int32_t(ua) <= 0) return Ret(c);  // 001F2519 jle 0x001F251E (the test eax, eax at 001F250F)
    c.eax = 0u;  // 001F251B xor eax, eax
    c.eax = c.eax + 1u;  // 001F251D inc eax
    return Ret(c);  // 001F251E ret
}

// CRT_TypeMatch: the exception type match: whether the catch's type (edi) takes the thrown type (edx, the throw info on the stack): the same type descriptor or the same name, and the const, volatile and reference bits allow it (a catch with no type takes any)
void CRT_TypeMatch(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.edi + 0x4u);  // 001F7554 mov eax, [edi+0x04]
    ua = c.eax;
    Push(c, c.esi);  // 001F7559 push esi
    if (ua == 0) goto loc_001F75C1;  // 001F755A jz 0x001F75C1
    c.esi = c.eax + 0x8u;  // 001F755C lea esi, [eax+0x08]
    if (uint32_t(R8(c.esi)) == 0x0u) goto loc_001F75C1;  // 001F7562 jz 0x001F75C1
    c.ecx = R32(c.edx + 0x4u);  // 001F7564 mov ecx, [edx+0x04]
    if (c.eax == c.ecx) goto loc_001F759B;  // 001F7569 jz 0x001F759B
    c.eax = c.ecx + 0x8u;  // 001F756B lea eax, [ecx+0x08]
    Push(c, c.ebx);  // 001F756E push ebx
loc_001F756F:
    SetLow8(c.ebx, uint32_t(R8(c.esi)));  // 001F756F mov bl, byte ptr [esi]
    SetLow8(c.ecx, (c.ebx & 0xFF));  // 001F7571 mov cl, bl
    ub = uint32_t(R8(c.eax));
    if ((c.ebx & 0xFF) != ub) goto loc_001F7591;  // 001F7575 jnz 0x001F7591 (001F7573 cmp bl, [eax])
    if ((c.ecx & 0xFF) != 0) {  // 001F7579 jz 0x001F758D
        SetLow8(c.ebx, uint32_t(R8(c.esi + 0x1u)));  // 001F757B mov bl, byte ptr [esi+0x01]
        SetLow8(c.ecx, (c.ebx & 0xFF));  // 001F757E mov cl, bl
        ub = uint32_t(R8(c.eax + 0x1u));
        if ((c.ebx & 0xFF) != ub) goto loc_001F7591;  // 001F7583 jnz 0x001F7591 (001F7580 cmp bl, [eax+0x01])
        c.esi = c.esi + 1u;  // 001F7585 inc esi
        c.esi = c.esi + 1u;  // 001F7586 inc esi
        c.eax = c.eax + 1u;  // 001F7587 inc eax
        c.eax = c.eax + 1u;  // 001F7588 inc eax
        if ((c.ecx & 0xFF) != 0) goto loc_001F756F;  // 001F758B jnz 0x001F756F
    }
    c.eax = 0u;  // 001F758D xor eax, eax
    goto loc_001F7596;  // 001F758F jmp 0x001F7596
loc_001F7591:
    c.eax = (c.ebx & 0xFF) < ub ? 0xFFFFFFFFu : 0u;  // 001F7591 sbb eax, eax (the carry of the cmp bl)
    c.eax = c.eax + 1u - (c.eax != 0u ? 1u : 0u);  // 001F7593 sbb eax, 0xFFFFFFFF (the carry of the sbb before: set when eax is -1)
loc_001F7596:
    ua = c.eax;
    c.ebx = Pop(c);  // 001F7598 pop ebx
    if (ua != 0) goto loc_001F75BD;  // 001F7599 jnz 0x001F75BD
loc_001F759B:
    if ((uint32_t(R8(c.edx)) & 0x2u) != 0) {  // 001F759E jz 0x001F75A5
        if ((uint32_t(R8(c.edi)) & 0x8u) == 0) goto loc_001F75BD;  // 001F75A3 jz 0x001F75BD
    }
    c.eax = R32(c.esp + 0x8u);  // 001F75A5 mov eax, [esp+0x08]
    c.eax = R32(c.eax);  // 001F75A9 mov eax, [eax]
    if (((c.eax & 0xFF) & 0x1u) != 0) {  // 001F75AD jz 0x001F75B4
        if ((uint32_t(R8(c.edi)) & 0x1u) == 0) goto loc_001F75BD;  // 001F75B2 jz 0x001F75BD
    }
    if (((c.eax & 0xFF) & 0x2u) == 0) goto loc_001F75C1;  // 001F75B6 jz 0x001F75C1
    if ((uint32_t(R8(c.edi)) & 0x2u) != 0) goto loc_001F75C1;  // 001F75BB jnz 0x001F75C1
loc_001F75BD:
    c.eax = 0u;  // 001F75BD xor eax, eax
    c.esi = Pop(c);  // 001F75BF pop esi
    return Ret(c);  // 001F75C0 ret
loc_001F75C1:
    c.eax = 0u;  // 001F75C1 xor eax, eax
    c.eax = c.eax + 1u;  // 001F75C3 inc eax
    c.esi = Pop(c);  // 001F75C4 pop esi
    return Ret(c);  // 001F75C5 ret
}

// CRT_ld12mul: the 12-byte long double multiply: the first argument times the second, in place (signs, exponents, the word products added with CRT_AddWithCarry, normalising, rounding, and infinity or 0 on an overflow or underflow)
void CRT_ld12mul(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 001F9939 push ebp
    c.ebp = c.esp;  // 001F993A mov ebp, esp
    c.esp = c.esp - 0x24u;  // 001F993C sub esp, 0x24
    c.eax = 0u;  // 001F993F xor eax, eax
    Push(c, c.ebx);  // 001F9941 push ebx
    c.ebx = R32(c.ebp + 0xCu);  // 001F9942 mov ebx, [ebp+0x0C]
    c.ecx = 0u;  // 001F9945 xor ecx, ecx
    SetLow16(c.ecx, uint32_t(R16(c.ebx + 0xAu)));  // 001F9947 mov cx, word ptr [ebx+0x0A]
    Push(c, c.esi);  // 001F994B push esi
    c.esi = R32(c.ebp + 0x8u);  // 001F994C mov esi, [ebp+0x08]
    W32(c.ebp - 0x14u, c.eax);  // 001F994F mov [ebp-0x14], eax
    W32(c.ebp - 0x24u, c.eax);  // 001F9952 mov [ebp-0x24], eax
    W32(c.ebp - 0x20u, c.eax);  // 001F9955 mov [ebp-0x20], eax
    W32(c.ebp - 0x1Cu, c.eax);  // 001F9958 mov [ebp-0x1C], eax
    SetLow16(c.eax, uint32_t(R16(c.esi + 0xAu)));  // 001F995B mov ax, word ptr [esi+0x0A]
    Push(c, c.edi);  // 001F995F push edi
    c.edi = c.ecx;  // 001F9960 mov edi, ecx
    c.edx = 0x7FFFu;  // 001F9962 mov edx, 0x7FFF
    c.ecx = c.ecx & c.edx;  // 001F9967 and ecx, edx
    c.edi = c.edi ^ c.eax;  // 001F9969 xor edi, eax
    c.eax = c.eax & c.edx;  // 001F996B and eax, edx
    c.edi = c.edi & 0x8000u;  // 001F996D and edi, 0x8000
    ua = (c.eax & 0xFFFF); ub = 0x7FFFu;
    c.edx = c.ecx + c.eax * 1;  // 001F9977 lea edx, [ecx+eax*1]
    W32(c.ebp + 0x8u, c.edx);  // 001F997A mov [ebp+0x08], edx
    if (ua >= ub) goto loc_001F9B3B;  // 001F997D jnb 0x001F9B3B
    if ((c.ecx & 0xFFFF) >= 0x7FFFu) goto loc_001F9B3B;  // 001F9988 jnb 0x001F9B3B
    if ((c.edx & 0xFFFF) > 0xBFFDu) goto loc_001F9B3B;  // 001F9993 jnbe 0x001F9B3B
    if ((c.edx & 0xFFFF) <= 0x3FBFu) {  // 001F999E jnbe 0x001F99A4
        c.eax = 0u;  // 001F99A0 xor eax, eax
        goto loc_001F99DE;  // 001F99A2 jmp 0x001F99DE
    }
    ua = (c.eax & 0xFFFF);
    c.edx = 0x7FFFFFFFu;  // 001F99A7 mov edx, 0x7FFFFFFF
    if (ua == 0) {  // 001F99AC jnz 0x001F99C6
        W32(c.ebp + 0x8u, R32(c.ebp + 0x8u) + 1u);  // 001F99AE inc [ebp+0x08]
        c.eax = 0u;  // 001F99B1 xor eax, eax
        if ((R32(c.esi + 0x8u) & c.edx) != 0) goto loc_001F99C8;  // 001F99B6 jnz 0x001F99C8
        if (R32(c.esi + 0x4u) != c.eax) goto loc_001F99C8;  // 001F99BB jnz 0x001F99C8
        if (R32(c.esi) != c.eax) goto loc_001F99C8;  // 001F99BF jnz 0x001F99C8
        goto loc_001F9B35;  // 001F99C1 jmp 0x001F9B35
    }
    c.eax = 0u;  // 001F99C6 xor eax, eax
loc_001F99C8:
    if ((c.ecx & 0xFFFF) != (c.eax & 0xFFFF)) goto loc_001F99EB;  // 001F99CB jnz 0x001F99EB
    W32(c.ebp + 0x8u, R32(c.ebp + 0x8u) + 1u);  // 001F99CD inc [ebp+0x08]
    if ((R32(c.ebx + 0x8u) & c.edx) != 0) goto loc_001F99EB;  // 001F99D3 jnz 0x001F99EB
    if (R32(c.ebx + 0x4u) != c.eax) goto loc_001F99EB;  // 001F99D8 jnz 0x001F99EB
    if (R32(c.ebx) != c.eax) goto loc_001F99EB;  // 001F99DC jnz 0x001F99EB
loc_001F99DE:
    W32(c.esi + 0x8u, c.eax);  // 001F99DE mov [esi+0x08], eax
    W32(c.esi + 0x4u, c.eax);  // 001F99E1 mov [esi+0x04], eax
    W32(c.esi, c.eax);  // 001F99E4 mov [esi], eax
    goto loc_001F9B56;  // 001F99E6 jmp 0x001F9B56
loc_001F99EB:
    W32(c.ebp - 0x10u, c.eax);  // 001F99EB mov [ebp-0x10], eax
    c.eax = c.ebp - 0x20u;  // 001F99EE lea eax, [ebp-0x20]
    W32(c.ebp - 0x4u, c.eax);  // 001F99F1 mov [ebp-0x04], eax
    W32(c.ebp + 0xCu, 0x5u);  // 001F99F4 mov dword ptr [ebp+0x0C], 0x05
loc_001F99FB:
    c.eax = R32(c.ebp - 0x10u);  // 001F99FB mov eax, [ebp-0x10]
    c.eax = c.eax + c.eax;  // 001F99FE add eax, eax
    if (int32_t(R32(c.ebp + 0xCu)) <= int32_t(0x0u)) goto loc_001F9A4F;  // 001F9A04 jle 0x001F9A4F
    c.eax = c.eax + c.esi;  // 001F9A06 add eax, esi
    W32(c.ebp - 0x8u, c.eax);  // 001F9A08 mov [ebp-0x08], eax
    c.eax = R32(c.ebp + 0xCu);  // 001F9A0B mov eax, [ebp+0x0C]
    c.ecx = c.ebx + 0x8u;  // 001F9A0E lea ecx, [ebx+0x08]
    W32(c.ebp - 0xCu, c.ecx);  // 001F9A11 mov [ebp-0x0C], ecx
    W32(c.ebp - 0x18u, c.eax);  // 001F9A14 mov [ebp-0x18], eax
loc_001F9A17:
    c.eax = R32(c.ebp - 0xCu);  // 001F9A17 mov eax, [ebp-0x0C]
    c.ecx = R32(c.ebp - 0x8u);  // 001F9A1A mov ecx, [ebp-0x08]
    c.ecx = uint32_t(R16(c.ecx));  // 001F9A1D movzx ecx, word ptr [ecx]
    c.eax = uint32_t(R16(c.eax));  // 001F9A20 movzx eax, word ptr [eax]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(c.ecx));  // 001F9A23 imul eax, ecx
    c.ecx = R32(c.ebp - 0x4u);  // 001F9A26 mov ecx, [ebp-0x04]
    c.ecx = c.ecx + 0xFFFFFFFCu;  // 001F9A29 add ecx, 0xFFFFFFFC
    Push(c, c.ecx);  // 001F9A2C push ecx
    Push(c, c.eax);  // 001F9A2D push eax
    Push(c, R32(c.ecx));  // 001F9A2E push [ecx]
    CallAt(c, 0x001F9791, 0x001F9A35);  // 001F9A30 call 0x001F9791
    c.esp = c.esp + 0xCu;  // 001F9A35 add esp, 0x0C
    if (c.eax != 0) {  // 001F9A3A jz 0x001F9A42
        c.eax = R32(c.ebp - 0x4u);  // 001F9A3C mov eax, [ebp-0x04]
        W16(c.eax, uint16_t(uint32_t(R16(c.eax)) + 1u));  // 001F9A3F inc word ptr [eax]
    }
    W32(c.ebp - 0x8u, R32(c.ebp - 0x8u) + 0x2u);  // 001F9A42 add dword ptr [ebp-0x08], 0x02
    W32(c.ebp - 0xCu, R32(c.ebp - 0xCu) - 0x2u);  // 001F9A46 sub dword ptr [ebp-0x0C], 0x02
    W32(c.ebp - 0x18u, R32(c.ebp - 0x18u) - 1u);  // 001F9A4A dec [ebp-0x18]
    if (R32(c.ebp - 0x18u) != 0) goto loc_001F9A17;  // 001F9A4D jnz 0x001F9A17
loc_001F9A4F:
    W32(c.ebp - 0x4u, R32(c.ebp - 0x4u) + 0x2u);  // 001F9A4F add dword ptr [ebp-0x04], 0x02
    W32(c.ebp - 0x10u, R32(c.ebp - 0x10u) + 1u);  // 001F9A53 inc [ebp-0x10]
    W32(c.ebp + 0xCu, R32(c.ebp + 0xCu) - 1u);  // 001F9A56 dec [ebp+0x0C]
    if (int32_t(R32(c.ebp + 0xCu)) > int32_t(0x0u)) goto loc_001F99FB;  // 001F9A5D jnle 0x001F99FB
    W32(c.ebp + 0x8u, R32(c.ebp + 0x8u) + 0xC002u);  // 001F9A5F add dword ptr [ebp+0x08], 0xC002
    if (int16_t(uint32_t(R16(c.ebp + 0x8u))) <= int16_t(0x0u)) goto loc_001F9A92;  // 001F9A6B jle 0x001F9A92
loc_001F9A6D:
    if ((uint32_t(R8(c.ebp - 0x19u)) & 0x80u) == 0) {  // 001F9A71 jnz 0x001F9A8B
        c.eax = c.ebp - 0x24u;  // 001F9A73 lea eax, [ebp-0x24]
        Push(c, c.eax);  // 001F9A76 push eax
        CallAt(c, 0x001F9810, 0x001F9A7C);  // 001F9A77 call 0x001F9810
        W32(c.ebp + 0x8u, R32(c.ebp + 0x8u) + 0xFFFFu);  // 001F9A7C add dword ptr [ebp+0x08], 0xFFFF
        ua = uint32_t(R16(c.ebp + 0x8u)); ub = 0x0u;
        c.ecx = Pop(c);  // 001F9A88 pop ecx
        if (int16_t(ua) > int16_t(ub)) goto loc_001F9A6D;  // 001F9A89 jnle 0x001F9A6D
    }
    if (int16_t(uint32_t(R16(c.ebp + 0x8u))) > int16_t(0x0u)) goto loc_001F9ACB;  // 001F9A90 jnle 0x001F9ACB
loc_001F9A92:
    W32(c.ebp + 0x8u, R32(c.ebp + 0x8u) + 0xFFFFu);  // 001F9A92 add dword ptr [ebp+0x08], 0xFFFF
    if (int16_t(uint32_t(R16(c.ebp + 0x8u))) >= int16_t(0x0u)) goto loc_001F9ACB;  // 001F9A9E jnl 0x001F9ACB
    c.eax = R32(c.ebp + 0x8u);  // 001F9AA0 mov eax, [ebp+0x08]
    c.eax = 0u - c.eax;  // 001F9AA3 neg eax
    c.ebx = (c.eax & 0xFFFF);  // 001F9AA5 movzx ebx, ax
    W32(c.ebp + 0x8u, R32(c.ebp + 0x8u) + c.ebx);  // 001F9AA8 add [ebp+0x08], ebx
loc_001F9AAB:
    if ((uint32_t(R8(c.ebp - 0x24u)) & 0x1u) != 0) {  // 001F9AAF jz 0x001F9AB4
        W32(c.ebp - 0x14u, R32(c.ebp - 0x14u) + 1u);  // 001F9AB1 inc [ebp-0x14]
    }
    c.eax = c.ebp - 0x24u;  // 001F9AB4 lea eax, [ebp-0x24]
    Push(c, c.eax);  // 001F9AB7 push eax
    CallAt(c, 0x001F983E, 0x001F9ABD);  // 001F9AB8 call 0x001F983E
    c.ebx = c.ebx - 1u;  // 001F9ABD dec ebx
    ua = c.ebx;
    c.ecx = Pop(c);  // 001F9ABE pop ecx
    if (ua != 0) goto loc_001F9AAB;  // 001F9ABF jnz 0x001F9AAB
    if (R32(c.ebp - 0x14u) == 0x0u) goto loc_001F9ACB;  // 001F9AC5 jz 0x001F9ACB
    W8(c.ebp - 0x24u, uint8_t(uint32_t(R8(c.ebp - 0x24u)) | 0x1u));  // 001F9AC7 or byte ptr [ebp-0x24], 0x01
loc_001F9ACB:
    if (uint32_t(R16(c.ebp - 0x24u)) <= 0x8000u) {  // 001F9AD1 jnbe 0x001F9AE2
        c.eax = R32(c.ebp - 0x24u);  // 001F9AD3 mov eax, [ebp-0x24]
        c.eax = c.eax & 0x1FFFFu;  // 001F9AD6 and eax, 0x1FFFF
        if (c.eax != 0x18000u) goto loc_001F9B17;  // 001F9AE0 jnz 0x001F9B17
    }
    if (R32(c.ebp - 0x22u) == 0xFFFFFFFFu) {  // 001F9AE6 jnz 0x001F9B14
        W32(c.ebp - 0x22u, R32(c.ebp - 0x22u) & 0x0u);  // 001F9AE8 and dword ptr [ebp-0x22], 0x00
        if (R32(c.ebp - 0x1Eu) == 0xFFFFFFFFu) {  // 001F9AF0 jnz 0x001F9B0F
            W32(c.ebp - 0x1Eu, R32(c.ebp - 0x1Eu) & 0x0u);  // 001F9AF2 and dword ptr [ebp-0x1E], 0x00
            if (uint32_t(R16(c.ebp - 0x1Au)) == 0xFFFFu) {  // 001F9AFC jnz 0x001F9B09
                W32(c.ebp + 0x8u, R32(c.ebp + 0x8u) + 1u);  // 001F9AFE inc [ebp+0x08]
                W16(c.ebp - 0x1Au, uint16_t(0x8000u));  // 001F9B01 mov word ptr [ebp-0x1A], 0x8000
                goto loc_001F9B17;  // 001F9B07 jmp 0x001F9B17
            }
            W16(c.ebp - 0x1Au, uint16_t(uint32_t(R16(c.ebp - 0x1Au)) + 1u));  // 001F9B09 inc word ptr [ebp-0x1A]
            goto loc_001F9B17;  // 001F9B0D jmp 0x001F9B17
        }
        W32(c.ebp - 0x1Eu, R32(c.ebp - 0x1Eu) + 1u);  // 001F9B0F inc [ebp-0x1E]
        goto loc_001F9B17;  // 001F9B12 jmp 0x001F9B17
    }
    W32(c.ebp - 0x22u, R32(c.ebp - 0x22u) + 1u);  // 001F9B14 inc [ebp-0x22]
loc_001F9B17:
    c.eax = R32(c.ebp + 0x8u);  // 001F9B17 mov eax, [ebp+0x08]
    if ((c.eax & 0xFFFF) >= 0x7FFFu) goto loc_001F9B3B;  // 001F9B1E jnb 0x001F9B3B
    SetLow16(c.ecx, uint32_t(R16(c.ebp - 0x22u)));  // 001F9B20 mov cx, word ptr [ebp-0x22]
    W16(c.esi, uint16_t((c.ecx & 0xFFFF)));  // 001F9B24 mov word ptr [esi], cx
    c.ecx = R32(c.ebp - 0x20u);  // 001F9B27 mov ecx, [ebp-0x20]
    W32(c.esi + 0x2u, c.ecx);  // 001F9B2A mov [esi+0x02], ecx
    c.ecx = R32(c.ebp - 0x1Cu);  // 001F9B2D mov ecx, [ebp-0x1C]
    W32(c.esi + 0x6u, c.ecx);  // 001F9B30 mov [esi+0x06], ecx
    c.eax = c.eax | c.edi;  // 001F9B33 or eax, edi
loc_001F9B35:
    W16(c.esi + 0xAu, uint16_t((c.eax & 0xFFFF)));  // 001F9B35 mov word ptr [esi+0x0A], ax
    goto loc_001F9B56;  // 001F9B39 jmp 0x001F9B56
loc_001F9B3B:
    SetLow16(c.edi, 0u - (c.edi & 0xFFFF));  // 001F9B3B neg di
    c.edi = (c.edi & 0xFFFF) != 0u ? 0xFFFFFFFFu : 0u;  // 001F9B3E sbb edi, edi (the carry of neg: di was not 0)
    W32(c.esi + 0x4u, R32(c.esi + 0x4u) & 0x0u);  // 001F9B40 and dword ptr [esi+0x04], 0x00
    c.edi = c.edi & 0x80000000u;  // 001F9B44 and edi, 0x80000000
    c.edi = c.edi + 0x7FFF8000u;  // 001F9B4A add edi, 0x7FFF8000
    W32(c.esi, R32(c.esi) & 0x0u);  // 001F9B50 and dword ptr [esi], 0x00
    W32(c.esi + 0x8u, c.edi);  // 001F9B53 mov [esi+0x08], edi
loc_001F9B56:
    c.edi = Pop(c);  // 001F9B56 pop edi
    c.esi = Pop(c);  // 001F9B57 pop esi
    c.ebx = Pop(c);  // 001F9B58 pop ebx
    c.esp = c.ebp; c.ebp = Pop(c);  // 001F9B59 leave
    return Ret(c);  // 001F9B5A ret
}
}  // namespace
}  // namespace

using namespace decomp;

DECOMP_FUNC(001E8B82) { WStr_HashToHex12(ctx); }
DECOMP_FUNC(001EE4F6) { CRT_CompareStringA(ctx); }
DECOMP_FUNC(001F0A0E) { CRT_control87(ctx); }
DECOMP_FUNC(001F0BF4) { CRT_ftol2(ctx); }
DECOMP_FUNC(001F1397) { CRT_wcsncpy(ctx); }
DECOMP_FUNC(001F24ED) { CRT_wcscmp(ctx); }
DECOMP_FUNC(001F7554) { CRT_TypeMatch(ctx); }
DECOMP_FUNC(001F9939) { CRT_ld12mul(ctx); }

// ---- from crt_small.cpp ----
// Small C runtime functions of the game's own copy of the CRT: strncpy, rand, the sort and float formatting helpers,
// the control word helpers and the 64-bit multiply.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written instruction for instruction (each line has the instruction it comes from): every register the game's code
// sets is set the same way, pushes land where the game's do, calls are made with the game's return addresses, and the
// branches are the game's (a goto to the label of each instruction it jumps to).
namespace decomp {
namespace {
using namespace regs;

// CRT_LockThunk: the CRT lock 8 taken (0x1f2750)
void CRT_LockThunk(X86Context& c) {
    CallAt(c, 0x001F2750, 0x001EED35);  // 001EED30 call 0x001F2750
    return Ret(c);  // 001EED35 ret
}

// CRT_strncpy: strncpy: up to the count bytes copied from the second argument to the first and the rest zero filled, word at a time where aligned; the destination returned
void CRT_strncpy(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.esp + 0xCu);  // 001EED80 mov ecx, [esp+0x0C]
    Push(c, c.edi);  // 001EED84 push edi
    if (c.ecx == 0) goto loc_001EEE1F;  // 001EED87 jz 0x001EEE1F
    Push(c, c.esi);  // 001EED8D push esi
    Push(c, c.ebx);  // 001EED8E push ebx
    c.ebx = c.ecx;  // 001EED8F mov ebx, ecx
    c.esi = R32(c.esp + 0x14u);  // 001EED91 mov esi, [esp+0x14]
    ua = c.esi; ub = 0x3u;
    c.edi = R32(c.esp + 0x10u);  // 001EED9B mov edi, [esp+0x10]
    if ((ua & ub) != 0) goto loc_001EEDAC;  // 001EED9F jnz 0x001EEDAC
    c.ecx = c.ecx >> 2u;  // 001EEDA1 shr ecx, 0x02
    if (c.ecx != 0) goto loc_001EEE2F;  // 001EEDA4 jnz 0x001EEE2F
    goto loc_001EEDD3;  // 001EEDAA jmp 0x001EEDD3
loc_001EEDAC:
    SetLow8(c.eax, uint32_t(R8(c.esi)));  // 001EEDAC mov al, byte ptr [esi]
    c.esi = c.esi + 0x1u;  // 001EEDAE add esi, 0x01
    W8(c.edi, uint8_t((c.eax & 0xFF)));  // 001EEDB1 mov byte ptr [edi], al
    c.edi = c.edi + 0x1u;  // 001EEDB3 add edi, 0x01
    ua = c.ecx; ub = 0x1u;
    c.ecx = c.ecx - 0x1u;  // 001EEDB6 sub ecx, 0x01
    if (ua == ub) goto loc_001EEDE6;  // 001EEDB9 jz 0x001EEDE6
    if ((c.eax & 0xFF) == 0) goto loc_001EEDEE;  // 001EEDBD jz 0x001EEDEE
    if ((c.esi & 0x3u) != 0) goto loc_001EEDAC;  // 001EEDC5 jnz 0x001EEDAC
    c.ebx = c.ecx;  // 001EEDC7 mov ebx, ecx
    c.ecx = c.ecx >> 2u;  // 001EEDC9 shr ecx, 0x02
    if (c.ecx != 0) goto loc_001EEE2F;  // 001EEDCC jnz 0x001EEE2F
loc_001EEDCE:
    c.ebx = c.ebx & 0x3u;  // 001EEDCE and ebx, 0x03
    if (c.ebx == 0) goto loc_001EEDE6;  // 001EEDD1 jz 0x001EEDE6
loc_001EEDD3:
    SetLow8(c.eax, uint32_t(R8(c.esi)));  // 001EEDD3 mov al, byte ptr [esi]
    c.esi = c.esi + 0x1u;  // 001EEDD5 add esi, 0x01
    W8(c.edi, uint8_t((c.eax & 0xFF)));  // 001EEDD8 mov byte ptr [edi], al
    c.edi = c.edi + 0x1u;  // 001EEDDA add edi, 0x01
    if ((c.eax & 0xFF) == 0) goto loc_001EEE18;  // 001EEDDF jz 0x001EEE18
    ua = c.ebx; ub = 0x1u;
    c.ebx = c.ebx - 0x1u;  // 001EEDE1 sub ebx, 0x01
    if (ua != ub) goto loc_001EEDD3;  // 001EEDE4 jnz 0x001EEDD3
loc_001EEDE6:
    c.eax = R32(c.esp + 0x10u);  // 001EEDE6 mov eax, [esp+0x10]
    c.ebx = Pop(c);  // 001EEDEA pop ebx
    c.esi = Pop(c);  // 001EEDEB pop esi
    c.edi = Pop(c);  // 001EEDEC pop edi
    return Ret(c);  // 001EEDED ret
loc_001EEDEE:
    if ((c.edi & 0x3u) == 0) goto loc_001EEE0C;  // 001EEDF4 jz 0x001EEE0C
loc_001EEDF6:
    W8(c.edi, uint8_t((c.eax & 0xFF)));  // 001EEDF6 mov byte ptr [edi], al
    c.edi = c.edi + 0x1u;  // 001EEDF8 add edi, 0x01
    ua = c.ecx; ub = 0x1u;
    c.ecx = c.ecx - 0x1u;  // 001EEDFB sub ecx, 0x01
    if (ua == ub) goto loc_001EEE9C;  // 001EEDFE jz 0x001EEE9C
    if ((c.edi & 0x3u) != 0) goto loc_001EEDF6;  // 001EEE0A jnz 0x001EEDF6
loc_001EEE0C:
    c.ebx = c.ecx;  // 001EEE0C mov ebx, ecx
    c.ecx = c.ecx >> 2u;  // 001EEE0E shr ecx, 0x02
    if (c.ecx != 0) goto loc_001EEE87;  // 001EEE11 jnz 0x001EEE87
loc_001EEE13:
    W8(c.edi, uint8_t((c.eax & 0xFF)));  // 001EEE13 mov byte ptr [edi], al
    c.edi = c.edi + 0x1u;  // 001EEE15 add edi, 0x01
loc_001EEE18:
    ua = c.ebx; ub = 0x1u;
    c.ebx = c.ebx - 0x1u;  // 001EEE18 sub ebx, 0x01
    if (ua != ub) goto loc_001EEE13;  // 001EEE1B jnz 0x001EEE13
    c.ebx = Pop(c);  // 001EEE1D pop ebx
    c.esi = Pop(c);  // 001EEE1E pop esi
loc_001EEE1F:
    c.eax = R32(c.esp + 0x8u);  // 001EEE1F mov eax, [esp+0x08]
    c.edi = Pop(c);  // 001EEE23 pop edi
    return Ret(c);  // 001EEE24 ret
loc_001EEE25:
    W32(c.edi, c.edx);  // 001EEE25 mov [edi], edx
    c.edi = c.edi + 0x4u;  // 001EEE27 add edi, 0x04
    ua = c.ecx; ub = 0x1u;
    c.ecx = c.ecx - 0x1u;  // 001EEE2A sub ecx, 0x01
    if (ua == ub) goto loc_001EEDCE;  // 001EEE2D jz 0x001EEDCE
loc_001EEE2F:
    c.edx = 0x7EFEFEFFu;  // 001EEE2F mov edx, 0x7EFEFEFF
    c.eax = R32(c.esi);  // 001EEE34 mov eax, [esi]
    c.edx = c.edx + c.eax;  // 001EEE36 add edx, eax
    c.eax = c.eax ^ 0xFFFFFFFFu;  // 001EEE38 xor eax, 0xFFFFFFFF
    c.eax = c.eax ^ c.edx;  // 001EEE3B xor eax, edx
    c.edx = R32(c.esi);  // 001EEE3D mov edx, [esi]
    c.esi = c.esi + 0x4u;  // 001EEE3F add esi, 0x04
    if ((c.eax & 0x81010100u) == 0) goto loc_001EEE25;  // 001EEE47 jz 0x001EEE25
    if ((c.edx & 0xFF) != 0) {  // 001EEE4B jz 0x001EEE79
        if (((c.edx >> 8) & 0xFF) != 0) {  // 001EEE4F jz 0x001EEE6F
            if ((c.edx & 0xFF0000u) != 0) {  // 001EEE57 jz 0x001EEE65
                if ((c.edx & 0xFF000000u) != 0) goto loc_001EEE25;  // 001EEE5F jnz 0x001EEE25
                W32(c.edi, c.edx);  // 001EEE61 mov [edi], edx
                goto loc_001EEE7D;  // 001EEE63 jmp 0x001EEE7D
            }
            c.edx = c.edx & 0xFFFFu;  // 001EEE65 and edx, 0xFFFF
            W32(c.edi, c.edx);  // 001EEE6B mov [edi], edx
            goto loc_001EEE7D;  // 001EEE6D jmp 0x001EEE7D
        }
        c.edx = c.edx & 0xFFu;  // 001EEE6F and edx, 0xFF
        W32(c.edi, c.edx);  // 001EEE75 mov [edi], edx
        goto loc_001EEE7D;  // 001EEE77 jmp 0x001EEE7D
    }
    c.edx = 0u;  // 001EEE79 xor edx, edx
    W32(c.edi, c.edx);  // 001EEE7B mov [edi], edx
loc_001EEE7D:
    c.edi = c.edi + 0x4u;  // 001EEE7D add edi, 0x04
    c.eax = 0u;  // 001EEE80 xor eax, eax
    ua = c.ecx; ub = 0x1u;
    c.ecx = c.ecx - 0x1u;  // 001EEE82 sub ecx, 0x01
    if (ua == ub) goto loc_001EEE93;  // 001EEE85 jz 0x001EEE93
loc_001EEE87:
    c.eax = 0u;  // 001EEE87 xor eax, eax
loc_001EEE89:
    W32(c.edi, c.eax);  // 001EEE89 mov [edi], eax
    c.edi = c.edi + 0x4u;  // 001EEE8B add edi, 0x04
    ua = c.ecx; ub = 0x1u;
    c.ecx = c.ecx - 0x1u;  // 001EEE8E sub ecx, 0x01
    if (ua != ub) goto loc_001EEE89;  // 001EEE91 jnz 0x001EEE89
loc_001EEE93:
    c.ebx = c.ebx & 0x3u;  // 001EEE93 and ebx, 0x03
    if (c.ebx != 0) goto loc_001EEE13;  // 001EEE96 jnz 0x001EEE13
loc_001EEE9C:
    c.eax = R32(c.esp + 0x10u);  // 001EEE9C mov eax, [esp+0x10]
    c.ebx = Pop(c);  // 001EEEA0 pop ebx
    c.esi = Pop(c);  // 001EEEA1 pop esi
    c.edi = Pop(c);  // 001EEEA2 pop edi
    return Ret(c);  // 001EEEA3 ret
}

// CRT_isspace: whether a character is white space: through 0x1f3306 under a multi-byte locale, else bit 8 of its entry in the table at 0x8d1650
void CRT_isspace(X86Context& c) {
    if (int32_t(R32(0x8D1658u)) > int32_t(0x1u)) {  // 001EEFA7 jle 0x001EEFB7
        Push(c, 0x8u);  // 001EEFA9 push 0x08
        Push(c, R32(c.esp + 0x8u));  // 001EEFAB push [esp+0x08]
        CallAt(c, 0x001F3306, 0x001EEFB4);  // 001EEFAF call 0x001F3306
        c.ecx = Pop(c);  // 001EEFB4 pop ecx
        c.ecx = Pop(c);  // 001EEFB5 pop ecx
        return Ret(c);  // 001EEFB6 ret
    }
    c.eax = R32(c.esp + 0x4u);  // 001EEFB7 mov eax, [esp+0x04]
    c.ecx = R32(0x8D1650u);  // 001EEFBB mov ecx, [0x008D1650]
    c.eax = uint32_t(R8(c.ecx + c.eax * 2));  // 001EEFC1 movzx eax, byte ptr [ecx+eax*2]
    c.eax = c.eax & 0x8u;  // 001EEFC5 and eax, 0x08
    return Ret(c);  // 001EEFC8 ret
}

// CRT_qsort_swapmax: a selection step of the CRT sort: the largest element (by the compare function) of each range moved to its end, byte by byte swaps
void CRT_qsort_swapmax(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.esp + 0x4u);  // 001EF810 mov ecx, [esp+0x04]
    Push(c, c.ebp);  // 001EF814 push ebp
    c.ebp = R32(c.esp + 0xCu);  // 001EF815 mov ebp, [esp+0x0C]
    Push(c, c.edi);  // 001EF819 push edi
    c.edi = c.eax;  // 001EF81A mov edi, eax
    if (c.edi <= c.ecx) goto loc_001EF87A;  // 001EF81E jbe 0x001EF87A
    Push(c, c.ebx);  // 001EF820 push ebx
    Push(c, c.esi);  // 001EF821 push esi
loc_001EF822:
    c.esi = c.ecx + c.ebp * 1;  // 001EF822 lea esi, [ecx+ebp*1]
    ua = c.esi; ub = c.edi;
    c.ebx = c.ecx;  // 001EF827 mov ebx, ecx
    if (ua > ub) goto loc_001EF849;  // 001EF829 jnbe 0x001EF849
    goto loc_001EF830;  // 001EF82B jmp 0x001EF830
loc_001EF830:
    Push(c, c.ebx);  // 001EF830 push ebx
    Push(c, c.esi);  // 001EF831 push esi
    CallAt(c, R32(c.esp + 0x24u), 0x001EF836);  // 001EF832 call [esp+0x24]
    c.esp = c.esp + 0x8u;  // 001EF836 add esp, 0x08
    if (int32_t(c.eax) > 0) {  // 001EF83B jle 0x001EF83F
        c.ebx = c.esi;  // 001EF83D mov ebx, esi
    }
    c.esi = c.esi + c.ebp;  // 001EF83F add esi, ebp
    if (c.esi <= c.edi) goto loc_001EF830;  // 001EF843 jbe 0x001EF830
    c.ecx = R32(c.esp + 0x14u);  // 001EF845 mov ecx, [esp+0x14]
loc_001EF849:
    ua = c.ebx; ub = c.edi;
    c.eax = c.edi;  // 001EF84B mov eax, edi
    if (ua == ub) goto loc_001EF872;  // 001EF84D jz 0x001EF872
    if (c.ebp == 0) goto loc_001EF872;  // 001EF851 jz 0x001EF872
    c.ecx = c.ebx;  // 001EF853 mov ecx, ebx
    c.ecx = c.ecx - c.edi;  // 001EF855 sub ecx, edi
    c.esi = c.ebp;  // 001EF857 mov esi, ebp
    c.esp = c.esp;  // 001EF859 lea esp, [esp]
loc_001EF860:
    SetLow8(c.ebx, uint32_t(R8(c.eax)));  // 001EF860 mov bl, byte ptr [eax]
    SetLow8(c.edx, uint32_t(R8(c.ecx + c.eax * 1)));  // 001EF862 mov dl, byte ptr [ecx+eax*1]
    W8(c.ecx + c.eax * 1, uint8_t((c.ebx & 0xFF)));  // 001EF865 mov byte ptr [ecx+eax*1], bl
    W8(c.eax, uint8_t((c.edx & 0xFF)));  // 001EF868 mov byte ptr [eax], dl
    c.eax = c.eax + 1u;  // 001EF86A inc eax
    c.esi = c.esi - 1u;  // 001EF86B dec esi
    if (c.esi != 0) goto loc_001EF860;  // 001EF86C jnz 0x001EF860
    c.ecx = R32(c.esp + 0x14u);  // 001EF86E mov ecx, [esp+0x14]
loc_001EF872:
    c.edi = c.edi - c.ebp;  // 001EF872 sub edi, ebp
    if (c.edi > c.ecx) goto loc_001EF822;  // 001EF876 jnbe 0x001EF822
    c.esi = Pop(c);  // 001EF878 pop esi
    c.ebx = Pop(c);  // 001EF879 pop ebx
loc_001EF87A:
    c.edi = Pop(c);  // 001EF87A pop edi
    c.ebp = Pop(c);  // 001EF87B pop ebp
    return Ret(c);  // 001EF87C ret
}

// CRT_rand: rand: the thread's seed (0x1f3327, +0x14) times 0x343fd plus 0x269ec3, its bits 16..30 returned
void CRT_rand(X86Context& c) {
    CallAt(c, 0x001F3327, 0x001EFCC5);  // 001EFCC0 call 0x001F3327
    c.ecx = R32(c.eax + 0x14u);  // 001EFCC5 mov ecx, [eax+0x14]
    c.ecx = uint32_t(uint32_t(c.ecx) * uint32_t(0x343FDu));  // 001EFCC8 imul ecx, ecx, 0x343FD
    c.ecx = c.ecx + 0x269EC3u;  // 001EFCCE add ecx, 0x269EC3
    W32(c.eax + 0x14u, c.ecx);  // 001EFCD4 mov [eax+0x14], ecx
    c.eax = c.ecx;  // 001EFCD7 mov eax, ecx
    c.eax = c.eax >> 16u;  // 001EFCD9 shr eax, 0x10
    c.eax = c.eax & 0x7FFFu;  // 001EFCDC and eax, 0x7FFF
    return Ret(c);  // 001EFCE1 ret
}

// CRT_FpuControlToAbstract: the x87 control word in ebx turned into the CRT's control word bits (exception masks, rounding, precision, infinity)
void CRT_FpuControlToAbstract(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = 0u;  // 001F0980 xor eax, eax
    if (((c.ebx & 0xFF) & 0x10u) != 0) {  // 001F0985 jz 0x001F0988
        c.eax = c.eax + 1u;  // 001F0987 inc eax
    }
    if (((c.ebx & 0xFF) & 0x8u) != 0) {  // 001F098B jz 0x001F0990
        c.eax = c.eax | 0x4u;  // 001F098D or eax, 0x04
    }
    if (((c.ebx & 0xFF) & 0x4u) != 0) {  // 001F0993 jz 0x001F0998
        c.eax = c.eax | 0x8u;  // 001F0995 or eax, 0x08
    }
    if (((c.ebx & 0xFF) & 0x2u) != 0) {  // 001F099B jz 0x001F09A0
        c.eax = c.eax | 0x10u;  // 001F099D or eax, 0x10
    }
    if (((c.ebx & 0xFF) & 0x1u) != 0) {  // 001F09A3 jz 0x001F09A8
        c.eax = c.eax | 0x20u;  // 001F09A5 or eax, 0x20
    }
    if ((c.ebx & 0x80000u) != 0) {  // 001F09AE jz 0x001F09B3
        c.eax = c.eax | 0x2u;  // 001F09B0 or eax, 0x02
    }
    c.ecx = c.ebx;  // 001F09B3 mov ecx, ebx
    c.edx = 0x300u;  // 001F09B5 mov edx, 0x300
    c.ecx = c.ecx & c.edx;  // 001F09BA and ecx, edx
    ua = c.ecx;
    Push(c, c.esi);  // 001F09BC push esi
    c.esi = 0x200u;  // 001F09BD mov esi, 0x200
    if (ua == 0) goto loc_001F09E7;  // 001F09C2 jz 0x001F09E7
    if (c.ecx != 0x100u) {  // 001F09CA jz 0x001F09E2
        if (c.ecx != c.esi) {  // 001F09CE jz 0x001F09DB
            if (c.ecx != c.edx) goto loc_001F09E7;  // 001F09D2 jnz 0x001F09E7
            c.eax = c.eax | 0xC00u;  // 001F09D4 or eax, 0xC00
            goto loc_001F09E7;  // 001F09D9 jmp 0x001F09E7
        }
        c.eax = c.eax | 0x800u;  // 001F09DB or eax, 0x800
        goto loc_001F09E7;  // 001F09E0 jmp 0x001F09E7
    }
    c.eax = c.eax | 0x400u;  // 001F09E2 or eax, 0x400
loc_001F09E7:
    c.ecx = c.ebx;  // 001F09E7 mov ecx, ebx
    c.ecx = c.ecx & 0x30000u;  // 001F09E9 and ecx, 0x30000
    if (c.ecx != 0) {  // 001F09EF jz 0x001F09FD
        if (c.ecx != 0x10000u) goto loc_001F09FF;  // 001F09F7 jnz 0x001F09FF
        c.eax = c.eax | c.esi;  // 001F09F9 or eax, esi
        goto loc_001F09FF;  // 001F09FB jmp 0x001F09FF
    }
    c.eax = c.eax | c.edx;  // 001F09FD or eax, edx
loc_001F09FF:
    ua = c.ebx; ub = 0x40000u;
    c.esi = Pop(c);  // 001F0A05 pop esi
    if ((ua & ub) != 0) {  // 001F0A06 jz 0x001F0A0D
        c.eax = c.eax | 0x1000u;  // 001F0A08 or eax, 0x1000
    }
    return Ret(c);  // 001F0A0D ret
}

// CRT_controlfp: _controlfp: the denormal bit (0x80000) masked out of the mask and passed on to 0x1f0a0e
void CRT_controlfp(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 001F0A40 mov eax, [esp+0x08]
    c.eax = c.eax & 0xFFF7FFFFu;  // 001F0A44 and eax, 0xFFF7FFFF
    Push(c, c.eax);  // 001F0A49 push eax
    Push(c, R32(c.esp + 0x8u));  // 001F0A4A push [esp+0x08]
    CallAt(c, 0x001F0A0E, 0x001F0A53);  // 001F0A4E call 0x001F0A0E
    c.ecx = Pop(c);  // 001F0A53 pop ecx
    c.ecx = Pop(c);  // 001F0A54 pop ecx
    return Ret(c);  // 001F0A55 ret
}

// CRT_allmul: 64-bit multiply (_allmul) of the two arguments (ret 0x10)
void CRT_allmul(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.esp + 0x8u);  // 001F1170 mov eax, [esp+0x08]
    c.ecx = R32(c.esp + 0x10u);  // 001F1174 mov ecx, [esp+0x10]
    c.ecx = c.ecx | c.eax;  // 001F1178 or ecx, eax
    ua = c.ecx;
    c.ecx = R32(c.esp + 0xCu);  // 001F117A mov ecx, [esp+0x0C]
    if (ua == 0) {  // 001F117E jnz 0x001F1189
        c.eax = R32(c.esp + 0x4u);  // 001F1180 mov eax, [esp+0x04]
        { const uint64_t p = uint64_t(c.eax) * c.ecx; c.eax = uint32_t(p); c.edx = uint32_t(p >> 32); }  // 001F1184 mul ecx
        return Ret(c, 0x10);  // 001F1186 ret 0x10
    }
    Push(c, c.ebx);  // 001F1189 push ebx
    { const uint64_t p = uint64_t(c.eax) * c.ecx; c.eax = uint32_t(p); c.edx = uint32_t(p >> 32); }  // 001F118A mul ecx
    c.ebx = c.eax;  // 001F118C mov ebx, eax
    c.eax = R32(c.esp + 0x8u);  // 001F118E mov eax, [esp+0x08]
    { const uint64_t p = uint64_t(c.eax) * R32(c.esp + 0x14u); c.eax = uint32_t(p); c.edx = uint32_t(p >> 32); }  // 001F1192 mul [esp+0x14]
    c.ebx = c.ebx + c.eax;  // 001F1196 add ebx, eax
    c.eax = R32(c.esp + 0x8u);  // 001F1198 mov eax, [esp+0x08]
    { const uint64_t p = uint64_t(c.eax) * c.ecx; c.eax = uint32_t(p); c.edx = uint32_t(p >> 32); }  // 001F119C mul ecx
    c.edx = c.edx + c.ebx;  // 001F119E add edx, ebx
    c.ebx = Pop(c);  // 001F11A0 pop ebx
    return Ret(c, 0x10);  // 001F11A1 ret 0x10
}

// CRT_Lock8: the CRT lock 8 taken (0x1f3e9c)
void CRT_Lock8(X86Context& c) {
    Push(c, 0x8u);  // 001F2750 push 0x08
    CallAt(c, 0x001F3E9C, 0x001F2757);  // 001F2752 call 0x001F3E9C
    c.ecx = Pop(c);  // 001F2757 pop ecx
    return Ret(c);  // 001F2758 ret
}

// CRT_DoubleExpBits: the exponent bits (0x7ff00000) of a double's high word, or the whole high word when they are zero
void CRT_DoubleExpBits(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 001F6C60 mov eax, [esp+0x08]
    c.eax = c.eax & 0x7FF00000u;  // 001F6C64 and eax, 0x7FF00000
    if (c.eax != 0x7FF00000u) {  // 001F6C6E jz 0x001F6C71
        return Ret(c);  // 001F6C70 ret
    }
    c.eax = R32(c.esp + 0x8u);  // 001F6C71 mov eax, [esp+0x08]
    return Ret(c);  // 001F6C75 ret
}

// CRT_CvtWithLocale: its two arguments passed on to 0x1f8618 with the locale data 0x8d1d28
void CRT_CvtWithLocale(X86Context& c) {
    Push(c, 0x8D1D28u);  // 001F8770 push 0x8D1D28
    Push(c, R32(c.esp + 0xCu));  // 001F8775 push [esp+0x0C]
    Push(c, R32(c.esp + 0xCu));  // 001F8779 push [esp+0x0C]
    CallAt(c, 0x001F8618, 0x001F8782);  // 001F877D call 0x001F8618
    c.esp = c.esp + 0xCu;  // 001F8782 add esp, 0x0C
    return Ret(c);  // 001F8785 ret
}

// CRT_cftoe_digits: the CRT float formatting's mantissa digits: '0' then the count of digits from the conversion record (zeros past its end), rounded up at the cut, the string shifted down (0x1ef0c0) when no carry went into the first digit
void CRT_cftoe_digits(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebp);  // 001F94C0 push ebp
    c.ebp = c.esp;  // 001F94C1 mov ebp, esp
    c.edx = R32(c.ebp + 0x10u);  // 001F94C3 mov edx, [ebp+0x10]
    c.ecx = R32(c.edx + 0xCu);  // 001F94C6 mov ecx, [edx+0x0C]
    Push(c, c.ebx);  // 001F94C9 push ebx
    c.ebx = R32(c.ebp + 0xCu);  // 001F94CA mov ebx, [ebp+0x0C]
    ua = c.ebx;
    Push(c, c.esi);  // 001F94CF push esi
    c.esi = R32(c.ebp + 0x8u);  // 001F94D0 mov esi, [ebp+0x08]
    Push(c, c.edi);  // 001F94D3 push edi
    c.edi = c.esi + 0x1u;  // 001F94D4 lea edi, [esi+0x01]
    W8(c.esi, uint8_t(0x30u));  // 001F94D7 mov byte ptr [esi], 0x30
    c.eax = c.edi;  // 001F94DA mov eax, edi
    if (int32_t(ua) <= 0) goto loc_001F94FD;  // 001F94DC jle 0x001F94FD
    W32(c.ebp + 0x8u, c.ebx);  // 001F94DE mov [ebp+0x08], ebx
    c.ebx = 0u;  // 001F94E1 xor ebx, ebx
loc_001F94E3:
    SetLow8(c.edx, uint32_t(R8(c.ecx)));  // 001F94E3 mov dl, byte ptr [ecx]
    if ((c.edx & 0xFF) != 0) {  // 001F94E7 jz 0x001F94EF
        c.edx = uint32_t(int32_t(int8_t((c.edx & 0xFF))));  // 001F94E9 movsx edx, dl
        c.ecx = c.ecx + 1u;  // 001F94EC inc ecx
        goto loc_001F94F2;  // 001F94ED jmp 0x001F94F2
    }
    Push(c, 0x30u);  // 001F94EF push 0x30
    c.edx = Pop(c);  // 001F94F1 pop edx
loc_001F94F2:
    W8(c.eax, uint8_t((c.edx & 0xFF)));  // 001F94F2 mov byte ptr [eax], dl
    c.eax = c.eax + 1u;  // 001F94F4 inc eax
    W32(c.ebp + 0x8u, R32(c.ebp + 0x8u) - 1u);  // 001F94F5 dec [ebp+0x08]
    if (R32(c.ebp + 0x8u) != 0) goto loc_001F94E3;  // 001F94F8 jnz 0x001F94E3
    c.edx = R32(c.ebp + 0x10u);  // 001F94FA mov edx, [ebp+0x10]
loc_001F94FD:
    ua = c.ebx;
    W8(c.eax, uint8_t(0x0u));  // 001F94FF mov byte ptr [eax], 0x00
    if (int32_t(ua) < 0) goto loc_001F9516;  // 001F9502 jl 0x001F9516
    if (int8_t(uint32_t(R8(c.ecx))) < int8_t(0x35u)) goto loc_001F9516;  // 001F9507 jl 0x001F9516
    goto loc_001F950E;  // 001F9509 jmp 0x001F950E
loc_001F950B:
    W8(c.eax, uint8_t(0x30u));  // 001F950B mov byte ptr [eax], 0x30
loc_001F950E:
    c.eax = c.eax - 1u;  // 001F950E dec eax
    if (uint32_t(R8(c.eax)) == 0x39u) goto loc_001F950B;  // 001F9512 jz 0x001F950B
    W8(c.eax, uint8_t(uint32_t(R8(c.eax)) + 1u));  // 001F9514 inc byte ptr [eax]
loc_001F9516:
    if (uint32_t(R8(c.esi)) == 0x31u) {  // 001F9519 jnz 0x001F9520
        W32(c.edx + 0x4u, R32(c.edx + 0x4u) + 1u);  // 001F951B inc [edx+0x04]
        goto loc_001F953A;  // 001F951E jmp 0x001F953A
    }
    c.eax = c.edi;  // 001F9520 mov eax, edi
    c.edx = c.eax + 0x1u;  // 001F9522 lea edx, [eax+0x01]
loc_001F9525:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 001F9525 mov cl, byte ptr [eax]
    c.eax = c.eax + 1u;  // 001F9527 inc eax
    if ((c.ecx & 0xFF) != 0) goto loc_001F9525;  // 001F952A jnz 0x001F9525
    c.eax = c.eax - c.edx;  // 001F952C sub eax, edx
    c.eax = c.eax + 1u;  // 001F952E inc eax
    Push(c, c.eax);  // 001F952F push eax
    Push(c, c.edi);  // 001F9530 push edi
    Push(c, c.esi);  // 001F9531 push esi
    CallAt(c, 0x001EF0C0, 0x001F9537);  // 001F9532 call 0x001EF0C0
    c.esp = c.esp + 0xCu;  // 001F9537 add esp, 0x0C
loc_001F953A:
    c.edi = Pop(c);  // 001F953A pop edi
    c.esi = Pop(c);  // 001F953B pop esi
    c.ebx = Pop(c);  // 001F953C pop ebx
    c.ebp = Pop(c);  // 001F953D pop ebp
    return Ret(c);  // 001F953E ret
}

// CRT_Shl96: a 96-bit number (three words) shifted left by one bit in place
void CRT_Shl96(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 001F9810 mov eax, [esp+0x04]
    Push(c, c.esi);  // 001F9814 push esi
    c.esi = R32(c.eax);  // 001F9815 mov esi, [eax]
    c.ecx = c.esi;  // 001F9817 mov ecx, esi
    c.esi = c.esi + c.esi;  // 001F9819 add esi, esi
    Push(c, c.edi);  // 001F981B push edi
    c.edi = R32(c.eax + 0x4u);  // 001F981C mov edi, [eax+0x04]
    c.ecx = c.ecx >> 31u;  // 001F981F shr ecx, 0x1F
    W32(c.eax, c.esi);  // 001F9822 mov [eax], esi
    c.esi = c.edi + c.edi * 1;  // 001F9824 lea esi, [edi+edi*1]
    c.esi = c.esi | c.ecx;  // 001F9827 or esi, ecx
    c.ecx = R32(c.eax + 0x8u);  // 001F9829 mov ecx, [eax+0x08]
    c.edx = c.edi;  // 001F982C mov edx, edi
    c.edx = c.edx >> 31u;  // 001F982E shr edx, 0x1F
    c.ecx = c.ecx << 1u;  // 001F9831 shl ecx, 0x01
    c.ecx = c.ecx | c.edx;  // 001F9833 or ecx, edx
    c.edi = Pop(c);  // 001F9835 pop edi
    W32(c.eax + 0x4u, c.esi);  // 001F9836 mov [eax+0x04], esi
    W32(c.eax + 0x8u, c.ecx);  // 001F9839 mov [eax+0x08], ecx
    c.esi = Pop(c);  // 001F983C pop esi
    return Ret(c);  // 001F983D ret
}
}  // namespace
}  // namespace

using namespace decomp;

DECOMP_FUNC(001EED30) { CRT_LockThunk(ctx); }
DECOMP_FUNC(001EED80) { CRT_strncpy(ctx); }
DECOMP_FUNC(001EEFA0) { CRT_isspace(ctx); }
DECOMP_FUNC(001EF810) { CRT_qsort_swapmax(ctx); }
DECOMP_FUNC(001EFCC0) { CRT_rand(ctx); }
DECOMP_FUNC(001F0980) { CRT_FpuControlToAbstract(ctx); }
DECOMP_FUNC(001F0A40) { CRT_controlfp(ctx); }
DECOMP_FUNC(001F1170) { CRT_allmul(ctx); }
DECOMP_FUNC(001F2750) { CRT_Lock8(ctx); }
DECOMP_FUNC(001F6C60) { CRT_DoubleExpBits(ctx); }
DECOMP_FUNC(001F8770) { CRT_CvtWithLocale(ctx); }
DECOMP_FUNC(001F94C0) { CRT_cftoe_digits(ctx); }
DECOMP_FUNC(001F9810) { CRT_Shl96(ctx); }

// ---- from crt_small2.cpp ----
// Small C runtime functions of the game's own copy of the CRT, second batch: the 64-bit shifts, divides and
// remainders, strncmp, strcspn, the lowest set bit and the millisecond timeout turned into a kernel time.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written instruction for instruction (each line has the instruction it comes from): every register the game's code
// sets is set the same way, pushes land where the game's do, calls are made with the game's return addresses, and the
// branches are the game's (a goto to the label of each instruction it jumps to).
namespace decomp {
namespace {
using namespace regs;

// div r32: edx:eax divided by d (quotient eax, remainder edx), the game's divide error on 0 or an overflow
inline void Div(X86Context& c, uint32_t d, uint32_t va) {
    const uint64_t n = (uint64_t(c.edx) << 32) | c.eax;
    if (!d) x86_trap(c, va, "divide error");
    const uint64_t q = n / d;
    if (q > 0xFFFFFFFFull) x86_trap(c, va, "divide error");
    c.eax = uint32_t(q);
    c.edx = uint32_t(n % d);
}

// shr hi, 1 then rcr lo, 1: a 64-bit value in hi:lo shifted right by one
inline void Shr64(uint32_t& hi, uint32_t& lo) {
    const uint32_t cf = hi & 1u;
    hi = hi >> 1u;
    lo = (lo >> 1u) | (cf << 31);
}

// Time_MsToRelative: a timeout in milliseconds (second argument) as a relative kernel time in 100 ns units,
// -(ms * 10000), written as 64 bits to the first argument, whose address is returned; 0 (no timeout) for -1 (ret 8)
void Time_MsToRelative(X86Context& c) {
    uint32_t cf = 0;
    c.eax = R32(c.esp + 0x8u);  // 001EDFB0 mov eax, [esp+0x08]
    if (c.eax == 0xFFFFFFFFu) {  // 001EDFB4 cmp eax, 0xFFFFFFFF / 001EDFB7 jnz 0x001EDFBD
        c.eax = 0u;  // 001EDFB9 xor eax, eax
        goto loc_001EDFDB;  // 001EDFBB jmp 0x001EDFDB
    }
    c.ecx = 0x2710u;  // 001EDFBD mov ecx, 0x2710
    { const uint64_t p = uint64_t(c.eax) * c.ecx; c.eax = uint32_t(p); c.edx = uint32_t(p >> 32); }  // 001EDFC2 mul ecx
    c.ecx = R32(c.esp + 0x4u);  // 001EDFC4 mov ecx, [esp+0x04]
    W32(c.ecx, c.eax);  // 001EDFC8 mov [ecx], eax
    cf = c.eax != 0u;
    c.eax = 0u - c.eax;  // 001EDFCA neg eax
    W32(c.ecx + 0x4u, c.edx);  // 001EDFCC mov [ecx+0x04], edx
    c.edx = c.edx + cf;  // 001EDFCF adc edx, 0x00
    c.edx = 0u - c.edx;  // 001EDFD2 neg edx
    W32(c.ecx, c.eax);  // 001EDFD4 mov [ecx], eax
    W32(c.ecx + 0x4u, c.edx);  // 001EDFD6 mov [ecx+0x04], edx
    c.eax = c.ecx;  // 001EDFD9 mov eax, ecx
loc_001EDFDB:
    return Ret(c, 0x8);  // 001EDFDB ret 0x08
}

// CRT_LowestSetBit: the index of the lowest set bit of ecx in eax (eax kept when ecx is 0)
void CRT_LowestSetBit(X86Context& c) {
    if (c.ecx) c.eax = uint32_t(__builtin_ctz(c.ecx));  // 001EE680 bsf eax, ecx
    return Ret(c);  // 001EE683 ret
}

// CRT_strncmp: strncmp: the first count bytes of the two strings compared, up to the first one's terminator: 0, 1 or -1
void CRT_strncmp(X86Context& c) {
    const int32_t d = c.df ? -1 : 1;
    uint32_t a = 0, b = 0;
    Push(c, c.ebp);  // 001EEAF0 push ebp
    c.ebp = c.esp;  // 001EEAF1 mov ebp, esp
    Push(c, c.edi);  // 001EEAF3 push edi
    Push(c, c.esi);  // 001EEAF4 push esi
    Push(c, c.ebx);  // 001EEAF5 push ebx
    c.ecx = R32(c.ebp + 0x10u);  // 001EEAF6 mov ecx, [ebp+0x10]
    if (c.ecx == 0) goto loc_001EEB22;  // 001EEAF9 jecxz 0x001EEB22
    c.ebx = c.ecx;  // 001EEAFB mov ebx, ecx
    c.edi = R32(c.ebp + 0x8u);  // 001EEAFD mov edi, [ebp+0x08]
    c.esi = c.edi;  // 001EEB00 mov esi, edi
    c.eax = 0u;  // 001EEB02 xor eax, eax
    while (c.ecx) {  // 001EEB04 repne scasb
        const uint8_t v = R8(c.edi);
        c.edi += d;
        c.ecx--;
        if (uint8_t(c.eax) == v) break;
    }
    c.ecx = 0u - c.ecx;  // 001EEB06 neg ecx
    c.ecx = c.ecx + c.ebx;  // 001EEB08 add ecx, ebx
    c.edi = c.esi;  // 001EEB0A mov edi, esi
    c.esi = R32(c.ebp + 0xCu);  // 001EEB0C mov esi, [ebp+0x0C]
    while (c.ecx) {  // 001EEB0F repe cmpsb
        const uint8_t x = R8(c.esi), y = R8(c.edi);
        c.esi += d;
        c.edi += d;
        c.ecx--;
        if (x != y) break;
    }
    SetLow8(c.eax, uint32_t(R8(c.esi - 0x1u)));  // 001EEB11 mov al, byte ptr [esi-0x01]
    c.ecx = 0u;  // 001EEB14 xor ecx, ecx
    a = c.eax & 0xFFu;
    b = uint32_t(R8(c.edi - 0x1u));  // 001EEB16 cmp al, byte ptr [edi-0x01]
    if (a > b) goto loc_001EEB20;  // 001EEB19 jnbe 0x001EEB20
    if (a == b) goto loc_001EEB22;  // 001EEB1B jz 0x001EEB22
    c.ecx = c.ecx - 0x2u;  // 001EEB1D sub ecx, 0x02
loc_001EEB20:
    c.ecx = ~c.ecx;  // 001EEB20 not ecx
loc_001EEB22:
    c.eax = c.ecx;  // 001EEB22 mov eax, ecx
    c.ebx = Pop(c);  // 001EEB24 pop ebx
    c.esi = Pop(c);  // 001EEB25 pop esi
    c.edi = Pop(c);  // 001EEB26 pop edi
    c.esp = c.ebp; c.ebp = Pop(c);  // 001EEB27 leave
    return Ret(c);  // 001EEB28 ret
}

// CRT_strcspn: strcspn: the length of the first string's start made of bytes not in the second (a 256-bit set of
// the second's bytes built on the stack)
void CRT_strcspn(X86Context& c) {
    Push(c, c.ebp);  // 001EF010 push ebp
    c.ebp = c.esp;  // 001EF011 mov ebp, esp
    Push(c, c.esi);  // 001EF013 push esi
    c.eax = 0u;  // 001EF014 xor eax, eax
    for (int i = 0; i < 8; i++) Push(c, c.eax);  // 001EF016..001EF01D push eax (8 times)
    c.edx = R32(c.ebp + 0xCu);  // 001EF01E mov edx, [ebp+0x0C]
loc_001EF024:
    SetLow8(c.eax, uint32_t(R8(c.edx)));  // 001EF024 mov al, byte ptr [edx]
    if ((c.eax & 0xFF) != 0) {  // 001EF026 or al, al / 001EF028 jz 0x001EF033
        c.edx = c.edx + 0x1u;  // 001EF02A add edx, 0x01
        {  // 001EF02D bts [esp], eax
            const uint32_t a2 = c.esp + uint32_t((int32_t(c.eax) >> 5) * 4);
            W32(a2, R32(a2) | (1u << (c.eax & 31u)));
        }
        goto loc_001EF024;  // 001EF031 jmp 0x001EF024
    }
    c.esi = R32(c.ebp + 0x8u);  // 001EF033 mov esi, [ebp+0x08]
    c.ecx = 0xFFFFFFFFu;  // 001EF036 or ecx, 0xFFFFFFFF
loc_001EF03C:
    c.ecx = c.ecx + 0x1u;  // 001EF03C add ecx, 0x01
    SetLow8(c.eax, uint32_t(R8(c.esi)));  // 001EF03F mov al, byte ptr [esi]
    if ((c.eax & 0xFF) != 0) {  // 001EF041 or al, al / 001EF043 jz 0x001EF04E
        c.esi = c.esi + 0x1u;  // 001EF045 add esi, 0x01
        const uint32_t a2 = c.esp + uint32_t((int32_t(c.eax) >> 5) * 4);  // 001EF048 bt [esp], eax
        if (((R32(a2) >> (c.eax & 31u)) & 1u) == 0) goto loc_001EF03C;  // 001EF04C jnb 0x001EF03C
    }
    c.eax = c.ecx;  // 001EF04E mov eax, ecx
    c.esp = c.esp + 0x20u;  // 001EF050 add esp, 0x20
    c.esi = Pop(c);  // 001EF053 pop esi
    c.esp = c.ebp; c.ebp = Pop(c);  // 001EF054 leave
    return Ret(c);  // 001EF055 ret
}

// CRT_aulldiv: unsigned 64-bit divide (_aulldiv): the first argument by the second, quotient in edx:eax (ret 0x10)
void CRT_aulldiv(X86Context& c) {
    uint32_t s = 0;
    bool cy = false;
    Push(c, c.ebx);  // 001F11B0 push ebx
    Push(c, c.esi);  // 001F11B1 push esi
    c.eax = R32(c.esp + 0x18u);  // 001F11B2 mov eax, [esp+0x18]
    if (c.eax == 0) {  // 001F11B6 or eax, eax / 001F11B8 jnz 0x001F11D2
        c.ecx = R32(c.esp + 0x14u);  // 001F11BA mov ecx, [esp+0x14]
        c.eax = R32(c.esp + 0x10u);  // 001F11BE mov eax, [esp+0x10]
        c.edx = 0u;  // 001F11C2 xor edx, edx
        Div(c, c.ecx, 0x001F11C4);  // 001F11C4 div ecx
        c.ebx = c.eax;  // 001F11C6 mov ebx, eax
        c.eax = R32(c.esp + 0xCu);  // 001F11C8 mov eax, [esp+0x0C]
        Div(c, c.ecx, 0x001F11CC);  // 001F11CC div ecx
        c.edx = c.ebx;  // 001F11CE mov edx, ebx
        goto loc_001F1213;  // 001F11D0 jmp 0x001F1213
    }
    c.ecx = c.eax;  // 001F11D2 mov ecx, eax
    c.ebx = R32(c.esp + 0x14u);  // 001F11D4 mov ebx, [esp+0x14]
    c.edx = R32(c.esp + 0x10u);  // 001F11D8 mov edx, [esp+0x10]
    c.eax = R32(c.esp + 0xCu);  // 001F11DC mov eax, [esp+0x0C]
    do {
        Shr64(c.ecx, c.ebx);  // 001F11E0 shr ecx, 0x01 / 001F11E2 rcr ebx, 0x01
        Shr64(c.edx, c.eax);  // 001F11E4 shr edx, 0x01 / 001F11E6 rcr eax, 0x01
    } while (c.ecx != 0);  // 001F11E8 or ecx, ecx / 001F11EA jnz 0x001F11E0
    Div(c, c.ebx, 0x001F11EC);  // 001F11EC div ebx
    c.esi = c.eax;  // 001F11EE mov esi, eax
    { const uint64_t p = uint64_t(c.eax) * R32(c.esp + 0x18u); c.eax = uint32_t(p); c.edx = uint32_t(p >> 32); }  // 001F11F0 mul [esp+0x18]
    c.ecx = c.eax;  // 001F11F4 mov ecx, eax
    c.eax = R32(c.esp + 0x14u);  // 001F11F6 mov eax, [esp+0x14]
    { const uint64_t p = uint64_t(c.eax) * c.esi; c.eax = uint32_t(p); c.edx = uint32_t(p >> 32); }  // 001F11FA mul esi
    s = c.edx + c.ecx;  // 001F11FC add edx, ecx
    cy = s < c.edx;
    c.edx = s;
    if (cy) goto loc_001F120E;  // 001F11FE jb 0x001F120E
    if (c.edx > R32(c.esp + 0x10u)) goto loc_001F120E;  // 001F1200 cmp edx, [esp+0x10] / 001F1204 jnbe 0x001F120E
    if (c.edx < R32(c.esp + 0x10u)) goto loc_001F120F;  // 001F1206 jb 0x001F120F
    if (c.eax <= R32(c.esp + 0xCu)) goto loc_001F120F;  // 001F1208 cmp eax, [esp+0x0C] / 001F120C jbe 0x001F120F
loc_001F120E:
    c.esi = c.esi - 1u;  // 001F120E dec esi
loc_001F120F:
    c.edx = 0u;  // 001F120F xor edx, edx
    c.eax = c.esi;  // 001F1211 mov eax, esi
loc_001F1213:
    c.esi = Pop(c);  // 001F1213 pop esi
    c.ebx = Pop(c);  // 001F1214 pop ebx
    return Ret(c, 0x10);  // 001F1215 ret 0x10
}

// CRT_allshl: 64-bit shift left (_allshl) of edx:eax by cl (0 from 64 on)
void CRT_allshl(X86Context& c) {
    if ((c.ecx & 0xFF) >= 0x40u) goto loc_001F123A;  // 001F1220 cmp cl, 0x40 / 001F1223 jnb 0x001F123A
    if ((c.ecx & 0xFF) >= 0x20u) goto loc_001F1230;  // 001F1225 cmp cl, 0x20 / 001F1228 jnb 0x001F1230
    if (c.ecx & 31u) c.edx = (c.edx << (c.ecx & 31u)) | (c.eax >> (32u - (c.ecx & 31u)));  // 001F122A shld edx, eax, cl
    c.eax = c.eax << (c.ecx & 31u);  // 001F122D shl eax, cl
    return Ret(c);  // 001F122F ret
loc_001F1230:
    c.edx = c.eax;  // 001F1230 mov edx, eax
    c.eax = 0u;  // 001F1232 xor eax, eax
    SetLow8(c.ecx, (c.ecx & 0xFF) & 0x1Fu);  // 001F1234 and cl, 0x1F
    c.edx = c.edx << (c.ecx & 31u);  // 001F1237 shl edx, cl
    return Ret(c);  // 001F1239 ret
loc_001F123A:
    c.eax = 0u;  // 001F123A xor eax, eax
    c.edx = 0u;  // 001F123C xor edx, edx
    return Ret(c);  // 001F123E ret
}

// CRT_alldiv: signed 64-bit divide (_alldiv): the first argument by the second, quotient in edx:eax (ret 0x10)
void CRT_alldiv(X86Context& c) {
    uint32_t s = 0, cf = 0;
    bool cy = false;
    Push(c, c.edi);  // 001F1580 push edi
    Push(c, c.esi);  // 001F1581 push esi
    Push(c, c.ebx);  // 001F1582 push ebx
    c.edi = 0u;  // 001F1583 xor edi, edi
    c.eax = R32(c.esp + 0x14u);  // 001F1585 mov eax, [esp+0x14]
    if (int32_t(c.eax) < 0) {  // 001F1589 or eax, eax / 001F158B jnl 0x001F15A1
        c.edi = c.edi + 1u;  // 001F158D inc edi
        c.edx = R32(c.esp + 0x10u);  // 001F158E mov edx, [esp+0x10]
        c.eax = 0u - c.eax;  // 001F1592 neg eax
        cf = c.edx != 0u;
        c.edx = 0u - c.edx;  // 001F1594 neg edx
        c.eax = c.eax - cf;  // 001F1596 sbb eax, 0x00
        W32(c.esp + 0x14u, c.eax);  // 001F1599 mov [esp+0x14], eax
        W32(c.esp + 0x10u, c.edx);  // 001F159D mov [esp+0x10], edx
    }
    c.eax = R32(c.esp + 0x1Cu);  // 001F15A1 mov eax, [esp+0x1C]
    if (int32_t(c.eax) < 0) {  // 001F15A5 or eax, eax / 001F15A7 jnl 0x001F15BD
        c.edi = c.edi + 1u;  // 001F15A9 inc edi
        c.edx = R32(c.esp + 0x18u);  // 001F15AA mov edx, [esp+0x18]
        c.eax = 0u - c.eax;  // 001F15AE neg eax
        cf = c.edx != 0u;
        c.edx = 0u - c.edx;  // 001F15B0 neg edx
        c.eax = c.eax - cf;  // 001F15B2 sbb eax, 0x00
        W32(c.esp + 0x1Cu, c.eax);  // 001F15B5 mov [esp+0x1C], eax
        W32(c.esp + 0x18u, c.edx);  // 001F15B9 mov [esp+0x18], edx
    }
    if (c.eax == 0) {  // 001F15BD or eax, eax / 001F15BF jnz 0x001F15D9
        c.ecx = R32(c.esp + 0x18u);  // 001F15C1 mov ecx, [esp+0x18]
        c.eax = R32(c.esp + 0x14u);  // 001F15C5 mov eax, [esp+0x14]
        c.edx = 0u;  // 001F15C9 xor edx, edx
        Div(c, c.ecx, 0x001F15CB);  // 001F15CB div ecx
        c.ebx = c.eax;  // 001F15CD mov ebx, eax
        c.eax = R32(c.esp + 0x10u);  // 001F15CF mov eax, [esp+0x10]
        Div(c, c.ecx, 0x001F15D3);  // 001F15D3 div ecx
        c.edx = c.ebx;  // 001F15D5 mov edx, ebx
        goto loc_001F161A;  // 001F15D7 jmp 0x001F161A
    }
    c.ebx = c.eax;  // 001F15D9 mov ebx, eax
    c.ecx = R32(c.esp + 0x18u);  // 001F15DB mov ecx, [esp+0x18]
    c.edx = R32(c.esp + 0x14u);  // 001F15DF mov edx, [esp+0x14]
    c.eax = R32(c.esp + 0x10u);  // 001F15E3 mov eax, [esp+0x10]
    do {
        Shr64(c.ebx, c.ecx);  // 001F15E7 shr ebx, 0x01 / 001F15E9 rcr ecx, 0x01
        Shr64(c.edx, c.eax);  // 001F15EB shr edx, 0x01 / 001F15ED rcr eax, 0x01
    } while (c.ebx != 0);  // 001F15EF or ebx, ebx / 001F15F1 jnz 0x001F15E7
    Div(c, c.ecx, 0x001F15F3);  // 001F15F3 div ecx
    c.esi = c.eax;  // 001F15F5 mov esi, eax
    { const uint64_t p = uint64_t(c.eax) * R32(c.esp + 0x1Cu); c.eax = uint32_t(p); c.edx = uint32_t(p >> 32); }  // 001F15F7 mul [esp+0x1C]
    c.ecx = c.eax;  // 001F15FB mov ecx, eax
    c.eax = R32(c.esp + 0x18u);  // 001F15FD mov eax, [esp+0x18]
    { const uint64_t p = uint64_t(c.eax) * c.esi; c.eax = uint32_t(p); c.edx = uint32_t(p >> 32); }  // 001F1601 mul esi
    s = c.edx + c.ecx;  // 001F1603 add edx, ecx
    cy = s < c.edx;
    c.edx = s;
    if (cy) goto loc_001F1615;  // 001F1605 jb 0x001F1615
    if (c.edx > R32(c.esp + 0x14u)) goto loc_001F1615;  // 001F1607 cmp edx, [esp+0x14] / 001F160B jnbe 0x001F1615
    if (c.edx < R32(c.esp + 0x14u)) goto loc_001F1616;  // 001F160D jb 0x001F1616
    if (c.eax <= R32(c.esp + 0x10u)) goto loc_001F1616;  // 001F160F cmp eax, [esp+0x10] / 001F1613 jbe 0x001F1616
loc_001F1615:
    c.esi = c.esi - 1u;  // 001F1615 dec esi
loc_001F1616:
    c.edx = 0u;  // 001F1616 xor edx, edx
    c.eax = c.esi;  // 001F1618 mov eax, esi
loc_001F161A:
    c.edi = c.edi - 1u;  // 001F161A dec edi
    if (c.edi == 0) {  // 001F161B jnz 0x001F1624
        c.edx = 0u - c.edx;  // 001F161D neg edx
        cf = c.eax != 0u;
        c.eax = 0u - c.eax;  // 001F161F neg eax
        c.edx = c.edx - cf;  // 001F1621 sbb edx, 0x00
    }
    c.ebx = Pop(c);  // 001F1624 pop ebx
    c.esi = Pop(c);  // 001F1625 pop esi
    c.edi = Pop(c);  // 001F1626 pop edi
    return Ret(c, 0x10);  // 001F1627 ret 0x10
}

// CRT_aullrem: unsigned 64-bit remainder (_aullrem): the first argument modulo the second, in edx:eax (ret 0x10)
void CRT_aullrem(X86Context& c) {
    uint32_t s = 0, b = 0, cf = 0;
    bool cy = false;
    Push(c, c.ebx);  // 001F1730 push ebx
    c.eax = R32(c.esp + 0x14u);  // 001F1731 mov eax, [esp+0x14]
    if (c.eax == 0) {  // 001F1735 or eax, eax / 001F1737 jnz 0x001F1751
        c.ecx = R32(c.esp + 0x10u);  // 001F1739 mov ecx, [esp+0x10]
        c.eax = R32(c.esp + 0xCu);  // 001F173D mov eax, [esp+0x0C]
        c.edx = 0u;  // 001F1741 xor edx, edx
        Div(c, c.ecx, 0x001F1743);  // 001F1743 div ecx
        c.eax = R32(c.esp + 0x8u);  // 001F1745 mov eax, [esp+0x08]
        Div(c, c.ecx, 0x001F1749);  // 001F1749 div ecx
        c.eax = c.edx;  // 001F174B mov eax, edx
        c.edx = 0u;  // 001F174D xor edx, edx
        goto loc_001F17A1;  // 001F174F jmp 0x001F17A1
    }
    c.ecx = c.eax;  // 001F1751 mov ecx, eax
    c.ebx = R32(c.esp + 0x10u);  // 001F1753 mov ebx, [esp+0x10]
    c.edx = R32(c.esp + 0xCu);  // 001F1757 mov edx, [esp+0x0C]
    c.eax = R32(c.esp + 0x8u);  // 001F175B mov eax, [esp+0x08]
    do {
        Shr64(c.ecx, c.ebx);  // 001F175F shr ecx, 0x01 / 001F1761 rcr ebx, 0x01
        Shr64(c.edx, c.eax);  // 001F1763 shr edx, 0x01 / 001F1765 rcr eax, 0x01
    } while (c.ecx != 0);  // 001F1767 or ecx, ecx / 001F1769 jnz 0x001F175F
    Div(c, c.ebx, 0x001F176B);  // 001F176B div ebx
    c.ecx = c.eax;  // 001F176D mov ecx, eax
    { const uint64_t p = uint64_t(c.eax) * R32(c.esp + 0x14u); c.eax = uint32_t(p); c.edx = uint32_t(p >> 32); }  // 001F176F mul [esp+0x14]
    std::swap(c.ecx, c.eax);  // 001F1773 xchg ecx, eax
    { const uint64_t p = uint64_t(c.eax) * R32(c.esp + 0x10u); c.eax = uint32_t(p); c.edx = uint32_t(p >> 32); }  // 001F1774 mul [esp+0x10]
    s = c.edx + c.ecx;  // 001F1778 add edx, ecx
    cy = s < c.edx;
    c.edx = s;
    if (cy) goto loc_001F178A;  // 001F177A jb 0x001F178A
    if (c.edx > R32(c.esp + 0xCu)) goto loc_001F178A;  // 001F177C cmp edx, [esp+0x0C] / 001F1780 jnbe 0x001F178A
    if (c.edx < R32(c.esp + 0xCu)) goto loc_001F1792;  // 001F1782 jb 0x001F1792
    if (c.eax <= R32(c.esp + 0x8u)) goto loc_001F1792;  // 001F1784 cmp eax, [esp+0x08] / 001F1788 jbe 0x001F1792
loc_001F178A:
    b = R32(c.esp + 0x10u);
    cf = c.eax < b;
    c.eax = c.eax - b;  // 001F178A sub eax, [esp+0x10]
    c.edx = c.edx - R32(c.esp + 0x14u) - cf;  // 001F178E sbb edx, [esp+0x14]
loc_001F1792:
    b = R32(c.esp + 0x8u);
    cf = c.eax < b;
    c.eax = c.eax - b;  // 001F1792 sub eax, [esp+0x08]
    c.edx = c.edx - R32(c.esp + 0xCu) - cf;  // 001F1796 sbb edx, [esp+0x0C]
    c.edx = 0u - c.edx;  // 001F179A neg edx
    cf = c.eax != 0u;
    c.eax = 0u - c.eax;  // 001F179C neg eax
    c.edx = c.edx - cf;  // 001F179E sbb edx, 0x00
loc_001F17A1:
    c.ebx = Pop(c);  // 001F17A1 pop ebx
    return Ret(c, 0x10);  // 001F17A2 ret 0x10
}

// CRT_aullshr: unsigned 64-bit shift right (_aullshr) of edx:eax by cl (0 from 64 on)
void CRT_aullshr(X86Context& c) {
    if ((c.ecx & 0xFF) >= 0x40u) goto loc_001F248A;  // 001F2470 cmp cl, 0x40 / 001F2473 jnb 0x001F248A
    if ((c.ecx & 0xFF) >= 0x20u) goto loc_001F2480;  // 001F2475 cmp cl, 0x20 / 001F2478 jnb 0x001F2480
    if (c.ecx & 31u) c.eax = (c.eax >> (c.ecx & 31u)) | (c.edx << (32u - (c.ecx & 31u)));  // 001F247A shrd eax, edx, cl
    c.edx = c.edx >> (c.ecx & 31u);  // 001F247D shr edx, cl
    return Ret(c);  // 001F247F ret
loc_001F2480:
    c.eax = c.edx;  // 001F2480 mov eax, edx
    c.edx = 0u;  // 001F2482 xor edx, edx
    SetLow8(c.ecx, (c.ecx & 0xFF) & 0x1Fu);  // 001F2484 and cl, 0x1F
    c.eax = c.eax >> (c.ecx & 31u);  // 001F2487 shr eax, cl
    return Ret(c);  // 001F2489 ret
loc_001F248A:
    c.eax = 0u;  // 001F248A xor eax, eax
    c.edx = 0u;  // 001F248C xor edx, edx
    return Ret(c);  // 001F248E ret
}

// CRT_allshr: signed 64-bit shift right (_allshr) of edx:eax by cl (the sign from 64 on)
void CRT_allshr(X86Context& c) {
    if ((c.ecx & 0xFF) >= 0x40u) goto loc_001F25AB;  // 001F2590 cmp cl, 0x40 / 001F2593 jnb 0x001F25AB
    if ((c.ecx & 0xFF) >= 0x20u) goto loc_001F25A0;  // 001F2595 cmp cl, 0x20 / 001F2598 jnb 0x001F25A0
    if (c.ecx & 31u) c.eax = (c.eax >> (c.ecx & 31u)) | (c.edx << (32u - (c.ecx & 31u)));  // 001F259A shrd eax, edx, cl
    c.edx = uint32_t(int32_t(c.edx) >> (c.ecx & 31u));  // 001F259D sar edx, cl
    return Ret(c);  // 001F259F ret
loc_001F25A0:
    c.eax = c.edx;  // 001F25A0 mov eax, edx
    c.edx = uint32_t(int32_t(c.edx) >> 31u);  // 001F25A2 sar edx, 0x1F
    SetLow8(c.ecx, (c.ecx & 0xFF) & 0x1Fu);  // 001F25A5 and cl, 0x1F
    c.eax = uint32_t(int32_t(c.eax) >> (c.ecx & 31u));  // 001F25A8 sar eax, cl
    return Ret(c);  // 001F25AA ret
loc_001F25AB:
    c.edx = uint32_t(int32_t(c.edx) >> 31u);  // 001F25AB sar edx, 0x1F
    c.eax = c.edx;  // 001F25AE mov eax, edx
    return Ret(c);  // 001F25B0 ret
}

// CRT_aulldvrm: unsigned 64-bit divide with remainder (_aulldvrm): quotient in edx:eax, remainder in ebx:ecx (ret 0x10)
void CRT_aulldvrm(X86Context& c) {
    uint32_t s = 0, b = 0, cf = 0;
    bool cy = false;
    Push(c, c.esi);  // 001F7F50 push esi
    c.eax = R32(c.esp + 0x14u);  // 001F7F51 mov eax, [esp+0x14]
    if (c.eax == 0) {  // 001F7F55 or eax, eax / 001F7F57 jnz 0x001F7F81
        c.ecx = R32(c.esp + 0x10u);  // 001F7F59 mov ecx, [esp+0x10]
        c.eax = R32(c.esp + 0xCu);  // 001F7F5D mov eax, [esp+0x0C]
        c.edx = 0u;  // 001F7F61 xor edx, edx
        Div(c, c.ecx, 0x001F7F63);  // 001F7F63 div ecx
        c.ebx = c.eax;  // 001F7F65 mov ebx, eax
        c.eax = R32(c.esp + 0x8u);  // 001F7F67 mov eax, [esp+0x08]
        Div(c, c.ecx, 0x001F7F6B);  // 001F7F6B div ecx
        c.esi = c.eax;  // 001F7F6D mov esi, eax
        c.eax = c.ebx;  // 001F7F6F mov eax, ebx
        { const uint64_t p = uint64_t(c.eax) * R32(c.esp + 0x10u); c.eax = uint32_t(p); c.edx = uint32_t(p >> 32); }  // 001F7F71 mul [esp+0x10]
        c.ecx = c.eax;  // 001F7F75 mov ecx, eax
        c.eax = c.esi;  // 001F7F77 mov eax, esi
        { const uint64_t p = uint64_t(c.eax) * R32(c.esp + 0x10u); c.eax = uint32_t(p); c.edx = uint32_t(p >> 32); }  // 001F7F79 mul [esp+0x10]
        c.edx = c.edx + c.ecx;  // 001F7F7D add edx, ecx
        goto loc_001F7FC8;  // 001F7F7F jmp 0x001F7FC8
    }
    c.ecx = c.eax;  // 001F7F81 mov ecx, eax
    c.ebx = R32(c.esp + 0x10u);  // 001F7F83 mov ebx, [esp+0x10]
    c.edx = R32(c.esp + 0xCu);  // 001F7F87 mov edx, [esp+0x0C]
    c.eax = R32(c.esp + 0x8u);  // 001F7F8B mov eax, [esp+0x08]
    do {
        Shr64(c.ecx, c.ebx);  // 001F7F8F shr ecx, 0x01 / 001F7F91 rcr ebx, 0x01
        Shr64(c.edx, c.eax);  // 001F7F93 shr edx, 0x01 / 001F7F95 rcr eax, 0x01
    } while (c.ecx != 0);  // 001F7F97 or ecx, ecx / 001F7F99 jnz 0x001F7F8F
    Div(c, c.ebx, 0x001F7F9B);  // 001F7F9B div ebx
    c.esi = c.eax;  // 001F7F9D mov esi, eax
    { const uint64_t p = uint64_t(c.eax) * R32(c.esp + 0x14u); c.eax = uint32_t(p); c.edx = uint32_t(p >> 32); }  // 001F7F9F mul [esp+0x14]
    c.ecx = c.eax;  // 001F7FA3 mov ecx, eax
    c.eax = R32(c.esp + 0x10u);  // 001F7FA5 mov eax, [esp+0x10]
    { const uint64_t p = uint64_t(c.eax) * c.esi; c.eax = uint32_t(p); c.edx = uint32_t(p >> 32); }  // 001F7FA9 mul esi
    s = c.edx + c.ecx;  // 001F7FAB add edx, ecx
    cy = s < c.edx;
    c.edx = s;
    if (cy) goto loc_001F7FBD;  // 001F7FAD jb 0x001F7FBD
    if (c.edx > R32(c.esp + 0xCu)) goto loc_001F7FBD;  // 001F7FAF cmp edx, [esp+0x0C] / 001F7FB3 jnbe 0x001F7FBD
    if (c.edx < R32(c.esp + 0xCu)) goto loc_001F7FC6;  // 001F7FB5 jb 0x001F7FC6
    if (c.eax <= R32(c.esp + 0x8u)) goto loc_001F7FC6;  // 001F7FB7 cmp eax, [esp+0x08] / 001F7FBB jbe 0x001F7FC6
loc_001F7FBD:
    c.esi = c.esi - 1u;  // 001F7FBD dec esi
    b = R32(c.esp + 0x10u);
    cf = c.eax < b;
    c.eax = c.eax - b;  // 001F7FBE sub eax, [esp+0x10]
    c.edx = c.edx - R32(c.esp + 0x14u) - cf;  // 001F7FC2 sbb edx, [esp+0x14]
loc_001F7FC6:
    c.ebx = 0u;  // 001F7FC6 xor ebx, ebx
loc_001F7FC8:
    b = R32(c.esp + 0x8u);
    cf = c.eax < b;
    c.eax = c.eax - b;  // 001F7FC8 sub eax, [esp+0x08]
    c.edx = c.edx - R32(c.esp + 0xCu) - cf;  // 001F7FCC sbb edx, [esp+0x0C]
    c.edx = 0u - c.edx;  // 001F7FD0 neg edx
    cf = c.eax != 0u;
    c.eax = 0u - c.eax;  // 001F7FD2 neg eax
    c.edx = c.edx - cf;  // 001F7FD4 sbb edx, 0x00
    c.ecx = c.edx;  // 001F7FD7 mov ecx, edx
    c.edx = c.ebx;  // 001F7FD9 mov edx, ebx
    c.ebx = c.ecx;  // 001F7FDB mov ebx, ecx
    c.ecx = c.eax;  // 001F7FDD mov ecx, eax
    c.eax = c.esi;  // 001F7FDF mov eax, esi
    c.esi = Pop(c);  // 001F7FE1 pop esi
    return Ret(c, 0x10);  // 001F7FE2 ret 0x10
}
}  // namespace
}  // namespace

using namespace decomp;

DECOMP_FUNC(001EDFB0) { Time_MsToRelative(ctx); }
DECOMP_FUNC(001EE680) { CRT_LowestSetBit(ctx); }
DECOMP_FUNC(001EEAF0) { CRT_strncmp(ctx); }
DECOMP_FUNC(001EF010) { CRT_strcspn(ctx); }
DECOMP_FUNC(001F11B0) { CRT_aulldiv(ctx); }
DECOMP_FUNC(001F1220) { CRT_allshl(ctx); }
DECOMP_FUNC(001F1580) { CRT_alldiv(ctx); }
DECOMP_FUNC(001F1730) { CRT_aullrem(ctx); }
DECOMP_FUNC(001F2470) { CRT_aullshr(ctx); }
DECOMP_FUNC(001F2590) { CRT_allshr(ctx); }
DECOMP_FUNC(001F7F50) { CRT_aulldvrm(ctx); }

// ---- from crt_small3.cpp ----
// C runtime and Xbox runtime library functions of the game's own copy (a1, third batch; the CRT here is not 16-byte
// aligned): character classes, string helpers, the float conversion internals, the vector iterators and launch data.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written instruction for instruction (each line has the instruction it comes from): every register the game's code
// sets is set the same way, pushes land where the game's do, calls are made with the game's return addresses, and the
// branches are the game's (a goto to the label of each instruction it jumps to).
namespace decomp {
namespace {
using namespace regs;

// Xapi_AnsiToWide4: four bytes of the first argument widened to 16-bit characters into the second, then a 16-bit terminator (ret 8)
void Xapi_AnsiToWide4(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 001E6F57 mov eax, [esp+0x08]
    c.ecx = R32(c.esp + 0x4u);  // 001E6F5B mov ecx, [esp+0x04]
    Push(c, 0x4u);  // 001E6F5F push 0x04
    c.edx = Pop(c);  // 001E6F61 pop edx
    Push(c, c.esi);  // 001E6F62 push esi
loc_001E6F63:
    SetLow16(c.esi, uint32_t(R8(c.ecx)));  // 001E6F63 movzx si, byte ptr [ecx]
    W16(c.eax, uint16_t((c.esi & 0xFFFF)));  // 001E6F67 mov word ptr [eax], si
    c.eax = c.eax + 1u;  // 001E6F6A inc eax
    c.eax = c.eax + 1u;  // 001E6F6B inc eax
    c.ecx = c.ecx + 1u;  // 001E6F6C inc ecx
    c.edx = c.edx - 1u;  // 001E6F6D dec edx
    if (c.edx != 0) goto loc_001E6F63;  // 001E6F6E jnz 0x001E6F63
    W16(c.eax, uint16_t(uint32_t(R16(c.eax)) & 0x0u));  // 001E6F70 and word ptr [eax], 0x00
    c.esi = Pop(c);  // 001E6F74 pop esi
    return Ret(c, 0x8);  // 001E6F75 ret 0x08
}

// Xapi_PackBytesAsWide: the 16-byte block in the second argument cleared and the four bytes of the first widened into its words +2, +6, +4 and +8, in that order (ret 8)
void Xapi_PackBytesAsWide(X86Context& c) {
    c.ecx = R32(c.esp + 0x8u);  // 001E6F78 mov ecx, [esp+0x08]
    Push(c, c.edi);  // 001E6F7C push edi
    c.eax = 0u;  // 001E6F7D xor eax, eax
    c.edi = c.ecx;  // 001E6F7F mov edi, ecx
    { int32_t d = c.df ? -4 : 4; kernel::G<uint32_t>(c.edi) = (uint32_t)c.eax; c.edi += d; }  // 001E6F81 stosd
    { int32_t d = c.df ? -4 : 4; kernel::G<uint32_t>(c.edi) = (uint32_t)c.eax; c.edi += d; }  // 001E6F82 stosd
    { int32_t d = c.df ? -4 : 4; kernel::G<uint32_t>(c.edi) = (uint32_t)c.eax; c.edi += d; }  // 001E6F83 stosd
    { int32_t d = c.df ? -4 : 4; kernel::G<uint32_t>(c.edi) = (uint32_t)c.eax; c.edi += d; }  // 001E6F84 stosd
    c.eax = R32(c.esp + 0x8u);  // 001E6F85 mov eax, [esp+0x08]
    SetLow16(c.edx, uint32_t(R8(c.eax)));  // 001E6F89 movzx dx, byte ptr [eax]
    W16(c.ecx + 0x2u, uint16_t((c.edx & 0xFFFF)));  // 001E6F8D mov word ptr [ecx+0x02], dx
    SetLow16(c.edx, uint32_t(R8(c.eax + 0x1u)));  // 001E6F91 movzx dx, byte ptr [eax+0x01]
    W16(c.ecx + 0x6u, uint16_t((c.edx & 0xFFFF)));  // 001E6F96 mov word ptr [ecx+0x06], dx
    SetLow16(c.edx, uint32_t(R8(c.eax + 0x2u)));  // 001E6F9A movzx dx, byte ptr [eax+0x02]
    W16(c.ecx + 0x4u, uint16_t((c.edx & 0xFFFF)));  // 001E6F9F mov word ptr [ecx+0x04], dx
    SetLow16(c.eax, uint32_t(R8(c.eax + 0x3u)));  // 001E6FA3 movzx ax, byte ptr [eax+0x03]
    W16(c.ecx + 0x8u, uint16_t((c.eax & 0xFFFF)));  // 001E6FA8 mov word ptr [ecx+0x08], ax
    c.edi = Pop(c);  // 001E6FAC pop edi
    return Ret(c, 0x8);  // 001E6FAD ret 0x08
}

// Xapi_ReadKernelVar3088: the word the kernel variable pointer at 0x7b3088 points to
void Xapi_ReadKernelVar3088(X86Context& c) {
    c.eax = R32(0x7B3088u);  // 001E705A mov eax, [0x007B3088]
    c.eax = R32(c.eax);  // 001E705F mov eax, [eax]
    return Ret(c);  // 001E7061 ret
}

// Xapi_SwapLastError: the word at 0x98f664 set to the argument, its old value returned (ret 4)
void Xapi_SwapLastError(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 001E7767 mov ecx, [esp+0x04]
    c.eax = R32(0x98F664u);  // 001E776B mov eax, [0x0098F664]
    W32(0x98F664u, c.ecx);  // 001E7770 mov [0x0098F664], ecx
    return Ret(c, 0x4);  // 001E7776 ret 0x04
}

// Xapi_FindDataFromDirInfo: a directory entry (first argument) copied into a find-data record (second): attributes (+0x38), the three times (+8..+0x1c), the size (+0x2c, +0x28) and the name (+0x40, length +0x3c) with its terminator, and the short name (+0x130) emptied (ret 8)
void Xapi_FindDataFromDirInfo(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 001E7941 mov eax, [esp+0x04]
    c.ecx = R32(c.eax + 0x38u);  // 001E7945 mov ecx, [eax+0x38]
    c.edx = R32(c.esp + 0x8u);  // 001E7948 mov edx, [esp+0x08]
    W32(c.edx, c.ecx);  // 001E794C mov [edx], ecx
    c.ecx = R32(c.eax + 0x8u);  // 001E794E mov ecx, [eax+0x08]
    W32(c.edx + 0x4u, c.ecx);  // 001E7951 mov [edx+0x04], ecx
    c.ecx = R32(c.eax + 0xCu);  // 001E7954 mov ecx, [eax+0x0C]
    W32(c.edx + 0x8u, c.ecx);  // 001E7957 mov [edx+0x08], ecx
    c.ecx = R32(c.eax + 0x10u);  // 001E795A mov ecx, [eax+0x10]
    W32(c.edx + 0xCu, c.ecx);  // 001E795D mov [edx+0x0C], ecx
    c.ecx = R32(c.eax + 0x14u);  // 001E7960 mov ecx, [eax+0x14]
    W32(c.edx + 0x10u, c.ecx);  // 001E7963 mov [edx+0x10], ecx
    c.ecx = R32(c.eax + 0x18u);  // 001E7966 mov ecx, [eax+0x18]
    W32(c.edx + 0x14u, c.ecx);  // 001E7969 mov [edx+0x14], ecx
    c.ecx = R32(c.eax + 0x1Cu);  // 001E796C mov ecx, [eax+0x1C]
    W32(c.edx + 0x18u, c.ecx);  // 001E796F mov [edx+0x18], ecx
    c.ecx = R32(c.eax + 0x2Cu);  // 001E7972 mov ecx, [eax+0x2C]
    W32(c.edx + 0x1Cu, c.ecx);  // 001E7975 mov [edx+0x1C], ecx
    c.ecx = R32(c.eax + 0x28u);  // 001E7978 mov ecx, [eax+0x28]
    W32(c.edx + 0x20u, c.ecx);  // 001E797B mov [edx+0x20], ecx
    c.ecx = R32(c.eax + 0x3Cu);  // 001E797E mov ecx, [eax+0x3C]
    Push(c, c.ebx);  // 001E7981 push ebx
    Push(c, c.esi);  // 001E7982 push esi
    c.ebx = c.ecx;  // 001E7983 mov ebx, ecx
    Push(c, c.edi);  // 001E7985 push edi
    c.ecx = c.ecx >> 2u;  // 001E7986 shr ecx, 0x02
    c.esi = c.eax + 0x40u;  // 001E7989 lea esi, [eax+0x40]
    c.edi = c.edx + 0x2Cu;  // 001E798C lea edi, [edx+0x2C]
    x86_rep_movs(c, kernel::g_base, 4);  // 001E798F rep movsd
    c.ecx = c.ebx;  // 001E7991 mov ecx, ebx
    c.ecx = c.ecx & 0x3u;  // 001E7993 and ecx, 0x03
    x86_rep_movs(c, kernel::g_base, 1);  // 001E7996 rep movsb
    c.eax = R32(c.eax + 0x3Cu);  // 001E7998 mov eax, [eax+0x3C]
    c.edi = Pop(c);  // 001E799B pop edi
    c.esi = Pop(c);  // 001E799C pop esi
    W8(c.eax + c.edx * 1 + 0x2Cu, uint8_t(0x0u));  // 001E799D mov byte ptr [eax+edx*1+0x2C], 0x00
    W8(c.edx + 0x130u, uint8_t(0x0u));  // 001E79A2 mov byte ptr [edx+0x130], 0x00
    c.ebx = Pop(c);  // 001E79A9 pop ebx
    return Ret(c, 0x8);  // 001E79AA ret 0x08
}

// HexDigitChar: the hex digit character of a value 0..15: '0'+v up to 9, 'A'+v-10 above (ret 4)
void HexDigitChar(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 001E8B6E mov eax, [esp+0x04]
    if (int32_t(c.eax) <= int32_t(0x9u)) {  // 001E8B75 jnle 0x001E8B7C
        c.eax = c.eax + 0x30u;  // 001E8B77 add eax, 0x30
        goto loc_001E8B7F;  // 001E8B7A jmp 0x001E8B7F
    }
    c.eax = c.eax + 0x37u;  // 001E8B7C add eax, 0x37
loc_001E8B7F:
    return Ret(c, 0x4);  // 001E8B7F ret 0x04
}

// Xapi_Get98F660: the word at 0x98f660
void Xapi_Get98F660(X86Context& c) {
    c.eax = R32(0x98F660u);  // 001EA25B mov eax, [0x0098F660]
    return Ret(c);  // 001EA260 ret
}

// Xapi_GetLaunchInfo: the launch data (the kernel's page at [0x7b311c]): its type (+0) into the second argument (-1 without one), and when its +0x214 bit 1 is set the title data (+0x218, its address into the first argument, eax 1); its 0xc00 bytes from +0x400 copied to the third argument when there is a type (ret 0xc)
void Xapi_GetLaunchInfo(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 001EA4EA push ebp
    c.ebp = c.esp;  // 001EA4EB mov ebp, esp
    c.edx = R32(c.ebp + 0xCu);  // 001EA4ED mov edx, [ebp+0x0C]
    W32(c.edx, R32(c.edx) | 0xFFFFFFFFu);  // 001EA4F0 or dword ptr [edx], 0xFFFFFFFF
    Push(c, c.esi);  // 001EA4F3 push esi
    c.esi = R32(c.ebp + 0x8u);  // 001EA4F4 mov esi, [ebp+0x08]
    c.eax = 0u;  // 001EA4F7 xor eax, eax
    W32(c.esi, c.eax);  // 001EA4F9 mov [esi], eax
    c.ecx = R32(0x7B311Cu);  // 001EA4FB mov ecx, [0x007B311C]
    ua = c.ecx; ub = c.eax;
    Push(c, c.edi);  // 001EA503 push edi
    if (ua == ub) goto loc_001EA530;  // 001EA504 jz 0x001EA530
    c.ecx = R32(c.ecx);  // 001EA506 mov ecx, [ecx]
    if (c.ecx == c.eax) goto loc_001EA530;  // 001EA50A jz 0x001EA530
    c.edi = c.ecx;  // 001EA50C mov edi, ecx
    c.ecx = c.edi + 0x214u;  // 001EA50E lea ecx, [edi+0x214]
    if ((uint32_t(R8(c.ecx)) & 0x1u) != 0) {  // 001EA517 jz 0x001EA52A
        c.ecx = c.ecx + 0x4u;  // 001EA519 add ecx, 0x04
        c.eax = R32(c.ecx);  // 001EA51C mov eax, [ecx]
        W32(c.edx, c.eax);  // 001EA51E mov [edx], eax
        c.ecx = c.ecx + 0x4u;  // 001EA520 add ecx, 0x04
        c.eax = 0u;  // 001EA523 xor eax, eax
        W32(c.esi, c.ecx);  // 001EA525 mov [esi], ecx
        c.eax = c.eax + 1u;  // 001EA527 inc eax
        goto loc_001EA533;  // 001EA528 jmp 0x001EA533
    }
    c.ecx = R32(c.edi);  // 001EA52A mov ecx, [edi]
    W32(c.edx, c.ecx);  // 001EA52C mov [edx], ecx
    goto loc_001EA533;  // 001EA52E jmp 0x001EA533
loc_001EA530:
    c.edi = R32(c.ebp + 0xCu);  // 001EA530 mov edi, [ebp+0x0C]
loc_001EA533:
    if (R32(c.edx) != 0xFFFFFFFFu) {  // 001EA536 jz 0x001EA548
        c.esi = c.edi + 0x400u;  // 001EA538 lea esi, [edi+0x400]
        c.edi = R32(c.ebp + 0x10u);  // 001EA53E mov edi, [ebp+0x10]
        c.ecx = 0x300u;  // 001EA541 mov ecx, 0x300
        x86_rep_movs(c, kernel::g_base, 4);  // 001EA546 rep movsd
    }
    c.edi = Pop(c);  // 001EA548 pop edi
    c.esi = Pop(c);  // 001EA549 pop esi
    c.ebp = Pop(c);  // 001EA54A pop ebp
    return Ret(c, 0xC);  // 001EA54B ret 0x0C
}

// Xapi_CompareNames: two names compared through 0x1ee4f6 (case blind, -1 length); when that says neither equal nor ordered (0), by 0x1f1443 when the third argument asks for it, else 1 or the negated sign of the third argument; otherwise its result less 2 (ret 8)
void Xapi_CompareNames(X86Context& c) {
    Push(c, c.esi);  // 001EAB91 push esi
    c.esi = R32(c.esp + 0xCu);  // 001EAB92 mov esi, [esp+0x0C]
    Push(c, 0xFFFFFFFFu);  // 001EAB96 push 0xFFFFFFFF
    Push(c, c.esi);  // 001EAB98 push esi
    Push(c, 0xFFFFFFFFu);  // 001EAB99 push 0xFFFFFFFF
    Push(c, R32(c.esp + 0x14u));  // 001EAB9B push [esp+0x14]
    Push(c, 0x1u);  // 001EAB9F push 0x01
    CallAt(c, 0x001EE4F6, 0x001EABA6);  // 001EABA1 call 0x001EE4F6
    if (c.eax == 0) {  // 001EABA8 jnz 0x001EABCF
        if (R32(c.esp + 0x8u) != c.eax) {  // 001EABAE jz 0x001EABC7
            if (c.esi != 0) {  // 001EABB2 jz 0x001EABC2
                Push(c, c.esi);  // 001EABB4 push esi
                Push(c, R32(c.esp + 0xCu));  // 001EABB5 push [esp+0x0C]
                CallAt(c, 0x001F1443, 0x001EABBE);  // 001EABB9 call 0x001F1443
                c.ecx = Pop(c);  // 001EABBE pop ecx
                c.ecx = Pop(c);  // 001EABBF pop ecx
                goto loc_001EABD2;  // 001EABC0 jmp 0x001EABD2
            }
            c.eax = 0u;  // 001EABC2 xor eax, eax
            c.eax = c.eax + 1u;  // 001EABC4 inc eax
            goto loc_001EABD2;  // 001EABC5 jmp 0x001EABD2
        }
        c.eax = c.esi;  // 001EABC7 mov eax, esi
        c.eax = 0u - c.eax;  // 001EABC9 neg eax
        c.eax = (c.eax != 0u) ? 0xFFFFFFFFu : 0u;  // 001EABCB sbb eax, eax (the carry of 001EABC9 neg eax)
        goto loc_001EABD2;  // 001EABCD jmp 0x001EABD2
    }
    c.eax = c.eax + 0xFFFFFFFEu;  // 001EABCF add eax, 0xFFFFFFFE
loc_001EABD2:
    c.esi = Pop(c);  // 001EABD2 pop esi
    return Ret(c, 0x8);  // 001EABD3 ret 0x08
}

// Xapi_lstrcpyn: lstrcpynA under the CRT's guarded frame (0x1f1924, 0x1f195f): at most count-1 bytes copied and the copy terminated; the destination returned (ret 0xc)
void Xapi_lstrcpyn(X86Context& c) {
    Push(c, 0x10u);  // 001EABD6 push 0x10
    Push(c, 0x827298u);  // 001EABD8 push 0x827298
    CallAt(c, 0x001F1924, 0x001EABE2);  // 001EABDD call 0x001F1924
    c.ebx = 0u;  // 001EABE2 xor ebx, ebx
    W32(c.ebp - 0x4u, c.ebx);  // 001EABE4 mov [ebp-0x04], ebx
    c.ecx = R32(c.ebp + 0xCu);  // 001EABE7 mov ecx, [ebp+0x0C]
    W32(c.ebp - 0x20u, c.ecx);  // 001EABEA mov [ebp-0x20], ecx
    c.eax = R32(c.ebp + 0x8u);  // 001EABED mov eax, [ebp+0x08]
    W32(c.ebp - 0x1Cu, c.eax);  // 001EABF0 mov [ebp-0x1C], eax
    if (R32(c.ebp + 0x10u) == c.ebx) goto loc_001EAC1D;  // 001EABF6 jz 0x001EAC1D
loc_001EABF8:
    if (R32(c.ebp + 0x10u) != c.ebx) {  // 001EABFB jz 0x001EAC17
        SetLow8(c.edx, uint32_t(R8(c.ecx)));  // 001EABFD mov dl, byte ptr [ecx]
        if ((c.edx & 0xFF) != (c.ebx & 0xFF)) {  // 001EAC01 jz 0x001EAC12
            W8(c.eax, uint8_t((c.edx & 0xFF)));  // 001EAC03 mov byte ptr [eax], dl
            c.eax = c.eax + 1u;  // 001EAC05 inc eax
            W32(c.ebp - 0x1Cu, c.eax);  // 001EAC06 mov [ebp-0x1C], eax
            c.ecx = c.ecx + 1u;  // 001EAC09 inc ecx
            W32(c.ebp - 0x20u, c.ecx);  // 001EAC0A mov [ebp-0x20], ecx
            W32(c.ebp + 0x10u, R32(c.ebp + 0x10u) - 1u);  // 001EAC0D dec [ebp+0x10]
            goto loc_001EABF8;  // 001EAC10 jmp 0x001EABF8
        }
        if (R32(c.ebp + 0x10u) != c.ebx) goto loc_001EAC1B;  // 001EAC15 jnz 0x001EAC1B
    }
    c.eax = c.eax - 1u;  // 001EAC17 dec eax
    W32(c.ebp - 0x1Cu, c.eax);  // 001EAC18 mov [ebp-0x1C], eax
loc_001EAC1B:
    W8(c.eax, uint8_t((c.ebx & 0xFF)));  // 001EAC1B mov byte ptr [eax], bl
loc_001EAC1D:
    W32(c.ebp - 0x4u, R32(c.ebp - 0x4u) | 0xFFFFFFFFu);  // 001EAC1D or dword ptr [ebp-0x04], 0xFFFFFFFF
    c.eax = R32(c.ebp + 0x8u);  // 001EAC21 mov eax, [ebp+0x08]
    goto loc_001EAC33;  // 001EAC24 jmp 0x001EAC33
loc_001EAC33:
    CallAt(c, 0x001F195F, 0x001EAC38);  // 001EAC33 call 0x001F195F
    return Ret(c, 0xC);  // 001EAC38 ret 0x0C
}

// CRT_atol: atol: white space skipped (0x1f327d), an optional sign, then decimal digits accumulated
void CRT_atol(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 001EEB29 push esi
    c.esi = R32(c.esp + 0x8u);  // 001EEB2A mov esi, [esp+0x08]
    goto loc_001EEB31;  // 001EEB2E jmp 0x001EEB31
loc_001EEB30:
    c.esi = c.esi + 1u;  // 001EEB30 inc esi
loc_001EEB31:
    c.eax = uint32_t(R8(c.esi));  // 001EEB31 movzx eax, byte ptr [esi]
    Push(c, c.eax);  // 001EEB34 push eax
    CallAt(c, 0x001F327D, 0x001EEB3A);  // 001EEB35 call 0x001F327D
    ua = c.eax;
    c.ecx = Pop(c);  // 001EEB3C pop ecx
    if (ua != 0) goto loc_001EEB30;  // 001EEB3D jnz 0x001EEB30
    c.ecx = uint32_t(R8(c.esi));  // 001EEB3F movzx ecx, byte ptr [esi]
    c.esi = c.esi + 1u;  // 001EEB42 inc esi
    ua = c.ecx; ub = 0x2Du;
    c.edx = c.ecx;  // 001EEB46 mov edx, ecx
    if (ua != ub) {  // 001EEB48 jz 0x001EEB4F
        if (c.ecx != 0x2Bu) goto loc_001EEB53;  // 001EEB4D jnz 0x001EEB53
    }
    c.ecx = uint32_t(R8(c.esi));  // 001EEB4F movzx ecx, byte ptr [esi]
    c.esi = c.esi + 1u;  // 001EEB52 inc esi
loc_001EEB53:
    c.eax = 0u;  // 001EEB53 xor eax, eax
loc_001EEB55:
    if (int32_t(c.ecx) < int32_t(0x30u)) goto loc_001EEB64;  // 001EEB58 jl 0x001EEB64
    if (int32_t(c.ecx) > int32_t(0x39u)) goto loc_001EEB64;  // 001EEB5D jnle 0x001EEB64
    c.ecx = c.ecx - 0x30u;  // 001EEB5F sub ecx, 0x30
    goto loc_001EEB67;  // 001EEB62 jmp 0x001EEB67
loc_001EEB64:
    c.ecx = c.ecx | 0xFFFFFFFFu;  // 001EEB64 or ecx, 0xFFFFFFFF
loc_001EEB67:
    if (c.ecx != 0xFFFFFFFFu) {  // 001EEB6A jz 0x001EEB78
        c.eax = c.eax + c.eax * 4;  // 001EEB6C lea eax, [eax+eax*4]
        c.eax = c.ecx + c.eax * 2;  // 001EEB6F lea eax, [ecx+eax*2]
        c.ecx = uint32_t(R8(c.esi));  // 001EEB72 movzx ecx, byte ptr [esi]
        c.esi = c.esi + 1u;  // 001EEB75 inc esi
        goto loc_001EEB55;  // 001EEB76 jmp 0x001EEB55
    }
    ua = c.edx; ub = 0x2Du;
    c.esi = Pop(c);  // 001EEB7B pop esi
    if (ua == ub) {  // 001EEB7C jnz 0x001EEB80
        c.eax = 0u - c.eax;  // 001EEB7E neg eax
    }
    return Ret(c);  // 001EEB80 ret
}

// CRT_tolower_C: tolower in the C locale: +0x20 for an upper case letter (through 0x1f3306 under a multi-byte locale, else bit 1 of the table at 0x8d1650)
void CRT_tolower_C(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    ua = R32(0x8D1658u); ub = 0x1u;
    Push(c, c.esi);  // 001EED4F push esi
    c.esi = R32(c.esp + 0x8u);  // 001EED50 mov esi, [esp+0x08]
    if (int32_t(ua) > int32_t(ub)) {  // 001EED54 jle 0x001EED62
        Push(c, 0x1u);  // 001EED56 push 0x01
        Push(c, c.esi);  // 001EED58 push esi
        CallAt(c, 0x001F3306, 0x001EED5E);  // 001EED59 call 0x001F3306
        c.ecx = Pop(c);  // 001EED5E pop ecx
        c.ecx = Pop(c);  // 001EED5F pop ecx
        goto loc_001EED6E;  // 001EED60 jmp 0x001EED6E
    }
    c.eax = R32(0x8D1650u);  // 001EED62 mov eax, [0x008D1650]
    c.eax = uint32_t(R8(c.eax + c.esi * 2));  // 001EED67 movzx eax, byte ptr [eax+esi*2]
    c.eax = c.eax & 0x1u;  // 001EED6B and eax, 0x01
loc_001EED6E:
    ua = c.eax;
    c.eax = c.esi + 0x20u;  // 001EED70 lea eax, [esi+0x20]
    if (ua == 0) {  // 001EED73 jnz 0x001EED77
        c.eax = c.esi;  // 001EED75 mov eax, esi
    }
    c.esi = Pop(c);  // 001EED77 pop esi
    return Ret(c);  // 001EED78 ret
}

// CRT_isalpha: isalpha: the alpha bits 0x103 of the character's entry (through 0x1f3306 under a multi-byte locale, else the table at 0x8d1650)
void CRT_isalpha(X86Context& c) {
    if (int32_t(R32(0x8D1658u)) > int32_t(0x1u)) {  // 001EEF50 jle 0x001EEF63
        Push(c, 0x103u);  // 001EEF52 push 0x103
        Push(c, R32(c.esp + 0x8u));  // 001EEF57 push [esp+0x08]
        CallAt(c, 0x001F3306, 0x001EEF60);  // 001EEF5B call 0x001F3306
        c.ecx = Pop(c);  // 001EEF60 pop ecx
        c.ecx = Pop(c);  // 001EEF61 pop ecx
        return Ret(c);  // 001EEF62 ret
    }
    c.eax = R32(c.esp + 0x4u);  // 001EEF63 mov eax, [esp+0x04]
    c.ecx = R32(0x8D1650u);  // 001EEF67 mov ecx, [0x008D1650]
    c.eax = uint32_t(R16(c.ecx + c.eax * 2));  // 001EEF6D movzx eax, word ptr [ecx+eax*2]
    c.eax = c.eax & 0x103u;  // 001EEF71 and eax, 0x103
    return Ret(c);  // 001EEF76 ret
}

// CRT_isdigit: isdigit: the digit bit 4 of the character's entry (through 0x1f3306 under a multi-byte locale, else the table at 0x8d1650)
void CRT_isdigit(X86Context& c) {
    if (int32_t(R32(0x8D1658u)) > int32_t(0x1u)) {  // 001EEF7E jle 0x001EEF8E
        Push(c, 0x4u);  // 001EEF80 push 0x04
        Push(c, R32(c.esp + 0x8u));  // 001EEF82 push [esp+0x08]
        CallAt(c, 0x001F3306, 0x001EEF8B);  // 001EEF86 call 0x001F3306
        c.ecx = Pop(c);  // 001EEF8B pop ecx
        c.ecx = Pop(c);  // 001EEF8C pop ecx
        return Ret(c);  // 001EEF8D ret
    }
    c.eax = R32(c.esp + 0x4u);  // 001EEF8E mov eax, [esp+0x04]
    c.ecx = R32(0x8D1650u);  // 001EEF92 mov ecx, [0x008D1650]
    c.eax = uint32_t(R8(c.ecx + c.eax * 2));  // 001EEF98 movzx eax, byte ptr [ecx+eax*2]
    c.eax = c.eax & 0x4u;  // 001EEF9C and eax, 0x04
    return Ret(c);  // 001EEF9F ret
}

// CRT_isalnum: isalnum: the bits 0x107 of the character's entry (through 0x1f3306 under a multi-byte locale, else the table at 0x8d1650)
void CRT_isalnum(X86Context& c) {
    if (int32_t(R32(0x8D1658u)) > int32_t(0x1u)) {  // 001EEFD0 jle 0x001EEFE3
        Push(c, 0x107u);  // 001EEFD2 push 0x107
        Push(c, R32(c.esp + 0x8u));  // 001EEFD7 push [esp+0x08]
        CallAt(c, 0x001F3306, 0x001EEFE0);  // 001EEFDB call 0x001F3306
        c.ecx = Pop(c);  // 001EEFE0 pop ecx
        c.ecx = Pop(c);  // 001EEFE1 pop ecx
        return Ret(c);  // 001EEFE2 ret
    }
    c.eax = R32(c.esp + 0x4u);  // 001EEFE3 mov eax, [esp+0x04]
    c.ecx = R32(0x8D1650u);  // 001EEFE7 mov ecx, [0x008D1650]
    c.eax = uint32_t(R16(c.ecx + c.eax * 2));  // 001EEFED movzx eax, word ptr [ecx+eax*2]
    c.eax = c.eax & 0x107u;  // 001EEFF1 and eax, 0x107
    return Ret(c);  // 001EEFF6 ret
}

// CRT_atof: atof: white space skipped (bit 8 of the character's entry), the string's length taken and the rest converted by 0x1f3553, its double (+0x10) returned on the x87 stack
void CRT_atof(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 001EF056 push ebp
    c.ebp = c.esp;  // 001EF057 mov ebp, esp
    c.esp = c.esp - 0x18u;  // 001EF059 sub esp, 0x18
    Push(c, c.esi);  // 001EF05C push esi
    c.esi = R32(c.ebp + 0x8u);  // 001EF05D mov esi, [ebp+0x08]
loc_001EF060:
    ua = R32(0x8D1658u); ub = 0x1u;
    c.eax = uint32_t(R8(c.esi));  // 001EF067 movzx eax, byte ptr [esi]
    if (int32_t(ua) > int32_t(ub)) {  // 001EF06A jle 0x001EF078
        Push(c, 0x8u);  // 001EF06C push 0x08
        Push(c, c.eax);  // 001EF06E push eax
        CallAt(c, 0x001F3306, 0x001EF074);  // 001EF06F call 0x001F3306
        c.ecx = Pop(c);  // 001EF074 pop ecx
        c.ecx = Pop(c);  // 001EF075 pop ecx
        goto loc_001EF085;  // 001EF076 jmp 0x001EF085
    }
    c.ecx = R32(0x8D1650u);  // 001EF078 mov ecx, [0x008D1650]
    c.eax = uint32_t(R8(c.ecx + c.eax * 2));  // 001EF07E movzx eax, byte ptr [ecx+eax*2]
    c.eax = c.eax & 0x8u;  // 001EF082 and eax, 0x08
loc_001EF085:
    if (c.eax != 0) {  // 001EF087 jz 0x001EF08C
        c.esi = c.esi + 1u;  // 001EF089 inc esi
        goto loc_001EF060;  // 001EF08A jmp 0x001EF060
    }
    c.eax = c.esi;  // 001EF08C mov eax, esi
    c.edx = c.eax + 0x1u;  // 001EF08E lea edx, [eax+0x01]
loc_001EF091:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 001EF091 mov cl, byte ptr [eax]
    c.eax = c.eax + 1u;  // 001EF093 inc eax
    if ((c.ecx & 0xFF) != 0) goto loc_001EF091;  // 001EF096 jnz 0x001EF091
    Push(c, 0x0u);  // 001EF098 push 0x00
    c.eax = c.eax - c.edx;  // 001EF09A sub eax, edx
    Push(c, 0x0u);  // 001EF09C push 0x00
    Push(c, c.eax);  // 001EF09E push eax
    c.eax = c.ebp - 0x18u;  // 001EF09F lea eax, [ebp-0x18]
    Push(c, c.esi);  // 001EF0A2 push esi
    Push(c, c.eax);  // 001EF0A3 push eax
    CallAt(c, 0x001F3553, 0x001EF0A9);  // 001EF0A4 call 0x001F3553
    { uint32_t ea = (uint32_t)(c.eax + 0x10u); x87_push(c, kernel::G<double>(ea)); }  // 001EF0A9 fld [eax+0x10]
    c.esp = c.esp + 0x14u;  // 001EF0AC add esp, 0x14
    c.esi = Pop(c);  // 001EF0AF pop esi
    c.esp = c.ebp; c.ebp = Pop(c);  // 001EF0B0 leave
    return Ret(c);  // 001EF0B1 ret
}

// CRT_ControlToAbstract: the x87 control word in ebx turned into the CRT's abstract control bits (exception masks 0x10..1 and 0x80000, rounding 0x100..0x300, precision 0x10000/0x20000, infinity 0x40000)
void CRT_ControlToAbstract(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = 0u;  // 001F08EE xor eax, eax
    if (((c.ebx & 0xFF) & 0x1u) != 0) {  // 001F08F3 jz 0x001F08F8
        Push(c, 0x10u);  // 001F08F5 push 0x10
        c.eax = Pop(c);  // 001F08F7 pop eax
    }
    if (((c.ebx & 0xFF) & 0x4u) != 0) {  // 001F08FB jz 0x001F0900
        c.eax = c.eax | 0x8u;  // 001F08FD or eax, 0x08
    }
    if (((c.ebx & 0xFF) & 0x8u) != 0) {  // 001F0903 jz 0x001F0908
        c.eax = c.eax | 0x4u;  // 001F0905 or eax, 0x04
    }
    if (((c.ebx & 0xFF) & 0x10u) != 0) {  // 001F090B jz 0x001F0910
        c.eax = c.eax | 0x2u;  // 001F090D or eax, 0x02
    }
    if (((c.ebx & 0xFF) & 0x20u) != 0) {  // 001F0913 jz 0x001F0918
        c.eax = c.eax | 0x1u;  // 001F0915 or eax, 0x01
    }
    if (((c.ebx & 0xFF) & 0x2u) != 0) {  // 001F091B jz 0x001F0922
        c.eax = c.eax | 0x80000u;  // 001F091D or eax, 0x80000
    }
    Push(c, c.ebp);  // 001F0922 push ebp
    c.edx = (c.ebx & 0xFFFF);  // 001F0923 movzx edx, bx
    Push(c, c.esi);  // 001F0926 push esi
    c.ecx = c.edx;  // 001F0927 mov ecx, edx
    c.esi = 0xC00u;  // 001F0929 mov esi, 0xC00
    c.ecx = c.ecx & c.esi;  // 001F092E and ecx, esi
    ua = c.ecx;
    Push(c, c.edi);  // 001F0930 push edi
    c.edi = 0x300u;  // 001F0931 mov edi, 0x300
    c.ebp = 0x200u;  // 001F0936 mov ebp, 0x200
    if (ua == 0) goto loc_001F095E;  // 001F093B jz 0x001F095E
    if (c.ecx != 0x400u) {  // 001F0943 jz 0x001F0959
        if (c.ecx != 0x800u) {  // 001F094B jz 0x001F0955
            if (c.ecx != c.esi) goto loc_001F095E;  // 001F094F jnz 0x001F095E
            c.eax = c.eax | c.edi;  // 001F0951 or eax, edi
            goto loc_001F095E;  // 001F0953 jmp 0x001F095E
        }
        c.eax = c.eax | c.ebp;  // 001F0955 or eax, ebp
        goto loc_001F095E;  // 001F0957 jmp 0x001F095E
    }
    c.eax = c.eax | 0x100u;  // 001F0959 or eax, 0x100
loc_001F095E:
    c.edx = c.edx & c.edi;  // 001F095E and edx, edi
    if (c.edx != 0) {  // 001F0960 jz 0x001F096D
        if (c.edx != c.ebp) goto loc_001F0972;  // 001F0964 jnz 0x001F0972
        c.eax = c.eax | 0x10000u;  // 001F0966 or eax, 0x10000
        goto loc_001F0972;  // 001F096B jmp 0x001F0972
    }
    c.eax = c.eax | 0x20000u;  // 001F096D or eax, 0x20000
loc_001F0972:
    ua = ((c.ebx >> 8) & 0xFF); ub = 0x10u;
    c.edi = Pop(c);  // 001F0975 pop edi
    c.esi = Pop(c);  // 001F0976 pop esi
    c.ebp = Pop(c);  // 001F0977 pop ebp
    if ((ua & ub) != 0) {  // 001F0978 jz 0x001F097F
        c.eax = c.eax | 0x40000u;  // 001F097A or eax, 0x40000
    }
    return Ret(c);  // 001F097F ret
}

// CRT_InitFpHandlers: the CRT's floating point handler table (0x8d1988..0x8d199c) filled with its six handlers
void CRT_InitFpHandlers(X86Context& c) {
    c.eax = 0x1F6949u;  // 001F0BA8 mov eax, 0x1F6949
    W32(0x8D1988u, c.eax);  // 001F0BAD mov [0x008D1988], eax
    W32(0x8D198Cu, 0x1F65F6u);  // 001F0BB2 mov dword ptr [0x008D198C], 0x1F65F6
    W32(0x8D1990u, 0x1F665Bu);  // 001F0BBC mov dword ptr [0x008D1990], 0x1F665B
    W32(0x8D1994u, 0x1F659Eu);  // 001F0BC6 mov dword ptr [0x008D1994], 0x1F659E
    W32(0x8D1998u, 0x1F6641u);  // 001F0BD0 mov dword ptr [0x008D1998], 0x1F6641
    W32(0x8D199Cu, c.eax);  // 001F0BDA mov [0x008D199C], eax
    return Ret(c);  // 001F0BDF ret
}

// CRT_bsearch: bsearch: the key (first argument) looked for in the sorted array (base, count, size) with the compare function, halving the range; the element found or 0
void CRT_bsearch(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 001F123F push ebp
    c.ebp = c.esp;  // 001F1240 mov ebp, esp
    c.eax = R32(c.ebp + 0x10u);  // 001F1242 mov eax, [ebp+0x10]
    c.ecx = R32(c.ebp + 0xCu);  // 001F1245 mov ecx, [ebp+0x0C]
    Push(c, c.ebx);  // 001F1248 push ebx
    Push(c, c.esi);  // 001F1249 push esi
    Push(c, c.edi);  // 001F124A push edi
    c.edi = c.eax - 0x1u;  // 001F124B lea edi, [eax-0x01]
    c.edi = uint32_t(uint32_t(c.edi) * uint32_t(R32(c.ebp + 0x14u)));  // 001F124E imul edi, [ebp+0x14]
    c.edi = c.edi + c.ecx;  // 001F1252 add edi, ecx
    ua = c.ecx; ub = c.edi;
    W32(c.ebp + 0xCu, c.ecx);  // 001F1256 mov [ebp+0x0C], ecx
    if (ua > ub) goto loc_001F12A6;  // 001F1259 jnbe 0x001F12A6
loc_001F125B:
    c.ebx = c.eax;  // 001F125B mov ebx, eax
    c.ebx = c.ebx >> 1u;  // 001F125D shr ebx, 0x01
    if (c.ebx == 0) goto loc_001F12B1;  // 001F125F jz 0x001F12B1
    W32(c.ebp + 0x10u, c.eax);  // 001F1261 mov [ebp+0x10], eax
    W32(c.ebp + 0x10u, R32(c.ebp + 0x10u) & 0x1u);  // 001F1264 and dword ptr [ebp+0x10], 0x01
    ua = R32(c.ebp + 0x10u);
    c.eax = c.ebx;  // 001F1268 mov eax, ebx
    if (ua == 0) {  // 001F126A jnz 0x001F126F
        c.eax = c.ebx - 0x1u;  // 001F126C lea eax, [ebx-0x01]
    }
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(R32(c.ebp + 0x14u)));  // 001F126F imul eax, [ebp+0x14]
    c.eax = c.eax + R32(c.ebp + 0xCu);  // 001F1273 add eax, [ebp+0x0C]
    c.esi = c.eax;  // 001F1276 mov esi, eax
    Push(c, c.esi);  // 001F1278 push esi
    Push(c, R32(c.ebp + 0x8u));  // 001F1279 push [ebp+0x08]
    CallAt(c, R32(c.ebp + 0x18u), 0x001F127F);  // 001F127C call [ebp+0x18]
    ua = c.eax;
    c.ecx = Pop(c);  // 001F1281 pop ecx
    c.ecx = Pop(c);  // 001F1282 pop ecx
    if (ua == 0) goto loc_001F12AD;  // 001F1283 jz 0x001F12AD
    if (int32_t(ua) < 0) {  // 001F1285 jnl 0x001F1297
        c.esi = c.esi - R32(c.ebp + 0x14u);  // 001F1287 sub esi, [ebp+0x14]
        ua = R32(c.ebp + 0x10u); ub = 0x0u;
        c.edi = c.esi;  // 001F128E mov edi, esi
        if (ua != ub) goto loc_001F129F;  // 001F1290 jnz 0x001F129F
        c.eax = c.ebx - 0x1u;  // 001F1292 lea eax, [ebx-0x01]
        goto loc_001F12A1;  // 001F1295 jmp 0x001F12A1
    }
    c.eax = R32(c.ebp + 0x14u);  // 001F1297 mov eax, [ebp+0x14]
    c.esi = c.esi + c.eax;  // 001F129A add esi, eax
    W32(c.ebp + 0xCu, c.esi);  // 001F129C mov [ebp+0x0C], esi
loc_001F129F:
    c.eax = c.ebx;  // 001F129F mov eax, ebx
loc_001F12A1:
    if (R32(c.ebp + 0xCu) <= c.edi) goto loc_001F125B;  // 001F12A4 jbe 0x001F125B
loc_001F12A6:
    c.eax = 0u;  // 001F12A6 xor eax, eax
loc_001F12A8:
    c.edi = Pop(c);  // 001F12A8 pop edi
    c.esi = Pop(c);  // 001F12A9 pop esi
    c.ebx = Pop(c);  // 001F12AA pop ebx
    c.ebp = Pop(c);  // 001F12AB pop ebp
    return Ret(c);  // 001F12AC ret
loc_001F12AD:
    c.eax = c.esi;  // 001F12AD mov eax, esi
    goto loc_001F12A8;  // 001F12AF jmp 0x001F12A8
loc_001F12B1:
    if (c.eax == 0) goto loc_001F12A6;  // 001F12B3 jz 0x001F12A6
    Push(c, R32(c.ebp + 0xCu));  // 001F12B5 push [ebp+0x0C]
    Push(c, R32(c.ebp + 0x8u));  // 001F12B8 push [ebp+0x08]
    CallAt(c, R32(c.ebp + 0x18u), 0x001F12BE);  // 001F12BB call [ebp+0x18]
    c.eax = 0u - c.eax;  // 001F12BE neg eax
    c.eax = (c.eax != 0u) ? 0xFFFFFFFFu : 0u;  // 001F12C0 sbb eax, eax (the carry of 001F12BE neg eax)
    c.ecx = Pop(c);  // 001F12C2 pop ecx
    c.eax = ~c.eax;  // 001F12C3 not eax
    c.eax = c.eax & R32(c.ebp + 0xCu);  // 001F12C5 and eax, [ebp+0x0C]
    c.ecx = Pop(c);  // 001F12C8 pop ecx
    goto loc_001F12A8;  // 001F12C9 jmp 0x001F12A8
}

// CRT_wcslen: wcslen: the count of 16-bit characters before the terminator
void CRT_wcslen(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 001F1343 mov eax, [esp+0x04]
loc_001F1347:
    SetLow16(c.ecx, uint32_t(R16(c.eax)));  // 001F1347 mov cx, word ptr [eax]
    c.eax = c.eax + 1u;  // 001F134A inc eax
    c.eax = c.eax + 1u;  // 001F134B inc eax
    if ((c.ecx & 0xFFFF) != 0) goto loc_001F1347;  // 001F134F jnz 0x001F1347
    c.eax = c.eax - R32(c.esp + 0x4u);  // 001F1351 sub eax, [esp+0x04]
    c.eax = uint32_t(int32_t(c.eax) >> 1u);  // 001F1355 sar eax, 0x01
    c.eax = c.eax - 1u;  // 001F1357 dec eax
    return Ret(c);  // 001F1358 ret
}

// CRT_SetUnwindRecord: the global unwind record at 0x8d1634: +8 ecx, +4 eax, +0xc ebp (ret 4)
void CRT_SetUnwindRecord(X86Context& c) {
    Push(c, c.ebx);  // 001F22E1 push ebx
    Push(c, c.ecx);  // 001F22E2 push ecx
    c.ebx = 0x8D1634u;  // 001F22E3 mov ebx, 0x8D1634
    goto loc_001F22F4;  // 001F22E8 jmp 0x001F22F4
loc_001F22F4:
    W32(c.ebx + 0x8u, c.ecx);  // 001F22F4 mov [ebx+0x08], ecx
    W32(c.ebx + 0x4u, c.eax);  // 001F22F7 mov [ebx+0x04], eax
    W32(c.ebx + 0xCu, c.ebp);  // 001F22FA mov [ebx+0x0C], ebp
    c.ecx = Pop(c);  // 001F22FD pop ecx
    c.ebx = Pop(c);  // 001F22FE pop ebx
    return Ret(c, 0x4);  // 001F22FF ret 0x04
}

// CRT_VectorDestructor: the "eh vector destructor iterator": each of the count elements (size, from the end) destroyed with the destructor given (ecx the element), under the guarded frame 0x827a40 with its unwind handler (0x1f23e1) (ret 0x10)
void CRT_VectorDestructor(X86Context& c) {
    Push(c, 0xCu);  // 001F2399 push 0x0C
    Push(c, 0x827A40u);  // 001F239B push 0x827A40
    CallAt(c, 0x001F1924, 0x001F23A5);  // 001F23A0 call 0x001F1924
    W32(c.ebp - 0x1Cu, R32(c.ebp - 0x1Cu) & 0x0u);  // 001F23A5 and dword ptr [ebp-0x1C], 0x00
    c.esi = R32(c.ebp + 0xCu);  // 001F23A9 mov esi, [ebp+0x0C]
    c.eax = c.esi;  // 001F23AC mov eax, esi
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(R32(c.ebp + 0x10u)));  // 001F23AE imul eax, [ebp+0x10]
    W32(c.ebp + 0x8u, R32(c.ebp + 0x8u) + c.eax);  // 001F23B2 add [ebp+0x08], eax
    W32(c.ebp - 0x4u, R32(c.ebp - 0x4u) & 0x0u);  // 001F23B5 and dword ptr [ebp-0x04], 0x00
loc_001F23B9:
    W32(c.ebp + 0x10u, R32(c.ebp + 0x10u) - 1u);  // 001F23B9 dec [ebp+0x10]
    if (int32_t(R32(c.ebp + 0x10u)) >= 0) {  // 001F23BC js 0x001F23C9
        W32(c.ebp + 0x8u, R32(c.ebp + 0x8u) - c.esi);  // 001F23BE sub [ebp+0x08], esi
        c.ecx = R32(c.ebp + 0x8u);  // 001F23C1 mov ecx, [ebp+0x08]
        CallAt(c, R32(c.ebp + 0x14u), 0x001F23C7);  // 001F23C4 call [ebp+0x14]
        goto loc_001F23B9;  // 001F23C7 jmp 0x001F23B9
    }
    W32(c.ebp - 0x1Cu, 0x1u);  // 001F23C9 mov dword ptr [ebp-0x1C], 0x01
    W32(c.ebp - 0x4u, R32(c.ebp - 0x4u) | 0xFFFFFFFFu);  // 001F23D0 or dword ptr [ebp-0x04], 0xFFFFFFFF
    CallAt(c, 0x001F23E1, 0x001F23D9);  // 001F23D4 call 0x001F23E1
    CallAt(c, 0x001F195F, 0x001F23DE);  // 001F23D9 call 0x001F195F
    return Ret(c, 0x10);  // 001F23DE ret 0x10
}

// CRT_VectorDestructorUnwind: the destructor iterator's unwind: when it did not finish (frame -0x1c is 0), the rest destroyed through 0x1f233b
void CRT_VectorDestructorUnwind(X86Context& c) {
    if (R32(c.ebp - 0x1Cu) == 0x0u) {  // 001F23E5 jnz 0x001F23F8
        Push(c, R32(c.ebp + 0x14u));  // 001F23E7 push [ebp+0x14]
        Push(c, R32(c.ebp + 0x10u));  // 001F23EA push [ebp+0x10]
        Push(c, R32(c.ebp + 0xCu));  // 001F23ED push [ebp+0x0C]
        Push(c, R32(c.ebp + 0x8u));  // 001F23F0 push [ebp+0x08]
        CallAt(c, 0x001F233B, 0x001F23F8);  // 001F23F3 call 0x001F233B
    }
    return Ret(c);  // 001F23F8 ret
}

// CRT_wcsstr: wcsstr: the first place the second 16-bit string occurs in the first, the first itself for an empty second, or 0
void CRT_wcsstr(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.esp + 0x8u);  // 001F248F mov ecx, [esp+0x08]
    ua = uint32_t(R16(c.ecx)); ub = 0x0u;
    c.eax = R32(c.esp + 0x4u);  // 001F2497 mov eax, [esp+0x04]
    Push(c, c.edi);  // 001F249B push edi
    c.edi = c.eax;  // 001F249C mov edi, eax
    if (ua == ub) goto loc_001F24E7;  // 001F249E jz 0x001F24E7
    c.edx = 0u;  // 001F24A0 xor edx, edx
    SetLow16(c.edx, uint32_t(R16(c.eax)));  // 001F24A2 mov dx, word ptr [eax]
    ua = (c.edx & 0xFFFF);
    Push(c, c.ebx);  // 001F24A8 push ebx
    if (ua == 0) goto loc_001F24E4;  // 001F24A9 jz 0x001F24E4
    c.eax = c.eax - c.ecx;  // 001F24AB sub eax, ecx
loc_001F24AD:
    ua = (c.edx & 0xFFFF);
    c.ecx = R32(c.esp + 0x10u);  // 001F24B0 mov ecx, [esp+0x10]
    if (ua == 0) goto loc_001F24D2;  // 001F24B4 jz 0x001F24D2
loc_001F24B6:
    SetLow16(c.edx, uint32_t(R16(c.ecx)));  // 001F24B6 mov dx, word ptr [ecx]
    if ((c.edx & 0xFFFF) == 0) goto loc_001F24E9;  // 001F24BC jz 0x001F24E9
    c.ebx = uint32_t(R16(c.eax + c.ecx * 1));  // 001F24BE movzx ebx, word ptr [eax+ecx*1]
    c.edx = (c.edx & 0xFFFF);  // 001F24C2 movzx edx, dx
    ua = c.ebx; ub = c.edx;
    c.ebx = c.ebx - c.edx;  // 001F24C5 sub ebx, edx
    if (ua != ub) goto loc_001F24D2;  // 001F24C7 jnz 0x001F24D2
    c.ecx = c.ecx + 1u;  // 001F24C9 inc ecx
    c.ecx = c.ecx + 1u;  // 001F24CA inc ecx
    if (uint32_t(R16(c.eax + c.ecx * 1)) != 0x0u) goto loc_001F24B6;  // 001F24D0 jnz 0x001F24B6
loc_001F24D2:
    if (uint32_t(R16(c.ecx)) == 0x0u) goto loc_001F24E9;  // 001F24D6 jz 0x001F24E9
    c.edi = c.edi + 1u;  // 001F24D8 inc edi
    c.edi = c.edi + 1u;  // 001F24D9 inc edi
    SetLow16(c.edx, uint32_t(R16(c.edi)));  // 001F24DA mov dx, word ptr [edi]
    c.eax = c.eax + 1u;  // 001F24DD inc eax
    c.eax = c.eax + 1u;  // 001F24DE inc eax
    if ((c.edx & 0xFFFF) != 0) goto loc_001F24AD;  // 001F24E2 jnz 0x001F24AD
loc_001F24E4:
    c.eax = 0u;  // 001F24E4 xor eax, eax
loc_001F24E6:
    c.ebx = Pop(c);  // 001F24E6 pop ebx
loc_001F24E7:
    c.edi = Pop(c);  // 001F24E7 pop edi
    return Ret(c);  // 001F24E8 ret
loc_001F24E9:
    c.eax = c.edi;  // 001F24E9 mov eax, edi
    goto loc_001F24E6;  // 001F24EB jmp 0x001F24E6
}

// CRT_VectorConstructor: the "eh vector constructor iterator": the count elements constructed in turn with the constructor given (ecx the element), under the guarded frame 0x827a60 with its unwind handler (0x1f28e7) (ret 0x14)
void CRT_VectorConstructor(X86Context& c) {
    Push(c, 0x10u);  // 001F289D push 0x10
    Push(c, 0x827A60u);  // 001F289F push 0x827A60
    CallAt(c, 0x001F1924, 0x001F28A9);  // 001F28A4 call 0x001F1924
    c.eax = 0u;  // 001F28A9 xor eax, eax
    W32(c.ebp - 0x20u, c.eax);  // 001F28AB mov [ebp-0x20], eax
    W32(c.ebp - 0x4u, c.eax);  // 001F28AE mov [ebp-0x04], eax
    W32(c.ebp - 0x1Cu, c.eax);  // 001F28B1 mov [ebp-0x1C], eax
loc_001F28B4:
    c.eax = R32(c.ebp - 0x1Cu);  // 001F28B4 mov eax, [ebp-0x1C]
    if (int32_t(c.eax) < int32_t(R32(c.ebp + 0x10u))) {  // 001F28BA jnl 0x001F28CF
        c.esi = R32(c.ebp + 0x8u);  // 001F28BC mov esi, [ebp+0x08]
        c.ecx = c.esi;  // 001F28BF mov ecx, esi
        CallAt(c, R32(c.ebp + 0x14u), 0x001F28C4);  // 001F28C1 call [ebp+0x14]
        c.esi = c.esi + R32(c.ebp + 0xCu);  // 001F28C4 add esi, [ebp+0x0C]
        W32(c.ebp + 0x8u, c.esi);  // 001F28C7 mov [ebp+0x08], esi
        W32(c.ebp - 0x1Cu, R32(c.ebp - 0x1Cu) + 1u);  // 001F28CA inc [ebp-0x1C]
        goto loc_001F28B4;  // 001F28CD jmp 0x001F28B4
    }
    W32(c.ebp - 0x20u, 0x1u);  // 001F28CF mov dword ptr [ebp-0x20], 0x01
    W32(c.ebp - 0x4u, R32(c.ebp - 0x4u) | 0xFFFFFFFFu);  // 001F28D6 or dword ptr [ebp-0x04], 0xFFFFFFFF
    CallAt(c, 0x001F28E7, 0x001F28DF);  // 001F28DA call 0x001F28E7
    CallAt(c, 0x001F195F, 0x001F28E4);  // 001F28DF call 0x001F195F
    return Ret(c, 0x14);  // 001F28E4 ret 0x14
}

// CRT_VectorConstructorUnwind: the constructor iterator's unwind: when it did not finish (frame -0x20 is 0), the elements made so far destroyed through 0x1f233b
void CRT_VectorConstructorUnwind(X86Context& c) {
    if (R32(c.ebp - 0x20u) == 0x0u) {  // 001F28EB jnz 0x001F28FE
        Push(c, R32(c.ebp + 0x18u));  // 001F28ED push [ebp+0x18]
        Push(c, R32(c.ebp - 0x1Cu));  // 001F28F0 push [ebp-0x1C]
        Push(c, R32(c.ebp + 0xCu));  // 001F28F3 push [ebp+0x0C]
        Push(c, R32(c.ebp + 0x8u));  // 001F28F6 push [ebp+0x08]
        CallAt(c, 0x001F233B, 0x001F28FE);  // 001F28F9 call 0x001F233B
    }
    return Ret(c);  // 001F28FE ret
}

// CRT_isspace_crt_small3: isspace for a character up to 0xff: bit 8 of its entry (through 0x1f3306 under a multi-byte locale, else the table at 0x8d1650); 0 above 0xff
void CRT_isspace_crt_small3(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 001F327D mov eax, [esp+0x04]
    if (c.eax > 0xFFu) {  // 001F3286 jbe 0x001F328B
        c.eax = 0u;  // 001F3288 xor eax, eax
        return Ret(c);  // 001F328A ret
    }
    if (int32_t(R32(0x8D1658u)) > int32_t(0x1u)) {  // 001F3292 jle 0x001F329F
        Push(c, 0x8u);  // 001F3294 push 0x08
        Push(c, c.eax);  // 001F3296 push eax
        CallAt(c, 0x001F3306, 0x001F329C);  // 001F3297 call 0x001F3306
        c.ecx = Pop(c);  // 001F329C pop ecx
        c.ecx = Pop(c);  // 001F329D pop ecx
        return Ret(c);  // 001F329E ret
    }
    c.ecx = R32(0x8D1650u);  // 001F329F mov ecx, [0x008D1650]
    c.eax = uint32_t(R8(c.ecx + c.eax * 2));  // 001F32A5 movzx eax, byte ptr [ecx+eax*2]
    c.eax = c.eax & 0x8u;  // 001F32A9 and eax, 0x08
    return Ret(c);  // 001F32AC ret
}

// CRT_StrToDoubleRecord: the CRT's string to double record: the string converted to 12 bytes (0x1f87f6) and to a double (0x1f8770), the result record's flags set for overflow, underflow and the end of the digits
void CRT_StrToDoubleRecord(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 001F3553 push ebp
    c.ebp = c.esp;  // 001F3554 mov ebp, esp
    c.esp = c.esp - 0x18u;  // 001F3556 sub esp, 0x18
    Push(c, c.ebx);  // 001F3559 push ebx
    Push(c, c.esi);  // 001F355A push esi
    Push(c, c.edi);  // 001F355B push edi
    c.esi = 0u;  // 001F355C xor esi, esi
    Push(c, c.esi);  // 001F355E push esi
    Push(c, c.esi);  // 001F355F push esi
    Push(c, c.esi);  // 001F3560 push esi
    Push(c, c.esi);  // 001F3561 push esi
    Push(c, R32(c.ebp + 0xCu));  // 001F3562 push [ebp+0x0C]
    c.eax = c.ebp - 0x4u;  // 001F3565 lea eax, [ebp-0x04]
    Push(c, c.eax);  // 001F3568 push eax
    c.eax = c.ebp - 0x18u;  // 001F3569 lea eax, [ebp-0x18]
    Push(c, c.eax);  // 001F356C push eax
    c.edi = 0u;  // 001F356D xor edi, edi
    CallAt(c, 0x001F87F6, 0x001F3574);  // 001F356F call 0x001F87F6
    c.ebx = c.eax;  // 001F3574 mov ebx, eax
    c.esp = c.esp + 0x1Cu;  // 001F3576 add esp, 0x1C
    if (((c.ebx & 0xFF) & 0x4u) != 0) {  // 001F357C jz 0x001F358B
        c.edi = 0x200u;  // 001F357E mov edi, 0x200
        W32(c.ebp - 0xCu, c.esi);  // 001F3583 mov [ebp-0x0C], esi
        W32(c.ebp - 0x8u, c.esi);  // 001F3586 mov [ebp-0x08], esi
        goto loc_001F35B9;  // 001F3589 jmp 0x001F35B9
    }
    c.eax = c.ebp - 0xCu;  // 001F358B lea eax, [ebp-0x0C]
    Push(c, c.eax);  // 001F358E push eax
    c.eax = c.ebp - 0x18u;  // 001F358F lea eax, [ebp-0x18]
    Push(c, c.eax);  // 001F3592 push eax
    CallAt(c, 0x001F8770, 0x001F3598);  // 001F3593 call 0x001F8770
    ua = (c.ebx & 0xFF); ub = 0x2u;
    c.ecx = Pop(c);  // 001F359B pop ecx
    c.ecx = Pop(c);  // 001F359C pop ecx
    if ((ua & ub) == 0) {  // 001F359D jnz 0x001F35A4
        if (c.eax != 0x1u) goto loc_001F35A9;  // 001F35A2 jnz 0x001F35A9
    }
    c.edi = 0x80u;  // 001F35A4 mov edi, 0x80
loc_001F35A9:
    if (((c.ebx & 0xFF) & 0x1u) == 0) {  // 001F35AC jnz 0x001F35B3
        if (c.eax != 0x2u) goto loc_001F35B9;  // 001F35B1 jnz 0x001F35B9
    }
    c.edi = c.edi | 0x100u;  // 001F35B3 or edi, 0x100
loc_001F35B9:
    c.eax = R32(c.ebp + 0x8u);  // 001F35B9 mov eax, [ebp+0x08]
    c.ecx = R32(c.ebp - 0x4u);  // 001F35BC mov ecx, [ebp-0x04]
    c.ecx = c.ecx - R32(c.ebp + 0xCu);  // 001F35BF sub ecx, [ebp+0x0C]
    W32(c.eax, c.edi);  // 001F35C2 mov [eax], edi
    W32(c.eax + 0x4u, c.ecx);  // 001F35C4 mov [eax+0x04], ecx
    c.ecx = R32(c.ebp - 0xCu);  // 001F35C7 mov ecx, [ebp-0x0C]
    c.edi = Pop(c);  // 001F35CA pop edi
    W32(c.eax + 0x10u, c.ecx);  // 001F35CB mov [eax+0x10], ecx
    c.ecx = R32(c.ebp - 0x8u);  // 001F35CE mov ecx, [ebp-0x08]
    c.esi = Pop(c);  // 001F35D1 pop esi
    W32(c.eax + 0x14u, c.ecx);  // 001F35D2 mov [eax+0x14], ecx
    c.ebx = Pop(c);  // 001F35D5 pop ebx
    c.esp = c.ebp; c.ebp = Pop(c);  // 001F35D6 leave
    return Ret(c);  // 001F35D7 ret
}

// CRT_DefaultFpControl: _controlfp(0x10000, 0x30000) through 0x1f0a40
void CRT_DefaultFpControl(X86Context& c) {
    Push(c, 0x30000u);  // 001F5D41 push 0x30000
    Push(c, 0x10000u);  // 001F5D46 push 0x10000
    CallAt(c, 0x001F0A40, 0x001F5D50);  // 001F5D4B call 0x001F0A40
    c.ecx = Pop(c);  // 001F5D50 pop ecx
    c.ecx = Pop(c);  // 001F5D51 pop ecx
    return Ret(c);  // 001F5D52 ret
}

// CRT_ShiftStringRight: the string at ecx moved right by esi bytes (0x1ef0c0, its terminator too) when esi is not 0
void CRT_ShiftStringRight(X86Context& c) {
    if (c.esi == 0) goto loc_001F66BB;  // 001F669B jz 0x001F66BB
    c.eax = c.ecx;  // 001F669D mov eax, ecx
    Push(c, c.edi);  // 001F669F push edi
    c.edi = c.eax + 0x1u;  // 001F66A0 lea edi, [eax+0x01]
loc_001F66A3:
    SetLow8(c.edx, uint32_t(R8(c.eax)));  // 001F66A3 mov dl, byte ptr [eax]
    c.eax = c.eax + 1u;  // 001F66A5 inc eax
    if ((c.edx & 0xFF) != 0) goto loc_001F66A3;  // 001F66A8 jnz 0x001F66A3
    c.eax = c.eax - c.edi;  // 001F66AA sub eax, edi
    c.eax = c.eax + 1u;  // 001F66AC inc eax
    Push(c, c.eax);  // 001F66AD push eax
    Push(c, c.ecx);  // 001F66AE push ecx
    c.ecx = c.ecx + c.esi;  // 001F66AF add ecx, esi
    Push(c, c.ecx);  // 001F66B1 push ecx
    CallAt(c, 0x001EF0C0, 0x001F66B7);  // 001F66B2 call 0x001EF0C0
    c.esp = c.esp + 0xCu;  // 001F66B7 add esp, 0x0C
    c.edi = Pop(c);  // 001F66BA pop edi
loc_001F66BB:
    return Ret(c);  // 001F66BB ret
}

// CRT_cftoe_Format: the digits of a decimal record (eax) written out with an exponent: sign, first digit, the decimal point when there are more, and 'e' with the exponent's sign and three digits
void CRT_cftoe_Format(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 001F67C3 push ebp
    c.ebp = c.esp;  // 001F67C4 mov ebp, esp
    Push(c, c.ebx);  // 001F67C6 push ebx
    Push(c, c.esi);  // 001F67C7 push esi
    Push(c, c.edi);  // 001F67C8 push edi
    c.edi = c.eax;  // 001F67C9 mov edi, eax
    c.eax = R32(c.edi + 0x4u);  // 001F67CB mov eax, [edi+0x04]
    c.eax = c.eax - 1u;  // 001F67CE dec eax
    if (uint32_t(R8(c.ebp + 0x10u)) == 0x0u) goto loc_001F67F0;  // 001F67D3 jz 0x001F67F0
    if (c.eax != R32(c.ebp + 0xCu)) goto loc_001F67F0;  // 001F67D8 jnz 0x001F67F0
    c.ecx = 0u;  // 001F67DA xor ecx, ecx
    SetLow8(c.ecx, (R32(c.edi) == 0x2Du) ? 1u : 0u);  // 001F67DF setz cl
    c.ecx = c.ecx + c.eax;  // 001F67E2 add ecx, eax
    c.ecx = c.ecx + R32(c.ebp + 0x8u);  // 001F67E4 add ecx, [ebp+0x08]
    c.eax = c.ecx;  // 001F67E7 mov eax, ecx
    W8(c.eax, uint8_t(0x30u));  // 001F67E9 mov byte ptr [eax], 0x30
    W8(c.eax + 0x1u, uint8_t(0x0u));  // 001F67EC mov byte ptr [eax+0x01], 0x00
loc_001F67F0:
    ua = R32(c.edi); ub = 0x2Du;
    c.ebx = R32(c.ebp + 0x8u);  // 001F67F3 mov ebx, [ebp+0x08]
    if (ua == ub) {  // 001F67F6 jnz 0x001F67FC
        W8(c.ebx, uint8_t(0x2Du));  // 001F67F8 mov byte ptr [ebx], 0x2D
        c.ebx = c.ebx + 1u;  // 001F67FB inc ebx
    }
    c.eax = R32(c.edi + 0x4u);  // 001F67FC mov eax, [edi+0x04]
    c.esi = 0u;  // 001F67FF xor esi, esi
    c.esi = c.esi + 1u;  // 001F6801 inc esi
    if (int32_t(c.eax) <= 0) {  // 001F6804 jnle 0x001F6813
        c.ecx = c.ebx;  // 001F6806 mov ecx, ebx
        CallAt(c, 0x001F6699, 0x001F680D);  // 001F6808 call 0x001F6699
        W8(c.ebx, uint8_t(0x30u));  // 001F680D mov byte ptr [ebx], 0x30
        c.ebx = c.ebx + 1u;  // 001F6810 inc ebx
        goto loc_001F6815;  // 001F6811 jmp 0x001F6815
    }
    c.ebx = c.ebx + c.eax;  // 001F6813 add ebx, eax
loc_001F6815:
    if (int32_t(R32(c.ebp + 0xCu)) <= int32_t(0x0u)) goto loc_001F6862;  // 001F6819 jle 0x001F6862
    c.ecx = c.ebx;  // 001F681B mov ecx, ebx
    CallAt(c, 0x001F6699, 0x001F6822);  // 001F681D call 0x001F6699
    SetLow8(c.eax, uint32_t(R8(0x8D165Cu)));  // 001F6822 mov al, byte ptr [0x008D165C]
    W8(c.ebx, uint8_t((c.eax & 0xFF)));  // 001F6827 mov byte ptr [ebx], al
    c.edi = R32(c.edi + 0x4u);  // 001F6829 mov edi, [edi+0x04]
    c.ebx = c.ebx + 1u;  // 001F682C inc ebx
    if (int32_t(c.edi) >= 0) goto loc_001F6862;  // 001F682F jnl 0x001F6862
    c.edi = 0u - c.edi;  // 001F6831 neg edi
    if (uint32_t(R8(c.ebp + 0x10u)) == 0x0u) {  // 001F6837 jnz 0x001F683E
        if (int32_t(R32(c.ebp + 0xCu)) < int32_t(c.edi)) goto loc_001F6841;  // 001F683C jl 0x001F6841
    }
    W32(c.ebp + 0xCu, c.edi);  // 001F683E mov [ebp+0x0C], edi
loc_001F6841:
    c.esi = R32(c.ebp + 0xCu);  // 001F6841 mov esi, [ebp+0x0C]
    c.ecx = c.ebx;  // 001F6844 mov ecx, ebx
    CallAt(c, 0x001F6699, 0x001F684B);  // 001F6846 call 0x001F6699
    c.ecx = c.esi;  // 001F684B mov ecx, esi
    c.edx = c.ecx;  // 001F684D mov edx, ecx
    c.ecx = c.ecx >> 2u;  // 001F684F shr ecx, 0x02
    c.eax = 0x30303030u;  // 001F6852 mov eax, 0x30303030
    c.edi = c.ebx;  // 001F6857 mov edi, ebx
    x86_rep_stos(c, kernel::g_base, 4);  // 001F6859 rep stosd
    c.ecx = c.edx;  // 001F685B mov ecx, edx
    c.ecx = c.ecx & 0x3u;  // 001F685D and ecx, 0x03
    x86_rep_stos(c, kernel::g_base, 1);  // 001F6860 rep stosb
loc_001F6862:
    c.eax = R32(c.ebp + 0x8u);  // 001F6862 mov eax, [ebp+0x08]
    c.edi = Pop(c);  // 001F6865 pop edi
    c.esi = Pop(c);  // 001F6866 pop esi
    c.ebx = Pop(c);  // 001F6867 pop ebx
    c.ebp = Pop(c);  // 001F6868 pop ebp
    return Ret(c);  // 001F6869 ret
}

// CRT_cftoe_Prepare: the double in the argument converted to its decimal record (0x1f95f9) and its digits (0x1f94c0), then formatted with exponent by 0x1f67c3
void CRT_cftoe_Prepare(X86Context& c) {
    Push(c, c.ebp);  // 001F686A push ebp
    c.ebp = c.esp;  // 001F686B mov ebp, esp
    c.esp = c.esp - 0x28u;  // 001F686D sub esp, 0x28
    Push(c, c.esi);  // 001F6870 push esi
    c.eax = c.ebp - 0x28u;  // 001F6871 lea eax, [ebp-0x28]
    Push(c, c.eax);  // 001F6874 push eax
    c.eax = c.ebp - 0x10u;  // 001F6875 lea eax, [ebp-0x10]
    Push(c, c.eax);  // 001F6878 push eax
    c.eax = R32(c.ebp + 0x8u);  // 001F6879 mov eax, [ebp+0x08]
    Push(c, R32(c.eax + 0x4u));  // 001F687C push [eax+0x04]
    Push(c, R32(c.eax));  // 001F687F push [eax]
    CallAt(c, 0x001F95F9, 0x001F6886);  // 001F6881 call 0x001F95F9
    c.esi = R32(c.ebp + 0x10u);  // 001F6886 mov esi, [ebp+0x10]
    c.eax = c.ebp - 0x10u;  // 001F6889 lea eax, [ebp-0x10]
    Push(c, c.eax);  // 001F688C push eax
    c.eax = R32(c.ebp - 0xCu);  // 001F688D mov eax, [ebp-0x0C]
    c.eax = c.eax + c.esi;  // 001F6890 add eax, esi
    Push(c, c.eax);  // 001F6892 push eax
    c.eax = 0u;  // 001F6893 xor eax, eax
    SetLow8(c.eax, (R32(c.ebp - 0x10u) == 0x2Du) ? 1u : 0u);  // 001F6899 setz al
    c.eax = c.eax + R32(c.ebp + 0xCu);  // 001F689C add eax, [ebp+0x0C]
    Push(c, c.eax);  // 001F689F push eax
    CallAt(c, 0x001F94C0, 0x001F68A5);  // 001F68A0 call 0x001F94C0
    Push(c, 0x0u);  // 001F68A5 push 0x00
    Push(c, c.esi);  // 001F68A7 push esi
    Push(c, R32(c.ebp + 0xCu));  // 001F68A8 push [ebp+0x0C]
    c.eax = c.ebp - 0x10u;  // 001F68AB lea eax, [ebp-0x10]
    CallAt(c, 0x001F67C3, 0x001F68B3);  // 001F68AE call 0x001F67C3
    c.eax = R32(c.ebp + 0xCu);  // 001F68B3 mov eax, [ebp+0x0C]
    c.esp = c.esp + 0x28u;  // 001F68B6 add esp, 0x28
    c.esi = Pop(c);  // 001F68B9 pop esi
    c.esp = c.ebp; c.ebp = Pop(c);  // 001F68BA leave
    return Ret(c);  // 001F68BB ret
}

// CRT_CallTypeDestructor: under the guarded frame 0x828260: the object's destructor from its type record (+0x1c, +4) called through 0x1f1e67 with the object (+0x18) when there is one
void CRT_CallTypeDestructor(X86Context& c) {
    Push(c, 0x8u);  // 001F76B2 push 0x08
    Push(c, 0x828260u);  // 001F76B4 push 0x828260
    CallAt(c, 0x001F1924, 0x001F76BE);  // 001F76B9 call 0x001F1924
    c.eax = R32(c.ebp + 0x8u);  // 001F76BE mov eax, [ebp+0x08]
    if (c.eax == 0) goto loc_001F76E0;  // 001F76C3 jz 0x001F76E0
    c.ecx = R32(c.eax + 0x1Cu);  // 001F76C5 mov ecx, [eax+0x1C]
    c.ecx = R32(c.ecx + 0x4u);  // 001F76C8 mov ecx, [ecx+0x04]
    if (c.ecx == 0) goto loc_001F76E0;  // 001F76CD jz 0x001F76E0
    W32(c.ebp - 0x4u, R32(c.ebp - 0x4u) & 0x0u);  // 001F76CF and dword ptr [ebp-0x04], 0x00
    Push(c, c.ecx);  // 001F76D3 push ecx
    Push(c, R32(c.eax + 0x18u));  // 001F76D4 push [eax+0x18]
    CallAt(c, 0x001F1E67, 0x001F76DC);  // 001F76D7 call 0x001F1E67
    W32(c.ebp - 0x4u, R32(c.ebp - 0x4u) | 0xFFFFFFFFu);  // 001F76DC or dword ptr [ebp-0x04], 0xFFFFFFFF
loc_001F76E0:
    CallAt(c, 0x001F195F, 0x001F76E5);  // 001F76E0 call 0x001F195F
    return Ret(c);  // 001F76E5 ret
}

// CRT_ClearCodePage: the CRT's code page tables cleared (0x101 bytes at 0x98f680, 0x18 at 0x98f7a0, and 0x98f784, 0x98f678, 0x98f670)
void CRT_ClearCodePage(X86Context& c) {
    Push(c, c.edi);  // 001F817D push edi
    Push(c, 0x40u);  // 001F817E push 0x40
    c.ecx = Pop(c);  // 001F8180 pop ecx
    c.eax = 0u;  // 001F8181 xor eax, eax
    c.edi = 0x98F680u;  // 001F8183 mov edi, 0x98F680
    x86_rep_stos(c, kernel::g_base, 4);  // 001F8188 rep stosd
    { int32_t d = c.df ? -1 : 1; kernel::G<uint8_t>(c.edi) = (uint8_t)c.eax; c.edi += d; }  // 001F818A stosb
    c.eax = 0u;  // 001F818B xor eax, eax
    Push(c, 0x6u);  // 001F818D push 0x06
    c.ecx = Pop(c);  // 001F818F pop ecx
    c.edi = 0x98F7A0u;  // 001F8190 mov edi, 0x98F7A0
    x86_rep_stos(c, kernel::g_base, 4);  // 001F8195 rep stosd
    W32(0x98F784u, c.eax);  // 001F8197 mov [0x0098F784], eax
    W32(0x98F678u, c.eax);  // 001F819C mov [0x0098F678], eax
    W32(0x98F670u, c.eax);  // 001F81A1 mov [0x0098F670], eax
    c.edi = Pop(c);  // 001F81A6 pop edi
    return Ret(c);  // 001F81A7 ret
}

// CRT_SetCodePage: the CRT's multi-byte code page set: the entry for the code page given in the table at 0x8d1b60 (0x3c bytes each) copied into the ranges at 0x98f680, or the tables cleared (0x1f817d) for code page 0 or an unknown one
void CRT_SetCodePage(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 001F81A8 push ebp
    c.ebp = c.esp;  // 001F81A9 mov ebp, esp
    Push(c, c.ecx);  // 001F81AB push ecx
    c.ecx = R32(c.ebp + 0x8u);  // 001F81AC mov ecx, [ebp+0x08]
    if (c.ecx == 0) goto loc_001F81D7;  // 001F81B1 jz 0x001F81D7
    c.edx = 0u;  // 001F81B3 xor edx, edx
    c.eax = 0u;  // 001F81B5 xor eax, eax
loc_001F81B7:
    if (R32(c.eax + 0x8D1B60u) == c.ecx) goto loc_001F81E0;  // 001F81BD jz 0x001F81E0
    c.eax = c.eax + 0x3Cu;  // 001F81BF add eax, 0x3C
    c.edx = c.edx + 1u;  // 001F81C2 inc edx
    if (c.eax < 0x12Cu) goto loc_001F81B7;  // 001F81C8 jb 0x001F81B7
    if (R32(0x926D38u) == 0x0u) goto loc_001F82B2;  // 001F81D1 jz 0x001F82B2
loc_001F81D7:
    CallAt(c, 0x001F817D, 0x001F81DC);  // 001F81D7 call 0x001F817D
    c.eax = 0u;  // 001F81DC xor eax, eax
    c.esp = c.ebp; c.ebp = Pop(c);  // 001F81DE leave
    return Ret(c);  // 001F81DF ret
loc_001F81E0:
    W32(c.ebp - 0x4u, R32(c.ebp - 0x4u) & 0x0u);  // 001F81E0 and dword ptr [ebp-0x04], 0x00
    Push(c, c.ebx);  // 001F81E4 push ebx
    Push(c, c.esi);  // 001F81E5 push esi
    Push(c, c.edi);  // 001F81E6 push edi
    Push(c, 0x40u);  // 001F81E7 push 0x40
    c.eax = 0u;  // 001F81E9 xor eax, eax
    c.ecx = Pop(c);  // 001F81EB pop ecx
    c.edi = 0x98F680u;  // 001F81EC mov edi, 0x98F680
    x86_rep_stos(c, kernel::g_base, 4);  // 001F81F1 rep stosd
    c.ecx = c.edx;  // 001F81F3 mov ecx, edx
    c.ecx = uint32_t(uint32_t(c.ecx) * uint32_t(0x3Cu));  // 001F81F5 imul ecx, ecx, 0x3C
    { int32_t d = c.df ? -1 : 1; kernel::G<uint8_t>(c.edi) = (uint8_t)c.eax; c.edi += d; }  // 001F81F8 stosb
    c.edi = c.ecx + 0x8D1B7Cu;  // 001F81F9 lea edi, [ecx+0x8D1B7C]
loc_001F81FF:
    SetLow8(c.eax, uint32_t(R8(c.edi)));  // 001F81FF mov al, byte ptr [edi]
    c.ebx = c.edi;  // 001F8201 mov ebx, edi
    goto loc_001F822E;  // 001F8203 jmp 0x001F822E
loc_001F8205:
    SetLow8(c.edx, uint32_t(R8(c.ebx + 0x1u)));  // 001F8205 mov dl, byte ptr [ebx+0x01]
    if ((c.edx & 0xFF) == 0) goto loc_001F8232;  // 001F820A jz 0x001F8232
    c.eax = (c.eax & 0xFF);  // 001F820C movzx eax, al
    c.esi = (c.edx & 0xFF);  // 001F820F movzx esi, dl
    if (c.eax > c.esi) goto loc_001F822A;  // 001F8214 jnbe 0x001F822A
    c.edx = R32(c.ebp - 0x4u);  // 001F8216 mov edx, [ebp-0x04]
    SetLow8(c.edx, uint32_t(R8(c.edx + 0x8D1B58u)));  // 001F8219 mov dl, byte ptr [edx+0x8D1B58]
loc_001F821F:
    W8(c.eax + 0x98F681u, uint8_t(uint32_t(R8(c.eax + 0x98F681u)) | (c.edx & 0xFF)));  // 001F821F or byte ptr [eax+0x98F681], dl
    c.eax = c.eax + 1u;  // 001F8225 inc eax
    if (c.eax <= c.esi) goto loc_001F821F;  // 001F8228 jbe 0x001F821F
loc_001F822A:
    c.ebx = c.ebx + 1u;  // 001F822A inc ebx
    c.ebx = c.ebx + 1u;  // 001F822B inc ebx
    SetLow8(c.eax, uint32_t(R8(c.ebx)));  // 001F822C mov al, byte ptr [ebx]
loc_001F822E:
    if ((c.eax & 0xFF) != 0) goto loc_001F8205;  // 001F8230 jnz 0x001F8205
loc_001F8232:
    W32(c.ebp - 0x4u, R32(c.ebp - 0x4u) + 1u);  // 001F8232 inc [ebp-0x04]
    c.edi = c.edi + 0x8u;  // 001F8235 add edi, 0x08
    if (R32(c.ebp - 0x4u) < 0x4u) goto loc_001F81FF;  // 001F823C jb 0x001F81FF
    c.eax = R32(c.ebp + 0x8u);  // 001F823E mov eax, [ebp+0x08]
    W32(0x98F784u, c.eax);  // 001F8241 mov [0x0098F784], eax
    ua = c.eax; ub = 0x3A4u;
    c.eax = c.eax - 0x3A4u;  // 001F8246 sub eax, 0x3A4
    W32(0x98F678u, 0x1u);  // 001F824B mov dword ptr [0x0098F678], 0x01
    if (ua != ub) {  // 001F8255 jz 0x001F8291
        ua = c.eax; ub = 0x4u;
        c.eax = c.eax - 0x4u;  // 001F8257 sub eax, 0x04
        if (ua != ub) {  // 001F825A jz 0x001F8285
            ua = c.eax; ub = 0xDu;
            c.eax = c.eax - 0xDu;  // 001F825C sub eax, 0x0D
            if (ua != ub) {  // 001F825F jz 0x001F8279
                c.eax = c.eax - 1u;  // 001F8261 dec eax
                if (c.eax != 0) {  // 001F8262 jz 0x001F826D
                    W32(0x98F670u, R32(0x98F670u) & 0x0u);  // 001F8264 and dword ptr [0x0098F670], 0x00
                    goto loc_001F829B;  // 001F826B jmp 0x001F829B
                }
                W32(0x98F670u, 0x404u);  // 001F826D mov dword ptr [0x0098F670], 0x404
                goto loc_001F829B;  // 001F8277 jmp 0x001F829B
            }
            W32(0x98F670u, 0x412u);  // 001F8279 mov dword ptr [0x0098F670], 0x412
            goto loc_001F829B;  // 001F8283 jmp 0x001F829B
        }
        W32(0x98F670u, 0x804u);  // 001F8285 mov dword ptr [0x0098F670], 0x804
        goto loc_001F829B;  // 001F828F jmp 0x001F829B
    }
    W32(0x98F670u, 0x411u);  // 001F8291 mov dword ptr [0x0098F670], 0x411
loc_001F829B:
    Push(c, 0x6u);  // 001F829B push 0x06
    c.esi = c.ecx + 0x8D1B64u;  // 001F829D lea esi, [ecx+0x8D1B64]
    c.ecx = Pop(c);  // 001F82A3 pop ecx
    c.edi = 0x98F7A0u;  // 001F82A4 mov edi, 0x98F7A0
    x86_rep_movs(c, kernel::g_base, 4);  // 001F82A9 rep movsd
    c.edi = Pop(c);  // 001F82AB pop edi
    c.esi = Pop(c);  // 001F82AC pop esi
    c.eax = 0u;  // 001F82AD xor eax, eax
    c.ebx = Pop(c);  // 001F82AF pop ebx
    c.esp = c.ebp; c.ebp = Pop(c);  // 001F82B0 leave
    return Ret(c);  // 001F82B1 ret
loc_001F82B2:
    c.eax = c.eax | 0xFFFFFFFFu;  // 001F82B2 or eax, 0xFFFFFFFF
    c.esp = c.ebp; c.ebp = Pop(c);  // 001F82B5 leave
    return Ret(c);  // 001F82B6 ret
}

// CRT_IsMantissaZeroFrom: whether the 96-bit mantissa (first argument) has no bit set from the bit given down (its word's low bits and the words after): 1 or 0
void CRT_IsMantissaZeroFrom(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 001F8478 mov eax, [esp+0x08]
    Push(c, 0x20u);  // 001F847C push 0x20
    c.ecx = Pop(c);  // 001F847E pop ecx
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 001F847F cdq
    { int64_t n = (int64_t)(((uint64_t)c.edx << 32) | c.eax); int32_t d = (int32_t)c.ecx; if (!d) x86_trap(c, 0x1F8480, "divide error"); if (n == INT64_MIN && d == -1) x86_trap(c, 0x1F8480, "divide error"); int64_t q = n / d; if (q != (int32_t)q) x86_trap(c, 0x1F8480, "divide error"); c.eax = (uint32_t)q; c.edx = (uint32_t)(n % d); }  // 001F8480 idiv ecx
    Push(c, 0x1Fu);  // 001F8482 push 0x1F
    c.ecx = Pop(c);  // 001F8484 pop ecx
    c.ecx = c.ecx - c.edx;  // 001F8485 sub ecx, edx
    c.edx = c.edx | 0xFFFFFFFFu;  // 001F8487 or edx, 0xFFFFFFFF
    c.edx = c.edx << (c.ecx & 31);  // 001F848A shl edx, cl
    c.ecx = R32(c.esp + 0x4u);  // 001F848C mov ecx, [esp+0x04]
    c.edx = ~c.edx;  // 001F8490 not edx
    if ((R32(c.ecx + c.eax * 4) & c.edx) == 0) goto loc_001F84A0;  // 001F8495 jz 0x001F84A0
loc_001F8497:
    c.eax = 0u;  // 001F8497 xor eax, eax
    return Ret(c);  // 001F8499 ret
loc_001F849A:
    if (R32(c.ecx + c.eax * 4) != 0x0u) goto loc_001F8497;  // 001F849E jnz 0x001F8497
loc_001F84A0:
    c.eax = c.eax + 1u;  // 001F84A0 inc eax
    if (int32_t(c.eax) < int32_t(0x3u)) goto loc_001F849A;  // 001F84A4 jl 0x001F849A
    c.eax = 0u;  // 001F84A6 xor eax, eax
    c.eax = c.eax + 1u;  // 001F84A8 inc eax
    return Ret(c);  // 001F84A9 ret
}

// CRT_RoundMantissa: the 96-bit mantissa rounded up at the bit given when that bit is set (0x1f9791 carries), the bits below cleared
void CRT_RoundMantissa(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 001F84AA mov eax, [esp+0x08]
    Push(c, c.esi);  // 001F84AE push esi
    Push(c, c.edi);  // 001F84AF push edi
    Push(c, 0x20u);  // 001F84B0 push 0x20
    c.ecx = Pop(c);  // 001F84B2 pop ecx
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 001F84B3 cdq
    { int64_t n = (int64_t)(((uint64_t)c.edx << 32) | c.eax); int32_t d = (int32_t)c.ecx; if (!d) x86_trap(c, 0x1F84B4, "divide error"); if (n == INT64_MIN && d == -1) x86_trap(c, 0x1F84B4, "divide error"); int64_t q = n / d; if (q != (int32_t)q) x86_trap(c, 0x1F84B4, "divide error"); c.eax = (uint32_t)q; c.edx = (uint32_t)(n % d); }  // 001F84B4 idiv ecx
    c.edi = R32(c.esp + 0xCu);  // 001F84B6 mov edi, [esp+0x0C]
    c.esi = c.eax;  // 001F84BA mov esi, eax
    c.eax = c.edi + c.esi * 4;  // 001F84BC lea eax, [edi+esi*4]
    Push(c, c.eax);  // 001F84BF push eax
    Push(c, 0x1Fu);  // 001F84C0 push 0x1F
    c.ecx = Pop(c);  // 001F84C2 pop ecx
    c.ecx = c.ecx - c.edx;  // 001F84C3 sub ecx, edx
    c.edx = 0u;  // 001F84C5 xor edx, edx
    c.edx = c.edx + 1u;  // 001F84C7 inc edx
    c.edx = c.edx << (c.ecx & 31);  // 001F84C8 shl edx, cl
    Push(c, c.edx);  // 001F84CA push edx
    Push(c, R32(c.eax));  // 001F84CB push [eax]
    CallAt(c, 0x001F9791, 0x001F84D2);  // 001F84CD call 0x001F9791
    c.esp = c.esp + 0xCu;  // 001F84D2 add esp, 0x0C
    c.esi = c.esi - 1u;  // 001F84D5 dec esi
    if (int32_t(c.esi) < 0) goto loc_001F84F4;  // 001F84D6 js 0x001F84F4
    c.edi = c.edi + c.esi * 4;  // 001F84D8 lea edi, [edi+esi*4]
loc_001F84DB:
    if (c.eax == 0) goto loc_001F84F4;  // 001F84DD jz 0x001F84F4
    Push(c, c.edi);  // 001F84DF push edi
    Push(c, 0x1u);  // 001F84E0 push 0x01
    Push(c, R32(c.edi));  // 001F84E2 push [edi]
    CallAt(c, 0x001F9791, 0x001F84E9);  // 001F84E4 call 0x001F9791
    c.esp = c.esp + 0xCu;  // 001F84E9 add esp, 0x0C
    c.esi = c.esi - 1u;  // 001F84EC dec esi
    c.edi = c.edi - 0x4u;  // 001F84ED sub edi, 0x04
    if (int32_t(c.esi) >= 0) goto loc_001F84DB;  // 001F84F2 jnl 0x001F84DB
loc_001F84F4:
    c.edi = Pop(c);  // 001F84F4 pop edi
    c.esi = Pop(c);  // 001F84F5 pop esi
    return Ret(c);  // 001F84F6 ret
}

// CRT_RoundMantissaTo: the 96-bit mantissa rounded at the precision given (0x1f8478, 0x1f84aa) and the bits below cleared; 1 when the rounding carried out of the top
void CRT_RoundMantissaTo(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebp);  // 001F84F7 push ebp
    c.ebp = c.esp;  // 001F84F8 mov ebp, esp
    Push(c, c.ecx);  // 001F84FA push ecx
    W32(c.ebp - 0x4u, R32(c.ebp - 0x4u) & 0x0u);  // 001F84FB and dword ptr [ebp-0x04], 0x00
    Push(c, c.ebx);  // 001F84FF push ebx
    Push(c, c.esi);  // 001F8500 push esi
    Push(c, c.edi);  // 001F8501 push edi
    c.edi = R32(c.ebp + 0xCu);  // 001F8502 mov edi, [ebp+0x0C]
    c.edi = c.edi - 1u;  // 001F8505 dec edi
    Push(c, 0x20u);  // 001F8506 push 0x20
    c.eax = c.edi + 0x1u;  // 001F8508 lea eax, [edi+0x01]
    c.ecx = Pop(c);  // 001F850B pop ecx
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 001F850C cdq
    { int64_t n = (int64_t)(((uint64_t)c.edx << 32) | c.eax); int32_t d = (int32_t)c.ecx; if (!d) x86_trap(c, 0x1F850D, "divide error"); if (n == INT64_MIN && d == -1) x86_trap(c, 0x1F850D, "divide error"); int64_t q = n / d; if (q != (int32_t)q) x86_trap(c, 0x1F850D, "divide error"); c.eax = (uint32_t)q; c.edx = (uint32_t)(n % d); }  // 001F850D idiv ecx
    Push(c, 0x1Fu);  // 001F850F push 0x1F
    c.esi = Pop(c);  // 001F8511 pop esi
    c.esi = c.esi - c.edx;  // 001F8512 sub esi, edx
    c.edx = 0u;  // 001F8514 xor edx, edx
    c.edx = c.edx + 1u;  // 001F8516 inc edx
    c.ecx = c.esi;  // 001F8517 mov ecx, esi
    c.edx = c.edx << (c.ecx & 31);  // 001F8519 shl edx, cl
    c.ebx = c.eax;  // 001F851B mov ebx, eax
    c.eax = R32(c.ebp + 0x8u);  // 001F851D mov eax, [ebp+0x08]
    if ((R32(c.eax + c.ebx * 4) & c.edx) != 0) {  // 001F8523 jz 0x001F8546
        c.ecx = c.edi + 0x1u;  // 001F8525 lea ecx, [edi+0x01]
        Push(c, c.ecx);  // 001F8528 push ecx
        Push(c, c.eax);  // 001F8529 push eax
        CallAt(c, 0x001F8478, 0x001F852F);  // 001F852A call 0x001F8478
        ua = c.eax;
        c.ecx = Pop(c);  // 001F8531 pop ecx
        c.ecx = Pop(c);  // 001F8532 pop ecx
        if (ua == 0) {  // 001F8533 jnz 0x001F8543
            Push(c, c.edi);  // 001F8535 push edi
            Push(c, R32(c.ebp + 0x8u));  // 001F8536 push [ebp+0x08]
            CallAt(c, 0x001F84AA, 0x001F853E);  // 001F8539 call 0x001F84AA
            c.ecx = Pop(c);  // 001F853E pop ecx
            c.ecx = Pop(c);  // 001F853F pop ecx
            W32(c.ebp - 0x4u, c.eax);  // 001F8540 mov [ebp-0x04], eax
        }
        c.eax = R32(c.ebp + 0x8u);  // 001F8543 mov eax, [ebp+0x08]
    }
    c.edx = c.edx | 0xFFFFFFFFu;  // 001F8546 or edx, 0xFFFFFFFF
    c.ecx = c.esi;  // 001F8549 mov ecx, esi
    c.edx = c.edx << (c.ecx & 31);  // 001F854B shl edx, cl
    Push(c, 0x3u);  // 001F854D push 0x03
    c.ecx = Pop(c);  // 001F854F pop ecx
    W32(c.eax + c.ebx * 4, R32(c.eax + c.ebx * 4) & c.edx);  // 001F8550 and [eax+ebx*4], edx
    c.ebx = c.ebx + 1u;  // 001F8553 inc ebx
    if (int32_t(c.ebx) < int32_t(c.ecx)) {  // 001F8556 jnl 0x001F8561
        c.edi = c.eax + c.ebx * 4;  // 001F8558 lea edi, [eax+ebx*4]
        c.ecx = c.ecx - c.ebx;  // 001F855B sub ecx, ebx
        c.eax = 0u;  // 001F855D xor eax, eax
        x86_rep_stos(c, kernel::g_base, 4);  // 001F855F rep stosd
    }
    c.eax = R32(c.ebp - 0x4u);  // 001F8561 mov eax, [ebp-0x04]
    c.edi = Pop(c);  // 001F8564 pop edi
    c.esi = Pop(c);  // 001F8565 pop esi
    c.ebx = Pop(c);  // 001F8566 pop ebx
    c.esp = c.ebp; c.ebp = Pop(c);  // 001F8567 leave
    return Ret(c);  // 001F8568 ret
}

// CRT_CopyMantissa: the three words of the second argument copied to the first
void CRT_CopyMantissa(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 001F8569 mov eax, [esp+0x08]
    c.ecx = R32(c.esp + 0x4u);  // 001F856D mov ecx, [esp+0x04]
    Push(c, 0x3u);  // 001F8571 push 0x03
    c.edx = Pop(c);  // 001F8573 pop edx
    c.ecx = c.ecx - c.eax;  // 001F8574 sub ecx, eax
    Push(c, c.esi);  // 001F8576 push esi
loc_001F8577:
    c.esi = R32(c.eax);  // 001F8577 mov esi, [eax]
    W32(c.ecx + c.eax * 1, c.esi);  // 001F8579 mov [ecx+eax*1], esi
    c.eax = c.eax + 0x4u;  // 001F857C add eax, 0x04
    c.edx = c.edx - 1u;  // 001F857F dec edx
    if (c.edx != 0) goto loc_001F8577;  // 001F8580 jnz 0x001F8577
    c.esi = Pop(c);  // 001F8582 pop esi
    return Ret(c);  // 001F8583 ret
}

// CRT_IsMantissaZero: whether the three words of the argument are all 0: 1 or 0
void CRT_IsMantissaZero(X86Context& c) {
    c.eax = 0u;  // 001F8584 xor eax, eax
loc_001F8586:
    c.ecx = R32(c.esp + 0x4u);  // 001F8586 mov ecx, [esp+0x04]
    if (R32(c.ecx + c.eax * 4) == 0x0u) {  // 001F858E jnz 0x001F859A
        c.eax = c.eax + 1u;  // 001F8590 inc eax
        if (int32_t(c.eax) < int32_t(0x3u)) goto loc_001F8586;  // 001F8594 jl 0x001F8586
        c.eax = 0u;  // 001F8596 xor eax, eax
        c.eax = c.eax + 1u;  // 001F8598 inc eax
        return Ret(c);  // 001F8599 ret
    }
    c.eax = 0u;  // 001F859A xor eax, eax
    return Ret(c);  // 001F859C ret
}

// CRT_ShiftMantissaRight: the 96-bit mantissa shifted right by the count given, bits carried from word to word
void CRT_ShiftMantissaRight(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 001F859D push ebp
    c.ebp = c.esp;  // 001F859E mov ebp, esp
    c.esp = c.esp - 0xCu;  // 001F85A0 sub esp, 0x0C
    c.eax = R32(c.ebp + 0xCu);  // 001F85A3 mov eax, [ebp+0x0C]
    Push(c, c.ebx);  // 001F85A6 push ebx
    Push(c, c.esi);  // 001F85A7 push esi
    Push(c, c.edi);  // 001F85A8 push edi
    Push(c, 0x20u);  // 001F85A9 push 0x20
    c.esi = Pop(c);  // 001F85AB pop esi
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 001F85AC cdq
    c.ecx = c.esi;  // 001F85AD mov ecx, esi
    { int64_t n = (int64_t)(((uint64_t)c.edx << 32) | c.eax); int32_t d = (int32_t)c.ecx; if (!d) x86_trap(c, 0x1F85AF, "divide error"); if (n == INT64_MIN && d == -1) x86_trap(c, 0x1F85AF, "divide error"); int64_t q = n / d; if (q != (int32_t)q) x86_trap(c, 0x1F85AF, "divide error"); c.eax = (uint32_t)q; c.edx = (uint32_t)(n % d); }  // 001F85AF idiv ecx
    c.ebx = R32(c.ebp + 0x8u);  // 001F85B1 mov ebx, [ebp+0x08]
    c.edi = c.edi | 0xFFFFFFFFu;  // 001F85B4 or edi, 0xFFFFFFFF
    W32(c.ebp + 0xCu, c.esi);  // 001F85B7 mov [ebp+0x0C], esi
    c.ecx = c.edx;  // 001F85BA mov ecx, edx
    c.edi = c.edi << (c.ecx & 31);  // 001F85BC shl edi, cl
    W32(c.ebp - 0x8u, c.eax);  // 001F85BE mov [ebp-0x08], eax
    c.eax = 0u;  // 001F85C1 xor eax, eax
    W32(c.ebp + 0xCu, R32(c.ebp + 0xCu) - c.edx);  // 001F85C3 sub [ebp+0x0C], edx
    c.edi = ~c.edi;  // 001F85C6 not edi
    W32(c.ebp - 0x4u, c.eax);  // 001F85C8 mov [ebp-0x04], eax
loc_001F85CB:
    c.esi = R32(c.ebx + c.eax * 4);  // 001F85CB mov esi, [ebx+eax*4]
    c.ecx = c.esi;  // 001F85CE mov ecx, esi
    c.ecx = c.ecx & c.edi;  // 001F85D0 and ecx, edi
    W32(c.ebp - 0xCu, c.ecx);  // 001F85D2 mov [ebp-0x0C], ecx
    c.ecx = c.edx;  // 001F85D5 mov ecx, edx
    c.esi = c.esi >> (c.ecx & 31);  // 001F85D7 shr esi, cl
    c.ecx = R32(c.ebp + 0xCu);  // 001F85D9 mov ecx, [ebp+0x0C]
    c.esi = c.esi | R32(c.ebp - 0x4u);  // 001F85DC or esi, [ebp-0x04]
    W32(c.ebx + c.eax * 4, c.esi);  // 001F85DF mov [ebx+eax*4], esi
    c.esi = R32(c.ebp - 0xCu);  // 001F85E2 mov esi, [ebp-0x0C]
    c.esi = c.esi << (c.ecx & 31);  // 001F85E5 shl esi, cl
    c.eax = c.eax + 1u;  // 001F85E7 inc eax
    ua = c.eax; ub = 0x3u;
    W32(c.ebp - 0x4u, c.esi);  // 001F85EB mov [ebp-0x04], esi
    if (int32_t(ua) < int32_t(ub)) goto loc_001F85CB;  // 001F85EE jl 0x001F85CB
    Push(c, 0x2u);  // 001F85F0 push 0x02
    c.eax = Pop(c);  // 001F85F2 pop eax
    c.ecx = c.eax;  // 001F85F3 mov ecx, eax
    c.ecx = c.ecx - R32(c.ebp - 0x8u);  // 001F85F5 sub ecx, [ebp-0x08]
    c.ecx = c.ebx + c.ecx * 4;  // 001F85F8 lea ecx, [ebx+ecx*4]
loc_001F85FB:
    if (int32_t(c.eax) >= int32_t(R32(c.ebp - 0x8u))) {  // 001F85FE jl 0x001F8607
        c.edx = R32(c.ecx);  // 001F8600 mov edx, [ecx]
        W32(c.ebx + c.eax * 4, c.edx);  // 001F8602 mov [ebx+eax*4], edx
        goto loc_001F860B;  // 001F8605 jmp 0x001F860B
    }
    W32(c.ebx + c.eax * 4, R32(c.ebx + c.eax * 4) & 0x0u);  // 001F8607 and dword ptr [ebx+eax*4], 0x00
loc_001F860B:
    c.eax = c.eax - 1u;  // 001F860B dec eax
    c.ecx = c.ecx - 0x4u;  // 001F860C sub ecx, 0x04
    if (int32_t(c.eax) >= 0) goto loc_001F85FB;  // 001F8611 jnl 0x001F85FB
    c.edi = Pop(c);  // 001F8613 pop edi
    c.esi = Pop(c);  // 001F8614 pop esi
    c.ebx = Pop(c);  // 001F8615 pop ebx
    c.esp = c.ebp; c.ebp = Pop(c);  // 001F8616 leave
    return Ret(c);  // 001F8617 ret
}

// CRT_ld12tod: a 12-byte long double converted to a double with the double format record 0x8d1d40 (0x1f8618)
void CRT_ld12tod(X86Context& c) {
    Push(c, 0x8D1D40u);  // 001F8786 push 0x8D1D40
    Push(c, R32(c.esp + 0xCu));  // 001F878B push [esp+0x0C]
    Push(c, R32(c.esp + 0xCu));  // 001F878F push [esp+0x0C]
    CallAt(c, 0x001F8618, 0x001F8798);  // 001F8793 call 0x001F8618
    c.esp = c.esp + 0xCu;  // 001F8798 add esp, 0x0C
    return Ret(c);  // 001F879B ret
}

// CRT_atodbl: a string converted to 12 bytes (0x1f87f6) and then to the double in the first argument (0x1f8786)
void CRT_atodbl(X86Context& c) {
    Push(c, c.ebp);  // 001F87C9 push ebp
    c.ebp = c.esp;  // 001F87CA mov ebp, esp
    c.esp = c.esp - 0x10u;  // 001F87CC sub esp, 0x10
    c.eax = 0u;  // 001F87CF xor eax, eax
    Push(c, c.eax);  // 001F87D1 push eax
    Push(c, c.eax);  // 001F87D2 push eax
    Push(c, c.eax);  // 001F87D3 push eax
    Push(c, c.eax);  // 001F87D4 push eax
    Push(c, R32(c.ebp + 0xCu));  // 001F87D5 push [ebp+0x0C]
    c.eax = c.ebp - 0x4u;  // 001F87D8 lea eax, [ebp-0x04]
    Push(c, c.eax);  // 001F87DB push eax
    c.eax = c.ebp - 0x10u;  // 001F87DC lea eax, [ebp-0x10]
    Push(c, c.eax);  // 001F87DF push eax
    CallAt(c, 0x001F87F6, 0x001F87E5);  // 001F87E0 call 0x001F87F6
    Push(c, R32(c.ebp + 0x8u));  // 001F87E5 push [ebp+0x08]
    c.eax = c.ebp - 0x10u;  // 001F87E8 lea eax, [ebp-0x10]
    Push(c, c.eax);  // 001F87EB push eax
    CallAt(c, 0x001F8786, 0x001F87F1);  // 001F87EC call 0x001F8786
    c.esp = c.esp + 0x24u;  // 001F87F1 add esp, 0x24
    c.esp = c.ebp; c.ebp = Pop(c);  // 001F87F4 leave
    return Ret(c);  // 001F87F5 ret
}

// CRT_DoubleToLd12: a double (second argument) unpacked into the CRT's 12-byte form: its mantissa shifted up with the hidden bit, the exponent rebased (0x7ff for infinities and NaNs) and the sign
void CRT_DoubleToLd12(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 001F953F push ebp
    c.ebp = c.esp;  // 001F9540 mov ebp, esp
    Push(c, c.ecx);  // 001F9542 push ecx
    c.edx = R32(c.ebp + 0xCu);  // 001F9543 mov edx, [ebp+0x0C]
    c.eax = 0u;  // 001F9546 xor eax, eax
    SetLow16(c.eax, uint32_t(R16(c.edx + 0x6u)));  // 001F9548 mov ax, word ptr [edx+0x06]
    Push(c, c.ebx);  // 001F954C push ebx
    Push(c, c.esi);  // 001F954D push esi
    Push(c, c.edi);  // 001F954E push edi
    c.edi = 0x7FFu;  // 001F954F mov edi, 0x7FF
    c.esi = 0x80000000u;  // 001F9554 mov esi, 0x80000000
    W32(c.ebp - 0x4u, c.esi);  // 001F9559 mov [ebp-0x04], esi
    c.ecx = c.eax;  // 001F955C mov ecx, eax
    c.ecx = c.ecx >> 4u;  // 001F955E shr ecx, 0x04
    c.eax = c.eax & 0x8000u;  // 001F9561 and eax, 0x8000
    c.ecx = c.ecx & c.edi;  // 001F9566 and ecx, edi
    W32(c.ebp + 0xCu, c.eax);  // 001F9568 mov [ebp+0x0C], eax
    c.eax = R32(c.edx + 0x4u);  // 001F956B mov eax, [edx+0x04]
    c.edx = R32(c.edx);  // 001F956E mov edx, [edx]
    c.ebx = (c.ecx & 0xFFFF);  // 001F9570 movzx ebx, cx
    c.eax = c.eax & 0xFFFFFu;  // 001F9573 and eax, 0xFFFFF
    if (c.ebx != 0) {  // 001F957A jz 0x001F958F
        if (c.ebx != c.edi) {  // 001F957E jz 0x001F9588
            c.edi = c.ecx + 0x3C00u;  // 001F9580 lea edi, [ecx+0x3C00]
            goto loc_001F95B0;  // 001F9586 jmp 0x001F95B0
        }
        c.edi = 0x7FFFu;  // 001F9588 mov edi, 0x7FFF
        goto loc_001F95B0;  // 001F958D jmp 0x001F95B0
    }
    c.ebx = 0u;  // 001F958F xor ebx, ebx
    if (c.eax != c.ebx) goto loc_001F95A7;  // 001F9593 jnz 0x001F95A7
    if (c.edx != c.ebx) goto loc_001F95A7;  // 001F9597 jnz 0x001F95A7
    c.eax = R32(c.ebp + 0x8u);  // 001F9599 mov eax, [ebp+0x08]
    W32(c.eax + 0x4u, c.ebx);  // 001F959C mov [eax+0x04], ebx
    W32(c.eax, c.ebx);  // 001F959F mov [eax], ebx
    W16(c.eax + 0x8u, uint16_t((c.ebx & 0xFFFF)));  // 001F95A1 mov word ptr [eax+0x08], bx
    goto loc_001F95F4;  // 001F95A5 jmp 0x001F95F4
loc_001F95A7:
    c.edi = c.ecx + 0x3C01u;  // 001F95A7 lea edi, [ecx+0x3C01]
    W32(c.ebp - 0x4u, c.ebx);  // 001F95AD mov [ebp-0x04], ebx
loc_001F95B0:
    c.ecx = c.edx;  // 001F95B0 mov ecx, edx
    c.ecx = c.ecx >> 21u;  // 001F95B2 shr ecx, 0x15
    c.eax = c.eax << 11u;  // 001F95B5 shl eax, 0x0B
    c.ecx = c.ecx | c.eax;  // 001F95B8 or ecx, eax
    c.ecx = c.ecx | R32(c.ebp - 0x4u);  // 001F95BA or ecx, [ebp-0x04]
    c.eax = R32(c.ebp + 0x8u);  // 001F95BD mov eax, [ebp+0x08]
    c.edx = c.edx << 11u;  // 001F95C0 shl edx, 0x0B
    ua = c.esi; ub = c.ecx;
    W32(c.eax + 0x4u, c.ecx);  // 001F95C5 mov [eax+0x04], ecx
    W32(c.eax, c.edx);  // 001F95C8 mov [eax], edx
    if ((ua & ub) != 0) goto loc_001F95EB;  // 001F95CA jnz 0x001F95EB
loc_001F95CC:
    c.ecx = R32(c.eax);  // 001F95CC mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 001F95CE mov edx, [eax+0x04]
    c.ebx = c.ecx;  // 001F95D1 mov ebx, ecx
    c.edx = c.edx << 1u;  // 001F95D3 shl edx, 0x01
    c.ebx = c.ebx >> 31u;  // 001F95D5 shr ebx, 0x1F
    c.edx = c.edx | c.ebx;  // 001F95D8 or edx, ebx
    c.ecx = c.ecx + c.ecx;  // 001F95DA add ecx, ecx
    c.edi = c.edi + 0xFFFFu;  // 001F95DC add edi, 0xFFFF
    ua = c.esi; ub = c.edx;
    W32(c.eax + 0x4u, c.edx);  // 001F95E4 mov [eax+0x04], edx
    W32(c.eax, c.ecx);  // 001F95E7 mov [eax], ecx
    if ((ua & ub) == 0) goto loc_001F95CC;  // 001F95E9 jz 0x001F95CC
loc_001F95EB:
    c.ecx = R32(c.ebp + 0xCu);  // 001F95EB mov ecx, [ebp+0x0C]
    c.ecx = c.ecx | c.edi;  // 001F95EE or ecx, edi
    W16(c.eax + 0x8u, uint16_t((c.ecx & 0xFFFF)));  // 001F95F0 mov word ptr [eax+0x08], cx
loc_001F95F4:
    c.edi = Pop(c);  // 001F95F4 pop edi
    c.esi = Pop(c);  // 001F95F5 pop esi
    c.ebx = Pop(c);  // 001F95F6 pop ebx
    c.esp = c.ebp; c.ebp = Pop(c);  // 001F95F7 leave
    return Ret(c);  // 001F95F8 ret
}

// CRT_DoubleToDecimal: a double converted to the CRT's decimal record: unpacked (0x1f953f) and turned into digits (0x1f9e1c) with the sign and exponent stored
void CRT_DoubleToDecimal(X86Context& c) {
    Push(c, c.ebp);  // 001F95F9 push ebp
    c.ebp = c.esp;  // 001F95FA mov ebp, esp
    c.esp = c.esp - 0x28u;  // 001F95FC sub esp, 0x28
    Push(c, c.esi);  // 001F95FF push esi
    Push(c, c.edi);  // 001F9600 push edi
    c.eax = c.ebp + 0x8u;  // 001F9601 lea eax, [ebp+0x08]
    Push(c, c.eax);  // 001F9604 push eax
    c.eax = c.ebp - 0xCu;  // 001F9605 lea eax, [ebp-0x0C]
    Push(c, c.eax);  // 001F9608 push eax
    CallAt(c, 0x001F953F, 0x001F960E);  // 001F9609 call 0x001F953F
    c.ecx = Pop(c);  // 001F960E pop ecx
    c.ecx = Pop(c);  // 001F960F pop ecx
    c.eax = c.ebp - 0x28u;  // 001F9610 lea eax, [ebp-0x28]
    Push(c, c.eax);  // 001F9613 push eax
    Push(c, 0x0u);  // 001F9614 push 0x00
    Push(c, 0x11u);  // 001F9616 push 0x11
    c.esp = c.esp - 0xCu;  // 001F9618 sub esp, 0x0C
    c.esi = c.ebp - 0xCu;  // 001F961B lea esi, [ebp-0x0C]
    c.edi = c.esp;  // 001F961E mov edi, esp
    { int32_t d = c.df ? -4 : 4; kernel::G<uint32_t>(c.edi) = kernel::G<uint32_t>(c.esi); c.esi += d; c.edi += d; }  // 001F9620 movsd
    { int32_t d = c.df ? -4 : 4; kernel::G<uint32_t>(c.edi) = kernel::G<uint32_t>(c.esi); c.esi += d; c.edi += d; }  // 001F9621 movsd
    { int32_t d = c.df ? -2 : 2; kernel::G<uint16_t>(c.edi) = kernel::G<uint16_t>(c.esi); c.esi += d; c.edi += d; }  // 001F9622 movsw
    CallAt(c, 0x001F9E1C, 0x001F9629);  // 001F9624 call 0x001F9E1C
    c.ecx = R32(c.ebp + 0x10u);  // 001F9629 mov ecx, [ebp+0x10]
    c.edi = R32(c.ebp + 0x14u);  // 001F962C mov edi, [ebp+0x14]
    W32(c.ecx + 0x8u, c.eax);  // 001F962F mov [ecx+0x08], eax
    c.eax = uint32_t(int32_t(int8_t(uint32_t(R8(c.ebp - 0x26u)))));  // 001F9632 movsx eax, byte ptr [ebp-0x26]
    W32(c.ecx, c.eax);  // 001F9636 mov [ecx], eax
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.ebp - 0x28u)))));  // 001F9638 movsx eax, word ptr [ebp-0x28]
    W32(c.ecx + 0x4u, c.eax);  // 001F963C mov [ecx+0x04], eax
    c.eax = c.ebp - 0x24u;  // 001F963F lea eax, [ebp-0x24]
    c.esi = c.edi;  // 001F9642 mov esi, edi
    c.edx = c.eax;  // 001F9644 mov edx, eax
    c.esp = c.esp + 0x18u;  // 001F9646 add esp, 0x18
    c.esi = c.esi - c.edx;  // 001F9649 sub esi, edx
loc_001F964B:
    SetLow8(c.edx, uint32_t(R8(c.eax)));  // 001F964B mov dl, byte ptr [eax]
    W8(c.esi + c.eax * 1, uint8_t((c.edx & 0xFF)));  // 001F964D mov byte ptr [esi+eax*1], dl
    c.eax = c.eax + 1u;  // 001F9650 inc eax
    if ((c.edx & 0xFF) != 0) goto loc_001F964B;  // 001F9653 jnz 0x001F964B
    W32(c.ecx + 0xCu, c.edi);  // 001F9655 mov [ecx+0x0C], edi
    c.edi = Pop(c);  // 001F9658 pop edi
    c.eax = c.ecx;  // 001F9659 mov eax, ecx
    c.esi = Pop(c);  // 001F965B pop esi
    c.esp = c.ebp; c.ebp = Pop(c);  // 001F965C leave
    return Ret(c);  // 001F965D ret
}

// CRT_AddWithCarry: the two words added into the third argument; 1 when the add carried
void CRT_AddWithCarry(X86Context& c) {
    c.edx = R32(c.esp + 0x4u);  // 001F9791 mov edx, [esp+0x04]
    Push(c, c.esi);  // 001F9795 push esi
    c.esi = R32(c.esp + 0xCu);  // 001F9796 mov esi, [esp+0x0C]
    c.ecx = c.edx + c.esi * 1;  // 001F979A lea ecx, [edx+esi*1]
    c.eax = 0u;  // 001F979D xor eax, eax
    if (c.ecx >= c.edx) {  // 001F97A1 jb 0x001F97A7
        if (c.ecx >= c.esi) goto loc_001F97AA;  // 001F97A5 jnb 0x001F97AA
    }
    c.eax = 0u;  // 001F97A7 xor eax, eax
    c.eax = c.eax + 1u;  // 001F97A9 inc eax
loc_001F97AA:
    c.edx = R32(c.esp + 0x10u);  // 001F97AA mov edx, [esp+0x10]
    W32(c.edx, c.ecx);  // 001F97AE mov [edx], ecx
    c.esi = Pop(c);  // 001F97B0 pop esi
    return Ret(c);  // 001F97B1 ret
}

// CRT_Add96: a 96-bit add of the second argument into the first, carries passed up (0x1f9791)
void CRT_Add96(X86Context& c) {
    Push(c, c.esi);  // 001F97B2 push esi
    c.esi = R32(c.esp + 0x8u);  // 001F97B3 mov esi, [esp+0x08]
    Push(c, c.edi);  // 001F97B7 push edi
    c.edi = R32(c.esp + 0x10u);  // 001F97B8 mov edi, [esp+0x10]
    Push(c, c.esi);  // 001F97BC push esi
    Push(c, R32(c.edi));  // 001F97BD push [edi]
    Push(c, R32(c.esi));  // 001F97BF push [esi]
    CallAt(c, 0x001F9791, 0x001F97C6);  // 001F97C1 call 0x001F9791
    c.esp = c.esp + 0xCu;  // 001F97C6 add esp, 0x0C
    if (c.eax == 0) goto loc_001F97E4;  // 001F97CB jz 0x001F97E4
    c.eax = c.esi + 0x4u;  // 001F97CD lea eax, [esi+0x04]
    Push(c, c.eax);  // 001F97D0 push eax
    Push(c, 0x1u);  // 001F97D1 push 0x01
    Push(c, R32(c.eax));  // 001F97D3 push [eax]
    CallAt(c, 0x001F9791, 0x001F97DA);  // 001F97D5 call 0x001F9791
    c.esp = c.esp + 0xCu;  // 001F97DA add esp, 0x0C
    if (c.eax == 0) goto loc_001F97E4;  // 001F97DF jz 0x001F97E4
    W32(c.esi + 0x8u, R32(c.esi + 0x8u) + 1u);  // 001F97E1 inc [esi+0x08]
loc_001F97E4:
    c.eax = c.esi + 0x4u;  // 001F97E4 lea eax, [esi+0x04]
    Push(c, c.eax);  // 001F97E7 push eax
    Push(c, R32(c.edi + 0x4u));  // 001F97E8 push [edi+0x04]
    Push(c, R32(c.eax));  // 001F97EB push [eax]
    CallAt(c, 0x001F9791, 0x001F97F2);  // 001F97ED call 0x001F9791
    c.esp = c.esp + 0xCu;  // 001F97F2 add esp, 0x0C
    if (c.eax != 0) {  // 001F97F7 jz 0x001F97FC
        W32(c.esi + 0x8u, R32(c.esi + 0x8u) + 1u);  // 001F97F9 inc [esi+0x08]
    }
    c.eax = c.esi + 0x8u;  // 001F97FC lea eax, [esi+0x08]
    Push(c, c.eax);  // 001F97FF push eax
    Push(c, R32(c.edi + 0x8u));  // 001F9800 push [edi+0x08]
    Push(c, R32(c.eax));  // 001F9803 push [eax]
    CallAt(c, 0x001F9791, 0x001F980A);  // 001F9805 call 0x001F9791
    c.esp = c.esp + 0xCu;  // 001F980A add esp, 0x0C
    c.edi = Pop(c);  // 001F980D pop edi
    c.esi = Pop(c);  // 001F980E pop esi
    return Ret(c);  // 001F980F ret
}

// CRT_Shr96: a 96-bit number (three words) shifted right by one bit in place
void CRT_Shr96(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 001F983E mov eax, [esp+0x04]
    c.edx = R32(c.eax + 0x8u);  // 001F9842 mov edx, [eax+0x08]
    c.ecx = R32(c.eax + 0x4u);  // 001F9845 mov ecx, [eax+0x04]
    Push(c, c.esi);  // 001F9848 push esi
    Push(c, c.edi);  // 001F9849 push edi
    c.edi = c.ecx;  // 001F984A mov edi, ecx
    c.esi = c.edx;  // 001F984C mov esi, edx
    c.ecx = c.ecx >> 1u;  // 001F984E shr ecx, 0x01
    c.esi = c.esi << 31u;  // 001F9850 shl esi, 0x1F
    c.ecx = c.ecx | c.esi;  // 001F9853 or ecx, esi
    W32(c.eax + 0x4u, c.ecx);  // 001F9855 mov [eax+0x04], ecx
    c.ecx = R32(c.eax);  // 001F9858 mov ecx, [eax]
    c.edi = c.edi << 31u;  // 001F985A shl edi, 0x1F
    c.ecx = c.ecx >> 1u;  // 001F985D shr ecx, 0x01
    c.ecx = c.ecx | c.edi;  // 001F985F or ecx, edi
    c.edx = c.edx >> 1u;  // 001F9861 shr edx, 0x01
    c.edi = Pop(c);  // 001F9863 pop edi
    W32(c.eax + 0x8u, c.edx);  // 001F9864 mov [eax+0x08], edx
    W32(c.eax, c.ecx);  // 001F9867 mov [eax], ecx
    c.esi = Pop(c);  // 001F9869 pop esi
    return Ret(c);  // 001F986A ret
}

// CRT_DigitsToLd12: a run of decimal digits (bytes 0..9) turned into a 12-byte long double: each multiplied in by 10 (0x1f9810, 0x1f97b2), then normalised with the exponent 0x404e
void CRT_DigitsToLd12(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 001F986B push ebp
    c.ebp = c.esp;  // 001F986C mov ebp, esp
    c.esp = c.esp - 0x10u;  // 001F986E sub esp, 0x10
    c.eax = R32(c.ebp + 0xCu);  // 001F9871 mov eax, [ebp+0x0C]
    Push(c, c.ebx);  // 001F9874 push ebx
    c.ebx = R32(c.ebp + 0x10u);  // 001F9875 mov ebx, [ebp+0x10]
    c.edx = 0u;  // 001F9878 xor edx, edx
    ua = c.eax; ub = c.edx;
    Push(c, c.esi);  // 001F987C push esi
    Push(c, c.edi);  // 001F987D push edi
    W32(c.ebp - 0x4u, 0x404Eu);  // 001F987E mov dword ptr [ebp-0x04], 0x404E
    W32(c.ebx, c.edx);  // 001F9885 mov [ebx], edx
    W32(c.ebx + 0x4u, c.edx);  // 001F9887 mov [ebx+0x04], edx
    W32(c.ebx + 0x8u, c.edx);  // 001F988A mov [ebx+0x08], edx
    if (ua <= ub) goto loc_001F98DE;  // 001F988D jbe 0x001F98DE
    W32(c.ebp + 0x10u, c.eax);  // 001F988F mov [ebp+0x10], eax
loc_001F9892:
    c.esi = c.ebx;  // 001F9892 mov esi, ebx
    c.edi = c.ebp - 0x10u;  // 001F9894 lea edi, [ebp-0x10]
    { int32_t d = c.df ? -4 : 4; kernel::G<uint32_t>(c.edi) = kernel::G<uint32_t>(c.esi); c.esi += d; c.edi += d; }  // 001F9897 movsd
    { int32_t d = c.df ? -4 : 4; kernel::G<uint32_t>(c.edi) = kernel::G<uint32_t>(c.esi); c.esi += d; c.edi += d; }  // 001F9898 movsd
    Push(c, c.ebx);  // 001F9899 push ebx
    { int32_t d = c.df ? -4 : 4; kernel::G<uint32_t>(c.edi) = kernel::G<uint32_t>(c.esi); c.esi += d; c.edi += d; }  // 001F989A movsd
    CallAt(c, 0x001F9810, 0x001F98A0);  // 001F989B call 0x001F9810
    Push(c, c.ebx);  // 001F98A0 push ebx
    CallAt(c, 0x001F9810, 0x001F98A6);  // 001F98A1 call 0x001F9810
    c.eax = c.ebp - 0x10u;  // 001F98A6 lea eax, [ebp-0x10]
    Push(c, c.eax);  // 001F98A9 push eax
    Push(c, c.ebx);  // 001F98AA push ebx
    CallAt(c, 0x001F97B2, 0x001F98B0);  // 001F98AB call 0x001F97B2
    Push(c, c.ebx);  // 001F98B0 push ebx
    CallAt(c, 0x001F9810, 0x001F98B6);  // 001F98B1 call 0x001F9810
    c.eax = R32(c.ebp + 0x8u);  // 001F98B6 mov eax, [ebp+0x08]
    c.eax = uint32_t(int32_t(int8_t(uint32_t(R8(c.eax)))));  // 001F98B9 movsx eax, byte ptr [eax]
    W32(c.ebp - 0xCu, R32(c.ebp - 0xCu) & 0x0u);  // 001F98BC and dword ptr [ebp-0x0C], 0x00
    W32(c.ebp - 0x8u, R32(c.ebp - 0x8u) & 0x0u);  // 001F98C0 and dword ptr [ebp-0x08], 0x00
    W32(c.ebp - 0x10u, c.eax);  // 001F98C4 mov [ebp-0x10], eax
    c.eax = c.ebp - 0x10u;  // 001F98C7 lea eax, [ebp-0x10]
    Push(c, c.eax);  // 001F98CA push eax
    Push(c, c.ebx);  // 001F98CB push ebx
    CallAt(c, 0x001F97B2, 0x001F98D1);  // 001F98CC call 0x001F97B2
    c.esp = c.esp + 0x1Cu;  // 001F98D1 add esp, 0x1C
    W32(c.ebp + 0x8u, R32(c.ebp + 0x8u) + 1u);  // 001F98D4 inc [ebp+0x08]
    W32(c.ebp + 0x10u, R32(c.ebp + 0x10u) - 1u);  // 001F98D7 dec [ebp+0x10]
    if (R32(c.ebp + 0x10u) != 0) goto loc_001F9892;  // 001F98DA jnz 0x001F9892
    c.edx = 0u;  // 001F98DC xor edx, edx
loc_001F98DE:
    if (R32(c.ebx + 0x8u) != c.edx) goto loc_001F9912;  // 001F98E1 jnz 0x001F9912
    c.edi = R32(c.ebx + 0x8u);  // 001F98E3 mov edi, [ebx+0x08]
loc_001F98E6:
    c.ecx = R32(c.ebx + 0x4u);  // 001F98E6 mov ecx, [ebx+0x04]
    W32(c.ebp - 0x4u, R32(c.ebp - 0x4u) + 0xFFF0u);  // 001F98E9 add dword ptr [ebp-0x04], 0xFFF0
    c.eax = c.ecx;  // 001F98F0 mov eax, ecx
    c.eax = c.eax >> 16u;  // 001F98F2 shr eax, 0x10
    c.edi = c.eax;  // 001F98F5 mov edi, eax
    c.eax = R32(c.ebx);  // 001F98F7 mov eax, [ebx]
    c.esi = c.eax;  // 001F98F9 mov esi, eax
    c.esi = c.esi >> 16u;  // 001F98FB shr esi, 0x10
    c.ecx = c.ecx << 16u;  // 001F98FE shl ecx, 0x10
    c.esi = c.esi | c.ecx;  // 001F9901 or esi, ecx
    c.eax = c.eax << 16u;  // 001F9903 shl eax, 0x10
    ua = c.edi; ub = c.edx;
    W32(c.ebx + 0x4u, c.esi);  // 001F9908 mov [ebx+0x04], esi
    W32(c.ebx, c.eax);  // 001F990B mov [ebx], eax
    if (ua == ub) goto loc_001F98E6;  // 001F990D jz 0x001F98E6
    W32(c.ebx + 0x8u, c.edi);  // 001F990F mov [ebx+0x08], edi
loc_001F9912:
    c.esi = 0x8000u;  // 001F9912 mov esi, 0x8000
    goto loc_001F9927;  // 001F9917 jmp 0x001F9927
loc_001F9919:
    Push(c, c.ebx);  // 001F9919 push ebx
    CallAt(c, 0x001F9810, 0x001F991F);  // 001F991A call 0x001F9810
    W32(c.ebp - 0x4u, R32(c.ebp - 0x4u) + 0xFFFFu);  // 001F991F add dword ptr [ebp-0x04], 0xFFFF
    c.ecx = Pop(c);  // 001F9926 pop ecx
loc_001F9927:
    if ((R32(c.ebx + 0x8u) & c.esi) == 0) goto loc_001F9919;  // 001F992A jz 0x001F9919
    SetLow16(c.eax, uint32_t(R16(c.ebp - 0x4u)));  // 001F992C mov ax, word ptr [ebp-0x04]
    c.edi = Pop(c);  // 001F9930 pop edi
    c.esi = Pop(c);  // 001F9931 pop esi
    W16(c.ebx + 0xAu, uint16_t((c.eax & 0xFFFF)));  // 001F9932 mov word ptr [ebx+0x0A], ax
    c.ebx = Pop(c);  // 001F9936 pop ebx
    c.esp = c.ebp; c.ebp = Pop(c);  // 001F9937 leave
    return Ret(c);  // 001F9938 ret
}

// CRT_MultiplyPow10: a 12-byte long double multiplied by ten to the power given, from the CRT's power tables (0x8d1dc8, negative from 0x8d1f28) through 0x1f9939
void CRT_MultiplyPow10(X86Context& c) {
    Push(c, c.ebp);  // 001F9B5B push ebp
    c.ebp = c.esp;  // 001F9B5C mov ebp, esp
    c.esp = c.esp - 0xCu;  // 001F9B5E sub esp, 0x0C
    Push(c, c.ebx);  // 001F9B61 push ebx
    c.ebx = 0x8D1DC8u;  // 001F9B62 mov ebx, 0x8D1DC8
    c.ecx = 0u;  // 001F9B67 xor ecx, ecx
    c.ebx = c.ebx - 0x60u;  // 001F9B69 sub ebx, 0x60
    if (R32(c.ebp + 0xCu) == c.ecx) goto loc_001F9BCE;  // 001F9B6F jz 0x001F9BCE
    if (int32_t(R32(c.ebp + 0xCu)) < int32_t(c.ecx)) {  // 001F9B71 jnl 0x001F9B7E
        W32(c.ebp + 0xCu, 0u - R32(c.ebp + 0xCu));  // 001F9B73 neg [ebp+0x0C]
        c.ebx = 0x8D1F28u;  // 001F9B76 mov ebx, 0x8D1F28
        c.ebx = c.ebx - 0x60u;  // 001F9B7B sub ebx, 0x60
    }
    if (R32(c.ebp + 0x10u) == c.ecx) {  // 001F9B81 jnz 0x001F9B89
        c.eax = R32(c.ebp + 0x8u);  // 001F9B83 mov eax, [ebp+0x08]
        W16(c.eax, uint16_t((c.ecx & 0xFFFF)));  // 001F9B86 mov word ptr [eax], cx
    }
    if (R32(c.ebp + 0xCu) == c.ecx) goto loc_001F9BCE;  // 001F9B8C jz 0x001F9BCE
    Push(c, c.esi);  // 001F9B8E push esi
    Push(c, c.edi);  // 001F9B8F push edi
loc_001F9B90:
    c.eax = R32(c.ebp + 0xCu);  // 001F9B90 mov eax, [ebp+0x0C]
    W32(c.ebp + 0xCu, uint32_t(int32_t(R32(c.ebp + 0xCu)) >> 3u));  // 001F9B93 sar dword ptr [ebp+0x0C], 0x03
    c.eax = c.eax & 0x7u;  // 001F9B97 and eax, 0x07
    c.ebx = c.ebx + 0x54u;  // 001F9B9A add ebx, 0x54
    if (c.eax != c.ecx) {  // 001F9B9F jz 0x001F9BC7
        c.eax = c.eax + c.eax * 2;  // 001F9BA1 lea eax, [eax+eax*2]
        c.esi = c.ebx + c.eax * 4;  // 001F9BA4 lea esi, [ebx+eax*4]
        if (uint32_t(R16(c.esi)) >= 0x8000u) {  // 001F9BAC jb 0x001F9BBA
            c.edi = c.ebp - 0xCu;  // 001F9BAE lea edi, [ebp-0x0C]
            { int32_t d = c.df ? -4 : 4; kernel::G<uint32_t>(c.edi) = kernel::G<uint32_t>(c.esi); c.esi += d; c.edi += d; }  // 001F9BB1 movsd
            { int32_t d = c.df ? -4 : 4; kernel::G<uint32_t>(c.edi) = kernel::G<uint32_t>(c.esi); c.esi += d; c.edi += d; }  // 001F9BB2 movsd
            { int32_t d = c.df ? -4 : 4; kernel::G<uint32_t>(c.edi) = kernel::G<uint32_t>(c.esi); c.esi += d; c.edi += d; }  // 001F9BB3 movsd
            W32(c.ebp - 0xAu, R32(c.ebp - 0xAu) - 1u);  // 001F9BB4 dec [ebp-0x0A]
            c.esi = c.ebp - 0xCu;  // 001F9BB7 lea esi, [ebp-0x0C]
        }
        Push(c, c.esi);  // 001F9BBA push esi
        Push(c, R32(c.ebp + 0x8u));  // 001F9BBB push [ebp+0x08]
        CallAt(c, 0x001F9939, 0x001F9BC3);  // 001F9BBE call 0x001F9939
        c.ecx = Pop(c);  // 001F9BC3 pop ecx
        c.ecx = Pop(c);  // 001F9BC4 pop ecx
        c.ecx = 0u;  // 001F9BC5 xor ecx, ecx
    }
    if (R32(c.ebp + 0xCu) != c.ecx) goto loc_001F9B90;  // 001F9BCA jnz 0x001F9B90
    c.edi = Pop(c);  // 001F9BCC pop edi
    c.esi = Pop(c);  // 001F9BCD pop esi
loc_001F9BCE:
    c.ebx = Pop(c);  // 001F9BCE pop ebx
    c.esp = c.ebp; c.ebp = Pop(c);  // 001F9BCF leave
    return Ret(c);  // 001F9BD0 ret
}

// CRT_Ld12ToDecimal: a 12-byte long double converted to the CRT's decimal record: its digits from multiplying by powers of ten (0x1f9b5b) and shifting out (0x1f9810, 0x1f983e, 0x1f97b2), rounded at the digit count asked for
void CRT_Ld12ToDecimal(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 001F9E1C push ebp
    c.ebp = c.esp;  // 001F9E1D mov ebp, esp
    c.esp = c.esp - 0x2Cu;  // 001F9E1F sub esp, 0x2C
    c.eax = R32(c.ebp + 0x10u);  // 001F9E22 mov eax, [ebp+0x10]
    Push(c, c.ebx);  // 001F9E25 push ebx
    c.ebx = R32(c.ebp + 0x1Cu);  // 001F9E26 mov ebx, [ebp+0x1C]
    Push(c, c.esi);  // 001F9E29 push esi
    c.ecx = c.eax;  // 001F9E2A mov ecx, eax
    c.esi = 0x7FFFu;  // 001F9E2C mov esi, 0x7FFF
    c.ecx = c.ecx & 0x8000u;  // 001F9E31 and ecx, 0x8000
    c.eax = c.eax & c.esi;  // 001F9E37 and eax, esi
    ua = (c.ecx & 0xFFFF);
    Push(c, c.edi);  // 001F9E3C push edi
    W8(c.ebp - 0x20u, uint8_t(0xCCu));  // 001F9E3D mov byte ptr [ebp-0x20], 0xCC
    W8(c.ebp - 0x1Fu, uint8_t(0xCCu));  // 001F9E41 mov byte ptr [ebp-0x1F], 0xCC
    W8(c.ebp - 0x1Eu, uint8_t(0xCCu));  // 001F9E45 mov byte ptr [ebp-0x1E], 0xCC
    W8(c.ebp - 0x1Du, uint8_t(0xCCu));  // 001F9E49 mov byte ptr [ebp-0x1D], 0xCC
    W8(c.ebp - 0x1Cu, uint8_t(0xCCu));  // 001F9E4D mov byte ptr [ebp-0x1C], 0xCC
    W8(c.ebp - 0x1Bu, uint8_t(0xCCu));  // 001F9E51 mov byte ptr [ebp-0x1B], 0xCC
    W8(c.ebp - 0x1Au, uint8_t(0xCCu));  // 001F9E55 mov byte ptr [ebp-0x1A], 0xCC
    W8(c.ebp - 0x19u, uint8_t(0xCCu));  // 001F9E59 mov byte ptr [ebp-0x19], 0xCC
    W8(c.ebp - 0x18u, uint8_t(0xCCu));  // 001F9E5D mov byte ptr [ebp-0x18], 0xCC
    W8(c.ebp - 0x17u, uint8_t(0xCCu));  // 001F9E61 mov byte ptr [ebp-0x17], 0xCC
    W8(c.ebp - 0x16u, uint8_t(0xFBu));  // 001F9E65 mov byte ptr [ebp-0x16], 0xFB
    W8(c.ebp - 0x15u, uint8_t(0x3Fu));  // 001F9E69 mov byte ptr [ebp-0x15], 0x3F
    W32(c.ebp - 0x4u, 0x1u);  // 001F9E6D mov dword ptr [ebp-0x04], 0x01
    c.edx = c.eax;  // 001F9E74 mov edx, eax
    if (ua != 0) {  // 001F9E76 jz 0x001F9E7E
        W8(c.ebx + 0x2u, uint8_t(0x2Du));  // 001F9E78 mov byte ptr [ebx+0x02], 0x2D
        goto loc_001F9E82;  // 001F9E7C jmp 0x001F9E82
    }
    W8(c.ebx + 0x2u, uint8_t(0x20u));  // 001F9E7E mov byte ptr [ebx+0x02], 0x20
loc_001F9E82:
    ua = (c.edx & 0xFFFF);
    c.edi = R32(c.ebp + 0xCu);  // 001F9E85 mov edi, [ebp+0x0C]
    if (ua != 0) goto loc_001F9E97;  // 001F9E88 jnz 0x001F9E97
    if (c.edi != 0) goto loc_001F9E97;  // 001F9E8C jnz 0x001F9E97
    if (R32(c.ebp + 0x8u) == c.edi) goto loc_001F9F83;  // 001F9E91 jz 0x001F9F83
loc_001F9E97:
    if ((c.edx & 0xFFFF) != (c.esi & 0xFFFF)) goto loc_001F9F0D;  // 001F9E9A jnz 0x001F9F0D
    c.eax = 0x80000000u;  // 001F9E9C mov eax, 0x80000000
    ua = c.edi; ub = c.eax;
    W16(c.ebx, uint16_t(0x1u));  // 001F9EA3 mov word ptr [ebx], 0x01
    if (ua == ub) {  // 001F9EA8 jnz 0x001F9EB0
        if (R32(c.ebp + 0x8u) == 0x0u) goto loc_001F9EBF;  // 001F9EAE jz 0x001F9EBF
    }
    if ((c.edi & 0x40000000u) != 0) goto loc_001F9EBF;  // 001F9EB6 jnz 0x001F9EBF
    c.esi = 0x8286A4u;  // 001F9EB8 mov esi, 0x8286A4
    goto loc_001F9F00;  // 001F9EBD jmp 0x001F9F00
loc_001F9EBF:
    if ((c.ecx & 0xFFFF) == 0) goto loc_001F9ED9;  // 001F9EC2 jz 0x001F9ED9
    if (c.edi != 0xC0000000u) goto loc_001F9ED9;  // 001F9ECA jnz 0x001F9ED9
    if (R32(c.ebp + 0x8u) != 0x0u) goto loc_001F9EFB;  // 001F9ED0 jnz 0x001F9EFB
    c.esi = 0x82869Cu;  // 001F9ED2 mov esi, 0x82869C
    goto loc_001F9EE8;  // 001F9ED7 jmp 0x001F9EE8
loc_001F9ED9:
    if (c.edi != c.eax) goto loc_001F9EFB;  // 001F9EDB jnz 0x001F9EFB
    if (R32(c.ebp + 0x8u) != 0x0u) goto loc_001F9EFB;  // 001F9EE1 jnz 0x001F9EFB
    c.esi = 0x828694u;  // 001F9EE3 mov esi, 0x828694
loc_001F9EE8:
    c.edi = c.ebx + 0x4u;  // 001F9EE8 lea edi, [ebx+0x04]
    { int32_t d = c.df ? -4 : 4; kernel::G<uint32_t>(c.edi) = kernel::G<uint32_t>(c.esi); c.esi += d; c.edi += d; }  // 001F9EEB movsd
    { int32_t d = c.df ? -2 : 2; kernel::G<uint16_t>(c.edi) = kernel::G<uint16_t>(c.esi); c.esi += d; c.edi += d; }  // 001F9EEC movsw
    W8(c.ebx + 0x3u, uint8_t(0x5u));  // 001F9EEE mov byte ptr [ebx+0x03], 0x05
loc_001F9EF2:
    W32(c.ebp - 0x4u, R32(c.ebp - 0x4u) & 0x0u);  // 001F9EF2 and dword ptr [ebp-0x04], 0x00
    goto loc_001FA065;  // 001F9EF6 jmp 0x001FA065
loc_001F9EFB:
    c.esi = 0x82868Cu;  // 001F9EFB mov esi, 0x82868C
loc_001F9F00:
    c.edi = c.ebx + 0x4u;  // 001F9F00 lea edi, [ebx+0x04]
    { int32_t d = c.df ? -4 : 4; kernel::G<uint32_t>(c.edi) = kernel::G<uint32_t>(c.esi); c.esi += d; c.edi += d; }  // 001F9F03 movsd
    { int32_t d = c.df ? -2 : 2; kernel::G<uint16_t>(c.edi) = kernel::G<uint16_t>(c.esi); c.esi += d; c.edi += d; }  // 001F9F04 movsw
    { int32_t d = c.df ? -1 : 1; kernel::G<uint8_t>(c.edi) = kernel::G<uint8_t>(c.esi); c.esi += d; c.edi += d; }  // 001F9F06 movsb
    W8(c.ebx + 0x3u, uint8_t(0x6u));  // 001F9F07 mov byte ptr [ebx+0x03], 0x06
    goto loc_001F9EF2;  // 001F9F0B jmp 0x001F9EF2
loc_001F9F0D:
    c.eax = (c.edx & 0xFFFF);  // 001F9F0D movzx eax, dx
    c.esi = c.eax;  // 001F9F10 mov esi, eax
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x4D10u));  // 001F9F12 imul eax, eax, 0x4D10
    W16(c.ebp - 0x14u, uint16_t(uint32_t(R16(c.ebp - 0x14u)) & 0x0u));  // 001F9F18 and word ptr [ebp-0x14], 0x00
    c.ecx = c.edi;  // 001F9F1D mov ecx, edi
    c.ecx = c.ecx >> 24u;  // 001F9F1F shr ecx, 0x18
    c.esi = c.esi >> 8u;  // 001F9F22 shr esi, 0x08
    c.ecx = c.esi + c.ecx * 2;  // 001F9F25 lea ecx, [esi+ecx*2]
    c.ecx = uint32_t(uint32_t(c.ecx) * uint32_t(0x4Du));  // 001F9F28 imul ecx, ecx, 0x4D
    c.esi = c.ecx + c.eax * 1 - 0x134312F4u;  // 001F9F2B lea esi, [ecx+eax*1-0x134312F4]
    c.eax = R32(c.ebp + 0x8u);  // 001F9F32 mov eax, [ebp+0x08]
    W32(c.ebp - 0x12u, c.eax);  // 001F9F35 mov [ebp-0x12], eax
    c.esi = uint32_t(int32_t(c.esi) >> 16u);  // 001F9F38 sar esi, 0x10
    c.eax = uint32_t(int32_t(int16_t((c.esi & 0xFFFF))));  // 001F9F3B movsx eax, si
    c.eax = 0u - c.eax;  // 001F9F3E neg eax
    Push(c, 0x1u);  // 001F9F40 push 0x01
    Push(c, c.eax);  // 001F9F42 push eax
    c.eax = c.ebp - 0x14u;  // 001F9F43 lea eax, [ebp-0x14]
    Push(c, c.eax);  // 001F9F46 push eax
    W16(c.ebp - 0xAu, uint16_t((c.edx & 0xFFFF)));  // 001F9F47 mov word ptr [ebp-0x0A], dx
    W32(c.ebp - 0xEu, c.edi);  // 001F9F4B mov [ebp-0x0E], edi
    CallAt(c, 0x001F9B5B, 0x001F9F53);  // 001F9F4E call 0x001F9B5B
    c.esp = c.esp + 0xCu;  // 001F9F53 add esp, 0x0C
    if (uint32_t(R16(c.ebp - 0xAu)) >= 0x3FFFu) {  // 001F9F5C jb 0x001F9F6E
        c.eax = c.ebp - 0x20u;  // 001F9F5E lea eax, [ebp-0x20]
        Push(c, c.eax);  // 001F9F61 push eax
        c.eax = c.ebp - 0x14u;  // 001F9F62 lea eax, [ebp-0x14]
        Push(c, c.eax);  // 001F9F65 push eax
        c.esi = c.esi + 1u;  // 001F9F66 inc esi
        CallAt(c, 0x001F9939, 0x001F9F6C);  // 001F9F67 call 0x001F9939
        c.ecx = Pop(c);  // 001F9F6C pop ecx
        c.ecx = Pop(c);  // 001F9F6D pop ecx
    }
    ua = uint32_t(R8(c.ebp + 0x18u)); ub = 0x1u;
    c.edi = R32(c.ebp + 0x14u);  // 001F9F72 mov edi, [ebp+0x14]
    W16(c.ebx, uint16_t((c.esi & 0xFFFF)));  // 001F9F75 mov word ptr [ebx], si
    if ((ua & ub) == 0) goto loc_001F9F8C;  // 001F9F78 jz 0x001F9F8C
    c.eax = uint32_t(int32_t(int16_t((c.esi & 0xFFFF))));  // 001F9F7A movsx eax, si
    c.edi = c.edi + c.eax;  // 001F9F7D add edi, eax
    if (int32_t(c.edi) > 0) goto loc_001F9F8C;  // 001F9F81 jnle 0x001F9F8C
loc_001F9F83:
    W8(c.ebx + 0x4u, uint8_t(0x30u));  // 001F9F83 mov byte ptr [ebx+0x04], 0x30
    goto loc_001FA07E;  // 001F9F87 jmp 0x001FA07E
loc_001F9F8C:
    if (int32_t(c.edi) > int32_t(0x15u)) {  // 001F9F8F jle 0x001F9F94
        Push(c, 0x15u);  // 001F9F91 push 0x15
        c.edi = Pop(c);  // 001F9F93 pop edi
    }
    c.esi = uint32_t(R16(c.ebp - 0xAu));  // 001F9F94 movzx esi, word ptr [ebp-0x0A]
    c.esi = c.esi - 0x3FFEu;  // 001F9F98 sub esi, 0x3FFE
    W16(c.ebp - 0xAu, uint16_t(uint32_t(R16(c.ebp - 0xAu)) & 0x0u));  // 001F9F9E and word ptr [ebp-0x0A], 0x00
    W32(c.ebp + 0x10u, 0x8u);  // 001F9FA3 mov dword ptr [ebp+0x10], 0x08
loc_001F9FAA:
    c.eax = c.ebp - 0x14u;  // 001F9FAA lea eax, [ebp-0x14]
    Push(c, c.eax);  // 001F9FAD push eax
    CallAt(c, 0x001F9810, 0x001F9FB3);  // 001F9FAE call 0x001F9810
    W32(c.ebp + 0x10u, R32(c.ebp + 0x10u) - 1u);  // 001F9FB3 dec [ebp+0x10]
    ua = R32(c.ebp + 0x10u);
    c.ecx = Pop(c);  // 001F9FB6 pop ecx
    if (ua != 0) goto loc_001F9FAA;  // 001F9FB7 jnz 0x001F9FAA
    if (int32_t(c.esi) >= 0) goto loc_001F9FD4;  // 001F9FBB jnl 0x001F9FD4
    c.esi = 0u - c.esi;  // 001F9FBD neg esi
    c.esi = c.esi & 0xFFu;  // 001F9FBF and esi, 0xFF
    if (int32_t(c.esi) <= 0) goto loc_001F9FD4;  // 001F9FC5 jle 0x001F9FD4
loc_001F9FC7:
    c.eax = c.ebp - 0x14u;  // 001F9FC7 lea eax, [ebp-0x14]
    Push(c, c.eax);  // 001F9FCA push eax
    CallAt(c, 0x001F983E, 0x001F9FD0);  // 001F9FCB call 0x001F983E
    c.esi = c.esi - 1u;  // 001F9FD0 dec esi
    ua = c.esi;
    c.ecx = Pop(c);  // 001F9FD1 pop ecx
    if (ua != 0) goto loc_001F9FC7;  // 001F9FD2 jnz 0x001F9FC7
loc_001F9FD4:
    c.ecx = c.edi + 0x1u;  // 001F9FD4 lea ecx, [edi+0x01]
    ua = c.ecx;
    c.eax = c.ebx + 0x4u;  // 001F9FD9 lea eax, [ebx+0x04]
    W32(c.ebp + 0x10u, c.eax);  // 001F9FDC mov [ebp+0x10], eax
    if (int32_t(ua) <= 0) goto loc_001FA031;  // 001F9FDF jle 0x001FA031
    W32(c.ebp - 0x8u, c.ecx);  // 001F9FE1 mov [ebp-0x08], ecx
loc_001F9FE4:
    c.esi = c.ebp - 0x14u;  // 001F9FE4 lea esi, [ebp-0x14]
    c.edi = c.ebp - 0x2Cu;  // 001F9FE7 lea edi, [ebp-0x2C]
    { int32_t d = c.df ? -4 : 4; kernel::G<uint32_t>(c.edi) = kernel::G<uint32_t>(c.esi); c.esi += d; c.edi += d; }  // 001F9FEA movsd
    { int32_t d = c.df ? -4 : 4; kernel::G<uint32_t>(c.edi) = kernel::G<uint32_t>(c.esi); c.esi += d; c.edi += d; }  // 001F9FEB movsd
    c.eax = c.ebp - 0x14u;  // 001F9FEC lea eax, [ebp-0x14]
    Push(c, c.eax);  // 001F9FEF push eax
    { int32_t d = c.df ? -4 : 4; kernel::G<uint32_t>(c.edi) = kernel::G<uint32_t>(c.esi); c.esi += d; c.edi += d; }  // 001F9FF0 movsd
    CallAt(c, 0x001F9810, 0x001F9FF6);  // 001F9FF1 call 0x001F9810
    c.eax = c.ebp - 0x14u;  // 001F9FF6 lea eax, [ebp-0x14]
    Push(c, c.eax);  // 001F9FF9 push eax
    CallAt(c, 0x001F9810, 0x001F9FFF);  // 001F9FFA call 0x001F9810
    c.eax = c.ebp - 0x2Cu;  // 001F9FFF lea eax, [ebp-0x2C]
    Push(c, c.eax);  // 001FA002 push eax
    c.eax = c.ebp - 0x14u;  // 001FA003 lea eax, [ebp-0x14]
    Push(c, c.eax);  // 001FA006 push eax
    CallAt(c, 0x001F97B2, 0x001FA00C);  // 001FA007 call 0x001F97B2
    c.eax = c.ebp - 0x14u;  // 001FA00C lea eax, [ebp-0x14]
    Push(c, c.eax);  // 001FA00F push eax
    CallAt(c, 0x001F9810, 0x001FA015);  // 001FA010 call 0x001F9810
    SetLow8(c.eax, uint32_t(R8(c.ebp - 0x9u)));  // 001FA015 mov al, byte ptr [ebp-0x09]
    c.ecx = R32(c.ebp + 0x10u);  // 001FA018 mov ecx, [ebp+0x10]
    SetLow8(c.eax, (c.eax & 0xFF) + 0x30u);  // 001FA01B add al, 0x30
    c.esp = c.esp + 0x14u;  // 001FA01D add esp, 0x14
    W32(c.ebp + 0x10u, R32(c.ebp + 0x10u) + 1u);  // 001FA020 inc [ebp+0x10]
    W32(c.ebp - 0x8u, R32(c.ebp - 0x8u) - 1u);  // 001FA023 dec [ebp-0x08]
    ua = R32(c.ebp - 0x8u);
    W8(c.ecx, uint8_t((c.eax & 0xFF)));  // 001FA026 mov byte ptr [ecx], al
    W8(c.ebp - 0x9u, uint8_t(0x0u));  // 001FA028 mov byte ptr [ebp-0x09], 0x00
    if (ua != 0) goto loc_001F9FE4;  // 001FA02C jnz 0x001F9FE4
    c.eax = R32(c.ebp + 0x10u);  // 001FA02E mov eax, [ebp+0x10]
loc_001FA031:
    c.eax = c.eax - 1u;  // 001FA031 dec eax
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 001FA032 mov cl, byte ptr [eax]
    c.eax = c.eax - 1u;  // 001FA034 dec eax
    ua = (c.ecx & 0xFF); ub = 0x35u;
    c.ecx = c.ebx + 0x4u;  // 001FA038 lea ecx, [ebx+0x04]
    if (int8_t(ua) < int8_t(ub)) goto loc_001FA073;  // 001FA03B jl 0x001FA073
    goto loc_001FA048;  // 001FA03D jmp 0x001FA048
loc_001FA03F:
    if (uint32_t(R8(c.eax)) != 0x39u) goto loc_001FA04C;  // 001FA042 jnz 0x001FA04C
    W8(c.eax, uint8_t(0x30u));  // 001FA044 mov byte ptr [eax], 0x30
    c.eax = c.eax - 1u;  // 001FA047 dec eax
loc_001FA048:
    if (c.eax >= c.ecx) goto loc_001FA03F;  // 001FA04A jnb 0x001FA03F
loc_001FA04C:
    if (c.eax < c.ecx) {  // 001FA04E jnb 0x001FA054
        c.eax = c.eax + 1u;  // 001FA050 inc eax
        W16(c.ebx, uint16_t(uint32_t(R16(c.ebx)) + 1u));  // 001FA051 inc word ptr [ebx]
    }
    W8(c.eax, uint8_t(uint32_t(R8(c.eax)) + 1u));  // 001FA054 inc byte ptr [eax]
loc_001FA056:
    SetLow8(c.eax, (c.eax & 0xFF) - (c.ebx & 0xFF));  // 001FA056 sub al, bl
    SetLow8(c.eax, (c.eax & 0xFF) - 0x3u);  // 001FA058 sub al, 0x03
    W8(c.ebx + 0x3u, uint8_t((c.eax & 0xFF)));  // 001FA05A mov byte ptr [ebx+0x03], al
    c.eax = uint32_t(int32_t(int8_t((c.eax & 0xFF))));  // 001FA05D movsx eax, al
    W8(c.eax + c.ebx * 1 + 0x4u, uint8_t(0x0u));  // 001FA060 mov byte ptr [eax+ebx*1+0x04], 0x00
loc_001FA065:
    c.eax = R32(c.ebp - 0x4u);  // 001FA065 mov eax, [ebp-0x04]
loc_001FA068:
    c.edi = Pop(c);  // 001FA068 pop edi
    c.esi = Pop(c);  // 001FA069 pop esi
    c.ebx = Pop(c);  // 001FA06A pop ebx
    c.esp = c.ebp; c.ebp = Pop(c);  // 001FA06B leave
    return Ret(c);  // 001FA06C ret
loc_001FA06D:
    if (uint32_t(R8(c.eax)) != 0x30u) goto loc_001FA077;  // 001FA070 jnz 0x001FA077
    c.eax = c.eax - 1u;  // 001FA072 dec eax
loc_001FA073:
    if (c.eax >= c.ecx) goto loc_001FA06D;  // 001FA075 jnb 0x001FA06D
loc_001FA077:
    if (c.eax >= c.ecx) goto loc_001FA056;  // 001FA079 jnb 0x001FA056
    W8(c.ecx, uint8_t(0x30u));  // 001FA07B mov byte ptr [ecx], 0x30
loc_001FA07E:
    W16(c.ebx, uint16_t(uint32_t(R16(c.ebx)) & 0x0u));  // 001FA07E and word ptr [ebx], 0x00
    c.eax = 0u;  // 001FA082 xor eax, eax
    W8(c.ebx + 0x2u, uint8_t(0x20u));  // 001FA084 mov byte ptr [ebx+0x02], 0x20
    W8(c.ebx + 0x3u, uint8_t(0x1u));  // 001FA088 mov byte ptr [ebx+0x03], 0x01
    W8(c.ebx + 0x5u, uint8_t(0x0u));  // 001FA08C mov byte ptr [ebx+0x05], 0x00
    c.eax = c.eax + 1u;  // 001FA090 inc eax
    goto loc_001FA068;  // 001FA091 jmp 0x001FA068
}

// CRT_strlwr: strlwr: 'A'..'Z' turned to lower case in place; the string returned
void CRT_strlwr(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.esp + 0x4u);  // 001FA3B2 mov eax, [esp+0x04]
    ua = uint32_t(R8(c.eax)); ub = 0x0u;
    c.edx = c.eax;  // 001FA3B9 mov edx, eax
    if (ua == ub) goto loc_001FA3D4;  // 001FA3BB jz 0x001FA3D4
loc_001FA3BD:
    SetLow8(c.ecx, uint32_t(R8(c.edx)));  // 001FA3BD mov cl, byte ptr [edx]
    if (int8_t((c.ecx & 0xFF)) < int8_t(0x41u)) goto loc_001FA3CE;  // 001FA3C2 jl 0x001FA3CE
    if (int8_t((c.ecx & 0xFF)) > int8_t(0x5Au)) goto loc_001FA3CE;  // 001FA3C7 jnle 0x001FA3CE
    SetLow8(c.ecx, (c.ecx & 0xFF) + 0x20u);  // 001FA3C9 add cl, 0x20
    W8(c.edx, uint8_t((c.ecx & 0xFF)));  // 001FA3CC mov byte ptr [edx], cl
loc_001FA3CE:
    c.edx = c.edx + 1u;  // 001FA3CE inc edx
    if (uint32_t(R8(c.edx)) != 0x0u) goto loc_001FA3BD;  // 001FA3D2 jnz 0x001FA3BD
loc_001FA3D4:
    return Ret(c);  // 001FA3D4 ret
}

// CRT_strupr: strupr: 'a'..'z' turned to upper case in place; the string returned
void CRT_strupr(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.esp + 0x4u);  // 001FA3D5 mov eax, [esp+0x04]
    ua = uint32_t(R8(c.eax)); ub = 0x0u;
    c.edx = c.eax;  // 001FA3DC mov edx, eax
    if (ua == ub) goto loc_001FA3F7;  // 001FA3DE jz 0x001FA3F7
loc_001FA3E0:
    SetLow8(c.ecx, uint32_t(R8(c.edx)));  // 001FA3E0 mov cl, byte ptr [edx]
    if (int8_t((c.ecx & 0xFF)) < int8_t(0x61u)) goto loc_001FA3F1;  // 001FA3E5 jl 0x001FA3F1
    if (int8_t((c.ecx & 0xFF)) > int8_t(0x7Au)) goto loc_001FA3F1;  // 001FA3EA jnle 0x001FA3F1
    SetLow8(c.ecx, (c.ecx & 0xFF) - 0x20u);  // 001FA3EC sub cl, 0x20
    W8(c.edx, uint8_t((c.ecx & 0xFF)));  // 001FA3EF mov byte ptr [edx], cl
loc_001FA3F1:
    c.edx = c.edx + 1u;  // 001FA3F1 inc edx
    if (uint32_t(R8(c.edx)) != 0x0u) goto loc_001FA3E0;  // 001FA3F5 jnz 0x001FA3E0
loc_001FA3F7:
    return Ret(c);  // 001FA3F7 ret
}
}  // namespace
}  // namespace

using namespace decomp;

DECOMP_FUNC(001E6F57) { Xapi_AnsiToWide4(ctx); }
DECOMP_FUNC(001E6F78) { Xapi_PackBytesAsWide(ctx); }
DECOMP_FUNC(001E705A) { Xapi_ReadKernelVar3088(ctx); }
DECOMP_FUNC(001E7767) { Xapi_SwapLastError(ctx); }
DECOMP_FUNC(001E7941) { Xapi_FindDataFromDirInfo(ctx); }
DECOMP_FUNC(001E8B6E) { HexDigitChar(ctx); }
DECOMP_FUNC(001EA25B) { Xapi_Get98F660(ctx); }
DECOMP_FUNC(001EA4EA) { Xapi_GetLaunchInfo(ctx); }
DECOMP_FUNC(001EAB91) { Xapi_CompareNames(ctx); }
DECOMP_FUNC(001EABD6) { Xapi_lstrcpyn(ctx); }
DECOMP_FUNC(001EEB29) { CRT_atol(ctx); }
DECOMP_FUNC(001EED48) { CRT_tolower_C(ctx); }
DECOMP_FUNC(001EEF49) { CRT_isalpha(ctx); }
DECOMP_FUNC(001EEF77) { CRT_isdigit(ctx); }
DECOMP_FUNC(001EEFC9) { CRT_isalnum(ctx); }
DECOMP_FUNC(001EF056) { CRT_atof(ctx); }
DECOMP_FUNC(001F08EE) { CRT_ControlToAbstract(ctx); }
DECOMP_FUNC(001F0BA8) { CRT_InitFpHandlers(ctx); }
DECOMP_FUNC(001F123F) { CRT_bsearch(ctx); }
DECOMP_FUNC(001F1343) { CRT_wcslen(ctx); }
DECOMP_FUNC(001F22E1) { CRT_SetUnwindRecord(ctx); }
DECOMP_FUNC(001F2399) { CRT_VectorDestructor(ctx); }
DECOMP_FUNC(001F23E1) { CRT_VectorDestructorUnwind(ctx); }
DECOMP_FUNC(001F248F) { CRT_wcsstr(ctx); }
DECOMP_FUNC(001F289D) { CRT_VectorConstructor(ctx); }
DECOMP_FUNC(001F28E7) { CRT_VectorConstructorUnwind(ctx); }
DECOMP_FUNC(001F327D) { CRT_isspace_crt_small3(ctx); }
DECOMP_FUNC(001F3553) { CRT_StrToDoubleRecord(ctx); }
DECOMP_FUNC(001F5D41) { CRT_DefaultFpControl(ctx); }
DECOMP_FUNC(001F6699) { CRT_ShiftStringRight(ctx); }
DECOMP_FUNC(001F67C3) { CRT_cftoe_Format(ctx); }
DECOMP_FUNC(001F686A) { CRT_cftoe_Prepare(ctx); }
DECOMP_FUNC(001F76B2) { CRT_CallTypeDestructor(ctx); }
DECOMP_FUNC(001F817D) { CRT_ClearCodePage(ctx); }
DECOMP_FUNC(001F81A8) { CRT_SetCodePage(ctx); }
DECOMP_FUNC(001F8478) { CRT_IsMantissaZeroFrom(ctx); }
DECOMP_FUNC(001F84AA) { CRT_RoundMantissa(ctx); }
DECOMP_FUNC(001F84F7) { CRT_RoundMantissaTo(ctx); }
DECOMP_FUNC(001F8569) { CRT_CopyMantissa(ctx); }
DECOMP_FUNC(001F8584) { CRT_IsMantissaZero(ctx); }
DECOMP_FUNC(001F859D) { CRT_ShiftMantissaRight(ctx); }
DECOMP_FUNC(001F8786) { CRT_ld12tod(ctx); }
DECOMP_FUNC(001F87C9) { CRT_atodbl(ctx); }
DECOMP_FUNC(001F953F) { CRT_DoubleToLd12(ctx); }
DECOMP_FUNC(001F95F9) { CRT_DoubleToDecimal(ctx); }
DECOMP_FUNC(001F9791) { CRT_AddWithCarry(ctx); }
DECOMP_FUNC(001F97B2) { CRT_Add96(ctx); }
DECOMP_FUNC(001F983E) { CRT_Shr96(ctx); }
DECOMP_FUNC(001F986B) { CRT_DigitsToLd12(ctx); }
DECOMP_FUNC(001F9B5B) { CRT_MultiplyPow10(ctx); }
DECOMP_FUNC(001F9E1C) { CRT_Ld12ToDecimal(ctx); }
DECOMP_FUNC(001FA3B2) { CRT_strlwr(ctx); }
DECOMP_FUNC(001FA3D5) { CRT_strupr(ctx); }

// ---- from mixed_small6.cpp ----
// Small free functions of the engine (ngl matrices and lights, particle actions, bounds), game script builtins, hud
// components and the CRT qsort (a1).
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written instruction for instruction (each line has the instruction it comes from): every register the game's code
// sets is set the same way, pushes land where the game's do, calls are made with the game's return addresses, and the
// branches are the game's (a goto to the label of each instruction it jumps to).
namespace decomp {
namespace {
using namespace regs;

// CRT_qsort: qsort: the array (base, count, size) sorted with the compare function, as the CRT does (a partition stack of 30 levels, short runs by selection through 0x1ef810, swaps byte by byte)
void CRT_qsort(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.esp + 0x8u);  // 001EF880 mov eax, [esp+0x08]
    c.esp = c.esp - 0x100u;  // 001EF884 sub esp, 0x100
    if (c.eax < 0x2u) goto loc_001EFAFC;  // 001EF88D jb 0x001EFAFC
    Push(c, c.ebp);  // 001EF893 push ebp
    c.ebp = R32(c.esp + 0x110u);  // 001EF894 mov ebp, [esp+0x110]
    if (c.ebp == 0) goto loc_001EFAFB;  // 001EF89D jz 0x001EFAFB
    Push(c, c.ebx);  // 001EF8A3 push ebx
    c.ebx = R32(c.esp + 0x10Cu);  // 001EF8A4 mov ebx, [esp+0x10C]
    Push(c, c.esi);  // 001EF8AB push esi
    c.esi = c.eax - 0x1u;  // 001EF8AC lea esi, [eax-0x01]
    c.esi = uint32_t(uint32_t(c.esi) * uint32_t(c.ebp));  // 001EF8AF imul esi, ebp
    c.esi = c.esi + c.ebx;  // 001EF8B2 add esi, ebx
    W32(c.esp + 0x14u, 0x0u);  // 001EF8B4 mov dword ptr [esp+0x14], 0x00
    W32(c.esp + 0xCu, c.ebx);  // 001EF8BC mov [esp+0x0C], ebx
    W32(c.esp + 0x10u, c.esi);  // 001EF8C0 mov [esp+0x10], esi
    Push(c, c.edi);  // 001EF8C4 push edi
loc_001EF8C5:
    c.eax = c.esi;  // 001EF8C5 mov eax, esi
    c.eax = c.eax - c.ebx;  // 001EF8C7 sub eax, ebx
    c.edx = 0u;  // 001EF8C9 xor edx, edx
    { uint64_t n = ((uint64_t)c.edx << 32) | c.eax; uint32_t d = (uint32_t)c.ebp; if (!d) x86_trap(c, 0x1EF8CB, "divide error"); uint64_t q = n / d; if (q > 0xFFFFFFFFull) x86_trap(c, 0x1EF8CB, "divide error"); c.eax = (uint32_t)q; c.edx = (uint32_t)(n % d); }  // 001EF8CB div ebp
    c.eax = c.eax + 1u;  // 001EF8CD inc eax
    if (c.eax > 0x8u) goto loc_001EF90F;  // 001EF8D1 jnbe 0x001EF90F
    c.eax = R32(c.esp + 0x120u);  // 001EF8D3 mov eax, [esp+0x120]
    Push(c, c.eax);  // 001EF8DA push eax
    Push(c, c.ebp);  // 001EF8DB push ebp
    Push(c, c.ebx);  // 001EF8DC push ebx
    c.eax = c.esi;  // 001EF8DD mov eax, esi
    CallAt(c, 0x001EF810, 0x001EF8E4);  // 001EF8DF call 0x001EF810
    c.esp = c.esp + 0xCu;  // 001EF8E4 add esp, 0x0C
loc_001EF8E7:
    c.eax = R32(c.esp + 0x18u);  // 001EF8E7 mov eax, [esp+0x18]
    c.eax = c.eax - 1u;  // 001EF8EB dec eax
    ua = c.eax;
    W32(c.esp + 0x18u, c.eax);  // 001EF8EC mov [esp+0x18], eax
    if (int32_t(ua) < 0) goto loc_001EFAF8;  // 001EF8F0 js 0x001EFAF8
    c.edx = R32(c.esp + c.eax * 4 + 0x20u);  // 001EF8F6 mov edx, [esp+eax*4+0x20]
    c.eax = R32(c.esp + c.eax * 4 + 0x98u);  // 001EF8FA mov eax, [esp+eax*4+0x98]
    W32(c.esp + 0x10u, c.edx);  // 001EF901 mov [esp+0x10], edx
    W32(c.esp + 0x14u, c.eax);  // 001EF905 mov [esp+0x14], eax
    c.ebx = c.edx;  // 001EF909 mov ebx, edx
    c.esi = c.eax;  // 001EF90B mov esi, eax
    goto loc_001EF8C5;  // 001EF90D jmp 0x001EF8C5
loc_001EF90F:
    c.eax = c.eax >> 1u;  // 001EF90F shr eax, 0x01
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(c.ebp));  // 001EF911 imul eax, ebp
    c.eax = c.eax + c.ebx;  // 001EF914 add eax, ebx
    c.edi = c.eax;  // 001EF916 mov edi, eax
    Push(c, c.edi);  // 001EF918 push edi
    Push(c, c.ebx);  // 001EF919 push ebx
    CallAt(c, R32(c.esp + 0x128u), 0x001EF921);  // 001EF91A call [esp+0x128]
    c.esp = c.esp + 0x8u;  // 001EF921 add esp, 0x08
    if (int32_t(c.eax) <= 0) goto loc_001EF94A;  // 001EF926 jle 0x001EF94A
    ua = c.ebx; ub = c.edi;
    c.eax = c.edi;  // 001EF92A mov eax, edi
    if (ua == ub) goto loc_001EF94A;  // 001EF92C jz 0x001EF94A
    c.ecx = c.ebx;  // 001EF92E mov ecx, ebx
    c.ecx = c.ecx - c.edi;  // 001EF930 sub ecx, edi
    c.esi = c.ebp;  // 001EF932 mov esi, ebp
loc_001EF934:
    SetLow8(c.ebx, uint32_t(R8(c.eax)));  // 001EF934 mov bl, byte ptr [eax]
    SetLow8(c.edx, uint32_t(R8(c.ecx + c.eax * 1)));  // 001EF936 mov dl, byte ptr [ecx+eax*1]
    W8(c.ecx + c.eax * 1, uint8_t((c.ebx & 0xFF)));  // 001EF939 mov byte ptr [ecx+eax*1], bl
    W8(c.eax, uint8_t((c.edx & 0xFF)));  // 001EF93C mov byte ptr [eax], dl
    c.eax = c.eax + 1u;  // 001EF93E inc eax
    c.esi = c.esi - 1u;  // 001EF93F dec esi
    if (c.esi != 0) goto loc_001EF934;  // 001EF940 jnz 0x001EF934
    c.ebx = R32(c.esp + 0x10u);  // 001EF942 mov ebx, [esp+0x10]
    c.esi = R32(c.esp + 0x14u);  // 001EF946 mov esi, [esp+0x14]
loc_001EF94A:
    Push(c, c.esi);  // 001EF94A push esi
    Push(c, c.ebx);  // 001EF94B push ebx
    CallAt(c, R32(c.esp + 0x128u), 0x001EF953);  // 001EF94C call [esp+0x128]
    c.esp = c.esp + 0x8u;  // 001EF953 add esp, 0x08
    if (int32_t(c.eax) <= 0) goto loc_001EF97C;  // 001EF958 jle 0x001EF97C
    ua = c.ebx; ub = c.esi;
    c.eax = c.esi;  // 001EF95C mov eax, esi
    if (ua == ub) goto loc_001EF97C;  // 001EF95E jz 0x001EF97C
    c.ecx = c.ebx;  // 001EF960 mov ecx, ebx
    c.ecx = c.ecx - c.esi;  // 001EF962 sub ecx, esi
    c.esi = c.ebp;  // 001EF964 mov esi, ebp
loc_001EF966:
    SetLow8(c.ebx, uint32_t(R8(c.eax)));  // 001EF966 mov bl, byte ptr [eax]
    SetLow8(c.edx, uint32_t(R8(c.ecx + c.eax * 1)));  // 001EF968 mov dl, byte ptr [ecx+eax*1]
    W8(c.ecx + c.eax * 1, uint8_t((c.ebx & 0xFF)));  // 001EF96B mov byte ptr [ecx+eax*1], bl
    W8(c.eax, uint8_t((c.edx & 0xFF)));  // 001EF96E mov byte ptr [eax], dl
    c.eax = c.eax + 1u;  // 001EF970 inc eax
    c.esi = c.esi - 1u;  // 001EF971 dec esi
    if (c.esi != 0) goto loc_001EF966;  // 001EF972 jnz 0x001EF966
    c.ebx = R32(c.esp + 0x10u);  // 001EF974 mov ebx, [esp+0x10]
    c.esi = R32(c.esp + 0x14u);  // 001EF978 mov esi, [esp+0x14]
loc_001EF97C:
    Push(c, c.esi);  // 001EF97C push esi
    Push(c, c.edi);  // 001EF97D push edi
    CallAt(c, R32(c.esp + 0x128u), 0x001EF985);  // 001EF97E call [esp+0x128]
    c.esp = c.esp + 0x8u;  // 001EF985 add esp, 0x08
    if (int32_t(c.eax) <= 0) goto loc_001EF9AA;  // 001EF98A jle 0x001EF9AA
    ua = c.edi; ub = c.esi;
    c.eax = c.esi;  // 001EF98E mov eax, esi
    if (ua == ub) goto loc_001EF9AA;  // 001EF990 jz 0x001EF9AA
    c.ecx = c.edi;  // 001EF992 mov ecx, edi
    c.ecx = c.ecx - c.esi;  // 001EF994 sub ecx, esi
    c.esi = c.ebp;  // 001EF996 mov esi, ebp
loc_001EF998:
    SetLow8(c.ebx, uint32_t(R8(c.eax)));  // 001EF998 mov bl, byte ptr [eax]
    SetLow8(c.edx, uint32_t(R8(c.ecx + c.eax * 1)));  // 001EF99A mov dl, byte ptr [ecx+eax*1]
    W8(c.ecx + c.eax * 1, uint8_t((c.ebx & 0xFF)));  // 001EF99D mov byte ptr [ecx+eax*1], bl
    W8(c.eax, uint8_t((c.edx & 0xFF)));  // 001EF9A0 mov byte ptr [eax], dl
    c.eax = c.eax + 1u;  // 001EF9A2 inc eax
    c.esi = c.esi - 1u;  // 001EF9A3 dec esi
    if (c.esi != 0) goto loc_001EF998;  // 001EF9A4 jnz 0x001EF998
    c.ebx = R32(c.esp + 0x10u);  // 001EF9A6 mov ebx, [esp+0x10]
loc_001EF9AA:
    c.esi = R32(c.esp + 0x14u);  // 001EF9AA mov esi, [esp+0x14]
    c.edi = c.edi;  // 001EF9AE mov edi, edi
loc_001EF9B0:
    if (c.edi <= c.ebx) goto loc_001EF9D0;  // 001EF9B2 jbe 0x001EF9D0
loc_001EF9B4:
    c.ebx = c.ebx + c.ebp;  // 001EF9B4 add ebx, ebp
    if (c.ebx >= c.edi) goto loc_001EF9D0;  // 001EF9B8 jnb 0x001EF9D0
    Push(c, c.edi);  // 001EF9BA push edi
    Push(c, c.ebx);  // 001EF9BB push ebx
    CallAt(c, R32(c.esp + 0x128u), 0x001EF9C3);  // 001EF9BC call [esp+0x128]
    c.esp = c.esp + 0x8u;  // 001EF9C3 add esp, 0x08
    if (int32_t(c.eax) <= 0) goto loc_001EF9B4;  // 001EF9C8 jle 0x001EF9B4
    if (c.edi > c.ebx) goto loc_001EF9F0;  // 001EF9CC jnbe 0x001EF9F0
    c.edi = c.edi;  // 001EF9CE mov edi, edi
loc_001EF9D0:
    c.eax = R32(c.esp + 0x14u);  // 001EF9D0 mov eax, [esp+0x14]
    c.ebx = c.ebx + c.ebp;  // 001EF9D4 add ebx, ebp
    if (c.ebx > c.eax) goto loc_001EF9F0;  // 001EF9D8 jnbe 0x001EF9F0
    Push(c, c.edi);  // 001EF9DA push edi
    Push(c, c.ebx);  // 001EF9DB push ebx
    CallAt(c, R32(c.esp + 0x128u), 0x001EF9E3);  // 001EF9DC call [esp+0x128]
    c.esp = c.esp + 0x8u;  // 001EF9E3 add esp, 0x08
    if (int32_t(c.eax) <= 0) goto loc_001EF9D0;  // 001EF9E8 jle 0x001EF9D0
    c.ebx = c.ebx;  // 001EF9EA lea ebx, [ebx]
loc_001EF9F0:
    c.esi = c.esi - c.ebp;  // 001EF9F0 sub esi, ebp
    if (c.esi > c.edi) {  // 001EF9F4 jbe 0x001EFA06
        Push(c, c.edi);  // 001EF9F6 push edi
        Push(c, c.esi);  // 001EF9F7 push esi
        CallAt(c, R32(c.esp + 0x128u), 0x001EF9FF);  // 001EF9F8 call [esp+0x128]
        c.esp = c.esp + 0x8u;  // 001EF9FF add esp, 0x08
        if (int32_t(c.eax) > 0) goto loc_001EF9F0;  // 001EFA04 jnle 0x001EF9F0
    }
    ua = c.ebx; ub = c.esi;
    if (c.ebx > c.esi) goto loc_001EFA4C;  // 001EFA08 jnbe 0x001EFA4C
    c.eax = c.esi;  // 001EFA0A mov eax, esi
    if (ua == ub) goto loc_001EFA3D;  // 001EFA0C jz 0x001EFA3D
    c.ecx = R32(c.esp + 0x11Cu);  // 001EFA0E mov ecx, [esp+0x11C]
    c.ebp = c.ebx;  // 001EFA15 mov ebp, ebx
    c.ebp = c.ebp - c.esi;  // 001EFA17 sub ebp, esi
    W32(c.esp + 0x1Cu, c.ecx);  // 001EFA19 mov [esp+0x1C], ecx
    c.ecx = c.ecx;  // 001EFA1D lea ecx, [ecx]
loc_001EFA20:
    SetLow8(c.ecx, uint32_t(R8(c.eax + c.ebp * 1)));  // 001EFA20 mov cl, byte ptr [eax+ebp*1]
    SetLow8(c.edx, uint32_t(R8(c.eax)));  // 001EFA23 mov dl, byte ptr [eax]
    W8(c.eax + c.ebp * 1, uint8_t((c.edx & 0xFF)));  // 001EFA25 mov byte ptr [eax+ebp*1], dl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 001EFA28 mov byte ptr [eax], cl
    c.ecx = R32(c.esp + 0x1Cu);  // 001EFA2A mov ecx, [esp+0x1C]
    c.eax = c.eax + 1u;  // 001EFA2E inc eax
    c.ecx = c.ecx - 1u;  // 001EFA2F dec ecx
    ua = c.ecx;
    W32(c.esp + 0x1Cu, c.ecx);  // 001EFA30 mov [esp+0x1C], ecx
    if (ua != 0) goto loc_001EFA20;  // 001EFA34 jnz 0x001EFA20
    c.ebp = R32(c.esp + 0x11Cu);  // 001EFA36 mov ebp, [esp+0x11C]
loc_001EFA3D:
    if (c.edi != c.esi) goto loc_001EF9B0;  // 001EFA3F jnz 0x001EF9B0
    c.edi = c.ebx;  // 001EFA45 mov edi, ebx
    goto loc_001EF9B0;  // 001EFA47 jmp 0x001EF9B0
loc_001EFA4C:
    c.esi = c.esi + c.ebp;  // 001EFA4C add esi, ebp
    if (c.edi >= c.esi) goto loc_001EFA70;  // 001EFA50 jnb 0x001EFA70
loc_001EFA52:
    c.esi = c.esi - c.ebp;  // 001EFA52 sub esi, ebp
    if (c.esi <= c.edi) goto loc_001EFA70;  // 001EFA56 jbe 0x001EFA70
    Push(c, c.edi);  // 001EFA58 push edi
    Push(c, c.esi);  // 001EFA59 push esi
    CallAt(c, R32(c.esp + 0x128u), 0x001EFA61);  // 001EFA5A call [esp+0x128]
    c.esp = c.esp + 0x8u;  // 001EFA61 add esp, 0x08
    if (c.eax == 0) goto loc_001EFA52;  // 001EFA66 jz 0x001EFA52
    if (c.edi < c.esi) goto loc_001EFA8A;  // 001EFA6A jb 0x001EFA8A
    c.esp = c.esp;  // 001EFA6C lea esp, [esp]
loc_001EFA70:
    c.eax = R32(c.esp + 0x10u);  // 001EFA70 mov eax, [esp+0x10]
    c.esi = c.esi - c.ebp;  // 001EFA74 sub esi, ebp
    if (c.esi <= c.eax) goto loc_001EFA8E;  // 001EFA78 jbe 0x001EFA8E
    Push(c, c.edi);  // 001EFA7A push edi
    Push(c, c.esi);  // 001EFA7B push esi
    CallAt(c, R32(c.esp + 0x128u), 0x001EFA83);  // 001EFA7C call [esp+0x128]
    c.esp = c.esp + 0x8u;  // 001EFA83 add esp, 0x08
    if (c.eax == 0) goto loc_001EFA70;  // 001EFA88 jz 0x001EFA70
loc_001EFA8A:
    c.eax = R32(c.esp + 0x10u);  // 001EFA8A mov eax, [esp+0x10]
loc_001EFA8E:
    c.edx = R32(c.esp + 0x14u);  // 001EFA8E mov edx, [esp+0x14]
    c.ecx = c.edx;  // 001EFA92 mov ecx, edx
    c.edi = c.esi;  // 001EFA94 mov edi, esi
    c.ecx = c.ecx - c.ebx;  // 001EFA96 sub ecx, ebx
    c.edi = c.edi - c.eax;  // 001EFA98 sub edi, eax
    if (int32_t(c.edi) >= int32_t(c.ecx)) {  // 001EFA9C jl 0x001EFACB
        if (c.eax < c.esi) {  // 001EFAA0 jnb 0x001EFAB6
            c.ecx = R32(c.esp + 0x18u);  // 001EFAA2 mov ecx, [esp+0x18]
            W32(c.esp + c.ecx * 4 + 0x20u, c.eax);  // 001EFAA6 mov [esp+ecx*4+0x20], eax
            W32(c.esp + c.ecx * 4 + 0x98u, c.esi);  // 001EFAAA mov [esp+ecx*4+0x98], esi
            c.ecx = c.ecx + 1u;  // 001EFAB1 inc ecx
            W32(c.esp + 0x18u, c.ecx);  // 001EFAB2 mov [esp+0x18], ecx
        }
        if (c.ebx >= c.edx) goto loc_001EF8E7;  // 001EFAB8 jnb 0x001EF8E7
        c.esi = R32(c.esp + 0x14u);  // 001EFABE mov esi, [esp+0x14]
        W32(c.esp + 0x10u, c.ebx);  // 001EFAC2 mov [esp+0x10], ebx
        goto loc_001EF8C5;  // 001EFAC6 jmp 0x001EF8C5
    }
    if (c.ebx < c.edx) {  // 001EFACD jnb 0x001EFAE3
        c.ecx = R32(c.esp + 0x18u);  // 001EFACF mov ecx, [esp+0x18]
        W32(c.esp + c.ecx * 4 + 0x20u, c.ebx);  // 001EFAD3 mov [esp+ecx*4+0x20], ebx
        W32(c.esp + c.ecx * 4 + 0x98u, c.edx);  // 001EFAD7 mov [esp+ecx*4+0x98], edx
        c.ecx = c.ecx + 1u;  // 001EFADE inc ecx
        W32(c.esp + 0x18u, c.ecx);  // 001EFADF mov [esp+0x18], ecx
    }
    if (c.eax >= c.esi) goto loc_001EF8E7;  // 001EFAE5 jnb 0x001EF8E7
    c.ebx = R32(c.esp + 0x10u);  // 001EFAEB mov ebx, [esp+0x10]
    W32(c.esp + 0x14u, c.esi);  // 001EFAEF mov [esp+0x14], esi
    goto loc_001EF8C5;  // 001EFAF3 jmp 0x001EF8C5
loc_001EFAF8:
    c.edi = Pop(c);  // 001EFAF8 pop edi
    c.esi = Pop(c);  // 001EFAF9 pop esi
    c.ebx = Pop(c);  // 001EFAFA pop ebx
loc_001EFAFB:
    c.ebp = Pop(c);  // 001EFAFB pop ebp
loc_001EFAFC:
    c.esp = c.esp + 0x100u;  // 001EFAFC add esp, 0x100
    return Ret(c);  // 001EFB02 ret
}
}  // namespace
}  // namespace

using namespace decomp;
DECOMP_FUNC(001EF880) { CRT_qsort(ctx); }

// ---- from scr_eh_small.cpp ----
// Small script functions with C++ exception frames: script strings got through the script imports, call records,
// key tables and key array maps, entity script fields and spawns. Each keeps the game's SEH frame (fs:[0]).
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written instruction for instruction (each line has the instruction it comes from): every register the game's code
// sets is set the same way, pushes land where the game's do, calls are made with the game's return addresses, and the
// branches are the game's (a goto to the label of each instruction it jumps to).
namespace decomp {
namespace {
using namespace regs;

// ScrCallRecord5_Init: a call record (vtable 0x825c14) set from its arguments: function, three words, two script string copies and more words (ret 0x24)
void ScrCallRecord5_Init(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 001E4150 push 0xFFFFFFFF
    Push(c, 0x372223u);  // 001E4152 push 0x372223
    c.eax = R32(c.fs_base);  // 001E4157 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 001E415D push eax
    W32(c.fs_base, c.esp);  // 001E415E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 001E4165 push ecx
    Push(c, c.esi);  // 001E4166 push esi
    c.esi = c.ecx;  // 001E4167 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 001E4169 mov [esp+0x04], esi
    c.eax = R32(c.esp + 0x18u);  // 001E416D mov eax, [esp+0x18]
    c.ecx = R32(c.esp + 0x1Cu);  // 001E4171 mov ecx, [esp+0x1C]
    W32(c.esi + 0x4u, c.eax);  // 001E4175 mov [esi+0x04], eax
    c.eax = R32(c.esp + 0x20u);  // 001E4178 mov eax, [esp+0x20]
    W32(c.esi, 0x825C14u);  // 001E417C mov dword ptr [esi], 0x825C14
    c.edx = R32(c.ecx);  // 001E4182 mov edx, [ecx]
    W32(c.esi + 0x8u, c.edx);  // 001E4184 mov [esi+0x08], edx
    c.ecx = R32(c.eax);  // 001E4187 mov ecx, [eax]
    c.edx = R32(c.esp + 0x24u);  // 001E4189 mov edx, [esp+0x24]
    W32(c.esi + 0xCu, c.ecx);  // 001E418D mov [esi+0x0C], ecx
    Push(c, c.edx);  // 001E4190 push edx
    c.ecx = c.esi + 0x10u;  // 001E4191 lea ecx, [esi+0x10]
    W32(c.esp + 0x14u, 0x0u);  // 001E4194 mov dword ptr [esp+0x14], 0x00
    CallAt(c, 0x0011D5E0, 0x001E41A1);  // 001E419C call 0x0011D5E0
    c.eax = R32(c.esp + 0x28u);  // 001E41A1 mov eax, [esp+0x28]
    c.ecx = R32(c.eax);  // 001E41A5 mov ecx, [eax]
    c.edx = R32(c.esp + 0x2Cu);  // 001E41A7 mov edx, [esp+0x2C]
    W32(c.esi + 0x14u, c.ecx);  // 001E41AB mov [esi+0x14], ecx
    c.ecx = R32(c.esp + 0x30u);  // 001E41AE mov ecx, [esp+0x30]
    c.eax = R32(c.edx);  // 001E41B2 mov eax, [edx]
    Push(c, c.ecx);  // 001E41B4 push ecx
    c.ecx = c.esi + 0x1Cu;  // 001E41B5 lea ecx, [esi+0x1C]
    W8(c.esp + 0x14u, uint8_t(0x1u));  // 001E41B8 mov byte ptr [esp+0x14], 0x01
    W32(c.esi + 0x18u, c.eax);  // 001E41BD mov [esi+0x18], eax
    CallAt(c, 0x0011D5E0, 0x001E41C5);  // 001E41C0 call 0x0011D5E0
    c.edx = R32(c.esp + 0x34u);  // 001E41C5 mov edx, [esp+0x34]
    c.eax = R32(c.edx);  // 001E41C9 mov eax, [edx]
    c.ecx = R32(c.esp + 0x38u);  // 001E41CB mov ecx, [esp+0x38]
    W32(c.esi + 0x20u, c.eax);  // 001E41CF mov [esi+0x20], eax
    SetLow8(c.edx, uint32_t(R8(c.ecx)));  // 001E41D2 mov dl, byte ptr [ecx]
    c.ecx = R32(c.esp + 0x8u);  // 001E41D4 mov ecx, [esp+0x08]
    W8(c.esi + 0x24u, uint8_t((c.edx & 0xFF)));  // 001E41D8 mov byte ptr [esi+0x24], dl
    c.eax = c.esi;  // 001E41DB mov eax, esi
    c.esi = Pop(c);  // 001E41DD pop esi
    W32(c.fs_base, c.ecx);  // 001E41DE mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 001E41E5 add esp, 0x10
    return Ret(c, 0x24);  // 001E41E8 ret 0x24
}

// ScrCallRecord5_Invoke: a call record's function (+4) called with its words and copies of its two script strings
void ScrCallRecord5_Invoke(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 001E41F0 push 0xFFFFFFFF
    Push(c, 0x372198u);  // 001E41F2 push 0x372198
    c.eax = R32(c.fs_base);  // 001E41F7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 001E41FD push eax
    W32(c.fs_base, c.esp);  // 001E41FE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 001E4205 sub esp, 0x08
    Push(c, c.esi);  // 001E4208 push esi
    c.esi = c.ecx;  // 001E4209 mov esi, ecx
    c.ecx = R32(c.esi + 0x20u);  // 001E420B mov ecx, [esi+0x20]
    c.eax = 0u;  // 001E420E xor eax, eax
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x24u)));  // 001E4210 mov al, byte ptr [esi+0x24]
    c.edx = c.esi + 0x1Cu;  // 001E4213 lea edx, [esi+0x1C]
    Push(c, c.eax);  // 001E4216 push eax
    Push(c, c.ecx);  // 001E4217 push ecx
    Push(c, c.ecx);  // 001E4218 push ecx
    c.ecx = c.esp;  // 001E4219 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 001E421B mov [esp+0x10], esp
    Push(c, c.edx);  // 001E421F push edx
    CallAt(c, 0x0011D5E0, 0x001E4225);  // 001E4220 call 0x0011D5E0
    c.eax = R32(c.esi + 0x18u);  // 001E4225 mov eax, [esi+0x18]
    c.ecx = R32(c.esi + 0x14u);  // 001E4228 mov ecx, [esi+0x14]
    Push(c, c.eax);  // 001E422B push eax
    Push(c, c.ecx);  // 001E422C push ecx
    Push(c, c.ecx);  // 001E422D push ecx
    c.edx = c.esi + 0x10u;  // 001E422E lea edx, [esi+0x10]
    c.ecx = c.esp;  // 001E4231 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 001E4233 mov [esp+0x20], esp
    Push(c, c.edx);  // 001E4237 push edx
    W32(c.esp + 0x30u, 0x0u);  // 001E4238 mov dword ptr [esp+0x30], 0x00
    CallAt(c, 0x0011D5E0, 0x001E4245);  // 001E4240 call 0x0011D5E0
    c.eax = R32(c.esi + 0xCu);  // 001E4245 mov eax, [esi+0x0C]
    Push(c, c.eax);  // 001E4248 push eax
    Push(c, c.ecx);  // 001E4249 push ecx
    c.ecx = R32(c.esi + 0x8u);  // 001E424A mov ecx, [esi+0x08]
    c.eax = c.esp;  // 001E424D mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 001E424F mov [esp+0x28], esp
    W32(c.eax, c.ecx);  // 001E4253 mov [eax], ecx
    W32(c.esp + 0x34u, 0xFFFFFFFFu);  // 001E4255 mov dword ptr [esp+0x34], 0xFFFFFFFF
    CallAt(c, R32(c.esi + 0x4u), 0x001E4260);  // 001E425D call [esi+0x04]
    c.ecx = R32(c.esp + 0x2Cu);  // 001E4260 mov ecx, [esp+0x2C]
    c.esp = c.esp + 0x20u;  // 001E4264 add esp, 0x20
    W32(c.fs_base, c.ecx);  // 001E4267 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 001E426E pop esi
    c.esp = c.esp + 0x14u;  // 001E426F add esp, 0x14
    return Ret(c);  // 001E4272 ret
}

// ScrCallRecord6_Init: a call record (vtable 0x825c50) set from its arguments: function, five words and a script string copy (ret 0x18)
void ScrCallRecord6_Init(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 001E4430 push 0xFFFFFFFF
    Push(c, 0x372178u);  // 001E4432 push 0x372178
    c.eax = R32(c.fs_base);  // 001E4437 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 001E443D push eax
    W32(c.fs_base, c.esp);  // 001E443E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 001E4445 push ecx
    Push(c, c.esi);  // 001E4446 push esi
    c.esi = c.ecx;  // 001E4447 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 001E4449 mov [esp+0x04], esi
    c.eax = R32(c.esp + 0x18u);  // 001E444D mov eax, [esp+0x18]
    c.ecx = R32(c.esp + 0x1Cu);  // 001E4451 mov ecx, [esp+0x1C]
    W32(c.esi + 0x4u, c.eax);  // 001E4455 mov [esi+0x04], eax
    c.eax = R32(c.esp + 0x20u);  // 001E4458 mov eax, [esp+0x20]
    W32(c.esi, 0x825C50u);  // 001E445C mov dword ptr [esi], 0x825C50
    c.edx = R32(c.ecx);  // 001E4462 mov edx, [ecx]
    W32(c.esi + 0x8u, c.edx);  // 001E4464 mov [esi+0x08], edx
    c.ecx = R32(c.eax);  // 001E4467 mov ecx, [eax]
    c.edx = R32(c.esp + 0x24u);  // 001E4469 mov edx, [esp+0x24]
    W32(c.esi + 0xCu, c.ecx);  // 001E446D mov [esi+0x0C], ecx
    c.eax = R32(c.edx);  // 001E4470 mov eax, [edx]
    c.ecx = R32(c.esp + 0x28u);  // 001E4472 mov ecx, [esp+0x28]
    W32(c.esi + 0x10u, c.eax);  // 001E4476 mov [esi+0x10], eax
    c.edx = R32(c.ecx);  // 001E4479 mov edx, [ecx]
    c.eax = R32(c.esp + 0x2Cu);  // 001E447B mov eax, [esp+0x2C]
    Push(c, c.eax);  // 001E447F push eax
    c.ecx = c.esi + 0x18u;  // 001E4480 lea ecx, [esi+0x18]
    W32(c.esp + 0x14u, 0x0u);  // 001E4483 mov dword ptr [esp+0x14], 0x00
    W32(c.esi + 0x14u, c.edx);  // 001E448B mov [esi+0x14], edx
    CallAt(c, 0x0011D5E0, 0x001E4493);  // 001E448E call 0x0011D5E0
    c.ecx = R32(c.esp + 0x8u);  // 001E4493 mov ecx, [esp+0x08]
    c.eax = c.esi;  // 001E4497 mov eax, esi
    c.esi = Pop(c);  // 001E4499 pop esi
    W32(c.fs_base, c.ecx);  // 001E449A mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 001E44A1 add esp, 0x10
    return Ret(c, 0x18);  // 001E44A4 ret 0x18
}

// ScrCallRecord5_Dtor: a call record's two script strings (+0x1c, +0x10) released and the base vtable 0x7f48d4 set
void ScrCallRecord5_Dtor(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 001E5770 push 0xFFFFFFFF
    Push(c, 0x372223u);  // 001E5772 push 0x372223
    c.eax = R32(c.fs_base);  // 001E5777 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 001E577D push eax
    W32(c.fs_base, c.esp);  // 001E577E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 001E5785 push ecx
    Push(c, c.esi);  // 001E5786 push esi
    c.esi = c.ecx;  // 001E5787 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 001E5789 mov [esp+0x04], esi
    c.ecx = c.esi + 0x1Cu;  // 001E578D lea ecx, [esi+0x1C]
    W32(c.esp + 0x10u, 0x1u);  // 001E5790 mov dword ptr [esp+0x10], 0x01
    CallAt(c, 0x0011D640, 0x001E579D);  // 001E5798 call 0x0011D640
    c.ecx = c.esi + 0x10u;  // 001E579D lea ecx, [esi+0x10]
    W8(c.esp + 0x10u, uint8_t(0x0u));  // 001E57A0 mov byte ptr [esp+0x10], 0x00
    CallAt(c, 0x0011D640, 0x001E57AA);  // 001E57A5 call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 001E57AA mov ecx, [esp+0x08]
    W32(c.esi, 0x7F48D4u);  // 001E57AE mov dword ptr [esi], 0x7F48D4
    c.esi = Pop(c);  // 001E57B4 pop esi
    W32(c.fs_base, c.ecx);  // 001E57B5 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 001E57BC add esp, 0x10
    return Ret(c);  // 001E57BF ret
}

// ScrCallRecord6_Dtor: a call record's script string (+0x18) released and the base vtable 0x7f48d4 set
void ScrCallRecord6_Dtor(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 001E5850 push 0xFFFFFFFF
    Push(c, 0x372178u);  // 001E5852 push 0x372178
    c.eax = R32(c.fs_base);  // 001E5857 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 001E585D push eax
    W32(c.fs_base, c.esp);  // 001E585E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 001E5865 push ecx
    Push(c, c.esi);  // 001E5866 push esi
    c.esi = c.ecx;  // 001E5867 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 001E5869 mov [esp+0x04], esi
    c.ecx = c.esi + 0x18u;  // 001E586D lea ecx, [esi+0x18]
    W32(c.esp + 0x10u, 0x0u);  // 001E5870 mov dword ptr [esp+0x10], 0x00
    CallAt(c, 0x0011D640, 0x001E587D);  // 001E5878 call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 001E587D mov ecx, [esp+0x08]
    W32(c.esi, 0x7F48D4u);  // 001E5881 mov dword ptr [esi], 0x7F48D4
    c.esi = Pop(c);  // 001E5887 pop esi
    W32(c.fs_base, c.ecx);  // 001E5888 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 001E588F add esp, 0x10
    return Ret(c);  // 001E5892 ret
}
}  // namespace
}  // namespace

using namespace decomp;
DECOMP_FUNC(001E4150) { ScrCallRecord5_Init(ctx); }
DECOMP_FUNC(001E41F0) { ScrCallRecord5_Invoke(ctx); }
DECOMP_FUNC(001E4430) { ScrCallRecord6_Init(ctx); }
DECOMP_FUNC(001E5770) { ScrCallRecord5_Dtor(ctx); }
DECOMP_FUNC(001E5850) { ScrCallRecord6_Dtor(ctx); }

// ---- from scr_mid.cpp ----
// Middle-sized script functions: the script system's destructors and registrations, entity field updates for
// tracking, sounds, vehicles and turrets, key array maps, and the CRT's strcat and strstr.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written instruction for instruction (each line has the instruction it comes from): every register the game's code
// sets is set the same way, pushes land where the game's do, calls are made with the game's return addresses, and the
// branches are the game's (a goto to the label of each instruction it jumps to).
namespace decomp {
namespace {
using namespace regs;

// CRT_strcat: strcat: the second string appended to the first, word at a time where aligned; the destination returned
void CRT_strcat(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.esp + 0xCu);  // 001EE960 mov ecx, [esp+0x0C]
    Push(c, c.edi);  // 001EE964 push edi
    if (c.ecx == 0) goto loc_001EEA24;  // 001EE967 jz 0x001EEA24
    c.edi = R32(c.esp + 0x8u);  // 001EE96D mov edi, [esp+0x08]
    Push(c, c.esi);  // 001EE971 push esi
    ua = c.edi; ub = 0x3u;
    Push(c, c.ebx);  // 001EE978 push ebx
    if ((ua & ub) == 0) goto loc_001EE98C;  // 001EE979 jz 0x001EE98C
loc_001EE97B:
    SetLow8(c.eax, uint32_t(R8(c.edi)));  // 001EE97B mov al, byte ptr [edi]
    c.edi = c.edi + 0x1u;  // 001EE97D add edi, 0x01
    if ((c.eax & 0xFF) == 0) goto loc_001EE9BD;  // 001EE982 jz 0x001EE9BD
    if ((c.edi & 0x3u) != 0) goto loc_001EE97B;  // 001EE98A jnz 0x001EE97B
loc_001EE98C:
    c.eax = R32(c.edi);  // 001EE98C mov eax, [edi]
    c.edx = 0x7EFEFEFFu;  // 001EE98E mov edx, 0x7EFEFEFF
    c.edx = c.edx + c.eax;  // 001EE993 add edx, eax
    c.eax = c.eax ^ 0xFFFFFFFFu;  // 001EE995 xor eax, 0xFFFFFFFF
    c.eax = c.eax ^ c.edx;  // 001EE998 xor eax, edx
    c.edi = c.edi + 0x4u;  // 001EE99A add edi, 0x04
    if ((c.eax & 0x81010100u) == 0) goto loc_001EE98C;  // 001EE9A2 jz 0x001EE98C
    c.eax = R32(c.edi - 0x4u);  // 001EE9A4 mov eax, [edi-0x04]
    if ((c.eax & 0xFF) == 0) goto loc_001EE9CC;  // 001EE9A9 jz 0x001EE9CC
    if (((c.eax >> 8) & 0xFF) == 0) goto loc_001EE9C7;  // 001EE9AD jz 0x001EE9C7
    if ((c.eax & 0xFF0000u) == 0) goto loc_001EE9C2;  // 001EE9B4 jz 0x001EE9C2
    if ((c.eax & 0xFF000000u) != 0) goto loc_001EE98C;  // 001EE9BB jnz 0x001EE98C
loc_001EE9BD:
    c.edi = c.edi - 0x1u;  // 001EE9BD sub edi, 0x01
    goto loc_001EE9CF;  // 001EE9C0 jmp 0x001EE9CF
loc_001EE9C2:
    c.edi = c.edi - 0x2u;  // 001EE9C2 sub edi, 0x02
    goto loc_001EE9CF;  // 001EE9C5 jmp 0x001EE9CF
loc_001EE9C7:
    c.edi = c.edi - 0x3u;  // 001EE9C7 sub edi, 0x03
    goto loc_001EE9CF;  // 001EE9CA jmp 0x001EE9CF
loc_001EE9CC:
    c.edi = c.edi - 0x4u;  // 001EE9CC sub edi, 0x04
loc_001EE9CF:
    c.esi = R32(c.esp + 0x14u);  // 001EE9CF mov esi, [esp+0x14]
    if ((c.esi & 0x3u) != 0) goto loc_001EE9E4;  // 001EE9D9 jnz 0x001EE9E4
    c.ebx = c.ecx;  // 001EE9DB mov ebx, ecx
    c.ecx = c.ecx >> 2u;  // 001EE9DD shr ecx, 0x02
    if (c.ecx != 0) goto loc_001EEA3E;  // 001EE9E0 jnz 0x001EEA3E
    goto loc_001EEA06;  // 001EE9E2 jmp 0x001EEA06
loc_001EE9E4:
    SetLow8(c.edx, uint32_t(R8(c.esi)));  // 001EE9E4 mov dl, byte ptr [esi]
    c.esi = c.esi + 0x1u;  // 001EE9E6 add esi, 0x01
    if ((c.edx & 0xFF) == 0) goto loc_001EEA2A;  // 001EE9EB jz 0x001EEA2A
    W8(c.edi, uint8_t((c.edx & 0xFF)));  // 001EE9ED mov byte ptr [edi], dl
    c.edi = c.edi + 0x1u;  // 001EE9EF add edi, 0x01
    ua = c.ecx; ub = 0x1u;
    c.ecx = c.ecx - 0x1u;  // 001EE9F2 sub ecx, 0x01
    if (ua == ub) goto loc_001EEA20;  // 001EE9F5 jz 0x001EEA20
    if ((c.esi & 0x3u) != 0) goto loc_001EE9E4;  // 001EE9FD jnz 0x001EE9E4
    c.ebx = c.ecx;  // 001EE9FF mov ebx, ecx
    c.ecx = c.ecx >> 2u;  // 001EEA01 shr ecx, 0x02
    if (c.ecx != 0) goto loc_001EEA3E;  // 001EEA04 jnz 0x001EEA3E
loc_001EEA06:
    c.ecx = c.ebx;  // 001EEA06 mov ecx, ebx
    c.ecx = c.ecx & 0x3u;  // 001EEA08 and ecx, 0x03
    if (c.ecx == 0) goto loc_001EEA20;  // 001EEA0B jz 0x001EEA20
loc_001EEA0D:
    SetLow8(c.edx, uint32_t(R8(c.esi)));  // 001EEA0D mov dl, byte ptr [esi]
    c.esi = c.esi + 0x1u;  // 001EEA0F add esi, 0x01
    W8(c.edi, uint8_t((c.edx & 0xFF)));  // 001EEA12 mov byte ptr [edi], dl
    c.edi = c.edi + 0x1u;  // 001EEA14 add edi, 0x01
    if ((c.edx & 0xFF) == 0) goto loc_001EEA22;  // 001EEA19 jz 0x001EEA22
    ua = c.ecx; ub = 0x1u;
    c.ecx = c.ecx - 0x1u;  // 001EEA1B sub ecx, 0x01
    if (ua != ub) goto loc_001EEA0D;  // 001EEA1E jnz 0x001EEA0D
loc_001EEA20:
    W8(c.edi, uint8_t((c.ecx & 0xFF)));  // 001EEA20 mov byte ptr [edi], cl
loc_001EEA22:
    c.ebx = Pop(c);  // 001EEA22 pop ebx
    c.esi = Pop(c);  // 001EEA23 pop esi
loc_001EEA24:
    c.eax = R32(c.esp + 0x8u);  // 001EEA24 mov eax, [esp+0x08]
    c.edi = Pop(c);  // 001EEA28 pop edi
    return Ret(c);  // 001EEA29 ret
loc_001EEA2A:
    W8(c.edi, uint8_t((c.edx & 0xFF)));  // 001EEA2A mov byte ptr [edi], dl
    c.eax = R32(c.esp + 0x10u);  // 001EEA2C mov eax, [esp+0x10]
    c.ebx = Pop(c);  // 001EEA30 pop ebx
    c.esi = Pop(c);  // 001EEA31 pop esi
    c.edi = Pop(c);  // 001EEA32 pop edi
    return Ret(c);  // 001EEA33 ret
loc_001EEA34:
    W32(c.edi, c.edx);  // 001EEA34 mov [edi], edx
    c.edi = c.edi + 0x4u;  // 001EEA36 add edi, 0x04
    ua = c.ecx; ub = 0x1u;
    c.ecx = c.ecx - 0x1u;  // 001EEA39 sub ecx, 0x01
    if (ua == ub) goto loc_001EEA06;  // 001EEA3C jz 0x001EEA06
loc_001EEA3E:
    c.edx = 0x7EFEFEFFu;  // 001EEA3E mov edx, 0x7EFEFEFF
    c.eax = R32(c.esi);  // 001EEA43 mov eax, [esi]
    c.edx = c.edx + c.eax;  // 001EEA45 add edx, eax
    c.eax = c.eax ^ 0xFFFFFFFFu;  // 001EEA47 xor eax, 0xFFFFFFFF
    c.eax = c.eax ^ c.edx;  // 001EEA4A xor eax, edx
    c.edx = R32(c.esi);  // 001EEA4C mov edx, [esi]
    c.esi = c.esi + 0x4u;  // 001EEA4E add esi, 0x04
    if ((c.eax & 0x81010100u) == 0) goto loc_001EEA34;  // 001EEA56 jz 0x001EEA34
    if ((c.edx & 0xFF) == 0) goto loc_001EEA2A;  // 001EEA5A jz 0x001EEA2A
    if (((c.edx >> 8) & 0xFF) != 0) {  // 001EEA5E jz 0x001EEA8A
        if ((c.edx & 0xFF0000u) != 0) {  // 001EEA66 jz 0x001EEA7A
            if ((c.edx & 0xFF000000u) != 0) goto loc_001EEA34;  // 001EEA6E jnz 0x001EEA34
            W32(c.edi, c.edx);  // 001EEA70 mov [edi], edx
            c.eax = R32(c.esp + 0x10u);  // 001EEA72 mov eax, [esp+0x10]
            c.ebx = Pop(c);  // 001EEA76 pop ebx
            c.esi = Pop(c);  // 001EEA77 pop esi
            c.edi = Pop(c);  // 001EEA78 pop edi
            return Ret(c);  // 001EEA79 ret
        }
        W16(c.edi, uint16_t((c.edx & 0xFFFF)));  // 001EEA7A mov word ptr [edi], dx
        c.edx = 0u;  // 001EEA7D xor edx, edx
        c.eax = R32(c.esp + 0x10u);  // 001EEA7F mov eax, [esp+0x10]
        W8(c.edi + 0x2u, uint8_t((c.edx & 0xFF)));  // 001EEA83 mov byte ptr [edi+0x02], dl
        c.ebx = Pop(c);  // 001EEA86 pop ebx
        c.esi = Pop(c);  // 001EEA87 pop esi
        c.edi = Pop(c);  // 001EEA88 pop edi
        return Ret(c);  // 001EEA89 ret
    }
    W16(c.edi, uint16_t((c.edx & 0xFFFF)));  // 001EEA8A mov word ptr [edi], dx
    c.eax = R32(c.esp + 0x10u);  // 001EEA8D mov eax, [esp+0x10]
    c.ebx = Pop(c);  // 001EEA91 pop ebx
    c.esi = Pop(c);  // 001EEA92 pop esi
    c.edi = Pop(c);  // 001EEA93 pop edi
    return Ret(c);  // 001EEA94 ret
}

// CRT_strstr: strstr: the first place the second string occurs in the first, word at a time while scanning; 0 when it does not
void CRT_strstr(X86Context& c) {
    goto loc_001EFB10;
loc_001EF5D0:
    c.eax = c.edx - 0x1u;  // 001EF5D0 lea eax, [edx-0x01]
    c.ebx = Pop(c);  // 001EF5D3 pop ebx
    return Ret(c);  // 001EF5D4 ret
loc_001EF5E6:
    Push(c, c.ebx);  // 001EF5E6 push ebx
    c.ebx = c.eax;  // 001EF5E7 mov ebx, eax
    c.eax = c.eax << 8u;  // 001EF5E9 shl eax, 0x08
    c.edx = R32(c.esp + 0x8u);  // 001EF5EC mov edx, [esp+0x08]
    if ((c.edx & 0x3u) == 0) goto loc_001EF60D;  // 001EF5F6 jz 0x001EF60D
loc_001EF5F8:
    SetLow8(c.ecx, uint32_t(R8(c.edx)));  // 001EF5F8 mov cl, byte ptr [edx]
    c.edx = c.edx + 0x1u;  // 001EF5FA add edx, 0x01
    if ((c.ecx & 0xFF) == (c.ebx & 0xFF)) goto loc_001EF5D0;  // 001EF5FF jz 0x001EF5D0
    if ((c.ecx & 0xFF) == 0) goto loc_001EF656;  // 001EF603 jz 0x001EF656
    if ((c.edx & 0x3u) != 0) goto loc_001EF5F8;  // 001EF60B jnz 0x001EF5F8
loc_001EF60D:
    c.ebx = c.ebx | c.eax;  // 001EF60D or ebx, eax
    Push(c, c.edi);  // 001EF60F push edi
    c.eax = c.ebx;  // 001EF610 mov eax, ebx
    c.ebx = c.ebx << 16u;  // 001EF612 shl ebx, 0x10
    Push(c, c.esi);  // 001EF615 push esi
    c.ebx = c.ebx | c.eax;  // 001EF616 or ebx, eax
loc_001EF618:
    c.ecx = R32(c.edx);  // 001EF618 mov ecx, [edx]
    c.edi = 0x7EFEFEFFu;  // 001EF61A mov edi, 0x7EFEFEFF
    c.eax = c.ecx;  // 001EF61F mov eax, ecx
    c.esi = c.edi;  // 001EF621 mov esi, edi
    c.ecx = c.ecx ^ c.ebx;  // 001EF623 xor ecx, ebx
    c.esi = c.esi + c.eax;  // 001EF625 add esi, eax
    c.edi = c.edi + c.ecx;  // 001EF627 add edi, ecx
    c.ecx = c.ecx ^ 0xFFFFFFFFu;  // 001EF629 xor ecx, 0xFFFFFFFF
    c.eax = c.eax ^ 0xFFFFFFFFu;  // 001EF62C xor eax, 0xFFFFFFFF
    c.ecx = c.ecx ^ c.edi;  // 001EF62F xor ecx, edi
    c.eax = c.eax ^ c.esi;  // 001EF631 xor eax, esi
    c.edx = c.edx + 0x4u;  // 001EF633 add edx, 0x04
    c.ecx = c.ecx & 0x81010100u;  // 001EF636 and ecx, 0x81010100
    if (c.ecx != 0) goto loc_001EF65A;  // 001EF63C jnz 0x001EF65A
    c.eax = c.eax & 0x81010100u;  // 001EF63E and eax, 0x81010100
    if (c.eax == 0) goto loc_001EF618;  // 001EF643 jz 0x001EF618
    c.eax = c.eax & 0x1010100u;  // 001EF645 and eax, 0x1010100
    if (c.eax != 0) goto loc_001EF654;  // 001EF64A jnz 0x001EF654
    c.esi = c.esi & 0x80000000u;  // 001EF64C and esi, 0x80000000
    if (c.esi != 0) goto loc_001EF618;  // 001EF652 jnz 0x001EF618
loc_001EF654:
    c.esi = Pop(c);  // 001EF654 pop esi
    c.edi = Pop(c);  // 001EF655 pop edi
loc_001EF656:
    c.ebx = Pop(c);  // 001EF656 pop ebx
    c.eax = 0u;  // 001EF657 xor eax, eax
    return Ret(c);  // 001EF659 ret
loc_001EF65A:
    c.eax = R32(c.edx - 0x4u);  // 001EF65A mov eax, [edx-0x04]
    if ((c.eax & 0xFF) != (c.ebx & 0xFF)) {  // 001EF65F jz 0x001EF697
        if ((c.eax & 0xFF) == 0) goto loc_001EF654;  // 001EF663 jz 0x001EF654
        if (((c.eax >> 8) & 0xFF) != (c.ebx & 0xFF)) {  // 001EF667 jz 0x001EF690
            if (((c.eax >> 8) & 0xFF) == 0) goto loc_001EF654;  // 001EF66B jz 0x001EF654
            c.eax = c.eax >> 16u;  // 001EF66D shr eax, 0x10
            if ((c.eax & 0xFF) != (c.ebx & 0xFF)) {  // 001EF672 jz 0x001EF689
                if ((c.eax & 0xFF) == 0) goto loc_001EF654;  // 001EF676 jz 0x001EF654
                if (((c.eax >> 8) & 0xFF) != (c.ebx & 0xFF)) {  // 001EF67A jz 0x001EF682
                    if (((c.eax >> 8) & 0xFF) == 0) goto loc_001EF654;  // 001EF67E jz 0x001EF654
                    goto loc_001EF618;  // 001EF680 jmp 0x001EF618
                }
                c.esi = Pop(c);  // 001EF682 pop esi
                c.edi = Pop(c);  // 001EF683 pop edi
                c.eax = c.edx - 0x1u;  // 001EF684 lea eax, [edx-0x01]
                c.ebx = Pop(c);  // 001EF687 pop ebx
                return Ret(c);  // 001EF688 ret
            }
            c.eax = c.edx - 0x2u;  // 001EF689 lea eax, [edx-0x02]
            c.esi = Pop(c);  // 001EF68C pop esi
            c.edi = Pop(c);  // 001EF68D pop edi
            c.ebx = Pop(c);  // 001EF68E pop ebx
            return Ret(c);  // 001EF68F ret
        }
        c.eax = c.edx - 0x3u;  // 001EF690 lea eax, [edx-0x03]
        c.esi = Pop(c);  // 001EF693 pop esi
        c.edi = Pop(c);  // 001EF694 pop edi
        c.ebx = Pop(c);  // 001EF695 pop ebx
        return Ret(c);  // 001EF696 ret
    }
    c.eax = c.edx - 0x4u;  // 001EF697 lea eax, [edx-0x04]
    c.esi = Pop(c);  // 001EF69A pop esi
    c.edi = Pop(c);  // 001EF69B pop edi
    c.ebx = Pop(c);  // 001EF69C pop ebx
    return Ret(c);  // 001EF69D ret
loc_001EFB10:
    c.ecx = R32(c.esp + 0x8u);  // 001EFB10 mov ecx, [esp+0x08]
    Push(c, c.edi);  // 001EFB14 push edi
    Push(c, c.ebx);  // 001EFB15 push ebx
    Push(c, c.esi);  // 001EFB16 push esi
    SetLow8(c.edx, uint32_t(R8(c.ecx)));  // 001EFB17 mov dl, byte ptr [ecx]
    c.edi = R32(c.esp + 0x10u);  // 001EFB19 mov edi, [esp+0x10]
    if ((c.edx & 0xFF) == 0) goto loc_001EFB90;  // 001EFB1F jz 0x001EFB90
    SetHigh8(c.edx, uint32_t(R8(c.ecx + 0x1u)));  // 001EFB21 mov dh, byte ptr [ecx+0x01]
    if (((c.edx >> 8) & 0xFF) == 0) goto loc_001EFB7D;  // 001EFB26 jz 0x001EFB7D
loc_001EFB28:
    c.esi = c.edi;  // 001EFB28 mov esi, edi
    c.ecx = R32(c.esp + 0x14u);  // 001EFB2A mov ecx, [esp+0x14]
    SetLow8(c.eax, uint32_t(R8(c.edi)));  // 001EFB2E mov al, byte ptr [edi]
    c.esi = c.esi + 0x1u;  // 001EFB30 add esi, 0x01
    if ((c.eax & 0xFF) == (c.edx & 0xFF)) goto loc_001EFB4E;  // 001EFB35 jz 0x001EFB4E
    if ((c.eax & 0xFF) == 0) goto loc_001EFB48;  // 001EFB39 jz 0x001EFB48
loc_001EFB3B:
    SetLow8(c.eax, uint32_t(R8(c.esi)));  // 001EFB3B mov al, byte ptr [esi]
    c.esi = c.esi + 0x1u;  // 001EFB3D add esi, 0x01
loc_001EFB40:
    if ((c.eax & 0xFF) == (c.edx & 0xFF)) goto loc_001EFB4E;  // 001EFB42 jz 0x001EFB4E
    if ((c.eax & 0xFF) != 0) goto loc_001EFB3B;  // 001EFB46 jnz 0x001EFB3B
loc_001EFB48:
    c.esi = Pop(c);  // 001EFB48 pop esi
    c.ebx = Pop(c);  // 001EFB49 pop ebx
    c.edi = Pop(c);  // 001EFB4A pop edi
    c.eax = 0u;  // 001EFB4B xor eax, eax
    return Ret(c);  // 001EFB4D ret
loc_001EFB4E:
    SetLow8(c.eax, uint32_t(R8(c.esi)));  // 001EFB4E mov al, byte ptr [esi]
    c.esi = c.esi + 0x1u;  // 001EFB50 add esi, 0x01
    if ((c.eax & 0xFF) != ((c.edx >> 8) & 0xFF)) goto loc_001EFB40;  // 001EFB55 jnz 0x001EFB40
    c.edi = c.esi - 0x1u;  // 001EFB57 lea edi, [esi-0x01]
loc_001EFB5A:
    SetHigh8(c.eax, uint32_t(R8(c.ecx + 0x2u)));  // 001EFB5A mov ah, byte ptr [ecx+0x02]
    if (((c.eax >> 8) & 0xFF) == 0) goto loc_001EFB89;  // 001EFB5F jz 0x001EFB89
    SetLow8(c.eax, uint32_t(R8(c.esi)));  // 001EFB61 mov al, byte ptr [esi]
    c.esi = c.esi + 0x2u;  // 001EFB63 add esi, 0x02
    if ((c.eax & 0xFF) != ((c.eax >> 8) & 0xFF)) goto loc_001EFB28;  // 001EFB68 jnz 0x001EFB28
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x3u)));  // 001EFB6A mov al, byte ptr [ecx+0x03]
    if ((c.eax & 0xFF) == 0) goto loc_001EFB89;  // 001EFB6F jz 0x001EFB89
    SetHigh8(c.eax, uint32_t(R8(c.esi - 0x1u)));  // 001EFB71 mov ah, byte ptr [esi-0x01]
    c.ecx = c.ecx + 0x2u;  // 001EFB74 add ecx, 0x02
    if ((c.eax & 0xFF) == ((c.eax >> 8) & 0xFF)) goto loc_001EFB5A;  // 001EFB79 jz 0x001EFB5A
    goto loc_001EFB28;  // 001EFB7B jmp 0x001EFB28
loc_001EFB7D:
    c.eax = 0u;  // 001EFB7D xor eax, eax
    c.esi = Pop(c);  // 001EFB7F pop esi
    c.ebx = Pop(c);  // 001EFB80 pop ebx
    c.edi = Pop(c);  // 001EFB81 pop edi
    SetLow8(c.eax, (c.edx & 0xFF));  // 001EFB82 mov al, dl
    goto loc_001EF5E6;  // 001EFB84 jmp 0x001EF5E6
loc_001EFB89:
    c.eax = c.edi - 0x1u;  // 001EFB89 lea eax, [edi-0x01]
    c.esi = Pop(c);  // 001EFB8C pop esi
    c.ebx = Pop(c);  // 001EFB8D pop ebx
    c.edi = Pop(c);  // 001EFB8E pop edi
    return Ret(c);  // 001EFB8F ret
loc_001EFB90:
    c.eax = c.edi;  // 001EFB90 mov eax, edi
    c.esi = Pop(c);  // 001EFB92 pop esi
    c.ebx = Pop(c);  // 001EFB93 pop ebx
    c.edi = Pop(c);  // 001EFB94 pop edi
    return Ret(c);  // 001EFB95 ret
}
}  // namespace
}  // namespace

using namespace decomp;
DECOMP_FUNC(001EE960) { CRT_strcat(ctx); }
DECOMP_FUNC(001EFB10) { CRT_strstr(ctx); }

// ---- from scr_small2.cpp ----
// Small script functions, second batch: key tables, entity fields read by the script natives, script arrays, actor
// alertness threads and script call records.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written instruction for instruction (each line has the instruction it comes from): every register the game's code
// sets is set the same way, pushes land where the game's do, calls are made with the game's return addresses, and the
// branches are the game's (a goto to the label of each instruction it jumps to).
namespace decomp {
namespace {
using namespace regs;

// ScrKeyTable_GetByKey: the value of a key in a script key table (count, entries of key and value at +8): false when it is missing; else the value passed through the hook at 0x922e70 when one is set and accepts it, or through 0x11db10
void ScrKeyTable_GetByKey(X86Context& c) {
    uint32_t ua = 0;
    c.ecx = R32(c.esp + 0x4u);  // 0011E800 mov ecx, [esp+0x04]
    c.edx = R32(c.ecx);  // 0011E804 mov edx, [ecx]
    Push(c, c.esi);  // 0011E806 push esi
    c.eax = 0u;  // 0011E807 xor eax, eax
    ua = c.edx;
    Push(c, c.edi);  // 0011E80B push edi
    if (int32_t(ua) == 0) goto loc_0011E823;  // 0011E80C jbe 0x0011E823
    c.esi = R32(c.ecx + 0x8u);  // 0011E80E mov esi, [ecx+0x08]
    c.edi = R32(c.esp + 0x10u);  // 0011E811 mov edi, [esp+0x10]
    c.ecx = c.esi;  // 0011E815 mov ecx, esi
loc_0011E817:
    if (R32(c.ecx) == c.edi) goto loc_0011E828;  // 0011E819 jz 0x0011E828
    c.eax = c.eax + 1u;  // 0011E81B inc eax
    c.ecx = c.ecx + 0x8u;  // 0011E81C add ecx, 0x08
    if (c.eax < c.edx) goto loc_0011E817;  // 0011E821 jb 0x0011E817
loc_0011E823:
    c.edi = Pop(c);  // 0011E823 pop edi
    c.esi = Pop(c);  // 0011E824 pop esi
    SetLow8(c.eax, 0u);  // 0011E825 xor al, al
    return Ret(c);  // 0011E827 ret
loc_0011E828:
    c.esi = c.esi + c.eax * 8 + 0x4u;  // 0011E828 lea esi, [esi+eax*8+0x04]
    if (c.esi == 0) goto loc_0011E823;  // 0011E82E jz 0x0011E823
    c.eax = R32(0x922E70u);  // 0011E830 mov eax, [0x00922E70]
    if (c.eax != 0) {  // 0011E837 jz 0x0011E85A
        Push(c, 0x0u);  // 0011E839 push 0x00
        c.ecx = c.esp + 0x10u;  // 0011E83B lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 0011E83F push ecx
        Push(c, 0x0u);  // 0011E840 push 0x00
        Push(c, 0x0u);  // 0011E842 push 0x00
        Push(c, c.edi);  // 0011E844 push edi
        W32(c.esp + 0x20u, 0x0u);  // 0011E845 mov dword ptr [esp+0x20], 0x00
        CallAt(c, c.eax, 0x0011E84F);  // 0011E84D call eax
        c.eax = R32(c.esp + 0x20u);  // 0011E84F mov eax, [esp+0x20]
        c.esp = c.esp + 0x14u;  // 0011E853 add esp, 0x14
        if (c.eax != 0) goto loc_0011E85F;  // 0011E858 jnz 0x0011E85F
    }
    c.eax = 0x11DB10u;  // 0011E85A mov eax, 0x11DB10
loc_0011E85F:
    c.edx = R32(c.esp + 0x14u);  // 0011E85F mov edx, [esp+0x14]
    c.ecx = R32(c.esi);  // 0011E863 mov ecx, [esi]
    Push(c, c.edx);  // 0011E865 push edx
    Push(c, c.ecx);  // 0011E866 push ecx
    CallAt(c, c.eax, 0x0011E869);  // 0011E867 call eax
    c.esp = c.esp + 0x8u;  // 0011E869 add esp, 0x08
    c.edi = Pop(c);  // 0011E86C pop edi
    c.esi = Pop(c);  // 0011E86D pop esi
    return Ret(c);  // 0011E86E ret
}

// ScrEnt_GetBoolField1E46: whether an entity's boolean field 0x1e46f957 is set (false for a bad entity or a missing field; the default 0x922ed0 when absent), written to the first argument
void ScrEnt_GetBoolField1E46(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0012DC30 push esi
    c.esi = R32(c.esp + 0xCu);  // 0012DC31 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0012DC35 push esi
    CallAt(c, R32(0x922214u), 0x0012DC3C);  // 0012DC36 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012DC3C add esp, 0x04
    if (c.eax != 0) {  // 0012DC41 jz 0x0012DC50
        Push(c, c.esi);  // 0012DC43 push esi
        CallAt(c, 0x0011DB20, 0x0012DC49);  // 0012DC44 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012DC49 add esp, 0x04
        if (c.eax != 0) goto loc_0012DC59;  // 0012DC4E jnz 0x0012DC59
    }
    c.eax = R32(c.esp + 0x8u);  // 0012DC50 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0012DC54 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012DC57 pop esi
    return Ret(c);  // 0012DC58 ret
loc_0012DC59:
    Push(c, 0x1E46F957u);  // 0012DC59 push 0x1E46F957
    c.ecx = c.eax;  // 0012DC5E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012DC65);  // 0012DC60 call 0x0011DB70
    ua = c.eax;
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0012DC67 mov cl, byte ptr [0x00922ED0]
    if (ua != 0) {  // 0012DC6D jz 0x0012DC7E
        SetLow8(c.eax, uint32_t(R8(c.eax)));  // 0012DC6F mov al, byte ptr [eax]
        ua = (c.eax & 0xFF); ub = (c.ecx & 0xFF);
        c.eax = R32(c.esp + 0x8u);  // 0012DC73 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012DC77 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012DC7A mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0012DC7C pop esi
        return Ret(c);  // 0012DC7D ret
    }
    SetLow8(c.eax, (c.ecx & 0xFF));  // 0012DC7E mov al, cl
    ua = (c.eax & 0xFF); ub = (c.ecx & 0xFF);
    c.eax = R32(c.esp + 0x8u);  // 0012DC82 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012DC86 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012DC89 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012DC8B pop esi
    return Ret(c);  // 0012DC8C ret
}

// ScrEnt_GetBoolFieldB2F8: the same for field 0xb2f8556f
void ScrEnt_GetBoolFieldB2F8(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0012EBD0 push esi
    c.esi = R32(c.esp + 0xCu);  // 0012EBD1 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 0012EBD5 push esi
    CallAt(c, R32(0x922214u), 0x0012EBDC);  // 0012EBD6 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012EBDC add esp, 0x04
    if (c.eax != 0) {  // 0012EBE1 jz 0x0012EBF0
        Push(c, c.esi);  // 0012EBE3 push esi
        CallAt(c, 0x0011DB20, 0x0012EBE9);  // 0012EBE4 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0012EBE9 add esp, 0x04
        if (c.eax != 0) goto loc_0012EBF9;  // 0012EBEE jnz 0x0012EBF9
    }
    c.eax = R32(c.esp + 0x8u);  // 0012EBF0 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 0012EBF4 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 0012EBF7 pop esi
    return Ret(c);  // 0012EBF8 ret
loc_0012EBF9:
    Push(c, 0xB2F8556Fu);  // 0012EBF9 push 0xB2F8556F
    c.ecx = c.eax;  // 0012EBFE mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0012EC05);  // 0012EC00 call 0x0011DB70
    ua = c.eax;
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0012EC07 mov cl, byte ptr [0x00922ED0]
    if (ua != 0) {  // 0012EC0D jz 0x0012EC1E
        SetLow8(c.eax, uint32_t(R8(c.eax)));  // 0012EC0F mov al, byte ptr [eax]
        ua = (c.eax & 0xFF); ub = (c.ecx & 0xFF);
        c.eax = R32(c.esp + 0x8u);  // 0012EC13 mov eax, [esp+0x08]
        SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012EC17 setnz cl
        W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012EC1A mov byte ptr [eax], cl
        c.esi = Pop(c);  // 0012EC1C pop esi
        return Ret(c);  // 0012EC1D ret
    }
    SetLow8(c.eax, (c.ecx & 0xFF));  // 0012EC1E mov al, cl
    ua = (c.eax & 0xFF); ub = (c.ecx & 0xFF);
    c.eax = R32(c.esp + 0x8u);  // 0012EC22 mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0012EC26 setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 0012EC29 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 0012EC2B pop esi
    return Ret(c);  // 0012EC2C ret
}

// ScrEnt_HasStringField30B1: whether an entity's field 0x30b1c2 holds a string (0x45cd00), written to the first argument; the temporary freed (0x2f5e10)
void ScrEnt_HasStringField30B1(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0xCu;  // 001469F0 sub esp, 0x0C
    Push(c, c.esi);  // 001469F3 push esi
    c.esi = R32(c.esp + 0x18u);  // 001469F4 mov esi, [esp+0x18]
    Push(c, c.esi);  // 001469F8 push esi
    CallAt(c, R32(0x922214u), 0x001469FF);  // 001469F9 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 001469FF add esp, 0x04
    if (c.eax != 0) {  // 00146A04 jz 0x00146A13
        Push(c, c.esi);  // 00146A06 push esi
        CallAt(c, 0x0011DB20, 0x00146A0C);  // 00146A07 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00146A0C add esp, 0x04
        if (c.eax != 0) goto loc_00146A1F;  // 00146A11 jnz 0x00146A1F
    }
    c.eax = R32(c.esp + 0x14u);  // 00146A13 mov eax, [esp+0x14]
    W8(c.eax, uint8_t(0x0u));  // 00146A17 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 00146A1A pop esi
    c.esp = c.esp + 0xCu;  // 00146A1B add esp, 0x0C
    return Ret(c);  // 00146A1E ret
loc_00146A1F:
    Push(c, 0x30B1C2u);  // 00146A1F push 0x30B1C2
    c.ecx = c.esp + 0x8u;  // 00146A24 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 00146A28 push ecx
    c.ecx = c.eax;  // 00146A29 mov ecx, eax
    CallAt(c, 0x0045CD00, 0x00146A30);  // 00146A2B call 0x0045CD00
    c.esi = R32(c.eax + 0x4u);  // 00146A30 mov esi, [eax+0x04]
    ua = c.esi;
    c.esi = R32(c.esp + 0x14u);  // 00146A35 mov esi, [esp+0x14]
    SetLow8(c.eax, (ua != 0) ? 1u : 0u);  // 00146A39 setnz al
    ua = (c.eax & 0xFF);
    c.eax = R32(c.esp + 0x4u);  // 00146A3E mov eax, [esp+0x04]
    SetLow8(c.edx, (ua != 0) ? 1u : 0u);  // 00146A42 setnz dl
    ua = c.eax;
    W8(c.esi, uint8_t((c.edx & 0xFF)));  // 00146A47 mov byte ptr [esi], dl
    if (ua != 0) {  // 00146A49 jz 0x00146A54
        Push(c, c.eax);  // 00146A4B push eax
        CallAt(c, 0x002F5E10, 0x00146A51);  // 00146A4C call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00146A51 add esp, 0x04
    }
    c.eax = c.esi;  // 00146A54 mov eax, esi
    c.esi = Pop(c);  // 00146A56 pop esi
    c.esp = c.esp + 0xCu;  // 00146A57 add esp, 0x0C
    return Ret(c);  // 00146A5A ret
}

// ScrEnt_HasStringField4CED: the same for field 0x4ced49f6
void ScrEnt_HasStringField4CED(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0xCu;  // 00146B30 sub esp, 0x0C
    Push(c, c.esi);  // 00146B33 push esi
    c.esi = R32(c.esp + 0x18u);  // 00146B34 mov esi, [esp+0x18]
    Push(c, c.esi);  // 00146B38 push esi
    CallAt(c, R32(0x922214u), 0x00146B3F);  // 00146B39 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00146B3F add esp, 0x04
    if (c.eax != 0) {  // 00146B44 jz 0x00146B53
        Push(c, c.esi);  // 00146B46 push esi
        CallAt(c, 0x0011DB20, 0x00146B4C);  // 00146B47 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00146B4C add esp, 0x04
        if (c.eax != 0) goto loc_00146B5F;  // 00146B51 jnz 0x00146B5F
    }
    c.eax = R32(c.esp + 0x14u);  // 00146B53 mov eax, [esp+0x14]
    W8(c.eax, uint8_t(0x0u));  // 00146B57 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 00146B5A pop esi
    c.esp = c.esp + 0xCu;  // 00146B5B add esp, 0x0C
    return Ret(c);  // 00146B5E ret
loc_00146B5F:
    Push(c, 0x4CED49F6u);  // 00146B5F push 0x4CED49F6
    c.ecx = c.esp + 0x8u;  // 00146B64 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 00146B68 push ecx
    c.ecx = c.eax;  // 00146B69 mov ecx, eax
    CallAt(c, 0x0045CD00, 0x00146B70);  // 00146B6B call 0x0045CD00
    c.esi = R32(c.eax + 0x4u);  // 00146B70 mov esi, [eax+0x04]
    ua = c.esi;
    c.esi = R32(c.esp + 0x14u);  // 00146B75 mov esi, [esp+0x14]
    SetLow8(c.eax, (ua != 0) ? 1u : 0u);  // 00146B79 setnz al
    ua = (c.eax & 0xFF);
    c.eax = R32(c.esp + 0x4u);  // 00146B7E mov eax, [esp+0x04]
    SetLow8(c.edx, (ua != 0) ? 1u : 0u);  // 00146B82 setnz dl
    ua = c.eax;
    W8(c.esi, uint8_t((c.edx & 0xFF)));  // 00146B87 mov byte ptr [esi], dl
    if (ua != 0) {  // 00146B89 jz 0x00146B94
        Push(c, c.eax);  // 00146B8B push eax
        CallAt(c, 0x002F5E10, 0x00146B91);  // 00146B8C call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00146B91 add esp, 0x04
    }
    c.eax = c.esi;  // 00146B94 mov eax, esi
    c.esi = Pop(c);  // 00146B96 pop esi
    c.esp = c.esp + 0xCu;  // 00146B97 add esp, 0x0C
    return Ret(c);  // 00146B9A ret
}

// ScrEnt_HasValidEntField31AA: whether an entity's field 0x31aaf853 names a valid entity (import 0x922214), written to the first argument
void ScrEnt_HasValidEntField31AA(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.esi);  // 00194400 push esi
    c.esi = R32(c.esp + 0xCu);  // 00194401 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 00194405 push esi
    CallAt(c, R32(0x922214u), 0x0019440C);  // 00194406 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0019440C add esp, 0x04
    if (c.eax != 0) {  // 00194411 jz 0x00194420
        Push(c, c.esi);  // 00194413 push esi
        CallAt(c, 0x0011DB20, 0x00194419);  // 00194414 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00194419 add esp, 0x04
        if (c.eax != 0) goto loc_00194429;  // 0019441E jnz 0x00194429
    }
    c.eax = R32(c.esp + 0x8u);  // 00194420 mov eax, [esp+0x08]
    W8(c.eax, uint8_t(0x0u));  // 00194424 mov byte ptr [eax], 0x00
    c.esi = Pop(c);  // 00194427 pop esi
    return Ret(c);  // 00194428 ret
loc_00194429:
    Push(c, 0x31AAF853u);  // 00194429 push 0x31AAF853
    c.ecx = c.eax;  // 0019442E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x00194435);  // 00194430 call 0x0011DB70
    if (c.eax != 0) {  // 00194437 jz 0x0019443D
        c.eax = R32(c.eax);  // 00194439 mov eax, [eax]
        goto loc_0019443F;  // 0019443B jmp 0x0019443F
    }
    c.eax = 0u;  // 0019443D xor eax, eax
loc_0019443F:
    Push(c, c.eax);  // 0019443F push eax
    CallAt(c, R32(0x922214u), 0x00194446);  // 00194440 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00194446 add esp, 0x04
    ua = c.eax;
    c.eax = R32(c.esp + 0x8u);  // 0019444B mov eax, [esp+0x08]
    SetLow8(c.ecx, (ua != 0) ? 1u : 0u);  // 0019444F setnz cl
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00194452 mov byte ptr [eax], cl
    c.esi = Pop(c);  // 00194454 pop esi
    return Ret(c);  // 00194455 ret
}

// IntArray_SwapPairs: an int array (+0 data, +8 count) walked with each entry swapped with the one the script import 0x92222c names, the array grown zeroed (0x15a90) where an index passes its end
void IntArray_SwapPairs(X86Context& c) {
    c.esp = c.esp - 0x8u;  // 001A95E0 sub esp, 0x08
    Push(c, c.esi);  // 001A95E3 push esi
    c.esi = R32(c.esp + 0x10u);  // 001A95E4 mov esi, [esp+0x10]
    c.eax = R32(c.esi + 0x8u);  // 001A95E8 mov eax, [esi+0x08]
    if (int32_t(c.eax) <= 0) goto loc_001A96BD;  // 001A95ED jle 0x001A96BD
    Push(c, c.ebx);  // 001A95F3 push ebx
    Push(c, c.ebp);  // 001A95F4 push ebp
    c.ebp = 0u;  // 001A95F5 xor ebp, ebp
    Push(c, c.edi);  // 001A95F7 push edi
    W32(c.esp + 0x1Cu, c.ebp);  // 001A95F8 mov [esp+0x1C], ebp
    c.ebx = 0x1u;  // 001A95FC mov ebx, 0x01
    goto loc_001A9607;  // 001A9601 jmp 0x001A9607
loc_001A9603:
    c.ebp = R32(c.esp + 0x1Cu);  // 001A9603 mov ebp, [esp+0x1C]
loc_001A9607:
    Push(c, c.eax);  // 001A9607 push eax
    CallAt(c, R32(0x92222Cu), 0x001A960E);  // 001A9608 call [0x0092222C]
    c.ecx = R32(c.esi + 0x8u);  // 001A960E mov ecx, [esi+0x08]
    c.edi = c.eax;  // 001A9611 mov edi, eax
    c.eax = c.ebx - 0x1u;  // 001A9613 lea eax, [ebx-0x01]
    c.esp = c.esp + 0x4u;  // 001A9616 add esp, 0x04
    if (c.eax >= c.ecx) {  // 001A961B jb 0x001A9629
        c.eax = c.ebx + 0x3u;  // 001A961D lea eax, [ebx+0x03]
        Push(c, c.eax);  // 001A9620 push eax
        Push(c, c.ebx);  // 001A9621 push ebx
        c.ecx = c.esi;  // 001A9622 mov ecx, esi
        CallAt(c, 0x00015A90, 0x001A9629);  // 001A9624 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 001A9629 mov eax, [esi]
    c.ecx = c.eax + c.ebp * 1;  // 001A962B lea ecx, [eax+ebp*1]
    c.ecx = R32(c.ecx);  // 001A962E mov ecx, [ecx]
    W32(c.esp + 0x14u, c.ecx);  // 001A9630 mov [esp+0x14], ecx
    if (c.edi >= R32(c.esi + 0x8u)) {  // 001A9637 jb 0x001A964A
        c.eax = c.edi + 0x4u;  // 001A9639 lea eax, [edi+0x04]
        Push(c, c.eax);  // 001A963C push eax
        c.ecx = c.edi + 0x1u;  // 001A963D lea ecx, [edi+0x01]
        Push(c, c.ecx);  // 001A9640 push ecx
        c.ecx = c.esi;  // 001A9641 mov ecx, esi
        CallAt(c, 0x00015A90, 0x001A9648);  // 001A9643 call 0x00015A90
        c.eax = R32(c.esi);  // 001A9648 mov eax, [esi]
    }
    c.ebp = c.edi * 4;  // 001A964A lea ebp, [edi*4]
    c.edx = c.eax + c.ebp * 1;  // 001A9651 lea edx, [eax+ebp*1]
    W32(c.esp + 0x10u, c.edx);  // 001A9654 mov [esp+0x10], edx
    c.edx = R32(c.esi + 0x8u);  // 001A9658 mov edx, [esi+0x08]
    c.ecx = c.ebx - 0x1u;  // 001A965B lea ecx, [ebx-0x01]
    if (c.ecx < c.edx) {  // 001A9660 jnb 0x001A9668
        c.ecx = R32(c.esp + 0x1Cu);  // 001A9662 mov ecx, [esp+0x1C]
        goto loc_001A967A;  // 001A9666 jmp 0x001A967A
    }
    c.edx = c.ebx + 0x3u;  // 001A9668 lea edx, [ebx+0x03]
    Push(c, c.edx);  // 001A966B push edx
    Push(c, c.ebx);  // 001A966C push ebx
    c.ecx = c.esi;  // 001A966D mov ecx, esi
    CallAt(c, 0x00015A90, 0x001A9674);  // 001A966F call 0x00015A90
    c.eax = R32(c.esi);  // 001A9674 mov eax, [esi]
    c.ecx = R32(c.esp + 0x1Cu);  // 001A9676 mov ecx, [esp+0x1C]
loc_001A967A:
    c.eax = c.eax + c.ecx;  // 001A967A add eax, ecx
    c.ecx = R32(c.esp + 0x10u);  // 001A967C mov ecx, [esp+0x10]
    c.edx = R32(c.ecx);  // 001A9680 mov edx, [ecx]
    W32(c.eax, c.edx);  // 001A9682 mov [eax], edx
    if (c.edi >= R32(c.esi + 0x8u)) {  // 001A9687 jb 0x001A9696
        c.eax = c.edi + 0x4u;  // 001A9689 lea eax, [edi+0x04]
        Push(c, c.eax);  // 001A968C push eax
        c.edi = c.edi + 1u;  // 001A968D inc edi
        Push(c, c.edi);  // 001A968E push edi
        c.ecx = c.esi;  // 001A968F mov ecx, esi
        CallAt(c, 0x00015A90, 0x001A9696);  // 001A9691 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 001A9696 mov eax, [esi]
    c.edx = R32(c.esp + 0x1Cu);  // 001A9698 mov edx, [esp+0x1C]
    c.ecx = R32(c.esp + 0x14u);  // 001A969C mov ecx, [esp+0x14]
    c.eax = c.eax + c.ebp;  // 001A96A0 add eax, ebp
    c.edx = c.edx + 0x4u;  // 001A96A2 add edx, 0x04
    c.ebx = c.ebx + 1u;  // 001A96A5 inc ebx
    W32(c.eax, c.ecx);  // 001A96A6 mov [eax], ecx
    c.eax = R32(c.esi + 0x8u);  // 001A96A8 mov eax, [esi+0x08]
    W32(c.esp + 0x1Cu, c.edx);  // 001A96AB mov [esp+0x1C], edx
    c.edx = c.ebx - 0x1u;  // 001A96AF lea edx, [ebx-0x01]
    if (int32_t(c.edx) < int32_t(c.eax)) goto loc_001A9603;  // 001A96B4 jl 0x001A9603
    c.edi = Pop(c);  // 001A96BA pop edi
    c.ebp = Pop(c);  // 001A96BB pop ebp
    c.ebx = Pop(c);  // 001A96BC pop ebx
loc_001A96BD:
    c.esi = Pop(c);  // 001A96BD pop esi
    c.esp = c.esp + 0x8u;  // 001A96BE add esp, 0x08
    return Ret(c);  // 001A96C1 ret
}

// ScrCall_Invoke7: a script call record (ecx): its seven words +8..+0x20 passed to the function at +4
void ScrCall_Invoke7(X86Context& c) {
    c.eax = R32(c.ecx + 0x20u);  // 001E4400 mov eax, [ecx+0x20]
    c.edx = R32(c.ecx + 0x1Cu);  // 001E4403 mov edx, [ecx+0x1C]
    Push(c, c.eax);  // 001E4406 push eax
    c.eax = R32(c.ecx + 0x18u);  // 001E4407 mov eax, [ecx+0x18]
    Push(c, c.edx);  // 001E440A push edx
    c.edx = R32(c.ecx + 0x14u);  // 001E440B mov edx, [ecx+0x14]
    Push(c, c.eax);  // 001E440E push eax
    c.eax = R32(c.ecx + 0x10u);  // 001E440F mov eax, [ecx+0x10]
    Push(c, c.edx);  // 001E4412 push edx
    c.edx = R32(c.ecx + 0xCu);  // 001E4413 mov edx, [ecx+0x0C]
    Push(c, c.eax);  // 001E4416 push eax
    Push(c, c.edx);  // 001E4417 push edx
    c.edx = R32(c.ecx + 0x8u);  // 001E4418 mov edx, [ecx+0x08]
    Push(c, c.ecx);  // 001E441B push ecx
    c.eax = c.esp;  // 001E441C mov eax, esp
    W32(c.eax, c.edx);  // 001E441E mov [eax], edx
    CallAt(c, R32(c.ecx + 0x4u), 0x001E4423);  // 001E4420 call [ecx+0x04]
    c.esp = c.esp + 0x1Cu;  // 001E4423 add esp, 0x1C
    return Ret(c);  // 001E4426 ret
}

// ScrCall_InvokeString: a script call record (ecx): its word +8, three words and a copy of its script string (+0x18) passed to the function at +4
void ScrCall_InvokeString(X86Context& c) {
    Push(c, c.ecx);  // 001E44B0 push ecx
    Push(c, c.esi);  // 001E44B1 push esi
    c.esi = c.ecx;  // 001E44B2 mov esi, ecx
    Push(c, c.ecx);  // 001E44B4 push ecx
    c.eax = c.esi + 0x18u;  // 001E44B5 lea eax, [esi+0x18]
    c.ecx = c.esp;  // 001E44B8 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 001E44BA mov [esp+0x08], esp
    Push(c, c.eax);  // 001E44BE push eax
    CallAt(c, 0x0011D5E0, 0x001E44C4);  // 001E44BF call 0x0011D5E0
    c.ecx = R32(c.esi + 0x14u);  // 001E44C4 mov ecx, [esi+0x14]
    c.edx = R32(c.esi + 0x10u);  // 001E44C7 mov edx, [esi+0x10]
    c.eax = R32(c.esi + 0xCu);  // 001E44CA mov eax, [esi+0x0C]
    Push(c, c.ecx);  // 001E44CD push ecx
    Push(c, c.edx);  // 001E44CE push edx
    Push(c, c.eax);  // 001E44CF push eax
    Push(c, c.ecx);  // 001E44D0 push ecx
    c.ecx = R32(c.esi + 0x8u);  // 001E44D1 mov ecx, [esi+0x08]
    c.eax = c.esp;  // 001E44D4 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 001E44D6 mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 001E44DA mov [eax], ecx
    CallAt(c, R32(c.esi + 0x4u), 0x001E44DF);  // 001E44DC call [esi+0x04]
    c.esp = c.esp + 0x14u;  // 001E44DF add esp, 0x14
    c.esi = Pop(c);  // 001E44E2 pop esi
    c.ecx = Pop(c);  // 001E44E3 pop ecx
    return Ret(c);  // 001E44E4 ret
}

// ScrCall_Invoke6: a script call record (ecx): its six words +8..+0x1c passed to the function at +4
void ScrCall_Invoke6(X86Context& c) {
    c.eax = R32(c.ecx + 0x1Cu);  // 001E44F0 mov eax, [ecx+0x1C]
    c.edx = R32(c.ecx + 0x18u);  // 001E44F3 mov edx, [ecx+0x18]
    Push(c, c.eax);  // 001E44F6 push eax
    c.eax = R32(c.ecx + 0x14u);  // 001E44F7 mov eax, [ecx+0x14]
    Push(c, c.edx);  // 001E44FA push edx
    c.edx = R32(c.ecx + 0x10u);  // 001E44FB mov edx, [ecx+0x10]
    Push(c, c.eax);  // 001E44FE push eax
    c.eax = R32(c.ecx + 0xCu);  // 001E44FF mov eax, [ecx+0x0C]
    Push(c, c.edx);  // 001E4502 push edx
    c.edx = R32(c.ecx + 0x8u);  // 001E4503 mov edx, [ecx+0x08]
    Push(c, c.eax);  // 001E4506 push eax
    Push(c, c.ecx);  // 001E4507 push ecx
    c.eax = c.esp;  // 001E4508 mov eax, esp
    W32(c.eax, c.edx);  // 001E450A mov [eax], edx
    CallAt(c, R32(c.ecx + 0x4u), 0x001E450F);  // 001E450C call [ecx+0x04]
    c.esp = c.esp + 0x18u;  // 001E450F add esp, 0x18
    return Ret(c);  // 001E4512 ret
}

// ScrValue_MakeUndefined: the argument's value cleared and made by 0x1811e0; the argument returned (ret 4)
void ScrValue_MakeUndefined(X86Context& c) {
    Push(c, c.ecx);  // 001E45F0 push ecx
    Push(c, c.esi);  // 001E45F1 push esi
    c.esi = R32(c.esp + 0xCu);  // 001E45F2 mov esi, [esp+0x0C]
    Push(c, c.esi);  // 001E45F6 push esi
    W32(c.esp + 0x8u, 0x0u);  // 001E45F7 mov dword ptr [esp+0x08], 0x00
    CallAt(c, 0x001811E0, 0x001E4604);  // 001E45FF call 0x001811E0
    c.eax = c.esi;  // 001E4604 mov eax, esi
    c.esi = Pop(c);  // 001E4606 pop esi
    c.ecx = Pop(c);  // 001E4607 pop ecx
    return Ret(c, 0x4);  // 001E4608 ret 0x04
}

// ScrValue_GetField: the argument's value cleared and filled by 0x52bd10 from field 0xa1763cc1 of the object 0xc bytes before ecx; the argument returned (ret 4)
void ScrValue_GetField(X86Context& c) {
    Push(c, c.ecx);  // 001E46D0 push ecx
    Push(c, c.esi);  // 001E46D1 push esi
    c.esi = R32(c.esp + 0xCu);  // 001E46D2 mov esi, [esp+0x0C]
    Push(c, 0xA1763CC1u);  // 001E46D6 push 0xA1763CC1
    Push(c, c.esi);  // 001E46DB push esi
    c.ecx = c.ecx + 0xFFFFFFF4u;  // 001E46DC add ecx, 0xFFFFFFF4
    W32(c.esp + 0xCu, 0x0u);  // 001E46DF mov dword ptr [esp+0x0C], 0x00
    CallAt(c, 0x0052BD10, 0x001E46EC);  // 001E46E7 call 0x0052BD10
    c.eax = c.esi;  // 001E46EC mov eax, esi
    c.esi = Pop(c);  // 001E46EE pop esi
    c.ecx = Pop(c);  // 001E46EF pop ecx
    return Ret(c, 0x4);  // 001E46F0 ret 0x04
}

// ScrObject_DeletingDtor: an object (ecx) destroyed (0x1e5740) and freed by the import 0x92292c when bit 0 of the argument is set; ecx returned (ret 4)
void ScrObject_DeletingDtor(X86Context& c) {
    Push(c, c.esi);  // 001E5640 push esi
    c.esi = c.ecx;  // 001E5641 mov esi, ecx
    CallAt(c, 0x001E5740, 0x001E5648);  // 001E5643 call 0x001E5740
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 001E564D jz 0x001E5659
        Push(c, c.esi);  // 001E564F push esi
        CallAt(c, R32(0x92292Cu), 0x001E5656);  // 001E5650 call [0x0092292C]
        c.esp = c.esp + 0x4u;  // 001E5656 add esp, 0x04
    }
    c.eax = c.esi;  // 001E5659 mov eax, esi
    c.esi = Pop(c);  // 001E565B pop esi
    return Ret(c, 0x4);  // 001E565C ret 0x04
}

// ScrObject2_DeletingDtor: the same with the destructor 0x1e5770 (ret 4)
void ScrObject2_DeletingDtor(X86Context& c) {
    Push(c, c.esi);  // 001E5750 push esi
    c.esi = c.ecx;  // 001E5751 mov esi, ecx
    CallAt(c, 0x001E5770, 0x001E5758);  // 001E5753 call 0x001E5770
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 001E575D jz 0x001E5769
        Push(c, c.esi);  // 001E575F push esi
        CallAt(c, R32(0x92292Cu), 0x001E5766);  // 001E5760 call [0x0092292C]
        c.esp = c.esp + 0x4u;  // 001E5766 add esp, 0x04
    }
    c.eax = c.esi;  // 001E5769 mov eax, esi
    c.esi = Pop(c);  // 001E576B pop esi
    return Ret(c, 0x4);  // 001E576C ret 0x04
}

// ScrObject3_DeletingDtor: the same with the destructor 0x1e5850 (ret 4)
void ScrObject3_DeletingDtor(X86Context& c) {
    Push(c, c.esi);  // 001E5830 push esi
    c.esi = c.ecx;  // 001E5831 mov esi, ecx
    CallAt(c, 0x001E5850, 0x001E5838);  // 001E5833 call 0x001E5850
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 001E583D jz 0x001E5849
        Push(c, c.esi);  // 001E583F push esi
        CallAt(c, R32(0x92292Cu), 0x001E5846);  // 001E5840 call [0x0092292C]
        c.esp = c.esp + 0x4u;  // 001E5846 add esp, 0x04
    }
    c.eax = c.esi;  // 001E5849 mov eax, esi
    c.esi = Pop(c);  // 001E584B pop esi
    return Ret(c, 0x4);  // 001E584C ret 0x04
}

// PtrArray_Push: a word appended to a pointer array (ecx: data, capacity, count), the array grown by four (0x11f660, old block freed by 0x2f5e10) when full (ret 4)
void PtrArray_Push(X86Context& c) {
    Push(c, c.esi);  // 001E5EC0 push esi
    c.esi = c.ecx;  // 001E5EC1 mov esi, ecx
    c.eax = R32(c.esi + 0x8u);  // 001E5EC3 mov eax, [esi+0x08]
    if (c.eax < R32(c.esi + 0x4u)) goto loc_001E5F0B;  // 001E5EC9 jb 0x001E5F0B
    Push(c, c.ebx);  // 001E5ECB push ebx
    c.ebx = c.eax + 0x4u;  // 001E5ECC lea ebx, [eax+0x04]
    Push(c, c.edi);  // 001E5ECF push edi
    c.eax = c.eax + 1u;  // 001E5ED0 inc eax
    Push(c, c.eax);  // 001E5ED1 push eax
    Push(c, c.ebx);  // 001E5ED2 push ebx
    c.ecx = c.esi;  // 001E5ED3 mov ecx, esi
    CallAt(c, 0x0011F660, 0x001E5EDA);  // 001E5ED5 call 0x0011F660
    c.ecx = R32(c.esi + 0x8u);  // 001E5EDA mov ecx, [esi+0x08]
    c.edi = c.eax;  // 001E5EDD mov edi, eax
    c.eax = 0u;  // 001E5EDF xor eax, eax
    if (int32_t(c.ecx) == 0) goto loc_001E5EF5;  // 001E5EE3 jbe 0x001E5EF5
loc_001E5EE5:
    c.ecx = R32(c.esi);  // 001E5EE5 mov ecx, [esi]
    c.edx = R32(c.ecx + c.eax * 4);  // 001E5EE7 mov edx, [ecx+eax*4]
    W32(c.edi + c.eax * 4, c.edx);  // 001E5EEA mov [edi+eax*4], edx
    c.ecx = R32(c.esi + 0x8u);  // 001E5EED mov ecx, [esi+0x08]
    c.eax = c.eax + 1u;  // 001E5EF0 inc eax
    if (c.eax < c.ecx) goto loc_001E5EE5;  // 001E5EF3 jb 0x001E5EE5
loc_001E5EF5:
    c.eax = R32(c.esi);  // 001E5EF5 mov eax, [esi]
    if (c.eax != 0) {  // 001E5EF9 jz 0x001E5F04
        Push(c, c.eax);  // 001E5EFB push eax
        CallAt(c, 0x002F5E10, 0x001E5F01);  // 001E5EFC call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 001E5F01 add esp, 0x04
    }
    W32(c.esi, c.edi);  // 001E5F04 mov [esi], edi
    c.edi = Pop(c);  // 001E5F06 pop edi
    W32(c.esi + 0x4u, c.ebx);  // 001E5F07 mov [esi+0x04], ebx
    c.ebx = Pop(c);  // 001E5F0A pop ebx
loc_001E5F0B:
    c.eax = R32(c.esi + 0x8u);  // 001E5F0B mov eax, [esi+0x08]
    c.edx = R32(c.esp + 0x8u);  // 001E5F0E mov edx, [esp+0x08]
    c.ecx = R32(c.esi);  // 001E5F12 mov ecx, [esi]
    c.edx = R32(c.edx);  // 001E5F14 mov edx, [edx]
    W32(c.ecx + c.eax * 4, c.edx);  // 001E5F16 mov [ecx+eax*4], edx
    W32(c.esi + 0x8u, R32(c.esi + 0x8u) + 1u);  // 001E5F19 inc [esi+0x08]
    c.esi = Pop(c);  // 001E5F1C pop esi
    return Ret(c, 0x4);  // 001E5F1D ret 0x04
}
}  // namespace
}  // namespace

using namespace decomp;

DECOMP_FUNC(0011E800) { ScrKeyTable_GetByKey(ctx); }
DECOMP_FUNC(0012DC30) { ScrEnt_GetBoolField1E46(ctx); }
DECOMP_FUNC(0012EBD0) { ScrEnt_GetBoolFieldB2F8(ctx); }
DECOMP_FUNC(001469F0) { ScrEnt_HasStringField30B1(ctx); }
DECOMP_FUNC(00146B30) { ScrEnt_HasStringField4CED(ctx); }
DECOMP_FUNC(00194400) { ScrEnt_HasValidEntField31AA(ctx); }
DECOMP_FUNC(001A95E0) { IntArray_SwapPairs(ctx); }
DECOMP_FUNC(001E4400) { ScrCall_Invoke7(ctx); }
DECOMP_FUNC(001E44B0) { ScrCall_InvokeString(ctx); }
DECOMP_FUNC(001E44F0) { ScrCall_Invoke6(ctx); }
DECOMP_FUNC(001E45F0) { ScrValue_MakeUndefined(ctx); }
DECOMP_FUNC(001E46D0) { ScrValue_GetField(ctx); }
DECOMP_FUNC(001E5640) { ScrObject_DeletingDtor(ctx); }
DECOMP_FUNC(001E5750) { ScrObject2_DeletingDtor(ctx); }
DECOMP_FUNC(001E5830) { ScrObject3_DeletingDtor(ctx); }
DECOMP_FUNC(001E5EC0) { PtrArray_Push(ctx); }

// ---- from sys_small.cpp ----
// Small system functions: collision pools and trace settings, physics resets, the sound system, the file system and
// its requests, the save device, and the script VM's import calls and string helpers (its result setters, which
// suspend the script thread, are left to the recompiled code).
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written instruction for instruction (each line has the instruction it comes from): every register the game's code
// sets is set the same way, pushes land where the game's do, calls are made with the game's return addresses, and the
// branches are the game's (ifs and loops where it jumps).
namespace decomp {
namespace {
using namespace regs;

// Audio_GetCurrentBuffer: the entry of the current index (+0x204) of the table at +0x1e0, or 0 when there is none
void Audio_GetCurrentBuffer(X86Context& c) {
    c.eax = R32(c.ecx + 0x204u);  // 000D3710 mov eax, [ecx+0x204]
    // test eax, eax
    if (c.eax == 0) {  // 000D3718 jnz 0x000D371B
        return Ret(c);  // 000D371A ret
    }
    c.eax = R32(c.ecx + c.eax * 4 + 0x1E0u);  // 000D371B mov eax, [ecx+eax*4+0x1E0]
    return Ret(c);  // 000D3722 ret
}

// DSound_CreateObject: a DirectSound object allocated (0x910 bytes, 0xddA60), constructed and counted; E_OUTOFMEMORY when the allocation fails (ret 8)
void DSound_CreateObject(X86Context& c) {
    Push(c, 0x800Cu);  // 000DCE20 push 0x800C
    Push(c, 0x910u);  // 000DCE25 push 0x910
    CallAt(c, 0x000DDA60, 0x000DCE2F);  // 000DCE2A call 0x000DDA60
    // test eax, eax
    if (c.eax != 0) {  // 000DCE31 jz 0x000DCE3C
        c.ecx = c.eax;  // 000DCE33 mov ecx, eax
        CallAt(c, 0x000DC801, 0x000DCE3A);  // 000DCE35 call 0x000DC801
    } else {
        c.eax = 0u;  // 000DCE3C xor eax, eax
    }
    // test eax, eax
    if (c.eax == 0) {  // 000DCE40 jnz 0x000DCE49
        c.eax = 0x8007000Eu;  // 000DCE42 mov eax, 0x8007000E
    } else {
        c.ecx = R32(c.esp + 0x4u);  // 000DCE49 mov ecx, [esp+0x04]
        W32(c.eax + 0x8F4u, c.ecx);  // 000DCE4D mov [eax+0x8F4], ecx
        c.ecx = R32(c.esp + 0x8u);  // 000DCE53 mov ecx, [esp+0x08]
        W32(c.ecx, c.eax);  // 000DCE57 mov [ecx], eax
        W32(c.eax + 0x8F8u, R32(c.eax + 0x8F8u) + 1u);  // 000DCE59 inc [eax+0x8F8]
        c.eax = 0u;  // 000DCE5F xor eax, eax
    }
    return Ret(c, 0x8);  // 000DCE61 ret 0x08
}

// DSound_ResetVoices: the voice table's four entries reset (0xdcff8)
void DSound_ResetVoices(X86Context& c) {
    Push(c, c.ecx);  // 000DD1F0 push ecx
    Push(c, c.esi);  // 000DD1F1 push esi
    Push(c, c.edi);  // 000DD1F2 push edi
    c.edi = c.ecx;  // 000DD1F3 mov edi, ecx
    c.esi = 0u;  // 000DD1F5 xor esi, esi
    do {
        Push(c, 0x1u);  // 000DD1F7 push 0x01
        c.eax = c.esp + 0xCu;  // 000DD1F9 lea eax, [esp+0x0C]
        Push(c, c.eax);  // 000DD1FD push eax
        Push(c, c.esi);  // 000DD1FE push esi
        c.ecx = c.edi;  // 000DD1FF mov ecx, edi
        W8(c.edi + c.esi * 1 + 0x58u, uint8_t(0x0u));  // 000DD201 mov byte ptr [edi+esi*1+0x58], 0x00
        W8(c.edi + c.esi * 1 + 0x5Cu, uint8_t(0xFFu));  // 000DD206 mov byte ptr [edi+esi*1+0x5C], 0xFF
        CallAt(c, 0x000DCFF8, 0x000DD210);  // 000DD20B call 0x000DCFF8
        c.esi = c.esi + 1u;  // 000DD210 inc esi
        // cmp esi, 0x04
    } while (c.esi < 0x4u);  // 000DD214 jb 0x000DD1F7
    c.edi = Pop(c);  // 000DD216 pop edi
    c.esi = Pop(c);  // 000DD217 pop esi
    c.ecx = Pop(c);  // 000DD218 pop ecx
    return Ret(c);  // 000DD219 ret
}

// DSound_Alloc: memory allocated with the tag 0x618e0000 or'ed into the flags (ret 8)
void DSound_Alloc(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 000DDA60 mov eax, [esp+0x08]
    c.eax = c.eax | 0x618E0000u;  // 000DDA64 or eax, 0x618E0000
    Push(c, c.eax);  // 000DDA69 push eax
    Push(c, R32(c.esp + 0x8u));  // 000DDA6A push [esp+0x08]
    CallAt(c, 0x001EA11F, 0x000DDA73);  // 000DDA6E call 0x001EA11F
    return Ret(c, 0x8);  // 000DDA73 ret 0x08
}
}  // namespace
}  // namespace

using namespace decomp;
DECOMP_FUNC(000D3710) { Audio_GetCurrentBuffer(ctx); }
DECOMP_FUNC(000DCE20) { DSound_CreateObject(ctx); }
DECOMP_FUNC(000DD1F0) { DSound_ResetVoices(ctx); }
DECOMP_FUNC(000DDA60) { DSound_Alloc(ctx); }

// ---- from tiny.cpp ----
// Tiny functions the game calls from many places: empty functions, constant results (type ids, the effect actions'
// four-character ids), this returned, single stores, and thunks that jump to another function
// (ScriptString_Release, SndVoice_Free, Com_HashKeyNoCase, FX_StopEffectById).
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written instruction for instruction (each line has the instruction it comes from); a jump stays a jump (the callee
// returns to the caller).
namespace decomp {
namespace {
using namespace regs;

// DynArray24_SetVtable: the vtable 0x7f48d4 put in place
void DynArray24_SetVtable(X86Context& c) {
    W32(c.ecx, 0x7F48D4u);  // 001E5740 mov dword ptr [ecx], 0x7F48D4
    Ret(c);  // 001E5746 ret
}
}  // namespace
}  // namespace

using namespace decomp;
DECOMP_FUNC(001E5740) { DynArray24_SetVtable(ctx); }

// ---- from a1_r28.cpp ----
// Agent 1, round 28: small functions from 0x103780 to 0x11FFF0: the spectrum analysis helpers the sound code calls
// (band tables, fast log2 and exp2, peak picking, bit reversal copies for the FFT, a Park-Miller generator), and the
// mission script runtime: calls through the script interface (the function pointers at 0x922150..0x922F00 the
// mission sections use), script string formatting, key table callbacks, waits, and the per mission Level classes'
// destructors (their names come from the game's own RTTI, e.g. tunisia_wad::Level).
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0) where
// it names them; the others are named from what the code does. The code is rebuilt from the game's own code.
//
// Written instruction for instruction from drafts of tools/decomp/draft.py (each line has the instruction it comes
// from): every register the game's code sets is set the same way, pushes land where the game's do, calls are made
// with the game's return addresses, and the branches are the game's. x87 code keeps the game's stack and precision
// steps (x87_prec) as the recompiled code does. Script strings hold a pointer to their rep, whose text starts at +6.
//
namespace decomp {
namespace {
using namespace regs;

// st(i) of the x87 stack
inline double& ST_a1_r28(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }
// fstp dword [a]: st0 stored as a float and popped
inline void FstpF_a1_r28(X86Context& c, uint32_t a) {
    kernel::G<float>(a) = float(ST_a1_r28(c, 0));
    x87_pop(c);
}
// the parity flag: set when the low byte of a result has an even number of bits set
inline bool EvenParity(uint32_t v) {
    v &= 0xFF;
    v ^= v >> 4;
    v ^= v >> 2;
    v ^= v >> 1;
    return !(v & 1);
}
}  // namespace

// Spec_BinForFrequency (00103780): the bin for a frequency: int(512 / the frequency * 3.9), at most the second argument
void Spec_BinForFrequency(X86Context& c) {
    Push(c, c.ecx);  // 00103780 push ecx
    x87_push(c, double(F(0x83EBF4u)));  // 00103781 fld [0x0083EBF4]
    { uint32_t ea = (uint32_t)(c.esp + 0xCu); double s = (double)kernel::G<float>(ea); double d = ST_a1_r28(c, 0); ST_a1_r28(c, 0) = x87_prec(c, X87Div(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00103787 fdiv [esp+0x0C]
    { uint32_t ea = (uint32_t)(0x7F39B4u); double s = (double)kernel::G<float>(ea); double d = ST_a1_r28(c, 0); ST_a1_r28(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0010378B fmul [0x007F39B4]
    FstpF_a1_r28(c, c.esp + 0xCu);  // 00103791 fstp [esp+0x0C]
    x87_push(c, double(F(c.esp + 0xCu)));  // 00103795 fld [esp+0x0C]
    { uint32_t ea = (uint32_t)(c.esp); kernel::G<uint32_t>(ea) = (uint32_t)x87_to_i32(c, ST_a1_r28(c, 0)); x87_pop(c); }  // 00103799 fistp [esp]
    c.eax = R32(c.esp);  // 0010379C mov eax, [esp]
    c.ecx = R32(c.esp + 0x8u);  // 0010379F mov ecx, [esp+0x08]
    if (int32_t(c.eax) > int32_t(c.ecx)) {  // 001037A5 jle 0x001037A9
        c.eax = c.ecx;  // 001037A7 mov eax, ecx
    }
    c.ecx = Pop(c);  // 001037A9 pop ecx
    return Ret(c);  // 001037AA ret
}

// Spec_NearestBandEdge (001037B0): scans the band edge table (0x7E5A78, 89 entries) between 0.75 and 1.333 times the value for the largest entry of the array in esi; writes the midpoint with the next edge and returns the index
void Spec_NearestBandEdge(X86Context& c) {
    Push(c, c.ecx);  // 001037B0 push ecx
    x87_push(c, double(F(c.esp + 0x8u)));  // 001037B1 fld [esp+0x08]
    c.ecx = 0u;  // 001037B5 xor ecx, ecx
    { uint32_t ea = (uint32_t)(0x83ED70u); double s = (double)kernel::G<float>(ea); double d = ST_a1_r28(c, 0); ST_a1_r28(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 001037B7 fmul [0x0083ED70]
    FstpF_a1_r28(c, c.esp);  // 001037BD fstp [esp]
    x87_push(c, double(F(c.esp + 0x8u)));  // 001037C0 fld [esp+0x08]
    { uint32_t ea = (uint32_t)(0x83EB58u); double s = (double)kernel::G<float>(ea); double d = ST_a1_r28(c, 0); ST_a1_r28(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 001037C4 fmul [0x0083EB58]
    FstpF_a1_r28(c, c.esp + 0x8u);  // 001037CA fstp [esp+0x08]
    x87_push(c, double(F(0x7E5A78u)));  // 001037CE fld [0x007E5A78]
    { uint32_t ea = (uint32_t)(c.esp + 0x8u); x87_compare(c, ST_a1_r28(c, 0), (double)kernel::G<float>(ea)); x87_pop(c); }  // 001037D4 fcomp [esp+0x08]
    { c.eax = (c.eax & 0xFFFF0000u) | x87_status(c); }  // 001037D8 fnstsw ax
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x5u)) goto loc_001037F3;  // 001037DD jp 0x001037F3
loc_001037E0:
    x87_push(c, double(F(c.ecx * 4u + 0x7E5A7Cu)));  // 001037E0 fld [ecx*4+0x7E5A7C]
    c.ecx = c.ecx + 1u;  // 001037E7 inc ecx
    { uint32_t ea = (uint32_t)(c.esp + 0x8u); x87_compare(c, ST_a1_r28(c, 0), (double)kernel::G<float>(ea)); x87_pop(c); }  // 001037E8 fcomp [esp+0x08]
    { c.eax = (c.eax & 0xFFFF0000u) | x87_status(c); }  // 001037EC fnstsw ax
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x5u)) goto loc_001037E0;  // 001037F1 jnp 0x001037E0
loc_001037F3:
    x87_push(c, double(F(c.esi + c.ecx * 4u)));  // 001037F3 fld [esi+ecx*4]
    Push(c, c.ebx);  // 001037F6 push ebx
    Push(c, c.edi);  // 001037F7 push edi
    c.edx = c.esi + c.ecx * 4;  // 001037F8 lea edx, [esi+ecx*4]
    c.edi = 0x7E5A78u;  // 001037FB mov edi, 0x7E5A78
    c.ebx = c.ecx;  // 00103800 mov ebx, ecx
    c.edi = c.edi - c.esi;  // 00103802 sub edi, esi
loc_00103804:
    { uint32_t ea = (uint32_t)(c.edx); x87_compare(c, ST_a1_r28(c, 0), (double)kernel::G<float>(ea)); }  // 00103804 fcom [edx]
    { c.eax = (c.eax & 0xFFFF0000u) | x87_status(c); }  // 00103806 fnstsw ax
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x5u)) {  // 0010380B jp 0x00103813
        { ST_a1_r28(c, 0) = ST_a1_r28(c, 0); x87_pop(c); }  // 0010380D fstp st0
        c.ebx = c.ecx;  // 0010380F mov ebx, ecx
        x87_push(c, double(F(c.edx)));  // 00103811 fld [edx]
    }
    c.ecx = c.ecx + 1u;  // 00103813 inc ecx
    c.edx = c.edx + 0x4u;  // 00103814 add edx, 0x04
    if (int32_t(c.ecx) < int32_t(0x59u)) {  // 0010381A jnl 0x0010382A
        x87_push(c, double(F(c.edi + c.edx)));  // 0010381C fld [edi+edx*1]
        { uint32_t ea = (uint32_t)(c.esp + 0x8u); x87_compare(c, ST_a1_r28(c, 0), (double)kernel::G<float>(ea)); x87_pop(c); }  // 0010381F fcomp [esp+0x08]
        { c.eax = (c.eax & 0xFFFF0000u) | x87_status(c); }  // 00103823 fnstsw ax
        if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x41u)) goto loc_00103804;  // 00103828 jnp 0x00103804
    }
    x87_push(c, double(F(c.esp + 0x14u)));  // 0010382A fld [esp+0x14]
    { x87_compare(c, ST_a1_r28(c, 0), ST_a1_r28(c, 1)); x87_pop(c); }  // 0010382E fcomp st1
    { c.eax = (c.eax & 0xFFFF0000u) | x87_status(c); }  // 00103830 fnstsw ax
    if ((((c.eax >> 8) & 0xFF) & 0x41u) == 0) {  // 00103835 jnz 0x00103841
        { uint32_t ea = (uint32_t)(c.esp + 0x14u); double s = (double)kernel::G<float>(ea); double d = ST_a1_r28(c, 0); ST_a1_r28(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00103837 fadd [esp+0x14]
        { uint32_t ea = (uint32_t)(0x83EB24u); double s = (double)kernel::G<float>(ea); double d = ST_a1_r28(c, 0); ST_a1_r28(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0010383B fmul [0x0083EB24]
    }
    c.eax = R32(c.esp + 0x18u);  // 00103841 mov eax, [esp+0x18]
    FstpF_a1_r28(c, c.eax);  // 00103845 fstp [eax]
    c.edi = Pop(c);  // 00103847 pop edi
    c.eax = c.ebx;  // 00103848 mov eax, ebx
    c.ebx = Pop(c);  // 0010384A pop ebx
    c.ecx = Pop(c);  // 0010384B pop ecx
    return Ret(c);  // 0010384C ret
}

// Spec_BestBandSplit (00103B30): scores the band midpoints either side of a band edge (0x113E30 each) and keeps the lower score in the output; returns the band edge
void Spec_BestBandSplit(X86Context& c) {
    c.esp = c.esp - 0x10u;  // 00103B30 sub esp, 0x10
    x87_push(c, double(F(c.eax * 4u + 0x7E5A78u)));  // 00103B33 fld [eax*4+0x7E5A78]
    Push(c, c.ebp);  // 00103B3A push ebp
    c.ebp = R32(c.esp + 0x2Cu);  // 00103B3B mov ebp, [esp+0x2C]
    FstpF_a1_r28(c, c.esp + 0x4u);  // 00103B3F fstp [esp+0x04]
    Push(c, c.esi);  // 00103B43 push esi
    Push(c, c.edi);  // 00103B44 push edi
    c.edi = 0u;  // 00103B45 xor edi, edi
    if (int32_t(c.eax) > 0) {  // 00103B49 jle 0x00103B65
        x87_push(c, double(F(c.esp + 0xCu)));  // 00103B4B fld [esp+0x0C]
        c.edi = 0x1u;  // 00103B4F mov edi, 0x01
        { uint32_t ea = (uint32_t)(c.eax * 4u + 0x7E5A74u); double s = (double)kernel::G<float>(ea); double d = ST_a1_r28(c, 0); ST_a1_r28(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00103B54 fadd [eax*4+0x7E5A74]
        { uint32_t ea = (uint32_t)(0x83EB24u); double s = (double)kernel::G<float>(ea); double d = ST_a1_r28(c, 0); ST_a1_r28(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00103B5B fmul [0x0083EB24]
        FstpF_a1_r28(c, c.esp + 0x14u);  // 00103B61 fstp [esp+0x14]
    }
    c.eax = c.eax + 1u;  // 00103B65 inc eax
    if (int32_t(c.eax) < int32_t(0x59u)) {  // 00103B69 jnl 0x00103B81
        x87_push(c, double(F(c.esp + 0xCu)));  // 00103B6B fld [esp+0x0C]
        c.edi = c.edi + 1u;  // 00103B6F inc edi
        { uint32_t ea = (uint32_t)(c.eax * 4u + 0x7E5A78u); double s = (double)kernel::G<float>(ea); double d = ST_a1_r28(c, 0); ST_a1_r28(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00103B70 fadd [eax*4+0x7E5A78]
        { uint32_t ea = (uint32_t)(0x83EB24u); double s = (double)kernel::G<float>(ea); double d = ST_a1_r28(c, 0); ST_a1_r28(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00103B77 fmul [0x0083EB24]
        FstpF_a1_r28(c, c.esp + c.edi * 4u + 0x10u);  // 00103B7D fstp [esp+edi*4+0x10]
    }
    c.esi = 0u;  // 00103B81 xor esi, esi
    if (int32_t(c.edi) <= 0) goto loc_00103BD9;  // 00103B85 jle 0x00103BD9
    Push(c, c.ebx);  // 00103B87 push ebx
    c.ebx = R32(c.esp + 0x34u);  // 00103B88 mov ebx, [esp+0x34]
    c.esp = c.esp;  // 00103B8C lea esp, [esp]
loc_00103B90:
    c.eax = R32(c.esp + 0x30u);  // 00103B90 mov eax, [esp+0x30]
    x87_push(c, double(F(c.esp + c.esi * 4u + 0x18u)));  // 00103B94 fld [esp+esi*4+0x18]
    c.ecx = R32(c.esp + 0x2Cu);  // 00103B98 mov ecx, [esp+0x2C]
    FstpF_a1_r28(c, c.esp + 0x14u);  // 00103B9C fstp [esp+0x14]
    c.edx = R32(c.esp + 0x28u);  // 00103BA0 mov edx, [esp+0x28]
    Push(c, c.ebx);  // 00103BA4 push ebx
    Push(c, c.eax);  // 00103BA5 push eax
    c.eax = R32(c.esp + 0x2Cu);  // 00103BA6 mov eax, [esp+0x2C]
    Push(c, c.ecx);  // 00103BAA push ecx
    c.ecx = R32(c.esp + 0x20u);  // 00103BAB mov ecx, [esp+0x20]
    Push(c, c.edx);  // 00103BAF push edx
    Push(c, c.eax);  // 00103BB0 push eax
    Push(c, c.ecx);  // 00103BB1 push ecx
    CallAt(c, 0x00113E30, 0x00103BB7);  // 00103BB2 call 0x00113E30
    { uint32_t ea = (uint32_t)(c.ebp); x87_compare(c, ST_a1_r28(c, 0), (double)kernel::G<float>(ea)); }  // 00103BB7 fcom [ebp]
    c.esp = c.esp + 0x18u;  // 00103BBA add esp, 0x18
    { c.eax = (c.eax & 0xFFFF0000u) | x87_status(c); }  // 00103BBD fnstsw ax
    if ((((c.eax >> 8) & 0xFF) & 0x41u) == 0) {  // 00103BC2 jnz 0x00103BD1
        c.edx = R32(c.esp + 0x14u);  // 00103BC4 mov edx, [esp+0x14]
        FstpF_a1_r28(c, c.ebp);  // 00103BC8 fstp [ebp]
        W32(c.esp + 0x10u, c.edx);  // 00103BCB mov [esp+0x10], edx
        goto loc_00103BD3;  // 00103BCF jmp 0x00103BD3
    }
    { ST_a1_r28(c, 0) = ST_a1_r28(c, 0); x87_pop(c); }  // 00103BD1 fstp st0
loc_00103BD3:
    c.esi = c.esi + 1u;  // 00103BD3 inc esi
    if (int32_t(c.esi) < int32_t(c.edi)) goto loc_00103B90;  // 00103BD6 jl 0x00103B90
    c.ebx = Pop(c);  // 00103BD8 pop ebx
loc_00103BD9:
    x87_push(c, double(F(c.esp + 0xCu)));  // 00103BD9 fld [esp+0x0C]
    c.edi = Pop(c);  // 00103BDD pop edi
    c.esi = Pop(c);  // 00103BDE pop esi
    c.ebp = Pop(c);  // 00103BDF pop ebp
    c.esp = c.esp + 0x10u;  // 00103BE0 add esp, 0x10
    return Ret(c);  // 00103BE3 ret
}

// Spec_DecadePolynomial (00103DB0): a fifth degree polynomial of the value scaled into its decade (1e-6 to 0.1), coefficients per decade (0x7F3A00)
void Spec_DecadePolynomial(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.esp + 0x4u);  // 00103DB0 mov eax, [esp+0x04]
    ua = c.eax; ub = 0x358637BDu;
    W32(c.esp + 0x4u, c.eax);  // 00103DB9 mov [esp+0x04], eax
    if (int32_t(ua) <= int32_t(ub)) {  // 00103DBD jnle 0x00103DCE
        W32(c.esp + 0x4u, 0x358637BDu);  // 00103DBF mov dword ptr [esp+0x04], 0x358637BD
        c.ecx = 0x5u;  // 00103DC7 mov ecx, 0x05
        goto loc_00103E10;  // 00103DCC jmp 0x00103E10
    }
    if (int32_t(c.eax) > int32_t(0x3A83126Fu)) {  // 00103DD3 jle 0x00103DEF
        if (int32_t(c.eax) > int32_t(0x3C23D70Au)) {  // 00103DDA jle 0x00103DE8
            c.ecx = 0u;  // 00103DDC xor ecx, ecx
            SetLow8(c.ecx, (int32_t(c.eax) <= int32_t(0x3DCCCCCDu)) ? 1u : 0u);  // 00103DE3 setle cl
            goto loc_00103E10;  // 00103DE6 jmp 0x00103E10
        }
        c.ecx = 0x2u;  // 00103DE8 mov ecx, 0x02
        goto loc_00103E10;  // 00103DED jmp 0x00103E10
    }
    if (int32_t(c.eax) <= int32_t(0x38D1B717u)) {  // 00103DF4 jnle 0x00103E0B
        if (int32_t(c.eax) <= int32_t(0x3727C5ACu)) {  // 00103DFB jnle 0x00103E04
            c.ecx = 0x5u;  // 00103DFD mov ecx, 0x05
            goto loc_00103E10;  // 00103E02 jmp 0x00103E10
        }
        c.ecx = 0x4u;  // 00103E04 mov ecx, 0x04
        goto loc_00103E10;  // 00103E09 jmp 0x00103E10
    }
    c.ecx = 0x3u;  // 00103E0B mov ecx, 0x03
loc_00103E10:
    x87_push(c, double(F(c.esp + 0x4u)));  // 00103E10 fld [esp+0x04]
    c.eax = c.ecx + c.ecx * 2;  // 00103E14 lea eax, [ecx+ecx*2]
    { uint32_t ea = (uint32_t)(c.ecx * 4u + 0x7F39E4u); double s = (double)kernel::G<float>(ea); double d = ST_a1_r28(c, 0); ST_a1_r28(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00103E17 fmul [ecx*4+0x7F39E4]
    c.eax = c.eax * 8 + 0x7F3A00u;  // 00103E1E lea eax, [eax*8+0x7F3A00]
    c.eax = c.eax + 0x4u;  // 00103E25 add eax, 0x04
    c.eax = c.eax + 0x4u;  // 00103E28 add eax, 0x04
    { double v = ST_a1_r28(c, 0); x87_push(c, v); }  // 00103E2B fld st0
    c.eax = c.eax + 0x4u;  // 00103E2D add eax, 0x04
    { uint32_t ea = (uint32_t)(c.eax + 0xFFFFFFF4u); double s = (double)kernel::G<float>(ea); double d = ST_a1_r28(c, 0); ST_a1_r28(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00103E30 fmul [eax-0x0C]
    c.eax = c.eax + 0x4u;  // 00103E33 add eax, 0x04
    { uint32_t ea = (uint32_t)(c.eax + 0xFFFFFFF4u); double s = (double)kernel::G<float>(ea); double d = ST_a1_r28(c, 0); ST_a1_r28(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00103E36 fadd [eax-0x0C]
    { double s = ST_a1_r28(c, 1); double d = ST_a1_r28(c, 0); ST_a1_r28(c, 0) = x87_prec(c, X87Mul(d, s)); }  // 00103E39 fmul st0, st1
    { uint32_t ea = (uint32_t)(c.eax + 0xFFFFFFF8u); double s = (double)kernel::G<float>(ea); double d = ST_a1_r28(c, 0); ST_a1_r28(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00103E3B fadd [eax-0x08]
    { double s = ST_a1_r28(c, 1); double d = ST_a1_r28(c, 0); ST_a1_r28(c, 0) = x87_prec(c, X87Mul(d, s)); }  // 00103E3E fmul st0, st1
    { uint32_t ea = (uint32_t)(c.eax + 0xFFFFFFFCu); double s = (double)kernel::G<float>(ea); double d = ST_a1_r28(c, 0); ST_a1_r28(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00103E40 fadd [eax-0x04]
    { double s = ST_a1_r28(c, 1); double d = ST_a1_r28(c, 0); ST_a1_r28(c, 0) = x87_prec(c, X87Mul(d, s)); }  // 00103E43 fmul st0, st1
    { uint32_t ea = (uint32_t)(c.eax); double s = (double)kernel::G<float>(ea); double d = ST_a1_r28(c, 0); ST_a1_r28(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00103E45 fadd [eax]
    { double s = ST_a1_r28(c, 0); double d = ST_a1_r28(c, 1); ST_a1_r28(c, 1) = x87_prec(c, X87Mul(d, s)); x87_pop(c); }  // 00103E47 fmulp st1, st0
    { uint32_t ea = (uint32_t)(c.eax + 0x4u); double s = (double)kernel::G<float>(ea); double d = ST_a1_r28(c, 0); ST_a1_r28(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00103E49 fadd [eax+0x04]
    return Ret(c);  // 00103E4C ret
}

// Spec_PowerSpectrum (001046C0): the squared magnitude of each complex pair (re*re + im*im), four at a time then the rest
void Spec_PowerSpectrum(X86Context& c) {
    uint32_t ua = 0;
    c.ecx = R32(c.esp + 0xCu);  // 001046C0 mov ecx, [esp+0x0C]
    Push(c, c.esi);  // 001046C4 push esi
    c.esi = R32(c.esp + 0xCu);  // 001046C5 mov esi, [esp+0x0C]
    if (int32_t(c.esi) < int32_t(0x4u)) goto loc_00104747;  // 001046CC jl 0x00104747
    c.edx = c.esi - 0x4u;  // 001046CE lea edx, [esi-0x04]
    c.edx = c.edx >> 2u;  // 001046D1 shr edx, 0x02
    c.edx = c.edx + 1u;  // 001046D4 inc edx
    c.eax = c.edx;  // 001046D5 mov eax, edx
    c.eax = 0u - c.eax;  // 001046D7 neg eax
    c.esi = c.esi + c.eax * 4;  // 001046D9 lea esi, [esi+eax*4]
    c.eax = R32(c.esp + 0x8u);  // 001046DC mov eax, [esp+0x08]
loc_001046E0:
    x87_push(c, double(F(c.eax + 0x4u)));  // 001046E0 fld [eax+0x04]
    c.eax = c.eax + 0x20u;  // 001046E3 add eax, 0x20
    x87_push(c, double(F(c.eax + 0xFFFFFFE0u)));  // 001046E6 fld [eax-0x20]
    c.ecx = c.ecx + 0x10u;  // 001046E9 add ecx, 0x10
    c.edx = c.edx - 1u;  // 001046EC dec edx
    ua = c.edx;
    { double v = ST_a1_r28(c, 0); x87_push(c, v); }  // 001046ED fld st0
    { double s = ST_a1_r28(c, 1); double d = ST_a1_r28(c, 0); ST_a1_r28(c, 0) = x87_prec(c, X87Mul(d, s)); }  // 001046EF fmul st0, st1
    { double v = ST_a1_r28(c, 2); x87_push(c, v); }  // 001046F1 fld st2
    { double s = ST_a1_r28(c, 3); double d = ST_a1_r28(c, 0); ST_a1_r28(c, 0) = x87_prec(c, X87Mul(d, s)); }  // 001046F3 fmul st0, st3
    { double s = ST_a1_r28(c, 0); double d = ST_a1_r28(c, 1); ST_a1_r28(c, 1) = x87_prec(c, X87Add(d, s)); x87_pop(c); }  // 001046F5 faddp st1, st0
    FstpF_a1_r28(c, c.ecx + 0xFFFFFFF0u);  // 001046F7 fstp [ecx-0x10]
    { ST_a1_r28(c, 0) = ST_a1_r28(c, 0); x87_pop(c); }  // 001046FA fstp st0
    { ST_a1_r28(c, 0) = ST_a1_r28(c, 0); x87_pop(c); }  // 001046FC fstp st0
    x87_push(c, double(F(c.eax + 0xFFFFFFECu)));  // 001046FE fld [eax-0x14]
    x87_push(c, double(F(c.eax + 0xFFFFFFE8u)));  // 00104701 fld [eax-0x18]
    { double v = ST_a1_r28(c, 1); x87_push(c, v); }  // 00104704 fld st1
    { double s = ST_a1_r28(c, 2); double d = ST_a1_r28(c, 0); ST_a1_r28(c, 0) = x87_prec(c, X87Mul(d, s)); }  // 00104706 fmul st0, st2
    { double v = ST_a1_r28(c, 1); x87_push(c, v); }  // 00104708 fld st1
    { double s = ST_a1_r28(c, 2); double d = ST_a1_r28(c, 0); ST_a1_r28(c, 0) = x87_prec(c, X87Mul(d, s)); }  // 0010470A fmul st0, st2
    { double s = ST_a1_r28(c, 0); double d = ST_a1_r28(c, 1); ST_a1_r28(c, 1) = x87_prec(c, X87Add(d, s)); x87_pop(c); }  // 0010470C faddp st1, st0
    FstpF_a1_r28(c, c.ecx + 0xFFFFFFF4u);  // 0010470E fstp [ecx-0x0C]
    { ST_a1_r28(c, 0) = ST_a1_r28(c, 0); x87_pop(c); }  // 00104711 fstp st0
    { ST_a1_r28(c, 0) = ST_a1_r28(c, 0); x87_pop(c); }  // 00104713 fstp st0
    x87_push(c, double(F(c.eax + 0xFFFFFFF4u)));  // 00104715 fld [eax-0x0C]
    x87_push(c, double(F(c.eax + 0xFFFFFFF0u)));  // 00104718 fld [eax-0x10]
    { double v = ST_a1_r28(c, 0); x87_push(c, v); }  // 0010471B fld st0
    { double s = ST_a1_r28(c, 1); double d = ST_a1_r28(c, 0); ST_a1_r28(c, 0) = x87_prec(c, X87Mul(d, s)); }  // 0010471D fmul st0, st1
    { double v = ST_a1_r28(c, 2); x87_push(c, v); }  // 0010471F fld st2
    { double s = ST_a1_r28(c, 3); double d = ST_a1_r28(c, 0); ST_a1_r28(c, 0) = x87_prec(c, X87Mul(d, s)); }  // 00104721 fmul st0, st3
    { double s = ST_a1_r28(c, 0); double d = ST_a1_r28(c, 1); ST_a1_r28(c, 1) = x87_prec(c, X87Add(d, s)); x87_pop(c); }  // 00104723 faddp st1, st0
    FstpF_a1_r28(c, c.ecx + 0xFFFFFFF8u);  // 00104725 fstp [ecx-0x08]
    { ST_a1_r28(c, 0) = ST_a1_r28(c, 0); x87_pop(c); }  // 00104728 fstp st0
    { ST_a1_r28(c, 0) = ST_a1_r28(c, 0); x87_pop(c); }  // 0010472A fstp st0
    x87_push(c, double(F(c.eax + 0xFFFFFFFCu)));  // 0010472C fld [eax-0x04]
    x87_push(c, double(F(c.eax + 0xFFFFFFF8u)));  // 0010472F fld [eax-0x08]
    { double v = ST_a1_r28(c, 0); x87_push(c, v); }  // 00104732 fld st0
    { double s = ST_a1_r28(c, 1); double d = ST_a1_r28(c, 0); ST_a1_r28(c, 0) = x87_prec(c, X87Mul(d, s)); }  // 00104734 fmul st0, st1
    { double v = ST_a1_r28(c, 2); x87_push(c, v); }  // 00104736 fld st2
    { double s = ST_a1_r28(c, 3); double d = ST_a1_r28(c, 0); ST_a1_r28(c, 0) = x87_prec(c, X87Mul(d, s)); }  // 00104738 fmul st0, st3
    { double s = ST_a1_r28(c, 0); double d = ST_a1_r28(c, 1); ST_a1_r28(c, 1) = x87_prec(c, X87Add(d, s)); x87_pop(c); }  // 0010473A faddp st1, st0
    FstpF_a1_r28(c, c.ecx + 0xFFFFFFFCu);  // 0010473C fstp [ecx-0x04]
    { ST_a1_r28(c, 0) = ST_a1_r28(c, 0); x87_pop(c); }  // 0010473F fstp st0
    { ST_a1_r28(c, 0) = ST_a1_r28(c, 0); x87_pop(c); }  // 00104741 fstp st0
    if (ua != 0) goto loc_001046E0;  // 00104743 jnz 0x001046E0
    goto loc_0010474B;  // 00104745 jmp 0x0010474B
loc_00104747:
    c.eax = R32(c.esp + 0x8u);  // 00104747 mov eax, [esp+0x08]
loc_0010474B:
    if (int32_t(c.esi) <= 0) goto loc_00104771;  // 0010474D jle 0x00104771
    c.edx = c.esi;  // 0010474F mov edx, esi
loc_00104751:
    x87_push(c, double(F(c.eax + 0x4u)));  // 00104751 fld [eax+0x04]
    c.eax = c.eax + 0x8u;  // 00104754 add eax, 0x08
    x87_push(c, double(F(c.eax + 0xFFFFFFF8u)));  // 00104757 fld [eax-0x08]
    c.ecx = c.ecx + 0x4u;  // 0010475A add ecx, 0x04
    c.edx = c.edx - 1u;  // 0010475D dec edx
    ua = c.edx;
    { double v = ST_a1_r28(c, 1); x87_push(c, v); }  // 0010475E fld st1
    { double s = ST_a1_r28(c, 2); double d = ST_a1_r28(c, 0); ST_a1_r28(c, 0) = x87_prec(c, X87Mul(d, s)); }  // 00104760 fmul st0, st2
    { double v = ST_a1_r28(c, 1); x87_push(c, v); }  // 00104762 fld st1
    { double s = ST_a1_r28(c, 2); double d = ST_a1_r28(c, 0); ST_a1_r28(c, 0) = x87_prec(c, X87Mul(d, s)); }  // 00104764 fmul st0, st2
    { double s = ST_a1_r28(c, 0); double d = ST_a1_r28(c, 1); ST_a1_r28(c, 1) = x87_prec(c, X87Add(d, s)); x87_pop(c); }  // 00104766 faddp st1, st0
    FstpF_a1_r28(c, c.ecx + 0xFFFFFFFCu);  // 00104768 fstp [ecx-0x04]
    { ST_a1_r28(c, 0) = ST_a1_r28(c, 0); x87_pop(c); }  // 0010476B fstp st0
    { ST_a1_r28(c, 0) = ST_a1_r28(c, 0); x87_pop(c); }  // 0010476D fstp st0
    if (ua != 0) goto loc_00104751;  // 0010476F jnz 0x00104751
loc_00104771:
    c.esi = Pop(c);  // 00104771 pop esi
    return Ret(c);  // 00104772 ret
}

// Spec_FillCurveConverted (00104F00): fills a curve (0xF7170) with a rate of 1 / the argument (1 when it is 0), then passes each value through 0x1146F0
void Spec_FillCurveConverted(X86Context& c) {
    x87_push(c, double(F(0x83EAFCu)));  // 00104F00 fld [0x0083EAFC]
    x87_push(c, double(F(c.esp + 0xCu)));  // 00104F06 fld [esp+0x0C]
    { x87_compare(c, ST_a1_r28(c, 0), ST_a1_r28(c, 1)); x87_pop(c); x87_pop(c); }  // 00104F0A fucompp
    { c.eax = (c.eax & 0xFFFF0000u) | x87_status(c); }  // 00104F0C fnstsw ax
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 00104F11 jp 0x00104F1D
        W32(c.esp + 0xCu, 0x3F800000u);  // 00104F13 mov dword ptr [esp+0x0C], 0x3F800000
        goto loc_00104F2B;  // 00104F1B jmp 0x00104F2B
    }
    x87_push(c, double(F(0x83EB20u)));  // 00104F1D fld [0x0083EB20]
    { uint32_t ea = (uint32_t)(c.esp + 0xCu); double s = (double)kernel::G<float>(ea); double d = ST_a1_r28(c, 0); ST_a1_r28(c, 0) = x87_prec(c, X87Div(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00104F23 fdiv [esp+0x0C]
    FstpF_a1_r28(c, c.esp + 0xCu);  // 00104F27 fstp [esp+0x0C]
loc_00104F2B:
    c.eax = R32(c.esp + 0xCu);  // 00104F2B mov eax, [esp+0x0C]
    c.ecx = R32(c.esp + 0x4u);  // 00104F2F mov ecx, [esp+0x04]
    Push(c, c.ebx);  // 00104F33 push ebx
    c.ebx = R32(c.esp + 0xCu);  // 00104F34 mov ebx, [esp+0x0C]
    Push(c, c.esi);  // 00104F38 push esi
    Push(c, c.edi);  // 00104F39 push edi
    c.edi = R32(c.esp + 0x1Cu);  // 00104F3A mov edi, [esp+0x1C]
    Push(c, c.edi);  // 00104F3E push edi
    Push(c, c.eax);  // 00104F3F push eax
    Push(c, c.ebx);  // 00104F40 push ebx
    Push(c, c.ecx);  // 00104F41 push ecx
    CallAt(c, 0x000F7170, 0x00104F47);  // 00104F42 call 0x000F7170
    c.esp = c.esp + 0x10u;  // 00104F47 add esp, 0x10
    c.esi = 0u;  // 00104F4A xor esi, esi
    if (int32_t(c.ebx) <= 0) goto loc_00104F64;  // 00104F4E jle 0x00104F64
loc_00104F50:
    c.edx = R32(c.edi + c.esi * 4);  // 00104F50 mov edx, [edi+esi*4]
    Push(c, c.edx);  // 00104F53 push edx
    CallAt(c, 0x001146F0, 0x00104F59);  // 00104F54 call 0x001146F0
    FstpF_a1_r28(c, c.edi + c.esi * 4u);  // 00104F59 fstp [edi+esi*4]
    c.esp = c.esp + 0x4u;  // 00104F5C add esp, 0x04
    c.esi = c.esi + 1u;  // 00104F5F inc esi
    if (int32_t(c.esi) < int32_t(c.ebx)) goto loc_00104F50;  // 00104F62 jl 0x00104F50
loc_00104F64:
    c.edi = Pop(c);  // 00104F64 pop edi
    c.esi = Pop(c);  // 00104F65 pop esi
    c.ebx = Pop(c);  // 00104F66 pop ebx
    return Ret(c);  // 00104F67 ret
}

// Spec_ParabolicPeak (00104F70): the peak value of a parabola through three samples (the plain middle sample when the curve is flat)
void Spec_ParabolicPeak(X86Context& c) {
    x87_push(c, double(F(c.esp + 0x4u)));  // 00104F70 fld [esp+0x04]
    { uint32_t ea = (uint32_t)(c.esp + 0xCu); double s = (double)kernel::G<float>(ea); double d = ST_a1_r28(c, 0); ST_a1_r28(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00104F74 fadd [esp+0x0C]
    { uint32_t ea = (uint32_t)(0x83EB24u); double s = (double)kernel::G<float>(ea); double d = ST_a1_r28(c, 0); ST_a1_r28(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00104F78 fmul [0x0083EB24]
    { uint32_t ea = (uint32_t)(c.esp + 0x8u); double s = (double)kernel::G<float>(ea); double d = ST_a1_r28(c, 0); ST_a1_r28(c, 0) = x87_prec(c, X87Sub(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00104F7E fsub [esp+0x08]
    x87_push(c, double(F(c.esp + 0xCu)));  // 00104F82 fld [esp+0x0C]
    { uint32_t ea = (uint32_t)(c.esp + 0x4u); double s = (double)kernel::G<float>(ea); double d = ST_a1_r28(c, 0); ST_a1_r28(c, 0) = x87_prec(c, X87Sub(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00104F86 fsub [esp+0x04]
    { uint32_t ea = (uint32_t)(0x83EB24u); double s = (double)kernel::G<float>(ea); double d = ST_a1_r28(c, 0); ST_a1_r28(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00104F8A fmul [0x0083EB24]
    FstpF_a1_r28(c, c.esp + 0xCu);  // 00104F90 fstp [esp+0x0C]
    x87_push(c, double(F(0x83EAFCu)));  // 00104F94 fld [0x0083EAFC]
    { double v = ST_a1_r28(c, 1); x87_push(c, v); }  // 00104F9A fld st1
    { x87_compare(c, ST_a1_r28(c, 0), ST_a1_r28(c, 1)); x87_pop(c); x87_pop(c); }  // 00104F9C fucompp
    { c.eax = (c.eax & 0xFFFF0000u) | x87_status(c); }  // 00104F9E fnstsw ax
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 00104FA3 jnp 0x00104FC6
        { double v = ST_a1_r28(c, 0); x87_push(c, v); }  // 00104FA5 fld st0
        c.eax = R32(c.esp + 0x10u);  // 00104FA7 mov eax, [esp+0x10]
        { double s = ST_a1_r28(c, 1); double d = ST_a1_r28(c, 0); ST_a1_r28(c, 0) = x87_prec(c, X87Add(d, s)); }  // 00104FAB fadd st0, st1
        { uint32_t ea = (uint32_t)(c.esp + 0xCu); double s = (double)kernel::G<float>(ea); double d = ST_a1_r28(c, 0); ST_a1_r28(c, 0) = x87_prec(c, X87DivR(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00104FAD fdivr [esp+0x0C]
        { ST_a1_r28(c, 0) = -ST_a1_r28(c, 0); }  // 00104FB1 fchs
        { double v = ST_a1_r28(c, 0); x87_push(c, v); }  // 00104FB3 fld st0
        { double s = ST_a1_r28(c, 2); double d = ST_a1_r28(c, 0); ST_a1_r28(c, 0) = x87_prec(c, X87Mul(d, s)); }  // 00104FB5 fmul st0, st2
        { uint32_t ea = (uint32_t)(c.esp + 0xCu); double s = (double)kernel::G<float>(ea); double d = ST_a1_r28(c, 0); ST_a1_r28(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00104FB7 fadd [esp+0x0C]
        { double s = ST_a1_r28(c, 1); double d = ST_a1_r28(c, 0); ST_a1_r28(c, 0) = x87_prec(c, X87Mul(d, s)); }  // 00104FBB fmul st0, st1
        { uint32_t ea = (uint32_t)(c.esp + 0x8u); double s = (double)kernel::G<float>(ea); double d = ST_a1_r28(c, 0); ST_a1_r28(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00104FBD fadd [esp+0x08]
        FstpF_a1_r28(c, c.eax);  // 00104FC1 fstp [eax]
        { ST_a1_r28(c, 1) = ST_a1_r28(c, 0); x87_pop(c); }  // 00104FC3 fstp st1
        return Ret(c);  // 00104FC5 ret
    }
    x87_push(c, double(F(0x83EAFCu)));  // 00104FC6 fld [0x0083EAFC]
    c.eax = R32(c.esp + 0x10u);  // 00104FCC mov eax, [esp+0x10]
    { double v = ST_a1_r28(c, 0); x87_push(c, v); }  // 00104FD0 fld st0
    { double s = ST_a1_r28(c, 2); double d = ST_a1_r28(c, 0); ST_a1_r28(c, 0) = x87_prec(c, X87Mul(d, s)); }  // 00104FD2 fmul st0, st2
    { uint32_t ea = (uint32_t)(c.esp + 0xCu); double s = (double)kernel::G<float>(ea); double d = ST_a1_r28(c, 0); ST_a1_r28(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00104FD4 fadd [esp+0x0C]
    { double s = ST_a1_r28(c, 1); double d = ST_a1_r28(c, 0); ST_a1_r28(c, 0) = x87_prec(c, X87Mul(d, s)); }  // 00104FD8 fmul st0, st1
    { uint32_t ea = (uint32_t)(c.esp + 0x8u); double s = (double)kernel::G<float>(ea); double d = ST_a1_r28(c, 0); ST_a1_r28(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00104FDA fadd [esp+0x08]
    FstpF_a1_r28(c, c.eax);  // 00104FDE fstp [eax]
    { ST_a1_r28(c, 1) = ST_a1_r28(c, 0); x87_pop(c); }  // 00104FE0 fstp st1
    return Ret(c);  // 00104FE2 ret
}

// FastLog2 (00104FF0): log2 approximation: the exponent plus the mantissa minus 1 (fxtract)
void FastLog2(X86Context& c) {
    x87_push(c, double(F(c.esp + 0x4u)));  // 00104FF0 fld [esp+0x04]
    { int e; double v = ST_a1_r28(c, 0); double mnt = std::frexp(v, &e); ST_a1_r28(c, 0) = (double)(e - 1); x87_push(c, mnt * 2.0); }  // 00104FF4 fxtract
    { double s = ST_a1_r28(c, 0); double d = ST_a1_r28(c, 1); ST_a1_r28(c, 1) = x87_prec(c, X87Add(d, s)); x87_pop(c); }  // 00104FF6 faddp st1, st0
    { x87_push(c, 1.0); }  // 00104FF8 fld1
    { double s = ST_a1_r28(c, 0); double d = ST_a1_r28(c, 1); ST_a1_r28(c, 1) = x87_prec(c, X87Sub(d, s)); x87_pop(c); }  // 00104FFA fsubp st1, st0
    return Ret(c);  // 00104FFC ret
}

// FastExp2 (00105000): 2 to the power of a float approximation: the integer part into the exponent bits and 1 plus the fraction as the mantissa
void FastExp2(X86Context& c) {
    Push(c, c.ecx);  // 00105000 push ecx
    Push(c, c.ebx);  // 00105001 push ebx
    Push(c, c.eax);  // 00105002 push eax
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 00105003 movss xmm0, dword ptr [esp+0x10]
    c.eax = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 00105009 cvttss2si eax, xmm0
    W32(c.esp + 0x8u, c.eax);  // 0010500D mov [esp+0x08], eax
    c.eax = c.eax + 0x7Fu;  // 00105011 add eax, 0x7F
    c.eax = c.eax << 23u;  // 00105014 shl eax, 0x17
    c.eax = c.eax & 0x7F800000u;  // 00105017 and eax, 0x7F800000
    x87_push(c, double(F(c.esp + 0x10u)));  // 0010501C fld [esp+0x10]
    { uint32_t ea = (uint32_t)(c.esp + 0x8u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 00105020 fild [esp+0x08]
    { double s = ST_a1_r28(c, 0); double d = ST_a1_r28(c, 1); ST_a1_r28(c, 1) = x87_prec(c, X87Sub(d, s)); x87_pop(c); }  // 00105024 fsubp st1, st0
    { x87_push(c, 1.0); }  // 00105026 fld1
    { double s = ST_a1_r28(c, 0); double d = ST_a1_r28(c, 1); ST_a1_r28(c, 1) = x87_prec(c, X87Add(d, s)); x87_pop(c); }  // 00105028 faddp st1, st0
    FstpF_a1_r28(c, c.esp + 0x8u);  // 0010502A fstp [esp+0x08]
    c.ebx = R32(c.esp + 0x8u);  // 0010502E mov ebx, [esp+0x08]
    c.ebx = c.ebx & 0x7FFFFFu;  // 00105032 and ebx, 0x7FFFFF
    c.eax = c.eax | c.ebx;  // 00105038 or eax, ebx
    W32(c.esp + 0x8u, c.eax);  // 0010503A mov [esp+0x08], eax
    x87_push(c, double(F(c.esp + 0x8u)));  // 0010503E fld [esp+0x08]
    c.eax = Pop(c);  // 00105042 pop eax
    c.ebx = Pop(c);  // 00105043 pop ebx
    c.ecx = Pop(c);  // 00105044 pop ecx
    return Ret(c);  // 00105045 ret
}

// Spec_ExpandBandTable (00105280): fills 255 entries of a table backwards from the band table, stepping through it by fixed point ratios
void Spec_ExpandBandTable(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 00105280 mov eax, [esp+0x08]
    Push(c, c.esi);  // 00105284 push esi
    c.esi = R32(c.esp + 0x8u);  // 00105285 mov esi, [esp+0x08]
    Push(c, c.edi);  // 00105289 push edi
    c.eax = c.eax + 0x3FCu;  // 0010528A add eax, 0x3FC
    c.edx = 0xA280u;  // 0010528F mov edx, 0xA280
    c.ecx = 0xFFu;  // 00105294 mov ecx, 0xFF
    c.esp = c.esp;  // 00105299 lea esp, [esp]
loc_001052A0:
    c.edx = c.edx - 0xA2u;  // 001052A0 sub edx, 0xA2
    c.edi = c.edx;  // 001052A6 mov edi, edx
    c.edi = c.edi >> 8u;  // 001052A8 shr edi, 0x08
    c.edi = c.edi + 0x41u;  // 001052AB add edi, 0x41
    c.edi = uint32_t(uint32_t(c.edi) * uint32_t(c.ecx));  // 001052AE imul edi, ecx
    c.edi = c.edi + 0xD1u;  // 001052B1 add edi, 0xD1
    c.edi = c.edi >> 8u;  // 001052B7 shr edi, 0x08
    c.edi = R32(c.esi + c.edi * 4 + 0x74u);  // 001052BA mov edi, [esi+edi*4+0x74]
    W32(c.eax, c.edi);  // 001052BE mov [eax], edi
    c.eax = c.eax - 0x4u;  // 001052C0 sub eax, 0x04
    c.ecx = c.ecx - 1u;  // 001052C3 dec ecx
    if (c.ecx > 0x56u) goto loc_001052A0;  // 001052C7 jnbe 0x001052A0
    c.ecx = 0x457Du;  // 001052C9 mov ecx, 0x457D
    c.edx = 0x57u;  // 001052CE mov edx, 0x57
loc_001052D3:
    c.ecx = c.ecx - 0xCBu;  // 001052D3 sub ecx, 0xCB
    c.edi = c.ecx;  // 001052D9 mov edi, ecx
    c.edi = c.edi >> 8u;  // 001052DB shr edi, 0x08
    c.edi = R32(c.esi + c.edi * 4);  // 001052DE mov edi, [esi+edi*4]
    W32(c.eax, c.edi);  // 001052E1 mov [eax], edi
    c.eax = c.eax - 0x4u;  // 001052E3 sub eax, 0x04
    c.edx = c.edx - 1u;  // 001052E6 dec edx
    if (c.edx != 0) goto loc_001052D3;  // 001052E7 jnz 0x001052D3
    c.edi = Pop(c);  // 001052E9 pop edi
    c.esi = Pop(c);  // 001052EA pop esi
    return Ret(c);  // 001052EB ret
}

// Spec_SoftClipCurve (001052F0): a quadratic curve below a knee (0x7F3AC0), a straight scale above it
void Spec_SoftClipCurve(X86Context& c) {
    x87_push(c, double(F(c.esp + 0x4u)));  // 001052F0 fld [esp+0x04]
    { uint32_t ea = (uint32_t)(0x7F3AC0u); x87_compare(c, ST_a1_r28(c, 0), (double)kernel::G<float>(ea)); x87_pop(c); }  // 001052F4 fcomp [0x007F3AC0]
    x87_push(c, double(F(c.esp + 0x4u)));  // 001052FA fld [esp+0x04]
    { c.eax = (c.eax & 0xFFFF0000u) | x87_status(c); }  // 001052FE fnstsw ax
    if ((((c.eax >> 8) & 0xFF) & 0x41u) == 0) {  // 00105303 jnz 0x0010531C
        { uint32_t ea = (uint32_t)(0x7F3ABCu); double s = (double)kernel::G<float>(ea); double d = ST_a1_r28(c, 0); ST_a1_r28(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00105305 fmul [0x007F3ABC]
        { uint32_t ea = (uint32_t)(0x7F3AB8u); double s = (double)kernel::G<float>(ea); double d = ST_a1_r28(c, 0); ST_a1_r28(c, 0) = x87_prec(c, X87SubR(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0010530B fsubr [0x007F3AB8]
        { uint32_t ea = (uint32_t)(c.esp + 0x4u); double s = (double)kernel::G<float>(ea); double d = ST_a1_r28(c, 0); ST_a1_r28(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00105311 fmul [esp+0x04]
        { uint32_t ea = (uint32_t)(0x7F3AB4u); double s = (double)kernel::G<float>(ea); double d = ST_a1_r28(c, 0); ST_a1_r28(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00105315 fadd [0x007F3AB4]
        return Ret(c);  // 0010531B ret
    }
    { uint32_t ea = (uint32_t)(0x7F3AB0u); double s = (double)kernel::G<float>(ea); double d = ST_a1_r28(c, 0); ST_a1_r28(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0010531C fmul [0x007F3AB0]
    return Ret(c);  // 00105322 ret
}

// Spec_FindLocalMaxima (00105330): the indices of local maxima of a float array between two indices, at most a given count; writes their count
void Spec_FindLocalMaxima(X86Context& c) {
    c.ecx = R32(c.esp + 0x8u);  // 00105330 mov ecx, [esp+0x08]
    Push(c, c.ebp);  // 00105334 push ebp
    c.ebp = R32(c.esp + 0x10u);  // 00105335 mov ebp, [esp+0x10]
    c.edx = 0u;  // 00105339 xor edx, edx
    c.ecx = c.ecx + 1u;  // 0010533B inc ecx
    c.ebp = c.ebp - 1u;  // 0010533C dec ebp
    if (int32_t(c.ecx) >= int32_t(c.ebp)) goto loc_00105392;  // 0010533F jnl 0x00105392
    Push(c, c.ebx);  // 00105341 push ebx
    c.ebx = R32(c.esp + 0x18u);  // 00105342 mov ebx, [esp+0x18]
    Push(c, c.esi);  // 00105346 push esi
    c.esi = R32(c.esp + 0x20u);  // 00105347 mov esi, [esp+0x20]
    Push(c, c.edi);  // 0010534B push edi
    c.edi = R32(c.esp + 0x14u);  // 0010534C mov edi, [esp+0x14]
loc_00105350:
    x87_push(c, double(F(c.edi + c.ecx * 4u)));  // 00105350 fld [edi+ecx*4]
    { uint32_t ea = (uint32_t)(c.edi + c.ecx * 4u + 0xFFFFFFFCu); x87_compare(c, ST_a1_r28(c, 0), (double)kernel::G<float>(ea)); x87_pop(c); }  // 00105353 fcomp [edi+ecx*4-0x04]
    { c.eax = (c.eax & 0xFFFF0000u) | x87_status(c); }  // 00105357 fnstsw ax
    if ((((c.eax >> 8) & 0xFF) & 0x1u) != 0) goto loc_00105377;  // 0010535C jnz 0x00105377
    x87_push(c, double(F(c.edi + c.ecx * 4u)));  // 0010535E fld [edi+ecx*4]
    { uint32_t ea = (uint32_t)(c.edi + c.ecx * 4u + 0x4u); x87_compare(c, ST_a1_r28(c, 0), (double)kernel::G<float>(ea)); x87_pop(c); }  // 00105361 fcomp [edi+ecx*4+0x04]
    { c.eax = (c.eax & 0xFFFF0000u) | x87_status(c); }  // 00105365 fnstsw ax
    if ((((c.eax >> 8) & 0xFF) & 0x41u) != 0) goto loc_00105377;  // 0010536A jnz 0x00105377
    W32(c.esi, c.ecx);  // 0010536C mov [esi], ecx
    c.esi = c.esi + 0x4u;  // 0010536E add esi, 0x04
    c.ecx = c.ecx + 1u;  // 00105371 inc ecx
    c.edx = c.edx + 1u;  // 00105372 inc edx
    if (c.edx == c.ebx) goto loc_00105387;  // 00105375 jz 0x00105387
loc_00105377:
    c.ecx = c.ecx + 1u;  // 00105377 inc ecx
    if (int32_t(c.ecx) < int32_t(c.ebp)) goto loc_00105350;  // 0010537A jl 0x00105350
    c.eax = R32(c.esp + 0x28u);  // 0010537C mov eax, [esp+0x28]
    c.edi = Pop(c);  // 00105380 pop edi
    c.esi = Pop(c);  // 00105381 pop esi
    c.ebx = Pop(c);  // 00105382 pop ebx
    W32(c.eax, c.edx);  // 00105383 mov [eax], edx
    c.ebp = Pop(c);  // 00105385 pop ebp
    return Ret(c);  // 00105386 ret
loc_00105387:
    c.ecx = R32(c.esp + 0x28u);  // 00105387 mov ecx, [esp+0x28]
    c.edi = Pop(c);  // 0010538B pop edi
    c.esi = Pop(c);  // 0010538C pop esi
    c.ebx = Pop(c);  // 0010538D pop ebx
    W32(c.ecx, c.edx);  // 0010538E mov [ecx], edx
    c.ebp = Pop(c);  // 00105390 pop ebp
    return Ret(c);  // 00105391 ret
loc_00105392:
    c.eax = R32(c.esp + 0x1Cu);  // 00105392 mov eax, [esp+0x1C]
    W32(c.eax, c.edx);  // 00105396 mov [eax], edx
    c.ebp = Pop(c);  // 00105398 pop ebp
    return Ret(c);  // 00105399 ret
}

// Spec_QuantizeToByte (00105630): each float plus an offset, scaled and rounded, stored as its low byte
void Spec_QuantizeToByte(X86Context& c) {
    c.esp = c.esp - 0x8u;  // 00105630 sub esp, 0x08
    if (int32_t(c.edx) <= 0) goto loc_0010566E;  // 00105635 jle 0x0010566E
    c.ecx = c.ecx - c.eax;  // 00105637 sub ecx, eax
    Push(c, c.esi);  // 00105639 push esi
    c.ebx = c.ebx;  // 0010563A lea ebx, [ebx]
loc_00105640:
    x87_push(c, double(F(c.ecx + c.eax)));  // 00105640 fld [ecx+eax*1]
    { uint32_t ea = (uint32_t)(0x83ED0Cu); double s = (double)kernel::G<float>(ea); double d = ST_a1_r28(c, 0); ST_a1_r28(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00105643 fadd [0x0083ED0C]
    { uint32_t ea = (uint32_t)(0x7F3FCCu); double s = (double)kernel::G<float>(ea); double d = ST_a1_r28(c, 0); ST_a1_r28(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00105649 fmul [0x007F3FCC]
    FstpF_a1_r28(c, c.esp + 0x4u);  // 0010564F fstp [esp+0x04]
    x87_push(c, double(F(c.esp + 0x4u)));  // 00105653 fld [esp+0x04]
    { uint32_t ea = (uint32_t)(c.esp + 0x8u); kernel::G<uint32_t>(ea) = (uint32_t)x87_to_i32(c, ST_a1_r28(c, 0)); x87_pop(c); }  // 00105657 fistp [esp+0x08]
    c.esi = R32(c.esp + 0x8u);  // 0010565B mov esi, [esp+0x08]
    c.esi = c.esi & 0xFFu;  // 0010565F and esi, 0xFF
    W32(c.eax, c.esi);  // 00105665 mov [eax], esi
    c.eax = c.eax + 0x4u;  // 00105667 add eax, 0x04
    c.edx = c.edx - 1u;  // 0010566A dec edx
    if (c.edx != 0) goto loc_00105640;  // 0010566B jnz 0x00105640
    c.esi = Pop(c);  // 0010566D pop esi
loc_0010566E:
    c.esp = c.esp + 0x8u;  // 0010566E add esp, 0x08
    return Ret(c);  // 00105671 ret
}

// Spec_NormalizeSum (00105680): sums a float array and fills a curve (0xF7170) with 1 / the sum (1 when the sum is not above the limit)
void Spec_NormalizeSum(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 00105680 push ecx
    x87_push(c, double(F(0x83EAFCu)));  // 00105681 fld [0x0083EAFC]
    c.edx = 0u;  // 00105687 xor edx, edx
    ua = c.esi; ub = 0x4u;
    W32(c.esp, 0x3F800000u);  // 0010568C mov dword ptr [esp], 0x3F800000
    if (int32_t(ua) < int32_t(ub)) goto loc_001056B8;  // 00105693 jl 0x001056B8
    c.ecx = c.esi - 0x4u;  // 00105695 lea ecx, [esi-0x04]
    c.ecx = c.ecx >> 2u;  // 00105698 shr ecx, 0x02
    c.ecx = c.ecx + 1u;  // 0010569B inc ecx
    c.eax = c.edi + 0x8u;  // 0010569C lea eax, [edi+0x08]
    c.edx = c.ecx * 4;  // 0010569F lea edx, [ecx*4]
loc_001056A6:
    { uint32_t ea = (uint32_t)(c.eax + 0xFFFFFFF8u); double s = (double)kernel::G<float>(ea); double d = ST_a1_r28(c, 0); ST_a1_r28(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 001056A6 fadd [eax-0x08]
    c.eax = c.eax + 0x10u;  // 001056A9 add eax, 0x10
    c.ecx = c.ecx - 1u;  // 001056AC dec ecx
    ua = c.ecx;
    { uint32_t ea = (uint32_t)(c.eax + 0xFFFFFFECu); double s = (double)kernel::G<float>(ea); double d = ST_a1_r28(c, 0); ST_a1_r28(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 001056AD fadd [eax-0x14]
    { uint32_t ea = (uint32_t)(c.eax + 0xFFFFFFF0u); double s = (double)kernel::G<float>(ea); double d = ST_a1_r28(c, 0); ST_a1_r28(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 001056B0 fadd [eax-0x10]
    { uint32_t ea = (uint32_t)(c.eax + 0xFFFFFFF4u); double s = (double)kernel::G<float>(ea); double d = ST_a1_r28(c, 0); ST_a1_r28(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 001056B3 fadd [eax-0x0C]
    if (ua != 0) goto loc_001056A6;  // 001056B6 jnz 0x001056A6
loc_001056B8:
    if (int32_t(c.edx) >= int32_t(c.esi)) goto loc_001056C8;  // 001056BA jnl 0x001056C8
    c.esp = c.esp;  // 001056BC lea esp, [esp]
loc_001056C0:
    { uint32_t ea = (uint32_t)(c.edi + c.edx * 4u); double s = (double)kernel::G<float>(ea); double d = ST_a1_r28(c, 0); ST_a1_r28(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 001056C0 fadd [edi+edx*4]
    c.edx = c.edx + 1u;  // 001056C3 inc edx
    if (int32_t(c.edx) < int32_t(c.esi)) goto loc_001056C0;  // 001056C6 jl 0x001056C0
loc_001056C8:
    { uint32_t ea = (uint32_t)(0x83F258u); x87_compare(c, ST_a1_r28(c, 0), (double)kernel::G<float>(ea)); }  // 001056C8 fcom [0x0083F258]
    { c.eax = (c.eax & 0xFFFF0000u) | x87_status(c); }  // 001056CE fnstsw ax
    if ((((c.eax >> 8) & 0xFF) & 0x41u) == 0) {  // 001056D3 jnz 0x001056E0
        x87_push(c, double(F(0x83F258u)));  // 001056D5 fld [0x0083F258]
        { double s = ST_a1_r28(c, 1); double d = ST_a1_r28(c, 0); ST_a1_r28(c, 0) = x87_prec(c, X87Div(d, s)); }  // 001056DB fdiv st0, st1
        FstpF_a1_r28(c, c.esp);  // 001056DD fstp [esp]
    }
    c.eax = R32(c.esp);  // 001056E0 mov eax, [esp]
    { ST_a1_r28(c, 0) = ST_a1_r28(c, 0); x87_pop(c); }  // 001056E3 fstp st0
    Push(c, c.edi);  // 001056E5 push edi
    Push(c, c.eax);  // 001056E6 push eax
    Push(c, c.esi);  // 001056E7 push esi
    Push(c, c.edi);  // 001056E8 push edi
    CallAt(c, 0x000F7170, 0x001056EE);  // 001056E9 call 0x000F7170
    c.esp = c.esp + 0x14u;  // 001056EE add esp, 0x14
    return Ret(c);  // 001056F1 ret
}

// Spec_BandEnergies (00105700): quantizes the spectrum to bytes, runs the band filter (0x115100) and its smoothing (0x114EC0) on a stack buffer
void Spec_BandEnergies(X86Context& c) {
    c.esp = c.esp - 0x5A4u;  // 00105700 sub esp, 0x5A4
    c.edx = c.edi;  // 00105706 mov edx, edi
    c.eax = c.esp + 0x4u;  // 00105708 lea eax, [esp+0x04]
    CallAt(c, 0x00105630, 0x00105711);  // 0010570C call 0x00105630
    c.eax = R32(0x8C4324u);  // 00105711 mov eax, [0x008C4324]
    c.ecx = R32(0x8C4320u);  // 00105716 mov ecx, [0x008C4320]
    Push(c, c.eax);  // 0010571C push eax
    Push(c, c.ecx);  // 0010571D push ecx
    c.ecx = R32(c.esp + 0x5B4u);  // 0010571E mov ecx, [esp+0x5B4]
    Push(c, 0x7F3FD8u);  // 00105725 push 0x7F3FD8
    Push(c, 0x8u);  // 0010572A push 0x08
    c.edx = c.esp + 0x1A8u;  // 0010572C lea edx, [esp+0x1A8]
    Push(c, c.edx);  // 00105733 push edx
    Push(c, c.edi);  // 00105734 push edi
    c.eax = c.esp + 0x1Cu;  // 00105735 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00105739 push eax
    Push(c, c.ecx);  // 0010573A push ecx
    CallAt(c, 0x00115100, 0x00105740);  // 0010573B call 0x00115100
    x87_push(c, double(F(c.esp + 0x5C8u)));  // 00105740 fld [esp+0x5C8]
    { uint32_t ea = (uint32_t)(0x7F3FD0u); double s = (double)kernel::G<float>(ea); double d = ST_a1_r28(c, 0); ST_a1_r28(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00105747 fmul [0x007F3FD0]
    c.ecx = R32(c.esp + 0x5D0u);  // 0010574D mov ecx, [esp+0x5D0]
    c.edx = c.esi;  // 00105754 mov edx, esi
    c.edx = uint32_t(int32_t(c.edx) >> 1u);  // 00105756 sar edx, 0x01
    c.edx = 0u - c.edx;  // 00105758 neg edx
    W32(c.esp + 0x20u, c.edx);  // 0010575A mov [esp+0x20], edx
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 0010575E fild [esp+0x20]
    c.esp = c.esp + 0x18u;  // 00105762 add esp, 0x18
    c.eax = c.esp + 0x1A0u;  // 00105765 lea eax, [esp+0x1A0]
    { double s = ST_a1_r28(c, 1); double d = ST_a1_r28(c, 0); ST_a1_r28(c, 0) = x87_prec(c, X87Mul(d, s)); }  // 0010576C fmul st0, st1
    FstpF_a1_r28(c, c.esp + 0x4u);  // 0010576E fstp [esp+0x04]
    { uint32_t ea = (uint32_t)(0x83ECF4u); double s = (double)kernel::G<float>(ea); double d = ST_a1_r28(c, 0); ST_a1_r28(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00105772 fmul [0x0083ECF4]
    FstpF_a1_r28(c, c.esp);  // 00105778 fstp [esp]
    Push(c, 0x8u);  // 0010577B push 0x08
    Push(c, c.eax);  // 0010577D push eax
    Push(c, c.esi);  // 0010577E push esi
    Push(c, c.ecx);  // 0010577F push ecx
    CallAt(c, 0x00114EC0, 0x00105785);  // 00105780 call 0x00114EC0
    { ST_a1_r28(c, 0) = ST_a1_r28(c, 0); x87_pop(c); }  // 00105785 fstp st0
    c.esp = c.esp + 0x5BCu;  // 00105787 add esp, 0x5BC
    return Ret(c);  // 0010578D ret
}

// Spec_AnalyzeFrame (00105790): clears the buffers, normalizes the spectrum, works out the band energies and copies the result out (0x114C90)
void Spec_AnalyzeFrame(X86Context& c) {
    c.esp = c.esp - 0x280u;  // 00105790 sub esp, 0x280
    Push(c, c.ebx);  // 00105796 push ebx
    c.ebx = R32(c.esp + 0x298u);  // 00105797 mov ebx, [esp+0x298]
    Push(c, c.ebp);  // 0010579E push ebp
    Push(c, c.esi);  // 0010579F push esi
    c.esi = R32(c.esp + 0x29Cu);  // 001057A0 mov esi, [esp+0x29C]
    Push(c, c.edi);  // 001057A7 push edi
    c.ebp = c.ebx + c.ebx * 1;  // 001057A8 lea ebp, [ebx+ebx*1]
    c.eax = 0u;  // 001057AB xor eax, eax
    c.ecx = c.ebp;  // 001057AD mov ecx, ebp
    c.edi = c.esp + 0x10u;  // 001057AF lea edi, [esp+0x10]
    x86_rep_stos(c, kernel::g_base, 4);  // 001057B3 rep stosd
    c.edi = R32(c.esp + 0x294u);  // 001057B5 mov edi, [esp+0x294]
    CallAt(c, 0x00105680, 0x001057C1);  // 001057BC call 0x00105680
    c.ecx = R32(c.esp + 0x298u);  // 001057C1 mov ecx, [esp+0x298]
    c.eax = c.esp + 0x10u;  // 001057C8 lea eax, [esp+0x10]
    Push(c, c.eax);  // 001057CC push eax
    Push(c, c.edi);  // 001057CD push edi
    c.edi = R32(c.esp + 0x2A8u);  // 001057CE mov edi, [esp+0x2A8]
    Push(c, c.ecx);  // 001057D5 push ecx
    c.ecx = R32(c.esp + 0x2A8u);  // 001057D6 mov ecx, [esp+0x2A8]
    c.esi = c.ebp;  // 001057DD mov esi, ebp
    CallAt(c, 0x00105700, 0x001057E4);  // 001057DF call 0x00105700
    c.edx = R32(c.esp + 0x2B4u);  // 001057E4 mov edx, [esp+0x2B4]
    c.esi = c.ebx * 4;  // 001057EB lea esi, [ebx*4]
    c.ecx = c.esi;  // 001057F2 mov ecx, esi
    c.ebp = c.ecx;  // 001057F4 mov ebp, ecx
    c.ecx = c.ecx >> 2u;  // 001057F6 shr ecx, 0x02
    c.eax = 0u;  // 001057F9 xor eax, eax
    c.edi = c.edx;  // 001057FB mov edi, edx
    x86_rep_stos(c, kernel::g_base, 4);  // 001057FD rep stosd
    c.ecx = c.ebp;  // 001057FF mov ecx, ebp
    c.ecx = c.ecx & 0x3u;  // 00105801 and ecx, 0x03
    x86_rep_stos(c, kernel::g_base, 1);  // 00105804 rep stosb
    c.edi = R32(c.esp + 0x2B8u);  // 00105806 mov edi, [esp+0x2B8]
    Push(c, c.edx);  // 0010580D push edx
    c.eax = uint32_t(int32_t(int16_t((c.ebx & 0xFFFF))));  // 0010580E movsx eax, bx
    Push(c, c.eax);  // 00105811 push eax
    Push(c, c.eax);  // 00105812 push eax
    c.edx = c.esp + 0x28u;  // 00105813 lea edx, [esp+0x28]
    Push(c, c.edx);  // 00105817 push edx
    Push(c, c.edi);  // 00105818 push edi
    CallAt(c, 0x00114C90, 0x0010581E);  // 00105819 call 0x00114C90
    c.ecx = c.esi;  // 0010581E mov ecx, esi
    c.eax = c.ecx;  // 00105820 mov eax, ecx
    c.ecx = c.ecx >> 2u;  // 00105822 shr ecx, 0x02
    c.esi = c.esp + c.esi * 1 + 0x30u;  // 00105825 lea esi, [esp+esi*1+0x30]
    x86_rep_movs(c, kernel::g_base, 4);  // 00105829 rep movsd
    c.esp = c.esp + 0x20u;  // 0010582B add esp, 0x20
    c.ecx = c.eax;  // 0010582E mov ecx, eax
    c.ecx = c.ecx & 0x3u;  // 00105830 and ecx, 0x03
    x86_rep_movs(c, kernel::g_base, 1);  // 00105833 rep movsb
    c.edi = Pop(c);  // 00105835 pop edi
    c.esi = Pop(c);  // 00105836 pop esi
    c.ebp = Pop(c);  // 00105837 pop ebp
    c.ebx = Pop(c);  // 00105838 pop ebx
    c.esp = c.esp + 0x280u;  // 00105839 add esp, 0x280
    return Ret(c);  // 0010583F ret
}

// Mem_TouchRange (00109A40): reads one byte per 32 byte line of a range, a page at a time, to bring it into the cache
void Mem_TouchRange(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.esp + 0x4u);  // 00109A40 mov eax, [esp+0x04]
    c.ecx = R32(c.esp + 0x8u);  // 00109A44 mov ecx, [esp+0x08]
    if (c.ecx == 0) goto loc_00109A83;  // 00109A4A jz 0x00109A83
loc_00109A4C:
    ua = c.ecx; ub = 0x1000u;
    c.ecx = c.ecx - 0x1000u;  // 00109A4C sub ecx, 0x1000
    if (int32_t(ua) <= int32_t(ub)) goto loc_00109A6C;  // 00109A52 jle 0x00109A6C
    SetLow8(c.edx, uint32_t(R8(c.eax)));  // 00109A54 mov dl, byte ptr [eax]
    SetLow8(c.edx, uint32_t(R8(c.eax + 0xFFFu)));  // 00109A56 mov dl, byte ptr [eax+0xFFF]
    c.edx = 0x80u;  // 00109A5C mov edx, 0x80
loc_00109A61:
    c.eax = c.eax + 0x20u;  // 00109A64 add eax, 0x20
    c.edx = c.edx - 1u;  // 00109A67 dec edx
    if (c.edx != 0) goto loc_00109A61;  // 00109A68 jnz 0x00109A61
    goto loc_00109A4C;  // 00109A6A jmp 0x00109A4C
loc_00109A6C:
    c.ecx = c.ecx + 0x1000u;  // 00109A6C add ecx, 0x1000
    SetLow8(c.edx, uint32_t(R8(c.eax)));  // 00109A72 mov dl, byte ptr [eax]
    SetLow8(c.edx, uint32_t(R8(c.ecx + c.eax * 1 - 0x1u)));  // 00109A74 mov dl, byte ptr [ecx+eax*1-0x01]
loc_00109A78:
    c.eax = c.eax + 0x20u;  // 00109A7B add eax, 0x20
    ua = c.ecx; ub = 0x20u;
    c.ecx = c.ecx - 0x20u;  // 00109A7E sub ecx, 0x20
    if (int32_t(ua) > int32_t(ub)) goto loc_00109A78;  // 00109A81 jnle 0x00109A78
loc_00109A83:
    return Ret(c);  // 00109A83 ret
}

// FFT_BitReverseSwapSSE (0010C0F0): swaps pairs of complex values by an index pair list (bit reversal), with SSE moves when the buffer is 8 byte aligned
void FFT_BitReverseSwapSSE(X86Context& c) {
    Push(c, c.ebx);  // 0010C0F0 push ebx
    Push(c, c.esi);  // 0010C0F1 push esi
    Push(c, c.edi);  // 0010C0F2 push edi
    Push(c, c.ebp);  // 0010C0F3 push ebp
    c.edi = R32(c.esp + 0x14u);  // 0010C0F4 mov edi, [esp+0x14]
    c.ecx = R32(c.esp + 0x18u);  // 0010C0F8 mov ecx, [esp+0x18]
    c.ebp = R32(c.esp + 0x1Cu);  // 0010C0FC mov ebp, [esp+0x1C]
    if (int32_t(c.ecx) < int32_t(0x4u)) goto loc_0010C1CD;  // 0010C103 jl 0x0010C1CD
    c.esi = c.edi + c.ecx * 2;  // 0010C109 lea esi, [edi+ecx*2]
    c.ecx = R32(c.ebp);  // 0010C10C mov ecx, [ebp]
    c.edx = R32(c.ebp + 0x4u);  // 0010C10F mov edx, [ebp+0x04]
    c.ebp = c.ebp + 0x8u;  // 0010C112 add ebp, 0x08
    if (c.ecx == 0) goto loc_0010C1B5;  // 0010C117 jz 0x0010C1B5
    if ((c.edi & 0x7u) != 0) goto loc_0010C170;  // 0010C123 jnz 0x0010C170
    c.esp = c.esp;  // 0010C125 lea esp, [esp]
    c.esp = c.esp;  // 0010C12C lea esp, [esp]
loc_0010C130:
    { uint32_t ea = (uint32_t)(c.edi + c.ecx * 2u); c.xmm[0].q[0] = kernel::G<uint64_t>(ea); }  // 0010C130 movlps xmm0, [edi+ecx*2]
    { uint32_t ea = (uint32_t)(c.esi + c.ecx * 2u); c.xmm[1].q[0] = kernel::G<uint64_t>(ea); }  // 0010C134 movlps xmm1, [esi+ecx*2]
    { uint32_t ea = (uint32_t)(c.edi + c.edx * 2u); c.xmm[2].q[0] = kernel::G<uint64_t>(ea); }  // 0010C138 movlps xmm2, [edi+edx*2]
    { uint32_t ea = (uint32_t)(c.esi + c.edx * 2u); c.xmm[3].q[0] = kernel::G<uint64_t>(ea); }  // 0010C13C movlps xmm3, [esi+edx*2]
    { X86Xmm a = c.xmm[0], b = c.xmm[1]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = b.u[0]; c.xmm[0].u[2] = a.u[1]; c.xmm[0].u[3] = b.u[1]; }  // 0010C140 unpcklps xmm0, xmm1
    { uint32_t ea = (uint32_t)(c.esi + c.edx * 2u); kernel::G<uint64_t>(ea) = c.xmm[0].q[1]; }  // 0010C143 movhps qword ptr [esi+edx*2], xmm0
    { uint32_t ea = (uint32_t)(c.edi + c.edx * 2u); kernel::G<uint64_t>(ea) = c.xmm[0].q[0]; }  // 0010C147 movlps [edi+edx*2], xmm0
    { X86Xmm a = c.xmm[2], b = c.xmm[3]; c.xmm[2].u[0] = a.u[0]; c.xmm[2].u[1] = b.u[0]; c.xmm[2].u[2] = a.u[1]; c.xmm[2].u[3] = b.u[1]; }  // 0010C14B unpcklps xmm2, xmm3
    { uint32_t ea = (uint32_t)(c.esi + c.ecx * 2u); kernel::G<uint64_t>(ea) = c.xmm[2].q[1]; }  // 0010C14E movhps qword ptr [esi+ecx*2], xmm2
    { uint32_t ea = (uint32_t)(c.edi + c.ecx * 2u); kernel::G<uint64_t>(ea) = c.xmm[2].q[0]; }  // 0010C152 movlps [edi+ecx*2], xmm2
    c.ecx = R32(c.ebp);  // 0010C156 mov ecx, [ebp]
    c.edx = R32(c.ebp + 0x4u);  // 0010C159 mov edx, [ebp+0x04]
    c.ebp = c.ebp + 0x8u;  // 0010C15C add ebp, 0x08
    if (c.ecx != 0) goto loc_0010C130;  // 0010C161 jnz 0x0010C130
    goto loc_0010C1B5;  // 0010C163 jmp 0x0010C1B5
loc_0010C170:
    c.eax = R32(c.edi + c.ecx * 2);  // 0010C170 mov eax, [edi+ecx*2]
    c.ebx = R32(c.edi + c.edx * 2);  // 0010C173 mov ebx, [edi+edx*2]
    W32(c.edi + c.edx * 2, c.eax);  // 0010C176 mov [edi+edx*2], eax
    W32(c.edi + c.ecx * 2, c.ebx);  // 0010C179 mov [edi+ecx*2], ebx
    c.eax = R32(c.edi + c.ecx * 2 + 0x4u);  // 0010C17C mov eax, [edi+ecx*2+0x04]
    c.ebx = R32(c.esi + c.edx * 2);  // 0010C180 mov ebx, [esi+edx*2]
    W32(c.esi + c.edx * 2, c.eax);  // 0010C183 mov [esi+edx*2], eax
    W32(c.edi + c.ecx * 2 + 0x4u, c.ebx);  // 0010C186 mov [edi+ecx*2+0x04], ebx
    c.eax = R32(c.esi + c.ecx * 2);  // 0010C18A mov eax, [esi+ecx*2]
    c.ebx = R32(c.edi + c.edx * 2 + 0x4u);  // 0010C18D mov ebx, [edi+edx*2+0x04]
    W32(c.edi + c.edx * 2 + 0x4u, c.eax);  // 0010C191 mov [edi+edx*2+0x04], eax
    W32(c.esi + c.ecx * 2, c.ebx);  // 0010C195 mov [esi+ecx*2], ebx
    c.eax = R32(c.esi + c.ecx * 2 + 0x4u);  // 0010C198 mov eax, [esi+ecx*2+0x04]
    c.ebx = R32(c.esi + c.edx * 2 + 0x4u);  // 0010C19C mov ebx, [esi+edx*2+0x04]
    W32(c.esi + c.edx * 2 + 0x4u, c.eax);  // 0010C1A0 mov [esi+edx*2+0x04], eax
    W32(c.esi + c.ecx * 2 + 0x4u, c.ebx);  // 0010C1A4 mov [esi+ecx*2+0x04], ebx
    c.ecx = R32(c.ebp);  // 0010C1A8 mov ecx, [ebp]
    c.edx = R32(c.ebp + 0x4u);  // 0010C1AB mov edx, [ebp+0x04]
    c.ebp = c.ebp + 0x8u;  // 0010C1AE add ebp, 0x08
    if (c.ecx != 0) goto loc_0010C170;  // 0010C1B3 jnz 0x0010C170
loc_0010C1B5:
    c.eax = R32(c.edi + c.ecx * 2 + 0x4u);  // 0010C1B5 mov eax, [edi+ecx*2+0x04]
    c.ebx = R32(c.esi + c.ecx * 2);  // 0010C1B9 mov ebx, [esi+ecx*2]
    W32(c.esi + c.ecx * 2, c.eax);  // 0010C1BC mov [esi+ecx*2], eax
    W32(c.edi + c.ecx * 2 + 0x4u, c.ebx);  // 0010C1BF mov [edi+ecx*2+0x04], ebx
    c.ecx = R32(c.ebp - 0x4u);  // 0010C1C3 mov ecx, [ebp-0x04]
    c.ebp = c.ebp + 0x4u;  // 0010C1C6 add ebp, 0x04
    if (c.ecx != 0) goto loc_0010C1B5;  // 0010C1CB jnz 0x0010C1B5
loc_0010C1CD:
    c.ebp = Pop(c);  // 0010C1CD pop ebp
    c.edi = Pop(c);  // 0010C1CE pop edi
    c.esi = Pop(c);  // 0010C1CF pop esi
    c.ebx = Pop(c);  // 0010C1D0 pop ebx
    return Ret(c);  // 0010C1D1 ret
}

// FFT_BitReverseCopy (0010CC70): copies complex values into a second buffer by an index pair list (bit reversal); short lengths copied directly
void FFT_BitReverseCopy(X86Context& c) {
    Push(c, c.ebx);  // 0010CC70 push ebx
    Push(c, c.esi);  // 0010CC71 push esi
    Push(c, c.edi);  // 0010CC72 push edi
    Push(c, c.ebp);  // 0010CC73 push ebp
    c.edi = R32(c.esp + 0x14u);  // 0010CC74 mov edi, [esp+0x14]
    c.ecx = R32(c.esp + 0x1Cu);  // 0010CC78 mov ecx, [esp+0x1C]
    c.ebx = R32(c.esp + 0x18u);  // 0010CC7C mov ebx, [esp+0x18]
    c.ebp = R32(c.esp + 0x20u);  // 0010CC80 mov ebp, [esp+0x20]
    c.esi = c.edi + c.ecx * 2;  // 0010CC84 lea esi, [edi+ecx*2]
    c.eax = c.ebx + c.ecx * 2;  // 0010CC87 lea eax, [ebx+ecx*2]
    if (int32_t(c.ecx) < int32_t(0x8u)) goto loc_0010CD0D;  // 0010CC8D jl 0x0010CD0D
    c.ecx = R32(c.ebp);  // 0010CC93 mov ecx, [ebp]
    c.edx = R32(c.ebp + 0x4u);  // 0010CC96 mov edx, [ebp+0x04]
    c.ebp = c.ebp + 0x8u;  // 0010CC99 add ebp, 0x08
    if (c.ecx == 0) goto loc_0010CCE5;  // 0010CC9E jz 0x0010CCE5
loc_0010CCA0:
    x87_push(c, double(F(c.edi + c.ecx * 2u)));  // 0010CCA0 fld [edi+ecx*2]
    FstpF_a1_r28(c, c.ebx + c.edx * 2u);  // 0010CCA3 fstp [ebx+edx*2]
    x87_push(c, double(F(c.edi + c.edx * 2u)));  // 0010CCA6 fld [edi+edx*2]
    FstpF_a1_r28(c, c.ebx + c.ecx * 2u);  // 0010CCA9 fstp [ebx+ecx*2]
    x87_push(c, double(F(c.esi + c.ecx * 2u)));  // 0010CCAC fld [esi+ecx*2]
    FstpF_a1_r28(c, c.ebx + c.edx * 2u + 0x4u);  // 0010CCAF fstp [ebx+edx*2+0x04]
    x87_push(c, double(F(c.esi + c.edx * 2u)));  // 0010CCB3 fld [esi+edx*2]
    FstpF_a1_r28(c, c.ebx + c.ecx * 2u + 0x4u);  // 0010CCB6 fstp [ebx+ecx*2+0x04]
    x87_push(c, double(F(c.edi + c.ecx * 2u + 0x4u)));  // 0010CCBA fld [edi+ecx*2+0x04]
    FstpF_a1_r28(c, c.eax + c.edx * 2u);  // 0010CCBE fstp [eax+edx*2]
    x87_push(c, double(F(c.edi + c.edx * 2u + 0x4u)));  // 0010CCC1 fld [edi+edx*2+0x04]
    FstpF_a1_r28(c, c.eax + c.ecx * 2u);  // 0010CCC5 fstp [eax+ecx*2]
    x87_push(c, double(F(c.esi + c.ecx * 2u + 0x4u)));  // 0010CCC8 fld [esi+ecx*2+0x04]
    FstpF_a1_r28(c, c.eax + c.edx * 2u + 0x4u);  // 0010CCCC fstp [eax+edx*2+0x04]
    x87_push(c, double(F(c.esi + c.edx * 2u + 0x4u)));  // 0010CCD0 fld [esi+edx*2+0x04]
    FstpF_a1_r28(c, c.eax + c.ecx * 2u + 0x4u);  // 0010CCD4 fstp [eax+ecx*2+0x04]
    c.ecx = R32(c.ebp);  // 0010CCD8 mov ecx, [ebp]
    c.edx = R32(c.ebp + 0x4u);  // 0010CCDB mov edx, [ebp+0x04]
    c.ebp = c.ebp + 0x8u;  // 0010CCDE add ebp, 0x08
    if (c.ecx != 0) goto loc_0010CCA0;  // 0010CCE3 jnz 0x0010CCA0
loc_0010CCE5:
    x87_push(c, double(F(c.edi + c.ecx * 2u)));  // 0010CCE5 fld [edi+ecx*2]
    FstpF_a1_r28(c, c.ebx + c.ecx * 2u);  // 0010CCE8 fstp [ebx+ecx*2]
    x87_push(c, double(F(c.edi + c.ecx * 2u + 0x4u)));  // 0010CCEB fld [edi+ecx*2+0x04]
    FstpF_a1_r28(c, c.eax + c.ecx * 2u);  // 0010CCEF fstp [eax+ecx*2]
    x87_push(c, double(F(c.esi + c.ecx * 2u)));  // 0010CCF2 fld [esi+ecx*2]
    FstpF_a1_r28(c, c.ebx + c.ecx * 2u + 0x4u);  // 0010CCF5 fstp [ebx+ecx*2+0x04]
    x87_push(c, double(F(c.esi + c.ecx * 2u + 0x4u)));  // 0010CCF9 fld [esi+ecx*2+0x04]
    FstpF_a1_r28(c, c.eax + c.ecx * 2u + 0x4u);  // 0010CCFD fstp [eax+ecx*2+0x04]
    c.ecx = R32(c.ebp - 0x4u);  // 0010CD01 mov ecx, [ebp-0x04]
    c.ebp = c.ebp + 0x4u;  // 0010CD04 add ebp, 0x04
    if (c.ecx != 0) goto loc_0010CCE5;  // 0010CD09 jnz 0x0010CCE5
    goto loc_0010CD2A;  // 0010CD0B jmp 0x0010CD2A
loc_0010CD0D:
    x87_push(c, double(F(c.edi)));  // 0010CD0D fld [edi]
    FstpF_a1_r28(c, c.ebx);  // 0010CD0F fstp [ebx]
    x87_push(c, double(F(c.esi + c.ecx * 2u + 0xFFFFFFFCu)));  // 0010CD11 fld [esi+ecx*2-0x04]
    FstpF_a1_r28(c, c.eax + c.ecx * 2u + 0xFFFFFFFCu);  // 0010CD15 fstp [eax+ecx*2-0x04]
    if (int32_t(c.ecx) < int32_t(0x4u)) goto loc_0010CD2A;  // 0010CD1C jl 0x0010CD2A
    x87_push(c, double(F(c.edi + 0x4u)));  // 0010CD1E fld [edi+0x04]
    FstpF_a1_r28(c, c.ebx + 0x8u);  // 0010CD21 fstp [ebx+0x08]
    x87_push(c, double(F(c.edi + 0x8u)));  // 0010CD24 fld [edi+0x08]
    FstpF_a1_r28(c, c.ebx + 0x4u);  // 0010CD27 fstp [ebx+0x04]
loc_0010CD2A:
    c.ebp = Pop(c);  // 0010CD2A pop ebp
    c.edi = Pop(c);  // 0010CD2B pop edi
    c.esi = Pop(c);  // 0010CD2C pop esi
    c.ebx = Pop(c);  // 0010CD2D pop ebx
    return Ret(c);  // 0010CD2E ret
}

// Spec_GeometricRamp (00114060): multiplies an array by successive powers of a ratio, four at a time then the rest
void Spec_GeometricRamp(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    x87_push(c, double(F(0x83EB20u)));  // 00114060 fld [0x0083EB20]
    c.ecx = R32(c.esp + 0x8u);  // 00114066 mov ecx, [esp+0x08]
    Push(c, c.esi);  // 0011406A push esi
    c.esi = R32(c.esp + 0x10u);  // 0011406B mov esi, [esp+0x10]
    c.eax = c.esi + 0x1u;  // 0011406F lea eax, [esi+0x01]
    Push(c, c.edi);  // 00114072 push edi
    c.edi = 0u;  // 00114073 xor edi, edi
    ua = c.eax; ub = 0x4u;
    c.eax = R32(c.esp + 0xCu);  // 00114078 mov eax, [esp+0x0C]
    if (int32_t(ua) < int32_t(ub)) goto loc_001140C9;  // 0011407C jl 0x001140C9
    c.edx = c.esi + 0x1u;  // 0011407E lea edx, [esi+0x01]
    c.edx = c.edx >> 2u;  // 00114081 shr edx, 0x02
    c.edi = c.edx * 4;  // 00114084 lea edi, [edx*4]
    goto loc_00114090;  // 0011408B jmp 0x00114090
loc_00114090:
    { double v = ST_a1_r28(c, 0); x87_push(c, v); }  // 00114090 fld st0
    c.eax = c.eax + 0x10u;  // 00114092 add eax, 0x10
    { uint32_t ea = (uint32_t)(c.eax + 0xFFFFFFF0u); double s = (double)kernel::G<float>(ea); double d = ST_a1_r28(c, 0); ST_a1_r28(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00114095 fmul [eax-0x10]
    c.ecx = c.ecx + 0x10u;  // 00114098 add ecx, 0x10
    c.edx = c.edx - 1u;  // 0011409B dec edx
    ua = c.edx;
    FstpF_a1_r28(c, c.ecx + 0xFFFFFFF0u);  // 0011409C fstp [ecx-0x10]
    { uint32_t ea = (uint32_t)(c.esp + 0x18u); double s = (double)kernel::G<float>(ea); double d = ST_a1_r28(c, 0); ST_a1_r28(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0011409F fmul [esp+0x18]
    { double v = ST_a1_r28(c, 0); x87_push(c, v); }  // 001140A3 fld st0
    { uint32_t ea = (uint32_t)(c.eax + 0xFFFFFFF4u); double s = (double)kernel::G<float>(ea); double d = ST_a1_r28(c, 0); ST_a1_r28(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 001140A5 fmul [eax-0x0C]
    FstpF_a1_r28(c, c.ecx + 0xFFFFFFF4u);  // 001140A8 fstp [ecx-0x0C]
    { uint32_t ea = (uint32_t)(c.esp + 0x18u); double s = (double)kernel::G<float>(ea); double d = ST_a1_r28(c, 0); ST_a1_r28(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 001140AB fmul [esp+0x18]
    { double v = ST_a1_r28(c, 0); x87_push(c, v); }  // 001140AF fld st0
    { uint32_t ea = (uint32_t)(c.eax + 0xFFFFFFF8u); double s = (double)kernel::G<float>(ea); double d = ST_a1_r28(c, 0); ST_a1_r28(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 001140B1 fmul [eax-0x08]
    FstpF_a1_r28(c, c.ecx + 0xFFFFFFF8u);  // 001140B4 fstp [ecx-0x08]
    { uint32_t ea = (uint32_t)(c.esp + 0x18u); double s = (double)kernel::G<float>(ea); double d = ST_a1_r28(c, 0); ST_a1_r28(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 001140B7 fmul [esp+0x18]
    { double v = ST_a1_r28(c, 0); x87_push(c, v); }  // 001140BB fld st0
    { uint32_t ea = (uint32_t)(c.eax + 0xFFFFFFFCu); double s = (double)kernel::G<float>(ea); double d = ST_a1_r28(c, 0); ST_a1_r28(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 001140BD fmul [eax-0x04]
    FstpF_a1_r28(c, c.ecx + 0xFFFFFFFCu);  // 001140C0 fstp [ecx-0x04]
    { uint32_t ea = (uint32_t)(c.esp + 0x18u); double s = (double)kernel::G<float>(ea); double d = ST_a1_r28(c, 0); ST_a1_r28(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 001140C3 fmul [esp+0x18]
    if (ua != 0) goto loc_00114090;  // 001140C7 jnz 0x00114090
loc_001140C9:
    if (int32_t(c.edi) > int32_t(c.esi)) goto loc_001140E5;  // 001140CB jnle 0x001140E5
    c.esi = c.esi - c.edi;  // 001140CD sub esi, edi
    c.esi = c.esi + 1u;  // 001140CF inc esi
loc_001140D0:
    { double v = ST_a1_r28(c, 0); x87_push(c, v); }  // 001140D0 fld st0
    c.eax = c.eax + 0x4u;  // 001140D2 add eax, 0x04
    { uint32_t ea = (uint32_t)(c.eax + 0xFFFFFFFCu); double s = (double)kernel::G<float>(ea); double d = ST_a1_r28(c, 0); ST_a1_r28(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 001140D5 fmul [eax-0x04]
    c.ecx = c.ecx + 0x4u;  // 001140D8 add ecx, 0x04
    c.esi = c.esi - 1u;  // 001140DB dec esi
    ua = c.esi;
    FstpF_a1_r28(c, c.ecx + 0xFFFFFFFCu);  // 001140DC fstp [ecx-0x04]
    { uint32_t ea = (uint32_t)(c.esp + 0x18u); double s = (double)kernel::G<float>(ea); double d = ST_a1_r28(c, 0); ST_a1_r28(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 001140DF fmul [esp+0x18]
    if (ua != 0) goto loc_001140D0;  // 001140E3 jnz 0x001140D0
loc_001140E5:
    c.edi = Pop(c);  // 001140E5 pop edi
    { ST_a1_r28(c, 0) = ST_a1_r28(c, 0); x87_pop(c); }  // 001140E6 fstp st0
    c.esi = Pop(c);  // 001140E8 pop esi
    return Ret(c);  // 001140E9 ret
}

// Spec_PowApprox (001146F0): a power curve approximation: the value scaled down by a factor until under a limit, then a quadratic of the rest times the scale
void Spec_PowApprox(X86Context& c) {
    x87_push(c, double(F(0x83EB20u)));  // 001146F0 fld [0x0083EB20]
    x87_push(c, double(F(c.esp + 0x4u)));  // 001146F6 fld [esp+0x04]
    { uint32_t ea = (uint32_t)(0x7CE2F4u); double s = (double)kernel::G<float>(ea); double d = ST_a1_r28(c, 0); ST_a1_r28(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 001146FA fadd [0x007CE2F4]
    { uint32_t ea = (uint32_t)(0x83EBF8u); x87_compare(c, ST_a1_r28(c, 0), (double)kernel::G<float>(ea)); }  // 00114700 fcom [0x0083EBF8]
    { c.eax = (c.eax & 0xFFFF0000u) | x87_status(c); }  // 00114706 fnstsw ax
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x5u)) goto loc_0011472D;  // 0011470B jp 0x0011472D
    c.ecx = c.ecx;  // 0011470D lea ecx, [ecx]
loc_00114710:
    { uint32_t ea = (uint32_t)(0x83EB98u); double s = (double)kernel::G<float>(ea); double d = ST_a1_r28(c, 0); ST_a1_r28(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00114710 fmul [0x0083EB98]
    { double t = ST_a1_r28(c, 0); ST_a1_r28(c, 0) = ST_a1_r28(c, 1); ST_a1_r28(c, 1) = t; }  // 00114716 fxch st1
    { uint32_t ea = (uint32_t)(0x7F4480u); double s = (double)kernel::G<float>(ea); double d = ST_a1_r28(c, 0); ST_a1_r28(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00114718 fmul [0x007F4480]
    { double t = ST_a1_r28(c, 0); ST_a1_r28(c, 0) = ST_a1_r28(c, 1); ST_a1_r28(c, 1) = t; }  // 0011471E fxch st1
    { uint32_t ea = (uint32_t)(0x83EBF8u); x87_compare(c, ST_a1_r28(c, 0), (double)kernel::G<float>(ea)); }  // 00114720 fcom [0x0083EBF8]
    { c.eax = (c.eax & 0xFFFF0000u) | x87_status(c); }  // 00114726 fnstsw ax
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x5u)) goto loc_00114710;  // 0011472B jnp 0x00114710
loc_0011472D:
    x87_push(c, double(F(0x7F447Cu)));  // 0011472D fld [0x007F447C]
    { double s = ST_a1_r28(c, 1); double d = ST_a1_r28(c, 0); ST_a1_r28(c, 0) = x87_prec(c, X87Mul(d, s)); }  // 00114733 fmul st0, st1
    { uint32_t ea = (uint32_t)(0x7F4478u); double s = (double)kernel::G<float>(ea); double d = ST_a1_r28(c, 0); ST_a1_r28(c, 0) = x87_prec(c, X87SubR(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00114735 fsubr [0x007F4478]
    { double s = ST_a1_r28(c, 1); double d = ST_a1_r28(c, 0); ST_a1_r28(c, 0) = x87_prec(c, X87Mul(d, s)); }  // 0011473B fmul st0, st1
    { uint32_t ea = (uint32_t)(0x7F4474u); double s = (double)kernel::G<float>(ea); double d = ST_a1_r28(c, 0); ST_a1_r28(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0011473D fadd [0x007F4474]
    { double s = ST_a1_r28(c, 0); double d = ST_a1_r28(c, 2); ST_a1_r28(c, 2) = x87_prec(c, X87Mul(d, s)); x87_pop(c); }  // 00114743 fmulp st2, st0
    { ST_a1_r28(c, 0) = ST_a1_r28(c, 0); x87_pop(c); }  // 00114745 fstp st0
    return Ret(c);  // 00114747 ret
}

// Spec_FillNoise (00114750): fills an array with random floats from the Park-Miller generator (0x1199D0), scaled
void Spec_FillNoise(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 00114750 push esi
    c.esi = R32(c.esp + 0x10u);  // 00114751 mov esi, [esp+0x10]
    Push(c, c.edi);  // 00114755 push edi
    c.edi = R32(c.esp + 0x10u);  // 00114756 mov edi, [esp+0x10]
    if (int32_t(c.esi) >= int32_t(c.edi)) goto loc_0011478A;  // 0011475C jnl 0x0011478A
    Push(c, c.ebx);  // 0011475E push ebx
    c.ebx = R32(c.esp + 0x1Cu);  // 0011475F mov ebx, [esp+0x1C]
    Push(c, c.ebp);  // 00114763 push ebp
    c.ebp = R32(c.esp + 0x14u);  // 00114764 mov ebp, [esp+0x14]
loc_00114768:
    Push(c, c.ebx);  // 00114768 push ebx
    CallAt(c, 0x001199D0, 0x0011476E);  // 00114769 call 0x001199D0
    W32(c.esp + 0x20u, c.eax);  // 0011476E mov [esp+0x20], eax
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 00114772 fild [esp+0x20]
    c.esp = c.esp + 0x4u;  // 00114776 add esp, 0x04
    c.esi = c.esi + 1u;  // 00114779 inc esi
    ua = c.esi; ub = c.edi;
    { uint32_t ea = (uint32_t)(0x7F4484u); double s = (double)kernel::G<float>(ea); double d = ST_a1_r28(c, 0); ST_a1_r28(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0011477C fmul [0x007F4484]
    FstpF_a1_r28(c, c.ebp + c.esi * 4u + 0xFFFFFFFCu);  // 00114782 fstp [ebp+esi*4-0x04]
    if (int32_t(ua) < int32_t(ub)) goto loc_00114768;  // 00114786 jl 0x00114768
    c.ebp = Pop(c);  // 00114788 pop ebp
    c.ebx = Pop(c);  // 00114789 pop ebx
loc_0011478A:
    c.edi = Pop(c);  // 0011478A pop edi
    c.esi = Pop(c);  // 0011478B pop esi
    return Ret(c);  // 0011478C ret
}

// Spec_PiecewiseLog (00114C50): picks the segment (5 thresholds at 0x7F44A8), then half log2 plus the segment's offset minus a constant
void Spec_PiecewiseLog(X86Context& c) {
    Push(c, c.esi);  // 00114C50 push esi
    c.esi = 0u;  // 00114C51 xor esi, esi
loc_00114C53:
    x87_push(c, double(F(c.esp + 0x8u)));  // 00114C53 fld [esp+0x08]
    { uint32_t ea = (uint32_t)(c.esi * 4u + 0x7F44A8u); x87_compare(c, ST_a1_r28(c, 0), (double)kernel::G<float>(ea)); x87_pop(c); }  // 00114C57 fcomp [esi*4+0x7F44A8]
    { c.eax = (c.eax & 0xFFFF0000u) | x87_status(c); }  // 00114C5E fnstsw ax
    if ((((c.eax >> 8) & 0xFF) & 0x41u) != 0) {  // 00114C63 jz 0x00114C6B
        c.esi = c.esi + 1u;  // 00114C65 inc esi
        if (int32_t(c.esi) < int32_t(0x5u)) goto loc_00114C53;  // 00114C69 jl 0x00114C53
    }
    c.eax = R32(c.esp + 0xCu);  // 00114C6B mov eax, [esp+0x0C]
    Push(c, c.eax);  // 00114C6F push eax
    CallAt(c, 0x00104FF0, 0x00114C75);  // 00114C70 call 0x00104FF0
    { uint32_t ea = (uint32_t)(0x83EB24u); double s = (double)kernel::G<float>(ea); double d = ST_a1_r28(c, 0); ST_a1_r28(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00114C75 fmul [0x0083EB24]
    c.esp = c.esp + 0x4u;  // 00114C7B add esp, 0x04
    { uint32_t ea = (uint32_t)(c.esi * 4u + 0x7F4490u); double s = (double)kernel::G<float>(ea); double d = ST_a1_r28(c, 0); ST_a1_r28(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00114C7E fadd [esi*4+0x7F4490]
    c.esi = Pop(c);  // 00114C85 pop esi
    { uint32_t ea = (uint32_t)(0x7F44BCu); double s = (double)kernel::G<float>(ea); double d = ST_a1_r28(c, 0); ST_a1_r28(c, 0) = x87_prec(c, X87Sub(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00114C86 fsub [0x007F44BC]
    return Ret(c);  // 00114C8C ret
}

// Grid_LinearIndex (00117230): a linear index from one or two 16 bit coordinates and a stride (the larger first, signed), written as a word; 0x80010004 for other dimension counts
void Grid_LinearIndex(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 00117230 push ebp
    c.ebp = c.esp;  // 00117231 mov ebp, esp
    ua = uint32_t(R16(c.ebp + 0x14u)); ub = 0x2u;
    Push(c, c.esi);  // 00117238 push esi
    Push(c, c.edi);  // 00117239 push edi
    if (ua == ub) {  // 0011723A jnz 0x001172BA
        c.eax = R32(c.ebp + 0xCu);  // 0011723C mov eax, [ebp+0x0C]
        SetLow16(c.ecx, uint32_t(R16(c.eax)));  // 0011723F mov cx, word ptr [eax]
        SetLow16(c.edx, uint32_t(R16(c.eax + 0x2u)));  // 00117242 mov dx, word ptr [eax+0x02]
        if ((c.ecx & 0xFFFF) != (c.edx & 0xFFFF)) {  // 00117249 jz 0x00117287
            c.eax = R32(c.ebp + 0x8u);  // 0011724B mov eax, [ebp+0x08]
            SetLow16(c.esi, uint32_t(R16(c.eax)));  // 0011724E mov si, word ptr [eax]
            SetLow16(c.edi, uint32_t(R16(c.eax + 0x2u)));  // 00117251 mov di, word ptr [eax+0x02]
            c.eax = 0u;  // 00117255 xor eax, eax
            c.eax = c.eax + 1u;  // 00117257 inc eax
            if (int16_t((c.esi & 0xFFFF)) < int16_t((c.edi & 0xFFFF))) {  // 0011725B jnl 0x00117272
                if (int16_t((c.ecx & 0xFFFF)) < 0) {  // 00117260 jnl 0x00117264
                    c.eax = 0u;  // 00117262 xor eax, eax
                }
                c.eax = uint32_t(uint32_t(c.eax) * uint32_t(R32(c.ebp + 0x10u)));  // 00117264 imul eax, [ebp+0x10]
                c.eax = c.eax + c.esi;  // 00117268 add eax, esi
                c.eax = uint32_t(uint32_t(c.eax) * uint32_t(R32(c.ebp + 0x10u)));  // 0011726A imul eax, [ebp+0x10]
                c.eax = c.eax + c.edi;  // 0011726E add eax, edi
                goto loc_001172D8;  // 00117270 jmp 0x001172D8
            }
            if (int16_t((c.edx & 0xFFFF)) < 0) {  // 00117275 jnl 0x00117279
                c.eax = 0u;  // 00117277 xor eax, eax
            }
            c.eax = uint32_t(uint32_t(c.eax) * uint32_t(R32(c.ebp + 0x10u)));  // 00117279 imul eax, [ebp+0x10]
            c.eax = c.eax + c.edi;  // 0011727D add eax, edi
            c.eax = uint32_t(uint32_t(c.eax) * uint32_t(R32(c.ebp + 0x10u)));  // 0011727F imul eax, [ebp+0x10]
            c.eax = c.eax + c.esi;  // 00117283 add eax, esi
            goto loc_001172D8;  // 00117285 jmp 0x001172D8
        }
        c.eax = 0u;  // 00117287 xor eax, eax
        c.eax = c.eax + 1u;  // 00117289 inc eax
        if (int16_t((c.ecx & 0xFFFF)) < 0) {  // 0011728D jnl 0x00117291
            c.eax = 0u;  // 0011728F xor eax, eax
        }
        c.edx = R32(c.ebp + 0x8u);  // 00117291 mov edx, [ebp+0x08]
        c.eax = uint32_t(uint32_t(c.eax) * uint32_t(R32(c.ebp + 0x10u)));  // 00117294 imul eax, [ebp+0x10]
        c.ecx = 0u;  // 00117298 xor ecx, ecx
        SetLow16(c.ecx, uint32_t(R16(c.edx)));  // 0011729A mov cx, word ptr [edx]
        c.edx = uint32_t(int32_t(int16_t(uint32_t(R16(c.edx + 0x2u)))));  // 0011729D movsx edx, word ptr [edx+0x02]
        if (int16_t((c.ecx & 0xFFFF)) >= int16_t((c.edx & 0xFFFF))) {  // 001172A4 jl 0x001172B0
            c.eax = c.eax + c.ecx;  // 001172A6 add eax, ecx
            c.eax = uint32_t(uint32_t(c.eax) * uint32_t(R32(c.ebp + 0x10u)));  // 001172A8 imul eax, [ebp+0x10]
            c.eax = c.eax + c.edx;  // 001172AC add eax, edx
            goto loc_001172D8;  // 001172AE jmp 0x001172D8
        }
        c.eax = c.eax + c.edx;  // 001172B0 add eax, edx
        c.eax = uint32_t(uint32_t(c.eax) * uint32_t(R32(c.ebp + 0x10u)));  // 001172B2 imul eax, [ebp+0x10]
        c.eax = c.eax + c.ecx;  // 001172B6 add eax, ecx
        goto loc_001172D8;  // 001172B8 jmp 0x001172D8
    }
    c.eax = 0u;  // 001172BA xor eax, eax
    c.eax = c.eax + 1u;  // 001172BC inc eax
    if (uint32_t(R16(c.ebp + 0x14u)) != (c.eax & 0xFFFF)) goto loc_001172E2;  // 001172C1 jnz 0x001172E2
    c.ecx = R32(c.ebp + 0xCu);  // 001172C3 mov ecx, [ebp+0x0C]
    if (int16_t(uint32_t(R16(c.ecx))) < int16_t(0x0u)) {  // 001172CA jnl 0x001172CE
        c.eax = 0u;  // 001172CC xor eax, eax
    }
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(R32(c.ebp + 0x10u)));  // 001172CE imul eax, [ebp+0x10]
    c.ecx = R32(c.ebp + 0x8u);  // 001172D2 mov ecx, [ebp+0x08]
    SetLow16(c.eax, (c.eax & 0xFFFF) + uint32_t(R16(c.ecx)));  // 001172D5 add ax, word ptr [ecx]
loc_001172D8:
    c.ecx = R32(c.ebp + 0x18u);  // 001172D8 mov ecx, [ebp+0x18]
    W16(c.ecx, uint16_t((c.eax & 0xFFFF)));  // 001172DB mov word ptr [ecx], ax
    c.eax = 0u;  // 001172DE xor eax, eax
    goto loc_001172E7;  // 001172E0 jmp 0x001172E7
loc_001172E2:
    c.eax = 0x80010004u;  // 001172E2 mov eax, 0x80010004
loc_001172E7:
    c.edi = Pop(c);  // 001172E7 pop edi
    c.esi = Pop(c);  // 001172E8 pop esi
    c.ebp = Pop(c);  // 001172E9 pop ebp
    return Ret(c);  // 001172EA ret
}

// Rand_ParkMiller (001199D0): the minimal standard generator: the seed times 16807 mod 2^31-1, stored and returned
void Rand_ParkMiller(X86Context& c) {
    c.edx = R32(c.esp + 0x4u);  // 001199D0 mov edx, [esp+0x04]
    c.ecx = R32(c.edx);  // 001199D4 mov ecx, [edx]
    c.eax = c.ecx;  // 001199D6 mov eax, ecx
    c.eax = uint32_t(int32_t(c.eax) >> 16u);  // 001199D8 sar eax, 0x10
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x41A7u));  // 001199DB imul eax, eax, 0x41A7
    c.ecx = c.ecx & 0xFFFFu;  // 001199E1 and ecx, 0xFFFF
    c.ecx = uint32_t(uint32_t(c.ecx) * uint32_t(0x41A7u));  // 001199E7 imul ecx, ecx, 0x41A7
    Push(c, c.esi);  // 001199ED push esi
    c.esi = c.eax;  // 001199EE mov esi, eax
    c.esi = c.esi & 0x7FFFu;  // 001199F0 and esi, 0x7FFF
    c.esi = c.esi << 16u;  // 001199F6 shl esi, 0x10
    c.ecx = c.ecx + c.esi;  // 001199F9 add ecx, esi
    c.eax = c.eax >> 15u;  // 001199FB shr eax, 0x0F
    c.esi = c.ecx;  // 001199FE mov esi, ecx
    c.esi = c.esi >> 31u;  // 00119A00 shr esi, 0x1F
    c.eax = c.eax + c.esi;  // 00119A03 add eax, esi
    c.ecx = c.ecx & 0x7FFFFFFFu;  // 00119A05 and ecx, 0x7FFFFFFF
    c.eax = c.eax + c.ecx;  // 00119A0B add eax, ecx
    c.ecx = c.eax;  // 00119A0D mov ecx, eax
    c.eax = c.eax >> 31u;  // 00119A0F shr eax, 0x1F
    c.eax = c.eax + c.ecx;  // 00119A12 add eax, ecx
    c.eax = c.eax & 0x7FFFFFFFu;  // 00119A14 and eax, 0x7FFFFFFF
    W32(c.edx, c.eax);  // 00119A19 mov [edx], eax
    c.esi = Pop(c);  // 00119A1B pop esi
    return Ret(c);  // 00119A1C ret
}
}  // namespace

DECOMP_FUNC(00103780) { decomp::Spec_BinForFrequency(ctx); }
DECOMP_FUNC(001037B0) { decomp::Spec_NearestBandEdge(ctx); }
DECOMP_FUNC(00103B30) { decomp::Spec_BestBandSplit(ctx); }
DECOMP_FUNC(00103DB0) { decomp::Spec_DecadePolynomial(ctx); }
DECOMP_FUNC(001046C0) { decomp::Spec_PowerSpectrum(ctx); }
DECOMP_FUNC(00104F00) { decomp::Spec_FillCurveConverted(ctx); }
DECOMP_FUNC(00104F70) { decomp::Spec_ParabolicPeak(ctx); }
DECOMP_FUNC(00104FF0) { decomp::FastLog2(ctx); }
DECOMP_FUNC(00105000) { decomp::FastExp2(ctx); }
DECOMP_FUNC(00105280) { decomp::Spec_ExpandBandTable(ctx); }
DECOMP_FUNC(001052F0) { decomp::Spec_SoftClipCurve(ctx); }
DECOMP_FUNC(00105330) { decomp::Spec_FindLocalMaxima(ctx); }
DECOMP_FUNC(00105630) { decomp::Spec_QuantizeToByte(ctx); }
DECOMP_FUNC(00105680) { decomp::Spec_NormalizeSum(ctx); }
DECOMP_FUNC(00105700) { decomp::Spec_BandEnergies(ctx); }
DECOMP_FUNC(00105790) { decomp::Spec_AnalyzeFrame(ctx); }
DECOMP_FUNC(00109A40) { decomp::Mem_TouchRange(ctx); }
DECOMP_FUNC(0010C0F0) { decomp::FFT_BitReverseSwapSSE(ctx); }
DECOMP_FUNC(0010CC70) { decomp::FFT_BitReverseCopy(ctx); }
DECOMP_FUNC(00114060) { decomp::Spec_GeometricRamp(ctx); }
DECOMP_FUNC(001146F0) { decomp::Spec_PowApprox(ctx); }
DECOMP_FUNC(00114750) { decomp::Spec_FillNoise(ctx); }
DECOMP_FUNC(00114C50) { decomp::Spec_PiecewiseLog(ctx); }
DECOMP_FUNC(00117230) { decomp::Grid_LinearIndex(ctx); }
DECOMP_FUNC(001199D0) { decomp::Rand_ParkMiller(ctx); }

// ---- a3 round 1 ----
// Agent 3, round 1: small functions of 0x1E0000 and above: the XAPI and C runtime functions the game links: thin XAPI wrappers, the CRT's lock finally blocks, errno and exit helpers.
// Names are Ghidra's where it has one; the others are named from what the code does (callers, callees, globals).
//
// Written instruction for instruction from drafts of tools/decomp/draft.py (each line has the instruction it comes
// from) and reviewed against the generated listing: every register the game's code sets is set the same way, pushes
// land where the game's do, calls are made with the game's return addresses and the branches are the game's.
// Checked against the original in play where reached and with made-up cases (tools/decomp/tests/a3_r1.h, autotest.py).
namespace decomp {
namespace {
using namespace regs;
}  // namespace

// Xapi_GetCurrentThreadId (001E7904): XAPI GetCurrentThreadId: the current thread's id (+0x12C of the thread at fs:0x28)
void Xapi_GetCurrentThreadId(X86Context& c) {
    c.eax = R32(c.fs_base + 0x28u);  // 001E7904 mov eax, fs:[0x00000028]
    c.eax = R32(c.eax + 0x12Cu);  // 001E790A mov eax, [eax+0x12C]
    return Ret(c);  // 001E7910 ret
}

// Xapi_wvsprintfW (001E7917): XAPI wvsprintfW: _vswprintf of the three arguments (ret 0xC)
void Xapi_wvsprintfW(X86Context& c) {
    Push(c, R32(c.esp + 0xCu));  // 001E7917 push [esp+0x0C]
    Push(c, R32(c.esp + 0xCu));  // 001E791B push [esp+0x0C]
    Push(c, R32(c.esp + 0xCu));  // 001E791F push [esp+0x0C]
    CallAt(c, 0x001F23F9, 0x001E7928);  // 001E7923 call 0x001F23F9
    c.esp = c.esp + 0xCu;  // 001E7928 add esp, 0x0C
    return Ret(c, 0xC);  // 001E792B ret 0x0C
}

// Xapi_wsprintfW (001E792E): XAPI wsprintfW: wvsprintfW with the variable arguments
void Xapi_wsprintfW(X86Context& c) {
    c.eax = c.esp + 0xCu;  // 001E792E lea eax, [esp+0x0C]
    Push(c, c.eax);  // 001E7932 push eax
    Push(c, R32(c.esp + 0xCu));  // 001E7933 push [esp+0x0C]
    Push(c, R32(c.esp + 0xCu));  // 001E7937 push [esp+0x0C]
    CallAt(c, 0x001E7917, 0x001E7940);  // 001E793B call 0x001E7917
    return Ret(c);  // 001E7940 ret
}

// Xapi_GetLastError (001E7C84): XAPI GetLastError: the error word (+8) of the thread's TLS block (slot 0x9268B0 of fs:4)
void Xapi_GetLastError(X86Context& c) {
    c.eax = uint32_t(R8(c.fs_base + 0x24u));  // 001E7C84 movzx eax, byte ptr fs:[0x00000024]
    if ((c.eax & 0xFF) < 0x2u) {  // 001E7C8E jnb 0x001E7C96
        c.eax = R32(c.fs_base + 0x28u);  // 001E7C90 mov eax, fs:[0x00000028]
    }
    c.eax = R32(0x9268B0u);  // 001E7C96 mov eax, [0x009268B0]
    c.ecx = R32(c.fs_base + 0x4u);  // 001E7C9B mov ecx, fs:[0x00000004]
    c.eax = R32(c.ecx + c.eax * 4);  // 001E7CA2 mov eax, [ecx+eax*4]
    c.eax = R32(c.eax + 0x8u);  // 001E7CA5 mov eax, [eax+0x08]
    return Ret(c);  // 001E7CAB ret
}

// Xapi_SetLastError (001E7CAC): XAPI SetLastError: sets the error word (+8) of the thread's TLS block (slot 0x9268B0 of fs:4) (ret 4)
void Xapi_SetLastError(X86Context& c) {
    c.eax = uint32_t(R8(c.fs_base + 0x24u));  // 001E7CAC movzx eax, byte ptr fs:[0x00000024]
    if ((c.eax & 0xFF) < 0x2u) {  // 001E7CB6 jnb 0x001E7CBE
        c.eax = R32(c.fs_base + 0x28u);  // 001E7CB8 mov eax, fs:[0x00000028]
    }
    c.ecx = R32(c.fs_base + 0x4u);  // 001E7CBE mov ecx, fs:[0x00000004]
    c.eax = R32(0x9268B0u);  // 001E7CC5 mov eax, [0x009268B0]
    c.eax = R32(c.ecx + c.eax * 4);  // 001E7CCA mov eax, [ecx+eax*4]
    c.ecx = R32(c.esp + 0x4u);  // 001E7CCD mov ecx, [esp+0x04]
    W32(c.eax + 0x8u, c.ecx);  // 001E7CD1 mov [eax+0x08], ecx
    return Ret(c, 0x4);  // 001E7CD7 ret 0x04
}

// Xapi_WaitForSingleObject (001E86AB): XAPI WaitForSingleObject: WaitForSingleObjectEx, not alertable (ret 8)
void Xapi_WaitForSingleObject(X86Context& c) {
    Push(c, 0x0u);  // 001E86AB push 0x00
    Push(c, R32(c.esp + 0xCu));  // 001E86AD push [esp+0x0C]
    Push(c, R32(c.esp + 0xCu));  // 001E86B1 push [esp+0x0C]
    CallAt(c, 0x001E8615, 0x001E86BA);  // 001E86B5 call 0x001E8615
    return Ret(c, 0x8);  // 001E86BA ret 0x08
}

// Xapi_Sleep (001E86BD): XAPI Sleep: SleepEx, not alertable (ret 4)
void Xapi_Sleep(X86Context& c) {
    Push(c, 0x0u);  // 001E86BD push 0x00
    Push(c, R32(c.esp + 0x8u));  // 001E86BF push [esp+0x08]
    CallAt(c, 0x001E8659, 0x001E86C8);  // 001E86C3 call 0x001E8659
    return Ret(c, 0x4);  // 001E86C8 ret 0x04
}

// XcSHAUpdate_Thunk (001E881D): a jump to the kernel's XcSHAUpdate import (0x1E6D50)
void XcSHAUpdate_Thunk(X86Context& c) {
    return Jump(c, 0x001E6D50);  // 001E881D jmp 0x001E6D50
}

// Xapi_XCalculateSignatureUpdate (001E8A21): XAPI XCalculateSignatureUpdate: XcSHAUpdate of the data into the signature context's SHA state (+8); returns 0 (ret 0xC)
void Xapi_XCalculateSignatureUpdate(X86Context& c) {
    Push(c, R32(c.esp + 0xCu));  // 001E8A21 push [esp+0x0C]
    c.eax = R32(c.esp + 0x8u);  // 001E8A25 mov eax, [esp+0x08]
    Push(c, R32(c.esp + 0xCu));  // 001E8A29 push [esp+0x0C]
    c.eax = c.eax + 0x8u;  // 001E8A2D add eax, 0x08
    Push(c, c.eax);  // 001E8A30 push eax
    CallAt(c, 0x001E6D50, 0x001E8A36);  // 001E8A31 call 0x001E6D50
    c.eax = 0u;  // 001E8A36 xor eax, eax
    return Ret(c, 0xC);  // 001E8A38 ret 0x0C
}

// Xapi_XCalculateSignatureBegin (001E8AC7): XAPI XCalculateSignatureBegin: XCalculateSignatureBeginEx with the word +8 of the XBE certificate (pointed to by 0x10118) (ret 4)
void Xapi_XCalculateSignatureBegin(X86Context& c) {
    c.eax = R32(0x10118u);  // 001E8AC7 mov eax, [0x00010118]
    Push(c, R32(c.eax + 0x8u));  // 001E8ACC push [eax+0x08]
    Push(c, R32(c.esp + 0x8u));  // 001E8ACF push [esp+0x08]
    CallAt(c, 0x001E8A86, 0x001E8AD8);  // 001E8AD3 call 0x001E8A86
    return Ret(c, 0x4);  // 001E8AD8 ret 0x04
}

// Xapi_XMemFree (001EA1BF): XAPI XMemFree: XPhysicalFree for a block allocated physical (bit 31 of the flags), LocalFree otherwise (ret 8)
void Xapi_XMemFree(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    ua = uint32_t(R8(c.esp + 0xBu)); ub = 0x80u;
    Push(c, R32(c.esp + 0x4u));  // 001EA1C4 push [esp+0x04]
    if ((ua & ub) != 0) {  // 001EA1C8 jz 0x001EA1D1
        CallAt(c, 0x001E76BA, 0x001EA1CF);  // 001EA1CA call 0x001E76BA
        goto loc_001EA1D6;  // 001EA1CF jmp 0x001EA1D6
    }
    CallAt(c, 0x001EA27E, 0x001EA1D6);  // 001EA1D1 call 0x001EA27E
loc_001EA1D6:
    return Ret(c, 0x8);  // 001EA1D6 ret 0x08
}

// Xapi_HeapDestroy (001EA228): XAPI HeapDestroy: RtlDestroyHeap; 1 when it succeeds, else error 6 (invalid handle) and 0 (ret 4)
void Xapi_HeapDestroy(X86Context& c) {
    Push(c, R32(c.esp + 0x4u));  // 001EA228 push [esp+0x04]
    CallAt(c, 0x001EB5E4, 0x001EA231);  // 001EA22C call 0x001EB5E4
    if (c.eax == 0) {  // 001EA233 jnz 0x001EA238
        c.eax = c.eax + 1u;  // 001EA235 inc eax
        goto loc_001EA241;  // 001EA236 jmp 0x001EA241
    }
    Push(c, 0x6u);  // 001EA238 push 0x06
    CallAt(c, 0x001E7CAC, 0x001EA23F);  // 001EA23A call 0x001E7CAC
    c.eax = 0u;  // 001EA23F xor eax, eax
loc_001EA241:
    return Ret(c, 0x4);  // 001EA241 ret 0x04
}

// Xapi_HeapFree (001EA244): XAPI HeapFree: RtlFreeHeap, its byte result widened (ret 0xC)
void Xapi_HeapFree(X86Context& c) {
    Push(c, R32(c.esp + 0xCu));  // 001EA244 push [esp+0x0C]
    Push(c, R32(c.esp + 0xCu));  // 001EA248 push [esp+0x0C]
    Push(c, R32(c.esp + 0xCu));  // 001EA24C push [esp+0x0C]
    CallAt(c, 0x001ECB8E, 0x001EA255);  // 001EA250 call 0x001ECB8E
    c.eax = (c.eax & 0xFF);  // 001EA255 movzx eax, al
    return Ret(c, 0xC);  // 001EA258 ret 0x0C
}

// Xapi_LocalAlloc (001EA261): XAPI LocalAlloc: RtlAllocateHeap on the process heap (0x98F660), LMEM_ZEROINIT (0x40) becoming HEAP_ZERO_MEMORY (8) (ret 8)
void Xapi_LocalAlloc(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 001EA261 mov eax, [esp+0x04]
    Push(c, R32(c.esp + 0x8u));  // 001EA265 push [esp+0x08]
    c.eax = c.eax >> 3u;  // 001EA269 shr eax, 0x03
    c.eax = c.eax & 0x8u;  // 001EA26C and eax, 0x08
    Push(c, c.eax);  // 001EA26F push eax
    Push(c, R32(0x98F660u));  // 001EA270 push [0x0098F660]
    CallAt(c, 0x001EC413, 0x001EA27B);  // 001EA276 call 0x001EC413
    return Ret(c, 0x8);  // 001EA27B ret 0x08
}

// Xapi_XComputeContentSignatureKey (001EAC79): XAPI XComputeContentSignatureKey: XcHMAC of the four-byte content id under the title's key (0x7B302C) into the result (ret 8)
void Xapi_XComputeContentSignatureKey(X86Context& c) {
    Push(c, R32(c.esp + 0x8u));  // 001EAC79 push [esp+0x08]
    c.eax = c.esp + 0x8u;  // 001EAC7D lea eax, [esp+0x08]
    Push(c, 0x0u);  // 001EAC81 push 0x00
    Push(c, 0x0u);  // 001EAC83 push 0x00
    Push(c, 0x4u);  // 001EAC85 push 0x04
    Push(c, c.eax);  // 001EAC87 push eax
    Push(c, 0x10u);  // 001EAC88 push 0x10
    Push(c, R32(0x7B302Cu));  // 001EAC8A push [0x007B302C]
    CallAt(c, 0x001E6D2C, 0x001EAC95);  // 001EAC90 call 0x001E6D2C
    return Ret(c, 0x8);  // 001EAC95 ret 0x08
}

// Xapi_lstrlenW (001EAE5E): XAPI lstrlenW: wcslen inside an SEH frame, 0 for a null string (ret 4)
void Xapi_lstrlenW(X86Context& c) {
    Push(c, 0x8u);  // 001EAE5E push 0x08
    Push(c, 0x8273A8u);  // 001EAE60 push 0x8273A8
    CallAt(c, 0x001F1924, 0x001EAE6A);  // 001EAE65 call 0x001F1924
    if (R32(c.ebp + 0x8u) != 0x0u) {  // 001EAE6E jz 0x001EAE8E
        W32(c.ebp - 0x4u, R32(c.ebp - 0x4u) & 0x0u);  // 001EAE70 and dword ptr [ebp-0x04], 0x00
        Push(c, R32(c.ebp + 0x8u));  // 001EAE74 push [ebp+0x08]
        CallAt(c, 0x001F1343, 0x001EAE7C);  // 001EAE77 call 0x001F1343
        c.ecx = Pop(c);  // 001EAE7C pop ecx
        W32(c.ebp - 0x4u, R32(c.ebp - 0x4u) | 0xFFFFFFFFu);  // 001EAE7D or dword ptr [ebp-0x04], 0xFFFFFFFF
        goto loc_001EAE90;  // 001EAE81 jmp 0x001EAE90
    }
    c.eax = 0u;  // 001EAE8E xor eax, eax
loc_001EAE90:
    CallAt(c, 0x001F195F, 0x001EAE95);  // 001EAE90 call 0x001F195F
    return Ret(c, 0x4);  // 001EAE95 ret 0x04
}

// Xapi_QueryPerformanceFrequency (001ED6DB): XAPI QueryPerformanceFrequency: 733333333 (the CPU clock) written as 64 bits; returns 1 (ret 4)
void Xapi_QueryPerformanceFrequency(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 001ED6DB mov eax, [esp+0x04]
    W32(c.eax + 0x4u, R32(c.eax + 0x4u) & 0x0u);  // 001ED6DF and dword ptr [eax+0x04], 0x00
    W32(c.eax, 0x2BB5C755u);  // 001ED6E3 mov dword ptr [eax], 0x2BB5C755
    c.eax = 0u;  // 001ED6E9 xor eax, eax
    c.eax = c.eax + 1u;  // 001ED6EB inc eax
    return Ret(c, 0x4);  // 001ED6EC ret 0x04
}

// Xapi_XGetAVPack (001EDFDE): XAPI XGetAVPack: the word the kernel export pointer 0x7B31D4 points to
void Xapi_XGetAVPack(X86Context& c) {
    c.eax = R32(0x7B31D4u);  // 001EDFDE mov eax, [0x007B31D4]
    c.eax = R32(c.eax);  // 001EDFE3 mov eax, [eax]
    return Ret(c);  // 001EDFE5 ret
}

// Xapi_XGetSectionSize (001EE72A): XAPI XGetSectionSize: the size (+8) of a section header (ret 4)
void Xapi_XGetSectionSize(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 001EE72A mov eax, [esp+0x04]
    c.eax = R32(c.eax + 0x8u);  // 001EE72E mov eax, [eax+0x08]
    return Ret(c, 0x4);  // 001EE731 ret 0x04
}

// CRT_atoi (001EEB81): atoi: a jump to atol (0x1EEB29)
void CRT_atoi(X86Context& c) {
    return Jump(c, 0x001EEB29);  // 001EEB81 jmp 0x001EEB29
}

// CRT_onexit (001EECFE): _onexit: _onexit_lk under the exit lock (_lockexit, the finally 0x1EED30) in an SEH frame
void CRT_onexit(X86Context& c) {
    Push(c, 0xCu);  // 001EECFE push 0x0C
    Push(c, 0x8278F8u);  // 001EED00 push 0x8278F8
    CallAt(c, 0x001F1924, 0x001EED0A);  // 001EED05 call 0x001F1924
    CallAt(c, 0x001F2747, 0x001EED0F);  // 001EED0A call 0x001F2747
    W32(c.ebp - 0x4u, R32(c.ebp - 0x4u) & 0x0u);  // 001EED0F and dword ptr [ebp-0x04], 0x00
    c.edi = R32(c.ebp + 0x8u);  // 001EED13 mov edi, [ebp+0x08]
    CallAt(c, 0x001EEC56, 0x001EED1B);  // 001EED16 call 0x001EEC56
    W32(c.ebp - 0x1Cu, c.eax);  // 001EED1B mov [ebp-0x1C], eax
    W32(c.ebp - 0x4u, R32(c.ebp - 0x4u) | 0xFFFFFFFFu);  // 001EED1E or dword ptr [ebp-0x04], 0xFFFFFFFF
    CallAt(c, 0x001EED30, 0x001EED27);  // 001EED22 call 0x001EED30
    c.eax = R32(c.ebp - 0x1Cu);  // 001EED27 mov eax, [ebp-0x1C]
    CallAt(c, 0x001F195F, 0x001EED2F);  // 001EED2A call 0x001F195F
    return Ret(c);  // 001EED2F ret
}

// CRT_exception_Dtor (001EF760): std::exception's destructor: its vtable back to 0x827904, the message (+4) freed when it owns it (+8)
void CRT_exception_Dtor(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    ua = R32(c.ecx + 0x8u); ub = 0x0u;
    W32(c.ecx, 0x827904u);  // 001EF764 mov dword ptr [ecx], 0x827904
    if (ua != ub) {  // 001EF76A jz 0x001EF775
        Push(c, R32(c.ecx + 0x4u));  // 001EF76C push [ecx+0x04]
        CallAt(c, 0x001F0C69, 0x001EF774);  // 001EF76F call 0x001F0C69
        c.ecx = Pop(c);  // 001EF774 pop ecx
    }
    return Ret(c);  // 001EF775 ret
}

// CRT_exception_DeletingDtor (001EF783): std::exception's deleting destructor: the destructor, then Z_Free of the object when bit 0 of the flags is set; returns it (ret 4)
void CRT_exception_DeletingDtor(X86Context& c) {
    Push(c, c.esi);  // 001EF783 push esi
    c.esi = c.ecx;  // 001EF784 mov esi, ecx
    CallAt(c, 0x001EF760, 0x001EF78B);  // 001EF786 call 0x001EF760
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 001EF790 jz 0x001EF799
        Push(c, c.esi);  // 001EF792 push esi
        CallAt(c, 0x00011050, 0x001EF798);  // 001EF793 call 0x00011050
        c.ecx = Pop(c);  // 001EF798 pop ecx
    }
    c.eax = c.esi;  // 001EF799 mov eax, esi
    c.esi = Pop(c);  // 001EF79B pop esi
    return Ret(c, 0x4);  // 001EF79C ret 0x04
}

// CRT_type_info_Dtor_Finally (001EF7DC): the finally of type_info's destructor: _unlock of the type info lock (0xE)
void CRT_type_info_Dtor_Finally(X86Context& c) {
    Push(c, 0xEu);  // 001EF7DC push 0x0E
    CallAt(c, 0x001F3E9C, 0x001EF7E3);  // 001EF7DE call 0x001F3E9C
    c.ecx = Pop(c);  // 001EF7E3 pop ecx
    return Ret(c);  // 001EF7E4 ret
}

// CRT_type_info_DeletingDtor (001EF7E5): type_info's deleting destructor: the destructor, then Z_Free of the object when bit 0 of the flags is set; returns it (ret 4)
void CRT_type_info_DeletingDtor(X86Context& c) {
    Push(c, c.esi);  // 001EF7E5 push esi
    c.esi = c.ecx;  // 001EF7E6 mov esi, ecx
    CallAt(c, 0x001EF79F, 0x001EF7ED);  // 001EF7E8 call 0x001EF79F
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 001EF7F2 jz 0x001EF7FB
        Push(c, c.esi);  // 001EF7F4 push esi
        CallAt(c, 0x00011050, 0x001EF7FA);  // 001EF7F5 call 0x00011050
        c.ecx = Pop(c);  // 001EF7FA pop ecx
    }
    c.eax = c.esi;  // 001EF7FB mov eax, esi
    c.esi = Pop(c);  // 001EF7FD pop esi
    return Ret(c, 0x4);  // 001EF7FE ret 0x04
}

// CRT_wprintf_Finally (001EFCA8): the finally of wprintf: _unlock_file2 of stdout (index 1, esi the stream)
void CRT_wprintf_Finally(X86Context& c) {
    Push(c, c.esi);  // 001EFCA8 push esi
    Push(c, 0x1u);  // 001EFCA9 push 0x01
    CallAt(c, 0x001F1900, 0x001EFCB0);  // 001EFCAB call 0x001F1900
    c.ecx = Pop(c);  // 001EFCB0 pop ecx
    c.ecx = Pop(c);  // 001EFCB1 pop ecx
    return Ret(c);  // 001EFCB2 ret
}

// CRT_srand (001EFCB3): srand: the seed stored in the thread's data (+0x14 of _getptd)
void CRT_srand(X86Context& c) {
    CallAt(c, 0x001F3327, 0x001EFCB8);  // 001EFCB3 call 0x001F3327
    c.ecx = R32(c.esp + 0x4u);  // 001EFCB8 mov ecx, [esp+0x04]
    W32(c.eax + 0x14u, c.ecx);  // 001EFCBC mov [eax+0x14], ecx
    return Ret(c);  // 001EFCBF ret
}

// CRT_flsall_StreamFinally (001EFEC9): the inner finally of _flsall: _unlock_file2 of stream esi of the stream table (0x98F9F0)
void CRT_flsall_StreamFinally(X86Context& c) {
    c.eax = R32(0x98F9F0u);  // 001EFEC9 mov eax, [0x0098F9F0]
    Push(c, R32(c.eax + c.esi * 4));  // 001EFECE push [eax+esi*4]
    Push(c, c.esi);  // 001EFED1 push esi
    CallAt(c, 0x001F1900, 0x001EFED7);  // 001EFED2 call 0x001F1900
    c.ecx = Pop(c);  // 001EFED7 pop ecx
    c.ecx = Pop(c);  // 001EFED8 pop ecx
    return Ret(c);  // 001EFED9 ret
}

// CRT_flsall_Finally (001EFEF5): the finally of _flsall: _unlock of the stream table lock (1)
void CRT_flsall_Finally(X86Context& c) {
    Push(c, 0x1u);  // 001EFEF5 push 0x01
    CallAt(c, 0x001F3E9C, 0x001EFEFC);  // 001EFEF7 call 0x001F3E9C
    c.ecx = Pop(c);  // 001EFEFC pop ecx
    return Ret(c);  // 001EFEFD ret
}

// CRT_fflush_Finally (001EFF44): the finally of fflush: _unlock_file of its stream (the first argument of its frame)
void CRT_fflush_Finally(X86Context& c) {
    Push(c, R32(c.ebp + 0x8u));  // 001EFF44 push [ebp+0x08]
    CallAt(c, 0x001F18D1, 0x001EFF4C);  // 001EFF47 call 0x001F18D1
    c.ecx = Pop(c);  // 001EFF4C pop ecx
    return Ret(c);  // 001EFF4D ret
}

// CRT_flushall (001EFF4E): _flushall: _flsall(1)
void CRT_flushall(X86Context& c) {
    Push(c, 0x1u);  // 001EFF4E push 0x01
    CallAt(c, 0x001EFE29, 0x001EFF55);  // 001EFF50 call 0x001EFE29
    c.ecx = Pop(c);  // 001EFF55 pop ecx
    return Ret(c);  // 001EFF56 ret
}

// CRT_fsopen_Finally (001EFFA9): the finally of _fsopen: _unlock_file of the stream it got ([ebp-0x1C])
void CRT_fsopen_Finally(X86Context& c) {
    Push(c, R32(c.ebp - 0x1Cu));  // 001EFFA9 push [ebp-0x1C]
    CallAt(c, 0x001F18D1, 0x001EFFB1);  // 001EFFAC call 0x001F18D1
    c.ecx = Pop(c);  // 001EFFB1 pop ecx
    return Ret(c);  // 001EFFB2 ret
}

// CRT_fopen_Finally (001F0098): the finally of _fopen's stream search: _unlock_file of the stream ([ebp-0x20])
void CRT_fopen_Finally(X86Context& c) {
    Push(c, R32(c.ebp - 0x20u));  // 001F0098 push [ebp-0x20]
    CallAt(c, 0x001F18D1, 0x001F00A0);  // 001F009B call 0x001F18D1
    c.ecx = Pop(c);  // 001F00A0 pop ecx
    return Ret(c);  // 001F00A1 ret
}

// CRT_fread_Finally (001F01DC): the finally of fread (0x1F019A): _unlock_file of its stream (the fourth argument of its frame)
void CRT_fread_Finally(X86Context& c) {
    Push(c, R32(c.ebp + 0x14u));  // 001F01DC push [ebp+0x14]
    CallAt(c, 0x001F18D1, 0x001F01E4);  // 001F01DF call 0x001F18D1
    c.ecx = Pop(c);  // 001F01E4 pop ecx
    return Ret(c);  // 001F01E5 ret
}

// CRT_fwrite_Finally (001F04BF): the finally of the second fread-shaped function (0x1F047D, fwrite): _unlock_file of its stream (the fourth argument of its frame)
void CRT_fwrite_Finally(X86Context& c) {
    Push(c, R32(c.ebp + 0x14u));  // 001F04BF push [ebp+0x14]
    CallAt(c, 0x001F18D1, 0x001F04C7);  // 001F04C2 call 0x001F18D1
    c.ecx = Pop(c);  // 001F04C7 pop ecx
    return Ret(c);  // 001F04C8 ret
}

// CRT_ftell_Finally (001F0662): the finally of ftell: _unlock_file of its stream
void CRT_ftell_Finally(X86Context& c) {
    Push(c, R32(c.ebp + 0x8u));  // 001F0662 push [ebp+0x08]
    CallAt(c, 0x001F18D1, 0x001F066A);  // 001F0665 call 0x001F18D1
    c.ecx = Pop(c);  // 001F066A pop ecx
    return Ret(c);  // 001F066B ret
}

// CRT_fseek_Finally (001F073A): the finally of fseek: _unlock_file of its stream
void CRT_fseek_Finally(X86Context& c) {
    Push(c, R32(c.ebp + 0x8u));  // 001F073A push [ebp+0x08]
    CallAt(c, 0x001F18D1, 0x001F0742);  // 001F073D call 0x001F18D1
    c.ecx = Pop(c);  // 001F0742 pop ecx
    return Ret(c);  // 001F0743 ret
}

// CRT_fclose_Finally (001F07D9): the finally of fclose: _unlock_file of its stream (esi)
void CRT_fclose_Finally(X86Context& c) {
    Push(c, c.esi);  // 001F07D9 push esi
    CallAt(c, 0x001F18D1, 0x001F07DF);  // 001F07DA call 0x001F18D1
    c.ecx = Pop(c);  // 001F07DF pop ecx
    return Ret(c);  // 001F07E0 ret
}

// CRT_errno (001F0AC5): _errno: the address of the thread's errno (+8 of _getptd)
void CRT_errno(X86Context& c) {
    CallAt(c, 0x001F3327, 0x001F0ACA);  // 001F0AC5 call 0x001F3327
    c.eax = c.eax + 0x8u;  // 001F0ACA add eax, 0x08
    return Ret(c);  // 001F0ACD ret
}

// CRT_doserrno (001F0ACE): __doserrno: the address of the thread's DOS error (+0xC of _getptd)
void CRT_doserrno(X86Context& c) {
    CallAt(c, 0x001F3327, 0x001F0AD3);  // 001F0ACE call 0x001F3327
    c.eax = c.eax + 0xCu;  // 001F0AD3 add eax, 0x0C
    return Ret(c);  // 001F0AD6 ret
}

// CRT_fwprintf_Finally (001F0B9E): the finally of fwprintf: _unlock_file of its stream ([ebp-0x20])
void CRT_fwprintf_Finally(X86Context& c) {
    Push(c, R32(c.ebp - 0x20u));  // 001F0B9E push [ebp-0x20]
    CallAt(c, 0x001F18D1, 0x001F0BA6);  // 001F0BA1 call 0x001F18D1
    c.ecx = Pop(c);  // 001F0BA6 pop ecx
    return Ret(c);  // 001F0BA7 ret
}

// CRT_free_Finally (001F0CB8): the finally of free: _unlock of the heap lock (4)
void CRT_free_Finally(X86Context& c) {
    Push(c, 0x4u);  // 001F0CB8 push 0x04
    CallAt(c, 0x001F3E9C, 0x001F0CBF);  // 001F0CBA call 0x001F3E9C
    c.ecx = Pop(c);  // 001F0CBF pop ecx
    return Ret(c);  // 001F0CC0 ret
}

// CRT_malloc (001F0D14): malloc: _nh_malloc with the new-handler mode (0x926D10)
void CRT_malloc(X86Context& c) {
    Push(c, R32(0x926D10u));  // 001F0D14 push [0x00926D10]
    Push(c, R32(c.esp + 0x8u));  // 001F0D1A push [esp+0x08]
    CallAt(c, 0x001F0CE8, 0x001F0D23);  // 001F0D1E call 0x001F0CE8
    c.ecx = Pop(c);  // 001F0D23 pop ecx
    c.ecx = Pop(c);  // 001F0D24 pop ecx
    return Ret(c);  // 001F0D25 ret
}

// CRT_aligned_malloc (001F114F): _aligned_malloc: _aligned_offset_malloc with offset 0
void CRT_aligned_malloc(X86Context& c) {
    Push(c, 0x0u);  // 001F114F push 0x00
    Push(c, R32(c.esp + 0xCu));  // 001F1151 push [esp+0x0C]
    Push(c, R32(c.esp + 0xCu));  // 001F1155 push [esp+0x0C]
    CallAt(c, 0x001F10BF, 0x001F115E);  // 001F1159 call 0x001F10BF
    c.esp = c.esp + 0xCu;  // 001F115E add esp, 0x0C
    return Ret(c);  // 001F1161 ret
}

// CRT_SEH_epilog (001F195F): _SEH_epilog: unlinks the SEH frame ([ebp-0x10] back to fs:0), restores edi, esi, ebx and ebp and returns to the caller's caller's return address
void CRT_SEH_epilog(X86Context& c) {
    c.ecx = R32(c.ebp - 0x10u);  // 001F195F mov ecx, [ebp-0x10]
    W32(c.fs_base, c.ecx);  // 001F1962 mov fs:[0x00000000], ecx
    c.ecx = Pop(c);  // 001F1969 pop ecx
    c.edi = Pop(c);  // 001F196A pop edi
    c.esi = Pop(c);  // 001F196B pop esi
    c.ebx = Pop(c);  // 001F196C pop ebx
    c.esp = c.ebp; c.ebp = Pop(c);  // 001F196D leave
    Push(c, c.ecx);  // 001F196E push ecx
    return Ret(c);  // 001F196F ret
}

// CRT_realloc_Finally (001F1D24): the finally of realloc: _unlock of the heap lock (4)
void CRT_realloc_Finally(X86Context& c) {
    Push(c, 0x4u);  // 001F1D24 push 0x04
    CallAt(c, 0x001F3E9C, 0x001F1D2B);  // 001F1D26 call 0x001F3E9C
    c.ecx = Pop(c);  // 001F1D2B pop ecx
    return Ret(c);  // 001F1D2C ret
}

// CRT_lockexit (001F2747): _lockexit: _lock of the exit lock (8)
void CRT_lockexit(X86Context& c) {
    Push(c, 0x8u);  // 001F2747 push 0x08
    CallAt(c, 0x001F3F4E, 0x001F274E);  // 001F2749 call 0x001F3F4E
    c.ecx = Pop(c);  // 001F274E pop ecx
    return Ret(c);  // 001F274F ret
}

// CRT_doexit_Finally (001F280F): the finally of _doexit: _unlock of the exit lock (8) when its second argument is not esi
void CRT_doexit_Finally(X86Context& c) {
    if (R32(c.ebp + 0xCu) != c.esi) {  // 001F2812 jz 0x001F281C
        Push(c, 0x8u);  // 001F2814 push 0x08
        CallAt(c, 0x001F3E9C, 0x001F281B);  // 001F2816 call 0x001F3E9C
        c.ecx = Pop(c);  // 001F281B pop ecx
    }
    return Ret(c);  // 001F281C ret
}

// CRT_cexit (001F281D): _cexit: _doexit(0, 0)
void CRT_cexit(X86Context& c) {
    Push(c, 0x0u);  // 001F281D push 0x00
    Push(c, 0x0u);  // 001F281F push 0x00
    CallAt(c, 0x001F2759, 0x001F2826);  // 001F2821 call 0x001F2759
    c.ecx = Pop(c);  // 001F2826 pop ecx
    c.ecx = Pop(c);  // 001F2827 pop ecx
    return Ret(c);  // 001F2828 ret
}

// CRT_c_exit (001F2829): _c_exit: _doexit(1, 0)
void CRT_c_exit(X86Context& c) {
    Push(c, 0x0u);  // 001F2829 push 0x00
    Push(c, 0x1u);  // 001F282B push 0x01
    CallAt(c, 0x001F2759, 0x001F2832);  // 001F282D call 0x001F2759
    c.ecx = Pop(c);  // 001F2832 pop ecx
    c.ecx = Pop(c);  // 001F2833 pop ecx
    return Ret(c);  // 001F2834 ret
}

// CRT_msize_Finally (001F32FD): the finally of _msize: _unlock of the heap lock (4)
void CRT_msize_Finally(X86Context& c) {
    Push(c, 0x4u);  // 001F32FD push 0x04
    CallAt(c, 0x001F3E9C, 0x001F3304);  // 001F32FF call 0x001F3E9C
    c.ecx = Pop(c);  // 001F3304 pop ecx
    return Ret(c);  // 001F3305 ret
}

// CRT_set_errno_from_matherr (001F3A69): _set_errno_from_matherr: errno EDOM (0x21) for a domain error (1), ERANGE (0x22) for an overflow or underflow (2, 3)
void CRT_set_errno_from_matherr(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 001F3A69 mov eax, [esp+0x04]
    if (c.eax != 0x1u) {  // 001F3A70 jz 0x001F3A85
        if (int32_t(c.eax) <= int32_t(0x1u)) goto loc_001F3A90;  // 001F3A72 jle 0x001F3A90
        if (int32_t(c.eax) > int32_t(0x3u)) goto loc_001F3A90;  // 001F3A77 jnle 0x001F3A90
        CallAt(c, 0x001F0AC5, 0x001F3A7E);  // 001F3A79 call 0x001F0AC5
        W32(c.eax, 0x22u);  // 001F3A7E mov dword ptr [eax], 0x22
        return Ret(c);  // 001F3A84 ret
    }
    CallAt(c, 0x001F0AC5, 0x001F3A8A);  // 001F3A85 call 0x001F0AC5
    W32(c.eax, 0x21u);  // 001F3A8A mov dword ptr [eax], 0x21
loc_001F3A90:
    return Ret(c);  // 001F3A90 ret
}

// CRT_frnd (001F3C4F): _frnd: the double argument rounded to an integer (frndint) in st0
void CRT_frnd(X86Context& c) {
    Push(c, c.ecx);  // 001F3C4F push ecx
    Push(c, c.ecx);  // 001F3C50 push ecx
    { uint32_t ea = (uint32_t)(c.esp + 0xCu); x87_push(c, kernel::G<double>(ea)); }  // 001F3C51 fld [esp+0x0C]
    { ST(c, 0) = x87_round(c, ST(c, 0)); }  // 001F3C55 frndint
    { uint32_t ea = (uint32_t)(c.esp); kernel::G<double>(ea) = ST(c, 0); x87_pop(c); }  // 001F3C57 fstp [esp]
    { uint32_t ea = (uint32_t)(c.esp); x87_push(c, kernel::G<double>(ea)); }  // 001F3C5A fld [esp]
    c.ecx = Pop(c);  // 001F3C5D pop ecx
    c.ecx = Pop(c);  // 001F3C5E pop ecx
    return Ret(c);  // 001F3C5F ret
}

// CRT_statfp (001F3D99): _statfp: the x87 status word, sign-extended
void CRT_statfp(X86Context& c) {
    Push(c, c.ecx);  // 001F3D99 push ecx
    { uint32_t ea = (uint32_t)(c.esp); kernel::G<uint16_t>(ea) = x87_status(c); }  // 001F3D9B fnstsw word ptr [esp]
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.esp)))));  // 001F3D9E movsx eax, word ptr [esp]
    c.ecx = Pop(c);  // 001F3DA2 pop ecx
    return Ret(c);  // 001F3DA3 ret
}

// CRT_mtinitlocknum_Finally (001F3F45): the finally of _mtinitlocknum: _unlock of the lock table lock (0xA)
void CRT_mtinitlocknum_Finally(X86Context& c) {
    Push(c, 0xAu);  // 001F3F45 push 0x0A
    CallAt(c, 0x001F3E9C, 0x001F3F4C);  // 001F3F47 call 0x001F3E9C
    c.ecx = Pop(c);  // 001F3F4C pop ecx
    return Ret(c);  // 001F3F4D ret
}

// CRT_write_Finally (001F4240): the finally of _write: _unlock_fhandle of its handle (ebx)
void CRT_write_Finally(X86Context& c) {
    Push(c, c.ebx);  // 001F4240 push ebx
    CallAt(c, 0x001F8ECF, 0x001F4246);  // 001F4241 call 0x001F8ECF
    c.ecx = Pop(c);  // 001F4246 pop ecx
    return Ret(c);  // 001F4247 ret
}

// CRT_commit_Finally (001F4302): the finally of _commit: _unlock_fhandle of its handle (ebx)
void CRT_commit_Finally(X86Context& c) {
    Push(c, c.ebx);  // 001F4302 push ebx
    CallAt(c, 0x001F8ECF, 0x001F4308);  // 001F4303 call 0x001F8ECF
    c.ecx = Pop(c);  // 001F4308 pop ecx
    return Ret(c);  // 001F4309 ret
}

// CRT_getstream_Finally (001F459F): the finally of _getstream: _unlock of the stream table lock (1)
void CRT_getstream_Finally(X86Context& c) {
    Push(c, 0x1u);  // 001F459F push 0x01
    CallAt(c, 0x001F3E9C, 0x001F45A6);  // 001F45A1 call 0x001F3E9C
    c.ecx = Pop(c);  // 001F45A6 pop ecx
    return Ret(c);  // 001F45A7 ret
}

// CRT_read_Finally (001F4912): the finally of _read: _unlock_fhandle of its handle (ebx)
void CRT_read_Finally(X86Context& c) {
    Push(c, c.ebx);  // 001F4912 push ebx
    CallAt(c, 0x001F8ECF, 0x001F4918);  // 001F4913 call 0x001F8ECF
    c.ecx = Pop(c);  // 001F4918 pop ecx
    return Ret(c);  // 001F4919 ret
}

// CRT_tzset_Finally (001F4D90): the finally of __tzset: _unlock of the time lock (6)
void CRT_tzset_Finally(X86Context& c) {
    Push(c, 0x6u);  // 001F4D90 push 0x06
    CallAt(c, 0x001F3E9C, 0x001F4D97);  // 001F4D92 call 0x001F3E9C
    c.ecx = Pop(c);  // 001F4D97 pop ecx
    return Ret(c);  // 001F4D98 ret
}

// CRT_isindst_Finally (001F4DCE): the finally of _isindst: _unlock of the time lock (6)
void CRT_isindst_Finally(X86Context& c) {
    Push(c, 0x6u);  // 001F4DCE push 0x06
    CallAt(c, 0x001F3E9C, 0x001F4DD5);  // 001F4DD0 call 0x001F3E9C
    c.ecx = Pop(c);  // 001F4DD5 pop ecx
    return Ret(c);  // 001F4DD6 ret
}

// CRT_lseek_Finally (001F503C): the finally of _lseek: _unlock_fhandle of its handle (ebx)
void CRT_lseek_Finally(X86Context& c) {
    Push(c, c.ebx);  // 001F503C push ebx
    CallAt(c, 0x001F8ECF, 0x001F5042);  // 001F503D call 0x001F8ECF
    c.ecx = Pop(c);  // 001F5042 pop ecx
    return Ret(c);  // 001F5043 ret
}

// CRT_close_Finally (001F5158): the finally of _close: _unlock_fhandle of its handle (ebx)
void CRT_close_Finally(X86Context& c) {
    Push(c, c.ebx);  // 001F5158 push ebx
    CallAt(c, 0x001F8ECF, 0x001F515E);  // 001F5159 call 0x001F8ECF
    c.ecx = Pop(c);  // 001F515E pop ecx
    return Ret(c);  // 001F515F ret
}

// CRT_inc (001F51AE): _inc (input of the scanf family): the next byte of the stream edx, or _filbuf when its buffer is empty
void CRT_inc(X86Context& c) {
    W32(c.edx + 0x4u, R32(c.edx + 0x4u) - 1u);  // 001F51AE dec [edx+0x04]
    if (int32_t(R32(c.edx + 0x4u)) >= 0) {  // 001F51B1 js 0x001F51BC
        c.ecx = R32(c.edx);  // 001F51B3 mov ecx, [edx]
        c.eax = uint32_t(R8(c.ecx));  // 001F51B5 movzx eax, byte ptr [ecx]
        c.ecx = c.ecx + 1u;  // 001F51B8 inc ecx
        W32(c.edx, c.ecx);  // 001F51B9 mov [edx], ecx
        return Ret(c);  // 001F51BB ret
    }
    Push(c, c.edx);  // 001F51BC push edx
    CallAt(c, 0x001F45D3, 0x001F51C2);  // 001F51BD call 0x001F45D3
    c.ecx = Pop(c);  // 001F51C2 pop ecx
    return Ret(c);  // 001F51C3 ret
}

// CRT_fcloseall_Finally (001F7394): the finally of _fcloseall: _unlock of the stream table lock (1)
void CRT_fcloseall_Finally(X86Context& c) {
    Push(c, 0x1u);  // 001F7394 push 0x01
    CallAt(c, 0x001F3E9C, 0x001F739B);  // 001F7396 call 0x001F3E9C
    c.ecx = Pop(c);  // 001F739B pop ecx
    return Ret(c);  // 001F739C ret
}

// CRT_FrameUnwindToState_Finally (001F7697): the finally of __FrameUnwindToState: the thread's processing-throw count (+0x80 of _getptd) taken down by one when above 0
void CRT_FrameUnwindToState_Finally(X86Context& c) {
    CallAt(c, 0x001F3327, 0x001F769C);  // 001F7697 call 0x001F3327
    if (int32_t(R32(c.eax + 0x80u)) > int32_t(0x0u)) {  // 001F76A3 jle 0x001F76B1
        CallAt(c, 0x001F3327, 0x001F76AA);  // 001F76A5 call 0x001F3327
        c.eax = c.eax + 0x80u;  // 001F76AA add eax, 0x80
        W32(c.eax, R32(c.eax) - 1u);  // 001F76AF dec [eax]
    }
    return Ret(c);  // 001F76B1 ret
}

// CRT_CxxRestoreUnhandledExceptionFilter (001F7EF4): __CxxRestoreUnhandledExceptionFilter: SetUnhandledExceptionFilter of the saved filter (0x926D34)
void CRT_CxxRestoreUnhandledExceptionFilter(X86Context& c) {
    Push(c, R32(0x926D34u));  // 001F7EF4 push [0x00926D34]
    CallAt(c, 0x001E7767, 0x001F7EFF);  // 001F7EFA call 0x001E7767
    return Ret(c);  // 001F7EFF ret
}

// CRT_rt_probe_read4 (001F7F00): __rt_probe_read4: reads the word at the argument inside an SEH frame; returns 1 (ret 4)
void CRT_rt_probe_read4(X86Context& c) {
    Push(c, 0xCu);  // 001F7F00 push 0x0C
    Push(c, 0x8282B8u);  // 001F7F02 push 0x8282B8
    CallAt(c, 0x001F1924, 0x001F7F0C);  // 001F7F07 call 0x001F1924
    W32(c.ebp - 0x4u, R32(c.ebp - 0x4u) & 0x0u);  // 001F7F0C and dword ptr [ebp-0x04], 0x00
    c.eax = R32(c.ebp + 0x8u);  // 001F7F10 mov eax, [ebp+0x08]
    c.eax = R32(c.eax);  // 001F7F13 mov eax, [eax]
    c.eax = 0u;  // 001F7F15 xor eax, eax
    c.eax = c.eax + 1u;  // 001F7F17 inc eax
    W32(c.ebp - 0x1Cu, c.eax);  // 001F7F18 mov [ebp-0x1C], eax
    goto loc_001F7F36;  // 001F7F1B jmp 0x001F7F36
loc_001F7F36:
    W32(c.ebp - 0x4u, R32(c.ebp - 0x4u) | 0xFFFFFFFFu);  // 001F7F36 or dword ptr [ebp-0x04], 0xFFFFFFFF
    CallAt(c, 0x001F195F, 0x001F7F3F);  // 001F7F3A call 0x001F195F
    return Ret(c, 0x4);  // 001F7F3F ret 0x04
}

// CRT_isatty (001F8128): _isatty: the FDEV bit (0x40) of the handle's flags (+4 of its ioinfo, 0x98F8E0 table), 0 for a handle past the count (0x98F8C4)
void CRT_isatty(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 001F8128 mov eax, [esp+0x04]
    if (c.eax >= R32(0x98F8C4u)) {  // 001F8132 jb 0x001F8137
        c.eax = 0u;  // 001F8134 xor eax, eax
        return Ret(c);  // 001F8136 ret
    }
    c.ecx = c.eax;  // 001F8137 mov ecx, eax
    c.eax = c.eax & 0x1Fu;  // 001F8139 and eax, 0x1F
    c.ecx = uint32_t(int32_t(c.ecx) >> 5u);  // 001F813C sar ecx, 0x05
    c.ecx = R32(c.ecx * 4 + 0x98F8E0u);  // 001F813F mov ecx, [ecx*4+0x98F8E0]
    c.eax = c.eax + c.eax * 4;  // 001F8146 lea eax, [eax+eax*4]
    c.eax = uint32_t(int32_t(int8_t(uint32_t(R8(c.ecx + c.eax * 8 + 0x4u)))));  // 001F8149 movsx eax, byte ptr [ecx+eax*8+0x04]
    c.eax = c.eax & 0x40u;  // 001F814E and eax, 0x40
    return Ret(c);  // 001F8151 ret
}

// CRT_setmbcp_Finally (001F83CF): the finally of _setmbcp: _unlock of the multibyte code page lock (0xD)
void CRT_setmbcp_Finally(X86Context& c) {
    Push(c, 0xDu);  // 001F83CF push 0x0D
    CallAt(c, 0x001F3E9C, 0x001F83D6);  // 001F83D1 call 0x001F3E9C
    c.ecx = Pop(c);  // 001F83D6 pop ecx
    return Ret(c);  // 001F83D7 ret
}

// CRT_lock_fhandle_Finally (001F8EC6): the finally of _lock_fhandle: _unlock of the lock table lock (0xA)
void CRT_lock_fhandle_Finally(X86Context& c) {
    Push(c, 0xAu);  // 001F8EC6 push 0x0A
    CallAt(c, 0x001F3E9C, 0x001F8ECD);  // 001F8EC8 call 0x001F3E9C
    c.ecx = Pop(c);  // 001F8ECD pop ecx
    return Ret(c);  // 001F8ECE ret
}

// CRT_alloc_osfhnd_LocktabFinally (001F8FCA): a finally of _alloc_osfhnd: _unlock of the lock table lock (0xA)
void CRT_alloc_osfhnd_LocktabFinally(X86Context& c) {
    Push(c, 0xAu);  // 001F8FCA push 0x0A
    CallAt(c, 0x001F3E9C, 0x001F8FD1);  // 001F8FCC call 0x001F3E9C
    c.ecx = Pop(c);  // 001F8FD1 pop ecx
    return Ret(c);  // 001F8FD2 ret
}

// CRT_alloc_osfhnd_Finally (001F9064): the finally of _alloc_osfhnd: _unlock of the handle table lock (0xB)
void CRT_alloc_osfhnd_Finally(X86Context& c) {
    Push(c, 0xBu);  // 001F9064 push 0x0B
    CallAt(c, 0x001F3E9C, 0x001F906B);  // 001F9066 call 0x001F3E9C
    c.ecx = Pop(c);  // 001F906B pop ecx
    return Ret(c);  // 001F906C ret
}

// CRT_sopen_Finally (001F9348): the finally of _sopen: _unlock_fhandle of its handle ([ebp-0x20]) when one was locked ([ebp-0x1C])
void CRT_sopen_Finally(X86Context& c) {
    if (R32(c.ebp - 0x1Cu) != 0x0u) {  // 001F934C jz 0x001F9357
        Push(c, R32(c.ebp - 0x20u));  // 001F934E push [ebp-0x20]
        CallAt(c, 0x001F8ECF, 0x001F9356);  // 001F9351 call 0x001F8ECF
        c.ecx = Pop(c);  // 001F9356 pop ecx
    }
    return Ret(c);  // 001F9357 ret
}

// CRT_fptrap (001F965E): _fptrap: _amsg_exit(_RT_FLOAT, 2)
void CRT_fptrap(X86Context& c) {
    Push(c, 0x2u);  // 001F965E push 0x02
    CallAt(c, 0x001F3537, 0x001F9665);  // 001F9660 call 0x001F3537
    c.ecx = Pop(c);  // 001F9665 pop ecx
    return Ret(c);  // 001F9666 ret
}

// Xapi_IsBadCodePtr (001FA3A4): XAPI IsBadCodePtr: IsBadReadPtr of one byte (ret 4)
void Xapi_IsBadCodePtr(X86Context& c) {
    Push(c, 0x1u);  // 001FA3A4 push 0x01
    Push(c, R32(c.esp + 0x8u));  // 001FA3A6 push [esp+0x08]
    CallAt(c, 0x001FA2D6, 0x001FA3AF);  // 001FA3AA call 0x001FA2D6
    return Ret(c, 0x4);  // 001FA3AF ret 0x04
}
}  // namespace decomp

DECOMP_FUNC(001E7904) { decomp::Xapi_GetCurrentThreadId(ctx); }
DECOMP_FUNC(001E7917) { decomp::Xapi_wvsprintfW(ctx); }
DECOMP_FUNC(001E792E) { decomp::Xapi_wsprintfW(ctx); }
DECOMP_FUNC(001E7C84) { decomp::Xapi_GetLastError(ctx); }
DECOMP_FUNC(001E7CAC) { decomp::Xapi_SetLastError(ctx); }
DECOMP_FUNC(001E86AB) { decomp::Xapi_WaitForSingleObject(ctx); }
DECOMP_FUNC(001E86BD) { decomp::Xapi_Sleep(ctx); }
DECOMP_FUNC(001E881D) { decomp::XcSHAUpdate_Thunk(ctx); }
DECOMP_FUNC(001E8A21) { decomp::Xapi_XCalculateSignatureUpdate(ctx); }
DECOMP_FUNC(001E8AC7) { decomp::Xapi_XCalculateSignatureBegin(ctx); }
DECOMP_FUNC(001EA1BF) { decomp::Xapi_XMemFree(ctx); }
DECOMP_FUNC(001EA228) { decomp::Xapi_HeapDestroy(ctx); }
DECOMP_FUNC(001EA244) { decomp::Xapi_HeapFree(ctx); }
DECOMP_FUNC(001EA261) { decomp::Xapi_LocalAlloc(ctx); }
DECOMP_FUNC(001EAC79) { decomp::Xapi_XComputeContentSignatureKey(ctx); }
DECOMP_FUNC(001EAE5E) { decomp::Xapi_lstrlenW(ctx); }
DECOMP_FUNC(001ED6DB) { decomp::Xapi_QueryPerformanceFrequency(ctx); }
DECOMP_FUNC(001EDFDE) { decomp::Xapi_XGetAVPack(ctx); }
DECOMP_FUNC(001EE72A) { decomp::Xapi_XGetSectionSize(ctx); }
DECOMP_FUNC(001EEB81) { decomp::CRT_atoi(ctx); }
DECOMP_FUNC(001EECFE) { decomp::CRT_onexit(ctx); }
DECOMP_FUNC(001EF760) { decomp::CRT_exception_Dtor(ctx); }
DECOMP_FUNC(001EF783) { decomp::CRT_exception_DeletingDtor(ctx); }
DECOMP_FUNC(001EF7DC) { decomp::CRT_type_info_Dtor_Finally(ctx); }
DECOMP_FUNC(001EF7E5) { decomp::CRT_type_info_DeletingDtor(ctx); }
DECOMP_FUNC(001EFCA8) { decomp::CRT_wprintf_Finally(ctx); }
DECOMP_FUNC(001EFCB3) { decomp::CRT_srand(ctx); }
DECOMP_FUNC(001EFEC9) { decomp::CRT_flsall_StreamFinally(ctx); }
DECOMP_FUNC(001EFEF5) { decomp::CRT_flsall_Finally(ctx); }
DECOMP_FUNC(001EFF44) { decomp::CRT_fflush_Finally(ctx); }
DECOMP_FUNC(001EFF4E) { decomp::CRT_flushall(ctx); }
DECOMP_FUNC(001EFFA9) { decomp::CRT_fsopen_Finally(ctx); }
DECOMP_FUNC(001F0098) { decomp::CRT_fopen_Finally(ctx); }
DECOMP_FUNC(001F01DC) { decomp::CRT_fread_Finally(ctx); }
DECOMP_FUNC(001F04BF) { decomp::CRT_fwrite_Finally(ctx); }
DECOMP_FUNC(001F0662) { decomp::CRT_ftell_Finally(ctx); }
DECOMP_FUNC(001F073A) { decomp::CRT_fseek_Finally(ctx); }
DECOMP_FUNC(001F07D9) { decomp::CRT_fclose_Finally(ctx); }
DECOMP_FUNC(001F0AC5) { decomp::CRT_errno(ctx); }
DECOMP_FUNC(001F0ACE) { decomp::CRT_doserrno(ctx); }
DECOMP_FUNC(001F0B9E) { decomp::CRT_fwprintf_Finally(ctx); }
DECOMP_FUNC(001F0CB8) { decomp::CRT_free_Finally(ctx); }
DECOMP_FUNC(001F0D14) { decomp::CRT_malloc(ctx); }
DECOMP_FUNC(001F114F) { decomp::CRT_aligned_malloc(ctx); }
DECOMP_FUNC(001F195F) { decomp::CRT_SEH_epilog(ctx); }
DECOMP_FUNC(001F1D24) { decomp::CRT_realloc_Finally(ctx); }
DECOMP_FUNC(001F2747) { decomp::CRT_lockexit(ctx); }
DECOMP_FUNC(001F280F) { decomp::CRT_doexit_Finally(ctx); }
DECOMP_FUNC(001F281D) { decomp::CRT_cexit(ctx); }
DECOMP_FUNC(001F2829) { decomp::CRT_c_exit(ctx); }
DECOMP_FUNC(001F32FD) { decomp::CRT_msize_Finally(ctx); }
DECOMP_FUNC(001F3A69) { decomp::CRT_set_errno_from_matherr(ctx); }
DECOMP_FUNC(001F3C4F) { decomp::CRT_frnd(ctx); }
DECOMP_FUNC(001F3D99) { decomp::CRT_statfp(ctx); }
DECOMP_FUNC(001F3F45) { decomp::CRT_mtinitlocknum_Finally(ctx); }
DECOMP_FUNC(001F4240) { decomp::CRT_write_Finally(ctx); }
DECOMP_FUNC(001F4302) { decomp::CRT_commit_Finally(ctx); }
DECOMP_FUNC(001F459F) { decomp::CRT_getstream_Finally(ctx); }
DECOMP_FUNC(001F4912) { decomp::CRT_read_Finally(ctx); }
DECOMP_FUNC(001F4D90) { decomp::CRT_tzset_Finally(ctx); }
DECOMP_FUNC(001F4DCE) { decomp::CRT_isindst_Finally(ctx); }
DECOMP_FUNC(001F503C) { decomp::CRT_lseek_Finally(ctx); }
DECOMP_FUNC(001F5158) { decomp::CRT_close_Finally(ctx); }
DECOMP_FUNC(001F51AE) { decomp::CRT_inc(ctx); }
DECOMP_FUNC(001F7394) { decomp::CRT_fcloseall_Finally(ctx); }
DECOMP_FUNC(001F7697) { decomp::CRT_FrameUnwindToState_Finally(ctx); }
DECOMP_FUNC(001F7EF4) { decomp::CRT_CxxRestoreUnhandledExceptionFilter(ctx); }
DECOMP_FUNC(001F7F00) { decomp::CRT_rt_probe_read4(ctx); }
DECOMP_FUNC(001F8128) { decomp::CRT_isatty(ctx); }
DECOMP_FUNC(001F83CF) { decomp::CRT_setmbcp_Finally(ctx); }
DECOMP_FUNC(001F8EC6) { decomp::CRT_lock_fhandle_Finally(ctx); }
DECOMP_FUNC(001F8FCA) { decomp::CRT_alloc_osfhnd_LocktabFinally(ctx); }
DECOMP_FUNC(001F9064) { decomp::CRT_alloc_osfhnd_Finally(ctx); }
DECOMP_FUNC(001F9348) { decomp::CRT_sopen_Finally(ctx); }
DECOMP_FUNC(001F965E) { decomp::CRT_fptrap(ctx); }
DECOMP_FUNC(001FA3A4) { decomp::Xapi_IsBadCodePtr(ctx); }
