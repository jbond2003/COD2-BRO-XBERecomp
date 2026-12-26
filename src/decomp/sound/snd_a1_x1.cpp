// sound/snd: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// SoundMenu_Step (000129C0)
// a sound menu's (ecx) volume (+0x40) stepped by `step` unless an item is selected (+0x22): clamped to 0..50, or, when
// in range, its change handler (vtable +0x14) told; the sliders then updated (0x31e3b0). eax as the code leaves it
void SoundMenu_Step(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.esi);  // 000129C0 push esi
    c.esi = c.ecx;  // 000129C1 mov esi, ecx
    if (uint32_t(R16(c.esi + 0x22u)) == 0x0u) {  // 000129C8 jnz 0x00012A0A
        c.eax = R32(c.esi + 0x40u);  // 000129CA mov eax, [esi+0x40]
        c.eax = c.eax - 1u;  // 000129CD dec eax
        ua = c.eax;
        W32(c.esi + 0x40u, c.eax);  // 000129CE mov [esi+0x40], eax
        if (int32_t(ua) < 0) {  // 000129D1 jns 0x000129E5
            c.eax = c.esi;  // 000129D3 mov eax, esi
            W32(c.esi + 0x40u, 0x0u);  // 000129D5 mov dword ptr [esi+0x40], 0x00
            CallAt(c, 0x0031E3B0, 0x000129E1);  // 000129DC call 0x0031E3B0
            c.esi = Pop(c);  // 000129E1 pop esi
            return Ret(c, 0x4);  // 000129E2 ret 0x04
        }
        if (int32_t(c.eax) > int32_t(0x32u)) {  // 000129E8 jle 0x000129FC
            c.eax = c.esi;  // 000129EA mov eax, esi
            W32(c.esi + 0x40u, 0x32u);  // 000129EC mov dword ptr [esi+0x40], 0x32
            CallAt(c, 0x0031E3B0, 0x000129F8);  // 000129F3 call 0x0031E3B0
            c.esi = Pop(c);  // 000129F8 pop esi
            return Ret(c, 0x4);  // 000129F9 ret 0x04
        }
        c.eax = R32(c.esi);  // 000129FC mov eax, [esi]
        c.ecx = c.esi;  // 000129FE mov ecx, esi
        CallAt(c, R32(c.eax + 0x14u), 0x00012A03);  // 00012A00 call [eax+0x14]
        c.eax = c.esi;  // 00012A03 mov eax, esi
        CallAt(c, 0x0031E3B0, 0x00012A0A);  // 00012A05 call 0x0031E3B0
    }
    c.esi = Pop(c);  // 00012A0A pop esi
    return Ret(c, 0x4);  // 00012A0B ret 0x04
}

// SoundMenu_Step_00012A10 (00012A10)
// a sound menu's (ecx) volume (+0x40) stepped by `step` unless an item is selected (+0x22): clamped to 0..50, or, when
// in range, its change handler (vtable +0x14) told; the sliders then updated (0x31e3b0). eax as the code leaves it
void SoundMenu_Step_00012A10(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.esi);  // 00012A10 push esi
    c.esi = c.ecx;  // 00012A11 mov esi, ecx
    if (uint32_t(R16(c.esi + 0x22u)) == 0x0u) {  // 00012A18 jnz 0x00012A5A
        c.eax = R32(c.esi + 0x40u);  // 00012A1A mov eax, [esi+0x40]
        c.eax = c.eax + 1u;  // 00012A1D inc eax
        ua = c.eax;
        W32(c.esi + 0x40u, c.eax);  // 00012A1E mov [esi+0x40], eax
        if (int32_t(ua) < 0) {  // 00012A21 jns 0x00012A35
            c.eax = c.esi;  // 00012A23 mov eax, esi
            W32(c.esi + 0x40u, 0x0u);  // 00012A25 mov dword ptr [esi+0x40], 0x00
            CallAt(c, 0x0031E3B0, 0x00012A31);  // 00012A2C call 0x0031E3B0
            c.esi = Pop(c);  // 00012A31 pop esi
            return Ret(c, 0x4);  // 00012A32 ret 0x04
        }
        if (int32_t(c.eax) > int32_t(0x32u)) {  // 00012A38 jle 0x00012A4C
            c.eax = c.esi;  // 00012A3A mov eax, esi
            W32(c.esi + 0x40u, 0x32u);  // 00012A3C mov dword ptr [esi+0x40], 0x32
            CallAt(c, 0x0031E3B0, 0x00012A48);  // 00012A43 call 0x0031E3B0
            c.esi = Pop(c);  // 00012A48 pop esi
            return Ret(c, 0x4);  // 00012A49 ret 0x04
        }
        c.eax = R32(c.esi);  // 00012A4C mov eax, [esi]
        c.ecx = c.esi;  // 00012A4E mov ecx, esi
        CallAt(c, R32(c.eax + 0x14u), 0x00012A53);  // 00012A50 call [eax+0x14]
        c.eax = c.esi;  // 00012A53 mov eax, esi
        CallAt(c, 0x0031E3B0, 0x00012A5A);  // 00012A55 call 0x0031E3B0
    }
    c.esi = Pop(c);  // 00012A5A pop esi
    return Ret(c, 0x4);  // 00012A5B ret 0x04
}

// S_UpdateChannels (002C8C20)
// the channels (0x200 at `channels`, stdcall) updated after the sound system (0xc3700): with no solo owner (0x8ddA84
// -1) a channel marked to start (+9) whose voice is not playing (states 2-5) and not paused (+8) is stopped; one whose
// voice plays or is paused has its parameters applied again (0x2c31a0, eax), and one whose voice stopped is stopped.
// With a solo owner, only that owner's (+0x20) channels are kept and updated, the others stopped. eax as the code
// leaves it
void S_UpdateChannels(X86Context& c) {
    uint32_t fa = 0, fb = 0;
    Push(c, c.esi);  // 002C8C20 push esi
    Push(c, c.edi);  // 002C8C21 push edi
    CallAt(c, 0x000C3700, 0x002C8C27);  // 002C8C22 call 0x000C3700
    c.edi = R32(c.esp + 0xCu);  // 002C8C27 mov edi, [esp+0x0C]
    c.esi = 0x200u;  // 002C8C2B mov esi, 0x200
loc_002C8C30:
    c.eax = R32(0x8DDA84u);  // 002C8C30 mov eax, [0x008DDA84]
    if (c.eax != 0xFFFFFFFFu) goto loc_002C8CDA;  // 002C8C38 jnz 0x002C8CDA
    SetLow8(c.eax, uint32_t(R8(c.edi + 0x9u)));  // 002C8C3E mov al, byte ptr [edi+0x09]
    if ((c.eax & 0xFF) == 0) goto loc_002C8C79;  // 002C8C43 jz 0x002C8C79
    c.eax = R32(c.edi);  // 002C8C45 mov eax, [edi]
    if (c.eax == 0xFFFFFFFFu) goto loc_002C8D1D;  // 002C8C4A jz 0x002C8D1D
    SetLow8(c.ecx, uint32_t(R8(c.edi + 0x8u)));  // 002C8C50 mov cl, byte ptr [edi+0x08]
    if ((c.ecx & 0xFF) != 0) goto loc_002C8C79;  // 002C8C55 jnz 0x002C8C79
    Push(c, c.eax);  // 002C8C57 push eax
    CallAt(c, 0x000C4400, 0x002C8C5D);  // 002C8C58 call 0x000C4400
    c.esp = c.esp + 0x4u;  // 002C8C5D add esp, 0x04
    if (c.eax == 0x4u) goto loc_002C8C79;  // 002C8C63 jz 0x002C8C79
    if (c.eax == 0x2u) goto loc_002C8C79;  // 002C8C68 jz 0x002C8C79
    if (c.eax == 0x3u) goto loc_002C8C79;  // 002C8C6D jz 0x002C8C79
    if (c.eax == 0x5u) goto loc_002C8C79;  // 002C8C72 jz 0x002C8C79
    CallAt(c, 0x002C3400, 0x002C8C79);  // 002C8C74 call 0x002C3400
loc_002C8C79:
    c.eax = R32(c.edi);  // 002C8C79 mov eax, [edi]
    if (c.eax == 0xFFFFFFFFu) goto loc_002C8D1D;  // 002C8C7E jz 0x002C8D1D
    SetLow8(c.ecx, uint32_t(R8(c.edi + 0x8u)));  // 002C8C84 mov cl, byte ptr [edi+0x08]
    if ((c.ecx & 0xFF) != 0) goto loc_002C8CA8;  // 002C8C89 jnz 0x002C8CA8
    Push(c, c.eax);  // 002C8C8B push eax
    CallAt(c, 0x000C4400, 0x002C8C91);  // 002C8C8C call 0x000C4400
    c.esp = c.esp + 0x4u;  // 002C8C91 add esp, 0x04
    if (c.eax == 0x4u) goto loc_002C8CA8;  // 002C8C97 jz 0x002C8CA8
    if (c.eax == 0x2u) goto loc_002C8CA8;  // 002C8C9C jz 0x002C8CA8
    if (c.eax == 0x3u) goto loc_002C8CA8;  // 002C8CA1 jz 0x002C8CA8
    if (c.eax != 0x5u) goto loc_002C8CAF;  // 002C8CA6 jnz 0x002C8CAF
loc_002C8CA8:
    c.eax = c.edi;  // 002C8CA8 mov eax, edi
    CallAt(c, 0x002C31A0, 0x002C8CAF);  // 002C8CAA call 0x002C31A0
loc_002C8CAF:
    c.eax = R32(c.edi);  // 002C8CAF mov eax, [edi]
    if (c.eax == 0xFFFFFFFFu) goto loc_002C8D1D;  // 002C8CB4 jz 0x002C8D1D
    SetLow8(c.ecx, uint32_t(R8(c.edi + 0x8u)));  // 002C8CB6 mov cl, byte ptr [edi+0x08]
    if ((c.ecx & 0xFF) != 0) goto loc_002C8D1D;  // 002C8CBB jnz 0x002C8D1D
    Push(c, c.eax);  // 002C8CBD push eax
    CallAt(c, 0x000C4400, 0x002C8CC3);  // 002C8CBE call 0x000C4400
    c.esp = c.esp + 0x4u;  // 002C8CC3 add esp, 0x04
    if (c.eax == 0x4u) goto loc_002C8D1D;  // 002C8CC9 jz 0x002C8D1D
    if (c.eax == 0x2u) goto loc_002C8D1D;  // 002C8CCE jz 0x002C8D1D
    if (c.eax == 0x3u) goto loc_002C8D1D;  // 002C8CD3 jz 0x002C8D1D
    fa = c.eax; fb = 0x5u;  // 002C8CD5 cmp eax, 0x05
    goto loc_002C8D16;  // 002C8CD8 jmp 0x002C8D16
loc_002C8CDA:
    if (R32(c.edi + 0x20u) != c.eax) goto loc_002C8D13;  // 002C8CDD jnz 0x002C8D13
    c.eax = R32(c.edi);  // 002C8CDF mov eax, [edi]
    if (c.eax == 0xFFFFFFFFu) goto loc_002C8D1D;  // 002C8CE4 jz 0x002C8D1D
    SetLow8(c.ecx, uint32_t(R8(c.edi + 0x8u)));  // 002C8CE6 mov cl, byte ptr [edi+0x08]
    if ((c.ecx & 0xFF) != 0) goto loc_002C8D0A;  // 002C8CEB jnz 0x002C8D0A
    Push(c, c.eax);  // 002C8CED push eax
    CallAt(c, 0x000C4400, 0x002C8CF3);  // 002C8CEE call 0x000C4400
    c.esp = c.esp + 0x4u;  // 002C8CF3 add esp, 0x04
    if (c.eax == 0x4u) goto loc_002C8D0A;  // 002C8CF9 jz 0x002C8D0A
    if (c.eax == 0x2u) goto loc_002C8D0A;  // 002C8CFE jz 0x002C8D0A
    if (c.eax == 0x3u) goto loc_002C8D0A;  // 002C8D03 jz 0x002C8D0A
    if (c.eax != 0x5u) goto loc_002C8D13;  // 002C8D08 jnz 0x002C8D13
loc_002C8D0A:
    c.eax = c.edi;  // 002C8D0A mov eax, edi
    CallAt(c, 0x002C31A0, 0x002C8D11);  // 002C8D0C call 0x002C31A0
    goto loc_002C8D1D;  // 002C8D11 jmp 0x002C8D1D
loc_002C8D13:
    fa = R32(c.edi); fb = 0xFFFFFFFFu;  // 002C8D13 cmp dword ptr [edi], 0xFFFFFFFF
loc_002C8D16:
    if (fa == fb) goto loc_002C8D1D;  // 002C8D16 jz 0x002C8D1D
    CallAt(c, 0x002C3400, 0x002C8D1D);  // 002C8D18 call 0x002C3400
loc_002C8D1D:
    c.edi = c.edi + 0x30u;  // 002C8D1D add edi, 0x30
    c.esi = c.esi - 1u;  // 002C8D20 dec esi
    if (c.esi != 0) goto loc_002C8C30;  // 002C8D21 jnz 0x002C8C30
    c.edi = Pop(c);  // 002C8D27 pop edi
    c.esi = Pop(c);  // 002C8D28 pop esi
    return Ret(c, 0x4);  // 002C8D29 ret 0x04
}

// S_FreeLevelSounds (002C8ED0)
// the level's sounds freed (eax the sound state): all sounds stopped, its bank (+0x6014) freed, the arena emptied, its
// buffer (+0x6000) freed, and every channel's (+0x20 handle in the 0x540 pool at 0x97a968) object given its +0x2c
// (0x2b75c0, esi the object); eax as the code leaves it
void S_FreeLevelSounds(X86Context& c) {
    Push(c, c.ebx);  // 002C8ED0 push ebx
    Push(c, c.esi);  // 002C8ED1 push esi
    Push(c, c.edi);  // 002C8ED2 push edi
    c.ebx = c.eax;  // 002C8ED3 mov ebx, eax
    CallAt(c, 0x002C8D60, 0x002C8EDA);  // 002C8ED5 call 0x002C8D60
    c.eax = R32(c.ebx + 0x6014u);  // 002C8EDA mov eax, [ebx+0x6014]
    if (c.eax != 0xFFFFFFFFu) {  // 002C8EE3 jz 0x002C8EEE
        Push(c, c.eax);  // 002C8EE5 push eax
        CallAt(c, 0x000C5CA0, 0x002C8EEB);  // 002C8EE6 call 0x000C5CA0
        c.esp = c.esp + 0x4u;  // 002C8EEB add esp, 0x04
    }
    CallAt(c, 0x000C36E0, 0x002C8EF3);  // 002C8EEE call 0x000C36E0
    c.eax = R32(c.ebx + 0x6000u);  // 002C8EF3 mov eax, [ebx+0x6000]
    Push(c, c.eax);  // 002C8EF9 push eax
    CallAt(c, 0x000428D0, 0x002C8EFF);  // 002C8EFA call 0x000428D0
    W32(c.ebx + 0x6000u, 0x0u);  // 002C8EFF mov dword ptr [ebx+0x6000], 0x00
    c.edi = c.ebx + 0x602Cu;  // 002C8F09 lea edi, [ebx+0x602C]
    c.esp = c.esp + 0x4u;  // 002C8F0F add esp, 0x04
    c.ebx = 0x200u;  // 002C8F12 mov ebx, 0x200
loc_002C8F17:
    c.ecx = R32(c.edi - 0x3Cu);  // 002C8F17 mov ecx, [edi-0x3C]
    c.edi = c.edi - 0x30u;  // 002C8F1A sub edi, 0x30
    c.eax = c.ecx;  // 002C8F1D mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002C8F1F and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002C8F52;  // 002C8F29 jnl 0x002C8F52
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002C8F2B mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002C8F32 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002C8F52;  // 002C8F37 jnz 0x002C8F52
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002C8F39 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002C8F52;  // 002C8F42 jz 0x002C8F52
    c.ecx = R32(c.edi);  // 002C8F44 mov ecx, [edi]
    if (c.ecx == 0) goto loc_002C8F52;  // 002C8F48 jz 0x002C8F52
    Push(c, c.ecx);  // 002C8F4A push ecx
    c.esi = c.eax;  // 002C8F4B mov esi, eax
    CallAt(c, 0x002B75C0, 0x002C8F52);  // 002C8F4D call 0x002B75C0
loc_002C8F52:
    c.ebx = c.ebx - 1u;  // 002C8F52 dec ebx
    if (c.ebx != 0) goto loc_002C8F17;  // 002C8F53 jnz 0x002C8F17
    c.edi = Pop(c);  // 002C8F55 pop edi
    c.esi = Pop(c);  // 002C8F56 pop esi
    c.ebx = Pop(c);  // 002C8F57 pop ebx
    return Ret(c);  // 002C8F58 ret
}

// S_CheckWaveBankNotifies (002C8F60)
// a wave bank manager's (stdcall) notifies: the file pump (0xca690) and the sound system (0xc3700) run, the pending
// "loaded" (+4) and "unloaded" (+5) events sent to the listener (0x95f534 +8, by name hash, 0x2b75c0) and cleared, then
// each bank (+0x78 of each 0x84-byte set, six) polled (SndBank_IsLoading): a loading one (state +0x30 1) becomes
// loaded (2) or, on failure, is cleared and its file closed; an unloading one (3) is cleared once gone; each sends its
// event. eax the number of sets
void S_CheckWaveBankNotifies(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x8u;  // 002C8F60 sub esp, 0x08
    Push(c, c.esi);  // 002C8F63 push esi
    Push(c, c.edi);  // 002C8F64 push edi
    CallAt(c, 0x000CA690, 0x002C8F6A);  // 002C8F65 call 0x000CA690
    CallAt(c, 0x000C3700, 0x002C8F6F);  // 002C8F6A call 0x000C3700
    c.edi = R32(c.esp + 0x14u);  // 002C8F6F mov edi, [esp+0x14]
    SetLow8(c.eax, uint32_t(R8(c.edi + 0x4u)));  // 002C8F73 mov al, byte ptr [edi+0x04]
    if ((c.eax & 0xFF) == 0) goto loc_002C8F96;  // 002C8F78 jz 0x002C8F96
    c.eax = R32(0x95F534u);  // 002C8F7A mov eax, [0x0095F534]
    c.esi = R32(c.eax + 0x8u);  // 002C8F7F mov esi, [eax+0x08]
    if (c.esi == 0) goto loc_002C8F96;  // 002C8F84 jz 0x002C8F96
    c.edx = 0x837560u;  // 002C8F86 mov edx, 0x837560
    CallAt(c, 0x00292FE0, 0x002C8F90);  // 002C8F8B call 0x00292FE0
    Push(c, c.eax);  // 002C8F90 push eax
    CallAt(c, 0x002B75C0, 0x002C8F96);  // 002C8F91 call 0x002B75C0
loc_002C8F96:
    SetLow8(c.eax, uint32_t(R8(c.edi + 0x5u)));  // 002C8F96 mov al, byte ptr [edi+0x05]
    if ((c.eax & 0xFF) == 0) goto loc_002C8FBA;  // 002C8F9B jz 0x002C8FBA
    c.ecx = R32(0x95F534u);  // 002C8F9D mov ecx, [0x0095F534]
    c.esi = R32(c.ecx + 0x8u);  // 002C8FA3 mov esi, [ecx+0x08]
    if (c.esi == 0) goto loc_002C8FBA;  // 002C8FA8 jz 0x002C8FBA
    c.edx = 0x837570u;  // 002C8FAA mov edx, 0x837570
    CallAt(c, 0x00292FE0, 0x002C8FB4);  // 002C8FAF call 0x00292FE0
    Push(c, c.eax);  // 002C8FB4 push eax
    CallAt(c, 0x002B75C0, 0x002C8FBA);  // 002C8FB5 call 0x002B75C0
loc_002C8FBA:
    c.eax = R32(c.edi + 0x8u);  // 002C8FBA mov eax, [edi+0x08]
    ua = c.eax;
    W8(c.edi + 0x4u, uint8_t(0x0u));  // 002C8FBF mov byte ptr [edi+0x04], 0x00
    W8(c.edi + 0x5u, uint8_t(0x0u));  // 002C8FC3 mov byte ptr [edi+0x05], 0x00
    W32(c.esp + 0x8u, 0x0u);  // 002C8FC7 mov dword ptr [esp+0x08], 0x00
    if (int32_t(ua) <= 0) goto loc_002C90AE;  // 002C8FCF jle 0x002C90AE
    Push(c, c.ebx);  // 002C8FD5 push ebx
    c.edi = c.edi + 0x30u;  // 002C8FD6 add edi, 0x30
    Push(c, c.ebp);  // 002C8FD9 push ebp
    W32(c.esp + 0x14u, c.edi);  // 002C8FDA mov [esp+0x14], edi
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 002C8FDE or ebp, 0xFFFFFFFF
loc_002C8FE1:
    c.ebx = 0x6u;  // 002C8FE1 mov ebx, 0x06
    goto loc_002C8FF0;  // 002C8FE6 jmp 0x002C8FF0
loc_002C8FF0:
    c.eax = R32(c.edi + 0x48u);  // 002C8FF0 mov eax, [edi+0x48]
    if (c.eax == c.ebp) goto loc_002C907C;  // 002C8FF5 jz 0x002C907C
    Push(c, c.eax);  // 002C8FFB push eax
    CallAt(c, 0x000C5C20, 0x002C9001);  // 002C8FFC call 0x000C5C20
    c.ecx = R32(c.edi);  // 002C9001 mov ecx, [edi]
    c.esp = c.esp + 0x4u;  // 002C9003 add esp, 0x04
    c.ecx = c.ecx - 1u;  // 002C9006 dec ecx
    if (c.ecx != 0) {  // 002C9007 jz 0x002C902F
        ua = c.ecx; ub = 0x2u;
        c.ecx = c.ecx - 0x2u;  // 002C9009 sub ecx, 0x02
        if (ua != ub) goto loc_002C907C;  // 002C900C jnz 0x002C907C
        if (c.eax != c.ebp) goto loc_002C907C;  // 002C9010 jnz 0x002C907C
        c.edx = R32(0x95F534u);  // 002C9012 mov edx, [0x0095F534]
        W32(c.edi, 0x0u);  // 002C9018 mov dword ptr [edi], 0x00
        W32(c.edi + 0x48u, c.ebp);  // 002C901E mov [edi+0x48], ebp
        c.esi = R32(c.edx + 0x8u);  // 002C9021 mov esi, [edx+0x08]
        if (c.esi == 0) goto loc_002C907C;  // 002C9026 jz 0x002C907C
        c.edx = 0x837560u;  // 002C9028 mov edx, 0x837560
        goto loc_002C9071;  // 002C902D jmp 0x002C9071
    }
    if (c.eax == 0) {  // 002C9031 jnz 0x002C9043
        c.eax = R32(0x95F534u);  // 002C9033 mov eax, [0x0095F534]
        W32(c.edi, 0x2u);  // 002C9038 mov dword ptr [edi], 0x02
        c.esi = R32(c.eax + 0x8u);  // 002C903E mov esi, [eax+0x08]
        goto loc_002C9068;  // 002C9041 jmp 0x002C9068
    }
    if (c.eax != c.ebp) goto loc_002C907C;  // 002C9045 jnz 0x002C907C
    c.ecx = R32(c.edi + 0x30u);  // 002C9047 mov ecx, [edi+0x30]
    Push(c, c.ecx);  // 002C904A push ecx
    W32(c.edi, 0x0u);  // 002C904B mov dword ptr [edi], 0x00
    CallAt(c, 0x000CAC90, 0x002C9056);  // 002C9051 call 0x000CAC90
    c.edx = R32(0x95F534u);  // 002C9056 mov edx, [0x0095F534]
    W32(c.edi + 0x30u, c.ebp);  // 002C905C mov [edi+0x30], ebp
    W32(c.edi + 0x48u, c.ebp);  // 002C905F mov [edi+0x48], ebp
    c.esi = R32(c.edx + 0x8u);  // 002C9062 mov esi, [edx+0x08]
    c.esp = c.esp + 0x4u;  // 002C9065 add esp, 0x04
loc_002C9068:
    if (c.esi == 0) goto loc_002C907C;  // 002C906A jz 0x002C907C
    c.edx = 0x837570u;  // 002C906C mov edx, 0x837570
loc_002C9071:
    CallAt(c, 0x00292FE0, 0x002C9076);  // 002C9071 call 0x00292FE0
    Push(c, c.eax);  // 002C9076 push eax
    CallAt(c, 0x002B75C0, 0x002C907C);  // 002C9077 call 0x002B75C0
loc_002C907C:
    c.edi = c.edi + 0x4u;  // 002C907C add edi, 0x04
    c.ebx = c.ebx - 1u;  // 002C907F dec ebx
    if (c.ebx != 0) goto loc_002C8FF0;  // 002C9080 jnz 0x002C8FF0
    c.eax = R32(c.esp + 0x10u);  // 002C9086 mov eax, [esp+0x10]
    c.edi = R32(c.esp + 0x14u);  // 002C908A mov edi, [esp+0x14]
    c.ecx = R32(c.esp + 0x1Cu);  // 002C908E mov ecx, [esp+0x1C]
    c.edx = R32(c.ecx + 0x8u);  // 002C9092 mov edx, [ecx+0x08]
    c.eax = c.eax + 1u;  // 002C9095 inc eax
    c.edi = c.edi + 0x84u;  // 002C9096 add edi, 0x84
    ua = c.eax; ub = c.edx;
    W32(c.esp + 0x10u, c.eax);  // 002C909E mov [esp+0x10], eax
    W32(c.esp + 0x14u, c.edi);  // 002C90A2 mov [esp+0x14], edi
    if (int32_t(ua) < int32_t(ub)) goto loc_002C8FE1;  // 002C90A6 jl 0x002C8FE1
    c.ebp = Pop(c);  // 002C90AC pop ebp
    c.ebx = Pop(c);  // 002C90AD pop ebx
loc_002C90AE:
    c.edi = Pop(c);  // 002C90AE pop edi
    c.esi = Pop(c);  // 002C90AF pop esi
    c.esp = c.esp + 0x8u;  // 002C90B0 add esp, 0x08
    return Ret(c, 0x4);  // 002C90B3 ret 0x04
}

// SoundMenu_RestoreSelection (00338E40)
// a sound menu (ecx) shown again: its selection put back (0x314b20), the menu's backdrop drawn once (0x95f91a, when
// 0x332030 says so), the volume (+0x40) from the game's setting (0x8dce88), and its sliders updated (a tail jump)
void SoundMenu_RestoreSelection(X86Context& c) {
    Push(c, c.esi);  // 00338E40 push esi
    c.esi = c.ecx;  // 00338E41 mov esi, ecx
    CallAt(c, 0x00314B20, 0x00338E48);  // 00338E43 call 0x00314B20
    SetLow8(c.eax, uint32_t(R8(0x95F91Au)));  // 00338E48 mov al, byte ptr [0x0095F91A]
    if ((c.eax & 0xFF) != 0) goto loc_00338E85;  // 00338E4F jnz 0x00338E85
    Push(c, 0x82CACCu);  // 00338E51 push 0x82CACC
    CallAt(c, 0x00332030, 0x00338E5B);  // 00338E56 call 0x00332030
    c.esp = c.esp + 0x4u;  // 00338E5B add esp, 0x04
    if ((c.eax & 0xFF) == 0) goto loc_00338E85;  // 00338E60 jz 0x00338E85
    c.eax = R32(0x95F458u);  // 00338E62 mov eax, [0x0095F458]
    Push(c, 0x43F00000u);  // 00338E67 push 0x43F00000
    Push(c, 0x44200000u);  // 00338E6C push 0x44200000
    Push(c, 0x0u);  // 00338E71 push 0x00
    Push(c, 0x0u);  // 00338E73 push 0x00
    Push(c, c.eax);  // 00338E75 push eax
    CallAt(c, 0x0005DED0, 0x00338E7B);  // 00338E76 call 0x0005DED0
    c.esp = c.esp + 0x14u;  // 00338E7B add esp, 0x14
    W8(0x95F91Au, uint8_t(0x1u));  // 00338E7E mov byte ptr [0x0095F91A], 0x01
loc_00338E85:
    c.ecx = R32(0x8DCE88u);  // 00338E85 mov ecx, [0x008DCE88]
    W32(c.esi + 0x40u, c.ecx);  // 00338E8B mov [esi+0x40], ecx
    c.eax = c.esi;  // 00338E8E mov eax, esi
    c.esi = Pop(c);  // 00338E90 pop esi
    return Jump(c, 0x0031E3B0);  // 00338E91 jmp 0x0031E3B0
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(000129C0) { decomp::exact::SoundMenu_Step(ctx); }
DECOMP_FUNC(00012A10) { decomp::exact::SoundMenu_Step_00012A10(ctx); }
DECOMP_FUNC(002C8C20) { decomp::exact::S_UpdateChannels(ctx); }
DECOMP_FUNC(002C8ED0) { decomp::exact::S_FreeLevelSounds(ctx); }
DECOMP_FUNC(002C8F60) { decomp::exact::S_CheckWaveBankNotifies(ctx); }
DECOMP_FUNC(00338E40) { decomp::exact::SoundMenu_RestoreSelection(ctx); }
