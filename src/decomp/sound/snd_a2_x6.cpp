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

// S_SetHandleVolume (002BD140)
// a sound reference's (eax: two handles +0, +4 with scales +0xc, +0x10) volume (xmm0, kept +8) given to both its
// channels. eax as the code leaves it
void S_SetHandleVolume(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 002BD140 push ecx
    Push(c, c.esi);  // 002BD141 push esi
    c.esi = c.eax;  // 002BD142 mov esi, eax
    c.ecx = R32(c.esi);  // 002BD144 mov ecx, [esi]
    c.eax = c.ecx;  // 002BD146 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002BD148 and eax, 0xFFF
    ua = c.eax; ub = 0x200u;
    Push(c, c.edi);  // 002BD152 push edi
    W32(c.esi + 0x8u, c.xmm[0].u[0]);  // 002BD153 movss [esi+0x08], xmm0
    if (int32_t(ua) >= int32_t(ub)) goto loc_002BD218;  // 002BD158 jnl 0x002BD218
    c.edi = R32(c.eax * 8 + 0x962864u);  // 002BD15E mov edi, [eax*8+0x962864]
    c.edx = c.ecx;  // 002BD165 mov edx, ecx
    c.edx = c.edx >> 12u;  // 002BD167 shr edx, 0x0C
    if (c.edx != c.edi) goto loc_002BD218;  // 002BD16C jnz 0x002BD218
    c.edx = R32(c.eax * 8 + 0x962860u);  // 002BD172 mov edx, [eax*8+0x962860]
    if (c.edx == 0) goto loc_002BD218;  // 002BD17B jz 0x002BD218
    c.eax = c.ecx;  // 002BD181 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002BD183 and eax, 0xFFF
    c.edx = 0u;  // 002BD188 xor edx, edx
    if (int32_t(c.eax) >= int32_t(0x200u)) goto loc_002BD1A6;  // 002BD18F jnl 0x002BD1A6
    c.edi = R32(c.eax * 8 + 0x962864u);  // 002BD191 mov edi, [eax*8+0x962864]
    c.ecx = c.ecx >> 12u;  // 002BD198 shr ecx, 0x0C
    if (c.ecx != c.edi) goto loc_002BD1A6;  // 002BD19D jnz 0x002BD1A6
    c.edx = R32(c.eax * 8 + 0x962860u);  // 002BD19F mov edx, [eax*8+0x962860]
loc_002BD1A6:
    c.eax = R32(c.edx + 0x4u);  // 002BD1A6 mov eax, [edx+0x04]
    Push(c, 0x3F800000u);  // 002BD1A9 push 0x3F800000
    Push(c, 0x0u);  // 002BD1AE push 0x00
    Push(c, c.eax);  // 002BD1B0 push eax
    CallAt(c, 0x000C59B0, 0x002BD1B6);  // 002BD1B1 call 0x000C59B0
    c.ecx = R32(c.esi);  // 002BD1B6 mov ecx, [esi]
    { uint32_t ea = (uint32_t)(c.esi + 0xCu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002BD1B8 fmul [esi+0x0C]
    c.eax = c.ecx;  // 002BD1BB mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002BD1BD and eax, 0xFFF
    { uint32_t ea = (uint32_t)(c.esi + 0x8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002BD1C2 fmul [esi+0x08]
    c.esp = c.esp + 0xCu;  // 002BD1C5 add esp, 0x0C
    c.edi = 0u;  // 002BD1C8 xor edi, edi
    ua = c.eax; ub = 0x200u;
    FstpF(c, c.esp + 0x8u);  // 002BD1CF fstp [esp+0x08]
    if (int32_t(ua) >= int32_t(ub)) goto loc_002BD1EA;  // 002BD1D3 jnl 0x002BD1EA
    c.edx = R32(c.eax * 8 + 0x962864u);  // 002BD1D5 mov edx, [eax*8+0x962864]
    c.ecx = c.ecx >> 12u;  // 002BD1DC shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002BD1EA;  // 002BD1E1 jnz 0x002BD1EA
    c.edi = R32(c.eax * 8 + 0x962860u);  // 002BD1E3 mov edi, [eax*8+0x962860]
loc_002BD1EA:
    c.eax = R32(c.edi);  // 002BD1EA mov eax, [edi]
    if (c.eax == 0xFFFFFFFFu) goto loc_002BD218;  // 002BD1EF jz 0x002BD218
    LoadSS(c, 0, R32(c.edi + 0x1Cu));  // 002BD1F1 movss xmm0, dword ptr [edi+0x1C]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x8u));  // 002BD1F6 mulss xmm0, [esp+0x08]
    Push(c, c.ecx);  // 002BD1FC push ecx
    W32(c.esp, c.xmm[0].u[0]);  // 002BD1FD movss [esp], xmm0
    Push(c, 0x0u);  // 002BD202 push 0x00
    Push(c, c.eax);  // 002BD204 push eax
    CallAt(c, 0x000C44F0, 0x002BD20A);  // 002BD205 call 0x000C44F0
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 002BD20A movss xmm0, dword ptr [esp+0x14]
    c.esp = c.esp + 0xCu;  // 002BD210 add esp, 0x0C
    W32(c.edi + 0x10u, c.xmm[0].u[0]);  // 002BD213 movss [edi+0x10], xmm0
loc_002BD218:
    c.ecx = R32(c.esi + 0x4u);  // 002BD218 mov ecx, [esi+0x04]
    c.eax = c.ecx;  // 002BD21B mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002BD21D and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x200u)) goto loc_002BD2E8;  // 002BD227 jnl 0x002BD2E8
    c.edi = R32(c.eax * 8 + 0x962864u);  // 002BD22D mov edi, [eax*8+0x962864]
    c.edx = c.ecx;  // 002BD234 mov edx, ecx
    c.edx = c.edx >> 12u;  // 002BD236 shr edx, 0x0C
    if (c.edx != c.edi) goto loc_002BD2E8;  // 002BD23B jnz 0x002BD2E8
    c.edx = R32(c.eax * 8 + 0x962860u);  // 002BD241 mov edx, [eax*8+0x962860]
    if (c.edx == 0) goto loc_002BD2E8;  // 002BD24A jz 0x002BD2E8
    c.eax = c.ecx;  // 002BD250 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002BD252 and eax, 0xFFF
    c.edx = 0u;  // 002BD257 xor edx, edx
    if (int32_t(c.eax) >= int32_t(0x200u)) goto loc_002BD275;  // 002BD25E jnl 0x002BD275
    c.edi = R32(c.eax * 8 + 0x962864u);  // 002BD260 mov edi, [eax*8+0x962864]
    c.ecx = c.ecx >> 12u;  // 002BD267 shr ecx, 0x0C
    if (c.ecx != c.edi) goto loc_002BD275;  // 002BD26C jnz 0x002BD275
    c.edx = R32(c.eax * 8 + 0x962860u);  // 002BD26E mov edx, [eax*8+0x962860]
loc_002BD275:
    c.eax = R32(c.edx + 0x4u);  // 002BD275 mov eax, [edx+0x04]
    Push(c, 0x3F800000u);  // 002BD278 push 0x3F800000
    Push(c, 0x0u);  // 002BD27D push 0x00
    Push(c, c.eax);  // 002BD27F push eax
    CallAt(c, 0x000C59B0, 0x002BD285);  // 002BD280 call 0x000C59B0
    { uint32_t ea = (uint32_t)(c.esi + 0x10u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002BD285 fmul [esi+0x10]
    c.esp = c.esp + 0xCu;  // 002BD288 add esp, 0x0C
    c.edi = 0u;  // 002BD28B xor edi, edi
    { uint32_t ea = (uint32_t)(c.esi + 0x8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002BD28D fmul [esi+0x08]
    c.esi = R32(c.esi + 0x4u);  // 002BD290 mov esi, [esi+0x04]
    c.eax = c.esi;  // 002BD293 mov eax, esi
    c.eax = c.eax & 0xFFFu;  // 002BD295 and eax, 0xFFF
    ua = c.eax; ub = 0x200u;
    FstpF(c, c.esp + 0x8u);  // 002BD29F fstp [esp+0x08]
    if (int32_t(ua) >= int32_t(ub)) goto loc_002BD2BA;  // 002BD2A3 jnl 0x002BD2BA
    c.ecx = R32(c.eax * 8 + 0x962864u);  // 002BD2A5 mov ecx, [eax*8+0x962864]
    c.esi = c.esi >> 12u;  // 002BD2AC shr esi, 0x0C
    if (c.esi != c.ecx) goto loc_002BD2BA;  // 002BD2B1 jnz 0x002BD2BA
    c.edi = R32(c.eax * 8 + 0x962860u);  // 002BD2B3 mov edi, [eax*8+0x962860]
loc_002BD2BA:
    c.eax = R32(c.edi);  // 002BD2BA mov eax, [edi]
    if (c.eax == 0xFFFFFFFFu) goto loc_002BD2E8;  // 002BD2BF jz 0x002BD2E8
    LoadSS(c, 0, R32(c.edi + 0x1Cu));  // 002BD2C1 movss xmm0, dword ptr [edi+0x1C]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x8u));  // 002BD2C6 mulss xmm0, [esp+0x08]
    Push(c, c.ecx);  // 002BD2CC push ecx
    W32(c.esp, c.xmm[0].u[0]);  // 002BD2CD movss [esp], xmm0
    Push(c, 0x0u);  // 002BD2D2 push 0x00
    Push(c, c.eax);  // 002BD2D4 push eax
    CallAt(c, 0x000C44F0, 0x002BD2DA);  // 002BD2D5 call 0x000C44F0
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 002BD2DA movss xmm0, dword ptr [esp+0x14]
    c.esp = c.esp + 0xCu;  // 002BD2E0 add esp, 0x0C
    W32(c.edi + 0x10u, c.xmm[0].u[0]);  // 002BD2E3 movss [edi+0x10], xmm0
loc_002BD2E8:
    c.edi = Pop(c);  // 002BD2E8 pop edi
    c.esi = Pop(c);  // 002BD2E9 pop esi
    c.ecx = Pop(c);  // 002BD2EA pop ecx
    return Ret(c);  // 002BD2EB ret
}

// S_AllocChannelHandle (002BD3B0)
// a free channel (its voice +0 -1) of the 0x200 at `channels` (ecx) given a new sound handle (+0x24, from the pool at
// 0x962820 by 0x1ee70; the old one given back first, the pool's entry pointed at the channel); eax its index, -1 when
// none is free
void S_AllocChannelHandle(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 002BD3B0 push ecx
    Push(c, c.edi);  // 002BD3B1 push edi
    c.edi = 0u;  // 002BD3B2 xor edi, edi
    c.eax = c.ecx;  // 002BD3B4 mov eax, ecx
loc_002BD3B6:
    if (R32(c.eax) != 0xFFFFFFFFu) {  // 002BD3B9 jz 0x002BD3CD
        c.edi = c.edi + 1u;  // 002BD3BB inc edi
        c.eax = c.eax + 0x30u;  // 002BD3BC add eax, 0x30
        if (c.edi < 0x200u) goto loc_002BD3B6;  // 002BD3C5 jb 0x002BD3B6
        c.eax = c.eax | 0xFFFFFFFFu;  // 002BD3C7 or eax, 0xFFFFFFFF
        c.edi = Pop(c);  // 002BD3CA pop edi
        c.ecx = Pop(c);  // 002BD3CB pop ecx
        return Ret(c);  // 002BD3CC ret
    }
    c.eax = c.edi + c.edi * 2;  // 002BD3CD lea eax, [edi+edi*2]
    Push(c, c.ebx);  // 002BD3D0 push ebx
    c.eax = c.eax << 4u;  // 002BD3D1 shl eax, 0x04
    Push(c, c.esi);  // 002BD3D4 push esi
    c.esi = c.eax + c.ecx * 1;  // 002BD3D5 lea esi, [eax+ecx*1]
    c.ecx = R32(c.esi + 0x24u);  // 002BD3D8 mov ecx, [esi+0x24]
    if (c.ecx == 0) goto loc_002BD425;  // 002BD3DD jz 0x002BD425
    c.eax = c.ecx;  // 002BD3DF mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002BD3E1 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x200u)) goto loc_002BD425;  // 002BD3EB jnl 0x002BD425
    c.edx = R32(c.eax * 8 + 0x962864u);  // 002BD3ED mov edx, [eax*8+0x962864]
    c.ecx = c.ecx >> 12u;  // 002BD3F4 shr ecx, 0x0C
    if (c.edx != c.ecx) goto loc_002BD425;  // 002BD3F9 jnz 0x002BD425
    c.ecx = c.eax;  // 002BD3FB mov ecx, eax
    c.ecx = c.ecx & 0x1Fu;  // 002BD3FD and ecx, 0x1F
    c.ebx = 0x1u;  // 002BD400 mov ebx, 0x01
    c.ebx = c.ebx << (c.ecx & 31);  // 002BD405 shl ebx, cl
    c.edx = c.eax;  // 002BD407 mov edx, eax
    c.edx = uint32_t(int32_t(c.edx) >> 5u);  // 002BD409 sar edx, 0x05
    W32(c.edx * 4 + 0x962820u, R32(c.edx * 4 + 0x962820u) | c.ebx);  // 002BD40C or [edx*4+0x962820], ebx
    W32(c.eax * 8 + 0x962864u, R32(c.eax * 8 + 0x962864u) + 1u);  // 002BD413 inc [eax*8+0x962864]
    W32(c.eax * 8 + 0x962860u, 0x0u);  // 002BD41A mov dword ptr [eax*8+0x962860], 0x00
loc_002BD425:
    c.ebx = c.esp + 0xCu;  // 002BD425 lea ebx, [esp+0x0C]
    c.eax = 0x962820u;  // 002BD429 mov eax, 0x962820
    CallAt(c, 0x0001EE70, 0x002BD433);  // 002BD42E call 0x0001EE70
    c.ecx = R32(c.eax);  // 002BD433 mov ecx, [eax]
    c.eax = c.ecx;  // 002BD435 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002BD437 and eax, 0xFFF
    ua = c.eax; ub = 0x200u;
    W32(c.esi + 0x24u, c.ecx);  // 002BD441 mov [esi+0x24], ecx
    if (int32_t(ua) < int32_t(ub)) {  // 002BD444 jnl 0x002BD44D
        W32(c.eax * 8 + 0x962860u, c.esi);  // 002BD446 mov [eax*8+0x962860], esi
    }
    c.esi = Pop(c);  // 002BD44D pop esi
    c.ebx = Pop(c);  // 002BD44E pop ebx
    c.eax = c.edi;  // 002BD44F mov eax, edi
    c.edi = Pop(c);  // 002BD451 pop edi
    c.ecx = Pop(c);  // 002BD452 pop ecx
    return Ret(c);  // 002BD453 ret
}

// SoundRef_SetSource (002BD4E0)
// the sound reference's (ecx) source (eax) kept (+0x28) and its origin (+0x30, through a local) given to the voice
// (SndVoice_SetOrigin)
void SoundRef_SetSource(X86Context& c) {
    W32(c.ecx + 0x28u, c.eax);  // 002BD4E0 mov [ecx+0x28], eax
    c.ecx = R32(c.ecx);  // 002BD4E3 mov ecx, [ecx]
    c.esp = c.esp - 0xCu;  // 002BD4E5 sub esp, 0x0C
    if (c.ecx != 0xFFFFFFFFu) {  // 002BD4EB jz 0x002BD51A
        LoadSS(c, 0, R32(c.eax + 0x30u));  // 002BD4ED movss xmm0, dword ptr [eax+0x30]
        W32(c.esp, c.xmm[0].u[0]);  // 002BD4F2 movss [esp], xmm0
        LoadSS(c, 0, R32(c.eax + 0x34u));  // 002BD4F7 movss xmm0, dword ptr [eax+0x34]
        W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 002BD4FC movss [esp+0x04], xmm0
        LoadSS(c, 0, R32(c.eax + 0x38u));  // 002BD502 movss xmm0, dword ptr [eax+0x38]
        c.eax = c.esp;  // 002BD507 lea eax, [esp]
        Push(c, c.eax);  // 002BD50A push eax
        Push(c, c.ecx);  // 002BD50B push ecx
        W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 002BD50C movss [esp+0x10], xmm0
        CallAt(c, 0x000C4690, 0x002BD517);  // 002BD512 call 0x000C4690
        c.esp = c.esp + 0x8u;  // 002BD517 add esp, 0x08
    }
    c.esp = c.esp + 0xCu;  // 002BD51A add esp, 0x0C
    return Ret(c);  // 002BD51D ret
}

// S_StartAliasVoice2 (002BD770)
// a sound alias (edi) started on the channel `ch` (esi: voice handle +0, alias +4, flag byte +9 from al, the voice
// parameters 1 +0xc, 0 +0x10, 0x19 +0x14, 0x1a +0x18, scale +0x1c, owner +0x20): a voice made (SndVoice_Create, any
// slot from the last argument) and given its owner (0xc3fb0, ebx); the alias's group name looked at against "SFX" and
// "MUSIC" (unused); the scale set to 1; the volume (param 0, times the scale), pitch (1), the distances 0x19 and 0x1a
// (defaults 50 and 1500) and 0x1c = 4 set from the arguments or the alias; the origin and velocity copied to the
// voice (0xc4690, 0xc47d0) and the voice played (0xc5400). The code keeps the parameters in the argument slots of
// the last argument (E+0x20) and the origin (E+0x14); eax the owner, or -1 when no voice was free
void S_StartAliasVoice2(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    c.ecx = uint32_t(R8(c.esp + 0x20u));  // 002BD770 movzx ecx, byte ptr [esp+0x20]
    c.esp = c.esp - 0xCu;  // 002BD775 sub esp, 0x0C
    Push(c, c.ebp);  // 002BD778 push ebp
    c.ebp = R32(c.esp + 0x24u);  // 002BD779 mov ebp, [esp+0x24]
    Push(c, c.ecx);  // 002BD77D push ecx
    Push(c, c.edi);  // 002BD77E push edi
    W32(c.esi + 0x4u, c.edi);  // 002BD77F mov [esi+0x04], edi
    W8(c.esi + 0x9u, uint8_t((c.eax & 0xFF)));  // 002BD782 mov byte ptr [esi+0x09], al
    CallAt(c, 0x000C3D00, 0x002BD78A);  // 002BD785 call 0x000C3D00
    c.esp = c.esp + 0x8u;  // 002BD78A add esp, 0x08
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esi, c.eax);  // 002BD790 mov [esi], eax
    if (ua == ub) goto loc_002BD9B1;  // 002BD792 jz 0x002BD9B1
    Push(c, c.ebx);  // 002BD798 push ebx
    Push(c, c.eax);  // 002BD799 push eax
    CallAt(c, 0x000C3FB0, 0x002BD79F);  // 002BD79A call 0x000C3FB0
    Push(c, c.edi);  // 002BD79F push edi
    CallAt(c, 0x000C5990, 0x002BD7A5);  // 002BD7A0 call 0x000C5990
    c.ebx = c.eax;  // 002BD7A5 mov ebx, eax
    c.esp = c.esp + 0x8u;  // 002BD7A7 add esp, 0x08
    if (c.ebx < 0x10000u) {  // 002BD7B0 jnb 0x002BD7B7
        c.ebx = 0x83755Cu;  // 002BD7B2 mov ebx, 0x83755C
    }
    Push(c, 0x83755Cu);  // 002BD7B7 push 0x83755C
    Push(c, c.ebx);  // 002BD7BC push ebx
    CallAt(c, 0x001F1443, 0x002BD7C2);  // 002BD7BD call 0x001F1443
    c.esp = c.esp + 0x8u;  // 002BD7C2 add esp, 0x08
    if (c.eax != 0) {  // 002BD7C7 jz 0x002BD7D7
        Push(c, 0x837554u);  // 002BD7C9 push 0x837554
        Push(c, c.ebx);  // 002BD7CE push ebx
        CallAt(c, 0x001F1443, 0x002BD7D4);  // 002BD7CF call 0x001F1443
        c.esp = c.esp + 0x8u;  // 002BD7D4 add esp, 0x08
    }
    LoadSS(c, 0, R32(0x83EB20u));  // 002BD7D7 movss xmm0, dword ptr [0x0083EB20]
    W32(c.esi + 0x1Cu, c.xmm[0].u[0]);  // 002BD7DF movss [esi+0x1C], xmm0
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 002BD7E4 movss xmm0, dword ptr [esp+0x18]
    fa = c.xmm[0].f[0]; fb = F(0x83EAFCu);
    c.ebx = Pop(c);  // 002BD7F1 pop ebx
    if (fa > fb) {  // 002BD7F2 jbe 0x002BD7FC
        W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 002BD7F4 movss [esp+0x30], xmm0
        goto loc_002BD810;  // 002BD7FA jmp 0x002BD810
    }
    Push(c, 0x3F800000u);  // 002BD7FC push 0x3F800000
    Push(c, 0x0u);  // 002BD801 push 0x00
    Push(c, c.edi);  // 002BD803 push edi
    CallAt(c, 0x000C59B0, 0x002BD809);  // 002BD804 call 0x000C59B0
    FstpF(c, c.esp + 0x3Cu);  // 002BD809 fstp [esp+0x3C]
    c.esp = c.esp + 0xCu;  // 002BD80D add esp, 0x0C
loc_002BD810:
    c.eax = R32(c.esi);  // 002BD810 mov eax, [esi]
    if (c.eax != 0xFFFFFFFFu) {  // 002BD815 jz 0x002BD83E
        LoadSS(c, 0, R32(c.esi + 0x1Cu));  // 002BD817 movss xmm0, dword ptr [esi+0x1C]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x30u));  // 002BD81C mulss xmm0, [esp+0x30]
        Push(c, c.ecx);  // 002BD822 push ecx
        W32(c.esp, c.xmm[0].u[0]);  // 002BD823 movss [esp], xmm0
        Push(c, 0x0u);  // 002BD828 push 0x00
        Push(c, c.eax);  // 002BD82A push eax
        CallAt(c, 0x000C44F0, 0x002BD830);  // 002BD82B call 0x000C44F0
        LoadSS(c, 0, R32(c.esp + 0x3Cu));  // 002BD830 movss xmm0, dword ptr [esp+0x3C]
        c.esp = c.esp + 0xCu;  // 002BD836 add esp, 0x0C
        W32(c.esi + 0x10u, c.xmm[0].u[0]);  // 002BD839 movss [esi+0x10], xmm0
    }
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 002BD83E movss xmm0, dword ptr [esp+0x18]
    if (c.xmm[0].f[0] > F(0x83EAFCu)) {  // 002BD84B jbe 0x002BD855
        W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 002BD84D movss [esp+0x30], xmm0
        goto loc_002BD869;  // 002BD853 jmp 0x002BD869
    }
    Push(c, 0x3F800000u);  // 002BD855 push 0x3F800000
    Push(c, 0x1u);  // 002BD85A push 0x01
    Push(c, c.edi);  // 002BD85C push edi
    CallAt(c, 0x000C59B0, 0x002BD862);  // 002BD85D call 0x000C59B0
    FstpF(c, c.esp + 0x3Cu);  // 002BD862 fstp [esp+0x3C]
    c.esp = c.esp + 0xCu;  // 002BD866 add esp, 0x0C
loc_002BD869:
    c.eax = R32(c.esi);  // 002BD869 mov eax, [esi]
    if (c.eax != 0xFFFFFFFFu) {  // 002BD86E jz 0x002BD88B
        c.edx = R32(c.esp + 0x30u);  // 002BD870 mov edx, [esp+0x30]
        Push(c, c.edx);  // 002BD874 push edx
        Push(c, 0x1u);  // 002BD875 push 0x01
        Push(c, c.eax);  // 002BD877 push eax
        CallAt(c, 0x000C44F0, 0x002BD87D);  // 002BD878 call 0x000C44F0
        LoadSS(c, 0, R32(c.esp + 0x3Cu));  // 002BD87D movss xmm0, dword ptr [esp+0x3C]
        c.esp = c.esp + 0xCu;  // 002BD883 add esp, 0x0C
        W32(c.esi + 0xCu, c.xmm[0].u[0]);  // 002BD886 movss [esi+0x0C], xmm0
    }
    LoadSS(c, 0, R32(c.esp + 0x20u));  // 002BD88B movss xmm0, dword ptr [esp+0x20]
    if (c.xmm[0].f[0] > F(0x83EAFCu)) {  // 002BD898 jbe 0x002BD8A2
        W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 002BD89A movss [esp+0x24], xmm0
        goto loc_002BD8B6;  // 002BD8A0 jmp 0x002BD8B6
    }
    Push(c, 0x44BB8000u);  // 002BD8A2 push 0x44BB8000
    Push(c, 0x1Au);  // 002BD8A7 push 0x1A
    Push(c, c.edi);  // 002BD8A9 push edi
    CallAt(c, 0x000C59B0, 0x002BD8AF);  // 002BD8AA call 0x000C59B0
    FstpF(c, c.esp + 0x30u);  // 002BD8AF fstp [esp+0x30]
    c.esp = c.esp + 0xCu;  // 002BD8B3 add esp, 0x0C
loc_002BD8B6:
    LoadSS(c, 0, R32(c.esp + 0x1Cu));  // 002BD8B6 movss xmm0, dword ptr [esp+0x1C]
    if (c.xmm[0].f[0] > F(0x83EAFCu)) {  // 002BD8C3 jbe 0x002BD8CD
        W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 002BD8C5 movss [esp+0x30], xmm0
        goto loc_002BD8E1;  // 002BD8CB jmp 0x002BD8E1
    }
    Push(c, 0x42480000u);  // 002BD8CD push 0x42480000
    Push(c, 0x19u);  // 002BD8D2 push 0x19
    Push(c, c.edi);  // 002BD8D4 push edi
    CallAt(c, 0x000C59B0, 0x002BD8DA);  // 002BD8D5 call 0x000C59B0
    FstpF(c, c.esp + 0x3Cu);  // 002BD8DA fstp [esp+0x3C]
    c.esp = c.esp + 0xCu;  // 002BD8DE add esp, 0x0C
loc_002BD8E1:
    c.eax = R32(c.esi);  // 002BD8E1 mov eax, [esi]
    if (c.eax == 0xFFFFFFFFu) goto loc_002BD99F;  // 002BD8E6 jz 0x002BD99F
    c.ecx = R32(c.esp + 0x30u);  // 002BD8EC mov ecx, [esp+0x30]
    Push(c, c.ecx);  // 002BD8F0 push ecx
    Push(c, 0x19u);  // 002BD8F1 push 0x19
    Push(c, c.eax);  // 002BD8F3 push eax
    CallAt(c, 0x000C44F0, 0x002BD8F9);  // 002BD8F4 call 0x000C44F0
    c.edx = R32(c.esp + 0x30u);  // 002BD8F9 mov edx, [esp+0x30]
    c.eax = R32(c.esi);  // 002BD8FD mov eax, [esi]
    Push(c, c.edx);  // 002BD8FF push edx
    Push(c, 0x1Au);  // 002BD900 push 0x1A
    Push(c, c.eax);  // 002BD902 push eax
    CallAt(c, 0x000C44F0, 0x002BD908);  // 002BD903 call 0x000C44F0
    c.ecx = R32(c.esi);  // 002BD908 mov ecx, [esi]
    Push(c, 0x40800000u);  // 002BD90A push 0x40800000
    Push(c, 0x1Cu);  // 002BD90F push 0x1C
    Push(c, c.ecx);  // 002BD911 push ecx
    CallAt(c, 0x000C44F0, 0x002BD917);  // 002BD912 call 0x000C44F0
    LoadSS(c, 0, R32(c.esp + 0x54u));  // 002BD917 movss xmm0, dword ptr [esp+0x54]
    c.eax = R32(c.esi);  // 002BD91D mov eax, [esi]
    c.esp = c.esp + 0x24u;  // 002BD91F add esp, 0x24
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esi + 0x14u, c.xmm[0].u[0]);  // 002BD925 movss [esi+0x14], xmm0
    LoadSS(c, 0, R32(c.esp + 0x24u));  // 002BD92A movss xmm0, dword ptr [esp+0x24]
    W32(c.esi + 0x18u, c.xmm[0].u[0]);  // 002BD930 movss [esi+0x18], xmm0
    if (ua == ub) goto loc_002BD99F;  // 002BD935 jz 0x002BD99F
    LoadSS(c, 0, R32(c.ebp));  // 002BD937 movss xmm0, dword ptr [ebp]
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 002BD93C movss [esp+0x04], xmm0
    LoadSS(c, 0, R32(c.ebp + 0x4u));  // 002BD942 movss xmm0, dword ptr [ebp+0x04]
    c.edx = c.esp + 0x4u;  // 002BD947 lea edx, [esp+0x04]
    Push(c, c.edx);  // 002BD94B push edx
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 002BD94C movss [esp+0x0C], xmm0
    LoadSS(c, 0, R32(c.ebp + 0x8u));  // 002BD952 movss xmm0, dword ptr [ebp+0x08]
    Push(c, c.eax);  // 002BD957 push eax
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 002BD958 movss [esp+0x14], xmm0
    CallAt(c, 0x000C4690, 0x002BD963);  // 002BD95E call 0x000C4690
    c.eax = R32(c.esi);  // 002BD963 mov eax, [esi]
    c.esp = c.esp + 0x8u;  // 002BD965 add esp, 0x08
    if (c.eax == 0xFFFFFFFFu) goto loc_002BD99F;  // 002BD96B jz 0x002BD99F
    c.ecx = R32(c.esp + 0x28u);  // 002BD96D mov ecx, [esp+0x28]
    LoadSS(c, 0, R32(c.ecx));  // 002BD971 movss xmm0, dword ptr [ecx]
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 002BD975 movss [esp+0x04], xmm0
    LoadSS(c, 0, R32(c.ecx + 0x4u));  // 002BD97B movss xmm0, dword ptr [ecx+0x04]
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 002BD980 movss [esp+0x08], xmm0
    LoadSS(c, 0, R32(c.ecx + 0x8u));  // 002BD986 movss xmm0, dword ptr [ecx+0x08]
    c.ecx = c.esp + 0x4u;  // 002BD98B lea ecx, [esp+0x04]
    Push(c, c.ecx);  // 002BD98F push ecx
    Push(c, c.eax);  // 002BD990 push eax
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 002BD991 movss [esp+0x14], xmm0
    CallAt(c, 0x000C47D0, 0x002BD99C);  // 002BD997 call 0x000C47D0
    c.esp = c.esp + 0x8u;  // 002BD99C add esp, 0x08
loc_002BD99F:
    c.edx = R32(c.esi);  // 002BD99F mov edx, [esi]
    Push(c, c.edx);  // 002BD9A1 push edx
    CallAt(c, 0x000C5400, 0x002BD9A7);  // 002BD9A2 call 0x000C5400
    c.eax = R32(c.esp + 0x30u);  // 002BD9A7 mov eax, [esp+0x30]
    c.esp = c.esp + 0x4u;  // 002BD9AB add esp, 0x04
    W32(c.esi + 0x20u, c.eax);  // 002BD9AE mov [esi+0x20], eax
loc_002BD9B1:
    c.ebp = Pop(c);  // 002BD9B1 pop ebp
    c.esp = c.esp + 0xCu;  // 002BD9B2 add esp, 0x0C
    return Ret(c, 0x20);  // 002BD9B5 ret 0x20
}

// Music_Play (002CE520)
// the music (a sound reference in eax) started by name, unless music is off (0x96d968): the old music stopped, the
// name played as a local alias on the music channels (0x95f4c4; S_PlaySoundAlias, two default vectors in locals of an
// aligned ebp frame) into the reference, and its volume applied (SoundHandle_Resolve, the alias's parameter 0 times
// +0xc and +8, through a local). eax as the code leaves it; stdcall
void Music_Play(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 002CE520 push ebp
    c.ebp = c.esp;  // 002CE521 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 002CE523 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x24u;  // 002CE526 sub esp, 0x24
    Push(c, c.ebx);  // 002CE529 push ebx
    Push(c, c.esi);  // 002CE52A push esi
    c.esi = c.eax;  // 002CE52B mov esi, eax
    c.eax = R32(0x96D968u);  // 002CE52D mov eax, [0x0096D968]
    ua = c.eax;
    Push(c, c.edi);  // 002CE534 push edi
    if (ua != 0) goto loc_002CE695;  // 002CE535 jnz 0x002CE695
    c.eax = R32(c.ebp + 0x8u);  // 002CE53B mov eax, [ebp+0x08]
    if (c.eax == 0) goto loc_002CE695;  // 002CE540 jz 0x002CE695
    c.ecx = R32(c.esi);  // 002CE546 mov ecx, [esi]
    c.eax = c.ecx;  // 002CE548 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002CE54A and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x200u)) goto loc_002CE574;  // 002CE554 jnl 0x002CE574
    c.edx = R32(c.eax * 8 + 0x962864u);  // 002CE556 mov edx, [eax*8+0x962864]
    c.ecx = c.ecx >> 12u;  // 002CE55D shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002CE574;  // 002CE562 jnz 0x002CE574
    c.ecx = R32(c.eax * 8 + 0x962860u);  // 002CE564 mov ecx, [eax*8+0x962860]
    if (c.ecx == 0) goto loc_002CE574;  // 002CE56D jz 0x002CE574
    CallAt(c, 0x002C8BC0, 0x002CE574);  // 002CE56F call 0x002C8BC0
loc_002CE574:
    c.edx = R32(0x82E118u);  // 002CE574 mov edx, [0x0082E118]
    c.eax = R32(0x82E110u);  // 002CE57A mov eax, [0x0082E110]
    c.ecx = R32(0x82E114u);  // 002CE57F mov ecx, [0x0082E114]
    c.ebx = R32(0x95F4C4u);  // 002CE585 mov ebx, [0x0095F4C4]
    W32(c.esp + 0x18u, c.edx);  // 002CE58B mov [esp+0x18], edx
    c.edx = R32(0x82E294u);  // 002CE58F mov edx, [0x0082E294]
    W32(c.esp + 0x10u, c.eax);  // 002CE595 mov [esp+0x10], eax
    c.eax = R32(0x82E11Cu);  // 002CE599 mov eax, [0x0082E11C]
    W32(c.esp + 0x14u, c.ecx);  // 002CE59E mov [esp+0x14], ecx
    c.ecx = R32(0x82E290u);  // 002CE5A2 mov ecx, [0x0082E290]
    W32(c.esp + 0x24u, c.edx);  // 002CE5A8 mov [esp+0x24], edx
    c.edx = R32(c.ebp + 0x8u);  // 002CE5AC mov edx, [ebp+0x08]
    W32(c.esp + 0x1Cu, c.eax);  // 002CE5AF mov [esp+0x1C], eax
    c.eax = R32(0x82E298u);  // 002CE5B3 mov eax, [0x0082E298]
    W32(c.esp + 0x20u, c.ecx);  // 002CE5B8 mov [esp+0x20], ecx
    c.ecx = R32(0x82E29Cu);  // 002CE5BC mov ecx, [0x0082E29C]
    Push(c, c.edx);  // 002CE5C2 push edx
    W32(c.esp + 0x2Cu, c.eax);  // 002CE5C3 mov [esp+0x2C], eax
    W32(c.esp + 0x30u, c.ecx);  // 002CE5C7 mov [esp+0x30], ecx
    c.edi = 0u;  // 002CE5CB xor edi, edi
    CallAt(c, 0x000C5810, 0x002CE5D2);  // 002CE5CD call 0x000C5810
    c.esp = c.esp + 0x4u;  // 002CE5D2 add esp, 0x04
    if (c.eax == 0xFFFFFFFFu) {  // 002CE5D8 jnz 0x002CE5DE
        c.ecx = 0u;  // 002CE5DA xor ecx, ecx
        goto loc_002CE611;  // 002CE5DC jmp 0x002CE611
    }
    Push(c, 0xBF800000u);  // 002CE5DE push 0xBF800000
    Push(c, 0xBF800000u);  // 002CE5E3 push 0xBF800000
    Push(c, 0xBF800000u);  // 002CE5E8 push 0xBF800000
    Push(c, 0xBF800000u);  // 002CE5ED push 0xBF800000
    c.ecx = c.esp + 0x20u;  // 002CE5F2 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 002CE5F6 push ecx
    c.edx = c.esp + 0x34u;  // 002CE5F7 lea edx, [esp+0x34]
    Push(c, c.edx);  // 002CE5FB push edx
    Push(c, 0x0u);  // 002CE5FC push 0x00
    Push(c, 0x1u);  // 002CE5FE push 0x01
    Push(c, c.edi);  // 002CE600 push edi
    c.ecx = c.esp + 0x30u;  // 002CE601 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 002CE605 push ecx
    c.ecx = c.ebx;  // 002CE606 mov ecx, ebx
    CallAt(c, 0x002C30A0, 0x002CE60D);  // 002CE608 call 0x002C30A0
    c.ecx = R32(c.esp + 0xCu);  // 002CE60D mov ecx, [esp+0x0C]
loc_002CE611:
    c.eax = c.ecx;  // 002CE611 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002CE613 and eax, 0xFFF
    ua = c.eax; ub = 0x200u;
    W32(c.esi, c.ecx);  // 002CE61D mov [esi], ecx
    if (int32_t(ua) >= int32_t(ub)) goto loc_002CE695;  // 002CE61F jnl 0x002CE695
    c.edx = R32(c.eax * 8 + 0x962864u);  // 002CE621 mov edx, [eax*8+0x962864]
    c.ecx = c.ecx >> 12u;  // 002CE628 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002CE695;  // 002CE62D jnz 0x002CE695
    c.ecx = R32(c.eax * 8 + 0x962860u);  // 002CE62F mov ecx, [eax*8+0x962860]
    if (c.ecx == 0) goto loc_002CE695;  // 002CE638 jz 0x002CE695
    c.eax = c.esi;  // 002CE63A mov eax, esi
    CallAt(c, 0x00013890, 0x002CE641);  // 002CE63C call 0x00013890
    c.edx = R32(c.eax + 0x4u);  // 002CE641 mov edx, [eax+0x04]
    Push(c, 0x3F800000u);  // 002CE644 push 0x3F800000
    Push(c, 0x0u);  // 002CE649 push 0x00
    Push(c, c.edx);  // 002CE64B push edx
    CallAt(c, 0x000C59B0, 0x002CE651);  // 002CE64C call 0x000C59B0
    { uint32_t ea = (uint32_t)(c.esi + 0xCu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002CE651 fmul [esi+0x0C]
    c.esp = c.esp + 0xCu;  // 002CE654 add esp, 0x0C
    c.eax = c.esi;  // 002CE657 mov eax, esi
    { uint32_t ea = (uint32_t)(c.esi + 0x8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002CE659 fmul [esi+0x08]
    FstpF(c, c.esp + 0xCu);  // 002CE65C fstp [esp+0x0C]
    CallAt(c, 0x00013890, 0x002CE665);  // 002CE660 call 0x00013890
    c.esi = c.eax;  // 002CE665 mov esi, eax
    c.eax = R32(c.esi);  // 002CE667 mov eax, [esi]
    if (c.eax == 0xFFFFFFFFu) goto loc_002CE695;  // 002CE66C jz 0x002CE695
    LoadSS(c, 0, R32(c.esi + 0x1Cu));  // 002CE66E movss xmm0, dword ptr [esi+0x1C]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0xCu));  // 002CE673 mulss xmm0, [esp+0x0C]
    Push(c, c.ecx);  // 002CE679 push ecx
    W32(c.esp, c.xmm[0].u[0]);  // 002CE67A movss [esp], xmm0
    Push(c, 0x0u);  // 002CE67F push 0x00
    Push(c, c.eax);  // 002CE681 push eax
    CallAt(c, 0x000C44F0, 0x002CE687);  // 002CE682 call 0x000C44F0
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 002CE687 movss xmm0, dword ptr [esp+0x18]
    c.esp = c.esp + 0xCu;  // 002CE68D add esp, 0x0C
    W32(c.esi + 0x10u, c.xmm[0].u[0]);  // 002CE690 movss [esi+0x10], xmm0
loc_002CE695:
    c.edi = Pop(c);  // 002CE695 pop edi
    c.esi = Pop(c);  // 002CE696 pop esi
    c.ebx = Pop(c);  // 002CE697 pop ebx
    c.esp = c.ebp;  // 002CE698 mov esp, ebp
    c.ebp = Pop(c);  // 002CE69A pop ebp
    return Ret(c, 0x4);  // 002CE69B ret 0x04
}

// S_UnloadSoundBank (002CE760)
// the wave bank set named by `key` (8 words) of a manager (edi) unloaded: each of its six banks that is loaded
// (state 2, +0x24) freed (SndBank_Free of +0x6c, its file +0x54 closed by 0xcac90) and marked 3, and unless `async`
// waited for (0x2c8f60) while SndBank_IsLoading says so; the manager's flag (+4) set when a bank was not loaded or no
// set matched. eax as the code leaves it; stdcall
void S_UnloadSoundBank(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.edi + 0x8u);  // 002CE760 mov eax, [edi+0x08]
    Push(c, c.ebx);  // 002CE763 push ebx
    Push(c, c.ebp);  // 002CE764 push ebp
    Push(c, c.esi);  // 002CE765 push esi
    c.esi = 0u;  // 002CE766 xor esi, esi
    if (int32_t(c.eax) <= 0) goto loc_002CE810;  // 002CE76A jle 0x002CE810
    c.ecx = R32(c.esp + 0x10u);  // 002CE770 mov ecx, [esp+0x10]
    c.edx = c.edi;  // 002CE774 mov edx, edi
    c.edx = c.edx - c.ecx;  // 002CE776 sub edx, ecx
    c.ebp = c.edi + 0xCu;  // 002CE778 lea ebp, [edi+0x0C]
    c.edx = c.edx + 0xCu;  // 002CE77B add edx, 0x0C
    // 002CE77E mov edi, edi (filler)
loc_002CE780:
    c.eax = R32(c.esp + 0x10u);  // 002CE780 mov eax, [esp+0x10]
    c.ecx = 0u;  // 002CE784 xor ecx, ecx
loc_002CE786:
    c.ebx = R32(c.edx + c.eax * 1);  // 002CE786 mov ebx, [edx+eax*1]
    if (c.ebx != R32(c.eax)) goto loc_002CE7F8;  // 002CE78B jnz 0x002CE7F8
    c.ecx = c.ecx + 1u;  // 002CE78D inc ecx
    c.eax = c.eax + 0x4u;  // 002CE78E add eax, 0x04
    if (int32_t(c.ecx) < int32_t(0x8u)) goto loc_002CE786;  // 002CE794 jl 0x002CE786
    SetLow8(c.ebx, uint32_t(R8(c.esp + 0x14u)));  // 002CE796 mov bl, byte ptr [esp+0x14]
    c.esi = c.ebp + 0x54u;  // 002CE79A lea esi, [ebp+0x54]
    c.ebp = 0x6u;  // 002CE79D mov ebp, 0x06
loc_002CE7A2:
    if (R32(c.esi - 0x30u) != 0x2u) goto loc_002CE81A;  // 002CE7A6 jnz 0x002CE81A
    c.eax = R32(c.esi + 0x18u);  // 002CE7A8 mov eax, [esi+0x18]
    Push(c, c.eax);  // 002CE7AB push eax
    CallAt(c, 0x000C5CA0, 0x002CE7B1);  // 002CE7AC call 0x000C5CA0
    c.ecx = R32(c.esi);  // 002CE7B1 mov ecx, [esi]
    Push(c, c.ecx);  // 002CE7B3 push ecx
    CallAt(c, 0x000CAC90, 0x002CE7B9);  // 002CE7B4 call 0x000CAC90
    c.esp = c.esp + 0x8u;  // 002CE7B9 add esp, 0x08
    ua = (c.ebx & 0xFF);
    W32(c.esi - 0x30u, 0x3u);  // 002CE7BE mov dword ptr [esi-0x30], 0x03
    W32(c.esi, 0xFFFFFFFFu);  // 002CE7C5 mov dword ptr [esi], 0xFFFFFFFF
    if (ua != 0) goto loc_002CE81E;  // 002CE7CB jnz 0x002CE81E
    c.edx = R32(c.esi + 0x18u);  // 002CE7CD mov edx, [esi+0x18]
    Push(c, c.edx);  // 002CE7D0 push edx
    CallAt(c, 0x000C5C20, 0x002CE7D6);  // 002CE7D1 call 0x000C5C20
    c.esp = c.esp + 0x4u;  // 002CE7D6 add esp, 0x04
    if (int32_t(c.eax) < 0) goto loc_002CE81E;  // 002CE7DB jl 0x002CE81E
    // 002CE7DD lea ecx, [ecx] (filler)
loc_002CE7E0:
    Push(c, c.edi);  // 002CE7E0 push edi
    CallAt(c, 0x002C8F60, 0x002CE7E6);  // 002CE7E1 call 0x002C8F60
    c.eax = R32(c.esi + 0x18u);  // 002CE7E6 mov eax, [esi+0x18]
    Push(c, c.eax);  // 002CE7E9 push eax
    CallAt(c, 0x000C5C20, 0x002CE7EF);  // 002CE7EA call 0x000C5C20
    c.esp = c.esp + 0x4u;  // 002CE7EF add esp, 0x04
    if (int32_t(c.eax) >= 0) goto loc_002CE7E0;  // 002CE7F4 jnl 0x002CE7E0
    goto loc_002CE81E;  // 002CE7F6 jmp 0x002CE81E
loc_002CE7F8:
    c.eax = R32(c.edi + 0x8u);  // 002CE7F8 mov eax, [edi+0x08]
    c.esi = c.esi + 1u;  // 002CE7FB inc esi
    c.ebp = c.ebp + 0x84u;  // 002CE7FC add ebp, 0x84
    c.edx = c.edx + 0x84u;  // 002CE802 add edx, 0x84
    if (int32_t(c.esi) < int32_t(c.eax)) goto loc_002CE780;  // 002CE80A jl 0x002CE780
loc_002CE810:
    c.esi = Pop(c);  // 002CE810 pop esi
    c.ebp = Pop(c);  // 002CE811 pop ebp
    W8(c.edi + 0x4u, uint8_t(0x1u));  // 002CE812 mov byte ptr [edi+0x04], 0x01
    c.ebx = Pop(c);  // 002CE816 pop ebx
    return Ret(c, 0x8);  // 002CE817 ret 0x08
loc_002CE81A:
    W8(c.edi + 0x4u, uint8_t(0x1u));  // 002CE81A mov byte ptr [edi+0x04], 0x01
loc_002CE81E:
    c.esi = c.esi + 0x4u;  // 002CE81E add esi, 0x04
    c.ebp = c.ebp - 1u;  // 002CE821 dec ebp
    if (c.ebp != 0) goto loc_002CE7A2;  // 002CE822 jnz 0x002CE7A2
    c.esi = Pop(c);  // 002CE828 pop esi
    c.ebp = Pop(c);  // 002CE829 pop ebp
    c.ebx = Pop(c);  // 002CE82A pop ebx
    return Ret(c, 0x8);  // 002CE82B ret 0x08
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(002BD140) { decomp::exact::S_SetHandleVolume(ctx); }
DECOMP_FUNC(002BD3B0) { decomp::exact::S_AllocChannelHandle(ctx); }
DECOMP_FUNC(002BD4E0) { decomp::exact::SoundRef_SetSource(ctx); }
DECOMP_FUNC(002BD770) { decomp::exact::S_StartAliasVoice2(ctx); }
DECOMP_FUNC(002CE520) { decomp::exact::Music_Play(ctx); }
DECOMP_FUNC(002CE760) { decomp::exact::S_UnloadSoundBank(ctx); }
