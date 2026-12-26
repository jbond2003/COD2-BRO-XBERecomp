// effects/fx: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

inline void ShufPs(X86Xmm& r, X86Xmm b, uint32_t k) {
    const X86Xmm a = r;
    r.u[0] = a.u[k & 3], r.u[1] = a.u[k >> 2 & 3], r.u[2] = b.u[k >> 4 & 3], r.u[3] = b.u[k >> 6 & 3];
}

inline X86Xmm& M128(uint32_t a) { return kernel::G<X86Xmm>(a); }

// FxSystem_UpdateBounds (00094AB0)
// a system's (ecx) bounds updated: 0x949e0 with a 32-byte aligned local for its result (the stack argument unused)
void FxSystem_UpdateBounds(X86Context& c) {
    Push(c, c.ebp);  // 00094AB0 push ebp
    c.ebp = c.esp;  // 00094AB1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 00094AB3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x20u;  // 00094AB6 sub esp, 0x20
    c.eax = c.esp;  // 00094AB9 lea eax, [esp]
    Push(c, c.eax);  // 00094ABC push eax
    CallAt(c, 0x000949E0, 0x00094AC2);  // 00094ABD call 0x000949E0
    c.esp = c.ebp;  // 00094AC2 mov esp, ebp
    c.ebp = Pop(c);  // 00094AC4 pop ebp
    return Ret(c, 0x4);  // 00094AC5 ret 0x04
}

// FxSystemList_UpdateBounds (00095060)
// every system in a list (ecx: count +0x1e4, systems from +4) has its bounds updated (0x949e0, ret 4), with a
// 16-byte aligned local for the result; eax the count
void FxSystemList_UpdateBounds(X86Context& c) {
    Push(c, c.ebp);  // 00095060 push ebp
    c.ebp = c.esp;  // 00095061 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 00095063 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x24u;  // 00095066 sub esp, 0x24
    Push(c, c.ebx);  // 00095069 push ebx
    Push(c, c.esi);  // 0009506A push esi
    c.ebx = c.ecx;  // 0009506B mov ebx, ecx
    c.eax = R32(c.ebx + 0x1E4u);  // 0009506D mov eax, [ebx+0x1E4]
    Push(c, c.edi);  // 00095073 push edi
    c.edi = 0u;  // 00095074 xor edi, edi
    if (int32_t(c.eax) <= 0) goto loc_0009509E;  // 00095078 jle 0x0009509E
    c.esi = c.ebx + 0x4u;  // 0009507A lea esi, [ebx+0x04]
    // 0009507D lea ecx, [ecx] (filler)
loc_00095080:
    c.ecx = R32(c.esi);  // 00095080 mov ecx, [esi]
    if (c.ecx != 0) {  // 00095084 jz 0x00095090
        c.eax = c.esp + 0x10u;  // 00095086 lea eax, [esp+0x10]
        Push(c, c.eax);  // 0009508A push eax
        CallAt(c, 0x000949E0, 0x00095090);  // 0009508B call 0x000949E0
    }
    c.eax = R32(c.ebx + 0x1E4u);  // 00095090 mov eax, [ebx+0x1E4]
    c.edi = c.edi + 1u;  // 00095096 inc edi
    c.esi = c.esi + 0x4u;  // 00095097 add esi, 0x04
    if (int32_t(c.edi) < int32_t(c.eax)) goto loc_00095080;  // 0009509C jl 0x00095080
loc_0009509E:
    c.edi = Pop(c);  // 0009509E pop edi
    c.esi = Pop(c);  // 0009509F pop esi
    c.ebx = Pop(c);  // 000950A0 pop ebx
    c.esp = c.ebp;  // 000950A1 mov esp, ebp
    c.ebp = Pop(c);  // 000950A3 pop ebp
    return Ret(c);  // 000950A4 ret
}

// FxSystemPool_Init (000951C0)
// the system pool (0x909994) made: 0x2c bytes from the allocator, its memory manager (+8) set up (0x9b6e0), `count`
// systems (0x95f20) at +0 and registered with the manager (0x9b9d0); eax what that leaves, 0 when out of memory
void FxSystemPool_Init(X86Context& c) {
    c.ecx = R32(0x8BB760u);  // 000951C0 mov ecx, [0x008BB760]
    c.eax = R32(c.ecx);  // 000951C6 mov eax, [ecx]
    Push(c, c.esi);  // 000951C8 push esi
    Push(c, 0x10u);  // 000951C9 push 0x10
    Push(c, 0x2Cu);  // 000951CB push 0x2C
    CallAt(c, R32(c.eax + 0x4u), 0x000951D0);  // 000951CD call [eax+0x04]
    c.esi = c.eax;  // 000951D0 mov esi, eax
    if (c.esi != 0) {  // 000951D4 jz 0x0009520B
        Push(c, c.ebx);  // 000951D6 push ebx
        Push(c, c.edi);  // 000951D7 push edi
        c.edi = c.esi + 0x8u;  // 000951D8 lea edi, [esi+0x08]
        Push(c, 0x0u);  // 000951DB push 0x00
        c.ecx = c.edi;  // 000951DD mov ecx, edi
        W32(0x909994u, c.esi);  // 000951DF mov [0x00909994], esi
        CallAt(c, 0x0009B6E0, 0x000951EA);  // 000951E5 call 0x0009B6E0
        c.ebx = R32(c.esp + 0x10u);  // 000951EA mov ebx, [esp+0x10]
        Push(c, 0x10u);  // 000951EE push 0x10
        Push(c, c.ebx);  // 000951F0 push ebx
        W32(c.esi + 0x4u, c.ebx);  // 000951F1 mov [esi+0x04], ebx
        CallAt(c, 0x00095F20, 0x000951F9);  // 000951F4 call 0x00095F20
        c.esp = c.esp + 0x8u;  // 000951F9 add esp, 0x08
        Push(c, c.eax);  // 000951FC push eax
        Push(c, 0x70u);  // 000951FD push 0x70
        Push(c, c.ebx);  // 000951FF push ebx
        c.ecx = c.edi;  // 00095200 mov ecx, edi
        W32(c.esi, c.eax);  // 00095202 mov [esi], eax
        CallAt(c, 0x0009B9D0, 0x00095209);  // 00095204 call 0x0009B9D0
        c.edi = Pop(c);  // 00095209 pop edi
        c.ebx = Pop(c);  // 0009520A pop ebx
    }
    c.esi = Pop(c);  // 0009520B pop esi
    return Ret(c);  // 0009520C ret
}

// FxSystemList_DestroyAll (00095300)
// every system in a list (ecx) destroyed: flagged (4 of +0x4e), destroyed (0x94ad0) and handed back to the pool's
// manager (0x909994 +8, 0x9b770), its entry and the count cleared; eax the count as last read
void FxSystemList_DestroyAll(X86Context& c) {
    Push(c, c.ebx);  // 00095300 push ebx
    Push(c, c.ebp);  // 00095301 push ebp
    c.ebp = c.ecx;  // 00095302 mov ebp, ecx
    c.eax = R32(c.ebp + 0x1E4u);  // 00095304 mov eax, [ebp+0x1E4]
    c.ebx = 0u;  // 0009530A xor ebx, ebx
    if (int32_t(c.eax) <= 0) goto loc_00095353;  // 0009530E jle 0x00095353
    Push(c, c.esi);  // 00095310 push esi
    Push(c, c.edi);  // 00095311 push edi
    c.edi = c.ebp + 0x4u;  // 00095312 lea edi, [ebp+0x04]
loc_00095315:
    c.esi = R32(c.edi);  // 00095315 mov esi, [edi]
    if (c.esi != 0) {  // 00095319 jz 0x0009533D
        SetLow16(c.eax, uint32_t(R16(c.esi + 0x4Eu)));  // 0009531B mov ax, word ptr [esi+0x4E]
        SetLow16(c.eax, (c.eax & 0xFFFF) | 0x4u);  // 0009531F or ax, 0x04
        c.ecx = c.esi;  // 00095323 mov ecx, esi
        W16(c.esi + 0x4Eu, uint16_t((c.eax & 0xFFFF)));  // 00095325 mov word ptr [esi+0x4E], ax
        CallAt(c, 0x00094AD0, 0x0009532E);  // 00095329 call 0x00094AD0
        c.ecx = R32(0x909994u);  // 0009532E mov ecx, [0x00909994]
        Push(c, c.esi);  // 00095334 push esi
        c.ecx = c.ecx + 0x8u;  // 00095335 add ecx, 0x08
        CallAt(c, 0x0009B770, 0x0009533D);  // 00095338 call 0x0009B770
    }
    W32(c.edi, 0x0u);  // 0009533D mov dword ptr [edi], 0x00
    c.eax = R32(c.ebp + 0x1E4u);  // 00095343 mov eax, [ebp+0x1E4]
    c.ebx = c.ebx + 1u;  // 00095349 inc ebx
    c.edi = c.edi + 0x4u;  // 0009534A add edi, 0x04
    if (int32_t(c.ebx) < int32_t(c.eax)) goto loc_00095315;  // 0009534F jl 0x00095315
    c.edi = Pop(c);  // 00095351 pop edi
    c.esi = Pop(c);  // 00095352 pop esi
loc_00095353:
    W32(c.ebp + 0x1E4u, 0x0u);  // 00095353 mov dword ptr [ebp+0x1E4], 0x00
    c.ebp = Pop(c);  // 0009535D pop ebp
    c.ebx = Pop(c);  // 0009535E pop ebx
    return Ret(c);  // 0009535F ret
}

// FxSystem_AllocArray (00095F20)
// `count` systems (0x70 bytes each) from the allocator (its +4, with the given alignment), each one's lists and
// counts cleared and its id (+0x64) none
void FxSystem_AllocArray(X86Context& c) {
    c.edx = R32(c.esp + 0x8u);  // 00095F20 mov edx, [esp+0x08]
    c.ecx = R32(0x8BB760u);  // 00095F24 mov ecx, [0x008BB760]
    c.eax = R32(c.ecx);  // 00095F2A mov eax, [ecx]
    Push(c, c.esi);  // 00095F2C push esi
    c.esi = R32(c.esp + 0x8u);  // 00095F2D mov esi, [esp+0x08]
    Push(c, c.edx);  // 00095F31 push edx
    c.edx = c.esi;  // 00095F32 mov edx, esi
    c.edx = uint32_t(uint32_t(c.edx) * uint32_t(0x70u));  // 00095F34 imul edx, edx, 0x70
    Push(c, c.edx);  // 00095F37 push edx
    CallAt(c, R32(c.eax + 0x4u), 0x00095F3B);  // 00095F38 call [eax+0x04]
    c.edx = 0u;  // 00095F3B xor edx, edx
    if (int32_t(c.esi) <= int32_t(c.edx)) goto loc_00095F72;  // 00095F3F jle 0x00095F72
    c.ecx = c.eax + 0x5Au;  // 00095F41 lea ecx, [eax+0x5A]
    Push(c, c.ebx);  // 00095F44 push ebx
loc_00095F45:
    c.ebx = c.ecx - 0x5Au;  // 00095F45 lea ebx, [ecx-0x5A]
    if (c.ebx != 0) {  // 00095F4A jz 0x00095F6B
        W32(c.ecx - 0x12u, c.edx);  // 00095F4C mov [ecx-0x12], edx
        W32(c.ecx - 0x6u, c.edx);  // 00095F4F mov [ecx-0x06], edx
        W16(c.ecx - 0x2u, uint16_t((c.edx & 0xFFFF)));  // 00095F52 mov word ptr [ecx-0x02], dx
        W16(c.ecx, uint16_t((c.edx & 0xFFFF)));  // 00095F56 mov word ptr [ecx], dx
        W32(c.ecx + 0x2u, c.edx);  // 00095F59 mov [ecx+0x02], edx
        W16(c.ecx + 0x6u, uint16_t((c.edx & 0xFFFF)));  // 00095F5C mov word ptr [ecx+0x06], dx
        W16(c.ecx + 0x8u, uint16_t((c.edx & 0xFFFF)));  // 00095F60 mov word ptr [ecx+0x08], dx
        W32(c.ecx + 0xAu, 0xFFFFFFFFu);  // 00095F64 mov dword ptr [ecx+0x0A], 0xFFFFFFFF
    }
    c.ecx = c.ecx + 0x70u;  // 00095F6B add ecx, 0x70
    c.esi = c.esi - 1u;  // 00095F6E dec esi
    if (c.esi != 0) goto loc_00095F45;  // 00095F6F jnz 0x00095F45
    c.ebx = Pop(c);  // 00095F71 pop ebx
loc_00095F72:
    c.esi = Pop(c);  // 00095F72 pop esi
    return Ret(c);  // 00095F73 ret
}

// FxSystemPool_Destroy (00095F80)
// the system pool (ecx) destroyed: its manager (+8) cleared (0x9ba60), every system (0x94ad0) destroyed, the array
// freed, the manager torn down (0x9bee0) and 0x909994 cleared; eax what the last call left
void FxSystemPool_Destroy(X86Context& c) {
    Push(c, c.ebx);  // 00095F80 push ebx
    Push(c, c.ebp);  // 00095F81 push ebp
    Push(c, c.esi);  // 00095F82 push esi
    c.esi = c.ecx;  // 00095F83 mov esi, ecx
    c.ebp = c.esi + 0x8u;  // 00095F85 lea ebp, [esi+0x08]
    c.ecx = c.ebp;  // 00095F88 mov ecx, ebp
    CallAt(c, 0x0009BA60, 0x00095F8F);  // 00095F8A call 0x0009BA60
    c.ebx = R32(c.esi);  // 00095F8F mov ebx, [esi]
    c.esi = R32(c.esi + 0x4u);  // 00095F91 mov esi, [esi+0x04]
    if (int32_t(c.esi) <= 0) goto loc_00095FAE;  // 00095F96 jle 0x00095FAE
    Push(c, c.edi);  // 00095F98 push edi
    c.edi = c.ebx;  // 00095F99 mov edi, ebx
    goto loc_00095FA0;  // 00095F9B jmp 0x00095FA0
loc_00095FA0:
    c.ecx = c.edi;  // 00095FA0 mov ecx, edi
    CallAt(c, 0x00094AD0, 0x00095FA7);  // 00095FA2 call 0x00094AD0
    c.edi = c.edi + 0x70u;  // 00095FA7 add edi, 0x70
    c.esi = c.esi - 1u;  // 00095FAA dec esi
    if (c.esi != 0) goto loc_00095FA0;  // 00095FAB jnz 0x00095FA0
    c.edi = Pop(c);  // 00095FAD pop edi
loc_00095FAE:
    c.ecx = R32(0x8BB760u);  // 00095FAE mov ecx, [0x008BB760]
    c.eax = R32(c.ecx);  // 00095FB4 mov eax, [ecx]
    Push(c, c.ebx);  // 00095FB6 push ebx
    CallAt(c, R32(c.eax + 0x8u), 0x00095FBA);  // 00095FB7 call [eax+0x08]
    c.ecx = c.ebp;  // 00095FBA mov ecx, ebp
    CallAt(c, 0x0009BEE0, 0x00095FC1);  // 00095FBC call 0x0009BEE0
    c.esi = Pop(c);  // 00095FC1 pop esi
    c.ebp = Pop(c);  // 00095FC2 pop ebp
    W32(0x909994u, 0x0u);  // 00095FC3 mov dword ptr [0x00909994], 0x00
    c.ebx = Pop(c);  // 00095FCD pop ebx
    return Ret(c);  // 00095FCE ret
}

// FxEmitter_AddParticle (00097810)
// FxEmitter_AddParticle: a particle (its size the emitter's stride +0x88) copied into the emitter's buffer (+0xbc) at
// its count (+0xc0) unless the buffer is missing or full (+0xa8, compared signed), as rep movsd then rep movsb; its
// point as a box (x, y, z, z twice) in the game's aligned frame (`e` the stack pointer at entry) grown by its size
// (the float at byte +0x8d of the emitter into the particle when flag 2 of +0x84 is set, else 1) by FxBox_Expand,
// taken into the emitter's bounds (+0x60, +0x70) by minps and maxps; the count and its high mark (+0xc4) and the live
// particles' count and high mark (0x00909ec0, 0x00909ec4) moved on. Returns eax as the game leaves it (the buffer, or
// the live count); ecx, edx, xmm0 and xmm1 as the game leaves them after a copy
void FxEmitter_AddParticle(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 00097810 push ebp
    c.ebp = c.esp;  // 00097811 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 00097813 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x24u;  // 00097816 sub esp, 0x24
    Push(c, c.ebx);  // 00097819 push ebx
    c.ebx = c.ecx;  // 0009781A mov ebx, ecx
    c.eax = R32(c.ebx + 0xBCu);  // 0009781C mov eax, [ebx+0xBC]
    ua = c.eax;
    Push(c, c.esi);  // 00097824 push esi
    Push(c, c.edi);  // 00097825 push edi
    if (ua == 0) goto loc_00097902;  // 00097826 jz 0x00097902
    c.edx = R32(c.ebx + 0xC0u);  // 0009782C mov edx, [ebx+0xC0]
    if (int32_t(c.edx) >= int32_t(R32(c.ebx + 0xA8u))) goto loc_00097902;  // 00097838 jnl 0x00097902
    c.ecx = R32(c.ebx + 0x88u);  // 0009783E mov ecx, [ebx+0x88]
    c.eax = R32(c.ebp + 0x8u);  // 00097844 mov eax, [ebp+0x08]
    c.edi = c.ecx;  // 00097847 mov edi, ecx
    c.edi = uint32_t(uint32_t(c.edi) * uint32_t(c.edx));  // 00097849 imul edi, edx
    c.edi = c.edi + R32(c.ebx + 0xBCu);  // 0009784C add edi, [ebx+0xBC]
    c.edx = c.ecx;  // 00097852 mov edx, ecx
    c.ecx = c.ecx >> 2u;  // 00097854 shr ecx, 0x02
    c.esi = c.eax;  // 00097857 mov esi, eax
    x86_rep_movs(c, kernel::g_base, 4);  // 00097859 rep movsd
    c.ecx = c.edx;  // 0009785B mov ecx, edx
    c.ecx = c.ecx & 0x3u;  // 0009785D and ecx, 0x03
    x86_rep_movs(c, kernel::g_base, 1);  // 00097860 rep movsb
    c.xmm[0] = M128(c.eax);  // 00097862 movups xmm0, [eax]
    ua = uint32_t(R8(c.ebx + 0x84u)); ub = 0x2u;
    c.xmm[1] = c.xmm[0];  // 0009786C movaps xmm1, xmm0
    ShufPs(c.xmm[1], c.xmm[0], 0x10u);  // 0009786F shufps xmm1, xmm0, 0x10
    ShufPs(c.xmm[1], c.xmm[0], 0xA8u);  // 00097873 shufps xmm1, xmm0, 0xA8
    M128(c.esp + 0x10u) = c.xmm[1];  // 00097877 movaps [esp+0x10], xmm1
    c.xmm[1] = c.xmm[0];  // 0009787C movaps xmm1, xmm0
    ShufPs(c.xmm[1], c.xmm[0], 0x10u);  // 0009787F shufps xmm1, xmm0, 0x10
    ShufPs(c.xmm[1], c.xmm[0], 0xA8u);  // 00097883 shufps xmm1, xmm0, 0xA8
    M128(c.esp + 0x20u) = c.xmm[1];  // 00097887 movaps [esp+0x20], xmm1
    if ((ua & ub) != 0) {  // 0009788C jz 0x0009789B
        c.ecx = uint32_t(R8(c.ebx + 0x8Du));  // 0009788E movzx ecx, byte ptr [ebx+0x8D]
        c.edx = R32(c.ecx + c.eax * 1);  // 00097895 mov edx, [ecx+eax*1]
        Push(c, c.edx);  // 00097898 push edx
        goto loc_000978A0;  // 00097899 jmp 0x000978A0
    }
    Push(c, 0x3F800000u);  // 0009789B push 0x3F800000
loc_000978A0:
    c.ecx = c.esp + 0x14u;  // 000978A0 lea ecx, [esp+0x14]
    CallAt(c, 0x00097B60, 0x000978A9);  // 000978A4 call 0x00097B60
    c.xmm[1] = M128(c.ebx + 0x60u);  // 000978A9 movaps xmm1, [ebx+0x60]
    c.xmm[0] = M128(c.esp + 0x10u);  // 000978AD movaps xmm0, [esp+0x10]
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = sse_min(a, b); } }  // 000978B2 minps xmm1, xmm0
    c.xmm[0] = M128(c.esp + 0x20u);  // 000978B5 movaps xmm0, [esp+0x20]
    M128(c.ebx + 0x60u) = c.xmm[1];  // 000978BA movups [ebx+0x60], xmm1
    c.xmm[1] = M128(c.ebx + 0x70u);  // 000978BE movaps xmm1, [ebx+0x70]
    { X86Xmm v = c.xmm[0]; for (int i = 0; i < 4; i++) { float a = c.xmm[1].f[i], b = v.f[i]; (void)a; c.xmm[1].f[i] = sse_max(a, b); } }  // 000978C2 maxps xmm1, xmm0
    M128(c.ebx + 0x70u) = c.xmm[1];  // 000978C5 movups [ebx+0x70], xmm1
    c.edx = R32(c.ebx + 0xC0u);  // 000978C9 mov edx, [ebx+0xC0]
    c.ecx = R32(c.ebx + 0xC4u);  // 000978CF mov ecx, [ebx+0xC4]
    c.edx = c.edx + 1u;  // 000978D5 inc edx
    c.eax = c.edx;  // 000978D6 mov eax, edx
    ua = c.eax; ub = c.ecx;
    W32(c.ebx + 0xC0u, c.edx);  // 000978DA mov [ebx+0xC0], edx
    if (int32_t(ua) > int32_t(ub)) {  // 000978E0 jle 0x000978E8
        W32(c.ebx + 0xC4u, c.eax);  // 000978E2 mov [ebx+0xC4], eax
    }
    c.eax = R32(0x909EC0u);  // 000978E8 mov eax, [0x00909EC0]
    c.ecx = R32(0x909EC4u);  // 000978ED mov ecx, [0x00909EC4]
    c.eax = c.eax + 1u;  // 000978F3 inc eax
    ua = c.eax; ub = c.ecx;
    W32(0x909EC0u, c.eax);  // 000978F6 mov [0x00909EC0], eax
    if (int32_t(ua) <= int32_t(ub)) goto loc_00097902;  // 000978FB jle 0x00097902
    W32(0x909EC4u, c.eax);  // 000978FD mov [0x00909EC4], eax
loc_00097902:
    c.edi = Pop(c);  // 00097902 pop edi
    c.esi = Pop(c);  // 00097903 pop esi
    c.ebx = Pop(c);  // 00097904 pop ebx
    c.esp = c.ebp;  // 00097905 mov esp, ebp
    c.ebp = Pop(c);  // 00097907 pop ebp
    return Ret(c, 0x4);  // 00097908 ret 0x04
}

// apsMemoryPool_FreeSlots_0009BEE0 (0009BEE0)
// a memory pool's (ecx) slot table (+0x1c) freed unless it is the pool's own (+0x24), the slots cleared; eax the
// table, or what the allocator left
void apsMemoryPool_FreeSlots_0009BEE0(X86Context& c) {
    Push(c, c.esi);  // 0009BEE0 push esi
    c.esi = c.ecx;  // 0009BEE1 mov esi, ecx
    c.eax = R32(c.esi + 0x1Cu);  // 0009BEE3 mov eax, [esi+0x1C]
    if (c.eax != 0) {  // 0009BEE8 jz 0x0009BF04
        c.ecx = c.esi + 0x24u;  // 0009BEEA lea ecx, [esi+0x24]
        if (c.ecx != c.eax) {  // 0009BEEF jz 0x0009BEFD
            c.ecx = R32(0x8BB760u);  // 0009BEF1 mov ecx, [0x008BB760]
            c.edx = R32(c.ecx);  // 0009BEF7 mov edx, [ecx]
            Push(c, c.eax);  // 0009BEF9 push eax
            CallAt(c, R32(c.edx + 0x8u), 0x0009BEFD);  // 0009BEFA call [edx+0x08]
        }
        W32(c.esi + 0x1Cu, 0x0u);  // 0009BEFD mov dword ptr [esi+0x1C], 0x00
    }
    W32(c.esi + 0x18u, 0x0u);  // 0009BF04 mov dword ptr [esi+0x18], 0x00
    c.esi = Pop(c);  // 0009BF0B pop esi
    return Ret(c);  // 0009BF0C ret
}

// apsPoolSet_AddPool (0009BF50)
// apsPoolSet_AddPool (ecx the pool set; the item size and count, ret 8): nothing for an empty pool (0 answered); else
// one block (16 aligned) holding the pool's header (the size times 8 plus 0xa3, rounded to 0x80) and its items
// (rounded to 0x80): the header cleared (+0xc 0x7fffffff, +0x10 and the 16-bit +0x20 -1, +0x1c its free list at
// +0x24), the items laid out (0x9b9d0) and the pool added to the set's list (apsPtrVector_PushBack, through the
// argument's slot, where the game keeps the pool); 1 answered
void apsPoolSet_AddPool(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebx);  // 0009BF50 push ebx
    Push(c, c.ebp);  // 0009BF51 push ebp
    Push(c, c.edi);  // 0009BF52 push edi
    c.edi = R32(c.esp + 0x10u);  // 0009BF53 mov edi, [esp+0x10]
    c.eax = c.edi;  // 0009BF57 mov eax, edi
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(R32(c.esp + 0x14u)));  // 0009BF59 imul eax, [esp+0x14]
    c.ebx = 0u;  // 0009BF5E xor ebx, ebx
    ua = c.eax; ub = c.ebx;
    c.ebp = c.ecx;  // 0009BF62 mov ebp, ecx
    if (int32_t(ua) <= int32_t(ub)) {  // 0009BF64 jnle 0x0009BF6E
        c.edi = Pop(c);  // 0009BF66 pop edi
        c.ebp = Pop(c);  // 0009BF67 pop ebp
        c.eax = 0u;  // 0009BF68 xor eax, eax
        c.ebx = Pop(c);  // 0009BF6A pop ebx
        return Ret(c, 0x8);  // 0009BF6B ret 0x08
    }
    c.ecx = R32(0x8BB760u);  // 0009BF6E mov ecx, [0x008BB760]
    c.edx = R32(c.ecx);  // 0009BF74 mov edx, [ecx]
    Push(c, c.esi);  // 0009BF76 push esi
    c.eax = c.eax + 0x7Fu;  // 0009BF77 add eax, 0x7F
    c.esi = c.edi * 8 + 0xA3u;  // 0009BF7A lea esi, [edi*8+0xA3]
    c.eax = c.eax & 0xFFFFFF80u;  // 0009BF81 and eax, 0xFFFFFF80
    c.esi = c.esi & 0xFFFFFF80u;  // 0009BF84 and esi, 0xFFFFFF80
    Push(c, 0x10u);  // 0009BF87 push 0x10
    c.eax = c.eax + c.esi;  // 0009BF89 add eax, esi
    Push(c, c.eax);  // 0009BF8B push eax
    CallAt(c, R32(c.edx + 0x4u), 0x0009BF8F);  // 0009BF8C call [edx+0x04]
    if (c.eax == c.ebx) {  // 0009BF91 jnz 0x0009BF9C
        c.esi = Pop(c);  // 0009BF93 pop esi
        c.edi = Pop(c);  // 0009BF94 pop edi
        c.ebp = Pop(c);  // 0009BF95 pop ebp
        c.eax = 0u;  // 0009BF96 xor eax, eax
        c.ebx = Pop(c);  // 0009BF98 pop ebx
        return Ret(c, 0x8);  // 0009BF99 ret 0x08
    }
    c.ecx = c.ecx | 0xFFFFFFFFu;  // 0009BF9C or ecx, 0xFFFFFFFF
    W32(c.eax + 0x10u, c.ecx);  // 0009BF9F mov [eax+0x10], ecx
    c.edx = c.eax + 0x24u;  // 0009BFA2 lea edx, [eax+0x24]
    W16(c.eax + 0x20u, uint16_t((c.ecx & 0xFFFF)));  // 0009BFA5 mov word ptr [eax+0x20], cx
    c.ecx = c.eax + c.esi * 1;  // 0009BFA9 lea ecx, [eax+esi*1]
    Push(c, c.ecx);  // 0009BFAC push ecx
    W32(c.eax + 0x1Cu, c.edx);  // 0009BFAD mov [eax+0x1C], edx
    c.edx = R32(c.esp + 0x1Cu);  // 0009BFB0 mov edx, [esp+0x1C]
    Push(c, c.edx);  // 0009BFB4 push edx
    Push(c, c.edi);  // 0009BFB5 push edi
    c.ecx = c.eax;  // 0009BFB6 mov ecx, eax
    W32(c.eax, c.ebx);  // 0009BFB8 mov [eax], ebx
    W32(c.eax + 0x4u, c.ebx);  // 0009BFBA mov [eax+0x04], ebx
    W32(c.eax + 0x8u, c.ebx);  // 0009BFBD mov [eax+0x08], ebx
    W32(c.eax + 0xCu, 0x7FFFFFFFu);  // 0009BFC0 mov dword ptr [eax+0x0C], 0x7FFFFFFF
    W32(c.eax + 0x14u, c.ebx);  // 0009BFC7 mov [eax+0x14], ebx
    W32(c.eax + 0x18u, c.ebx);  // 0009BFCA mov [eax+0x18], ebx
    W32(c.esp + 0x20u, c.eax);  // 0009BFCD mov [esp+0x20], eax
    CallAt(c, 0x0009B9D0, 0x0009BFD6);  // 0009BFD1 call 0x0009B9D0
    c.eax = c.esp + 0x14u;  // 0009BFD6 lea eax, [esp+0x14]
    Push(c, c.eax);  // 0009BFDA push eax
    c.ecx = c.ebp;  // 0009BFDB mov ecx, ebp
    CallAt(c, 0x0009F570, 0x0009BFE2);  // 0009BFDD call 0x0009F570
    c.esi = Pop(c);  // 0009BFE2 pop esi
    c.edi = Pop(c);  // 0009BFE3 pop edi
    c.ebp = Pop(c);  // 0009BFE4 pop ebp
    c.eax = 0x1u;  // 0009BFE5 mov eax, 0x01
    c.ebx = Pop(c);  // 0009BFEA pop ebx
    return Ret(c, 0x8);  // 0009BFEB ret 0x08
}

// apsPoolSet_Clear (0009BFF0)
// a pool set (ecx: pools +0, count word +6) cleared: each pool's slot table freed (unless its own) and the pool
// freed to the allocator, then the set's array resized to none (0x9c620)
void apsPoolSet_Clear(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 0009BFF0 push ecx
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.ecx + 0x6u)))));  // 0009BFF1 movsx eax, word ptr [ecx+0x06]
    Push(c, c.ebx);  // 0009BFF5 push ebx
    Push(c, c.ebp);  // 0009BFF6 push ebp
    Push(c, c.edi);  // 0009BFF7 push edi
    c.edi = R32(c.ecx);  // 0009BFF8 mov edi, [ecx]
    c.ebx = c.edi + c.eax * 4;  // 0009BFFA lea ebx, [edi+eax*4]
    c.ebp = 0u;  // 0009BFFD xor ebp, ebp
    ua = c.edi; ub = c.ebx;
    W32(c.esp + 0xCu, c.ecx);  // 0009C001 mov [esp+0x0C], ecx
    if (ua == ub) goto loc_0009C042;  // 0009C005 jz 0x0009C042
    Push(c, c.esi);  // 0009C007 push esi
loc_0009C008:
    c.esi = R32(c.edi);  // 0009C008 mov esi, [edi]
    c.eax = R32(c.esi + 0x1Cu);  // 0009C00A mov eax, [esi+0x1C]
    if (c.eax != c.ebp) {  // 0009C00F jz 0x0009C027
        c.ecx = c.esi + 0x24u;  // 0009C011 lea ecx, [esi+0x24]
        if (c.ecx != c.eax) {  // 0009C016 jz 0x0009C024
            c.ecx = R32(0x8BB760u);  // 0009C018 mov ecx, [0x008BB760]
            c.edx = R32(c.ecx);  // 0009C01E mov edx, [ecx]
            Push(c, c.eax);  // 0009C020 push eax
            CallAt(c, R32(c.edx + 0x8u), 0x0009C024);  // 0009C021 call [edx+0x08]
        }
        W32(c.esi + 0x1Cu, c.ebp);  // 0009C024 mov [esi+0x1C], ebp
    }
    W32(c.esi + 0x18u, c.ebp);  // 0009C027 mov [esi+0x18], ebp
    c.ecx = R32(0x8BB760u);  // 0009C02A mov ecx, [0x008BB760]
    c.eax = R32(c.ecx);  // 0009C030 mov eax, [ecx]
    Push(c, c.esi);  // 0009C032 push esi
    CallAt(c, R32(c.eax + 0x8u), 0x0009C036);  // 0009C033 call [eax+0x08]
    c.edi = c.edi + 0x4u;  // 0009C036 add edi, 0x04
    if (c.edi != c.ebx) goto loc_0009C008;  // 0009C03B jnz 0x0009C008
    c.ecx = R32(c.esp + 0x10u);  // 0009C03D mov ecx, [esp+0x10]
    c.esi = Pop(c);  // 0009C041 pop esi
loc_0009C042:
    Push(c, c.ebp);  // 0009C042 push ebp
    CallAt(c, 0x0009C620, 0x0009C048);  // 0009C043 call 0x0009C620
    c.edi = Pop(c);  // 0009C048 pop edi
    c.ebp = Pop(c);  // 0009C049 pop ebp
    c.ebx = Pop(c);  // 0009C04A pop ebx
    c.ecx = Pop(c);  // 0009C04B pop ecx
    return Ret(c);  // 0009C04C ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(00094AB0) { decomp::exact::FxSystem_UpdateBounds(ctx); }
DECOMP_FUNC(00095060) { decomp::exact::FxSystemList_UpdateBounds(ctx); }
DECOMP_FUNC(000951C0) { decomp::exact::FxSystemPool_Init(ctx); }
DECOMP_FUNC(00095300) { decomp::exact::FxSystemList_DestroyAll(ctx); }
DECOMP_FUNC(00095F20) { decomp::exact::FxSystem_AllocArray(ctx); }
DECOMP_FUNC(00095F80) { decomp::exact::FxSystemPool_Destroy(ctx); }
DECOMP_FUNC(00097810) { decomp::exact::FxEmitter_AddParticle(ctx); }
DECOMP_FUNC(0009BEE0) { decomp::exact::apsMemoryPool_FreeSlots_0009BEE0(ctx); }
DECOMP_FUNC(0009BF50) { decomp::exact::apsPoolSet_AddPool(ctx); }
DECOMP_FUNC(0009BFF0) { decomp::exact::apsPoolSet_Clear(ctx); }
