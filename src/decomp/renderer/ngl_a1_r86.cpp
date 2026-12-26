// renderer / ngl, agent 1 round 86: the frame clock (the vertical blank and frame end callbacks, the wait for the swap
// interval, the time left in the frame) and the frame's begin, all reading the time stamp counter, drafted by tools/decomp/draft.py and reviewed line by line against the
// game's listing (each line keeps the instruction it comes from): the same registers, pushes and return addresses as the
// game.
#include "decomp/fpu.h"
#include "decomp/decomp.h"
#include "decomp/regs.h"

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

// nglGetFrameTimeLeft (0005E690): () -> st0, ms: the last swap's time stamp (0x902884, times 0x83ED64: ms per tick) plus the swap interval (0x8A2CB0) in vertical blanks of 16.67 ms, or 20 ms on PAL (nglIsPal 0x64560), minus the time stamp now: the time left until the next swap is due
void nglGetFrameTimeLeft(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x902884u);  // 0005E690 mov eax, [0x00902884]
    { uint32_t ea = (uint32_t)(0x902884u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 0005E695 fild [0x00902884]
    c.esp = c.esp - 0xCu;  // 0005E69B sub esp, 0x0C
    if (int32_t(c.eax) < 0) {  // 0005E6A0 jnl 0x0005E6A8
        { uint32_t ea = (uint32_t)(0x83EB2Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0005E6A2 fadd [0x0083EB2C]
    }
    { uint32_t ea = (uint32_t)(0x83ED64u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0005E6A8 fmul [0x0083ED64]
    FstpF(c, c.esp + 0x4u);  // 0005E6AE fstp [esp+0x04]
    CallAt(c, 0x00064560, 0x0005E6B7);  // 0005E6B2 call 0x00064560
    ua = (c.eax & 0xFF);
    LoadSS(c, 0, R32(0x83EB5Cu));  // 0005E6B9 movss xmm0, dword ptr [0x0083EB5C]
    if (ua == 0) {  // 0005E6C1 jnz 0x0005E6CB
        LoadSS(c, 0, R32(0x7BC670u));  // 0005E6C3 movss xmm0, dword ptr [0x007BC670]
    }
    c.ecx = R32(0x8A2CB0u);  // 0005E6CB mov ecx, [0x008A2CB0]
    { uint32_t ea = (uint32_t)(0x8A2CB0u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 0005E6D1 fild [0x008A2CB0]
    ua = c.ecx;
    W32(c.esp, c.xmm[0].u[0]);  // 0005E6D9 movss [esp], xmm0
    if (int32_t(ua) < 0) {  // 0005E6DE jnl 0x0005E6E6
        { uint32_t ea = (uint32_t)(0x83EB2Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0005E6E0 fadd [0x0083EB2C]
    }
    { uint32_t ea = (uint32_t)(c.esp); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0005E6E6 fmul [esp]
    { uint32_t ea = (uint32_t)(c.esp + 0x4u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0005E6E9 fadd [esp+0x04]
    FstpF(c, c.esp + 0x8u);  // 0005E6ED fstp [esp+0x08]
    { uint64_t t = x86_rdtsc(); c.eax = (uint32_t)t; c.edx = (uint32_t)(t >> 32); }  // 0005E6F1 rdtsc
    W32(c.esp, c.eax);  // 0005E6F3 mov [esp], eax
    W32(c.esp + 0x4u, c.edx);  // 0005E6F6 mov [esp+0x04], edx
    c.ecx = R32(c.esp);  // 0005E6FA mov ecx, [esp]
    c.edx = R32(c.esp + 0x4u);  // 0005E6FD mov edx, [esp+0x04]
    c.eax = 0u;  // 0005E701 xor eax, eax
    c.eax = c.eax | c.ecx;  // 0005E703 or eax, ecx
    ua = c.eax;
    W32(c.esp + 0x4u, c.eax);  // 0005E707 mov [esp+0x04], eax
    { uint32_t ea = (uint32_t)(c.esp + 0x4u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 0005E70B fild [esp+0x04]
    if (int32_t(ua) < 0) {  // 0005E70F jnl 0x0005E717
        { uint32_t ea = (uint32_t)(0x83EB2Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0005E711 fadd [0x0083EB2C]
    }
    { uint32_t ea = (uint32_t)(0x83ED64u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0005E717 fmul [0x0083ED64]
    { uint32_t ea = (uint32_t)(c.esp + 0x8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87SubR(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0005E71D fsubr [esp+0x08]
    c.esp = c.esp + 0xCu;  // 0005E721 add esp, 0x0C
    return Ret(c);  // 0005E724 ret
}

// nglMarkSwap (00064330): a swap noted: the last swap's time stamp (0x902884) moved to 0x902888 and the time stamp now taken in its place, the vertical blank count (0x9028E4) kept as the swap's (0x902880), and the swap waiting flag (0x90288C) cleared
void nglMarkSwap(X86Context& c) {
    c.eax = R32(0x902884u);  // 00064330 mov eax, [0x00902884]
    c.esp = c.esp - 0x8u;  // 00064335 sub esp, 0x08
    W32(0x902888u, c.eax);  // 00064338 mov [0x00902888], eax
    { uint64_t t = x86_rdtsc(); c.eax = (uint32_t)t; c.edx = (uint32_t)(t >> 32); }  // 0006433D rdtsc
    W32(c.esp + 0x4u, c.eax);  // 0006433F mov [esp+0x04], eax
    W32(c.esp, c.edx);  // 00064343 mov [esp], edx
    c.eax = R32(c.esp + 0x4u);  // 00064346 mov eax, [esp+0x04]
    c.ecx = R32(c.esp);  // 0006434A mov ecx, [esp]
    c.edx = 0u;  // 0006434D xor edx, edx
    c.edx = c.edx | c.eax;  // 0006434F or edx, eax
    c.eax = R32(0x9028E4u);  // 00064351 mov eax, [0x009028E4]
    W32(0x902884u, c.edx);  // 00064356 mov [0x00902884], edx
    W32(0x902880u, c.eax);  // 0006435C mov [0x00902880], eax
    W8(0x90288Cu, uint8_t(0x0u));  // 00064361 mov byte ptr [0x0090288C], 0x00
    c.esp = c.esp + 0x8u;  // 00064368 add esp, 0x08
    return Ret(c);  // 0006436B ret
}

// nglWaitFrameInterval (00064370): (jumped to by the frame end callback) with a swap interval (0x8A2CB0) and either no immediate swaps (0x902878) or fewer vertical blanks since the last swap than the interval, the swap waiting flag (0x90288C) is set for the vertical blank callback; otherwise the swap is noted now, as nglMarkSwap
void nglWaitFrameInterval(X86Context& c) {
    c.eax = R32(0x8A2CB0u);  // 00064370 mov eax, [0x008A2CB0]
    c.esp = c.esp - 0x8u;  // 00064375 sub esp, 0x08
    if (c.eax == 0) goto loc_000643A1;  // 0006437A jz 0x000643A1
    c.ecx = R32(0x902878u);  // 0006437C mov ecx, [0x00902878]
    if (c.ecx != 0) {  // 00064384 jz 0x00064396
        c.ecx = R32(0x9028E4u);  // 00064386 mov ecx, [0x009028E4]
        c.ecx = c.ecx - R32(0x902880u);  // 0006438C sub ecx, [0x00902880]
        if (c.ecx >= c.eax) goto loc_000643A1;  // 00064394 jnb 0x000643A1
    }
    W8(0x90288Cu, uint8_t(0x1u));  // 00064396 mov byte ptr [0x0090288C], 0x01
    c.esp = c.esp + 0x8u;  // 0006439D add esp, 0x08
    return Ret(c);  // 000643A0 ret
loc_000643A1:
    c.edx = R32(0x902884u);  // 000643A1 mov edx, [0x00902884]
    W32(0x902888u, c.edx);  // 000643A7 mov [0x00902888], edx
    { uint64_t t = x86_rdtsc(); c.eax = (uint32_t)t; c.edx = (uint32_t)(t >> 32); }  // 000643AD rdtsc
    W32(c.esp + 0x4u, c.eax);  // 000643AF mov [esp+0x04], eax
    W32(c.esp, c.edx);  // 000643B3 mov [esp], edx
    c.eax = R32(c.esp);  // 000643B6 mov eax, [esp]
    c.eax = R32(c.esp + 0x4u);  // 000643B9 mov eax, [esp+0x04]
    c.edx = R32(0x9028E4u);  // 000643BD mov edx, [0x009028E4]
    c.ecx = 0u;  // 000643C3 xor ecx, ecx
    c.ecx = c.ecx | c.eax;  // 000643C5 or ecx, eax
    W32(0x902884u, c.ecx);  // 000643C7 mov [0x00902884], ecx
    W32(0x902880u, c.edx);  // 000643CD mov [0x00902880], edx
    W8(0x90288Cu, uint8_t(0x0u));  // 000643D3 mov byte ptr [0x0090288C], 0x00
    c.esp = c.esp + 0x8u;  // 000643DA add esp, 0x08
    return Ret(c);  // 000643DD ret
}

// nglOnVBlank (000643E0): the vertical blank callback (set by nglInit at 0x64E68): the blank count (0x9028E4) raised, and with a swap waiting (0x90288C) and the interval (0x8A2CB0) passed since the last one, the swap noted, as nglMarkSwap
void nglOnVBlank(X86Context& c) {
    c.eax = R32(0x9028E4u);  // 000643E0 mov eax, [0x009028E4]
    c.esp = c.esp - 0x8u;  // 000643E5 sub esp, 0x08
    c.eax = c.eax + 1u;  // 000643E8 inc eax
    W32(0x9028E4u, c.eax);  // 000643E9 mov [0x009028E4], eax
    SetLow8(c.eax, uint32_t(R8(0x90288Cu)));  // 000643EE mov al, byte ptr [0x0090288C]
    if ((c.eax & 0xFF) == 0) goto loc_00064447;  // 000643F5 jz 0x00064447
    c.ecx = R32(0x9028E4u);  // 000643F7 mov ecx, [0x009028E4]
    c.edx = R32(0x902880u);  // 000643FD mov edx, [0x00902880]
    c.eax = R32(0x8A2CB0u);  // 00064403 mov eax, [0x008A2CB0]
    c.ecx = c.ecx - c.edx;  // 00064408 sub ecx, edx
    if (c.ecx < c.eax) goto loc_00064447;  // 0006440C jb 0x00064447
    c.edx = R32(0x902884u);  // 0006440E mov edx, [0x00902884]
    W32(0x902888u, c.edx);  // 00064414 mov [0x00902888], edx
    { uint64_t t = x86_rdtsc(); c.eax = (uint32_t)t; c.edx = (uint32_t)(t >> 32); }  // 0006441A rdtsc
    W32(c.esp + 0x4u, c.eax);  // 0006441C mov [esp+0x04], eax
    W32(c.esp, c.edx);  // 00064420 mov [esp], edx
    c.eax = R32(c.esp);  // 00064423 mov eax, [esp]
    c.eax = R32(c.esp + 0x4u);  // 00064426 mov eax, [esp+0x04]
    c.edx = R32(0x9028E4u);  // 0006442A mov edx, [0x009028E4]
    c.ecx = 0u;  // 00064430 xor ecx, ecx
    c.ecx = c.ecx | c.eax;  // 00064432 or ecx, eax
    W32(0x902884u, c.ecx);  // 00064434 mov [0x00902884], ecx
    W32(0x902880u, c.edx);  // 0006443A mov [0x00902880], edx
    W8(0x90288Cu, uint8_t(0x0u));  // 00064440 mov byte ptr [0x0090288C], 0x00
loc_00064447:
    c.esp = c.esp + 0x8u;  // 00064447 add esp, 0x08
    return Ret(c);  // 0006444A ret
}

// nglVBlankCallback (00064580): Ghidra's name; the callback nglEndFrame puts in the push buffer (0x64FD7), run when the graphics chip reaches the frame's end: the time stamp kept as the frame's end (0x902BA0, 64 bits), then nglWaitFrameInterval
void nglVBlankCallback(X86Context& c) {
    c.esp = c.esp - 0x8u;  // 00064580 sub esp, 0x08
    Push(c, c.esi);  // 00064583 push esi
    { uint64_t t = x86_rdtsc(); c.eax = (uint32_t)t; c.edx = (uint32_t)(t >> 32); }  // 00064584 rdtsc
    W32(c.esp + 0x8u, c.eax);  // 00064586 mov [esp+0x08], eax
    W32(c.esp + 0x4u, c.edx);  // 0006458A mov [esp+0x04], edx
    c.edx = R32(c.esp + 0x8u);  // 0006458E mov edx, [esp+0x08]
    c.ecx = R32(c.esp + 0x4u);  // 00064592 mov ecx, [esp+0x04]
    c.eax = 0u;  // 00064596 xor eax, eax
    c.esi = 0u;  // 00064598 xor esi, esi
    c.eax = c.eax | c.edx;  // 0006459A or eax, edx
    c.ecx = c.ecx | c.esi;  // 0006459C or ecx, esi
    W32(0x902BA0u, c.eax);  // 0006459E mov [0x00902BA0], eax
    W32(0x902BA4u, c.ecx);  // 000645A3 mov [0x00902BA4], ecx
    c.esi = Pop(c);  // 000645A9 pop esi
    c.esp = c.esp + 0x8u;  // 000645AA add esp, 0x08
    return Jump(c, 0x00064370);  // 000645AD jmp 0x00064370
}

// nglBeginFrame (00064690): a frame begun: the vertical blank count, the time stamp (0x902BA8, 64 bits) and two memory positions (0x9025A4, 0x903C30) noted for the frame, a new light set (nglCreateLightSet, 0x902E40), the one-frame debug switches (0x902B71..73) turned off when the last frame had them (0x902C09..0B), the switches copied for this frame (0x902B60.. to 0x902BF8..), the root scene pushed with no scene current (0x90259C, nglPushScene) and the dynamic vertex buffer 0x902938 begun by a jump (nglDynamicVB_BeginFrame)
void nglBeginFrame(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(0x9028E4u);  // 00064690 mov eax, [0x009028E4]
    c.esp = c.esp - 0x8u;  // 00064695 sub esp, 0x08
    Push(c, c.esi);  // 00064698 push esi
    W32(0x9028E8u, c.eax);  // 00064699 mov [0x009028E8], eax
    { uint64_t t = x86_rdtsc(); c.eax = (uint32_t)t; c.edx = (uint32_t)(t >> 32); }  // 0006469E rdtsc
    W32(c.esp + 0x8u, c.eax);  // 000646A0 mov [esp+0x08], eax
    W32(c.esp + 0x4u, c.edx);  // 000646A4 mov [esp+0x04], edx
    c.eax = R32(c.esp + 0x8u);  // 000646A8 mov eax, [esp+0x08]
    c.edx = R32(c.esp + 0x4u);  // 000646AC mov edx, [esp+0x04]
    c.ecx = 0u;  // 000646B0 xor ecx, ecx
    c.esi = 0u;  // 000646B2 xor esi, esi
    c.ecx = c.ecx | c.eax;  // 000646B4 or ecx, eax
    c.edx = c.edx | c.esi;  // 000646B6 or edx, esi
    W32(0x902BA8u, c.ecx);  // 000646B8 mov [0x00902BA8], ecx
    c.ecx = R32(0x9025A4u);  // 000646BE mov ecx, [0x009025A4]
    W32(0x902BACu, c.edx);  // 000646C4 mov [0x00902BAC], edx
    c.edx = R32(0x903C30u);  // 000646CA mov edx, [0x00903C30]
    W32(0x9025A8u, c.ecx);  // 000646D0 mov [0x009025A8], ecx
    W32(0x903C34u, c.edx);  // 000646D6 mov [0x00903C34], edx
    CallAt(c, 0x0006F7C0, 0x000646E1);  // 000646DC call 0x0006F7C0
    SetLow8(c.ecx, uint32_t(R8(0x902C09u)));  // 000646E1 mov cl, byte ptr [0x00902C09]
    W32(0x902E40u, c.eax);  // 000646E7 mov [0x00902E40], eax
    c.eax = 0u;  // 000646EC xor eax, eax
    ua = (c.ecx & 0xFF); ub = (c.eax & 0xFF);
    c.esi = Pop(c);  // 000646F0 pop esi
    if (ua != ub) {  // 000646F1 jz 0x000646F8
        W8(0x902B71u, uint8_t((c.eax & 0xFF)));  // 000646F3 mov byte ptr [0x00902B71], al
    }
    if (uint32_t(R8(0x902C0Au)) != (c.eax & 0xFF)) {  // 000646FE jz 0x00064705
        W8(0x902B72u, uint8_t((c.eax & 0xFF)));  // 00064700 mov byte ptr [0x00902B72], al
    }
    if (uint32_t(R8(0x902C0Bu)) != (c.eax & 0xFF)) {  // 0006470B jz 0x00064712
        W8(0x902B73u, uint8_t((c.eax & 0xFF)));  // 0006470D mov byte ptr [0x00902B73], al
    }
    c.ecx = R32(0x902B60u);  // 00064712 mov ecx, [0x00902B60]
    c.edx = R32(0x902B64u);  // 00064718 mov edx, [0x00902B64]
    W32(0x902BF8u, c.ecx);  // 0006471E mov [0x00902BF8], ecx
    c.ecx = R32(0x902B68u);  // 00064724 mov ecx, [0x00902B68]
    W32(0x902BFCu, c.edx);  // 0006472A mov [0x00902BFC], edx
    c.edx = R32(0x902B6Cu);  // 00064730 mov edx, [0x00902B6C]
    W32(0x902C00u, c.ecx);  // 00064736 mov [0x00902C00], ecx
    c.ecx = R32(0x902B70u);  // 0006473C mov ecx, [0x00902B70]
    W32(0x902C04u, c.edx);  // 00064742 mov [0x00902C04], edx
    c.edx = R32(0x902B74u);  // 00064748 mov edx, [0x00902B74]
    Push(c, c.eax);  // 0006474E push eax
    W32(0x902C08u, c.ecx);  // 0006474F mov [0x00902C08], ecx
    W32(0x902C0Cu, c.edx);  // 00064755 mov [0x00902C0C], edx
    W32(0x90259Cu, c.eax);  // 0006475B mov [0x0090259C], eax
    CallAt(c, 0x00062FC0, 0x00064765);  // 00064760 call 0x00062FC0
    CallAt(c, 0x000794A0, 0x0006476A);  // 00064765 call 0x000794A0
    c.ecx = 0x902938u;  // 0006476A mov ecx, 0x902938
    c.esp = c.esp + 0xCu;  // 0006476F add esp, 0x0C
    return Jump(c, 0x00066ED0);  // 00064772 jmp 0x00066ED0
}
}  // namespace
}  // namespace decomp

DECOMP_FUNC(0005E690) { decomp::nglGetFrameTimeLeft(ctx); }
DECOMP_FUNC(00064330) { decomp::nglMarkSwap(ctx); }
DECOMP_FUNC(00064370) { decomp::nglWaitFrameInterval(ctx); }
DECOMP_FUNC(000643E0) { decomp::nglOnVBlank(ctx); }
DECOMP_FUNC(00064580) { decomp::nglVBlankCallback(ctx); }
DECOMP_FUNC(00064690) { decomp::nglBeginFrame(ctx); }
