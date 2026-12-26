// client/cl: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/fpu.h"
#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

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

// IN_PadConsumeAllPressed (00011B80)
// IN_PadConsumeAllPressed: every button's pressed edge of the pad taken
void IN_PadConsumeAllPressed(X86Context& c) {
    Push(c, c.esi);  // 00011B80 push esi
    c.esi = 0u;  // 00011B81 xor esi, esi
loc_00011B83:
    Push(c, c.esi);  // 00011B83 push esi
    Push(c, c.edi);  // 00011B84 push edi
    c.ecx = c.ebx;  // 00011B85 mov ecx, ebx
    CallAt(c, 0x00056720, 0x00011B8C);  // 00011B87 call 0x00056720
    c.esi = c.esi + 1u;  // 00011B8C inc esi
    if (int32_t(c.esi) <= int32_t(0xFu)) goto loc_00011B83;  // 00011B90 jle 0x00011B83
    c.esi = Pop(c);  // 00011B92 pop esi
    return Ret(c);  // 00011B93 ret
}

// IN_PadCheckDeviceChanges (00055BC0)
// IN_PadCheckDeviceChanges: the ports XInput reports removed are closed, the ones inserted opened (their feedback
// cleared, capabilities and state read, held buttons set); a new pad on port 0 handed to 0x001fa100
void IN_PadCheckDeviceChanges(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0xCu;  // 00055BC0 sub esp, 0x0C
    Push(c, c.ebx);  // 00055BC3 push ebx
    Push(c, c.ebp);  // 00055BC4 push ebp
    Push(c, c.esi);  // 00055BC5 push esi
    Push(c, c.edi);  // 00055BC6 push edi
    c.eax = c.esp + 0x14u;  // 00055BC7 lea eax, [esp+0x14]
    Push(c, c.eax);  // 00055BCB push eax
    c.ecx = c.esp + 0x1Cu;  // 00055BCC lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00055BD0 push ecx
    Push(c, 0x7A9F78u);  // 00055BD1 push 0x7A9F78
    CallAt(c, 0x007AC272, 0x00055BDB);  // 00055BD6 call 0x007AC272
    c.ebx = 0u;  // 00055BDB xor ebx, ebx
    c.ebp = 0u;  // 00055BDD xor ebp, ebp
loc_00055BE0:
    c.ecx = c.ebp;  // 00055BE0 mov ecx, ebp
    c.edi = 0x1u;  // 00055BE2 mov edi, 0x01
    c.edi = c.edi << (c.ecx & 31);  // 00055BE7 shl edi, cl
    c.ecx = R32(c.esp + 0x14u);  // 00055BE9 mov ecx, [esp+0x14]
    c.esi = c.ebp;  // 00055BED mov esi, ebp
    c.eax = c.edi;  // 00055BEF mov eax, edi
    c.eax = c.eax & c.ecx;  // 00055BF1 and eax, ecx
    c.eax = 0u - c.eax;  // 00055BF3 neg eax
    c.eax = (c.eax != 0) ? 0xFFFFFFFFu : 0u;  // 00055BF5 sbb eax, eax
    c.esi = uint32_t(uint32_t(c.esi) * uint32_t(0x58u));  // 00055BF7 imul esi, esi, 0x58
    c.eax = 0u - c.eax;  // 00055BFA neg eax
    ua = c.eax; ub = c.ebx;
    W32(c.esi + 0x902454u, c.eax);  // 00055BFE mov [esi+0x902454], eax
    if (ua != ub) {  // 00055C04 jz 0x00055C1C
        c.eax = R32(c.esi + 0x90244Cu);  // 00055C06 mov eax, [esi+0x90244C]
        if (c.eax != c.ebx) {  // 00055C0E jz 0x00055C16
            Push(c, c.eax);  // 00055C10 push eax
            CallAt(c, 0x007ABF63, 0x00055C16);  // 00055C11 call 0x007ABF63
        }
        W32(c.esi + 0x90244Cu, c.ebx);  // 00055C16 mov [esi+0x90244C], ebx
    }
    c.edi = c.edi & R32(c.esp + 0x18u);  // 00055C1C and edi, [esp+0x18]
    c.edi = 0u - c.edi;  // 00055C20 neg edi
    c.edi = (c.edi != 0) ? 0xFFFFFFFFu : 0u;  // 00055C22 sbb edi, edi
    c.edi = 0u - c.edi;  // 00055C24 neg edi
    ua = c.edi;
    W32(c.esi + 0x902450u, c.edi);  // 00055C26 mov [esi+0x902450], edi
    if (ua == 0) goto loc_00055CF9;  // 00055C2C jz 0x00055CF9
    c.edi = c.ebp;  // 00055C32 mov edi, ebp
    c.edi = uint32_t(uint32_t(c.edi) * uint32_t(0x46u));  // 00055C34 imul edi, edi, 0x46
    c.eax = 0u;  // 00055C37 xor eax, eax
    c.edi = c.edi + 0x9022E8u;  // 00055C39 add edi, 0x9022E8
    c.edx = c.esp + 0x10u;  // 00055C3F lea edx, [esp+0x10]
    Push(c, c.edx);  // 00055C43 push edx
    c.ecx = 0x11u;  // 00055C44 mov ecx, 0x11
    x86_rep_stos(c, kernel::g_base, 4);  // 00055C49 rep stosd
    Push(c, c.ebx);  // 00055C4B push ebx
    Push(c, c.ebp);  // 00055C4C push ebp
    Push(c, 0x7A9F78u);  // 00055C4D push 0x7A9F78
    { int32_t d = c.df ? -2 : 2; kernel::G<uint16_t>(c.edi) = (uint16_t)c.eax; c.edi += d; }  // 00055C52 stosw
    W8(c.esp + 0x20u, uint8_t(0x3u));  // 00055C54 mov byte ptr [esp+0x20], 0x03
    W8(c.esp + 0x21u, uint8_t(0x8u));  // 00055C59 mov byte ptr [esp+0x21], 0x08
    W8(c.esp + 0x22u, uint8_t(0x8u));  // 00055C5E mov byte ptr [esp+0x22], 0x08
    W8(c.esp + 0x23u, uint8_t((c.ebx & 0xFF)));  // 00055C63 mov byte ptr [esp+0x23], bl
    CallAt(c, 0x007ABF0D, 0x00055C6C);  // 00055C67 call 0x007ABF0D
    ua = c.eax; ub = c.ebx;
    W32(c.esi + 0x90244Cu, c.eax);  // 00055C6E mov [esi+0x90244C], eax
    if (ua == ub) goto loc_00055CF9;  // 00055C74 jz 0x00055CF9
    c.ecx = c.esi + 0x902430u;  // 00055C7A lea ecx, [esi+0x902430]
    Push(c, c.ecx);  // 00055C80 push ecx
    Push(c, c.eax);  // 00055C81 push eax
    CallAt(c, 0x007ABF6F, 0x00055C87);  // 00055C82 call 0x007ABF6F
    c.eax = R32(c.esi + 0x90244Cu);  // 00055C87 mov eax, [esi+0x90244C]
    c.edi = c.ebp;  // 00055C8D mov edi, ebp
    c.edi = uint32_t(uint32_t(c.edi) * uint32_t(0x16u));  // 00055C8F imul edi, edi, 0x16
    c.edx = c.edi + 0x902290u;  // 00055C92 lea edx, [edi+0x902290]
    Push(c, c.edx);  // 00055C98 push edx
    Push(c, c.eax);  // 00055C99 push eax
    CallAt(c, 0x007AC147, 0x00055C9F);  // 00055C9A call 0x007AC147
    SetLow16(c.ecx, uint32_t(R16(c.edi + 0x902294u)));  // 00055C9F mov cx, word ptr [edi+0x902294]
    W16(c.esi + 0x902412u, uint16_t((c.ecx & 0xFFFF)));  // 00055CA6 mov word ptr [esi+0x902412], cx
    c.eax = 0u;  // 00055CAD xor eax, eax
loc_00055CB0:
    if (c.eax == 0x7u) goto loc_00055CCE;  // 00055CB3 jz 0x00055CCE
    if (c.eax == 0x6u) goto loc_00055CCE;  // 00055CB8 jz 0x00055CCE
    SetLow8(c.edx, (uint32_t(R8(c.edi + c.eax * 1 + 0x902296u)) > 0x1Eu) ? 1u : 0u);  // 00055CC2 setnbe dl
    W8(c.esi + c.eax * 1 + 0x902414u, uint8_t((c.edx & 0xFF)));  // 00055CC5 mov byte ptr [esi+eax*1+0x902414], dl
    goto loc_00055CE0;  // 00055CCC jmp 0x00055CE0
loc_00055CCE:
    SetLow8(c.ecx, (uint32_t(R8(c.edi + c.eax * 1 + 0x902296u)) > 0x80u) ? 1u : 0u);  // 00055CD6 setnbe cl
    W8(c.esi + c.eax * 1 + 0x902414u, uint8_t((c.ecx & 0xFF)));  // 00055CD9 mov byte ptr [esi+eax*1+0x902414], cl
loc_00055CE0:
    c.eax = c.eax + 1u;  // 00055CE0 inc eax
    if (int32_t(c.eax) < int32_t(0x8u)) goto loc_00055CB0;  // 00055CE4 jl 0x00055CB0
    if (c.ebp != c.ebx) goto loc_00055CF9;  // 00055CE8 jnz 0x00055CF9
    c.edx = R32(0x90244Cu);  // 00055CEA mov edx, [0x0090244C]
    Push(c, c.edx);  // 00055CF0 push edx
    CallAt(c, 0x001FA100, 0x00055CF6);  // 00055CF1 call 0x001FA100
    c.esp = c.esp + 0x4u;  // 00055CF6 add esp, 0x04
loc_00055CF9:
    c.ebp = c.ebp + 1u;  // 00055CF9 inc ebp
    if (int32_t(c.ebp) < int32_t(0x4u)) goto loc_00055BE0;  // 00055CFD jl 0x00055BE0
    c.edi = Pop(c);  // 00055D03 pop edi
    c.esi = Pop(c);  // 00055D04 pop esi
    c.ebp = Pop(c);  // 00055D05 pop ebp
    c.ebx = Pop(c);  // 00055D06 pop ebx
    c.esp = c.esp + 0xCu;  // 00055D07 add esp, 0x0C
    return Ret(c);  // 00055D0A ret
}

// IN_PadInit (00055D10)
// IN_PadInit (this: the pad system): XInput's devices started, every port's blocks cleared and the gamepads
// present opened, their capabilities, first state and feedback set, the held buttons read; the system back
void IN_PadInit(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x14u;  // 00055D10 sub esp, 0x14
    Push(c, c.ebx);  // 00055D13 push ebx
    Push(c, c.ebp);  // 00055D14 push ebp
    Push(c, c.esi);  // 00055D15 push esi
    Push(c, c.edi);  // 00055D16 push edi
    Push(c, 0x0u);  // 00055D17 push 0x00
    Push(c, 0x0u);  // 00055D19 push 0x00
    W32(c.esp + 0x28u, c.ecx);  // 00055D1B mov [esp+0x28], ecx
    CallAt(c, 0x007AC24B, 0x00055D24);  // 00055D1F call 0x007AC24B
    Push(c, 0x7A9F78u);  // 00055D24 push 0x7A9F78
    CallAt(c, 0x007AC250, 0x00055D2E);  // 00055D29 call 0x007AC250
    c.edx = 0u;  // 00055D2E xor edx, edx
    W32(c.esp + 0x1Cu, c.eax);  // 00055D30 mov [esp+0x1C], eax
    W32(c.esp + 0x18u, c.edx);  // 00055D34 mov [esp+0x18], edx
    c.esi = 0x90244Cu;  // 00055D38 mov esi, 0x90244C
    W32(c.esp + 0x14u, 0x9022E8u);  // 00055D3D mov dword ptr [esp+0x14], 0x9022E8
    c.ebp = 0x902290u;  // 00055D45 mov ebp, 0x902290
    // 00055D4A lea ebx, [ebx] (filler)
loc_00055D50:
    c.eax = 0u;  // 00055D50 xor eax, eax
    c.ecx = c.ebp;  // 00055D52 mov ecx, ebp
    W32(c.ecx, c.eax);  // 00055D54 mov [ecx], eax
    W32(c.ecx + 0x4u, c.eax);  // 00055D56 mov [ecx+0x04], eax
    W32(c.ecx + 0x8u, c.eax);  // 00055D59 mov [ecx+0x08], eax
    W32(c.ecx + 0xCu, c.eax);  // 00055D5C mov [ecx+0x0C], eax
    W32(c.ecx + 0x10u, c.eax);  // 00055D5F mov [ecx+0x10], eax
    W16(c.ecx + 0x14u, uint16_t((c.eax & 0xFFFF)));  // 00055D62 mov word ptr [ecx+0x14], ax
    c.ebx = c.esi - 0x1Cu;  // 00055D66 lea ebx, [esi-0x1C]
    c.ecx = 0x16u;  // 00055D69 mov ecx, 0x16
    c.edi = c.ebx - 0x30u;  // 00055D6E lea edi, [ebx-0x30]
    x86_rep_stos(c, kernel::g_base, 4);  // 00055D71 rep stosd
    c.edi = R32(c.esp + 0x14u);  // 00055D73 mov edi, [esp+0x14]
    c.ecx = 0x11u;  // 00055D77 mov ecx, 0x11
    x86_rep_stos(c, kernel::g_base, 4);  // 00055D7C rep stosd
    { int32_t d = c.df ? -2 : 2; kernel::G<uint16_t>(c.edi) = (uint16_t)c.eax; c.edi += d; }  // 00055D7E stosw
    c.ecx = c.edx;  // 00055D80 mov ecx, edx
    c.eax = 0x1u;  // 00055D82 mov eax, 0x01
    c.eax = c.eax << (c.ecx & 31);  // 00055D87 shl eax, cl
    c.ecx = R32(c.esp + 0x1Cu);  // 00055D89 mov ecx, [esp+0x1C]
    if ((c.ecx & c.eax) == 0) goto loc_00055E0E;  // 00055D8F jz 0x00055E0E
    c.eax = c.esp + 0x10u;  // 00055D91 lea eax, [esp+0x10]
    Push(c, c.eax);  // 00055D95 push eax
    Push(c, 0x0u);  // 00055D96 push 0x00
    Push(c, c.edx);  // 00055D98 push edx
    Push(c, 0x7A9F78u);  // 00055D99 push 0x7A9F78
    W8(c.esp + 0x20u, uint8_t(0x3u));  // 00055D9E mov byte ptr [esp+0x20], 0x03
    W8(c.esp + 0x21u, uint8_t(0x8u));  // 00055DA3 mov byte ptr [esp+0x21], 0x08
    W8(c.esp + 0x22u, uint8_t(0x8u));  // 00055DA8 mov byte ptr [esp+0x22], 0x08
    W8(c.esp + 0x23u, uint8_t(0x0u));  // 00055DAD mov byte ptr [esp+0x23], 0x00
    CallAt(c, 0x007ABF0D, 0x00055DB7);  // 00055DB2 call 0x007ABF0D
    Push(c, c.ebx);  // 00055DB7 push ebx
    Push(c, c.eax);  // 00055DB8 push eax
    W32(c.esi, c.eax);  // 00055DB9 mov [esi], eax
    CallAt(c, 0x007ABF6F, 0x00055DC0);  // 00055DBB call 0x007ABF6F
    c.ecx = R32(c.esi);  // 00055DC0 mov ecx, [esi]
    Push(c, c.ebp);  // 00055DC2 push ebp
    Push(c, c.ecx);  // 00055DC3 push ecx
    CallAt(c, 0x007AC147, 0x00055DC9);  // 00055DC4 call 0x007AC147
    c.edx = R32(c.esp + 0x14u);  // 00055DC9 mov edx, [esp+0x14]
    c.eax = R32(c.esi);  // 00055DCD mov eax, [esi]
    Push(c, c.edx);  // 00055DCF push edx
    Push(c, c.eax);  // 00055DD0 push eax
    CallAt(c, 0x007AC1BA, 0x00055DD6);  // 00055DD1 call 0x007AC1BA
    SetLow16(c.ecx, uint32_t(R16(c.ebp + 0x4u)));  // 00055DD6 mov cx, word ptr [ebp+0x04]
    W16(c.esi - 0x3Au, uint16_t((c.ecx & 0xFFFF)));  // 00055DDA mov word ptr [esi-0x3A], cx
    c.eax = 0u;  // 00055DDE xor eax, eax
loc_00055DE0:
    if (c.eax == 0x7u) goto loc_00055DF8;  // 00055DE3 jz 0x00055DF8
    if (c.eax == 0x6u) goto loc_00055DF8;  // 00055DE8 jz 0x00055DF8
    SetLow8(c.edx, (uint32_t(R8(c.eax + c.ebp * 1 + 0x6u)) > 0x1Eu) ? 1u : 0u);  // 00055DEF setnbe dl
    W8(c.esi + c.eax * 1 - 0x38u, uint8_t((c.edx & 0xFF)));  // 00055DF2 mov byte ptr [esi+eax*1-0x38], dl
    goto loc_00055E04;  // 00055DF6 jmp 0x00055E04
loc_00055DF8:
    SetLow8(c.ecx, (uint32_t(R8(c.eax + c.ebp * 1 + 0x6u)) > 0x80u) ? 1u : 0u);  // 00055DFD setnbe cl
    W8(c.esi + c.eax * 1 - 0x38u, uint8_t((c.ecx & 0xFF)));  // 00055E00 mov byte ptr [esi+eax*1-0x38], cl
loc_00055E04:
    c.eax = c.eax + 1u;  // 00055E04 inc eax
    if (int32_t(c.eax) < int32_t(0x8u)) goto loc_00055DE0;  // 00055E08 jl 0x00055DE0
    c.edx = R32(c.esp + 0x18u);  // 00055E0A mov edx, [esp+0x18]
loc_00055E0E:
    c.eax = R32(c.esp + 0x14u);  // 00055E0E mov eax, [esp+0x14]
    c.eax = c.eax + 0x46u;  // 00055E12 add eax, 0x46
    c.edx = c.edx + 1u;  // 00055E15 inc edx
    c.ebp = c.ebp + 0x16u;  // 00055E16 add ebp, 0x16
    c.esi = c.esi + 0x58u;  // 00055E19 add esi, 0x58
    ua = c.eax; ub = 0x902400u;
    W32(c.esp + 0x18u, c.edx);  // 00055E21 mov [esp+0x18], edx
    W32(c.esp + 0x14u, c.eax);  // 00055E25 mov [esp+0x14], eax
    if (int32_t(ua) < int32_t(ub)) goto loc_00055D50;  // 00055E29 jl 0x00055D50
    c.eax = R32(c.esp + 0x20u);  // 00055E2F mov eax, [esp+0x20]
    c.edi = Pop(c);  // 00055E33 pop edi
    c.esi = Pop(c);  // 00055E34 pop esi
    c.ebp = Pop(c);  // 00055E35 pop ebp
    c.ebx = Pop(c);  // 00055E36 pop ebx
    c.esp = c.esp + 0x14u;  // 00055E37 add esp, 0x14
    return Ret(c);  // 00055E3A ret
}

// IN_PadCreate (00055E40)
// IN_PadCreate: the pad system made (0x18 bytes from 0x00042c10) and started on first use
void IN_PadCreate(X86Context& c) {
    c.eax = R32(0x902564u);  // 00055E40 mov eax, [0x00902564]
    if (c.eax == 0) {  // 00055E47 jnz 0x00055E6B
        Push(c, 0x18u);  // 00055E49 push 0x18
        CallAt(c, 0x00042C10, 0x00055E50);  // 00055E4B call 0x00042C10
        c.esp = c.esp + 0x4u;  // 00055E50 add esp, 0x04
        if (c.eax != 0) {  // 00055E55 jz 0x00055E64
            c.ecx = c.eax;  // 00055E57 mov ecx, eax
            CallAt(c, 0x00055D10, 0x00055E5E);  // 00055E59 call 0x00055D10
            W32(0x902564u, c.eax);  // 00055E5E mov [0x00902564], eax
            return Ret(c);  // 00055E63 ret
        }
        c.eax = 0u;  // 00055E64 xor eax, eax
        W32(0x902564u, c.eax);  // 00055E66 mov [0x00902564], eax
    }
    return Ret(c);  // 00055E6B ret
}

// Func_00056570 (00056570)
// IN_PadReturnFalse, stdcall (pad, button): al cleared
void Func_00056570(X86Context& c) {
    SetLow8(c.eax, 0u);  // 00056570 xor al, al
    return Ret(c, 0x8);  // 00056572 ret 0x08
}

// IN_PadStopAllRumble (00056AE0)
// IN_PadStopAllRumble: every port's feedback not pending is cleared and sent (stopping its motors)
void IN_PadStopAllRumble(X86Context& c) {
    Push(c, c.ebx);  // 00056AE0 push ebx
    Push(c, c.esi);  // 00056AE1 push esi
    Push(c, c.edi);  // 00056AE2 push edi
    c.ebx = 0x90244Cu;  // 00056AE3 mov ebx, 0x90244C
    c.esi = 0x9022E8u;  // 00056AE8 mov esi, 0x9022E8
    // 00056AED lea ecx, [ecx] (filler)
loc_00056AF0:
    if (R32(c.esi) != 0x0u) goto loc_00056B0F;  // 00056AF3 jnz 0x00056B0F
    c.eax = 0u;  // 00056AF5 xor eax, eax
    c.ecx = 0x11u;  // 00056AF7 mov ecx, 0x11
    c.edi = c.esi;  // 00056AFC mov edi, esi
    x86_rep_stos(c, kernel::g_base, 4);  // 00056AFE rep stosd
    { int32_t d = c.df ? -2 : 2; kernel::G<uint16_t>(c.edi) = (uint16_t)c.eax; c.edi += d; }  // 00056B00 stosw
    c.eax = R32(c.ebx);  // 00056B02 mov eax, [ebx]
    if (c.eax == 0) goto loc_00056B0F;  // 00056B06 jz 0x00056B0F
    Push(c, c.esi);  // 00056B08 push esi
    Push(c, c.eax);  // 00056B09 push eax
    CallAt(c, 0x007AC1BA, 0x00056B0F);  // 00056B0A call 0x007AC1BA
loc_00056B0F:
    c.esi = c.esi + 0x46u;  // 00056B0F add esi, 0x46
    c.ebx = c.ebx + 0x58u;  // 00056B12 add ebx, 0x58
    if (int32_t(c.esi) < int32_t(0x902400u)) goto loc_00056AF0;  // 00056B1B jl 0x00056AF0
    c.edi = Pop(c);  // 00056B1D pop edi
    c.esi = Pop(c);  // 00056B1E pop esi
    c.ebx = Pop(c);  // 00056B1F pop ebx
    return Ret(c);  // 00056B20 ret
}

// CL_StopAllRumble (00298D30)
// CL_StopAllRumble (the client's rumble state in eax): both motors of the active pad (0x008dcf18, unless -1) set to
// 0, and each of the two rumble lists (+8 and +0x18, a head and its end sentinel) freed through 0x000248f0; its
// last argument is the caller's ecx with the low byte cleared (a stack word the game's code writes only a byte of)
void CL_StopAllRumble(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ecx);  // 00298D30 push ecx
    Push(c, c.ebx);  // 00298D31 push ebx
    Push(c, c.ebp);  // 00298D32 push ebp
    Push(c, c.esi);  // 00298D33 push esi
    Push(c, c.edi);  // 00298D34 push edi
    c.edi = c.eax;  // 00298D35 mov edi, eax
    c.esi = 0u;  // 00298D37 xor esi, esi
    c.ebx = 0u;  // 00298D39 xor ebx, ebx
    c.edi = c.edi + 0x8u;  // 00298D3B add edi, 0x08
    // 00298D3E mov edi, edi (filler)
loc_00298D40:
    c.eax = R32(0x8DCF18u);  // 00298D40 mov eax, [0x008DCF18]
    if (c.eax != 0xFFFFFFFFu) {  // 00298D48 jz 0x00298D5A
        Push(c, 0x0u);  // 00298D4A push 0x00
        Push(c, c.esi);  // 00298D4C push esi
        Push(c, c.eax);  // 00298D4D push eax
        CallAt(c, 0x00055E40, 0x00298D53);  // 00298D4E call 0x00055E40
        c.ecx = c.eax;  // 00298D53 mov ecx, eax
        CallAt(c, 0x00056A30, 0x00298D5A);  // 00298D55 call 0x00056A30
    }
    c.eax = R32(c.edi);  // 00298D5A mov eax, [edi]
    ua = c.eax;
    W8(c.esp + 0x10u, uint8_t(0x0u));  // 00298D5E mov byte ptr [esp+0x10], 0x00
    c.edx = c.edi + 0x4u;  // 00298D63 lea edx, [edi+0x04]
    if (ua != 0) {  // 00298D66 jz 0x00298D6C
        c.ecx = R32(c.eax);  // 00298D68 mov ecx, [eax]
        goto loc_00298D6E;  // 00298D6A jmp 0x00298D6E
    }
    c.ecx = 0u;  // 00298D6C xor ecx, ecx
loc_00298D6E:
    if (c.eax == c.edx) {  // 00298D70 jnz 0x00298D76
        c.ecx = 0u;  // 00298D72 xor ecx, ecx
        c.eax = 0u;  // 00298D74 xor eax, eax
    }
    c.ebp = R32(c.esp + 0x10u);  // 00298D76 mov ebp, [esp+0x10]
    Push(c, c.ebp);  // 00298D7A push ebp
    Push(c, c.ebx);  // 00298D7B push ebx
    Push(c, c.edx);  // 00298D7C push edx
    Push(c, c.ecx);  // 00298D7D push ecx
    Push(c, c.eax);  // 00298D7E push eax
    CallAt(c, 0x000248F0, 0x00298D84);  // 00298D7F call 0x000248F0
    c.esp = c.esp + 0x14u;  // 00298D84 add esp, 0x14
    c.esi = c.esi + 1u;  // 00298D87 inc esi
    c.edi = c.edi + 0x10u;  // 00298D88 add edi, 0x10
    if (int32_t(c.esi) < int32_t(0x2u)) goto loc_00298D40;  // 00298D8E jl 0x00298D40
    c.edi = Pop(c);  // 00298D90 pop edi
    c.esi = Pop(c);  // 00298D91 pop esi
    c.ebp = Pop(c);  // 00298D92 pop ebp
    c.ebx = Pop(c);  // 00298D93 pop ebx
    c.ecx = Pop(c);  // 00298D94 pop ecx
    return Ret(c);  // 00298D95 ret
}

// Key_Unbindall_f (002C1D60)
// every key's binding cleared; eax the last binding word seen
void Key_Unbindall_f(X86Context& c) {
    Push(c, c.ebx);  // 002C1D60 push ebx
    Push(c, c.esi);  // 002C1D61 push esi
    c.esi = 0u;  // 002C1D62 xor esi, esi
loc_002C1D64:
    c.eax = R32(c.esi + 0x93425Cu);  // 002C1D64 mov eax, [esi+0x93425C]
    if (c.eax == 0) goto loc_002C1D93;  // 002C1D6C jz 0x002C1D93
    if (c.esi == 0xFFFFFFF8u) goto loc_002C1D93;  // 002C1D71 jz 0x002C1D93
    Push(c, c.eax);  // 002C1D73 push eax
    CallAt(c, 0x000428D0, 0x002C1D79);  // 002C1D74 call 0x000428D0
    c.esp = c.esp + 0x4u;  // 002C1D79 add esp, 0x04
    c.ebx = 0x82DFEBu;  // 002C1D7C mov ebx, 0x82DFEB
    CallAt(c, 0x00299C80, 0x002C1D86);  // 002C1D81 call 0x00299C80
    W32(c.esi + 0x93425Cu, c.eax);  // 002C1D86 mov [esi+0x93425C], eax
    W32(0x9403ECu, R32(0x9403ECu) | 0x1u);  // 002C1D8C or dword ptr [0x009403EC], 0x01
loc_002C1D93:
    c.esi = c.esi + 0x8u;  // 002C1D93 add esi, 0x08
    if (int32_t(c.esi) < int32_t(0x800u)) goto loc_002C1D64;  // 002C1D9C jl 0x002C1D64
    c.esi = Pop(c);  // 002C1D9E pop esi
    c.ebx = Pop(c);  // 002C1D9F pop ebx
    return Ret(c);  // 002C1DA0 ret
}

// CL_CreateCmd (002C7A90)
// the user command made for this frame into `out` (ebx): the view angles moved (CL_AdjustAngles), and unless the
// client is paused (0x934a5c cvar), the buttons (0x2abc30), the key moves (0x2b3f40), the analog moves (0x2b39e0) and
// the joystick moves (0x2b3e60) gathered, the view pitch and yaw compensations (cvars at 0x92f54c and 0x93ef60) added
// to the view (0x961798, 0x96179c) and the cvars set back to "0", and the pitch kept within 90 degrees of its value at
// the start; then the command finished (0x2abb30, edx). The calls pass their registers on as the code does; eax `out`
void CL_CreateCmd(X86Context& c) {
    c.esp = c.esp - 0x38u;  // 002C7A90 sub esp, 0x38
    LoadSS(c, 0, R32(0x961798u));  // 002C7A93 movss xmm0, dword ptr [0x00961798]
    Push(c, c.esi);  // 002C7A9B push esi
    Push(c, c.edi);  // 002C7A9C push edi
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 002C7A9D movss [esp+0x08], xmm0
    CallAt(c, 0x002B4170, 0x002C7AA8);  // 002C7AA3 call 0x002B4170
    c.eax = 0u;  // 002C7AA8 xor eax, eax
    c.ecx = 0xBu;  // 002C7AAA mov ecx, 0x0B
    c.edi = c.esp + 0x14u;  // 002C7AAF lea edi, [esp+0x14]
    x86_rep_stos(c, kernel::g_base, 4);  // 002C7AB3 rep stosd
    c.eax = R32(0x934A5Cu);  // 002C7AB5 mov eax, [0x00934A5C]
    c.ecx = R32(c.eax + 0x20u);  // 002C7ABA mov ecx, [eax+0x20]
    if (c.ecx != 0) goto loc_002C7BA0;  // 002C7ABF jnz 0x002C7BA0
    c.eax = c.esp + 0x14u;  // 002C7AC5 lea eax, [esp+0x14]
    CallAt(c, 0x002ABC30, 0x002C7ACE);  // 002C7AC9 call 0x002ABC30
    c.esi = c.eax;  // 002C7ACE mov esi, eax
    CallAt(c, 0x002B3F40, 0x002C7AD5);  // 002C7AD0 call 0x002B3F40
    c.edi = c.esi;  // 002C7AD5 mov edi, esi
    CallAt(c, 0x002B39E0, 0x002C7ADC);  // 002C7AD7 call 0x002B39E0
    c.ecx = c.esi;  // 002C7ADC mov ecx, esi
    CallAt(c, 0x002B3E60, 0x002C7AE3);  // 002C7ADE call 0x002B3E60
    c.ecx = R32(0x92F54Cu);  // 002C7AE3 mov ecx, [0x0092F54C]
    LoadSS(c, 0, R32(c.ecx + 0x1Cu));  // 002C7AE9 movss xmm0, dword ptr [ecx+0x1C]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 002C7AF5 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 002C7AF9 jnp 0x002C7B24
        LoadSS(c, 0, R32(0x961798u));  // 002C7AFB movss xmm0, dword ptr [0x00961798]
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.ecx + 0x1Cu));  // 002C7B03 addss xmm0, [ecx+0x1C]
        Push(c, 0x1u);  // 002C7B08 push 0x01
        Push(c, 0x82E098u);  // 002C7B0A push 0x82E098
        Push(c, 0x835158u);  // 002C7B0F push 0x835158
        W32(0x961798u, c.xmm[0].u[0]);  // 002C7B14 movss [0x00961798], xmm0
        CallAt(c, 0x0029C030, 0x002C7B21);  // 002C7B1C call 0x0029C030
        c.esp = c.esp + 0xCu;  // 002C7B21 add esp, 0x0C
    }
    c.ecx = R32(0x93EF60u);  // 002C7B24 mov ecx, [0x0093EF60]
    LoadSS(c, 0, R32(c.ecx + 0x1Cu));  // 002C7B2A movss xmm0, dword ptr [ecx+0x1C]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 002C7B36 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 002C7B3A jnp 0x002C7B60
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x96179Cu));  // 002C7B3C addss xmm0, [0x0096179C]
        Push(c, 0x1u);  // 002C7B44 push 0x01
        Push(c, 0x82E098u);  // 002C7B46 push 0x82E098
        Push(c, 0x835140u);  // 002C7B4B push 0x835140
        W32(0x96179Cu, c.xmm[0].u[0]);  // 002C7B50 movss [0x0096179C], xmm0
        CallAt(c, 0x0029C030, 0x002C7B5D);  // 002C7B58 call 0x0029C030
        c.esp = c.esp + 0xCu;  // 002C7B5D add esp, 0x0C
    }
    LoadSS(c, 2, R32(0x961798u));  // 002C7B60 movss xmm2, dword ptr [0x00961798]
    LoadSS(c, 0, R32(c.esp + 0x8u));  // 002C7B68 movss xmm0, dword ptr [esp+0x08]
    LoadSS(c, 1, R32(0x83EB64u));  // 002C7B6E movss xmm1, dword ptr [0x0083EB64]
    c.xmm[3] = c.xmm[2];  // 002C7B76 movaps xmm3, xmm2
    c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[0].f[0];  // 002C7B79 subss xmm3, xmm0
    if (c.xmm[3].f[0] > c.xmm[1].f[0]) {  // 002C7B80 jbe 0x002C7B88
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002C7B82 addss xmm0, xmm1
        goto loc_002C7B98;  // 002C7B86 jmp 0x002C7B98
    }
    c.xmm[3] = c.xmm[0];  // 002C7B88 movaps xmm3, xmm0
    c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[2].f[0];  // 002C7B8B subss xmm3, xmm2
    if (!(c.xmm[3].f[0] > c.xmm[1].f[0])) goto loc_002C7BA0;  // 002C7B92 jbe 0x002C7BA0
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 002C7B94 subss xmm0, xmm1
loc_002C7B98:
    W32(0x961798u, c.xmm[0].u[0]);  // 002C7B98 movss [0x00961798], xmm0
loc_002C7BA0:
    c.edx = c.esp + 0x14u;  // 002C7BA0 lea edx, [esp+0x14]
    CallAt(c, 0x002ABB30, 0x002C7BA9);  // 002C7BA4 call 0x002ABB30
    c.ecx = 0xBu;  // 002C7BA9 mov ecx, 0x0B
    c.esi = c.edx;  // 002C7BAE mov esi, edx
    c.edi = c.ebx;  // 002C7BB0 mov edi, ebx
    x86_rep_movs(c, kernel::g_base, 4);  // 002C7BB2 rep movsd
    c.edi = Pop(c);  // 002C7BB4 pop edi
    c.eax = c.ebx;  // 002C7BB5 mov eax, ebx
    c.esi = Pop(c);  // 002C7BB7 pop esi
    c.esp = c.esp + 0x38u;  // 002C7BB8 add esp, 0x38
    return Ret(c);  // 002C7BBB ret
}

// CL_DecAnimWeight_f (002CCF40)
// CL_DecAnimWeight_f: the anim weight cvar (0x00929b0c) lowered by a frame's step, not below 0 (a timescale of 0
// counts as 1)
void CL_DecAnimWeight_f(X86Context& c) {
    float fa = 0, fb = 0;
    Push(c, c.ecx);  // 002CCF40 push ecx
    c.eax = R32(0x929B0Cu);  // 002CCF41 mov eax, [0x00929B0C]
    c.ecx = R32(0x93FCE4u);  // 002CCF46 mov ecx, [0x0093FCE4]
    LoadSS(c, 1, R32(c.ecx + 0x1Cu));  // 002CCF4C movss xmm1, dword ptr [ecx+0x1C]
    c.xmm[2] = X86Xmm{};  // 002CCF51 xorps xmm2, xmm2
    LoadSS(c, 0, R32(c.eax + 0x1Cu));  // 002CCF54 movss xmm0, dword ptr [eax+0x1C]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[2].f[0]));  // 002CCF5C lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 002CCF60 jnp 0x002CCF64
        goto loc_002CCF6C;  // 002CCF62 jmp 0x002CCF6C
    }
    LoadSS(c, 1, R32(0x83EB20u));  // 002CCF64 movss xmm1, dword ptr [0x0083EB20]
loc_002CCF6C:
    c.xmm[3].f[0] = float(int32_t(R32(0x92BE90u)));  // 002CCF6C cvtsi2ss xmm3, [0x0092BE90]
    c.xmm[3].f[0] = c.xmm[3].f[0] / c.xmm[1].f[0];  // 002CCF74 divss xmm3, xmm1
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], F(0x83EC1Cu));  // 002CCF78 mulss xmm3, [0x0083EC1C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[3].f[0];  // 002CCF80 subss xmm0, xmm3
    fa = c.xmm[2].f[0]; fb = c.xmm[0].f[0];
    W32(c.esp, c.xmm[0].u[0]);  // 002CCF87 movss [esp], xmm0
    if (fa > fb) {  // 002CCF8C jbe 0x002CCF93
        W32(c.esp, c.xmm[2].u[0]);  // 002CCF8E movss [esp], xmm2
    }
    c.ecx = R32(c.esp);  // 002CCF93 mov ecx, [esp]
    Push(c, c.ecx);  // 002CCF96 push ecx
    Push(c, 0x83441Cu);  // 002CCF97 push 0x83441C
    CallAt(c, 0x0029FDD0, 0x002CCFA1);  // 002CCF9C call 0x0029FDD0
    c.esp = c.esp + 0xCu;  // 002CCFA1 add esp, 0x0C
    return Ret(c);  // 002CCFA4 ret
}

// CL_IncAnimWeight_f (002CCFB0)
// CL_IncAnimWeight_f: the anim weight cvar raised by a frame's step, not above 1 (a timescale equal to
// [0x0083eafc] counts as 1)
void CL_IncAnimWeight_f(X86Context& c) {
    float fa = 0, fb = 0;
    Push(c, c.ecx);  // 002CCFB0 push ecx
    c.eax = R32(0x929B0Cu);  // 002CCFB1 mov eax, [0x00929B0C]
    c.ecx = R32(0x93FCE4u);  // 002CCFB6 mov ecx, [0x0093FCE4]
    LoadSS(c, 0, R32(c.ecx + 0x1Cu));  // 002CCFBC movss xmm0, dword ptr [ecx+0x1C]
    fa = c.xmm[0].f[0]; fb = F(0x83EAFCu);
    LoadSS(c, 3, R32(c.eax + 0x1Cu));  // 002CCFC8 movss xmm3, dword ptr [eax+0x1C]
    LoadSS(c, 2, R32(0x83EB20u));  // 002CCFCD movss xmm2, dword ptr [0x0083EB20]
    SetHigh8(c.eax, LahfOf(fa, fb));  // 002CCFD5 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 002CCFD9 jnp 0x002CCFE0
        c.xmm[1] = c.xmm[0];  // 002CCFDB movaps xmm1, xmm0
        goto loc_002CCFE3;  // 002CCFDE jmp 0x002CCFE3
    }
    c.xmm[1] = c.xmm[2];  // 002CCFE0 movaps xmm1, xmm2
loc_002CCFE3:
    c.xmm[0].f[0] = float(int32_t(R32(0x92BE90u)));  // 002CCFE3 cvtsi2ss xmm0, [0x0092BE90]
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[1].f[0];  // 002CCFEB divss xmm0, xmm1
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EC1Cu));  // 002CCFEF mulss xmm0, [0x0083EC1C]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 002CCFF7 addss xmm0, xmm3
    fa = c.xmm[0].f[0]; fb = c.xmm[2].f[0];
    W32(c.esp, c.xmm[0].u[0]);  // 002CCFFE movss [esp], xmm0
    if (fa > fb) {  // 002CD003 jbe 0x002CD00A
        W32(c.esp, c.xmm[2].u[0]);  // 002CD005 movss [esp], xmm2
    }
    c.ecx = R32(c.esp);  // 002CD00A mov ecx, [esp]
    Push(c, c.ecx);  // 002CD00D push ecx
    Push(c, 0x83441Cu);  // 002CD00E push 0x83441C
    CallAt(c, 0x0029FDD0, 0x002CD018);  // 002CD013 call 0x0029FDD0
    c.esp = c.esp + 0xCu;  // 002CD018 add esp, 0x0C
    return Ret(c);  // 002CD01B ret
}

// CL_ClearState (002CD020): Q3's CL_ClearState: every sound and channel stopped, every set config string emptied, cl
// and clc cleared
void CL_ClearState(X86Context& c) {
    Push(c, c.ecx);  // 002CD020 push ecx
    Push(c, c.ebx);  // 002CD021 push ebx
    c.ebx = R32(0x95F4C4u);  // 002CD022 mov ebx, [0x0095F4C4]
    Push(c, c.esi);  // 002CD028 push esi
    Push(c, c.edi);  // 002CD029 push edi
    CallAt(c, 0x002C8D60, 0x002CD02F);  // 002CD02A call 0x002C8D60
    c.eax = R32(0x95F4C4u);  // 002CD02F mov eax, [0x0095F4C4]
    Push(c, c.eax);  // 002CD034 push eax
    CallAt(c, 0x002C8C20, 0x002CD03A);  // 002CD035 call 0x002C8C20
    c.esi = 0x9606B8u;  // 002CD03A mov esi, 0x9606B8
loc_002CD040:
    if (R32(c.esi) != 0x0u) {  // 002CD043 jz 0x002CD061
        Push(c, 0x0u);  // 002CD045 push 0x00
        c.ecx = c.esp + 0x10u;  // 002CD047 lea ecx, [esp+0x10]
        CallAt(c, 0x0011D5D0, 0x002CD050);  // 002CD04B call 0x0011D5D0
        Push(c, c.eax);  // 002CD050 push eax
        c.ecx = c.esi;  // 002CD051 mov ecx, esi
        CallAt(c, 0x0011D600, 0x002CD058);  // 002CD053 call 0x0011D600
        c.ecx = c.esp + 0xCu;  // 002CD058 lea ecx, [esp+0x0C]
        CallAt(c, 0x0011D640, 0x002CD061);  // 002CD05C call 0x0011D640
    }
    c.esi = c.esi + 0x4u;  // 002CD061 add esi, 0x04
    if (int32_t(c.esi) < int32_t(0x9616B8u)) goto loc_002CD040;  // 002CD06A jl 0x002CD040
    c.eax = 0u;  // 002CD06C xor eax, eax
    c.ecx = 0x9B0u;  // 002CD06E mov ecx, 0x9B0
    c.edi = 0x960160u;  // 002CD073 mov edi, 0x960160
    x86_rep_stos(c, kernel::g_base, 4);  // 002CD078 rep stosd
    c.ecx = 0x1212u;  // 002CD07A mov ecx, 0x1212
    c.edi = 0x92F5F0u;  // 002CD07F mov edi, 0x92F5F0
    x86_rep_stos(c, kernel::g_base, 4);  // 002CD084 rep stosd
    c.edi = Pop(c);  // 002CD086 pop edi
    c.esi = Pop(c);  // 002CD087 pop esi
    c.ebx = Pop(c);  // 002CD088 pop ebx
    c.ecx = Pop(c);  // 002CD089 pop ecx
    return Ret(c);  // 002CD08A ret
}

// CL_CharEventFiltered (002CD090)
// CL_CharEventFiltered (the character in eax): the console key's characters (` and ~) dropped; others go to the
// console field (0x92e830, CL_CharEvent with the character in ebx) while the console is open (0x92bdf4 bit 0) or
// no front end is up (0x92bdf0); eax the call's, else as the tests leave it
void CL_CharEventFiltered(X86Context& c) {
    Push(c, c.ebx);  // 002CD090 push ebx
    c.ebx = c.eax;  // 002CD091 mov ebx, eax
    if (c.ebx == 0x60u) goto loc_002CD0B9;  // 002CD096 jz 0x002CD0B9
    if (c.ebx == 0x7Eu) goto loc_002CD0B9;  // 002CD09B jz 0x002CD0B9
    if ((uint32_t(R8(0x92BDF4u)) & 0x1u) == 0) {  // 002CD0A4 jnz 0x002CD0AF
        c.eax = R32(0x92BDF0u);  // 002CD0A6 mov eax, [0x0092BDF0]
        if (c.eax != 0) goto loc_002CD0B9;  // 002CD0AD jnz 0x002CD0B9
    }
    c.eax = 0x92E830u;  // 002CD0AF mov eax, 0x92E830
    CallAt(c, 0x002C77D0, 0x002CD0B9);  // 002CD0B4 call 0x002C77D0
loc_002CD0B9:
    c.ebx = Pop(c);  // 002CD0B9 pop ebx
    return Ret(c);  // 002CD0BA ret
}

// CL_CreateNewCommands (002CD450)
// the frame's user command made while connected (0x92bdf0 state 2): the frame time (0x947710 less the last 0x92e94c,
// at most 100) kept in 0x92f130, the command counter (0x9622ac) moved on and the command (CL_CreateCmd) stored in
// its slot of the 64 (0x9617ac, 0x2c bytes)
void CL_CreateNewCommands(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(0x92BDF0u);  // 002CD450 mov eax, [0x0092BDF0]
    c.esp = c.esp - 0x58u;  // 002CD455 sub esp, 0x58
    if (c.eax == 0x2u) {  // 002CD45B jnz 0x002CD4CB
        c.ecx = R32(0x947710u);  // 002CD45D mov ecx, [0x00947710]
        Push(c, c.ebx);  // 002CD463 push ebx
        Push(c, c.ebp);  // 002CD464 push ebp
        Push(c, c.esi);  // 002CD465 push esi
        c.esi = R32(0x92E94Cu);  // 002CD466 mov esi, [0x0092E94C]
        c.eax = c.ecx;  // 002CD46C mov eax, ecx
        c.eax = c.eax - c.esi;  // 002CD46E sub eax, esi
        ua = c.eax; ub = 0x64u;
        Push(c, c.edi);  // 002CD473 push edi
        W32(0x92F130u, c.eax);  // 002CD474 mov [0x0092F130], eax
        if (ua > ub) {  // 002CD479 jbe 0x002CD485
            W32(0x92F130u, 0x64u);  // 002CD47B mov dword ptr [0x0092F130], 0x64
        }
        c.eax = R32(0x9622ACu);  // 002CD485 mov eax, [0x009622AC]
        c.eax = c.eax + 1u;  // 002CD48A inc eax
        W32(0x9622ACu, c.eax);  // 002CD48B mov [0x009622AC], eax
        c.eax = c.eax & 0x3Fu;  // 002CD490 and eax, 0x3F
        c.ebx = c.esp + 0x3Cu;  // 002CD493 lea ebx, [esp+0x3C]
        W32(0x92E94Cu, c.ecx);  // 002CD497 mov [0x0092E94C], ecx
        c.ebp = c.eax;  // 002CD49D mov ebp, eax
        CallAt(c, 0x002C7A90, 0x002CD4A4);  // 002CD49F call 0x002C7A90
        c.ecx = 0xBu;  // 002CD4A4 mov ecx, 0x0B
        c.esi = c.eax;  // 002CD4A9 mov esi, eax
        c.edi = c.esp + 0x10u;  // 002CD4AB lea edi, [esp+0x10]
        x86_rep_movs(c, kernel::g_base, 4);  // 002CD4AF rep movsd
        c.edi = c.ebp;  // 002CD4B1 mov edi, ebp
        c.edi = uint32_t(uint32_t(c.edi) * uint32_t(0x2Cu));  // 002CD4B3 imul edi, edi, 0x2C
        c.edi = c.edi + 0x9617ACu;  // 002CD4B6 add edi, 0x9617AC
        c.ecx = 0xBu;  // 002CD4BC mov ecx, 0x0B
        c.esi = c.esp + 0x10u;  // 002CD4C1 lea esi, [esp+0x10]
        x86_rep_movs(c, kernel::g_base, 4);  // 002CD4C5 rep movsd
        c.edi = Pop(c);  // 002CD4C7 pop edi
        c.esi = Pop(c);  // 002CD4C8 pop esi
        c.ebp = Pop(c);  // 002CD4C9 pop ebp
        c.ebx = Pop(c);  // 002CD4CA pop ebx
    }
    c.esp = c.esp + 0x58u;  // 002CD4CB add esp, 0x58
    return Ret(c);  // 002CD4CE ret
}

// SCR_UpdateLoadingDots (0033AC10)
// SCR_UpdateLoadingDots: the loading screen (esi): every 11th call (+0x40 counts) the next of its three dots (+0x3c,
// pictures +0x44..+0x4c) is shown (+0x7c with 1.0) and the others hidden (+0x7c with 0); then, in front end state 5
// (+0xc), the screen is redrawn (the game's jmp to SCR_UpdateScreen). eax, ecx and edx as the game leaves them
void SCR_UpdateLoadingDots(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.esi + 0x40u);  // 0033AC10 mov ecx, [esi+0x40]
    c.ecx = c.ecx + 1u;  // 0033AC13 inc ecx
    c.eax = c.ecx;  // 0033AC14 mov eax, ecx
    ua = c.eax; ub = 0xAu;
    W32(c.esi + 0x40u, c.ecx);  // 0033AC19 mov [esi+0x40], ecx
    if (int32_t(ua) > int32_t(ub)) {  // 0033AC1C jle 0x0033AC69
        c.ecx = R32(c.esi + 0x3Cu);  // 0033AC1E mov ecx, [esi+0x3C]
        c.ecx = c.ecx + 1u;  // 0033AC21 inc ecx
        c.eax = c.ecx;  // 0033AC22 mov eax, ecx
        ua = c.eax; ub = 0x2u;
        W32(c.esi + 0x40u, 0x0u);  // 0033AC27 mov dword ptr [esi+0x40], 0x00
        W32(c.esi + 0x3Cu, c.ecx);  // 0033AC2E mov [esi+0x3C], ecx
        if (int32_t(ua) > int32_t(ub)) {  // 0033AC31 jle 0x0033AC3A
            W32(c.esi + 0x3Cu, 0x0u);  // 0033AC33 mov dword ptr [esi+0x3C], 0x00
        }
        c.ecx = R32(c.esi + 0x44u);  // 0033AC3A mov ecx, [esi+0x44]
        c.eax = R32(c.ecx);  // 0033AC3D mov eax, [ecx]
        Push(c, 0x0u);  // 0033AC3F push 0x00
        CallAt(c, R32(c.eax + 0x7Cu), 0x0033AC44);  // 0033AC41 call [eax+0x7C]
        c.ecx = R32(c.esi + 0x48u);  // 0033AC44 mov ecx, [esi+0x48]
        c.edx = R32(c.ecx);  // 0033AC47 mov edx, [ecx]
        Push(c, 0x0u);  // 0033AC49 push 0x00
        CallAt(c, R32(c.edx + 0x7Cu), 0x0033AC4E);  // 0033AC4B call [edx+0x7C]
        c.ecx = R32(c.esi + 0x4Cu);  // 0033AC4E mov ecx, [esi+0x4C]
        c.eax = R32(c.ecx);  // 0033AC51 mov eax, [ecx]
        Push(c, 0x0u);  // 0033AC53 push 0x00
        CallAt(c, R32(c.eax + 0x7Cu), 0x0033AC58);  // 0033AC55 call [eax+0x7C]
        c.ecx = R32(c.esi + 0x3Cu);  // 0033AC58 mov ecx, [esi+0x3C]
        c.ecx = R32(c.esi + c.ecx * 4 + 0x44u);  // 0033AC5B mov ecx, [esi+ecx*4+0x44]
        c.edx = R32(c.ecx);  // 0033AC5F mov edx, [ecx]
        Push(c, 0x3F800000u);  // 0033AC61 push 0x3F800000
        CallAt(c, R32(c.edx + 0x7Cu), 0x0033AC69);  // 0033AC66 call [edx+0x7C]
    }
    c.eax = R32(0x95F8FCu);  // 0033AC69 mov eax, [0x0095F8FC]
    if (R32(c.eax + 0xCu) == 0x5u) {  // 0033AC72 jnz 0x0033AC79
        return Jump(c, 0x002F1E60);  // 0033AC74 jmp 0x002F1E60
    }
    return Ret(c);  // 0033AC79 ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(00011B80) { decomp::exact::IN_PadConsumeAllPressed(ctx); }
DECOMP_FUNC(00055BC0) { decomp::exact::IN_PadCheckDeviceChanges(ctx); }
DECOMP_FUNC(00055D10) { decomp::exact::IN_PadInit(ctx); }
DECOMP_FUNC(00055E40) { decomp::exact::IN_PadCreate(ctx); }
DECOMP_FUNC(00056570) { decomp::exact::Func_00056570(ctx); }
DECOMP_FUNC(00056AE0) { decomp::exact::IN_PadStopAllRumble(ctx); }
DECOMP_FUNC(00298D30) { decomp::exact::CL_StopAllRumble(ctx); }
DECOMP_FUNC(002C1D60) { decomp::exact::Key_Unbindall_f(ctx); }
DECOMP_FUNC(002C7A90) { decomp::exact::CL_CreateCmd(ctx); }
DECOMP_FUNC(002CCF40) { decomp::exact::CL_DecAnimWeight_f(ctx); }
DECOMP_FUNC(002CCFB0) { decomp::exact::CL_IncAnimWeight_f(ctx); }
DECOMP_FUNC(002CD020) { decomp::exact::CL_ClearState(ctx); }
DECOMP_FUNC(002CD090) { decomp::exact::CL_CharEventFiltered(ctx); }
DECOMP_FUNC(002CD450) { decomp::exact::CL_CreateNewCommands(ctx); }
DECOMP_FUNC(0033AC10) { decomp::exact::SCR_UpdateLoadingDots(ctx); }
