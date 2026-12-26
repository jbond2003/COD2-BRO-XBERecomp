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

// fstp dword [a]: st0 stored as a float and popped
inline void FstpF(X86Context& c, uint32_t a) {
    kernel::G<float>(a) = float(ST(c, 0));
    x87_pop(c);
}

inline X86Xmm& M128(uint32_t a) { return kernel::G<X86Xmm>(a); }

// S_AmbientPlay (002CE370)
// the ambient track (`fade`, eax: handle +4, volume +8, level +0x10, target +0x14, time +0x18, state +0x1c) started
// as the alias `name` (edx) fading in over `time`: an old track still playing is set fading out (state 2), the alias
// started on the music channel (0x95f4c4, 0x2c30a0) with no origin, and its voice volume set to the alias volume
// (0xc59b0, param 0) times the track's volume and level (x87), times the voice's own scale (+0x1c, 0xc44f0). Nothing
// while ambients are off (0x96d968) or with no name. eax as the code leaves it
void S_AmbientPlay(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 002CE370 push ebp
    c.ebp = c.esp;  // 002CE371 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 002CE373 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x24u;  // 002CE376 sub esp, 0x24
    Push(c, c.ebx);  // 002CE379 push ebx
    Push(c, c.esi);  // 002CE37A push esi
    c.esi = c.eax;  // 002CE37B mov esi, eax
    c.eax = R32(0x96D968u);  // 002CE37D mov eax, [0x0096D968]
    ua = c.eax;
    Push(c, c.edi);  // 002CE384 push edi
    if (ua != 0) goto loc_002CE514;  // 002CE385 jnz 0x002CE514
    if (c.edx == 0) goto loc_002CE514;  // 002CE38D jz 0x002CE514
    c.ecx = R32(c.esi + 0x4u);  // 002CE393 mov ecx, [esi+0x04]
    c.edi = c.esi + 0x4u;  // 002CE396 lea edi, [esi+0x04]
    c.eax = c.ecx;  // 002CE399 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002CE39B and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x200u)) goto loc_002CE3D4;  // 002CE3A5 jnl 0x002CE3D4
    c.ebx = R32(c.eax * 8 + 0x962864u);  // 002CE3A7 mov ebx, [eax*8+0x962864]
    c.ecx = c.ecx >> 12u;  // 002CE3AE shr ecx, 0x0C
    if (c.ecx != c.ebx) goto loc_002CE3D4;  // 002CE3B3 jnz 0x002CE3D4
    c.ecx = R32(c.eax * 8 + 0x962860u);  // 002CE3B5 mov ecx, [eax*8+0x962860]
    if (c.ecx == 0) goto loc_002CE3D4;  // 002CE3BE jz 0x002CE3D4
    c.xmm[0] = X86Xmm{};  // 002CE3C0 xorps xmm0, xmm0
    W32(c.esi + 0x1Cu, 0x2u);  // 002CE3C3 mov dword ptr [esi+0x1C], 0x02
    W32(c.esi + 0x14u, c.xmm[0].u[0]);  // 002CE3CA movss [esi+0x14], xmm0
    W32(c.esi + 0x18u, c.xmm[0].u[0]);  // 002CE3CF movss [esi+0x18], xmm0
loc_002CE3D4:
    c.eax = R32(0x82E110u);  // 002CE3D4 mov eax, [0x0082E110]
    c.ecx = R32(0x82E114u);  // 002CE3D9 mov ecx, [0x0082E114]
    W32(c.esp + 0x10u, c.eax);  // 002CE3DF mov [esp+0x10], eax
    c.eax = R32(0x82E118u);  // 002CE3E3 mov eax, [0x0082E118]
    W32(c.esp + 0x14u, c.ecx);  // 002CE3E8 mov [esp+0x14], ecx
    c.ecx = R32(0x82E11Cu);  // 002CE3EC mov ecx, [0x0082E11C]
    W32(c.esp + 0x18u, c.eax);  // 002CE3F2 mov [esp+0x18], eax
    c.eax = R32(0x82E290u);  // 002CE3F6 mov eax, [0x0082E290]
    W32(c.esp + 0x1Cu, c.ecx);  // 002CE3FB mov [esp+0x1C], ecx
    c.ecx = R32(0x82E294u);  // 002CE3FF mov ecx, [0x0082E294]
    W32(c.esp + 0x20u, c.eax);  // 002CE405 mov [esp+0x20], eax
    c.eax = R32(0x82E298u);  // 002CE409 mov eax, [0x0082E298]
    W32(c.esp + 0x24u, c.ecx);  // 002CE40E mov [esp+0x24], ecx
    c.ecx = R32(0x82E29Cu);  // 002CE412 mov ecx, [0x0082E29C]
    W32(c.esp + 0x28u, c.eax);  // 002CE418 mov [esp+0x28], eax
    c.eax = R32(0x95F4C4u);  // 002CE41C mov eax, [0x0095F4C4]
    Push(c, c.edx);  // 002CE421 push edx
    W32(c.esp + 0x30u, c.ecx);  // 002CE422 mov [esp+0x30], ecx
    c.ebx = 0u;  // 002CE426 xor ebx, ebx
    W32(c.esp + 0x10u, c.eax);  // 002CE428 mov [esp+0x10], eax
    CallAt(c, 0x000C5810, 0x002CE431);  // 002CE42C call 0x000C5810
    c.esp = c.esp + 0x4u;  // 002CE431 add esp, 0x04
    if (c.eax == 0xFFFFFFFFu) {  // 002CE437 jnz 0x002CE43D
        c.ecx = 0u;  // 002CE439 xor ecx, ecx
        goto loc_002CE472;  // 002CE43B jmp 0x002CE472
    }
    Push(c, 0xBF800000u);  // 002CE43D push 0xBF800000
    Push(c, 0xBF800000u);  // 002CE442 push 0xBF800000
    Push(c, 0xBF800000u);  // 002CE447 push 0xBF800000
    Push(c, 0xBF800000u);  // 002CE44C push 0xBF800000
    c.ecx = c.esp + 0x20u;  // 002CE451 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 002CE455 push ecx
    c.edx = c.esp + 0x34u;  // 002CE456 lea edx, [esp+0x34]
    Push(c, c.edx);  // 002CE45A push edx
    Push(c, 0x0u);  // 002CE45B push 0x00
    Push(c, 0x1u);  // 002CE45D push 0x01
    Push(c, c.ebx);  // 002CE45F push ebx
    c.ecx = c.esp + 0x30u;  // 002CE460 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 002CE464 push ecx
    c.ecx = R32(c.esp + 0x34u);  // 002CE465 mov ecx, [esp+0x34]
    CallAt(c, 0x002C30A0, 0x002CE46E);  // 002CE469 call 0x002C30A0
    c.ecx = R32(c.esp + 0xCu);  // 002CE46E mov ecx, [esp+0x0C]
loc_002CE472:
    c.xmm[0] = X86Xmm{};  // 002CE472 xorps xmm0, xmm0
    LoadSS(c, 1, R32(c.ebp + 0x8u));  // 002CE475 movss xmm1, dword ptr [ebp+0x08]
    c.eax = c.ecx;  // 002CE47A mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002CE47C and eax, 0xFFF
    ua = c.eax; ub = 0x200u;
    W32(c.edi, c.ecx);  // 002CE486 mov [edi], ecx
    W32(c.esi + 0x10u, c.xmm[0].u[0]);  // 002CE488 movss [esi+0x10], xmm0
    W32(c.esi + 0x1Cu, 0x1u);  // 002CE48D mov dword ptr [esi+0x1C], 0x01
    W32(c.esi + 0x14u, c.xmm[1].u[0]);  // 002CE494 movss [esi+0x14], xmm1
    W32(c.esi + 0x18u, c.xmm[0].u[0]);  // 002CE499 movss [esi+0x18], xmm0
    if (int32_t(ua) >= int32_t(ub)) goto loc_002CE514;  // 002CE49E jnl 0x002CE514
    c.edx = R32(c.eax * 8 + 0x962864u);  // 002CE4A0 mov edx, [eax*8+0x962864]
    c.ecx = c.ecx >> 12u;  // 002CE4A7 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002CE514;  // 002CE4AC jnz 0x002CE514
    c.ecx = R32(c.eax * 8 + 0x962860u);  // 002CE4AE mov ecx, [eax*8+0x962860]
    if (c.ecx == 0) goto loc_002CE514;  // 002CE4B7 jz 0x002CE514
    c.eax = c.edi;  // 002CE4B9 mov eax, edi
    CallAt(c, 0x00013890, 0x002CE4C0);  // 002CE4BB call 0x00013890
    c.edx = R32(c.eax + 0x4u);  // 002CE4C0 mov edx, [eax+0x04]
    Push(c, 0x3F800000u);  // 002CE4C3 push 0x3F800000
    Push(c, 0x0u);  // 002CE4C8 push 0x00
    Push(c, c.edx);  // 002CE4CA push edx
    CallAt(c, 0x000C59B0, 0x002CE4D0);  // 002CE4CB call 0x000C59B0
    { uint32_t ea = (uint32_t)(c.esi + 0x8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002CE4D0 fmul [esi+0x08]
    c.esp = c.esp + 0xCu;  // 002CE4D3 add esp, 0x0C
    c.eax = c.edi;  // 002CE4D6 mov eax, edi
    { uint32_t ea = (uint32_t)(c.esi + 0x10u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002CE4D8 fmul [esi+0x10]
    FstpF(c, c.esp + 0xCu);  // 002CE4DB fstp [esp+0x0C]
    CallAt(c, 0x00013890, 0x002CE4E4);  // 002CE4DF call 0x00013890
    c.esi = c.eax;  // 002CE4E4 mov esi, eax
    c.eax = R32(c.esi);  // 002CE4E6 mov eax, [esi]
    if (c.eax == 0xFFFFFFFFu) goto loc_002CE514;  // 002CE4EB jz 0x002CE514
    LoadSS(c, 0, R32(c.esi + 0x1Cu));  // 002CE4ED movss xmm0, dword ptr [esi+0x1C]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0xCu));  // 002CE4F2 mulss xmm0, [esp+0x0C]
    Push(c, c.ecx);  // 002CE4F8 push ecx
    W32(c.esp, c.xmm[0].u[0]);  // 002CE4F9 movss [esp], xmm0
    Push(c, 0x0u);  // 002CE4FE push 0x00
    Push(c, c.eax);  // 002CE500 push eax
    CallAt(c, 0x000C44F0, 0x002CE506);  // 002CE501 call 0x000C44F0
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 002CE506 movss xmm0, dword ptr [esp+0x18]
    c.esp = c.esp + 0xCu;  // 002CE50C add esp, 0x0C
    W32(c.esi + 0x10u, c.xmm[0].u[0]);  // 002CE50F movss [esi+0x10], xmm0
loc_002CE514:
    c.edi = Pop(c);  // 002CE514 pop edi
    c.esi = Pop(c);  // 002CE515 pop esi
    c.ebx = Pop(c);  // 002CE516 pop ebx
    c.esp = c.ebp;  // 002CE517 mov esp, ebp
    c.ebp = Pop(c);  // 002CE519 pop ebp
    return Ret(c, 0x4);  // 002CE51A ret 0x04
}

// S_StopCrossfadeChannels (002CE6A0)
// the two crossfade handles (eax: +0, +4) stopped when live; eax as the code leaves it
void S_StopCrossfadeChannels(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 002CE6A0 push esi
    c.esi = c.eax;  // 002CE6A1 mov esi, eax
    c.ecx = R32(c.esi);  // 002CE6A3 mov ecx, [esi]
    c.eax = c.ecx;  // 002CE6A5 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002CE6A7 and eax, 0xFFF
    ua = c.eax; ub = 0x200u;
    Push(c, c.edi);  // 002CE6B1 push edi
    if (int32_t(ua) >= int32_t(ub)) goto loc_002CE6F9;  // 002CE6B2 jnl 0x002CE6F9
    c.edi = R32(c.eax * 8 + 0x962864u);  // 002CE6B4 mov edi, [eax*8+0x962864]
    c.edx = c.ecx;  // 002CE6BB mov edx, ecx
    c.edx = c.edx >> 12u;  // 002CE6BD shr edx, 0x0C
    if (c.edx != c.edi) goto loc_002CE6F9;  // 002CE6C2 jnz 0x002CE6F9
    c.edx = R32(c.eax * 8 + 0x962860u);  // 002CE6C4 mov edx, [eax*8+0x962860]
    if (c.edx == 0) goto loc_002CE6F9;  // 002CE6CD jz 0x002CE6F9
    c.eax = c.ecx;  // 002CE6CF mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002CE6D1 and eax, 0xFFF
    c.edi = 0u;  // 002CE6D6 xor edi, edi
    if (int32_t(c.eax) >= int32_t(0x200u)) goto loc_002CE6F4;  // 002CE6DD jnl 0x002CE6F4
    c.edx = R32(c.eax * 8 + 0x962864u);  // 002CE6DF mov edx, [eax*8+0x962864]
    c.ecx = c.ecx >> 12u;  // 002CE6E6 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002CE6F4;  // 002CE6EB jnz 0x002CE6F4
    c.edi = R32(c.eax * 8 + 0x962860u);  // 002CE6ED mov edi, [eax*8+0x962860]
loc_002CE6F4:
    CallAt(c, 0x002C3400, 0x002CE6F9);  // 002CE6F4 call 0x002C3400
loc_002CE6F9:
    c.ecx = R32(c.esi + 0x4u);  // 002CE6F9 mov ecx, [esi+0x04]
    c.eax = c.ecx;  // 002CE6FC mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002CE6FE and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x200u)) goto loc_002CE74F;  // 002CE708 jnl 0x002CE74F
    c.esi = R32(c.eax * 8 + 0x962864u);  // 002CE70A mov esi, [eax*8+0x962864]
    c.edx = c.ecx;  // 002CE711 mov edx, ecx
    c.edx = c.edx >> 12u;  // 002CE713 shr edx, 0x0C
    if (c.edx != c.esi) goto loc_002CE74F;  // 002CE718 jnz 0x002CE74F
    c.edx = R32(c.eax * 8 + 0x962860u);  // 002CE71A mov edx, [eax*8+0x962860]
    if (c.edx == 0) goto loc_002CE74F;  // 002CE723 jz 0x002CE74F
    c.eax = c.ecx;  // 002CE725 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002CE727 and eax, 0xFFF
    c.edi = 0u;  // 002CE72C xor edi, edi
    if (int32_t(c.eax) >= int32_t(0x200u)) goto loc_002CE74A;  // 002CE733 jnl 0x002CE74A
    c.edx = R32(c.eax * 8 + 0x962864u);  // 002CE735 mov edx, [eax*8+0x962864]
    c.ecx = c.ecx >> 12u;  // 002CE73C shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002CE74A;  // 002CE741 jnz 0x002CE74A
    c.edi = R32(c.eax * 8 + 0x962860u);  // 002CE743 mov edi, [eax*8+0x962860]
loc_002CE74A:
    CallAt(c, 0x002C3400, 0x002CE74F);  // 002CE74A call 0x002C3400
loc_002CE74F:
    c.edi = Pop(c);  // 002CE74F pop edi
    c.esi = Pop(c);  // 002CE750 pop esi
    return Ret(c);  // 002CE751 ret
}

// S_WaitForWaveBanks (002CE9C0)
// the wave bank sets of a manager (edi: count +8, 0x84 bytes each, six states from +0x30) waited for: the notifies
// checked (0x2c8f60, stdcall) until no state is 1 or 3; eax as the code leaves it
void S_WaitForWaveBanks(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.esi);  // 002CE9C0 push esi
loc_002CE9C1:
    Push(c, c.edi);  // 002CE9C1 push edi
    CallAt(c, 0x002C8F60, 0x002CE9C7);  // 002CE9C2 call 0x002C8F60
    c.ecx = R32(c.edi + 0x8u);  // 002CE9C7 mov ecx, [edi+0x08]
    ua = c.ecx;
    SetLow8(c.edx, 0x1u);  // 002CE9CC mov dl, 0x01
    if (int32_t(ua) <= 0) goto loc_002CEA3A;  // 002CE9CE jle 0x002CEA3A
    c.eax = c.edi + 0x34u;  // 002CE9D0 lea eax, [edi+0x34]
    c.esi = c.ecx;  // 002CE9D3 mov esi, ecx
loc_002CE9D5:
    c.ecx = R32(c.eax - 0x4u);  // 002CE9D5 mov ecx, [eax-0x04]
    if (c.ecx != 0x1u) {  // 002CE9DB jz 0x002CE9E2
        if (c.ecx != 0x3u) goto loc_002CE9E4;  // 002CE9E0 jnz 0x002CE9E4
    }
    SetLow8(c.edx, 0u);  // 002CE9E2 xor dl, dl
loc_002CE9E4:
    c.ecx = R32(c.eax);  // 002CE9E4 mov ecx, [eax]
    if (c.ecx != 0x1u) {  // 002CE9E9 jz 0x002CE9F0
        if (c.ecx != 0x3u) goto loc_002CE9F2;  // 002CE9EE jnz 0x002CE9F2
    }
    SetLow8(c.edx, 0u);  // 002CE9F0 xor dl, dl
loc_002CE9F2:
    c.ecx = R32(c.eax + 0x4u);  // 002CE9F2 mov ecx, [eax+0x04]
    if (c.ecx != 0x1u) {  // 002CE9F8 jz 0x002CE9FF
        if (c.ecx != 0x3u) goto loc_002CEA01;  // 002CE9FD jnz 0x002CEA01
    }
    SetLow8(c.edx, 0u);  // 002CE9FF xor dl, dl
loc_002CEA01:
    c.ecx = R32(c.eax + 0x8u);  // 002CEA01 mov ecx, [eax+0x08]
    if (c.ecx != 0x1u) {  // 002CEA07 jz 0x002CEA0E
        if (c.ecx != 0x3u) goto loc_002CEA10;  // 002CEA0C jnz 0x002CEA10
    }
    SetLow8(c.edx, 0u);  // 002CEA0E xor dl, dl
loc_002CEA10:
    c.ecx = R32(c.eax + 0xCu);  // 002CEA10 mov ecx, [eax+0x0C]
    if (c.ecx != 0x1u) {  // 002CEA16 jz 0x002CEA1D
        if (c.ecx != 0x3u) goto loc_002CEA1F;  // 002CEA1B jnz 0x002CEA1F
    }
    SetLow8(c.edx, 0u);  // 002CEA1D xor dl, dl
loc_002CEA1F:
    c.ecx = R32(c.eax + 0x10u);  // 002CEA1F mov ecx, [eax+0x10]
    if (c.ecx != 0x1u) {  // 002CEA25 jz 0x002CEA2C
        if (c.ecx != 0x3u) goto loc_002CEA2E;  // 002CEA2A jnz 0x002CEA2E
    }
    SetLow8(c.edx, 0u);  // 002CEA2C xor dl, dl
loc_002CEA2E:
    c.eax = c.eax + 0x84u;  // 002CEA2E add eax, 0x84
    c.esi = c.esi - 1u;  // 002CEA33 dec esi
    if (c.esi != 0) goto loc_002CE9D5;  // 002CEA34 jnz 0x002CE9D5
    if ((c.edx & 0xFF) == 0) goto loc_002CE9C1;  // 002CEA38 jz 0x002CE9C1
loc_002CEA3A:
    c.esi = Pop(c);  // 002CEA3A pop esi
    return Ret(c);  // 002CEA3B ret
}

// FXCmd_Type2AtOrigin (002EC280)
// an effect command of type 2 at an origin (eax: the command, its 16 bytes at +0x20): a local of the origin and the
// default vector (0x82e290) and the argument (the entity) in an aligned ebp frame, given to 0x2a6ab0. eax and xmm0
// as that leaves them; stdcall
void FXCmd_Type2AtOrigin(X86Context& c) {
    Push(c, c.ebp);  // 002EC280 push ebp
    c.ebp = c.esp;  // 002EC281 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 002EC283 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x30u;  // 002EC286 sub esp, 0x30
    c.edx = R32(0x82E294u);  // 002EC289 mov edx, [0x0082E294]
    c.ecx = R32(0x82E290u);  // 002EC28F mov ecx, [0x0082E290]
    c.xmm[0] = M128(c.eax + 0x20u);  // 002EC295 movups xmm0, [eax+0x20]
    W32(c.esp + 0x14u, c.edx);  // 002EC299 mov [esp+0x14], edx
    c.edx = R32(0x82E29Cu);  // 002EC29D mov edx, [0x0082E29C]
    W32(c.esp + 0x10u, c.ecx);  // 002EC2A3 mov [esp+0x10], ecx
    c.ecx = R32(0x82E298u);  // 002EC2A7 mov ecx, [0x0082E298]
    W32(c.esp + 0x1Cu, c.edx);  // 002EC2AD mov [esp+0x1C], edx
    W32(c.esp + 0x18u, c.ecx);  // 002EC2B1 mov [esp+0x18], ecx
    c.ecx = R32(c.ebp + 0x8u);  // 002EC2B5 mov ecx, [ebp+0x08]
    c.edx = c.esp;  // 002EC2B8 lea edx, [esp]
    Push(c, c.edx);  // 002EC2BB push edx
    M128(c.esp + 0x4u) = c.xmm[0];  // 002EC2BC movaps [esp+0x04], xmm0
    W32(c.esp + 0x24u, c.ecx);  // 002EC2C1 mov [esp+0x24], ecx
    CallAt(c, 0x002A6AB0, 0x002EC2CA);  // 002EC2C5 call 0x002A6AB0
    c.esp = c.esp + 0x4u;  // 002EC2CA add esp, 0x04
    c.esp = c.ebp;  // 002EC2CD mov esp, ebp
    c.ebp = Pop(c);  // 002EC2CF pop ebp
    return Ret(c, 0x4);  // 002EC2D0 ret 0x04
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(002CE370) { decomp::exact::S_AmbientPlay(ctx); }
DECOMP_FUNC(002CE6A0) { decomp::exact::S_StopCrossfadeChannels(ctx); }
DECOMP_FUNC(002CE9C0) { decomp::exact::S_WaitForWaveBanks(ctx); }
DECOMP_FUNC(002EC280) { decomp::exact::FXCmd_Type2AtOrigin(ctx); }
