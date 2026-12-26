// ui/fe_options: functions written register for register, with the calls, the stack and the registers as the game leaves them.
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

// Func_003311C0 (003311C0): not in the symbol list
void Func_003311C0(X86Context& c) {
    Push(c, c.esi);  // 003311C0 push esi
    Push(c, c.edi);  // 003311C1 push edi
    Push(c, 0x0u);  // 003311C2 push 0x00
    Push(c, 0x8u);  // 003311C4 push 0x08
    Push(c, 0xF0u);  // 003311C6 push 0xF0
    Push(c, 0x140u);  // 003311CB push 0x140
    c.esi = c.ecx;  // 003311D0 mov esi, ecx
    Push(c, c.eax);  // 003311D2 push eax
    c.edi = 0x3u;  // 003311D3 mov edi, 0x03
    CallAt(c, 0x00315210, 0x003311DD);  // 003311D8 call 0x00315210
    W8(c.esi + 0x2Au, uint8_t(uint32_t(R8(c.esi + 0x2Au)) | 0x80u));  // 003311DD or byte ptr [esi+0x2A], 0x80
    c.edi = Pop(c);  // 003311E1 pop edi
    W32(c.esi, 0x829348u);  // 003311E2 mov dword ptr [esi], 0x829348
    W8(c.esi + 0x33u, uint8_t(0x7u));  // 003311E8 mov byte ptr [esi+0x33], 0x07
    W32(c.esi + 0x34u, 0x0u);  // 003311EC mov dword ptr [esi+0x34], 0x00
    W32(c.esi + 0x38u, 0x0u);  // 003311F3 mov dword ptr [esi+0x38], 0x00
    W32(c.esi + 0x3Cu, 0x0u);  // 003311FA mov dword ptr [esi+0x3C], 0x00
    c.eax = c.esi;  // 00331201 mov eax, esi
    c.esi = Pop(c);  // 00331203 pop esi
    return Ret(c);  // 00331204 ret
}

// Func_00331640 (00331640): not in the symbol list
void Func_00331640(X86Context& c) {
    Push(c, c.esi);  // 00331640 push esi
    Push(c, c.edi);  // 00331641 push edi
    Push(c, 0x0u);  // 00331642 push 0x00
    Push(c, 0x8u);  // 00331644 push 0x08
    Push(c, 0xF0u);  // 00331646 push 0xF0
    Push(c, 0x140u);  // 0033164B push 0x140
    c.esi = c.ecx;  // 00331650 mov esi, ecx
    Push(c, c.eax);  // 00331652 push eax
    c.edi = 0x5u;  // 00331653 mov edi, 0x05
    CallAt(c, 0x00315210, 0x0033165D);  // 00331658 call 0x00315210
    W16(c.esi + 0x2Au, uint16_t(uint32_t(R16(c.esi + 0x2Au)) | 0x180u));  // 0033165D or word ptr [esi+0x2A], 0x180
    c.edi = Pop(c);  // 00331663 pop edi
    W32(c.esi, 0x8289F8u);  // 00331664 mov dword ptr [esi], 0x8289F8
    W8(c.esi + 0x33u, uint8_t(0x0u));  // 0033166A mov byte ptr [esi+0x33], 0x00
    W32(c.esi + 0x34u, 0x0u);  // 0033166E mov dword ptr [esi+0x34], 0x00
    W8(c.esi + 0x40u, uint8_t(0x1u));  // 00331675 mov byte ptr [esi+0x40], 0x01
    c.eax = c.esi;  // 00331679 mov eax, esi
    c.esi = Pop(c);  // 0033167B pop esi
    return Ret(c);  // 0033167C ret
}

// Func_00339170 (00339170): not in the symbol list
void Func_00339170(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    LoadSS(c, 0, R32(0x8DDAA8u));  // 00339170 movss xmm0, dword ptr [0x008DDAA8]
    Push(c, c.esi);  // 00339178 push esi
    c.esi = c.ecx;  // 00339179 mov esi, ecx
    W32(c.esi + 0x40u, c.xmm[0].u[0]);  // 0033917B movss [esi+0x40], xmm0
    W8(c.esi + 0x44u, uint8_t(0x0u));  // 00339180 mov byte ptr [esi+0x44], 0x00
    W32(c.esi + 0x48u, 0x0u);  // 00339184 mov dword ptr [esi+0x48], 0x00
    c.eax = R32(0x8DCE44u);  // 0033918B mov eax, [0x008DCE44]
    if (int32_t(c.eax) < 0) {  // 00339192 jnl 0x003391A6
        c.eax = R32(c.esi + 0x3Cu);  // 00339194 mov eax, [esi+0x3C]
        if (c.eax == 0) {  // 00339199 jnz 0x003391A2
            W32(c.esi + 0x3Cu, 0x1u);  // 0033919B mov dword ptr [esi+0x3C], 0x01
        }
        Push(c, 0x1u);  // 003391A2 push 0x01
        goto loc_003391A8;  // 003391A4 jmp 0x003391A8
    }
    Push(c, 0x0u);  // 003391A6 push 0x00
loc_003391A8:
    c.eax = R32(c.esi + 0x4u);  // 003391A8 mov eax, [esi+0x04]
    c.ecx = R32(c.eax);  // 003391AB mov ecx, [eax]
    c.edx = R32(c.ecx);  // 003391AD mov edx, [ecx]
    CallAt(c, R32(c.edx + 0x20u), 0x003391B2);  // 003391AF call [edx+0x20]
    ua = uint32_t(R8(0x8DD1CFu)); ub = 0x1u;
    c.eax = R32(c.esi + 0x4u);  // 003391B9 mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0xCu);  // 003391BC mov ecx, [eax+0x0C]
    c.edx = R32(c.ecx);  // 003391BF mov edx, [ecx]
    if (ua == ub) {  // 003391C1 jnz 0x003391CC
        Push(c, 0x1u);  // 003391C3 push 0x01
        CallAt(c, R32(c.edx + 0x20u), 0x003391C8);  // 003391C5 call [edx+0x20]
        Push(c, 0x1u);  // 003391C8 push 0x01
        goto loc_003391D3;  // 003391CA jmp 0x003391D3
    }
    Push(c, 0x0u);  // 003391CC push 0x00
    CallAt(c, R32(c.edx + 0x20u), 0x003391D1);  // 003391CE call [edx+0x20]
    Push(c, 0x0u);  // 003391D1 push 0x00
loc_003391D3:
    c.eax = R32(c.esi + 0x4u);  // 003391D3 mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x10u);  // 003391D6 mov ecx, [eax+0x10]
    c.edx = R32(c.ecx);  // 003391D9 mov edx, [ecx]
    CallAt(c, R32(c.edx + 0x20u), 0x003391DE);  // 003391DB call [edx+0x20]
    c.ecx = c.esi;  // 003391DE mov ecx, esi
    CallAt(c, 0x00314B20, 0x003391E5);  // 003391E0 call 0x00314B20
    c.ecx = R32(c.esi + 0x3Cu);  // 003391E5 mov ecx, [esi+0x3C]
    c.eax = R32(c.esi);  // 003391E8 mov eax, [esi]
    Push(c, 0x1u);  // 003391EA push 0x01
    Push(c, c.ecx);  // 003391EC push ecx
    c.ecx = c.esi;  // 003391ED mov ecx, esi
    CallAt(c, R32(c.eax + 0x88u), 0x003391F5);  // 003391EF call [eax+0x88]
    SetLow8(c.eax, uint32_t(R8(0x95F91Au)));  // 003391F5 mov al, byte ptr [0x0095F91A]
    ua = (c.eax & 0xFF);
    c.esi = Pop(c);  // 003391FC pop esi
    if (ua != 0) goto loc_00339234;  // 003391FD jnz 0x00339234
    Push(c, 0x82CACCu);  // 003391FF push 0x82CACC
    CallAt(c, 0x00332030, 0x00339209);  // 00339204 call 0x00332030
    c.esp = c.esp + 0x4u;  // 00339209 add esp, 0x04
    if ((c.eax & 0xFF) == 0) goto loc_00339234;  // 0033920E jz 0x00339234
    c.edx = R32(0x95F458u);  // 00339210 mov edx, [0x0095F458]
    Push(c, 0x43F00000u);  // 00339216 push 0x43F00000
    Push(c, 0x44200000u);  // 0033921B push 0x44200000
    Push(c, 0x0u);  // 00339220 push 0x00
    Push(c, 0x0u);  // 00339222 push 0x00
    Push(c, c.edx);  // 00339224 push edx
    CallAt(c, 0x0005DED0, 0x0033922A);  // 00339225 call 0x0005DED0
    c.esp = c.esp + 0x14u;  // 0033922A add esp, 0x14
    W8(0x95F91Au, uint8_t(0x1u));  // 0033922D mov byte ptr [0x0095F91A], 0x01
loc_00339234:
    return Ret(c);  // 00339234 ret
}

// Func_00339240 (00339240): not in the symbol list
void Func_00339240(X86Context& c) {
    double da = 0, db = 0;
    Push(c, c.edi);  // 00339240 push edi
    c.edi = c.ecx;  // 00339241 mov edi, ecx
    c.eax = R32(c.edi + 0x38u);  // 00339243 mov eax, [edi+0x38]
    if (c.eax == 0) goto loc_00339334;  // 00339248 jz 0x00339334
    SetLow8(c.eax, uint32_t(R8(0x8DCE55u)));  // 0033924E mov al, byte ptr [0x008DCE55]
    if ((c.eax & 0xFF) != 0) {  // 00339255 jz 0x0033929A
        Push(c, c.esi);  // 00339257 push esi
        Push(c, 0x1u);  // 00339258 push 0x01
        CallAt(c, 0x00316320, 0x0033925F);  // 0033925A call 0x00316320
        Push(c, 0x82DFEBu);  // 0033925F push 0x82DFEB
        c.esi = 0x82C530u;  // 00339264 mov esi, 0x82C530
        CallAt(c, 0x00332230, 0x0033926E);  // 00339269 call 0x00332230
        Push(c, 0x82DFEBu);  // 0033926E push 0x82DFEB
        c.esi = 0x82C528u;  // 00339273 mov esi, 0x82C528
        W8(0x95F46Du, uint8_t(0x1u));  // 00339278 mov byte ptr [0x0095F46D], 0x01
        CallAt(c, 0x00332230, 0x00339284);  // 0033927F call 0x00332230
        c.esp = c.esp + 0xCu;  // 00339284 add esp, 0x0C
        c.esi = Pop(c);  // 00339287 pop esi
        W8(0x8DCE55u, uint8_t(0x0u));  // 00339288 mov byte ptr [0x008DCE55], 0x00
        W8(0x95F91Au, uint8_t(0x0u));  // 0033928F mov byte ptr [0x0095F91A], 0x00
        c.edi = Pop(c);  // 00339296 pop edi
        return Ret(c, 0x4);  // 00339297 ret 0x04
    }
    SetLow8(c.eax, uint32_t(R8(0x95F91Au)));  // 0033929A mov al, byte ptr [0x0095F91A]
    if ((c.eax & 0xFF) != 0) goto loc_003392F5;  // 003392A1 jnz 0x003392F5
    c.ecx = c.edi;  // 003392A3 mov ecx, edi
    CallAt(c, 0x00314B20, 0x003392AA);  // 003392A5 call 0x00314B20
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.edi + 0x22u)))));  // 003392AA movsx eax, word ptr [edi+0x22]
    c.edx = R32(c.edi);  // 003392AE mov edx, [edi]
    Push(c, 0x1u);  // 003392B0 push 0x01
    Push(c, c.eax);  // 003392B2 push eax
    c.ecx = c.edi;  // 003392B3 mov ecx, edi
    W32(c.edi + 0x3Cu, c.eax);  // 003392B5 mov [edi+0x3C], eax
    CallAt(c, R32(c.edx + 0x88u), 0x003392BE);  // 003392B8 call [edx+0x88]
    SetLow8(c.eax, uint32_t(R8(0x95F91Au)));  // 003392BE mov al, byte ptr [0x0095F91A]
    if ((c.eax & 0xFF) != 0) goto loc_003392F5;  // 003392C5 jnz 0x003392F5
    Push(c, 0x82CACCu);  // 003392C7 push 0x82CACC
    CallAt(c, 0x00332030, 0x003392D1);  // 003392CC call 0x00332030
    c.esp = c.esp + 0x4u;  // 003392D1 add esp, 0x04
    if ((c.eax & 0xFF) == 0) goto loc_003392F5;  // 003392D6 jz 0x003392F5
    Push(c, 0x43F00000u);  // 003392D8 push 0x43F00000
    Push(c, 0x44200000u);  // 003392DD push 0x44200000
    Push(c, 0x0u);  // 003392E2 push 0x00
    Push(c, 0x0u);  // 003392E4 push 0x00
    CallAt(c, 0x0030FDC0, 0x003392EB);  // 003392E6 call 0x0030FDC0
    c.esp = c.esp + 0x10u;  // 003392EB add esp, 0x10
    W8(0x95F91Au, uint8_t(0x1u));  // 003392EE mov byte ptr [0x0095F91A], 0x01
loc_003392F5:
    CallAt(c, 0x00331FB0, 0x003392FA);  // 003392F5 call 0x00331FB0
    SetLow8(c.eax, uint32_t(R8(0x95F91Eu)));  // 003392FA mov al, byte ptr [0x0095F91E]
    if ((c.eax & 0xFF) != 0) goto loc_00339334;  // 00339301 jnz 0x00339334
    x87_push(c, double(F(0x8DDAA8u)));  // 00339303 fld [0x008DDAA8]
    { uint32_t ea = (uint32_t)(c.edi + 0x40u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Sub(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00339309 fsub [edi+0x40]
    { uint32_t ea = (uint32_t)(0x83ECB0u); x87_push(c, kernel::G<double>(ea)); }  // 0033930C fld [0x0083ECB0]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 00339312 fxch st1
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 00339314 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00339316 fstp st0
    if (da > db) {  // 00339318 jbe 0x00339326
        c.eax = R32(c.esp + 0x8u);  // 0033931A mov eax, [esp+0x08]
        Push(c, c.eax);  // 0033931E push eax
        c.ecx = c.edi;  // 0033931F mov ecx, edi
        CallAt(c, 0x00314BA0, 0x00339326);  // 00339321 call 0x00314BA0
    }
    c.ecx = uint32_t(int32_t(int16_t(uint32_t(R16(c.edi + 0x22u)))));  // 00339326 movsx ecx, word ptr [edi+0x22]
    Push(c, c.ecx);  // 0033932A push ecx
    CallAt(c, 0x00328E90, 0x00339330);  // 0033932B call 0x00328E90
    W8(c.edi + 0x44u, uint8_t(0x0u));  // 00339330 mov byte ptr [edi+0x44], 0x00
loc_00339334:
    c.edi = Pop(c);  // 00339334 pop edi
    return Ret(c, 0x4);  // 00339335 ret 0x04
}

// Func_00339340 (00339340): not in the symbol list
void Func_00339340(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x95F8F8u);  // 00339340 mov eax, [0x0095F8F8]
    Push(c, c.esi);  // 00339345 push esi
    c.esi = c.ecx;  // 00339346 mov esi, ecx
    c.ecx = R32(c.eax + 0x4u);  // 00339348 mov ecx, [eax+0x04]
    c.edx = R32(c.ecx + 0x3Cu);  // 0033934B mov edx, [ecx+0x3C]
    Push(c, c.edi);  // 0033934E push edi
    c.edi = 0x8DCE30u;  // 0033934F mov edi, 0x8DCE30
    W32(c.edx + 0x5Cu, 0x0u);  // 00339354 mov dword ptr [edx+0x5C], 0x00
    CallAt(c, 0x00332E20, 0x00339360);  // 0033935B call 0x00332E20
    LoadSS(c, 0, R32(0x8DDAA8u));  // 00339360 movss xmm0, dword ptr [0x008DDAA8]
    c.eax = R32(c.esi + 0x38u);  // 00339368 mov eax, [esi+0x38]
    ua = c.eax;
    W32(c.esi + 0x40u, c.xmm[0].u[0]);  // 0033936D movss [esi+0x40], xmm0
    W8(c.esi + 0x44u, uint8_t(0x0u));  // 00339372 mov byte ptr [esi+0x44], 0x00
    W32(c.esi + 0x48u, 0x0u);  // 00339376 mov dword ptr [esi+0x48], 0x00
    if (ua == 0) goto loc_003393DF;  // 0033937D jz 0x003393DF
    c.eax = R32(c.esi + 0x3Cu);  // 0033937F mov eax, [esi+0x3C]
    Push(c, c.eax);  // 00339382 push eax
    c.edi = c.esi;  // 00339383 mov edi, esi
    CallAt(c, 0x00328E90, 0x0033938A);  // 00339385 call 0x00328E90
    c.ecx = c.esi;  // 0033938A mov ecx, esi
    CallAt(c, 0x00314B20, 0x00339391);  // 0033938C call 0x00314B20
    c.eax = R32(c.esi + 0x3Cu);  // 00339391 mov eax, [esi+0x3C]
    c.edx = R32(c.esi);  // 00339394 mov edx, [esi]
    Push(c, 0x1u);  // 00339396 push 0x01
    Push(c, c.eax);  // 00339398 push eax
    c.ecx = c.esi;  // 00339399 mov ecx, esi
    CallAt(c, R32(c.edx + 0x88u), 0x003393A1);  // 0033939B call [edx+0x88]
    SetLow8(c.eax, uint32_t(R8(0x95F91Au)));  // 003393A1 mov al, byte ptr [0x0095F91A]
    if ((c.eax & 0xFF) != 0) goto loc_003393DF;  // 003393A8 jnz 0x003393DF
    Push(c, 0x82CACCu);  // 003393AA push 0x82CACC
    CallAt(c, 0x00332030, 0x003393B4);  // 003393AF call 0x00332030
    c.esp = c.esp + 0x4u;  // 003393B4 add esp, 0x04
    if ((c.eax & 0xFF) == 0) goto loc_003393DF;  // 003393B9 jz 0x003393DF
    c.ecx = R32(0x95F458u);  // 003393BB mov ecx, [0x0095F458]
    Push(c, 0x43F00000u);  // 003393C1 push 0x43F00000
    Push(c, 0x44200000u);  // 003393C6 push 0x44200000
    Push(c, 0x0u);  // 003393CB push 0x00
    Push(c, 0x0u);  // 003393CD push 0x00
    Push(c, c.ecx);  // 003393CF push ecx
    CallAt(c, 0x0005DED0, 0x003393D5);  // 003393D0 call 0x0005DED0
    c.esp = c.esp + 0x14u;  // 003393D5 add esp, 0x14
    W8(0x95F91Au, uint8_t(0x1u));  // 003393D8 mov byte ptr [0x0095F91A], 0x01
loc_003393DF:
    c.edi = Pop(c);  // 003393DF pop edi
    c.esi = Pop(c);  // 003393E0 pop esi
    return Ret(c);  // 003393E1 ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(003311C0) { decomp::exact::Func_003311C0(ctx); }
DECOMP_FUNC(00331640) { decomp::exact::Func_00331640(ctx); }
DECOMP_FUNC(00339170) { decomp::exact::Func_00339170(ctx); }
DECOMP_FUNC(00339240) { decomp::exact::Func_00339240(ctx); }
DECOMP_FUNC(00339340) { decomp::exact::Func_00339340(ctx); }
