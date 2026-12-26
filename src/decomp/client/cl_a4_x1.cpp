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

// Key_TranslateButtonName (00292EE0)
// a button's display name (eax): "t:" names copied without the prefix into `out` (ecx, "%s") and `out` returned;
// otherwise the name's entry in the 19 button names (0x8d5a98: name, value) or 0
void Key_TranslateButtonName(X86Context& c) {
    Push(c, c.esi);  // 00292EE0 push esi
    Push(c, c.edi);  // 00292EE1 push edi
    Push(c, 0x2u);  // 00292EE2 push 0x02
    c.edi = c.eax;  // 00292EE4 mov edi, eax
    Push(c, 0x8377B0u);  // 00292EE6 push 0x8377B0
    Push(c, c.edi);  // 00292EEB push edi
    c.esi = c.ecx;  // 00292EEC mov esi, ecx
    CallAt(c, 0x001F1486, 0x00292EF3);  // 00292EEE call 0x001F1486
    c.esp = c.esp + 0xCu;  // 00292EF3 add esp, 0x0C
    if (c.eax == 0) {  // 00292EF8 jnz 0x00292F11
        c.edi = c.edi + 0x2u;  // 00292EFA add edi, 0x02
        Push(c, c.edi);  // 00292EFD push edi
        Push(c, 0x82DDD4u);  // 00292EFE push 0x82DDD4
        Push(c, c.esi);  // 00292F03 push esi
        CallAt(c, 0x001EE901, 0x00292F09);  // 00292F04 call 0x001EE901
        c.esp = c.esp + 0xCu;  // 00292F09 add esp, 0x0C
        c.edi = Pop(c);  // 00292F0C pop edi
        c.eax = c.esi;  // 00292F0D mov eax, esi
        c.esi = Pop(c);  // 00292F0F pop esi
        return Ret(c);  // 00292F10 ret
    }
    c.esi = 0u;  // 00292F11 xor esi, esi
loc_00292F13:
    c.eax = R32(c.esi * 8 + 0x8D5A98u);  // 00292F13 mov eax, [esi*8+0x8D5A98]
    Push(c, c.eax);  // 00292F1A push eax
    Push(c, c.edi);  // 00292F1B push edi
    CallAt(c, 0x001F1443, 0x00292F21);  // 00292F1C call 0x001F1443
    c.esp = c.esp + 0x8u;  // 00292F21 add esp, 0x08
    if (c.eax != 0) {  // 00292F26 jz 0x00292F33
        c.esi = c.esi + 1u;  // 00292F28 inc esi
        if (c.esi < 0x13u) goto loc_00292F13;  // 00292F2C jb 0x00292F13
        c.edi = Pop(c);  // 00292F2E pop edi
        c.eax = 0u;  // 00292F2F xor eax, eax
        c.esi = Pop(c);  // 00292F31 pop esi
        return Ret(c);  // 00292F32 ret
    }
    c.eax = R32(c.esi * 8 + 0x8D5A9Cu);  // 00292F33 mov eax, [esi*8+0x8D5A9C]
    c.edi = Pop(c);  // 00292F3A pop edi
    c.esi = Pop(c);  // 00292F3B pop esi
    return Ret(c);  // 00292F3C ret
}

// SCR_DrawSmallChar (002B2C60)
// SCR_DrawSmallChar (the character in ecx; x and y in the 640x480 console grid on the stack): white, 8 wide and a
// third of the scale high, the virtual screen (0x92bf3c by 0x92bf40) scaled to 640x480, y moved down 16; the
// character's text made with va("%c") and drawn by the renderer's stretched text (0x928578). The width and height
// are stored over the two argument slots, as the game's code does
void SCR_DrawSmallChar(X86Context& c) {
    c.esp = c.esp - 0x18u;  // 002B2C60 sub esp, 0x18
    LoadSS(c, 0, R32(0x83EB20u));  // 002B2C63 movss xmm0, dword ptr [0x0083EB20]
    c.xmm[1].f[0] = float(int32_t(R32(0x92BF3Cu)));  // 002B2C6B cvtsi2ss xmm1, [0x0092BF3C]
    c.xmm[2].f[0] = float(int32_t(R32(0x92BF40u)));  // 002B2C73 cvtsi2ss xmm2, [0x0092BF40]
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 002B2C7B movss [esp+0x08], xmm0
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 002B2C81 movss [esp+0x0C], xmm0
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 002B2C87 movss [esp+0x10], xmm0
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 002B2C8D movss [esp+0x14], xmm0
    LoadSS(c, 0, R32(0x83EC0Cu));  // 002B2C93 movss xmm0, dword ptr [0x0083EC0C]
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[1].f[0];  // 002B2C9B divss xmm0, xmm1
    c.xmm[1].f[0] = float(int32_t(R32(c.esp + 0x1Cu)));  // 002B2C9F cvtsi2ss xmm1, [esp+0x1C]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002B2CA5 mulss xmm1, xmm0
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83ED78u));  // 002B2CA9 mulss xmm0, [0x0083ED78]
    Push(c, 0x0u);  // 002B2CB1 push 0x00
    W32(c.esp + 0x8u, c.xmm[1].u[0]);  // 002B2CB3 movss [esp+0x08], xmm1
    LoadSS(c, 1, R32(0x83EC08u));  // 002B2CB9 movss xmm1, dword ptr [0x0083EC08]
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 002B2CC1 movss [esp+0x20], xmm0
    c.eax = R32(c.esp + 0x20u);  // 002B2CC7 mov eax, [esp+0x20]
    c.xmm[1].f[0] = c.xmm[1].f[0] / c.xmm[2].f[0];  // 002B2CCB divss xmm1, xmm2
    c.xmm[2].f[0] = float(int32_t(R32(c.esp + 0x24u)));  // 002B2CCF cvtsi2ss xmm2, [esp+0x24]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(0x83EBB8u));  // 002B2CD5 addss xmm2, [0x0083EBB8]
    Push(c, 0x0u);  // 002B2CDD push 0x00
    Push(c, c.eax);  // 002B2CDF push eax
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 002B2CE0 mulss xmm2, xmm1
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(0x83ED74u));  // 002B2CE4 mulss xmm1, [0x0083ED74]
    Push(c, c.ecx);  // 002B2CEC push ecx
    Push(c, 0x83401Cu);  // 002B2CED push 0x83401C
    W32(c.esp + 0x14u, c.xmm[2].u[0]);  // 002B2CF2 movss [esp+0x14], xmm2
    W32(c.esp + 0x34u, c.xmm[1].u[0]);  // 002B2CF8 movss [esp+0x34], xmm1
    CallAt(c, 0x002A93D0, 0x002B2D03);  // 002B2CFE call 0x002A93D0
    c.ecx = R32(c.esp + 0x14u);  // 002B2D03 mov ecx, [esp+0x14]
    c.esp = c.esp + 0x8u;  // 002B2D07 add esp, 0x08
    Push(c, c.eax);  // 002B2D0A push eax
    c.eax = R32(c.esp + 0x30u);  // 002B2D0B mov eax, [esp+0x30]
    c.edx = c.esp + 0x18u;  // 002B2D0F lea edx, [esp+0x18]
    Push(c, c.edx);  // 002B2D13 push edx
    c.edx = R32(c.esp + 0x18u);  // 002B2D14 mov edx, [esp+0x18]
    Push(c, c.eax);  // 002B2D18 push eax
    Push(c, 0x5u);  // 002B2D19 push 0x05
    Push(c, c.ecx);  // 002B2D1B push ecx
    Push(c, c.edx);  // 002B2D1C push edx
    CallAt(c, R32(0x928578u), 0x002B2D23);  // 002B2D1D call [0x00928578]
    c.esp = c.esp + 0x3Cu;  // 002B2D23 add esp, 0x3C
    return Ret(c);  // 002B2D26 ret
}

// CL_ShellExecute_URL_f (002B31F0)
// the URL command: its first argument opened (0x441c0, "open", 99999); when that fails and there are 4 or more
// arguments, the third read as a number (atoi). eax as the code leaves it
void CL_ShellExecute_URL_f(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    if (R32(0x934248u) <= 0x1u) {  // 002B31F7 jnbe 0x002B3200
        c.eax = 0x82DFEBu;  // 002B31F9 mov eax, 0x82DFEB
        goto loc_002B3209;  // 002B31FE jmp 0x002B3209
    }
    c.eax = R32(0x92DF94u);  // 002B3200 mov eax, [0x0092DF94]
    if (c.eax == 0) goto loc_002B3240;  // 002B3207 jz 0x002B3240
loc_002B3209:
    Push(c, 0x1869Fu);  // 002B3209 push 0x1869F
    Push(c, 0x834430u);  // 002B320E push 0x834430
    Push(c, c.eax);  // 002B3213 push eax
    CallAt(c, 0x000441C0, 0x002B3219);  // 002B3214 call 0x000441C0
    c.esp = c.esp + 0xCu;  // 002B3219 add esp, 0x0C
    if (c.eax != 0) goto loc_002B3240;  // 002B321E jnz 0x002B3240
    c.eax = R32(0x934248u);  // 002B3220 mov eax, [0x00934248]
    if (int32_t(c.eax) < int32_t(0x4u)) goto loc_002B3240;  // 002B3228 jl 0x002B3240
    ua = c.eax; ub = 0x3u;
    c.eax = 0x82DFEBu;  // 002B322D mov eax, 0x82DFEB
    if (ua > ub) {  // 002B3232 jbe 0x002B3239
        c.eax = R32(0x92DF9Cu);  // 002B3234 mov eax, [0x0092DF9C]
    }
    Push(c, c.eax);  // 002B3239 push eax
    CallAt(c, 0x001EEB81, 0x002B323F);  // 002B323A call 0x001EEB81
    c.ecx = Pop(c);  // 002B323F pop ecx
loc_002B3240:
    return Ret(c);  // 002B3240 ret
}

// CL_ForwardToServer_f (002B32B0)
// a command forwarded to the server while connected (0x92bdf0 state 2) with arguments: the arguments from the first
// (0x2aaa10, eax 1) copied (strncpy, 127 bytes and a 0) into the next of the 64 reliable command slots (0x92f5fc,
// 0x80 bytes, counter 0x92f5f4). eax as the code leaves it (the caller's when not connected)
void CL_ForwardToServer_f(X86Context& c) {
    if (R32(0x92BDF0u) != 0x2u) goto loc_002B32FA;  // 002B32B7 jnz 0x002B32FA
    c.ecx = R32(0x934248u);  // 002B32B9 mov ecx, [0x00934248]
    c.eax = 0x1u;  // 002B32BF mov eax, 0x01
    if (int32_t(c.ecx) <= int32_t(c.eax)) goto loc_002B32FA;  // 002B32C6 jle 0x002B32FA
    Push(c, c.esi);  // 002B32C8 push esi
    CallAt(c, 0x002AAA10, 0x002B32CE);  // 002B32C9 call 0x002AAA10
    c.ecx = R32(0x92F5F4u);  // 002B32CE mov ecx, [0x0092F5F4]
    c.ecx = c.ecx + 1u;  // 002B32D4 inc ecx
    W32(0x92F5F4u, c.ecx);  // 002B32D5 mov [0x0092F5F4], ecx
    c.ecx = c.ecx & 0x3Fu;  // 002B32DB and ecx, 0x3F
    c.ecx = c.ecx << 7u;  // 002B32DE shl ecx, 0x07
    c.ecx = c.ecx + 0x92F5FCu;  // 002B32E1 add ecx, 0x92F5FC
    Push(c, 0x7Fu);  // 002B32E7 push 0x7F
    c.esi = c.ecx;  // 002B32E9 mov esi, ecx
    Push(c, c.eax);  // 002B32EB push eax
    Push(c, c.esi);  // 002B32EC push esi
    CallAt(c, 0x001EED80, 0x002B32F2);  // 002B32ED call 0x001EED80
    c.esp = c.esp + 0xCu;  // 002B32F2 add esp, 0x0C
    W8(c.esi + 0x7Fu, uint8_t(0x0u));  // 002B32F5 mov byte ptr [esi+0x7F], 0x00
    c.esi = Pop(c);  // 002B32F9 pop esi
loc_002B32FA:
    return Ret(c);  // 002B32FA ret
}

// Key_Bindlist_f (002B3370)
// the bindings listed: each bound key's name made as Key_KeynumToString does (the printing is gone from this build)
void Key_Bindlist_f(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 002B3370 push esi
    c.esi = 0u;  // 002B3371 xor esi, esi
    goto loc_002B3380;  // 002B3373 jmp 0x002B3380
loc_002B3380:
    c.eax = R32(c.esi * 8 + 0x93425Cu);  // 002B3380 mov eax, [esi*8+0x93425C]
    if (c.eax == 0) goto loc_002B3441;  // 002B3389 jz 0x002B3441
    if (uint32_t(R8(c.eax)) == 0x0u) goto loc_002B3441;  // 002B3392 jz 0x002B3441
    if (c.esi == 0xFFFFFFFFu) goto loc_002B3441;  // 002B339B jz 0x002B3441
    if (int32_t(c.esi) < 0) goto loc_002B3441;  // 002B33A3 jl 0x002B3441
    if (int32_t(c.esi) > int32_t(0xFFu)) goto loc_002B3441;  // 002B33AF jnle 0x002B3441
    if (int32_t(c.esi) <= int32_t(0x20u)) goto loc_002B33DE;  // 002B33B8 jle 0x002B33DE
    if (int32_t(c.esi) >= int32_t(0x7Fu)) goto loc_002B33DE;  // 002B33BD jnl 0x002B33DE
    if (c.esi == 0x22u) goto loc_002B33DE;  // 002B33C2 jz 0x002B33DE
    Push(c, c.esi);  // 002B33C4 push esi
    CallAt(c, 0x001EFD6D, 0x002B33CA);  // 002B33C5 call 0x001EFD6D
    c.esp = c.esp + 0x4u;  // 002B33CA add esp, 0x04
    ua = c.esi; ub = 0x3Bu;
    W8(0x98B5C8u, uint8_t((c.eax & 0xFF)));  // 002B33D0 mov byte ptr [0x0098B5C8], al
    W8(0x98B5C9u, uint8_t(0x0u));  // 002B33D5 mov byte ptr [0x0098B5C9], 0x00
    if (ua != ub) goto loc_002B3441;  // 002B33DC jnz 0x002B3441
loc_002B33DE:
    c.ecx = R32(0x8D30B8u);  // 002B33DE mov ecx, [0x008D30B8]
    ua = c.ecx;
    c.eax = 0x8D30B8u;  // 002B33E6 mov eax, 0x8D30B8
    if (ua == 0) goto loc_002B33FF;  // 002B33EB jz 0x002B33FF
    // 002B33ED lea ecx, [ecx] (filler)
loc_002B33F0:
    if (c.esi == R32(c.eax + 0x4u)) goto loc_002B3441;  // 002B33F3 jz 0x002B3441
    c.ecx = R32(c.eax + 0x8u);  // 002B33F5 mov ecx, [eax+0x08]
    c.eax = c.eax + 0x8u;  // 002B33F8 add eax, 0x08
    if (c.ecx != 0) goto loc_002B33F0;  // 002B33FD jnz 0x002B33F0
loc_002B33FF:
    c.eax = c.esi;  // 002B33FF mov eax, esi
    c.ecx = c.esi;  // 002B3401 mov ecx, esi
    c.eax = uint32_t(int32_t(c.eax) >> 4u);  // 002B3403 sar eax, 0x04
    c.ecx = c.ecx & 0xFu;  // 002B3406 and ecx, 0x0F
    ua = c.eax; ub = 0x9u;
    W8(0x98B5C8u, uint8_t(0x30u));  // 002B340C mov byte ptr [0x0098B5C8], 0x30
    W8(0x98B5C9u, uint8_t(0x78u));  // 002B3413 mov byte ptr [0x0098B5C9], 0x78
    if (int32_t(ua) > int32_t(ub)) {  // 002B341A jle 0x002B3420
        SetLow8(c.eax, (c.eax & 0xFF) + 0x57u);  // 002B341C add al, 0x57
        goto loc_002B3422;  // 002B341E jmp 0x002B3422
    }
    SetLow8(c.eax, (c.eax & 0xFF) + 0x30u);  // 002B3420 add al, 0x30
loc_002B3422:
    ua = c.ecx; ub = 0x9u;
    W8(0x98B5CAu, uint8_t((c.eax & 0xFF)));  // 002B3425 mov byte ptr [0x0098B5CA], al
    if (int32_t(ua) > int32_t(ub)) {  // 002B342A jle 0x002B3431
        SetLow8(c.ecx, (c.ecx & 0xFF) + 0x57u);  // 002B342C add cl, 0x57
        goto loc_002B3434;  // 002B342F jmp 0x002B3434
    }
    SetLow8(c.ecx, (c.ecx & 0xFF) + 0x30u);  // 002B3431 add cl, 0x30
loc_002B3434:
    W8(0x98B5CBu, uint8_t((c.ecx & 0xFF)));  // 002B3434 mov byte ptr [0x0098B5CB], cl
    W8(0x98B5CCu, uint8_t(0x0u));  // 002B343A mov byte ptr [0x0098B5CC], 0x00
loc_002B3441:
    c.esi = c.esi + 1u;  // 002B3441 inc esi
    if (int32_t(c.esi) < int32_t(0x100u)) goto loc_002B3380;  // 002B3448 jl 0x002B3380
    c.esi = Pop(c);  // 002B344E pop esi
    return Ret(c);  // 002B344F ret
}

// Persistent_SetValue (002B49A0): a persistent value set, added or erased (in: ECX, EDX, EBX)
void Persistent_SetValue(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0xCu;  // 002B49A0 sub esp, 0x0C
    Push(c, c.ebp);  // 002B49A3 push ebp
    c.ebp = R32(c.esp + 0x14u);  // 002B49A4 mov ebp, [esp+0x14]
    c.eax = R32(c.ebp);  // 002B49A8 mov eax, [ebp]
    Push(c, c.esi);  // 002B49AB push esi
    Push(c, c.edi);  // 002B49AC push edi
    c.edi = c.ecx;  // 002B49AD mov edi, ecx
    c.ecx = R32(c.edi + 0x568u);  // 002B49AF mov ecx, [edi+0x568]
    c.edi = c.edi + 0x560u;  // 002B49B5 add edi, 0x560
    W32(c.esp + 0x10u, c.eax);  // 002B49BB mov [esp+0x10], eax
    c.eax = R32(c.edi);  // 002B49BF mov eax, [edi]
    c.ecx = c.ecx + c.ecx * 2;  // 002B49C1 lea ecx, [ecx+ecx*2]
    c.esi = c.eax;  // 002B49C4 mov esi, eax
    c.ecx = c.esi + c.ecx * 4;  // 002B49C6 lea ecx, [esi+ecx*4]
    ua = c.eax; ub = c.ecx;
    W32(c.esp + 0xCu, c.edx);  // 002B49CB mov [esp+0x0C], edx
    W32(c.esp + 0x14u, c.ebx);  // 002B49CF mov [esp+0x14], ebx
    if (ua == ub) goto loc_002B49F2;  // 002B49D3 jz 0x002B49F2
loc_002B49D5:
    if (R32(c.eax) != c.edx) {  // 002B49D7 jz 0x002B49E2
        c.eax = c.eax + 0xCu;  // 002B49D9 add eax, 0x0C
        if (c.eax != c.ecx) goto loc_002B49D5;  // 002B49DE jnz 0x002B49D5
        goto loc_002B49F2;  // 002B49E0 jmp 0x002B49F2
    }
    c.ecx = R32(c.eax + 0x8u);  // 002B49E2 mov ecx, [eax+0x08]
    c.edx = c.ecx + c.ecx * 2;  // 002B49E5 lea edx, [ecx+ecx*2]
    c.ecx = c.eax + c.edx * 4;  // 002B49E8 lea ecx, [eax+edx*4]
    Push(c, c.ecx);  // 002B49EB push ecx
    Push(c, c.edi);  // 002B49EC push edi
    CallAt(c, 0x0001EFD0, 0x002B49F2);  // 002B49ED call 0x0001EFD0
loc_002B49F2:
    c.edx = c.esp + 0xCu;  // 002B49F2 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 002B49F6 push edx
    CallAt(c, 0x0001EF30, 0x002B49FC);  // 002B49F7 call 0x0001EF30
    c.esi = 0x1u;  // 002B49FC mov esi, 0x01
    if (c.ebx <= c.esi) goto loc_002B4A27;  // 002B4A03 jbe 0x002B4A27
    c.eax = 0u;  // 002B4A05 xor eax, eax
    W32(c.esp + 0xCu, c.eax);  // 002B4A07 mov [esp+0x0C], eax
    W32(c.esp + 0x14u, c.eax);  // 002B4A0B mov [esp+0x14], eax
loc_002B4A10:
    c.eax = R32(c.ebp + c.esi * 4);  // 002B4A10 mov eax, [ebp+esi*4]
    c.ecx = c.esp + 0xCu;  // 002B4A14 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 002B4A18 push ecx
    W32(c.esp + 0x14u, c.eax);  // 002B4A19 mov [esp+0x14], eax
    CallAt(c, 0x0001EF30, 0x002B4A22);  // 002B4A1D call 0x0001EF30
    c.esi = c.esi + 1u;  // 002B4A22 inc esi
    if (c.esi < c.ebx) goto loc_002B4A10;  // 002B4A25 jb 0x002B4A10
loc_002B4A27:
    c.edi = Pop(c);  // 002B4A27 pop edi
    c.esi = Pop(c);  // 002B4A28 pop esi
    c.ebp = Pop(c);  // 002B4A29 pop ebp
    c.esp = c.esp + 0xCu;  // 002B4A2A add esp, 0x0C
    return Ret(c, 0x4);  // 002B4A2D ret 0x04
}

// CL_ExecControllerConfig (00331030)
// the controller config (esi, 1 to 3, else the fourth) stored in cg_controllerconfig and its style_e/f/g/h.cfg
// executed (Cbuf_AddText 0x2aabb0 with eax, then 0x2c62b0)
void CL_ExecControllerConfig(X86Context& c) {
    Push(c, c.ecx);  // 00331030 push ecx
    c.xmm[0].f[0] = float(int32_t(c.esi));  // 00331031 cvtsi2ss xmm0, esi
    W32(c.esp, c.xmm[0].u[0]);  // 00331035 movss [esp], xmm0
    Push(c, 0x82E084u);  // 0033103A push 0x82E084
    CallAt(c, 0x0029FDD0, 0x00331044);  // 0033103F call 0x0029FDD0
    c.eax = c.esi;  // 00331044 mov eax, esi
    c.esp = c.esp + 0x8u;  // 00331046 add esp, 0x08
    c.eax = c.eax - 1u;  // 00331049 dec eax
    if (c.eax != 0) {  // 0033104A jz 0x0033107F
        c.eax = c.eax - 1u;  // 0033104C dec eax
        if (c.eax != 0) {  // 0033104D jz 0x00331070
            c.eax = c.eax - 1u;  // 0033104F dec eax
            if (c.eax != 0) {  // 00331050 jz 0x00331061
                c.eax = 0x82DFF4u;  // 00331052 mov eax, 0x82DFF4
                CallAt(c, 0x002AABB0, 0x0033105C);  // 00331057 call 0x002AABB0
                return Jump(c, 0x002C62B0);  // 0033105C jmp 0x002C62B0
            }
            c.eax = 0x82E008u;  // 00331061 mov eax, 0x82E008
            CallAt(c, 0x002AABB0, 0x0033106B);  // 00331066 call 0x002AABB0
            return Jump(c, 0x002C62B0);  // 0033106B jmp 0x002C62B0
        }
        c.eax = 0x82E01Cu;  // 00331070 mov eax, 0x82E01C
        CallAt(c, 0x002AABB0, 0x0033107A);  // 00331075 call 0x002AABB0
        return Jump(c, 0x002C62B0);  // 0033107A jmp 0x002C62B0
    }
    c.eax = 0x82E030u;  // 0033107F mov eax, 0x82E030
    CallAt(c, 0x002AABB0, 0x00331089);  // 00331084 call 0x002AABB0
    return Jump(c, 0x002C62B0);  // 00331089 jmp 0x002C62B0
}

// SCR_UpdateLoadingSubtitle (00331F70)
// the loading subtitle's timer (0x92708c) moved on by `ms` (times 0.001, x87); once past its end (0x926e24) while the
// loading screen is up (0x95f474), the next subtitle line shown (0x32f650 of 0x926e30, eax 0, through the caller's
// argument slot `slot`). eax as the code leaves it
void SCR_UpdateLoadingSubtitle(X86Context& c) {
    uint32_t ua = 0;
    { uint32_t ea = (uint32_t)(c.esp + 0x4u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 00331F70 fild [esp+0x04]
    c.eax = R32(0x95F474u);  // 00331F74 mov eax, [0x0095F474]
    ua = c.eax;
    { uint32_t ea = (uint32_t)(0x83EF88u); double s = kernel::G<double>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint64_t>(ea)))); }  // 00331F7B fmul [0x0083EF88]
    { uint32_t ea = (uint32_t)(0x92708Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00331F81 fadd [0x0092708C]
    FstpF(c, 0x92708Cu);  // 00331F87 fstp [0x0092708C]
    if (ua == 0) goto loc_00331FAF;  // 00331F8D jz 0x00331FAF
    LoadSS(c, 0, R32(0x92708Cu));  // 00331F8F movss xmm0, dword ptr [0x0092708C]
    if (!(c.xmm[0].f[0] > F(0x926E24u))) goto loc_00331FAF;  // 00331F9E jbe 0x00331FAF
    W32(c.esp + 0x4u, 0x926E30u);  // 00331FA0 mov dword ptr [esp+0x04], 0x926E30
    c.eax = 0u;  // 00331FA8 xor eax, eax
    return Jump(c, 0x0032F650);  // 00331FAA jmp 0x0032F650
loc_00331FAF:
    return Ret(c);  // 00331FAF ret
}

// Pad_GetActiveField20 (00220D00): field +0x20 of the active pad object (0x95F8FC)
void Pad_GetActiveField20(X86Context& c) {
    c.eax = R32(0x95F8FCu);  // 00220D00 mov eax, [0x0095F8FC]
    c.ecx = R32(c.eax + 0x4u);  // 00220D05 mov ecx, [eax+0x04]
    c.eax = R32(c.ecx + 0x20u);  // 00220D08 mov eax, [ecx+0x20]
    return Ret(c);  // 00220D0B ret
}

// Live_ReturnTrue_220D30 (00220D30): returns true in al
void Live_ReturnTrue_220D30(X86Context& c) {
    SetLow8(c.eax, 0x1u);  // 00220D30 mov al, 0x01
    return Ret(c);  // 00220D32 ret
}

// Pad_GetOtherField50 (00220D40): field +0x50 of the other pad object (0x95F8F8)
void Pad_GetOtherField50(X86Context& c) {
    c.eax = R32(0x95F8F8u);  // 00220D40 mov eax, [0x0095F8F8]
    c.ecx = R32(c.eax + 0x4u);  // 00220D45 mov ecx, [eax+0x04]
    c.eax = R32(c.ecx + 0x50u);  // 00220D48 mov eax, [ecx+0x50]
    return Ret(c);  // 00220D4B ret
}

// Live_ReturnTrue_220D70 (00220D70): returns true in al
void Live_ReturnTrue_220D70(X86Context& c) {
    SetLow8(c.eax, 0x1u);  // 00220D70 mov al, 0x01
    return Ret(c);  // 00220D72 ret
}

// Live_ClearFlag_8DD120 (00220D80): clears the byte flag 0x8DD120
void Live_ClearFlag_8DD120(X86Context& c) {
    W8(0x8DD120u, uint8_t(0x0u));  // 00220D80 mov byte ptr [0x008DD120], 0x00
    return Ret(c);  // 00220D87 ret
}

// Live_EmptyUnused_220D90 (00220D90)
void Live_EmptyUnused_220D90(X86Context& c) {
    return Ret(c);  // 00220D90 ret
}

// Live_EmptyUnused_220DA0 (00220DA0)
void Live_EmptyUnused_220DA0(X86Context& c) {
    return Ret(c);  // 00220DA0 ret
}

// Live_EmptyUnused_220DB0 (00220DB0)
void Live_EmptyUnused_220DB0(X86Context& c) {
    return Ret(c);  // 00220DB0 ret
}

// Live_EmptyUnused_220F20 (00220F20)
void Live_EmptyUnused_220F20(X86Context& c) {
    return Ret(c);  // 00220F20 ret
}

// Live_EmptyUnused_220F30 (00220F30)
void Live_EmptyUnused_220F30(X86Context& c) {
    return Ret(c);  // 00220F30 ret
}

// Live_ReturnFalse_220F40 (00220F40): returns false (al 0)
void Live_ReturnFalse_220F40(X86Context& c) {
    SetLow8(c.eax, 0u);  // 00220F40 xor al, al
    return Ret(c);  // 00220F42 ret
}

// Live_ReturnFalse_220F50 (00220F50): returns false (al 0)
void Live_ReturnFalse_220F50(X86Context& c) {
    SetLow8(c.eax, 0u);  // 00220F50 xor al, al
    return Ret(c);  // 00220F52 ret
}

// Live_EmptyUnused_220F60 (00220F60)
void Live_EmptyUnused_220F60(X86Context& c) {
    return Ret(c);  // 00220F60 ret
}

// Live_Stub_220F70 (00220F70): does nothing (ret 4)
void Live_Stub_220F70(X86Context& c) {
    return Ret(c, 0x4);  // 00220F70 ret 0x04
}

// Live_Stub_220F80 (00220F80): does nothing (ret 0xC)
void Live_Stub_220F80(X86Context& c) {
    return Ret(c, 0xC);  // 00220F80 ret 0x0C
}

// Live_Stub_220F90 (00220F90): does nothing (ret 0xC)
void Live_Stub_220F90(X86Context& c) {
    return Ret(c, 0xC);  // 00220F90 ret 0x0C
}

// Live_ReturnZero_220FA0 (00220FA0): returns 0 (ret 8)
void Live_ReturnZero_220FA0(X86Context& c) {
    c.eax = 0u;  // 00220FA0 xor eax, eax
    return Ret(c, 0x8);  // 00220FA2 ret 0x08
}

// Live_ReturnZero_220FB0 (00220FB0): returns 0 (ret 4)
void Live_ReturnZero_220FB0(X86Context& c) {
    c.eax = 0u;  // 00220FB0 xor eax, eax
    return Ret(c, 0x4);  // 00220FB2 ret 0x04
}

// CL_EmptyUnused_2AB550 (002AB550)
void CL_EmptyUnused_2AB550(X86Context& c) {
    return Ret(c);  // 002AB550 ret
}

// CL_EmptyUnused_2AB700 (002AB700)
void CL_EmptyUnused_2AB700(X86Context& c) {
    return Ret(c);  // 002AB700 ret
}

// CL_EmptyUnused_2AB790 (002AB790)
void CL_EmptyUnused_2AB790(X86Context& c) {
    return Ret(c);  // 002AB790 ret
}

// CL_SetPair (002AB7A0): 0x92BE90 and 0x92BE94 set to eax and ecx (in: EAX, ECX)
void CL_SetPair(X86Context& c) {
    W32(0x92BE90u, c.eax);  // 002AB7A0 mov [0x0092BE90], eax
    W32(0x92BE94u, c.ecx);  // 002AB7A5 mov [0x0092BE94], ecx
    return Ret(c);  // 002AB7AB ret
}

// CL_Disconnect_f (002AB7B0): the disconnect command: does nothing in single player
void CL_Disconnect_f(X86Context& c) {
    return Ret(c);  // 002AB7B0 ret
}

// CL_AddReliableCommand (002AB8D0)
// CL_AddReliableCommand: the command copied (at most 0x7f characters) into the next of the 64 reliable command
// slots (0x80 bytes each from 0x0092f5fc; the sequence 0x0092f5f4)
void CL_AddReliableCommand(X86Context& c) {
    c.eax = R32(0x92F5F4u);  // 002AB8D0 mov eax, [0x0092F5F4]
    c.eax = c.eax + 1u;  // 002AB8D5 inc eax
    W32(0x92F5F4u, c.eax);  // 002AB8D6 mov [0x0092F5F4], eax
    c.eax = c.eax & 0x3Fu;  // 002AB8DB and eax, 0x3F
    c.eax = c.eax << 7u;  // 002AB8DE shl eax, 0x07
    Push(c, c.esi);  // 002AB8E1 push esi
    c.eax = c.eax + 0x92F5FCu;  // 002AB8E2 add eax, 0x92F5FC
    c.esi = c.eax;  // 002AB8E7 mov esi, eax
    c.eax = R32(c.esp + 0x8u);  // 002AB8E9 mov eax, [esp+0x08]
    Push(c, 0x7Fu);  // 002AB8ED push 0x7F
    Push(c, c.eax);  // 002AB8EF push eax
    Push(c, c.esi);  // 002AB8F0 push esi
    CallAt(c, 0x001EED80, 0x002AB8F6);  // 002AB8F1 call 0x001EED80
    c.esp = c.esp + 0xCu;  // 002AB8F6 add esp, 0x0C
    W8(c.esi + 0x7Fu, uint8_t(0x0u));  // 002AB8F9 mov byte ptr [esi+0x7F], 0x00
    c.esi = Pop(c);  // 002AB8FD pop esi
    return Ret(c);  // 002AB8FE ret
}

// CL_SetGlobal92BDF8 (002AB900): 0x92BDF8 set to 1
void CL_SetGlobal92BDF8(X86Context& c) {
    W32(0x92BDF8u, 0x1u);  // 002AB900 mov dword ptr [0x0092BDF8], 0x01
    return Ret(c);  // 002AB90A ret
}

// CL_SetGlobal92BDFC (002AB910): 0x92BDFC set to 1
void CL_SetGlobal92BDFC(X86Context& c) {
    W32(0x92BDFCu, 0x1u);  // 002AB910 mov dword ptr [0x0092BDFC], 0x01
    return Ret(c);  // 002AB91A ret
}

// Key_GetBindingName (002AB960): the name of key eax from 0x93425C, "" for -1 (in: EAX)
void Key_GetBindingName(X86Context& c) {
    if (c.eax == 0xFFFFFFFFu) {  // 002AB963 jnz 0x002AB96B
        c.eax = 0x82DFEBu;  // 002AB965 mov eax, 0x82DFEB
        return Ret(c);  // 002AB96A ret
    }
    c.eax = R32(c.eax * 8 + 0x93425Cu);  // 002AB96B mov eax, [eax*8+0x93425C]
    return Ret(c);  // 002AB972 ret
}

// Key_GetBindingFlags (002ABA80): the low two bits (signed) of key eax's flags at 0x934258, 0 for -1 (in: EAX)
void Key_GetBindingFlags(X86Context& c) {
    if (c.eax == 0xFFFFFFFFu) {  // 002ABA83 jnz 0x002ABA88
        c.eax = 0u;  // 002ABA85 xor eax, eax
        return Ret(c);  // 002ABA87 ret
    }
    c.eax = R32(c.eax * 8 + 0x934258u);  // 002ABA88 mov eax, [eax*8+0x934258]
    c.eax = c.eax << 30u;  // 002ABA8F shl eax, 0x1E
    c.eax = uint32_t(int32_t(c.eax) >> 30u);  // 002ABA92 sar eax, 0x1E
    return Ret(c);  // 002ABA95 ret
}

// Key_SetOverstrikeMode (002ABAA0): the key overstrike mode (0x92858C) set from eax (in: EAX)
void Key_SetOverstrikeMode(X86Context& c) {
    W32(0x92858Cu, c.eax);  // 002ABAA0 mov [0x0092858C], eax
    return Ret(c);  // 002ABAA5 ret
}

// Key_GetOverstrikeMode (002ABAB0): the key overstrike mode (0x92858C)
void Key_GetOverstrikeMode(X86Context& c) {
    c.eax = R32(0x92858Cu);  // 002ABAB0 mov eax, [0x0092858C]
    return Ret(c);  // 002ABAB5 ret
}

// CL_ReturnZero_2ABAC0 (002ABAC0): returns 0
void CL_ReturnZero_2ABAC0(X86Context& c) {
    c.eax = 0u;  // 002ABAC0 xor eax, eax
    return Ret(c);  // 002ABAC2 ret
}

// CL_EmptyUnused_2ABAD0 (002ABAD0)
void CL_EmptyUnused_2ABAD0(X86Context& c) {
    return Ret(c);  // 002ABAD0 ret
}

// CL_EmptyUnused_2ABAE0 (002ABAE0)
void CL_EmptyUnused_2ABAE0(X86Context& c) {
    return Ret(c);  // 002ABAE0 ret
}

// IN_ClearKeyButtons (002ABAF0): the key buttons (0xB4 words at 0x933EE8) cleared
void IN_ClearKeyButtons(X86Context& c) {
    Push(c, c.edi);  // 002ABAF0 push edi
    c.ecx = 0xB4u;  // 002ABAF1 mov ecx, 0xB4
    c.eax = 0u;  // 002ABAF6 xor eax, eax
    c.edi = 0x933EE8u;  // 002ABAF8 mov edi, 0x933EE8
    x86_rep_stos(c, kernel::g_base, 4);  // 002ABAFD rep stosd
    c.edi = Pop(c);  // 002ABAFF pop edi
    return Ret(c);  // 002ABB00 ret
}

// CL_NotLoading (002ABB10): 0 when the client state is 3 or 4, else 1
void CL_NotLoading(X86Context& c) {
    c.eax = R32(0x92BDF0u);  // 002ABB10 mov eax, [0x0092BDF0]
    if (c.eax == 0x3u) goto loc_002ABB25;  // 002ABB18 jz 0x002ABB25
    if (c.eax == 0x4u) goto loc_002ABB25;  // 002ABB1D jz 0x002ABB25
    c.eax = 0x1u;  // 002ABB1F mov eax, 0x01
    return Ret(c);  // 002ABB24 ret
loc_002ABB25:
    c.eax = 0u;  // 002ABB25 xor eax, eax
    return Ret(c);  // 002ABB27 ret
}

// CL_SetPendingView (002ABC00): when 0x947704's +0x20 is set: 0x9622B0 set to 1 and the two arguments and edx kept
// (in: EDX)
void CL_SetPendingView(X86Context& c) {
    c.eax = R32(0x947704u);  // 002ABC00 mov eax, [0x00947704]
    c.ecx = R32(c.eax + 0x20u);  // 002ABC05 mov ecx, [eax+0x20]
    if (c.ecx != 0) {  // 002ABC0A jz 0x002ABC2F
        c.ecx = R32(c.esp + 0x4u);  // 002ABC0C mov ecx, [esp+0x04]
        c.eax = R32(c.esp + 0x8u);  // 002ABC10 mov eax, [esp+0x08]
        W32(0x9622B0u, 0x1u);  // 002ABC14 mov dword ptr [0x009622B0], 0x01
        W32(0x9622B4u, c.ecx);  // 002ABC1E mov [0x009622B4], ecx
        W32(0x9622B8u, c.edx);  // 002ABC24 mov [0x009622B8], edx
        W32(0x9622BCu, c.eax);  // 002ABC2A mov [0x009622BC], eax
    }
    return Ret(c);  // 002ABC2F ret
}

// CL_CmdButtons (002ABC30)
// CL_CmdButtons: each key button (kbutton_t, 0x18 bytes: +0 held, +4 pressed since the last command; the pressed
// flag cleared) sets its bit in the command's buttons (+4, +5): the seven at 0x934030 bits 0 to 6 of +4, the seven at
// 0x9340f0 bits 0 to 6 of +5; bit 7 of +4 when 0x92eff0 is set and 0x92bdf4 is not, bit 2 of +5 when 0x961770 is set.
// ecx 0, edx the first button's held word with its low byte 0x40
void CL_CmdButtons(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.edx = R32(0x934030u);  // 002ABC30 mov edx, [0x00934030]
    c.ecx = 0u;  // 002ABC36 xor ecx, ecx
    if (c.edx == c.ecx) {  // 002ABC3A jnz 0x002ABC44
        if (R32(0x934034u) == c.ecx) goto loc_002ABC48;  // 002ABC42 jz 0x002ABC48
    }
    W8(c.eax + 0x4u, uint8_t(uint32_t(R8(c.eax + 0x4u)) | 0x1u));  // 002ABC44 or byte ptr [eax+0x04], 0x01
loc_002ABC48:
    ua = R32(0x934048u); ub = c.ecx;
    W32(0x934034u, c.ecx);  // 002ABC4E mov [0x00934034], ecx
    if (ua == ub) {  // 002ABC54 jnz 0x002ABC5E
        if (R32(0x93404Cu) == c.ecx) goto loc_002ABC62;  // 002ABC5C jz 0x002ABC62
    }
    W8(c.eax + 0x4u, uint8_t(uint32_t(R8(c.eax + 0x4u)) | 0x2u));  // 002ABC5E or byte ptr [eax+0x04], 0x02
loc_002ABC62:
    ua = R32(0x934060u); ub = c.ecx;
    W32(0x93404Cu, c.ecx);  // 002ABC68 mov [0x0093404C], ecx
    if (ua == ub) {  // 002ABC6E jnz 0x002ABC78
        if (R32(0x934064u) == c.ecx) goto loc_002ABC7C;  // 002ABC76 jz 0x002ABC7C
    }
    W8(c.eax + 0x4u, uint8_t(uint32_t(R8(c.eax + 0x4u)) | 0x4u));  // 002ABC78 or byte ptr [eax+0x04], 0x04
loc_002ABC7C:
    ua = R32(0x934078u); ub = c.ecx;
    W32(0x934064u, c.ecx);  // 002ABC82 mov [0x00934064], ecx
    if (ua == ub) {  // 002ABC88 jnz 0x002ABC92
        if (R32(0x93407Cu) == c.ecx) goto loc_002ABC96;  // 002ABC90 jz 0x002ABC96
    }
    W8(c.eax + 0x4u, uint8_t(uint32_t(R8(c.eax + 0x4u)) | 0x8u));  // 002ABC92 or byte ptr [eax+0x04], 0x08
loc_002ABC96:
    ua = R32(0x934090u); ub = c.ecx;
    W32(0x93407Cu, c.ecx);  // 002ABC9C mov [0x0093407C], ecx
    if (ua == ub) {  // 002ABCA2 jnz 0x002ABCAC
        if (R32(0x934094u) == c.ecx) goto loc_002ABCB0;  // 002ABCAA jz 0x002ABCB0
    }
    W8(c.eax + 0x4u, uint8_t(uint32_t(R8(c.eax + 0x4u)) | 0x10u));  // 002ABCAC or byte ptr [eax+0x04], 0x10
loc_002ABCB0:
    ua = R32(0x9340A8u); ub = c.ecx;
    W32(0x934094u, c.ecx);  // 002ABCB6 mov [0x00934094], ecx
    if (ua == ub) {  // 002ABCBC jnz 0x002ABCC6
        if (R32(0x9340ACu) == c.ecx) goto loc_002ABCCA;  // 002ABCC4 jz 0x002ABCCA
    }
    W8(c.eax + 0x4u, uint8_t(uint32_t(R8(c.eax + 0x4u)) | 0x20u));  // 002ABCC6 or byte ptr [eax+0x04], 0x20
loc_002ABCCA:
    ua = R32(0x9340C0u); ub = c.ecx;
    W32(0x9340ACu, c.ecx);  // 002ABCD0 mov [0x009340AC], ecx
    SetLow8(c.edx, 0x40u);  // 002ABCD6 mov dl, 0x40
    if (ua == ub) {  // 002ABCD8 jnz 0x002ABCE2
        if (R32(0x9340C4u) == c.ecx) goto loc_002ABCE5;  // 002ABCE0 jz 0x002ABCE5
    }
    W8(c.eax + 0x4u, uint8_t(uint32_t(R8(c.eax + 0x4u)) | (c.edx & 0xFF)));  // 002ABCE2 or byte ptr [eax+0x04], dl
loc_002ABCE5:
    ua = R32(0x9340F0u); ub = c.ecx;
    W32(0x9340C4u, c.ecx);  // 002ABCEB mov [0x009340C4], ecx
    if (ua == ub) {  // 002ABCF1 jnz 0x002ABCFB
        if (R32(0x9340F4u) == c.ecx) goto loc_002ABCFF;  // 002ABCF9 jz 0x002ABCFF
    }
    W8(c.eax + 0x5u, uint8_t(uint32_t(R8(c.eax + 0x5u)) | 0x1u));  // 002ABCFB or byte ptr [eax+0x05], 0x01
loc_002ABCFF:
    ua = R32(0x934108u); ub = c.ecx;
    W32(0x9340F4u, c.ecx);  // 002ABD05 mov [0x009340F4], ecx
    if (ua == ub) {  // 002ABD0B jnz 0x002ABD15
        if (R32(0x93410Cu) == c.ecx) goto loc_002ABD19;  // 002ABD13 jz 0x002ABD19
    }
    W8(c.eax + 0x5u, uint8_t(uint32_t(R8(c.eax + 0x5u)) | 0x2u));  // 002ABD15 or byte ptr [eax+0x05], 0x02
loc_002ABD19:
    ua = R32(0x934120u); ub = c.ecx;
    W32(0x93410Cu, c.ecx);  // 002ABD1F mov [0x0093410C], ecx
    if (ua == ub) {  // 002ABD25 jnz 0x002ABD2F
        if (R32(0x934124u) == c.ecx) goto loc_002ABD33;  // 002ABD2D jz 0x002ABD33
    }
    W8(c.eax + 0x5u, uint8_t(uint32_t(R8(c.eax + 0x5u)) | 0x4u));  // 002ABD2F or byte ptr [eax+0x05], 0x04
loc_002ABD33:
    ua = R32(0x934138u); ub = c.ecx;
    W32(0x934124u, c.ecx);  // 002ABD39 mov [0x00934124], ecx
    if (ua == ub) {  // 002ABD3F jnz 0x002ABD49
        if (R32(0x93413Cu) == c.ecx) goto loc_002ABD4D;  // 002ABD47 jz 0x002ABD4D
    }
    W8(c.eax + 0x5u, uint8_t(uint32_t(R8(c.eax + 0x5u)) | 0x8u));  // 002ABD49 or byte ptr [eax+0x05], 0x08
loc_002ABD4D:
    ua = R32(0x934150u); ub = c.ecx;
    W32(0x93413Cu, c.ecx);  // 002ABD53 mov [0x0093413C], ecx
    if (ua == ub) {  // 002ABD59 jnz 0x002ABD63
        if (R32(0x934154u) == c.ecx) goto loc_002ABD67;  // 002ABD61 jz 0x002ABD67
    }
    W8(c.eax + 0x5u, uint8_t(uint32_t(R8(c.eax + 0x5u)) | 0x10u));  // 002ABD63 or byte ptr [eax+0x05], 0x10
loc_002ABD67:
    ua = R32(0x934168u); ub = c.ecx;
    W32(0x934154u, c.ecx);  // 002ABD6D mov [0x00934154], ecx
    if (ua == ub) {  // 002ABD73 jnz 0x002ABD7D
        if (R32(0x93416Cu) == c.ecx) goto loc_002ABD81;  // 002ABD7B jz 0x002ABD81
    }
    W8(c.eax + 0x5u, uint8_t(uint32_t(R8(c.eax + 0x5u)) | 0x20u));  // 002ABD7D or byte ptr [eax+0x05], 0x20
loc_002ABD81:
    ua = R32(0x934180u); ub = c.ecx;
    W32(0x93416Cu, c.ecx);  // 002ABD87 mov [0x0093416C], ecx
    if (ua == ub) {  // 002ABD8D jnz 0x002ABD97
        if (R32(0x934184u) == c.ecx) goto loc_002ABD9A;  // 002ABD95 jz 0x002ABD9A
    }
    W8(c.eax + 0x5u, uint8_t(uint32_t(R8(c.eax + 0x5u)) | (c.edx & 0xFF)));  // 002ABD97 or byte ptr [eax+0x05], dl
loc_002ABD9A:
    ua = R32(0x92EFF0u); ub = c.ecx;
    W32(0x934184u, c.ecx);  // 002ABDA0 mov [0x00934184], ecx
    if (ua == ub) goto loc_002ABDB4;  // 002ABDA6 jz 0x002ABDB4
    if (R32(0x92BDF4u) != c.ecx) goto loc_002ABDB4;  // 002ABDAE jnz 0x002ABDB4
    W8(c.eax + 0x4u, uint8_t(uint32_t(R8(c.eax + 0x4u)) | 0x80u));  // 002ABDB0 or byte ptr [eax+0x04], 0x80
loc_002ABDB4:
    if (R32(0x961770u) != c.ecx) {  // 002ABDBA jz 0x002ABDC0
        W8(c.eax + 0x5u, uint8_t(uint32_t(R8(c.eax + 0x5u)) | 0x4u));  // 002ABDBC or byte ptr [eax+0x05], 0x04
    }
    return Ret(c);  // 002ABDC0 ret
}

// CL_SetLocalSlot (002ABDD0): slot eax (0..5, an error otherwise) of 0x961750 set to ecx (in: EAX)
void CL_SetLocalSlot(X86Context& c) {
    if (int32_t(c.eax) >= 0) {  // 002ABDD2 jl 0x002ABDD9
        if (int32_t(c.eax) < int32_t(0x6u)) goto loc_002ABDE9;  // 002ABDD7 jl 0x002ABDE9
    }
    Push(c, c.eax);  // 002ABDD9 push eax
    Push(c, 0x835170u);  // 002ABDDA push 0x835170
    Push(c, 0x1u);  // 002ABDDF push 0x01
    CallAt(c, 0x002938F0, 0x002ABDE6);  // 002ABDE1 call 0x002938F0
    c.esp = c.esp + 0xCu;  // 002ABDE6 add esp, 0x0C
loc_002ABDE9:
    W32(c.eax * 4 + 0x961750u, c.ecx);  // 002ABDE9 mov [eax*4+0x961750], ecx
    return Ret(c);  // 002ABDF0 ret
}

// CL_AddDeltas (002ABE00): ecx added to the current slot (0x96174C) of 0x96173C and the argument to its 0x961744
// (in: ECX)
void CL_AddDeltas(X86Context& c) {
    c.eax = R32(0x96174Cu);  // 002ABE00 mov eax, [0x0096174C]
    W32(c.eax * 4 + 0x96173Cu, R32(c.eax * 4 + 0x96173Cu) + c.ecx);  // 002ABE05 add [eax*4+0x96173C], ecx
    c.eax = R32(0x96174Cu);  // 002ABE0C mov eax, [0x0096174C]
    c.ecx = R32(c.eax * 4 + 0x961744u);  // 002ABE11 mov ecx, [eax*4+0x961744]
    c.edx = R32(c.esp + 0x4u);  // 002ABE18 mov edx, [esp+0x04]
    c.ecx = c.ecx + c.edx;  // 002ABE1C add ecx, edx
    W32(c.eax * 4 + 0x961744u, c.ecx);  // 002ABE1E mov [eax*4+0x961744], ecx
    return Ret(c);  // 002ABE25 ret
}

// CL_AnalogStickLeanUp_f (002ABE60)
void CL_AnalogStickLeanUp_f(X86Context& c) {
    c.eax = R32(0x929C2Cu);  // 002ABE60 mov eax, [0x00929C2C]
    W32(c.eax + 0x20u, 0x0u);  // 002ABE65 mov dword ptr [eax+0x20], 0x00
    return Ret(c);  // 002ABE6C ret
}

// CL_AnalogStickLeanDown_f (002ABE70)
void CL_AnalogStickLeanDown_f(X86Context& c) {
    c.eax = R32(0x929C2Cu);  // 002ABE70 mov eax, [0x00929C2C]
    W32(c.eax + 0x20u, 0x1u);  // 002ABE75 mov dword ptr [eax+0x20], 0x01
    return Ret(c);  // 002ABE7C ret
}

// CL_KeyState (002ABED0)
// CL_KeyState: the fraction of the frame (0x0092f130 ms) a key button was held: its held milliseconds (taken and
// cleared), plus, while it is still down, the time since its down time (now 0x00947710; all of it when the down
// time is 0), the down time moved to now; clamped to [0x0083eafc, 0x0083eb20] (0 and 1). xmm0 (and xmm1) as the
// game's code leaves them
void CL_KeyState(X86Context& c) {
    uint32_t ua = 0;
    double da = 0, db = 0;
    Push(c, c.ecx);  // 002ABED0 push ecx
    c.ecx = R32(c.eax + 0xCu);  // 002ABED1 mov ecx, [eax+0x0C]
    W32(c.esp, c.ecx);  // 002ABED4 mov [esp], ecx
    c.ecx = R32(c.eax + 0x10u);  // 002ABED7 mov ecx, [eax+0x10]
    ua = c.ecx;
    W32(c.eax + 0xCu, 0x0u);  // 002ABEDC mov dword ptr [eax+0x0C], 0x00
    if (ua == 0) goto loc_002ABF04;  // 002ABEE3 jz 0x002ABF04
    c.ecx = R32(c.eax + 0x8u);  // 002ABEE5 mov ecx, [eax+0x08]
    ua = c.ecx;
    c.edx = R32(0x947710u);  // 002ABEEA mov edx, [0x00947710]
    if (ua == 0) {  // 002ABEF0 jnz 0x002ABEF7
        W32(c.esp, c.edx);  // 002ABEF2 mov [esp], edx
        goto loc_002ABF01;  // 002ABEF5 jmp 0x002ABF01
    }
    Push(c, c.esi);  // 002ABEF7 push esi
    c.esi = c.edx;  // 002ABEF8 mov esi, edx
    c.esi = c.esi - c.ecx;  // 002ABEFA sub esi, ecx
    W32(c.esp + 0x4u, R32(c.esp + 0x4u) + c.esi);  // 002ABEFC add [esp+0x04], esi
    c.esi = Pop(c);  // 002ABF00 pop esi
loc_002ABF01:
    W32(c.eax + 0x8u, c.edx);  // 002ABF01 mov [eax+0x08], edx
loc_002ABF04:
    c.edx = R32(0x92F130u);  // 002ABF04 mov edx, [0x0092F130]
    { uint32_t ea = (uint32_t)(c.esp); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 002ABF0A fild [esp]
    ua = c.edx;
    { uint32_t ea = (uint32_t)(0x92F130u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 002ABF0F fild [0x0092F130]
    if (int32_t(ua) < 0) {  // 002ABF15 jnl 0x002ABF1D
        { uint32_t ea = (uint32_t)(0x83EB2Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002ABF17 fadd [0x0083EB2C]
    }
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, X87Div(d, s)); x87_pop(c); }  // 002ABF1D fdivp st1, st0
    { uint32_t ea = (uint32_t)(c.esp); kernel::G<float>(ea) = (float)ST(c, 0); }  // 002ABF1F fst [esp]
    x87_push(c, double(F(0x83EAFCu)));  // 002ABF22 fld [0x0083EAFC]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 002ABF28 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 002ABF2A fstp st0
    if (da > db) {  // 002ABF2C jbe 0x002ABF33
        c.xmm[0] = X86Xmm{};  // 002ABF2E xorps xmm0, xmm0
        c.ecx = Pop(c);  // 002ABF31 pop ecx
        return Ret(c);  // 002ABF32 ret
    }
    LoadSS(c, 1, R32(c.esp));  // 002ABF33 movss xmm1, dword ptr [esp]
    LoadSS(c, 0, R32(0x83EB20u));  // 002ABF38 movss xmm0, dword ptr [0x0083EB20]
    if (!(c.xmm[1].f[0] > c.xmm[0].f[0])) {  // 002ABF43 jnbe 0x002ABF48
        c.xmm[0] = c.xmm[1];  // 002ABF45 movaps xmm0, xmm1
    }
    c.ecx = Pop(c);  // 002ABF48 pop ecx
    return Ret(c);  // 002ABF49 ret
}

// IN_KeyUp (002ABF50)
// IN_KeyUp: a key lets the button (esi) go; typed without a key both slots and active are cleared. When no key holds
// it any more it stops being active and the time it was held (the up time less the down time, or half the frame
// time 0x0092f130 without an up time) is added to its milliseconds (+0xc)
void IN_KeyUp(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(0x934248u);  // 002ABF50 mov eax, [0x00934248]
    Push(c, c.ebx);  // 002ABF55 push ebx
    c.ebx = 0u;  // 002ABF56 xor ebx, ebx
    if (c.eax <= 0x1u) goto loc_002ABFCE;  // 002ABF5B jbe 0x002ABFCE
    c.eax = R32(0x92DF94u);  // 002ABF5D mov eax, [0x0092DF94]
    if (uint32_t(R8(c.eax)) == (c.ebx & 0xFF)) goto loc_002ABFCE;  // 002ABF64 jz 0x002ABFCE
    Push(c, c.eax);  // 002ABF66 push eax
    CallAt(c, 0x001EEB81, 0x002ABF6C);  // 002ABF67 call 0x001EEB81
    c.ecx = R32(c.esi);  // 002ABF6C mov ecx, [esi]
    c.esp = c.esp + 0x4u;  // 002ABF6E add esp, 0x04
    if (c.ecx == c.eax) {  // 002ABF73 jnz 0x002ABF79
        W32(c.esi, c.ebx);  // 002ABF75 mov [esi], ebx
        goto loc_002ABF85;  // 002ABF77 jmp 0x002ABF85
    }
    if (R32(c.esi + 0x4u) != c.eax) goto loc_002ABFD6;  // 002ABF7C jnz 0x002ABFD6
    ua = c.ecx; ub = c.ebx;
    W32(c.esi + 0x4u, c.ebx);  // 002ABF80 mov [esi+0x04], ebx
    if (ua != ub) goto loc_002ABFD6;  // 002ABF83 jnz 0x002ABFD6
loc_002ABF85:
    if (R32(c.esi + 0x4u) != c.ebx) goto loc_002ABFD6;  // 002ABF88 jnz 0x002ABFD6
    ua = R32(0x934248u); ub = 0x2u;
    W32(c.esi + 0x10u, c.ebx);  // 002ABF91 mov [esi+0x10], ebx
    c.eax = 0x82DFEBu;  // 002ABF94 mov eax, 0x82DFEB
    if (ua > ub) {  // 002ABF99 jbe 0x002ABFA0
        c.eax = R32(0x92DF98u);  // 002ABF9B mov eax, [0x0092DF98]
    }
    Push(c, c.eax);  // 002ABFA0 push eax
    CallAt(c, 0x001EEB81, 0x002ABFA6);  // 002ABFA1 call 0x001EEB81
    c.ecx = R32(c.esi + 0xCu);  // 002ABFA6 mov ecx, [esi+0x0C]
    c.esp = c.esp + 0x4u;  // 002ABFA9 add esp, 0x04
    if (c.eax != c.ebx) {  // 002ABFAE jz 0x002ABFBD
        c.eax = c.eax - R32(c.esi + 0x8u);  // 002ABFB0 sub eax, [esi+0x08]
        c.ecx = c.ecx + c.eax;  // 002ABFB3 add ecx, eax
        W32(c.esi + 0x10u, c.ebx);  // 002ABFB5 mov [esi+0x10], ebx
        W32(c.esi + 0xCu, c.ecx);  // 002ABFB8 mov [esi+0x0C], ecx
        c.ebx = Pop(c);  // 002ABFBB pop ebx
        return Ret(c);  // 002ABFBC ret
    }
    c.eax = R32(0x92F130u);  // 002ABFBD mov eax, [0x0092F130]
    c.eax = c.eax >> 1u;  // 002ABFC2 shr eax, 0x01
    c.ecx = c.ecx + c.eax;  // 002ABFC4 add ecx, eax
    W32(c.esi + 0x10u, c.ebx);  // 002ABFC6 mov [esi+0x10], ebx
    W32(c.esi + 0xCu, c.ecx);  // 002ABFC9 mov [esi+0x0C], ecx
    c.ebx = Pop(c);  // 002ABFCC pop ebx
    return Ret(c);  // 002ABFCD ret
loc_002ABFCE:
    W32(c.esi + 0x4u, c.ebx);  // 002ABFCE mov [esi+0x04], ebx
    W32(c.esi, c.ebx);  // 002ABFD1 mov [esi], ebx
    W32(c.esi + 0x10u, c.ebx);  // 002ABFD3 mov [esi+0x10], ebx
loc_002ABFD6:
    c.ebx = Pop(c);  // 002ABFD6 pop ebx
    return Ret(c);  // 002ABFD7 ret
}

// IN_KeyDown (002ABFE0)
// IN_KeyDown: a key (the first argument; -1 when typed without one) holds the button (esi) down: it takes the
// first free key slot unless it is there already or both are taken; a button not yet active becomes active and
// pressed, its down time the second argument
void IN_KeyDown(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    if (R32(0x934248u) <= 0x1u) goto loc_002ABFFE;  // 002ABFE7 jbe 0x002ABFFE
    c.eax = R32(0x92DF94u);  // 002ABFE9 mov eax, [0x0092DF94]
    if (uint32_t(R8(c.eax)) == 0x0u) goto loc_002ABFFE;  // 002ABFF1 jz 0x002ABFFE
    Push(c, c.eax);  // 002ABFF3 push eax
    CallAt(c, 0x001EEB81, 0x002ABFF9);  // 002ABFF4 call 0x001EEB81
    c.esp = c.esp + 0x4u;  // 002ABFF9 add esp, 0x04
    goto loc_002AC001;  // 002ABFFC jmp 0x002AC001
loc_002ABFFE:
    c.eax = c.eax | 0xFFFFFFFFu;  // 002ABFFE or eax, 0xFFFFFFFF
loc_002AC001:
    c.edx = R32(c.esi);  // 002AC001 mov edx, [esi]
    if (c.eax == c.edx) goto loc_002AC051;  // 002AC005 jz 0x002AC051
    c.ecx = R32(c.esi + 0x4u);  // 002AC007 mov ecx, [esi+0x04]
    if (c.eax == c.ecx) goto loc_002AC051;  // 002AC00C jz 0x002AC051
    if (c.edx == 0) {  // 002AC010 jnz 0x002AC016
        W32(c.esi, c.eax);  // 002AC012 mov [esi], eax
        goto loc_002AC01D;  // 002AC014 jmp 0x002AC01D
    }
    if (c.ecx != 0) goto loc_002AC051;  // 002AC018 jnz 0x002AC051
    W32(c.esi + 0x4u, c.eax);  // 002AC01A mov [esi+0x04], eax
loc_002AC01D:
    c.eax = R32(c.esi + 0x10u);  // 002AC01D mov eax, [esi+0x10]
    if (c.eax != 0) goto loc_002AC051;  // 002AC022 jnz 0x002AC051
    ua = R32(0x934248u); ub = 0x2u;
    c.eax = 0x82DFEBu;  // 002AC02B mov eax, 0x82DFEB
    if (ua > ub) {  // 002AC030 jbe 0x002AC037
        c.eax = R32(0x92DF98u);  // 002AC032 mov eax, [0x0092DF98]
    }
    Push(c, c.eax);  // 002AC037 push eax
    CallAt(c, 0x001EEB81, 0x002AC03D);  // 002AC038 call 0x001EEB81
    c.esp = c.esp + 0x4u;  // 002AC03D add esp, 0x04
    W32(c.esi + 0x8u, c.eax);  // 002AC040 mov [esi+0x08], eax
    W32(c.esi + 0x10u, 0x1u);  // 002AC043 mov dword ptr [esi+0x10], 0x01
    W32(c.esi + 0x14u, 0x1u);  // 002AC04A mov dword ptr [esi+0x14], 0x01
loc_002AC051:
    return Ret(c);  // 002AC051 ret
}

// ColorFromIndex (002AC0C0): the colour of digit al (0..7, else white) from 0x82EA48 into ecx (in: EAX, ECX)
void ColorFromIndex(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    SetLow8(c.eax, (c.eax & 0xFF) - 0x30u);  // 002AC0C0 sub al, 0x30
    ua = (c.eax & 0xFF); ub = 0xAu;
    c.eax = (c.eax & 0xFF);  // 002AC0C4 movzx eax, al
    if (ua >= ub) {  // 002AC0C7 jb 0x002AC0CE
        c.eax = 0x7u;  // 002AC0C9 mov eax, 0x07
    }
    c.eax = (c.eax & 0xFF);  // 002AC0CE movzx eax, al
    if (c.eax < 0x8u) {  // 002AC0D4 jnb 0x002AC0FD
        c.eax = c.eax << 4u;  // 002AC0D6 shl eax, 0x04
        c.edx = R32(c.eax + 0x82EA48u);  // 002AC0D9 mov edx, [eax+0x82EA48]
        W32(c.ecx, c.edx);  // 002AC0DF mov [ecx], edx
        c.edx = R32(c.eax + 0x82EA4Cu);  // 002AC0E1 mov edx, [eax+0x82EA4C]
        W32(c.ecx + 0x4u, c.edx);  // 002AC0E7 mov [ecx+0x04], edx
        c.edx = R32(c.eax + 0x82EA50u);  // 002AC0EA mov edx, [eax+0x82EA50]
        W32(c.ecx + 0x8u, c.edx);  // 002AC0F0 mov [ecx+0x08], edx
        c.eax = R32(c.eax + 0x82EA54u);  // 002AC0F3 mov eax, [eax+0x82EA54]
        W32(c.ecx + 0xCu, c.eax);  // 002AC0F9 mov [ecx+0x0C], eax
        return Ret(c);  // 002AC0FC ret
    }
    LoadSS(c, 0, R32(0x83EB20u));  // 002AC0FD movss xmm0, dword ptr [0x0083EB20]
    W32(c.ecx, c.xmm[0].u[0]);  // 002AC105 movss [ecx], xmm0
    W32(c.ecx + 0x4u, c.xmm[0].u[0]);  // 002AC109 movss [ecx+0x04], xmm0
    W32(c.ecx + 0x8u, c.xmm[0].u[0]);  // 002AC10E movss [ecx+0x08], xmm0
    W32(c.ecx + 0xCu, c.xmm[0].u[0]);  // 002AC113 movss [ecx+0x0C], xmm0
    return Ret(c);  // 002AC118 ret
}

// CL_ResetServerTime (002AC180): in state 2: the server time 0x92F094 copied to 0x9606B0 and 0x9606B4 (an error when
// 0x960160 is 0)
void CL_ResetServerTime(X86Context& c) {
    if (R32(0x92BDF0u) == 0x2u) {  // 002AC187 jnz 0x002AC1B0
        c.eax = R32(0x960160u);  // 002AC189 mov eax, [0x00960160]
        if (c.eax == 0) {  // 002AC190 jnz 0x002AC1A1
            Push(c, 0x8351DCu);  // 002AC192 push 0x8351DC
            Push(c, 0x1u);  // 002AC197 push 0x01
            CallAt(c, 0x002938F0, 0x002AC19E);  // 002AC199 call 0x002938F0
            c.esp = c.esp + 0x8u;  // 002AC19E add esp, 0x08
        }
        c.eax = R32(0x92F094u);  // 002AC1A1 mov eax, [0x0092F094]
        W32(0x9606B0u, c.eax);  // 002AC1A6 mov [0x009606B0], eax
        W32(0x9606B4u, c.eax);  // 002AC1AB mov [0x009606B4], eax
    }
    return Ret(c);  // 002AC1B0 ret
}

// CL_SetStateActiveTime (002AC1C0): the client state set to 2 and the server time copied to 0x9606B0 and 0x9606B4
void CL_SetStateActiveTime(X86Context& c) {
    c.eax = R32(0x92F094u);  // 002AC1C0 mov eax, [0x0092F094]
    W32(0x92BDF0u, 0x2u);  // 002AC1C5 mov dword ptr [0x0092BDF0], 0x02
    W32(0x9606B0u, c.eax);  // 002AC1CF mov [0x009606B0], eax
    W32(0x9606B4u, c.eax);  // 002AC1D4 mov [0x009606B4], eax
    return Ret(c);  // 002AC1D9 ret
}

// CL_SetGlobal961770 (002AC490): eax stored at 0x961770 (in: EAX)
void CL_SetGlobal961770(X86Context& c) {
    W32(0x961770u, c.eax);  // 002AC490 mov [0x00961770], eax
    return Ret(c);  // 002AC495 ret
}

// CL_SetViewParams (002AC4A0): the five floats xmm0 and four arguments stored at 0x961784 (in: XMM0)
void CL_SetViewParams(X86Context& c) {
    W32(0x961784u, c.xmm[0].u[0]);  // 002AC4A0 movss [0x00961784], xmm0
    LoadSS(c, 0, R32(c.esp + 0x4u));  // 002AC4A8 movss xmm0, dword ptr [esp+0x04]
    W32(0x961788u, c.xmm[0].u[0]);  // 002AC4AE movss [0x00961788], xmm0
    LoadSS(c, 0, R32(c.esp + 0x8u));  // 002AC4B6 movss xmm0, dword ptr [esp+0x08]
    W32(0x96178Cu, c.xmm[0].u[0]);  // 002AC4BC movss [0x0096178C], xmm0
    LoadSS(c, 0, R32(c.esp + 0xCu));  // 002AC4C4 movss xmm0, dword ptr [esp+0x0C]
    W32(0x961790u, c.xmm[0].u[0]);  // 002AC4CA movss [0x00961790], xmm0
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 002AC4D2 movss xmm0, dword ptr [esp+0x10]
    W32(0x961794u, c.xmm[0].u[0]);  // 002AC4D8 movss [0x00961794], xmm0
    return Ret(c);  // 002AC4E0 ret
}

// CL_SetBlurParams (002AC4F0): 0x961768, 0x96176C and 0x961774 set to eax, ecx and xmm0 (in: EAX, ECX, XMM0)
void CL_SetBlurParams(X86Context& c) {
    W32(0x961768u, c.eax);  // 002AC4F0 mov [0x00961768], eax
    W32(0x96176Cu, c.ecx);  // 002AC4F5 mov [0x0096176C], ecx
    W32(0x961774u, c.xmm[0].u[0]);  // 002AC4FB movss [0x00961774], xmm0
    return Ret(c);  // 002AC503 ret
}

// CL_GetSnapshot (002AC510)
// CL_GetSnapshot (the number in ecx, out in edx): only the current snapshot (0x0096016c) while it is valid
// (0x009622d0) and its entities not yet overwritten (0x00961738 against 0x00962814, 0x800): its server time, flags,
// entity count and 0x520 bytes of player state and data copied out; a number past the current one is an error
void CL_GetSnapshot(X86Context& c) {
    c.eax = R32(0x96016Cu);  // 002AC510 mov eax, [0x0096016C]
    if (int32_t(c.ecx) > int32_t(c.eax)) {  // 002AC517 jle 0x002AC52D
        Push(c, 0x835310u);  // 002AC519 push 0x835310
        Push(c, 0x1u);  // 002AC51E push 0x01
        CallAt(c, 0x002938F0, 0x002AC525);  // 002AC520 call 0x002938F0
        c.eax = R32(0x96016Cu);  // 002AC525 mov eax, [0x0096016C]
        c.esp = c.esp + 0x8u;  // 002AC52A add esp, 0x08
    }
    c.eax = c.eax - c.ecx;  // 002AC52D sub eax, ecx
    if (int32_t(c.eax) < int32_t(0x1u)) {  // 002AC532 jnl 0x002AC53D
        c.eax = R32(0x9622D0u);  // 002AC534 mov eax, [0x009622D0]
        if (c.eax != 0) goto loc_002AC540;  // 002AC53B jnz 0x002AC540
    }
    c.eax = 0u;  // 002AC53D xor eax, eax
    return Ret(c);  // 002AC53F ret
loc_002AC540:
    c.eax = R32(0x961738u);  // 002AC540 mov eax, [0x00961738]
    Push(c, c.esi);  // 002AC545 push esi
    c.eax = c.eax - R32(0x962814u);  // 002AC546 sub eax, [0x00962814]
    if (int32_t(c.eax) >= int32_t(0x800u)) {  // 002AC551 jl 0x002AC557
        c.eax = 0u;  // 002AC553 xor eax, eax
        c.esi = Pop(c);  // 002AC555 pop esi
        return Ret(c);  // 002AC556 ret
    }
    c.ecx = R32(0x9622D4u);  // 002AC557 mov ecx, [0x009622D4]
    W32(c.edx, c.ecx);  // 002AC55D mov [edx], ecx
    c.eax = R32(0x962818u);  // 002AC55F mov eax, [0x00962818]
    W32(c.edx + 0x538u, c.eax);  // 002AC564 mov [edx+0x538], eax
    c.ecx = R32(0x9622D8u);  // 002AC56A mov ecx, [0x009622D8]
    Push(c, c.edi);  // 002AC570 push edi
    W32(c.edx + 0x4u, c.ecx);  // 002AC571 mov [edx+0x04], ecx
    c.edi = c.edx + 0x10u;  // 002AC574 lea edi, [edx+0x10]
    c.ecx = 0x148u;  // 002AC577 mov ecx, 0x148
    c.esi = 0x9622F0u;  // 002AC57C mov esi, 0x9622F0
    x86_rep_movs(c, kernel::g_base, 4);  // 002AC581 rep movsd
    c.edi = Pop(c);  // 002AC583 pop edi
    c.eax = 0x1u;  // 002AC584 mov eax, 0x01
    c.esi = Pop(c);  // 002AC589 pop esi
    return Ret(c);  // 002AC58A ret
}

// CL_GetPair (002AC590): 0x96016C into ecx's word and 0x960168 into the argument's (in: ECX)
void CL_GetPair(X86Context& c) {
    c.eax = R32(0x96016Cu);  // 002AC590 mov eax, [0x0096016C]
    W32(c.ecx, c.eax);  // 002AC595 mov [ecx], eax
    c.edx = R32(0x960168u);  // 002AC597 mov edx, [0x00960168]
    c.eax = R32(c.esp + 0x4u);  // 002AC59D mov eax, [esp+0x04]
    W32(c.eax, c.edx);  // 002AC5A1 mov [eax], edx
    return Ret(c);  // 002AC5A3 ret
}

// CL_SetViewOrigin (002AC5D0): the vector at eax copied to 0x961798 (in: EAX)
void CL_SetViewOrigin(X86Context& c) {
    LoadSS(c, 0, R32(c.eax));  // 002AC5D0 movss xmm0, dword ptr [eax]
    W32(0x961798u, c.xmm[0].u[0]);  // 002AC5D4 movss [0x00961798], xmm0
    LoadSS(c, 0, R32(c.eax + 0x4u));  // 002AC5DC movss xmm0, dword ptr [eax+0x04]
    W32(0x96179Cu, c.xmm[0].u[0]);  // 002AC5E1 movss [0x0096179C], xmm0
    LoadSS(c, 0, R32(c.eax + 0x8u));  // 002AC5E9 movss xmm0, dword ptr [eax+0x08]
    W32(0x9617A0u, c.xmm[0].u[0]);  // 002AC5EE movss [0x009617A0], xmm0
    return Ret(c);  // 002AC5F6 ret
}

// CL_SetBlurValues (002AC600): the two blur values 0x961778 and 0x96177C set from xmm0 and the argument (in: XMM0)
void CL_SetBlurValues(X86Context& c) {
    W32(0x961778u, c.xmm[0].u[0]);  // 002AC600 movss [0x00961778], xmm0
    LoadSS(c, 0, R32(c.esp + 0x4u));  // 002AC608 movss xmm0, dword ptr [esp+0x04]
    W32(0x96177Cu, c.xmm[0].u[0]);  // 002AC60E movss [0x0096177C], xmm0
    return Ret(c);  // 002AC616 ret
}

// CL_GetGlobal9622AC (002AC620): the word at 0x9622AC
void CL_GetGlobal9622AC(X86Context& c) {
    c.eax = R32(0x9622ACu);  // 002AC620 mov eax, [0x009622AC]
    return Ret(c);  // 002AC625 ret
}

// CL_GetUserCmd (002AC630)
// CL_GetUserCmd (the number in eax, out in edx): one of the last 64 user commands (0x2c bytes each from 0x009617ac;
// the newest 0x009622ac) copied out; 0 for one too old or not positive; a number past the newest is an error
void CL_GetUserCmd(X86Context& c) {
    Push(c, c.esi);  // 002AC630 push esi
    c.esi = c.eax;  // 002AC631 mov esi, eax
    c.eax = R32(0x9622ACu);  // 002AC633 mov eax, [0x009622AC]
    if (int32_t(c.esi) > int32_t(c.eax)) {  // 002AC63A jle 0x002AC652
        Push(c, c.eax);  // 002AC63C push eax
        Push(c, c.esi);  // 002AC63D push esi
        Push(c, 0x835374u);  // 002AC63E push 0x835374
        Push(c, 0x1u);  // 002AC643 push 0x01
        CallAt(c, 0x002938F0, 0x002AC64A);  // 002AC645 call 0x002938F0
        c.eax = R32(0x9622ACu);  // 002AC64A mov eax, [0x009622AC]
        c.esp = c.esp + 0x10u;  // 002AC64F add esp, 0x10
    }
    c.eax = c.eax + 0xFFFFFFC0u;  // 002AC652 add eax, 0xFFFFFFC0
    if (int32_t(c.esi) > int32_t(c.eax)) {  // 002AC657 jle 0x002AC65D
        if (int32_t(c.esi) > 0) goto loc_002AC661;  // 002AC65B jnle 0x002AC661
    }
    c.eax = 0u;  // 002AC65D xor eax, eax
    c.esi = Pop(c);  // 002AC65F pop esi
    return Ret(c);  // 002AC660 ret
loc_002AC661:
    c.esi = c.esi & 0x3Fu;  // 002AC661 and esi, 0x3F
    c.esi = uint32_t(uint32_t(c.esi) * uint32_t(0x2Cu));  // 002AC664 imul esi, esi, 0x2C
    Push(c, c.edi);  // 002AC667 push edi
    c.esi = c.esi + 0x9617ACu;  // 002AC668 add esi, 0x9617AC
    c.ecx = 0xBu;  // 002AC66E mov ecx, 0x0B
    c.edi = c.edx;  // 002AC673 mov edi, edx
    x86_rep_movs(c, kernel::g_base, 4);  // 002AC675 rep movsd
    c.edi = Pop(c);  // 002AC677 pop edi
    c.eax = 0x1u;  // 002AC678 mov eax, 0x01
    c.esi = Pop(c);  // 002AC67D pop esi
    return Ret(c);  // 002AC67E ret
}

// CL_CopyGameState28_2AC680 (002AC680): the 0x28 words at 0x92BEB8 copied to eax (in: EAX)
void CL_CopyGameState28_2AC680(X86Context& c) {
    Push(c, c.esi);  // 002AC680 push esi
    Push(c, c.edi);  // 002AC681 push edi
    c.ecx = 0x28u;  // 002AC682 mov ecx, 0x28
    c.esi = 0x92BEB8u;  // 002AC687 mov esi, 0x92BEB8
    c.edi = c.eax;  // 002AC68C mov edi, eax
    x86_rep_movs(c, kernel::g_base, 4);  // 002AC68E rep movsd
    c.edi = Pop(c);  // 002AC690 pop edi
    c.esi = Pop(c);  // 002AC691 pop esi
    return Ret(c);  // 002AC692 ret
}

// CL_ReturnOne_2AC7D0 (002AC7D0): returns 1
void CL_ReturnOne_2AC7D0(X86Context& c) {
    c.eax = 0x1u;  // 002AC7D0 mov eax, 0x01
    return Ret(c);  // 002AC7D5 ret
}

// CL_ClearFlag20 (002ACAF0): bit 5 of +0x2C of the first word of 0x92EFF4 cleared
void CL_ClearFlag20(X86Context& c) {
    c.eax = R32(0x92EFF4u);  // 002ACAF0 mov eax, [0x0092EFF4]
    c.eax = R32(c.eax);  // 002ACAF5 mov eax, [eax]
    W32(c.eax + 0x2Cu, R32(c.eax + 0x2Cu) & 0xFFFFFFDFu);  // 002ACAF7 and dword ptr [eax+0x2C], 0xFFFFFFDF
    return Ret(c);  // 002ACAFB ret
}

// CL_JoystickMove (002B3E60)
// the pad's moves added to the command (ecx): the speed button (+4 bit 0x10) set by the run mode cvar (0x929c04: 2
// always, 1 never, else when cl_run 0x934c70 equals the speed key 0x933fd0); the frame scale (msec 0x92be90, times
// the run scale 0x93e6b4 while running, times 0.001); the side move (+0x15, from 0x961750) and up move (+0x16,
// 0x961758) added and kept to -128..127; the forward axis (0x961754) added to the forward move (+0x14) the same way,
// or with the look cvar (0x9341b0) turned into pitch (0x961798) by the pitch speed (0x934a60) and the scale
void CL_JoystickMove(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x929C04u);  // 002B3E60 mov eax, [0x00929C04]
    c.eax = R32(c.eax + 0x20u);  // 002B3E65 mov eax, [eax+0x20]
    if (c.eax == 0x1u) goto loc_002B3E87;  // 002B3E6B jz 0x002B3E87
    if (c.eax != 0x2u) {  // 002B3E70 jz 0x002B3E83
        c.edx = R32(0x934C70u);  // 002B3E72 mov edx, [0x00934C70]
        c.eax = R32(c.edx + 0x20u);  // 002B3E78 mov eax, [edx+0x20]
        c.eax = c.eax ^ R32(0x933FD0u);  // 002B3E7B xor eax, [0x00933FD0]
        if (c.eax != 0) goto loc_002B3E87;  // 002B3E81 jnz 0x002B3E87
    }
    W8(c.ecx + 0x4u, uint8_t(uint32_t(R8(c.ecx + 0x4u)) | 0x10u));  // 002B3E83 or byte ptr [ecx+0x04], 0x10
loc_002B3E87:
    c.eax = R32(0x933FD0u);  // 002B3E87 mov eax, [0x00933FD0]
    ua = c.eax;
    c.xmm[0].f[0] = float(int32_t(R32(0x92BE90u)));  // 002B3E8E cvtsi2ss xmm0, [0x0092BE90]
    if (ua != 0) {  // 002B3E96 jz 0x002B3EA3
        c.edx = R32(0x93E6B4u);  // 002B3E98 mov edx, [0x0093E6B4]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.edx + 0x1Cu));  // 002B3E9E mulss xmm0, [edx+0x1C]
    }
    c.eax = uint32_t(int32_t(int8_t(uint32_t(R8(c.ecx + 0x15u)))));  // 002B3EA3 movsx eax, byte ptr [ecx+0x15]
    c.edx = R32(0x961750u);  // 002B3EA7 mov edx, [0x00961750]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EB4Cu));  // 002B3EAD mulss xmm0, [0x0083EB4C]
    c.eax = c.eax + c.edx;  // 002B3EB5 add eax, edx
    if (int32_t(c.eax) < int32_t(0xFFFFFF80u)) {  // 002B3EBA jnl 0x002B3EC0
        SetLow8(c.eax, 0x80u);  // 002B3EBC mov al, 0x80
        goto loc_002B3EC7;  // 002B3EBE jmp 0x002B3EC7
    }
    if (int32_t(c.eax) <= int32_t(0x7Fu)) goto loc_002B3EC7;  // 002B3EC3 jle 0x002B3EC7
    SetLow8(c.eax, 0x7Fu);  // 002B3EC5 mov al, 0x7F
loc_002B3EC7:
    W8(c.ecx + 0x15u, uint8_t((c.eax & 0xFF)));  // 002B3EC7 mov byte ptr [ecx+0x15], al
    c.eax = R32(0x9341B0u);  // 002B3ECA mov eax, [0x009341B0]
    if (c.eax != 0) {  // 002B3ED1 jz 0x002B3EFB
        c.eax = R32(0x934A60u);  // 002B3ED3 mov eax, [0x00934A60]
        c.xmm[1].f[0] = float(int32_t(R32(0x961754u)));  // 002B3ED8 cvtsi2ss xmm1, [0x00961754]
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.eax + 0x1Cu));  // 002B3EE0 mulss xmm1, [eax+0x1C]
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002B3EE5 mulss xmm1, xmm0
        c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(0x961798u));  // 002B3EE9 addss xmm1, [0x00961798]
        W32(0x961798u, c.xmm[1].u[0]);  // 002B3EF1 movss [0x00961798], xmm1
        goto loc_002B3F18;  // 002B3EF9 jmp 0x002B3F18
    }
    c.eax = uint32_t(int32_t(int8_t(uint32_t(R8(c.ecx + 0x14u)))));  // 002B3EFB movsx eax, byte ptr [ecx+0x14]
    c.eax = c.eax + R32(0x961754u);  // 002B3EFF add eax, [0x00961754]
    if (int32_t(c.eax) < int32_t(0xFFFFFF80u)) {  // 002B3F08 jnl 0x002B3F0E
        SetLow8(c.eax, 0x80u);  // 002B3F0A mov al, 0x80
        goto loc_002B3F15;  // 002B3F0C jmp 0x002B3F15
    }
    if (int32_t(c.eax) <= int32_t(0x7Fu)) goto loc_002B3F15;  // 002B3F11 jle 0x002B3F15
    SetLow8(c.eax, 0x7Fu);  // 002B3F13 mov al, 0x7F
loc_002B3F15:
    W8(c.ecx + 0x14u, uint8_t((c.eax & 0xFF)));  // 002B3F15 mov byte ptr [ecx+0x14], al
loc_002B3F18:
    c.eax = uint32_t(int32_t(int8_t(uint32_t(R8(c.ecx + 0x16u)))));  // 002B3F18 movsx eax, byte ptr [ecx+0x16]
    c.eax = c.eax + R32(0x961758u);  // 002B3F1C add eax, [0x00961758]
    if (int32_t(c.eax) < int32_t(0xFFFFFF80u)) {  // 002B3F25 jnl 0x002B3F2D
        SetLow8(c.eax, 0x80u);  // 002B3F27 mov al, 0x80
        W8(c.ecx + 0x16u, uint8_t((c.eax & 0xFF)));  // 002B3F29 mov byte ptr [ecx+0x16], al
        return Ret(c);  // 002B3F2C ret
    }
    if (int32_t(c.eax) > int32_t(0x7Fu)) {  // 002B3F30 jle 0x002B3F34
        SetLow8(c.eax, 0x7Fu);  // 002B3F32 mov al, 0x7F
    }
    W8(c.ecx + 0x16u, uint8_t((c.eax & 0xFF)));  // 002B3F34 mov byte ptr [ecx+0x16], al
    return Ret(c);  // 002B3F37 ret
}

// CL_KeyMove (002B3F40)
// CL_KeyMove: a user command's (cmd) stance bits (+5: 0x40 crouch, 0x80 prone, from the held keys 0x934180 and
// 0x934000, else from the stance cvar 0x927B20; bit 2 set by a held key) and walk bit (+4 0x10, from cl_run 0x929C04,
// or the run key 0x934C70 against 0x933FD0), and its forward, side and up moves (+0x14..+0x16, signed bytes) from
// the movement buttons' held fractions scaled by 0x83ED88 (moves) and 0x83ED84 (strafes); up from the jump buttons
// only while connected (0x9601A4 2 or 3) or with the 0x960240 flags allowing it; down by crouch or prone. Nothing
// written to the moves while the player flags have 0x6000
void CL_KeyMove(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(0x934180u);  // 002B3F40 mov eax, [0x00934180]
    c.esp = c.esp - 0x8u;  // 002B3F45 sub esp, 0x08
    if (c.eax == 0) {  // 002B3F4A jnz 0x002B3F93
        c.eax = R32(0x934000u);  // 002B3F4C mov eax, [0x00934000]
        if (c.eax != 0) goto loc_002B3F9F;  // 002B3F53 jnz 0x002B3F9F
        c.eax = R32(0x927B20u);  // 002B3F55 mov eax, [0x00927B20]
        c.eax = R32(c.eax + 0x20u);  // 002B3F5A mov eax, [eax+0x20]
        c.eax = c.eax - 1u;  // 002B3F5D dec eax
        if (c.eax != 0) {  // 002B3F5E jz 0x002B3F81
            c.eax = c.eax - 1u;  // 002B3F60 dec eax
            if (c.eax != 0) {  // 002B3F61 jz 0x002B3F6F
                SetLow8(c.eax, uint32_t(R8(c.esi + 0x5u)));  // 002B3F63 mov al, byte ptr [esi+0x05]
                SetLow8(c.eax, (c.eax & 0xFF) & 0x3Fu);  // 002B3F66 and al, 0x3F
                W8(c.esi + 0x5u, uint8_t((c.eax & 0xFF)));  // 002B3F68 mov byte ptr [esi+0x05], al
                SetLow8(c.eax, (c.eax & 0xFF) & 0xFDu);  // 002B3F6B and al, 0xFD
                goto loc_002B3FB0;  // 002B3F6D jmp 0x002B3FB0
            }
            SetLow8(c.ecx, uint32_t(R8(c.esi + 0x5u)));  // 002B3F6F mov cl, byte ptr [esi+0x05]
            SetLow8(c.ecx, (c.ecx & 0xFF) & 0x3Fu);  // 002B3F72 and cl, 0x3F
            SetLow8(c.ecx, (c.ecx & 0xFF) | 0x40u);  // 002B3F75 or cl, 0x40
            SetLow8(c.eax, (c.ecx & 0xFF));  // 002B3F78 mov al, cl
            W8(c.esi + 0x5u, uint8_t((c.ecx & 0xFF)));  // 002B3F7A mov byte ptr [esi+0x05], cl
            SetLow8(c.eax, (c.eax & 0xFF) & 0xFDu);  // 002B3F7D and al, 0xFD
            goto loc_002B3FB0;  // 002B3F7F jmp 0x002B3FB0
        }
        SetLow8(c.edx, uint32_t(R8(c.esi + 0x5u)));  // 002B3F81 mov dl, byte ptr [esi+0x05]
        SetLow8(c.edx, (c.edx & 0xFF) & 0x3Fu);  // 002B3F84 and dl, 0x3F
        SetLow8(c.edx, (c.edx & 0xFF) | 0x80u);  // 002B3F87 or dl, 0x80
        SetLow8(c.eax, (c.edx & 0xFF));  // 002B3F8A mov al, dl
        W8(c.esi + 0x5u, uint8_t((c.edx & 0xFF)));  // 002B3F8C mov byte ptr [esi+0x05], dl
        SetLow8(c.eax, (c.eax & 0xFF) & 0xFDu);  // 002B3F8F and al, 0xFD
        goto loc_002B3FB0;  // 002B3F91 jmp 0x002B3FB0
    }
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x5u)));  // 002B3F93 mov al, byte ptr [esi+0x05]
    SetLow8(c.eax, (c.eax & 0xFF) & 0x3Fu);  // 002B3F96 and al, 0x3F
    SetLow8(c.eax, (c.eax & 0xFF) | 0x40u);  // 002B3F98 or al, 0x40
    W8(c.esi + 0x5u, uint8_t((c.eax & 0xFF)));  // 002B3F9A mov byte ptr [esi+0x05], al
    goto loc_002B3FAB;  // 002B3F9D jmp 0x002B3FAB
loc_002B3F9F:
    SetLow8(c.ecx, uint32_t(R8(c.esi + 0x5u)));  // 002B3F9F mov cl, byte ptr [esi+0x05]
    SetLow8(c.ecx, (c.ecx & 0xFF) & 0x3Fu);  // 002B3FA2 and cl, 0x3F
    SetLow8(c.ecx, (c.ecx & 0xFF) | 0x80u);  // 002B3FA5 or cl, 0x80
    W8(c.esi + 0x5u, uint8_t((c.ecx & 0xFF)));  // 002B3FA8 mov byte ptr [esi+0x05], cl
loc_002B3FAB:
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x5u)));  // 002B3FAB mov al, byte ptr [esi+0x05]
    SetLow8(c.eax, (c.eax & 0xFF) | 0x2u);  // 002B3FAE or al, 0x02
loc_002B3FB0:
    c.edx = R32(0x929C04u);  // 002B3FB0 mov edx, [0x00929C04]
    W8(c.esi + 0x5u, uint8_t((c.eax & 0xFF)));  // 002B3FB6 mov byte ptr [esi+0x05], al
    c.eax = R32(c.edx + 0x20u);  // 002B3FB9 mov eax, [edx+0x20]
    if (c.eax == 0x1u) goto loc_002B3FDD;  // 002B3FBF jz 0x002B3FDD
    if (c.eax != 0x2u) {  // 002B3FC4 jz 0x002B3FD6
        c.eax = R32(0x934C70u);  // 002B3FC6 mov eax, [0x00934C70]
        c.ecx = R32(c.eax + 0x20u);  // 002B3FCB mov ecx, [eax+0x20]
        c.ecx = c.ecx ^ R32(0x933FD0u);  // 002B3FCE xor ecx, [0x00933FD0]
        if (c.ecx != 0) goto loc_002B3FDD;  // 002B3FD4 jnz 0x002B3FDD
    }
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x4u)));  // 002B3FD6 mov al, byte ptr [esi+0x04]
    SetLow8(c.eax, (c.eax & 0xFF) | 0x10u);  // 002B3FD9 or al, 0x10
    goto loc_002B3FE2;  // 002B3FDB jmp 0x002B3FE2
loc_002B3FDD:
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x4u)));  // 002B3FDD mov al, byte ptr [esi+0x04]
    SetLow8(c.eax, (c.eax & 0xFF) & 0xEFu);  // 002B3FE0 and al, 0xEF
loc_002B3FE2:
    LoadSS(c, 2, R32(0x83ED88u));  // 002B3FE2 movss xmm2, dword ptr [0x0083ED88]
    LoadSS(c, 3, R32(0x83ED84u));  // 002B3FEA movss xmm3, dword ptr [0x0083ED84]
    Push(c, c.ebx);  // 002B3FF2 push ebx
    W8(c.esi + 0x4u, uint8_t((c.eax & 0xFF)));  // 002B3FF3 mov byte ptr [esi+0x04], al
    c.eax = R32(0x933FB8u);  // 002B3FF6 mov eax, [0x00933FB8]
    Push(c, c.edi);  // 002B3FFB push edi
    c.edi = 0u;  // 002B3FFC xor edi, edi
    ua = c.eax;
    W32(c.esp + 0x8u, c.edi);  // 002B4000 mov [esp+0x08], edi
    if (ua != 0) {  // 002B4004 jz 0x002B4030
        c.eax = 0x933F00u;  // 002B4006 mov eax, 0x933F00
        CallAt(c, 0x002ABED0, 0x002B4010);  // 002B400B call 0x002ABED0
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 002B4010 mulss xmm0, xmm2
        c.eax = 0x933EE8u;  // 002B4014 mov eax, 0x933EE8
        c.edi = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 002B4019 cvttss2si edi, xmm0
        CallAt(c, 0x002ABED0, 0x002B4022);  // 002B401D call 0x002ABED0
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 002B4022 mulss xmm0, xmm3
        c.edx = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 002B4026 cvttss2si edx, xmm0
        c.edi = c.edi + c.edx;  // 002B402A add edi, edx
        W32(c.esp + 0xCu, c.edi);  // 002B402C mov [esp+0x0C], edi
    }
    c.eax = 0x933F90u;  // 002B4030 mov eax, 0x933F90
    CallAt(c, 0x002ABED0, 0x002B403A);  // 002B4035 call 0x002ABED0
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 002B403A mulss xmm0, xmm2
    c.eax = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 002B403E cvttss2si eax, xmm0
    c.edi = c.edi + c.eax;  // 002B4042 add edi, eax
    c.eax = 0x933F78u;  // 002B4044 mov eax, 0x933F78
    CallAt(c, 0x002ABED0, 0x002B404E);  // 002B4049 call 0x002ABED0
    c.eax = R32(0x9601A4u);  // 002B404E mov eax, [0x009601A4]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 002B4053 mulss xmm0, xmm3
    c.ecx = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 002B4057 cvttss2si ecx, xmm0
    c.edi = c.edi + c.ecx;  // 002B405B add edi, ecx
    ua = c.eax; ub = 0x2u;
    W32(c.esp + 0xCu, c.edi);  // 002B4060 mov [esp+0x0C], edi
    c.edi = R32(0x960240u);  // 002B4064 mov edi, [0x00960240]
    if (ua == ub) goto loc_002B4081;  // 002B406A jz 0x002B4081
    if (c.eax == 0x3u) goto loc_002B4081;  // 002B406F jz 0x002B4081
    if ((c.edi & 0x100000u) == 0) goto loc_002B4097;  // 002B4077 jz 0x002B4097
    if ((c.edi & 0x400000u) != 0) goto loc_002B4097;  // 002B407F jnz 0x002B4097
loc_002B4081:
    c.eax = 0x934008u;  // 002B4081 mov eax, 0x934008
    CallAt(c, 0x002ABED0, 0x002B408B);  // 002B4086 call 0x002ABED0
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 002B408B mulss xmm0, xmm2
    c.edx = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 002B408F cvttss2si edx, xmm0
    W32(c.esp + 0x8u, c.edx);  // 002B4093 mov [esp+0x08], edx
loc_002B4097:
    c.eax = 0x933FD8u;  // 002B4097 mov eax, 0x933FD8
    CallAt(c, 0x002ABED0, 0x002B40A1);  // 002B409C call 0x002ABED0
    c.edx = R32(c.esp + 0x8u);  // 002B40A1 mov edx, [esp+0x08]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 002B40A5 mulss xmm0, xmm2
    c.eax = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 002B40A9 cvttss2si eax, xmm0
    c.edx = c.edx + c.eax;  // 002B40AD add edx, eax
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x5u)));  // 002B40AF mov al, byte ptr [esi+0x05]
    ua = (c.eax & 0xFF);
    W32(c.esp + 0x8u, c.edx);  // 002B40B4 mov [esp+0x08], edx
    if (int8_t(ua) < 0) {  // 002B40B8 jns 0x002B40DD
        c.eax = R32(0x934000u);  // 002B40BA mov eax, [0x00934000]
        if (c.eax == 0) goto loc_002B40E1;  // 002B40C1 jz 0x002B40E1
        c.eax = 0x933FF0u;  // 002B40C3 mov eax, 0x933FF0
        CallAt(c, 0x002ABED0, 0x002B40CD);  // 002B40C8 call 0x002ABED0
        c.eax = R32(c.esp + 0x8u);  // 002B40CD mov eax, [esp+0x08]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 002B40D1 mulss xmm0, xmm3
        c.ecx = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 002B40D5 cvttss2si ecx, xmm0
        c.eax = c.eax + c.ecx;  // 002B40D9 add eax, ecx
        goto loc_002B40E8;  // 002B40DB jmp 0x002B40E8
    }
    if (((c.eax & 0xFF) & 0x40u) == 0) goto loc_002B40EC;  // 002B40DF jz 0x002B40EC
loc_002B40E1:
    c.eax = R32(c.esp + 0x8u);  // 002B40E1 mov eax, [esp+0x08]
    c.eax = c.eax - 0x7Fu;  // 002B40E5 sub eax, 0x7F
loc_002B40E8:
    W32(c.esp + 0x8u, c.eax);  // 002B40E8 mov [esp+0x08], eax
loc_002B40EC:
    c.eax = 0x933F18u;  // 002B40EC mov eax, 0x933F18
    CallAt(c, 0x002ABED0, 0x002B40F6);  // 002B40F1 call 0x002ABED0
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 002B40F6 mulss xmm0, xmm2
    c.eax = 0x933F30u;  // 002B40FA mov eax, 0x933F30
    c.ebx = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 002B40FF cvttss2si ebx, xmm0
    CallAt(c, 0x002ABED0, 0x002B4108);  // 002B4103 call 0x002ABED0
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 002B4108 mulss xmm0, xmm3
    c.edx = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 002B410C cvttss2si edx, xmm0
    c.ebx = c.ebx + c.edx;  // 002B4110 add ebx, edx
    if ((c.edi & 0x6000u) != 0) goto loc_002B4164;  // 002B4118 jnz 0x002B4164
    if (int32_t(c.ebx) < int32_t(0xFFFFFF80u)) {  // 002B411D jnl 0x002B4123
        SetLow8(c.eax, 0x80u);  // 002B411F mov al, 0x80
        goto loc_002B412C;  // 002B4121 jmp 0x002B412C
    }
    ua = c.ebx; ub = 0x7Fu;
    SetLow8(c.eax, 0x7Fu);  // 002B4126 mov al, 0x7F
    if (int32_t(ua) > int32_t(ub)) goto loc_002B412C;  // 002B4128 jnle 0x002B412C
    SetLow8(c.eax, (c.ebx & 0xFF));  // 002B412A mov al, bl
loc_002B412C:
    W8(c.esi + 0x14u, uint8_t((c.eax & 0xFF)));  // 002B412C mov byte ptr [esi+0x14], al
    c.eax = R32(c.esp + 0xCu);  // 002B412F mov eax, [esp+0x0C]
    if (int32_t(c.eax) < int32_t(0xFFFFFF80u)) {  // 002B4136 jnl 0x002B413C
        SetLow8(c.eax, 0x80u);  // 002B4138 mov al, 0x80
        goto loc_002B4143;  // 002B413A jmp 0x002B4143
    }
    if (int32_t(c.eax) <= int32_t(0x7Fu)) goto loc_002B4143;  // 002B413F jle 0x002B4143
    SetLow8(c.eax, 0x7Fu);  // 002B4141 mov al, 0x7F
loc_002B4143:
    W8(c.esi + 0x15u, uint8_t((c.eax & 0xFF)));  // 002B4143 mov byte ptr [esi+0x15], al
    c.eax = R32(c.esp + 0x8u);  // 002B4146 mov eax, [esp+0x08]
    if (int32_t(c.eax) < int32_t(0xFFFFFF80u)) {  // 002B414D jnl 0x002B415A
        SetLow8(c.eax, 0x80u);  // 002B414F mov al, 0x80
        c.edi = Pop(c);  // 002B4151 pop edi
        W8(c.esi + 0x16u, uint8_t((c.eax & 0xFF)));  // 002B4152 mov byte ptr [esi+0x16], al
        c.ebx = Pop(c);  // 002B4155 pop ebx
        c.esp = c.esp + 0x8u;  // 002B4156 add esp, 0x08
        return Ret(c);  // 002B4159 ret
    }
    if (int32_t(c.eax) > int32_t(0x7Fu)) {  // 002B415D jle 0x002B4161
        SetLow8(c.eax, 0x7Fu);  // 002B415F mov al, 0x7F
    }
    W8(c.esi + 0x16u, uint8_t((c.eax & 0xFF)));  // 002B4161 mov byte ptr [esi+0x16], al
loc_002B4164:
    c.edi = Pop(c);  // 002B4164 pop edi
    c.ebx = Pop(c);  // 002B4165 pop ebx
    c.esp = c.esp + 0x8u;  // 002B4166 add esp, 0x08
    return Ret(c);  // 002B4169 ret
}

// CL_AdjustAngles (002B4170)
// CL_AdjustAngles: with the pad's look ease on (0x929c28's integer), the look buttons give targets for pitch and yaw
// (0x83eda4 for the first of a pair, 0x83eb68 for the second, times the zoom sensitivity 0x93e6b4 while zoomed,
// 0x933fd0); each look speed (0x98b800) eases towards its target by frametime times a factor
// pow(0x83ed90, |speed - target| * 0x83ed98) clamped to 0x83eb24..0x83ece8, times 0x83eda0 (0x83ed9c when the
// target is 0) and 0x83eb4c, not passing it; then the view angles move by the speeds. Without it, the key buttons
// turn the view directly by cl_yawspeed and cl_pitchspeed times frametime (and the zoom sensitivity).
void CL_AdjustAngles(X86Context& c) {
    uint32_t ua = 0;
    float fa = 0, fb = 0;
    double da = 0, db = 0;
    c.eax = R32(0x929C28u);  // 002B4170 mov eax, [0x00929C28]
    c.ecx = R32(c.eax + 0x20u);  // 002B4175 mov ecx, [eax+0x20]
    c.esp = c.esp - 0x30u;  // 002B4178 sub esp, 0x30
    ua = c.ecx;
    Push(c, c.esi);  // 002B417D push esi
    if (ua == 0) goto loc_002B4522;  // 002B417E jz 0x002B4522
    c.xmm[2] = X86Xmm{};  // 002B4184 xorps xmm2, xmm2
    c.xmm[4] = c.xmm[2];  // 002B4187 movaps xmm4, xmm2
    c.xmm[3] = c.xmm[2];  // 002B418A movaps xmm3, xmm2
    c.eax = 0x933F00u;  // 002B418D mov eax, 0x933F00
    W32(c.esp + 0x30u, c.xmm[2].u[0]);  // 002B4192 movss [esp+0x30], xmm2
    W32(c.esp + 0x2Cu, c.xmm[4].u[0]);  // 002B4198 movss [esp+0x2C], xmm4
    W32(c.esp + 0x28u, c.xmm[3].u[0]);  // 002B419E movss [esp+0x28], xmm3
    CallAt(c, 0x002ABED0, 0x002B41A9);  // 002B41A4 call 0x002ABED0
    LoadSS(c, 5, R32(0x83EDA4u));  // 002B41A9 movss xmm5, dword ptr [0x0083EDA4]
    LoadSS(c, 6, R32(0x83EB68u));  // 002B41B1 movss xmm6, dword ptr [0x0083EB68]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[2].f[0]));  // 002B41BC lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 002B41C0 jnp 0x002B41C7
        c.xmm[4] = c.xmm[5];  // 002B41C2 movaps xmm4, xmm5
        goto loc_002B41DD;  // 002B41C5 jmp 0x002B41DD
    }
    c.eax = 0x933EE8u;  // 002B41C7 mov eax, 0x933EE8
    CallAt(c, 0x002ABED0, 0x002B41D1);  // 002B41CC call 0x002ABED0
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[2].f[0]));  // 002B41D4 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_002B41E3;  // 002B41D8 jnp 0x002B41E3
    c.xmm[4] = c.xmm[6];  // 002B41DA movaps xmm4, xmm6
loc_002B41DD:
    W32(c.esp + 0x2Cu, c.xmm[4].u[0]);  // 002B41DD movss [esp+0x2C], xmm4
loc_002B41E3:
    c.eax = 0x933F48u;  // 002B41E3 mov eax, 0x933F48
    CallAt(c, 0x002ABED0, 0x002B41ED);  // 002B41E8 call 0x002ABED0
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[2].f[0]));  // 002B41F0 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 002B41F4 jnp 0x002B41FB
        c.xmm[3] = c.xmm[5];  // 002B41F6 movaps xmm3, xmm5
        goto loc_002B4211;  // 002B41F9 jmp 0x002B4211
    }
    c.eax = 0x933F60u;  // 002B41FB mov eax, 0x933F60
    CallAt(c, 0x002ABED0, 0x002B4205);  // 002B4200 call 0x002ABED0
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[2].f[0]));  // 002B4208 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_002B4217;  // 002B420C jnp 0x002B4217
    c.xmm[3] = c.xmm[6];  // 002B420E movaps xmm3, xmm6
loc_002B4211:
    W32(c.esp + 0x28u, c.xmm[3].u[0]);  // 002B4211 movss [esp+0x28], xmm3
loc_002B4217:
    c.eax = R32(0x933FD0u);  // 002B4217 mov eax, [0x00933FD0]
    if (c.eax != 0) {  // 002B421E jz 0x002B4252
        c.eax = R32(0x93E6B4u);  // 002B4220 mov eax, [0x0093E6B4]
        LoadSS(c, 0, R32(c.eax + 0x1Cu));  // 002B4225 movss xmm0, dword ptr [eax+0x1C]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 002B422A mulss xmm0, xmm3
        W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 002B422E movss [esp+0x28], xmm0
        LoadSS(c, 0, R32(c.eax + 0x1Cu));  // 002B4234 movss xmm0, dword ptr [eax+0x1C]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 002B4239 mulss xmm0, xmm4
        W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 002B423D movss [esp+0x2C], xmm0
        LoadSS(c, 0, R32(c.eax + 0x1Cu));  // 002B4243 movss xmm0, dword ptr [eax+0x1C]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 002B4248 mulss xmm0, xmm2
        W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 002B424C movss [esp+0x30], xmm0
    }
    Push(c, c.edi);  // 002B4252 push edi
    c.edi = R32(0x92BE90u);  // 002B4253 mov edi, [0x0092BE90]
    c.esi = 0u;  // 002B4259 xor esi, esi
    goto loc_002B4260;  // 002B425B jmp 0x002B4260
loc_002B4260:
    LoadSS(c, 0, R32(c.esp + c.esi * 1 + 0x2Cu));  // 002B4260 movss xmm0, dword ptr [esp+esi*1+0x2C]
    fa = c.xmm[0].f[0]; fb = c.xmm[2].f[0];
    LoadSS(c, 0, R32(0x83EDA0u));  // 002B4269 movss xmm0, dword ptr [0x0083EDA0]
    SetHigh8(c.eax, LahfOf(fa, fb));  // 002B4271 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 002B4275 jp 0x002B427F
        LoadSS(c, 0, R32(0x83ED9Cu));  // 002B4277 movss xmm0, dword ptr [0x0083ED9C]
    }
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 002B427F movss [esp+0x0C], xmm0
    LoadSS(c, 0, R32(c.esp + c.esi * 1 + 0x2Cu));  // 002B4285 movss xmm0, dword ptr [esp+esi*1+0x2C]
    fa = c.xmm[0].f[0]; fb = F(c.esi + 0x98B800u);
    LoadSS(c, 0, R32(c.esi + 0x98B800u));  // 002B4292 movss xmm0, dword ptr [esi+0x98B800]
    if (!(fa > fb)) goto loc_002B43AA;  // 002B429A jbe 0x002B43AA
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + c.esi * 1 + 0x2Cu);  // 002B42A0 subss xmm0, [esp+esi*1+0x2C]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 002B42A6 movss [esp+0x10], xmm0
    c.ecx = R32(c.esp + 0x10u);  // 002B42AC mov ecx, [esp+0x10]
    c.ecx = c.ecx & 0x7FFFFFFFu;  // 002B42B0 and ecx, 0x7FFFFFFF
    W32(c.esp + 0x14u, c.ecx);  // 002B42B6 mov [esp+0x14], ecx
    x87_push(c, double(F(c.esp + 0x14u)));  // 002B42BA fld [esp+0x14]
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 002B42BE movss [esp+0x08], xmm0
    { uint32_t ea = (uint32_t)(0x83ED98u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002B42C4 fmul [0x0083ED98]
    { uint32_t ea = (uint32_t)(0x83ED90u); x87_push(c, kernel::G<double>(ea)); }  // 002B42CA fld [0x0083ED90]
    CallAt(c, 0x001F1A6C, 0x002B42D5);  // 002B42D0 call 0x001F1A6C
    x87_push(c, double(F(0x83EB24u)));  // 002B42D5 fld [0x0083EB24]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 002B42DB fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 002B42DD fstp st0
    if (da > db) {  // 002B42DF jbe 0x002B42EB
        LoadSS(c, 1, R32(0x83EB24u));  // 002B42E1 movss xmm1, dword ptr [0x0083EB24]
        goto loc_002B436A;  // 002B42E9 jmp 0x002B436A
    }
    LoadSS(c, 0, R32(c.esp + 0x8u));  // 002B42EB movss xmm0, dword ptr [esp+0x08]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 002B42F1 movss [esp+0x18], xmm0
    c.edx = R32(c.esp + 0x18u);  // 002B42F7 mov edx, [esp+0x18]
    c.edx = c.edx & 0x7FFFFFFFu;  // 002B42FB and edx, 0x7FFFFFFF
    W32(c.esp + 0x14u, c.edx);  // 002B4301 mov [esp+0x14], edx
    x87_push(c, double(F(c.esp + 0x14u)));  // 002B4305 fld [esp+0x14]
    { uint32_t ea = (uint32_t)(0x83ED98u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002B4309 fmul [0x0083ED98]
    { uint32_t ea = (uint32_t)(0x83ED90u); x87_push(c, kernel::G<double>(ea)); }  // 002B430F fld [0x0083ED90]
    CallAt(c, 0x001F1A6C, 0x002B431A);  // 002B4315 call 0x001F1A6C
    x87_push(c, double(F(0x83ECE8u)));  // 002B431A fld [0x0083ECE8]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 002B4320 fxch st1
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 002B4322 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 002B4324 fstp st0
    if (da > db) {  // 002B4326 jbe 0x002B4332
        LoadSS(c, 1, R32(0x83ECE8u));  // 002B4328 movss xmm1, dword ptr [0x0083ECE8]
        goto loc_002B436A;  // 002B4330 jmp 0x002B436A
    }
    LoadSS(c, 0, R32(c.esp + 0x8u));  // 002B4332 movss xmm0, dword ptr [esp+0x08]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 002B4338 movss [esp+0x1C], xmm0
    c.eax = R32(c.esp + 0x1Cu);  // 002B433E mov eax, [esp+0x1C]
    c.eax = c.eax & 0x7FFFFFFFu;  // 002B4342 and eax, 0x7FFFFFFF
    W32(c.esp + 0x14u, c.eax);  // 002B4347 mov [esp+0x14], eax
    x87_push(c, double(F(c.esp + 0x14u)));  // 002B434B fld [esp+0x14]
    { uint32_t ea = (uint32_t)(0x83ED98u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002B434F fmul [0x0083ED98]
    { uint32_t ea = (uint32_t)(0x83ED90u); x87_push(c, kernel::G<double>(ea)); }  // 002B4355 fld [0x0083ED90]
    CallAt(c, 0x001F1A6C, 0x002B4360);  // 002B435B call 0x001F1A6C
    FstpF(c, c.esp + 0x14u);  // 002B4360 fstp [esp+0x14]
    LoadSS(c, 1, R32(c.esp + 0x14u));  // 002B4364 movss xmm1, dword ptr [esp+0x14]
loc_002B436A:
    c.xmm[0].f[0] = float(int32_t(c.edi));  // 002B436A cvtsi2ss xmm0, edi
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002B436E mulss xmm0, xmm1
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0xCu));  // 002B4372 mulss xmm0, [esp+0x0C]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EB4Cu));  // 002B4378 mulss xmm0, [0x0083EB4C]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esi + 0x98B800u));  // 002B4380 addss xmm0, [esi+0x98B800]
    fa = c.xmm[0].f[0]; fb = F(c.esp + c.esi * 1 + 0x2Cu);
    W32(c.esi + 0x98B800u, c.xmm[0].u[0]);  // 002B438D movss [esi+0x98B800], xmm0
    if (!(fa > fb)) goto loc_002B44C6;  // 002B4395 jbe 0x002B44C6
    c.ecx = R32(c.esp + c.esi * 1 + 0x2Cu);  // 002B439B mov ecx, [esp+esi*1+0x2C]
    W32(c.esi + 0x98B800u, c.ecx);  // 002B439F mov [esi+0x98B800], ecx
    goto loc_002B44C6;  // 002B43A5 jmp 0x002B44C6
loc_002B43AA:
    if (!(c.xmm[0].f[0] > F(c.esp + c.esi * 1 + 0x2Cu))) goto loc_002B44C9;  // 002B43AF jbe 0x002B44C9
    LoadSS(c, 0, R32(c.esi + 0x98B800u));  // 002B43B5 movss xmm0, dword ptr [esi+0x98B800]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + c.esi * 1 + 0x2Cu);  // 002B43BD subss xmm0, [esp+esi*1+0x2C]
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 002B43C3 movss [esp+0x20], xmm0
    c.edx = R32(c.esp + 0x20u);  // 002B43C9 mov edx, [esp+0x20]
    c.edx = c.edx & 0x7FFFFFFFu;  // 002B43CD and edx, 0x7FFFFFFF
    W32(c.esp + 0x14u, c.edx);  // 002B43D3 mov [esp+0x14], edx
    x87_push(c, double(F(c.esp + 0x14u)));  // 002B43D7 fld [esp+0x14]
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 002B43DB movss [esp+0x08], xmm0
    { uint32_t ea = (uint32_t)(0x83ED98u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002B43E1 fmul [0x0083ED98]
    { uint32_t ea = (uint32_t)(0x83ED90u); x87_push(c, kernel::G<double>(ea)); }  // 002B43E7 fld [0x0083ED90]
    CallAt(c, 0x001F1A6C, 0x002B43F2);  // 002B43ED call 0x001F1A6C
    x87_push(c, double(F(0x83EB24u)));  // 002B43F2 fld [0x0083EB24]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 002B43F8 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 002B43FA fstp st0
    if (da > db) {  // 002B43FC jbe 0x002B4408
        LoadSS(c, 0, R32(0x83EB24u));  // 002B43FE movss xmm0, dword ptr [0x0083EB24]
        goto loc_002B4487;  // 002B4406 jmp 0x002B4487
    }
    LoadSS(c, 0, R32(c.esp + 0x8u));  // 002B4408 movss xmm0, dword ptr [esp+0x08]
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 002B440E movss [esp+0x24], xmm0
    c.eax = R32(c.esp + 0x24u);  // 002B4414 mov eax, [esp+0x24]
    c.eax = c.eax & 0x7FFFFFFFu;  // 002B4418 and eax, 0x7FFFFFFF
    W32(c.esp + 0x14u, c.eax);  // 002B441D mov [esp+0x14], eax
    x87_push(c, double(F(c.esp + 0x14u)));  // 002B4421 fld [esp+0x14]
    { uint32_t ea = (uint32_t)(0x83ED98u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002B4425 fmul [0x0083ED98]
    { uint32_t ea = (uint32_t)(0x83ED90u); x87_push(c, kernel::G<double>(ea)); }  // 002B442B fld [0x0083ED90]
    CallAt(c, 0x001F1A6C, 0x002B4436);  // 002B4431 call 0x001F1A6C
    x87_push(c, double(F(0x83ECE8u)));  // 002B4436 fld [0x0083ECE8]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 002B443C fxch st1
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 002B443E fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 002B4440 fstp st0
    if (da > db) {  // 002B4442 jbe 0x002B444E
        LoadSS(c, 0, R32(0x83ECE8u));  // 002B4444 movss xmm0, dword ptr [0x0083ECE8]
        goto loc_002B4487;  // 002B444C jmp 0x002B4487
    }
    LoadSS(c, 0, R32(c.esp + 0x8u));  // 002B444E movss xmm0, dword ptr [esp+0x08]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 002B4454 movss [esp+0x28], xmm0
    c.ecx = R32(c.esp + 0x28u);  // 002B445A mov ecx, [esp+0x28]
    c.ecx = c.ecx & 0x7FFFFFFFu;  // 002B445E and ecx, 0x7FFFFFFF
    W32(c.esp + 0x14u, c.ecx);  // 002B4464 mov [esp+0x14], ecx
    x87_push(c, double(F(c.esp + 0x14u)));  // 002B4468 fld [esp+0x14]
    { uint32_t ea = (uint32_t)(0x83ED98u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002B446C fmul [0x0083ED98]
    { uint32_t ea = (uint32_t)(0x83ED90u); x87_push(c, kernel::G<double>(ea)); }  // 002B4472 fld [0x0083ED90]
    CallAt(c, 0x001F1A6C, 0x002B447D);  // 002B4478 call 0x001F1A6C
    FstpF(c, c.esp + 0x14u);  // 002B447D fstp [esp+0x14]
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 002B4481 movss xmm0, dword ptr [esp+0x14]
loc_002B4487:
    c.xmm[1].f[0] = float(int32_t(c.edi));  // 002B4487 cvtsi2ss xmm1, edi
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002B448B mulss xmm1, xmm0
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esp + 0xCu));  // 002B448F mulss xmm1, [esp+0x0C]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(0x83EB4Cu));  // 002B4495 mulss xmm1, [0x0083EB4C]
    LoadSS(c, 0, R32(c.esi + 0x98B800u));  // 002B449D movss xmm0, dword ptr [esi+0x98B800]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 002B44A5 subss xmm0, xmm1
    LoadSS(c, 1, R32(c.esp + c.esi * 1 + 0x2Cu));  // 002B44A9 movss xmm1, dword ptr [esp+esi*1+0x2C]
    fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
    W32(c.esi + 0x98B800u, c.xmm[0].u[0]);  // 002B44B2 movss [esi+0x98B800], xmm0
    if (!(fa > fb)) goto loc_002B44C6;  // 002B44BA jbe 0x002B44C6
    c.edx = R32(c.esp + c.esi * 1 + 0x2Cu);  // 002B44BC mov edx, [esp+esi*1+0x2C]
    W32(c.esi + 0x98B800u, c.edx);  // 002B44C0 mov [esi+0x98B800], edx
loc_002B44C6:
    c.xmm[2] = X86Xmm{};  // 002B44C6 xorps xmm2, xmm2
loc_002B44C9:
    c.esi = c.esi + 0x4u;  // 002B44C9 add esi, 0x04
    if (int32_t(c.esi) < int32_t(0xCu)) goto loc_002B4260;  // 002B44CF jl 0x002B4260
    LoadSS(c, 1, R32(0x83EB4Cu));  // 002B44D5 movss xmm1, dword ptr [0x0083EB4C]
    c.xmm[0].f[0] = float(int32_t(c.edi));  // 002B44DD cvtsi2ss xmm0, edi
    c.xmm[2] = c.xmm[0];  // 002B44E1 movaps xmm2, xmm0
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(0x98B804u));  // 002B44E4 mulss xmm2, [0x0098B804]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x98B800u));  // 002B44EC mulss xmm0, [0x0098B800]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 002B44F4 mulss xmm2, xmm1
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(0x96179Cu));  // 002B44F8 addss xmm2, [0x0096179C]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002B4500 mulss xmm0, xmm1
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x961798u));  // 002B4504 addss xmm0, [0x00961798]
    c.edi = Pop(c);  // 002B450C pop edi
    W32(0x96179Cu, c.xmm[2].u[0]);  // 002B450D movss [0x0096179C], xmm2
    W32(0x961798u, c.xmm[0].u[0]);  // 002B4515 movss [0x00961798], xmm0
    c.esi = Pop(c);  // 002B451D pop esi
    c.esp = c.esp + 0x30u;  // 002B451E add esp, 0x30
    return Ret(c);  // 002B4521 ret
loc_002B4522:
    c.eax = R32(0x933FD0u);  // 002B4522 mov eax, [0x00933FD0]
    ua = c.eax;
    c.xmm[2].f[0] = float(int32_t(R32(0x92BE90u)));  // 002B4529 cvtsi2ss xmm2, [0x0092BE90]
    if (ua != 0) {  // 002B4531 jz 0x002B453D
        c.eax = R32(0x93E6B4u);  // 002B4533 mov eax, [0x0093E6B4]
        c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(c.eax + 0x1Cu));  // 002B4538 mulss xmm2, [eax+0x1C]
    }
    c.eax = R32(0x933FB8u);  // 002B453D mov eax, [0x00933FB8]
    ua = c.eax;
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(0x83EB4Cu));  // 002B4544 mulss xmm2, [0x0083EB4C]
    if (ua == 0) {  // 002B454C jnz 0x002B459A
        c.esi = R32(0x929B1Cu);  // 002B454E mov esi, [0x00929B1C]
        c.eax = 0x933F00u;  // 002B4554 mov eax, 0x933F00
        CallAt(c, 0x002ABED0, 0x002B455E);  // 002B4559 call 0x002ABED0
        LoadSS(c, 3, R32(0x96179Cu));  // 002B455E movss xmm3, dword ptr [0x0096179C]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 002B4566 mulss xmm0, xmm2
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esi + 0x1Cu));  // 002B456A mulss xmm0, [esi+0x1C]
        c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[0].f[0];  // 002B456F subss xmm3, xmm0
        c.eax = 0x933EE8u;  // 002B4573 mov eax, 0x933EE8
        W32(0x96179Cu, c.xmm[3].u[0]);  // 002B4578 movss [0x0096179C], xmm3
        CallAt(c, 0x002ABED0, 0x002B4585);  // 002B4580 call 0x002ABED0
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 002B4585 mulss xmm0, xmm2
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esi + 0x1Cu));  // 002B4589 mulss xmm0, [esi+0x1C]
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 002B458E addss xmm0, xmm3
        W32(0x96179Cu, c.xmm[0].u[0]);  // 002B4592 movss [0x0096179C], xmm0
    }
    c.esi = R32(0x934A60u);  // 002B459A mov esi, [0x00934A60]
    c.eax = 0x933F48u;  // 002B45A0 mov eax, 0x933F48
    CallAt(c, 0x002ABED0, 0x002B45AA);  // 002B45A5 call 0x002ABED0
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esi + 0x1Cu));  // 002B45AA mulss xmm0, [esi+0x1C]
    LoadSS(c, 3, R32(0x961798u));  // 002B45AF movss xmm3, dword ptr [0x00961798]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 002B45B7 mulss xmm0, xmm2
    c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[0].f[0];  // 002B45BB subss xmm3, xmm0
    c.eax = 0x933F60u;  // 002B45BF mov eax, 0x933F60
    W32(0x961798u, c.xmm[3].u[0]);  // 002B45C4 movss [0x00961798], xmm3
    CallAt(c, 0x002ABED0, 0x002B45D1);  // 002B45CC call 0x002ABED0
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esi + 0x1Cu));  // 002B45D1 mulss xmm0, [esi+0x1C]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 002B45D6 mulss xmm0, xmm2
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 002B45DA addss xmm0, xmm3
    W32(0x961798u, c.xmm[0].u[0]);  // 002B45DE movss [0x00961798], xmm0
    c.esi = Pop(c);  // 002B45E6 pop esi
    c.esp = c.esp + 0x30u;  // 002B45E7 add esp, 0x30
    return Ret(c);  // 002B45EA ret
}

// IN_ForwardUp (002B4610): IN_KeyUp of the button 0x934038
void IN_ForwardUp(X86Context& c) {
    Push(c, c.esi);  // 002B4610 push esi
    c.esi = 0x934038u;  // 002B4611 mov esi, 0x934038
    CallAt(c, 0x002ABF50, 0x002B461B);  // 002B4616 call 0x002ABF50
    c.esi = Pop(c);  // 002B461B pop esi
    return Ret(c);  // 002B461C ret
}

// IN_ForwardDown (002B4620): IN_KeyDown of the button 0x934038
void IN_ForwardDown(X86Context& c) {
    Push(c, c.esi);  // 002B4620 push esi
    c.esi = 0x934038u;  // 002B4621 mov esi, 0x934038
    CallAt(c, 0x002ABFE0, 0x002B462B);  // 002B4626 call 0x002ABFE0
    c.esi = Pop(c);  // 002B462B pop esi
    return Ret(c);  // 002B462C ret
}

// IN_BackUp (002B4630): IN_KeyUp of the button 0x934188
void IN_BackUp(X86Context& c) {
    Push(c, c.esi);  // 002B4630 push esi
    c.esi = 0x934188u;  // 002B4631 mov esi, 0x934188
    CallAt(c, 0x002ABF50, 0x002B463B);  // 002B4636 call 0x002ABF50
    c.esi = Pop(c);  // 002B463B pop esi
    return Ret(c);  // 002B463C ret
}

// IN_BackDown (002B4640): IN_KeyDown of the button 0x934188
void IN_BackDown(X86Context& c) {
    Push(c, c.esi);  // 002B4640 push esi
    c.esi = 0x934188u;  // 002B4641 mov esi, 0x934188
    CallAt(c, 0x002ABFE0, 0x002B464B);  // 002B4646 call 0x002ABFE0
    c.esi = Pop(c);  // 002B464B pop esi
    return Ret(c);  // 002B464C ret
}

// CL_ShutdownCGame (002B4910)
// CL_ShutdownCGame: the cgame-running flag (8 in 0x0092bdf4) cleared; a running cgame VM told to shut down
// (command 1), its 0x8c bytes cleared, 0x0095f514 and the VM pointer zeroed. eax as the game's code leaves it
void CL_ShutdownCGame(X86Context& c) {
    uint32_t ua = 0;
    c.ecx = R32(0x92BDF4u);  // 002B4910 mov ecx, [0x0092BDF4]
    c.edx = R32(0x93F7F8u);  // 002B4916 mov edx, [0x0093F7F8]
    c.ecx = c.ecx & 0xFFFFFFF7u;  // 002B491C and ecx, 0xFFFFFFF7
    ua = c.edx;
    W32(0x92BDF4u, c.ecx);  // 002B4921 mov [0x0092BDF4], ecx
    if (ua != 0) {  // 002B4927 jz 0x002B4959
        Push(c, 0x1u);  // 002B4929 push 0x01
        CallAt(c, 0x002A84E0, 0x002B4930);  // 002B492B call 0x002A84E0
        c.eax = R32(0x93F7F8u);  // 002B4930 mov eax, [0x0093F7F8]
        Push(c, 0x8Cu);  // 002B4935 push 0x8C
        Push(c, 0x0u);  // 002B493A push 0x00
        Push(c, c.eax);  // 002B493C push eax
        CallAt(c, 0x002971A0, 0x002B4942);  // 002B493D call 0x002971A0
        c.esp = c.esp + 0x10u;  // 002B4942 add esp, 0x10
        W32(0x95F514u, 0x0u);  // 002B4945 mov dword ptr [0x0095F514], 0x00
        W32(0x93F7F8u, 0x0u);  // 002B494F mov dword ptr [0x0093F7F8], 0x00
    }
    return Ret(c);  // 002B4959 ret
}

// Field_CharEvent (002C77D0): Q3's Field_CharEvent for the field (eax) and character (ebx): ctrl-v nothing, ctrl-c
// clears, backspace, ctrl-a and ctrl-e move, printable characters inserted or overstruck (0x92858C), 255 at most
// (in: EAX, ECX, EBX)
void Field_CharEvent(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 002C77D0 push ebp
    Push(c, c.esi);  // 002C77D1 push esi
    c.esi = c.eax;  // 002C77D2 mov esi, eax
    Push(c, c.edi);  // 002C77D4 push edi
    c.edi = c.esi + 0x1Cu;  // 002C77D5 lea edi, [esi+0x1C]
    c.eax = c.edi;  // 002C77D8 mov eax, edi
    c.edx = c.eax + 0x1u;  // 002C77DA lea edx, [eax+0x01]
    // 002C77DD lea ecx, [ecx] (filler)
loc_002C77E0:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 002C77E0 mov cl, byte ptr [eax]
    c.eax = c.eax + 1u;  // 002C77E2 inc eax
    if ((c.ecx & 0xFF) != 0) goto loc_002C77E0;  // 002C77E5 jnz 0x002C77E0
    c.eax = c.eax - c.edx;  // 002C77E7 sub eax, edx
    ua = c.ebx; ub = 0x16u;
    c.ebp = c.eax;  // 002C77EC mov ebp, eax
    if (ua == ub) goto loc_002C78C4;  // 002C77EE jz 0x002C78C4
    if (c.ebx == 0x3u) {  // 002C77F7 jnz 0x002C7817
        c.eax = 0u;  // 002C77F9 xor eax, eax
        c.ecx = 0x40u;  // 002C77FB mov ecx, 0x40
        x86_rep_stos(c, kernel::g_base, 4);  // 002C7800 rep stosd
        W32(c.esi, c.eax);  // 002C7802 mov [esi], eax
        W32(c.esi + 0x4u, c.eax);  // 002C7804 mov [esi+0x04], eax
        W32(c.esi + 0x8u, 0x100u);  // 002C7807 mov dword ptr [esi+0x08], 0x100
        CallAt(c, 0x002C1E00, 0x002C7813);  // 002C780E call 0x002C1E00
        c.edi = Pop(c);  // 002C7813 pop edi
        c.esi = Pop(c);  // 002C7814 pop esi
        c.ebp = Pop(c);  // 002C7815 pop ebp
        return Ret(c);  // 002C7816 ret
    }
    if (c.ebx == 0x8u) {  // 002C781A jnz 0x002C784A
        c.eax = R32(c.esi);  // 002C781C mov eax, [esi]
        if (int32_t(c.eax) <= 0) goto loc_002C78C4;  // 002C7820 jle 0x002C78C4
        c.ebp = c.ebp - c.eax;  // 002C7826 sub ebp, eax
        c.ebp = c.ebp + 1u;  // 002C7828 inc ebp
        Push(c, c.ebp);  // 002C7829 push ebp
        c.ecx = c.eax + c.esi * 1 + 0x1Cu;  // 002C782A lea ecx, [eax+esi*1+0x1C]
        Push(c, c.ecx);  // 002C782E push ecx
        c.edx = c.eax + c.esi * 1 + 0x1Bu;  // 002C782F lea edx, [eax+esi*1+0x1B]
        Push(c, c.edx);  // 002C7833 push edx
        CallAt(c, 0x001EF0C0, 0x002C7839);  // 002C7834 call 0x001EF0C0
        c.eax = R32(c.esi);  // 002C7839 mov eax, [esi]
        c.esp = c.esp + 0xCu;  // 002C783B add esp, 0x0C
        c.eax = c.eax - 1u;  // 002C783E dec eax
        W32(c.esi, c.eax);  // 002C783F mov [esi], eax
        CallAt(c, 0x002C1E00, 0x002C7846);  // 002C7841 call 0x002C1E00
        c.edi = Pop(c);  // 002C7846 pop edi
        c.esi = Pop(c);  // 002C7847 pop esi
        c.ebp = Pop(c);  // 002C7848 pop ebp
        return Ret(c);  // 002C7849 ret
    }
    if (c.ebx == 0x1u) {  // 002C784D jnz 0x002C7860
        c.edi = Pop(c);  // 002C784F pop edi
        W32(c.esi, 0x0u);  // 002C7850 mov dword ptr [esi], 0x00
        W32(c.esi + 0x4u, 0x0u);  // 002C7856 mov dword ptr [esi+0x04], 0x00
        c.esi = Pop(c);  // 002C785D pop esi
        c.ebp = Pop(c);  // 002C785E pop ebp
        return Ret(c);  // 002C785F ret
    }
    if (c.ebx == 0x5u) {  // 002C7863 jnz 0x002C7870
        W32(c.esi, c.ebp);  // 002C7865 mov [esi], ebp
        CallAt(c, 0x002C1E00, 0x002C786C);  // 002C7867 call 0x002C1E00
        c.edi = Pop(c);  // 002C786C pop edi
        c.esi = Pop(c);  // 002C786D pop esi
        c.ebp = Pop(c);  // 002C786E pop ebp
        return Ret(c);  // 002C786F ret
    }
    if (int32_t(c.ebx) < int32_t(0x20u)) goto loc_002C78C9;  // 002C7873 jl 0x002C78C9
    c.eax = R32(0x92858Cu);  // 002C7875 mov eax, [0x0092858C]
    if (c.eax != 0) {  // 002C787C jz 0x002C788D
        c.eax = R32(c.esi);  // 002C787E mov eax, [esi]
        if (c.eax == 0xFFu) goto loc_002C78C9;  // 002C7885 jz 0x002C78C9
        W8(c.eax + c.esi * 1 + 0x1Cu, uint8_t((c.ebx & 0xFF)));  // 002C7887 mov byte ptr [eax+esi*1+0x1C], bl
        goto loc_002C78B5;  // 002C788B jmp 0x002C78B5
    }
    if (c.ebp == 0xFFu) goto loc_002C78C9;  // 002C7893 jz 0x002C78C9
    c.eax = R32(c.esi);  // 002C7895 mov eax, [esi]
    c.ecx = c.ebp;  // 002C7897 mov ecx, ebp
    c.ecx = c.ecx - c.eax;  // 002C7899 sub ecx, eax
    c.ecx = c.ecx + 1u;  // 002C789B inc ecx
    Push(c, c.ecx);  // 002C789C push ecx
    c.edx = c.eax + c.esi * 1 + 0x1Cu;  // 002C789D lea edx, [eax+esi*1+0x1C]
    Push(c, c.edx);  // 002C78A1 push edx
    c.eax = c.eax + c.esi * 1 + 0x1Du;  // 002C78A2 lea eax, [eax+esi*1+0x1D]
    Push(c, c.eax);  // 002C78A6 push eax
    CallAt(c, 0x001EF0C0, 0x002C78AC);  // 002C78A7 call 0x001EF0C0
    c.ecx = R32(c.esi);  // 002C78AC mov ecx, [esi]
    c.esp = c.esp + 0xCu;  // 002C78AE add esp, 0x0C
    W8(c.ecx + c.esi * 1 + 0x1Cu, uint8_t((c.ebx & 0xFF)));  // 002C78B1 mov byte ptr [ecx+esi*1+0x1C], bl
loc_002C78B5:
    c.eax = R32(c.esi);  // 002C78B5 mov eax, [esi]
    c.eax = c.eax + 1u;  // 002C78B7 inc eax
    c.ebp = c.ebp + 1u;  // 002C78B8 inc ebp
    ua = c.eax; ub = c.ebp;
    W32(c.esi, c.eax);  // 002C78BB mov [esi], eax
    if (ua != ub) goto loc_002C78C4;  // 002C78BD jnz 0x002C78C4
    W8(c.eax + c.esi * 1 + 0x1Cu, uint8_t(0x0u));  // 002C78BF mov byte ptr [eax+esi*1+0x1C], 0x00
loc_002C78C4:
    CallAt(c, 0x002C1E00, 0x002C78C9);  // 002C78C4 call 0x002C1E00
loc_002C78C9:
    c.edi = Pop(c);  // 002C78C9 pop edi
    c.esi = Pop(c);  // 002C78CA pop esi
    c.ebp = Pop(c);  // 002C78CB pop ebp
    return Ret(c);  // 002C78CC ret
}

// Subtitle_Draw (0030FCA0)
// Subtitle_Draw: with subtitles on (0x8dce68) and a first line (0x95f474) shown while the time (0x92708c) has
// reached its start (0x926e74), that line and then the second (0x95f470), if any
void Subtitle_Draw(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 0030FCA0 push ecx
    SetLow8(c.eax, uint32_t(R8(0x8DCE68u)));  // 0030FCA1 mov al, byte ptr [0x008DCE68]
    if ((c.eax & 0xFF) == 0) goto loc_0030FDA3;  // 0030FCA8 jz 0x0030FDA3
    c.edx = R32(0x95F474u);  // 0030FCAE mov edx, [0x0095F474]
    if (c.edx == 0) goto loc_0030FDA3;  // 0030FCB6 jz 0x0030FDA3
    LoadSS(c, 0, R32(0x92708Cu));  // 0030FCBC movss xmm0, dword ptr [0x0092708C]
    if (!(c.xmm[0].f[0] >= F(0x926E74u))) goto loc_0030FDA3;  // 0030FCCB jb 0x0030FDA3
    c.ecx = R32(0x95F8E0u);  // 0030FCD1 mov ecx, [0x0095F8E0]
    { uint32_t ea = (uint32_t)(0x926E2Cu); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 0030FCD7 fild [0x00926E2C]
    c.eax = 0u;  // 0030FCDD xor eax, eax
    ua = uint32_t(R16(0x926E78u)); ub = (c.eax & 0xFFFF);
    Push(c, c.edx);  // 0030FCE6 push edx
    SetLow8(c.eax, (ua != ub) ? 1u : 0u);  // 0030FCE7 setnz al
    Push(c, 0x3F800000u);  // 0030FCEA push 0x3F800000
    Push(c, 0x3F800000u);  // 0030FCEF push 0x3F800000
    c.eax = c.eax - 1u;  // 0030FCF4 dec eax
    c.eax = c.eax & 0xE0FFFF00u;  // 0030FCF5 and eax, 0xE0FFFF00
    Push(c, c.eax);  // 0030FCFA push eax
    c.eax = R32(0x926E2Cu);  // 0030FCFB mov eax, [0x00926E2C]
    ua = c.eax;
    Push(c, 0x0u);  // 0030FD02 push 0x00
    if (int32_t(ua) < 0) {  // 0030FD04 jnl 0x0030FD0C
        { uint32_t ea = (uint32_t)(0x83EB2Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0030FD06 fadd [0x0083EB2C]
    }
    c.edx = R32(0x926E80u);  // 0030FD0C mov edx, [0x00926E80]
    c.esp = c.esp - 0x8u;  // 0030FD12 sub esp, 0x08
    ua = c.edx;
    FstpF(c, c.esp + 0x4u);  // 0030FD17 fstp [esp+0x04]
    { uint32_t ea = (uint32_t)(0x926E80u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 0030FD1B fild [0x00926E80]
    if (int32_t(ua) < 0) {  // 0030FD21 jnl 0x0030FD29
        { uint32_t ea = (uint32_t)(0x83EB2Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0030FD23 fadd [0x0083EB2C]
    }
    FstpF(c, c.esp);  // 0030FD29 fstp [esp]
    Push(c, c.ecx);  // 0030FD2C push ecx
    CallAt(c, 0x00066490, 0x0030FD32);  // 0030FD2D call 0x00066490
    c.eax = R32(0x95F470u);  // 0030FD32 mov eax, [0x0095F470]
    c.esp = c.esp + 0x20u;  // 0030FD37 add esp, 0x20
    if (c.eax == 0) goto loc_0030FDA3;  // 0030FD3C jz 0x0030FDA3
    c.edx = R32(0x95F8E0u);  // 0030FD3E mov edx, [0x0095F8E0]
    { uint32_t ea = (uint32_t)(0x927088u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 0030FD44 fild [0x00927088]
    c.ecx = 0u;  // 0030FD4A xor ecx, ecx
    ua = uint32_t(R16(0x926E40u)); ub = (c.ecx & 0xFFFF);
    Push(c, c.eax);  // 0030FD53 push eax
    c.eax = R32(0x927088u);  // 0030FD54 mov eax, [0x00927088]
    SetLow8(c.ecx, (ua != ub) ? 1u : 0u);  // 0030FD59 setnz cl
    Push(c, 0x3F800000u);  // 0030FD5C push 0x3F800000
    Push(c, 0x3F800000u);  // 0030FD61 push 0x3F800000
    c.ecx = c.ecx - 1u;  // 0030FD66 dec ecx
    c.ecx = c.ecx & 0xE0FFFF00u;  // 0030FD67 and ecx, 0xE0FFFF00
    ua = c.eax;
    Push(c, c.ecx);  // 0030FD6F push ecx
    Push(c, 0x0u);  // 0030FD70 push 0x00
    if (int32_t(ua) < 0) {  // 0030FD72 jnl 0x0030FD7A
        { uint32_t ea = (uint32_t)(0x83EB2Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0030FD74 fadd [0x0083EB2C]
    }
    c.ecx = R32(0x926E28u);  // 0030FD7A mov ecx, [0x00926E28]
    c.esp = c.esp - 0x8u;  // 0030FD80 sub esp, 0x08
    ua = c.ecx;
    FstpF(c, c.esp + 0x4u);  // 0030FD85 fstp [esp+0x04]
    { uint32_t ea = (uint32_t)(0x926E28u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 0030FD89 fild [0x00926E28]
    if (int32_t(ua) < 0) {  // 0030FD8F jnl 0x0030FD97
        { uint32_t ea = (uint32_t)(0x83EB2Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0030FD91 fadd [0x0083EB2C]
    }
    FstpF(c, c.esp);  // 0030FD97 fstp [esp]
    Push(c, c.edx);  // 0030FD9A push edx
    CallAt(c, 0x00066490, 0x0030FDA0);  // 0030FD9B call 0x00066490
    c.esp = c.esp + 0x20u;  // 0030FDA0 add esp, 0x20
loc_0030FDA3:
    c.ecx = Pop(c);  // 0030FDA3 pop ecx
    return Ret(c);  // 0030FDA4 ret
}

// CL_PauseForDialog (0032DEC0)
// CL_PauseForDialog: a dialog (ecx) opened, the game kept running or not (dl). A dialog of mode (+0xc) below 0 takes
// the developer setting in bit 0 of its flags (+0x20); a paused dialog that is not of mode 1 sets bit 1 for mode 0 and
// clears it otherwise. Its +0xc is called with "paused"; then, unless developer is set or a level runs (0x95f8f8) with
// the flag 0x95f918, cl_paused is set
void CL_PauseForDialog(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.ecx + 0xCu);  // 0032DEC0 mov eax, [ecx+0x0C]
    ua = c.eax;
    Push(c, c.ebx);  // 0032DEC5 push ebx
    if (int32_t(ua) >= 0) goto loc_0032DEE5;  // 0032DEC6 jnl 0x0032DEE5
    Push(c, c.esi);  // 0032DEC8 push esi
    c.esi = R32(0x93FCD8u);  // 0032DEC9 mov esi, [0x0093FCD8]
    c.ebx = R32(c.esi + 0x20u);  // 0032DECF mov ebx, [esi+0x20]
    ua = c.ebx;
    SetLow8(c.ebx, uint32_t(R8(c.ecx + 0x20u)));  // 0032DED4 mov bl, byte ptr [ecx+0x20]
    c.esi = Pop(c);  // 0032DED7 pop esi
    if (ua != 0) {  // 0032DED8 jz 0x0032DEDF
        SetLow8(c.ebx, (c.ebx & 0xFF) | 0x1u);  // 0032DEDA or bl, 0x01
        goto loc_0032DEE2;  // 0032DEDD jmp 0x0032DEE2
    }
    SetLow8(c.ebx, (c.ebx & 0xFF) & 0xFEu);  // 0032DEDF and bl, 0xFE
loc_0032DEE2:
    W8(c.ecx + 0x20u, uint8_t((c.ebx & 0xFF)));  // 0032DEE2 mov byte ptr [ecx+0x20], bl
loc_0032DEE5:
    if ((c.edx & 0xFF) != 0) goto loc_0032DEFE;  // 0032DEE7 jnz 0x0032DEFE
    if (c.eax == 0x1u) goto loc_0032DEFE;  // 0032DEEC jz 0x0032DEFE
    ua = c.eax;
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x20u)));  // 0032DEF0 mov al, byte ptr [ecx+0x20]
    if (ua == 0) {  // 0032DEF3 jnz 0x0032DEF9
        SetLow8(c.eax, (c.eax & 0xFF) | 0x2u);  // 0032DEF5 or al, 0x02
        goto loc_0032DEFB;  // 0032DEF7 jmp 0x0032DEFB
    }
    SetLow8(c.eax, (c.eax & 0xFF) & 0xFDu);  // 0032DEF9 and al, 0xFD
loc_0032DEFB:
    W8(c.ecx + 0x20u, uint8_t((c.eax & 0xFF)));  // 0032DEFB mov byte ptr [ecx+0x20], al
loc_0032DEFE:
    c.eax = R32(c.ecx);  // 0032DEFE mov eax, [ecx]
    c.ebx = 0u;  // 0032DF00 xor ebx, ebx
    SetLow8(c.ebx, ((c.edx & 0xFF) == 0) ? 1u : 0u);  // 0032DF04 setz bl
    Push(c, c.ebx);  // 0032DF07 push ebx
    CallAt(c, R32(c.eax + 0xCu), 0x0032DF0B);  // 0032DF08 call [eax+0x0C]
    c.ecx = R32(0x93FCD8u);  // 0032DF0B mov ecx, [0x0093FCD8]
    c.eax = R32(c.ecx + 0x20u);  // 0032DF11 mov eax, [ecx+0x20]
    ua = c.eax;
    c.ebx = Pop(c);  // 0032DF16 pop ebx
    if (ua != 0) goto loc_0032DF3F;  // 0032DF17 jnz 0x0032DF3F
    c.eax = R32(0x95F8F8u);  // 0032DF19 mov eax, [0x0095F8F8]
    if (c.eax != 0) {  // 0032DF20 jz 0x0032DF2B
        SetLow8(c.eax, uint32_t(R8(0x95F918u)));  // 0032DF22 mov al, byte ptr [0x0095F918]
        if ((c.eax & 0xFF) != 0) goto loc_0032DF3F;  // 0032DF29 jnz 0x0032DF3F
    }
    Push(c, 0x1u);  // 0032DF2B push 0x01
    Push(c, 0x82E058u);  // 0032DF2D push 0x82E058
    Push(c, 0x82CA00u);  // 0032DF32 push 0x82CA00
    CallAt(c, 0x0029C030, 0x0032DF3C);  // 0032DF37 call 0x0029C030
    c.esp = c.esp + 0xCu;  // 0032DF3C add esp, 0x0C
loc_0032DF3F:
    return Ret(c);  // 0032DF3F ret
}

// CL_UpdatePauseOverlay (0032DF90)
// CL_UpdatePauseOverlay: the pause overlay's update with the frame time: a closing overlay (+0x44 bit 3) closes the
// dialogs (+0xc of the dialog manager, -1) and, unless the manager is busy (+0x20 bit 0), unpauses (0x2B6BA0 with
// 0x95F4C4) and sets cl_paused (0x82CA00) to "0"; the manager's bit 2 cleared. Its four pictures shown (+0x34, 1)
// once its fade (+0x40) is exactly 0 while open (bit 2); a fade below 0 runs up by the time. Its slide (+0x3c) runs
// up to 0 (bit 0) or down to +0x38 (bit 1) by the time / 0x83EB94 * 0x83EC9C, the background's alpha (+0xc vtable
// +0x8c, with +0x34) set from it. Its two texts (+0x28, +0x2c) black over a game (0x95F8F8), else white; the second
// set by a tail call with the colour in the time's own argument slot
void CL_UpdatePauseOverlay(X86Context& c) {
    uint32_t ua = 0;
    float fa = 0, fb = 0;
    c.eax = 0u;  // 0032DF90 xor eax, eax
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x44u)));  // 0032DF92 mov al, byte ptr [esi+0x44]
    c.eax = c.eax >> 3u;  // 0032DF95 shr eax, 0x03
    if (((c.eax & 0xFF) & 0x1u) != 0) {  // 0032DF9A jz 0x0032DFD5
        c.ecx = R32(0x95F900u);  // 0032DF9C mov ecx, [0x0095F900]
        c.edx = R32(c.ecx);  // 0032DFA2 mov edx, [ecx]
        Push(c, c.edi);  // 0032DFA4 push edi
        Push(c, 0xFFFFFFFFu);  // 0032DFA5 push 0xFFFFFFFF
        c.edi = c.ecx;  // 0032DFA7 mov edi, ecx
        CallAt(c, R32(c.edx + 0xCu), 0x0032DFAC);  // 0032DFA9 call [edx+0x0C]
        if ((uint32_t(R8(c.edi + 0x20u)) & 0x1u) == 0) {  // 0032DFB0 jnz 0x0032DFD0
            c.eax = R32(0x95F4C4u);  // 0032DFB2 mov eax, [0x0095F4C4]
            CallAt(c, 0x002B6BA0, 0x0032DFBC);  // 0032DFB7 call 0x002B6BA0
            Push(c, 0x1u);  // 0032DFBC push 0x01
            Push(c, 0x82E098u);  // 0032DFBE push 0x82E098
            Push(c, 0x82CA00u);  // 0032DFC3 push 0x82CA00
            CallAt(c, 0x0029C030, 0x0032DFCD);  // 0032DFC8 call 0x0029C030
            c.esp = c.esp + 0xCu;  // 0032DFCD add esp, 0x0C
        }
        W8(c.edi + 0x20u, uint8_t(uint32_t(R8(c.edi + 0x20u)) & 0xFBu));  // 0032DFD0 and byte ptr [edi+0x20], 0xFB
        c.edi = Pop(c);  // 0032DFD4 pop edi
    }
    LoadSS(c, 0, R32(c.esi + 0x40u));  // 0032DFD5 movss xmm0, dword ptr [esi+0x40]
    c.xmm[1] = X86Xmm{};  // 0032DFDA xorps xmm1, xmm1
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[1].f[0]));  // 0032DFE0 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0032E01C;  // 0032DFE4 jp 0x0032E01C
    c.eax = 0u;  // 0032DFE6 xor eax, eax
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x44u)));  // 0032DFE8 mov al, byte ptr [esi+0x44]
    c.eax = c.eax >> 2u;  // 0032DFEB shr eax, 0x02
    if (((c.eax & 0xFF) & 0x1u) == 0) goto loc_0032E01C;  // 0032DFF0 jz 0x0032E01C
    c.ecx = R32(c.esi);  // 0032DFF2 mov ecx, [esi]
    c.edx = R32(c.ecx);  // 0032DFF4 mov edx, [ecx]
    Push(c, 0x1u);  // 0032DFF6 push 0x01
    CallAt(c, R32(c.edx + 0x34u), 0x0032DFFB);  // 0032DFF8 call [edx+0x34]
    c.ecx = R32(c.esi + 0x4u);  // 0032DFFB mov ecx, [esi+0x04]
    c.eax = R32(c.ecx);  // 0032DFFE mov eax, [ecx]
    Push(c, 0x1u);  // 0032E000 push 0x01
    CallAt(c, R32(c.eax + 0x34u), 0x0032E005);  // 0032E002 call [eax+0x34]
    c.ecx = R32(c.esi + 0x8u);  // 0032E005 mov ecx, [esi+0x08]
    c.edx = R32(c.ecx);  // 0032E008 mov edx, [ecx]
    Push(c, 0x1u);  // 0032E00A push 0x01
    CallAt(c, R32(c.edx + 0x34u), 0x0032E00F);  // 0032E00C call [edx+0x34]
    c.ecx = R32(c.esi + 0xCu);  // 0032E00F mov ecx, [esi+0x0C]
    c.eax = R32(c.ecx);  // 0032E012 mov eax, [ecx]
    Push(c, 0x1u);  // 0032E014 push 0x01
    CallAt(c, R32(c.eax + 0x34u), 0x0032E019);  // 0032E016 call [eax+0x34]
    c.xmm[1] = X86Xmm{};  // 0032E019 xorps xmm1, xmm1
loc_0032E01C:
    fa = c.xmm[1].f[0]; fb = F(c.esi + 0x40u);
    LoadSS(c, 0, R32(c.esp + 0x4u));  // 0032E020 movss xmm0, dword ptr [esp+0x04]
    if (fa > fb) {  // 0032E026 jbe 0x0032E036
        LoadSS(c, 2, R32(c.esi + 0x40u));  // 0032E028 movss xmm2, dword ptr [esi+0x40]
        c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 0032E02D addss xmm2, xmm0
        W32(c.esi + 0x40u, c.xmm[2].u[0]);  // 0032E031 movss [esi+0x40], xmm2
    }
    SetLow8(c.ecx, uint32_t(R8(c.esi + 0x44u)));  // 0032E036 mov cl, byte ptr [esi+0x44]
    c.edx = uint32_t(int32_t(int8_t((c.ecx & 0xFF))));  // 0032E039 movsx edx, cl
    c.eax = c.edx;  // 0032E03C mov eax, edx
    c.eax = c.eax >> 2u;  // 0032E03E shr eax, 0x02
    SetLow8(c.eax, (c.eax & 0xFF) & 0x1u);  // 0032E041 and al, 0x01
    if ((c.eax & 0xFF) == 0) goto loc_0032E076;  // 0032E043 jz 0x0032E076
    if (((c.ecx & 0xFF) & 0x1u) == 0) goto loc_0032E076;  // 0032E048 jz 0x0032E076
    if (!(c.xmm[1].f[0] > F(c.esi + 0x3Cu))) goto loc_0032E076;  // 0032E04E jbe 0x0032E076
    c.xmm[0].f[0] = c.xmm[0].f[0] / F(0x83EB94u);  // 0032E050 divss xmm0, [0x0083EB94]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EC9Cu));  // 0032E058 mulss xmm0, [0x0083EC9C]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esi + 0x3Cu));  // 0032E060 addss xmm0, [esi+0x3C]
    fa = c.xmm[0].f[0]; fb = c.xmm[1].f[0];
    W32(c.esi + 0x3Cu, c.xmm[0].u[0]);  // 0032E068 movss [esi+0x3C], xmm0
    if (!(fa > fb)) goto loc_0032E0B5;  // 0032E06D jbe 0x0032E0B5
    W32(c.esi + 0x3Cu, c.xmm[1].u[0]);  // 0032E06F movss [esi+0x3C], xmm1
    goto loc_0032E0B5;  // 0032E074 jmp 0x0032E0B5
loc_0032E076:
    if ((c.eax & 0xFF) == 0) goto loc_0032E0E9;  // 0032E078 jz 0x0032E0E9
    c.edx = c.edx >> 1u;  // 0032E07A shr edx, 0x01
    if (((c.edx & 0xFF) & 0x1u) == 0) goto loc_0032E0E9;  // 0032E07F jz 0x0032E0E9
    LoadSS(c, 1, R32(c.esi + 0x3Cu));  // 0032E081 movss xmm1, dword ptr [esi+0x3C]
    if (!(c.xmm[1].f[0] > F(c.esi + 0x38u))) goto loc_0032E0E9;  // 0032E08A jbe 0x0032E0E9
    c.xmm[0].f[0] = c.xmm[0].f[0] / F(0x83EB94u);  // 0032E08C divss xmm0, [0x0083EB94]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EC9Cu));  // 0032E094 mulss xmm0, [0x0083EC9C]
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 0032E09C subss xmm1, xmm0
    LoadSS(c, 0, R32(c.esi + 0x38u));  // 0032E0A0 movss xmm0, dword ptr [esi+0x38]
    fa = c.xmm[0].f[0]; fb = c.xmm[1].f[0];
    W32(c.esi + 0x3Cu, c.xmm[1].u[0]);  // 0032E0A8 movss [esi+0x3C], xmm1
    if (!(fa > fb)) goto loc_0032E0B5;  // 0032E0AD jbe 0x0032E0B5
    c.ecx = R32(c.esi + 0x38u);  // 0032E0AF mov ecx, [esi+0x38]
    W32(c.esi + 0x3Cu, c.ecx);  // 0032E0B2 mov [esi+0x3C], ecx
loc_0032E0B5:
    LoadSS(c, 0, R32(c.esi + 0x3Cu));  // 0032E0B5 movss xmm0, dword ptr [esi+0x3C]
    c.xmm[0].f[0] = c.xmm[0].f[0] / F(c.esi + 0x38u);  // 0032E0BA divss xmm0, [esi+0x38]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EF98u));  // 0032E0BF mulss xmm0, [0x0083EF98]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EF94u));  // 0032E0C7 addss xmm0, [0x0083EF94]
    c.ecx = R32(c.esi + 0xCu);  // 0032E0CF mov ecx, [esi+0x0C]
    c.edx = R32(c.ecx);  // 0032E0D2 mov edx, [ecx]
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 0032E0D4 movss [esp+0x04], xmm0
    c.eax = R32(c.esp + 0x4u);  // 0032E0DA mov eax, [esp+0x04]
    Push(c, c.eax);  // 0032E0DE push eax
    c.eax = R32(c.esi + 0x34u);  // 0032E0DF mov eax, [esi+0x34]
    Push(c, c.eax);  // 0032E0E2 push eax
    CallAt(c, R32(c.edx + 0x8Cu), 0x0032E0E9);  // 0032E0E3 call [edx+0x8C]
loc_0032E0E9:
    c.eax = R32(0x95F8F8u);  // 0032E0E9 mov eax, [0x0095F8F8]
    ua = c.eax;
    c.ecx = R32(c.esi + 0x28u);  // 0032E0F0 mov ecx, [esi+0x28]
    c.edx = R32(c.ecx);  // 0032E0F3 mov edx, [ecx]
    Push(c, c.ebx);  // 0032E0F5 push ebx
    SetLow8(c.ebx, 0xFFu);  // 0032E0F6 mov bl, 0xFF
    W8(c.esp + 0xBu, uint8_t((c.ebx & 0xFF)));  // 0032E0F8 mov byte ptr [esp+0x0B], bl
    if (ua != 0) {  // 0032E0FC jz 0x0032E13F
        W8(c.esp + 0x8u, uint8_t(0x0u));  // 0032E0FE mov byte ptr [esp+0x08], 0x00
        W8(c.esp + 0x9u, uint8_t(0x0u));  // 0032E103 mov byte ptr [esp+0x09], 0x00
        W8(c.esp + 0xAu, uint8_t(0x0u));  // 0032E108 mov byte ptr [esp+0x0A], 0x00
        c.eax = R32(c.esp + 0x8u);  // 0032E10D mov eax, [esp+0x08]
        Push(c, c.eax);  // 0032E111 push eax
        CallAt(c, R32(c.edx + 0x90u), 0x0032E118);  // 0032E112 call [edx+0x90]
        c.ecx = R32(c.esi + 0x2Cu);  // 0032E118 mov ecx, [esi+0x2C]
        c.edx = R32(c.ecx);  // 0032E11B mov edx, [ecx]
        W8(c.esp + 0xBu, uint8_t((c.ebx & 0xFF)));  // 0032E11D mov byte ptr [esp+0x0B], bl
        W8(c.esp + 0x8u, uint8_t(0x0u));  // 0032E121 mov byte ptr [esp+0x08], 0x00
        W8(c.esp + 0x9u, uint8_t(0x0u));  // 0032E126 mov byte ptr [esp+0x09], 0x00
        W8(c.esp + 0xAu, uint8_t(0x0u));  // 0032E12B mov byte ptr [esp+0x0A], 0x00
        c.eax = R32(c.esp + 0x8u);  // 0032E130 mov eax, [esp+0x08]
        c.ebx = Pop(c);  // 0032E134 pop ebx
        W32(c.esp + 0x4u, c.eax);  // 0032E135 mov [esp+0x04], eax
        return Jump(c, R32(c.edx + 0x90u));  // 0032E139 jmp [edx+0x90]
    }
    W8(c.esp + 0x8u, uint8_t((c.ebx & 0xFF)));  // 0032E13F mov byte ptr [esp+0x08], bl
    W8(c.esp + 0x9u, uint8_t((c.ebx & 0xFF)));  // 0032E143 mov byte ptr [esp+0x09], bl
    W8(c.esp + 0xAu, uint8_t((c.ebx & 0xFF)));  // 0032E147 mov byte ptr [esp+0x0A], bl
    c.eax = R32(c.esp + 0x8u);  // 0032E14B mov eax, [esp+0x08]
    Push(c, c.eax);  // 0032E14F push eax
    CallAt(c, R32(c.edx + 0x90u), 0x0032E156);  // 0032E150 call [edx+0x90]
    c.ecx = R32(c.esi + 0x2Cu);  // 0032E156 mov ecx, [esi+0x2C]
    c.edx = R32(c.ecx);  // 0032E159 mov edx, [ecx]
    W8(c.esp + 0x8u, uint8_t((c.ebx & 0xFF)));  // 0032E15B mov byte ptr [esp+0x08], bl
    W8(c.esp + 0x9u, uint8_t((c.ebx & 0xFF)));  // 0032E15F mov byte ptr [esp+0x09], bl
    W8(c.esp + 0xAu, uint8_t((c.ebx & 0xFF)));  // 0032E163 mov byte ptr [esp+0x0A], bl
    W8(c.esp + 0xBu, uint8_t((c.ebx & 0xFF)));  // 0032E167 mov byte ptr [esp+0x0B], bl
    c.eax = R32(c.esp + 0x8u);  // 0032E16B mov eax, [esp+0x08]
    c.ebx = Pop(c);  // 0032E16F pop ebx
    W32(c.esp + 0x4u, c.eax);  // 0032E170 mov [esp+0x04], eax
    return Jump(c, R32(c.edx + 0x90u));  // 0032E174 jmp [edx+0x90]
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(00292EE0) { decomp::exact::Key_TranslateButtonName(ctx); }
DECOMP_FUNC(002B2C60) { decomp::exact::SCR_DrawSmallChar(ctx); }
DECOMP_FUNC(002B31F0) { decomp::exact::CL_ShellExecute_URL_f(ctx); }
DECOMP_FUNC(002B32B0) { decomp::exact::CL_ForwardToServer_f(ctx); }
DECOMP_FUNC(002B3370) { decomp::exact::Key_Bindlist_f(ctx); }
DECOMP_FUNC(002B49A0) { decomp::exact::Persistent_SetValue(ctx); }
DECOMP_FUNC(00331030) { decomp::exact::CL_ExecControllerConfig(ctx); }
DECOMP_FUNC(00331F70) { decomp::exact::SCR_UpdateLoadingSubtitle(ctx); }
DECOMP_FUNC(00220D00) { decomp::exact::Pad_GetActiveField20(ctx); }
DECOMP_FUNC(00220D30) { decomp::exact::Live_ReturnTrue_220D30(ctx); }
DECOMP_FUNC(00220D40) { decomp::exact::Pad_GetOtherField50(ctx); }
DECOMP_FUNC(00220D70) { decomp::exact::Live_ReturnTrue_220D70(ctx); }
DECOMP_FUNC(00220D80) { decomp::exact::Live_ClearFlag_8DD120(ctx); }
DECOMP_FUNC(00220D90) { decomp::exact::Live_EmptyUnused_220D90(ctx); }
DECOMP_FUNC(00220DA0) { decomp::exact::Live_EmptyUnused_220DA0(ctx); }
DECOMP_FUNC(00220DB0) { decomp::exact::Live_EmptyUnused_220DB0(ctx); }
DECOMP_FUNC(00220F20) { decomp::exact::Live_EmptyUnused_220F20(ctx); }
DECOMP_FUNC(00220F30) { decomp::exact::Live_EmptyUnused_220F30(ctx); }
DECOMP_FUNC(00220F40) { decomp::exact::Live_ReturnFalse_220F40(ctx); }
DECOMP_FUNC(00220F50) { decomp::exact::Live_ReturnFalse_220F50(ctx); }
DECOMP_FUNC(00220F60) { decomp::exact::Live_EmptyUnused_220F60(ctx); }
DECOMP_FUNC(00220F70) { decomp::exact::Live_Stub_220F70(ctx); }
DECOMP_FUNC(00220F80) { decomp::exact::Live_Stub_220F80(ctx); }
DECOMP_FUNC(00220F90) { decomp::exact::Live_Stub_220F90(ctx); }
DECOMP_FUNC(00220FA0) { decomp::exact::Live_ReturnZero_220FA0(ctx); }
DECOMP_FUNC(00220FB0) { decomp::exact::Live_ReturnZero_220FB0(ctx); }
DECOMP_FUNC(002AB550) { decomp::exact::CL_EmptyUnused_2AB550(ctx); }
DECOMP_FUNC(002AB700) { decomp::exact::CL_EmptyUnused_2AB700(ctx); }
DECOMP_FUNC(002AB790) { decomp::exact::CL_EmptyUnused_2AB790(ctx); }
DECOMP_FUNC(002AB7A0) { decomp::exact::CL_SetPair(ctx); }
DECOMP_FUNC(002AB7B0) { decomp::exact::CL_Disconnect_f(ctx); }
DECOMP_FUNC(002AB8D0) { decomp::exact::CL_AddReliableCommand(ctx); }
DECOMP_FUNC(002AB900) { decomp::exact::CL_SetGlobal92BDF8(ctx); }
DECOMP_FUNC(002AB910) { decomp::exact::CL_SetGlobal92BDFC(ctx); }
DECOMP_FUNC(002AB960) { decomp::exact::Key_GetBindingName(ctx); }
DECOMP_FUNC(002ABA80) { decomp::exact::Key_GetBindingFlags(ctx); }
DECOMP_FUNC(002ABAA0) { decomp::exact::Key_SetOverstrikeMode(ctx); }
DECOMP_FUNC(002ABAB0) { decomp::exact::Key_GetOverstrikeMode(ctx); }
DECOMP_FUNC(002ABAC0) { decomp::exact::CL_ReturnZero_2ABAC0(ctx); }
DECOMP_FUNC(002ABAD0) { decomp::exact::CL_EmptyUnused_2ABAD0(ctx); }
DECOMP_FUNC(002ABAE0) { decomp::exact::CL_EmptyUnused_2ABAE0(ctx); }
DECOMP_FUNC(002ABAF0) { decomp::exact::IN_ClearKeyButtons(ctx); }
DECOMP_FUNC(002ABB10) { decomp::exact::CL_NotLoading(ctx); }
DECOMP_FUNC(002ABC00) { decomp::exact::CL_SetPendingView(ctx); }
DECOMP_FUNC(002ABC30) { decomp::exact::CL_CmdButtons(ctx); }
DECOMP_FUNC(002ABDD0) { decomp::exact::CL_SetLocalSlot(ctx); }
DECOMP_FUNC(002ABE00) { decomp::exact::CL_AddDeltas(ctx); }
DECOMP_FUNC(002ABE60) { decomp::exact::CL_AnalogStickLeanUp_f(ctx); }
DECOMP_FUNC(002ABE70) { decomp::exact::CL_AnalogStickLeanDown_f(ctx); }
DECOMP_FUNC(002ABED0) { decomp::exact::CL_KeyState(ctx); }
DECOMP_FUNC(002ABF50) { decomp::exact::IN_KeyUp(ctx); }
DECOMP_FUNC(002ABFE0) { decomp::exact::IN_KeyDown(ctx); }
DECOMP_FUNC(002AC0C0) { decomp::exact::ColorFromIndex(ctx); }
DECOMP_FUNC(002AC180) { decomp::exact::CL_ResetServerTime(ctx); }
DECOMP_FUNC(002AC1C0) { decomp::exact::CL_SetStateActiveTime(ctx); }
DECOMP_FUNC(002AC490) { decomp::exact::CL_SetGlobal961770(ctx); }
DECOMP_FUNC(002AC4A0) { decomp::exact::CL_SetViewParams(ctx); }
DECOMP_FUNC(002AC4F0) { decomp::exact::CL_SetBlurParams(ctx); }
DECOMP_FUNC(002AC510) { decomp::exact::CL_GetSnapshot(ctx); }
DECOMP_FUNC(002AC590) { decomp::exact::CL_GetPair(ctx); }
DECOMP_FUNC(002AC5D0) { decomp::exact::CL_SetViewOrigin(ctx); }
DECOMP_FUNC(002AC600) { decomp::exact::CL_SetBlurValues(ctx); }
DECOMP_FUNC(002AC620) { decomp::exact::CL_GetGlobal9622AC(ctx); }
DECOMP_FUNC(002AC630) { decomp::exact::CL_GetUserCmd(ctx); }
DECOMP_FUNC(002AC680) { decomp::exact::CL_CopyGameState28_2AC680(ctx); }
DECOMP_FUNC(002AC7D0) { decomp::exact::CL_ReturnOne_2AC7D0(ctx); }
DECOMP_FUNC(002ACAF0) { decomp::exact::CL_ClearFlag20(ctx); }
DECOMP_FUNC(002B3E60) { decomp::exact::CL_JoystickMove(ctx); }
DECOMP_FUNC(002B3F40) { decomp::exact::CL_KeyMove(ctx); }
DECOMP_FUNC(002B4170) { decomp::exact::CL_AdjustAngles(ctx); }
DECOMP_FUNC(002B4610) { decomp::exact::IN_ForwardUp(ctx); }
DECOMP_FUNC(002B4620) { decomp::exact::IN_ForwardDown(ctx); }
DECOMP_FUNC(002B4630) { decomp::exact::IN_BackUp(ctx); }
DECOMP_FUNC(002B4640) { decomp::exact::IN_BackDown(ctx); }
DECOMP_FUNC(002B4910) { decomp::exact::CL_ShutdownCGame(ctx); }
DECOMP_FUNC(002C77D0) { decomp::exact::Field_CharEvent(ctx); }
DECOMP_FUNC(0030FCA0) { decomp::exact::Subtitle_Draw(ctx); }
DECOMP_FUNC(0032DEC0) { decomp::exact::CL_PauseForDialog(ctx); }
DECOMP_FUNC(0032DF90) { decomp::exact::CL_UpdatePauseOverlay(ctx); }
