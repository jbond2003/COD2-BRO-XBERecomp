// client/cl: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// Func_00056B30 (00056B30): not in the symbol list
void Func_00056B30(X86Context& c) {
    Push(c, c.ecx);  // 00056B30 push ecx
    Push(c, c.eax);  // 00056B31 push eax
    Push(c, 0x1u);  // 00056B32 push 0x01
    c.ecx = c.esp + 0x8u;  // 00056B34 lea ecx, [esp+0x08]
    Push(c, 0x2u);  // 00056B38 push 0x02
    Push(c, c.ecx);  // 00056B3A push ecx
    CallAt(c, 0x001F019A, 0x00056B40);  // 00056B3B call 0x001F019A
    c.edx = uint32_t(int32_t(int16_t(uint32_t(R16(c.esp + 0x10u)))));  // 00056B40 movsx edx, word ptr [esp+0x10]
    c.eax = R32(c.esp + 0x18u);  // 00056B45 mov eax, [esp+0x18]
    W32(c.eax, c.edx);  // 00056B49 mov [eax], edx
    c.eax = 0u;  // 00056B4B xor eax, eax
    c.esp = c.esp + 0x14u;  // 00056B4D add esp, 0x14
    return Ret(c);  // 00056B50 ret
}

// Func_00056B60 (00056B60): not in the symbol list
void Func_00056B60(X86Context& c) {
    Push(c, c.ecx);  // 00056B60 push ecx
    Push(c, c.eax);  // 00056B61 push eax
    Push(c, 0x1u);  // 00056B62 push 0x01
    c.ecx = c.esp + 0x8u;  // 00056B64 lea ecx, [esp+0x08]
    Push(c, 0x4u);  // 00056B68 push 0x04
    Push(c, c.ecx);  // 00056B6A push ecx
    CallAt(c, 0x001F019A, 0x00056B70);  // 00056B6B call 0x001F019A
    c.eax = R32(c.esp + 0x18u);  // 00056B70 mov eax, [esp+0x18]
    c.edx = R32(c.esp + 0x10u);  // 00056B74 mov edx, [esp+0x10]
    W32(c.eax, c.edx);  // 00056B78 mov [eax], edx
    c.eax = 0u;  // 00056B7A xor eax, eax
    c.esp = c.esp + 0x14u;  // 00056B7C add esp, 0x14
    return Ret(c);  // 00056B7F ret
}

// Func_00223B30 (00223B30): not in the symbol list
void Func_00223B30(X86Context& c) {
    Push(c, c.ebx);  // 00223B30 push ebx
    Push(c, c.ebp);  // 00223B31 push ebp
    c.ebp = R32(c.esp + 0x14u);  // 00223B32 mov ebp, [esp+0x14]
    Push(c, c.edi);  // 00223B36 push edi
    Push(c, 0x0u);  // 00223B37 push 0x00
    CallAt(c, 0x0037A3E0, 0x00223B3E);  // 00223B39 call 0x0037A3E0
    c.edi = c.esi + 0x14u;  // 00223B3E lea edi, [esi+0x14]
    Push(c, c.edi);  // 00223B41 push edi
    CallAt(c, 0x001E6F2A, 0x00223B47);  // 00223B42 call 0x001E6F2A
    Push(c, c.eax);  // 00223B47 push eax
    c.eax = R32(c.esp + 0x1Cu);  // 00223B48 mov eax, [esp+0x1C]
    Push(c, c.eax);  // 00223B4C push eax
    CallAt(c, 0x000D463C, 0x00223B52);  // 00223B4D call 0x000D463C
    c.ebx = c.esi + 0x18u;  // 00223B52 lea ebx, [esi+0x18]
    Push(c, c.ebx);  // 00223B55 push ebx
    Push(c, c.ebp);  // 00223B56 push ebp
    CallAt(c, 0x000DCE20, 0x00223B5C);  // 00223B57 call 0x000DCE20
    c.ecx = R32(c.esp + 0x10u);  // 00223B5C mov ecx, [esp+0x10]
    W32(c.esi + 0x20u, c.ebp);  // 00223B60 mov [esi+0x20], ebp
    W32(c.esi + 0x2Cu, c.ecx);  // 00223B63 mov [esi+0x2C], ecx
    c.edx = R32(0x3F8318u);  // 00223B66 mov edx, [0x003F8318]
    c.ecx = R32(c.edx + 0x1A14u);  // 00223B6C mov ecx, [edx+0x1A14]
    c.eax = R32(c.ecx);  // 00223B72 mov eax, [ecx]
    if ((c.eax & 0xFFFFu) != 0) goto loc_00223B94;  // 00223B79 jnz 0x00223B94
    c.eax = c.eax & 0x70000u;  // 00223B7B and eax, 0x70000
    if (c.eax != 0x50000u) goto loc_00223B94;  // 00223B85 jnz 0x00223B94
    c.eax = R32(c.ecx + 0x14u);  // 00223B87 mov eax, [ecx+0x14]
    if (c.eax == 0) goto loc_00223B94;  // 00223B8C jz 0x00223B94
    Push(c, c.eax);  // 00223B8E push eax
    CallAt(c, 0x003E7EB0, 0x00223B94);  // 00223B8F call 0x003E7EB0
loc_00223B94:
    W32(c.ecx, R32(c.ecx) + 1u);  // 00223B94 inc [ecx]
    c.eax = R32(c.ebx);  // 00223B96 mov eax, [ebx]
    W32(c.esi + 0x28u, c.ecx);  // 00223B98 mov [esi+0x28], ecx
    c.ecx = R32(c.edi);  // 00223B9B mov ecx, [edi]
    Push(c, c.eax);  // 00223B9D push eax
    Push(c, c.ecx);  // 00223B9E push ecx
    W32(c.esi + 0x1Cu, 0x0u);  // 00223B9F mov dword ptr [esi+0x1C], 0x00
    CallAt(c, 0x000D3ED9, 0x00223BAB);  // 00223BA6 call 0x000D3ED9
    c.edx = R32(0x7D0018u);  // 00223BAB mov edx, [0x007D0018]
    c.eax = R32(c.edi);  // 00223BB1 mov eax, [edi]
    Push(c, c.edx);  // 00223BB3 push edx
    Push(c, c.eax);  // 00223BB4 push eax
    CallAt(c, 0x000D3EDE, 0x00223BBA);  // 00223BB5 call 0x000D3EDE
    c.ecx = R32(0x7CFF9Cu);  // 00223BBA mov ecx, [0x007CFF9C]
    c.edx = R32(c.edi);  // 00223BC0 mov edx, [edi]
    Push(c, c.ecx);  // 00223BC2 push ecx
    Push(c, c.edx);  // 00223BC3 push edx
    CallAt(c, 0x000D3EDE, 0x00223BC9);  // 00223BC4 call 0x000D3EDE
    c.eax = R32(0x7D0090u);  // 00223BC9 mov eax, [0x007D0090]
    c.ecx = R32(c.edi);  // 00223BCE mov ecx, [edi]
    Push(c, c.eax);  // 00223BD0 push eax
    Push(c, c.ecx);  // 00223BD1 push ecx
    CallAt(c, 0x000D3EDE, 0x00223BD7);  // 00223BD2 call 0x000D3EDE
    c.edx = R32(c.edi);  // 00223BD7 mov edx, [edi]
    Push(c, 0x0u);  // 00223BD9 push 0x00
    Push(c, 0x3u);  // 00223BDB push 0x03
    Push(c, c.edx);  // 00223BDD push edx
    CallAt(c, 0x000D4ACA, 0x00223BE3);  // 00223BDE call 0x000D4ACA
    c.edi = Pop(c);  // 00223BE3 pop edi
    c.ebp = Pop(c);  // 00223BE4 pop ebp
    W32(c.esi + 0x8u, 0x2u);  // 00223BE5 mov dword ptr [esi+0x08], 0x02
    c.ebx = Pop(c);  // 00223BEC pop ebx
    return Ret(c, 0xC);  // 00223BED ret 0x0C
}

// Func_00331090 (00331090): not in the symbol list
void Func_00331090(X86Context& c) {
    c.ecx = R32(0x95F8F8u);  // 00331090 mov ecx, [0x0095F8F8]
    c.eax = R32(c.ecx);  // 00331096 mov eax, [ecx]
    Push(c, c.esi);  // 00331098 push esi
    Push(c, 0x3u);  // 00331099 push 0x03
    CallAt(c, R32(c.eax + 0xCu), 0x0033109E);  // 0033109B call [eax+0x0C]
    c.esi = R32(0x8DCE7Cu);  // 0033109E mov esi, [0x008DCE7C]
    CallAt(c, 0x00331030, 0x003310A9);  // 003310A4 call 0x00331030
    SetLow8(c.eax, 0x1u);  // 003310A9 mov al, 0x01
    c.esi = Pop(c);  // 003310AB pop esi
    return Ret(c);  // 003310AC ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(00056B30) { decomp::exact::Func_00056B30(ctx); }
DECOMP_FUNC(00056B60) { decomp::exact::Func_00056B60(ctx); }
DECOMP_FUNC(00223B30) { decomp::exact::Func_00223B30(ctx); }
DECOMP_FUNC(00331090) { decomp::exact::Func_00331090(ctx); }
