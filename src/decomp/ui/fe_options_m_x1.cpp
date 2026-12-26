// ui/fe_options: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// GameplayMenu_OnUp_126B0 (000126B0): as FE_HANDLER(000126B0, GameplayMenu_OnUp(ctx.ecx)) was
void GameplayMenu_OnUp_126B0(X86Context& c) {
    Push(c, c.ebx);  // 000126B0 push ebx
    c.ebx = c.ecx;  // 000126B1 mov ebx, ecx
    c.eax = R32(c.ebx);  // 000126B3 mov eax, [ebx]
    CallAt(c, R32(c.eax + 0xB0u), 0x000126BB);  // 000126B5 call [eax+0xB0]
    CallAt(c, 0x0030E390, 0x000126C0);  // 000126BB call 0x0030E390
    c.ebx = Pop(c);  // 000126C0 pop ebx
    return Ret(c, 0x4);  // 000126C1 ret 0x04
}

// GameplayMenu_OnDown_126D0 (000126D0): as FE_HANDLER(000126D0, GameplayMenu_OnDown(ctx.ecx)) was
void GameplayMenu_OnDown_126D0(X86Context& c) {
    Push(c, c.ebx);  // 000126D0 push ebx
    c.ebx = c.ecx;  // 000126D1 mov ebx, ecx
    c.eax = R32(c.ebx);  // 000126D3 mov eax, [ebx]
    CallAt(c, R32(c.eax + 0xB4u), 0x000126DB);  // 000126D5 call [eax+0xB4]
    CallAt(c, 0x0030E390, 0x000126E0);  // 000126DB call 0x0030E390
    c.ebx = Pop(c);  // 000126E0 pop ebx
    return Ret(c, 0x4);  // 000126E1 ret 0x04
}

// ControllerConfigMenu_OnUp_127C0 (000127C0): as FE_HANDLER(000127C0, ControllerConfigMenu_OnUp(ctx.ecx)) was
void ControllerConfigMenu_OnUp_127C0(X86Context& c) {
    Push(c, c.esi);  // 000127C0 push esi
    c.esi = c.ecx;  // 000127C1 mov esi, ecx
    c.eax = R32(c.esi);  // 000127C3 mov eax, [esi]
    CallAt(c, R32(c.eax + 0xB0u), 0x000127CB);  // 000127C5 call [eax+0xB0]
    CallAt(c, 0x0030E080, 0x000127D0);  // 000127CB call 0x0030E080
    c.esi = Pop(c);  // 000127D0 pop esi
    return Ret(c, 0x4);  // 000127D1 ret 0x04
}

// ControllerConfigMenu_OnDown_127E0 (000127E0): as FE_HANDLER(000127E0, ControllerConfigMenu_OnDown(ctx.ecx)) was
void ControllerConfigMenu_OnDown_127E0(X86Context& c) {
    Push(c, c.esi);  // 000127E0 push esi
    c.esi = c.ecx;  // 000127E1 mov esi, ecx
    c.eax = R32(c.esi);  // 000127E3 mov eax, [esi]
    CallAt(c, R32(c.eax + 0xB4u), 0x000127EB);  // 000127E5 call [eax+0xB4]
    CallAt(c, 0x0030E080, 0x000127F0);  // 000127EB call 0x0030E080
    c.esi = Pop(c);  // 000127F0 pop esi
    return Ret(c, 0x4);  // 000127F1 ret 0x04
}

// AdvancedOptionsMenu_OnDown_313BC0 (00313BC0): as FE_HANDLER(00313BC0, AdvancedOptionsMenu_OnDown(ctx.ecx)) was
void AdvancedOptionsMenu_OnDown_313BC0(X86Context& c) {
    Push(c, c.esi);  // 00313BC0 push esi
    c.esi = c.ecx;  // 00313BC1 mov esi, ecx
    c.eax = R32(c.esi);  // 00313BC3 mov eax, [esi]
    Push(c, c.edi);  // 00313BC5 push edi
    c.edi = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x22u)))));  // 00313BC6 movsx edi, word ptr [esi+0x22]
    CallAt(c, R32(c.eax + 0xB4u), 0x00313BD0);  // 00313BCA call [eax+0xB4]
    if (c.edi == 0xBu) {  // 00313BD3 jnz 0x00313BEA
        c.edx = R32(c.esi);  // 00313BD5 mov edx, [esi]
        Push(c, 0x1u);  // 00313BD7 push 0x01
        Push(c, 0x0u);  // 00313BD9 push 0x00
        c.ecx = c.esi;  // 00313BDB mov ecx, esi
        CallAt(c, R32(c.edx + 0x88u), 0x00313BE3);  // 00313BDD call [edx+0x88]
        c.eax = R32(c.esi);  // 00313BE3 mov eax, [esi]
        c.ecx = c.esi;  // 00313BE5 mov ecx, esi
        CallAt(c, R32(c.eax + 0x10u), 0x00313BEA);  // 00313BE7 call [eax+0x10]
    }
    CallAt(c, 0x0030E4C0, 0x00313BEF);  // 00313BEA call 0x0030E4C0
    c.edi = Pop(c);  // 00313BEF pop edi
    c.esi = Pop(c);  // 00313BF0 pop esi
    return Ret(c, 0x4);  // 00313BF1 ret 0x04
}

// AdvancedOptionsMenu_OnUp_313C00 (00313C00): as FE_HANDLER(00313C00, AdvancedOptionsMenu_OnUp(ctx.ecx)) was
void AdvancedOptionsMenu_OnUp_313C00(X86Context& c) {
    Push(c, c.esi);  // 00313C00 push esi
    c.esi = c.ecx;  // 00313C01 mov esi, ecx
    c.eax = R32(c.esi);  // 00313C03 mov eax, [esi]
    Push(c, c.edi);  // 00313C05 push edi
    c.edi = uint32_t(int32_t(int16_t(uint32_t(R16(c.esi + 0x22u)))));  // 00313C06 movsx edi, word ptr [esi+0x22]
    CallAt(c, R32(c.eax + 0xB0u), 0x00313C10);  // 00313C0A call [eax+0xB0]
    if (c.edi == 0) {  // 00313C12 jnz 0x00313C29
        c.edx = R32(c.esi);  // 00313C14 mov edx, [esi]
        Push(c, 0x1u);  // 00313C16 push 0x01
        Push(c, 0xBu);  // 00313C18 push 0x0B
        c.ecx = c.esi;  // 00313C1A mov ecx, esi
        CallAt(c, R32(c.edx + 0x88u), 0x00313C22);  // 00313C1C call [edx+0x88]
        c.eax = R32(c.esi);  // 00313C22 mov eax, [esi]
        c.ecx = c.esi;  // 00313C24 mov ecx, esi
        CallAt(c, R32(c.eax + 0x10u), 0x00313C29);  // 00313C26 call [eax+0x10]
    }
    CallAt(c, 0x0030E4C0, 0x00313C2E);  // 00313C29 call 0x0030E4C0
    c.edi = Pop(c);  // 00313C2E pop edi
    c.esi = Pop(c);  // 00313C2F pop esi
    return Ret(c, 0x4);  // 00313C30 ret 0x04
}

// ScreenMenu_Construct_330FD0 (00330FD0): as MENU_CTOR(00330FD0, decomp::ScreenMenu_Construct(self, owner)) was
void ScreenMenu_Construct_330FD0(X86Context& c) {
    Push(c, c.esi);  // 00330FD0 push esi
    Push(c, c.edi);  // 00330FD1 push edi
    Push(c, 0x0u);  // 00330FD2 push 0x00
    Push(c, 0x8u);  // 00330FD4 push 0x08
    Push(c, 0xF0u);  // 00330FD6 push 0xF0
    Push(c, 0x140u);  // 00330FDB push 0x140
    c.esi = c.ecx;  // 00330FE0 mov esi, ecx
    Push(c, c.eax);  // 00330FE2 push eax
    c.edi = 0x3u;  // 00330FE3 mov edi, 0x03
    CallAt(c, 0x00315210, 0x00330FED);  // 00330FE8 call 0x00315210
    c.xmm[0] = X86Xmm{};  // 00330FED xorps xmm0, xmm0
    W32(c.esi, 0x828B88u);  // 00330FF0 mov dword ptr [esi], 0x828B88
    W32(c.esi + 0x4Cu, 0x0u);  // 00330FF6 mov dword ptr [esi+0x4C], 0x00
    W8(c.esi + 0x2Au, uint8_t(uint32_t(R8(c.esi + 0x2Au)) | 0x40u));  // 00330FFD or byte ptr [esi+0x2A], 0x40
    c.edi = Pop(c);  // 00331001 pop edi
    W8(c.esi + 0x33u, uint8_t(0x5u));  // 00331002 mov byte ptr [esi+0x33], 0x05
    W32(c.esi + 0x34u, 0x0u);  // 00331006 mov dword ptr [esi+0x34], 0x00
    W32(c.esi + 0x38u, 0x0u);  // 0033100D mov dword ptr [esi+0x38], 0x00
    W32(c.esi + 0x54u, c.xmm[0].u[0]);  // 00331014 movss [esi+0x54], xmm0
    W32(c.esi + 0x58u, 0xFFFFFFFFu);  // 00331019 mov dword ptr [esi+0x58], 0xFFFFFFFF
    W8(c.esi + 0x50u, uint8_t(0x1u));  // 00331020 mov byte ptr [esi+0x50], 0x01
    c.eax = c.esi;  // 00331024 mov eax, esi
    c.esi = Pop(c);  // 00331026 pop esi
    return Ret(c);  // 00331027 ret
}

// ControllerConfigMenu_Construct_3310D0 (003310D0): as MENU_CTOR(003310D0, decomp::ControllerConfigMenu_Construct(self, owner)) was
void ControllerConfigMenu_Construct_3310D0(X86Context& c) {
    Push(c, c.ebx);  // 003310D0 push ebx
    Push(c, c.esi);  // 003310D1 push esi
    Push(c, c.edi);  // 003310D2 push edi
    c.ebx = 0u;  // 003310D3 xor ebx, ebx
    Push(c, c.ebx);  // 003310D5 push ebx
    Push(c, 0x8u);  // 003310D6 push 0x08
    Push(c, 0xF0u);  // 003310D8 push 0xF0
    Push(c, 0x140u);  // 003310DD push 0x140
    c.esi = c.ecx;  // 003310E2 mov esi, ecx
    Push(c, c.eax);  // 003310E4 push eax
    c.edi = 0x7u;  // 003310E5 mov edi, 0x07
    CallAt(c, 0x00315210, 0x003310EF);  // 003310EA call 0x00315210
    c.xmm[0] = X86Xmm{};  // 003310EF xorps xmm0, xmm0
    c.eax = 0x19u;  // 003310F2 mov eax, 0x19
    W32(c.esi, 0x829C48u);  // 003310F7 mov dword ptr [esi], 0x829C48
    W32(c.esi + 0xC4u, c.ebx);  // 003310FD mov [esi+0xC4], ebx
    W16(c.esi + 0x2Au, uint16_t(uint32_t(R16(c.esi + 0x2Au)) | 0x180u));  // 00331103 or word ptr [esi+0x2A], 0x180
    W32(c.esi + 0xB8u, c.eax);  // 00331109 mov [esi+0xB8], eax
    W32(c.esi + 0xBCu, c.eax);  // 0033110F mov [esi+0xBC], eax
    c.edi = Pop(c);  // 00331115 pop edi
    W32(c.esi + 0x34u, c.ebx);  // 00331116 mov [esi+0x34], ebx
    W32(c.esi + 0x38u, c.ebx);  // 00331119 mov [esi+0x38], ebx
    W8(c.esi + 0xCCu, uint8_t((c.ebx & 0xFF)));  // 0033111C mov byte ptr [esi+0xCC], bl
    W32(c.esi + 0xC0u, c.ebx);  // 00331122 mov [esi+0xC0], ebx
    W32(c.esi + 0xD4u, c.ebx);  // 00331128 mov [esi+0xD4], ebx
    W8(c.esi + 0x33u, uint8_t(0x5u));  // 0033112E mov byte ptr [esi+0x33], 0x05
    W32(c.esi + 0xC8u, c.xmm[0].u[0]);  // 00331132 movss [esi+0xC8], xmm0
    W32(c.esi + 0xD0u, 0xFFFFFFFFu);  // 0033113A mov dword ptr [esi+0xD0], 0xFFFFFFFF
    W8(c.esi + 0xCDu, uint8_t(0x1u));  // 00331144 mov byte ptr [esi+0xCD], 0x01
    c.eax = c.esi;  // 0033114B mov eax, esi
    c.esi = Pop(c);  // 0033114D pop esi
    c.ebx = Pop(c);  // 0033114E pop ebx
    return Ret(c);  // 0033114F ret
}

// GameplayMenu_Construct_331150 (00331150): as MENU_CTOR(00331150, decomp::GameplayMenu_Construct(self, owner)) was
void GameplayMenu_Construct_331150(X86Context& c) {
    Push(c, c.ebx);  // 00331150 push ebx
    Push(c, c.esi);  // 00331151 push esi
    Push(c, c.edi);  // 00331152 push edi
    c.ebx = 0u;  // 00331153 xor ebx, ebx
    Push(c, c.ebx);  // 00331155 push ebx
    Push(c, 0x8u);  // 00331156 push 0x08
    Push(c, 0xF0u);  // 00331158 push 0xF0
    Push(c, 0x140u);  // 0033115D push 0x140
    c.esi = c.ecx;  // 00331162 mov esi, ecx
    Push(c, c.eax);  // 00331164 push eax
    c.edi = 0x7u;  // 00331165 mov edi, 0x07
    CallAt(c, 0x00315210, 0x0033116F);  // 0033116A call 0x00315210
    c.xmm[0] = X86Xmm{};  // 0033116F xorps xmm0, xmm0
    SetLow8(c.eax, 0x1u);  // 00331172 mov al, 0x01
    W32(c.esi, 0x828930u);  // 00331174 mov dword ptr [esi], 0x828930
    W32(c.esi + 0x78u, c.ebx);  // 0033117A mov [esi+0x78], ebx
    W8(c.esi + 0x7Du, uint8_t((c.eax & 0xFF)));  // 0033117D mov byte ptr [esi+0x7D], al
    W8(c.esi + 0x7Eu, uint8_t((c.eax & 0xFF)));  // 00331180 mov byte ptr [esi+0x7E], al
    c.edi = Pop(c);  // 00331183 pop edi
    W32(c.esi + 0x34u, c.ebx);  // 00331184 mov [esi+0x34], ebx
    W32(c.esi + 0x38u, c.ebx);  // 00331187 mov [esi+0x38], ebx
    W8(c.esi + 0x7Cu, uint8_t((c.ebx & 0xFF)));  // 0033118A mov byte ptr [esi+0x7C], bl
    W8(c.esi + 0x7Fu, uint8_t((c.ebx & 0xFF)));  // 0033118D mov byte ptr [esi+0x7F], bl
    W8(c.esi + 0x80u, uint8_t((c.ebx & 0xFF)));  // 00331190 mov byte ptr [esi+0x80], bl
    W8(c.esi + 0x33u, uint8_t(0x5u));  // 00331196 mov byte ptr [esi+0x33], 0x05
    W32(c.esi + 0x84u, c.xmm[0].u[0]);  // 0033119A movss [esi+0x84], xmm0
    W32(c.esi + 0x88u, 0xFFFFFFFFu);  // 003311A2 mov dword ptr [esi+0x88], 0xFFFFFFFF
    c.eax = c.esi;  // 003311AC mov eax, esi
    c.esi = Pop(c);  // 003311AE pop esi
    c.ebx = Pop(c);  // 003311AF pop ebx
    return Ret(c);  // 003311B0 ret
}

// AdvancedOptionsMenu_Construct_3315E0 (003315E0): as MENU_CTOR(003315E0, decomp::AdvancedOptionsMenu_Construct(self, owner)) was
void AdvancedOptionsMenu_Construct_3315E0(X86Context& c) {
    Push(c, c.esi);  // 003315E0 push esi
    Push(c, c.edi);  // 003315E1 push edi
    Push(c, 0x0u);  // 003315E2 push 0x00
    Push(c, 0x8u);  // 003315E4 push 0x08
    Push(c, 0xF0u);  // 003315E6 push 0xF0
    Push(c, 0x140u);  // 003315EB push 0x140
    c.esi = c.ecx;  // 003315F0 mov esi, ecx
    Push(c, c.eax);  // 003315F2 push eax
    c.edi = 0xCu;  // 003315F3 mov edi, 0x0C
    CallAt(c, 0x00315210, 0x003315FD);  // 003315F8 call 0x00315210
    c.xmm[0] = X86Xmm{};  // 003315FD xorps xmm0, xmm0
    W32(c.esi, 0x82A388u);  // 00331600 mov dword ptr [esi], 0x82A388
    W32(c.esi + 0xB4u, 0x0u);  // 00331606 mov dword ptr [esi+0xB4], 0x00
    W16(c.esi + 0x2Au, uint16_t(uint32_t(R16(c.esi + 0x2Au)) | 0x180u));  // 00331610 or word ptr [esi+0x2A], 0x180
    c.edi = Pop(c);  // 00331616 pop edi
    W8(c.esi + 0x33u, uint8_t(0x0u));  // 00331617 mov byte ptr [esi+0x33], 0x00
    W32(c.esi + 0x34u, 0x0u);  // 0033161B mov dword ptr [esi+0x34], 0x00
    W32(c.esi + 0xB8u, c.xmm[0].u[0]);  // 00331622 movss [esi+0xB8], xmm0
    W32(c.esi + 0xB0u, 0xFFFFFFFFu);  // 0033162A mov dword ptr [esi+0xB0], 0xFFFFFFFF
    c.eax = c.esi;  // 00331634 mov eax, esi
    c.esi = Pop(c);  // 00331636 pop esi
    return Ret(c);  // 00331637 ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(000126B0) { decomp::exact::GameplayMenu_OnUp_126B0(ctx); }
DECOMP_FUNC(000126D0) { decomp::exact::GameplayMenu_OnDown_126D0(ctx); }
DECOMP_FUNC(000127C0) { decomp::exact::ControllerConfigMenu_OnUp_127C0(ctx); }
DECOMP_FUNC(000127E0) { decomp::exact::ControllerConfigMenu_OnDown_127E0(ctx); }
DECOMP_FUNC(00313BC0) { decomp::exact::AdvancedOptionsMenu_OnDown_313BC0(ctx); }
DECOMP_FUNC(00313C00) { decomp::exact::AdvancedOptionsMenu_OnUp_313C00(ctx); }
DECOMP_FUNC(00330FD0) { decomp::exact::ScreenMenu_Construct_330FD0(ctx); }
DECOMP_FUNC(003310D0) { decomp::exact::ControllerConfigMenu_Construct_3310D0(ctx); }
DECOMP_FUNC(00331150) { decomp::exact::GameplayMenu_Construct_331150(ctx); }
DECOMP_FUNC(003315E0) { decomp::exact::AdvancedOptionsMenu_Construct_3315E0(ctx); }
