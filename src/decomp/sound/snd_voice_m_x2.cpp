// sound/snd_voice: functions written register for register, with the calls, the stack and the registers as the game leaves them.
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

// SndSys_CreateVoiceBuffers (000C68D0)
void SndSys_CreateVoiceBuffers(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x88u;  // 000C68D0 sub esp, 0x88
    Push(c, c.ebx);  // 000C68D6 push ebx
    Push(c, c.ebp);  // 000C68D7 push ebp
    Push(c, c.esi);  // 000C68D8 push esi
    c.esi = 0u;  // 000C68D9 xor esi, esi
    W32(c.esp + 0x70u, c.esi);  // 000C68DB mov [esp+0x70], esi
    W32(c.esp + 0x74u, c.esi);  // 000C68DF mov [esp+0x74], esi
    W32(c.esp + 0x78u, c.esi);  // 000C68E3 mov [esp+0x78], esi
    W32(c.esp + 0x7Cu, c.esi);  // 000C68E7 mov [esp+0x7C], esi
    c.eax = 0u;  // 000C68EB xor eax, eax
    W32(c.esp + 0x80u, c.esi);  // 000C68ED mov [esp+0x80], esi
    Push(c, c.edi);  // 000C68F4 push edi
    c.ebp = 0u;  // 000C68F5 xor ebp, ebp
    W32(c.esp + 0x88u, c.esi);  // 000C68F7 mov [esp+0x88], esi
    W32(c.esp + 0x30u, c.eax);  // 000C68FE mov [esp+0x30], eax
    W32(c.esp + 0x3Cu, c.eax);  // 000C6902 mov [esp+0x3C], eax
    W32(c.esp + 0x34u, c.eax);  // 000C6906 mov [esp+0x34], eax
    c.ecx = 0x1B00u;  // 000C690A mov ecx, 0x1B00
    c.edi = 0x90A940u;  // 000C690F mov edi, 0x90A940
    x86_rep_stos(c, kernel::g_base, 4);  // 000C6914 rep stosd
    W32(c.esp + 0x38u, c.eax);  // 000C6916 mov [esp+0x38], eax
    c.eax = 0x2u;  // 000C691A mov eax, 0x02
    W32(c.esp + 0x8Cu, c.esi);  // 000C691F mov [esp+0x8C], esi
    W32(c.esp + 0x44u, c.ebp);  // 000C6926 mov [esp+0x44], ebp
    c.ecx = 0x1u;  // 000C692A mov ecx, 0x01
    W32(c.esp + 0x90u, c.esi);  // 000C692F mov [esp+0x90], esi
    W16(c.esp + 0x46u, uint16_t((c.eax & 0xFFFF)));  // 000C6936 mov word ptr [esp+0x46], ax
    c.edx = 0x10u;  // 000C693B mov edx, 0x10
    W16(c.esp + 0x3Cu, uint16_t((c.eax & 0xFFFF)));  // 000C6940 mov word ptr [esp+0x3C], ax
    W32(c.esp + 0x74u, c.eax);  // 000C6945 mov [esp+0x74], eax
    c.eax = 0u;  // 000C6949 xor eax, eax
    W32(c.esp + 0x50u, c.ebp);  // 000C694B mov [esp+0x50], ebp
    W32(c.esp + 0x94u, c.esi);  // 000C694F mov [esp+0x94], esi
    W32(c.esp + 0x48u, c.ebp);  // 000C6956 mov [esp+0x48], ebp
    W32(c.esp + 0x4Cu, c.ebp);  // 000C695A mov [esp+0x4C], ebp
    W16(c.esp + 0x44u, uint16_t((c.ecx & 0xFFFF)));  // 000C695E mov word ptr [esp+0x44], cx
    W16(c.esp + 0x52u, uint16_t((c.edx & 0xFFFF)));  // 000C6963 mov word ptr [esp+0x52], dx
    W16(c.esp + 0x50u, uint16_t(0x4u));  // 000C6968 mov word ptr [esp+0x50], 0x04
    W16(c.esp + 0x30u, uint16_t((c.ecx & 0xFFFF)));  // 000C696F mov word ptr [esp+0x30], cx
    W16(c.esp + 0x32u, uint16_t((c.ecx & 0xFFFF)));  // 000C6974 mov word ptr [esp+0x32], cx
    W32(c.esp + 0x34u, 0xAC44u);  // 000C6979 mov dword ptr [esp+0x34], 0xAC44
    W16(c.esp + 0x3Eu, uint16_t((c.edx & 0xFFFF)));  // 000C6981 mov word ptr [esp+0x3E], dx
    W32(c.esp + 0x70u, c.ecx);  // 000C6986 mov [esp+0x70], ecx
    W32(c.esp + 0x7Cu, c.eax);  // 000C698A mov [esp+0x7C], eax
    W32(c.esp + 0x88u, c.eax);  // 000C698E mov [esp+0x88], eax
    W32(c.esp + 0x8Cu, 0xFFu);  // 000C6995 mov dword ptr [esp+0x8C], 0xFF
    W32(c.esp + 0x28u, c.eax);  // 000C69A0 mov [esp+0x28], eax
    c.ebx = 0x91160Au;  // 000C69A4 mov ebx, 0x91160A
    c.esi = 0x90A970u;  // 000C69A9 mov esi, 0x90A970
    goto loc_000C69C0;  // 000C69AE jmp 0x000C69C0
loc_000C69B0:
    c.edx = 0x10u;  // 000C69B0 mov edx, 0x10
    goto loc_000C69C0;  // 000C69B5 jmp 0x000C69C0
loc_000C69C0:
    c.eax = R32(c.esp + 0x9Cu);  // 000C69C0 mov eax, [esp+0x9C]
    if (int32_t(c.eax) > 0) {  // 000C69C9 jle 0x000C6A96
        c.ecx = c.eax;  // 000C69CF mov ecx, eax
        c.ecx = c.ecx - 1u;  // 000C69D1 dec ecx
        W32(c.esp + 0x9Cu, c.ecx);  // 000C69D2 mov [esp+0x9C], ecx
        c.ecx = R32(c.esp + 0x30u);  // 000C69D9 mov ecx, [esp+0x30]
        c.eax = c.esi - 0x2Cu;  // 000C69DD lea eax, [esi-0x2C]
        c.edi = c.eax;  // 000C69E0 mov edi, eax
        W32(c.edi, c.ecx);  // 000C69E2 mov [edi], ecx
        c.ecx = R32(c.esp + 0x34u);  // 000C69E4 mov ecx, [esp+0x34]
        W32(c.edi + 0x4u, c.ecx);  // 000C69E8 mov [edi+0x04], ecx
        c.ecx = 0x15888u;  // 000C69EB mov ecx, 0x15888
        W32(c.edi + 0x8u, c.ecx);  // 000C69F0 mov [edi+0x08], ecx
        c.ecx = R32(c.esp + 0x3Cu);  // 000C69F3 mov ecx, [esp+0x3C]
        W32(c.edi + 0xCu, c.ecx);  // 000C69F7 mov [edi+0x0C], ecx
        c.ecx = 0u;  // 000C69FA xor ecx, ecx
        W16(c.edi + 0x10u, uint16_t((c.ecx & 0xFFFF)));  // 000C69FC mov word ptr [edi+0x10], cx
        W32(c.esp + 0x10u, c.ecx);  // 000C6A00 mov [esp+0x10], ecx
        W32(c.esp + 0x14u, c.ecx);  // 000C6A04 mov [esp+0x14], ecx
        W32(c.esp + 0x18u, c.ecx);  // 000C6A08 mov [esp+0x18], ecx
        W32(c.esp + 0x1Cu, c.ecx);  // 000C6A0C mov [esp+0x1C], ecx
        W32(c.esp + 0x10u, c.edx);  // 000C6A10 mov [esp+0x10], edx
        Push(c, c.esi);  // 000C6A14 push esi
        c.edx = c.esp + 0x14u;  // 000C6A15 lea edx, [esp+0x14]
        W32(c.esp + 0x24u, c.ecx);  // 000C6A19 mov [esp+0x24], ecx
        Push(c, c.edx);  // 000C6A1D push edx
        W32(c.esp + 0x2Cu, c.ecx);  // 000C6A1E mov [esp+0x2C], ecx
        W32(c.esp + 0x1Cu, 0x5u);  // 000C6A22 mov dword ptr [esp+0x1C], 0x05
        W32(c.esp + 0x20u, c.eax);  // 000C6A2A mov [esp+0x20], eax
        CallAt(c, 0x003C95FB, 0x000C6A33);  // 000C6A2E call 0x003C95FB
        if (c.eax == 0) {  // 000C6A35 jnz 0x000C6A8B
            Push(c, 0x24000u);  // 000C6A37 push 0x24000
            Push(c, c.eax);  // 000C6A3C push eax
            W8(c.ebx, uint8_t(0x3u));  // 000C6A3D mov byte ptr [ebx], 0x03
            W32(c.esi + 0x30u, 0x12000u);  // 000C6A40 mov dword ptr [esi+0x30], 0x12000
            CallAt(c, 0x000C8250, 0x000C6A4C);  // 000C6A47 call 0x000C8250
            c.esp = c.esp + 0x8u;  // 000C6A4C add esp, 0x08
            W32(c.esi + 0x4u, c.eax);  // 000C6A4F mov [esi+0x04], eax
            c.eax = R32(c.esi);  // 000C6A52 mov eax, [esi]
            Push(c, 0x0u);  // 000C6A54 push 0x00
            Push(c, c.eax);  // 000C6A56 push eax
            CallAt(c, 0x003C7831, 0x000C6A5C);  // 000C6A57 call 0x003C7831
            c.ecx = R32(c.esi);  // 000C6A5C mov ecx, [esi]
            Push(c, 0x1u);  // 000C6A5E push 0x01
            Push(c, 0x0u);  // 000C6A60 push 0x00
            Push(c, c.ecx);  // 000C6A62 push ecx
            CallAt(c, 0x003C8464, 0x000C6A68);  // 000C6A63 call 0x003C8464
            c.eax = R32(c.esi);  // 000C6A68 mov eax, [esi]
            c.edx = c.esp + 0x70u;  // 000C6A6A lea edx, [esp+0x70]
            Push(c, c.edx);  // 000C6A6E push edx
            Push(c, c.eax);  // 000C6A6F push eax
            CallAt(c, 0x003C782C, 0x000C6A75);  // 000C6A70 call 0x003C782C
            c.ecx = R32(c.esi);  // 000C6A75 mov ecx, [esi]
            Push(c, 0x1u);  // 000C6A77 push 0x01
            Push(c, 0xBu);  // 000C6A79 push 0x0B
            Push(c, 0x8BECD4u);  // 000C6A7B push 0x8BECD4
            Push(c, c.ecx);  // 000C6A80 push ecx
            CallAt(c, 0x003C8469, 0x000C6A86);  // 000C6A81 call 0x003C8469
            goto loc_000C6F50;  // 000C6A86 jmp 0x000C6F50
        }
        W32(c.esp + 0xACu, 0x0u);  // 000C6A8B mov dword ptr [esp+0xAC], 0x00
    }
    c.eax = R32(c.esp + 0xA0u);  // 000C6A96 mov eax, [esp+0xA0]
    ua = c.eax;
    c.edi = R32(c.esp + 0x50u);  // 000C6A9F mov edi, [esp+0x50]
    if (int32_t(ua) > 0) {  // 000C6AA3 jle 0x000C6B15
        c.ecx = c.eax;  // 000C6AA5 mov ecx, eax
        c.ecx = c.ecx - 1u;  // 000C6AA7 dec ecx
        W32(c.esp + 0xA0u, c.ecx);  // 000C6AA8 mov [esp+0xA0], ecx
        c.ecx = R32(c.esp + 0x44u);  // 000C6AAF mov ecx, [esp+0x44]
        c.eax = c.esi - 0x2Cu;  // 000C6AB3 lea eax, [esi-0x2C]
        c.edx = c.eax;  // 000C6AB6 mov edx, eax
        W32(c.edx, c.ecx);  // 000C6AB8 mov [edx], ecx
        c.ecx = 0xAC44u;  // 000C6ABA mov ecx, 0xAC44
        W32(c.edx + 0x4u, c.ecx);  // 000C6ABF mov [edx+0x04], ecx
        c.ecx = 0x2B110u;  // 000C6AC2 mov ecx, 0x2B110
        W32(c.edx + 0x8u, c.ecx);  // 000C6AC7 mov [edx+0x08], ecx
        W32(c.edx + 0xCu, c.edi);  // 000C6ACA mov [edx+0x0C], edi
        W16(c.edx + 0x10u, uint16_t((c.ebp & 0xFFFF)));  // 000C6ACD mov word ptr [edx+0x10], bp
        c.edx = 0u;  // 000C6AD1 xor edx, edx
        W32(c.esp + 0x10u, c.edx);  // 000C6AD3 mov [esp+0x10], edx
        W32(c.esp + 0x14u, c.edx);  // 000C6AD7 mov [esp+0x14], edx
        W32(c.esp + 0x18u, c.edx);  // 000C6ADB mov [esp+0x18], edx
        W32(c.esp + 0x1Cu, c.edx);  // 000C6ADF mov [esp+0x1C], edx
        W32(c.esp + 0x18u, c.eax);  // 000C6AE3 mov [esp+0x18], eax
        Push(c, c.esi);  // 000C6AE7 push esi
        c.eax = c.esp + 0x14u;  // 000C6AE8 lea eax, [esp+0x14]
        W32(c.esp + 0x24u, c.edx);  // 000C6AEC mov [esp+0x24], edx
        Push(c, c.eax);  // 000C6AF0 push eax
        W32(c.esp + 0x2Cu, c.edx);  // 000C6AF1 mov [esp+0x2C], edx
        W32(c.esp + 0x1Cu, 0x5u);  // 000C6AF5 mov dword ptr [esp+0x1C], 0x05
        CallAt(c, 0x003C95FB, 0x000C6B02);  // 000C6AFD call 0x003C95FB
        if (c.eax == 0) goto loc_000C6D7F;  // 000C6B04 jz 0x000C6D7F
        W32(c.esp + 0xB4u, 0x0u);  // 000C6B0A mov dword ptr [esp+0xB4], 0x00
    }
    c.eax = R32(c.esp + 0xA4u);  // 000C6B15 mov eax, [esp+0xA4]
    if (int32_t(c.eax) > 0) {  // 000C6B1E jle 0x000C6BA4
        c.ecx = c.eax;  // 000C6B24 mov ecx, eax
        c.ecx = c.ecx - 1u;  // 000C6B26 dec ecx
        W32(c.esp + 0xA4u, c.ecx);  // 000C6B27 mov [esp+0xA4], ecx
        c.ecx = R32(c.esp + 0x44u);  // 000C6B2E mov ecx, [esp+0x44]
        c.eax = c.esi - 0x2Cu;  // 000C6B32 lea eax, [esi-0x2C]
        c.edx = c.eax;  // 000C6B35 mov edx, eax
        W32(c.edx, c.ecx);  // 000C6B37 mov [edx], ecx
        c.ecx = 0xAC44u;  // 000C6B39 mov ecx, 0xAC44
        W32(c.edx + 0x4u, c.ecx);  // 000C6B3E mov [edx+0x04], ecx
        c.ecx = 0x2B110u;  // 000C6B41 mov ecx, 0x2B110
        W32(c.edx + 0x8u, c.ecx);  // 000C6B46 mov [edx+0x08], ecx
        W32(c.edx + 0xCu, c.edi);  // 000C6B49 mov [edx+0x0C], edi
        W16(c.edx + 0x10u, uint16_t((c.ebp & 0xFFFF)));  // 000C6B4C mov word ptr [edx+0x10], bp
        c.edx = 0u;  // 000C6B50 xor edx, edx
        W32(c.esp + 0x10u, c.edx);  // 000C6B52 mov [esp+0x10], edx
        W32(c.esp + 0x14u, c.edx);  // 000C6B56 mov [esp+0x14], edx
        W32(c.esp + 0x18u, c.edx);  // 000C6B5A mov [esp+0x18], edx
        W32(c.esp + 0x1Cu, c.edx);  // 000C6B5E mov [esp+0x1C], edx
        W32(c.esp + 0x18u, c.eax);  // 000C6B62 mov [esp+0x18], eax
        Push(c, c.esi);  // 000C6B66 push esi
        c.eax = c.esp + 0x14u;  // 000C6B67 lea eax, [esp+0x14]
        W32(c.esp + 0x24u, c.edx);  // 000C6B6B mov [esp+0x24], edx
        Push(c, c.eax);  // 000C6B6F push eax
        W32(c.esp + 0x2Cu, c.edx);  // 000C6B70 mov [esp+0x2C], edx
        W32(c.esp + 0x1Cu, 0x5u);  // 000C6B74 mov dword ptr [esp+0x1C], 0x05
        CallAt(c, 0x003C95FB, 0x000C6B81);  // 000C6B7C call 0x003C95FB
        if (c.eax == 0) {  // 000C6B83 jnz 0x000C6B99
            W8(c.ebx, uint8_t(0x7u));  // 000C6B85 mov byte ptr [ebx], 0x07
            W32(c.esi + 0x30u, 0x48000u);  // 000C6B88 mov dword ptr [esi+0x30], 0x48000
            Push(c, 0x90000u);  // 000C6B8F push 0x90000
            goto loc_000C6D8E;  // 000C6B94 jmp 0x000C6D8E
        }
        W32(c.esp + 0xA4u, 0x0u);  // 000C6B99 mov dword ptr [esp+0xA4], 0x00
    }
    c.eax = R32(c.esp + 0xA8u);  // 000C6BA4 mov eax, [esp+0xA8]
    if (int32_t(c.eax) > 0) {  // 000C6BAD jle 0x000C6C33
        c.ecx = c.eax;  // 000C6BB3 mov ecx, eax
        c.ecx = c.ecx - 1u;  // 000C6BB5 dec ecx
        W32(c.esp + 0xA8u, c.ecx);  // 000C6BB6 mov [esp+0xA8], ecx
        c.ecx = R32(c.esp + 0x44u);  // 000C6BBD mov ecx, [esp+0x44]
        c.eax = c.esi - 0x2Cu;  // 000C6BC1 lea eax, [esi-0x2C]
        c.edx = c.eax;  // 000C6BC4 mov edx, eax
        W32(c.edx, c.ecx);  // 000C6BC6 mov [edx], ecx
        c.ecx = 0xAC44u;  // 000C6BC8 mov ecx, 0xAC44
        W32(c.edx + 0x4u, c.ecx);  // 000C6BCD mov [edx+0x04], ecx
        c.ecx = 0x2B110u;  // 000C6BD0 mov ecx, 0x2B110
        W32(c.edx + 0x8u, c.ecx);  // 000C6BD5 mov [edx+0x08], ecx
        W32(c.edx + 0xCu, c.edi);  // 000C6BD8 mov [edx+0x0C], edi
        W16(c.edx + 0x10u, uint16_t((c.ebp & 0xFFFF)));  // 000C6BDB mov word ptr [edx+0x10], bp
        c.edx = 0u;  // 000C6BDF xor edx, edx
        W32(c.esp + 0x10u, c.edx);  // 000C6BE1 mov [esp+0x10], edx
        W32(c.esp + 0x14u, c.edx);  // 000C6BE5 mov [esp+0x14], edx
        W32(c.esp + 0x18u, c.edx);  // 000C6BE9 mov [esp+0x18], edx
        W32(c.esp + 0x1Cu, c.edx);  // 000C6BED mov [esp+0x1C], edx
        W32(c.esp + 0x18u, c.eax);  // 000C6BF1 mov [esp+0x18], eax
        Push(c, c.esi);  // 000C6BF5 push esi
        c.eax = c.esp + 0x14u;  // 000C6BF6 lea eax, [esp+0x14]
        W32(c.esp + 0x24u, c.edx);  // 000C6BFA mov [esp+0x24], edx
        Push(c, c.eax);  // 000C6BFE push eax
        W32(c.esp + 0x2Cu, c.edx);  // 000C6BFF mov [esp+0x2C], edx
        W32(c.esp + 0x1Cu, 0x5u);  // 000C6C03 mov dword ptr [esp+0x1C], 0x05
        CallAt(c, 0x003C95FB, 0x000C6C10);  // 000C6C0B call 0x003C95FB
        if (c.eax == 0) {  // 000C6C12 jnz 0x000C6C28
            W8(c.ebx, uint8_t(0x8u));  // 000C6C14 mov byte ptr [ebx], 0x08
            W32(c.esi + 0x30u, 0x48000u);  // 000C6C17 mov dword ptr [esi+0x30], 0x48000
            Push(c, 0x90000u);  // 000C6C1E push 0x90000
            goto loc_000C6D8E;  // 000C6C23 jmp 0x000C6D8E
        }
        W32(c.esp + 0xA8u, 0x0u);  // 000C6C28 mov dword ptr [esp+0xA8], 0x00
    }
    c.eax = R32(c.esp + 0xACu);  // 000C6C33 mov eax, [esp+0xAC]
    if (int32_t(c.eax) > 0) {  // 000C6C3C jle 0x000C6D0F
        c.ecx = c.eax;  // 000C6C42 mov ecx, eax
        c.ecx = c.ecx - 1u;  // 000C6C44 dec ecx
        W32(c.esp + 0xACu, c.ecx);  // 000C6C45 mov [esp+0xAC], ecx
        c.ecx = R32(c.esp + 0x30u);  // 000C6C4C mov ecx, [esp+0x30]
        c.eax = c.esi - 0x2Cu;  // 000C6C50 lea eax, [esi-0x2C]
        c.edx = c.eax;  // 000C6C53 mov edx, eax
        W32(c.edx, c.ecx);  // 000C6C55 mov [edx], ecx
        c.ecx = R32(c.esp + 0x34u);  // 000C6C57 mov ecx, [esp+0x34]
        W32(c.edx + 0x4u, c.ecx);  // 000C6C5B mov [edx+0x04], ecx
        c.ecx = 0x15888u;  // 000C6C5E mov ecx, 0x15888
        W32(c.edx + 0x8u, c.ecx);  // 000C6C63 mov [edx+0x08], ecx
        c.ecx = R32(c.esp + 0x3Cu);  // 000C6C66 mov ecx, [esp+0x3C]
        W32(c.edx + 0xCu, c.ecx);  // 000C6C6A mov [edx+0x0C], ecx
        c.ecx = 0u;  // 000C6C6D xor ecx, ecx
        W16(c.edx + 0x10u, uint16_t((c.ecx & 0xFFFF)));  // 000C6C6F mov word ptr [edx+0x10], cx
        c.edx = 0u;  // 000C6C73 xor edx, edx
        W32(c.esp + 0x10u, c.edx);  // 000C6C75 mov [esp+0x10], edx
        W32(c.esp + 0x14u, c.edx);  // 000C6C79 mov [esp+0x14], edx
        W32(c.esp + 0x18u, c.edx);  // 000C6C7D mov [esp+0x18], edx
        W32(c.esp + 0x1Cu, c.edx);  // 000C6C81 mov [esp+0x1C], edx
        W32(c.esp + 0x18u, c.eax);  // 000C6C85 mov [esp+0x18], eax
        Push(c, c.esi);  // 000C6C89 push esi
        c.eax = c.esp + 0x14u;  // 000C6C8A lea eax, [esp+0x14]
        W32(c.esp + 0x24u, c.edx);  // 000C6C8E mov [esp+0x24], edx
        Push(c, c.eax);  // 000C6C92 push eax
        W32(c.esp + 0x2Cu, c.edx);  // 000C6C93 mov [esp+0x2C], edx
        W32(c.esp + 0x18u, 0x10u);  // 000C6C97 mov dword ptr [esp+0x18], 0x10
        W32(c.esp + 0x1Cu, 0x5u);  // 000C6C9F mov dword ptr [esp+0x1C], 0x05
        CallAt(c, 0x003C95FB, 0x000C6CAC);  // 000C6CA7 call 0x003C95FB
        if (c.eax == 0) {  // 000C6CAE jnz 0x000C6D04
            Push(c, 0x24000u);  // 000C6CB0 push 0x24000
            Push(c, c.eax);  // 000C6CB5 push eax
            W8(c.ebx, uint8_t(0x3u));  // 000C6CB6 mov byte ptr [ebx], 0x03
            W32(c.esi + 0x30u, 0x12000u);  // 000C6CB9 mov dword ptr [esi+0x30], 0x12000
            CallAt(c, 0x000C8250, 0x000C6CC5);  // 000C6CC0 call 0x000C8250
            c.ecx = R32(c.esi);  // 000C6CC5 mov ecx, [esi]
            c.esp = c.esp + 0x8u;  // 000C6CC7 add esp, 0x08
            Push(c, 0x0u);  // 000C6CCA push 0x00
            Push(c, c.ecx);  // 000C6CCC push ecx
            W32(c.esi + 0x4u, c.eax);  // 000C6CCD mov [esi+0x04], eax
            CallAt(c, 0x003C7831, 0x000C6CD5);  // 000C6CD0 call 0x003C7831
            c.edx = R32(c.esi);  // 000C6CD5 mov edx, [esi]
            Push(c, 0x1u);  // 000C6CD7 push 0x01
            Push(c, 0x0u);  // 000C6CD9 push 0x00
            Push(c, c.edx);  // 000C6CDB push edx
            CallAt(c, 0x003C8464, 0x000C6CE1);  // 000C6CDC call 0x003C8464
            c.ecx = R32(c.esi);  // 000C6CE1 mov ecx, [esi]
            c.eax = c.esp + 0x70u;  // 000C6CE3 lea eax, [esp+0x70]
            Push(c, c.eax);  // 000C6CE7 push eax
            Push(c, c.ecx);  // 000C6CE8 push ecx
            CallAt(c, 0x003C782C, 0x000C6CEE);  // 000C6CE9 call 0x003C782C
            c.edx = R32(c.esi);  // 000C6CEE mov edx, [esi]
            Push(c, 0x1u);  // 000C6CF0 push 0x01
            Push(c, 0xBu);  // 000C6CF2 push 0x0B
            Push(c, 0x8BECD4u);  // 000C6CF4 push 0x8BECD4
            Push(c, c.edx);  // 000C6CF9 push edx
            CallAt(c, 0x003C8469, 0x000C6CFF);  // 000C6CFA call 0x003C8469
            goto loc_000C6F50;  // 000C6CFF jmp 0x000C6F50
        }
        W32(c.esp + 0xACu, 0x0u);  // 000C6D04 mov dword ptr [esp+0xAC], 0x00
    }
    c.eax = R32(c.esp + 0xB4u);  // 000C6D0F mov eax, [esp+0xB4]
    if (int32_t(c.eax) <= 0) goto loc_000C6DC2;  // 000C6D18 jle 0x000C6DC2
    c.ecx = c.eax;  // 000C6D1E mov ecx, eax
    c.ecx = c.ecx - 1u;  // 000C6D20 dec ecx
    W32(c.esp + 0xB4u, c.ecx);  // 000C6D21 mov [esp+0xB4], ecx
    c.ecx = R32(c.esp + 0x44u);  // 000C6D28 mov ecx, [esp+0x44]
    c.eax = c.esi - 0x2Cu;  // 000C6D2C lea eax, [esi-0x2C]
    c.edx = c.eax;  // 000C6D2F mov edx, eax
    W32(c.edx, c.ecx);  // 000C6D31 mov [edx], ecx
    c.ecx = 0xAC44u;  // 000C6D33 mov ecx, 0xAC44
    W32(c.edx + 0x4u, c.ecx);  // 000C6D38 mov [edx+0x04], ecx
    c.ecx = 0x2B110u;  // 000C6D3B mov ecx, 0x2B110
    W32(c.edx + 0x8u, c.ecx);  // 000C6D40 mov [edx+0x08], ecx
    W32(c.edx + 0xCu, c.edi);  // 000C6D43 mov [edx+0x0C], edi
    W16(c.edx + 0x10u, uint16_t((c.ebp & 0xFFFF)));  // 000C6D46 mov word ptr [edx+0x10], bp
    c.edx = 0u;  // 000C6D4A xor edx, edx
    W32(c.esp + 0x10u, c.edx);  // 000C6D4C mov [esp+0x10], edx
    W32(c.esp + 0x14u, c.edx);  // 000C6D50 mov [esp+0x14], edx
    W32(c.esp + 0x18u, c.edx);  // 000C6D54 mov [esp+0x18], edx
    W32(c.esp + 0x1Cu, c.edx);  // 000C6D58 mov [esp+0x1C], edx
    W32(c.esp + 0x18u, c.eax);  // 000C6D5C mov [esp+0x18], eax
    Push(c, c.esi);  // 000C6D60 push esi
    c.eax = c.esp + 0x14u;  // 000C6D61 lea eax, [esp+0x14]
    W32(c.esp + 0x24u, c.edx);  // 000C6D65 mov [esp+0x24], edx
    Push(c, c.eax);  // 000C6D69 push eax
    W32(c.esp + 0x2Cu, c.edx);  // 000C6D6A mov [esp+0x2C], edx
    W32(c.esp + 0x1Cu, 0x5u);  // 000C6D6E mov dword ptr [esp+0x1C], 0x05
    CallAt(c, 0x003C95FB, 0x000C6D7B);  // 000C6D76 call 0x003C95FB
    if (c.eax != 0) goto loc_000C6DB7;  // 000C6D7D jnz 0x000C6DB7
loc_000C6D7F:
    W8(c.ebx, uint8_t(0x4u));  // 000C6D7F mov byte ptr [ebx], 0x04
    W32(c.esi + 0x30u, 0x1B000u);  // 000C6D82 mov dword ptr [esi+0x30], 0x1B000
    Push(c, 0x36000u);  // 000C6D89 push 0x36000
loc_000C6D8E:
    Push(c, 0x0u);  // 000C6D8E push 0x00
    CallAt(c, 0x000C8250, 0x000C6D95);  // 000C6D90 call 0x000C8250
    c.ecx = R32(c.esi);  // 000C6D95 mov ecx, [esi]
    c.esp = c.esp + 0x8u;  // 000C6D97 add esp, 0x08
    Push(c, 0x0u);  // 000C6D9A push 0x00
    Push(c, c.ecx);  // 000C6D9C push ecx
    W32(c.esi + 0x4u, c.eax);  // 000C6D9D mov [esi+0x04], eax
    CallAt(c, 0x003C7831, 0x000C6DA5);  // 000C6DA0 call 0x003C7831
    c.eax = R32(c.esi);  // 000C6DA5 mov eax, [esi]
    c.edx = c.esp + 0x70u;  // 000C6DA7 lea edx, [esp+0x70]
    Push(c, c.edx);  // 000C6DAB push edx
    Push(c, c.eax);  // 000C6DAC push eax
    CallAt(c, 0x003C782C, 0x000C6DB2);  // 000C6DAD call 0x003C782C
    goto loc_000C6F50;  // 000C6DB2 jmp 0x000C6F50
loc_000C6DB7:
    W32(c.esp + 0xB4u, 0x0u);  // 000C6DB7 mov dword ptr [esp+0xB4], 0x00
loc_000C6DC2:
    c.eax = R32(c.esp + 0xB0u);  // 000C6DC2 mov eax, [esp+0xB0]
    if (int32_t(c.eax) > 0) {  // 000C6DCB jle 0x000C6EA8
        c.ecx = c.eax;  // 000C6DD1 mov ecx, eax
        c.ecx = c.ecx - 1u;  // 000C6DD3 dec ecx
        W32(c.esp + 0xB0u, c.ecx);  // 000C6DD4 mov [esp+0xB0], ecx
        c.ecx = R32(c.esp + 0x30u);  // 000C6DDB mov ecx, [esp+0x30]
        c.eax = c.esi - 0x2Cu;  // 000C6DDF lea eax, [esi-0x2C]
        c.edx = c.eax;  // 000C6DE2 mov edx, eax
        W32(c.edx, c.ecx);  // 000C6DE4 mov [edx], ecx
        c.ecx = R32(c.esp + 0x34u);  // 000C6DE6 mov ecx, [esp+0x34]
        W32(c.edx + 0x4u, c.ecx);  // 000C6DEA mov [edx+0x04], ecx
        c.ecx = 0x15888u;  // 000C6DED mov ecx, 0x15888
        W32(c.edx + 0x8u, c.ecx);  // 000C6DF2 mov [edx+0x08], ecx
        c.ecx = R32(c.esp + 0x3Cu);  // 000C6DF5 mov ecx, [esp+0x3C]
        W32(c.edx + 0xCu, c.ecx);  // 000C6DF9 mov [edx+0x0C], ecx
        c.ecx = 0u;  // 000C6DFC xor ecx, ecx
        W16(c.edx + 0x10u, uint16_t((c.ecx & 0xFFFF)));  // 000C6DFE mov word ptr [edx+0x10], cx
        c.edx = 0u;  // 000C6E02 xor edx, edx
        W32(c.esp + 0x58u, c.edx);  // 000C6E04 mov [esp+0x58], edx
        W32(c.esp + 0x5Cu, c.edx);  // 000C6E08 mov [esp+0x5C], edx
        W32(c.esp + 0x60u, c.edx);  // 000C6E0C mov [esp+0x60], edx
        W32(c.esp + 0x64u, c.edx);  // 000C6E10 mov [esp+0x64], edx
        W32(c.esp + 0x64u, c.eax);  // 000C6E14 mov [esp+0x64], eax
        c.edi = c.esi - 0x30u;  // 000C6E18 lea edi, [esi-0x30]
        Push(c, c.edi);  // 000C6E1B push edi
        c.eax = c.esp + 0x5Cu;  // 000C6E1C lea eax, [esp+0x5C]
        W32(c.esp + 0x6Cu, c.edx);  // 000C6E20 mov [esp+0x6C], edx
        Push(c, c.eax);  // 000C6E24 push eax
        W32(c.esp + 0x74u, c.edx);  // 000C6E25 mov [esp+0x74], edx
        W32(c.esp + 0x60u, 0x18u);  // 000C6E29 mov dword ptr [esp+0x60], 0x18
        W32(c.esp + 0x64u, 0x10u);  // 000C6E31 mov dword ptr [esp+0x64], 0x10
        CallAt(c, 0x003C95A4, 0x000C6E3E);  // 000C6E39 call 0x003C95A4
        if (c.eax == 0) {  // 000C6E40 jnz 0x000C6E99
            c.ecx = R32(c.edi);  // 000C6E42 mov ecx, [edi]
            Push(c, c.eax);  // 000C6E44 push eax
            Push(c, c.ecx);  // 000C6E45 push ecx
            W8(c.ebx, uint8_t(0x5u));  // 000C6E46 mov byte ptr [ebx], 0x05
            CallAt(c, 0x003C7713, 0x000C6E4E);  // 000C6E49 call 0x003C7713
            CallAt(c, 0x000C8310, 0x000C6E53);  // 000C6E4E call 0x000C8310
            W32(c.esp + 0x2Cu, c.eax);  // 000C6E53 mov [esp+0x2C], eax
            CallAt(c, 0x000C8300, 0x000C6E5C);  // 000C6E57 call 0x000C8300
            c.edx = R32(c.esp + 0x2Cu);  // 000C6E5C mov edx, [esp+0x2C]
            Push(c, c.edx);  // 000C6E60 push edx
            Push(c, c.eax);  // 000C6E61 push eax
            c.eax = R32(c.edi);  // 000C6E62 mov eax, [edi]
            Push(c, c.eax);  // 000C6E64 push eax
            CallAt(c, 0x003C8AA9, 0x000C6E6A);  // 000C6E65 call 0x003C8AA9
            c.ecx = R32(c.edi);  // 000C6E6A mov ecx, [edi]
            Push(c, 0x1u);  // 000C6E6C push 0x01
            Push(c, 0x0u);  // 000C6E6E push 0x00
            Push(c, c.ecx);  // 000C6E70 push ecx
            CallAt(c, 0x003C83F1, 0x000C6E76);  // 000C6E71 call 0x003C83F1
            c.eax = R32(c.edi);  // 000C6E76 mov eax, [edi]
            c.edx = c.esp + 0x70u;  // 000C6E78 lea edx, [esp+0x70]
            Push(c, c.edx);  // 000C6E7C push edx
            Push(c, c.eax);  // 000C6E7D push eax
            CallAt(c, 0x003C76F7, 0x000C6E83);  // 000C6E7E call 0x003C76F7
            c.ecx = R32(c.edi);  // 000C6E83 mov ecx, [edi]
            Push(c, 0x1u);  // 000C6E85 push 0x01
            Push(c, 0xBu);  // 000C6E87 push 0x0B
            Push(c, 0x8BECD4u);  // 000C6E89 push 0x8BECD4
            Push(c, c.ecx);  // 000C6E8E push ecx
            CallAt(c, 0x003C8411, 0x000C6E94);  // 000C6E8F call 0x003C8411
            goto loc_000C6F50;  // 000C6E94 jmp 0x000C6F50
        }
        c.edi = R32(c.esp + 0x50u);  // 000C6E99 mov edi, [esp+0x50]
        W32(c.esp + 0xB0u, 0x0u);  // 000C6E9D mov dword ptr [esp+0xB0], 0x00
    }
    c.eax = R32(c.esp + 0xB8u);  // 000C6EA8 mov eax, [esp+0xB8]
    if (int32_t(c.eax) <= 0) goto loc_000C6F95;  // 000C6EB1 jle 0x000C6F95
    c.ecx = c.eax;  // 000C6EB7 mov ecx, eax
    c.ecx = c.ecx - 1u;  // 000C6EB9 dec ecx
    W32(c.esp + 0xB8u, c.ecx);  // 000C6EBA mov [esp+0xB8], ecx
    c.ecx = R32(c.esp + 0x44u);  // 000C6EC1 mov ecx, [esp+0x44]
    c.eax = c.esi - 0x2Cu;  // 000C6EC5 lea eax, [esi-0x2C]
    c.edx = c.eax;  // 000C6EC8 mov edx, eax
    W32(c.edx, c.ecx);  // 000C6ECA mov [edx], ecx
    c.ecx = 0xAC44u;  // 000C6ECC mov ecx, 0xAC44
    W32(c.edx + 0x4u, c.ecx);  // 000C6ED1 mov [edx+0x04], ecx
    c.ecx = 0x2B110u;  // 000C6ED4 mov ecx, 0x2B110
    W32(c.edx + 0x8u, c.ecx);  // 000C6ED9 mov [edx+0x08], ecx
    W32(c.edx + 0xCu, c.edi);  // 000C6EDC mov [edx+0x0C], edi
    W16(c.edx + 0x10u, uint16_t((c.ebp & 0xFFFF)));  // 000C6EDF mov word ptr [edx+0x10], bp
    c.edx = 0u;  // 000C6EE3 xor edx, edx
    W32(c.esp + 0x58u, c.edx);  // 000C6EE5 mov [esp+0x58], edx
    W32(c.esp + 0x5Cu, c.edx);  // 000C6EE9 mov [esp+0x5C], edx
    W32(c.esp + 0x60u, c.edx);  // 000C6EED mov [esp+0x60], edx
    W32(c.esp + 0x64u, c.edx);  // 000C6EF1 mov [esp+0x64], edx
    W32(c.esp + 0x64u, c.eax);  // 000C6EF5 mov [esp+0x64], eax
    c.edi = c.esi - 0x30u;  // 000C6EF9 lea edi, [esi-0x30]
    Push(c, c.edi);  // 000C6EFC push edi
    c.eax = c.esp + 0x5Cu;  // 000C6EFD lea eax, [esp+0x5C]
    W32(c.esp + 0x6Cu, c.edx);  // 000C6F01 mov [esp+0x6C], edx
    Push(c, c.eax);  // 000C6F05 push eax
    W32(c.esp + 0x74u, c.edx);  // 000C6F06 mov [esp+0x74], edx
    W32(c.esp + 0x60u, 0x18u);  // 000C6F0A mov dword ptr [esp+0x60], 0x18
    CallAt(c, 0x003C95A4, 0x000C6F17);  // 000C6F12 call 0x003C95A4
    if (c.eax != 0) goto loc_000C6F80;  // 000C6F19 jnz 0x000C6F80
    c.ecx = R32(c.edi);  // 000C6F1B mov ecx, [edi]
    Push(c, c.eax);  // 000C6F1D push eax
    Push(c, c.ecx);  // 000C6F1E push ecx
    W8(c.ebx, uint8_t(0x6u));  // 000C6F1F mov byte ptr [ebx], 0x06
    CallAt(c, 0x003C7713, 0x000C6F27);  // 000C6F22 call 0x003C7713
    CallAt(c, 0x000C8310, 0x000C6F2C);  // 000C6F27 call 0x000C8310
    W32(c.esp + 0x2Cu, c.eax);  // 000C6F2C mov [esp+0x2C], eax
    CallAt(c, 0x000C8300, 0x000C6F35);  // 000C6F30 call 0x000C8300
    c.edx = R32(c.esp + 0x2Cu);  // 000C6F35 mov edx, [esp+0x2C]
    Push(c, c.edx);  // 000C6F39 push edx
    Push(c, c.eax);  // 000C6F3A push eax
    c.eax = R32(c.edi);  // 000C6F3B mov eax, [edi]
    Push(c, c.eax);  // 000C6F3D push eax
    CallAt(c, 0x003C8AA9, 0x000C6F43);  // 000C6F3E call 0x003C8AA9
    c.edx = R32(c.edi);  // 000C6F43 mov edx, [edi]
    c.ecx = c.esp + 0x70u;  // 000C6F45 lea ecx, [esp+0x70]
    Push(c, c.ecx);  // 000C6F49 push ecx
    Push(c, c.edx);  // 000C6F4A push edx
    CallAt(c, 0x003C76F7, 0x000C6F50);  // 000C6F4B call 0x003C76F7
loc_000C6F50:
    c.edi = R32(c.esp + 0x28u);  // 000C6F50 mov edi, [esp+0x28]
    c.edi = c.edi + 1u;  // 000C6F54 inc edi
    c.ebx = c.ebx + 0xE0u;  // 000C6F55 add ebx, 0xE0
    c.esi = c.esi + 0x6Cu;  // 000C6F5B add esi, 0x6C
    ua = c.ebx; ub = 0x91F60Au;
    W32(c.esp + 0x28u, c.edi);  // 000C6F64 mov [esp+0x28], edi
    if (int32_t(ua) < int32_t(ub)) goto loc_000C69B0;  // 000C6F68 jl 0x000C69B0
    c.eax = c.edi;  // 000C6F6E mov eax, edi
    c.edi = Pop(c);  // 000C6F70 pop edi
    c.esi = Pop(c);  // 000C6F71 pop esi
    c.ebp = Pop(c);  // 000C6F72 pop ebp
    W32(0x8BED00u, c.eax);  // 000C6F73 mov [0x008BED00], eax
    c.ebx = Pop(c);  // 000C6F78 pop ebx
    c.esp = c.esp + 0x88u;  // 000C6F79 add esp, 0x88
    return Ret(c);  // 000C6F7F ret
loc_000C6F80:
    c.ecx = R32(c.esp + 0x28u);  // 000C6F80 mov ecx, [esp+0x28]
    c.edi = Pop(c);  // 000C6F84 pop edi
    c.esi = Pop(c);  // 000C6F85 pop esi
    c.ebp = Pop(c);  // 000C6F86 pop ebp
    W32(0x8BED00u, c.ecx);  // 000C6F87 mov [0x008BED00], ecx
    c.ebx = Pop(c);  // 000C6F8D pop ebx
    c.esp = c.esp + 0x88u;  // 000C6F8E add esp, 0x88
    return Ret(c);  // 000C6F94 ret
loc_000C6F95:
    c.edx = R32(c.esp + 0x28u);  // 000C6F95 mov edx, [esp+0x28]
    c.edi = Pop(c);  // 000C6F99 pop edi
    c.esi = Pop(c);  // 000C6F9A pop esi
    c.ebp = Pop(c);  // 000C6F9B pop ebp
    W32(0x8BED00u, c.edx);  // 000C6F9C mov [0x008BED00], edx
    c.ebx = Pop(c);  // 000C6FA2 pop ebx
    c.esp = c.esp + 0x88u;  // 000C6FA3 add esp, 0x88
    return Ret(c);  // 000C6FA9 ret
}

// Snd_ComputeVoice3DParams (000C88C0)
void Snd_ComputeVoice3DParams(X86Context& c) {
    float fa = 0, fb = 0;
    c.esp = c.esp - 0x18u;  // 000C88C0 sub esp, 0x18
    Push(c, c.esi);  // 000C88C3 push esi
    Push(c, c.edi);  // 000C88C4 push edi
    CallAt(c, 0x000C6390, 0x000C88CA);  // 000C88C5 call 0x000C6390
    c.esi = R32(c.esp + 0x24u);  // 000C88CA mov esi, [esp+0x24]
    x87_push(c, double(F(c.esi + 0x5Cu)));  // 000C88CE fld [esi+0x5C]
    LoadSS(c, 1, R32(c.esi + 0x58u));  // 000C88D1 movss xmm1, dword ptr [esi+0x58]
    LoadSS(c, 0, R32(c.esi + 0x54u));  // 000C88D6 movss xmm0, dword ptr [esi+0x54]
    c.edi = c.eax;  // 000C88DB mov edi, eax
    { uint32_t ea = (uint32_t)(c.edi + 0x5Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Sub(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 000C88DD fsub [edi+0x5C]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.edi + 0x58u);  // 000C88E0 subss xmm1, [edi+0x58]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.edi + 0x54u);  // 000C88E5 subss xmm0, [edi+0x54]
    c.edi = c.edi + 0x8u;  // 000C88EA add edi, 0x08
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<float>(ea) = (float)ST(c, 0); }  // 000C88ED fst [esp+0x10]
    W32(c.esp + 0xCu, c.xmm[1].u[0]);  // 000C88F1 movss [esp+0x0C], xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 000C88F7 fmul [esp+0x10]
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 000C88FB movss [esp+0x08], xmm0
    x87_push(c, double(F(c.esp + 0xCu)));  // 000C8901 fld [esp+0x0C]
    c.xmm[2] = X86Xmm{};  // 000C8905 xorps xmm2, xmm2
    { uint32_t ea = (uint32_t)(c.esp + 0xCu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 000C8908 fmul [esp+0x0C]
    c.ecx = c.esp + 0x8u;  // 000C890C lea ecx, [esp+0x08]
    c.eax = c.ecx;  // 000C8910 mov eax, ecx
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 000C8912 movss [esp+0x14], xmm0
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, X87Add(d, s)); x87_pop(c); }  // 000C8918 faddp st1, st0
    W32(c.esp + 0x18u, c.xmm[1].u[0]);  // 000C891A movss [esp+0x18], xmm1
    x87_push(c, double(F(c.esp + 0x8u)));  // 000C8920 fld [esp+0x08]
    W32(c.esp + 0x1Cu, c.xmm[2].u[0]);  // 000C8924 movss [esp+0x1C], xmm2
    { uint32_t ea = (uint32_t)(c.esp + 0x8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 000C892A fmul [esp+0x08]
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, X87Add(d, s)); x87_pop(c); }  // 000C892E faddp st1, st0
    { ST(c, 0) = x87_prec(c, std::sqrt(ST(c, 0))); }  // 000C8930 fsqrt
    FstpF(c, c.esp + 0x24u);  // 000C8932 fstp [esp+0x24]
    CallAt(c, 0x000C7EA0, 0x000C893B);  // 000C8936 call 0x000C7EA0
    c.ecx = c.esp + 0x14u;  // 000C893B lea ecx, [esp+0x14]
    c.eax = c.ecx;  // 000C893F mov eax, ecx
    CallAt(c, 0x000C7EA0, 0x000C8946);  // 000C8941 call 0x000C7EA0
    LoadSS(c, 0, R32(c.esp + 0x1Cu));  // 000C8946 movss xmm0, dword ptr [esp+0x1C]
    LoadSS(c, 1, R32(c.esp + 0x18u));  // 000C894C movss xmm1, dword ptr [esp+0x18]
    LoadSS(c, 4, R32(0x91F66Cu));  // 000C8952 movss xmm4, dword ptr [0x0091F66C]
    LoadSS(c, 3, R32(0x91F660u));  // 000C895A movss xmm3, dword ptr [0x0091F660]
    LoadSS(c, 5, R32(0x91F654u));  // 000C8962 movss xmm5, dword ptr [0x0091F654]
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[0].f[0]);  // 000C896A mulss xmm4, xmm0
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[1].f[0]);  // 000C896E mulss xmm3, xmm1
    c.xmm[4].f[0] = AddSS(c.xmm[4].f[0], c.xmm[3].f[0]);  // 000C8972 addss xmm4, xmm3
    LoadSS(c, 3, R32(c.esp + 0x14u));  // 000C8976 movss xmm3, dword ptr [esp+0x14]
    c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], c.xmm[3].f[0]);  // 000C897C mulss xmm5, xmm3
    c.xmm[4].f[0] = AddSS(c.xmm[4].f[0], c.xmm[5].f[0]);  // 000C8980 addss xmm4, xmm5
    W32(c.esp + 0x14u, c.xmm[4].u[0]);  // 000C8984 movss [esp+0x14], xmm4
    LoadSS(c, 4, R32(0x91F670u));  // 000C898A movss xmm4, dword ptr [0x0091F670]
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[0].f[0]);  // 000C8992 mulss xmm4, xmm0
    LoadSS(c, 0, R32(0x91F664u));  // 000C8996 movss xmm0, dword ptr [0x0091F664]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 000C899E mulss xmm0, xmm1
    c.xmm[4].f[0] = AddSS(c.xmm[4].f[0], c.xmm[0].f[0]);  // 000C89A2 addss xmm4, xmm0
    LoadSS(c, 0, R32(0x91F658u));  // 000C89A6 movss xmm0, dword ptr [0x0091F658]
    c.ecx = c.esp + 0x14u;  // 000C89AE lea ecx, [esp+0x14]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 000C89B2 mulss xmm0, xmm3
    c.xmm[4].f[0] = AddSS(c.xmm[4].f[0], c.xmm[0].f[0]);  // 000C89B6 addss xmm4, xmm0
    c.eax = c.ecx;  // 000C89BA mov eax, ecx
    W32(c.esp + 0x18u, c.xmm[4].u[0]);  // 000C89BC movss [esp+0x18], xmm4
    W32(c.esp + 0x1Cu, c.xmm[2].u[0]);  // 000C89C2 movss [esp+0x1C], xmm2
    CallAt(c, 0x000C7EA0, 0x000C89CD);  // 000C89C8 call 0x000C7EA0
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 000C89CD movss xmm0, dword ptr [esp+0x14]
    c.xmm[1] = c.xmm[2];  // 000C89D3 movaps xmm1, xmm2
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x18u);  // 000C89D6 subss xmm1, [esp+0x18]
    CallAt(c, 0x000C8090, 0x000C89E1);  // 000C89DC call 0x000C8090
    W32(c.esi + 0xD4u, c.xmm[0].u[0]);  // 000C89E1 movss [esi+0xD4], xmm0
    LoadSS(c, 2, R32(c.esi + 0x6Cu));  // 000C89E9 movss xmm2, dword ptr [esi+0x6C]
    LoadSS(c, 0, R32(0x83EB94u));  // 000C89EE movss xmm0, dword ptr [0x0083EB94]
    fa = c.xmm[0].f[0]; fb = c.xmm[2].f[0];
    LoadSS(c, 1, R32(c.esi + 0x70u));  // 000C89F9 movss xmm1, dword ptr [esi+0x70]
    if (fa > fb) {  // 000C89FE jbe 0x000C8A03
        c.xmm[2] = c.xmm[0];  // 000C8A00 movaps xmm2, xmm0
    }
    if (c.xmm[2].f[0] >= c.xmm[1].f[0]) {  // 000C8A06 jb 0x000C8A0F
        c.xmm[1] = c.xmm[2];  // 000C8A08 movaps xmm1, xmm2
        c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 000C8A0B addss xmm1, xmm0
    }
    LoadSS(c, 0, R32(c.esp + 0x24u));  // 000C8A0F movss xmm0, dword ptr [esp+0x24]
    if (c.xmm[2].f[0] > c.xmm[0].f[0]) {  // 000C8A18 jbe 0x000C8A1D
        c.xmm[0] = c.xmm[2];  // 000C8A1A movaps xmm0, xmm2
    }
    if (c.xmm[0].f[0] > c.xmm[1].f[0]) {  // 000C8A20 jbe 0x000C8A25
        c.xmm[0] = c.xmm[1];  // 000C8A22 movaps xmm0, xmm1
    }
    LoadSS(c, 7, R32(0x83EB20u));  // 000C8A25 movss xmm7, dword ptr [0x0083EB20]
    LoadSS(c, 4, R32(c.esp + 0x10u));  // 000C8A2D movss xmm4, dword ptr [esp+0x10]
    LoadSS(c, 5, R32(c.esp + 0xCu));  // 000C8A33 movss xmm5, dword ptr [esp+0x0C]
    LoadSS(c, 6, R32(c.esp + 0x8u));  // 000C8A39 movss xmm6, dword ptr [esp+0x08]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[2].f[0];  // 000C8A3F subss xmm0, xmm2
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[2].f[0];  // 000C8A43 subss xmm1, xmm2
    LoadSS(c, 2, R32(c.esi + 0x64u));  // 000C8A47 movss xmm2, dword ptr [esi+0x64]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.edi + 0x5Cu);  // 000C8A4C subss xmm2, [edi+0x5C]
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[1].f[0];  // 000C8A51 divss xmm0, xmm1
    LoadSS(c, 1, R32(c.esi + 0x60u));  // 000C8A55 movss xmm1, dword ptr [esi+0x60]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.edi + 0x58u);  // 000C8A5A subss xmm1, [edi+0x58]
    c.xmm[3] = c.xmm[7];  // 000C8A5F movaps xmm3, xmm7
    c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[0].f[0];  // 000C8A62 subss xmm3, xmm0
    LoadSS(c, 0, R32(c.esi + 0x68u));  // 000C8A66 movss xmm0, dword ptr [esi+0x68]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.edi + 0x60u);  // 000C8A6B subss xmm0, [edi+0x60]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 000C8A70 mulss xmm0, xmm4
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[5].f[0]);  // 000C8A74 mulss xmm2, xmm5
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 000C8A78 addss xmm0, xmm2
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[6].f[0]);  // 000C8A7C mulss xmm1, xmm6
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 000C8A80 addss xmm0, xmm1
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esi + 0x74u));  // 000C8A84 mulss xmm0, [esi+0x74]
    LoadSS(c, 1, R32(0x7CE6B8u));  // 000C8A89 movss xmm1, dword ptr [0x007CE6B8]
    if (!(c.xmm[0].f[0] >= c.xmm[1].f[0])) {  // 000C8A94 jnb 0x000C8AA3
        LoadSS(c, 1, R32(0x7CE6B4u));  // 000C8A96 movss xmm1, dword ptr [0x007CE6B4]
        if (!(c.xmm[1].f[0] >= c.xmm[0].f[0])) goto loc_000C8AA6;  // 000C8AA1 jb 0x000C8AA6
    }
    c.xmm[0] = c.xmm[1];  // 000C8AA3 movaps xmm0, xmm1
loc_000C8AA6:
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x7CE6B0u));  // 000C8AA6 mulss xmm0, [0x007CE6B0]
    c.xmm[7].f[0] = c.xmm[7].f[0] - c.xmm[0].f[0];  // 000C8AAE subss xmm7, xmm0
    W32(c.esi + 0xD0u, c.xmm[7].u[0]);  // 000C8AB2 movss [esi+0xD0], xmm7
    c.xmm[2] = c.xmm[4];  // 000C8ABA movaps xmm2, xmm4
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(0x8BD680u);  // 000C8ABD subss xmm2, [0x008BD680]
    c.xmm[7] = c.xmm[2];  // 000C8AC5 movaps xmm7, xmm2
    c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], c.xmm[2].f[0]);  // 000C8AC8 mulss xmm7, xmm2
    c.xmm[1] = c.xmm[5];  // 000C8ACC movaps xmm1, xmm5
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(0x8BD67Cu);  // 000C8ACF subss xmm1, [0x008BD67C]
    c.xmm[2] = c.xmm[1];  // 000C8AD7 movaps xmm2, xmm1
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 000C8ADA mulss xmm2, xmm1
    c.xmm[0] = c.xmm[6];  // 000C8ADE movaps xmm0, xmm6
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x8BD678u);  // 000C8AE1 subss xmm0, [0x008BD678]
    c.xmm[1] = c.xmm[0];  // 000C8AE9 movaps xmm1, xmm0
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 000C8AEC mulss xmm1, xmm0
    c.xmm[7].f[0] = AddSS(c.xmm[7].f[0], c.xmm[2].f[0]);  // 000C8AF0 addss xmm7, xmm2
    LoadSS(c, 2, R32(0x83EB94u));  // 000C8AF4 movss xmm2, dword ptr [0x0083EB94]
    c.xmm[7].f[0] = AddSS(c.xmm[7].f[0], c.xmm[1].f[0]);  // 000C8AFC addss xmm7, xmm1
    LoadSS(c, 1, R32(0x83EB20u));  // 000C8B00 movss xmm1, dword ptr [0x0083EB20]
    c.xmm[7].f[0] = AddSS(c.xmm[7].f[0], c.xmm[2].f[0]);  // 000C8B08 addss xmm7, xmm2
    c.xmm[0] = c.xmm[3];  // 000C8B0C movaps xmm0, xmm3
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[7].f[0];  // 000C8B0F divss xmm0, xmm7
    fa = c.xmm[0].f[0]; fb = c.xmm[1].f[0];
    W32(c.esi + 0xD8u, c.xmm[0].u[0]);  // 000C8B16 movss [esi+0xD8], xmm0
    if (fa > fb) {  // 000C8B1E jbe 0x000C8B28
        W32(c.esi + 0xD8u, c.xmm[1].u[0]);  // 000C8B20 movss [esi+0xD8], xmm1
    }
    c.xmm[0] = X86Xmm{};  // 000C8B28 xorps xmm0, xmm0
    if (c.xmm[0].f[0] > F(c.esi + 0xD8u)) {  // 000C8B32 jbe 0x000C8B3C
        W32(c.esi + 0xD8u, c.xmm[0].u[0]);  // 000C8B34 movss [esi+0xD8], xmm0
    }
    LoadSS(c, 7, R32(0x83EB24u));  // 000C8B3C movss xmm7, dword ptr [0x0083EB24]
    LoadSS(c, 0, R32(c.esi + 0xD8u));  // 000C8B44 movss xmm0, dword ptr [esi+0xD8]
    if (c.xmm[7].f[0] > c.xmm[0].f[0]) {  // 000C8B4F jbe 0x000C8B5B
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EAF4u));  // 000C8B51 mulss xmm0, [0x0083EAF4]
        goto loc_000C8B63;  // 000C8B59 jmp 0x000C8B63
    }
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 000C8B5B addss xmm0, xmm1
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[7].f[0]);  // 000C8B5F mulss xmm0, xmm7
loc_000C8B63:
    W32(c.esi + 0xD8u, c.xmm[0].u[0]);  // 000C8B63 movss [esi+0xD8], xmm0
    c.xmm[4].f[0] = c.xmm[4].f[0] - F(0x8BD6A0u);  // 000C8B6B subss xmm4, [0x008BD6A0]
    c.xmm[5].f[0] = c.xmm[5].f[0] - F(0x8BD69Cu);  // 000C8B73 subss xmm5, [0x008BD69C]
    c.xmm[6].f[0] = c.xmm[6].f[0] - F(0x8BD698u);  // 000C8B7B subss xmm6, [0x008BD698]
    c.xmm[0] = c.xmm[4];  // 000C8B83 movaps xmm0, xmm4
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 000C8B86 mulss xmm0, xmm4
    c.xmm[4] = c.xmm[5];  // 000C8B8A movaps xmm4, xmm5
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[5].f[0]);  // 000C8B8D mulss xmm4, xmm5
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 000C8B91 addss xmm0, xmm4
    c.xmm[4] = c.xmm[6];  // 000C8B95 movaps xmm4, xmm6
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[6].f[0]);  // 000C8B98 mulss xmm4, xmm6
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 000C8B9C addss xmm0, xmm4
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 000C8BA0 addss xmm0, xmm2
    c.xmm[3].f[0] = c.xmm[3].f[0] / c.xmm[0].f[0];  // 000C8BA4 divss xmm3, xmm0
    fa = c.xmm[3].f[0]; fb = c.xmm[1].f[0];
    W32(c.esi + 0xDCu, c.xmm[3].u[0]);  // 000C8BAB movss [esi+0xDC], xmm3
    if (fa > fb) {  // 000C8BB3 jbe 0x000C8BBD
        W32(c.esi + 0xDCu, c.xmm[1].u[0]);  // 000C8BB5 movss [esi+0xDC], xmm1
    }
    c.xmm[0] = X86Xmm{};  // 000C8BBD xorps xmm0, xmm0
    if (c.xmm[0].f[0] > F(c.esi + 0xDCu)) {  // 000C8BC7 jbe 0x000C8BD1
        W32(c.esi + 0xDCu, c.xmm[0].u[0]);  // 000C8BC9 movss [esi+0xDC], xmm0
    }
    LoadSS(c, 0, R32(c.esi + 0xDCu));  // 000C8BD1 movss xmm0, dword ptr [esi+0xDC]
    if (c.xmm[7].f[0] > c.xmm[0].f[0]) {  // 000C8BDC jbe 0x000C8BF4
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EAF4u));  // 000C8BDE mulss xmm0, [0x0083EAF4]
        c.edi = Pop(c);  // 000C8BE6 pop edi
        W32(c.esi + 0xDCu, c.xmm[0].u[0]);  // 000C8BE7 movss [esi+0xDC], xmm0
        c.esi = Pop(c);  // 000C8BEF pop esi
        c.esp = c.esp + 0x18u;  // 000C8BF0 add esp, 0x18
        return Ret(c);  // 000C8BF3 ret
    }
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 000C8BF4 addss xmm0, xmm1
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[7].f[0]);  // 000C8BF8 mulss xmm0, xmm7
    c.edi = Pop(c);  // 000C8BFC pop edi
    W32(c.esi + 0xDCu, c.xmm[0].u[0]);  // 000C8BFD movss [esi+0xDC], xmm0
    c.esi = Pop(c);  // 000C8C05 pop esi
    c.esp = c.esp + 0x18u;  // 000C8C06 add esp, 0x18
    return Ret(c);  // 000C8C09 ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(000C68D0) { decomp::exact::SndSys_CreateVoiceBuffers(ctx); }
DECOMP_FUNC(000C88C0) { decomp::exact::Snd_ComputeVoice3DParams(ctx); }
