// script/g_script: functions written register for register, with the calls, the stack and the registers as the game leaves them.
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

// BroScr_MortarGroupShuffledLoop (00170A90): (the mortars, the notify that ends it, the waits) a group of mortars that goes off over and over: their order shuffled (IntArray_SwapPairs), and each one set off by its thread with a random wait after it
void BroScr_MortarGroupShuffledLoop(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00170A90 push 0xFFFFFFFF
    Push(c, 0x36EAD3u);  // 00170A92 push 0x36EAD3
    c.eax = R32(c.fs_base);  // 00170A97 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00170A9D push eax
    W32(c.fs_base, c.esp);  // 00170A9E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x9Cu;  // 00170AA5 sub esp, 0x9C
    Push(c, c.ebx);  // 00170AAB push ebx
    Push(c, c.ebp);  // 00170AAC push ebp
    Push(c, c.esi);  // 00170AAD push esi
    Push(c, c.edi);  // 00170AAE push edi
    c.edi = 0u;  // 00170AAF xor edi, edi
    W32(c.esp + 0xB4u, c.edi);  // 00170AB1 mov [esp+0xB4], edi
    W32(c.esp + 0x10u, c.edi);  // 00170AB8 mov [esp+0x10], edi
    W32(c.esp + 0x14u, c.edi);  // 00170ABC mov [esp+0x14], edi
    W32(c.esp + 0x18u, c.edi);  // 00170AC0 mov [esp+0x18], edi
    W32(c.esp + 0x78u, c.edi);  // 00170AC4 mov [esp+0x78], edi
    W32(c.esp + 0x7Cu, c.edi);  // 00170AC8 mov [esp+0x7C], edi
    W32(c.esp + 0x80u, c.edi);  // 00170ACC mov [esp+0x80], edi
    LoadSS(c, 0, R32(0x922EACu));  // 00170AD3 movss xmm0, dword ptr [0x00922EAC]
    c.ecx = R32(c.esp + 0xCCu);  // 00170ADB mov ecx, [esp+0xCC]
    ua = c.ecx; ub = R32(0x922EB4u);
    W8(c.esp + 0xB4u, uint8_t(0x2u));  // 00170AE8 mov byte ptr [esp+0xB4], 0x02
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 00170AF0 movss [esp+0x48], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00170AF6 movss [esp+0x30], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00170AFC movss [esp+0x40], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00170B02 movss [esp+0x38], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00170B08 movss [esp+0x24], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00170B0E movss [esp+0x2C], xmm0
    if (ua == ub) goto loc_00170B33;  // 00170B14 jz 0x00170B33
    c.eax = R32(0x922EE0u);  // 00170B16 mov eax, [0x00922EE0]
    if (c.eax != c.edi) {  // 00170B1D jz 0x00170B24
        c.eax = c.eax + 0x4u;  // 00170B1F add eax, 0x04
        goto loc_00170B26;  // 00170B22 jmp 0x00170B26
    }
    c.eax = 0u;  // 00170B24 xor eax, eax
loc_00170B26:
    c.eax = R32(c.eax);  // 00170B26 mov eax, [eax]
    Push(c, c.ecx);  // 00170B28 push ecx
    Push(c, c.eax);  // 00170B29 push eax
    CallAt(c, R32(0x922188u), 0x00170B30);  // 00170B2A call [0x00922188]
    c.esp = c.esp + 0x8u;  // 00170B30 add esp, 0x08
loc_00170B33:
    c.ebx = R32(c.esp + 0xC8u);  // 00170B33 mov ebx, [esp+0xC8]
    c.esi = 0u;  // 00170B3A xor esi, esi
    if (int32_t(c.ebx) <= int32_t(c.edi)) goto loc_00170BAE;  // 00170B3E jle 0x00170BAE
    c.ebp = R32(c.esp + 0xC0u);  // 00170B40 mov ebp, [esp+0xC0]
loc_00170B49:
    if (c.esi < c.ebx) goto loc_00170B6D;  // cmp esi, ebx; 00170B49 jb 0x00170B6D
    c.eax = c.esi + 0x1u;  // 00170B4B lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 00170B4E lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 00170B51 push ecx
    Push(c, c.eax);  // 00170B52 push eax
    c.ecx = c.esp + 0xC8u;  // 00170B53 lea ecx, [esp+0xC8]
    CallAt(c, 0x00015A90, 0x00170B5F);  // 00170B5A call 0x00015A90
    c.ebp = R32(c.esp + 0xC0u);  // 00170B5F mov ebp, [esp+0xC0]
    c.ebx = R32(c.esp + 0xC8u);  // 00170B66 mov ebx, [esp+0xC8]
loc_00170B6D:
    c.edi = R32(c.ebp + c.esi * 4);  // 00170B6D mov edi, [ebp+esi*4]
    Push(c, 0xCu);  // 00170B71 push 0x0C
    CallAt(c, R32(0x922928u), 0x00170B79);  // 00170B73 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00170B79 add esp, 0x04
    if (c.eax != 0) {  // 00170B7E jz 0x00170B92
        W32(c.eax, 0x7F5BA0u);  // 00170B80 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x149F60u);  // 00170B86 mov dword ptr [eax+0x04], 0x149F60
        W32(c.eax + 0x8u, c.edi);  // 00170B8D mov [eax+0x08], edi
        goto loc_00170B94;  // 00170B90 jmp 0x00170B94
    }
    c.eax = 0u;  // 00170B92 xor eax, eax
loc_00170B94:
    Push(c, 0x0u);  // 00170B94 push 0x00
    Push(c, c.eax);  // 00170B96 push eax
    Push(c, c.edi);  // 00170B97 push edi
    Push(c, 0x0u);  // 00170B98 push 0x00
    Push(c, 0x0u);  // 00170B9A push 0x00
    Push(c, 0x0u);  // 00170B9C push 0x00
    CallAt(c, R32(0x92216Cu), 0x00170BA4);  // 00170B9E call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00170BA4 add esp, 0x18
    c.esi = c.esi + 1u;  // 00170BA7 inc esi
    if (int32_t(c.esi) < int32_t(c.ebx)) goto loc_00170B49;  // 00170BAA jl 0x00170B49
    c.edi = 0u;  // 00170BAC xor edi, edi
loc_00170BAE:
    c.ebp = R32(c.esp + 0xD0u);  // 00170BAE mov ebp, [esp+0xD0]
loc_00170BB5:
    Push(c, 0x3DCCCCCDu);  // 00170BB5 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x00170BBF);  // 00170BBA call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00170BBF add esp, 0x04
    c.edx = c.esp + 0xC0u;  // 00170BC2 lea edx, [esp+0xC0]
    Push(c, c.edx);  // 00170BC9 push edx
    c.ecx = c.esp + 0x14u;  // 00170BCA lea ecx, [esp+0x14]
    CallAt(c, 0x0045C270, 0x00170BD3);  // 00170BCE call 0x0045C270
    c.esi = R32(0x922EE0u);  // 00170BD3 mov esi, [0x00922EE0]
    c.eax = c.esp + 0xD0u;  // 00170BD9 lea eax, [esp+0xD0]
    Push(c, c.eax);  // 00170BE0 push eax
    c.ecx = c.esp + 0x48u;  // 00170BE1 lea ecx, [esp+0x48]
    c.esi = c.esi + 0x71Cu;  // 00170BE5 add esi, 0x71C
    Push(c, c.ecx);  // 00170BEB push ecx
    c.ecx = c.esi;  // 00170BEC mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00170BF3);  // 00170BEE call 0x0045E6D0
    c.eax = R32(c.esp + 0x44u);  // 00170BF3 mov eax, [esp+0x44]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00170BFA jnz 0x00170C24
        c.edx = R32(0x922EC0u);  // 00170BFC mov edx, [0x00922EC0]
        c.eax = c.esp + 0x50u;  // 00170C02 lea eax, [esp+0x50]
        Push(c, c.eax);  // 00170C06 push eax
        c.ecx = c.esp + 0x98u;  // 00170C07 lea ecx, [esp+0x98]
        Push(c, c.ecx);  // 00170C0E push ecx
        c.ecx = c.esi;  // 00170C0F mov ecx, esi
        W32(c.esp + 0x58u, c.ebp);  // 00170C11 mov [esp+0x58], ebp
        W32(c.esp + 0x5Cu, c.edx);  // 00170C15 mov [esp+0x5C], edx
        CallAt(c, 0x004608A0, 0x00170C1E);  // 00170C19 call 0x004608A0
        c.eax = R32(c.eax);  // 00170C1E mov eax, [eax]
        W32(c.esp + 0x44u, c.eax);  // 00170C20 mov [esp+0x44], eax
    }
    if (int32_t(R32(c.eax + 0xCu)) <= int32_t(c.edi)) goto loc_00170DD3;  // 00170C27 jle 0x00170DD3
    c.esi = R32(0x922EE0u);  // 00170C2D mov esi, [0x00922EE0]
    c.edx = c.esp + 0xD0u;  // 00170C33 lea edx, [esp+0xD0]
    Push(c, c.edx);  // 00170C3A push edx
    c.eax = c.esp + 0x2Cu;  // 00170C3B lea eax, [esp+0x2C]
    c.esi = c.esi + 0x71Cu;  // 00170C3F add esi, 0x71C
    Push(c, c.eax);  // 00170C45 push eax
    c.ecx = c.esi;  // 00170C46 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00170C4D);  // 00170C48 call 0x0045E6D0
    c.eax = R32(c.esp + 0x28u);  // 00170C4D mov eax, [esp+0x28]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00170C54 jnz 0x00170C7E
        c.ecx = R32(0x922EC0u);  // 00170C56 mov ecx, [0x00922EC0]
        c.edx = c.esp + 0x68u;  // 00170C5C lea edx, [esp+0x68]
        Push(c, c.edx);  // 00170C60 push edx
        c.eax = c.esp + 0x88u;  // 00170C61 lea eax, [esp+0x88]
        W32(c.esp + 0x70u, c.ecx);  // 00170C68 mov [esp+0x70], ecx
        Push(c, c.eax);  // 00170C6C push eax
        c.ecx = c.esi;  // 00170C6D mov ecx, esi
        W32(c.esp + 0x70u, c.ebp);  // 00170C6F mov [esp+0x70], ebp
        CallAt(c, 0x004608A0, 0x00170C78);  // 00170C73 call 0x004608A0
        c.eax = R32(c.eax);  // 00170C78 mov eax, [eax]
        W32(c.esp + 0x28u, c.eax);  // 00170C7A mov [esp+0x28], eax
    }
    c.eax = R32(c.eax + 0xCu);  // 00170C7E mov eax, [eax+0x0C]
    Push(c, c.eax);  // 00170C81 push eax
    CallAt(c, R32(0x92222Cu), 0x00170C88);  // 00170C82 call [0x0092222C]
    c.esp = c.esp + 0x4u;  // 00170C88 add esp, 0x04
    c.eax = c.eax + 1u;  // 00170C8B inc eax
    if (int32_t(c.eax) <= int32_t(c.edi)) goto loc_00170DD3;  // 00170C8E jle 0x00170DD3
    c.ecx = c.esp + 0x10u;  // 00170C94 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00170C98 push ecx
    CallAt(c, 0x001A95E0, 0x00170C9E);  // 00170C99 call 0x001A95E0
    c.esp = c.esp + 0x4u;  // 00170C9E add esp, 0x04
loc_00170CA1:
    c.esi = R32(0x922EE0u);  // 00170CA1 mov esi, [0x00922EE0]
    c.edx = c.esp + 0xD0u;  // 00170CA7 lea edx, [esp+0xD0]
    Push(c, c.edx);  // 00170CAE push edx
    c.eax = c.esp + 0x50u;  // 00170CAF lea eax, [esp+0x50]
    c.esi = c.esi + 0x71Cu;  // 00170CB3 add esi, 0x71C
    Push(c, c.eax);  // 00170CB9 push eax
    c.ecx = c.esi;  // 00170CBA mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00170CC1);  // 00170CBC call 0x0045E6D0
    c.eax = R32(c.esp + 0x4Cu);  // 00170CC1 mov eax, [esp+0x4C]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00170CC8 jnz 0x00170CF2
        c.ecx = R32(0x922EC0u);  // 00170CCA mov ecx, [0x00922EC0]
        c.edx = c.esp + 0x70u;  // 00170CD0 lea edx, [esp+0x70]
        Push(c, c.edx);  // 00170CD4 push edx
        c.eax = c.esp + 0xA8u;  // 00170CD5 lea eax, [esp+0xA8]
        W32(c.esp + 0x78u, c.ecx);  // 00170CDC mov [esp+0x78], ecx
        Push(c, c.eax);  // 00170CE0 push eax
        c.ecx = c.esi;  // 00170CE1 mov ecx, esi
        W32(c.esp + 0x78u, c.ebp);  // 00170CE3 mov [esp+0x78], ebp
        CallAt(c, 0x004608A0, 0x00170CEC);  // 00170CE7 call 0x004608A0
        c.eax = R32(c.eax);  // 00170CEC mov eax, [eax]
        W32(c.esp + 0x4Cu, c.eax);  // 00170CEE mov [esp+0x4C], eax
    }
    if (int32_t(c.edi) >= int32_t(R32(c.eax + 0xCu))) goto loc_00170DAB;  // 00170CF5 jnl 0x00170DAB
    if (c.edi < R32(c.esp + 0x18u)) {  // 00170CFF jnb 0x00170D0A
        c.ecx = R32(c.esp + 0x10u);  // 00170D01 mov ecx, [esp+0x10]
        c.eax = c.ecx + c.edi * 4;  // 00170D05 lea eax, [ecx+edi*4]
        goto loc_00170D22;  // 00170D08 jmp 0x00170D22
    }
    c.eax = c.edi + 0x1u;  // 00170D0A lea eax, [edi+0x01]
    c.edx = c.eax + 0x3u;  // 00170D0D lea edx, [eax+0x03]
    Push(c, c.edx);  // 00170D10 push edx
    Push(c, c.eax);  // 00170D11 push eax
    c.ecx = c.esp + 0x18u;  // 00170D12 lea ecx, [esp+0x18]
    CallAt(c, 0x00015A90, 0x00170D1B);  // 00170D16 call 0x00015A90
    c.eax = R32(c.esp + 0x10u);  // 00170D1B mov eax, [esp+0x10]
    c.eax = c.eax + c.edi * 4;  // 00170D1F lea eax, [eax+edi*4]
loc_00170D22:
    c.esi = R32(c.eax);  // 00170D22 mov esi, [eax]
    Push(c, 0x28u);  // 00170D24 push 0x28
    CallAt(c, R32(0x922928u), 0x00170D2C);  // 00170D26 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00170D2C add esp, 0x04
    if (c.eax != 0) {  // 00170D31 jz 0x00170D72
        c.ecx = R32(c.esp + 0x48u);  // 00170D33 mov ecx, [esp+0x48]
        c.edx = R32(c.esp + 0x30u);  // 00170D37 mov edx, [esp+0x30]
        W32(c.eax, 0x7F4B18u);  // 00170D3B mov dword ptr [eax], 0x7F4B18
        W32(c.eax + 0x4u, 0x1705A0u);  // 00170D41 mov dword ptr [eax+0x04], 0x1705A0
        W32(c.eax + 0x8u, c.esi);  // 00170D48 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ecx);  // 00170D4B mov [eax+0x0C], ecx
        c.ecx = R32(c.esp + 0x40u);  // 00170D4E mov ecx, [esp+0x40]
        W32(c.eax + 0x10u, c.edx);  // 00170D52 mov [eax+0x10], edx
        c.edx = R32(c.esp + 0x38u);  // 00170D55 mov edx, [esp+0x38]
        W32(c.eax + 0x14u, c.ecx);  // 00170D59 mov [eax+0x14], ecx
        c.ecx = R32(c.esp + 0x24u);  // 00170D5C mov ecx, [esp+0x24]
        W32(c.eax + 0x18u, c.edx);  // 00170D60 mov [eax+0x18], edx
        c.edx = R32(c.esp + 0x2Cu);  // 00170D63 mov edx, [esp+0x2C]
        W32(c.eax + 0x1Cu, c.ecx);  // 00170D67 mov [eax+0x1C], ecx
        W32(c.eax + 0x20u, c.edx);  // 00170D6A mov [eax+0x20], edx
        W32(c.eax + 0x24u, c.ebp);  // 00170D6D mov [eax+0x24], ebp
        goto loc_00170D74;  // 00170D70 jmp 0x00170D74
    }
    c.eax = 0u;  // 00170D72 xor eax, eax
loc_00170D74:
    Push(c, 0x0u);  // 00170D74 push 0x00
    Push(c, c.eax);  // 00170D76 push eax
    Push(c, c.esi);  // 00170D77 push esi
    Push(c, 0x0u);  // 00170D78 push 0x00
    Push(c, 0x0u);  // 00170D7A push 0x00
    Push(c, 0x0u);  // 00170D7C push 0x00
    CallAt(c, R32(0x92216Cu), 0x00170D84);  // 00170D7E call [0x0092216C]
    Push(c, 0x3F000000u);  // 00170D84 push 0x3F000000
    Push(c, 0x3D4CCCCDu);  // 00170D89 push 0x3D4CCCCD
    CallAt(c, R32(0x922238u), 0x00170D94);  // 00170D8E call [0x00922238]
    FstpF(c, c.esp + 0x3Cu);  // 00170D94 fstp [esp+0x3C]
    c.eax = R32(c.esp + 0x3Cu);  // 00170D98 mov eax, [esp+0x3C]
    Push(c, c.eax);  // 00170D9C push eax
    CallAt(c, 0x0011E4F0, 0x00170DA2);  // 00170D9D call 0x0011E4F0
    c.esp = c.esp + 0x24u;  // 00170DA2 add esp, 0x24
    c.edi = c.edi + 1u;  // 00170DA5 inc edi
    goto loc_00170CA1;  // 00170DA6 jmp 0x00170CA1
loc_00170DAB:
    Push(c, 0x3F000000u);  // 00170DAB push 0x3F000000
    Push(c, 0x3DCCCCCDu);  // 00170DB0 push 0x3DCCCCCD
    CallAt(c, R32(0x922238u), 0x00170DBB);  // 00170DB5 call [0x00922238]
    FstpF(c, c.esp + 0x24u);  // 00170DBB fstp [esp+0x24]
    c.ecx = R32(c.esp + 0x24u);  // 00170DBF mov ecx, [esp+0x24]
    Push(c, c.ecx);  // 00170DC3 push ecx
    CallAt(c, 0x0011E4F0, 0x00170DC9);  // 00170DC4 call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 00170DC9 add esp, 0x0C
    c.edi = 0u;  // 00170DCC xor edi, edi
    goto loc_00170BB5;  // 00170DCE jmp 0x00170BB5
loc_00170DD3:
    c.edx = c.esp + 0x10u;  // 00170DD3 lea edx, [esp+0x10]
    Push(c, c.edx);  // 00170DD7 push edx
    CallAt(c, 0x001A95E0, 0x00170DDD);  // 00170DD8 call 0x001A95E0
    c.eax = R32(c.esp + 0x1Cu);  // 00170DDD mov eax, [esp+0x1C]
    c.esp = c.esp + 0x4u;  // 00170DE1 add esp, 0x04
    if (int32_t(c.eax) <= int32_t(c.edi)) goto loc_00170BB5;  // 00170DE6 jle 0x00170BB5
    W32(c.esp + 0x20u, c.edi);  // 00170DEC mov [esp+0x20], edi
    c.ebx = 0x1u;  // 00170DF0 mov ebx, 0x01
loc_00170DF5:
    c.esi = c.ebx - 0x1u;  // 00170DF5 lea esi, [ebx-0x01]
    if (c.esi < c.eax) {  // 00170DFA jnb 0x00170E04
        c.eax = R32(c.esp + 0x10u);  // 00170DFC mov eax, [esp+0x10]
        c.eax = c.eax + c.edi;  // 00170E00 add eax, edi
        goto loc_00170E19;  // 00170E02 jmp 0x00170E19
    }
    c.ecx = c.ebx + 0x3u;  // 00170E04 lea ecx, [ebx+0x03]
    Push(c, c.ecx);  // 00170E07 push ecx
    Push(c, c.ebx);  // 00170E08 push ebx
    c.ecx = c.esp + 0x18u;  // 00170E09 lea ecx, [esp+0x18]
    CallAt(c, 0x00015A90, 0x00170E12);  // 00170E0D call 0x00015A90
    c.edx = R32(c.esp + 0x10u);  // 00170E12 mov edx, [esp+0x10]
    c.eax = c.edi + c.edx * 1;  // 00170E16 lea eax, [edi+edx*1]
loc_00170E19:
    c.eax = R32(c.eax);  // 00170E19 mov eax, [eax]
    Push(c, c.eax);  // 00170E1B push eax
    CallAt(c, R32(0x922214u), 0x00170E22);  // 00170E1C call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00170E22 add esp, 0x04
    if (c.eax == 0) goto loc_00170F8E;  // 00170E27 jz 0x00170F8E
    if (c.esi < R32(c.esp + 0x18u)) {  // 00170E31 jnb 0x00170E3B
        c.eax = R32(c.esp + 0x10u);  // 00170E33 mov eax, [esp+0x10]
        c.eax = c.eax + c.edi;  // 00170E37 add eax, edi
        goto loc_00170E50;  // 00170E39 jmp 0x00170E50
    }
    c.ecx = c.ebx + 0x3u;  // 00170E3B lea ecx, [ebx+0x03]
    Push(c, c.ecx);  // 00170E3E push ecx
    Push(c, c.ebx);  // 00170E3F push ebx
    c.ecx = c.esp + 0x18u;  // 00170E40 lea ecx, [esp+0x18]
    CallAt(c, 0x00015A90, 0x00170E49);  // 00170E44 call 0x00015A90
    c.edx = R32(c.esp + 0x10u);  // 00170E49 mov edx, [esp+0x10]
    c.eax = c.edi + c.edx * 1;  // 00170E4D lea eax, [edi+edx*1]
loc_00170E50:
    c.esi = R32(c.eax);  // 00170E50 mov esi, [eax]
    Push(c, 0x28u);  // 00170E52 push 0x28
    CallAt(c, R32(0x922928u), 0x00170E5A);  // 00170E54 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00170E5A add esp, 0x04
    if (c.eax != 0) {  // 00170E5F jz 0x00170EA0
        c.ecx = R32(c.esp + 0x48u);  // 00170E61 mov ecx, [esp+0x48]
        c.edx = R32(c.esp + 0x30u);  // 00170E65 mov edx, [esp+0x30]
        W32(c.eax, 0x7F4B18u);  // 00170E69 mov dword ptr [eax], 0x7F4B18
        W32(c.eax + 0x4u, 0x1705A0u);  // 00170E6F mov dword ptr [eax+0x04], 0x1705A0
        W32(c.eax + 0x8u, c.esi);  // 00170E76 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ecx);  // 00170E79 mov [eax+0x0C], ecx
        c.ecx = R32(c.esp + 0x40u);  // 00170E7C mov ecx, [esp+0x40]
        W32(c.eax + 0x10u, c.edx);  // 00170E80 mov [eax+0x10], edx
        c.edx = R32(c.esp + 0x38u);  // 00170E83 mov edx, [esp+0x38]
        W32(c.eax + 0x14u, c.ecx);  // 00170E87 mov [eax+0x14], ecx
        c.ecx = R32(c.esp + 0x24u);  // 00170E8A mov ecx, [esp+0x24]
        W32(c.eax + 0x18u, c.edx);  // 00170E8E mov [eax+0x18], edx
        c.edx = R32(c.esp + 0x2Cu);  // 00170E91 mov edx, [esp+0x2C]
        W32(c.eax + 0x1Cu, c.ecx);  // 00170E95 mov [eax+0x1C], ecx
        W32(c.eax + 0x20u, c.edx);  // 00170E98 mov [eax+0x20], edx
        W32(c.eax + 0x24u, c.ebp);  // 00170E9B mov [eax+0x24], ebp
        goto loc_00170EA2;  // 00170E9E jmp 0x00170EA2
    }
    c.eax = 0u;  // 00170EA0 xor eax, eax
loc_00170EA2:
    Push(c, 0x0u);  // 00170EA2 push 0x00
    Push(c, c.eax);  // 00170EA4 push eax
    Push(c, c.esi);  // 00170EA5 push esi
    Push(c, 0x0u);  // 00170EA6 push 0x00
    Push(c, 0x0u);  // 00170EA8 push 0x00
    Push(c, 0x0u);  // 00170EAA push 0x00
    CallAt(c, R32(0x92216Cu), 0x00170EB2);  // 00170EAC call [0x0092216C]
    c.esi = R32(0x922EE0u);  // 00170EB2 mov esi, [0x00922EE0]
    c.esp = c.esp + 0x18u;  // 00170EB8 add esp, 0x18
    c.eax = c.esp + 0xD0u;  // 00170EBB lea eax, [esp+0xD0]
    Push(c, c.eax);  // 00170EC2 push eax
    c.ecx = c.esp + 0x38u;  // 00170EC3 lea ecx, [esp+0x38]
    c.esi = c.esi + 0x208u;  // 00170EC7 add esi, 0x208
    Push(c, c.ecx);  // 00170ECD push ecx
    c.ecx = c.esi;  // 00170ECE mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00170ED5);  // 00170ED0 call 0x0045E6D0
    c.eax = R32(c.esp + 0x34u);  // 00170ED5 mov eax, [esp+0x34]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00170EDC jnz 0x00170F06
        c.edx = R32(0x922EC0u);  // 00170EDE mov edx, [0x00922EC0]
        c.eax = c.esp + 0x60u;  // 00170EE4 lea eax, [esp+0x60]
        Push(c, c.eax);  // 00170EE8 push eax
        c.ecx = c.esp + 0xA0u;  // 00170EE9 lea ecx, [esp+0xA0]
        Push(c, c.ecx);  // 00170EF0 push ecx
        c.ecx = c.esi;  // 00170EF1 mov ecx, esi
        W32(c.esp + 0x68u, c.ebp);  // 00170EF3 mov [esp+0x68], ebp
        W32(c.esp + 0x6Cu, c.edx);  // 00170EF7 mov [esp+0x6C], edx
        CallAt(c, 0x004608A0, 0x00170F00);  // 00170EFB call 0x004608A0
        c.eax = R32(c.eax);  // 00170F00 mov eax, [eax]
        W32(c.esp + 0x34u, c.eax);  // 00170F02 mov [esp+0x34], eax
    }
    c.edi = R32(c.eax + 0xCu);  // 00170F06 mov edi, [eax+0x0C]
    c.esi = R32(0x922EE0u);  // 00170F09 mov esi, [0x00922EE0]
    c.edx = c.esp + 0xD0u;  // 00170F0F lea edx, [esp+0xD0]
    Push(c, c.edx);  // 00170F16 push edx
    c.eax = c.esp + 0x40u;  // 00170F17 lea eax, [esp+0x40]
    c.esi = c.esi + 0x2E8u;  // 00170F1B add esi, 0x2E8
    Push(c, c.eax);  // 00170F21 push eax
    c.ecx = c.esi;  // 00170F22 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00170F29);  // 00170F24 call 0x0045E6D0
    c.eax = R32(c.esp + 0x3Cu);  // 00170F29 mov eax, [esp+0x3C]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00170F30 jnz 0x00170F5A
        c.ecx = R32(0x922EC0u);  // 00170F32 mov ecx, [0x00922EC0]
        c.edx = c.esp + 0x58u;  // 00170F38 lea edx, [esp+0x58]
        Push(c, c.edx);  // 00170F3C push edx
        c.eax = c.esp + 0x90u;  // 00170F3D lea eax, [esp+0x90]
        W32(c.esp + 0x60u, c.ecx);  // 00170F44 mov [esp+0x60], ecx
        Push(c, c.eax);  // 00170F48 push eax
        c.ecx = c.esi;  // 00170F49 mov ecx, esi
        W32(c.esp + 0x60u, c.ebp);  // 00170F4B mov [esp+0x60], ebp
        CallAt(c, 0x004608A0, 0x00170F54);  // 00170F4F call 0x004608A0
        c.eax = R32(c.eax);  // 00170F54 mov eax, [eax]
        W32(c.esp + 0x3Cu, c.eax);  // 00170F56 mov [esp+0x3C], eax
    }
    c.eax = R32(c.eax + 0xCu);  // 00170F5A mov eax, [eax+0x0C]
    c.esp = c.esp - 0x8u;  // 00170F5D sub esp, 0x08
    c.xmm[0].f[0] = float(int32_t(c.edi));  // 00170F60 cvtsi2ss xmm0, edi
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 00170F64 movss [esp+0x04], xmm0
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00170F6A cvtsi2ss xmm0, eax
    W32(c.esp, c.xmm[0].u[0]);  // 00170F6E movss [esp], xmm0
    CallAt(c, R32(0x922238u), 0x00170F79);  // 00170F73 call [0x00922238]
    FstpF(c, c.esp + 0x24u);  // 00170F79 fstp [esp+0x24]
    c.ecx = R32(c.esp + 0x24u);  // 00170F7D mov ecx, [esp+0x24]
    Push(c, c.ecx);  // 00170F81 push ecx
    CallAt(c, 0x0011E4F0, 0x00170F87);  // 00170F82 call 0x0011E4F0
    c.edi = R32(c.esp + 0x2Cu);  // 00170F87 mov edi, [esp+0x2C]
    c.esp = c.esp + 0xCu;  // 00170F8B add esp, 0x0C
loc_00170F8E:
    c.eax = R32(c.esp + 0x18u);  // 00170F8E mov eax, [esp+0x18]
    c.ebx = c.ebx + 1u;  // 00170F92 inc ebx
    c.edi = c.edi + 0x4u;  // 00170F93 add edi, 0x04
    c.edx = c.ebx - 0x1u;  // 00170F96 lea edx, [ebx-0x01]
    ua = c.edx; ub = c.eax;
    W32(c.esp + 0x20u, c.edi);  // 00170F9B mov [esp+0x20], edi
    if (int32_t(ua) < int32_t(ub)) goto loc_00170DF5;  // 00170F9F jl 0x00170DF5
    c.edi = 0u;  // 00170FA5 xor edi, edi
    goto loc_00170BB5;  // 00170FA7 jmp 0x00170BB5
}

// Bro_run__main (001D99E0): the run script: the stance picked, the run anims for the four directions blended by the move, shots at the enemy while running when he faces him, the changes between stand, crouch and prone, again and again
void Bro_run__main(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 001D99E0 push 0xFFFFFFFF
    Push(c, 0x371BCEu);  // 001D99E2 push 0x371BCE
    c.eax = R32(c.fs_base);  // 001D99E7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 001D99ED push eax
    W32(c.fs_base, c.esp);  // 001D99EE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x7Cu;  // 001D99F5 sub esp, 0x7C
    Push(c, c.ebx);  // 001D99F8 push ebx
    Push(c, c.ebp);  // 001D99F9 push ebp
    Push(c, c.esi);  // 001D99FA push esi
    Push(c, c.edi);  // 001D99FB push edi
    c.ebx = 0u;  // 001D99FC xor ebx, ebx
    W32(c.esp + 0x20u, c.ebx);  // 001D99FE mov [esp+0x20], ebx
    c.esi = R32(c.esp + 0x9Cu);  // 001D9A02 mov esi, [esp+0x9C]
    Push(c, 0x7B4E7F7u);  // 001D9A09 push 0x7B4E7F7
    Push(c, c.esi);  // 001D9A0E push esi
    CallAt(c, R32(0x922188u), 0x001D9A15);  // 001D9A0F call [0x00922188]
    Push(c, c.esi);  // 001D9A15 push esi
    CallAt(c, 0x0011DB20, 0x001D9A1B);  // 001D9A16 call 0x0011DB20
    c.edi = c.eax;  // 001D9A1B mov edi, eax
    c.esp = c.esp + 0xCu;  // 001D9A1D add esp, 0x0C
    if (c.edi == c.ebx) {  // 001D9A22 jnz 0x001D9A29
        c.edi = 0x922E94u;  // 001D9A24 mov edi, 0x922E94
    }
    Push(c, 0x2181000Bu);  // 001D9A29 push 0x2181000B
    c.ecx = c.edi;  // 001D9A2E mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001D9A35);  // 001D9A30 call 0x0011DB70
    if (c.eax == c.ebx) {  // 001D9A37 jnz 0x001D9A4B
        c.eax = R32(0x922EB4u);  // 001D9A39 mov eax, [0x00922EB4]
        Push(c, c.eax);  // 001D9A3E push eax
        Push(c, 0x2181000Bu);  // 001D9A3F push 0x2181000B
        c.ecx = c.edi;  // 001D9A44 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001D9A4B);  // 001D9A46 call 0x0011EA10
    }
    c.edi = R32(c.eax);  // 001D9A4B mov edi, [eax]
    c.eax = 0x1C6CEu;  // 001D9A4D mov eax, 0x1C6CE
    Push(c, c.eax);  // 001D9A52 push eax
    Push(c, c.ecx);  // 001D9A53 push ecx
    c.eax = c.esp;  // 001D9A54 mov eax, esp
    W32(c.eax, c.esi);  // 001D9A56 mov [eax], esi
    CallAt(c, 0x001A1F50, 0x001D9A5D);  // 001D9A58 call 0x001A1F50
    c.esp = c.esp + 0x4u;  // 001D9A5D add esp, 0x04
    c.eax = c.esp;  // 001D9A60 mov eax, esp
    W32(c.eax, c.esi);  // 001D9A62 mov [eax], esi
    CallAt(c, 0x001A2260, 0x001D9A69);  // 001D9A64 call 0x001A2260
    Push(c, c.esi);  // 001D9A69 push esi
    CallAt(c, R32(0x922DC0u), 0x001D9A70);  // 001D9A6A call [0x00922DC0]
    c.esp = c.esp + 0x8u;  // 001D9A70 add esp, 0x08
    if (c.eax == 0x19669CD9u) {  // 001D9A78 jnz 0x001D9A9C
        Push(c, c.ecx);  // 001D9A7A push ecx
        c.ecx = c.esp;  // 001D9A7B mov ecx, esp
        W32(c.esp + 0x20u, c.esp);  // 001D9A7D mov [esp+0x20], esp
        Push(c, 0x826B68u);  // 001D9A81 push 0x826B68
        CallAt(c, 0x0011EB50, 0x001D9A8B);  // 001D9A86 call 0x0011EB50
        Push(c, c.ecx);  // 001D9A8B push ecx
        c.eax = c.esp;  // 001D9A8C mov eax, esp
        W32(c.esp + 0x24u, c.esp);  // 001D9A8E mov [esp+0x24], esp
        W32(c.eax, c.esi);  // 001D9A92 mov [eax], esi
        CallAt(c, 0x001BB930, 0x001D9A99);  // 001D9A94 call 0x001BB930
        c.esp = c.esp + 0x8u;  // 001D9A99 add esp, 0x08
    }
    if (c.edi <= 0x689C5825u) {  // 001D9AA2 jnbe 0x001D9AD8
        if (c.edi == 0x689C5825u) goto loc_001D9B1D;  // 001D9AA4 jz 0x001D9B1D
        if (c.edi <= 0x388A1C90u) {  // 001D9AAC jnbe 0x001D9AC8
            if (c.edi == 0x388A1C90u) goto loc_001D9B1D;  // 001D9AAE jz 0x001D9B1D
            if (c.edi == 0x35A8E5u) goto loc_001D9B1D;  // 001D9AB6 jz 0x001D9B1D
            if (c.edi == 0x2AA2FDB3u) goto loc_001D9B1D;  // 001D9ABE jz 0x001D9B1D
            ua = 0x3124FE8Fu;  // cmp edi, 0x3124FE8F
    goto loc_001D9B08;  // 001D9AC6 jmp 0x001D9B08
        }
        if (c.edi == 0x38948440u) goto loc_001D9B1D;  // 001D9ACE jz 0x001D9B1D
        ua = 0x38B92491u;  // cmp edi, 0x38B92491
    goto loc_001D9B08;  // 001D9AD6 jmp 0x001D9B08
    }
    if (c.edi <= 0xD8562C89u) {  // 001D9ADE jnbe 0x001D9AFA
        if (c.edi == 0xD8562C89u) goto loc_001D9B1D;  // 001D9AE0 jz 0x001D9B1D
        if (c.edi == 0x91649867u) goto loc_001D9B1D;  // 001D9AE8 jz 0x001D9B1D
        if (c.edi == 0x9C8414FCu) goto loc_001D9B1D;  // 001D9AF0 jz 0x001D9B1D
        ua = 0xA1CB941Du;  // cmp edi, 0xA1CB941D
    goto loc_001D9B08;  // 001D9AF8 jmp 0x001D9B08
    }
    if (c.edi == 0xD8651488u) goto loc_001D9B1D;  // 001D9B00 jz 0x001D9B1D
    ua = 0xEF68C4D4u;  // 001D9B02 cmp edi, 0xEF68C4D4
loc_001D9B08:
    if (c.edi == ua) goto loc_001D9B1D;  // 001D9B08 jz 0x001D9B1D
    Push(c, c.ecx);  // 001D9B0A push ecx
    c.eax = c.esp;  // 001D9B0B mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 001D9B0D mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 001D9B11 mov [eax], esi
    CallAt(c, 0x001D5E30, 0x001D9B18);  // 001D9B13 call 0x001D5E30
    c.esp = c.esp + 0x4u;  // 001D9B18 add esp, 0x04
    goto loc_001D9B3F;  // 001D9B1B jmp 0x001D9B3F
loc_001D9B1D:
    Push(c, c.ecx);  // 001D9B1D push ecx
    c.ecx = c.esp;  // 001D9B1E mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 001D9B20 mov [esp+0x20], esp
    Push(c, 0x826954u);  // 001D9B24 push 0x826954
    CallAt(c, 0x0011EB50, 0x001D9B2E);  // 001D9B29 call 0x0011EB50
    Push(c, c.ecx);  // 001D9B2E push ecx
    c.eax = c.esp;  // 001D9B2F mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 001D9B31 mov [esp+0x24], esp
    W32(c.eax, c.esi);  // 001D9B35 mov [eax], esi
    CallAt(c, 0x001D5F70, 0x001D9B3C);  // 001D9B37 call 0x001D5F70
    c.esp = c.esp + 0x8u;  // 001D9B3C add esp, 0x08
loc_001D9B3F:
    LoadSS(c, 0, R32(0x83EBF8u));  // 001D9B3F movss xmm0, dword ptr [0x0083EBF8]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 001D9B47 movss [esp+0x28], xmm0
    W32(c.esp + 0x14u, c.ebx);  // 001D9B4D mov [esp+0x14], ebx
loc_001D9B51:
    c.eax = R32(c.esp + 0x14u);  // 001D9B51 mov eax, [esp+0x14]
    Push(c, c.ecx);  // 001D9B55 push ecx
    c.eax = c.eax + 1u;  // 001D9B56 inc eax
    W32(c.esp + 0x18u, c.eax);  // 001D9B57 mov [esp+0x18], eax
    c.eax = c.esp;  // 001D9B5B mov eax, esp
    c.ecx = c.esp + 0x58u;  // 001D9B5D lea ecx, [esp+0x58]
    W32(c.esp + 0x14u, c.esp);  // 001D9B61 mov [esp+0x14], esp
    Push(c, c.ecx);  // 001D9B65 push ecx
    W32(c.eax, c.esi);  // 001D9B66 mov [eax], esi
    CallAt(c, 0x001A0F70, 0x001D9B6D);  // 001D9B68 call 0x001A0F70
    c.edx = R32(c.esp + 0x30u);  // 001D9B6D mov edx, [esp+0x30]
    c.esp = c.esp + 0x8u;  // 001D9B71 add esp, 0x08
    Push(c, c.edx);  // 001D9B74 push edx
    Push(c, c.ecx);  // 001D9B75 push ecx
    c.eax = c.esp;  // 001D9B76 mov eax, esp
    W32(c.eax, c.esi);  // 001D9B78 mov [eax], esi
    c.eax = c.esp + 0x2Fu;  // 001D9B7A lea eax, [esp+0x2F]
    W32(c.esp + 0x18u, c.esp);  // 001D9B7E mov [esp+0x18], esp
    Push(c, c.eax);  // 001D9B82 push eax
    CallAt(c, 0x001ABB70, 0x001D9B88);  // 001D9B83 call 0x001ABB70
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 001D9B88 mov cl, byte ptr [eax]
    c.esp = c.esp + 0xCu;  // 001D9B8A add esp, 0x0C
    if ((c.ecx & 0xFF) != (c.ebx & 0xFF)) goto loc_001D9CE0;  // 001D9B8F jnz 0x001D9CE0
    c.ecx = c.esp + 0x64u;  // 001D9B95 lea ecx, [esp+0x64]
    Push(c, c.esi);  // 001D9B99 push esi
    Push(c, c.ecx);  // 001D9B9A push ecx
    CallAt(c, R32(0x922D58u), 0x001D9BA1);  // 001D9B9B call [0x00922D58]
    c.eax = R32(c.eax);  // 001D9BA1 mov eax, [eax]
    Push(c, c.eax);  // 001D9BA3 push eax
    CallAt(c, R32(0x922214u), 0x001D9BAA);  // 001D9BA4 call [0x00922214]
    c.esp = c.esp + 0xCu;  // 001D9BAA add esp, 0x0C
    if (c.eax == 0) goto loc_001D9C04;  // 001D9BAF jz 0x001D9C04
    c.edx = R32(0x922EF8u);  // 001D9BB1 mov edx, [0x00922EF8]
    c.eax = R32(c.edx + 0x84u);  // 001D9BB7 mov eax, [edx+0x84]
    if (c.eax != 0x330A19u) {  // 001D9BC2 jz 0x001D9BCB
        if (c.eax != 0xDC63AACDu) goto loc_001D9C04;  // 001D9BC9 jnz 0x001D9C04
    }
    c.eax = c.esp + 0x50u;  // 001D9BCB lea eax, [esp+0x50]
    Push(c, c.eax);  // 001D9BCF push eax
    c.ecx = c.esp + 0xA0u;  // 001D9BD0 lea ecx, [esp+0xA0]
    CallAt(c, 0x0011B2D0, 0x001D9BDC);  // 001D9BD7 call 0x0011B2D0
    c.ecx = R32(c.esp + 0x20u);  // 001D9BDC mov ecx, [esp+0x20]
    c.ecx = c.ecx | 0x1u;  // 001D9BE0 or ecx, 0x01
    Push(c, 0x832084u);  // 001D9BE3 push 0x832084
    Push(c, c.eax);  // 001D9BE8 push eax
    W32(c.esp + 0x9Cu, c.ebx);  // 001D9BE9 mov [esp+0x9C], ebx
    W32(c.esp + 0x28u, c.ecx);  // 001D9BF0 mov [esp+0x28], ecx
    CallAt(c, 0x0011D7C0, 0x001D9BF9);  // 001D9BF4 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 001D9BF9 add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_001D9CE0;  // 001D9BFE jz 0x001D9CE0
loc_001D9C04:
    c.eax = R32(c.esp + 0x54u);  // 001D9C04 mov eax, [esp+0x54]
    if (c.eax == 0xA39D17DDu) goto loc_001D9CE0;  // 001D9C0D jz 0x001D9CE0
    if (c.eax == 0x318FBE80u) goto loc_001D9CE0;  // 001D9C18 jz 0x001D9CE0
    if (c.eax == 0x45963119u) goto loc_001D9CE0;  // 001D9C23 jz 0x001D9CE0
    if (c.eax == 0x1BDC7u) goto loc_001D9CE0;  // 001D9C2E jz 0x001D9CE0
    if (c.eax == 0xE6A85D8Cu) goto loc_001D9CE0;  // 001D9C39 jz 0x001D9CE0
    Push(c, c.ecx);  // 001D9C3F push ecx
    c.eax = c.esp;  // 001D9C40 mov eax, esp
    c.ecx = c.esp + 0x8Cu;  // 001D9C42 lea ecx, [esp+0x8C]
    W32(c.esp + 0x14u, c.esp);  // 001D9C49 mov [esp+0x14], esp
    Push(c, c.ecx);  // 001D9C4D push ecx
    W32(c.eax, c.esi);  // 001D9C4E mov [eax], esi
    CallAt(c, 0x001A1CE0, 0x001D9C55);  // 001D9C50 call 0x001A1CE0
    c.edx = R32(c.eax);  // 001D9C55 mov edx, [eax]
    LoadSS(c, 0, R32(0x83EBC4u));  // 001D9C57 movss xmm0, dword ptr [0x0083EBC4]
    c.esp = c.esp + 0x8u;  // 001D9C5F add esp, 0x08
    W32(c.esp + 0x10u, c.edx);  // 001D9C62 mov [esp+0x10], edx
    if (c.xmm[0].f[0] > F(c.esp + 0x10u)) {  // 001D9C6B jbe 0x001D9C74
        c.eax = 0x1u;  // 001D9C6D mov eax, 0x01
        goto loc_001D9C76;  // 001D9C72 jmp 0x001D9C76
    }
    c.eax = 0u;  // 001D9C74 xor eax, eax
loc_001D9C76:
    c.xmm[0] = X86Xmm{};  // 001D9C76 xorps xmm0, xmm0
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 001D9C79 cvtsi2ss xmm1, eax
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 001D9C80 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_001D9CE0;  // 001D9C84 jnp 0x001D9CE0
    c.eax = R32(0x922EBCu);  // 001D9C86 mov eax, [0x00922EBC]
    Push(c, c.eax);  // 001D9C8B push eax
    Push(c, c.ecx);  // 001D9C8C push ecx
    c.ecx = R32(0x922E84u);  // 001D9C8D mov ecx, [0x00922E84]
    c.eax = c.esp;  // 001D9C93 mov eax, esp
    W32(c.eax, c.ecx);  // 001D9C95 mov [eax], ecx
    c.esp = c.esp - 0xCu;  // 001D9C97 sub esp, 0x0C
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 001D9C9A movss [esp+0x58], xmm0
    c.eax = R32(c.esp + 0x58u);  // 001D9CA0 mov eax, [esp+0x58]
    c.edx = c.esp;  // 001D9CA4 mov edx, esp
    W32(c.edx, c.eax);  // 001D9CA6 mov [edx], eax
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 001D9CA8 movss [esp+0x5C], xmm0
    c.ecx = R32(c.esp + 0x5Cu);  // 001D9CAE mov ecx, [esp+0x5C]
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 001D9CB2 movss [esp+0x60], xmm0
    c.eax = R32(c.esp + 0x60u);  // 001D9CB8 mov eax, [esp+0x60]
    W32(c.edx + 0x4u, c.ecx);  // 001D9CBC mov [edx+0x04], ecx
    Push(c, c.ecx);  // 001D9CBF push ecx
    W32(c.edx + 0x8u, c.eax);  // 001D9CC0 mov [edx+0x08], eax
    c.eax = c.esp;  // 001D9CC3 mov eax, esp
    c.ecx = c.esp + 0x33u;  // 001D9CC5 lea ecx, [esp+0x33]
    Push(c, c.ecx);  // 001D9CC9 push ecx
    W32(c.eax, c.esi);  // 001D9CCA mov [eax], esi
    CallAt(c, 0x001B2990, 0x001D9CD1);  // 001D9CCC call 0x001B2990
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x37u)));  // 001D9CD1 mov al, byte ptr [esp+0x37]
    c.esp = c.esp + 0x1Cu;  // 001D9CD5 add esp, 0x1C
    if ((c.eax & 0xFF) == (c.ebx & 0xFF)) goto loc_001D9CE0;  // 001D9CDA jz 0x001D9CE0
    SetLow8(c.eax, 0x1u);  // 001D9CDC mov al, 0x01
    goto loc_001D9CE2;  // 001D9CDE jmp 0x001D9CE2
loc_001D9CE0:
    SetLow8(c.eax, 0u);  // 001D9CE0 xor al, al
loc_001D9CE2:
    c.ebp = (c.eax & 0xFF);  // 001D9CE2 movzx ebp, al
    ua = uint32_t(R8(c.esp + 0x20u)); ub = 0x1u;
    W32(c.esp + 0x94u, 0xFFFFFFFFu);  // 001D9CEA mov dword ptr [esp+0x94], 0xFFFFFFFF
    if ((ua & ub) != 0) {  // 001D9CF5 jz 0x001D9D0B
        c.eax = R32(c.esp + 0x20u);  // 001D9CF7 mov eax, [esp+0x20]
        c.eax = c.eax & 0xFFFFFFFEu;  // 001D9CFB and eax, 0xFFFFFFFE
        c.ecx = c.esp + 0x50u;  // 001D9CFE lea ecx, [esp+0x50]
        W32(c.esp + 0x20u, c.eax);  // 001D9D02 mov [esp+0x20], eax
        CallAt(c, 0x0011D640, 0x001D9D0B);  // 001D9D06 call 0x0011D640
    }
    Push(c, c.esi);  // 001D9D0B push esi
    CallAt(c, R32(0x922DC0u), 0x001D9D12);  // 001D9D0C call [0x00922DC0]
    c.esp = c.esp + 0x4u;  // 001D9D12 add esp, 0x04
    if (c.eax == 0x738B1A5u) {  // 001D9D1A jnz 0x001D9D23
        c.eax = 0xC1165808u;  // 001D9D1C mov eax, 0xC1165808
        goto loc_001D9D60;  // 001D9D21 jmp 0x001D9D60
    }
    Push(c, c.esi);  // 001D9D23 push esi
    CallAt(c, R32(0x922DC0u), 0x001D9D2A);  // 001D9D24 call [0x00922DC0]
    c.esp = c.esp + 0x4u;  // 001D9D2A add esp, 0x04
    if (c.eax != 0xC1165808u) goto loc_001D9D4B;  // 001D9D32 jnz 0x001D9D4B
    Push(c, 0x64u);  // 001D9D34 push 0x64
    CallAt(c, R32(0x92222Cu), 0x001D9D3C);  // 001D9D36 call [0x0092222C]
    c.esp = c.esp + 0x4u;  // 001D9D3C add esp, 0x04
    if (int32_t(c.eax) <= int32_t(0x5Au)) goto loc_001D9D4B;  // 001D9D42 jle 0x001D9D4B
    c.eax = 0x70B89A4u;  // 001D9D44 mov eax, 0x70B89A4
    goto loc_001D9D60;  // 001D9D49 jmp 0x001D9D60
loc_001D9D4B:
    if (c.ebp != c.ebx) {  // 001D9D4D jz 0x001D9D56
        c.eax = 0x70B89A4u;  // 001D9D4F mov eax, 0x70B89A4
        goto loc_001D9D60;  // 001D9D54 jmp 0x001D9D60
    }
    Push(c, c.esi);  // 001D9D56 push esi
    CallAt(c, R32(0x922DC0u), 0x001D9D5D);  // 001D9D57 call [0x00922DC0]
    c.esp = c.esp + 0x4u;  // 001D9D5D add esp, 0x04
loc_001D9D60:
    Push(c, c.eax);  // 001D9D60 push eax
    Push(c, c.ecx);  // 001D9D61 push ecx
    c.eax = c.esp;  // 001D9D62 mov eax, esp
    c.edx = c.esp + 0x64u;  // 001D9D64 lea edx, [esp+0x64]
    W32(c.esp + 0x18u, c.esp);  // 001D9D68 mov [esp+0x18], esp
    Push(c, c.edx);  // 001D9D6C push edx
    W32(c.eax, c.esi);  // 001D9D6D mov [eax], esi
    CallAt(c, 0x001A1DD0, 0x001D9D74);  // 001D9D6F call 0x001A1DD0
    c.edi = R32(c.eax);  // 001D9D74 mov edi, [eax]
    c.esp = c.esp + 0xCu;  // 001D9D76 add esp, 0x0C
    if (c.ebp == c.ebx) goto loc_001D9D91;  // 001D9D7B jz 0x001D9D91
    if (c.edi != 0x70B89A4u) {  // 001D9D83 jz 0x001D9D8D
        if (c.edi != 0xC1165808u) goto loc_001D9D91;  // 001D9D8B jnz 0x001D9D91
    }
    SetLow8(c.eax, 0x1u);  // 001D9D8D mov al, 0x01
    goto loc_001D9D93;  // 001D9D8F jmp 0x001D9D93
loc_001D9D91:
    SetLow8(c.eax, 0u);  // 001D9D91 xor al, al
loc_001D9D93:
    c.eax = (c.eax & 0xFF);  // 001D9D93 movzx eax, al
    if (c.eax == c.ebx) goto loc_001DA075;  // 001D9D98 jz 0x001DA075
    c.eax = R32(0x922EFCu);  // 001D9D9E mov eax, [0x00922EFC]
    c.eax = c.eax + 0x160u;  // 001D9DA3 add eax, 0x160
    Push(c, c.eax);  // 001D9DA8 push eax
    c.ecx = c.esp + 0x5Cu;  // 001D9DA9 lea ecx, [esp+0x5C]
    CallAt(c, 0x0011D5E0, 0x001D9DB2);  // 001D9DAD call 0x0011D5E0
    c.ecx = c.esp + 0x58u;  // 001D9DB2 lea ecx, [esp+0x58]
    CallAt(c, 0x0011D640, 0x001D9DBB);  // 001D9DB6 call 0x0011D640
    Push(c, c.esi);  // 001D9DBB push esi
    CallAt(c, R32(0x922DC0u), 0x001D9DC2);  // 001D9DBC call [0x00922DC0]
    c.esp = c.esp + 0x4u;  // 001D9DC2 add esp, 0x04
    if (c.eax == 0x70B89A4u) goto loc_001D9DD8;  // 001D9DCA jz 0x001D9DD8
    if (c.edi != 0x70B89A4u) goto loc_001D9DD8;  // 001D9DD2 jnz 0x001D9DD8
    c.ecx = c.edi;  // 001D9DD4 mov ecx, edi
    goto loc_001D9DF3;  // 001D9DD6 jmp 0x001D9DF3
loc_001D9DD8:
    Push(c, c.esi);  // 001D9DD8 push esi
    CallAt(c, R32(0x922DC0u), 0x001D9DDF);  // 001D9DD9 call [0x00922DC0]
    c.esp = c.esp + 0x4u;  // 001D9DDF add esp, 0x04
    if (c.eax == 0xC1165808u) goto loc_001D9E0B;  // 001D9DE7 jz 0x001D9E0B
    if (c.edi != 0xC1165808u) goto loc_001D9E0B;  // 001D9DEF jnz 0x001D9E0B
    c.ecx = c.edi;  // 001D9DF1 mov ecx, edi
loc_001D9DF3:
    c.eax = 0x1C6CEu;  // 001D9DF3 mov eax, 0x1C6CE
    Push(c, c.eax);  // 001D9DF8 push eax
    Push(c, c.ecx);  // 001D9DF9 push ecx
    Push(c, c.ecx);  // 001D9DFA push ecx
    c.eax = c.esp;  // 001D9DFB mov eax, esp
    W32(c.eax, c.esi);  // 001D9DFD mov [eax], esi
    W32(c.esp + 0x1Cu, c.esp);  // 001D9DFF mov [esp+0x1C], esp
    CallAt(c, 0x001A00C0, 0x001D9E08);  // 001D9E03 call 0x001A00C0
    c.esp = c.esp + 0xCu;  // 001D9E08 add esp, 0x0C
loc_001D9E0B:
    Push(c, c.esi);  // 001D9E0B push esi
    CallAt(c, R32(0x922DC0u), 0x001D9E12);  // 001D9E0C call [0x00922DC0]
    c.esp = c.esp + 0x4u;  // 001D9E12 add esp, 0x04
    if (c.eax == 0x70B89A4u) {  // 001D9E1A jnz 0x001D9E71
        Push(c, 0x8CF588u);  // 001D9E1C push 0x8CF588
        Push(c, 0x8CF594u);  // 001D9E21 push 0x8CF594
        Push(c, 0x8CF5ACu);  // 001D9E26 push 0x8CF5AC
        Push(c, 0x8CF5A0u);  // 001D9E2B push 0x8CF5A0
        Push(c, 0x8CF570u);  // 001D9E30 push 0x8CF570
        Push(c, 0x8CF57Cu);  // 001D9E35 push 0x8CF57C
        Push(c, c.ecx);  // 001D9E3A push ecx
        c.eax = c.esp;  // 001D9E3B mov eax, esp
        W32(c.esp + 0x2Cu, c.esp);  // 001D9E3D mov [esp+0x2C], esp
        Push(c, 0x19FF70u);  // 001D9E41 push 0x19FF70
        Push(c, c.ebx);  // 001D9E46 push ebx
        Push(c, c.ebx);  // 001D9E47 push ebx
        Push(c, c.ebx);  // 001D9E48 push ebx
        Push(c, c.ebx);  // 001D9E49 push ebx
        W32(c.eax, c.esi);  // 001D9E4A mov [eax], esi
        CallAt(c, 0x001E53E0, 0x001D9E51);  // 001D9E4C call 0x001E53E0
        c.ecx = R32(0x8CD7DCu);  // 001D9E51 mov ecx, [0x008CD7DC]
        c.edx = R32(0x8CF564u);  // 001D9E57 mov edx, [0x008CF564]
        Push(c, c.ebx);  // 001D9E5D push ebx
        Push(c, 0x3F800000u);  // 001D9E5E push 0x3F800000
        Push(c, 0x3E4CCCCDu);  // 001D9E63 push 0x3E4CCCCD
        Push(c, 0x3F800000u);  // 001D9E68 push 0x3F800000
        Push(c, c.ecx);  // 001D9E6D push ecx
        Push(c, c.edx);  // 001D9E6E push edx
        goto loc_001D9EC3;  // 001D9E6F jmp 0x001D9EC3
    }
    Push(c, 0x8CE664u);  // 001D9E71 push 0x8CE664
    Push(c, 0x8CE670u);  // 001D9E76 push 0x8CE670
    Push(c, 0x8CE688u);  // 001D9E7B push 0x8CE688
    Push(c, 0x8CE67Cu);  // 001D9E80 push 0x8CE67C
    Push(c, 0x8CE64Cu);  // 001D9E85 push 0x8CE64C
    Push(c, 0x8CE658u);  // 001D9E8A push 0x8CE658
    Push(c, c.ecx);  // 001D9E8F push ecx
    c.eax = c.esp;  // 001D9E90 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 001D9E92 mov [esp+0x2C], esp
    Push(c, 0x19FF70u);  // 001D9E96 push 0x19FF70
    Push(c, c.ebx);  // 001D9E9B push ebx
    Push(c, c.ebx);  // 001D9E9C push ebx
    Push(c, c.ebx);  // 001D9E9D push ebx
    Push(c, c.ebx);  // 001D9E9E push ebx
    W32(c.eax, c.esi);  // 001D9E9F mov [eax], esi
    CallAt(c, 0x001E53E0, 0x001D9EA6);  // 001D9EA1 call 0x001E53E0
    c.eax = R32(0x8CD7DCu);  // 001D9EA6 mov eax, [0x008CD7DC]
    c.ecx = R32(0x8CE640u);  // 001D9EAB mov ecx, [0x008CE640]
    Push(c, c.ebx);  // 001D9EB1 push ebx
    Push(c, 0x3F800000u);  // 001D9EB2 push 0x3F800000
    Push(c, 0x3E4CCCCDu);  // 001D9EB7 push 0x3E4CCCCD
    Push(c, 0x3F800000u);  // 001D9EBC push 0x3F800000
    Push(c, c.eax);  // 001D9EC1 push eax
    Push(c, c.ecx);  // 001D9EC2 push ecx
loc_001D9EC3:
    Push(c, 0x6CD13551u);  // 001D9EC3 push 0x6CD13551
    Push(c, c.esi);  // 001D9EC8 push esi
    CallAt(c, R32(0x9225E4u), 0x001D9ECF);  // 001D9EC9 call [0x009225E4]
    c.edx = R32(c.esp + 0x64u);  // 001D9ECF mov edx, [esp+0x64]
    c.esp = c.esp + 0x50u;  // 001D9ED3 add esp, 0x50
    Push(c, c.edx);  // 001D9ED6 push edx
    Push(c, c.ecx);  // 001D9ED7 push ecx
    c.eax = c.esp;  // 001D9ED8 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 001D9EDA mov [esp+0x18], esp
    W32(c.eax, c.esi);  // 001D9EDE mov [eax], esi
    CallAt(c, 0x001BA4E0, 0x001D9EE5);  // 001D9EE0 call 0x001BA4E0
    Push(c, c.esi);  // 001D9EE5 push esi
    CallAt(c, 0x0011DB20, 0x001D9EEB);  // 001D9EE6 call 0x0011DB20
    c.edi = c.eax;  // 001D9EEB mov edi, eax
    c.esp = c.esp + 0xCu;  // 001D9EED add esp, 0x0C
    if (c.edi == c.ebx) {  // 001D9EF2 jnz 0x001D9EF9
        c.edi = 0x922E94u;  // 001D9EF4 mov edi, 0x922E94
    }
    Push(c, 0x764918AEu);  // 001D9EF9 push 0x764918AE
    c.ecx = c.edi;  // 001D9EFE mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001D9F05);  // 001D9F00 call 0x0011DB70
    if (c.eax == c.ebx) {  // 001D9F07 jnz 0x001D9F1B
        c.eax = R32(0x922EB4u);  // 001D9F09 mov eax, [0x00922EB4]
        Push(c, c.eax);  // 001D9F0E push eax
        Push(c, 0x764918AEu);  // 001D9F0F push 0x764918AE
        c.ecx = c.edi;  // 001D9F14 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001D9F1B);  // 001D9F16 call 0x0011EA10
    }
    if (R32(c.eax) != 0xC028584Cu) {  // 001D9F21 jz 0x001D9F65
        Push(c, c.esi);  // 001D9F23 push esi
        CallAt(c, 0x0011DB20, 0x001D9F29);  // 001D9F24 call 0x0011DB20
        c.edi = c.eax;  // 001D9F29 mov edi, eax
        c.esp = c.esp + 0x4u;  // 001D9F2B add esp, 0x04
        if (c.edi == c.ebx) {  // 001D9F30 jnz 0x001D9F37
            c.edi = 0x922E94u;  // 001D9F32 mov edi, 0x922E94
        }
        Push(c, 0xCCEE5C1u);  // 001D9F37 push 0xCCEE5C1
        c.ecx = c.edi;  // 001D9F3C mov ecx, edi
        CallAt(c, 0x0011DB70, 0x001D9F43);  // 001D9F3E call 0x0011DB70
        if (c.eax == c.ebx) {  // 001D9F45 jnz 0x001D9F59
            c.eax = R32(0x922EB4u);  // 001D9F47 mov eax, [0x00922EB4]
            Push(c, c.eax);  // 001D9F4C push eax
            Push(c, 0xCCEE5C1u);  // 001D9F4D push 0xCCEE5C1
            c.ecx = c.edi;  // 001D9F52 mov ecx, edi
            CallAt(c, 0x0011EA10, 0x001D9F59);  // 001D9F54 call 0x0011EA10
        }
        if (R32(c.eax) == 0x1C6CEu) goto loc_001D9FE7;  // 001D9F5F jz 0x001D9FE7
    }
    Push(c, 0x3E800000u);  // 001D9F65 push 0x3E800000
    CallAt(c, 0x0011E4F0, 0x001D9F6F);  // 001D9F6A call 0x0011E4F0
    Push(c, c.esi);  // 001D9F6F push esi
    CallAt(c, 0x0011DB20, 0x001D9F75);  // 001D9F70 call 0x0011DB20
    c.edi = c.eax;  // 001D9F75 mov edi, eax
    c.esp = c.esp + 0x8u;  // 001D9F77 add esp, 0x08
    if (c.edi == c.ebx) {  // 001D9F7C jnz 0x001D9F83
        c.edi = 0x922E94u;  // 001D9F7E mov edi, 0x922E94
    }
    Push(c, 0x764918AEu);  // 001D9F83 push 0x764918AE
    c.ecx = c.edi;  // 001D9F88 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001D9F8F);  // 001D9F8A call 0x0011DB70
    if (c.eax == c.ebx) {  // 001D9F91 jnz 0x001D9FA5
        c.eax = R32(0x922EB4u);  // 001D9F93 mov eax, [0x00922EB4]
        Push(c, c.eax);  // 001D9F98 push eax
        Push(c, 0x764918AEu);  // 001D9F99 push 0x764918AE
        c.ecx = c.edi;  // 001D9F9E mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001D9FA5);  // 001D9FA0 call 0x0011EA10
    }
    Push(c, c.esi);  // 001D9FA5 push esi
    W32(c.eax, 0xC4A729A7u);  // 001D9FA6 mov dword ptr [eax], 0xC4A729A7
    CallAt(c, 0x0011DB20, 0x001D9FB1);  // 001D9FAC call 0x0011DB20
    c.edi = c.eax;  // 001D9FB1 mov edi, eax
    c.esp = c.esp + 0x4u;  // 001D9FB3 add esp, 0x04
    if (c.edi == c.ebx) {  // 001D9FB8 jnz 0x001D9FBF
        c.edi = 0x922E94u;  // 001D9FBA mov edi, 0x922E94
    }
    Push(c, 0xCCEE5C1u);  // 001D9FBF push 0xCCEE5C1
    c.ecx = c.edi;  // 001D9FC4 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001D9FCB);  // 001D9FC6 call 0x0011DB70
    if (c.eax == c.ebx) {  // 001D9FCD jnz 0x001D9FE1
        c.eax = R32(0x922EB4u);  // 001D9FCF mov eax, [0x00922EB4]
        Push(c, c.eax);  // 001D9FD4 push eax
        Push(c, 0xCCEE5C1u);  // 001D9FD5 push 0xCCEE5C1
        c.ecx = c.edi;  // 001D9FDA mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001D9FE1);  // 001D9FDC call 0x0011EA10
    }
    W32(c.eax, 0x1C6CEu);  // 001D9FE1 mov dword ptr [eax], 0x1C6CE
loc_001D9FE7:
    Push(c, c.esi);  // 001D9FE7 push esi
    CallAt(c, R32(0x922DC0u), 0x001D9FEE);  // 001D9FE8 call [0x00922DC0]
    c.esp = c.esp + 0x4u;  // 001D9FEE add esp, 0x04
    Push(c, c.eax);  // 001D9FF1 push eax
    Push(c, c.ecx);  // 001D9FF2 push ecx
    c.eax = c.esp;  // 001D9FF3 mov eax, esp
    W32(c.eax, c.esi);  // 001D9FF5 mov [eax], esi
    c.eax = c.esp + 0x8Cu;  // 001D9FF7 lea eax, [esp+0x8C]
    W32(c.esp + 0x18u, c.esp);  // 001D9FFE mov [esp+0x18], esp
    Push(c, c.eax);  // 001DA002 push eax
    CallAt(c, 0x001A1DD0, 0x001DA008);  // 001DA003 call 0x001A1DD0
    c.edi = R32(c.eax);  // 001DA008 mov edi, [eax]
    Push(c, c.esi);  // 001DA00A push esi
    CallAt(c, R32(0x922DC0u), 0x001DA011);  // 001DA00B call [0x00922DC0]
    c.esp = c.esp + 0x10u;  // 001DA011 add esp, 0x10
    if (c.edi != c.eax) goto loc_001DA061;  // 001DA016 jnz 0x001DA061
    Push(c, c.ecx);  // 001DA018 push ecx
    c.eax = c.esp;  // 001DA019 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 001DA01B mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 001DA01F mov [eax], esi
    CallAt(c, 0x001C6840, 0x001DA026);  // 001DA021 call 0x001C6840
    Push(c, c.esi);  // 001DA026 push esi
    CallAt(c, R32(0x922DC0u), 0x001DA02D);  // 001DA027 call [0x00922DC0]
    c.esp = c.esp + 0x8u;  // 001DA02D add esp, 0x08
    Push(c, c.eax);  // 001DA030 push eax
    Push(c, c.ecx);  // 001DA031 push ecx
    c.eax = c.esp;  // 001DA032 mov eax, esp
    c.ecx = c.esp + 0x74u;  // 001DA034 lea ecx, [esp+0x74]
    W32(c.esp + 0x18u, c.esp);  // 001DA038 mov [esp+0x18], esp
    Push(c, c.ecx);  // 001DA03C push ecx
    W32(c.eax, c.esi);  // 001DA03D mov [eax], esi
    CallAt(c, 0x001A1DD0, 0x001DA044);  // 001DA03F call 0x001A1DD0
    c.edi = R32(c.eax);  // 001DA044 mov edi, [eax]
    Push(c, c.esi);  // 001DA046 push esi
    CallAt(c, R32(0x922DC0u), 0x001DA04D);  // 001DA047 call [0x00922DC0]
    c.esp = c.esp + 0x10u;  // 001DA04D add esp, 0x10
    if (c.edi != c.eax) goto loc_001DA061;  // 001DA052 jnz 0x001DA061
    Push(c, 0x3E800000u);  // 001DA054 push 0x3E800000
    CallAt(c, 0x0011E4F0, 0x001DA05E);  // 001DA059 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 001DA05E add esp, 0x04
loc_001DA061:
    Push(c, 0x6D4893A9u);  // 001DA061 push 0x6D4893A9
    Push(c, c.esi);  // 001DA066 push esi
    CallAt(c, R32(0x9221A4u), 0x001DA06D);  // 001DA067 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 001DA06D add esp, 0x08
    goto loc_001D9B51;  // 001DA070 jmp 0x001D9B51
loc_001DA075:
    c.edx = R32(0x922EFCu);  // 001DA075 mov edx, [0x00922EFC]
    c.edx = c.edx + 0x98u;  // 001DA07B add edx, 0x98
    Push(c, c.edx);  // 001DA081 push edx
    c.ecx = c.esp + 0x40u;  // 001DA082 lea ecx, [esp+0x40]
    CallAt(c, 0x0011D5E0, 0x001DA08B);  // 001DA086 call 0x0011D5E0
    c.ecx = c.esp + 0x3Cu;  // 001DA08B lea ecx, [esp+0x3C]
    CallAt(c, 0x0011D640, 0x001DA094);  // 001DA08F call 0x0011D640
    c.eax = 0x1C6CEu;  // 001DA094 mov eax, 0x1C6CE
    Push(c, c.eax);  // 001DA099 push eax
    Push(c, c.edi);  // 001DA09A push edi
    Push(c, c.ecx);  // 001DA09B push ecx
    c.eax = c.esp;  // 001DA09C mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 001DA09E mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 001DA0A2 mov [eax], esi
    CallAt(c, 0x001A00C0, 0x001DA0A9);  // 001DA0A4 call 0x001A00C0
    Push(c, c.esi);  // 001DA0A9 push esi
    c.ebp = 0u;  // 001DA0AA xor ebp, ebp
    CallAt(c, R32(0x922DC0u), 0x001DA0B2);  // 001DA0AC call [0x00922DC0]
    c.esp = c.esp + 0x10u;  // 001DA0B2 add esp, 0x10
    Push(c, c.eax);  // 001DA0B5 push eax
    Push(c, c.ecx);  // 001DA0B6 push ecx
    c.eax = c.esp;  // 001DA0B7 mov eax, esp
    W32(c.eax, c.esi);  // 001DA0B9 mov [eax], esi
    c.eax = c.esp + 0x84u;  // 001DA0BB lea eax, [esp+0x84]
    W32(c.esp + 0x18u, c.esp);  // 001DA0C2 mov [esp+0x18], esp
    Push(c, c.eax);  // 001DA0C6 push eax
    CallAt(c, 0x001A1DD0, 0x001DA0CC);  // 001DA0C7 call 0x001A1DD0
    c.edi = R32(c.eax);  // 001DA0CC mov edi, [eax]
    Push(c, c.esi);  // 001DA0CE push esi
    CallAt(c, R32(0x922DC0u), 0x001DA0D5);  // 001DA0CF call [0x00922DC0]
    c.esp = c.esp + 0x10u;  // 001DA0D5 add esp, 0x10
    if (c.edi != c.eax) goto loc_001D9B51;  // 001DA0DA jnz 0x001D9B51
    if (c.edi == 0x70B89A4u) goto loc_001DA2A6;  // 001DA0E6 jz 0x001DA2A6
    if (c.edi == 0x738B1A5u) goto loc_001DA249;  // 001DA0F2 jz 0x001DA249
    if (c.edi != 0xC1165808u) goto loc_001D9B51;  // 001DA0FE jnz 0x001D9B51
    Push(c, c.ecx);  // 001DA104 push ecx
    c.eax = c.esp;  // 001DA105 mov eax, esp
    c.ecx = c.esp + 0x30u;  // 001DA107 lea ecx, [esp+0x30]
    W32(c.esp + 0x14u, c.esp);  // 001DA10B mov [esp+0x14], esp
    Push(c, c.ecx);  // 001DA10F push ecx
    W32(c.eax, c.esi);  // 001DA110 mov [eax], esi
    CallAt(c, 0x001A3FB0, 0x001DA117);  // 001DA112 call 0x001A3FB0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 001DA117 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 001DA119 add esp, 0x08
    ua = (c.ecx & 0xFF); ub = (c.ebx & 0xFF);
    Push(c, c.ecx);  // 001DA11E push ecx
    c.eax = c.esp;  // 001DA11F mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 001DA121 mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 001DA125 mov [eax], esi
    if (ua != ub) {  // 001DA127 jz 0x001DA181
        CallAt(c, 0x0018FE60, 0x001DA12E);  // 001DA129 call 0x0018FE60
        c.edx = R32(c.eax);  // 001DA12E mov edx, [eax]
        c.ecx = R32(0x8CD7DCu);  // 001DA130 mov ecx, [0x008CD7DC]
        c.esp = c.esp + 0x4u;  // 001DA136 add esp, 0x04
        c.eax = c.edx;  // 001DA139 mov eax, edx
        Push(c, c.eax);  // 001DA13B push eax
        Push(c, 0x3ECCCCCDu);  // 001DA13C push 0x3ECCCCCD
        Push(c, 0x3F800000u);  // 001DA141 push 0x3F800000
        Push(c, c.ecx);  // 001DA146 push ecx
        Push(c, c.ecx);  // 001DA147 push ecx
        c.eax = c.esp;  // 001DA148 mov eax, esp
        W32(c.esp + 0x44u, c.edx);  // 001DA14A mov [esp+0x44], edx
        W32(c.esp + 0x24u, c.esp);  // 001DA14E mov [esp+0x24], esp
        W32(c.eax, c.esi);  // 001DA152 mov [eax], esi
        CallAt(c, 0x001A3F70, 0x001DA159);  // 001DA154 call 0x001A3F70
        c.eax = R32(c.eax);  // 001DA159 mov eax, [eax]
        c.esp = c.esp + 0x4u;  // 001DA15B add esp, 0x04
        Push(c, c.eax);  // 001DA15E push eax
        c.edx = c.esp + 0x24u;  // 001DA15F lea edx, [esp+0x24]
        Push(c, c.edx);  // 001DA163 push edx
        c.eax = c.esp + 0xB4u;  // 001DA164 lea eax, [esp+0xB4]
        Push(c, c.eax);  // 001DA16B push eax
        W32(c.esp + 0x2Cu, 0x6CD13551u);  // 001DA16C mov dword ptr [esp+0x2C], 0x6CD13551
        CallAt(c, 0x00181560, 0x001DA179);  // 001DA174 call 0x00181560
        c.esp = c.esp + 0x1Cu;  // 001DA179 add esp, 0x1C
        goto loc_001DA218;  // 001DA17C jmp 0x001DA218
    }
    CallAt(c, 0x001A42C0, 0x001DA186);  // 001DA181 call 0x001A42C0
    c.eax = R32(c.eax);  // 001DA186 mov eax, [eax]
    Push(c, c.ebx);  // 001DA188 push ebx
    Push(c, 0x3F800000u);  // 001DA189 push 0x3F800000
    Push(c, 0x3ECCCCCDu);  // 001DA18E push 0x3ECCCCCD
    Push(c, 0x3F800000u);  // 001DA193 push 0x3F800000
    Push(c, c.eax);  // 001DA198 push eax
    Push(c, c.esi);  // 001DA199 push esi
    CallAt(c, R32(0x9225D8u), 0x001DA1A0);  // 001DA19A call [0x009225D8]
    c.esp = c.esp + 0x1Cu;  // 001DA1A0 add esp, 0x1C
    Push(c, 0x8CE724u);  // 001DA1A3 push 0x8CE724
    Push(c, 0x8CE730u);  // 001DA1A8 push 0x8CE730
    Push(c, 0x8CE748u);  // 001DA1AD push 0x8CE748
    Push(c, 0x8CE73Cu);  // 001DA1B2 push 0x8CE73C
    Push(c, 0x8CE700u);  // 001DA1B7 push 0x8CE700
    Push(c, 0x8CE70Cu);  // 001DA1BC push 0x8CE70C
    Push(c, c.ecx);  // 001DA1C1 push ecx
    c.eax = c.esp;  // 001DA1C2 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 001DA1C4 mov [esp+0x2C], esp
    Push(c, 0x19FF70u);  // 001DA1C8 push 0x19FF70
    Push(c, c.ebx);  // 001DA1CD push ebx
    Push(c, c.ebx);  // 001DA1CE push ebx
    Push(c, c.ebx);  // 001DA1CF push ebx
    Push(c, c.ebx);  // 001DA1D0 push ebx
    W32(c.eax, c.esi);  // 001DA1D1 mov [eax], esi
    CallAt(c, 0x001E53E0, 0x001DA1D8);  // 001DA1D3 call 0x001E53E0
    c.esp = c.esp + 0x2Cu;  // 001DA1D8 add esp, 0x2C
    c.eax = c.esp;  // 001DA1DB mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 001DA1DD mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 001DA1E1 mov [eax], esi
    CallAt(c, 0x0018FE60, 0x001DA1E8);  // 001DA1E3 call 0x0018FE60
    c.ecx = R32(c.eax);  // 001DA1E8 mov ecx, [eax]
    c.eax = R32(0x8CD7DCu);  // 001DA1EA mov eax, [0x008CD7DC]
    Push(c, c.ebx);  // 001DA1EF push ebx
    c.edx = c.ecx;  // 001DA1F0 mov edx, ecx
    Push(c, c.edx);  // 001DA1F2 push edx
    Push(c, 0x3E4CCCCDu);  // 001DA1F3 push 0x3E4CCCCD
    Push(c, 0x3F800000u);  // 001DA1F8 push 0x3F800000
    Push(c, c.eax);  // 001DA1FD push eax
    W32(c.esp + 0x4Cu, c.ecx);  // 001DA1FE mov [esp+0x4C], ecx
    c.ecx = R32(0x8CE6B8u);  // 001DA202 mov ecx, [0x008CE6B8]
    Push(c, c.ecx);  // 001DA208 push ecx
    Push(c, 0x6CD13551u);  // 001DA209 push 0x6CD13551
    Push(c, c.esi);  // 001DA20E push esi
    CallAt(c, R32(0x9225E4u), 0x001DA215);  // 001DA20F call [0x009225E4]
    c.esp = c.esp + 0x24u;  // 001DA215 add esp, 0x24
loc_001DA218:
    c.edx = R32(c.esp + 0x14u);  // 001DA218 mov edx, [esp+0x14]
    Push(c, c.edx);  // 001DA21C push edx
loc_001DA21D:
    Push(c, c.ecx);  // 001DA21D push ecx
    c.eax = c.esp;  // 001DA21E mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 001DA220 mov [esp+0x18], esp
    W32(c.eax, c.esi);  // 001DA224 mov [eax], esi
    CallAt(c, 0x001BA4E0, 0x001DA22B);  // 001DA226 call 0x001BA4E0
    Push(c, 0x3E4CCCCDu);  // 001DA22B push 0x3E4CCCCD
    CallAt(c, 0x0011E4F0, 0x001DA235);  // 001DA230 call 0x0011E4F0
    Push(c, 0x6D4893A9u);  // 001DA235 push 0x6D4893A9
    Push(c, c.esi);  // 001DA23A push esi
    CallAt(c, R32(0x9221A4u), 0x001DA241);  // 001DA23B call [0x009221A4]
    c.esp = c.esp + 0x14u;  // 001DA241 add esp, 0x14
    goto loc_001D9B51;  // 001DA244 jmp 0x001D9B51
loc_001DA249:
    c.eax = R32(0x8CD7DCu);  // 001DA249 mov eax, [0x008CD7DC]
    c.ecx = R32(0x8CF0FCu);  // 001DA24E mov ecx, [0x008CF0FC]
    Push(c, c.ebx);  // 001DA254 push ebx
    Push(c, 0x3F800000u);  // 001DA255 push 0x3F800000
    Push(c, 0x3E99999Au);  // 001DA25A push 0x3E99999A
    Push(c, 0x3F800000u);  // 001DA25F push 0x3F800000
    Push(c, c.eax);  // 001DA264 push eax
    Push(c, c.ecx);  // 001DA265 push ecx
    Push(c, 0x6CD13551u);  // 001DA266 push 0x6CD13551
    Push(c, c.esi);  // 001DA26B push esi
    CallAt(c, R32(0x9225E4u), 0x001DA272);  // 001DA26C call [0x009225E4]
    c.edx = R32(c.esp + 0x34u);  // 001DA272 mov edx, [esp+0x34]
    c.esp = c.esp + 0x20u;  // 001DA276 add esp, 0x20
    Push(c, c.edx);  // 001DA279 push edx
    Push(c, c.ecx);  // 001DA27A push ecx
    c.eax = c.esp;  // 001DA27B mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 001DA27D mov [esp+0x18], esp
    W32(c.eax, c.esi);  // 001DA281 mov [eax], esi
    CallAt(c, 0x001BA4E0, 0x001DA288);  // 001DA283 call 0x001BA4E0
    Push(c, 0x3E800000u);  // 001DA288 push 0x3E800000
    CallAt(c, 0x0011E4F0, 0x001DA292);  // 001DA28D call 0x0011E4F0
    Push(c, 0x6D4893A9u);  // 001DA292 push 0x6D4893A9
    Push(c, c.esi);  // 001DA297 push esi
    CallAt(c, R32(0x9221A4u), 0x001DA29E);  // 001DA298 call [0x009221A4]
    c.esp = c.esp + 0x14u;  // 001DA29E add esp, 0x14
    goto loc_001D9B51;  // 001DA2A1 jmp 0x001D9B51
loc_001DA2A6:
    Push(c, c.ecx);  // 001DA2A6 push ecx
    c.eax = c.esp;  // 001DA2A7 mov eax, esp
    W32(c.eax, c.esi);  // 001DA2A9 mov [eax], esi
    c.eax = c.esp + 0x2Au;  // 001DA2AB lea eax, [esp+0x2A]
    W32(c.esp + 0x14u, c.esp);  // 001DA2AF mov [esp+0x14], esp
    Push(c, c.eax);  // 001DA2B3 push eax
    CallAt(c, 0x001A1510, 0x001DA2B9);  // 001DA2B4 call 0x001A1510
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 001DA2B9 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 001DA2BB add esp, 0x08
    ua = (c.ecx & 0xFF); ub = (c.ebx & 0xFF);
    Push(c, 0x3F19999Au);  // 001DA2C0 push 0x3F19999A
    if (ua == ub) goto loc_001DA77A;  // 001DA2C5 jz 0x001DA77A
    c.ecx = R32(0x8CDA7Cu);  // 001DA2CB mov ecx, [0x008CDA7C]
    Push(c, c.ecx);  // 001DA2D1 push ecx
    Push(c, c.esi);  // 001DA2D2 push esi
    CallAt(c, R32(0x9225D4u), 0x001DA2D9);  // 001DA2D3 call [0x009225D4]
    c.edi = R32(c.esp + 0x34u);  // 001DA2D9 mov edi, [esp+0x34]
    c.esp = c.esp + 0xCu;  // 001DA2DD add esp, 0x0C
    Push(c, c.edi);  // 001DA2E0 push edi
    Push(c, c.ecx);  // 001DA2E1 push ecx
    c.eax = c.esp;  // 001DA2E2 mov eax, esp
    c.edx = c.esp + 0x35u;  // 001DA2E4 lea edx, [esp+0x35]
    W32(c.esp + 0x18u, c.esp);  // 001DA2E8 mov [esp+0x18], esp
    Push(c, c.edx);  // 001DA2EC push edx
    W32(c.eax, c.esi);  // 001DA2ED mov [eax], esi
    CallAt(c, 0x001ABB70, 0x001DA2F4);  // 001DA2EF call 0x001ABB70
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 001DA2F4 mov cl, byte ptr [eax]
    c.esp = c.esp + 0xCu;  // 001DA2F6 add esp, 0x0C
    ua = (c.ecx & 0xFF); ub = (c.ebx & 0xFF);
    Push(c, c.ecx);  // 001DA2FB push ecx
    c.eax = c.esp;  // 001DA2FC mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 001DA2FE mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 001DA302 mov [eax], esi
    if (ua != ub) {  // 001DA304 jz 0x001DA32E
        CallAt(c, 0x0018FE60, 0x001DA30B);  // 001DA306 call 0x0018FE60
        c.eax = R32(c.eax);  // 001DA30B mov eax, [eax]
        c.edx = R32(0x8CD7DCu);  // 001DA30D mov edx, [0x008CD7DC]
        Push(c, c.ebx);  // 001DA313 push ebx
        c.ecx = c.eax;  // 001DA314 mov ecx, eax
        Push(c, c.ecx);  // 001DA316 push ecx
        Push(c, 0x3F000000u);  // 001DA317 push 0x3F000000
        Push(c, 0x3DCCCCCDu);  // 001DA31C push 0x3DCCCCCD
        W32(c.esp + 0x4Cu, c.eax);  // 001DA321 mov [esp+0x4C], eax
        c.eax = R32(0x8CDA7Cu);  // 001DA325 mov eax, [0x008CDA7C]
        Push(c, c.edx);  // 001DA32A push edx
        Push(c, c.eax);  // 001DA32B push eax
        goto loc_001DA354;  // 001DA32C jmp 0x001DA354
    }
    CallAt(c, 0x0018FE60, 0x001DA333);  // 001DA32E call 0x0018FE60
    c.ecx = R32(c.eax);  // 001DA333 mov ecx, [eax]
    c.eax = R32(0x8CD7DCu);  // 001DA335 mov eax, [0x008CD7DC]
    Push(c, c.ebx);  // 001DA33A push ebx
    c.edx = c.ecx;  // 001DA33B mov edx, ecx
    Push(c, c.edx);  // 001DA33D push edx
    Push(c, 0x3F000000u);  // 001DA33E push 0x3F000000
    Push(c, 0x3F800000u);  // 001DA343 push 0x3F800000
    W32(c.esp + 0x54u, c.ecx);  // 001DA348 mov [esp+0x54], ecx
    c.ecx = R32(0x8CDA7Cu);  // 001DA34C mov ecx, [0x008CDA7C]
    Push(c, c.eax);  // 001DA352 push eax
    Push(c, c.ecx);  // 001DA353 push ecx
loc_001DA354:
    Push(c, c.esi);  // 001DA354 push esi
    CallAt(c, R32(0x9225C8u), 0x001DA35B);  // 001DA355 call [0x009225C8]
    c.esp = c.esp + 0x20u;  // 001DA35B add esp, 0x20
    Push(c, c.ecx);  // 001DA35E push ecx
    c.eax = c.esp;  // 001DA35F mov eax, esp
    c.edx = c.esp + 0x33u;  // 001DA361 lea edx, [esp+0x33]
    W32(c.esp + 0x14u, c.esp);  // 001DA365 mov [esp+0x14], esp
    Push(c, c.edx);  // 001DA369 push edx
    W32(c.eax, c.esi);  // 001DA36A mov [eax], esi
    CallAt(c, 0x001A4440, 0x001DA371);  // 001DA36C call 0x001A4440
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 001DA371 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 001DA373 add esp, 0x08
    ua = (c.ecx & 0xFF); ub = (c.ebx & 0xFF);
    Push(c, c.ecx);  // 001DA378 push ecx
    c.eax = c.esp;  // 001DA379 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 001DA37B mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 001DA37F mov [eax], esi
    if (ua != ub) {  // 001DA381 jz 0x001DA3AF
        CallAt(c, 0x001A4400, 0x001DA388);  // 001DA383 call 0x001A4400
        c.eax = R32(c.eax);  // 001DA388 mov eax, [eax]
        Push(c, c.ebx);  // 001DA38A push ebx
        Push(c, 0x3F800000u);  // 001DA38B push 0x3F800000
        Push(c, 0x3F000000u);  // 001DA390 push 0x3F000000
        Push(c, 0x3F800000u);  // 001DA395 push 0x3F800000
        Push(c, c.eax);  // 001DA39A push eax
        Push(c, 0x6CD13551u);  // 001DA39B push 0x6CD13551
        Push(c, c.esi);  // 001DA3A0 push esi
        CallAt(c, R32(0x9225E0u), 0x001DA3A7);  // 001DA3A1 call [0x009225E0]
        c.esp = c.esp + 0x20u;  // 001DA3A7 add esp, 0x20
        goto loc_001DA6F9;  // 001DA3AA jmp 0x001DA6F9
    }
    CallAt(c, 0x00197F50, 0x001DA3B4);  // 001DA3AF call 0x00197F50
    c.esp = c.esp + 0x4u;  // 001DA3B4 add esp, 0x04
    c.edi = c.eax;  // 001DA3B7 mov edi, eax
    CallAt(c, R32(0x9223C4u), 0x001DA3BF);  // 001DA3B9 call [0x009223C4]
    c.edi = R32(c.edi);  // 001DA3BF mov edi, [edi]
    c.ecx = 0u;  // 001DA3C1 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(c.edi)) ? 1u : 0u);  // 001DA3C5 setl cl
    c.eax = c.ecx;  // 001DA3C8 mov eax, ecx
    Push(c, c.ecx);  // 001DA3CA push ecx
    ua = c.eax; ub = c.ebx;
    c.eax = c.esp;  // 001DA3CD mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 001DA3CF mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 001DA3D3 mov [eax], esi
    if (ua != ub) {  // 001DA3D5 jz 0x001DA46E
        CallAt(c, 0x00195FC0, 0x001DA3E0);  // 001DA3DB call 0x00195FC0
        c.ecx = R32(c.eax);  // 001DA3E0 mov ecx, [eax]
        c.esp = c.esp + 0x4u;  // 001DA3E2 add esp, 0x04
        if (c.ecx == 0x3798B4u) {  // 001DA3EB jnz 0x001DA415
            c.edx = R32(0x8CF744u);  // 001DA3ED mov edx, [0x008CF744]
            Push(c, 0x3F800000u);  // 001DA3F3 push 0x3F800000
            Push(c, 0x3E99999Au);  // 001DA3F8 push 0x3E99999A
            Push(c, 0x3F800000u);  // 001DA3FD push 0x3F800000
            Push(c, c.edx);  // 001DA402 push edx
            c.eax = c.esp + 0x20u;  // 001DA403 lea eax, [esp+0x20]
            Push(c, c.eax);  // 001DA407 push eax
            c.ecx = c.esp + 0xB0u;  // 001DA408 lea ecx, [esp+0xB0]
            Push(c, c.ecx);  // 001DA40F push ecx
            goto loc_001DA6AD;  // 001DA410 jmp 0x001DA6AD
        }
        Push(c, c.ecx);  // 001DA415 push ecx
        c.eax = c.esp;  // 001DA416 mov eax, esp
        W32(c.esp + 0x14u, c.esp);  // 001DA418 mov [esp+0x14], esp
        W32(c.eax, c.esi);  // 001DA41C mov [eax], esi
        CallAt(c, 0x00195FC0, 0x001DA423);  // 001DA41E call 0x00195FC0
        c.ecx = R32(c.eax);  // 001DA423 mov ecx, [eax]
        c.esp = c.esp + 0x4u;  // 001DA425 add esp, 0x04
        Push(c, 0x3F800000u);  // 001DA428 push 0x3F800000
        Push(c, 0x3E99999Au);  // 001DA42D push 0x3E99999A
        ua = c.ecx; ub = 0x7151174u;
        c.eax = c.esp + 0x18u;  // 001DA438 lea eax, [esp+0x18]
        W32(c.esp + 0x18u, 0x6CD13551u);  // 001DA43C mov dword ptr [esp+0x18], 0x6CD13551
        Push(c, 0x3F800000u);  // 001DA444 push 0x3F800000
        c.ecx = c.esp + 0xA8u;  // 001DA449 lea ecx, [esp+0xA8]
        if (ua == ub) {  // 001DA450 jnz 0x001DA460
            c.edx = R32(0x8CF750u);  // 001DA452 mov edx, [0x008CF750]
            Push(c, c.edx);  // 001DA458 push edx
            Push(c, c.eax);  // 001DA459 push eax
            Push(c, c.ecx);  // 001DA45A push ecx
            goto loc_001DA6B5;  // 001DA45B jmp 0x001DA6B5
        }
        c.edx = R32(0x8CF75Cu);  // 001DA460 mov edx, [0x008CF75C]
        Push(c, c.edx);  // 001DA466 push edx
        Push(c, c.eax);  // 001DA467 push eax
        Push(c, c.ecx);  // 001DA468 push ecx
        goto loc_001DA6B5;  // 001DA469 jmp 0x001DA6B5
    }
    CallAt(c, 0x0018E820, 0x001DA473);  // 001DA46E call 0x0018E820
    c.xmm[0].f[0] = float(int32_t(R32(c.eax)));  // 001DA473 cvtsi2ss xmm0, [eax]
    c.esp = c.esp + 0x4u;  // 001DA477 add esp, 0x04
    if (c.xmm[0].f[0] > F(0x83EB24u)) {  // 001DA481 jbe 0x001DA48A
        c.eax = 0x1u;  // 001DA483 mov eax, 0x01
        goto loc_001DA48C;  // 001DA488 jmp 0x001DA48C
    }
    c.eax = 0u;  // 001DA48A xor eax, eax
loc_001DA48C:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 001DA48C cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 001DA497 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_001DA67D;  // 001DA49B jnp 0x001DA67D
    Push(c, c.ecx);  // 001DA4A1 push ecx
    c.eax = c.esp;  // 001DA4A2 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 001DA4A4 mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 001DA4A8 mov [eax], esi
    CallAt(c, 0x00192F60, 0x001DA4AF);  // 001DA4AA call 0x00192F60
    c.xmm[0].f[0] = float(int32_t(R32(c.eax)));  // 001DA4AF cvtsi2ss xmm0, [eax]
    c.esp = c.esp + 0x4u;  // 001DA4B3 add esp, 0x04
    if (c.xmm[0].f[0] > F(0x83EB24u)) {  // 001DA4BD jbe 0x001DA4C6
        c.eax = 0x1u;  // 001DA4BF mov eax, 0x01
        goto loc_001DA4C8;  // 001DA4C4 jmp 0x001DA4C8
    }
    c.eax = 0u;  // 001DA4C6 xor eax, eax
loc_001DA4C8:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 001DA4C8 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 001DA4D3 lahf
    Push(c, c.ecx);  // 001DA4D4 push ecx
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    W32(c.esp + 0x14u, c.esp);  // 001DA4D8 mov [esp+0x14], esp
    c.eax = c.esp;  // 001DA4DC mov eax, esp
    if (EvenParity(ua & ub)) goto loc_001DA51A;  // 001DA4DE jp 0x001DA51A
    W32(c.eax, c.esi);  // 001DA4E0 mov [eax], esi
    CallAt(c, 0x00192F60, 0x001DA4E7);  // 001DA4E2 call 0x00192F60
    c.xmm[0].f[0] = float(int32_t(R32(c.eax)));  // 001DA4E7 cvtsi2ss xmm0, [eax]
    LoadSS(c, 1, R32(0x83EB28u));  // 001DA4EB movss xmm1, dword ptr [0x0083EB28]
    c.esp = c.esp + 0x4u;  // 001DA4F3 add esp, 0x04
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 001DA4F9 jbe 0x001DA502
        c.eax = 0x1u;  // 001DA4FB mov eax, 0x01
        goto loc_001DA504;  // 001DA500 jmp 0x001DA504
    }
    c.eax = 0u;  // 001DA502 xor eax, eax
loc_001DA504:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 001DA504 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 001DA50F lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_001DA57E;  // 001DA513 jp 0x001DA57E
    goto loc_001DA5E6;  // 001DA515 jmp 0x001DA5E6
loc_001DA51A:
    LoadSS(c, 0, R32(0x83EDC8u));  // 001DA51A movss xmm0, dword ptr [0x0083EDC8]
    W32(c.eax, c.xmm[0].u[0]);  // 001DA522 movss [eax], xmm0
    c.edx = R32(0x8CF768u);  // 001DA526 mov edx, [0x008CF768]
    Push(c, c.edx);  // 001DA52C push edx
    Push(c, c.ecx);  // 001DA52D push ecx
    c.eax = c.esp;  // 001DA52E mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 001DA530 movss [eax], xmm0
    c.eax = R32(0x8CF75Cu);  // 001DA534 mov eax, [0x008CF75C]
    LoadSS(c, 0, R32(0x83EBF8u));  // 001DA539 movss xmm0, dword ptr [0x0083EBF8]
    W32(c.esp + 0x1Cu, c.esp);  // 001DA541 mov [esp+0x1C], esp
    Push(c, c.eax);  // 001DA545 push eax
    Push(c, c.ecx);  // 001DA546 push ecx
    c.eax = c.esp;  // 001DA547 mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 001DA549 movss [eax], xmm0
    c.ecx = R32(0x8CF744u);  // 001DA54D mov ecx, [0x008CF744]
    LoadSS(c, 0, R32(0x83EBC0u));  // 001DA553 movss xmm0, dword ptr [0x0083EBC0]
    W32(c.esp + 0x24u, c.esp);  // 001DA55B mov [esp+0x24], esp
    Push(c, c.ecx);  // 001DA55F push ecx
    Push(c, c.ecx);  // 001DA560 push ecx
    c.eax = c.esp;  // 001DA561 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 001DA563 mov [esp+0x2C], esp
    c.edx = c.esp + 0x90u;  // 001DA567 lea edx, [esp+0x90]
    Push(c, c.ebp);  // 001DA56E push ebp
    Push(c, c.edx);  // 001DA56F push edx
    W32(c.eax, c.xmm[0].u[0]);  // 001DA570 movss [eax], xmm0
    CallAt(c, 0x001BA0D0, 0x001DA579);  // 001DA574 call 0x001BA0D0
    c.ebp = R32(c.eax);  // 001DA579 mov ebp, [eax]
    c.esp = c.esp + 0x24u;  // 001DA57B add esp, 0x24
loc_001DA57E:
    LoadSS(c, 0, R32(0x83EDC8u));  // 001DA57E movss xmm0, dword ptr [0x0083EDC8]
    Push(c, c.ecx);  // 001DA586 push ecx
    c.eax = c.esp;  // 001DA587 mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 001DA589 movss [eax], xmm0
    c.eax = R32(0x8CF768u);  // 001DA58D mov eax, [0x008CF768]
    W32(c.esp + 0x14u, c.esp);  // 001DA592 mov [esp+0x14], esp
    Push(c, c.eax);  // 001DA596 push eax
    Push(c, c.ecx);  // 001DA597 push ecx
    c.eax = c.esp;  // 001DA598 mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 001DA59A movss [eax], xmm0
    c.ecx = R32(0x8CF75Cu);  // 001DA59E mov ecx, [0x008CF75C]
    LoadSS(c, 0, R32(0x83EBF8u));  // 001DA5A4 movss xmm0, dword ptr [0x0083EBF8]
    W32(c.esp + 0x1Cu, c.esp);  // 001DA5AC mov [esp+0x1C], esp
    Push(c, c.ecx);  // 001DA5B0 push ecx
    Push(c, c.ecx);  // 001DA5B1 push ecx
    c.eax = c.esp;  // 001DA5B2 mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 001DA5B4 movss [eax], xmm0
    c.edx = R32(0x8CF750u);  // 001DA5B8 mov edx, [0x008CF750]
    LoadSS(c, 0, R32(0x83EBC0u));  // 001DA5BE movss xmm0, dword ptr [0x0083EBC0]
    W32(c.esp + 0x24u, c.esp);  // 001DA5C6 mov [esp+0x24], esp
    Push(c, c.edx);  // 001DA5CA push edx
    Push(c, c.ecx);  // 001DA5CB push ecx
    c.eax = c.esp;  // 001DA5CC mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 001DA5CE mov [esp+0x2C], esp
    W32(c.eax, c.xmm[0].u[0]);  // 001DA5D2 movss [eax], xmm0
    c.eax = c.esp + 0x7Cu;  // 001DA5D6 lea eax, [esp+0x7C]
    Push(c, c.ebp);  // 001DA5DA push ebp
    Push(c, c.eax);  // 001DA5DB push eax
    CallAt(c, 0x001BA0D0, 0x001DA5E1);  // 001DA5DC call 0x001BA0D0
    c.ebp = R32(c.eax);  // 001DA5E1 mov ebp, [eax]
    c.esp = c.esp + 0x24u;  // 001DA5E3 add esp, 0x24
loc_001DA5E6:
    LoadSS(c, 0, R32(0x83F0D4u));  // 001DA5E6 movss xmm0, dword ptr [0x0083F0D4]
    Push(c, c.ecx);  // 001DA5EE push ecx
    c.eax = c.esp;  // 001DA5EF mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 001DA5F1 movss [eax], xmm0
    c.ecx = R32(0x8CF768u);  // 001DA5F5 mov ecx, [0x008CF768]
    W32(c.esp + 0x14u, c.esp);  // 001DA5FB mov [esp+0x14], esp
    Push(c, c.ecx);  // 001DA5FF push ecx
    Push(c, c.ecx);  // 001DA600 push ecx
    c.eax = c.esp;  // 001DA601 mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 001DA603 movss [eax], xmm0
    c.edx = R32(0x8CF75Cu);  // 001DA607 mov edx, [0x008CF75C]
    LoadSS(c, 0, R32(0x83ED7Cu));  // 001DA60D movss xmm0, dword ptr [0x0083ED7C]
    W32(c.esp + 0x1Cu, c.esp);  // 001DA615 mov [esp+0x1C], esp
    Push(c, c.edx);  // 001DA619 push edx
    Push(c, c.ecx);  // 001DA61A push ecx
    c.eax = c.esp;  // 001DA61B mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 001DA61D movss [eax], xmm0
    c.eax = R32(0x8CF744u);  // 001DA621 mov eax, [0x008CF744]
    LoadSS(c, 0, R32(0x83EBC0u));  // 001DA626 movss xmm0, dword ptr [0x0083EBC0]
    W32(c.esp + 0x24u, c.esp);  // 001DA62E mov [esp+0x24], esp
    Push(c, c.eax);  // 001DA632 push eax
    Push(c, c.ecx);  // 001DA633 push ecx
    c.eax = c.esp;  // 001DA634 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 001DA636 mov [esp+0x2C], esp
    c.ecx = c.esp + 0x84u;  // 001DA63A lea ecx, [esp+0x84]
    Push(c, c.ebp);  // 001DA641 push ebp
    Push(c, c.ecx);  // 001DA642 push ecx
    W32(c.eax, c.xmm[0].u[0]);  // 001DA643 movss [eax], xmm0
    CallAt(c, 0x001BA0D0, 0x001DA64C);  // 001DA647 call 0x001BA0D0
    c.eax = R32(c.eax);  // 001DA64C mov eax, [eax]
    Push(c, 0x3F800000u);  // 001DA64E push 0x3F800000
    Push(c, 0x3E99999Au);  // 001DA653 push 0x3E99999A
    Push(c, 0x3F800000u);  // 001DA658 push 0x3F800000
    Push(c, c.eax);  // 001DA65D push eax
    c.edx = c.esp + 0x44u;  // 001DA65E lea edx, [esp+0x44]
    Push(c, c.edx);  // 001DA662 push edx
    c.eax = c.esp + 0xD4u;  // 001DA663 lea eax, [esp+0xD4]
    Push(c, c.eax);  // 001DA66A push eax
    W32(c.esp + 0x4Cu, 0x6CD13551u);  // 001DA66B mov dword ptr [esp+0x4C], 0x6CD13551
    CallAt(c, 0x00181530, 0x001DA678);  // 001DA673 call 0x00181530
    c.esp = c.esp + 0x3Cu;  // 001DA678 add esp, 0x3C
    goto loc_001DA6BD;  // 001DA67B jmp 0x001DA6BD
loc_001DA67D:
    Push(c, 0x3F800000u);  // 001DA67D push 0x3F800000
    Push(c, 0x3E99999Au);  // 001DA682 push 0x3E99999A
    Push(c, 0x3F800000u);  // 001DA687 push 0x3F800000
    Push(c, c.ecx);  // 001DA68C push ecx
    c.eax = c.esp;  // 001DA68D mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 001DA68F mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 001DA693 mov [eax], esi
    CallAt(c, 0x001A3E30, 0x001DA69A);  // 001DA695 call 0x001A3E30
    c.eax = R32(c.eax);  // 001DA69A mov eax, [eax]
    c.esp = c.esp + 0x4u;  // 001DA69C add esp, 0x04
    Push(c, c.eax);  // 001DA69F push eax
    c.ecx = c.esp + 0x20u;  // 001DA6A0 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 001DA6A4 push ecx
    c.edx = c.esp + 0xB0u;  // 001DA6A5 lea edx, [esp+0xB0]
    Push(c, c.edx);  // 001DA6AC push edx
loc_001DA6AD:
    W32(c.esp + 0x28u, 0x6CD13551u);  // 001DA6AD mov dword ptr [esp+0x28], 0x6CD13551
loc_001DA6B5:
    CallAt(c, 0x00181530, 0x001DA6BA);  // 001DA6B5 call 0x00181530
    c.esp = c.esp + 0x18u;  // 001DA6BA add esp, 0x18
loc_001DA6BD:
    Push(c, 0x8CDAACu);  // 001DA6BD push 0x8CDAAC
    Push(c, 0x8CDAB8u);  // 001DA6C2 push 0x8CDAB8
    Push(c, 0x8CDAD0u);  // 001DA6C7 push 0x8CDAD0
    Push(c, 0x8CDAC4u);  // 001DA6CC push 0x8CDAC4
    Push(c, 0x8CDA88u);  // 001DA6D1 push 0x8CDA88
    Push(c, 0x8CDA94u);  // 001DA6D6 push 0x8CDA94
    Push(c, c.ecx);  // 001DA6DB push ecx
    c.eax = c.esp;  // 001DA6DC mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 001DA6DE mov [esp+0x2C], esp
    Push(c, 0x19FF70u);  // 001DA6E2 push 0x19FF70
    Push(c, c.ebx);  // 001DA6E7 push ebx
    Push(c, c.ebx);  // 001DA6E8 push ebx
    Push(c, c.ebx);  // 001DA6E9 push ebx
    Push(c, c.ebx);  // 001DA6EA push ebx
    W32(c.eax, c.esi);  // 001DA6EB mov [eax], esi
    CallAt(c, 0x001E53E0, 0x001DA6F2);  // 001DA6ED call 0x001E53E0
    c.edi = R32(c.esp + 0x58u);  // 001DA6F2 mov edi, [esp+0x58]
    c.esp = c.esp + 0x30u;  // 001DA6F6 add esp, 0x30
loc_001DA6F9:
    c.eax = R32(c.esp + 0x14u);  // 001DA6F9 mov eax, [esp+0x14]
    Push(c, c.eax);  // 001DA6FD push eax
    Push(c, c.ecx);  // 001DA6FE push ecx
    c.eax = c.esp;  // 001DA6FF mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 001DA701 mov [esp+0x18], esp
    W32(c.eax, c.esi);  // 001DA705 mov [eax], esi
    CallAt(c, 0x001BA4E0, 0x001DA70C);  // 001DA707 call 0x001BA4E0
    c.esp = c.esp + 0x8u;  // 001DA70C add esp, 0x08
    Push(c, c.edi);  // 001DA70F push edi
    Push(c, c.ecx);  // 001DA710 push ecx
    c.eax = c.esp;  // 001DA711 mov eax, esp
    c.ecx = c.esp + 0x2Du;  // 001DA713 lea ecx, [esp+0x2D]
    W32(c.esp + 0x18u, c.esp);  // 001DA717 mov [esp+0x18], esp
    Push(c, c.ecx);  // 001DA71B push ecx
    W32(c.eax, c.esi);  // 001DA71C mov [eax], esi
    CallAt(c, 0x001ABB70, 0x001DA723);  // 001DA71E call 0x001ABB70
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 001DA723 mov cl, byte ptr [eax]
    c.esp = c.esp + 0xCu;  // 001DA725 add esp, 0x0C
    if ((c.ecx & 0xFF) != (c.ebx & 0xFF)) {  // 001DA72A jz 0x001DA759
        c.edx = R32(0x922EA8u);  // 001DA72C mov edx, [0x00922EA8]
        Push(c, c.edx);  // 001DA732 push edx
        Push(c, c.edi);  // 001DA733 push edi
        Push(c, c.ecx);  // 001DA734 push ecx
        c.eax = c.esp;  // 001DA735 mov eax, esp
        W32(c.esp + 0x1Cu, c.esp);  // 001DA737 mov [esp+0x1C], esp
        W32(c.eax, c.esi);  // 001DA73B mov [eax], esi
        CallAt(c, 0x001C99F0, 0x001DA742);  // 001DA73D call 0x001C99F0
        c.esp = c.esp + 0xCu;  // 001DA742 add esp, 0x0C
        Push(c, 0x6D4893A9u);  // 001DA745 push 0x6D4893A9
        Push(c, c.esi);  // 001DA74A push esi
        CallAt(c, R32(0x9221A4u), 0x001DA751);  // 001DA74B call [0x009221A4]
        c.esp = c.esp + 0x8u;  // 001DA751 add esp, 0x08
        goto loc_001D9B51;  // 001DA754 jmp 0x001D9B51
    }
    Push(c, 0x3E4CCCCDu);  // 001DA759 push 0x3E4CCCCD
    CallAt(c, 0x0011E4F0, 0x001DA763);  // 001DA75E call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 001DA763 add esp, 0x04
    Push(c, 0x6D4893A9u);  // 001DA766 push 0x6D4893A9
    Push(c, c.esi);  // 001DA76B push esi
    CallAt(c, R32(0x9221A4u), 0x001DA772);  // 001DA76C call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 001DA772 add esp, 0x08
    goto loc_001D9B51;  // 001DA775 jmp 0x001D9B51
loc_001DA77A:
    c.eax = R32(0x8CDA7Cu);  // 001DA77A mov eax, [0x008CDA7C]
    Push(c, c.eax);  // 001DA77F push eax
    Push(c, c.esi);  // 001DA780 push esi
    CallAt(c, R32(0x9225D4u), 0x001DA787);  // 001DA781 call [0x009225D4]
    c.esp = c.esp + 0x8u;  // 001DA787 add esp, 0x08
    c.eax = c.esp;  // 001DA78A mov eax, esp
    c.ecx = c.esp + 0x32u;  // 001DA78C lea ecx, [esp+0x32]
    W32(c.esp + 0x14u, c.esp);  // 001DA790 mov [esp+0x14], esp
    Push(c, c.ecx);  // 001DA794 push ecx
    W32(c.eax, c.esi);  // 001DA795 mov [eax], esi
    CallAt(c, 0x001A4050, 0x001DA79C);  // 001DA797 call 0x001A4050
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 001DA79C mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 001DA79E add esp, 0x08
    ua = (c.ecx & 0xFF); ub = (c.ebx & 0xFF);
    Push(c, c.ecx);  // 001DA7A3 push ecx
    c.eax = c.esp;  // 001DA7A4 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 001DA7A6 mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 001DA7AA mov [eax], esi
    if (ua != ub) {  // 001DA7AC jz 0x001DA7D2
        CallAt(c, 0x001A4010, 0x001DA7B3);  // 001DA7AE call 0x001A4010
        c.edx = R32(0x8CD7DCu);  // 001DA7B3 mov edx, [0x008CD7DC]
        c.eax = R32(c.eax);  // 001DA7B9 mov eax, [eax]
        Push(c, c.ebx);  // 001DA7BB push ebx
        Push(c, 0x3F800000u);  // 001DA7BC push 0x3F800000
        Push(c, 0x3E99999Au);  // 001DA7C1 push 0x3E99999A
        Push(c, 0x3F800000u);  // 001DA7C6 push 0x3F800000
        Push(c, c.edx);  // 001DA7CB push edx
        Push(c, c.eax);  // 001DA7CC push eax
        goto loc_001DAB42;  // 001DA7CD jmp 0x001DAB42
    }
    CallAt(c, 0x00197F50, 0x001DA7D7);  // 001DA7D2 call 0x00197F50
    c.esp = c.esp + 0x4u;  // 001DA7D7 add esp, 0x04
    c.edi = c.eax;  // 001DA7DA mov edi, eax
    CallAt(c, R32(0x9223C4u), 0x001DA7E2);  // 001DA7DC call [0x009223C4]
    c.edi = R32(c.edi);  // 001DA7E2 mov edi, [edi]
    c.ecx = 0u;  // 001DA7E4 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(c.edi)) ? 1u : 0u);  // 001DA7E8 setl cl
    c.eax = c.ecx;  // 001DA7EB mov eax, ecx
    Push(c, c.ecx);  // 001DA7ED push ecx
    ua = c.eax; ub = c.ebx;
    c.eax = c.esp;  // 001DA7F0 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 001DA7F2 mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 001DA7F6 mov [eax], esi
    if (ua != ub) {  // 001DA7F8 jz 0x001DA8A8
        CallAt(c, 0x00195FC0, 0x001DA803);  // 001DA7FE call 0x00195FC0
        c.ecx = R32(c.eax);  // 001DA803 mov ecx, [eax]
        c.esp = c.esp + 0x4u;  // 001DA805 add esp, 0x04
        if (c.ecx == 0x3798B4u) {  // 001DA80E jnz 0x001DA845
            c.edx = R32(0x8CF744u);  // 001DA810 mov edx, [0x008CF744]
            Push(c, 0x3F800000u);  // 001DA816 push 0x3F800000
            Push(c, 0x3E99999Au);  // 001DA81B push 0x3E99999A
            Push(c, 0x3F800000u);  // 001DA820 push 0x3F800000
            Push(c, c.edx);  // 001DA825 push edx
            c.eax = c.esp + 0x20u;  // 001DA826 lea eax, [esp+0x20]
            Push(c, c.eax);  // 001DA82A push eax
            c.ecx = c.esp + 0xB0u;  // 001DA82B lea ecx, [esp+0xB0]
            Push(c, c.ecx);  // 001DA832 push ecx
            W32(c.esp + 0x28u, 0x6CD13551u);  // 001DA833 mov dword ptr [esp+0x28], 0x6CD13551
            CallAt(c, 0x00181530, 0x001DA840);  // 001DA83B call 0x00181530
            goto loc_001DAAD8;  // 001DA840 jmp 0x001DAAD8
        }
        Push(c, c.ecx);  // 001DA845 push ecx
        c.eax = c.esp;  // 001DA846 mov eax, esp
        W32(c.esp + 0x14u, c.esp);  // 001DA848 mov [esp+0x14], esp
        W32(c.eax, c.esi);  // 001DA84C mov [eax], esi
        CallAt(c, 0x00195FC0, 0x001DA853);  // 001DA84E call 0x00195FC0
        c.ecx = R32(c.eax);  // 001DA853 mov ecx, [eax]
        c.esp = c.esp + 0x4u;  // 001DA855 add esp, 0x04
        Push(c, 0x3F800000u);  // 001DA858 push 0x3F800000
        Push(c, 0x3E99999Au);  // 001DA85D push 0x3E99999A
        ua = c.ecx; ub = 0x7151174u;
        c.eax = c.esp + 0x18u;  // 001DA868 lea eax, [esp+0x18]
        W32(c.esp + 0x18u, 0x6CD13551u);  // 001DA86C mov dword ptr [esp+0x18], 0x6CD13551
        Push(c, 0x3F800000u);  // 001DA874 push 0x3F800000
        c.ecx = c.esp + 0xA8u;  // 001DA879 lea ecx, [esp+0xA8]
        if (ua == ub) {  // 001DA880 jnz 0x001DA895
            c.edx = R32(0x8CF750u);  // 001DA882 mov edx, [0x008CF750]
            Push(c, c.edx);  // 001DA888 push edx
            Push(c, c.eax);  // 001DA889 push eax
            Push(c, c.ecx);  // 001DA88A push ecx
            CallAt(c, 0x00181530, 0x001DA890);  // 001DA88B call 0x00181530
            goto loc_001DAAD8;  // 001DA890 jmp 0x001DAAD8
        }
        c.edx = R32(0x8CF75Cu);  // 001DA895 mov edx, [0x008CF75C]
        Push(c, c.edx);  // 001DA89B push edx
        Push(c, c.eax);  // 001DA89C push eax
        Push(c, c.ecx);  // 001DA89D push ecx
        CallAt(c, 0x00181530, 0x001DA8A3);  // 001DA89E call 0x00181530
        goto loc_001DAAD8;  // 001DA8A3 jmp 0x001DAAD8
    }
    CallAt(c, 0x0018E820, 0x001DA8AD);  // 001DA8A8 call 0x0018E820
    c.xmm[0].f[0] = float(int32_t(R32(c.eax)));  // 001DA8AD cvtsi2ss xmm0, [eax]
    c.esp = c.esp + 0x4u;  // 001DA8B1 add esp, 0x04
    if (c.xmm[0].f[0] > F(0x83EB24u)) {  // 001DA8BB jbe 0x001DA8C4
        c.eax = 0x1u;  // 001DA8BD mov eax, 0x01
        goto loc_001DA8C6;  // 001DA8C2 jmp 0x001DA8C6
    }
    c.eax = 0u;  // 001DA8C4 xor eax, eax
loc_001DA8C6:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 001DA8C6 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 001DA8D1 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_001DAABA;  // 001DA8D5 jnp 0x001DAABA
    Push(c, c.ecx);  // 001DA8DB push ecx
    c.eax = c.esp;  // 001DA8DC mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 001DA8DE mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 001DA8E2 mov [eax], esi
    CallAt(c, 0x00192F60, 0x001DA8E9);  // 001DA8E4 call 0x00192F60
    c.xmm[0].f[0] = float(int32_t(R32(c.eax)));  // 001DA8E9 cvtsi2ss xmm0, [eax]
    c.esp = c.esp + 0x4u;  // 001DA8ED add esp, 0x04
    if (c.xmm[0].f[0] > F(0x83EB24u)) {  // 001DA8F7 jbe 0x001DA900
        c.eax = 0x1u;  // 001DA8F9 mov eax, 0x01
        goto loc_001DA902;  // 001DA8FE jmp 0x001DA902
    }
    c.eax = 0u;  // 001DA900 xor eax, eax
loc_001DA902:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 001DA902 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 001DA90D lahf
    Push(c, c.ecx);  // 001DA90E push ecx
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    W32(c.esp + 0x14u, c.esp);  // 001DA912 mov [esp+0x14], esp
    c.eax = c.esp;  // 001DA916 mov eax, esp
    if (EvenParity(ua & ub)) goto loc_001DA954;  // 001DA918 jp 0x001DA954
    W32(c.eax, c.esi);  // 001DA91A mov [eax], esi
    CallAt(c, 0x00192F60, 0x001DA921);  // 001DA91C call 0x00192F60
    c.xmm[0].f[0] = float(int32_t(R32(c.eax)));  // 001DA921 cvtsi2ss xmm0, [eax]
    LoadSS(c, 1, R32(0x83EB28u));  // 001DA925 movss xmm1, dword ptr [0x0083EB28]
    c.esp = c.esp + 0x4u;  // 001DA92D add esp, 0x04
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 001DA933 jbe 0x001DA93C
        c.eax = 0x1u;  // 001DA935 mov eax, 0x01
        goto loc_001DA93E;  // 001DA93A jmp 0x001DA93E
    }
    c.eax = 0u;  // 001DA93C xor eax, eax
loc_001DA93E:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 001DA93E cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 001DA949 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_001DA9B8;  // 001DA94D jp 0x001DA9B8
    goto loc_001DAA23;  // 001DA94F jmp 0x001DAA23
loc_001DA954:
    LoadSS(c, 0, R32(0x83EDC8u));  // 001DA954 movss xmm0, dword ptr [0x0083EDC8]
    W32(c.eax, c.xmm[0].u[0]);  // 001DA95C movss [eax], xmm0
    c.edx = R32(0x8CF768u);  // 001DA960 mov edx, [0x008CF768]
    Push(c, c.edx);  // 001DA966 push edx
    Push(c, c.ecx);  // 001DA967 push ecx
    c.eax = c.esp;  // 001DA968 mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 001DA96A movss [eax], xmm0
    c.eax = R32(0x8CF75Cu);  // 001DA96E mov eax, [0x008CF75C]
    LoadSS(c, 0, R32(0x83EBF8u));  // 001DA973 movss xmm0, dword ptr [0x0083EBF8]
    W32(c.esp + 0x1Cu, c.esp);  // 001DA97B mov [esp+0x1C], esp
    Push(c, c.eax);  // 001DA97F push eax
    Push(c, c.ecx);  // 001DA980 push ecx
    c.eax = c.esp;  // 001DA981 mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 001DA983 movss [eax], xmm0
    c.ecx = R32(0x8CF744u);  // 001DA987 mov ecx, [0x008CF744]
    LoadSS(c, 0, R32(0x83EBC0u));  // 001DA98D movss xmm0, dword ptr [0x0083EBC0]
    W32(c.esp + 0x24u, c.esp);  // 001DA995 mov [esp+0x24], esp
    Push(c, c.ecx);  // 001DA999 push ecx
    Push(c, c.ecx);  // 001DA99A push ecx
    c.eax = c.esp;  // 001DA99B mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 001DA99D mov [esp+0x2C], esp
    c.edx = c.esp + 0x8Cu;  // 001DA9A1 lea edx, [esp+0x8C]
    Push(c, c.ebp);  // 001DA9A8 push ebp
    Push(c, c.edx);  // 001DA9A9 push edx
    W32(c.eax, c.xmm[0].u[0]);  // 001DA9AA movss [eax], xmm0
    CallAt(c, 0x001BA0D0, 0x001DA9B3);  // 001DA9AE call 0x001BA0D0
    c.ebp = R32(c.eax);  // 001DA9B3 mov ebp, [eax]
    c.esp = c.esp + 0x24u;  // 001DA9B5 add esp, 0x24
loc_001DA9B8:
    LoadSS(c, 0, R32(0x83EDC8u));  // 001DA9B8 movss xmm0, dword ptr [0x0083EDC8]
    Push(c, c.ecx);  // 001DA9C0 push ecx
    c.eax = c.esp;  // 001DA9C1 mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 001DA9C3 movss [eax], xmm0
    c.eax = R32(0x8CF768u);  // 001DA9C7 mov eax, [0x008CF768]
    W32(c.esp + 0x14u, c.esp);  // 001DA9CC mov [esp+0x14], esp
    Push(c, c.eax);  // 001DA9D0 push eax
    Push(c, c.ecx);  // 001DA9D1 push ecx
    c.eax = c.esp;  // 001DA9D2 mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 001DA9D4 movss [eax], xmm0
    c.ecx = R32(0x8CF75Cu);  // 001DA9D8 mov ecx, [0x008CF75C]
    LoadSS(c, 0, R32(0x83EBF8u));  // 001DA9DE movss xmm0, dword ptr [0x0083EBF8]
    W32(c.esp + 0x1Cu, c.esp);  // 001DA9E6 mov [esp+0x1C], esp
    Push(c, c.ecx);  // 001DA9EA push ecx
    Push(c, c.ecx);  // 001DA9EB push ecx
    c.eax = c.esp;  // 001DA9EC mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 001DA9EE movss [eax], xmm0
    c.edx = R32(0x8CF750u);  // 001DA9F2 mov edx, [0x008CF750]
    LoadSS(c, 0, R32(0x83EBC0u));  // 001DA9F8 movss xmm0, dword ptr [0x0083EBC0]
    W32(c.esp + 0x24u, c.esp);  // 001DAA00 mov [esp+0x24], esp
    Push(c, c.edx);  // 001DAA04 push edx
    Push(c, c.ecx);  // 001DAA05 push ecx
    c.eax = c.esp;  // 001DAA06 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 001DAA08 mov [esp+0x2C], esp
    W32(c.eax, c.xmm[0].u[0]);  // 001DAA0C movss [eax], xmm0
    c.eax = c.esp + 0x94u;  // 001DAA10 lea eax, [esp+0x94]
    Push(c, c.ebp);  // 001DAA17 push ebp
    Push(c, c.eax);  // 001DAA18 push eax
    CallAt(c, 0x001BA0D0, 0x001DAA1E);  // 001DAA19 call 0x001BA0D0
    c.ebp = R32(c.eax);  // 001DAA1E mov ebp, [eax]
    c.esp = c.esp + 0x24u;  // 001DAA20 add esp, 0x24
loc_001DAA23:
    LoadSS(c, 0, R32(0x83F0D4u));  // 001DAA23 movss xmm0, dword ptr [0x0083F0D4]
    Push(c, c.ecx);  // 001DAA2B push ecx
    c.eax = c.esp;  // 001DAA2C mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 001DAA2E movss [eax], xmm0
    c.ecx = R32(0x8CF768u);  // 001DAA32 mov ecx, [0x008CF768]
    W32(c.esp + 0x14u, c.esp);  // 001DAA38 mov [esp+0x14], esp
    Push(c, c.ecx);  // 001DAA3C push ecx
    Push(c, c.ecx);  // 001DAA3D push ecx
    c.eax = c.esp;  // 001DAA3E mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 001DAA40 movss [eax], xmm0
    c.edx = R32(0x8CF75Cu);  // 001DAA44 mov edx, [0x008CF75C]
    LoadSS(c, 0, R32(0x83ED7Cu));  // 001DAA4A movss xmm0, dword ptr [0x0083ED7C]
    W32(c.esp + 0x1Cu, c.esp);  // 001DAA52 mov [esp+0x1C], esp
    Push(c, c.edx);  // 001DAA56 push edx
    Push(c, c.ecx);  // 001DAA57 push ecx
    c.eax = c.esp;  // 001DAA58 mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 001DAA5A movss [eax], xmm0
    c.eax = R32(0x8CF744u);  // 001DAA5E mov eax, [0x008CF744]
    LoadSS(c, 0, R32(0x83EBC0u));  // 001DAA63 movss xmm0, dword ptr [0x0083EBC0]
    W32(c.esp + 0x24u, c.esp);  // 001DAA6B mov [esp+0x24], esp
    Push(c, c.eax);  // 001DAA6F push eax
    Push(c, c.ecx);  // 001DAA70 push ecx
    c.eax = c.esp;  // 001DAA71 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 001DAA73 mov [esp+0x2C], esp
    c.ecx = c.esp + 0x9Cu;  // 001DAA77 lea ecx, [esp+0x9C]
    Push(c, c.ebp);  // 001DAA7E push ebp
    Push(c, c.ecx);  // 001DAA7F push ecx
    W32(c.eax, c.xmm[0].u[0]);  // 001DAA80 movss [eax], xmm0
    CallAt(c, 0x001BA0D0, 0x001DAA89);  // 001DAA84 call 0x001BA0D0
    c.eax = R32(c.eax);  // 001DAA89 mov eax, [eax]
    Push(c, 0x3F800000u);  // 001DAA8B push 0x3F800000
    Push(c, 0x3E99999Au);  // 001DAA90 push 0x3E99999A
    Push(c, 0x3F800000u);  // 001DAA95 push 0x3F800000
    Push(c, c.eax);  // 001DAA9A push eax
    c.edx = c.esp + 0x44u;  // 001DAA9B lea edx, [esp+0x44]
    Push(c, c.edx);  // 001DAA9F push edx
    c.eax = c.esp + 0xD4u;  // 001DAAA0 lea eax, [esp+0xD4]
    Push(c, c.eax);  // 001DAAA7 push eax
    W32(c.esp + 0x4Cu, 0x6CD13551u);  // 001DAAA8 mov dword ptr [esp+0x4C], 0x6CD13551
    CallAt(c, 0x00181530, 0x001DAAB5);  // 001DAAB0 call 0x00181530
    c.esp = c.esp + 0x3Cu;  // 001DAAB5 add esp, 0x3C
    goto loc_001DAADB;  // 001DAAB8 jmp 0x001DAADB
loc_001DAABA:
    c.ecx = R32(0x8CF0A8u);  // 001DAABA mov ecx, [0x008CF0A8]
    Push(c, c.ebx);  // 001DAAC0 push ebx
    Push(c, 0x3F800000u);  // 001DAAC1 push 0x3F800000
    Push(c, 0x3E99999Au);  // 001DAAC6 push 0x3E99999A
    Push(c, 0x3F800000u);  // 001DAACB push 0x3F800000
    Push(c, c.ecx);  // 001DAAD0 push ecx
    Push(c, c.esi);  // 001DAAD1 push esi
    CallAt(c, R32(0x9225D8u), 0x001DAAD8);  // 001DAAD2 call [0x009225D8]
loc_001DAAD8:
    c.esp = c.esp + 0x18u;  // 001DAAD8 add esp, 0x18
loc_001DAADB:
    Push(c, 0x8CDAACu);  // 001DAADB push 0x8CDAAC
    Push(c, 0x8CDAB8u);  // 001DAAE0 push 0x8CDAB8
    Push(c, 0x8CDAD0u);  // 001DAAE5 push 0x8CDAD0
    Push(c, 0x8CDAC4u);  // 001DAAEA push 0x8CDAC4
    Push(c, 0x8CDA88u);  // 001DAAEF push 0x8CDA88
    Push(c, 0x8CDA94u);  // 001DAAF4 push 0x8CDA94
    Push(c, c.ecx);  // 001DAAF9 push ecx
    c.eax = c.esp;  // 001DAAFA mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 001DAAFC mov [esp+0x2C], esp
    Push(c, 0x19FF70u);  // 001DAB00 push 0x19FF70
    Push(c, c.ebx);  // 001DAB05 push ebx
    Push(c, c.ebx);  // 001DAB06 push ebx
    Push(c, c.ebx);  // 001DAB07 push ebx
    Push(c, c.ebx);  // 001DAB08 push ebx
    W32(c.eax, c.esi);  // 001DAB09 mov [eax], esi
    CallAt(c, 0x001E53E0, 0x001DAB10);  // 001DAB0B call 0x001E53E0
    c.esp = c.esp + 0x2Cu;  // 001DAB10 add esp, 0x2C
    c.eax = c.esp;  // 001DAB13 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 001DAB15 mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 001DAB19 mov [eax], esi
    CallAt(c, 0x0018FE60, 0x001DAB20);  // 001DAB1B call 0x0018FE60
    c.edx = R32(c.eax);  // 001DAB20 mov edx, [eax]
    c.ecx = R32(0x8CD7DCu);  // 001DAB22 mov ecx, [0x008CD7DC]
    Push(c, c.ebx);  // 001DAB28 push ebx
    c.eax = c.edx;  // 001DAB29 mov eax, edx
    Push(c, c.eax);  // 001DAB2B push eax
    Push(c, 0x3E4CCCCDu);  // 001DAB2C push 0x3E4CCCCD
    Push(c, 0x3F800000u);  // 001DAB31 push 0x3F800000
    W32(c.esp + 0x30u, c.edx);  // 001DAB36 mov [esp+0x30], edx
    c.edx = R32(0x8CDA7Cu);  // 001DAB3A mov edx, [0x008CDA7C]
    Push(c, c.ecx);  // 001DAB40 push ecx
    Push(c, c.edx);  // 001DAB41 push edx
loc_001DAB42:
    Push(c, 0x6CD13551u);  // 001DAB42 push 0x6CD13551
    Push(c, c.esi);  // 001DAB47 push esi
    CallAt(c, R32(0x9225E4u), 0x001DAB4E);  // 001DAB48 call [0x009225E4]
    c.eax = R32(c.esp + 0x38u);  // 001DAB4E mov eax, [esp+0x38]
    c.esp = c.esp + 0x24u;  // 001DAB52 add esp, 0x24
    Push(c, c.eax);  // 001DAB55 push eax
    goto loc_001DA21D;  // 001DAB56 jmp 0x001DA21D
}

// BroScr_MgTurretThink (001DEAB0): (a turret's gunner) script thread of a manual machine gun: its aim entities spawned, its targets in turn while the player is away; at the player: the aim moved to him with a wander, bursts and pauses by the skill, over and over until its notify
void BroScr_MgTurretThink(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    double da = 0, db = 0;
    Push(c, 0xFFFFFFFFu);  // 001DEAB0 push 0xFFFFFFFF
    Push(c, 0x371ED2u);  // 001DEAB2 push 0x371ED2
    c.eax = R32(c.fs_base);  // 001DEAB7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 001DEABD push eax
    W32(c.fs_base, c.esp);  // 001DEABE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x230u;  // 001DEAC5 sub esp, 0x230
    Push(c, c.ebx);  // 001DEACB push ebx
    Push(c, c.ebp);  // 001DEACC push ebp
    Push(c, c.esi);  // 001DEACD push esi
    Push(c, c.edi);  // 001DEACE push edi
    W32(c.esp + 0x5Cu, 0x0u);  // 001DEACF mov dword ptr [esp+0x5C], 0x00
    c.esi = R32(c.esp + 0x250u);  // 001DEAD7 mov esi, [esp+0x250]
    Push(c, 0x831F60u);  // 001DEADE push 0x831F60
    Push(c, c.ecx);  // 001DEAE3 push ecx
    c.eax = c.esp;  // 001DEAE4 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 001DEAE6 mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 001DEAEA mov [eax], esi
    CallAt(c, 0x0011D930, 0x001DEAF1);  // 001DEAEC call 0x0011D930
    c.esp = c.esp + 0x8u;  // 001DEAF1 add esp, 0x08
    Push(c, 0x83A97Cu);  // 001DEAF4 push 0x83A97C
    Push(c, c.ecx);  // 001DEAF9 push ecx
    c.eax = c.esp;  // 001DEAFA mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 001DEAFC mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 001DEB00 mov [eax], esi
    CallAt(c, 0x0011D930, 0x001DEB07);  // 001DEB02 call 0x0011D930
    c.eax = c.esp + 0x184u;  // 001DEB07 lea eax, [esp+0x184]
    Push(c, c.esi);  // 001DEB0E push esi
    Push(c, c.eax);  // 001DEB0F push eax
    CallAt(c, R32(0x922B20u), 0x001DEB16);  // 001DEB10 call [0x00922B20]
    c.esp = c.esp + 0x10u;  // 001DEB16 add esp, 0x10
    Push(c, 0x826E5Cu);  // 001DEB19 push 0x826E5C
    c.ecx = c.esp + 0x14u;  // 001DEB1E lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x001DEB27);  // 001DEB22 call 0x0011EB50
    c.ecx = c.esp + 0x10u;  // 001DEB27 lea ecx, [esp+0x10]
    CallAt(c, 0x0011D640, 0x001DEB30);  // 001DEB2B call 0x0011D640
    Push(c, 0x1u);  // 001DEB30 push 0x01
    Push(c, c.esi);  // 001DEB32 push esi
    CallAt(c, R32(0x922D14u), 0x001DEB39);  // 001DEB33 call [0x00922D14]
    c.edi = R32(c.esp + 0x25Cu);  // 001DEB39 mov edi, [esp+0x25C]
    c.esp = c.esp + 0x4u;  // 001DEB40 add esp, 0x04
    c.eax = c.esp;  // 001DEB43 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 001DEB45 mov [esp+0x1C], esp
    W32(c.eax, c.edi);  // 001DEB49 mov [eax], edi
    CallAt(c, 0x00192140, 0x001DEB50);  // 001DEB4B call 0x00192140
    Push(c, c.eax);  // 001DEB50 push eax
    Push(c, c.esi);  // 001DEB51 push esi
    CallAt(c, R32(0x922684u), 0x001DEB58);  // 001DEB52 call [0x00922684]
    c.ecx = R32(0x922EF8u);  // 001DEB58 mov ecx, [0x00922EF8]
    c.edx = R32(c.ecx + 0x14Cu);  // 001DEB5E mov edx, [ecx+0x14C]
    c.eax = c.edx;  // 001DEB64 mov eax, edx
    Push(c, c.eax);  // 001DEB66 push eax
    Push(c, c.esi);  // 001DEB67 push esi
    W32(c.esp + 0x24u, c.edx);  // 001DEB68 mov [esp+0x24], edx
    CallAt(c, R32(0x922DF4u), 0x001DEB72);  // 001DEB6C call [0x00922DF4]
    c.esp = c.esp + 0x14u;  // 001DEB72 add esp, 0x14
    Push(c, 0x83AD18u);  // 001DEB75 push 0x83AD18
    Push(c, c.ecx);  // 001DEB7A push ecx
    c.eax = c.esp;  // 001DEB7B mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 001DEB7D mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 001DEB81 mov [eax], esi
    CallAt(c, 0x0011E750, 0x001DEB88);  // 001DEB83 call 0x0011E750
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x260u)));  // 001DEB88 mov cl, byte ptr [esp+0x260]
    SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 001DEB8F mov al, byte ptr [0x00922ED0]
    c.esp = c.esp + 0x8u;  // 001DEB94 add esp, 0x08
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 001DEB97 or ebp, 0xFFFFFFFF
    if ((c.ecx & 0xFF) == (c.eax & 0xFF)) goto loc_001DEC51;  // 001DEB9C jz 0x001DEC51
    c.edx = c.esp + 0x10u;  // 001DEBA2 lea edx, [esp+0x10]
    Push(c, c.edx);  // 001DEBA6 push edx
    c.ecx = c.esp + 0x258u;  // 001DEBA7 lea ecx, [esp+0x258]
    CallAt(c, 0x00119E50, 0x001DEBB3);  // 001DEBAE call 0x00119E50
    Push(c, c.eax);  // 001DEBB3 push eax
    c.eax = c.esp + 0x1Cu;  // 001DEBB4 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 001DEBB8 push eax
    W32(c.esp + 0x250u, 0x0u);  // 001DEBB9 mov dword ptr [esp+0x250], 0x00
    CallAt(c, 0x0011D8B0, 0x001DEBC9);  // 001DEBC4 call 0x0011D8B0
    c.ecx = R32(0x922EF8u);  // 001DEBC9 mov ecx, [0x00922EF8]
    c.esp = c.esp + 0x8u;  // 001DEBCF add esp, 0x08
    Push(c, c.eax);  // 001DEBD2 push eax
    c.ecx = c.ecx + 0xFCu;  // 001DEBD3 add ecx, 0xFC
    CallAt(c, 0x004611E0, 0x001DEBDE);  // 001DEBD9 call 0x004611E0
    ua = uint32_t(R8(c.eax)); ub = 0x0u;
    c.ecx = c.esp + 0x10u;  // 001DEBE1 lea ecx, [esp+0x10]
    SetLow8(c.ebx, (ua == ub) ? 1u : 0u);  // 001DEBE5 setz bl
    W32(c.esp + 0x248u, c.ebp);  // 001DEBE8 mov [esp+0x248], ebp
    CallAt(c, 0x0011D640, 0x001DEBF4);  // 001DEBEF call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_001DEC51;  // 001DEBF6 jz 0x001DEC51
    c.eax = R32(0x922EF8u);  // 001DEBF8 mov eax, [0x00922EF8]
    if (c.eax != 0) {  // 001DEBFF jz 0x001DEC06
        c.esi = c.eax + 0x4u;  // 001DEC01 lea esi, [eax+0x04]
        goto loc_001DEC08;  // 001DEC04 jmp 0x001DEC08
    }
    c.esi = 0u;  // 001DEC06 xor esi, esi
loc_001DEC08:
    c.ecx = c.esp + 0x10u;  // 001DEC08 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 001DEC0C push ecx
    c.ecx = c.esp + 0x258u;  // 001DEC0D lea ecx, [esp+0x258]
    CallAt(c, 0x00119E50, 0x001DEC19);  // 001DEC14 call 0x00119E50
    c.eax = R32(c.eax);  // 001DEC19 mov eax, [eax]
    ua = c.eax;
    c.esi = R32(c.esi);  // 001DEC1D mov esi, [esi]
    W32(c.esp + 0x248u, 0x1u);  // 001DEC1F mov dword ptr [esp+0x248], 0x01
    if (ua != 0) {  // 001DEC2A jz 0x001DEC31
        c.eax = c.eax + 0x6u;  // 001DEC2C add eax, 0x06
        goto loc_001DEC33;  // 001DEC2F jmp 0x001DEC33
    }
    c.eax = 0u;  // 001DEC31 xor eax, eax
loc_001DEC33:
    Push(c, c.eax);  // 001DEC33 push eax
    Push(c, c.ecx);  // 001DEC34 push ecx
    c.eax = c.esp;  // 001DEC35 mov eax, esp
    W32(c.eax, c.esi);  // 001DEC37 mov [eax], esi
    CallAt(c, 0x0011E750, 0x001DEC3E);  // 001DEC39 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 001DEC3E add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 001DEC41 lea ecx, [esp+0x10]
    W32(c.esp + 0x248u, c.ebp);  // 001DEC45 mov [esp+0x248], ebp
    CallAt(c, 0x0011D640, 0x001DEC51);  // 001DEC4C call 0x0011D640
loc_001DEC51:
    c.edx = R32(c.esp + 0x250u);  // 001DEC51 mov edx, [esp+0x250]
    Push(c, 0x0u);  // 001DEC58 push 0x00
    Push(c, c.edx);  // 001DEC5A push edx
    CallAt(c, R32(0x922D14u), 0x001DEC61);  // 001DEC5B call [0x00922D14]
    Push(c, 0xAD76F051u);  // 001DEC61 push 0xAD76F051
    Push(c, c.edi);  // 001DEC66 push edi
    CallAt(c, R32(0x922584u), 0x001DEC6D);  // 001DEC67 call [0x00922584]
    Push(c, c.edi);  // 001DEC6D push edi
    CallAt(c, R32(0x922594u), 0x001DEC74);  // 001DEC6E call [0x00922594]
    c.esp = c.esp + 0x14u;  // 001DEC74 add esp, 0x14
    Push(c, 0x83AB88u);  // 001DEC77 push 0x83AB88
    c.ecx = c.esp + 0x20u;  // 001DEC7C lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x001DEC85);  // 001DEC80 call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 001DEC85 xorps xmm0, xmm0
    Push(c, 0x0u);  // 001DEC88 push 0x00
    c.eax = c.esp + 0x40u;  // 001DEC8A lea eax, [esp+0x40]
    Push(c, c.eax);  // 001DEC8E push eax
    c.ecx = c.esp + 0x24u;  // 001DEC8F lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 001DEC93 push ecx
    W32(c.esp + 0x254u, 0x2u);  // 001DEC94 mov dword ptr [esp+0x254], 0x02
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 001DEC9F movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 001DECA5 movss [esp+0x4C], xmm0
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 001DECAB movss [esp+0x50], xmm0
    CallAt(c, R32(0x9222F0u), 0x001DECB7);  // 001DECB1 call [0x009222F0]
    c.esp = c.esp + 0xCu;  // 001DECB7 add esp, 0x0C
    c.ecx = c.esp + 0x1Cu;  // 001DECBA lea ecx, [esp+0x1C]
    W32(c.esp + 0x38u, c.eax);  // 001DECBE mov [esp+0x38], eax
    W32(c.esp + 0x248u, c.ebp);  // 001DECC2 mov [esp+0x248], ebp
    CallAt(c, 0x0011D640, 0x001DECCE);  // 001DECC9 call 0x0011D640
    Push(c, 0x83AB98u);  // 001DECCE push 0x83AB98
    c.ecx = c.esp + 0x14u;  // 001DECD3 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x001DECDC);  // 001DECD7 call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 001DECDC xorps xmm0, xmm0
    Push(c, 0x0u);  // 001DECDF push 0x00
    c.edx = c.esp + 0x40u;  // 001DECE1 lea edx, [esp+0x40]
    Push(c, c.edx);  // 001DECE5 push edx
    c.eax = c.esp + 0x18u;  // 001DECE6 lea eax, [esp+0x18]
    Push(c, c.eax);  // 001DECEA push eax
    W32(c.esp + 0x254u, 0x3u);  // 001DECEB mov dword ptr [esp+0x254], 0x03
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 001DECF6 movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 001DECFC movss [esp+0x4C], xmm0
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 001DED02 movss [esp+0x50], xmm0
    CallAt(c, R32(0x9222F0u), 0x001DED0E);  // 001DED08 call [0x009222F0]
    c.esi = c.eax;  // 001DED0E mov esi, eax
    c.esp = c.esp + 0xCu;  // 001DED10 add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 001DED13 lea ecx, [esp+0x10]
    W32(c.esp + 0x1Cu, c.esi);  // 001DED17 mov [esp+0x1C], esi
    W32(c.esp + 0x248u, c.ebp);  // 001DED1B mov [esp+0x248], ebp
    CallAt(c, 0x0011D640, 0x001DED27);  // 001DED22 call 0x0011D640
    Push(c, c.esi);  // 001DED27 push esi
    CallAt(c, 0x0011DB20, 0x001DED2D);  // 001DED28 call 0x0011DB20
    c.esi = c.eax;  // 001DED2D mov esi, eax
    c.esp = c.esp + 0x4u;  // 001DED2F add esp, 0x04
    if (c.esi == 0) {  // 001DED34 jnz 0x001DED3B
        c.esi = 0x922E94u;  // 001DED36 mov esi, 0x922E94
    }
    Push(c, 0x70009E5u);  // 001DED3B push 0x70009E5
    c.ecx = c.esi;  // 001DED40 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001DED47);  // 001DED42 call 0x0011DB70
    if (c.eax == 0) {  // 001DED49 jnz 0x001DED6A
        LoadSS(c, 0, R32(0x922EACu));  // 001DED4B movss xmm0, dword ptr [0x00922EAC]
        W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 001DED53 movss [esp+0x10], xmm0
        c.ecx = R32(c.esp + 0x10u);  // 001DED59 mov ecx, [esp+0x10]
        Push(c, c.ecx);  // 001DED5D push ecx
        Push(c, 0x70009E5u);  // 001DED5E push 0x70009E5
        c.ecx = c.esi;  // 001DED63 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x001DED6A);  // 001DED65 call 0x0011EA10
    }
    LoadSS(c, 0, R32(0x83EC9Cu));  // 001DED6A movss xmm0, dword ptr [0x0083EC9C]
    c.edx = c.esp + 0x10u;  // 001DED72 lea edx, [esp+0x10]
    Push(c, 0x7F49A8u);  // 001DED76 push 0x7F49A8
    Push(c, c.edx);  // 001DED7B push edx
    W32(c.eax, c.xmm[0].u[0]);  // 001DED7C movss [eax], xmm0
    CallAt(c, 0x0011A6B0, 0x001DED85);  // 001DED80 call 0x0011A6B0
    Push(c, 0x80DA58u);  // 001DED85 push 0x80DA58
    Push(c, c.eax);  // 001DED8A push eax
    W32(c.esp + 0x258u, 0x4u);  // 001DED8B mov dword ptr [esp+0x258], 0x04
    CallAt(c, 0x0011D7C0, 0x001DED9B);  // 001DED96 call 0x0011D7C0
    c.esp = c.esp + 0x10u;  // 001DED9B add esp, 0x10
    SetLow8(c.ebx, (c.eax & 0xFF));  // 001DED9E mov bl, al
    SetLow8(c.ebx, 0u - (c.ebx & 0xFF));  // 001DEDA0 neg bl
    SetLow8(c.ebx, (c.ebx & 0xFF) != 0 ? 0xFFu : 0u);  // 001DEDA2 sbb bl, bl
    c.ecx = c.esp + 0x10u;  // 001DEDA4 lea ecx, [esp+0x10]
    SetLow8(c.ebx, (c.ebx & 0xFF) + 1u);  // 001DEDA8 inc bl
    W32(c.esp + 0x248u, c.ebp);  // 001DEDAA mov [esp+0x248], ebp
    CallAt(c, 0x0011D640, 0x001DEDB6);  // 001DEDB1 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 001DEDB8 jz 0x001DEDFA
        Push(c, 0x826E50u);  // 001DEDBA push 0x826E50
        c.ecx = c.esp + 0x14u;  // 001DEDBF lea ecx, [esp+0x14]
        CallAt(c, 0x0011EB50, 0x001DEDC8);  // 001DEDC3 call 0x0011EB50
        c.esi = R32(c.esp + 0x1Cu);  // 001DEDC8 mov esi, [esp+0x1C]
        Push(c, 0x0u);  // 001DEDCC push 0x00
        c.eax = c.esp + 0x14u;  // 001DEDCE lea eax, [esp+0x14]
        Push(c, c.eax);  // 001DEDD2 push eax
        Push(c, c.esi);  // 001DEDD3 push esi
        W32(c.esp + 0x254u, 0x5u);  // 001DEDD4 mov dword ptr [esp+0x254], 0x05
        CallAt(c, R32(0x922548u), 0x001DEDE5);  // 001DEDDF call [0x00922548]
        c.esp = c.esp + 0xCu;  // 001DEDE5 add esp, 0x0C
        c.ecx = c.esp + 0x10u;  // 001DEDE8 lea ecx, [esp+0x10]
        W32(c.esp + 0x248u, c.ebp);  // 001DEDEC mov [esp+0x248], ebp
        CallAt(c, 0x0011D640, 0x001DEDF8);  // 001DEDF3 call 0x0011D640
        goto loc_001DEDFE;  // 001DEDF8 jmp 0x001DEDFE
    }
    c.esi = R32(c.esp + 0x1Cu);  // 001DEDFA mov esi, [esp+0x1C]
loc_001DEDFE:
    Push(c, 0x14u);  // 001DEDFE push 0x14
    CallAt(c, R32(0x922928u), 0x001DEE06);  // 001DEE00 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 001DEE06 add esp, 0x04
    if (c.eax != 0) {  // 001DEE0B jz 0x001DEE29
        c.ecx = R32(c.esp + 0x38u);  // 001DEE0D mov ecx, [esp+0x38]
        W32(c.eax, 0x7F4A10u);  // 001DEE11 mov dword ptr [eax], 0x7F4A10
        W32(c.eax + 0x4u, 0x199940u);  // 001DEE17 mov dword ptr [eax+0x04], 0x199940
        W32(c.eax + 0x8u, c.esi);  // 001DEE1E mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.edi);  // 001DEE21 mov [eax+0x0C], edi
        W32(c.eax + 0x10u, c.ecx);  // 001DEE24 mov [eax+0x10], ecx
        goto loc_001DEE2B;  // 001DEE27 jmp 0x001DEE2B
    }
    c.eax = 0u;  // 001DEE29 xor eax, eax
loc_001DEE2B:
    Push(c, 0x0u);  // 001DEE2B push 0x00
    Push(c, c.eax);  // 001DEE2D push eax
    Push(c, c.esi);  // 001DEE2E push esi
    Push(c, 0x0u);  // 001DEE2F push 0x00
    Push(c, 0x0u);  // 001DEE31 push 0x00
    Push(c, 0x0u);  // 001DEE33 push 0x00
    CallAt(c, R32(0x92216Cu), 0x001DEE3B);  // 001DEE35 call [0x0092216C]
    c.eax = R32(0x922EF8u);  // 001DEE3B mov eax, [0x00922EF8]
    c.esp = c.esp + 0x18u;  // 001DEE40 add esp, 0x18
    if (c.eax != 0) {  // 001DEE45 jz 0x001DEE4C
        c.esi = c.eax + 0x4u;  // 001DEE47 lea esi, [eax+0x04]
        goto loc_001DEE4E;  // 001DEE4A jmp 0x001DEE4E
    }
    c.esi = 0u;  // 001DEE4C xor esi, esi
loc_001DEE4E:
    Push(c, 0x831F60u);  // 001DEE4E push 0x831F60
    c.ecx = c.esp + 0x14u;  // 001DEE53 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x001DEE5C);  // 001DEE57 call 0x0011EB50
    c.edx = c.esp + 0x1Cu;  // 001DEE5C lea edx, [esp+0x1C]
    Push(c, c.edx);  // 001DEE60 push edx
    c.ecx = c.esp + 0x3Cu;  // 001DEE61 lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 001DEE65 push ecx
    Push(c, c.eax);  // 001DEE66 push eax
    c.edx = c.esp + 0x25Cu;  // 001DEE67 lea edx, [esp+0x25C]
    Push(c, c.edx);  // 001DEE6E push edx
    Push(c, c.ecx);  // 001DEE6F push ecx
    c.ecx = R32(c.esi);  // 001DEE70 mov ecx, [esi]
    c.eax = c.esp;  // 001DEE72 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 001DEE74 mov [esp+0x2C], esp
    Push(c, 0x18BA10u);  // 001DEE78 push 0x18BA10
    c.ebx = 0u;  // 001DEE7D xor ebx, ebx
    Push(c, c.ebx);  // 001DEE7F push ebx
    Push(c, c.ebx);  // 001DEE80 push ebx
    Push(c, c.ebx);  // 001DEE81 push ebx
    Push(c, c.ebx);  // 001DEE82 push ebx
    W32(c.esp + 0x270u, 0x6u);  // 001DEE83 mov dword ptr [esp+0x270], 0x06
    W32(c.eax, c.ecx);  // 001DEE8E mov [eax], ecx
    CallAt(c, 0x001E4AE0, 0x001DEE95);  // 001DEE90 call 0x001E4AE0
    c.esp = c.esp + 0x28u;  // 001DEE95 add esp, 0x28
    c.ecx = c.esp + 0x10u;  // 001DEE98 lea ecx, [esp+0x10]
    W32(c.esp + 0x248u, c.ebp);  // 001DEE9C mov [esp+0x248], ebp
    CallAt(c, 0x0011D640, 0x001DEEA8);  // 001DEEA3 call 0x0011D640
    c.eax = R32(0x922EF8u);  // 001DEEA8 mov eax, [0x00922EF8]
    if (c.eax != c.ebx) {  // 001DEEAF jz 0x001DEEB6
        c.esi = c.eax + 0x4u;  // 001DEEB1 lea esi, [eax+0x04]
        goto loc_001DEEB8;  // 001DEEB4 jmp 0x001DEEB8
    }
    c.esi = 0u;  // 001DEEB6 xor esi, esi
loc_001DEEB8:
    Push(c, 0x83A97Cu);  // 001DEEB8 push 0x83A97C
    c.ecx = c.esp + 0x14u;  // 001DEEBD lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x001DEEC6);  // 001DEEC1 call 0x0011EB50
    c.edx = c.esp + 0x1Cu;  // 001DEEC6 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 001DEECA push edx
    c.ecx = c.esp + 0x3Cu;  // 001DEECB lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 001DEECF push ecx
    Push(c, c.eax);  // 001DEED0 push eax
    c.edx = c.esp + 0x25Cu;  // 001DEED1 lea edx, [esp+0x25C]
    Push(c, c.edx);  // 001DEED8 push edx
    Push(c, c.ecx);  // 001DEED9 push ecx
    c.ecx = R32(c.esi);  // 001DEEDA mov ecx, [esi]
    c.eax = c.esp;  // 001DEEDC mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 001DEEDE mov [esp+0x2C], esp
    Push(c, 0x18BA10u);  // 001DEEE2 push 0x18BA10
    Push(c, c.ebx);  // 001DEEE7 push ebx
    Push(c, c.ebx);  // 001DEEE8 push ebx
    Push(c, c.ebx);  // 001DEEE9 push ebx
    Push(c, c.ebx);  // 001DEEEA push ebx
    W32(c.esp + 0x270u, 0x7u);  // 001DEEEB mov dword ptr [esp+0x270], 0x07
    W32(c.eax, c.ecx);  // 001DEEF6 mov [eax], ecx
    CallAt(c, 0x001E4AE0, 0x001DEEFD);  // 001DEEF8 call 0x001E4AE0
    c.esp = c.esp + 0x28u;  // 001DEEFD add esp, 0x28
    c.ecx = c.esp + 0x10u;  // 001DEF00 lea ecx, [esp+0x10]
    W32(c.esp + 0x248u, c.ebp);  // 001DEF04 mov [esp+0x248], ebp
    CallAt(c, 0x0011D640, 0x001DEF10);  // 001DEF0B call 0x0011D640
    Push(c, c.edi);  // 001DEF10 push edi
    CallAt(c, 0x0011DB20, 0x001DEF16);  // 001DEF11 call 0x0011DB20
    c.esi = c.eax;  // 001DEF16 mov esi, eax
    c.esp = c.esp + 0x4u;  // 001DEF18 add esp, 0x04
    if (c.esi == c.ebx) {  // 001DEF1D jnz 0x001DEF24
        c.esi = 0x922E94u;  // 001DEF1F mov esi, 0x922E94
    }
    Push(c, 0x19A3D654u);  // 001DEF24 push 0x19A3D654
    c.ecx = c.esi;  // 001DEF29 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001DEF30);  // 001DEF2B call 0x0011DB70
    if (c.eax == c.ebx) {  // 001DEF32 jnz 0x001DEF4F
        SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 001DEF34 mov dl, byte ptr [0x00922ED0]
        W8(c.esp + 0x10u, uint8_t((c.edx & 0xFF)));  // 001DEF3A mov byte ptr [esp+0x10], dl
        c.eax = R32(c.esp + 0x10u);  // 001DEF3E mov eax, [esp+0x10]
        Push(c, c.eax);  // 001DEF42 push eax
        Push(c, 0x19A3D654u);  // 001DEF43 push 0x19A3D654
        c.ecx = c.esi;  // 001DEF48 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x001DEF4F);  // 001DEF4A call 0x0011EA10
    }
    W8(c.eax, uint8_t(0x0u));  // 001DEF4F mov byte ptr [eax], 0x00
    W32(c.esp + 0x2Cu, c.ebx);  // 001DEF52 mov [esp+0x2C], ebx
    W32(c.esp + 0x30u, c.ebx);  // 001DEF56 mov [esp+0x30], ebx
    W32(c.esp + 0x34u, c.ebx);  // 001DEF5A mov [esp+0x34], ebx
    Push(c, 0x826E44u);  // 001DEF5E push 0x826E44
    c.ecx = c.esp + 0x14u;  // 001DEF63 lea ecx, [esp+0x14]
    W32(c.esp + 0x24Cu, 0x8u);  // 001DEF67 mov dword ptr [esp+0x24C], 0x08
    CallAt(c, 0x0011EB50, 0x001DEF77);  // 001DEF72 call 0x0011EB50
    Push(c, c.ebx);  // 001DEF77 push ebx
    c.ecx = c.esp + 0x30u;  // 001DEF78 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 001DEF7C push ecx
    c.eax = 0xD786B4Cu;  // 001DEF7D mov eax, 0xD786B4C
    Push(c, c.eax);  // 001DEF82 push eax
    c.edx = c.esp + 0x1Cu;  // 001DEF83 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 001DEF87 push edx
    W8(c.esp + 0x258u, uint8_t(0x9u));  // 001DEF88 mov byte ptr [esp+0x258], 0x09
    CallAt(c, 0x0011F5D0, 0x001DEF95);  // 001DEF90 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 001DEF95 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 001DEF98 lea ecx, [esp+0x10]
    W8(c.esp + 0x248u, uint8_t(0x8u));  // 001DEF9C mov byte ptr [esp+0x248], 0x08
    CallAt(c, 0x0011D640, 0x001DEFA9);  // 001DEFA4 call 0x0011D640
    c.eax = R32(c.esp + 0x34u);  // 001DEFA9 mov eax, [esp+0x34]
    if (int32_t(c.eax) <= int32_t(c.ebx)) goto loc_001E0086;  // 001DEFAF jle 0x001E0086
    Push(c, c.eax);  // 001DEFB5 push eax
    CallAt(c, R32(0x92222Cu), 0x001DEFBC);  // 001DEFB6 call [0x0092222C]
    c.esi = c.eax;  // 001DEFBC mov esi, eax
    c.eax = R32(c.esp + 0x38u);  // 001DEFBE mov eax, [esp+0x38]
    c.esp = c.esp + 0x4u;  // 001DEFC2 add esp, 0x04
    if (c.esi >= c.eax) {  // 001DEFC7 jb 0x001DEFDA
        c.ecx = c.esi + 0x4u;  // 001DEFC9 lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 001DEFCC push ecx
        c.edx = c.esi + 0x1u;  // 001DEFCD lea edx, [esi+0x01]
        Push(c, c.edx);  // 001DEFD0 push edx
        c.ecx = c.esp + 0x34u;  // 001DEFD1 lea ecx, [esp+0x34]
        CallAt(c, 0x00015A90, 0x001DEFDA);  // 001DEFD5 call 0x00015A90
    }
    c.eax = R32(c.esp + 0x2Cu);  // 001DEFDA mov eax, [esp+0x2C]
    c.ecx = R32(c.eax + c.esi * 4);  // 001DEFDE mov ecx, [eax+esi*4]
    c.eax = c.eax + c.esi * 4;  // 001DEFE1 lea eax, [eax+esi*4]
    Push(c, c.ecx);  // 001DEFE4 push ecx
    c.edx = c.esp + 0x180u;  // 001DEFE5 lea edx, [esp+0x180]
    Push(c, c.edx);  // 001DEFEC push edx
    CallAt(c, R32(0x922B20u), 0x001DEFF3);  // 001DEFED call [0x00922B20]
    c.ecx = R32(c.eax);  // 001DEFF3 mov ecx, [eax]
    c.ebp = R32(c.esp + 0x258u);  // 001DEFF5 mov ebp, [esp+0x258]
    c.esp = c.esp + 0x8u;  // 001DEFFC add esp, 0x08
    W32(c.esp + 0x20u, c.ecx);  // 001DEFFF mov [esp+0x20], ecx
    c.edx = R32(c.eax + 0x4u);  // 001DF003 mov edx, [eax+0x04]
    c.ecx = c.esp + 0x2Cu;  // 001DF006 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 001DF00A push ecx
    Push(c, c.ecx);  // 001DF00B push ecx
    W32(c.esp + 0x2Cu, c.edx);  // 001DF00C mov [esp+0x2C], edx
    c.eax = R32(c.eax + 0x8u);  // 001DF010 mov eax, [eax+0x08]
    W32(c.esp + 0x20u, c.esp);  // 001DF013 mov [esp+0x20], esp
    W32(c.esp + 0x30u, c.eax);  // 001DF017 mov [esp+0x30], eax
    c.eax = c.esp;  // 001DF01B mov eax, esp
    Push(c, 0x1A5100u);  // 001DF01D push 0x1A5100
    Push(c, c.ebx);  // 001DF022 push ebx
    Push(c, c.ebx);  // 001DF023 push ebx
    Push(c, c.ebx);  // 001DF024 push ebx
    Push(c, c.ebx);  // 001DF025 push ebx
    W32(c.eax, c.ebp);  // 001DF026 mov [eax], ebp
    CallAt(c, 0x004B1850, 0x001DF02D);  // 001DF028 call 0x004B1850
    c.esp = c.esp + 0x18u;  // 001DF02D add esp, 0x18
    c.eax = c.esp;  // 001DF030 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 001DF032 mov [esp+0x1C], esp
    W32(c.eax, c.edi);  // 001DF036 mov [eax], edi
    CallAt(c, 0x00192140, 0x001DF03D);  // 001DF038 call 0x00192140
    Push(c, c.eax);  // 001DF03D push eax
    Push(c, c.ebp);  // 001DF03E push ebp
    CallAt(c, R32(0x922684u), 0x001DF045);  // 001DF03F call [0x00922684]
    c.edx = R32(0x922EF8u);  // 001DF045 mov edx, [0x00922EF8]
    c.eax = R32(c.edx + 0x14Cu);  // 001DF04B mov eax, [edx+0x14C]
    c.ecx = c.eax;  // 001DF051 mov ecx, eax
    Push(c, c.ecx);  // 001DF053 push ecx
    Push(c, c.ebp);  // 001DF054 push ebp
    W32(c.esp + 0x24u, c.eax);  // 001DF055 mov [esp+0x24], eax
    CallAt(c, R32(0x922DF4u), 0x001DF05F);  // 001DF059 call [0x00922DF4]
    c.esp = c.esp + 0x14u;  // 001DF05F add esp, 0x14
    Push(c, 0x83AD18u);  // 001DF062 push 0x83AD18
    Push(c, c.ecx);  // 001DF067 push ecx
    c.eax = c.esp;  // 001DF068 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 001DF06A mov [esp+0x20], esp
    W32(c.eax, c.ebp);  // 001DF06E mov [eax], ebp
    CallAt(c, 0x0011E750, 0x001DF075);  // 001DF070 call 0x0011E750
    Push(c, c.edi);  // 001DF075 push edi
    Push(c, c.ebp);  // 001DF076 push ebp
    CallAt(c, R32(0x92272Cu), 0x001DF07D);  // 001DF077 call [0x0092272C]
    Push(c, c.ebp);  // 001DF07D push ebp
    CallAt(c, 0x0011DB20, 0x001DF083);  // 001DF07E call 0x0011DB20
    c.esi = c.eax;  // 001DF083 mov esi, eax
    c.esp = c.esp + 0x14u;  // 001DF085 add esp, 0x14
    if (c.esi == c.ebx) {  // 001DF08A jnz 0x001DF091
        c.esi = 0x922E94u;  // 001DF08C mov esi, 0x922E94
    }
    Push(c, 0x7D9F2C49u);  // 001DF091 push 0x7D9F2C49
    c.ecx = c.esi;  // 001DF096 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001DF09D);  // 001DF098 call 0x0011DB70
    if (c.eax == c.ebx) {  // 001DF09F jnz 0x001DF0AE
        Push(c, c.ebx);  // 001DF0A1 push ebx
        Push(c, 0x7D9F2C49u);  // 001DF0A2 push 0x7D9F2C49
        c.ecx = c.esi;  // 001DF0A7 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x001DF0AE);  // 001DF0A9 call 0x0011EA10
    }
    c.ebx = R32(c.esp + 0x38u);  // 001DF0AE mov ebx, [esp+0x38]
    Push(c, 0x6C271E5Au);  // 001DF0B2 push 0x6C271E5A
    Push(c, c.edi);  // 001DF0B7 push edi
    W32(c.eax, c.ebx);  // 001DF0B8 mov [eax], ebx
    CallAt(c, R32(0x922584u), 0x001DF0C0);  // 001DF0BA call [0x00922584]
    Push(c, c.ebx);  // 001DF0C0 push ebx
    Push(c, c.edi);  // 001DF0C1 push edi
    CallAt(c, R32(0x922590u), 0x001DF0C8);  // 001DF0C2 call [0x00922590]
    c.edx = c.esp + 0x28u;  // 001DF0C8 lea edx, [esp+0x28]
    Push(c, 0x825FE0u);  // 001DF0CC push 0x825FE0
    Push(c, c.edx);  // 001DF0D1 push edx
    CallAt(c, 0x0011D890, 0x001DF0D7);  // 001DF0D2 call 0x0011D890
    c.eax = R32(c.eax);  // 001DF0D7 mov eax, [eax]
    Push(c, c.eax);  // 001DF0D9 push eax
    Push(c, c.edi);  // 001DF0DA push edi
    CallAt(c, R32(0x9221A4u), 0x001DF0E1);  // 001DF0DB call [0x009221A4]
    LoadSS(c, 0, R32(0x83EF10u));  // 001DF0E1 movss xmm0, dword ptr [0x0083EF10]
    c.eax = R32(c.esp + 0x54u);  // 001DF0E9 mov eax, [esp+0x54]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 001DF0ED movss [esp+0x30], xmm0
    LoadSS(c, 0, R32(0x83EDC8u));  // 001DF0F3 movss xmm0, dword ptr [0x0083EDC8]
    Push(c, c.eax);  // 001DF0FB push eax
    W32(c.esp + 0x7Cu, c.xmm[0].u[0]);  // 001DF0FC movss [esp+0x7C], xmm0
    CallAt(c, R32(0x92222Cu), 0x001DF108);  // 001DF102 call [0x0092222C]
    c.esi = c.eax;  // 001DF108 mov esi, eax
    c.eax = R32(c.esp + 0x58u);  // 001DF10A mov eax, [esp+0x58]
    c.esp = c.esp + 0x24u;  // 001DF10E add esp, 0x24
    if (c.esi >= c.eax) {  // 001DF113 jb 0x001DF126
        c.edx = c.esi + 0x4u;  // 001DF115 lea edx, [esi+0x04]
        Push(c, c.edx);  // 001DF118 push edx
        c.eax = c.esi + 0x1u;  // 001DF119 lea eax, [esi+0x01]
        Push(c, c.eax);  // 001DF11C push eax
        c.ecx = c.esp + 0x34u;  // 001DF11D lea ecx, [esp+0x34]
        CallAt(c, 0x00015A90, 0x001DF126);  // 001DF121 call 0x00015A90
    }
    c.ecx = R32(c.esp + 0x2Cu);  // 001DF126 mov ecx, [esp+0x2C]
    c.edx = R32(c.ecx + c.esi * 4);  // 001DF12A mov edx, [ecx+esi*4]
    c.eax = c.ecx + c.esi * 4;  // 001DF12D lea eax, [ecx+esi*4]
    Push(c, c.edx);  // 001DF130 push edx
    c.eax = c.esp + 0x180u;  // 001DF131 lea eax, [esp+0x180]
    Push(c, c.eax);  // 001DF138 push eax
    CallAt(c, R32(0x922B20u), 0x001DF13F);  // 001DF139 call [0x00922B20]
    c.edx = R32(c.eax);  // 001DF13F mov edx, [eax]
    Push(c, c.ecx);  // 001DF141 push ecx
    c.ecx = c.esp;  // 001DF142 mov ecx, esp
    W32(c.ecx, c.edx);  // 001DF144 mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 001DF146 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 001DF149 mov eax, [eax+0x08]
    W32(c.ecx + 0x4u, c.edx);  // 001DF14C mov [ecx+0x04], edx
    Push(c, c.ebx);  // 001DF14F push ebx
    W32(c.ecx + 0x8u, c.eax);  // 001DF150 mov [ecx+0x08], eax
    CallAt(c, R32(0x922B24u), 0x001DF159);  // 001DF153 call [0x00922B24]
    c.ecx = R32(0x922EF8u);  // 001DF159 mov ecx, [0x00922EF8]
    c.edx = R32(c.ecx + 0x190u);  // 001DF15F mov edx, [ecx+0x190]
    Push(c, c.edx);  // 001DF165 push edx
    CallAt(c, R32(0x922214u), 0x001DF16C);  // 001DF166 call [0x00922214]
    c.edi = R32(c.esp + 0x24u);  // 001DF16C mov edi, [esp+0x24]
    c.esp = c.esp + 0x14u;  // 001DF170 add esp, 0x14
    if (c.eax != 0) goto loc_001DF4B9;  // 001DF175 jnz 0x001DF4B9
    W32(c.esp + 0x1Cu, c.edi);  // 001DF17B mov [esp+0x1C], edi
loc_001DF180:
    c.eax = c.esp + 0x17Cu;  // 001DF180 lea eax, [esp+0x17C]
    Push(c, c.ebx);  // 001DF187 push ebx
    Push(c, c.eax);  // 001DF188 push eax
    CallAt(c, R32(0x922B20u), 0x001DF18F);  // 001DF189 call [0x00922B20]
    c.ecx = R32(c.eax);  // 001DF18F mov ecx, [eax]
    W32(c.esp + 0x28u, c.ecx);  // 001DF191 mov [esp+0x28], ecx
    c.edx = R32(c.eax + 0x4u);  // 001DF195 mov edx, [eax+0x04]
    W32(c.esp + 0x2Cu, c.edx);  // 001DF198 mov [esp+0x2C], edx
    c.eax = R32(c.eax + 0x8u);  // 001DF19C mov eax, [eax+0x08]
    Push(c, c.ebp);  // 001DF19F push ebp
    W32(c.esp + 0x34u, c.eax);  // 001DF1A0 mov [esp+0x34], eax
    CallAt(c, 0x0011DB20, 0x001DF1A9);  // 001DF1A4 call 0x0011DB20
    c.esi = c.eax;  // 001DF1A9 mov esi, eax
    c.esp = c.esp + 0xCu;  // 001DF1AB add esp, 0x0C
    if (c.esi == 0) {  // 001DF1B0 jnz 0x001DF1B7
        c.esi = 0x922E94u;  // 001DF1B2 mov esi, 0x922E94
    }
    Push(c, 0x99CB8902u);  // 001DF1B7 push 0x99CB8902
    c.ecx = c.esi;  // 001DF1BC mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001DF1C3);  // 001DF1BE call 0x0011DB70
    if (c.eax == 0) {  // 001DF1C5 jnz 0x001DF1D9
        c.eax = R32(0x922EC0u);  // 001DF1C7 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 001DF1CC push eax
        Push(c, 0x99CB8902u);  // 001DF1CD push 0x99CB8902
        c.ecx = c.esi;  // 001DF1D2 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x001DF1D9);  // 001DF1D4 call 0x0011EA10
    }
    c.esi = R32(c.eax);  // 001DF1D9 mov esi, [eax]
    if (c.esi >= R32(c.esp + 0x34u)) {  // 001DF1DF jb 0x001DF1F2
        c.edx = c.esi + 0x4u;  // 001DF1E1 lea edx, [esi+0x04]
        Push(c, c.edx);  // 001DF1E4 push edx
        c.eax = c.esi + 0x1u;  // 001DF1E5 lea eax, [esi+0x01]
        Push(c, c.eax);  // 001DF1E8 push eax
        c.ecx = c.esp + 0x34u;  // 001DF1E9 lea ecx, [esp+0x34]
        CallAt(c, 0x00015A90, 0x001DF1F2);  // 001DF1ED call 0x00015A90
    }
    c.ecx = R32(c.esp + 0x2Cu);  // 001DF1F2 mov ecx, [esp+0x2C]
    c.edx = R32(c.ecx + c.esi * 4);  // 001DF1F6 mov edx, [ecx+esi*4]
    c.eax = c.ecx + c.esi * 4;  // 001DF1F9 lea eax, [ecx+esi*4]
    Push(c, c.edx);  // 001DF1FC push edx
    c.eax = c.esp + 0x1D8u;  // 001DF1FD lea eax, [esp+0x1D8]
    Push(c, c.eax);  // 001DF204 push eax
    CallAt(c, R32(0x922B20u), 0x001DF20B);  // 001DF205 call [0x00922B20]
    c.ecx = R32(c.eax);  // 001DF20B mov ecx, [eax]
    W32(c.esp + 0x44u, c.ecx);  // 001DF20D mov [esp+0x44], ecx
    c.edx = R32(c.eax + 0x4u);  // 001DF211 mov edx, [eax+0x04]
    W32(c.esp + 0x48u, c.edx);  // 001DF214 mov [esp+0x48], edx
    c.eax = R32(c.eax + 0x8u);  // 001DF218 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x44u;  // 001DF21B lea ecx, [esp+0x44]
    Push(c, c.ecx);  // 001DF21F push ecx
    c.edx = c.esp + 0x2Cu;  // 001DF220 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 001DF224 push edx
    W32(c.esp + 0x54u, c.eax);  // 001DF225 mov [esp+0x54], eax
    CallAt(c, R32(0x922268u), 0x001DF22F);  // 001DF229 call [0x00922268]
    x87_push(c, double(F(c.esp + 0x2Cu)));  // 001DF22F fld [esp+0x2C]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 001DF233 fxch st1
    c.esp = c.esp + 0x10u;  // 001DF235 add esp, 0x10
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 001DF238 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 001DF23A fstp st0
    if (da > db) {  // 001DF23C jbe 0x001DF245
        c.eax = 0x1u;  // 001DF23E mov eax, 0x01
        goto loc_001DF247;  // 001DF243 jmp 0x001DF247
    }
    c.eax = 0u;  // 001DF245 xor eax, eax
loc_001DF247:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 001DF247 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 001DF252 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 001DF256 jnp 0x001DF456
        Push(c, c.ebp);  // 001DF25C push ebp
        CallAt(c, 0x0011DB20, 0x001DF262);  // 001DF25D call 0x0011DB20
        c.esi = c.eax;  // 001DF262 mov esi, eax
        c.esp = c.esp + 0x4u;  // 001DF264 add esp, 0x04
        if (c.esi == 0) {  // 001DF269 jnz 0x001DF270
            c.esi = 0x922E94u;  // 001DF26B mov esi, 0x922E94
        }
        Push(c, 0x99CB8902u);  // 001DF270 push 0x99CB8902
        c.ecx = c.esi;  // 001DF275 mov ecx, esi
        CallAt(c, 0x0011DB70, 0x001DF27C);  // 001DF277 call 0x0011DB70
        if (c.eax == 0) {  // 001DF27E jnz 0x001DF292
            c.eax = R32(0x922EC0u);  // 001DF280 mov eax, [0x00922EC0]
            Push(c, c.eax);  // 001DF285 push eax
            Push(c, 0x99CB8902u);  // 001DF286 push 0x99CB8902
            c.ecx = c.esi;  // 001DF28B mov ecx, esi
            CallAt(c, 0x0011EA10, 0x001DF292);  // 001DF28D call 0x0011EA10
        }
        c.esi = R32(c.eax);  // 001DF292 mov esi, [eax]
        if (c.esi >= R32(c.esp + 0x34u)) {  // 001DF298 jb 0x001DF2AB
            c.ecx = c.esi + 0x4u;  // 001DF29A lea ecx, [esi+0x04]
            Push(c, c.ecx);  // 001DF29D push ecx
            c.edx = c.esi + 0x1u;  // 001DF29E lea edx, [esi+0x01]
            Push(c, c.edx);  // 001DF2A1 push edx
            c.ecx = c.esp + 0x34u;  // 001DF2A2 lea ecx, [esp+0x34]
            CallAt(c, 0x00015A90, 0x001DF2AB);  // 001DF2A6 call 0x00015A90
        }
        c.eax = R32(c.esp + 0x2Cu);  // 001DF2AB mov eax, [esp+0x2C]
        c.ecx = R32(c.eax + c.esi * 4);  // 001DF2AF mov ecx, [eax+esi*4]
        c.eax = c.eax + c.esi * 4;  // 001DF2B2 lea eax, [eax+esi*4]
        Push(c, c.ecx);  // 001DF2B5 push ecx
        c.edx = c.esp + 0x120u;  // 001DF2B6 lea edx, [esp+0x120]
        Push(c, c.edx);  // 001DF2BD push edx
        CallAt(c, R32(0x922B20u), 0x001DF2C4);  // 001DF2BE call [0x00922B20]
        c.ecx = R32(c.eax);  // 001DF2C4 mov ecx, [eax]
        c.edx = R32(c.eax + 0x4u);  // 001DF2C6 mov edx, [eax+0x04]
        c.eax = R32(c.eax + 0x8u);  // 001DF2C9 mov eax, [eax+0x08]
        W32(c.esp + 0xA8u, c.ecx);  // 001DF2CC mov [esp+0xA8], ecx
        LoadSS(c, 2, R32(c.esp + 0xA8u));  // 001DF2D3 movss xmm2, dword ptr [esp+0xA8]
        c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esp + 0x28u);  // 001DF2DC subss xmm2, [esp+0x28]
        W32(c.esp + 0xACu, c.edx);  // 001DF2E2 mov [esp+0xAC], edx
        LoadSS(c, 1, R32(c.esp + 0xACu));  // 001DF2E9 movss xmm1, dword ptr [esp+0xAC]
        c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x2Cu);  // 001DF2F2 subss xmm1, [esp+0x2C]
        W32(c.esp + 0xB0u, c.eax);  // 001DF2F8 mov [esp+0xB0], eax
        LoadSS(c, 0, R32(c.esp + 0xB0u));  // 001DF2FF movss xmm0, dword ptr [esp+0xB0]
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x30u);  // 001DF308 subss xmm0, [esp+0x30]
        c.ecx = c.esp + 0x78u;  // 001DF30E lea ecx, [esp+0x78]
        Push(c, c.ecx);  // 001DF312 push ecx
        c.edx = c.esp + 0x70u;  // 001DF313 lea edx, [esp+0x70]
        W32(c.esp + 0x84u, c.xmm[0].u[0]);  // 001DF317 movss [esp+0x84], xmm0
        LoadSS(c, 0, R32(0x922EB8u));  // 001DF320 movss xmm0, dword ptr [0x00922EB8]
        Push(c, c.edx);  // 001DF328 push edx
        W32(c.esp + 0x80u, c.xmm[2].u[0]);  // 001DF329 movss [esp+0x80], xmm2
        W32(c.esp + 0x84u, c.xmm[1].u[0]);  // 001DF332 movss [esp+0x84], xmm1
        W32(c.esp + 0x74u, c.xmm[0].u[0]);  // 001DF33B movss [esp+0x74], xmm0
        W32(c.esp + 0x78u, c.xmm[0].u[0]);  // 001DF341 movss [esp+0x78], xmm0
        W32(c.esp + 0x7Cu, c.xmm[0].u[0]);  // 001DF347 movss [esp+0x7C], xmm0
        CallAt(c, R32(0x922280u), 0x001DF353);  // 001DF34D call [0x00922280]
        c.eax = R32(c.esp + 0x74u);  // 001DF353 mov eax, [esp+0x74]
        c.ecx = R32(c.esp + 0x78u);  // 001DF357 mov ecx, [esp+0x78]
        c.edx = R32(c.esp + 0x7Cu);  // 001DF35B mov edx, [esp+0x7C]
        W32(c.esp + 0x8Cu, c.eax);  // 001DF35F mov [esp+0x8C], eax
        LoadSS(c, 3, R32(c.esp + 0x8Cu));  // 001DF366 movss xmm3, dword ptr [esp+0x8C]
        W32(c.esp + 0x24u, c.edi);  // 001DF36F mov [esp+0x24], edi
        LoadSS(c, 2, R32(c.esp + 0x24u));  // 001DF373 movss xmm2, dword ptr [esp+0x24]
        W32(c.esp + 0x90u, c.ecx);  // 001DF379 mov [esp+0x90], ecx
        W32(c.esp + 0x94u, c.edx);  // 001DF380 mov [esp+0x94], edx
        c.xmm[0] = c.xmm[2];  // 001DF387 movaps xmm0, xmm2
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x94u));  // 001DF38A mulss xmm0, [esp+0x94]
        c.xmm[1] = c.xmm[2];  // 001DF393 movaps xmm1, xmm2
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esp + 0x90u));  // 001DF396 mulss xmm1, [esp+0x90]
        c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 001DF39F mulss xmm3, xmm2
        W32(c.esp + 0xC0u, c.xmm[1].u[0]);  // 001DF3A3 movss [esp+0xC0], xmm1
        c.ecx = R32(c.esp + 0xC0u);  // 001DF3AC mov ecx, [esp+0xC0]
        W32(c.esp + 0xC4u, c.xmm[0].u[0]);  // 001DF3B3 movss [esp+0xC4], xmm0
        c.edx = R32(c.esp + 0xC4u);  // 001DF3BC mov edx, [esp+0xC4]
        W32(c.esp + 0xBCu, c.xmm[3].u[0]);  // 001DF3C3 movss [esp+0xBC], xmm3
        c.eax = R32(c.esp + 0xBCu);  // 001DF3CC mov eax, [esp+0xBC]
        W32(c.esp + 0xA4u, c.eax);  // 001DF3D3 mov [esp+0xA4], eax
        LoadSS(c, 2, R32(c.esp + 0xA4u));  // 001DF3DA movss xmm2, dword ptr [esp+0xA4]
        c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(c.esp + 0x30u));  // 001DF3E3 addss xmm2, [esp+0x30]
        W32(c.esp + 0xA8u, c.ecx);  // 001DF3E9 mov [esp+0xA8], ecx
        LoadSS(c, 1, R32(c.esp + 0xA8u));  // 001DF3F0 movss xmm1, dword ptr [esp+0xA8]
        c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.esp + 0x34u));  // 001DF3F9 addss xmm1, [esp+0x34]
        W32(c.esp + 0xACu, c.edx);  // 001DF3FF mov [esp+0xAC], edx
        LoadSS(c, 0, R32(c.esp + 0xACu));  // 001DF406 movss xmm0, dword ptr [esp+0xAC]
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x38u));  // 001DF40F addss xmm0, [esp+0x38]
        W32(c.esp + 0x98u, c.xmm[2].u[0]);  // 001DF415 movss [esp+0x98], xmm2
        c.eax = R32(c.esp + 0x98u);  // 001DF41E mov eax, [esp+0x98]
        W32(c.esp + 0x9Cu, c.xmm[1].u[0]);  // 001DF425 movss [esp+0x9C], xmm1
        c.ecx = R32(c.esp + 0x9Cu);  // 001DF42E mov ecx, [esp+0x9C]
        W32(c.esp + 0xA0u, c.xmm[0].u[0]);  // 001DF435 movss [esp+0xA0], xmm0
        c.edx = R32(c.esp + 0xA0u);  // 001DF43E mov edx, [esp+0xA0]
        c.esp = c.esp + 0x10u;  // 001DF445 add esp, 0x10
        W32(c.esp + 0x20u, c.eax);  // 001DF448 mov [esp+0x20], eax
        W32(c.esp + 0x24u, c.ecx);  // 001DF44C mov [esp+0x24], ecx
        W32(c.esp + 0x28u, c.edx);  // 001DF450 mov [esp+0x28], edx
        goto loc_001DF472;  // 001DF454 jmp 0x001DF472
    }
    c.eax = c.esp + 0x18u;  // 001DF456 lea eax, [esp+0x18]
    Push(c, 0x825FECu);  // 001DF45A push 0x825FEC
    Push(c, c.eax);  // 001DF45F push eax
    CallAt(c, 0x0011D890, 0x001DF465);  // 001DF460 call 0x0011D890
    c.eax = R32(c.eax);  // 001DF465 mov eax, [eax]
    Push(c, c.eax);  // 001DF467 push eax
    Push(c, c.ebp);  // 001DF468 push ebp
    CallAt(c, R32(0x9221A4u), 0x001DF46F);  // 001DF469 call [0x009221A4]
    c.esp = c.esp + 0x10u;  // 001DF46F add esp, 0x10
loc_001DF472:
    c.edx = R32(c.esp + 0x20u);  // 001DF472 mov edx, [esp+0x20]
    c.eax = R32(c.esp + 0x24u);  // 001DF476 mov eax, [esp+0x24]
    c.esp = c.esp - 0xCu;  // 001DF47A sub esp, 0x0C
    c.ecx = c.esp;  // 001DF47D mov ecx, esp
    W32(c.ecx, c.edx);  // 001DF47F mov [ecx], edx
    c.edx = R32(c.esp + 0x34u);  // 001DF481 mov edx, [esp+0x34]
    W32(c.ecx + 0x4u, c.eax);  // 001DF485 mov [ecx+0x04], eax
    Push(c, c.ebx);  // 001DF488 push ebx
    W32(c.ecx + 0x8u, c.edx);  // 001DF489 mov [ecx+0x08], edx
    CallAt(c, R32(0x922B24u), 0x001DF492);  // 001DF48C call [0x00922B24]
    Push(c, 0x3DCCCCCDu);  // 001DF492 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x001DF49C);  // 001DF497 call 0x0011E4F0
    c.eax = R32(0x922EF8u);  // 001DF49C mov eax, [0x00922EF8]
    c.ecx = R32(c.eax + 0x190u);  // 001DF4A1 mov ecx, [eax+0x190]
    Push(c, c.ecx);  // 001DF4A7 push ecx
    CallAt(c, R32(0x922214u), 0x001DF4AE);  // 001DF4A8 call [0x00922214]
    c.esp = c.esp + 0x18u;  // 001DF4AE add esp, 0x18
    if (c.eax == 0) goto loc_001DF180;  // 001DF4B3 jz 0x001DF180
loc_001DF4B9:
    c.edx = R32(c.esp + 0x58u);  // 001DF4B9 mov edx, [esp+0x58]
    W32(c.esp + 0x114u, c.edx);  // 001DF4BD mov [esp+0x114], edx
loc_001DF4C4:
    c.edi = R32(c.esp + 0x38u);  // 001DF4C4 mov edi, [esp+0x38]
    c.esi = 0u;  // 001DF4C8 xor esi, esi
    // 001DF4CA lea ebx, [ebx] (filler)
loc_001DF4D0:
    c.ecx = R32(0x9236DCu);  // 001DF4D0 mov ecx, [0x009236DC]
    c.xmm[0].f[0] = float(int32_t(c.esi));  // 001DF4D6 cvtsi2ss xmm0, esi
    c.eax = c.esp + 0x88u;  // 001DF4DA lea eax, [esp+0x88]
    Push(c, c.eax);  // 001DF4E1 push eax
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 001DF4E2 movss [esp+0x20], xmm0
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 001DF4E8 movss [esp+0x5C], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 001DF4EE movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.ecx);  // 001DF4F6 push ecx
    W32(c.esp + 0x90u, c.xmm[0].u[0]);  // 001DF4F7 movss [esp+0x90], xmm0
    W32(c.esp + 0x94u, c.xmm[0].u[0]);  // 001DF500 movss [esp+0x94], xmm0
    W32(c.esp + 0x98u, c.xmm[0].u[0]);  // 001DF509 movss [esp+0x98], xmm0
    CallAt(c, R32(0x922524u), 0x001DF518);  // 001DF512 call [0x00922524]
    c.edx = R32(c.esp + 0x90u);  // 001DF518 mov edx, [esp+0x90]
    c.eax = R32(c.esp + 0x94u);  // 001DF51F mov eax, [esp+0x94]
    c.ecx = R32(c.esp + 0x98u);  // 001DF526 mov ecx, [esp+0x98]
    W32(c.esp + 0x19Cu, c.edx);  // 001DF52D mov [esp+0x19C], edx
    c.edx = c.esp + 0x230u;  // 001DF534 lea edx, [esp+0x230]
    Push(c, c.edx);  // 001DF53B push edx
    W32(c.esp + 0x1A4u, c.eax);  // 001DF53C mov [esp+0x1A4], eax
    W32(c.esp + 0x1A8u, c.ecx);  // 001DF543 mov [esp+0x1A8], ecx
    CallAt(c, 0x001819C0, 0x001DF54F);  // 001DF54A call 0x001819C0
    LoadSS(c, 0, R32(c.eax + 0x8u));  // 001DF54F movss xmm0, dword ptr [eax+0x08]
    LoadSS(c, 1, R32(c.eax + 0x4u));  // 001DF554 movss xmm1, dword ptr [eax+0x04]
    LoadSS(c, 2, R32(c.esp + 0x1A0u));  // 001DF559 movss xmm2, dword ptr [esp+0x1A0]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(c.eax));  // 001DF562 addss xmm2, [eax]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x1A8u));  // 001DF566 addss xmm0, [esp+0x1A8]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.esp + 0x1A4u));  // 001DF56F addss xmm1, [esp+0x1A4]
    W32(c.esp + 0x140u, c.xmm[2].u[0]);  // 001DF578 movss [esp+0x140], xmm2
    c.eax = R32(c.esp + 0x140u);  // 001DF581 mov eax, [esp+0x140]
    W32(c.esp + 0x14Cu, c.eax);  // 001DF588 mov [esp+0x14C], eax
    c.eax = R32(c.esp + 0x64u);  // 001DF58F mov eax, [esp+0x64]
    W32(c.esp + 0x148u, c.xmm[0].u[0]);  // 001DF593 movss [esp+0x148], xmm0
    c.edx = R32(c.esp + 0x148u);  // 001DF59C mov edx, [esp+0x148]
    W32(c.esp + 0x20u, c.eax);  // 001DF5A3 mov [esp+0x20], eax
    LoadSS(c, 0, R32(c.esp + 0x20u));  // 001DF5A7 movss xmm0, dword ptr [esp+0x20]
    W32(c.esp + 0x20u, c.eax);  // 001DF5AD mov [esp+0x20], eax
    W32(c.esp + 0x144u, c.xmm[1].u[0]);  // 001DF5B1 movss [esp+0x144], xmm1
    LoadSS(c, 1, R32(c.esp + 0x20u));  // 001DF5BA movss xmm1, dword ptr [esp+0x20]
    c.ecx = R32(c.esp + 0x144u);  // 001DF5C0 mov ecx, [esp+0x144]
    W32(c.esp + 0x20u, c.eax);  // 001DF5C7 mov [esp+0x20], eax
    LoadSS(c, 2, R32(c.esp + 0x20u));  // 001DF5CB movss xmm2, dword ptr [esp+0x20]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(c.esp + 0x14Cu));  // 001DF5D1 mulss xmm2, [esp+0x14C]
    W32(c.esp + 0x164u, c.xmm[2].u[0]);  // 001DF5DA movss [esp+0x164], xmm2
    c.eax = R32(c.esp + 0x164u);  // 001DF5E3 mov eax, [esp+0x164]
    W32(c.esp + 0x154u, c.edx);  // 001DF5EA mov [esp+0x154], edx
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x154u));  // 001DF5F1 mulss xmm0, [esp+0x154]
    W32(c.esp + 0x16Cu, c.xmm[0].u[0]);  // 001DF5FA movss [esp+0x16C], xmm0
    LoadSS(c, 0, R32(0x83EB20u));  // 001DF603 movss xmm0, dword ptr [0x0083EB20]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x28u);  // 001DF60B subss xmm0, [esp+0x28]
    c.edx = R32(c.esp + 0x16Cu);  // 001DF611 mov edx, [esp+0x16C]
    W32(c.esp + 0x134u, c.eax);  // 001DF618 mov [esp+0x134], eax
    c.eax = R32(c.esp + 0x2Cu);  // 001DF61F mov eax, [esp+0x2C]
    W32(c.esp + 0x150u, c.ecx);  // 001DF623 mov [esp+0x150], ecx
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esp + 0x150u));  // 001DF62A mulss xmm1, [esp+0x150]
    W32(c.esp + 0xD4u, c.xmm[0].u[0]);  // 001DF633 movss [esp+0xD4], xmm0
    W32(c.esp + 0x17Cu, c.eax);  // 001DF63C mov [esp+0x17C], eax
    c.eax = R32(c.esp + 0xD4u);  // 001DF643 mov eax, [esp+0xD4]
    W32(c.esp + 0x168u, c.xmm[1].u[0]);  // 001DF64A movss [esp+0x168], xmm1
    c.ecx = R32(c.esp + 0x168u);  // 001DF653 mov ecx, [esp+0x168]
    W32(c.esp + 0x20u, c.eax);  // 001DF65A mov [esp+0x20], eax
    LoadSS(c, 0, R32(c.esp + 0x20u));  // 001DF65E movss xmm0, dword ptr [esp+0x20]
    W32(c.esp + 0x20u, c.eax);  // 001DF664 mov [esp+0x20], eax
    LoadSS(c, 1, R32(c.esp + 0x20u));  // 001DF668 movss xmm1, dword ptr [esp+0x20]
    W32(c.esp + 0x138u, c.ecx);  // 001DF66E mov [esp+0x138], ecx
    c.ecx = R32(c.esp + 0x30u);  // 001DF675 mov ecx, [esp+0x30]
    W32(c.esp + 0x20u, c.eax);  // 001DF679 mov [esp+0x20], eax
    LoadSS(c, 2, R32(c.esp + 0x20u));  // 001DF67D movss xmm2, dword ptr [esp+0x20]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(c.esp + 0x17Cu));  // 001DF683 mulss xmm2, [esp+0x17C]
    W32(c.esp + 0x180u, c.ecx);  // 001DF68C mov [esp+0x180], ecx
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esp + 0x180u));  // 001DF693 mulss xmm1, [esp+0x180]
    W32(c.esp + 0x13Cu, c.edx);  // 001DF69C mov [esp+0x13C], edx
    c.edx = R32(c.esp + 0x34u);  // 001DF6A3 mov edx, [esp+0x34]
    W32(c.esp + 0x194u, c.xmm[2].u[0]);  // 001DF6A7 movss [esp+0x194], xmm2
    c.eax = R32(c.esp + 0x194u);  // 001DF6B0 mov eax, [esp+0x194]
    W32(c.esp + 0x198u, c.xmm[1].u[0]);  // 001DF6B7 movss [esp+0x198], xmm1
    c.ecx = R32(c.esp + 0x198u);  // 001DF6C0 mov ecx, [esp+0x198]
    W32(c.esp + 0x184u, c.edx);  // 001DF6C7 mov [esp+0x184], edx
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x184u));  // 001DF6CE mulss xmm0, [esp+0x184]
    W32(c.esp + 0x19Cu, c.xmm[0].u[0]);  // 001DF6D7 movss [esp+0x19C], xmm0
    W32(c.esp + 0x1ACu, c.eax);  // 001DF6E0 mov [esp+0x1AC], eax
    W32(c.esp + 0x1B0u, c.ecx);  // 001DF6E7 mov [esp+0x1B0], ecx
    LoadSS(c, 2, R32(c.esp + 0x134u));  // 001DF6EE movss xmm2, dword ptr [esp+0x134]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(c.esp + 0x1ACu));  // 001DF6F7 addss xmm2, [esp+0x1AC]
    c.edx = R32(c.esp + 0x19Cu);  // 001DF700 mov edx, [esp+0x19C]
    LoadSS(c, 1, R32(c.esp + 0x138u));  // 001DF707 movss xmm1, dword ptr [esp+0x138]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.esp + 0x1B0u));  // 001DF710 addss xmm1, [esp+0x1B0]
    LoadSS(c, 0, R32(c.esp + 0x13Cu));  // 001DF719 movss xmm0, dword ptr [esp+0x13C]
    W32(c.esp + 0x158u, c.xmm[2].u[0]);  // 001DF722 movss [esp+0x158], xmm2
    c.ecx = R32(c.esp + 0x158u);  // 001DF72B mov ecx, [esp+0x158]
    W32(c.esp + 0x1B4u, c.edx);  // 001DF732 mov [esp+0x1B4], edx
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x1B4u));  // 001DF739 addss xmm0, [esp+0x1B4]
    c.eax = c.esp;  // 001DF742 mov eax, esp
    W32(c.eax, c.ecx);  // 001DF744 mov [eax], ecx
    W32(c.esp + 0x15Cu, c.xmm[1].u[0]);  // 001DF746 movss [esp+0x15C], xmm1
    c.edx = R32(c.esp + 0x15Cu);  // 001DF74F mov edx, [esp+0x15C]
    W32(c.esp + 0x160u, c.xmm[0].u[0]);  // 001DF756 movss [esp+0x160], xmm0
    c.ecx = R32(c.esp + 0x160u);  // 001DF75F mov ecx, [esp+0x160]
    W32(c.eax + 0x4u, c.edx);  // 001DF766 mov [eax+0x04], edx
    Push(c, c.edi);  // 001DF769 push edi
    W32(c.eax + 0x8u, c.ecx);  // 001DF76A mov [eax+0x08], ecx
    CallAt(c, R32(0x922B24u), 0x001DF773);  // 001DF76D call [0x00922B24]
    c.edx = c.esp + 0xDFu;  // 001DF773 lea edx, [esp+0xDF]
    Push(c, c.edx);  // 001DF77A push edx
    CallAt(c, 0x0018BAB0, 0x001DF780);  // 001DF77B call 0x0018BAB0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 001DF780 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x14u;  // 001DF782 add esp, 0x14
    if ((c.ecx & 0xFF) != 0) {  // 001DF787 jz 0x001DF78E
        c.esi = 0x2u;  // 001DF789 mov esi, 0x02
    }
    Push(c, 0x3DA3D70Au);  // 001DF78E push 0x3DA3D70A
    CallAt(c, 0x0011E4F0, 0x001DF798);  // 001DF793 call 0x0011E4F0
    c.xmm[0].f[0] = float(int32_t(c.esi));  // 001DF798 cvtsi2ss xmm0, esi
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x118u));  // 001DF79C addss xmm0, [esp+0x118]
    c.esp = c.esp + 0x4u;  // 001DF7A5 add esp, 0x04
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x922EACu)));  // 001DF7AF lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    c.esi = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 001DF7B3 cvttss2si esi, xmm0
    if (!EvenParity(ua & ub)) {  // 001DF7B7 jp 0x001DF7BF
        c.esi = R32(0x922EC0u);  // 001DF7B9 mov esi, [0x00922EC0]
    }
    c.eax = 0u;  // 001DF7BF xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(0x1u)) ? 1u : 0u);  // 001DF7C4 setl al
    if (c.eax != 0) goto loc_001DF4D0;  // 001DF7C9 jnz 0x001DF4D0
    LoadSS(c, 0, R32(0x922EB8u));  // 001DF7CF movss xmm0, dword ptr [0x00922EB8]
    c.ecx = R32(0x9236DCu);  // 001DF7D7 mov ecx, [0x009236DC]
    c.eax = c.esp + 0x94u;  // 001DF7DD lea eax, [esp+0x94]
    Push(c, c.eax);  // 001DF7E4 push eax
    Push(c, c.ecx);  // 001DF7E5 push ecx
    W32(c.esp + 0x9Cu, c.xmm[0].u[0]);  // 001DF7E6 movss [esp+0x9C], xmm0
    W32(c.esp + 0xA0u, c.xmm[0].u[0]);  // 001DF7EF movss [esp+0xA0], xmm0
    W32(c.esp + 0xA4u, c.xmm[0].u[0]);  // 001DF7F8 movss [esp+0xA4], xmm0
    CallAt(c, R32(0x922524u), 0x001DF807);  // 001DF801 call [0x00922524]
    c.edx = R32(c.esp + 0x9Cu);  // 001DF807 mov edx, [esp+0x9C]
    c.eax = R32(c.esp + 0xA0u);  // 001DF80E mov eax, [esp+0xA0]
    c.ecx = R32(c.esp + 0xA4u);  // 001DF815 mov ecx, [esp+0xA4]
    W32(c.esp + 0x6Cu, c.edx);  // 001DF81C mov [esp+0x6C], edx
    c.edx = c.esp + 0x52u;  // 001DF820 lea edx, [esp+0x52]
    Push(c, c.edx);  // 001DF824 push edx
    W32(c.esp + 0x74u, c.eax);  // 001DF825 mov [esp+0x74], eax
    W32(c.esp + 0x78u, c.ecx);  // 001DF829 mov [esp+0x78], ecx
    CallAt(c, 0x0018BAB0, 0x001DF832);  // 001DF82D call 0x0018BAB0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 001DF832 mov cl, byte ptr [eax]
    c.esp = c.esp + 0xCu;  // 001DF834 add esp, 0x0C
    if ((c.ecx & 0xFF) != 0) goto loc_001DFA93;  // 001DF839 jnz 0x001DFA93
loc_001DF840:
    LoadSS(c, 0, R32(0x922EB8u));  // 001DF840 movss xmm0, dword ptr [0x00922EB8]
    c.ecx = R32(0x9236DCu);  // 001DF848 mov ecx, [0x009236DC]
    c.eax = c.esp + 0xACu;  // 001DF84E lea eax, [esp+0xAC]
    Push(c, c.eax);  // 001DF855 push eax
    Push(c, c.ecx);  // 001DF856 push ecx
    W32(c.esp + 0xB4u, c.xmm[0].u[0]);  // 001DF857 movss [esp+0xB4], xmm0
    W32(c.esp + 0xB8u, c.xmm[0].u[0]);  // 001DF860 movss [esp+0xB8], xmm0
    W32(c.esp + 0xBCu, c.xmm[0].u[0]);  // 001DF869 movss [esp+0xBC], xmm0
    CallAt(c, R32(0x922524u), 0x001DF878);  // 001DF872 call [0x00922524]
    c.eax = R32(c.esp + 0xB4u);  // 001DF878 mov eax, [esp+0xB4]
    Push(c, c.ecx);  // 001DF87F push ecx
    c.ecx = R32(c.esp + 0xBCu);  // 001DF880 mov ecx, [esp+0xBC]
    c.edx = c.esp;  // 001DF887 mov edx, esp
    W32(c.edx, c.eax);  // 001DF889 mov [edx], eax
    c.eax = R32(c.esp + 0xC0u);  // 001DF88B mov eax, [esp+0xC0]
    W32(c.edx + 0x4u, c.ecx);  // 001DF892 mov [edx+0x04], ecx
    Push(c, c.edi);  // 001DF895 push edi
    W32(c.edx + 0x8u, c.eax);  // 001DF896 mov [edx+0x08], eax
    CallAt(c, R32(0x922B24u), 0x001DF89F);  // 001DF899 call [0x00922B24]
    c.ecx = c.esp + 0x244u;  // 001DF89F lea ecx, [esp+0x244]
    Push(c, c.edi);  // 001DF8A6 push edi
    Push(c, c.ecx);  // 001DF8A7 push ecx
    CallAt(c, R32(0x922B20u), 0x001DF8AE);  // 001DF8A8 call [0x00922B20]
    c.edx = R32(c.eax);  // 001DF8AE mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 001DF8B0 mov ecx, [eax+0x04]
    W32(c.esp + 0x1C4u, c.edx);  // 001DF8B3 mov [esp+0x1C4], edx
    c.edx = R32(c.eax + 0x8u);  // 001DF8BA mov edx, [eax+0x08]
    W32(c.esp + 0x1CCu, c.edx);  // 001DF8BD mov [esp+0x1CC], edx
    LoadSS(c, 0, R32(c.esp + 0x1CCu));  // 001DF8C4 movss xmm0, dword ptr [esp+0x1CC]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x84u);  // 001DF8CD subss xmm0, [esp+0x84]
    W32(c.esp + 0xE8u, c.xmm[0].u[0]);  // 001DF8D6 movss [esp+0xE8], xmm0
    W32(c.esp + 0x1C8u, c.ecx);  // 001DF8DF mov [esp+0x1C8], ecx
    LoadSS(c, 0, R32(c.esp + 0x1C8u));  // 001DF8E6 movss xmm0, dword ptr [esp+0x1C8]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x80u);  // 001DF8EF subss xmm0, [esp+0x80]
    W32(c.esp + 0xD4u, c.xmm[0].u[0]);  // 001DF8F8 movss [esp+0xD4], xmm0
    LoadSS(c, 0, R32(c.esp + 0x1C4u));  // 001DF901 movss xmm0, dword ptr [esp+0x1C4]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x7Cu);  // 001DF90A subss xmm0, [esp+0x7C]
    c.eax = c.esp + 0x204u;  // 001DF910 lea eax, [esp+0x204]
    Push(c, c.edi);  // 001DF917 push edi
    Push(c, c.eax);  // 001DF918 push eax
    W32(c.esp + 0x1F4u, c.xmm[0].u[0]);  // 001DF919 movss [esp+0x1F4], xmm0
    CallAt(c, R32(0x922B20u), 0x001DF928);  // 001DF922 call [0x00922B20]
    c.ecx = R32(c.eax);  // 001DF928 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 001DF92A mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 001DF92D mov eax, [eax+0x08]
    LoadSS(c, 0, R32(c.esp + 0xF0u));  // 001DF930 movss xmm0, dword ptr [esp+0xF0]
    W32(c.esp + 0x18Cu, c.eax);  // 001DF939 mov [esp+0x18C], eax
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x18Cu));  // 001DF940 addss xmm0, [esp+0x18C]
    W32(c.esp + 0x138u, c.xmm[0].u[0]);  // 001DF949 movss [esp+0x138], xmm0
    LoadSS(c, 0, R32(c.esp + 0xDCu));  // 001DF952 movss xmm0, dword ptr [esp+0xDC]
    W32(c.esp + 0x184u, c.ecx);  // 001DF95B mov [esp+0x184], ecx
    W32(c.esp + 0x188u, c.edx);  // 001DF962 mov [esp+0x188], edx
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x188u));  // 001DF969 addss xmm0, [esp+0x188]
    W32(c.esp + 0x124u, c.xmm[0].u[0]);  // 001DF972 movss [esp+0x124], xmm0
    LoadSS(c, 0, R32(c.esp + 0x184u));  // 001DF97B movss xmm0, dword ptr [esp+0x184]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x1F4u));  // 001DF984 addss xmm0, [esp+0x1F4]
    c.ecx = c.esp + 0x230u;  // 001DF98D lea ecx, [esp+0x230]
    Push(c, c.ecx);  // 001DF994 push ecx
    W32(c.esp + 0x1A0u, c.xmm[0].u[0]);  // 001DF995 movss [esp+0x1A0], xmm0
    CallAt(c, 0x001819C0, 0x001DF9A3);  // 001DF99E call 0x001819C0
    LoadSS(c, 0, R32(c.eax + 0x8u));  // 001DF9A3 movss xmm0, dword ptr [eax+0x08]
    LoadSS(c, 1, R32(c.eax + 0x4u));  // 001DF9A8 movss xmm1, dword ptr [eax+0x04]
    LoadSS(c, 2, R32(c.esp + 0x1A0u));  // 001DF9AD movss xmm2, dword ptr [esp+0x1A0]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(c.eax));  // 001DF9B6 addss xmm2, [eax]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.esp + 0x128u));  // 001DF9BA addss xmm1, [esp+0x128]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x13Cu));  // 001DF9C3 addss xmm0, [esp+0x13C]
    c.esp = c.esp + 0x18u;  // 001DF9CC add esp, 0x18
    W32(c.esp + 0xE0u, c.xmm[2].u[0]);  // 001DF9CF movss [esp+0xE0], xmm2
    c.eax = R32(c.esp + 0xE0u);  // 001DF9D8 mov eax, [esp+0xE0]
    c.edx = c.esp;  // 001DF9DF mov edx, esp
    W32(c.edx, c.eax);  // 001DF9E1 mov [edx], eax
    W32(c.esp + 0xE4u, c.xmm[1].u[0]);  // 001DF9E3 movss [esp+0xE4], xmm1
    c.ecx = R32(c.esp + 0xE4u);  // 001DF9EC mov ecx, [esp+0xE4]
    W32(c.esp + 0xE8u, c.xmm[0].u[0]);  // 001DF9F3 movss [esp+0xE8], xmm0
    c.eax = R32(c.esp + 0xE8u);  // 001DF9FC mov eax, [esp+0xE8]
    W32(c.edx + 0x4u, c.ecx);  // 001DFA03 mov [edx+0x04], ecx
    Push(c, c.edi);  // 001DFA06 push edi
    W32(c.edx + 0x8u, c.eax);  // 001DFA07 mov [edx+0x08], eax
    CallAt(c, R32(0x922B24u), 0x001DFA10);  // 001DFA0A call [0x00922B24]
    LoadSS(c, 0, R32(0x922EB8u));  // 001DFA10 movss xmm0, dword ptr [0x00922EB8]
    W32(c.esp + 0x8Cu, c.xmm[0].u[0]);  // 001DFA18 movss [esp+0x8C], xmm0
    c.edx = R32(0x9236DCu);  // 001DFA21 mov edx, [0x009236DC]
    c.ecx = c.esp + 0x8Cu;  // 001DFA27 lea ecx, [esp+0x8C]
    Push(c, c.ecx);  // 001DFA2E push ecx
    Push(c, c.edx);  // 001DFA2F push edx
    W32(c.esp + 0x98u, c.xmm[0].u[0]);  // 001DFA30 movss [esp+0x98], xmm0
    W32(c.esp + 0x9Cu, c.xmm[0].u[0]);  // 001DFA39 movss [esp+0x9C], xmm0
    CallAt(c, R32(0x922524u), 0x001DFA48);  // 001DFA42 call [0x00922524]
    c.eax = R32(c.esp + 0x94u);  // 001DFA48 mov eax, [esp+0x94]
    c.ecx = R32(c.esp + 0x98u);  // 001DFA4F mov ecx, [esp+0x98]
    c.edx = R32(c.esp + 0x9Cu);  // 001DFA56 mov edx, [esp+0x9C]
    Push(c, 0x3DCCCCCDu);  // 001DFA5D push 0x3DCCCCCD
    W32(c.esp + 0x80u, c.eax);  // 001DFA62 mov [esp+0x80], eax
    W32(c.esp + 0x84u, c.ecx);  // 001DFA69 mov [esp+0x84], ecx
    W32(c.esp + 0x88u, c.edx);  // 001DFA70 mov [esp+0x88], edx
    CallAt(c, 0x0011E4F0, 0x001DFA7C);  // 001DFA77 call 0x0011E4F0
    c.eax = c.esp + 0x66u;  // 001DFA7C lea eax, [esp+0x66]
    Push(c, c.eax);  // 001DFA80 push eax
    CallAt(c, 0x0018BAB0, 0x001DFA86);  // 001DFA81 call 0x0018BAB0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 001DFA86 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x20u;  // 001DFA88 add esp, 0x20
    if ((c.ecx & 0xFF) == 0) goto loc_001DF840;  // 001DFA8D jz 0x001DF840
loc_001DFA93:
    c.ecx = c.esp + 0xC7u;  // 001DFA93 lea ecx, [esp+0xC7]
    Push(c, c.ecx);  // 001DFA9A push ecx
    CallAt(c, 0x0018BAB0, 0x001DFAA0);  // 001DFA9B call 0x0018BAB0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 001DFAA0 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 001DFAA2 add esp, 0x04
    if ((c.ecx & 0xFF) == 0) goto loc_001DFD5E;  // 001DFAA7 jz 0x001DFD5E
    CallAt(c, R32(0x9223C4u), 0x001DFAB3);  // 001DFAAD call [0x009223C4]
    c.eax = c.eax + 0x5DCu;  // 001DFAB3 add eax, 0x5DC
    Push(c, 0x457A0000u);  // 001DFAB8 push 0x457A0000
    W32(c.esp + 0x18u, c.eax);  // 001DFABD mov [esp+0x18], eax
    CallAt(c, R32(0x922230u), 0x001DFAC7);  // 001DFAC1 call [0x00922230]
    { uint32_t ea = (uint32_t)(c.esp + 0x18u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 001DFAC7 fild [esp+0x18]
    { double s = ST(c, 1); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s)); }  // 001DFACB fadd st0, st1
    FstpF(c, c.esp + 0x64u);  // 001DFACD fstp [esp+0x64]
    c.ebp = R32(c.esp + 0x64u);  // 001DFAD1 mov ebp, [esp+0x64]
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 001DFAD5 fstp st0
loc_001DFAD7:
    c.esp = c.esp + 0x4u;  // 001DFAD7 add esp, 0x04
    // 001DFADA lea ebx, [ebx] (filler)
loc_001DFAE0:
    c.edx = c.esp + 0xF3u;  // 001DFAE0 lea edx, [esp+0xF3]
    Push(c, c.edx);  // 001DFAE7 push edx
    CallAt(c, 0x0018BAB0, 0x001DFAED);  // 001DFAE8 call 0x0018BAB0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 001DFAED mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 001DFAEF add esp, 0x04
    if ((c.ecx & 0xFF) == 0) goto loc_001DFB5F;  // 001DFAF4 jz 0x001DFB5F
    c.ecx = R32(0x922EF8u);  // 001DFAF6 mov ecx, [0x00922EF8]
    c.eax = c.esp + 0xB8u;  // 001DFAFC lea eax, [esp+0xB8]
    Push(c, c.eax);  // 001DFB03 push eax
    c.ecx = c.ecx + 0x190u;  // 001DFB04 add ecx, 0x190
    CallAt(c, 0x00119E50, 0x001DFB0F);  // 001DFB0A call 0x00119E50
    c.edx = R32(c.esp + 0x5Cu);  // 001DFB0F mov edx, [esp+0x5C]
    c.ecx = R32(c.eax);  // 001DFB13 mov ecx, [eax]
    c.edx = c.edx | 0x1u;  // 001DFB15 or edx, 0x01
    ua = c.ecx;
    W8(c.esp + 0x248u, uint8_t(0xAu));  // 001DFB1A mov byte ptr [esp+0x248], 0x0A
    W32(c.esp + 0x5Cu, c.edx);  // 001DFB22 mov [esp+0x5C], edx
    if (ua == 0) goto loc_001DFB5F;  // 001DFB26 jz 0x001DFB5F
    CallAt(c, R32(0x9223C4u), 0x001DFB2E);  // 001DFB28 call [0x009223C4]
    W32(c.esp + 0x14u, c.ebp);  // 001DFB2E mov [esp+0x14], ebp
    LoadSS(c, 1, R32(c.esp + 0x14u));  // 001DFB32 movss xmm1, dword ptr [esp+0x14]
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 001DFB38 cvtsi2ss xmm0, eax
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 001DFB3F jbe 0x001DFB48
        c.eax = 0x1u;  // 001DFB41 mov eax, 0x01
        goto loc_001DFB4A;  // 001DFB46 jmp 0x001DFB4A
    }
    c.eax = 0u;  // 001DFB48 xor eax, eax
loc_001DFB4A:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 001DFB4A cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 001DFB55 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_001DFB5F;  // 001DFB59 jnp 0x001DFB5F
    SetLow8(c.ebx, 0x1u);  // 001DFB5B mov bl, 0x01
    goto loc_001DFB61;  // 001DFB5D jmp 0x001DFB61
loc_001DFB5F:
    SetLow8(c.ebx, 0u);  // 001DFB5F xor bl, bl
loc_001DFB61:
    ua = uint32_t(R8(c.esp + 0x5Cu)); ub = 0x1u;
    W32(c.esp + 0x248u, 0x8u);  // 001DFB66 mov dword ptr [esp+0x248], 0x08
    if ((ua & ub) != 0) {  // 001DFB71 jz 0x001DFB8A
        c.eax = R32(c.esp + 0x5Cu);  // 001DFB73 mov eax, [esp+0x5C]
        c.eax = c.eax & 0xFFFFFFFEu;  // 001DFB77 and eax, 0xFFFFFFFE
        c.ecx = c.esp + 0xB8u;  // 001DFB7A lea ecx, [esp+0xB8]
        W32(c.esp + 0x5Cu, c.eax);  // 001DFB81 mov [esp+0x5C], eax
        CallAt(c, 0x0011D640, 0x001DFB8A);  // 001DFB85 call 0x0011D640
    }
    if ((c.ebx & 0xFF) == 0) goto loc_001DFD5E;  // 001DFB8C jz 0x001DFD5E
    c.edi = 0u;  // 001DFB92 xor edi, edi
    W32(c.esp + 0x4Cu, c.edi);  // 001DFB94 mov [esp+0x4C], edi
    W32(c.esp + 0x50u, c.edi);  // 001DFB98 mov [esp+0x50], edi
    W32(c.esp + 0x54u, c.edi);  // 001DFB9C mov [esp+0x54], edi
    c.ecx = c.esp + 0xE0u;  // 001DFBA0 lea ecx, [esp+0xE0]
    Push(c, c.ecx);  // 001DFBA7 push ecx
    c.ecx = R32(0x922EF8u);  // 001DFBA8 mov ecx, [0x00922EF8]
    c.ecx = c.ecx + 0x190u;  // 001DFBAE add ecx, 0x190
    W8(c.esp + 0x24Cu, uint8_t(0xBu));  // 001DFBB4 mov byte ptr [esp+0x24C], 0x0B
    CallAt(c, 0x00119E50, 0x001DFBC1);  // 001DFBBC call 0x00119E50
    Push(c, c.edi);  // 001DFBC1 push edi
    c.edx = c.esp + 0x50u;  // 001DFBC2 lea edx, [esp+0x50]
    Push(c, c.edx);  // 001DFBC6 push edx
    c.ecx = 0xD786B4Cu;  // 001DFBC7 mov ecx, 0xD786B4C
    Push(c, c.ecx);  // 001DFBCC push ecx
    Push(c, c.eax);  // 001DFBCD push eax
    W8(c.esp + 0x258u, uint8_t(0xCu));  // 001DFBCE mov byte ptr [esp+0x258], 0x0C
    CallAt(c, 0x0011F5D0, 0x001DFBDB);  // 001DFBD6 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 001DFBDB add esp, 0x10
    c.ecx = c.esp + 0xE0u;  // 001DFBDE lea ecx, [esp+0xE0]
    W8(c.esp + 0x248u, uint8_t(0xBu));  // 001DFBE5 mov byte ptr [esp+0x248], 0x0B
    CallAt(c, 0x0011D640, 0x001DFBF2);  // 001DFBED call 0x0011D640
    c.eax = R32(c.esp + 0x54u);  // 001DFBF2 mov eax, [esp+0x54]
    Push(c, c.eax);  // 001DFBF6 push eax
    CallAt(c, R32(0x92222Cu), 0x001DFBFD);  // 001DFBF7 call [0x0092222C]
    c.esi = c.eax;  // 001DFBFD mov esi, eax
    c.eax = R32(c.esp + 0x58u);  // 001DFBFF mov eax, [esp+0x58]
    c.esp = c.esp + 0x4u;  // 001DFC03 add esp, 0x04
    if (c.esi >= c.eax) {  // 001DFC08 jb 0x001DFC1B
        c.edx = c.esi + 0x4u;  // 001DFC0A lea edx, [esi+0x04]
        Push(c, c.edx);  // 001DFC0D push edx
        c.eax = c.esi + 0x1u;  // 001DFC0E lea eax, [esi+0x01]
        Push(c, c.eax);  // 001DFC11 push eax
        c.ecx = c.esp + 0x54u;  // 001DFC12 lea ecx, [esp+0x54]
        CallAt(c, 0x00015A90, 0x001DFC1B);  // 001DFC16 call 0x00015A90
    }
    c.ecx = R32(c.esp + 0x4Cu);  // 001DFC1B mov ecx, [esp+0x4C]
    c.eax = c.ecx + c.esi * 4;  // 001DFC1F lea eax, [ecx+esi*4]
    c.esi = R32(c.eax);  // 001DFC22 mov esi, [eax]
    Push(c, 0x41F00000u);  // 001DFC24 push 0x41F00000
    CallAt(c, R32(0x922230u), 0x001DFC2F);  // 001DFC29 call [0x00922230]
    FstpF(c, c.esp + 0x104u);  // 001DFC2F fstp [esp+0x104]
    Push(c, 0x41F00000u);  // 001DFC36 push 0x41F00000
    CallAt(c, R32(0x922230u), 0x001DFC41);  // 001DFC3B call [0x00922230]
    FstpF(c, c.esp + 0x1Cu);  // 001DFC41 fstp [esp+0x1C]
    Push(c, 0x42200000u);  // 001DFC45 push 0x42200000
    CallAt(c, R32(0x922230u), 0x001DFC50);  // 001DFC4A call [0x00922230]
    LoadSS(c, 1, R32(0x83EF10u));  // 001DFC50 movss xmm1, dword ptr [0x0083EF10]
    LoadSS(c, 0, R32(c.esp + 0x20u));  // 001DFC58 movss xmm0, dword ptr [esp+0x20]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 001DFC5E subss xmm0, xmm1
    { uint32_t ea = (uint32_t)(0x83EB3Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Sub(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 001DFC62 fsub [0x0083EB3C]
    W32(c.esp + 0x1D4u, c.xmm[0].u[0]);  // 001DFC68 movss [esp+0x1D4], xmm0
    LoadSS(c, 0, R32(c.esp + 0x10Cu));  // 001DFC71 movss xmm0, dword ptr [esp+0x10C]
    c.edx = c.esp + 0x204u;  // 001DFC7A lea edx, [esp+0x204]
    FstpF(c, c.esp + 0x24u);  // 001DFC81 fstp [esp+0x24]
    Push(c, c.esi);  // 001DFC85 push esi
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 001DFC86 subss xmm0, xmm1
    Push(c, c.edx);  // 001DFC8A push edx
    W32(c.esp + 0x1E0u, c.xmm[0].u[0]);  // 001DFC8B movss [esp+0x1E0], xmm0
    CallAt(c, R32(0x922B20u), 0x001DFC9A);  // 001DFC94 call [0x00922B20]
    c.ecx = R32(c.eax);  // 001DFC9A mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 001DFC9C mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 001DFC9F mov eax, [eax+0x08]
    W32(c.esp + 0xF8u, c.ecx);  // 001DFCA2 mov [esp+0xF8], ecx
    LoadSS(c, 2, R32(c.esp + 0xF8u));  // 001DFCA9 movss xmm2, dword ptr [esp+0xF8]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(c.esp + 0x1DCu));  // 001DFCB2 addss xmm2, [esp+0x1DC]
    W32(c.esp + 0xFCu, c.edx);  // 001DFCBB mov [esp+0xFC], edx
    LoadSS(c, 1, R32(c.esp + 0xFCu));  // 001DFCC2 movss xmm1, dword ptr [esp+0xFC]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.esp + 0x1E0u));  // 001DFCCB addss xmm1, [esp+0x1E0]
    c.esp = c.esp + 0x8u;  // 001DFCD4 add esp, 0x08
    W32(c.esp + 0xF8u, c.eax);  // 001DFCD7 mov [esp+0xF8], eax
    LoadSS(c, 0, R32(c.esp + 0xF8u));  // 001DFCDE movss xmm0, dword ptr [esp+0xF8]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x24u));  // 001DFCE7 addss xmm0, [esp+0x24]
    W32(c.esp + 0x100u, c.xmm[2].u[0]);  // 001DFCED movss [esp+0x100], xmm2
    c.edx = R32(c.esp + 0x100u);  // 001DFCF6 mov edx, [esp+0x100]
    c.ecx = c.esp;  // 001DFCFD mov ecx, esp
    W32(c.ecx, c.edx);  // 001DFCFF mov [ecx], edx
    W32(c.esp + 0x104u, c.xmm[1].u[0]);  // 001DFD01 movss [esp+0x104], xmm1
    c.eax = R32(c.esp + 0x104u);  // 001DFD0A mov eax, [esp+0x104]
    W32(c.ecx + 0x4u, c.eax);  // 001DFD11 mov [ecx+0x04], eax
    c.eax = R32(c.esp + 0x44u);  // 001DFD14 mov eax, [esp+0x44]
    W32(c.esp + 0x108u, c.xmm[0].u[0]);  // 001DFD18 movss [esp+0x108], xmm0
    c.edx = R32(c.esp + 0x108u);  // 001DFD21 mov edx, [esp+0x108]
    Push(c, c.eax);  // 001DFD28 push eax
    W32(c.ecx + 0x8u, c.edx);  // 001DFD29 mov [ecx+0x08], edx
    CallAt(c, R32(0x922B24u), 0x001DFD32);  // 001DFD2C call [0x00922B24]
    Push(c, 0x3DCCCCCDu);  // 001DFD32 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x001DFD3C);  // 001DFD37 call 0x0011E4F0
    c.eax = R32(c.esp + 0x60u);  // 001DFD3C mov eax, [esp+0x60]
    c.esp = c.esp + 0x14u;  // 001DFD40 add esp, 0x14
    ua = c.eax; ub = c.edi;
    W8(c.esp + 0x248u, uint8_t(0x8u));  // 001DFD45 mov byte ptr [esp+0x248], 0x08
    if (ua == ub) goto loc_001DFAE0;  // 001DFD4D jz 0x001DFAE0
    Push(c, c.eax);  // 001DFD53 push eax
    CallAt(c, 0x002F5E10, 0x001DFD59);  // 001DFD54 call 0x002F5E10
    goto loc_001DFAD7;  // 001DFD59 jmp 0x001DFAD7
loc_001DFD5E:
    c.ecx = c.esp + 0x1B8u;  // 001DFD5E lea ecx, [esp+0x1B8]
    Push(c, 0x825FECu);  // 001DFD65 push 0x825FEC
    Push(c, c.ecx);  // 001DFD6A push ecx
    CallAt(c, 0x0011D890, 0x001DFD70);  // 001DFD6B call 0x0011D890
    c.edx = R32(c.eax);  // 001DFD70 mov edx, [eax]
    c.eax = R32(c.esp + 0x258u);  // 001DFD72 mov eax, [esp+0x258]
    Push(c, c.edx);  // 001DFD79 push edx
    Push(c, c.eax);  // 001DFD7A push eax
    CallAt(c, R32(0x9221A4u), 0x001DFD81);  // 001DFD7B call [0x009221A4]
    c.ecx = c.esp + 0x5Bu;  // 001DFD81 lea ecx, [esp+0x5B]
    Push(c, c.ecx);  // 001DFD85 push ecx
    CallAt(c, 0x0018BAB0, 0x001DFD8B);  // 001DFD86 call 0x0018BAB0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 001DFD8B mov cl, byte ptr [eax]
    c.esp = c.esp + 0x14u;  // 001DFD8D add esp, 0x14
    if ((c.ecx & 0xFF) == 0) goto loc_001DF4C4;  // 001DFD92 jz 0x001DF4C4
    c.edx = R32(c.esp + 0x10u);  // 001DFD98 mov edx, [esp+0x10]
    c.ebx = R32(c.esp + 0x38u);  // 001DFD9C mov ebx, [esp+0x38]
    c.edi = R32(c.esp + 0x250u);  // 001DFDA0 mov edi, [esp+0x250]
    W32(c.esp + 0x18u, c.edx);  // 001DFDA7 mov [esp+0x18], edx
    goto loc_001DFDB0;  // 001DFDAB jmp 0x001DFDB0
loc_001DFDB0:
    c.eax = c.esp + 0x204u;  // 001DFDB0 lea eax, [esp+0x204]
    Push(c, c.ebx);  // 001DFDB7 push ebx
    Push(c, c.eax);  // 001DFDB8 push eax
    CallAt(c, R32(0x922B20u), 0x001DFDBF);  // 001DFDB9 call [0x00922B20]
    c.ecx = R32(c.eax);  // 001DFDBF mov ecx, [eax]
    W32(c.esp + 0x28u, c.ecx);  // 001DFDC1 mov [esp+0x28], ecx
    c.edx = R32(c.eax + 0x4u);  // 001DFDC5 mov edx, [eax+0x04]
    W32(c.esp + 0x2Cu, c.edx);  // 001DFDC8 mov [esp+0x2C], edx
    c.eax = R32(c.eax + 0x8u);  // 001DFDCC mov eax, [eax+0x08]
    Push(c, c.edi);  // 001DFDCF push edi
    W32(c.esp + 0x34u, c.eax);  // 001DFDD0 mov [esp+0x34], eax
    CallAt(c, 0x0011DB20, 0x001DFDD9);  // 001DFDD4 call 0x0011DB20
    c.esi = c.eax;  // 001DFDD9 mov esi, eax
    c.esp = c.esp + 0xCu;  // 001DFDDB add esp, 0x0C
    if (c.esi == 0) {  // 001DFDE0 jnz 0x001DFDE7
        c.esi = 0x922E94u;  // 001DFDE2 mov esi, 0x922E94
    }
    Push(c, 0x99CB8902u);  // 001DFDE7 push 0x99CB8902
    c.ecx = c.esi;  // 001DFDEC mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001DFDF3);  // 001DFDEE call 0x0011DB70
    if (c.eax == 0) {  // 001DFDF5 jnz 0x001DFE09
        c.eax = R32(0x922EC0u);  // 001DFDF7 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 001DFDFC push eax
        Push(c, 0x99CB8902u);  // 001DFDFD push 0x99CB8902
        c.ecx = c.esi;  // 001DFE02 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x001DFE09);  // 001DFE04 call 0x0011EA10
    }
    c.esi = R32(c.eax);  // 001DFE09 mov esi, [eax]
    if (c.esi >= R32(c.esp + 0x34u)) {  // 001DFE0F jb 0x001DFE22
        c.edx = c.esi + 0x4u;  // 001DFE11 lea edx, [esi+0x04]
        Push(c, c.edx);  // 001DFE14 push edx
        c.eax = c.esi + 0x1u;  // 001DFE15 lea eax, [esi+0x01]
        Push(c, c.eax);  // 001DFE18 push eax
        c.ecx = c.esp + 0x34u;  // 001DFE19 lea ecx, [esp+0x34]
        CallAt(c, 0x00015A90, 0x001DFE22);  // 001DFE1D call 0x00015A90
    }
    c.ecx = R32(c.esp + 0x2Cu);  // 001DFE22 mov ecx, [esp+0x2C]
    c.edx = R32(c.ecx + c.esi * 4);  // 001DFE26 mov edx, [ecx+esi*4]
    c.esi = c.ecx + c.esi * 4;  // 001DFE29 lea esi, [ecx+esi*4]
    Push(c, c.edx);  // 001DFE2C push edx
    c.eax = c.esp + 0x220u;  // 001DFE2D lea eax, [esp+0x220]
    Push(c, c.eax);  // 001DFE34 push eax
    CallAt(c, R32(0x922B20u), 0x001DFE3B);  // 001DFE35 call [0x00922B20]
    c.ecx = R32(c.eax);  // 001DFE3B mov ecx, [eax]
    W32(c.esp + 0x1C4u, c.ecx);  // 001DFE3D mov [esp+0x1C4], ecx
    c.edx = R32(c.eax + 0x4u);  // 001DFE44 mov edx, [eax+0x04]
    W32(c.esp + 0x1C8u, c.edx);  // 001DFE47 mov [esp+0x1C8], edx
    c.eax = R32(c.eax + 0x8u);  // 001DFE4E mov eax, [eax+0x08]
    c.ecx = c.esp + 0x1C4u;  // 001DFE51 lea ecx, [esp+0x1C4]
    Push(c, c.ecx);  // 001DFE58 push ecx
    c.edx = c.esp + 0x2Cu;  // 001DFE59 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 001DFE5D push edx
    W32(c.esp + 0x1D4u, c.eax);  // 001DFE5E mov [esp+0x1D4], eax
    CallAt(c, R32(0x922268u), 0x001DFE6B);  // 001DFE65 call [0x00922268]
    x87_push(c, double(F(c.esp + 0x28u)));  // 001DFE6B fld [esp+0x28]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 001DFE6F fxch st1
    c.esp = c.esp + 0x10u;  // 001DFE71 add esp, 0x10
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 001DFE74 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 001DFE76 fstp st0
    if (da > db) {  // 001DFE78 jbe 0x001DFE81
        c.eax = 0x1u;  // 001DFE7A mov eax, 0x01
        goto loc_001DFE83;  // 001DFE7F jmp 0x001DFE83
    }
    c.eax = 0u;  // 001DFE81 xor eax, eax
loc_001DFE83:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 001DFE83 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 001DFE8E lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 001DFE92 jnp 0x001E0021
        Push(c, c.edi);  // 001DFE98 push edi
        CallAt(c, 0x0011DB20, 0x001DFE9E);  // 001DFE99 call 0x0011DB20
        c.esi = c.eax;  // 001DFE9E mov esi, eax
        c.esp = c.esp + 0x4u;  // 001DFEA0 add esp, 0x04
        if (c.esi == 0) {  // 001DFEA5 jnz 0x001DFEAC
            c.esi = 0x922E94u;  // 001DFEA7 mov esi, 0x922E94
        }
        Push(c, 0x99CB8902u);  // 001DFEAC push 0x99CB8902
        c.ecx = c.esi;  // 001DFEB1 mov ecx, esi
        CallAt(c, 0x0011DB70, 0x001DFEB8);  // 001DFEB3 call 0x0011DB70
        if (c.eax == 0) {  // 001DFEBA jnz 0x001DFECE
            c.eax = R32(0x922EC0u);  // 001DFEBC mov eax, [0x00922EC0]
            Push(c, c.eax);  // 001DFEC1 push eax
            Push(c, 0x99CB8902u);  // 001DFEC2 push 0x99CB8902
            c.ecx = c.esi;  // 001DFEC7 mov ecx, esi
            CallAt(c, 0x0011EA10, 0x001DFECE);  // 001DFEC9 call 0x0011EA10
        }
        c.esi = R32(c.eax);  // 001DFECE mov esi, [eax]
        if (c.esi >= R32(c.esp + 0x34u)) {  // 001DFED4 jb 0x001DFEE7
            c.ecx = c.esi + 0x4u;  // 001DFED6 lea ecx, [esi+0x04]
            Push(c, c.ecx);  // 001DFED9 push ecx
            c.edx = c.esi + 0x1u;  // 001DFEDA lea edx, [esi+0x01]
            Push(c, c.edx);  // 001DFEDD push edx
            c.ecx = c.esp + 0x34u;  // 001DFEDE lea ecx, [esp+0x34]
            CallAt(c, 0x00015A90, 0x001DFEE7);  // 001DFEE2 call 0x00015A90
        }
        c.eax = R32(c.esp + 0x2Cu);  // 001DFEE7 mov eax, [esp+0x2C]
        c.ecx = R32(c.eax + c.esi * 4);  // 001DFEEB mov ecx, [eax+esi*4]
        c.eax = c.eax + c.esi * 4;  // 001DFEEE lea eax, [eax+esi*4]
        Push(c, c.ecx);  // 001DFEF1 push ecx
        c.edx = c.esp + 0x1E4u;  // 001DFEF2 lea edx, [esp+0x1E4]
        Push(c, c.edx);  // 001DFEF9 push edx
        CallAt(c, R32(0x922B20u), 0x001DFF00);  // 001DFEFA call [0x00922B20]
        c.ecx = R32(c.eax);  // 001DFF00 mov ecx, [eax]
        c.edx = R32(c.eax + 0x4u);  // 001DFF02 mov edx, [eax+0x04]
        c.eax = R32(c.eax + 0x8u);  // 001DFF05 mov eax, [eax+0x08]
        W32(c.esp + 0x110u, c.ecx);  // 001DFF08 mov [esp+0x110], ecx
        LoadSS(c, 0, R32(c.esp + 0x110u));  // 001DFF0F movss xmm0, dword ptr [esp+0x110]
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x28u);  // 001DFF18 subss xmm0, [esp+0x28]
        W32(c.esp + 0x124u, c.xmm[0].u[0]);  // 001DFF1E movss [esp+0x124], xmm0
        W32(c.esp + 0x114u, c.edx);  // 001DFF27 mov [esp+0x114], edx
        LoadSS(c, 0, R32(c.esp + 0x114u));  // 001DFF2E movss xmm0, dword ptr [esp+0x114]
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x2Cu);  // 001DFF37 subss xmm0, [esp+0x2C]
        W32(c.esp + 0x128u, c.xmm[0].u[0]);  // 001DFF3D movss [esp+0x128], xmm0
        W32(c.esp + 0x118u, c.eax);  // 001DFF46 mov [esp+0x118], eax
        LoadSS(c, 0, R32(c.esp + 0x118u));  // 001DFF4D movss xmm0, dword ptr [esp+0x118]
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x30u);  // 001DFF56 subss xmm0, [esp+0x30]
        c.ecx = c.esp + 0x124u;  // 001DFF5C lea ecx, [esp+0x124]
        Push(c, c.ecx);  // 001DFF63 push ecx
        c.edx = c.esp + 0xACu;  // 001DFF64 lea edx, [esp+0xAC]
        W32(c.esp + 0x130u, c.xmm[0].u[0]);  // 001DFF6B movss [esp+0x130], xmm0
        LoadSS(c, 0, R32(0x922EB8u));  // 001DFF74 movss xmm0, dword ptr [0x00922EB8]
        Push(c, c.edx);  // 001DFF7C push edx
        W32(c.esp + 0xB0u, c.xmm[0].u[0]);  // 001DFF7D movss [esp+0xB0], xmm0
        W32(c.esp + 0xB4u, c.xmm[0].u[0]);  // 001DFF86 movss [esp+0xB4], xmm0
        W32(c.esp + 0xB8u, c.xmm[0].u[0]);  // 001DFF8F movss [esp+0xB8], xmm0
        CallAt(c, R32(0x922280u), 0x001DFF9E);  // 001DFF98 call [0x00922280]
        c.eax = R32(c.esp + 0xB0u);  // 001DFF9E mov eax, [esp+0xB0]
        c.ecx = R32(c.esp + 0xB4u);  // 001DFFA5 mov ecx, [esp+0xB4]
        LoadSS(c, 0, R32(c.esp + 0x30u));  // 001DFFAC movss xmm0, dword ptr [esp+0x30]
        c.edx = R32(c.esp + 0xB8u);  // 001DFFB2 mov edx, [esp+0xB8]
        W32(c.esp + 0x80u, c.eax);  // 001DFFB9 mov [esp+0x80], eax
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x80u));  // 001DFFC0 addss xmm0, [esp+0x80]
        W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 001DFFC9 movss [esp+0x4C], xmm0
        c.eax = R32(c.esp + 0x4Cu);  // 001DFFCF mov eax, [esp+0x4C]
        W32(c.esp + 0x84u, c.ecx);  // 001DFFD3 mov [esp+0x84], ecx
        LoadSS(c, 0, R32(c.esp + 0x84u));  // 001DFFDA movss xmm0, dword ptr [esp+0x84]
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x34u));  // 001DFFE3 addss xmm0, [esp+0x34]
        W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 001DFFE9 movss [esp+0x50], xmm0
        c.ecx = R32(c.esp + 0x50u);  // 001DFFEF mov ecx, [esp+0x50]
        W32(c.esp + 0x88u, c.edx);  // 001DFFF3 mov [esp+0x88], edx
        LoadSS(c, 0, R32(c.esp + 0x88u));  // 001DFFFA movss xmm0, dword ptr [esp+0x88]
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x38u));  // 001E0003 addss xmm0, [esp+0x38]
        W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 001E0009 movss [esp+0x54], xmm0
        c.edx = R32(c.esp + 0x54u);  // 001E000F mov edx, [esp+0x54]
        W32(c.esp + 0x30u, c.eax);  // 001E0013 mov [esp+0x30], eax
        W32(c.esp + 0x34u, c.ecx);  // 001E0017 mov [esp+0x34], ecx
        W32(c.esp + 0x38u, c.edx);  // 001E001B mov [esp+0x38], edx
        goto loc_001E003D;  // 001E001F jmp 0x001E003D
    }
    c.eax = c.esp + 0xC0u;  // 001E0021 lea eax, [esp+0xC0]
    Push(c, 0x825FECu);  // 001E0028 push 0x825FEC
    Push(c, c.eax);  // 001E002D push eax
    CallAt(c, 0x0011D890, 0x001E0033);  // 001E002E call 0x0011D890
    c.ecx = R32(c.eax);  // 001E0033 mov ecx, [eax]
    Push(c, c.ecx);  // 001E0035 push ecx
    Push(c, c.edi);  // 001E0036 push edi
    CallAt(c, R32(0x9221A4u), 0x001E003D);  // 001E0037 call [0x009221A4]
loc_001E003D:
    c.eax = R32(c.esp + 0x30u);  // 001E003D mov eax, [esp+0x30]
    c.ecx = R32(c.esp + 0x34u);  // 001E0041 mov ecx, [esp+0x34]
    c.esp = c.esp + 0x10u;  // 001E0045 add esp, 0x10
    c.esp = c.esp - 0xCu;  // 001E0048 sub esp, 0x0C
    c.edx = c.esp;  // 001E004B mov edx, esp
    W32(c.edx, c.eax);  // 001E004D mov [edx], eax
    c.eax = R32(c.esp + 0x34u);  // 001E004F mov eax, [esp+0x34]
    W32(c.edx + 0x4u, c.ecx);  // 001E0053 mov [edx+0x04], ecx
    Push(c, c.ebx);  // 001E0056 push ebx
    W32(c.edx + 0x8u, c.eax);  // 001E0057 mov [edx+0x08], eax
    CallAt(c, R32(0x922B24u), 0x001E0060);  // 001E005A call [0x00922B24]
    Push(c, 0x3DCCCCCDu);  // 001E0060 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x001E006A);  // 001E0065 call 0x0011E4F0
    c.ecx = c.esp + 0x5Fu;  // 001E006A lea ecx, [esp+0x5F]
    Push(c, c.ecx);  // 001E006E push ecx
    CallAt(c, 0x0018BAB0, 0x001E0074);  // 001E006F call 0x0018BAB0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 001E0074 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x18u;  // 001E0076 add esp, 0x18
    if ((c.ecx & 0xFF) != 0) goto loc_001DFDB0;  // 001E007B jnz 0x001DFDB0
    goto loc_001DF4C4;  // 001E0081 jmp 0x001DF4C4
loc_001E0086:
    c.ebp = R32(c.esp + 0x250u);  // 001E0086 mov ebp, [esp+0x250]
    // 001E008D lea ecx, [ecx] (filler)
loc_001E0090:
    Push(c, c.edi);  // 001E0090 push edi
    CallAt(c, 0x0011DB20, 0x001E0096);  // 001E0091 call 0x0011DB20
    c.esi = c.eax;  // 001E0096 mov esi, eax
    c.esp = c.esp + 0x4u;  // 001E0098 add esp, 0x04
    if (c.esi == c.ebx) {  // 001E009D jnz 0x001E00A4
        c.esi = 0x922E94u;  // 001E009F mov esi, 0x922E94
    }
    Push(c, 0x1B227u);  // 001E00A4 push 0x1B227
    c.ecx = c.esi;  // 001E00A9 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001E00B0);  // 001E00AB call 0x0011DB70
    if (c.eax != c.ebx) goto loc_001E0105;  // 001E00B2 jnz 0x001E0105
    LoadSS(c, 0, R32(0x922EB8u));  // 001E00B4 movss xmm0, dword ptr [0x00922EB8]
    Push(c, 0x4u);  // 001E00BC push 0x04
    Push(c, 0xCu);  // 001E00BE push 0x0C
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 001E00C0 movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 001E00C6 movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 001E00CC movss [esp+0x4C], xmm0
    CallAt(c, 0x002FB3D0, 0x001E00D7);  // 001E00D2 call 0x002FB3D0
    c.esp = c.esp + 0x8u;  // 001E00D7 add esp, 0x08
    if (c.eax != c.ebx) {  // 001E00DC jz 0x001E00F6
        c.ecx = R32(c.esp + 0x3Cu);  // 001E00DE mov ecx, [esp+0x3C]
        c.edx = c.eax;  // 001E00E2 mov edx, eax
        W32(c.edx, c.ecx);  // 001E00E4 mov [edx], ecx
        c.ecx = R32(c.esp + 0x40u);  // 001E00E6 mov ecx, [esp+0x40]
        W32(c.edx + 0x4u, c.ecx);  // 001E00EA mov [edx+0x04], ecx
        c.ecx = R32(c.esp + 0x44u);  // 001E00ED mov ecx, [esp+0x44]
        W32(c.edx + 0x8u, c.ecx);  // 001E00F1 mov [edx+0x08], ecx
        goto loc_001E00F8;  // 001E00F4 jmp 0x001E00F8
    }
    c.eax = 0u;  // 001E00F6 xor eax, eax
loc_001E00F8:
    Push(c, c.eax);  // 001E00F8 push eax
    Push(c, 0x1B227u);  // 001E00F9 push 0x1B227
    c.ecx = c.esi;  // 001E00FE mov ecx, esi
    CallAt(c, 0x0011EA10, 0x001E0105);  // 001E0100 call 0x0011EA10
loc_001E0105:
    c.eax = R32(c.eax);  // 001E0105 mov eax, [eax]
    Push(c, c.eax);  // 001E0107 push eax
    Push(c, c.ebp);  // 001E0108 push ebp
    CallAt(c, R32(0x922684u), 0x001E010F);  // 001E0109 call [0x00922684]
    c.edx = R32(0x922EF8u);  // 001E010F mov edx, [0x00922EF8]
    c.eax = R32(c.edx + 0x14Cu);  // 001E0115 mov eax, [edx+0x14C]
    c.ecx = c.eax;  // 001E011B mov ecx, eax
    Push(c, c.ecx);  // 001E011D push ecx
    Push(c, c.ebp);  // 001E011E push ebp
    W32(c.esp + 0x28u, c.eax);  // 001E011F mov [esp+0x28], eax
    CallAt(c, R32(0x922DF4u), 0x001E0129);  // 001E0123 call [0x00922DF4]
    c.esp = c.esp + 0x10u;  // 001E0129 add esp, 0x10
    Push(c, 0x83AD18u);  // 001E012C push 0x83AD18
    Push(c, c.ecx);  // 001E0131 push ecx
    c.eax = c.esp;  // 001E0132 mov eax, esp
    W32(c.esp + 0xC8u, c.esp);  // 001E0134 mov [esp+0xC8], esp
    W32(c.eax, c.ebp);  // 001E013B mov [eax], ebp
    CallAt(c, 0x0011E750, 0x001E0142);  // 001E013D call 0x0011E750
    Push(c, c.edi);  // 001E0142 push edi
    Push(c, c.ebp);  // 001E0143 push ebp
    CallAt(c, R32(0x92272Cu), 0x001E014A);  // 001E0144 call [0x0092272C]
    c.edx = R32(0x922EF8u);  // 001E014A mov edx, [0x00922EF8]
    c.eax = R32(c.edx + 0x190u);  // 001E0150 mov eax, [edx+0x190]
    Push(c, c.eax);  // 001E0156 push eax
    CallAt(c, R32(0x922214u), 0x001E015D);  // 001E0157 call [0x00922214]
    c.esp = c.esp + 0x14u;  // 001E015D add esp, 0x14
    if (c.eax != 0) goto loc_001E0270;  // 001E0162 jnz 0x001E0270
loc_001E0168:
    Push(c, c.edi);  // 001E0168 push edi
    CallAt(c, 0x0011DB20, 0x001E016E);  // 001E0169 call 0x0011DB20
    c.esi = c.eax;  // 001E016E mov esi, eax
    c.esp = c.esp + 0x4u;  // 001E0170 add esp, 0x04
    if (c.esi == c.ebx) {  // 001E0175 jnz 0x001E017C
        c.esi = 0x922E94u;  // 001E0177 mov esi, 0x922E94
    }
    Push(c, 0x19A3D654u);  // 001E017C push 0x19A3D654
    c.ecx = c.esi;  // 001E0181 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001E0188);  // 001E0183 call 0x0011DB70
    if (c.eax == c.ebx) {  // 001E018A jnz 0x001E01AD
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 001E018C mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x100u, uint8_t((c.ecx & 0xFF)));  // 001E0192 mov byte ptr [esp+0x100], cl
        c.edx = R32(c.esp + 0x100u);  // 001E0199 mov edx, [esp+0x100]
        Push(c, c.edx);  // 001E01A0 push edx
        Push(c, 0x19A3D654u);  // 001E01A1 push 0x19A3D654
        c.ecx = c.esi;  // 001E01A6 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x001E01AD);  // 001E01A8 call 0x0011EA10
    }
    if (uint32_t(R8(c.eax)) == 0x0u) {  // 001E01B0 jnz 0x001E0248
        c.eax = R32(0x9236DCu);  // 001E01B6 mov eax, [0x009236DC]
        Push(c, c.eax);  // 001E01BB push eax
        Push(c, c.edi);  // 001E01BC push edi
        CallAt(c, R32(0x922590u), 0x001E01C3);  // 001E01BD call [0x00922590]
        Push(c, c.edi);  // 001E01C3 push edi
        CallAt(c, 0x0011DB20, 0x001E01C9);  // 001E01C4 call 0x0011DB20
        c.esi = c.eax;  // 001E01C9 mov esi, eax
        c.esp = c.esp + 0xCu;  // 001E01CB add esp, 0x0C
        if (c.esi == c.ebx) {  // 001E01D0 jnz 0x001E01D7
            c.esi = 0x922E94u;  // 001E01D2 mov esi, 0x922E94
        }
        Push(c, 0x19A3D654u);  // 001E01D7 push 0x19A3D654
        c.ecx = c.esi;  // 001E01DC mov ecx, esi
        CallAt(c, 0x0011DB70, 0x001E01E3);  // 001E01DE call 0x0011DB70
        if (c.eax == c.ebx) {  // 001E01E5 jnz 0x001E0208
            SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 001E01E7 mov cl, byte ptr [0x00922ED0]
            W8(c.esp + 0xE0u, uint8_t((c.ecx & 0xFF)));  // 001E01ED mov byte ptr [esp+0xE0], cl
            c.edx = R32(c.esp + 0xE0u);  // 001E01F4 mov edx, [esp+0xE0]
            Push(c, c.edx);  // 001E01FB push edx
            Push(c, 0x19A3D654u);  // 001E01FC push 0x19A3D654
            c.ecx = c.esi;  // 001E0201 mov ecx, esi
            CallAt(c, 0x0011EA10, 0x001E0208);  // 001E0203 call 0x0011EA10
        }
        W8(c.eax, uint8_t(0x1u));  // 001E0208 mov byte ptr [eax], 0x01
        c.eax = R32(c.esp + 0x1Cu);  // 001E020B mov eax, [esp+0x1C]
        Push(c, c.eax);  // 001E020F push eax
        CallAt(c, 0x0011DB20, 0x001E0215);  // 001E0210 call 0x0011DB20
        c.esi = c.eax;  // 001E0215 mov esi, eax
        c.esp = c.esp + 0x4u;  // 001E0217 add esp, 0x04
        if (c.esi == c.ebx) {  // 001E021C jnz 0x001E0223
            c.esi = 0x922E94u;  // 001E021E mov esi, 0x922E94
        }
        Push(c, 0xC51219A9u);  // 001E0223 push 0xC51219A9
        c.ecx = c.esi;  // 001E0228 mov ecx, esi
        CallAt(c, 0x0011DB70, 0x001E022F);  // 001E022A call 0x0011DB70
        if (c.eax == c.ebx) {  // 001E0231 jnz 0x001E0240
            Push(c, c.ebx);  // 001E0233 push ebx
            Push(c, 0xC51219A9u);  // 001E0234 push 0xC51219A9
            c.ecx = c.esi;  // 001E0239 mov ecx, esi
            CallAt(c, 0x0011EA10, 0x001E0240);  // 001E023B call 0x0011EA10
        }
        c.ecx = R32(0x9236DCu);  // 001E0240 mov ecx, [0x009236DC]
        W32(c.eax, c.ecx);  // 001E0246 mov [eax], ecx
    }
    Push(c, 0x3E4CCCCDu);  // 001E0248 push 0x3E4CCCCD
    CallAt(c, 0x0011E4F0, 0x001E0252);  // 001E024D call 0x0011E4F0
    c.edx = R32(0x922EF8u);  // 001E0252 mov edx, [0x00922EF8]
    c.eax = R32(c.edx + 0x190u);  // 001E0258 mov eax, [edx+0x190]
    Push(c, c.eax);  // 001E025E push eax
    CallAt(c, R32(0x922214u), 0x001E0265);  // 001E025F call [0x00922214]
    c.esp = c.esp + 0x8u;  // 001E0265 add esp, 0x08
    if (c.eax == 0) goto loc_001E0168;  // 001E026A jz 0x001E0168
loc_001E0270:
    Push(c, 0x6C271E5Au);  // 001E0270 push 0x6C271E5A
    Push(c, c.edi);  // 001E0275 push edi
    CallAt(c, R32(0x922584u), 0x001E027C);  // 001E0276 call [0x00922584]
    Push(c, c.edi);  // 001E027C push edi
    CallAt(c, 0x0011DB20, 0x001E0282);  // 001E027D call 0x0011DB20
    c.esi = c.eax;  // 001E0282 mov esi, eax
    c.esp = c.esp + 0xCu;  // 001E0284 add esp, 0x0C
    if (c.esi == c.ebx) {  // 001E0289 jnz 0x001E0290
        c.esi = 0x922E94u;  // 001E028B mov esi, 0x922E94
    }
    Push(c, 0x1B227u);  // 001E0290 push 0x1B227
    c.ecx = c.esi;  // 001E0295 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001E029C);  // 001E0297 call 0x0011DB70
    if (c.eax != c.ebx) goto loc_001E02F4;  // 001E029E jnz 0x001E02F4
    LoadSS(c, 0, R32(0x922EB8u));  // 001E02A0 movss xmm0, dword ptr [0x00922EB8]
    Push(c, 0x4u);  // 001E02A8 push 0x04
    Push(c, 0xCu);  // 001E02AA push 0x0C
    W32(c.esp + 0x78u, c.xmm[0].u[0]);  // 001E02AC movss [esp+0x78], xmm0
    W32(c.esp + 0x7Cu, c.xmm[0].u[0]);  // 001E02B2 movss [esp+0x7C], xmm0
    W32(c.esp + 0x80u, c.xmm[0].u[0]);  // 001E02B8 movss [esp+0x80], xmm0
    CallAt(c, 0x002FB3D0, 0x001E02C6);  // 001E02C1 call 0x002FB3D0
    c.esp = c.esp + 0x8u;  // 001E02C6 add esp, 0x08
    if (c.eax != c.ebx) {  // 001E02CB jz 0x001E02E5
        c.edx = R32(c.esp + 0x70u);  // 001E02CD mov edx, [esp+0x70]
        c.ecx = c.eax;  // 001E02D1 mov ecx, eax
        W32(c.ecx, c.edx);  // 001E02D3 mov [ecx], edx
        c.edx = R32(c.esp + 0x74u);  // 001E02D5 mov edx, [esp+0x74]
        W32(c.ecx + 0x4u, c.edx);  // 001E02D9 mov [ecx+0x04], edx
        c.edx = R32(c.esp + 0x78u);  // 001E02DC mov edx, [esp+0x78]
        W32(c.ecx + 0x8u, c.edx);  // 001E02E0 mov [ecx+0x08], edx
        goto loc_001E02E7;  // 001E02E3 jmp 0x001E02E7
    }
    c.eax = 0u;  // 001E02E5 xor eax, eax
loc_001E02E7:
    Push(c, c.eax);  // 001E02E7 push eax
    Push(c, 0x1B227u);  // 001E02E8 push 0x1B227
    c.ecx = c.esi;  // 001E02ED mov ecx, esi
    CallAt(c, 0x0011EA10, 0x001E02F4);  // 001E02EF call 0x0011EA10
loc_001E02F4:
    c.eax = R32(c.eax);  // 001E02F4 mov eax, [eax]
    Push(c, c.eax);  // 001E02F6 push eax
    Push(c, c.ebp);  // 001E02F7 push ebp
    CallAt(c, R32(0x922684u), 0x001E02FE);  // 001E02F8 call [0x00922684]
    c.eax = R32(0x922EF8u);  // 001E02FE mov eax, [0x00922EF8]
    c.ecx = R32(c.eax + 0x14Cu);  // 001E0303 mov ecx, [eax+0x14C]
    c.edx = c.ecx;  // 001E0309 mov edx, ecx
    Push(c, c.edx);  // 001E030B push edx
    Push(c, c.ebp);  // 001E030C push ebp
    W32(c.esp + 0xC8u, c.ecx);  // 001E030D mov [esp+0xC8], ecx
    CallAt(c, R32(0x922DF4u), 0x001E031A);  // 001E0314 call [0x00922DF4]
    c.esp = c.esp + 0x10u;  // 001E031A add esp, 0x10
    Push(c, 0x83AD18u);  // 001E031D push 0x83AD18
    Push(c, c.ecx);  // 001E0322 push ecx
    c.eax = c.esp;  // 001E0323 mov eax, esp
    W32(c.esp + 0xC8u, c.esp);  // 001E0325 mov [esp+0xC8], esp
    W32(c.eax, c.ebp);  // 001E032C mov [eax], ebp
    CallAt(c, 0x0011E750, 0x001E0333);  // 001E032E call 0x0011E750
    Push(c, c.edi);  // 001E0333 push edi
    Push(c, c.ebp);  // 001E0334 push ebp
    CallAt(c, R32(0x92272Cu), 0x001E033B);  // 001E0335 call [0x0092272C]
    c.eax = c.esp + 0x1C8u;  // 001E033B lea eax, [esp+0x1C8]
    Push(c, 0x825FE0u);  // 001E0342 push 0x825FE0
    Push(c, c.eax);  // 001E0347 push eax
    CallAt(c, 0x0011D890, 0x001E034D);  // 001E0348 call 0x0011D890
    c.eax = R32(c.eax);  // 001E034D mov eax, [eax]
    Push(c, c.eax);  // 001E034F push eax
    Push(c, c.edi);  // 001E0350 push edi
    CallAt(c, R32(0x9221A4u), 0x001E0357);  // 001E0351 call [0x009221A4]
    CallAt(c, R32(0x9223C4u), 0x001E035D);  // 001E0357 call [0x009223C4]
    c.eax = c.eax + 0x5DCu;  // 001E035D add eax, 0x5DC
    Push(c, 0x457A0000u);  // 001E0362 push 0x457A0000
    W32(c.esp + 0x84u, c.eax);  // 001E0367 mov [esp+0x84], eax
    CallAt(c, R32(0x922230u), 0x001E0374);  // 001E036E call [0x00922230]
    { uint32_t ea = (uint32_t)(c.esp + 0x84u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 001E0374 fild [esp+0x84]
    c.esp = c.esp + 0x24u;  // 001E037B add esp, 0x24
    { double s = ST(c, 1); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s)); }  // 001E037E fadd st0, st1
    FstpF(c, c.esp + 0x104u);  // 001E0380 fstp [esp+0x104]
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 001E0387 fstp st0
    // 001E0389 lea esp, [esp] (filler)
loc_001E0390:
    CallAt(c, R32(0x9223C4u), 0x001E0396);  // 001E0390 call [0x009223C4]
    LoadSS(c, 1, R32(c.esp + 0x104u));  // 001E0396 movss xmm1, dword ptr [esp+0x104]
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 001E039F cvtsi2ss xmm0, eax
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 001E03A6 jbe 0x001E03AF
        c.eax = 0x1u;  // 001E03A8 mov eax, 0x01
        goto loc_001E03B1;  // 001E03AD jmp 0x001E03B1
    }
    c.eax = 0u;  // 001E03AF xor eax, eax
loc_001E03B1:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 001E03B1 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 001E03BC lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_001E0603;  // 001E03C0 jnp 0x001E0603
    c.ecx = R32(0x922EF8u);  // 001E03C6 mov ecx, [0x00922EF8]
    c.edx = R32(c.ecx + 0x190u);  // 001E03CC mov edx, [ecx+0x190]
    Push(c, c.edx);  // 001E03D2 push edx
    CallAt(c, R32(0x922214u), 0x001E03D9);  // 001E03D3 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 001E03D9 add esp, 0x04
    if (c.eax == 0) goto loc_001E0603;  // 001E03DE jz 0x001E0603
    W32(c.esp + 0x4Cu, c.ebx);  // 001E03E4 mov [esp+0x4C], ebx
    W32(c.esp + 0x50u, c.ebx);  // 001E03E8 mov [esp+0x50], ebx
    W32(c.esp + 0x54u, c.ebx);  // 001E03EC mov [esp+0x54], ebx
    c.ecx = R32(0x922EF8u);  // 001E03F0 mov ecx, [0x00922EF8]
    c.eax = c.esp + 0x118u;  // 001E03F6 lea eax, [esp+0x118]
    Push(c, c.eax);  // 001E03FD push eax
    c.ecx = c.ecx + 0x190u;  // 001E03FE add ecx, 0x190
    W8(c.esp + 0x24Cu, uint8_t(0xDu));  // 001E0404 mov byte ptr [esp+0x24C], 0x0D
    CallAt(c, 0x00119E50, 0x001E0411);  // 001E040C call 0x00119E50
    Push(c, c.ebx);  // 001E0411 push ebx
    c.edx = c.esp + 0x50u;  // 001E0412 lea edx, [esp+0x50]
    Push(c, c.edx);  // 001E0416 push edx
    c.ecx = 0xD786B4Cu;  // 001E0417 mov ecx, 0xD786B4C
    Push(c, c.ecx);  // 001E041C push ecx
    Push(c, c.eax);  // 001E041D push eax
    W8(c.esp + 0x258u, uint8_t(0xEu));  // 001E041E mov byte ptr [esp+0x258], 0x0E
    CallAt(c, 0x0011F5D0, 0x001E042B);  // 001E0426 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 001E042B add esp, 0x10
    c.ecx = c.esp + 0x118u;  // 001E042E lea ecx, [esp+0x118]
    W8(c.esp + 0x248u, uint8_t(0xDu));  // 001E0435 mov byte ptr [esp+0x248], 0x0D
    CallAt(c, 0x0011D640, 0x001E0442);  // 001E043D call 0x0011D640
    c.eax = R32(c.esp + 0x54u);  // 001E0442 mov eax, [esp+0x54]
    Push(c, c.eax);  // 001E0446 push eax
    CallAt(c, R32(0x92222Cu), 0x001E044D);  // 001E0447 call [0x0092222C]
    c.esi = c.eax;  // 001E044D mov esi, eax
    c.eax = R32(c.esp + 0x58u);  // 001E044F mov eax, [esp+0x58]
    c.esp = c.esp + 0x4u;  // 001E0453 add esp, 0x04
    if (c.esi >= c.eax) {  // 001E0458 jb 0x001E046B
        c.edx = c.esi + 0x4u;  // 001E045A lea edx, [esi+0x04]
        Push(c, c.edx);  // 001E045D push edx
        c.eax = c.esi + 0x1u;  // 001E045E lea eax, [esi+0x01]
        Push(c, c.eax);  // 001E0461 push eax
        c.ecx = c.esp + 0x54u;  // 001E0462 lea ecx, [esp+0x54]
        CallAt(c, 0x00015A90, 0x001E046B);  // 001E0466 call 0x00015A90
    }
    c.ecx = R32(c.esp + 0x4Cu);  // 001E046B mov ecx, [esp+0x4C]
    c.eax = c.ecx + c.esi * 4;  // 001E046F lea eax, [ecx+esi*4]
    c.esi = R32(c.eax);  // 001E0472 mov esi, [eax]
    Push(c, 0x41F00000u);  // 001E0474 push 0x41F00000
    CallAt(c, R32(0x922230u), 0x001E047F);  // 001E0479 call [0x00922230]
    FstpF(c, c.esp + 0xC0u);  // 001E047F fstp [esp+0xC0]
    Push(c, 0x41F00000u);  // 001E0486 push 0x41F00000
    CallAt(c, R32(0x922230u), 0x001E0491);  // 001E048B call [0x00922230]
    FstpF(c, c.esp + 0x68u);  // 001E0491 fstp [esp+0x68]
    Push(c, 0x42200000u);  // 001E0495 push 0x42200000
    CallAt(c, R32(0x922230u), 0x001E04A0);  // 001E049A call [0x00922230]
    LoadSS(c, 1, R32(0x83EF10u));  // 001E04A0 movss xmm1, dword ptr [0x0083EF10]
    LoadSS(c, 0, R32(c.esp + 0x6Cu));  // 001E04A8 movss xmm0, dword ptr [esp+0x6C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 001E04AE subss xmm0, xmm1
    { uint32_t ea = (uint32_t)(0x83EB3Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Sub(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 001E04B2 fsub [0x0083EB3C]
    W32(c.esp + 0x128u, c.xmm[0].u[0]);  // 001E04B8 movss [esp+0x128], xmm0
    LoadSS(c, 0, R32(c.esp + 0xC8u));  // 001E04C1 movss xmm0, dword ptr [esp+0xC8]
    c.edx = c.esp + 0x1ECu;  // 001E04CA lea edx, [esp+0x1EC]
    FstpF(c, c.esp + 0xDCu);  // 001E04D1 fstp [esp+0xDC]
    Push(c, c.esi);  // 001E04D8 push esi
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 001E04D9 subss xmm0, xmm1
    Push(c, c.edx);  // 001E04DD push edx
    W32(c.esp + 0x134u, c.xmm[0].u[0]);  // 001E04DE movss [esp+0x134], xmm0
    CallAt(c, R32(0x922B20u), 0x001E04ED);  // 001E04E7 call [0x00922B20]
    c.ecx = R32(c.eax);  // 001E04ED mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 001E04EF mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 001E04F2 mov eax, [eax+0x08]
    c.esi = R32(c.esp + 0x4Cu);  // 001E04F5 mov esi, [esp+0x4C]
    W32(c.esp + 0x11Cu, c.ecx);  // 001E04F9 mov [esp+0x11C], ecx
    LoadSS(c, 2, R32(c.esp + 0x11Cu));  // 001E0500 movss xmm2, dword ptr [esp+0x11C]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(c.esp + 0x130u));  // 001E0509 addss xmm2, [esp+0x130]
    W32(c.esp + 0x120u, c.edx);  // 001E0512 mov [esp+0x120], edx
    LoadSS(c, 1, R32(c.esp + 0x120u));  // 001E0519 movss xmm1, dword ptr [esp+0x120]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.esp + 0x134u));  // 001E0522 addss xmm1, [esp+0x134]
    c.esp = c.esp + 0x8u;  // 001E052B add esp, 0x08
    W32(c.esp + 0x11Cu, c.eax);  // 001E052E mov [esp+0x11C], eax
    LoadSS(c, 0, R32(c.esp + 0x11Cu));  // 001E0535 movss xmm0, dword ptr [esp+0x11C]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0xDCu));  // 001E053E addss xmm0, [esp+0xDC]
    W32(c.esp + 0x100u, c.xmm[2].u[0]);  // 001E0547 movss [esp+0x100], xmm2
    c.edx = R32(c.esp + 0x100u);  // 001E0550 mov edx, [esp+0x100]
    c.ecx = c.esp;  // 001E0557 mov ecx, esp
    W32(c.ecx, c.edx);  // 001E0559 mov [ecx], edx
    W32(c.esp + 0x104u, c.xmm[1].u[0]);  // 001E055B movss [esp+0x104], xmm1
    c.eax = R32(c.esp + 0x104u);  // 001E0564 mov eax, [esp+0x104]
    W32(c.esp + 0x108u, c.xmm[0].u[0]);  // 001E056B movss [esp+0x108], xmm0
    c.edx = R32(c.esp + 0x108u);  // 001E0574 mov edx, [esp+0x108]
    W32(c.ecx + 0x4u, c.eax);  // 001E057B mov [ecx+0x04], eax
    Push(c, c.esi);  // 001E057E push esi
    W32(c.ecx + 0x8u, c.edx);  // 001E057F mov [ecx+0x08], edx
    CallAt(c, R32(0x922B24u), 0x001E0588);  // 001E0582 call [0x00922B24]
    Push(c, c.esi);  // 001E0588 push esi
    Push(c, c.edi);  // 001E0589 push edi
    CallAt(c, R32(0x922590u), 0x001E0590);  // 001E058A call [0x00922590]
    c.eax = R32(c.esp + 0x34u);  // 001E0590 mov eax, [esp+0x34]
    Push(c, c.eax);  // 001E0594 push eax
    CallAt(c, 0x0011DB20, 0x001E059A);  // 001E0595 call 0x0011DB20
    c.esi = c.eax;  // 001E059A mov esi, eax
    c.esp = c.esp + 0x1Cu;  // 001E059C add esp, 0x1C
    if (c.esi == c.ebx) {  // 001E05A1 jnz 0x001E05A8
        c.esi = 0x922E94u;  // 001E05A3 mov esi, 0x922E94
    }
    Push(c, 0xC51219A9u);  // 001E05A8 push 0xC51219A9
    c.ecx = c.esi;  // 001E05AD mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001E05B4);  // 001E05AF call 0x0011DB70
    if (c.eax == c.ebx) {  // 001E05B6 jnz 0x001E05C5
        Push(c, c.ebx);  // 001E05B8 push ebx
        Push(c, 0xC51219A9u);  // 001E05B9 push 0xC51219A9
        c.ecx = c.esi;  // 001E05BE mov ecx, esi
        CallAt(c, 0x0011EA10, 0x001E05C5);  // 001E05C0 call 0x0011EA10
    }
    c.ecx = R32(c.esp + 0x38u);  // 001E05C5 mov ecx, [esp+0x38]
    Push(c, 0x3F800000u);  // 001E05C9 push 0x3F800000
    W32(c.eax, c.ecx);  // 001E05CE mov [eax], ecx
    CallAt(c, R32(0x922230u), 0x001E05D6);  // 001E05D0 call [0x00922230]
    FstpF(c, c.esp);  // 001E05D6 fstp [esp]
    CallAt(c, 0x0011E4F0, 0x001E05DE);  // 001E05D9 call 0x0011E4F0
    c.eax = R32(c.esp + 0x50u);  // 001E05DE mov eax, [esp+0x50]
    c.esp = c.esp + 0x4u;  // 001E05E2 add esp, 0x04
    ua = c.eax; ub = c.ebx;
    W8(c.esp + 0x248u, uint8_t(0x8u));  // 001E05E7 mov byte ptr [esp+0x248], 0x08
    if (ua == ub) goto loc_001E0390;  // 001E05EF jz 0x001E0390
    Push(c, c.eax);  // 001E05F5 push eax
    CallAt(c, 0x002F5E10, 0x001E05FB);  // 001E05F6 call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 001E05FB add esp, 0x04
    goto loc_001E0390;  // 001E05FE jmp 0x001E0390
loc_001E0603:
    c.edx = c.esp + 0x14u;  // 001E0603 lea edx, [esp+0x14]
    Push(c, 0x825D0Cu);  // 001E0607 push 0x825D0C
    Push(c, c.edx);  // 001E060C push edx
    CallAt(c, 0x0011D890, 0x001E0612);  // 001E060D call 0x0011D890
    c.eax = R32(c.eax);  // 001E0612 mov eax, [eax]
    Push(c, c.eax);  // 001E0614 push eax
    Push(c, c.edi);  // 001E0615 push edi
    CallAt(c, R32(0x9221A4u), 0x001E061C);  // 001E0616 call [0x009221A4]
    Push(c, c.edi);  // 001E061C push edi
    CallAt(c, 0x0011DB20, 0x001E0622);  // 001E061D call 0x0011DB20
    c.esi = c.eax;  // 001E0622 mov esi, eax
    c.esp = c.esp + 0x14u;  // 001E0624 add esp, 0x14
    if (c.esi == c.ebx) {  // 001E0629 jnz 0x001E0630
        c.esi = 0x922E94u;  // 001E062B mov esi, 0x922E94
    }
    Push(c, 0x1B227u);  // 001E0630 push 0x1B227
    c.ecx = c.esi;  // 001E0635 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001E063C);  // 001E0637 call 0x0011DB70
    if (c.eax != c.ebx) goto loc_001E06A3;  // 001E063E jnz 0x001E06A3
    LoadSS(c, 0, R32(0x922EB8u));  // 001E0640 movss xmm0, dword ptr [0x00922EB8]
    Push(c, 0x4u);  // 001E0648 push 0x04
    Push(c, 0xCu);  // 001E064A push 0x0C
    W32(c.esp + 0xECu, c.xmm[0].u[0]);  // 001E064C movss [esp+0xEC], xmm0
    W32(c.esp + 0xF0u, c.xmm[0].u[0]);  // 001E0655 movss [esp+0xF0], xmm0
    W32(c.esp + 0xF4u, c.xmm[0].u[0]);  // 001E065E movss [esp+0xF4], xmm0
    CallAt(c, 0x002FB3D0, 0x001E066C);  // 001E0667 call 0x002FB3D0
    c.esp = c.esp + 0x8u;  // 001E066C add esp, 0x08
    if (c.eax != c.ebx) {  // 001E0671 jz 0x001E0694
        c.edx = R32(c.esp + 0xE4u);  // 001E0673 mov edx, [esp+0xE4]
        c.ecx = c.eax;  // 001E067A mov ecx, eax
        W32(c.ecx, c.edx);  // 001E067C mov [ecx], edx
        c.edx = R32(c.esp + 0xE8u);  // 001E067E mov edx, [esp+0xE8]
        W32(c.ecx + 0x4u, c.edx);  // 001E0685 mov [ecx+0x04], edx
        c.edx = R32(c.esp + 0xECu);  // 001E0688 mov edx, [esp+0xEC]
        W32(c.ecx + 0x8u, c.edx);  // 001E068F mov [ecx+0x08], edx
        goto loc_001E0696;  // 001E0692 jmp 0x001E0696
    }
    c.eax = 0u;  // 001E0694 xor eax, eax
loc_001E0696:
    Push(c, c.eax);  // 001E0696 push eax
    Push(c, 0x1B227u);  // 001E0697 push 0x1B227
    c.ecx = c.esi;  // 001E069C mov ecx, esi
    CallAt(c, 0x0011EA10, 0x001E06A3);  // 001E069E call 0x0011EA10
loc_001E06A3:
    c.eax = R32(c.eax);  // 001E06A3 mov eax, [eax]
    Push(c, c.eax);  // 001E06A5 push eax
    Push(c, c.ebp);  // 001E06A6 push ebp
    CallAt(c, R32(0x922684u), 0x001E06AD);  // 001E06A7 call [0x00922684]
    c.eax = R32(0x922EF8u);  // 001E06AD mov eax, [0x00922EF8]
    c.ecx = R32(c.eax + 0x14Cu);  // 001E06B2 mov ecx, [eax+0x14C]
    c.edx = c.ecx;  // 001E06B8 mov edx, ecx
    Push(c, c.edx);  // 001E06BA push edx
    Push(c, c.ebp);  // 001E06BB push ebp
    W32(c.esp + 0x124u, c.ecx);  // 001E06BC mov [esp+0x124], ecx
    CallAt(c, R32(0x922DF4u), 0x001E06C9);  // 001E06C3 call [0x00922DF4]
    c.esp = c.esp + 0x10u;  // 001E06C9 add esp, 0x10
    Push(c, 0x83AD18u);  // 001E06CC push 0x83AD18
    Push(c, c.ecx);  // 001E06D1 push ecx
    c.eax = c.esp;  // 001E06D2 mov eax, esp
    W32(c.esp + 0xC8u, c.esp);  // 001E06D4 mov [esp+0xC8], esp
    W32(c.eax, c.ebp);  // 001E06DB mov [eax], ebp
    CallAt(c, 0x0011E750, 0x001E06E2);  // 001E06DD call 0x0011E750
    Push(c, c.edi);  // 001E06E2 push edi
    Push(c, c.ebp);  // 001E06E3 push ebp
    CallAt(c, R32(0x92272Cu), 0x001E06EA);  // 001E06E4 call [0x0092272C]
    Push(c, c.edi);  // 001E06EA push edi
    CallAt(c, 0x0011DB20, 0x001E06F0);  // 001E06EB call 0x0011DB20
    c.esi = c.eax;  // 001E06F0 mov esi, eax
    c.esp = c.esp + 0x14u;  // 001E06F2 add esp, 0x14
    if (c.esi == c.ebx) {  // 001E06F7 jnz 0x001E06FE
        c.esi = 0x922E94u;  // 001E06F9 mov esi, 0x922E94
    }
    Push(c, 0x19A3D654u);  // 001E06FE push 0x19A3D654
    c.ecx = c.esi;  // 001E0703 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001E070A);  // 001E0705 call 0x0011DB70
    if (c.eax == c.ebx) {  // 001E070C jnz 0x001E072E
        SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 001E070E mov al, byte ptr [0x00922ED0]
        W8(c.esp + 0xC8u, uint8_t((c.eax & 0xFF)));  // 001E0713 mov byte ptr [esp+0xC8], al
        c.ecx = R32(c.esp + 0xC8u);  // 001E071A mov ecx, [esp+0xC8]
        Push(c, c.ecx);  // 001E0721 push ecx
        Push(c, 0x19A3D654u);  // 001E0722 push 0x19A3D654
        c.ecx = c.esi;  // 001E0727 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x001E072E);  // 001E0729 call 0x0011EA10
    }
    if (uint32_t(R8(c.eax)) != 0x0u) {  // 001E0731 jz 0x001E0811
        Push(c, 0xAD76F051u);  // 001E0737 push 0xAD76F051
        Push(c, c.edi);  // 001E073C push edi
        CallAt(c, R32(0x922584u), 0x001E0743);  // 001E073D call [0x00922584]
        Push(c, c.edi);  // 001E0743 push edi
        CallAt(c, R32(0x922594u), 0x001E074A);  // 001E0744 call [0x00922594]
        Push(c, c.edi);  // 001E074A push edi
        CallAt(c, 0x0011DB20, 0x001E0750);  // 001E074B call 0x0011DB20
        c.esi = c.eax;  // 001E0750 mov esi, eax
        c.esp = c.esp + 0x10u;  // 001E0752 add esp, 0x10
        if (c.esi == c.ebx) {  // 001E0757 jnz 0x001E075E
            c.esi = 0x922E94u;  // 001E0759 mov esi, 0x922E94
        }
        Push(c, 0x19A3D654u);  // 001E075E push 0x19A3D654
        c.ecx = c.esi;  // 001E0763 mov ecx, esi
        CallAt(c, 0x0011DB70, 0x001E076A);  // 001E0765 call 0x0011DB70
        if (c.eax == c.ebx) {  // 001E076C jnz 0x001E0789
            SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 001E076E mov dl, byte ptr [0x00922ED0]
            W8(c.esp + 0x58u, uint8_t((c.edx & 0xFF)));  // 001E0774 mov byte ptr [esp+0x58], dl
            c.eax = R32(c.esp + 0x58u);  // 001E0778 mov eax, [esp+0x58]
            Push(c, c.eax);  // 001E077C push eax
            Push(c, 0x19A3D654u);  // 001E077D push 0x19A3D654
            c.ecx = c.esi;  // 001E0782 mov ecx, esi
            CallAt(c, 0x0011EA10, 0x001E0789);  // 001E0784 call 0x0011EA10
        }
        c.ecx = R32(c.esp + 0x1Cu);  // 001E0789 mov ecx, [esp+0x1C]
        Push(c, c.ecx);  // 001E078D push ecx
        W8(c.eax, uint8_t(0x0u));  // 001E078E mov byte ptr [eax], 0x00
        CallAt(c, 0x0011DB20, 0x001E0796);  // 001E0791 call 0x0011DB20
        c.esi = c.eax;  // 001E0796 mov esi, eax
        c.esp = c.esp + 0x4u;  // 001E0798 add esp, 0x04
        if (c.esi == c.ebx) {  // 001E079D jnz 0x001E07A4
            c.esi = 0x922E94u;  // 001E079F mov esi, 0x922E94
        }
        Push(c, 0xC51219A9u);  // 001E07A4 push 0xC51219A9
        c.ecx = c.esi;  // 001E07A9 mov ecx, esi
        CallAt(c, 0x0011DB70, 0x001E07B0);  // 001E07AB call 0x0011DB70
        if (c.eax == c.ebx) {  // 001E07B2 jnz 0x001E07C1
            Push(c, c.ebx);  // 001E07B4 push ebx
            Push(c, 0xC51219A9u);  // 001E07B5 push 0xC51219A9
            c.ecx = c.esi;  // 001E07BA mov ecx, esi
            CallAt(c, 0x0011EA10, 0x001E07C1);  // 001E07BC call 0x0011EA10
        }
        c.ecx = R32(c.esp + 0x1Cu);  // 001E07C1 mov ecx, [esp+0x1C]
        c.xmm[0] = X86Xmm{};  // 001E07C5 xorps xmm0, xmm0
        W32(c.eax, c.ecx);  // 001E07C8 mov [eax], ecx
        c.esp = c.esp - 0xCu;  // 001E07CA sub esp, 0x0C
        W32(c.esp + 0xE0u, c.xmm[0].u[0]);  // 001E07CD movss [esp+0xE0], xmm0
        c.eax = R32(c.esp + 0xE0u);  // 001E07D6 mov eax, [esp+0xE0]
        c.edx = c.esp;  // 001E07DD mov edx, esp
        W32(c.edx, c.eax);  // 001E07DF mov [edx], eax
        W32(c.esp + 0xE4u, c.xmm[0].u[0]);  // 001E07E1 movss [esp+0xE4], xmm0
        c.eax = R32(c.esp + 0xE4u);  // 001E07EA mov eax, [esp+0xE4]
        W32(c.edx + 0x4u, c.eax);  // 001E07F1 mov [edx+0x04], eax
        W32(c.esp + 0xE8u, c.xmm[0].u[0]);  // 001E07F4 movss [esp+0xE8], xmm0
        c.eax = R32(c.esp + 0xE8u);  // 001E07FD mov eax, [esp+0xE8]
        Push(c, c.ecx);  // 001E0804 push ecx
        W32(c.edx + 0x8u, c.eax);  // 001E0805 mov [edx+0x08], eax
        CallAt(c, R32(0x922B24u), 0x001E080E);  // 001E0808 call [0x00922B24]
        c.esp = c.esp + 0x10u;  // 001E080E add esp, 0x10
    }
    c.ecx = R32(0x922EF8u);  // 001E0811 mov ecx, [0x00922EF8]
    c.edx = R32(c.ecx + 0x190u);  // 001E0817 mov edx, [ecx+0x190]
    Push(c, c.edx);  // 001E081D push edx
    CallAt(c, R32(0x922214u), 0x001E0824);  // 001E081E call [0x00922214]
    c.esp = c.esp + 0x4u;  // 001E0824 add esp, 0x04
    if (c.eax == 0) goto loc_001E0853;  // 001E0829 jz 0x001E0853
    goto loc_001E0830;  // 001E082B jmp 0x001E0830
loc_001E0830:
    Push(c, 0x3E4CCCCDu);  // 001E0830 push 0x3E4CCCCD
    CallAt(c, 0x0011E4F0, 0x001E083A);  // 001E0835 call 0x0011E4F0
    c.eax = R32(0x922EF8u);  // 001E083A mov eax, [0x00922EF8]
    c.ecx = R32(c.eax + 0x190u);  // 001E083F mov ecx, [eax+0x190]
    Push(c, c.ecx);  // 001E0845 push ecx
    CallAt(c, R32(0x922214u), 0x001E084C);  // 001E0846 call [0x00922214]
    c.esp = c.esp + 0x8u;  // 001E084C add esp, 0x08
    if (c.eax != 0) goto loc_001E0830;  // 001E0851 jnz 0x001E0830
loc_001E0853:
    Push(c, 0x3E4CCCCDu);  // 001E0853 push 0x3E4CCCCD
    CallAt(c, R32(0x922230u), 0x001E085E);  // 001E0858 call [0x00922230]
    { uint32_t ea = (uint32_t)(0x83EB58u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 001E085E fadd [0x0083EB58]
    FstpF(c, c.esp);  // 001E0864 fstp [esp]
    CallAt(c, 0x0011E4F0, 0x001E086C);  // 001E0867 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 001E086C add esp, 0x04
    goto loc_001E0090;  // 001E086F jmp 0x001E0090
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(00170A90) { decomp::exact::BroScr_MortarGroupShuffledLoop(ctx); }
DECOMP_FUNC(001D99E0) { decomp::exact::Bro_run__main(ctx); }
DECOMP_FUNC(001DEAB0) { decomp::exact::BroScr_MgTurretThink(ctx); }
