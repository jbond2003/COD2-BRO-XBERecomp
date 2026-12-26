// ui/fe_menus: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// Func_00330EC0 (00330EC0): not in the symbol list
void Func_00330EC0(X86Context& c) {
    Push(c, c.esi);  // 00330EC0 push esi
    Push(c, c.edi);  // 00330EC1 push edi
    Push(c, 0x0u);  // 00330EC2 push 0x00
    Push(c, 0x8u);  // 00330EC4 push 0x08
    Push(c, 0xF0u);  // 00330EC6 push 0xF0
    Push(c, 0x140u);  // 00330ECB push 0x140
    c.esi = c.ecx;  // 00330ED0 mov esi, ecx
    Push(c, c.eax);  // 00330ED2 push eax
    c.edi = 0u;  // 00330ED3 xor edi, edi
    CallAt(c, 0x00315210, 0x00330EDA);  // 00330ED5 call 0x00315210
    W32(c.esi + 0x34u, c.edi);  // 00330EDA mov [esi+0x34], edi
    c.edi = Pop(c);  // 00330EDD pop edi
    W32(c.esi, 0x828718u);  // 00330EDE mov dword ptr [esi], 0x828718
    W8(c.esi + 0x33u, uint8_t(0x0u));  // 00330EE4 mov byte ptr [esi+0x33], 0x00
    W8(c.esi + 0x38u, uint8_t(0x0u));  // 00330EE8 mov byte ptr [esi+0x38], 0x00
    W32(c.esi + 0x44u, 0xFFFFFFFFu);  // 00330EEC mov dword ptr [esi+0x44], 0xFFFFFFFF
    c.eax = c.esi;  // 00330EF3 mov eax, esi
    c.esi = Pop(c);  // 00330EF5 pop esi
    return Ret(c);  // 00330EF6 ret
}

// Func_00330F00 (00330F00): not in the symbol list
void Func_00330F00(X86Context& c) {
    Push(c, c.esi);  // 00330F00 push esi
    Push(c, c.edi);  // 00330F01 push edi
    Push(c, 0x0u);  // 00330F02 push 0x00
    Push(c, 0x8u);  // 00330F04 push 0x08
    Push(c, 0xF0u);  // 00330F06 push 0xF0
    Push(c, 0x140u);  // 00330F0B push 0x140
    c.esi = c.ecx;  // 00330F10 mov esi, ecx
    Push(c, c.eax);  // 00330F12 push eax
    c.edi = 0u;  // 00330F13 xor edi, edi
    CallAt(c, 0x00315210, 0x00330F1A);  // 00330F15 call 0x00315210
    W32(c.esi + 0x34u, c.edi);  // 00330F1A mov [esi+0x34], edi
    c.edi = Pop(c);  // 00330F1D pop edi
    W32(c.esi, 0x82A1F8u);  // 00330F1E mov dword ptr [esi], 0x82A1F8
    W8(c.esi + 0x33u, uint8_t(0x0u));  // 00330F24 mov byte ptr [esi+0x33], 0x00
    W8(c.esi + 0x38u, uint8_t(0x0u));  // 00330F28 mov byte ptr [esi+0x38], 0x00
    W32(c.esi + 0x44u, 0xFFFFFFFFu);  // 00330F2C mov dword ptr [esi+0x44], 0xFFFFFFFF
    c.eax = c.esi;  // 00330F33 mov eax, esi
    c.esi = Pop(c);  // 00330F35 pop esi
    return Ret(c);  // 00330F36 ret
}

// Func_00330F40 (00330F40): not in the symbol list
void Func_00330F40(X86Context& c) {
    Push(c, c.esi);  // 00330F40 push esi
    Push(c, c.edi);  // 00330F41 push edi
    Push(c, 0x0u);  // 00330F42 push 0x00
    Push(c, 0x8u);  // 00330F44 push 0x08
    Push(c, 0xF0u);  // 00330F46 push 0xF0
    Push(c, 0x140u);  // 00330F4B push 0x140
    c.esi = c.ecx;  // 00330F50 mov esi, ecx
    Push(c, c.eax);  // 00330F52 push eax
    c.edi = 0u;  // 00330F53 xor edi, edi
    CallAt(c, 0x00315210, 0x00330F5A);  // 00330F55 call 0x00315210
    W32(c.esi + 0x34u, c.edi);  // 00330F5A mov [esi+0x34], edi
    c.edi = Pop(c);  // 00330F5D pop edi
    W32(c.esi, 0x829180u);  // 00330F5E mov dword ptr [esi], 0x829180
    W8(c.esi + 0x33u, uint8_t(0x0u));  // 00330F64 mov byte ptr [esi+0x33], 0x00
    W8(c.esi + 0x38u, uint8_t(0x0u));  // 00330F68 mov byte ptr [esi+0x38], 0x00
    W32(c.esi + 0x44u, 0xFFFFFFFFu);  // 00330F6C mov dword ptr [esi+0x44], 0xFFFFFFFF
    c.eax = c.esi;  // 00330F73 mov eax, esi
    c.esi = Pop(c);  // 00330F75 pop esi
    return Ret(c);  // 00330F76 ret
}

// Func_00336670 (00336670): not in the symbol list
void Func_00336670(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.esp + 0x4u);  // 00336670 mov eax, [esp+0x04]
    ua = c.eax; ub = 0x4u;
    Push(c, c.esi);  // 00336677 push esi
    c.esi = c.ecx;  // 00336678 mov esi, ecx
    if (ua > ub) goto loc_003366EA;  // 0033667A jnbe 0x003366EA
    switch (R32(c.eax * 4 + 0x3366F0u)) {  // 0033667C jmp [eax*4+0x3366F0]
    case 0x3366ABu: goto loc_003366AB;
    case 0x336683u: goto loc_00336683;
    case 0x336697u: goto loc_00336697;
    case 0x3366DCu: goto loc_003366DC;
    case 0x3366E5u: goto loc_003366E5;
    default: return Jump(c, R32(c.eax * 4 + 0x3366F0u));
    }
loc_00336683:
    c.ecx = R32(0x95F8FCu);  // 00336683 mov ecx, [0x0095F8FC]
    c.eax = R32(c.ecx);  // 00336689 mov eax, [ecx]
    c.esi = Pop(c);  // 0033668B pop esi
    W32(c.esp + 0x4u, 0x1u);  // 0033668C mov dword ptr [esp+0x04], 0x01
    return Jump(c, R32(c.eax + 0xCu));  // 00336694 jmp [eax+0x0C]
loc_00336697:
    c.ecx = R32(0x95F8FCu);  // 00336697 mov ecx, [0x0095F8FC]
    c.edx = R32(c.ecx);  // 0033669D mov edx, [ecx]
    c.esi = Pop(c);  // 0033669F pop esi
    W32(c.esp + 0x4u, 0x8u);  // 003366A0 mov dword ptr [esp+0x04], 0x08
    return Jump(c, R32(c.edx + 0xCu));  // 003366A8 jmp [edx+0x0C]
loc_003366AB:
    c.eax = R32(0x95F4C4u);  // 003366AB mov eax, [0x0095F4C4]
    W8(0x95F919u, uint8_t(0x0u));  // 003366B0 mov byte ptr [0x0095F919], 0x00
    CallAt(c, 0x002B6BA0, 0x003366BC);  // 003366B7 call 0x002B6BA0
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x40u)));  // 003366BC mov al, byte ptr [esi+0x40]
    Push(c, 0x1u);  // 003366BF push 0x01
    Push(c, 0x82E098u);  // 003366C1 push 0x82E098
    Push(c, 0x82CA00u);  // 003366C6 push 0x82CA00
    W8(0x8DCE69u, uint8_t((c.eax & 0xFF)));  // 003366CB mov byte ptr [0x008DCE69], al
    CallAt(c, 0x0029C030, 0x003366D5);  // 003366D0 call 0x0029C030
    c.esp = c.esp + 0xCu;  // 003366D5 add esp, 0x0C
    c.esi = Pop(c);  // 003366D8 pop esi
    return Ret(c, 0x4);  // 003366D9 ret 0x04
loc_003366DC:
    CallAt(c, 0x00336490, 0x003366E1);  // 003366DC call 0x00336490
    c.esi = Pop(c);  // 003366E1 pop esi
    return Ret(c, 0x4);  // 003366E2 ret 0x04
loc_003366E5:
    CallAt(c, 0x00336580, 0x003366EA);  // 003366E5 call 0x00336580
loc_003366EA:
    c.esi = Pop(c);  // 003366EA pop esi
    return Ret(c, 0x4);  // 003366EB ret 0x04
}

// Func_00336710 (00336710): not in the symbol list
void Func_00336710(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 00336710 push esi
    Push(c, c.edi);  // 00336711 push edi
    c.edi = R32(c.esp + 0xCu);  // 00336712 mov edi, [esp+0x0C]
    ua = c.edi; ub = 0x200u;
    c.esi = c.ecx;  // 0033671C mov esi, ecx
    if (ua != ub) goto loc_00336776;  // 0033671E jnz 0x00336776
    c.eax = R32(0x95F6FCu);  // 00336720 mov eax, [0x0095F6FC]
    if (R32(c.eax + 0x4u) == 0x1u) goto loc_00336776;  // 00336729 jz 0x00336776
    c.eax = R32(c.esi + 0xCu);  // 0033672B mov eax, [esi+0x0C]
    if (c.eax == 0x14u) goto loc_00336776;  // 00336731 jz 0x00336776
    if (c.eax == 0xFu) {  // 00336736 jnz 0x0033674A
        c.ecx = R32(0x95F8F8u);  // 00336738 mov ecx, [0x0095F8F8]
        c.edx = R32(c.ecx + 0x4u);  // 0033673E mov edx, [ecx+0x04]
        c.eax = R32(c.edx + 0x3Cu);  // 00336741 mov eax, [edx+0x3C]
        if (R32(c.eax + 0x48u) != 0x1u) goto loc_00336776;  // 00336748 jnz 0x00336776
    }
    c.eax = R32(0x95F900u);  // 0033674A mov eax, [0x0095F900]
    CallAt(c, 0x0031F6E0, 0x00336754);  // 0033674F call 0x0031F6E0
    SetLow8(c.eax, uint32_t(R8(0x8DD1D0u)));  // 00336754 mov al, byte ptr [0x008DD1D0]
    if ((c.eax & 0xFF) == 0) {  // 0033675B jnz 0x0033676D
        W8(0x8DD1D0u, uint8_t(0x1u));  // 0033675D mov byte ptr [0x008DD1D0], 0x01
        CallAt(c, 0x00335460, 0x00336769);  // 00336764 call 0x00335460
        if ((c.eax & 0xFF) == 0) goto loc_00336776;  // 0033676B jz 0x00336776
    }
    c.edx = R32(c.esi);  // 0033676D mov edx, [esi]
    Push(c, 0x14u);  // 0033676F push 0x14
    c.ecx = c.esi;  // 00336771 mov ecx, esi
    CallAt(c, R32(c.edx + 0xCu), 0x00336776);  // 00336773 call [edx+0x0C]
loc_00336776:
    c.eax = R32(c.esp + 0x10u);  // 00336776 mov eax, [esp+0x10]
    Push(c, c.eax);  // 0033677A push eax
    Push(c, c.edi);  // 0033677B push edi
    c.ecx = c.esi;  // 0033677C mov ecx, esi
    CallAt(c, 0x0030EC70, 0x00336783);  // 0033677E call 0x0030EC70
    c.edi = Pop(c);  // 00336783 pop edi
    c.esi = Pop(c);  // 00336784 pop esi
    return Ret(c, 0x8);  // 00336785 ret 0x08
}

// Func_00336790 (00336790): not in the symbol list
void Func_00336790(X86Context& c) {
    Push(c, 0x82CACCu);  // 00336790 push 0x82CACC
    CallAt(c, 0x00332030, 0x0033679A);  // 00336795 call 0x00332030
    c.esp = c.esp + 0x4u;  // 0033679A add esp, 0x04
    return Ret(c);  // 0033679D ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(00330EC0) { decomp::exact::Func_00330EC0(ctx); }
DECOMP_FUNC(00330F00) { decomp::exact::Func_00330F00(ctx); }
DECOMP_FUNC(00330F40) { decomp::exact::Func_00330F40(ctx); }
DECOMP_FUNC(00336670) { decomp::exact::Func_00336670(ctx); }
DECOMP_FUNC(00336710) { decomp::exact::Func_00336710(ctx); }
DECOMP_FUNC(00336790) { decomp::exact::Func_00336790(ctx); }
