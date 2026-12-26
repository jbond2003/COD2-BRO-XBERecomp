// server/sv: functions written register for register, with the calls, the stack and the registers as the game leaves them.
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

// fstp dword [a]: st0 stored as a float and popped
inline void FstpF(X86Context& c, uint32_t a) {
    kernel::G<float>(a) = float(ST(c, 0));
    x87_pop(c);
}

inline void MulPs(X86Xmm& a, X86Xmm b) { for (int i = 0; i < 4; i++) a.f[i] = MulSS(a.f[i], b.f[i]); }

inline void AddPs(X86Xmm& a, X86Xmm b) { for (int i = 0; i < 4; i++) a.f[i] = AddSS(a.f[i], b.f[i]); }

inline void SubPs(X86Xmm& a, X86Xmm b) { for (int i = 0; i < 4; i++) a.f[i] = a.f[i] - b.f[i]; }

inline void ShufPs(X86Xmm& r, X86Xmm b, uint32_t k) {
    const X86Xmm a = r;
    r.u[0] = a.u[k & 3], r.u[1] = a.u[k >> 2 & 3], r.u[2] = b.u[k >> 4 & 3], r.u[3] = b.u[k >> 6 & 3];
}

inline X86Xmm& M128(uint32_t a) { return kernel::G<X86Xmm>(a); }

// RadiusFromBounds (00299F00)
// RadiusFromBounds: the length of the box's farthest corner: on each axis the larger of |mins| and |maxs| (maxs's
// when they are equal or not numbers), the squares summed z, y, x in single precision, its root through the C
// library's square root, stored as a float; the answer on the x87 stack
void RadiusFromBounds(X86Context& c) {
    double da = 0, db = 0;
    c.esp = c.esp - 0x10u;  // 00299F00 sub esp, 0x10
    c.edx = R32(c.ecx);  // 00299F03 mov edx, [ecx]
    W32(c.esp + 0x8u, c.edx);  // 00299F05 mov [esp+0x08], edx
    x87_push(c, double(F(c.esp + 0x8u)));  // 00299F09 fld [esp+0x08]
    c.edx = R32(c.eax);  // 00299F0D mov edx, [eax]
    { ST(c, 0) = std::fabs(ST(c, 0)); }  // 00299F0F fabs
    FstpF(c, c.esp + 0xCu);  // 00299F11 fstp [esp+0x0C]
    x87_push(c, double(F(c.esp + 0xCu)));  // 00299F15 fld [esp+0x0C]
    W32(c.esp + 0xCu, c.edx);  // 00299F19 mov [esp+0x0C], edx
    FstpF(c, c.esp);  // 00299F1D fstp [esp]
    x87_push(c, double(F(c.esp + 0xCu)));  // 00299F20 fld [esp+0x0C]
    LoadSS(c, 2, R32(c.esp));  // 00299F24 movss xmm2, dword ptr [esp]
    { ST(c, 0) = std::fabs(ST(c, 0)); }  // 00299F29 fabs
    FstpF(c, c.esp + 0x4u);  // 00299F2B fstp [esp+0x04]
    x87_push(c, double(F(c.esp + 0x4u)));  // 00299F2F fld [esp+0x04]
    FstpF(c, c.esp + 0x4u);  // 00299F33 fstp [esp+0x04]
    x87_push(c, double(F(c.esp + 0x4u)));  // 00299F37 fld [esp+0x04]
    x87_push(c, double(F(c.esp)));  // 00299F3B fld [esp]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 00299F3E fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00299F40 fstp st0
    if (!(da > db)) {  // 00299F42 jnbe 0x00299F4A
        LoadSS(c, 2, R32(c.esp + 0x4u));  // 00299F44 movss xmm2, dword ptr [esp+0x04]
    }
    c.edx = R32(c.ecx + 0x4u);  // 00299F4A mov edx, [ecx+0x04]
    W32(c.esp + 0x8u, c.edx);  // 00299F4D mov [esp+0x08], edx
    x87_push(c, double(F(c.esp + 0x8u)));  // 00299F51 fld [esp+0x08]
    c.edx = R32(c.eax + 0x4u);  // 00299F55 mov edx, [eax+0x04]
    { ST(c, 0) = std::fabs(ST(c, 0)); }  // 00299F58 fabs
    W32(c.esp + 0xCu, c.edx);  // 00299F5A mov [esp+0x0C], edx
    FstpF(c, c.esp + 0x4u);  // 00299F5E fstp [esp+0x04]
    x87_push(c, double(F(c.esp + 0x4u)));  // 00299F62 fld [esp+0x04]
    FstpF(c, c.esp);  // 00299F66 fstp [esp]
    x87_push(c, double(F(c.esp + 0xCu)));  // 00299F69 fld [esp+0x0C]
    LoadSS(c, 1, R32(c.esp));  // 00299F6D movss xmm1, dword ptr [esp]
    { ST(c, 0) = std::fabs(ST(c, 0)); }  // 00299F72 fabs
    FstpF(c, c.esp + 0x4u);  // 00299F74 fstp [esp+0x04]
    x87_push(c, double(F(c.esp + 0x4u)));  // 00299F78 fld [esp+0x04]
    FstpF(c, c.esp + 0x4u);  // 00299F7C fstp [esp+0x04]
    x87_push(c, double(F(c.esp + 0x4u)));  // 00299F80 fld [esp+0x04]
    x87_push(c, double(F(c.esp)));  // 00299F84 fld [esp]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 00299F87 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00299F89 fstp st0
    if (!(da > db)) {  // 00299F8B jnbe 0x00299F93
        LoadSS(c, 1, R32(c.esp + 0x4u));  // 00299F8D movss xmm1, dword ptr [esp+0x04]
    }
    c.ecx = R32(c.ecx + 0x8u);  // 00299F93 mov ecx, [ecx+0x08]
    c.edx = R32(c.eax + 0x8u);  // 00299F96 mov edx, [eax+0x08]
    W32(c.esp + 0x8u, c.ecx);  // 00299F99 mov [esp+0x08], ecx
    x87_push(c, double(F(c.esp + 0x8u)));  // 00299F9D fld [esp+0x08]
    W32(c.esp + 0xCu, c.edx);  // 00299FA1 mov [esp+0x0C], edx
    { ST(c, 0) = std::fabs(ST(c, 0)); }  // 00299FA5 fabs
    FstpF(c, c.esp + 0x8u);  // 00299FA7 fstp [esp+0x08]
    x87_push(c, double(F(c.esp + 0x8u)));  // 00299FAB fld [esp+0x08]
    FstpF(c, c.esp);  // 00299FAF fstp [esp]
    x87_push(c, double(F(c.esp + 0xCu)));  // 00299FB2 fld [esp+0x0C]
    LoadSS(c, 0, R32(c.esp));  // 00299FB6 movss xmm0, dword ptr [esp]
    { ST(c, 0) = std::fabs(ST(c, 0)); }  // 00299FBB fabs
    FstpF(c, c.esp + 0xCu);  // 00299FBD fstp [esp+0x0C]
    x87_push(c, double(F(c.esp + 0xCu)));  // 00299FC1 fld [esp+0x0C]
    FstpF(c, c.esp + 0x4u);  // 00299FC5 fstp [esp+0x04]
    x87_push(c, double(F(c.esp + 0x4u)));  // 00299FC9 fld [esp+0x04]
    x87_push(c, double(F(c.esp)));  // 00299FCD fld [esp]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 00299FD0 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00299FD2 fstp st0
    if (!(da > db)) {  // 00299FD4 jnbe 0x00299FDC
        LoadSS(c, 0, R32(c.esp + 0x4u));  // 00299FD6 movss xmm0, dword ptr [esp+0x04]
    }
    c.xmm[3] = c.xmm[0];  // 00299FDC movaps xmm3, xmm0
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[0].f[0]);  // 00299FDF mulss xmm3, xmm0
    c.xmm[0] = c.xmm[1];  // 00299FE3 movaps xmm0, xmm1
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00299FE6 mulss xmm0, xmm1
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[0].f[0]);  // 00299FEA addss xmm3, xmm0
    c.xmm[0] = c.xmm[2];  // 00299FEE movaps xmm0, xmm2
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 00299FF1 mulss xmm0, xmm2
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[0].f[0]);  // 00299FF5 addss xmm3, xmm0
    W32(c.esp + 0xCu, c.xmm[3].u[0]);  // 00299FF9 movss [esp+0x0C], xmm3
    x87_push(c, double(F(c.esp + 0xCu)));  // 00299FFF fld [esp+0x0C]
    CallAt(c, 0x0033ACF4, 0x0029A008);  // 0029A003 call 0x0033ACF4
    FstpF(c, c.esp + 0xCu);  // 0029A008 fstp [esp+0x0C]
    x87_push(c, double(F(c.esp + 0xCu)));  // 0029A00C fld [esp+0x0C]
    c.esp = c.esp + 0x10u;  // 0029A010 add esp, 0x10
    return Ret(c);  // 0029A013 ret
}

// SV_WriteSnapshotToClient (002AF350)
// SV_WriteSnapshotToClient: the snapshot written to the message (data +4, its write count +0xc): the byte 7, the
// game module's restart state (VM_Call(gvm, 0x13), 4 bytes, low first) and the byte at 0x00927e88. eax the last
// byte's place, as the game leaves it
void SV_WriteSnapshotToClient(X86Context& c) {
    c.esp = c.esp - 0x8u;  // 002AF350 sub esp, 0x08
    c.ecx = R32(c.esi + 0xCu);  // 002AF353 mov ecx, [esi+0x0C]
    c.eax = R32(c.esi + 0x4u);  // 002AF356 mov eax, [esi+0x04]
    c.edx = R32(0x95F50Cu);  // 002AF359 mov edx, [0x0095F50C]
    W8(c.eax + c.ecx * 1, uint8_t(0x7u));  // 002AF35F mov byte ptr [eax+ecx*1], 0x07
    c.ecx = R32(c.esi + 0xCu);  // 002AF363 mov ecx, [esi+0x0C]
    c.ecx = c.ecx + 1u;  // 002AF366 inc ecx
    Push(c, 0x13u);  // 002AF367 push 0x13
    W32(c.esi + 0xCu, c.ecx);  // 002AF369 mov [esi+0x0C], ecx
    CallAt(c, 0x002A84E0, 0x002AF371);  // 002AF36C call 0x002A84E0
    c.ecx = R32(c.esi + 0xCu);  // 002AF371 mov ecx, [esi+0x0C]
    c.edx = R32(c.esi + 0x4u);  // 002AF374 mov edx, [esi+0x04]
    W8(c.edx + c.ecx * 1, uint8_t((c.eax & 0xFF)));  // 002AF377 mov byte ptr [edx+ecx*1], al
    c.ecx = R32(c.esi + 0xCu);  // 002AF37A mov ecx, [esi+0x0C]
    c.edx = R32(c.esi + 0x4u);  // 002AF37D mov edx, [esi+0x04]
    c.ecx = c.ecx + 1u;  // 002AF380 inc ecx
    W32(c.esi + 0xCu, c.ecx);  // 002AF381 mov [esi+0x0C], ecx
    W8(c.ecx + c.edx * 1, uint8_t(((c.eax >> 8) & 0xFF)));  // 002AF384 mov byte ptr [ecx+edx*1], ah
    c.edx = R32(c.esi + 0x4u);  // 002AF387 mov edx, [esi+0x04]
    W32(c.esp + 0x4u, c.eax);  // 002AF38A mov [esp+0x04], eax
    c.eax = R32(c.esi + 0xCu);  // 002AF38E mov eax, [esi+0x0C]
    c.ecx = R32(c.esp + 0x4u);  // 002AF391 mov ecx, [esp+0x04]
    c.eax = c.eax + 1u;  // 002AF395 inc eax
    W32(c.esi + 0xCu, c.eax);  // 002AF396 mov [esi+0x0C], eax
    c.ecx = c.ecx >> 16u;  // 002AF399 shr ecx, 0x10
    W8(c.eax + c.edx * 1, uint8_t((c.ecx & 0xFF)));  // 002AF39C mov byte ptr [eax+edx*1], cl
    c.edx = R32(c.esi + 0xCu);  // 002AF39F mov edx, [esi+0x0C]
    c.edx = c.edx + 1u;  // 002AF3A2 inc edx
    W32(c.esi + 0xCu, c.edx);  // 002AF3A3 mov [esi+0x0C], edx
    c.eax = c.edx;  // 002AF3A6 mov eax, edx
    c.edx = R32(c.esi + 0x4u);  // 002AF3A8 mov edx, [esi+0x04]
    W8(c.eax + c.edx * 1, uint8_t(((c.ecx >> 8) & 0xFF)));  // 002AF3AB mov byte ptr [eax+edx*1], ch
    c.ecx = R32(c.esi + 0xCu);  // 002AF3AE mov ecx, [esi+0x0C]
    c.ecx = c.ecx + 1u;  // 002AF3B1 inc ecx
    W32(c.esi + 0xCu, c.ecx);  // 002AF3B2 mov [esi+0x0C], ecx
    SetLow8(c.edx, uint32_t(R8(0x927E88u)));  // 002AF3B5 mov dl, byte ptr [0x00927E88]
    c.eax = c.ecx;  // 002AF3BB mov eax, ecx
    c.ecx = R32(c.esi + 0x4u);  // 002AF3BD mov ecx, [esi+0x04]
    W8(c.eax + c.ecx * 1, uint8_t((c.edx & 0xFF)));  // 002AF3C0 mov byte ptr [eax+ecx*1], dl
    W32(c.esi + 0xCu, R32(c.esi + 0xCu) + 1u);  // 002AF3C3 inc [esi+0x0C]
    c.esp = c.esp + 0xCu;  // 002AF3C6 add esp, 0x0C
    return Ret(c);  // 002AF3C9 ret
}

// SV_AddServerCommand (002AF3D0)
// SV_AddServerCommand: a reliable command's text put into a client's command buffer (buffer: its size +4, base +8,
// the slots' text pointers +0xc and lengths +0x10, the write cursor +0x14) for slot: the cursor goes back to the
// base when the text would run past the end; when the bytes there are not all free (0), the first run of len + 1
// free bytes (at the base or after a 0) is searched from the base, an overflow error (Com_Error 1, 0x00832d10) when
// none is found (and for a buffer of size 0); the text is copied with each '%' made '.', then a 0, and the cursor
// moved past it. ecx comes back as the length (the game keeps it in the slot it saved ecx in), edx the text pointers
void SV_AddServerCommand(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 002AF3D0 push ecx
    c.ecx = R32(c.eax + 0x4u);  // 002AF3D1 mov ecx, [eax+0x04]
    if (c.ecx == 0) {  // 002AF3D6 jnz 0x002AF3E7
        Push(c, 0x832D10u);  // 002AF3D8 push 0x832D10
        Push(c, 0x1u);  // 002AF3DD push 0x01
        CallAt(c, 0x002938F0, 0x002AF3E4);  // 002AF3DF call 0x002938F0
        c.esp = c.esp + 0x8u;  // 002AF3E4 add esp, 0x08
    }
    c.ecx = R32(c.esp + 0xCu);  // 002AF3E7 mov ecx, [esp+0x0C]
    Push(c, c.ebx);  // 002AF3EB push ebx
    Push(c, c.ebp);  // 002AF3EC push ebp
    Push(c, c.esi);  // 002AF3ED push esi
    Push(c, c.edi);  // 002AF3EE push edi
    c.esi = c.ecx + 0x1u;  // 002AF3EF lea esi, [ecx+0x01]
loc_002AF3F2:
    SetLow8(c.edx, uint32_t(R8(c.ecx)));  // 002AF3F2 mov dl, byte ptr [ecx]
    c.ecx = c.ecx + 1u;  // 002AF3F4 inc ecx
    if ((c.edx & 0xFF) != 0) goto loc_002AF3F2;  // 002AF3F7 jnz 0x002AF3F2
    c.edx = R32(c.eax + 0x14u);  // 002AF3F9 mov edx, [eax+0x14]
    c.edi = R32(c.eax + 0x4u);  // 002AF3FC mov edi, [eax+0x04]
    c.ecx = c.ecx - c.esi;  // 002AF3FF sub ecx, esi
    c.esi = R32(c.eax + 0x8u);  // 002AF401 mov esi, [eax+0x08]
    c.ebp = c.ecx;  // 002AF404 mov ebp, ecx
    c.ecx = c.ecx - c.esi;  // 002AF406 sub ecx, esi
    c.ecx = c.ecx + c.edx * 1 + 0x1u;  // 002AF408 lea ecx, [ecx+edx*1+0x01]
    ua = c.ecx; ub = c.edi;
    W32(c.esp + 0x10u, c.ebp);  // 002AF40E mov [esp+0x10], ebp
    if (int32_t(ua) >= int32_t(ub)) {  // 002AF412 jl 0x002AF417
        W32(c.eax + 0x14u, c.esi);  // 002AF414 mov [eax+0x14], esi
    }
    ua = c.ebp;
    c.edx = R32(c.eax + 0x14u);  // 002AF419 mov edx, [eax+0x14]
    c.ecx = c.ebp;  // 002AF41C mov ecx, ebp
    if (ua == 0) goto loc_002AF499;  // 002AF41E jz 0x002AF499
loc_002AF420:
    if (uint32_t(R8(c.edx)) == 0x0u) {  // 002AF423 jnz 0x002AF42D
        c.ecx = c.ecx - 1u;  // 002AF425 dec ecx
        c.edx = c.edx + 1u;  // 002AF426 inc edx
        if (c.ecx != 0) goto loc_002AF420;  // 002AF429 jnz 0x002AF420
        goto loc_002AF499;  // 002AF42B jmp 0x002AF499
    }
    if (c.ecx == 0) goto loc_002AF499;  // 002AF42F jz 0x002AF499
    c.ecx = 0u;  // 002AF431 xor ecx, ecx
    if (int32_t(c.edi) <= 0) goto loc_002AF499;  // 002AF435 jle 0x002AF499
loc_002AF437:
    if (uint32_t(R8(c.esi)) != 0x0u) goto loc_002AF48B;  // 002AF43A jnz 0x002AF48B
    if (c.ecx != 0) {  // 002AF43E jz 0x002AF447
        SetLow8(c.edx, uint32_t(R8(c.esi - 0x1u)));  // 002AF440 mov dl, byte ptr [esi-0x01]
        if ((c.edx & 0xFF) != 0) goto loc_002AF48B;  // 002AF445 jnz 0x002AF48B
    }
    c.edi = R32(c.eax + 0x4u);  // 002AF447 mov edi, [eax+0x04]
    c.edx = 0u;  // 002AF44A xor edx, edx
    c.edi = c.edi - 1u;  // 002AF44C dec edi
    if (int32_t(c.ecx) >= int32_t(c.edi)) goto loc_002AF46C;  // 002AF44F jnl 0x002AF46C
    c.ebx = c.ebp + 0x1u;  // 002AF451 lea ebx, [ebp+0x01]
loc_002AF454:
    if (int32_t(c.edx) >= int32_t(c.ebx)) goto loc_002AF46C;  // 002AF456 jnl 0x002AF46C
    if (uint32_t(R8(c.edx + c.esi * 1)) != 0x0u) goto loc_002AF46C;  // 002AF45C jnz 0x002AF46C
    c.ebp = R32(c.eax + 0x4u);  // 002AF45E mov ebp, [eax+0x04]
    c.ecx = c.ecx + 1u;  // 002AF461 inc ecx
    c.edx = c.edx + 1u;  // 002AF462 inc edx
    c.ebp = c.ebp - 1u;  // 002AF463 dec ebp
    ua = c.ecx; ub = c.ebp;
    c.ebp = R32(c.esp + 0x10u);  // 002AF466 mov ebp, [esp+0x10]
    if (int32_t(ua) < int32_t(ub)) goto loc_002AF454;  // 002AF46A jl 0x002AF454
loc_002AF46C:
    c.ebx = c.ebp + 0x1u;  // 002AF46C lea ebx, [ebp+0x01]
    if (c.edx == c.ebx) goto loc_002AF496;  // 002AF471 jz 0x002AF496
    if (c.ecx == c.edi) {  // 002AF475 jnz 0x002AF486
        Push(c, 0x832D10u);  // 002AF477 push 0x832D10
        Push(c, 0x1u);  // 002AF47C push 0x01
        CallAt(c, 0x002938F0, 0x002AF483);  // 002AF47E call 0x002938F0
        c.esp = c.esp + 0x8u;  // 002AF483 add esp, 0x08
    }
    c.esi = R32(c.eax + 0x8u);  // 002AF486 mov esi, [eax+0x08]
    c.esi = c.esi + c.ecx;  // 002AF489 add esi, ecx
loc_002AF48B:
    c.edx = R32(c.eax + 0x4u);  // 002AF48B mov edx, [eax+0x04]
    c.ecx = c.ecx + 1u;  // 002AF48E inc ecx
    c.esi = c.esi + 1u;  // 002AF48F inc esi
    if (int32_t(c.ecx) < int32_t(c.edx)) goto loc_002AF437;  // 002AF492 jl 0x002AF437
    goto loc_002AF499;  // 002AF494 jmp 0x002AF499
loc_002AF496:
    W32(c.eax + 0x14u, c.esi);  // 002AF496 mov [eax+0x14], esi
loc_002AF499:
    c.edx = R32(c.eax + 0xCu);  // 002AF499 mov edx, [eax+0x0C]
    c.ecx = R32(c.eax + 0x14u);  // 002AF49C mov ecx, [eax+0x14]
    c.edi = R32(c.esp + 0x18u);  // 002AF49F mov edi, [esp+0x18]
    W32(c.edx + c.edi * 4, c.ecx);  // 002AF4A3 mov [edx+edi*4], ecx
    c.edx = R32(c.eax + 0x10u);  // 002AF4A6 mov edx, [eax+0x10]
    c.esi = 0u;  // 002AF4A9 xor esi, esi
    ua = c.ebp;
    W32(c.edx + c.edi * 4, c.ebp);  // 002AF4AD mov [edx+edi*4], ebp
    if (int32_t(ua) <= 0) goto loc_002AF4D0;  // 002AF4B0 jle 0x002AF4D0
    c.ebx = R32(c.esp + 0x1Cu);  // 002AF4B2 mov ebx, [esp+0x1C]
loc_002AF4B6:
    c.ecx = R32(c.eax + 0xCu);  // 002AF4B6 mov ecx, [eax+0x0C]
    c.ecx = R32(c.ecx + c.edi * 4);  // 002AF4B9 mov ecx, [ecx+edi*4]
    SetLow8(c.edx, uint32_t(R8(c.esi + c.ebx * 1)));  // 002AF4BC mov dl, byte ptr [esi+ebx*1]
    c.ecx = c.ecx + c.esi;  // 002AF4BF add ecx, esi
    ua = (c.edx & 0xFF); ub = 0x25u;
    W8(c.ecx, uint8_t((c.edx & 0xFF)));  // 002AF4C4 mov byte ptr [ecx], dl
    if (ua == ub) {  // 002AF4C6 jnz 0x002AF4CB
        W8(c.ecx, uint8_t(0x2Eu));  // 002AF4C8 mov byte ptr [ecx], 0x2E
    }
    c.esi = c.esi + 1u;  // 002AF4CB inc esi
    if (int32_t(c.esi) < int32_t(c.ebp)) goto loc_002AF4B6;  // 002AF4CE jl 0x002AF4B6
loc_002AF4D0:
    c.edx = R32(c.eax + 0xCu);  // 002AF4D0 mov edx, [eax+0x0C]
    c.ecx = R32(c.edx + c.edi * 4);  // 002AF4D3 mov ecx, [edx+edi*4]
    W8(c.ecx + c.ebp * 1, uint8_t(0x0u));  // 002AF4D6 mov byte ptr [ecx+ebp*1], 0x00
    c.ecx = R32(c.eax + 0x14u);  // 002AF4DA mov ecx, [eax+0x14]
    c.edi = Pop(c);  // 002AF4DD pop edi
    c.ebp = c.ebp + 1u;  // 002AF4DE inc ebp
    c.esi = Pop(c);  // 002AF4DF pop esi
    c.ecx = c.ecx + c.ebp;  // 002AF4E0 add ecx, ebp
    c.ebp = Pop(c);  // 002AF4E2 pop ebp
    W32(c.eax + 0x14u, c.ecx);  // 002AF4E3 mov [eax+0x14], ecx
    c.ebx = Pop(c);  // 002AF4E6 pop ebx
    c.ecx = Pop(c);  // 002AF4E7 pop ecx
    return Ret(c);  // 002AF4E8 ret
}

// SV_LinkStaticModelToSector (002BA910)
// SV_LinkStaticModelToSector: a static model linked into the world sector that holds it (its list +0x14, the
// model's next +0xdc), walking down from the root sector (0x00935664) while the model's bounds (mins +0xa0, maxs
// +0xac) lie on one side of a sector's split (axis +0, distance +0xc): every sector passed gets the model's contents
// (+0x68 then +0x40) or'ed into its own (+4), and the world's bounds in x and y (0x0095f6b8 +0x64 mins, +0x70 maxs)
// are cut down to the side taken. Then 0x002b1f70 (the sector in edi) gets those mins and maxs. eax as it leaves it
void SV_LinkStaticModelToSector(X86Context& c) {
    c.esp = c.esp - 0x10u;  // 002BA910 sub esp, 0x10
    c.eax = R32(0x95F6B8u);  // 002BA913 mov eax, [0x0095F6B8]
    LoadSS(c, 0, R32(c.eax + 0x64u));  // 002BA918 movss xmm0, dword ptr [eax+0x64]
    c.edx = R32(c.ecx + 0x68u);  // 002BA91D mov edx, [ecx+0x68]
    c.edx = R32(c.edx + 0x40u);  // 002BA920 mov edx, [edx+0x40]
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 002BA923 movss [esp+0x08], xmm0
    LoadSS(c, 0, R32(c.eax + 0x68u));  // 002BA929 movss xmm0, dword ptr [eax+0x68]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 002BA92E movss [esp+0x0C], xmm0
    LoadSS(c, 0, R32(c.eax + 0x70u));  // 002BA934 movss xmm0, dword ptr [eax+0x70]
    W32(c.esp, c.xmm[0].u[0]);  // 002BA939 movss [esp], xmm0
    LoadSS(c, 0, R32(c.eax + 0x74u));  // 002BA93E movss xmm0, dword ptr [eax+0x74]
    Push(c, c.edi);  // 002BA943 push edi
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 002BA944 movss [esp+0x08], xmm0
    c.edi = 0x935664u;  // 002BA94A mov edi, 0x935664
loc_002BA950:
    c.eax = R32(c.edi + 0x4u);  // 002BA950 mov eax, [edi+0x04]
    LoadSS(c, 0, R32(c.edi + 0xCu));  // 002BA953 movss xmm0, dword ptr [edi+0x0C]
    c.eax = c.eax | c.edx;  // 002BA958 or eax, edx
    W32(c.edi + 0x4u, c.eax);  // 002BA95A mov [edi+0x04], eax
    c.eax = R32(c.edi);  // 002BA95D mov eax, [edi]
    LoadSS(c, 1, R32(c.ecx + c.eax * 4 + 0xA0u));  // 002BA95F movss xmm1, dword ptr [ecx+eax*4+0xA0]
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 002BA96B jbe 0x002BA981
        W32(c.esp + c.eax * 4 + 0xCu, c.xmm[0].u[0]);  // 002BA96D movss [esp+eax*4+0x0C], xmm0
        c.eax = R32(c.edi + 0x1Cu);  // 002BA973 mov eax, [edi+0x1C]
        if (c.eax == 0x93568Cu) goto loc_002BA99F;  // 002BA97B jz 0x002BA99F
        c.edi = c.eax;  // 002BA97D mov edi, eax
        goto loc_002BA950;  // 002BA97F jmp 0x002BA950
    }
    if (!(c.xmm[0].f[0] > F(c.ecx + c.eax * 4 + 0xACu))) goto loc_002BA99F;  // 002BA989 jbe 0x002BA99F
    W32(c.esp + c.eax * 4 + 0x4u, c.xmm[0].u[0]);  // 002BA98B movss [esp+eax*4+0x04], xmm0
    c.eax = R32(c.edi + 0x20u);  // 002BA991 mov eax, [edi+0x20]
    if (c.eax == 0x93568Cu) goto loc_002BA99F;  // 002BA999 jz 0x002BA99F
    c.edi = c.eax;  // 002BA99B mov edi, eax
    goto loc_002BA950;  // 002BA99D jmp 0x002BA950
loc_002BA99F:
    c.eax = R32(c.edi + 0x14u);  // 002BA99F mov eax, [edi+0x14]
    W32(c.ecx + 0xDCu, c.eax);  // 002BA9A2 mov [ecx+0xDC], eax
    W32(c.edi + 0x14u, c.ecx);  // 002BA9A8 mov [edi+0x14], ecx
    c.ecx = c.esp + 0x4u;  // 002BA9AB lea ecx, [esp+0x04]
    Push(c, c.ecx);  // 002BA9AF push ecx
    c.edx = c.esp + 0x10u;  // 002BA9B0 lea edx, [esp+0x10]
    Push(c, c.edx);  // 002BA9B4 push edx
    CallAt(c, 0x002B1F70, 0x002BA9BA);  // 002BA9B5 call 0x002B1F70
    c.esp = c.esp + 0x8u;  // 002BA9BA add esp, 0x08
    c.edi = Pop(c);  // 002BA9BD pop edi
    c.esp = c.esp + 0x10u;  // 002BA9BE add esp, 0x10
    return Ret(c);  // 002BA9C1 ret
}

// SV_LinkToSector (002BA9D0)
// SV_LinkToSector: an entity linked into the world sector that holds its box (mins, maxs), walking down from the
// root sector (0x00935664) while the box lies on one side of a sector's split (axis +0, distance +0xc): every
// sector passed gets the entity's contents (+0x64) or'ed into its own (+8), and the world's bounds in x and y
// (0x0095f6b8 +0x64 mins, +0x70 maxs) are cut down to the side taken. When the entity is already in that sector
// (+0xdc) and its linked contents (+0x134) hold no bits beyond the new ones, only the contents and the box's x and y
// (+0x138 mins, +0x140 maxs) are kept; in another sector it is unlinked (SV_UnlinkEntity 0x002aacb0) and the walk
// starts over; else it goes first in the sector's list (+0x10, the entity's next +0xe0), the contents and box are
// kept and 0x002b1f70 (the sector in edi) gets the cut-down bounds. The frame is the game's (0x10 bytes of bounds,
// maxs then mins, then the saved ebx, ebp, edi). eax as the game leaves it
void SV_LinkToSector(X86Context& c) {
    c.esp = c.esp - 0x10u;  // 002BA9D0 sub esp, 0x10
    Push(c, c.ebx);  // 002BA9D3 push ebx
    c.ebx = R32(c.esi + 0x64u);  // 002BA9D4 mov ebx, [esi+0x64]
    Push(c, c.ebp);  // 002BA9D7 push ebp
    c.ebp = R32(c.esp + 0x1Cu);  // 002BA9D8 mov ebp, [esp+0x1C]
    Push(c, c.edi);  // 002BA9DC push edi
    // 002BA9DD lea ecx, [ecx] (filler)
loc_002BA9E0:
    c.eax = R32(0x95F6B8u);  // 002BA9E0 mov eax, [0x0095F6B8]
    LoadSS(c, 0, R32(c.eax + 0x64u));  // 002BA9E5 movss xmm0, dword ptr [eax+0x64]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 002BA9EA movss [esp+0x14], xmm0
    LoadSS(c, 0, R32(c.eax + 0x68u));  // 002BA9F0 movss xmm0, dword ptr [eax+0x68]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 002BA9F5 movss [esp+0x18], xmm0
    LoadSS(c, 0, R32(c.eax + 0x70u));  // 002BA9FB movss xmm0, dword ptr [eax+0x70]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 002BAA00 movss [esp+0x0C], xmm0
    LoadSS(c, 0, R32(c.eax + 0x74u));  // 002BAA06 movss xmm0, dword ptr [eax+0x74]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 002BAA0B movss [esp+0x10], xmm0
    c.edi = 0x935664u;  // 002BAA11 mov edi, 0x935664
loc_002BAA16:
    c.eax = R32(c.edi + 0x8u);  // 002BAA16 mov eax, [edi+0x08]
    LoadSS(c, 0, R32(c.edi + 0xCu));  // 002BAA19 movss xmm0, dword ptr [edi+0x0C]
    c.eax = c.eax | c.ebx;  // 002BAA1E or eax, ebx
    W32(c.edi + 0x8u, c.eax);  // 002BAA20 mov [edi+0x08], eax
    c.eax = R32(c.edi);  // 002BAA23 mov eax, [edi]
    LoadSS(c, 1, R32(c.ebp + c.eax * 4));  // 002BAA25 movss xmm1, dword ptr [ebp+eax*4]
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 002BAA2E jbe 0x002BAA44
        W32(c.esp + c.eax * 4 + 0x14u, c.xmm[0].u[0]);  // 002BAA30 movss [esp+eax*4+0x14], xmm0
        c.eax = R32(c.edi + 0x1Cu);  // 002BAA36 mov eax, [edi+0x1C]
        if (c.eax == 0x93568Cu) goto loc_002BAAA8;  // 002BAA3E jz 0x002BAAA8
        c.edi = c.eax;  // 002BAA40 mov edi, eax
        goto loc_002BAA16;  // 002BAA42 jmp 0x002BAA16
    }
    c.ecx = R32(c.esp + 0x24u);  // 002BAA44 mov ecx, [esp+0x24]
    if (c.xmm[0].f[0] > F(c.ecx + c.eax * 4)) {  // 002BAA4C jbe 0x002BAA62
        W32(c.esp + c.eax * 4 + 0xCu, c.xmm[0].u[0]);  // 002BAA4E movss [esp+eax*4+0x0C], xmm0
        c.eax = R32(c.edi + 0x20u);  // 002BAA54 mov eax, [edi+0x20]
        if (c.eax == 0x93568Cu) goto loc_002BAAAC;  // 002BAA5C jz 0x002BAAAC
        c.edi = c.eax;  // 002BAA5E mov edi, eax
        goto loc_002BAA16;  // 002BAA60 jmp 0x002BAA16
    }
    if (c.edi != R32(c.esi + 0xDCu)) goto loc_002BAAAC;  // 002BAA68 jnz 0x002BAAAC
    c.edx = R32(c.esi + 0x134u);  // 002BAA6A mov edx, [esi+0x134]
    c.eax = c.ebx;  // 002BAA70 mov eax, ebx
    c.eax = ~c.eax;  // 002BAA72 not eax
    if ((c.eax & c.edx) != 0) goto loc_002BAAAC;  // 002BAA76 jnz 0x002BAAAC
    W32(c.esi + 0x134u, c.ebx);  // 002BAA78 mov [esi+0x134], ebx
    c.eax = R32(c.ebp);  // 002BAA7E mov eax, [ebp]
    W32(c.esi + 0x138u, c.eax);  // 002BAA81 mov [esi+0x138], eax
    c.edx = R32(c.ebp + 0x4u);  // 002BAA87 mov edx, [ebp+0x04]
    W32(c.esi + 0x13Cu, c.edx);  // 002BAA8A mov [esi+0x13C], edx
    c.eax = R32(c.ecx);  // 002BAA90 mov eax, [ecx]
    c.edi = Pop(c);  // 002BAA92 pop edi
    W32(c.esi + 0x140u, c.eax);  // 002BAA93 mov [esi+0x140], eax
    c.ecx = R32(c.ecx + 0x4u);  // 002BAA99 mov ecx, [ecx+0x04]
    c.ebp = Pop(c);  // 002BAA9C pop ebp
    W32(c.esi + 0x144u, c.ecx);  // 002BAA9D mov [esi+0x144], ecx
    c.ebx = Pop(c);  // 002BAAA3 pop ebx
    c.esp = c.esp + 0x10u;  // 002BAAA4 add esp, 0x10
    return Ret(c);  // 002BAAA7 ret
loc_002BAAA8:
    c.ecx = R32(c.esp + 0x24u);  // 002BAAA8 mov ecx, [esp+0x24]
loc_002BAAAC:
    c.eax = R32(c.esi + 0xDCu);  // 002BAAAC mov eax, [esi+0xDC]
    if (c.eax != 0) {  // 002BAAB4 jz 0x002BAAD4
        if (c.edi == c.eax) {  // 002BAAB8 jnz 0x002BAAC8
            c.eax = R32(c.esi + 0x134u);  // 002BAABA mov eax, [esi+0x134]
            c.edx = c.ebx;  // 002BAAC0 mov edx, ebx
            c.edx = ~c.edx;  // 002BAAC2 not edx
            if ((c.edx & c.eax) == 0) goto loc_002BAAE6;  // 002BAAC6 jz 0x002BAAE6
        }
        c.eax = c.esi;  // 002BAAC8 mov eax, esi
        CallAt(c, 0x002AACB0, 0x002BAACF);  // 002BAACA call 0x002AACB0
        goto loc_002BA9E0;  // 002BAACF jmp 0x002BA9E0
    }
    W32(c.esi + 0xDCu, c.edi);  // 002BAAD4 mov [esi+0xDC], edi
    c.edx = R32(c.edi + 0x10u);  // 002BAADA mov edx, [edi+0x10]
    W32(c.esi + 0xE0u, c.edx);  // 002BAADD mov [esi+0xE0], edx
    W32(c.edi + 0x10u, c.esi);  // 002BAAE3 mov [edi+0x10], esi
loc_002BAAE6:
    W32(c.esi + 0x134u, c.ebx);  // 002BAAE6 mov [esi+0x134], ebx
    c.eax = R32(c.ebp);  // 002BAAEC mov eax, [ebp]
    W32(c.esi + 0x138u, c.eax);  // 002BAAEF mov [esi+0x138], eax
    c.edx = R32(c.ebp + 0x4u);  // 002BAAF5 mov edx, [ebp+0x04]
    W32(c.esi + 0x13Cu, c.edx);  // 002BAAF8 mov [esi+0x13C], edx
    c.eax = R32(c.ecx);  // 002BAAFE mov eax, [ecx]
    W32(c.esi + 0x140u, c.eax);  // 002BAB00 mov [esi+0x140], eax
    c.ecx = R32(c.ecx + 0x4u);  // 002BAB06 mov ecx, [ecx+0x04]
    c.edx = c.esp + 0xCu;  // 002BAB09 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 002BAB0D push edx
    c.eax = c.esp + 0x18u;  // 002BAB0E lea eax, [esp+0x18]
    Push(c, c.eax);  // 002BAB12 push eax
    W32(c.esi + 0x144u, c.ecx);  // 002BAB13 mov [esi+0x144], ecx
    CallAt(c, 0x002B1F70, 0x002BAB1E);  // 002BAB19 call 0x002B1F70
    c.esp = c.esp + 0x8u;  // 002BAB1E add esp, 0x08
    c.edi = Pop(c);  // 002BAB21 pop edi
    c.ebp = Pop(c);  // 002BAB22 pop ebp
    c.ebx = Pop(c);  // 002BAB23 pop ebx
    c.esp = c.esp + 0x10u;  // 002BAB24 add esp, 0x10
    return Ret(c);  // 002BAB27 ret
}

// SV_ClipHandleForEntity (002CF830)
// SV_ClipHandleForEntity: the entity's clip model (+0xdc), else the temporary box model of its bounds (+0xe0
// mins, +0xf0 maxs, contents +0x134; a capsule when +0xd4 has 0x200)
void SV_ClipHandleForEntity(X86Context& c) {
    c.eax = R32(c.ecx + 0xDCu);  // 002CF830 mov eax, [ecx+0xDC]
    if (c.eax != 0) goto loc_002CF871;  // 002CF838 jnz 0x002CF871
    c.eax = R32(c.ecx + 0xD4u);  // 002CF83A mov eax, [ecx+0xD4]
    if ((((c.eax >> 8) & 0xFF) & 0x2u) != 0) {  // 002CF843 jz 0x002CF853
        c.eax = R32(c.ecx + 0x134u);  // 002CF845 mov eax, [ecx+0x134]
        Push(c, c.eax);  // 002CF84B push eax
        c.edx = 0x1u;  // 002CF84C mov edx, 0x01
        goto loc_002CF85C;  // 002CF851 jmp 0x002CF85C
    }
    c.edx = R32(c.ecx + 0x134u);  // 002CF853 mov edx, [ecx+0x134]
    Push(c, c.edx);  // 002CF859 push edx
    c.edx = 0u;  // 002CF85A xor edx, edx
loc_002CF85C:
    c.eax = c.ecx + 0xF0u;  // 002CF85C lea eax, [ecx+0xF0]
    c.ecx = c.ecx + 0xE0u;  // 002CF862 add ecx, 0xE0
    Push(c, c.ecx);  // 002CF868 push ecx
    CallAt(c, 0x002CCC50, 0x002CF86E);  // 002CF869 call 0x002CCC50
    c.esp = c.esp + 0x8u;  // 002CF86E add esp, 0x08
loc_002CF871:
    return Ret(c);  // 002CF871 ret
}

// SV_TraceStaticModels_r (002D5130)
// SV_TraceStaticModels_r: a trace (tw: fraction +0x20, contents mask +0x40, start +0x50, end +0x60) through the static
// model sector tree from node (axis +0, contents +4, the split +0xc, models +0x14, children +0x1c/+0x20) for the
// segment p1..p2 with fractions f1, f2. Nothing once f1 reaches the trace's fraction or the node's contents miss the
// mask. A segment on one side goes down that side; one that crosses is split there (the middle point packed, its
// fraction in single precision) and goes down the near side, then the far side. Then the node's models (linked by
// +0xdc, their contents in the record at +0x68): one whose bounds (+0xa0, +0xac) the trace can reach is traced
// (SV_TraceStaticModel). Its calls and the frames below them go where the game's do
void SV_TraceStaticModels_r(X86Context& c) {
    uint32_t ua = 0;
    float fa = 0, fb = 0;
    Push(c, c.ebp);  // 002D5130 push ebp
    c.ebp = c.esp;  // 002D5131 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 002D5133 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x44u;  // 002D5136 sub esp, 0x44
    LoadSS(c, 2, R32(c.ebp + 0x10u));  // 002D5139 movss xmm2, dword ptr [ebp+0x10]
    Push(c, c.ebx);  // 002D513E push ebx
    c.ebx = R32(c.ebp + 0x8u);  // 002D513F mov ebx, [ebp+0x08]
    fa = c.xmm[2].f[0]; fb = F(c.ebx + 0x20u);
    Push(c, c.esi);  // 002D5146 push esi
    Push(c, c.edi);  // 002D5147 push edi
    if (fa >= fb) goto loc_002D530A;  // 002D5148 jnb 0x002D530A
    c.esi = R32(c.ebp + 0xCu);  // 002D514E mov esi, [ebp+0x0C]
    c.eax = R32(c.esi + 0x4u);  // 002D5151 mov eax, [esi+0x04]
    if ((R32(c.ebx + 0x40u) & c.eax) == 0) goto loc_002D530A;  // 002D5157 jz 0x002D530A
    c.eax = R32(c.esi);  // 002D515D mov eax, [esi]
    c.ecx = R32(c.ebp + 0x18u);  // 002D515F mov ecx, [ebp+0x18]
    c.edi = R32(c.ebp + 0x1Cu);  // 002D5162 mov edi, [ebp+0x1C]
    c.xmm[3] = X86Xmm{};  // 002D5165 xorps xmm3, xmm3
    c.eax = c.eax << 2u;  // 002D5168 shl eax, 0x02
    LoadSS(c, 1, R32(c.eax + c.ecx * 1));  // 002D516B movss xmm1, dword ptr [eax+ecx*1]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esi + 0xCu);  // 002D5170 subss xmm1, [esi+0x0C]
    fa = c.xmm[1].f[0]; fb = c.xmm[3].f[0];
    LoadSS(c, 0, R32(c.eax + c.edi * 1));  // 002D5178 movss xmm0, dword ptr [eax+edi*1]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esi + 0xCu);  // 002D517D subss xmm0, [esi+0x0C]
    if (!(fa >= fb)) goto loc_002D51A5;  // 002D5182 jb 0x002D51A5
    if (!(c.xmm[0].f[0] >= c.xmm[3].f[0])) goto loc_002D51A5;  // 002D5187 jb 0x002D51A5
    c.edx = R32(c.ebp + 0x10u);  // 002D5189 mov edx, [ebp+0x10]
    c.eax = R32(c.esi + 0x1Cu);  // 002D518C mov eax, [esi+0x1C]
    Push(c, c.edi);  // 002D518F push edi
    Push(c, c.ecx);  // 002D5190 push ecx
    c.ecx = R32(c.ebp + 0x14u);  // 002D5191 mov ecx, [ebp+0x14]
    Push(c, c.ecx);  // 002D5194 push ecx
    Push(c, c.edx);  // 002D5195 push edx
    Push(c, c.eax);  // 002D5196 push eax
    Push(c, c.ebx);  // 002D5197 push ebx
    CallAt(c, 0x002D5130, 0x002D519D);  // 002D5198 call 0x002D5130
    c.esp = c.esp + 0x18u;  // 002D519D add esp, 0x18
    goto loc_002D5288;  // 002D51A0 jmp 0x002D5288
loc_002D51A5:
    if (!(c.xmm[3].f[0] >= c.xmm[1].f[0])) goto loc_002D51CB;  // 002D51A8 jb 0x002D51CB
    if (!(c.xmm[3].f[0] >= c.xmm[0].f[0])) goto loc_002D51CB;  // 002D51AD jb 0x002D51CB
    c.edx = R32(c.ebp + 0x10u);  // 002D51AF mov edx, [ebp+0x10]
    c.eax = R32(c.esi + 0x20u);  // 002D51B2 mov eax, [esi+0x20]
    Push(c, c.edi);  // 002D51B5 push edi
    Push(c, c.ecx);  // 002D51B6 push ecx
    c.ecx = R32(c.ebp + 0x14u);  // 002D51B7 mov ecx, [ebp+0x14]
    Push(c, c.ecx);  // 002D51BA push ecx
    Push(c, c.edx);  // 002D51BB push edx
    Push(c, c.eax);  // 002D51BC push eax
    Push(c, c.ebx);  // 002D51BD push ebx
    CallAt(c, 0x002D5130, 0x002D51C3);  // 002D51BE call 0x002D5130
    c.esp = c.esp + 0x18u;  // 002D51C3 add esp, 0x18
    goto loc_002D5288;  // 002D51C6 jmp 0x002D5288
loc_002D51CB:
    fa = c.xmm[3].f[0]; fb = c.xmm[1].f[0];
    c.xmm[4] = c.xmm[1];  // 002D51CE movaps xmm4, xmm1
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[0].f[0];  // 002D51D1 subss xmm4, xmm0
    c.edx = c.ecx;  // 002D51D5 mov edx, ecx
    c.eax = R32(c.edx);  // 002D51D7 mov eax, [edx]
    W32(c.esp + 0x20u, c.eax);  // 002D51D9 mov [esp+0x20], eax
    c.eax = R32(c.edx + 0x4u);  // 002D51DD mov eax, [edx+0x04]
    c.xmm[0] = c.xmm[1];  // 002D51E0 movaps xmm0, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[4].f[0];  // 002D51E3 divss xmm0, xmm4
    LoadSS(c, 4, R32(c.ebp + 0x14u));  // 002D51E7 movss xmm4, dword ptr [ebp+0x14]
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[2].f[0];  // 002D51EC subss xmm4, xmm2
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[0].f[0]);  // 002D51F0 mulss xmm4, xmm0
    c.xmm[4].f[0] = AddSS(c.xmm[4].f[0], c.xmm[2].f[0]);  // 002D51F4 addss xmm4, xmm2
    c.xmm[2] = M128(c.edi);  // 002D51F8 movaps xmm2, [edi]
    W32(c.esp + 0x24u, c.eax);  // 002D51FB mov [esp+0x24], eax
    c.eax = R32(c.edx + 0x8u);  // 002D51FF mov eax, [edx+0x08]
    c.edx = R32(c.edx + 0xCu);  // 002D5202 mov edx, [edx+0x0C]
    W32(c.esp + 0x1Cu, c.xmm[4].u[0]);  // 002D5205 movss [esp+0x1C], xmm4
    c.xmm[4] = M128(c.ecx);  // 002D520B movaps xmm4, [ecx]
    SubPs(c.xmm[2], c.xmm[4]);  // 002D520E subps xmm2, xmm4
    c.xmm[0].u[0] = c.xmm[0].u[0];  // 002D5211 movss xmm0, xmm0
    ShufPs(c.xmm[0], c.xmm[0], 0x00u);  // 002D5215 shufps xmm0, xmm0, 0x00
    MulPs(c.xmm[0], c.xmm[2]);  // 002D5219 mulps xmm0, xmm2
    W32(c.esp + 0x28u, c.eax);  // 002D521C mov [esp+0x28], eax
    W32(c.esp + 0x2Cu, c.edx);  // 002D5220 mov [esp+0x2C], edx
    c.xmm[2] = M128(c.esp + 0x20u);  // 002D5224 movaps xmm2, [esp+0x20]
    AddPs(c.xmm[2], c.xmm[0]);  // 002D5229 addps xmm2, xmm0
    M128(c.esp + 0x20u) = c.xmm[2];  // 002D522C movaps [esp+0x20], xmm2
    W32(c.esp + 0x18u, 0x1u);  // 002D5231 mov dword ptr [esp+0x18], 0x01
    if (!(fa > fb)) {  // 002D5239 jnbe 0x002D5243
        W32(c.esp + 0x18u, 0x0u);  // 002D523B mov dword ptr [esp+0x18], 0x00
    }
    c.edx = R32(c.ebp + 0x10u);  // 002D5243 mov edx, [ebp+0x10]
    c.eax = c.esp + 0x20u;  // 002D5246 lea eax, [esp+0x20]
    Push(c, c.eax);  // 002D524A push eax
    c.eax = R32(c.esp + 0x1Cu);  // 002D524B mov eax, [esp+0x1C]
    Push(c, c.ecx);  // 002D524F push ecx
    c.ecx = R32(c.esp + 0x24u);  // 002D5250 mov ecx, [esp+0x24]
    Push(c, c.ecx);  // 002D5254 push ecx
    c.ecx = R32(c.esi + c.eax * 4 + 0x1Cu);  // 002D5255 mov ecx, [esi+eax*4+0x1C]
    Push(c, c.edx);  // 002D5259 push edx
    Push(c, c.ecx);  // 002D525A push ecx
    Push(c, c.ebx);  // 002D525B push ebx
    CallAt(c, 0x002D5130, 0x002D5261);  // 002D525C call 0x002D5130
    c.eax = R32(c.ebp + 0x14u);  // 002D5261 mov eax, [ebp+0x14]
    c.ecx = R32(c.esp + 0x34u);  // 002D5264 mov ecx, [esp+0x34]
    Push(c, c.edi);  // 002D5268 push edi
    c.edi = R32(c.esp + 0x34u);  // 002D5269 mov edi, [esp+0x34]
    c.edx = c.esp + 0x3Cu;  // 002D526D lea edx, [esp+0x3C]
    Push(c, c.edx);  // 002D5271 push edx
    Push(c, c.eax);  // 002D5272 push eax
    c.edx = 0x8u;  // 002D5273 mov edx, 0x08
    c.edx = c.edx - c.edi;  // 002D5278 sub edx, edi
    c.eax = R32(c.esi + c.edx * 4);  // 002D527A mov eax, [esi+edx*4]
    Push(c, c.ecx);  // 002D527D push ecx
    Push(c, c.eax);  // 002D527E push eax
    Push(c, c.ebx);  // 002D527F push ebx
    CallAt(c, 0x002D5130, 0x002D5285);  // 002D5280 call 0x002D5130
    c.esp = c.esp + 0x30u;  // 002D5285 add esp, 0x30
loc_002D5288:
    c.esi = R32(c.esi + 0x14u);  // 002D5288 mov esi, [esi+0x14]
    ua = c.esi;
    W32(c.esp + 0x18u, c.esi);  // 002D528D mov [esp+0x18], esi
    if (ua == 0) goto loc_002D530A;  // 002D5291 jz 0x002D530A
    goto loc_002D52A0;  // 002D5293 jmp 0x002D52A0
loc_002D5295:
    c.esi = R32(c.esp + 0x18u);  // 002D5295 mov esi, [esp+0x18]
    // 002D5299 lea esp, [esp] (filler)
loc_002D52A0:
    c.ecx = R32(c.esi + 0x68u);  // 002D52A0 mov ecx, [esi+0x68]
    c.eax = R32(c.ebx + 0x40u);  // 002D52A3 mov eax, [ebx+0x40]
    if ((R32(c.ecx + 0x40u) & c.eax) != 0) {  // 002D52A9 jz 0x002D52FC
        c.xmm[0] = M128(c.esi + 0xACu);  // 002D52AB movups xmm0, [esi+0xAC]
        LoadSS(c, 4, R32(c.ebx + 0x20u));  // 002D52B2 movss xmm4, dword ptr [ebx+0x20]
        c.eax = c.ebx + 0x50u;  // 002D52B7 lea eax, [ebx+0x50]
        M128(c.esp + 0x30u) = c.xmm[0];  // 002D52BA movaps [esp+0x30], xmm0
        c.xmm[0] = M128(c.esi + 0xA0u);  // 002D52BF movups xmm0, [esi+0xA0]
        Push(c, c.eax);  // 002D52C6 push eax
        c.esi = c.ebx + 0x60u;  // 002D52C7 lea esi, [ebx+0x60]
        c.edi = c.esp + 0x34u;  // 002D52CA lea edi, [esp+0x34]
        c.eax = c.esp + 0x44u;  // 002D52CE lea eax, [esp+0x44]
        M128(c.esp + 0x44u) = c.xmm[0];  // 002D52D2 movaps [esp+0x44], xmm0
        CallAt(c, 0x002C0F60, 0x002D52DC);  // 002D52D7 call 0x002C0F60
        c.esp = c.esp + 0x4u;  // 002D52DC add esp, 0x04
        if (c.eax == 0) {  // 002D52E1 jnz 0x002D52F8
            c.eax = R32(c.ebx + 0x40u);  // 002D52E3 mov eax, [ebx+0x40]
            c.ecx = R32(c.esp + 0x18u);  // 002D52E6 mov ecx, [esp+0x18]
            Push(c, c.eax);  // 002D52EA push eax
            Push(c, c.esi);  // 002D52EB push esi
            Push(c, c.ebx);  // 002D52EC push ebx
            c.eax = c.ebx + 0x50u;  // 002D52ED lea eax, [ebx+0x50]
            CallAt(c, 0x002CC880, 0x002D52F5);  // 002D52F0 call 0x002CC880
            c.esp = c.esp + 0xCu;  // 002D52F5 add esp, 0x0C
        }
        c.esi = R32(c.esp + 0x18u);  // 002D52F8 mov esi, [esp+0x18]
    }
    c.esi = R32(c.esi + 0xDCu);  // 002D52FC mov esi, [esi+0xDC]
    ua = c.esi;
    W32(c.esp + 0x18u, c.esi);  // 002D5304 mov [esp+0x18], esi
    if (ua != 0) goto loc_002D5295;  // 002D5308 jnz 0x002D5295
loc_002D530A:
    c.edi = Pop(c);  // 002D530A pop edi
    c.esi = Pop(c);  // 002D530B pop esi
    c.ebx = Pop(c);  // 002D530C pop ebx
    c.esp = c.ebp;  // 002D530D mov esp, ebp
    c.ebp = Pop(c);  // 002D530F pop ebp
    return Ret(c);  // 002D5310 ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(00299F00) { decomp::exact::RadiusFromBounds(ctx); }
DECOMP_FUNC(002AF350) { decomp::exact::SV_WriteSnapshotToClient(ctx); }
DECOMP_FUNC(002AF3D0) { decomp::exact::SV_AddServerCommand(ctx); }
DECOMP_FUNC(002BA910) { decomp::exact::SV_LinkStaticModelToSector(ctx); }
DECOMP_FUNC(002BA9D0) { decomp::exact::SV_LinkToSector(ctx); }
DECOMP_FUNC(002CF830) { decomp::exact::SV_ClipHandleForEntity(ctx); }
DECOMP_FUNC(002D5130) { decomp::exact::SV_TraceStaticModels_r(ctx); }
