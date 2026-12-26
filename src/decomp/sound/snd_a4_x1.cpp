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

// Snd_Printf (000CB0F0)
// cdecl, arguments ignored
void Snd_Printf(X86Context& c) {
    return Ret(c);  // 000CB0F0 ret
}

// Snd_UpdateTime (000CB200)
// the sound clock (0x92082c, ms) set from the system time in ms (0x1f12cb), through a 64-bit multiply and divide by
// 1000: the multiply signed, the divide not, so a time with its top bit set does not stay as it is; eax the time
void Snd_UpdateTime(X86Context& c) {
    CallAt(c, 0x001F12CB, 0x000CB205);  // 000CB200 call 0x001F12CB
    Push(c, 0x0u);  // 000CB205 push 0x00
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 000CB207 cdq
    Push(c, 0x3E8u);  // 000CB208 push 0x3E8
    Push(c, c.edx);  // 000CB20D push edx
    Push(c, c.eax);  // 000CB20E push eax
    CallAt(c, 0x001F1170, 0x000CB214);  // 000CB20F call 0x001F1170
    Push(c, 0x0u);  // 000CB214 push 0x00
    Push(c, 0x3E8u);  // 000CB216 push 0x3E8
    Push(c, c.edx);  // 000CB21B push edx
    Push(c, c.eax);  // 000CB21C push eax
    CallAt(c, 0x001F11B0, 0x000CB222);  // 000CB21D call 0x001F11B0
    W32(0x92082Cu, c.eax);  // 000CB222 mov [0x0092082C], eax
    return Ret(c);  // 000CB227 ret
}

// Snd_RegisterSurfaceSounds (002B6B20): best name from what it does: for each of the 22 surface types (table
// 0x8D4D08: "bark" to "opaqueglass", "default" for the first) the sound named "prefix_surface" (prefix the argument,
// Com_sprintf "%s_%s") looked up (0xC5810) and its handle stored in the array (edi) (in: EAX)
void Snd_RegisterSurfaceSounds(X86Context& c) {
    c.esp = c.esp - 0x100u;  // 002B6B20 sub esp, 0x100
    Push(c, c.ebx);  // 002B6B26 push ebx
    Push(c, c.ebp);  // 002B6B27 push ebp
    c.ebp = R32(c.esp + 0x10Cu);  // 002B6B28 mov ebp, [esp+0x10C]
    Push(c, c.esi);  // 002B6B2F push esi
    c.esi = 0x8D4D18u;  // 002B6B30 mov esi, 0x8D4D18
    Push(c, c.edi);  // 002B6B35 push edi
    c.edi = c.eax;  // 002B6B36 mov edi, eax
    c.esi = c.esi - 0x10u;  // 002B6B38 sub esi, 0x10
    c.ebx = 0x8D4D18u;  // 002B6B3B mov ebx, 0x8D4D18
loc_002B6B40:
    if (int32_t(c.ebx) <= int32_t(0x8D4D18u)) goto loc_002B6B54;  // 002B6B46 jle 0x002B6B54
    if (int32_t(c.esi) >= int32_t(0x8D4E78u)) goto loc_002B6B54;  // 002B6B4E jnl 0x002B6B54
    c.eax = R32(c.esi);  // 002B6B50 mov eax, [esi]
    goto loc_002B6B59;  // 002B6B52 jmp 0x002B6B59
loc_002B6B54:
    c.eax = 0x831F70u;  // 002B6B54 mov eax, 0x831F70
loc_002B6B59:
    Push(c, c.eax);  // 002B6B59 push eax
    Push(c, c.ebp);  // 002B6B5A push ebp
    c.eax = c.esp + 0x18u;  // 002B6B5B lea eax, [esp+0x18]
    Push(c, 0x82D7D0u);  // 002B6B5F push 0x82D7D0
    Push(c, c.eax);  // 002B6B64 push eax
    CallAt(c, 0x001EE901, 0x002B6B6A);  // 002B6B65 call 0x001EE901
    c.ecx = c.esp + 0x20u;  // 002B6B6A lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 002B6B6E push ecx
    CallAt(c, 0x000C5810, 0x002B6B74);  // 002B6B6F call 0x000C5810
    W32(c.edi, c.eax);  // 002B6B74 mov [edi], eax
    c.esi = c.esi + 0x10u;  // 002B6B76 add esi, 0x10
    c.esp = c.esp + 0x14u;  // 002B6B79 add esp, 0x14
    c.ebx = c.ebx + 0x10u;  // 002B6B7C add ebx, 0x10
    c.edi = c.edi + 0x4u;  // 002B6B7F add edi, 0x04
    if (int32_t(c.esi) < int32_t(0x8D4E78u)) goto loc_002B6B40;  // 002B6B88 jl 0x002B6B40
    c.edi = Pop(c);  // 002B6B8A pop edi
    c.esi = Pop(c);  // 002B6B8B pop esi
    c.ebp = Pop(c);  // 002B6B8C pop ebp
    c.ebx = Pop(c);  // 002B6B8D pop ebx
    c.esp = c.esp + 0x100u;  // 002B6B8E add esp, 0x100
    return Ret(c);  // 002B6B94 ret
}

// S_SetAllChannelsPaused (002B6BE0)
// every channel (eax) with a voice resumed (SndVoice_Resume) and marked running, or paused (SndVoice_Pause) and marked
// paused (+8); eax as the code leaves it
void S_SetAllChannelsPaused(X86Context& c) {
    Push(c, c.esi);  // 002B6BE0 push esi
    Push(c, c.edi);  // 002B6BE1 push edi
    c.esi = c.eax;  // 002B6BE2 mov esi, eax
    c.edi = 0x200u;  // 002B6BE4 mov edi, 0x200
    // 002B6BE9 lea esp, [esp] (filler)
loc_002B6BF0:
    c.eax = R32(c.esi);  // 002B6BF0 mov eax, [esi]
    if (c.eax == 0xFFFFFFFFu) goto loc_002B6C09;  // 002B6BF5 jz 0x002B6C09
    if (c.eax == 0xFFFFFFFFu) goto loc_002B6C09;  // 002B6BFA jz 0x002B6C09
    Push(c, c.eax);  // 002B6BFC push eax
    CallAt(c, 0x000C41B0, 0x002B6C02);  // 002B6BFD call 0x000C41B0
    c.esp = c.esp + 0x4u;  // 002B6C02 add esp, 0x04
    W8(c.esi + 0x8u, uint8_t(0x1u));  // 002B6C05 mov byte ptr [esi+0x08], 0x01
loc_002B6C09:
    c.esi = c.esi + 0x30u;  // 002B6C09 add esi, 0x30
    c.edi = c.edi - 1u;  // 002B6C0C dec edi
    if (c.edi != 0) goto loc_002B6BF0;  // 002B6C0D jnz 0x002B6BF0
    c.edi = Pop(c);  // 002B6C0F pop edi
    c.esi = Pop(c);  // 002B6C10 pop esi
    return Ret(c);  // 002B6C11 ret
}

// SoundBankManager_Dtor (002B6D60)
// a sound bank manager destroyed (stdcall): every loaded bank of each of its sets (+8 sets of 0x84 bytes, 6 banks
// from +0x78, their files 0x18 before) freed (SndBank_Free, 0xcac90) and cleared, then the base (0x28d7d0)
void SoundBankManager_Dtor(X86Context& c) {
    uint32_t ua = 0;
    c.ecx = R32(c.esp + 0x4u);  // 002B6D60 mov ecx, [esp+0x04]
    c.eax = R32(c.ecx + 0x8u);  // 002B6D64 mov eax, [ecx+0x08]
    Push(c, c.ebp);  // 002B6D67 push ebp
    c.ebp = 0u;  // 002B6D68 xor ebp, ebp
    ua = c.eax;
    W32(c.ecx, 0x8327A8u);  // 002B6D6C mov dword ptr [ecx], 0x8327A8
    if (int32_t(ua) <= 0) goto loc_002B6DC8;  // 002B6D72 jle 0x002B6DC8
    Push(c, c.ebx);  // 002B6D74 push ebx
    Push(c, c.esi);  // 002B6D75 push esi
    Push(c, c.edi);  // 002B6D76 push edi
    c.ebx = c.ecx + 0x78u;  // 002B6D77 lea ebx, [ecx+0x78]
    // 002B6D7A lea ebx, [ebx] (filler)
loc_002B6D80:
    c.esi = c.ebx;  // 002B6D80 mov esi, ebx
    c.edi = 0x6u;  // 002B6D82 mov edi, 0x06
loc_002B6D87:
    c.eax = R32(c.esi);  // 002B6D87 mov eax, [esi]
    if (c.eax != 0xFFFFFFFFu) {  // 002B6D8C jz 0x002B6DAD
        Push(c, c.eax);  // 002B6D8E push eax
        CallAt(c, 0x000C5CA0, 0x002B6D94);  // 002B6D8F call 0x000C5CA0
        c.eax = R32(c.esi - 0x18u);  // 002B6D94 mov eax, [esi-0x18]
        Push(c, c.eax);  // 002B6D97 push eax
        CallAt(c, 0x000CAC90, 0x002B6D9D);  // 002B6D98 call 0x000CAC90
        c.esp = c.esp + 0x8u;  // 002B6D9D add esp, 0x08
        W32(c.esi, 0xFFFFFFFFu);  // 002B6DA0 mov dword ptr [esi], 0xFFFFFFFF
        W32(c.esi - 0x18u, 0xFFFFFFFFu);  // 002B6DA6 mov dword ptr [esi-0x18], 0xFFFFFFFF
    }
    c.esi = c.esi + 0x4u;  // 002B6DAD add esi, 0x04
    c.edi = c.edi - 1u;  // 002B6DB0 dec edi
    if (c.edi != 0) goto loc_002B6D87;  // 002B6DB1 jnz 0x002B6D87
    c.ecx = R32(c.esp + 0x14u);  // 002B6DB3 mov ecx, [esp+0x14]
    c.eax = R32(c.ecx + 0x8u);  // 002B6DB7 mov eax, [ecx+0x08]
    c.ebp = c.ebp + 1u;  // 002B6DBA inc ebp
    c.ebx = c.ebx + 0x84u;  // 002B6DBB add ebx, 0x84
    if (int32_t(c.ebp) < int32_t(c.eax)) goto loc_002B6D80;  // 002B6DC3 jl 0x002B6D80
    c.edi = Pop(c);  // 002B6DC5 pop edi
    c.esi = Pop(c);  // 002B6DC6 pop esi
    c.ebx = Pop(c);  // 002B6DC7 pop ebx
loc_002B6DC8:
    CallAt(c, 0x0028D7D0, 0x002B6DCD);  // 002B6DC8 call 0x0028D7D0
    c.ebp = Pop(c);  // 002B6DCD pop ebp
    return Ret(c, 0x4);  // 002B6DCE ret 0x04
}

// SoundRef_GetParam (00023E50)
// a sound reference's (eax) parameter 0 or 0x1a (SndVoice_GetParam of its voice +4, default 1)
void SoundRef_GetParam(X86Context& c) {
    c.ecx = R32(c.eax + 0x4u);  // 00023E50 mov ecx, [eax+0x04]
    Push(c, 0x3F800000u);  // 00023E53 push 0x3F800000
    Push(c, 0x1Au);  // 00023E58 push 0x1A
    Push(c, c.ecx);  // 00023E5A push ecx
    CallAt(c, 0x000C59B0, 0x00023E60);  // 00023E5B call 0x000C59B0
    c.esp = c.esp + 0xCu;  // 00023E60 add esp, 0x0C
    return Ret(c);  // 00023E63 ret
}

// S_SetAllChannelsPaused_002B6BA0 (002B6BA0)
// every channel (eax) with a voice resumed (SndVoice_Resume) and marked running, or paused (SndVoice_Pause) and marked
// paused (+8); eax as the code leaves it
void S_SetAllChannelsPaused_002B6BA0(X86Context& c) {
    Push(c, c.esi);  // 002B6BA0 push esi
    Push(c, c.edi);  // 002B6BA1 push edi
    c.esi = c.eax;  // 002B6BA2 mov esi, eax
    c.edi = 0x200u;  // 002B6BA4 mov edi, 0x200
    // 002B6BA9 lea esp, [esp] (filler)
loc_002B6BB0:
    c.eax = R32(c.esi);  // 002B6BB0 mov eax, [esi]
    if (c.eax == 0xFFFFFFFFu) goto loc_002B6BC9;  // 002B6BB5 jz 0x002B6BC9
    if (c.eax == 0xFFFFFFFFu) goto loc_002B6BC9;  // 002B6BBA jz 0x002B6BC9
    Push(c, c.eax);  // 002B6BBC push eax
    CallAt(c, 0x000C4220, 0x002B6BC2);  // 002B6BBD call 0x000C4220
    c.esp = c.esp + 0x4u;  // 002B6BC2 add esp, 0x04
    W8(c.esi + 0x8u, uint8_t(0x0u));  // 002B6BC5 mov byte ptr [esi+0x08], 0x00
loc_002B6BC9:
    c.esi = c.esi + 0x30u;  // 002B6BC9 add esi, 0x30
    c.edi = c.edi - 1u;  // 002B6BCC dec edi
    if (c.edi != 0) goto loc_002B6BB0;  // 002B6BCD jnz 0x002B6BB0
    c.edi = Pop(c);  // 002B6BCF pop edi
    c.esi = Pop(c);  // 002B6BD0 pop esi
    return Ret(c);  // 002B6BD1 ret
}

// SoundRef_IsBusy (002B6C80)
// whether a sound reference (esi) is busy: its voice playing (states 2 to 5) or the reference paused (+8), and its
// sound (+4) flagged 3 (SndBank_GetEntryFlag3)
void SoundRef_IsBusy(X86Context& c) {
    c.eax = R32(c.esi);  // 002B6C80 mov eax, [esi]
    if (c.eax != 0xFFFFFFFFu) {  // 002B6C85 jz 0x002B6CA4
        Push(c, c.eax);  // 002B6C87 push eax
        CallAt(c, 0x000C4400, 0x002B6C8D);  // 002B6C88 call 0x000C4400
        c.esp = c.esp + 0x4u;  // 002B6C8D add esp, 0x04
        if (c.eax == 0x4u) goto loc_002B6CAB;  // 002B6C93 jz 0x002B6CAB
        if (c.eax == 0x2u) goto loc_002B6CAB;  // 002B6C98 jz 0x002B6CAB
        if (c.eax == 0x3u) goto loc_002B6CAB;  // 002B6C9D jz 0x002B6CAB
        if (c.eax == 0x5u) goto loc_002B6CAB;  // 002B6CA2 jz 0x002B6CAB
    }
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x8u)));  // 002B6CA4 mov al, byte ptr [esi+0x08]
    if ((c.eax & 0xFF) == 0) goto loc_002B6CC1;  // 002B6CA9 jz 0x002B6CC1
loc_002B6CAB:
    c.eax = R32(c.esi + 0x4u);  // 002B6CAB mov eax, [esi+0x04]
    Push(c, c.eax);  // 002B6CAE push eax
    CallAt(c, 0x000C5A80, 0x002B6CB4);  // 002B6CAF call 0x000C5A80
    c.esp = c.esp + 0x4u;  // 002B6CB4 add esp, 0x04
    if (c.eax == 0) goto loc_002B6CC1;  // 002B6CB9 jz 0x002B6CC1
    c.eax = 0x1u;  // 002B6CBB mov eax, 0x01
    return Ret(c);  // 002B6CC0 ret
loc_002B6CC1:
    c.eax = 0u;  // 002B6CC1 xor eax, eax
    return Ret(c);  // 002B6CC3 ret
}

// SoundRef_IsDone (002B6CD0)
// whether a sound reference (eax) is done: not paused (+8) and its voice (+0) gone or in none of the states 2 to 5;
// al the answer, the other bytes of eax as the code leaves them
void SoundRef_IsDone(X86Context& c) {
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x8u)));  // 002B6CD0 mov cl, byte ptr [eax+0x08]
    if ((c.ecx & 0xFF) != 0) goto loc_002B6CFE;  // 002B6CD5 jnz 0x002B6CFE
    c.eax = R32(c.eax);  // 002B6CD7 mov eax, [eax]
    if (c.eax != 0xFFFFFFFFu) {  // 002B6CDC jz 0x002B6CFB
        Push(c, c.eax);  // 002B6CDE push eax
        CallAt(c, 0x000C4400, 0x002B6CE4);  // 002B6CDF call 0x000C4400
        c.esp = c.esp + 0x4u;  // 002B6CE4 add esp, 0x04
        if (c.eax == 0x4u) goto loc_002B6CFE;  // 002B6CEA jz 0x002B6CFE
        if (c.eax == 0x2u) goto loc_002B6CFE;  // 002B6CEF jz 0x002B6CFE
        if (c.eax == 0x3u) goto loc_002B6CFE;  // 002B6CF4 jz 0x002B6CFE
        if (c.eax == 0x5u) goto loc_002B6CFE;  // 002B6CF9 jz 0x002B6CFE
    }
    SetLow8(c.eax, 0x1u);  // 002B6CFB mov al, 0x01
    return Ret(c);  // 002B6CFD ret
loc_002B6CFE:
    SetLow8(c.eax, 0u);  // 002B6CFE xor al, al
    return Ret(c);  // 002B6D00 ret
}

// SoundParams_Init (002B6D10): a sound parameter record set to its defaults: -1 ids, flags 0 and 1, volume and pitch
// 1.0, radius 50 to 1500 (in: EAX)
void SoundParams_Init(X86Context& c) {
    LoadSS(c, 1, R32(0x83EC30u));  // 002B6D10 movss xmm1, dword ptr [0x0083EC30]
    LoadSS(c, 0, R32(0x83EB20u));  // 002B6D18 movss xmm0, dword ptr [0x0083EB20]
    c.ecx = 0u;  // 002B6D20 xor ecx, ecx
    W32(c.eax + 0x14u, c.xmm[1].u[0]);  // 002B6D22 movss [eax+0x14], xmm1
    LoadSS(c, 1, R32(0x83EDB0u));  // 002B6D27 movss xmm1, dword ptr [0x0083EDB0]
    W32(c.eax, 0xFFFFFFFFu);  // 002B6D2F mov dword ptr [eax], 0xFFFFFFFF
    W32(c.eax + 0x4u, 0xFFFFFFFFu);  // 002B6D35 mov dword ptr [eax+0x04], 0xFFFFFFFF
    W8(c.eax + 0x8u, uint8_t((c.ecx & 0xFF)));  // 002B6D3C mov byte ptr [eax+0x08], cl
    W8(c.eax + 0x9u, uint8_t(0x1u));  // 002B6D3F mov byte ptr [eax+0x09], 0x01
    W32(c.eax + 0xCu, c.xmm[0].u[0]);  // 002B6D43 movss [eax+0x0C], xmm0
    W32(c.eax + 0x10u, c.xmm[0].u[0]);  // 002B6D48 movss [eax+0x10], xmm0
    W32(c.eax + 0x18u, c.xmm[1].u[0]);  // 002B6D4D movss [eax+0x18], xmm1
    W32(c.eax + 0x1Cu, c.xmm[0].u[0]);  // 002B6D52 movss [eax+0x1C], xmm0
    W32(c.eax + 0x2Cu, c.ecx);  // 002B6D57 mov [eax+0x2C], ecx
    W32(c.eax + 0x28u, c.ecx);  // 002B6D5A mov [eax+0x28], ecx
    return Ret(c);  // 002B6D5D ret
}

// S_UpdateCrossfade (002C8830)
// the music crossfade (`fade`, eax: old track handle +0, new track handle +4, volume +8, the two levels +0xc and
// +0x10, length +0x14, time +0x18, state +0x1c) moved on by `dt`: state 1 fades the old track in (+0xc falls to 0
// as +0x10 rises to 1), state 2 the other way, and when the time reaches the length the state ends (0) with the
// levels at their ends, and in state 2 the new track's sound stopped (0x2c3400) and its handle cleared. Both tracks'
// voices then set to their levels. Other states do nothing. `slot` is the caller's argument slot of dt, which the
// code reuses for the levels; eax as the code leaves it
void S_UpdateCrossfade(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    Push(c, c.esi);  // 002C8830 push esi
    c.esi = c.eax;  // 002C8831 mov esi, eax
    c.eax = R32(c.esi + 0x1Cu);  // 002C8833 mov eax, [esi+0x1C]
    ua = c.eax; ub = 0x1u;
    Push(c, c.edi);  // 002C8839 push edi
    if (ua != ub) goto loc_002C8A32;  // 002C883A jnz 0x002C8A32
    LoadSS(c, 0, R32(c.esp + 0xCu));  // 002C8840 movss xmm0, dword ptr [esp+0x0C]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esi + 0x18u));  // 002C8846 addss xmm0, [esi+0x18]
    fa = c.xmm[0].f[0]; fb = F(c.esi + 0x14u);
    LoadSS(c, 2, R32(0x83EB20u));  // 002C884F movss xmm2, dword ptr [0x0083EB20]
    c.xmm[1] = c.xmm[0];  // 002C8857 movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] / F(c.esi + 0x14u);  // 002C885A divss xmm1, [esi+0x14]
    c.xmm[3] = c.xmm[2];  // 002C885F movaps xmm3, xmm2
    c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[1].f[0];  // 002C8862 subss xmm3, xmm1
    W32(c.esi + 0x18u, c.xmm[0].u[0]);  // 002C8866 movss [esi+0x18], xmm0
    W32(c.esi + 0x10u, c.xmm[1].u[0]);  // 002C886B movss [esi+0x10], xmm1
    W32(c.esi + 0xCu, c.xmm[3].u[0]);  // 002C8870 movss [esi+0x0C], xmm3
    if (fa >= fb) {  // 002C8875 jb 0x002C888B
        c.xmm[0] = X86Xmm{};  // 002C8877 xorps xmm0, xmm0
        W32(c.esi + 0x10u, c.xmm[2].u[0]);  // 002C887A movss [esi+0x10], xmm2
        W32(c.esi + 0xCu, c.xmm[0].u[0]);  // 002C887F movss [esi+0x0C], xmm0
        W32(c.esi + 0x1Cu, 0x0u);  // 002C8884 mov dword ptr [esi+0x1C], 0x00
    }
    c.ecx = R32(c.esi);  // 002C888B mov ecx, [esi]
    c.eax = c.ecx;  // 002C888D mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002C888F and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x200u)) goto loc_002C8959;  // 002C8899 jnl 0x002C8959
    c.edi = R32(c.eax * 8 + 0x962864u);  // 002C889F mov edi, [eax*8+0x962864]
    c.edx = c.ecx;  // 002C88A6 mov edx, ecx
    c.edx = c.edx >> 12u;  // 002C88A8 shr edx, 0x0C
    if (c.edx != c.edi) goto loc_002C8959;  // 002C88AD jnz 0x002C8959
    c.edx = R32(c.eax * 8 + 0x962860u);  // 002C88B3 mov edx, [eax*8+0x962860]
    if (c.edx == 0) goto loc_002C8959;  // 002C88BC jz 0x002C8959
    c.eax = c.ecx;  // 002C88C2 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002C88C4 and eax, 0xFFF
    c.edx = 0u;  // 002C88C9 xor edx, edx
    if (int32_t(c.eax) >= int32_t(0x200u)) goto loc_002C88E7;  // 002C88D0 jnl 0x002C88E7
    c.edi = R32(c.eax * 8 + 0x962864u);  // 002C88D2 mov edi, [eax*8+0x962864]
    c.ecx = c.ecx >> 12u;  // 002C88D9 shr ecx, 0x0C
    if (c.ecx != c.edi) goto loc_002C88E7;  // 002C88DE jnz 0x002C88E7
    c.edx = R32(c.eax * 8 + 0x962860u);  // 002C88E0 mov edx, [eax*8+0x962860]
loc_002C88E7:
    c.eax = R32(c.edx + 0x4u);  // 002C88E7 mov eax, [edx+0x04]
    Push(c, 0x3F800000u);  // 002C88EA push 0x3F800000
    Push(c, 0x0u);  // 002C88EF push 0x00
    Push(c, c.eax);  // 002C88F1 push eax
    CallAt(c, 0x000C59B0, 0x002C88F7);  // 002C88F2 call 0x000C59B0
    c.ecx = R32(c.esi);  // 002C88F7 mov ecx, [esi]
    { uint32_t ea = (uint32_t)(c.esi + 0x8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002C88F9 fmul [esi+0x08]
    c.eax = c.ecx;  // 002C88FC mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002C88FE and eax, 0xFFF
    { uint32_t ea = (uint32_t)(c.esi + 0xCu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002C8903 fmul [esi+0x0C]
    c.esp = c.esp + 0xCu;  // 002C8906 add esp, 0x0C
    c.edi = 0u;  // 002C8909 xor edi, edi
    ua = c.eax; ub = 0x200u;
    FstpF(c, c.esp + 0xCu);  // 002C8910 fstp [esp+0x0C]
    if (int32_t(ua) >= int32_t(ub)) goto loc_002C892B;  // 002C8914 jnl 0x002C892B
    c.edx = R32(c.eax * 8 + 0x962864u);  // 002C8916 mov edx, [eax*8+0x962864]
    c.ecx = c.ecx >> 12u;  // 002C891D shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002C892B;  // 002C8922 jnz 0x002C892B
    c.edi = R32(c.eax * 8 + 0x962860u);  // 002C8924 mov edi, [eax*8+0x962860]
loc_002C892B:
    c.eax = R32(c.edi);  // 002C892B mov eax, [edi]
    if (c.eax == 0xFFFFFFFFu) goto loc_002C8959;  // 002C8930 jz 0x002C8959
    LoadSS(c, 0, R32(c.edi + 0x1Cu));  // 002C8932 movss xmm0, dword ptr [edi+0x1C]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0xCu));  // 002C8937 mulss xmm0, [esp+0x0C]
    Push(c, c.ecx);  // 002C893D push ecx
    W32(c.esp, c.xmm[0].u[0]);  // 002C893E movss [esp], xmm0
    Push(c, 0x0u);  // 002C8943 push 0x00
    Push(c, c.eax);  // 002C8945 push eax
    CallAt(c, 0x000C44F0, 0x002C894B);  // 002C8946 call 0x000C44F0
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 002C894B movss xmm0, dword ptr [esp+0x18]
    c.esp = c.esp + 0xCu;  // 002C8951 add esp, 0x0C
    W32(c.edi + 0x10u, c.xmm[0].u[0]);  // 002C8954 movss [edi+0x10], xmm0
loc_002C8959:
    c.ecx = R32(c.esi + 0x4u);  // 002C8959 mov ecx, [esi+0x04]
    c.eax = c.ecx;  // 002C895C mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002C895E and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x200u)) goto loc_002C8BB6;  // 002C8968 jnl 0x002C8BB6
    c.edi = R32(c.eax * 8 + 0x962864u);  // 002C896E mov edi, [eax*8+0x962864]
    c.edx = c.ecx;  // 002C8975 mov edx, ecx
    c.edx = c.edx >> 12u;  // 002C8977 shr edx, 0x0C
    if (c.edx != c.edi) goto loc_002C8BB6;  // 002C897C jnz 0x002C8BB6
    c.edx = R32(c.eax * 8 + 0x962860u);  // 002C8982 mov edx, [eax*8+0x962860]
    if (c.edx == 0) goto loc_002C8BB6;  // 002C898B jz 0x002C8BB6
    c.eax = c.ecx;  // 002C8991 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002C8993 and eax, 0xFFF
    c.edx = 0u;  // 002C8998 xor edx, edx
    if (int32_t(c.eax) >= int32_t(0x200u)) goto loc_002C89B6;  // 002C899F jnl 0x002C89B6
    c.edi = R32(c.eax * 8 + 0x962864u);  // 002C89A1 mov edi, [eax*8+0x962864]
    c.ecx = c.ecx >> 12u;  // 002C89A8 shr ecx, 0x0C
    if (c.ecx != c.edi) goto loc_002C89B6;  // 002C89AD jnz 0x002C89B6
    c.edx = R32(c.eax * 8 + 0x962860u);  // 002C89AF mov edx, [eax*8+0x962860]
loc_002C89B6:
    c.eax = R32(c.edx + 0x4u);  // 002C89B6 mov eax, [edx+0x04]
    Push(c, 0x3F800000u);  // 002C89B9 push 0x3F800000
    Push(c, 0x0u);  // 002C89BE push 0x00
    Push(c, c.eax);  // 002C89C0 push eax
    CallAt(c, 0x000C59B0, 0x002C89C6);  // 002C89C1 call 0x000C59B0
    { uint32_t ea = (uint32_t)(c.esi + 0x8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002C89C6 fmul [esi+0x08]
    c.esp = c.esp + 0xCu;  // 002C89C9 add esp, 0x0C
    c.edi = 0u;  // 002C89CC xor edi, edi
    { uint32_t ea = (uint32_t)(c.esi + 0x10u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002C89CE fmul [esi+0x10]
    c.esi = R32(c.esi + 0x4u);  // 002C89D1 mov esi, [esi+0x04]
    c.eax = c.esi;  // 002C89D4 mov eax, esi
    c.eax = c.eax & 0xFFFu;  // 002C89D6 and eax, 0xFFF
    ua = c.eax; ub = 0x200u;
    FstpF(c, c.esp + 0xCu);  // 002C89E0 fstp [esp+0x0C]
    if (int32_t(ua) >= int32_t(ub)) goto loc_002C89FB;  // 002C89E4 jnl 0x002C89FB
    c.ecx = R32(c.eax * 8 + 0x962864u);  // 002C89E6 mov ecx, [eax*8+0x962864]
    c.esi = c.esi >> 12u;  // 002C89ED shr esi, 0x0C
    if (c.esi != c.ecx) goto loc_002C89FB;  // 002C89F2 jnz 0x002C89FB
    c.edi = R32(c.eax * 8 + 0x962860u);  // 002C89F4 mov edi, [eax*8+0x962860]
loc_002C89FB:
    c.eax = R32(c.edi);  // 002C89FB mov eax, [edi]
    if (c.eax == 0xFFFFFFFFu) goto loc_002C8BB6;  // 002C8A00 jz 0x002C8BB6
    LoadSS(c, 0, R32(c.edi + 0x1Cu));  // 002C8A06 movss xmm0, dword ptr [edi+0x1C]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0xCu));  // 002C8A0B mulss xmm0, [esp+0x0C]
    Push(c, c.ecx);  // 002C8A11 push ecx
    W32(c.esp, c.xmm[0].u[0]);  // 002C8A12 movss [esp], xmm0
    Push(c, 0x0u);  // 002C8A17 push 0x00
    Push(c, c.eax);  // 002C8A19 push eax
    CallAt(c, 0x000C44F0, 0x002C8A1F);  // 002C8A1A call 0x000C44F0
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 002C8A1F movss xmm0, dword ptr [esp+0x18]
    c.esp = c.esp + 0xCu;  // 002C8A25 add esp, 0x0C
    W32(c.edi + 0x10u, c.xmm[0].u[0]);  // 002C8A28 movss [edi+0x10], xmm0
    c.edi = Pop(c);  // 002C8A2D pop edi
    c.esi = Pop(c);  // 002C8A2E pop esi
    return Ret(c, 0x4);  // 002C8A2F ret 0x04
loc_002C8A32:
    if (c.eax != 0x2u) goto loc_002C8BB6;  // 002C8A35 jnz 0x002C8BB6
    LoadSS(c, 0, R32(c.esp + 0xCu));  // 002C8A3B movss xmm0, dword ptr [esp+0x0C]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esi + 0x18u));  // 002C8A41 addss xmm0, [esi+0x18]
    fa = c.xmm[0].f[0]; fb = F(c.esi + 0x14u);
    LoadSS(c, 2, R32(0x83EB20u));  // 002C8A4A movss xmm2, dword ptr [0x0083EB20]
    c.xmm[1] = c.xmm[0];  // 002C8A52 movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] / F(c.esi + 0x14u);  // 002C8A55 divss xmm1, [esi+0x14]
    c.xmm[3] = c.xmm[2];  // 002C8A5A movaps xmm3, xmm2
    c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[1].f[0];  // 002C8A5D subss xmm3, xmm1
    W32(c.esi + 0x18u, c.xmm[0].u[0]);  // 002C8A61 movss [esi+0x18], xmm0
    W32(c.esi + 0xCu, c.xmm[1].u[0]);  // 002C8A66 movss [esi+0x0C], xmm1
    W32(c.esi + 0x10u, c.xmm[3].u[0]);  // 002C8A6B movss [esi+0x10], xmm3
    if (fa >= fb) {  // 002C8A70 jb 0x002C8AAA
        c.xmm[0] = X86Xmm{};  // 002C8A72 xorps xmm0, xmm0
        Push(c, c.ebx);  // 002C8A75 push ebx
        c.ebx = c.esi + 0x4u;  // 002C8A76 lea ebx, [esi+0x04]
        c.eax = c.ebx;  // 002C8A79 mov eax, ebx
        W32(c.esi + 0x10u, c.xmm[0].u[0]);  // 002C8A7B movss [esi+0x10], xmm0
        W32(c.esi + 0xCu, c.xmm[2].u[0]);  // 002C8A80 movss [esi+0x0C], xmm2
        W32(c.esi + 0x1Cu, 0x0u);  // 002C8A85 mov dword ptr [esi+0x1C], 0x00
        CallAt(c, 0x00013890, 0x002C8A91);  // 002C8A8C call 0x00013890
        if (c.eax != 0) {  // 002C8A93 jz 0x002C8AA9
            c.eax = c.ebx;  // 002C8A95 mov eax, ebx
            CallAt(c, 0x00013890, 0x002C8A9C);  // 002C8A97 call 0x00013890
            c.edi = c.eax;  // 002C8A9C mov edi, eax
            CallAt(c, 0x002C3400, 0x002C8AA3);  // 002C8A9E call 0x002C3400
            W32(c.ebx, 0x0u);  // 002C8AA3 mov dword ptr [ebx], 0x00
        }
        c.ebx = Pop(c);  // 002C8AA9 pop ebx
    }
    c.ecx = R32(c.esi);  // 002C8AAA mov ecx, [esi]
    c.eax = c.ecx;  // 002C8AAC mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002C8AAE and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x200u)) goto loc_002C8B2E;  // 002C8AB8 jnl 0x002C8B2E
    c.edx = R32(c.eax * 8 + 0x962864u);  // 002C8ABA mov edx, [eax*8+0x962864]
    c.ecx = c.ecx >> 12u;  // 002C8AC1 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002C8B2E;  // 002C8AC6 jnz 0x002C8B2E
    c.ecx = R32(c.eax * 8 + 0x962860u);  // 002C8AC8 mov ecx, [eax*8+0x962860]
    if (c.ecx == 0) goto loc_002C8B2E;  // 002C8AD1 jz 0x002C8B2E
    c.eax = c.esi;  // 002C8AD3 mov eax, esi
    CallAt(c, 0x00013890, 0x002C8ADA);  // 002C8AD5 call 0x00013890
    c.ecx = R32(c.eax + 0x4u);  // 002C8ADA mov ecx, [eax+0x04]
    Push(c, 0x3F800000u);  // 002C8ADD push 0x3F800000
    Push(c, 0x0u);  // 002C8AE2 push 0x00
    Push(c, c.ecx);  // 002C8AE4 push ecx
    CallAt(c, 0x000C59B0, 0x002C8AEA);  // 002C8AE5 call 0x000C59B0
    { uint32_t ea = (uint32_t)(c.esi + 0x8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002C8AEA fmul [esi+0x08]
    c.esp = c.esp + 0xCu;  // 002C8AED add esp, 0x0C
    c.eax = c.esi;  // 002C8AF0 mov eax, esi
    { uint32_t ea = (uint32_t)(c.esi + 0xCu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002C8AF2 fmul [esi+0x0C]
    FstpF(c, c.esp + 0xCu);  // 002C8AF5 fstp [esp+0x0C]
    CallAt(c, 0x00013890, 0x002C8AFE);  // 002C8AF9 call 0x00013890
    c.edi = c.eax;  // 002C8AFE mov edi, eax
    c.eax = R32(c.edi);  // 002C8B00 mov eax, [edi]
    if (c.eax == 0xFFFFFFFFu) goto loc_002C8B2E;  // 002C8B05 jz 0x002C8B2E
    LoadSS(c, 0, R32(c.edi + 0x1Cu));  // 002C8B07 movss xmm0, dword ptr [edi+0x1C]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0xCu));  // 002C8B0C mulss xmm0, [esp+0x0C]
    Push(c, c.ecx);  // 002C8B12 push ecx
    W32(c.esp, c.xmm[0].u[0]);  // 002C8B13 movss [esp], xmm0
    Push(c, 0x0u);  // 002C8B18 push 0x00
    Push(c, c.eax);  // 002C8B1A push eax
    CallAt(c, 0x000C44F0, 0x002C8B20);  // 002C8B1B call 0x000C44F0
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 002C8B20 movss xmm0, dword ptr [esp+0x18]
    c.esp = c.esp + 0xCu;  // 002C8B26 add esp, 0x0C
    W32(c.edi + 0x10u, c.xmm[0].u[0]);  // 002C8B29 movss [edi+0x10], xmm0
loc_002C8B2E:
    c.ecx = R32(c.esi + 0x4u);  // 002C8B2E mov ecx, [esi+0x04]
    c.edi = c.esi + 0x4u;  // 002C8B31 lea edi, [esi+0x04]
    c.eax = c.ecx;  // 002C8B34 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002C8B36 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x200u)) goto loc_002C8BB6;  // 002C8B40 jnl 0x002C8BB6
    c.edx = R32(c.eax * 8 + 0x962864u);  // 002C8B42 mov edx, [eax*8+0x962864]
    c.ecx = c.ecx >> 12u;  // 002C8B49 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002C8BB6;  // 002C8B4E jnz 0x002C8BB6
    c.ecx = R32(c.eax * 8 + 0x962860u);  // 002C8B50 mov ecx, [eax*8+0x962860]
    if (c.ecx == 0) goto loc_002C8BB6;  // 002C8B59 jz 0x002C8BB6
    c.eax = c.edi;  // 002C8B5B mov eax, edi
    CallAt(c, 0x00013890, 0x002C8B62);  // 002C8B5D call 0x00013890
    c.edx = R32(c.eax + 0x4u);  // 002C8B62 mov edx, [eax+0x04]
    Push(c, 0x3F800000u);  // 002C8B65 push 0x3F800000
    Push(c, 0x0u);  // 002C8B6A push 0x00
    Push(c, c.edx);  // 002C8B6C push edx
    CallAt(c, 0x000C59B0, 0x002C8B72);  // 002C8B6D call 0x000C59B0
    { uint32_t ea = (uint32_t)(c.esi + 0x8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002C8B72 fmul [esi+0x08]
    c.esp = c.esp + 0xCu;  // 002C8B75 add esp, 0x0C
    c.eax = c.edi;  // 002C8B78 mov eax, edi
    { uint32_t ea = (uint32_t)(c.esi + 0x10u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002C8B7A fmul [esi+0x10]
    FstpF(c, c.esp + 0xCu);  // 002C8B7D fstp [esp+0x0C]
    CallAt(c, 0x00013890, 0x002C8B86);  // 002C8B81 call 0x00013890
    c.esi = c.eax;  // 002C8B86 mov esi, eax
    c.eax = R32(c.esi);  // 002C8B88 mov eax, [esi]
    if (c.eax == 0xFFFFFFFFu) goto loc_002C8BB6;  // 002C8B8D jz 0x002C8BB6
    LoadSS(c, 0, R32(c.esi + 0x1Cu));  // 002C8B8F movss xmm0, dword ptr [esi+0x1C]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0xCu));  // 002C8B94 mulss xmm0, [esp+0x0C]
    Push(c, c.ecx);  // 002C8B9A push ecx
    W32(c.esp, c.xmm[0].u[0]);  // 002C8B9B movss [esp], xmm0
    Push(c, 0x0u);  // 002C8BA0 push 0x00
    Push(c, c.eax);  // 002C8BA2 push eax
    CallAt(c, 0x000C44F0, 0x002C8BA8);  // 002C8BA3 call 0x000C44F0
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 002C8BA8 movss xmm0, dword ptr [esp+0x18]
    W32(c.esi + 0x10u, c.xmm[0].u[0]);  // 002C8BAE movss [esi+0x10], xmm0
    c.esp = c.esp + 0xCu;  // 002C8BB3 add esp, 0x0C
loc_002C8BB6:
    c.edi = Pop(c);  // 002C8BB6 pop edi
    c.esi = Pop(c);  // 002C8BB7 pop esi
    return Ret(c, 0x4);  // 002C8BB8 ret 0x04
}

// S_StopSoundHandle (002C8BC0)
// a sound handle (at esi) stopped: when its slot (low 12 bits, below 0x200) is live with the handle's generation and
// a channel (0x962860 + slot*8), the channel stopped (S_StopChannel, edi) and the handle cleared
void S_StopSoundHandle(X86Context& c) {
    c.ecx = R32(c.esi);  // 002C8BC0 mov ecx, [esi]
    c.eax = c.ecx;  // 002C8BC2 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002C8BC4 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x200u)) goto loc_002C8C1D;  // 002C8BCE jnl 0x002C8C1D
    c.edx = c.ecx;  // 002C8BD0 mov edx, ecx
    Push(c, c.edi);  // 002C8BD2 push edi
    c.edi = R32(c.eax * 8 + 0x962864u);  // 002C8BD3 mov edi, [eax*8+0x962864]
    c.edx = c.edx >> 12u;  // 002C8BDA shr edx, 0x0C
    if (c.edx != c.edi) goto loc_002C8C1C;  // 002C8BDF jnz 0x002C8C1C
    c.eax = R32(c.eax * 8 + 0x962860u);  // 002C8BE1 mov eax, [eax*8+0x962860]
    if (c.eax == 0) goto loc_002C8C1C;  // 002C8BEA jz 0x002C8C1C
    c.eax = c.ecx;  // 002C8BEC mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002C8BEE and eax, 0xFFF
    c.edi = 0u;  // 002C8BF3 xor edi, edi
    if (int32_t(c.eax) >= int32_t(0x200u)) goto loc_002C8C11;  // 002C8BFA jnl 0x002C8C11
    c.edx = R32(c.eax * 8 + 0x962864u);  // 002C8BFC mov edx, [eax*8+0x962864]
    c.ecx = c.ecx >> 12u;  // 002C8C03 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002C8C11;  // 002C8C08 jnz 0x002C8C11
    c.edi = R32(c.eax * 8 + 0x962860u);  // 002C8C0A mov edi, [eax*8+0x962860]
loc_002C8C11:
    CallAt(c, 0x002C3400, 0x002C8C16);  // 002C8C11 call 0x002C3400
    W32(c.esi, 0x0u);  // 002C8C16 mov dword ptr [esi], 0x00
loc_002C8C1C:
    c.edi = Pop(c);  // 002C8C1C pop edi
loc_002C8C1D:
    return Ret(c);  // 002C8C1D ret
}

// S_StopUnpausedChannels (002C8D30)
// the channels (eax) that are not paused stopped (S_StopChannel with the channel in edi); eax as the code leaves it
void S_StopUnpausedChannels(X86Context& c) {
    Push(c, c.esi);  // 002C8D30 push esi
    Push(c, c.edi);  // 002C8D31 push edi
    c.edi = c.eax;  // 002C8D32 mov edi, eax
    c.esi = 0x200u;  // 002C8D34 mov esi, 0x200
    // 002C8D39 lea esp, [esp] (filler)
loc_002C8D40:
    SetLow8(c.eax, uint32_t(R8(c.edi + 0x8u)));  // 002C8D40 mov al, byte ptr [edi+0x08]
    if ((c.eax & 0xFF) == 0) {  // 002C8D45 jnz 0x002C8D4C
        CallAt(c, 0x002C3400, 0x002C8D4C);  // 002C8D47 call 0x002C3400
    }
    c.edi = c.edi + 0x30u;  // 002C8D4C add edi, 0x30
    c.esi = c.esi - 1u;  // 002C8D4F dec esi
    if (c.esi != 0) goto loc_002C8D40;  // 002C8D50 jnz 0x002C8D40
    c.edi = Pop(c);  // 002C8D52 pop edi
    c.esi = Pop(c);  // 002C8D53 pop esi
    return Ret(c);  // 002C8D54 ret
}

// S_StopAllSounds (002C8D60)
// all channels (ebx, 0x200 of 0x30 bytes) stopped (S_StopChannel), the music handle (at 0x95f4cc) stopped and its
// fade (+0x14, +0x18, +0x1c 2) reset, then the channels updated (S_UpdateChannels)
void S_StopAllSounds(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 002C8D60 push esi
    Push(c, c.edi);  // 002C8D61 push edi
    c.edi = c.ebx;  // 002C8D62 mov edi, ebx
    c.esi = 0x200u;  // 002C8D64 mov esi, 0x200
    // 002C8D69 lea esp, [esp] (filler)
loc_002C8D70:
    CallAt(c, 0x002C3400, 0x002C8D75);  // 002C8D70 call 0x002C3400
    c.edi = c.edi + 0x30u;  // 002C8D75 add edi, 0x30
    c.esi = c.esi - 1u;  // 002C8D78 dec esi
    if (c.esi != 0) goto loc_002C8D70;  // 002C8D79 jnz 0x002C8D70
    c.edx = R32(0x95F4CCu);  // 002C8D7B mov edx, [0x0095F4CC]
    c.ecx = R32(c.edx);  // 002C8D81 mov ecx, [edx]
    c.eax = c.ecx;  // 002C8D83 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002C8D85 and eax, 0xFFF
    ua = c.eax; ub = 0x200u;
    c.esi = c.edx;  // 002C8D8F mov esi, edx
    if (int32_t(ua) >= int32_t(ub)) goto loc_002C8DE6;  // 002C8D91 jnl 0x002C8DE6
    Push(c, c.ebp);  // 002C8D93 push ebp
    c.ebp = R32(c.eax * 8 + 0x962864u);  // 002C8D94 mov ebp, [eax*8+0x962864]
    c.edi = c.ecx;  // 002C8D9B mov edi, ecx
    c.edi = c.edi >> 12u;  // 002C8D9D shr edi, 0x0C
    ua = c.edi; ub = c.ebp;
    c.ebp = Pop(c);  // 002C8DA2 pop ebp
    if (ua != ub) goto loc_002C8DE6;  // 002C8DA3 jnz 0x002C8DE6
    c.eax = R32(c.eax * 8 + 0x962860u);  // 002C8DA5 mov eax, [eax*8+0x962860]
    if (c.eax == 0) goto loc_002C8DE6;  // 002C8DAE jz 0x002C8DE6
    c.eax = c.ecx;  // 002C8DB0 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002C8DB2 and eax, 0xFFF
    c.edi = 0u;  // 002C8DB7 xor edi, edi
    if (int32_t(c.eax) >= int32_t(0x200u)) goto loc_002C8DD5;  // 002C8DBE jnl 0x002C8DD5
    c.edx = R32(c.eax * 8 + 0x962864u);  // 002C8DC0 mov edx, [eax*8+0x962864]
    c.ecx = c.ecx >> 12u;  // 002C8DC7 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002C8DD5;  // 002C8DCC jnz 0x002C8DD5
    c.edi = R32(c.eax * 8 + 0x962860u);  // 002C8DCE mov edi, [eax*8+0x962860]
loc_002C8DD5:
    CallAt(c, 0x002C3400, 0x002C8DDA);  // 002C8DD5 call 0x002C3400
    c.edx = R32(0x95F4CCu);  // 002C8DDA mov edx, [0x0095F4CC]
    W32(c.esi, 0x0u);  // 002C8DE0 mov dword ptr [esi], 0x00
loc_002C8DE6:
    c.xmm[0] = X86Xmm{};  // 002C8DE6 xorps xmm0, xmm0
    Push(c, c.ebx);  // 002C8DE9 push ebx
    W32(c.edx + 0x1Cu, 0x2u);  // 002C8DEA mov dword ptr [edx+0x1C], 0x02
    W32(c.edx + 0x14u, c.xmm[0].u[0]);  // 002C8DF1 movss [edx+0x14], xmm0
    W32(c.edx + 0x18u, c.xmm[0].u[0]);  // 002C8DF6 movss [edx+0x18], xmm0
    CallAt(c, 0x002C8C20, 0x002C8E00);  // 002C8DFB call 0x002C8C20
    c.edi = Pop(c);  // 002C8E00 pop edi
    c.esi = Pop(c);  // 002C8E01 pop esi
    return Ret(c);  // 002C8E02 ret
}

// S_StopChannelByHandle (002C8E10): the channel of a sound handle (the argument, serial checked against 0x962860)
// stopped (S_StopChannel) (ret 4)
void S_StopChannelByHandle(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002C8E10 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002C8E14 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002C8E16 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x200u)) goto loc_002C8E5B;  // 002C8E20 jnl 0x002C8E5B
    c.edx = R32(c.eax * 8 + 0x962864u);  // 002C8E22 mov edx, [eax*8+0x962864]
    c.ecx = c.ecx >> 12u;  // 002C8E29 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002C8E5B;  // 002C8E2E jnz 0x002C8E5B
    c.edx = R32(c.eax * 8 + 0x962860u);  // 002C8E30 mov edx, [eax*8+0x962860]
    if (c.edx == 0) goto loc_002C8E5B;  // 002C8E39 jz 0x002C8E5B
    Push(c, c.edi);  // 002C8E3B push edi
    c.edi = 0u;  // 002C8E3C xor edi, edi
    if (int32_t(c.eax) >= int32_t(0x200u)) goto loc_002C8E55;  // 002C8E43 jnl 0x002C8E55
    if (c.ecx != R32(c.eax * 8 + 0x962864u)) goto loc_002C8E55;  // 002C8E4C jnz 0x002C8E55
    c.edi = R32(c.eax * 8 + 0x962860u);  // 002C8E4E mov edi, [eax*8+0x962860]
loc_002C8E55:
    CallAt(c, 0x002C3400, 0x002C8E5A);  // 002C8E55 call 0x002C3400
    c.edi = Pop(c);  // 002C8E5A pop edi
loc_002C8E5B:
    return Ret(c, 0x4);  // 002C8E5B ret 0x04
}

// S_StopChannelThunk (002C8E60): a jump to S_StopChannel
void S_StopChannelThunk(X86Context& c) {
    return Jump(c, 0x002C3400);  // 002C8E60 jmp 0x002C3400
}

// S_PlaySoundByHash (002C8E70): a sound by its hash (S_FindSoundByHash) played (S_PlaySoundAlias) with the ten
// arguments into esi, or esi's handle cleared when it is not found (ret 0x28) (in: EAX, ESI)
void S_PlaySoundByHash(X86Context& c) {
    if (c.eax != 0) {  // 002C8E72 jz 0x002C8E82
        Push(c, c.eax);  // 002C8E74 push eax
        CallAt(c, 0x000C5810, 0x002C8E7A);  // 002C8E75 call 0x000C5810
        c.esp = c.esp + 0x4u;  // 002C8E7A add esp, 0x04
        if (c.eax != 0xFFFFFFFFu) goto loc_002C8E8D;  // 002C8E80 jnz 0x002C8E8D
    }
    W32(c.esi, 0x0u);  // 002C8E82 mov dword ptr [esi], 0x00
    c.eax = c.esi;  // 002C8E88 mov eax, esi
    return Ret(c, 0x28);  // 002C8E8A ret 0x28
loc_002C8E8D:
    c.ecx = R32(c.esp + 0x28u);  // 002C8E8D mov ecx, [esp+0x28]
    c.edx = R32(c.esp + 0x24u);  // 002C8E91 mov edx, [esp+0x24]
    Push(c, c.ecx);  // 002C8E95 push ecx
    c.ecx = R32(c.esp + 0x24u);  // 002C8E96 mov ecx, [esp+0x24]
    Push(c, c.edx);  // 002C8E9A push edx
    c.edx = R32(c.esp + 0x24u);  // 002C8E9B mov edx, [esp+0x24]
    Push(c, c.ecx);  // 002C8E9F push ecx
    c.ecx = R32(c.esp + 0x24u);  // 002C8EA0 mov ecx, [esp+0x24]
    Push(c, c.edx);  // 002C8EA4 push edx
    c.edx = R32(c.esp + 0x24u);  // 002C8EA5 mov edx, [esp+0x24]
    Push(c, c.ecx);  // 002C8EA9 push ecx
    c.ecx = R32(c.esp + 0x24u);  // 002C8EAA mov ecx, [esp+0x24]
    Push(c, c.edx);  // 002C8EAE push edx
    c.edx = R32(c.esp + 0x24u);  // 002C8EAF mov edx, [esp+0x24]
    Push(c, c.ecx);  // 002C8EB3 push ecx
    c.ecx = R32(c.esp + 0x24u);  // 002C8EB4 mov ecx, [esp+0x24]
    Push(c, c.edx);  // 002C8EB8 push edx
    Push(c, c.ecx);  // 002C8EB9 push ecx
    c.ecx = R32(c.esp + 0x28u);  // 002C8EBA mov ecx, [esp+0x28]
    Push(c, c.esi);  // 002C8EBE push esi
    CallAt(c, 0x002C30A0, 0x002C8EC4);  // 002C8EBF call 0x002C30A0
    c.eax = c.esi;  // 002C8EC4 mov eax, esi
    return Ret(c, 0x28);  // 002C8EC6 ret 0x28
}

// S_UpdateAmbientEmitters (002EA4F0)
// S_UpdateAmbientEmitters(level, frame time), stdcall. Nothing with a frame time of 0. Else clears level +0x198 and
// +0x19c and, for each of the 99 groups (level +4) with emitters (+0x30 the count, +0x34 the 0x60-byte emitters),
// each emitter not done: finds its running effect by id; then by state
//   0: counts the first delay down by 1.0 a frame; at or below 0 resolves the trigger key into its entry (none found:
//      no trigger), and with the trigger off goes to 4, else starts the alias, keeps the id and goes to 1;
//   1: with the effect running goes to 2, else is done (5);
//   2: running with the trigger off, frees the effect and goes to 4; stopped with the trigger off goes to 4; stopped
//      with it on, repeats (bit 0 of +0x48) after a random wait between +0x4c and +0x4e hundredths (state 3), or at
//      once with a wait of 0, or is done without the repeat bit;
//   3: counts the wait down by the frame time and at or below 0 starts the alias again (state 2);
//   4: with the trigger on, goes to 2.
// A running effect then hands the emitter to each of its components (vtable +0x24).
void S_UpdateAmbientEmitters(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    c.xmm[3] = X86Xmm{};  // 002EA4F0 xorps xmm3, xmm3
    LoadSS(c, 0, R32(c.esp + 0x8u));  // 002EA4F3 movss xmm0, dword ptr [esp+0x08]
    c.esp = c.esp - 0x14u;  // 002EA4F9 sub esp, 0x14
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[3].f[0]));  // 002EA4FF lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_002EA805;  // 002EA503 jnp 0x002EA805
    c.eax = R32(c.esp + 0x18u);  // 002EA509 mov eax, [esp+0x18]
    c.edx = R32(0x95F534u);  // 002EA50D mov edx, [0x0095F534]
    Push(c, c.ebx);  // 002EA513 push ebx
    c.ecx = 0u;  // 002EA514 xor ecx, ecx
    Push(c, c.ebp);  // 002EA516 push ebp
    W32(c.eax + 0x198u, c.ecx);  // 002EA517 mov [eax+0x198], ecx
    W32(c.eax + 0x19Cu, c.ecx);  // 002EA51D mov [eax+0x19C], ecx
    c.edx = R32(c.edx + 0x8u);  // 002EA523 mov edx, [edx+0x08]
    Push(c, c.esi);  // 002EA526 push esi
    c.esi = R32(0x95F5B4u);  // 002EA527 mov esi, [0x0095F5B4]
    c.eax = c.eax + 0x4u;  // 002EA52D add eax, 0x04
    Push(c, c.edi);  // 002EA530 push edi
    W32(c.esp + 0x14u, c.edx);  // 002EA531 mov [esp+0x14], edx
    W32(c.esp + 0x10u, c.ecx);  // 002EA535 mov [esp+0x10], ecx
    W32(c.esp + 0x1Cu, c.eax);  // 002EA539 mov [esp+0x1C], eax
    // 002EA53D lea ecx, [ecx] (filler)
loc_002EA540:
    c.eax = R32(c.eax);  // 002EA540 mov eax, [eax]
    ua = c.eax;
    W32(c.esp + 0x20u, c.eax);  // 002EA544 mov [esp+0x20], eax
    if (ua == 0) goto loc_002EA7E4;  // 002EA548 jz 0x002EA7E4
    c.ecx = R32(c.eax + 0x30u);  // 002EA54E mov ecx, [eax+0x30]
    c.ebp = 0u;  // 002EA551 xor ebp, ebp
    ua = c.ecx;
    W32(c.esp + 0x18u, c.ebp);  // 002EA555 mov [esp+0x18], ebp
    if (int32_t(ua) == 0) goto loc_002EA7E4;  // 002EA559 jbe 0x002EA7E4
loc_002EA560:
    if (c.ebp >= R32(c.eax + 0x30u)) {  // 002EA563 jb 0x002EA567
        c.ebp = 0u;  // 002EA565 xor ebp, ebp
    }
    c.edx = R32(c.eax + 0x34u);  // 002EA567 mov edx, [eax+0x34]
    c.ebp = c.ebp + c.ebp * 2;  // 002EA56A lea ebp, [ebp+ebp*2]
    c.ebp = c.ebp << 5u;  // 002EA56E shl ebp, 0x05
    c.eax = R32(c.ebp + c.edx * 1 + 0x54u);  // 002EA571 mov eax, [ebp+edx*1+0x54]
    c.ebp = c.ebp + c.edx;  // 002EA575 add ebp, edx
    if (c.eax == 0x5u) goto loc_002EA7C9;  // 002EA57A jz 0x002EA7C9
    c.edx = R32(c.esi);  // 002EA580 mov edx, [esi]
    c.eax = 0u;  // 002EA582 xor eax, eax
    if (int32_t(c.edx) == 0) goto loc_002EA59F;  // 002EA586 jbe 0x002EA59F
    c.edi = R32(c.ebp + 0x50u);  // 002EA588 mov edi, [ebp+0x50]
    c.ecx = c.esi + 0x4u;  // 002EA58B lea ecx, [esi+0x04]
    // 002EA58E mov edi, edi (filler)
loc_002EA590:
    c.ebx = R32(c.ecx);  // 002EA590 mov ebx, [ecx]
    if (R32(c.ebx + 0x4Cu) == c.edi) goto loc_002EA5B4;  // 002EA595 jz 0x002EA5B4
    c.eax = c.eax + 1u;  // 002EA597 inc eax
    c.ecx = c.ecx + 0x4u;  // 002EA598 add ecx, 0x04
    if (c.eax < c.edx) goto loc_002EA590;  // 002EA59D jb 0x002EA590
loc_002EA59F:
    c.ebx = 0u;  // 002EA59F xor ebx, ebx
loc_002EA5A1:
    c.eax = R32(c.ebp + 0x54u);  // 002EA5A1 mov eax, [ebp+0x54]
    if (c.eax > 0x4u) goto loc_002EA7A2;  // 002EA5A7 jnbe 0x002EA7A2
    switch (R32(c.eax * 4 + 0x2EA80Cu)) {  // 002EA5AD jmp [eax*4+0x2EA80C]
    case 0x2EA5BAu: goto loc_002EA5BA;
    case 0x2EA6A3u: goto loc_002EA6A3;
    case 0x2EA6B7u: goto loc_002EA6B7;
    case 0x2EA744u: goto loc_002EA744;
    case 0x2EA78Du: goto loc_002EA78D;
    default: return Jump(c, R32(c.eax * 4 + 0x2EA80Cu));
    }
loc_002EA5B4:
    c.ebx = R32(c.esi + c.eax * 4 + 0x4u);  // 002EA5B4 mov ebx, [esi+eax*4+0x04]
    goto loc_002EA5A1;  // 002EA5B8 jmp 0x002EA5A1
loc_002EA5BA:
    LoadSS(c, 0, R32(c.ebp + 0x58u));  // 002EA5BA movss xmm0, dword ptr [ebp+0x58]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EB20u);  // 002EA5BF subss xmm0, [0x0083EB20]
    fa = c.xmm[0].f[0]; fb = c.xmm[3].f[0];
    W32(c.ebp + 0x58u, c.xmm[0].u[0]);  // 002EA5CA movss [ebp+0x58], xmm0
    if (fa > fb) goto loc_002EA7C9;  // 002EA5CF jnbe 0x002EA7C9
    c.edi = R32(c.ebp + 0x44u);  // 002EA5D5 mov edi, [ebp+0x44]
    c.eax = 0u;  // 002EA5D8 xor eax, eax
    if (c.edi == c.eax) goto loc_002EA62F;  // 002EA5DC jz 0x002EA62F
    c.ecx = R32(c.esp + 0x28u);  // 002EA5DE mov ecx, [esp+0x28]
    W32(c.ebp + 0x44u, c.eax);  // 002EA5E2 mov [ebp+0x44], eax
    c.edx = R32(c.ecx + 0x190u);  // 002EA5E5 mov edx, [ecx+0x190]
    if (R32(c.edx) <= c.eax) goto loc_002EA62F;  // 002EA5ED jbe 0x002EA62F
loc_002EA5F0:
    ua = c.eax; ub = R32(c.edx);
    c.ecx = c.eax;  // 002EA5F2 mov ecx, eax
    if (ua >= ub) {  // 002EA5F4 jb 0x002EA5F8
        c.ecx = 0u;  // 002EA5F6 xor ecx, ecx
    }
    c.esi = R32(c.edx + 0x4u);  // 002EA5F8 mov esi, [edx+0x04]
    c.ecx = c.ecx + c.ecx * 2;  // 002EA5FB lea ecx, [ecx+ecx*2]
    if (R32(c.esi + c.ecx * 4 + 0x4u) != c.edi) {  // 002EA602 jz 0x002EA617
        c.ecx = R32(c.esp + 0x28u);  // 002EA604 mov ecx, [esp+0x28]
        c.ecx = R32(c.ecx + 0x190u);  // 002EA608 mov ecx, [ecx+0x190]
        c.esi = R32(c.ecx);  // 002EA60E mov esi, [ecx]
        c.eax = c.eax + 1u;  // 002EA610 inc eax
        if (c.eax < c.esi) goto loc_002EA5F0;  // 002EA613 jb 0x002EA5F0
        goto loc_002EA629;  // 002EA615 jmp 0x002EA629
    }
    if (c.eax >= R32(c.edx)) {  // 002EA619 jb 0x002EA61D
        c.eax = 0u;  // 002EA61B xor eax, eax
    }
    c.ecx = R32(c.edx + 0x4u);  // 002EA61D mov ecx, [edx+0x04]
    c.eax = c.eax + c.eax * 2;  // 002EA620 lea eax, [eax+eax*2]
    c.edx = c.ecx + c.eax * 4;  // 002EA623 lea edx, [ecx+eax*4]
    W32(c.ebp + 0x44u, c.edx);  // 002EA626 mov [ebp+0x44], edx
loc_002EA629:
    c.esi = R32(0x95F5B4u);  // 002EA629 mov esi, [0x0095F5B4]
loc_002EA62F:
    c.eax = R32(c.ebp + 0x44u);  // 002EA62F mov eax, [ebp+0x44]
    if (c.eax == 0) goto loc_002EA649;  // 002EA634 jz 0x002EA649
    c.ecx = R32(c.eax + 0x8u);  // 002EA636 mov ecx, [eax+0x08]
    if (c.ecx != 0) goto loc_002EA649;  // 002EA63B jnz 0x002EA649
    W32(c.ebp + 0x54u, 0x4u);  // 002EA63D mov dword ptr [ebp+0x54], 0x04
    goto loc_002EA7A2;  // 002EA644 jmp 0x002EA7A2
loc_002EA649:
    c.ecx = R32(c.esp + 0x10u);  // 002EA649 mov ecx, [esp+0x10]
    c.eax = R32(c.ebp + 0x40u);  // 002EA64D mov eax, [ebp+0x40]
    Push(c, 0x0u);  // 002EA650 push 0x00
    Push(c, c.ecx);  // 002EA652 push ecx
    c.ecx = R32(c.esp + 0x1Cu);  // 002EA653 mov ecx, [esp+0x1C]
    Push(c, 0x0u);  // 002EA657 push 0x00
    Push(c, c.eax);  // 002EA659 push eax
    CallAt(c, 0x002A6990, 0x002EA65F);  // 002EA65A call 0x002A6990
    c.esi = R32(0x95F5B4u);  // 002EA65F mov esi, [0x0095F5B4]
    W32(c.ebp + 0x50u, c.eax);  // 002EA665 mov [ebp+0x50], eax
    c.edx = R32(c.esi);  // 002EA668 mov edx, [esi]
    c.esp = c.esp + 0x10u;  // 002EA66A add esp, 0x10
    c.ecx = 0u;  // 002EA66D xor ecx, ecx
    if (int32_t(c.edx) == 0) goto loc_002EA685;  // 002EA671 jbe 0x002EA685
    c.edi = c.esi + 0x4u;  // 002EA673 lea edi, [esi+0x04]
loc_002EA676:
    c.ebx = R32(c.edi);  // 002EA676 mov ebx, [edi]
    if (R32(c.ebx + 0x4Cu) == c.eax) goto loc_002EA693;  // 002EA67B jz 0x002EA693
    c.ecx = c.ecx + 1u;  // 002EA67D inc ecx
    c.edi = c.edi + 0x4u;  // 002EA67E add edi, 0x04
    if (c.ecx < c.edx) goto loc_002EA676;  // 002EA683 jb 0x002EA676
loc_002EA685:
    c.ebx = 0u;  // 002EA685 xor ebx, ebx
    W32(c.ebp + 0x54u, 0x1u);  // 002EA687 mov dword ptr [ebp+0x54], 0x01
    goto loc_002EA7A2;  // 002EA68E jmp 0x002EA7A2
loc_002EA693:
    c.ebx = R32(c.esi + c.ecx * 4 + 0x4u);  // 002EA693 mov ebx, [esi+ecx*4+0x04]
    W32(c.ebp + 0x54u, 0x1u);  // 002EA697 mov dword ptr [ebp+0x54], 0x01
    goto loc_002EA7A2;  // 002EA69E jmp 0x002EA7A2
loc_002EA6A3:
    if (c.ebx != 0) goto loc_002EA79B;  // 002EA6A5 jnz 0x002EA79B
loc_002EA6AB:
    W32(c.ebp + 0x54u, 0x5u);  // 002EA6AB mov dword ptr [ebp+0x54], 0x05
    goto loc_002EA7C9;  // 002EA6B2 jmp 0x002EA7C9
loc_002EA6B7:
    c.eax = R32(c.ebp + 0x44u);  // 002EA6B7 mov eax, [ebp+0x44]
    if (c.eax != 0) {  // 002EA6BC jz 0x002EA6C3
        c.eax = R32(c.eax + 0x8u);  // 002EA6BE mov eax, [eax+0x08]
        goto loc_002EA6C8;  // 002EA6C1 jmp 0x002EA6C8
    }
    c.eax = 0x1u;  // 002EA6C3 mov eax, 0x01
loc_002EA6C8:
    SetLow8(c.eax, (c.eax != 0) ? 1u : 0u);  // 002EA6CA setnz al
    if (c.ebx == 0) {  // 002EA6CF jnz 0x002EA71A
        if ((c.eax & 0xFF) == 0) goto loc_002EA738;  // 002EA6D3 jz 0x002EA738
        if ((uint32_t(R8(c.ebp + 0x48u)) & 0x1u) == 0) goto loc_002EA6AB;  // 002EA6D9 jz 0x002EA6AB
        c.edx = uint32_t(R16(c.ebp + 0x4Cu));  // 002EA6DB movzx edx, word ptr [ebp+0x4C]
        c.eax = uint32_t(R16(c.ebp + 0x4Eu));  // 002EA6DF movzx eax, word ptr [ebp+0x4E]
        LoadSS(c, 2, R32(0x83EB94u));  // 002EA6E3 movss xmm2, dword ptr [0x0083EB94]
        c.xmm[0].f[0] = float(int32_t(c.eax));  // 002EA6EB cvtsi2ss xmm0, eax
        c.xmm[1].f[0] = float(int32_t(c.edx));  // 002EA6EF cvtsi2ss xmm1, edx
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 002EA6F3 mulss xmm1, xmm2
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 002EA6F7 mulss xmm0, xmm2
        CallAt(c, 0x00293E10, 0x002EA700);  // 002EA6FB call 0x00293E10
        SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[3].f[0]));  // 002EA703 lahf
        if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_002EA759;  // 002EA707 jnp 0x002EA759
        W32(c.ebp + 0x54u, 0x3u);  // 002EA709 mov dword ptr [ebp+0x54], 0x03
        W32(c.ebp + 0x58u, c.xmm[0].u[0]);  // 002EA710 movss [ebp+0x58], xmm0
        goto loc_002EA7C9;  // 002EA715 jmp 0x002EA7C9
    }
    if ((c.eax & 0xFF) != 0) goto loc_002EA7A2;  // 002EA71C jnz 0x002EA7A2
    c.edx = R32(c.ebp + 0x50u);  // 002EA722 mov edx, [ebp+0x50]
    Push(c, c.edx);  // 002EA725 push edx
    CallAt(c, 0x0029B620, 0x002EA72B);  // 002EA726 call 0x0029B620
    c.esi = R32(0x95F5B4u);  // 002EA72B mov esi, [0x0095F5B4]
    W32(c.ebp + 0x50u, 0x0u);  // 002EA731 mov dword ptr [ebp+0x50], 0x00
loc_002EA738:
    W32(c.ebp + 0x54u, 0x4u);  // 002EA738 mov dword ptr [ebp+0x54], 0x04
    goto loc_002EA7C9;  // 002EA73F jmp 0x002EA7C9
loc_002EA744:
    LoadSS(c, 0, R32(c.ebp + 0x58u));  // 002EA744 movss xmm0, dword ptr [ebp+0x58]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x2Cu);  // 002EA749 subss xmm0, [esp+0x2C]
    fa = c.xmm[3].f[0]; fb = c.xmm[0].f[0];
    W32(c.ebp + 0x58u, c.xmm[0].u[0]);  // 002EA752 movss [ebp+0x58], xmm0
    if (!(fa >= fb)) goto loc_002EA7A2;  // 002EA757 jb 0x002EA7A2
loc_002EA759:
    c.ecx = R32(c.esp + 0x10u);  // 002EA759 mov ecx, [esp+0x10]
    c.eax = R32(c.ebp + 0x40u);  // 002EA75D mov eax, [ebp+0x40]
    Push(c, 0x0u);  // 002EA760 push 0x00
    Push(c, c.ecx);  // 002EA762 push ecx
    c.ecx = R32(c.esp + 0x1Cu);  // 002EA763 mov ecx, [esp+0x1C]
    Push(c, 0x0u);  // 002EA767 push 0x00
    Push(c, c.eax);  // 002EA769 push eax
    W32(c.ebp + 0x54u, 0x2u);  // 002EA76A mov dword ptr [ebp+0x54], 0x02
    CallAt(c, 0x002A6990, 0x002EA776);  // 002EA771 call 0x002A6990
    c.esi = R32(0x95F5B4u);  // 002EA776 mov esi, [0x0095F5B4]
    c.esp = c.esp + 0x10u;  // 002EA77C add esp, 0x10
    c.edi = c.eax;  // 002EA77F mov edi, eax
    W32(c.ebp + 0x50u, c.eax);  // 002EA781 mov [ebp+0x50], eax
    CallAt(c, 0x00296A80, 0x002EA789);  // 002EA784 call 0x00296A80
    c.ebx = c.eax;  // 002EA789 mov ebx, eax
    goto loc_002EA7A2;  // 002EA78B jmp 0x002EA7A2
loc_002EA78D:
    c.eax = R32(c.ebp + 0x44u);  // 002EA78D mov eax, [ebp+0x44]
    if (c.eax == 0) goto loc_002EA7A2;  // 002EA792 jz 0x002EA7A2
    c.ecx = R32(c.eax + 0x8u);  // 002EA794 mov ecx, [eax+0x08]
    if (c.ecx == 0) goto loc_002EA7A2;  // 002EA799 jz 0x002EA7A2
loc_002EA79B:
    W32(c.ebp + 0x54u, 0x2u);  // 002EA79B mov dword ptr [ebp+0x54], 0x02
loc_002EA7A2:
    if (c.ebx == 0) goto loc_002EA7C9;  // 002EA7A4 jz 0x002EA7C9
    c.eax = R32(c.ebx);  // 002EA7A6 mov eax, [ebx]
    c.edi = 0u;  // 002EA7A8 xor edi, edi
    if (int32_t(c.eax) == 0) goto loc_002EA7C9;  // 002EA7AC jbe 0x002EA7C9
    c.esi = c.ebx + 0x4u;  // 002EA7AE lea esi, [ebx+0x04]
loc_002EA7B1:
    c.ecx = R32(c.esi);  // 002EA7B1 mov ecx, [esi]
    c.edx = R32(c.ecx);  // 002EA7B3 mov edx, [ecx]
    Push(c, c.ebp);  // 002EA7B5 push ebp
    CallAt(c, R32(c.edx + 0x24u), 0x002EA7B9);  // 002EA7B6 call [edx+0x24]
    c.eax = R32(c.ebx);  // 002EA7B9 mov eax, [ebx]
    c.edi = c.edi + 1u;  // 002EA7BB inc edi
    c.esi = c.esi + 0x4u;  // 002EA7BC add esi, 0x04
    if (c.edi < c.eax) goto loc_002EA7B1;  // 002EA7C1 jb 0x002EA7B1
    c.esi = R32(0x95F5B4u);  // 002EA7C3 mov esi, [0x0095F5B4]
loc_002EA7C9:
    c.ebp = R32(c.esp + 0x18u);  // 002EA7C9 mov ebp, [esp+0x18]
    c.eax = R32(c.esp + 0x20u);  // 002EA7CD mov eax, [esp+0x20]
    c.ecx = R32(c.eax + 0x30u);  // 002EA7D1 mov ecx, [eax+0x30]
    c.xmm[3] = X86Xmm{};  // 002EA7D4 xorps xmm3, xmm3
    c.ebp = c.ebp + 1u;  // 002EA7D7 inc ebp
    ua = c.ebp; ub = c.ecx;
    W32(c.esp + 0x18u, c.ebp);  // 002EA7DA mov [esp+0x18], ebp
    if (ua < ub) goto loc_002EA560;  // 002EA7DE jb 0x002EA560
loc_002EA7E4:
    c.ecx = R32(c.esp + 0x10u);  // 002EA7E4 mov ecx, [esp+0x10]
    c.eax = R32(c.esp + 0x1Cu);  // 002EA7E8 mov eax, [esp+0x1C]
    c.ecx = c.ecx + 1u;  // 002EA7EC inc ecx
    c.eax = c.eax + 0x4u;  // 002EA7ED add eax, 0x04
    ua = c.ecx; ub = 0x63u;
    W32(c.esp + 0x10u, c.ecx);  // 002EA7F3 mov [esp+0x10], ecx
    W32(c.esp + 0x1Cu, c.eax);  // 002EA7F7 mov [esp+0x1C], eax
    if (int32_t(ua) < int32_t(ub)) goto loc_002EA540;  // 002EA7FB jl 0x002EA540
    c.edi = Pop(c);  // 002EA801 pop edi
    c.esi = Pop(c);  // 002EA802 pop esi
    c.ebp = Pop(c);  // 002EA803 pop ebp
    c.ebx = Pop(c);  // 002EA804 pop ebx
loc_002EA805:
    c.esp = c.esp + 0x14u;  // 002EA805 add esp, 0x14
    return Ret(c, 0x8);  // 002EA808 ret 0x08
}

// SoundMenu_Construct (00330F80)
// a sound menu (ecx) built on the menu base (0x315210, 3 items, 0x140 x 0xf0, its owner in eax): flags 0x180 of +0x2a,
// its vtable, 5 sliders (+0x33), no bank or list (+0x34, +0x38, +0x3c) and the volume at 50 (+0x40); eax the menu
void SoundMenu_Construct(X86Context& c) {
    Push(c, c.esi);  // 00330F80 push esi
    Push(c, c.edi);  // 00330F81 push edi
    Push(c, 0x0u);  // 00330F82 push 0x00
    Push(c, 0x8u);  // 00330F84 push 0x08
    Push(c, 0xF0u);  // 00330F86 push 0xF0
    Push(c, 0x140u);  // 00330F8B push 0x140
    c.esi = c.ecx;  // 00330F90 mov esi, ecx
    Push(c, c.eax);  // 00330F92 push eax
    c.edi = 0x3u;  // 00330F93 mov edi, 0x03
    CallAt(c, 0x00315210, 0x00330F9D);  // 00330F98 call 0x00315210
    W16(c.esi + 0x2Au, uint16_t(uint32_t(R16(c.esi + 0x2Au)) | 0x180u));  // 00330F9D or word ptr [esi+0x2A], 0x180
    c.edi = Pop(c);  // 00330FA3 pop edi
    W32(c.esi, 0x829FA0u);  // 00330FA4 mov dword ptr [esi], 0x829FA0
    W8(c.esi + 0x33u, uint8_t(0x5u));  // 00330FAA mov byte ptr [esi+0x33], 0x05
    W32(c.esi + 0x34u, 0x0u);  // 00330FAE mov dword ptr [esi+0x34], 0x00
    W32(c.esi + 0x38u, 0x0u);  // 00330FB5 mov dword ptr [esi+0x38], 0x00
    W32(c.esi + 0x40u, 0x32u);  // 00330FBC mov dword ptr [esi+0x40], 0x32
    W32(c.esi + 0x3Cu, 0x0u);  // 00330FC3 mov dword ptr [esi+0x3C], 0x00
    c.eax = c.esi;  // 00330FCA mov eax, esi
    c.esi = Pop(c);  // 00330FCC pop esi
    return Ret(c);  // 00330FCD ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(000CB0F0) { decomp::exact::Snd_Printf(ctx); }
DECOMP_FUNC(000CB200) { decomp::exact::Snd_UpdateTime(ctx); }
DECOMP_FUNC(002B6B20) { decomp::exact::Snd_RegisterSurfaceSounds(ctx); }
DECOMP_FUNC(002B6BE0) { decomp::exact::S_SetAllChannelsPaused(ctx); }
DECOMP_FUNC(002B6D60) { decomp::exact::SoundBankManager_Dtor(ctx); }
DECOMP_FUNC(00023E50) { decomp::exact::SoundRef_GetParam(ctx); }
DECOMP_FUNC(002B6BA0) { decomp::exact::S_SetAllChannelsPaused_002B6BA0(ctx); }
DECOMP_FUNC(002B6C80) { decomp::exact::SoundRef_IsBusy(ctx); }
DECOMP_FUNC(002B6CD0) { decomp::exact::SoundRef_IsDone(ctx); }
DECOMP_FUNC(002B6D10) { decomp::exact::SoundParams_Init(ctx); }
DECOMP_FUNC(002C8830) { decomp::exact::S_UpdateCrossfade(ctx); }
DECOMP_FUNC(002C8BC0) { decomp::exact::S_StopSoundHandle(ctx); }
DECOMP_FUNC(002C8D30) { decomp::exact::S_StopUnpausedChannels(ctx); }
DECOMP_FUNC(002C8D60) { decomp::exact::S_StopAllSounds(ctx); }
DECOMP_FUNC(002C8E10) { decomp::exact::S_StopChannelByHandle(ctx); }
DECOMP_FUNC(002C8E60) { decomp::exact::S_StopChannelThunk(ctx); }
DECOMP_FUNC(002C8E70) { decomp::exact::S_PlaySoundByHash(ctx); }
DECOMP_FUNC(002EA4F0) { decomp::exact::S_UpdateAmbientEmitters(ctx); }
DECOMP_FUNC(00330F80) { decomp::exact::SoundMenu_Construct(ctx); }
