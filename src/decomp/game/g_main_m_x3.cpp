// game/g_main: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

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

// Func_0024B900 (0024B900): not in the symbol list
void Func_0024B900(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x82FF38u);  // 0024B900 mov eax, [0x0082FF38]
    c.esp = c.esp - 0xCu;  // 0024B905 sub esp, 0x0C
    ua = c.eax;
    Push(c, c.ebp);  // 0024B90A push ebp
    c.ebp = R32(c.esp + 0x14u);  // 0024B90B mov ebp, [esp+0x14]
    Push(c, c.esi);  // 0024B90F push esi
    W32(0x94D730u, c.edi);  // 0024B910 mov [0x0094D730], edi
    W32(0x94D698u, c.ebp);  // 0024B916 mov [0x0094D698], ebp
    c.esi = 0x82FF38u;  // 0024B91C mov esi, 0x82FF38
    if (ua == 0) goto loc_0024BA27;  // 0024B921 jz 0x0024BA27
loc_0024B927:
    c.eax = R32(c.esi);  // 0024B927 mov eax, [esi]
    if (c.eax == 0) goto loc_0024B944;  // 0024B92B jz 0x0024B944
    if (c.edi == 0) goto loc_0024B944;  // 0024B92F jz 0x0024B944
    Push(c, 0x1869Fu);  // 0024B931 push 0x1869F
    Push(c, c.edi);  // 0024B936 push edi
    Push(c, c.eax);  // 0024B937 push eax
    CallAt(c, 0x000441C0, 0x0024B93D);  // 0024B938 call 0x000441C0
    c.esp = c.esp + 0xCu;  // 0024B93D add esp, 0x0C
    if (c.eax == 0) goto loc_0024B954;  // 0024B942 jz 0x0024B954
loc_0024B944:
    c.eax = R32(c.esi + 0x10u);  // 0024B944 mov eax, [esi+0x10]
    c.esi = c.esi + 0x10u;  // 0024B947 add esi, 0x10
    if (c.eax != 0) goto loc_0024B927;  // 0024B94C jnz 0x0024B927
    c.esi = Pop(c);  // 0024B94E pop esi
    c.ebp = Pop(c);  // 0024B94F pop ebp
    c.esp = c.esp + 0xCu;  // 0024B950 add esp, 0x0C
    return Ret(c);  // 0024B953 ret
loc_0024B954:
    c.eax = R32(c.esi + 0x8u);  // 0024B954 mov eax, [esi+0x08]
    if (c.eax > 0xEu) goto loc_0024BA27;  // 0024B95A jnbe 0x0024BA27
    c.eax = uint32_t(R8(c.eax + 0x24BA4Cu));  // 0024B960 movzx eax, byte ptr [eax+0x24BA4C]
    switch (R32(c.eax * 4 + 0x24BA30u)) {  // 0024B967 jmp [eax*4+0x24BA30]
    case 0x24B9D8u: goto loc_0024B9D8;
    case 0x24B9EDu: goto loc_0024B9ED;
    case 0x24BA03u: goto loc_0024BA03;
    case 0x24BA18u: goto loc_0024BA18;
    case 0x24B989u: goto loc_0024B989;
    case 0x24B96Eu: goto loc_0024B96E;
    case 0x24BA27u: goto loc_0024BA27;
    default: return Jump(c, R32(c.eax * 4 + 0x24BA30u));
    }
loc_0024B96E:
    c.ecx = R32(c.esi + 0x4u);  // 0024B96E mov ecx, [esi+0x04]
    c.ecx = c.ecx + c.ebx;  // 0024B971 add ecx, ebx
    CallAt(c, 0x0011D660, 0x0024B978);  // 0024B973 call 0x0011D660
    c.ecx = R32(c.esi + 0x4u);  // 0024B978 mov ecx, [esi+0x04]
    Push(c, c.ebp);  // 0024B97B push ebp
    c.ecx = c.ecx + c.ebx;  // 0024B97C add ecx, ebx
    CallAt(c, 0x0011DD20, 0x0024B983);  // 0024B97E call 0x0011DD20
    c.esi = Pop(c);  // 0024B983 pop esi
    c.ebp = Pop(c);  // 0024B984 pop ebp
    c.esp = c.esp + 0xCu;  // 0024B985 add esp, 0x0C
    return Ret(c);  // 0024B988 ret
loc_0024B989:
    c.ecx = c.esp + 0x10u;  // 0024B989 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0024B98D push ecx
    c.edx = c.esp + 0x10u;  // 0024B98E lea edx, [esp+0x10]
    Push(c, c.edx);  // 0024B992 push edx
    c.eax = c.esp + 0x10u;  // 0024B993 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0024B997 push eax
    Push(c, 0x838C70u);  // 0024B998 push 0x838C70
    Push(c, c.ebp);  // 0024B99D push ebp
    CallAt(c, 0x001F07E1, 0x0024B9A3);  // 0024B99E call 0x001F07E1
    c.ecx = R32(c.esi + 0x4u);  // 0024B9A3 mov ecx, [esi+0x04]
    LoadSS(c, 0, R32(c.esp + 0x1Cu));  // 0024B9A6 movss xmm0, dword ptr [esp+0x1C]
    W32(c.ebx + c.ecx * 1, c.xmm[0].u[0]);  // 0024B9AC movss [ebx+ecx*1], xmm0
    c.edx = R32(c.esi + 0x4u);  // 0024B9B1 mov edx, [esi+0x04]
    LoadSS(c, 0, R32(c.esp + 0x20u));  // 0024B9B4 movss xmm0, dword ptr [esp+0x20]
    W32(c.ebx + c.edx * 1 + 0x4u, c.xmm[0].u[0]);  // 0024B9BA movss [ebx+edx*1+0x04], xmm0
    c.eax = R32(c.esi + 0x4u);  // 0024B9C0 mov eax, [esi+0x04]
    LoadSS(c, 0, R32(c.esp + 0x24u));  // 0024B9C3 movss xmm0, dword ptr [esp+0x24]
    c.esp = c.esp + 0x14u;  // 0024B9C9 add esp, 0x14
    c.esi = Pop(c);  // 0024B9CC pop esi
    W32(c.ebx + c.eax * 1 + 0x8u, c.xmm[0].u[0]);  // 0024B9CD movss [ebx+eax*1+0x08], xmm0
    c.ebp = Pop(c);  // 0024B9D3 pop ebp
    c.esp = c.esp + 0xCu;  // 0024B9D4 add esp, 0x0C
    return Ret(c);  // 0024B9D7 ret
loc_0024B9D8:
    Push(c, c.ebp);  // 0024B9D8 push ebp
    CallAt(c, 0x001EEB81, 0x0024B9DE);  // 0024B9D9 call 0x001EEB81
    c.ecx = R32(c.esi + 0x4u);  // 0024B9DE mov ecx, [esi+0x04]
    c.esp = c.esp + 0x4u;  // 0024B9E1 add esp, 0x04
    c.esi = Pop(c);  // 0024B9E4 pop esi
    W32(c.ebx + c.ecx * 1, c.eax);  // 0024B9E5 mov [ebx+ecx*1], eax
    c.ebp = Pop(c);  // 0024B9E8 pop ebp
    c.esp = c.esp + 0xCu;  // 0024B9E9 add esp, 0x0C
    return Ret(c);  // 0024B9EC ret
loc_0024B9ED:
    Push(c, c.ebp);  // 0024B9ED push ebp
    CallAt(c, 0x001EEB81, 0x0024B9F3);  // 0024B9EE call 0x001EEB81
    c.edx = R32(c.esi + 0x4u);  // 0024B9F3 mov edx, [esi+0x04]
    c.esp = c.esp + 0x4u;  // 0024B9F6 add esp, 0x04
    c.esi = Pop(c);  // 0024B9F9 pop esi
    W16(c.ebx + c.edx * 1, uint16_t((c.eax & 0xFFFF)));  // 0024B9FA mov word ptr [ebx+edx*1], ax
    c.ebp = Pop(c);  // 0024B9FE pop ebp
    c.esp = c.esp + 0xCu;  // 0024B9FF add esp, 0x0C
    return Ret(c);  // 0024BA02 ret
loc_0024BA03:
    Push(c, c.ebp);  // 0024BA03 push ebp
    CallAt(c, 0x001EEB81, 0x0024BA09);  // 0024BA04 call 0x001EEB81
    c.ecx = R32(c.esi + 0x4u);  // 0024BA09 mov ecx, [esi+0x04]
    c.esp = c.esp + 0x4u;  // 0024BA0C add esp, 0x04
    c.esi = Pop(c);  // 0024BA0F pop esi
    W8(c.ebx + c.ecx * 1, uint8_t((c.eax & 0xFF)));  // 0024BA10 mov byte ptr [ebx+ecx*1], al
    c.ebp = Pop(c);  // 0024BA13 pop ebp
    c.esp = c.esp + 0xCu;  // 0024BA14 add esp, 0x0C
    return Ret(c);  // 0024BA17 ret
loc_0024BA18:
    Push(c, c.ebp);  // 0024BA18 push ebp
    CallAt(c, 0x001EF056, 0x0024BA1E);  // 0024BA19 call 0x001EF056
    c.edx = R32(c.esi + 0x4u);  // 0024BA1E mov edx, [esi+0x04]
    FstpF(c, c.ebx + c.edx);  // 0024BA21 fstp [ebx+edx*1]
    c.esp = c.esp + 0x4u;  // 0024BA24 add esp, 0x04
loc_0024BA27:
    c.esi = Pop(c);  // 0024BA27 pop esi
    c.ebp = Pop(c);  // 0024BA28 pop ebp
    c.esp = c.esp + 0xCu;  // 0024BA29 add esp, 0x0C
    return Ret(c);  // 0024BA2C ret
}

// Func_0024C880 (0024C880): not in the symbol list
void Func_0024C880(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x80u;  // 0024C880 sub esp, 0x80
    Push(c, c.ebx);  // 0024C886 push ebx
    c.ebx = c.eax;  // 0024C887 mov ebx, eax
    ua = uint32_t(R8(0x98B854u)); ub = 0x1u;
    Push(c, c.esi);  // 0024C890 push esi
    Push(c, c.edi);  // 0024C891 push edi
    if ((ua & ub) == 0) {  // 0024C892 jnz 0x0024C8B2
        c.eax = R32(0x98B854u);  // 0024C894 mov eax, [0x0098B854]
        c.eax = c.eax | 0x1u;  // 0024C899 or eax, 0x01
        c.edx = 0x83B278u;  // 0024C89C mov edx, 0x83B278
        W32(0x98B854u, c.eax);  // 0024C8A1 mov [0x0098B854], eax
        CallAt(c, 0x00292FE0, 0x0024C8AB);  // 0024C8A6 call 0x00292FE0
        W32(0x98B850u, c.eax);  // 0024C8AB mov [0x0098B850], eax
        goto loc_0024C8B7;  // 0024C8B0 jmp 0x0024C8B7
    }
    c.eax = R32(0x98B850u);  // 0024C8B2 mov eax, [0x0098B850]
loc_0024C8B7:
    c.edx = R32(0x985420u);  // 0024C8B7 mov edx, [0x00985420]
    c.ecx = 0u;  // 0024C8BD xor ecx, ecx
    if (int32_t(c.edx) <= 0) goto loc_0024C8D5;  // 0024C8C1 jle 0x0024C8D5
loc_0024C8C3:
    if (c.eax == R32(c.ecx * 8 + 0x985424u)) goto loc_0024C97A;  // 0024C8CA jz 0x0024C97A
    c.ecx = c.ecx + 1u;  // 0024C8D0 inc ecx
    if (int32_t(c.ecx) < int32_t(c.edx)) goto loc_0024C8C3;  // 0024C8D3 jl 0x0024C8C3
loc_0024C8D5:
    c.edi = 0x82DFEBu;  // 0024C8D5 mov edi, 0x82DFEB
loc_0024C8DA:
    SetLow8(c.eax, 0u);  // 0024C8DA xor al, al
loc_0024C8DC:
    c.eax = (c.eax & 0xFF);  // 0024C8DC movzx eax, al
    if (c.eax == 0) {  // 0024C8E1 jnz 0x0024C8F4
        Push(c, c.ebx);  // 0024C8E3 push ebx
        Push(c, c.edi);  // 0024C8E4 push edi
        Push(c, 0x83B250u);  // 0024C8E5 push 0x83B250
        Push(c, 0x1u);  // 0024C8EA push 0x01
        CallAt(c, 0x002938F0, 0x0024C8F1);  // 0024C8EC call 0x002938F0
        c.esp = c.esp + 0x10u;  // 0024C8F1 add esp, 0x10
    }
    c.ecx = R32(0x95F4D8u);  // 0024C8F4 mov ecx, [0x0095F4D8]
    c.ecx = R32(c.ecx + c.eax * 4);  // 0024C8FA mov ecx, [ecx+eax*4]
    if (R32(c.ecx + 0x98u) != 0x7u) {  // 0024C904 jz 0x0024C917
        Push(c, c.ebx);  // 0024C906 push ebx
        Push(c, c.edi);  // 0024C907 push edi
        Push(c, 0x83B218u);  // 0024C908 push 0x83B218
        Push(c, 0x1u);  // 0024C90D push 0x01
        CallAt(c, 0x002938F0, 0x0024C914);  // 0024C90F call 0x002938F0
        c.esp = c.esp + 0x10u;  // 0024C914 add esp, 0x10
    }
    c.eax = c.eax << 4u;  // 0024C917 shl eax, 0x04
    c.edi = c.eax;  // 0024C91A mov edi, eax
    c.edx = 0u;  // 0024C91C xor edx, edx
    c.eax = c.edi + 0x987BF8u;  // 0024C91E lea eax, [edi+0x987BF8]
    W32(c.eax, c.edx);  // 0024C924 mov [eax], edx
    W32(c.eax + 0x4u, c.edx);  // 0024C926 mov [eax+0x04], edx
    W32(c.eax + 0x8u, c.edx);  // 0024C929 mov [eax+0x08], edx
    W32(c.eax + 0xCu, c.edx);  // 0024C92C mov [eax+0x0C], edx
    c.esi = R32(c.ecx + 0x864u);  // 0024C92F mov esi, [ecx+0x864]
    if (uint32_t(R8(c.esi)) == 0x0u) goto loc_0024C970;  // 0024C938 jz 0x0024C970
    c.edx = c.esi;  // 0024C93A mov edx, esi
    CallAt(c, 0x00292FE0, 0x0024C941);  // 0024C93C call 0x00292FE0
    c.edx = 0x927170u;  // 0024C941 mov edx, 0x927170
    c.ecx = 0u;  // 0024C946 xor ecx, ecx
loc_0024C948:
    if (c.eax == R32(c.edx)) goto loc_0024C9A5;  // 0024C94A jz 0x0024C9A5
    c.ecx = c.ecx + 1u;  // 0024C94C inc ecx
    c.edx = c.edx + 0x8u;  // 0024C94D add edx, 0x08
    if (int32_t(c.ecx) < int32_t(0x34u)) goto loc_0024C948;  // 0024C953 jl 0x0024C948
    Push(c, c.esi);  // 0024C955 push esi
    c.ecx = c.esp + 0x10u;  // 0024C956 lea ecx, [esp+0x10]
    Push(c, 0x832320u);  // 0024C95A push 0x832320
    Push(c, c.ecx);  // 0024C95F push ecx
    CallAt(c, 0x001EE901, 0x0024C965);  // 0024C960 call 0x001EE901
    c.esp = c.esp + 0xCu;  // 0024C965 add esp, 0x0C
    c.edx = 0u;  // 0024C968 xor edx, edx
    W32(c.edi + 0x987C00u, c.edx);  // 0024C96A mov [edi+0x987C00], edx
loc_0024C970:
    c.edi = Pop(c);  // 0024C970 pop edi
    c.esi = Pop(c);  // 0024C971 pop esi
    c.ebx = Pop(c);  // 0024C972 pop ebx
    c.esp = c.esp + 0x80u;  // 0024C973 add esp, 0x80
    return Ret(c);  // 0024C979 ret
loc_0024C97A:
    c.edi = R32(c.ecx * 8 + 0x985428u);  // 0024C97A mov edi, [ecx*8+0x985428]
    if (c.edi == 0) goto loc_0024C8DA;  // 0024C983 jz 0x0024C8DA
    if (uint32_t(R8(c.edi)) == 0x0u) goto loc_0024C8DA;  // 0024C98C jz 0x0024C8DA
    c.edx = c.edi;  // 0024C992 mov edx, edi
    CallAt(c, 0x00292FE0, 0x0024C999);  // 0024C994 call 0x00292FE0
    c.esi = c.eax;  // 0024C999 mov esi, eax
    CallAt(c, 0x002ACB00, 0x0024C9A0);  // 0024C99B call 0x002ACB00
    goto loc_0024C8DC;  // 0024C9A0 jmp 0x0024C8DC
loc_0024C9A5:
    c.edx = R32(c.edx + 0x4u);  // 0024C9A5 mov edx, [edx+0x04]
    W32(c.edi + 0x987C00u, c.edx);  // 0024C9A8 mov [edi+0x987C00], edx
    c.edi = Pop(c);  // 0024C9AE pop edi
    c.esi = Pop(c);  // 0024C9AF pop esi
    c.ebx = Pop(c);  // 0024C9B0 pop ebx
    c.esp = c.esp + 0x80u;  // 0024C9B1 add esp, 0x80
    return Ret(c);  // 0024C9B7 ret
}

// Func_0024D100 (0024D100): not in the symbol list
void Func_0024D100(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x934248u);  // 0024D100 mov eax, [0x00934248]
    c.esp = c.esp - 0x40u;  // 0024D105 sub esp, 0x40
    if (c.eax != 0x2u) {  // 0024D10B jz 0x0024D11B
        W32(0x95F55Cu, 0x0u);  // 0024D10D mov dword ptr [0x0095F55C], 0x00
        c.esp = c.esp + 0x40u;  // 0024D117 add esp, 0x40
        return Ret(c);  // 0024D11A ret
    }
    c.eax = R32(0x92DF94u);  // 0024D11B mov eax, [0x0092DF94]
    Push(c, c.esi);  // 0024D120 push esi
    Push(c, c.edi);  // 0024D121 push edi
    Push(c, 0x3Fu);  // 0024D122 push 0x3F
    Push(c, c.eax);  // 0024D124 push eax
    c.ecx = c.esp + 0x10u;  // 0024D125 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0024D129 push ecx
    CallAt(c, 0x001EED80, 0x0024D12F);  // 0024D12A call 0x001EED80
    c.esp = c.esp + 0xCu;  // 0024D12F add esp, 0x0C
    c.edx = 0u;  // 0024D132 xor edx, edx
    ua = c.edx;
    c.edi = 0x82E058u;  // 0024D134 mov edi, 0x82E058
    c.esi = c.esp + 0x8u;  // 0024D139 lea esi, [esp+0x08]
    c.ecx = 0x2u;  // 0024D13D mov ecx, 0x02
    W8(c.esp + 0x47u, uint8_t(0x0u));  // 0024D142 mov byte ptr [esp+0x47], 0x00
    while (c.ecx != 0) {  // repe cmpsb
        ua = R8(c.esi) != R8(c.edi);
        c.esi = c.esi + 1u;
        c.edi = c.edi + 1u;
        c.ecx = c.ecx - 1u;
        if (ua != 0) break;
    }
    c.eax = c.edx;  // 0024D149 mov eax, edx
    SetLow8(c.eax, (ua == 0) ? 1u : 0u);  // 0024D14B setz al
    c.edi = Pop(c);  // 0024D14E pop edi
    c.esi = Pop(c);  // 0024D14F pop esi
    W32(0x95F55Cu, c.eax);  // 0024D150 mov [0x0095F55C], eax
    c.esp = c.esp + 0x40u;  // 0024D155 add esp, 0x40
    return Ret(c);  // 0024D158 ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(0024B900) { decomp::exact::Func_0024B900(ctx); }
DECOMP_FUNC(0024C880) { decomp::exact::Func_0024C880(ctx); }
DECOMP_FUNC(0024D100) { decomp::exact::Func_0024D100(ctx); }
