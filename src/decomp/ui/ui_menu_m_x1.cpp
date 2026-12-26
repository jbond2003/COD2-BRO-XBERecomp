// ui/ui_menu: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// MainMenu_Construct_3312F0 (003312F0): as MENU_CTOR(003312F0, decomp::MainMenu_Construct(self, owner, 0x00829B80)) was
void MainMenu_Construct_3312F0(X86Context& c) {
    Push(c, c.ebx);  // 003312F0 push ebx
    Push(c, c.esi);  // 003312F1 push esi
    Push(c, c.edi);  // 003312F2 push edi
    c.ebx = 0u;  // 003312F3 xor ebx, ebx
    Push(c, c.ebx);  // 003312F5 push ebx
    Push(c, 0x8u);  // 003312F6 push 0x08
    Push(c, 0xF0u);  // 003312F8 push 0xF0
    Push(c, 0x140u);  // 003312FD push 0x140
    c.esi = c.ecx;  // 00331302 mov esi, ecx
    Push(c, c.eax);  // 00331304 push eax
    c.edi = 0x5u;  // 00331305 mov edi, 0x05
    CallAt(c, 0x00315210, 0x0033130F);  // 0033130A call 0x00315210
    c.xmm[0] = X86Xmm{};  // 0033130F xorps xmm0, xmm0
    c.edi = Pop(c);  // 00331312 pop edi
    W32(c.esi + 0x34u, c.ebx);  // 00331313 mov [esi+0x34], ebx
    W32(c.esi + 0x38u, c.ebx);  // 00331316 mov [esi+0x38], ebx
    W32(c.esi + 0x3Cu, c.ebx);  // 00331319 mov [esi+0x3C], ebx
    W8(c.esi + 0x44u, uint8_t((c.ebx & 0xFF)));  // 0033131C mov byte ptr [esi+0x44], bl
    W32(c.esi + 0x48u, c.ebx);  // 0033131F mov [esi+0x48], ebx
    W32(c.esi, 0x829B80u);  // 00331322 mov dword ptr [esi], 0x829B80
    W8(c.esi + 0x33u, uint8_t(0x5u));  // 00331328 mov byte ptr [esi+0x33], 0x05
    W32(c.esi + 0x40u, c.xmm[0].u[0]);  // 0033132C movss [esi+0x40], xmm0
    c.eax = c.esi;  // 00331331 mov eax, esi
    c.esi = Pop(c);  // 00331333 pop esi
    c.ebx = Pop(c);  // 00331334 pop ebx
    return Ret(c);  // 00331335 ret
}

// UIDialog_Construct_331920 (00331920): as MENU_CTOR(00331920, decomp::UIDialog_Construct(self, owner)) was
void UIDialog_Construct_331920(X86Context& c) {
    Push(c, c.ebx);  // 00331920 push ebx
    Push(c, c.ebp);  // 00331921 push ebp
    Push(c, c.esi);  // 00331922 push esi
    Push(c, c.edi);  // 00331923 push edi
    c.ebx = 0u;  // 00331924 xor ebx, ebx
    Push(c, c.ebx);  // 00331926 push ebx
    Push(c, 0x8u);  // 00331927 push 0x08
    Push(c, c.ebx);  // 00331929 push ebx
    Push(c, c.ebx);  // 0033192A push ebx
    c.esi = c.ecx;  // 0033192B mov esi, ecx
    Push(c, c.eax);  // 0033192D push eax
    c.edi = 0x3u;  // 0033192E mov edi, 0x03
    CallAt(c, 0x00315210, 0x00331938);  // 00331933 call 0x00315210
    Push(c, c.ebx);  // 00331938 push ebx
    c.ecx = c.esi + 0x4Cu;  // 00331939 lea ecx, [esi+0x4C]
    W32(c.esi, 0x829D48u);  // 0033193C mov dword ptr [esi], 0x829D48
    CallAt(c, 0x0011D5D0, 0x00331947);  // 00331942 call 0x0011D5D0
    Push(c, c.ebx);  // 00331947 push ebx
    c.ecx = c.esi + 0x50u;  // 00331948 lea ecx, [esi+0x50]
    CallAt(c, 0x0011D5D0, 0x00331950);  // 0033194B call 0x0011D5D0
    W8(c.esi + 0x33u, uint8_t(0x3u));  // 00331950 mov byte ptr [esi+0x33], 0x03
    c.ebp = 0u;  // 00331954 xor ebp, ebp
loc_00331956:
    Push(c, 0x18u);  // 00331956 push 0x18
    CallAt(c, 0x00042C10, 0x0033195D);  // 00331958 call 0x00042C10
    c.edi = c.eax;  // 0033195D mov edi, eax
    c.esp = c.esp + 0x4u;  // 0033195F add esp, 0x04
    if (c.edi != c.ebx) {  // 00331964 jz 0x0033197A
        Push(c, 0x1u);  // 00331966 push 0x01
        Push(c, c.esi);  // 00331968 push esi
        Push(c, 0x82DFEBu);  // 00331969 push 0x82DFEB
        c.eax = 0x8u;  // 0033196E mov eax, 0x08
        CallAt(c, 0x0032A7E0, 0x00331978);  // 00331973 call 0x0032A7E0
        goto loc_0033197C;  // 00331978 jmp 0x0033197C
    }
    c.eax = 0u;  // 0033197A xor eax, eax
loc_0033197C:
    c.ecx = R32(c.esi + 0x4u);  // 0033197C mov ecx, [esi+0x04]
    W32(c.ecx + c.ebp * 1, c.eax);  // 0033197F mov [ecx+ebp*1], eax
    c.ebp = c.ebp + 0x4u;  // 00331982 add ebp, 0x04
    if (int32_t(c.ebp) < int32_t(0xCu)) goto loc_00331956;  // 00331988 jl 0x00331956
    c.edi = 0u;  // 0033198A xor edi, edi
    if (int16_t(uint32_t(R16(c.esi + 0x26u))) <= int16_t((c.ebx & 0xFFFF))) goto loc_003319AB;  // 00331990 jle 0x003319AB
loc_00331992:
    c.edx = R32(c.esi + 0x4u);  // 00331992 mov edx, [esi+0x04]
    c.ecx = R32(c.edx + c.edi * 4);  // 00331995 mov ecx, [edx+edi*4]
    c.eax = R32(c.ecx);  // 00331998 mov eax, [ecx]
    Push(c, 0x3F19999Au);  // 0033199A push 0x3F19999A
    CallAt(c, R32(c.eax + 0x5Cu), 0x003319A2);  // 0033199F call [eax+0x5C]
    c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x26u)))));  // 003319A2 movsx ecx, word ptr [esi+0x26]
    c.edi = c.edi + 1u;  // 003319A6 inc edi
    if (int32_t(c.edi) < int32_t(c.ecx)) goto loc_00331992;  // 003319A9 jl 0x00331992
loc_003319AB:
    LoadSS(c, 0, R32(0x83EB34u));  // 003319AB movss xmm0, dword ptr [0x0083EB34]
    W8(c.esi + 0x2Au, uint8_t(uint32_t(R8(c.esi + 0x2Au)) | 0x40u));  // 003319B3 or byte ptr [esi+0x2A], 0x40
    c.edi = Pop(c);  // 003319B7 pop edi
    W32(c.esi + 0x34u, c.ebx);  // 003319B8 mov [esi+0x34], ebx
    W8(c.esi + 0x58u, uint8_t((c.ebx & 0xFF)));  // 003319BB mov byte ptr [esi+0x58], bl
    W8(c.esi + 0x59u, uint8_t((c.ebx & 0xFF)));  // 003319BE mov byte ptr [esi+0x59], bl
    W32(c.esi + 0x44u, c.ebx);  // 003319C1 mov [esi+0x44], ebx
    W32(c.esi + 0x48u, c.ebx);  // 003319C4 mov [esi+0x48], ebx
    W8(c.esi + 0x5Au, uint8_t((c.ebx & 0xFF)));  // 003319C7 mov byte ptr [esi+0x5A], bl
    W32(c.esi + 0x54u, c.xmm[0].u[0]);  // 003319CA movss [esi+0x54], xmm0
    c.eax = c.esi;  // 003319CF mov eax, esi
    c.esi = Pop(c);  // 003319D1 pop esi
    c.ebp = Pop(c);  // 003319D2 pop ebp
    c.ebx = Pop(c);  // 003319D3 pop ebx
    return Ret(c);  // 003319D4 ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(003312F0) { decomp::exact::MainMenu_Construct_3312F0(ctx); }
DECOMP_FUNC(00331920) { decomp::exact::UIDialog_Construct_331920(ctx); }
