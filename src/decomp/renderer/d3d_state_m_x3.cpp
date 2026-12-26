// renderer/d3d_state: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// Func_00048000 (00048000): not in the symbol list
void Func_00048000(X86Context& c) {
    if (c.eax == 0x94u) {  // 00048005 jnz 0x0004800E
        Push(c, c.edx);  // 00048007 push edx
        CallAt(c, 0x003E83E0, 0x0004800D);  // 00048008 call 0x003E83E0
        return Ret(c);  // 0004800D ret
    }
    if (c.eax == 0x95u) {  // 00048013 jnz 0x0004801C
        Push(c, c.edx);  // 00048015 push edx
        CallAt(c, 0x003E86B0, 0x0004801B);  // 00048016 call 0x003E86B0
        return Ret(c);  // 0004801B ret
    }
    if (c.eax == 0x96u) {  // 00048021 jnz 0x0004802A
        Push(c, c.edx);  // 00048023 push edx
        CallAt(c, 0x003E8840, 0x00048029);  // 00048024 call 0x003E8840
        return Ret(c);  // 00048029 ret
    }
    if (c.eax == 0x97u) {  // 0004802F jnz 0x00048038
        Push(c, c.edx);  // 00048031 push edx
        CallAt(c, 0x003E8010, 0x00048037);  // 00048032 call 0x003E8010
        return Ret(c);  // 00048037 ret
    }
    if (c.eax == 0x98u) {  // 0004803D jnz 0x00048046
        Push(c, c.edx);  // 0004803F push edx
        CallAt(c, 0x003E87C0, 0x00048045);  // 00048040 call 0x003E87C0
        return Ret(c);  // 00048045 ret
    }
    if (c.eax == 0x99u) {  // 0004804B jnz 0x00048054
        Push(c, c.edx);  // 0004804D push edx
        CallAt(c, 0x003E8800, 0x00048053);  // 0004804E call 0x003E8800
        return Ret(c);  // 00048053 ret
    }
    if (c.eax == 0x9Au) {  // 00048059 jnz 0x00048062
        Push(c, c.edx);  // 0004805B push edx
        CallAt(c, 0x003E8760, 0x00048061);  // 0004805C call 0x003E8760
        return Ret(c);  // 00048061 ret
    }
    if (c.eax == 0x9Bu) {  // 00048067 jnz 0x00048070
        Push(c, c.edx);  // 00048069 push edx
        CallAt(c, 0x003E8790, 0x0004806F);  // 0004806A call 0x003E8790
        return Ret(c);  // 0004806F ret
    }
    if (c.eax == 0x9Cu) {  // 00048075 jnz 0x0004807E
        Push(c, c.edx);  // 00048077 push edx
        CallAt(c, 0x003E8050, 0x0004807D);  // 00048078 call 0x003E8050
        return Ret(c);  // 0004807D ret
    }
    if (c.eax == 0x9Du) {  // 00048083 jnz 0x0004808C
        Push(c, c.edx);  // 00048085 push edx
        CallAt(c, 0x003E8440, 0x0004808B);  // 00048086 call 0x003E8440
        return Ret(c);  // 0004808B ret
    }
    if (c.eax == 0x9Eu) {  // 00048091 jnz 0x0004809A
        Push(c, c.edx);  // 00048093 push edx
        CallAt(c, 0x003E8820, 0x00048099);  // 00048094 call 0x003E8820
        return Ret(c);  // 00048099 ret
    }
    if (c.eax == 0x9Fu) {  // 0004809F jnz 0x000480A8
        Push(c, c.edx);  // 000480A1 push edx
        CallAt(c, 0x003E84B0, 0x000480A7);  // 000480A2 call 0x003E84B0
        return Ret(c);  // 000480A7 ret
    }
    if (c.eax == 0xA0u) {  // 000480AD jnz 0x000480B6
        Push(c, c.edx);  // 000480AF push edx
        CallAt(c, 0x003E8530, 0x000480B5);  // 000480B0 call 0x003E8530
        return Ret(c);  // 000480B5 ret
    }
    if (c.eax == 0xA1u) {  // 000480BB jnz 0x000480C4
        Push(c, c.edx);  // 000480BD push edx
        CallAt(c, 0x003E8570, 0x000480C3);  // 000480BE call 0x003E8570
        return Ret(c);  // 000480C3 ret
    }
    if (c.eax == 0xA2u) {  // 000480C9 jnz 0x000480D2
        Push(c, c.edx);  // 000480CB push edx
        CallAt(c, 0x003E85E0, 0x000480D1);  // 000480CC call 0x003E85E0
        return Ret(c);  // 000480D1 ret
    }
    if (c.eax == 0xA3u) {  // 000480D7 jnz 0x000480E0
        Push(c, c.edx);  // 000480D9 push edx
        CallAt(c, 0x003E8650, 0x000480DF);  // 000480DA call 0x003E8650
        return Ret(c);  // 000480DF ret
    }
    if (c.eax == 0xA4u) {  // 000480E5 jnz 0x000480EE
        Push(c, c.edx);  // 000480E7 push edx
        CallAt(c, 0x003E8670, 0x000480ED);  // 000480E8 call 0x003E8670
        return Ret(c);  // 000480ED ret
    }
    if (c.eax == 0xA5u) {  // 000480F3 jnz 0x000480FB
        Push(c, c.edx);  // 000480F5 push edx
        CallAt(c, 0x003E8690, 0x000480FB);  // 000480F6 call 0x003E8690
    }
    return Ret(c);  // 000480FB ret
}

// Func_00048100 (00048100): not in the symbol list
void Func_00048100(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    ua = c.eax; ub = 0xCu;
    Push(c, c.esi);  // 00048103 push esi
    Push(c, c.edi);  // 00048104 push edi
    if (int32_t(ua) >= int32_t(ub)) goto loc_0004812B;  // 00048105 jnl 0x0004812B
    c.esi = 0x1u;  // 00048107 mov esi, 0x01
    c.esi = c.esi << (c.ecx & 31);  // 0004810C shl esi, cl
loc_0004810E:
    c.edi = R32(0x3F8320u);  // 0004810E mov edi, [0x003F8320]
    c.edi = c.edi | c.esi;  // 00048114 or edi, esi
    c.ecx = c.ecx << 5u;  // 00048116 shl ecx, 0x05
    W32(0x3F8320u, c.edi);  // 00048119 mov [0x003F8320], edi
    c.ecx = c.ecx + c.eax;  // 0004811F add ecx, eax
    c.edi = Pop(c);  // 00048121 pop edi
    W32(c.ecx * 4 + 0x3F5C68u, c.edx);  // 00048122 mov [ecx*4+0x3F5C68], edx
    c.esi = Pop(c);  // 00048129 pop esi
    return Ret(c);  // 0004812A ret
loc_0004812B:
    if (int32_t(c.eax) < int32_t(0x16u)) {  // 0004812E jnl 0x00048139
        c.esi = R32(c.eax * 4 + 0x8314F8u);  // 00048130 mov esi, [eax*4+0x8314F8]
        goto loc_0004810E;  // 00048137 jmp 0x0004810E
    }
    if (c.eax == 0x1Cu) {  // 0004813C jnz 0x00048148
        Push(c, c.edx);  // 0004813E push edx
        Push(c, c.ecx);  // 0004813F push ecx
        CallAt(c, 0x003E8A20, 0x00048145);  // 00048140 call 0x003E8A20
        c.edi = Pop(c);  // 00048145 pop edi
        c.esi = Pop(c);  // 00048146 pop esi
        return Ret(c);  // 00048147 ret
    }
    if (c.eax == 0x1Du) {  // 0004814B jnz 0x00048157
        Push(c, c.edx);  // 0004814D push edx
        Push(c, c.ecx);  // 0004814E push ecx
        CallAt(c, 0x003E8BA0, 0x00048154);  // 0004814F call 0x003E8BA0
        c.edi = Pop(c);  // 00048154 pop edi
        c.esi = Pop(c);  // 00048155 pop esi
        return Ret(c);  // 00048156 ret
    }
    if (c.eax == 0x1Eu) {  // 0004815A jnz 0x00048166
        Push(c, c.edx);  // 0004815C push edx
        Push(c, c.ecx);  // 0004815D push ecx
        CallAt(c, 0x003E8BF0, 0x00048163);  // 0004815E call 0x003E8BF0
        c.edi = Pop(c);  // 00048163 pop edi
        c.esi = Pop(c);  // 00048164 pop esi
        return Ret(c);  // 00048165 ret
    }
    if (int32_t(c.eax) <= int32_t(0x1Bu)) {  // 00048169 jnle 0x00048173
        Push(c, c.edx);  // 0004816B push edx
        Push(c, c.eax);  // 0004816C push eax
        Push(c, c.ecx);  // 0004816D push ecx
        CallAt(c, 0x003E8B30, 0x00048173);  // 0004816E call 0x003E8B30
    }
    c.edi = Pop(c);  // 00048173 pop edi
    c.esi = Pop(c);  // 00048174 pop esi
    return Ret(c);  // 00048175 ret
}

// Func_00048180 (00048180): not in the symbol list
void Func_00048180(X86Context& c) {
    c.ecx = c.ecx + 0x60u;  // 00048180 add ecx, 0x60
    if (c.eax == 0x1u) {  // 00048186 jnz 0x0004818D
        return Jump(c, 0x003E7440);  // 00048188 jmp 0x003E7440
    }
    c.eax = c.eax << 2u;  // 0004818D shl eax, 0x02
    Push(c, c.eax);  // 00048190 push eax
    CallAt(c, 0x003E7490, 0x00048196);  // 00048191 call 0x003E7490
    return Ret(c);  // 00048196 ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(00048000) { decomp::exact::Func_00048000(ctx); }
DECOMP_FUNC(00048100) { decomp::exact::Func_00048100(ctx); }
DECOMP_FUNC(00048180) { decomp::exact::Func_00048180(ctx); }
