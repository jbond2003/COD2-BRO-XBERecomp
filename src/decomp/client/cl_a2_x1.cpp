// client/cl: functions written register for register, with the calls, the stack and the registers as the game leaves them.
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

// FE_SetupXboxLiveSingle (00223260): fills the single player Xbox Live menu items
void FE_SetupXboxLiveSingle(X86Context& c) {
    Push(c, c.ecx);  // 00223260 push ecx
    Push(c, c.ebx);  // 00223261 push ebx
    Push(c, c.edi);  // 00223262 push edi
    c.edi = R32(c.esi);  // 00223263 mov edi, [esi]
    Push(c, 0x0u);  // 00223265 push 0x00
    Push(c, c.eax);  // 00223267 push eax
    c.ebx = 0x83C9FCu;  // 00223268 mov ebx, 0x83C9FC
    W32(c.esi + 0x34u, c.eax);  // 0022326D mov [esi+0x34], eax
    CallAt(c, 0x003215C0, 0x00223275);  // 00223270 call 0x003215C0
    Push(c, c.eax);  // 00223275 push eax
    Push(c, 0x0u);  // 00223276 push 0x00
    c.ecx = c.esi;  // 00223278 mov ecx, esi
    CallAt(c, R32(c.edi + 0x4u), 0x0022327D);  // 0022327A call [edi+0x04]
    c.eax = R32(c.esi + 0x34u);  // 0022327D mov eax, [esi+0x34]
    c.edi = R32(c.esi);  // 00223280 mov edi, [esi]
    Push(c, 0x0u);  // 00223282 push 0x00
    Push(c, c.eax);  // 00223284 push eax
    c.ebx = 0x83C9ECu;  // 00223285 mov ebx, 0x83C9EC
    CallAt(c, 0x003215C0, 0x0022328F);  // 0022328A call 0x003215C0
    Push(c, c.eax);  // 0022328F push eax
    Push(c, 0x1u);  // 00223290 push 0x01
    c.ecx = c.esi;  // 00223292 mov ecx, esi
    CallAt(c, R32(c.edi + 0x4u), 0x00223297);  // 00223294 call [edi+0x04]
    c.ecx = R32(c.esi + 0x34u);  // 00223297 mov ecx, [esi+0x34]
    c.edi = R32(c.esi);  // 0022329A mov edi, [esi]
    Push(c, 0x0u);  // 0022329C push 0x00
    Push(c, c.ecx);  // 0022329E push ecx
    c.ebx = 0x83C9E0u;  // 0022329F mov ebx, 0x83C9E0
    CallAt(c, 0x003215C0, 0x002232A9);  // 002232A4 call 0x003215C0
    Push(c, c.eax);  // 002232A9 push eax
    Push(c, 0x2u);  // 002232AA push 0x02
    c.ecx = c.esi;  // 002232AC mov ecx, esi
    CallAt(c, R32(c.edi + 0x4u), 0x002232B1);  // 002232AE call [edi+0x04]
    c.edx = R32(c.esi + 0x4u);  // 002232B1 mov edx, [esi+0x04]
    c.ecx = R32(c.edx);  // 002232B4 mov ecx, [edx]
    c.eax = R32(c.ecx);  // 002232B6 mov eax, [ecx]
    Push(c, 0x83C9CCu);  // 002232B8 push 0x83C9CC
    CallAt(c, R32(c.eax + 0x30u), 0x002232C0);  // 002232BD call [eax+0x30]
    c.ecx = R32(c.esi + 0x4u);  // 002232C0 mov ecx, [esi+0x04]
    c.ecx = R32(c.ecx + 0x4u);  // 002232C3 mov ecx, [ecx+0x04]
    c.edx = R32(c.ecx);  // 002232C6 mov edx, [ecx]
    Push(c, 0x83CA34u);  // 002232C8 push 0x83CA34
    CallAt(c, R32(c.edx + 0x30u), 0x002232D0);  // 002232CD call [edx+0x30]
    c.eax = R32(c.esi + 0x4u);  // 002232D0 mov eax, [esi+0x04]
    c.ecx = R32(c.eax + 0x8u);  // 002232D3 mov ecx, [eax+0x08]
    c.edx = R32(c.ecx);  // 002232D6 mov edx, [ecx]
    Push(c, 0x83CA5Cu);  // 002232D8 push 0x83CA5C
    CallAt(c, R32(c.edx + 0x30u), 0x002232E0);  // 002232DD call [edx+0x30]
    c.eax = R32(c.esi + 0x34u);  // 002232E0 mov eax, [esi+0x34]
    Push(c, c.eax);  // 002232E3 push eax
    c.ebx = 0x82CBD0u;  // 002232E4 mov ebx, 0x82CBD0
    CallAt(c, 0x003215C0, 0x002232EE);  // 002232E9 call 0x003215C0
    Push(c, 0x98u);  // 002232EE push 0x98
    c.edi = c.eax;  // 002232F3 mov edi, eax
    CallAt(c, 0x00042C10, 0x002232FA);  // 002232F5 call 0x00042C10
    c.ebx = c.eax;  // 002232FA mov ebx, eax
    c.esp = c.esp + 0x4u;  // 002232FC add esp, 0x04
    if (c.ebx != 0) {  // 00223301 jz 0x0022335A
        c.edx = R32(c.edi);  // 00223303 mov edx, [edi]
        c.eax = c.esp + 0x8u;  // 00223305 lea eax, [esp+0x08]
        Push(c, c.eax);  // 00223309 push eax
        c.ecx = c.edi;  // 0022330A mov ecx, edi
        CallAt(c, R32(c.edx + 0xB4u), 0x00223312);  // 0022330C call [edx+0xB4]
        c.ecx = R32(c.eax);  // 00223312 mov ecx, [eax]
        c.edx = R32(c.edi);  // 00223314 mov edx, [edi]
        Push(c, c.ecx);  // 00223316 push ecx
        c.ecx = c.edi;  // 00223317 mov ecx, edi
        CallAt(c, R32(c.edx + 0xA4u), 0x0022331F);  // 00223319 call [edx+0xA4]
        c.eax = R32(c.edi);  // 0022331F mov eax, [edi]
        Push(c, c.ecx);  // 00223321 push ecx
        FstpF(c, c.esp);  // 00223322 fstp [esp]
        Push(c, 0x0u);  // 00223325 push 0x00
        Push(c, 0x0u);  // 00223327 push 0x00
        c.ecx = c.edi;  // 00223329 mov ecx, edi
        CallAt(c, R32(c.eax + 0xCCu), 0x00223331);  // 0022332B call [eax+0xCC]
        c.edx = R32(c.edi);  // 00223331 mov edx, [edi]
        Push(c, c.ecx);  // 00223333 push ecx
        c.ecx = c.edi;  // 00223334 mov ecx, edi
        FstpF(c, c.esp);  // 00223336 fstp [esp]
        CallAt(c, R32(c.edx + 0xC8u), 0x0022333F);  // 00223339 call [edx+0xC8]
        c.eax = R32(c.edi);  // 0022333F mov eax, [edi]
        Push(c, c.ecx);  // 00223341 push ecx
        c.ecx = c.edi;  // 00223342 mov ecx, edi
        FstpF(c, c.esp);  // 00223344 fstp [esp]
        CallAt(c, R32(c.eax + 0xB0u), 0x0022334D);  // 00223347 call [eax+0xB0]
        Push(c, c.eax);  // 0022334D push eax
        Push(c, c.ebx);  // 0022334E push ebx
        c.ecx = 0u;  // 0022334F xor ecx, ecx
        c.edx = 0u;  // 00223351 xor edx, edx
        CallAt(c, 0x00320690, 0x00223358);  // 00223353 call 0x00320690
        goto loc_0022335C;  // 00223358 jmp 0x0022335C
    }
    c.eax = 0u;  // 0022335A xor eax, eax
loc_0022335C:
    W32(c.esi + 0x38u, c.eax);  // 0022335C mov [esi+0x38], eax
    c.edx = R32(c.eax);  // 0022335F mov edx, [eax]
    Push(c, 0x1u);  // 00223361 push 0x01
    c.ecx = c.eax;  // 00223363 mov ecx, eax
    CallAt(c, R32(c.edx + 0x13Cu), 0x0022336B);  // 00223365 call [edx+0x13C]
    c.ecx = R32(c.esi + 0x38u);  // 0022336B mov ecx, [esi+0x38]
    c.eax = R32(c.ecx);  // 0022336E mov eax, [ecx]
    Push(c, 0x82C37Cu);  // 00223370 push 0x82C37C
    CallAt(c, R32(c.eax + 0x6Cu), 0x00223378);  // 00223375 call [eax+0x6C]
    c.edi = Pop(c);  // 00223378 pop edi
    c.ebx = Pop(c);  // 00223379 pop ebx
    c.ecx = Pop(c);  // 0022337A pop ecx
    return Ret(c);  // 0022337B ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(00223260) { decomp::exact::FE_SetupXboxLiveSingle(ctx); }
