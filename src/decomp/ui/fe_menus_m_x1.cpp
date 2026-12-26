// ui/fe_menus: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// LiveMenu_Construct_223E80 (00223E80): as MENU_CTOR(00223E80, decomp::LiveMenu_Construct(self, owner, 0x0083C8E0, 9, false)) was
void LiveMenu_Construct_223E80(X86Context& c) {
    Push(c, c.ebx);  // 00223E80 push ebx
    Push(c, c.esi);  // 00223E81 push esi
    Push(c, c.edi);  // 00223E82 push edi
    c.ebx = 0u;  // 00223E83 xor ebx, ebx
    Push(c, c.ebx);  // 00223E85 push ebx
    Push(c, 0x8u);  // 00223E86 push 0x08
    Push(c, 0xF0u);  // 00223E88 push 0xF0
    Push(c, 0x140u);  // 00223E8D push 0x140
    c.esi = c.ecx;  // 00223E92 mov esi, ecx
    Push(c, c.eax);  // 00223E94 push eax
    c.edi = 0x3u;  // 00223E95 mov edi, 0x03
    CallAt(c, 0x00315210, 0x00223E9F);  // 00223E9A call 0x00315210
    c.edi = Pop(c);  // 00223E9F pop edi
    W8(c.esi + 0x40u, uint8_t((c.ebx & 0xFF)));  // 00223EA0 mov byte ptr [esi+0x40], bl
    W32(c.esi + 0x44u, c.ebx);  // 00223EA3 mov [esi+0x44], ebx
    W8(c.esi + 0x48u, uint8_t((c.ebx & 0xFF)));  // 00223EA6 mov byte ptr [esi+0x48], bl
    W8(c.esi + 0x49u, uint8_t((c.ebx & 0xFF)));  // 00223EA9 mov byte ptr [esi+0x49], bl
    W32(c.esi + 0x34u, c.ebx);  // 00223EAC mov [esi+0x34], ebx
    W32(c.esi + 0x38u, c.ebx);  // 00223EAF mov [esi+0x38], ebx
    W32(c.esi, 0x83C8E0u);  // 00223EB2 mov dword ptr [esi], 0x83C8E0
    W32(c.esi + 0x3Cu, 0xFFFFFFFFu);  // 00223EB8 mov dword ptr [esi+0x3C], 0xFFFFFFFF
    W8(c.esi + 0x33u, uint8_t(0x9u));  // 00223EBF mov byte ptr [esi+0x33], 0x09
    c.eax = c.esi;  // 00223EC3 mov eax, esi
    c.esi = Pop(c);  // 00223EC5 pop esi
    c.ebx = Pop(c);  // 00223EC6 pop ebx
    return Ret(c);  // 00223EC7 ret
}

// PauseMenu_OnDown_313C80 (00313C80): as FE_HANDLER(00313C80, PauseMenu_OnDown(ctx.ecx)) was
void PauseMenu_OnDown_313C80(X86Context& c) {
    Push(c, c.esi);  // 00313C80 push esi
    c.esi = c.ecx;  // 00313C81 mov esi, ecx
    c.eax = R32(c.esi);  // 00313C83 mov eax, [esi]
    Push(c, c.edi);  // 00313C85 push edi
    c.edi = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x22u)))));  // 00313C86 movsx edi, word ptr [esi+0x22]
    CallAt(c, R32(c.eax + 0xB4u), 0x00313C90);  // 00313C8A call [eax+0xB4]
    if (c.edi == 0x4u) {  // 00313C93 jnz 0x00313CAA
        c.edx = R32(c.esi);  // 00313C95 mov edx, [esi]
        Push(c, 0x1u);  // 00313C97 push 0x01
        Push(c, 0x0u);  // 00313C99 push 0x00
        c.ecx = c.esi;  // 00313C9B mov ecx, esi
        CallAt(c, R32(c.edx + 0x88u), 0x00313CA3);  // 00313C9D call [edx+0x88]
        c.eax = R32(c.esi);  // 00313CA3 mov eax, [esi]
        c.ecx = c.esi;  // 00313CA5 mov ecx, esi
        CallAt(c, R32(c.eax + 0x10u), 0x00313CAA);  // 00313CA7 call [eax+0x10]
    }
    c.edi = Pop(c);  // 00313CAA pop edi
    c.esi = Pop(c);  // 00313CAB pop esi
    return Ret(c, 0x4);  // 00313CAC ret 0x04
}

// PauseMenu_OnUp_313CB0 (00313CB0): as FE_HANDLER(00313CB0, PauseMenu_OnUp(ctx.ecx)) was
void PauseMenu_OnUp_313CB0(X86Context& c) {
    Push(c, c.esi);  // 00313CB0 push esi
    c.esi = c.ecx;  // 00313CB1 mov esi, ecx
    c.eax = R32(c.esi);  // 00313CB3 mov eax, [esi]
    Push(c, c.edi);  // 00313CB5 push edi
    c.edi = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x22u)))));  // 00313CB6 movsx edi, word ptr [esi+0x22]
    CallAt(c, R32(c.eax + 0xB0u), 0x00313CC0);  // 00313CBA call [eax+0xB0]
    if (c.edi == 0) {  // 00313CC2 jnz 0x00313CD9
        c.edx = R32(c.esi);  // 00313CC4 mov edx, [esi]
        Push(c, 0x1u);  // 00313CC6 push 0x01
        Push(c, 0x4u);  // 00313CC8 push 0x04
        c.ecx = c.esi;  // 00313CCA mov ecx, esi
        CallAt(c, R32(c.edx + 0x88u), 0x00313CD2);  // 00313CCC call [edx+0x88]
        c.eax = R32(c.esi);  // 00313CD2 mov eax, [esi]
        c.ecx = c.esi;  // 00313CD4 mov ecx, esi
        CallAt(c, R32(c.eax + 0x10u), 0x00313CD9);  // 00313CD6 call [eax+0x10]
    }
    c.edi = Pop(c);  // 00313CD9 pop edi
    c.esi = Pop(c);  // 00313CDA pop esi
    return Ret(c, 0x4);  // 00313CDB ret 0x04
}

// MissionSuccessFailMenu_Construct_330820 (00330820): as MENU_CTOR(00330820, decomp::MissionSuccessFailMenu_Construct(self, owner)) was
void MissionSuccessFailMenu_Construct_330820(X86Context& c) {
    Push(c, c.ebx);  // 00330820 push ebx
    Push(c, c.esi);  // 00330821 push esi
    Push(c, c.edi);  // 00330822 push edi
    c.ebx = 0u;  // 00330823 xor ebx, ebx
    Push(c, c.ebx);  // 00330825 push ebx
    Push(c, 0x8u);  // 00330826 push 0x08
    Push(c, 0xF0u);  // 00330828 push 0xF0
    Push(c, 0x140u);  // 0033082D push 0x140
    c.esi = c.ecx;  // 00330832 mov esi, ecx
    Push(c, c.eax);  // 00330834 push eax
    c.edi = 0x3u;  // 00330835 mov edi, 0x03
    CallAt(c, 0x00315210, 0x0033083F);  // 0033083A call 0x00315210
    c.edi = c.esi + 0x60u;  // 0033083F lea edi, [esi+0x60]
    Push(c, c.edi);  // 00330842 push edi
    W32(c.esi, 0x828D18u);  // 00330843 mov dword ptr [esi], 0x828D18
    W8(c.esi + 0x33u, uint8_t((c.ebx & 0xFF)));  // 00330849 mov byte ptr [esi+0x33], bl
    W32(c.esi + 0x34u, c.ebx);  // 0033084C mov [esi+0x34], ebx
    W32(c.esi + 0x38u, c.ebx);  // 0033084F mov [esi+0x38], ebx
    W32(c.esi + 0x58u, c.ebx);  // 00330852 mov [esi+0x58], ebx
    W8(c.esi + 0x5Cu, uint8_t((c.ebx & 0xFF)));  // 00330855 mov byte ptr [esi+0x5C], bl
    W32(c.esi + 0x3Cu, c.ebx);  // 00330858 mov [esi+0x3C], ebx
    W8(c.esi + 0x54u, uint8_t((c.ebx & 0xFF)));  // 0033085B mov byte ptr [esi+0x54], bl
    W8(c.esi + 0x5Du, uint8_t((c.ebx & 0xFF)));  // 0033085E mov byte ptr [esi+0x5D], bl
    W8(c.esi + 0x55u, uint8_t(0x1u));  // 00330861 mov byte ptr [esi+0x55], 0x01
    CallAt(c, 0x0005DDB0, 0x0033086A);  // 00330865 call 0x0005DDB0
    Push(c, 0x43F00000u);  // 0033086A push 0x43F00000
    Push(c, 0x44200000u);  // 0033086F push 0x44200000
    Push(c, c.ebx);  // 00330874 push ebx
    Push(c, c.ebx);  // 00330875 push ebx
    Push(c, c.edi);  // 00330876 push edi
    CallAt(c, 0x0005DED0, 0x0033087C);  // 00330877 call 0x0005DED0
    Push(c, 0x43960000u);  // 0033087C push 0x43960000
    Push(c, c.edi);  // 00330881 push edi
    CallAt(c, 0x0005DF20, 0x00330887);  // 00330882 call 0x0005DF20
    Push(c, 0xFF000000u);  // 00330887 push 0xFF000000
    Push(c, c.edi);  // 0033088C push edi
    CallAt(c, 0x0005DEB0, 0x00330892);  // 0033088D call 0x0005DEB0
    c.esp = c.esp + 0x28u;  // 00330892 add esp, 0x28
    c.edi = Pop(c);  // 00330895 pop edi
    c.eax = c.esi;  // 00330896 mov eax, esi
    c.esi = Pop(c);  // 00330898 pop esi
    c.ebx = Pop(c);  // 00330899 pop ebx
    return Ret(c);  // 0033089A ret
}

// LoadMaubeugeMenu_Construct_330E80 (00330E80): as MENU_CTOR(00330E80, decomp::LoadMaubeugeMenu_Construct(self, owner)) was
void LoadMaubeugeMenu_Construct_330E80(X86Context& c) {
    Push(c, c.ebx);  // 00330E80 push ebx
    Push(c, c.esi);  // 00330E81 push esi
    Push(c, c.edi);  // 00330E82 push edi
    c.ebx = 0u;  // 00330E83 xor ebx, ebx
    Push(c, c.ebx);  // 00330E85 push ebx
    Push(c, 0x8u);  // 00330E86 push 0x08
    Push(c, 0xF0u);  // 00330E88 push 0xF0
    Push(c, 0x140u);  // 00330E8D push 0x140
    c.esi = c.ecx;  // 00330E92 mov esi, ecx
    Push(c, c.eax);  // 00330E94 push eax
    c.edi = 0u;  // 00330E95 xor edi, edi
    CallAt(c, 0x00315210, 0x00330E9C);  // 00330E97 call 0x00315210
    c.edi = Pop(c);  // 00330E9C pop edi
    W8(c.esi + 0x33u, uint8_t((c.ebx & 0xFF)));  // 00330E9D mov byte ptr [esi+0x33], bl
    W32(c.esi + 0x34u, c.ebx);  // 00330EA0 mov [esi+0x34], ebx
    W8(c.esi + 0x38u, uint8_t((c.ebx & 0xFF)));  // 00330EA3 mov byte ptr [esi+0x38], bl
    W32(c.esi + 0x3Cu, c.ebx);  // 00330EA6 mov [esi+0x3C], ebx
    W32(c.esi + 0x40u, c.ebx);  // 00330EA9 mov [esi+0x40], ebx
    W32(c.esi, 0x8295A0u);  // 00330EAC mov dword ptr [esi], 0x8295A0
    c.eax = c.esi;  // 00330EB2 mov eax, esi
    c.esi = Pop(c);  // 00330EB4 pop esi
    c.ebx = Pop(c);  // 00330EB5 pop ebx
    return Ret(c);  // 00330EB6 ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(00223E80) { decomp::exact::LiveMenu_Construct_223E80(ctx); }
DECOMP_FUNC(00313C80) { decomp::exact::PauseMenu_OnDown_313C80(ctx); }
DECOMP_FUNC(00313CB0) { decomp::exact::PauseMenu_OnUp_313CB0(ctx); }
DECOMP_FUNC(00330820) { decomp::exact::MissionSuccessFailMenu_Construct_330820(ctx); }
DECOMP_FUNC(00330E80) { decomp::exact::LoadMaubeugeMenu_Construct_330E80(ctx); }
