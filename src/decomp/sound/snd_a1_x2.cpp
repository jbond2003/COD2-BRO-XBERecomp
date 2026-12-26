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

// Snd_GetSpeakerMode (000C34F0)
// the speaker mode: the master attenuation's (0x8bd650) size; edx its sign
void Snd_GetSpeakerMode(X86Context& c) {
    c.eax = R32(0x8BD650u);  // 000C34F0 mov eax, [0x008BD650]
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 000C34F5 cdq
    c.eax = c.eax ^ c.edx;  // 000C34F6 xor eax, edx
    c.eax = c.eax - c.edx;  // 000C34F8 sub eax, edx
    return Ret(c);  // 000C34FA ret
}

// Voice_ClearTalker (002213D0): (ECX talker): its fields cleared, state 2 (in: ECX)
void Voice_ClearTalker(X86Context& c) {
    c.eax = 0u;  // 002213D0 xor eax, eax
    c.edx = c.ecx + 0x4u;  // 002213D2 lea edx, [ecx+0x04]
    W32(c.edx, c.eax);  // 002213D5 mov [edx], eax
    W32(c.edx + 0x4u, c.eax);  // 002213D7 mov [edx+0x04], eax
    W32(c.edx + 0x8u, c.eax);  // 002213DA mov [edx+0x08], eax
    c.edx = c.ecx + 0x10u;  // 002213DD lea edx, [ecx+0x10]
    W32(c.edx, c.eax);  // 002213E0 mov [edx], eax
    W32(c.edx + 0x4u, c.eax);  // 002213E2 mov [edx+0x04], eax
    W32(c.edx + 0x8u, c.eax);  // 002213E5 mov [edx+0x08], eax
    W32(c.edx + 0xCu, c.eax);  // 002213E8 mov [edx+0x0C], eax
    W32(c.edx + 0x10u, c.eax);  // 002213EB mov [edx+0x10], eax
    W32(c.edx + 0x14u, c.eax);  // 002213EE mov [edx+0x14], eax
    W32(c.edx + 0x18u, c.eax);  // 002213F1 mov [edx+0x18], eax
    W32(c.edx + 0x1Cu, c.eax);  // 002213F4 mov [edx+0x1C], eax
    W8(c.ecx + 0x30u, uint8_t((c.eax & 0xFF)));  // 002213F7 mov byte ptr [ecx+0x30], al
    W32(c.ecx + 0x34u, 0x2u);  // 002213FA mov dword ptr [ecx+0x34], 0x02
    W32(c.ecx + 0x3Cu, c.eax);  // 00221401 mov [ecx+0x3C], eax
    W32(c.ecx + 0x38u, c.eax);  // 00221404 mov [ecx+0x38], eax
    W8(c.ecx + 0x40u, uint8_t((c.eax & 0xFF)));  // 00221407 mov byte ptr [ecx+0x40], al
    W32(c.ecx + 0x44u, c.eax);  // 0022140A mov [ecx+0x44], eax
    return Ret(c);  // 0022140D ret
}

// Voice_ClearRemoteTalker (00221410): (ECX talker): its fields cleared, state 2 (the word at +0x40 cleared whole)
// (in: ECX)
void Voice_ClearRemoteTalker(X86Context& c) {
    c.eax = 0u;  // 00221410 xor eax, eax
    c.edx = c.ecx + 0x4u;  // 00221412 lea edx, [ecx+0x04]
    W32(c.edx, c.eax);  // 00221415 mov [edx], eax
    W32(c.edx + 0x4u, c.eax);  // 00221417 mov [edx+0x04], eax
    W32(c.edx + 0x8u, c.eax);  // 0022141A mov [edx+0x08], eax
    c.edx = c.ecx + 0x10u;  // 0022141D lea edx, [ecx+0x10]
    W32(c.edx, c.eax);  // 00221420 mov [edx], eax
    W32(c.edx + 0x4u, c.eax);  // 00221422 mov [edx+0x04], eax
    W32(c.edx + 0x8u, c.eax);  // 00221425 mov [edx+0x08], eax
    W32(c.edx + 0xCu, c.eax);  // 00221428 mov [edx+0x0C], eax
    W32(c.edx + 0x10u, c.eax);  // 0022142B mov [edx+0x10], eax
    W32(c.edx + 0x14u, c.eax);  // 0022142E mov [edx+0x14], eax
    W32(c.edx + 0x18u, c.eax);  // 00221431 mov [edx+0x18], eax
    W32(c.edx + 0x1Cu, c.eax);  // 00221434 mov [edx+0x1C], eax
    W8(c.ecx + 0x30u, uint8_t((c.eax & 0xFF)));  // 00221437 mov byte ptr [ecx+0x30], al
    W32(c.ecx + 0x34u, 0x2u);  // 0022143A mov dword ptr [ecx+0x34], 0x02
    W32(c.ecx + 0x3Cu, c.eax);  // 00221441 mov [ecx+0x3C], eax
    W32(c.ecx + 0x38u, c.eax);  // 00221444 mov [ecx+0x38], eax
    W32(c.ecx + 0x40u, c.eax);  // 00221447 mov [ecx+0x40], eax
    W32(c.ecx + 0x44u, c.eax);  // 0022144A mov [ecx+0x44], eax
    return Ret(c);  // 0022144D ret
}

// FX_FindEffectById (00296A80)
// an effect by id in a list (esi: count +0, effects +4) whose id (+0x4c) is `id` (edi); 0 when none
void FX_FindEffectById(X86Context& c) {
    c.ecx = R32(c.esi);  // 00296A80 mov ecx, [esi]
    Push(c, c.ebx);  // 00296A82 push ebx
    c.eax = 0u;  // 00296A83 xor eax, eax
    if (int32_t(c.ecx) == 0) goto loc_00296A9F;  // 00296A87 jbe 0x00296A9F
    c.edx = c.esi + 0x4u;  // 00296A89 lea edx, [esi+0x04]
    // 00296A8C lea esp, [esp] (filler)
loc_00296A90:
    c.ebx = R32(c.edx);  // 00296A90 mov ebx, [edx]
    if (R32(c.ebx + 0x4Cu) == c.edi) goto loc_00296AA3;  // 00296A95 jz 0x00296AA3
    c.eax = c.eax + 1u;  // 00296A97 inc eax
    c.edx = c.edx + 0x4u;  // 00296A98 add edx, 0x04
    if (c.eax < c.ecx) goto loc_00296A90;  // 00296A9D jb 0x00296A90
loc_00296A9F:
    c.eax = 0u;  // 00296A9F xor eax, eax
    c.ebx = Pop(c);  // 00296AA1 pop ebx
    return Ret(c);  // 00296AA2 ret
loc_00296AA3:
    c.eax = R32(c.esi + c.eax * 4 + 0x4u);  // 00296AA3 mov eax, [esi+eax*4+0x04]
    c.ebx = Pop(c);  // 00296AA7 pop ebx
    return Ret(c);  // 00296AA8 ret
}

// Snd_IsAliasDefault (002A8290): whether the alias of slot eax in ecx is missing or has default values (volume range
// at 0x965D00 + 0x30 each, volume 1, distance range) (in: EAX, ECX, EDX)
void Snd_IsAliasDefault(X86Context& c) {
    SetLow16(c.eax, uint32_t(R16(c.ecx + c.eax * 2 + 0x18u)));  // 002A8290 mov ax, word ptr [ecx+eax*2+0x18]
    if ((c.eax & 0xFFFF) == 0) goto loc_002A82D1;  // 002A8298 jz 0x002A82D1
    c.eax = (c.eax & 0xFFFF);  // 002A829A movzx eax, ax
    c.ecx = c.eax + c.eax * 2;  // 002A829D lea ecx, [eax+eax*2]
    c.ecx = c.ecx << 4u;  // 002A82A0 shl ecx, 0x04
    c.ecx = c.ecx + 0x965D00u;  // 002A82A3 add ecx, 0x965D00
    LoadSS(c, 0, R32(c.ecx + 0x4u));  // 002A82A9 movss xmm0, dword ptr [ecx+0x04]
    if (c.xmm[0].f[0] > F(c.ecx)) goto loc_002A82D1;  // 002A82B1 jnbe 0x002A82D1
    LoadSS(c, 0, R32(c.ecx));  // 002A82B3 movss xmm0, dword ptr [ecx]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EB20u)));  // 002A82BE lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_002A82D1;  // 002A82C2 jnp 0x002A82D1
    SetLow16(c.edx, uint32_t(R16(c.ecx + 0x8u)));  // 002A82C4 mov dx, word ptr [ecx+0x08]
    if (int16_t((c.edx & 0xFFFF)) > int16_t(uint32_t(R16(c.ecx + 0xAu)))) goto loc_002A82D1;  // 002A82CC jnle 0x002A82D1
    c.eax = 0u;  // 002A82CE xor eax, eax
    return Ret(c);  // 002A82D0 ret
loc_002A82D1:
    c.eax = 0x1u;  // 002A82D1 mov eax, 0x01
    return Ret(c);  // 002A82D6 ret
}

// Snd_EmptyUnused_2AD8F0 (002AD8F0)
void Snd_EmptyUnused_2AD8F0(X86Context& c) {
    return Ret(c);  // 002AD8F0 ret
}

// Snd_GetChannelVolume (002AD990): 1.0 for every channel name (compared with "SFX" and "MUSIC" first; a small number
// counts as "SFX") (in: EAX)
void Snd_GetChannelVolume(X86Context& c) {
    Push(c, c.esi);  // 002AD990 push esi
    c.esi = c.eax;  // 002AD991 mov esi, eax
    if (c.esi < 0x10000u) {  // 002AD999 jnb 0x002AD9A0
        c.esi = 0x83755Cu;  // 002AD99B mov esi, 0x83755C
    }
    Push(c, 0x83755Cu);  // 002AD9A0 push 0x83755C
    Push(c, c.esi);  // 002AD9A5 push esi
    CallAt(c, 0x001F1443, 0x002AD9AB);  // 002AD9A6 call 0x001F1443
    c.esp = c.esp + 0x8u;  // 002AD9AB add esp, 0x08
    if (c.eax != 0) {  // 002AD9B0 jz 0x002AD9C0
        Push(c, 0x837554u);  // 002AD9B2 push 0x837554
        Push(c, c.esi);  // 002AD9B7 push esi
        CallAt(c, 0x001F1443, 0x002AD9BD);  // 002AD9B8 call 0x001F1443
        c.esp = c.esp + 0x8u;  // 002AD9BD add esp, 0x08
    }
    LoadSS(c, 0, R32(0x83EB20u));  // 002AD9C0 movss xmm0, dword ptr [0x0083EB20]
    c.esi = Pop(c);  // 002AD9C8 pop esi
    return Ret(c);  // 002AD9C9 ret
}

// S_ClearVoiceAttenuationThunk (002ADC10): a jump to S_ClearVoiceAttenuation
void S_ClearVoiceAttenuationThunk(X86Context& c) {
    return Jump(c, 0x000C53B0);  // 002ADC10 jmp 0x000C53B0
}

// Snd_SetVoiceVolumeScaleThunk (002ADC20): Snd_SetVoiceVolumeScale of the argument (ret 4)
void Snd_SetVoiceVolumeScaleThunk(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 002ADC20 mov eax, [esp+0x04]
    Push(c, c.eax);  // 002ADC24 push eax
    CallAt(c, 0x000C5390, 0x002ADC2A);  // 002ADC25 call 0x000C5390
    c.ecx = Pop(c);  // 002ADC2A pop ecx
    return Ret(c, 0x4);  // 002ADC2B ret 0x04
}

// Snd_IsReady (002ADC30): whether the sound system is up (0xC5B10) and its state (0xC5B40) is at least 2
void Snd_IsReady(X86Context& c) {
    CallAt(c, 0x000C5B10, 0x002ADC35);  // 002ADC30 call 0x000C5B10
    if (c.eax == 0) {  // 002ADC37 jnz 0x002ADC3C
        SetLow8(c.eax, 0u);  // 002ADC39 xor al, al
        return Ret(c);  // 002ADC3B ret
    }
    CallAt(c, 0x000C5B40, 0x002ADC41);  // 002ADC3C call 0x000C5B40
    SetLow8(c.eax, (int32_t(c.eax) >= int32_t(0x2u)) ? 1u : 0u);  // 002ADC44 setnl al
    return Ret(c);  // 002ADC47 ret
}

// Snd_SetMasterVolumeClamped (002ADC70): the master volume (xmm0) clamped to 0..1 at eax+0x6018 and set
// (S_SetMasterVolume) as 1 - (1 - v)^2 (in: XMM0, EAX)
void Snd_SetMasterVolumeClamped(X86Context& c) {
    float fa = 0, fb = 0;
    c.xmm[1] = X86Xmm{};  // 002ADC70 xorps xmm1, xmm1
    fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
    W32(c.eax + 0x6018u, c.xmm[0].u[0]);  // 002ADC76 movss [eax+0x6018], xmm0
    if (fa >= fb) {  // 002ADC7E jb 0x002ADC88
        W32(c.eax + 0x6018u, c.xmm[1].u[0]);  // 002ADC80 movss [eax+0x6018], xmm1
    }
    LoadSS(c, 0, R32(c.eax + 0x6018u));  // 002ADC88 movss xmm0, dword ptr [eax+0x6018]
    LoadSS(c, 1, R32(0x83EB20u));  // 002ADC90 movss xmm1, dword ptr [0x0083EB20]
    if (c.xmm[0].f[0] >= c.xmm[1].f[0]) {  // 002ADC9B jb 0x002ADCA5
        W32(c.eax + 0x6018u, c.xmm[1].u[0]);  // 002ADC9D movss [eax+0x6018], xmm1
    }
    c.xmm[0] = c.xmm[1];  // 002ADCA5 movaps xmm0, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.eax + 0x6018u);  // 002ADCA8 subss xmm0, [eax+0x6018]
    c.xmm[2] = c.xmm[0];  // 002ADCB0 movaps xmm2, xmm0
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 002ADCB3 mulss xmm2, xmm0
    Push(c, c.ecx);  // 002ADCB7 push ecx
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[2].f[0];  // 002ADCB8 subss xmm1, xmm2
    W32(c.esp, c.xmm[1].u[0]);  // 002ADCBC movss [esp], xmm1
    CallAt(c, 0x000C6490, 0x002ADCC6);  // 002ADCC1 call 0x000C6490
    c.ecx = Pop(c);  // 002ADCC6 pop ecx
    return Ret(c);  // 002ADCC7 ret
}

// SndVoice_GetPosition (002ADCD0): a voice's (the handle at eax) position as an unsigned number on the x87 stack
// (0xC43C0), or 0 without a voice (in: EAX)
void SndVoice_GetPosition(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ecx);  // 002ADCD0 push ecx
    c.eax = R32(c.eax);  // 002ADCD1 mov eax, [eax]
    if (c.eax == 0xFFFFFFFFu) {  // 002ADCD6 jnz 0x002ADCE0
        x87_push(c, double(F(0x83EAFCu)));  // 002ADCD8 fld [0x0083EAFC]
        c.ecx = Pop(c);  // 002ADCDE pop ecx
        return Ret(c);  // 002ADCDF ret
    }
    Push(c, c.eax);  // 002ADCE0 push eax
    CallAt(c, 0x000C43C0, 0x002ADCE6);  // 002ADCE1 call 0x000C43C0
    c.esp = c.esp + 0x4u;  // 002ADCE6 add esp, 0x04
    ua = c.eax;
    W32(c.esp, c.eax);  // 002ADCEB mov [esp], eax
    { uint32_t ea = (uint32_t)(c.esp); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 002ADCEE fild [esp]
    if (int32_t(ua) < 0) {  // 002ADCF1 jnl 0x002ADCF9
        { uint32_t ea = (uint32_t)(0x83EB2Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002ADCF3 fadd [0x0083EB2C]
    }
    c.ecx = Pop(c);  // 002ADCF9 pop ecx
    return Ret(c);  // 002ADCFA ret
}

// SndVoice_GetPaused (002ADD00): the byte at eax+8 (in: EAX)
void SndVoice_GetPaused(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(c.eax + 0x8u)));  // 002ADD00 mov al, byte ptr [eax+0x08]
    return Ret(c);  // 002ADD03 ret
}

// SndVoice_IsPlaying (002ADD10): whether a voice (the handle at eax) is in state 2, 3, 4 or 5 (SndVoice_GetState)
// (in: EAX)
void SndVoice_IsPlaying(X86Context& c) {
    c.eax = R32(c.eax);  // 002ADD10 mov eax, [eax]
    if (c.eax == 0xFFFFFFFFu) {  // 002ADD15 jnz 0x002ADD1A
        SetLow8(c.eax, 0u);  // 002ADD17 xor al, al
        return Ret(c);  // 002ADD19 ret
    }
    Push(c, c.eax);  // 002ADD1A push eax
    CallAt(c, 0x000C4400, 0x002ADD20);  // 002ADD1B call 0x000C4400
    c.esp = c.esp + 0x4u;  // 002ADD20 add esp, 0x04
    if (c.eax == 0x4u) goto loc_002ADD3A;  // 002ADD26 jz 0x002ADD3A
    if (c.eax == 0x2u) goto loc_002ADD3A;  // 002ADD2B jz 0x002ADD3A
    if (c.eax == 0x3u) goto loc_002ADD3A;  // 002ADD30 jz 0x002ADD3A
    if (c.eax == 0x5u) goto loc_002ADD3A;  // 002ADD35 jz 0x002ADD3A
    c.eax = 0u;  // 002ADD37 xor eax, eax
    return Ret(c);  // 002ADD39 ret
loc_002ADD3A:
    c.eax = 0x1u;  // 002ADD3A mov eax, 0x01
    return Ret(c);  // 002ADD3F ret
}

// SoundRef_IsState3 (002ADD40)
// whether a sound reference's (eax) voice (+0) is in state 3; al 0 with eax's other bytes -1 for no voice
void SoundRef_IsState3(X86Context& c) {
    c.eax = R32(c.eax);  // 002ADD40 mov eax, [eax]
    if (c.eax == 0xFFFFFFFFu) {  // 002ADD45 jnz 0x002ADD4A
        SetLow8(c.eax, 0u);  // 002ADD47 xor al, al
        return Ret(c);  // 002ADD49 ret
    }
    Push(c, c.eax);  // 002ADD4A push eax
    CallAt(c, 0x000C4400, 0x002ADD50);  // 002ADD4B call 0x000C4400
    c.eax = c.eax - 0x3u;  // 002ADD50 sub eax, 0x03
    c.esp = c.esp + 0x4u;  // 002ADD53 add esp, 0x04
    c.eax = 0u - c.eax;  // 002ADD56 neg eax
    c.eax = (c.eax != 0) ? 0xFFFFFFFFu : 0u;  // 002ADD58 sbb eax, eax
    c.eax = c.eax + 1u;  // 002ADD5A inc eax
    return Ret(c);  // 002ADD5B ret
}

// SndVoice_StopHandle (002ADD80): a voice (the handle at eax) stopped (0xC52F0) when set (in: EAX)
void SndVoice_StopHandle(X86Context& c) {
    c.eax = R32(c.eax);  // 002ADD80 mov eax, [eax]
    if (c.eax != 0xFFFFFFFFu) {  // 002ADD85 jz 0x002ADD8E
        Push(c, c.eax);  // 002ADD87 push eax
        CallAt(c, 0x000C52F0, 0x002ADD8D);  // 002ADD88 call 0x000C52F0
        c.ecx = Pop(c);  // 002ADD8D pop ecx
    }
    return Ret(c);  // 002ADD8E ret
}

// SndVoice_ResumeHandle (002ADD90): a voice (the handle at esi) resumed (SndVoice_Resume) when set, its paused flag
// (+8) cleared (in: ESI)
void SndVoice_ResumeHandle(X86Context& c) {
    c.eax = R32(c.esi);  // 002ADD90 mov eax, [esi]
    if (c.eax != 0xFFFFFFFFu) {  // 002ADD95 jz 0x002ADDA4
        Push(c, c.eax);  // 002ADD97 push eax
        CallAt(c, 0x000C4220, 0x002ADD9D);  // 002ADD98 call 0x000C4220
        c.esp = c.esp + 0x4u;  // 002ADD9D add esp, 0x04
        W8(c.esi + 0x8u, uint8_t(0x0u));  // 002ADDA0 mov byte ptr [esi+0x08], 0x00
    }
    return Ret(c);  // 002ADDA4 ret
}

// SndVoice_PauseHandle (002ADDB0): a voice (the handle at esi) paused (SndVoice_Pause) when set, its paused flag
// (+8) set (in: ESI)
void SndVoice_PauseHandle(X86Context& c) {
    c.eax = R32(c.esi);  // 002ADDB0 mov eax, [esi]
    if (c.eax != 0xFFFFFFFFu) {  // 002ADDB5 jz 0x002ADDC4
        Push(c, c.eax);  // 002ADDB7 push eax
        CallAt(c, 0x000C41B0, 0x002ADDBD);  // 002ADDB8 call 0x000C41B0
        c.esp = c.esp + 0x4u;  // 002ADDBD add esp, 0x04
        W8(c.esi + 0x8u, uint8_t(0x1u));  // 002ADDC0 mov byte ptr [esi+0x08], 0x01
    }
    return Ret(c);  // 002ADDC4 ret
}

// SndVoice_PlayHandle (002ADDD0): a voice (the handle at eax) played (SndVoice_Play) when set (in: EAX)
void SndVoice_PlayHandle(X86Context& c) {
    c.eax = R32(c.eax);  // 002ADDD0 mov eax, [eax]
    if (c.eax != 0xFFFFFFFFu) {  // 002ADDD5 jz 0x002ADDDE
        Push(c, c.eax);  // 002ADDD7 push eax
        CallAt(c, 0x000C3FF0, 0x002ADDDD);  // 002ADDD8 call 0x000C3FF0
        c.ecx = Pop(c);  // 002ADDDD pop ecx
    }
    return Ret(c);  // 002ADDDE ret
}

// SndVoice_SetDistances (002ADDE0): a voice's (the handle at esi) parameters 0x19, 0x1A and 0x1C (4.0) set
// (SndVoice_SetParam) and the two distances kept at +0x14/+0x18 (ret 8) (in: ESI)
void SndVoice_SetDistances(X86Context& c) {
    c.eax = R32(c.esi);  // 002ADDE0 mov eax, [esi]
    if (c.eax != 0xFFFFFFFFu) {  // 002ADDE5 jz 0x002ADE2B
        c.ecx = R32(c.esp + 0x4u);  // 002ADDE7 mov ecx, [esp+0x04]
        Push(c, c.ecx);  // 002ADDEB push ecx
        Push(c, 0x19u);  // 002ADDEC push 0x19
        Push(c, c.eax);  // 002ADDEE push eax
        CallAt(c, 0x000C44F0, 0x002ADDF4);  // 002ADDEF call 0x000C44F0
        c.edx = R32(c.esp + 0x14u);  // 002ADDF4 mov edx, [esp+0x14]
        c.eax = R32(c.esi);  // 002ADDF8 mov eax, [esi]
        Push(c, c.edx);  // 002ADDFA push edx
        Push(c, 0x1Au);  // 002ADDFB push 0x1A
        Push(c, c.eax);  // 002ADDFD push eax
        CallAt(c, 0x000C44F0, 0x002ADE03);  // 002ADDFE call 0x000C44F0
        c.ecx = R32(c.esi);  // 002ADE03 mov ecx, [esi]
        Push(c, 0x40800000u);  // 002ADE05 push 0x40800000
        Push(c, 0x1Cu);  // 002ADE0A push 0x1C
        Push(c, c.ecx);  // 002ADE0C push ecx
        CallAt(c, 0x000C44F0, 0x002ADE12);  // 002ADE0D call 0x000C44F0
        LoadSS(c, 0, R32(c.esp + 0x28u));  // 002ADE12 movss xmm0, dword ptr [esp+0x28]
        W32(c.esi + 0x14u, c.xmm[0].u[0]);  // 002ADE18 movss [esi+0x14], xmm0
        LoadSS(c, 0, R32(c.esp + 0x2Cu));  // 002ADE1D movss xmm0, dword ptr [esp+0x2C]
        c.esp = c.esp + 0x24u;  // 002ADE23 add esp, 0x24
        W32(c.esi + 0x18u, c.xmm[0].u[0]);  // 002ADE26 movss [esi+0x18], xmm0
    }
    return Ret(c, 0x8);  // 002ADE2B ret 0x08
}

// SndVoice_SetVolume (002ADE30): a voice's (the handle at esi) parameter 1 set (SndVoice_SetParam) and kept at +0xC
// (ret 4) (in: ESI)
void SndVoice_SetVolume(X86Context& c) {
    c.eax = R32(c.esi);  // 002ADE30 mov eax, [esi]
    if (c.eax != 0xFFFFFFFFu) {  // 002ADE35 jz 0x002ADE52
        c.ecx = R32(c.esp + 0x4u);  // 002ADE37 mov ecx, [esp+0x04]
        Push(c, c.ecx);  // 002ADE3B push ecx
        Push(c, 0x1u);  // 002ADE3C push 0x01
        Push(c, c.eax);  // 002ADE3E push eax
        CallAt(c, 0x000C44F0, 0x002ADE44);  // 002ADE3F call 0x000C44F0
        LoadSS(c, 0, R32(c.esp + 0x10u));  // 002ADE44 movss xmm0, dword ptr [esp+0x10]
        c.esp = c.esp + 0xCu;  // 002ADE4A add esp, 0x0C
        W32(c.esi + 0xCu, c.xmm[0].u[0]);  // 002ADE4D movss [esi+0x0C], xmm0
    }
    return Ret(c, 0x4);  // 002ADE52 ret 0x04
}

// SndVoice_GetLength (002ADE60): a voice's (the handle at eax) length (0xC4320), or 0 (in: EAX)
void SndVoice_GetLength(X86Context& c) {
    c.eax = R32(c.eax);  // 002ADE60 mov eax, [eax]
    if (c.eax == 0xFFFFFFFFu) {  // 002ADE65 jnz 0x002ADE6A
        c.eax = 0u;  // 002ADE67 xor eax, eax
        return Ret(c);  // 002ADE69 ret
    }
    Push(c, c.eax);  // 002ADE6A push eax
    CallAt(c, 0x000C4320, 0x002ADE70);  // 002ADE6B call 0x000C4320
    c.esp = c.esp + 0x4u;  // 002ADE70 add esp, 0x04
    return Ret(c);  // 002ADE73 ret
}

// SndVoice_GetParamFloat (002ADE80): a voice's (the handle at eax) parameter 0 (0xC45D0 with -1.0), or 0x83EC5C on
// the x87 stack without a voice (in: EAX)
void SndVoice_GetParamFloat(X86Context& c) {
    c.eax = R32(c.eax);  // 002ADE80 mov eax, [eax]
    if (c.eax == 0xFFFFFFFFu) {  // 002ADE85 jnz 0x002ADE8E
        x87_push(c, double(F(0x83EC5Cu)));  // 002ADE87 fld [0x0083EC5C]
        return Ret(c);  // 002ADE8D ret
    }
    Push(c, 0xBF800000u);  // 002ADE8E push 0xBF800000
    Push(c, 0x0u);  // 002ADE93 push 0x00
    Push(c, c.eax);  // 002ADE95 push eax
    CallAt(c, 0x000C45D0, 0x002ADE9B);  // 002ADE96 call 0x000C45D0
    c.esp = c.esp + 0xCu;  // 002ADE9B add esp, 0x0C
    return Ret(c);  // 002ADE9E ret
}

// SoundRef_SetVolumeScale (002ADEA0)
// a sound reference's (esi) volume scale: its voice (+0, -1 for none) given its base volume (+0x1c) times `scale` as
// parameter 0 (SndVoice_SetParam, through a local), and the scale kept at +0x10
void SoundRef_SetVolumeScale(X86Context& c) {
    c.eax = R32(c.esi);  // 002ADEA0 mov eax, [esi]
    if (c.eax != 0xFFFFFFFFu) {  // 002ADEA5 jz 0x002ADECE
        LoadSS(c, 0, R32(c.esi + 0x1Cu));  // 002ADEA7 movss xmm0, dword ptr [esi+0x1C]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x4u));  // 002ADEAC mulss xmm0, [esp+0x04]
        Push(c, c.ecx);  // 002ADEB2 push ecx
        W32(c.esp, c.xmm[0].u[0]);  // 002ADEB3 movss [esp], xmm0
        Push(c, 0x0u);  // 002ADEB8 push 0x00
        Push(c, c.eax);  // 002ADEBA push eax
        CallAt(c, 0x000C44F0, 0x002ADEC0);  // 002ADEBB call 0x000C44F0
        LoadSS(c, 0, R32(c.esp + 0x10u));  // 002ADEC0 movss xmm0, dword ptr [esp+0x10]
        c.esp = c.esp + 0xCu;  // 002ADEC6 add esp, 0x0C
        W32(c.esi + 0x10u, c.xmm[0].u[0]);  // 002ADEC9 movss [esi+0x10], xmm0
    }
    return Ret(c, 0x4);  // 002ADECE ret 0x04
}

// SndVoice_GetSoundHandle (002ADEE0): a voice's (the handle at eax) sound (SndVoice_GetSound, or 0xC5440 when cl is
// 0) when set (in: EAX, ECX)
void SndVoice_GetSoundHandle(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.eax);  // 002ADEE0 mov eax, [eax]
    if (c.eax != 0xFFFFFFFFu) {  // 002ADEE5 jz 0x002ADEFB
        ua = (c.ecx & 0xFF);
        Push(c, c.eax);  // 002ADEE9 push eax
        if (ua != 0) {  // 002ADEEA jz 0x002ADEF5
            CallAt(c, 0x000C5400, 0x002ADEF1);  // 002ADEEC call 0x000C5400
            c.esp = c.esp + 0x4u;  // 002ADEF1 add esp, 0x04
            return Ret(c);  // 002ADEF4 ret
        }
        CallAt(c, 0x000C5440, 0x002ADEFA);  // 002ADEF5 call 0x000C5440
        c.ecx = Pop(c);  // 002ADEFA pop ecx
    }
    return Ret(c);  // 002ADEFB ret
}

// Snd_ReturnZeroFloat (002ADF00): returns 0.0 in xmm0
void Snd_ReturnZeroFloat(X86Context& c) {
    c.xmm[0] = X86Xmm{};  // 002ADF00 xorps xmm0, xmm0
    return Ret(c);  // 002ADF03 ret
}

// Snd_GetCountFloat (002ADF10): 0xC5A30 of eax as a float in xmm0
void Snd_GetCountFloat(X86Context& c) {
    Push(c, c.eax);  // 002ADF10 push eax
    CallAt(c, 0x000C5A30, 0x002ADF16);  // 002ADF11 call 0x000C5A30
    c.esp = c.esp + 0x4u;  // 002ADF16 add esp, 0x04
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 002ADF19 cvtsi2ss xmm0, eax
    return Ret(c);  // 002ADF1D ret
}

// S_FindSoundByHashThunk (002ADF20): S_FindSoundByHash of eax
void S_FindSoundByHashThunk(X86Context& c) {
    Push(c, c.eax);  // 002ADF20 push eax
    CallAt(c, 0x000C5810, 0x002ADF26);  // 002ADF21 call 0x000C5810
    c.esp = c.esp + 0x4u;  // 002ADF26 add esp, 0x04
    return Ret(c);  // 002ADF29 ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(000C34F0) { decomp::exact::Snd_GetSpeakerMode(ctx); }
DECOMP_FUNC(002213D0) { decomp::exact::Voice_ClearTalker(ctx); }
DECOMP_FUNC(00221410) { decomp::exact::Voice_ClearRemoteTalker(ctx); }
DECOMP_FUNC(00296A80) { decomp::exact::FX_FindEffectById(ctx); }
DECOMP_FUNC(002A8290) { decomp::exact::Snd_IsAliasDefault(ctx); }
DECOMP_FUNC(002AD8F0) { decomp::exact::Snd_EmptyUnused_2AD8F0(ctx); }
DECOMP_FUNC(002AD990) { decomp::exact::Snd_GetChannelVolume(ctx); }
DECOMP_FUNC(002ADC10) { decomp::exact::S_ClearVoiceAttenuationThunk(ctx); }
DECOMP_FUNC(002ADC20) { decomp::exact::Snd_SetVoiceVolumeScaleThunk(ctx); }
DECOMP_FUNC(002ADC30) { decomp::exact::Snd_IsReady(ctx); }
DECOMP_FUNC(002ADC70) { decomp::exact::Snd_SetMasterVolumeClamped(ctx); }
DECOMP_FUNC(002ADCD0) { decomp::exact::SndVoice_GetPosition(ctx); }
DECOMP_FUNC(002ADD00) { decomp::exact::SndVoice_GetPaused(ctx); }
DECOMP_FUNC(002ADD10) { decomp::exact::SndVoice_IsPlaying(ctx); }
DECOMP_FUNC(002ADD40) { decomp::exact::SoundRef_IsState3(ctx); }
DECOMP_FUNC(002ADD80) { decomp::exact::SndVoice_StopHandle(ctx); }
DECOMP_FUNC(002ADD90) { decomp::exact::SndVoice_ResumeHandle(ctx); }
DECOMP_FUNC(002ADDB0) { decomp::exact::SndVoice_PauseHandle(ctx); }
DECOMP_FUNC(002ADDD0) { decomp::exact::SndVoice_PlayHandle(ctx); }
DECOMP_FUNC(002ADDE0) { decomp::exact::SndVoice_SetDistances(ctx); }
DECOMP_FUNC(002ADE30) { decomp::exact::SndVoice_SetVolume(ctx); }
DECOMP_FUNC(002ADE60) { decomp::exact::SndVoice_GetLength(ctx); }
DECOMP_FUNC(002ADE80) { decomp::exact::SndVoice_GetParamFloat(ctx); }
DECOMP_FUNC(002ADEA0) { decomp::exact::SoundRef_SetVolumeScale(ctx); }
DECOMP_FUNC(002ADEE0) { decomp::exact::SndVoice_GetSoundHandle(ctx); }
DECOMP_FUNC(002ADF00) { decomp::exact::Snd_ReturnZeroFloat(ctx); }
DECOMP_FUNC(002ADF10) { decomp::exact::Snd_GetCountFloat(ctx); }
DECOMP_FUNC(002ADF20) { decomp::exact::S_FindSoundByHashThunk(ctx); }
