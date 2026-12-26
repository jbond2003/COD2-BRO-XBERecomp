// script / GELA mission section, agent 1 round 73: gela level script functions (one per code shape; the functions of
// the same shape elsewhere are generated from these), drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes, SEH frames
// and return addresses as the game.
#include "decomp/fpu.h"
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;
inline double& ST(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }
inline void FstpF(X86Context& c, uint32_t a) {
    kernel::G<float>(a) = float(ST(c, 0));
    x87_pop(c);
}

// BroLvl_gela_Event10KellyTalk_WaitLoop_5B8A40 (005B8A40): a piece of BroLvl_gela_Event10KellyTalk (+0x1D0); calls Scr_Wait; the script interface's 0x922188, 0x92272C; a loop; no return of its own (runs on or jumps on)
void BroLvl_gela_Event10KellyTalk_WaitLoop_5B8A40(X86Context& c) {
    Push(c, c.esi);  // 005B8A40 push esi
    Push(c, c.edi);  // 005B8A41 push edi
    c.edi = R32(c.esp + 0xCu);  // 005B8A42 mov edi, [esp+0x0C]
    Push(c, 0x6730AE8u);  // 005B8A46 push 0x6730AE8
    Push(c, c.edi);  // 005B8A4B push edi
    CallAt(c, R32(0x922188u), 0x005B8A52);  // 005B8A4C call [0x00922188]
    c.esi = R32(c.esp + 0x18u);  // 005B8A52 mov esi, [esp+0x18]
    c.esp = c.esp + 0x8u;  // 005B8A56 add esp, 0x08
    c.esp = c.esp;  // 005B8A59 lea esp, [esp]
loc_005B8A60:
    Push(c, c.esi);  // 005B8A60 push esi
    Push(c, c.edi);  // 005B8A61 push edi
    CallAt(c, R32(0x92272Cu), 0x005B8A68);  // 005B8A62 call [0x0092272C]
    Push(c, 0x3F000000u);  // 005B8A68 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x005B8A72);  // 005B8A6D call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 005B8A72 add esp, 0x0C
    goto loc_005B8A60;  // 005B8A75 jmp 0x005B8A60
}

// BroLvl_gela_WaitLoop_5BA3F0 (005BA3F0): the texts ffFA; calls Scr_Wait; the script interface's 0x922188, 0x922230, 0x9228CC, 0x9228D4; a loop; no return of its own (runs on or jumps on)
void BroLvl_gela_WaitLoop_5BA3F0(X86Context& c) {
    c.esp = c.esp - 0xCu;  // 005BA3F0 sub esp, 0x0C
    Push(c, c.esi);  // 005BA3F3 push esi
    c.esi = R32(c.esp + 0x14u);  // 005BA3F4 mov esi, [esp+0x14]
    Push(c, 0x6730AE8u);  // 005BA3F8 push 0x6730AE8
    Push(c, c.esi);  // 005BA3FD push esi
    CallAt(c, R32(0x922188u), 0x005BA404);  // 005BA3FE call [0x00922188]
    c.esp = c.esp + 0x8u;  // 005BA404 add esp, 0x08
    goto loc_005BA410;  // 005BA407 jmp 0x005BA410
loc_005BA410:
    Push(c, 0x40C9999Au);  // 005BA410 push 0x40C9999A
    CallAt(c, R32(0x922230u), 0x005BA41B);  // 005BA415 call [0x00922230]
    { uint32_t ea = (uint32_t)(0x808A98u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 005BA41B fadd [0x00808A98]
    FstpF(c, c.esp);  // 005BA421 fstp [esp]
    CallAt(c, 0x0011E4F0, 0x005BA429);  // 005BA424 call 0x0011E4F0
    c.xmm[0] = X86Xmm{};  // 005BA429 xorps xmm0, xmm0
    c.ecx = R32(0x921EBCu);  // 005BA42C mov ecx, [0x00921EBC]
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 005BA432 movss [esp+0x08], xmm0
    LoadSS(c, 0, R32(0x83F14Cu));  // 005BA438 movss xmm0, dword ptr [0x0083F14C]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 005BA440 movss [esp+0x0C], xmm0
    LoadSS(c, 0, R32(0x83EB90u));  // 005BA446 movss xmm0, dword ptr [0x0083EB90]
    c.eax = c.esp + 0x8u;  // 005BA44E lea eax, [esp+0x08]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 005BA452 movss [esp+0x10], xmm0
    c.edx = R32(c.ecx + 0x7F8u);  // 005BA458 mov edx, [ecx+0x7F8]
    Push(c, c.eax);  // 005BA45E push eax
    Push(c, c.edx);  // 005BA45F push edx
    Push(c, c.esi);  // 005BA460 push esi
    CallAt(c, R32(0x9228CCu), 0x005BA467);  // 005BA461 call [0x009228CC]
    Push(c, c.esi);  // 005BA467 push esi
    CallAt(c, R32(0x9228D4u), 0x005BA46E);  // 005BA468 call [0x009228D4]
    c.esp = c.esp + 0x14u;  // 005BA46E add esp, 0x14
    goto loc_005BA410;  // 005BA471 jmp 0x005BA410
}

// BroLvl_gela_WaitLoop_5BA409 (005BA409): a piece of FUN_005ba3f0 (+0x19); the texts ffFA; calls Scr_Wait; the script interface's 0x922230, 0x9228CC, 0x9228D4; a loop; no return of its own (runs on or jumps on)
void BroLvl_gela_WaitLoop_5BA409(X86Context& c) {
    c.esp = c.esp;  // 005BA409 lea esp, [esp]
loc_005BA410:
    Push(c, 0x40C9999Au);  // 005BA410 push 0x40C9999A
    CallAt(c, R32(0x922230u), 0x005BA41B);  // 005BA415 call [0x00922230]
    { uint32_t ea = (uint32_t)(0x808A98u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 005BA41B fadd [0x00808A98]
    FstpF(c, c.esp);  // 005BA421 fstp [esp]
    CallAt(c, 0x0011E4F0, 0x005BA429);  // 005BA424 call 0x0011E4F0
    c.xmm[0] = X86Xmm{};  // 005BA429 xorps xmm0, xmm0
    c.ecx = R32(0x921EBCu);  // 005BA42C mov ecx, [0x00921EBC]
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 005BA432 movss [esp+0x08], xmm0
    LoadSS(c, 0, R32(0x83F14Cu));  // 005BA438 movss xmm0, dword ptr [0x0083F14C]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 005BA440 movss [esp+0x0C], xmm0
    LoadSS(c, 0, R32(0x83EB90u));  // 005BA446 movss xmm0, dword ptr [0x0083EB90]
    c.eax = c.esp + 0x8u;  // 005BA44E lea eax, [esp+0x08]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 005BA452 movss [esp+0x10], xmm0
    c.edx = R32(c.ecx + 0x7F8u);  // 005BA458 mov edx, [ecx+0x7F8]
    Push(c, c.eax);  // 005BA45E push eax
    Push(c, c.edx);  // 005BA45F push edx
    Push(c, c.esi);  // 005BA460 push esi
    CallAt(c, R32(0x9228CCu), 0x005BA467);  // 005BA461 call [0x009228CC]
    Push(c, c.esi);  // 005BA467 push esi
    CallAt(c, R32(0x9228D4u), 0x005BA46E);  // 005BA468 call [0x009228D4]
    c.esp = c.esp + 0x14u;  // 005BA46E add esp, 0x14
    goto loc_005BA410;  // 005BA471 jmp 0x005BA410
}

// BroLvl_gela_WaitTillLoop_5BC9D0 (005BC9D0): calls Scr_WaitTill; the script interface's 0x922B90, 0x9228D4; a loop
void BroLvl_gela_WaitTillLoop_5BC9D0(X86Context& c) {
    Push(c, c.esi);  // 005BC9D0 push esi
    c.esi = R32(c.esp + 0x8u);  // 005BC9D1 mov esi, [esp+0x08]
    Push(c, c.edi);  // 005BC9D5 push edi
    Push(c, c.esi);  // 005BC9D6 push esi
    CallAt(c, R32(0x922B90u), 0x005BC9DD);  // 005BC9D7 call [0x00922B90]
    c.ecx = 0u;  // 005BC9DD xor ecx, ecx
    c.esp = c.esp + 0x4u;  // 005BC9DF add esp, 0x04
    SetLow8(c.ecx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 005BC9E4 setnle cl
    c.eax = c.ecx;  // 005BC9E7 mov eax, ecx
    if (c.eax == 0) goto loc_005BCA12;  // 005BC9EB jz 0x005BCA12
    c.edi = 0xAC1C7BACu;  // 005BC9ED mov edi, 0xAC1C7BAC
loc_005BC9F2:
    Push(c, c.edi);  // 005BC9F2 push edi
    Push(c, c.ecx);  // 005BC9F3 push ecx
    c.eax = c.esp;  // 005BC9F4 mov eax, esp
    W32(c.eax, c.esi);  // 005BC9F6 mov [eax], esi
    CallAt(c, 0x0011E570, 0x005BC9FD);  // 005BC9F8 call 0x0011E570
    Push(c, c.esi);  // 005BC9FD push esi
    CallAt(c, R32(0x9228D4u), 0x005BCA04);  // 005BC9FE call [0x009228D4]
    Push(c, c.esi);  // 005BCA04 push esi
    CallAt(c, R32(0x922B90u), 0x005BCA0B);  // 005BCA05 call [0x00922B90]
    c.esp = c.esp + 0x10u;  // 005BCA0B add esp, 0x10
    if (int32_t(c.eax) > 0) goto loc_005BC9F2;  // 005BCA10 jnle 0x005BC9F2
loc_005BCA12:
    c.edi = Pop(c);  // 005BCA12 pop edi
    c.esi = Pop(c);  // 005BCA13 pop esi
    return Ret(c);  // 005BCA14 ret
}

// BroLvl_gela_WaitOnZone_WaitOnObject_5BD7B0 (005BD7B0): calls Scr_WaitOnObject, ScriptString_Release; the script interface's 0x922494; an SEH frame
void BroLvl_gela_WaitOnZone_WaitOnObject_5BD7B0(X86Context& c) {
    const uint32_t x86_frame = c.esp;
    try {
    c.eax = R32(c.fs_base);  // 005BD7B0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 005BD7B6 push 0xFFFFFFFF
    Push(c, 0x34EE9Du);  // 005BD7B8 push 0x34EE9D
    Push(c, c.eax);  // 005BD7BD push eax
    W32(c.fs_base, c.esp);  // 005BD7BE mov fs:[0x00000000], esp
    c.eax = c.esp + 0x10u;  // 005BD7C5 lea eax, [esp+0x10]
    Push(c, c.eax);  // 005BD7C9 push eax
    W32(c.esp + 0xCu, 0x0u);  // 005BD7CA mov dword ptr [esp+0x0C], 0x00
    CallAt(c, R32(0x922494u), 0x005BD7D8);  // 005BD7D2 call [0x00922494]
    Push(c, c.eax);  // 005BD7D8 push eax
    CallAt(c, 0x0011E780, 0x005BD7DE);  // 005BD7D9 call 0x0011E780
    c.esp = c.esp + 0x8u;  // 005BD7DE add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 005BD7E1 lea ecx, [esp+0x10]
    W32(c.esp + 0x8u, 0xFFFFFFFFu);  // 005BD7E5 mov dword ptr [esp+0x08], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005BD7F2);  // 005BD7ED call 0x0011D640
    c.ecx = R32(c.esp);  // 005BD7F2 mov ecx, [esp]
    W32(c.fs_base, c.ecx);  // 005BD7F5 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0xCu;  // 005BD7FC add esp, 0x0C
    return Ret(c);  // 005BD7FF ret
    } catch (const X86Resume& r) { if (r.esp >= x86_frame) throw; x86_resume(c, kernel::g_base, r); }  // the generated function's resume block
}

// BroLvl_gela_FindZoneAndWait_WaitOnObject_5BD800 (005BD800): calls Scr_WaitOnObject, ScriptString_Release; the script interface's 0x922494, 0x9224A4; an SEH frame
void BroLvl_gela_FindZoneAndWait_WaitOnObject_5BD800(X86Context& c) {
    const uint32_t x86_frame = c.esp;
    try {
    c.eax = R32(c.fs_base);  // 005BD800 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 005BD806 push 0xFFFFFFFF
    Push(c, 0x34EEAFu);  // 005BD808 push 0x34EEAF
    Push(c, c.eax);  // 005BD80D push eax
    W32(c.fs_base, c.esp);  // 005BD80E mov fs:[0x00000000], esp
    Push(c, c.esi);  // 005BD815 push esi
    c.eax = c.esp + 0x14u;  // 005BD816 lea eax, [esp+0x14]
    Push(c, c.eax);  // 005BD81A push eax
    W32(c.esp + 0x10u, 0x0u);  // 005BD81B mov dword ptr [esp+0x10], 0x00
    CallAt(c, R32(0x922494u), 0x005BD829);  // 005BD823 call [0x00922494]
    c.esi = c.eax;  // 005BD829 mov esi, eax
    Push(c, 0x0u);  // 005BD82B push 0x00
    Push(c, c.esi);  // 005BD82D push esi
    CallAt(c, R32(0x9224A4u), 0x005BD834);  // 005BD82E call [0x009224A4]
    Push(c, c.esi);  // 005BD834 push esi
    CallAt(c, 0x0011E780, 0x005BD83A);  // 005BD835 call 0x0011E780
    c.esp = c.esp + 0x10u;  // 005BD83A add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 005BD83D lea ecx, [esp+0x14]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 005BD841 mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005BD84E);  // 005BD849 call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 005BD84E mov ecx, [esp+0x04]
    c.eax = c.esi;  // 005BD852 mov eax, esi
    W32(c.fs_base, c.ecx);  // 005BD854 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 005BD85B pop esi
    c.esp = c.esp + 0xCu;  // 005BD85C add esp, 0x0C
    return Ret(c);  // 005BD85F ret
    } catch (const X86Resume& r) { if (r.esp >= x86_frame) throw; x86_resume(c, kernel::g_base, r); }  // the generated function's resume block
}

// BroLvl_gela_RunOn_5BDEB0 (005BDEB0): calls Scr_WaitTillArgsNoFlag; the script interface's 0x9225D4
void BroLvl_gela_RunOn_5BDEB0(X86Context& c) {
    Push(c, c.esi);  // 005BDEB0 push esi
    c.esi = R32(c.esp + 0x8u);  // 005BDEB1 mov esi, [esp+0x08]
    Push(c, c.ecx);  // 005BDEB5 push ecx
    c.eax = c.esp;  // 005BDEB6 mov eax, esp
    Push(c, c.ecx);  // 005BDEB8 push ecx
    W32(c.eax, 0x0u);  // 005BDEB9 mov dword ptr [eax], 0x00
    c.eax = c.esp;  // 005BDEBF mov eax, esp
    W32(c.eax, 0x0u);  // 005BDEC1 mov dword ptr [eax], 0x00
    c.eax = 0x25C145F6u;  // 005BDEC7 mov eax, 0x25C145F6
    Push(c, c.eax);  // 005BDECC push eax
    c.ecx = 0x485DE552u;  // 005BDECD mov ecx, 0x485DE552
    Push(c, c.ecx);  // 005BDED2 push ecx
    Push(c, c.ecx);  // 005BDED3 push ecx
    c.eax = c.esp;  // 005BDED4 mov eax, esp
    W32(c.eax, c.esi);  // 005BDED6 mov [eax], esi
    CallAt(c, 0x0011E6D0, 0x005BDEDD);  // 005BDED8 call 0x0011E6D0
    c.eax = R32(0x8C992Cu);  // 005BDEDD mov eax, [0x008C992C]
    Push(c, 0x0u);  // 005BDEE2 push 0x00
    Push(c, c.eax);  // 005BDEE4 push eax
    Push(c, c.esi);  // 005BDEE5 push esi
    CallAt(c, R32(0x9225D4u), 0x005BDEEC);  // 005BDEE6 call [0x009225D4]
    c.esp = c.esp + 0x20u;  // 005BDEEC add esp, 0x20
    c.esi = Pop(c);  // 005BDEEF pop esi
    return Ret(c);  // 005BDEF0 ret
}

// BroLvl_gela_Wait_5BF370 (005BF370): the texts BG_GELA_PATH; calls Scr_Wait, ScriptString_FromText, ScriptString_Release; the script interface's 0x922314, 0x922308; an SEH frame
void BroLvl_gela_Wait_5BF370(X86Context& c) {
    const uint32_t x86_frame = c.esp;
    try {
    Push(c, 0xFFFFFFFFu);  // 005BF370 push 0xFFFFFFFF
    Push(c, 0x34F11Bu);  // 005BF372 push 0x34F11B
    c.eax = R32(c.fs_base);  // 005BF377 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005BF37D push eax
    W32(c.fs_base, c.esp);  // 005BF37E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 005BF385 push ecx
    Push(c, 0x3F800000u);  // 005BF386 push 0x3F800000
    CallAt(c, R32(0x922314u), 0x005BF391);  // 005BF38B call [0x00922314]
    Push(c, 0x3E800000u);  // 005BF391 push 0x3E800000
    CallAt(c, 0x0011E4F0, 0x005BF39B);  // 005BF396 call 0x0011E4F0
    c.esp = c.esp + 0x8u;  // 005BF39B add esp, 0x08
    Push(c, 0x808E98u);  // 005BF39E push 0x808E98
    c.ecx = c.esp + 0x4u;  // 005BF3A3 lea ecx, [esp+0x04]
    CallAt(c, 0x0011EB50, 0x005BF3AC);  // 005BF3A7 call 0x0011EB50
    c.eax = c.esp;  // 005BF3AC lea eax, [esp]
    Push(c, c.eax);  // 005BF3AF push eax
    W32(c.esp + 0x10u, 0x0u);  // 005BF3B0 mov dword ptr [esp+0x10], 0x00
    CallAt(c, R32(0x922308u), 0x005BF3BE);  // 005BF3B8 call [0x00922308]
    c.esp = c.esp + 0x4u;  // 005BF3BE add esp, 0x04
    c.ecx = c.esp;  // 005BF3C1 lea ecx, [esp]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 005BF3C4 mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005BF3D1);  // 005BF3CC call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 005BF3D1 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 005BF3D5 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 005BF3DC add esp, 0x10
    return Ret(c);  // 005BF3DF ret
    } catch (const X86Resume& r) { if (r.esp >= x86_frame) throw; x86_resume(c, kernel::g_base, r); }  // the generated function's resume block
}

// BroLvl_gela_Event5UpBridge_Wait_5C3620 (005C3620): a piece of BroLvl_gela_Event5UpBridge (+0xC0); the texts trig_evnt06_wall_01, trig_evnt06_kcheck620, 630; calls ScriptString_FromText, BroLvl_gela_WaitTriggerOff, Scr_Wait, BroLvl_gela_DelayedTriggerOff, BroLvl_gela_SetFriendlyChain
void BroLvl_gela_Event5UpBridge_Wait_5C3620(X86Context& c) {
    Push(c, c.ecx);  // 005C3620 push ecx
    Push(c, c.ecx);  // 005C3621 push ecx
    c.ecx = c.esp;  // 005C3622 mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 005C3624 mov [esp+0x04], esp
    Push(c, 0x8094ACu);  // 005C3628 push 0x8094AC
    CallAt(c, 0x0011EB50, 0x005C3632);  // 005C362D call 0x0011EB50
    CallAt(c, 0x005BD600, 0x005C3637);  // 005C3632 call 0x005BD600
    Push(c, 0x3DCCCCCDu);  // 005C3637 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x005C3641);  // 005C363C call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005C3641 add esp, 0x04
    c.ecx = c.esp;  // 005C3644 mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 005C3646 mov [esp+0x04], esp
    Push(c, 0x809494u);  // 005C364A push 0x809494
    CallAt(c, 0x0011EB50, 0x005C3654);  // 005C364F call 0x0011EB50
    CallAt(c, 0x005C30F0, 0x005C3659);  // 005C3654 call 0x005C30F0
    c.ecx = c.esp;  // 005C3659 mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 005C365B mov [esp+0x04], esp
    Push(c, 0x809490u);  // 005C365F push 0x809490
    CallAt(c, 0x0011EB50, 0x005C3669);  // 005C3664 call 0x0011EB50
    CallAt(c, 0x005BD570, 0x005C366E);  // 005C3669 call 0x005BD570
    c.esp = c.esp + 0x8u;  // 005C366E add esp, 0x08
    return Ret(c);  // 005C3671 ret
}

// BroLvl_gela_Scr_StartThread_ent_GELA_3_Wait_5C4DC0 (005C4DC0): a piece of Scr_StartThread_ent_GELA_3 (+0x100); the texts trig_evnt09_ranger_counterattack, <Ranger> - Enemies spotted!, trig_evnt09_kcheck930; calls ScriptString_FromText, FUN_005bd690, ScrCall_SendGameMessageBoldCStr_LIBEATOR, Scr_Wait, BroLvl_gela_DelayedTriggerOff, ScrCall_SendGameMessageBoldCStr_GELA; no return of its own (runs on or jumps on)
void BroLvl_gela_Scr_StartThread_ent_GELA_3_Wait_5C4DC0(X86Context& c) {
    Push(c, c.ecx);  // 005C4DC0 push ecx
    c.eax = 0x93C97595u;  // 005C4DC1 mov eax, 0x93C97595
    Push(c, c.eax);  // 005C4DC6 push eax
    Push(c, c.ecx);  // 005C4DC7 push ecx
    c.ecx = c.esp;  // 005C4DC8 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 005C4DCA mov [esp+0x08], esp
    Push(c, 0x809938u);  // 005C4DCE push 0x809938
    CallAt(c, 0x0011EB50, 0x005C4DD8);  // 005C4DD3 call 0x0011EB50
    CallAt(c, 0x005BD690, 0x005C4DDD);  // 005C4DD8 call 0x005BD690
    Push(c, 0x80991Cu);  // 005C4DDD push 0x80991C
    CallAt(c, 0x005B45B0, 0x005C4DE7);  // 005C4DE2 call 0x005B45B0
    Push(c, 0x3DCCCCCDu);  // 005C4DE7 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x005C4DF1);  // 005C4DEC call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 005C4DF1 add esp, 0x0C
    c.ecx = c.esp;  // 005C4DF4 mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 005C4DF6 mov [esp+0x04], esp
    Push(c, 0x809904u);  // 005C4DFA push 0x809904
    CallAt(c, 0x0011EB50, 0x005C4E04);  // 005C4DFF call 0x0011EB50
    CallAt(c, 0x005C30F0, 0x005C4E09);  // 005C4E04 call 0x005C30F0
    Push(c, 0x40A00000u);  // 005C4E09 push 0x40A00000
    CallAt(c, 0x0011E4F0, 0x005C4E13);  // 005C4E0E call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 005C4E13 add esp, 0x0C
    W32(c.esp + 0x4u, 0x809888u);  // 005C4E16 mov dword ptr [esp+0x04], 0x809888
    return Jump(c, 0x006025B0);  // 005C4E1E jmp 0x006025B0
}

// BroLvl_gela_Scr_StartThread_ent_GELA_3_Wait_5C5180 (005C5180): a piece of Scr_StartThread_ent_GELA_3 (+0x4C0); the texts trig_evnt10_StreetA_1, <Point man> - Enemies spotted!, trig_evnt10_kcheck1020, Sarge - Clear that house <Player>., 1025; calls ScriptString_FromText, BroLvl_gela_WaitTriggerOff, ScrCall_SendGameMessageBoldCStr_GELA, Scr_Wait, BroLvl_gela_DelayedTriggerOff, BroLvl_gela_SetFriendlyChain
void BroLvl_gela_Scr_StartThread_ent_GELA_3_Wait_5C5180(X86Context& c) {
    Push(c, c.ecx);  // 005C5180 push ecx
    Push(c, c.ecx);  // 005C5181 push ecx
    c.ecx = c.esp;  // 005C5182 mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 005C5184 mov [esp+0x04], esp
    Push(c, 0x8099C0u);  // 005C5188 push 0x8099C0
    CallAt(c, 0x0011EB50, 0x005C5192);  // 005C518D call 0x0011EB50
    CallAt(c, 0x005BD600, 0x005C5197);  // 005C5192 call 0x005BD600
    Push(c, 0x8099A0u);  // 005C5197 push 0x8099A0
    CallAt(c, 0x006025B0, 0x005C51A1);  // 005C519C call 0x006025B0
    Push(c, 0x3DCCCCCDu);  // 005C51A1 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x005C51AB);  // 005C51A6 call 0x0011E4F0
    c.esp = c.esp + 0x8u;  // 005C51AB add esp, 0x08
    c.ecx = c.esp;  // 005C51AE mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 005C51B0 mov [esp+0x04], esp
    Push(c, 0x809988u);  // 005C51B4 push 0x809988
    CallAt(c, 0x0011EB50, 0x005C51BE);  // 005C51B9 call 0x0011EB50
    CallAt(c, 0x005C30F0, 0x005C51C3);  // 005C51BE call 0x005C30F0
    Push(c, 0x809964u);  // 005C51C3 push 0x809964
    CallAt(c, 0x006025B0, 0x005C51CD);  // 005C51C8 call 0x006025B0
    c.esp = c.esp + 0x4u;  // 005C51CD add esp, 0x04
    c.ecx = c.esp;  // 005C51D0 mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 005C51D2 mov [esp+0x04], esp
    Push(c, 0x80995Cu);  // 005C51D6 push 0x80995C
    CallAt(c, 0x0011EB50, 0x005C51E0);  // 005C51DB call 0x0011EB50
    CallAt(c, 0x005BD570, 0x005C51E5);  // 005C51E0 call 0x005BD570
    c.esp = c.esp + 0x8u;  // 005C51E5 add esp, 0x08
    return Ret(c);  // 005C51E8 ret
}

// BroLvl_gela_Scr_StartThread_ent_GELA_3_Wait_5C5470 (005C5470): a piece of Scr_StartThread_ent_GELA_3 (+0x7B0); the texts trig_evnt10_Convoy, <Squadmate> - We got a convoy rolling by... Look out they spotted us! Half-track!, Sarge - <Player> grab one of those panzer fausts and take that thing out!, trig_evnt10_kcheck1059, Sarge - Alright boys, time to get out of here!, 1060; calls ScriptString_FromText, BroLvl_gela_WaitTriggerOff, ScrCall_SendGameMessageBoldCStr_GELA, Scr_Wait, BroLvl_gela_DelayedTriggerOff, BroLvl_gela_SetFriendlyChain
void BroLvl_gela_Scr_StartThread_ent_GELA_3_Wait_5C5470(X86Context& c) {
    Push(c, c.ecx);  // 005C5470 push ecx
    Push(c, c.ecx);  // 005C5471 push ecx
    c.ecx = c.esp;  // 005C5472 mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 005C5474 mov [esp+0x04], esp
    Push(c, 0x809EACu);  // 005C5478 push 0x809EAC
    CallAt(c, 0x0011EB50, 0x005C5482);  // 005C547D call 0x0011EB50
    CallAt(c, 0x005BD600, 0x005C5487);  // 005C5482 call 0x005BD600
    Push(c, 0x809E58u);  // 005C5487 push 0x809E58
    CallAt(c, 0x006025B0, 0x005C5491);  // 005C548C call 0x006025B0
    Push(c, 0x809E08u);  // 005C5491 push 0x809E08
    CallAt(c, 0x006025B0, 0x005C549B);  // 005C5496 call 0x006025B0
    Push(c, 0x3DCCCCCDu);  // 005C549B push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x005C54A5);  // 005C54A0 call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 005C54A5 add esp, 0x0C
    c.ecx = c.esp;  // 005C54A8 mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 005C54AA mov [esp+0x04], esp
    Push(c, 0x809DECu);  // 005C54AE push 0x809DEC
    CallAt(c, 0x0011EB50, 0x005C54B8);  // 005C54B3 call 0x0011EB50
    CallAt(c, 0x005C30F0, 0x005C54BD);  // 005C54B8 call 0x005C30F0
    Push(c, 0x809DBCu);  // 005C54BD push 0x809DBC
    CallAt(c, 0x006025B0, 0x005C54C7);  // 005C54C2 call 0x006025B0
    c.esp = c.esp + 0x4u;  // 005C54C7 add esp, 0x04
    c.ecx = c.esp;  // 005C54CA mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 005C54CC mov [esp+0x04], esp
    Push(c, 0x809DB4u);  // 005C54D0 push 0x809DB4
    CallAt(c, 0x0011EB50, 0x005C54DA);  // 005C54D5 call 0x0011EB50
    CallAt(c, 0x005BD570, 0x005C54DF);  // 005C54DA call 0x005BD570
    c.esp = c.esp + 0x8u;  // 005C54DF add esp, 0x08
    return Ret(c);  // 005C54E2 ret
}

// BroLvl_gela_RunOn_5D5CF0 (005D5CF0): a piece of FUN_005d5c30 (+0xC0); calls FUN_005c7bb0
void BroLvl_gela_RunOn_5D5CF0(X86Context& c) {
    c.xmm[0] = X86Xmm{};  // 005D5CF0 xorps xmm0, xmm0
    Push(c, c.ecx);  // 005D5CF3 push ecx
    c.eax = c.esp;  // 005D5CF4 mov eax, esp
    W32(c.eax, 0x0u);  // 005D5CF6 mov dword ptr [eax], 0x00
    Push(c, c.ecx);  // 005D5CFC push ecx
    c.eax = c.esp;  // 005D5CFD mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 005D5CFF movss [eax], xmm0
    Push(c, c.ecx);  // 005D5D03 push ecx
    c.ecx = R32(c.esp + 0x14u);  // 005D5D04 mov ecx, [esp+0x14]
    c.eax = c.esp;  // 005D5D08 mov eax, esp
    W32(c.eax, c.ecx);  // 005D5D0A mov [eax], ecx
    Push(c, c.ecx);  // 005D5D0C push ecx
    c.eax = c.esp;  // 005D5D0D mov eax, esp
    W32(c.eax, c.ecx);  // 005D5D0F mov [eax], ecx
    CallAt(c, 0x005C7BB0, 0x005D5D16);  // 005D5D11 call 0x005C7BB0
    c.esp = c.esp + 0x10u;  // 005D5D16 add esp, 0x10
    return Ret(c);  // 005D5D19 ret
}

// BroLvl_gela_RunOn_5D5D50 (005D5D50): a piece of FUN_005d5c30 (+0x120); calls FUN_005c7bb0
void BroLvl_gela_RunOn_5D5D50(X86Context& c) {
    c.xmm[0] = X86Xmm{};  // 005D5D50 xorps xmm0, xmm0
    Push(c, c.ecx);  // 005D5D53 push ecx
    c.ecx = R32(c.esp + 0x10u);  // 005D5D54 mov ecx, [esp+0x10]
    c.eax = c.esp;  // 005D5D58 mov eax, esp
    W32(c.eax, c.ecx);  // 005D5D5A mov [eax], ecx
    Push(c, c.ecx);  // 005D5D5C push ecx
    c.eax = c.esp;  // 005D5D5D mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 005D5D5F movss [eax], xmm0
    Push(c, c.ecx);  // 005D5D63 push ecx
    c.ecx = R32(c.esp + 0x14u);  // 005D5D64 mov ecx, [esp+0x14]
    c.eax = c.esp;  // 005D5D68 mov eax, esp
    W32(c.eax, c.ecx);  // 005D5D6A mov [eax], ecx
    Push(c, c.ecx);  // 005D5D6C push ecx
    c.eax = c.esp;  // 005D5D6D mov eax, esp
    W32(c.eax, c.ecx);  // 005D5D6F mov [eax], ecx
    CallAt(c, 0x005C7BB0, 0x005D5D76);  // 005D5D71 call 0x005C7BB0
    c.esp = c.esp + 0x10u;  // 005D5D76 add esp, 0x10
    return Ret(c);  // 005D5D79 ret
}

// BroLvl_gela_RunOn_5D5D80 (005D5D80): a piece of FUN_005d5c30 (+0x150); calls PtrVector_Assign_PROLOGUE_45C270, FUN_005c7f20
void BroLvl_gela_RunOn_5D5D80(X86Context& c) {
    Push(c, c.ecx);  // 005D5D80 push ecx
    LoadSS(c, 0, R32(0x83EB20u));  // 005D5D81 movss xmm0, dword ptr [0x0083EB20]
    Push(c, c.ecx);  // 005D5D89 push ecx
    c.eax = c.esp;  // 005D5D8A mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 005D5D8C movss [eax], xmm0
    c.eax = R32(0x921EBCu);  // 005D5D90 mov eax, [0x00921EBC]
    W32(c.esp + 0x4u, c.esp);  // 005D5D95 mov [esp+0x04], esp
    c.esp = c.esp - 0xCu;  // 005D5D99 sub esp, 0x0C
    c.ecx = c.esp;  // 005D5D9C mov ecx, esp
    c.edx = 0u;  // 005D5D9E xor edx, edx
    c.eax = c.eax + 0x8ACu;  // 005D5DA0 add eax, 0x8AC
    W32(c.esp + 0x10u, c.esp);  // 005D5DA5 mov [esp+0x10], esp
    Push(c, c.eax);  // 005D5DA9 push eax
    W32(c.ecx, c.edx);  // 005D5DAA mov [ecx], edx
    W32(c.ecx + 0x4u, c.edx);  // 005D5DAC mov [ecx+0x04], edx
    W32(c.ecx + 0x8u, c.edx);  // 005D5DAF mov [ecx+0x08], edx
    CallAt(c, 0x0045C270, 0x005D5DB7);  // 005D5DB2 call 0x0045C270
    Push(c, c.ecx);  // 005D5DB7 push ecx
    c.ecx = R32(c.esp + 0x1Cu);  // 005D5DB8 mov ecx, [esp+0x1C]
    c.eax = c.esp;  // 005D5DBC mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 005D5DBE mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 005D5DC2 mov [eax], ecx
    CallAt(c, 0x005C7F20, 0x005D5DC9);  // 005D5DC4 call 0x005C7F20
    c.esp = c.esp + 0x18u;  // 005D5DC9 add esp, 0x18
    return Ret(c);  // 005D5DCC ret
}

// BroLvl_gela_RunOn_5D5DD0 (005D5DD0): a piece of FUN_005d5c30 (+0x1A0); calls PtrVector_Assign_PROLOGUE_45C270, FUN_005c7f20
void BroLvl_gela_RunOn_5D5DD0(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 005D5DD0 mov eax, [esp+0x08]
    Push(c, c.eax);  // 005D5DD4 push eax
    c.eax = R32(0x921EBCu);  // 005D5DD5 mov eax, [0x00921EBC]
    c.esp = c.esp - 0xCu;  // 005D5DDA sub esp, 0x0C
    c.ecx = c.esp;  // 005D5DDD mov ecx, esp
    c.edx = 0u;  // 005D5DDF xor edx, edx
    c.eax = c.eax + 0x8ACu;  // 005D5DE1 add eax, 0x8AC
    W32(c.esp + 0x18u, c.esp);  // 005D5DE6 mov [esp+0x18], esp
    Push(c, c.eax);  // 005D5DEA push eax
    W32(c.ecx, c.edx);  // 005D5DEB mov [ecx], edx
    W32(c.ecx + 0x4u, c.edx);  // 005D5DED mov [ecx+0x04], edx
    W32(c.ecx + 0x8u, c.edx);  // 005D5DF0 mov [ecx+0x08], edx
    CallAt(c, 0x0045C270, 0x005D5DF8);  // 005D5DF3 call 0x0045C270
    Push(c, c.ecx);  // 005D5DF8 push ecx
    c.ecx = R32(c.esp + 0x18u);  // 005D5DF9 mov ecx, [esp+0x18]
    c.eax = c.esp;  // 005D5DFD mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005D5DFF mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 005D5E03 mov [eax], ecx
    CallAt(c, 0x005C7F20, 0x005D5E0A);  // 005D5E05 call 0x005C7F20
    c.esp = c.esp + 0x14u;  // 005D5E0A add esp, 0x14
    return Ret(c);  // 005D5E0D ret
}

// BroLvl_gela_RunOn_5DBDF0 (005DBDF0): a piece of FUN_005dbd90 (+0x60); calls ScriptString_FromRep, FUN_005d09e0
void BroLvl_gela_RunOn_5DBDF0(X86Context& c) {
    c.eax = R32(c.esp + 0x10u);  // 005DBDF0 mov eax, [esp+0x10]
    LoadSS(c, 0, R32(0x922EACu));  // 005DBDF4 movss xmm0, dword ptr [0x00922EAC]
    Push(c, c.eax);  // 005DBDFC push eax
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 005DBDFD movss [esp+0x14], xmm0
    c.ecx = R32(c.esp + 0x14u);  // 005DBE03 mov ecx, [esp+0x14]
    Push(c, c.ecx);  // 005DBE07 push ecx
    Push(c, c.ecx);  // 005DBE08 push ecx
    c.eax = c.esp;  // 005DBE09 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 005DBE0B mov [esp+0x1C], esp
    W32(c.eax, 0x0u);  // 005DBE0F mov dword ptr [eax], 0x00
    c.eax = 0u;  // 005DBE15 xor eax, eax
    Push(c, c.eax);  // 005DBE17 push eax
    Push(c, c.ecx);  // 005DBE18 push ecx
    c.ecx = c.esp;  // 005DBE19 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 005DBE1B mov [esp+0x24], esp
    Push(c, c.eax);  // 005DBE1F push eax
    CallAt(c, 0x0011D5D0, 0x005DBE25);  // 005DBE20 call 0x0011D5D0
    c.edx = R32(c.esp + 0x20u);  // 005DBE25 mov edx, [esp+0x20]
    Push(c, c.edx);  // 005DBE29 push edx
    c.edx = R32(c.esp + 0x1Cu);  // 005DBE2A mov edx, [esp+0x1C]
    Push(c, c.ecx);  // 005DBE2E push ecx
    c.ecx = R32(c.esp + 0x24u);  // 005DBE2F mov ecx, [esp+0x24]
    c.eax = c.esp;  // 005DBE33 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 005DBE35 mov [esp+0x2C], esp
    Push(c, c.ecx);  // 005DBE39 push ecx
    W32(c.eax, c.ecx);  // 005DBE3A mov [eax], ecx
    c.eax = c.esp;  // 005DBE3C mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 005DBE3E mov [esp+0x30], esp
    W32(c.eax, c.edx);  // 005DBE42 mov [eax], edx
    CallAt(c, 0x005D09E0, 0x005DBE49);  // 005DBE44 call 0x005D09E0
    c.esp = c.esp + 0x20u;  // 005DBE49 add esp, 0x20
    return Ret(c);  // 005DBE4C ret
}

// BroLvl_gela_Event1Dukws_RunOn_5F8200 (005F8200): a piece of BroLvl_gela_Event1Dukws (+0x1520); calls BroLvl_gela_SpawnDukwPropCovered_2
void BroLvl_gela_Event1Dukws_RunOn_5F8200(X86Context& c) {
    c.edx = R32(c.esp + 0x14u);  // 005F8200 mov edx, [esp+0x14]
    Push(c, c.ecx);  // 005F8204 push ecx
    c.ecx = R32(c.esp + 0x14u);  // 005F8205 mov ecx, [esp+0x14]
    c.eax = c.esp;  // 005F8209 mov eax, esp
    W8(c.eax, uint8_t(0x1u));  // 005F820B mov byte ptr [eax], 0x01
    c.esp = c.esp - 0xCu;  // 005F820E sub esp, 0x0C
    c.eax = c.esp;  // 005F8211 mov eax, esp
    W32(c.eax, c.ecx);  // 005F8213 mov [eax], ecx
    c.ecx = R32(c.esp + 0x28u);  // 005F8215 mov ecx, [esp+0x28]
    W32(c.eax + 0x4u, c.edx);  // 005F8219 mov [eax+0x04], edx
    c.edx = R32(c.esp + 0x1Cu);  // 005F821C mov edx, [esp+0x1C]
    Push(c, c.edx);  // 005F8220 push edx
    c.edx = R32(c.esp + 0x18u);  // 005F8221 mov edx, [esp+0x18]
    W32(c.eax + 0x8u, c.ecx);  // 005F8225 mov [eax+0x08], ecx
    Push(c, c.ecx);  // 005F8228 push ecx
    c.ecx = R32(c.esp + 0x20u);  // 005F8229 mov ecx, [esp+0x20]
    c.eax = c.esp;  // 005F822D mov eax, esp
    W32(c.eax, c.ecx);  // 005F822F mov [eax], ecx
    Push(c, c.ecx);  // 005F8231 push ecx
    c.eax = c.esp;  // 005F8232 mov eax, esp
    W32(c.eax, c.edx);  // 005F8234 mov [eax], edx
    CallAt(c, 0x005F1E80, 0x005F823B);  // 005F8236 call 0x005F1E80
    c.esp = c.esp + 0x1Cu;  // 005F823B add esp, 0x1C
    return Ret(c);  // 005F823E ret
}

// BroLvl_kasserine_WaitTill_5B8070_GELA (005B8070): a piece of FUN_005326b0 (+0x2A0); calls Scr_WaitTill; the script interface's 0x922540; no return of its own (runs on or jumps on) (the same code as BroLvl_kasserine_WaitTill_532950, 0x00532950, of KASSRINE)
void BroLvl_kasserine_WaitTill_5B8070_GELA(X86Context& c) {
    c.eax = R32(0x921EBCu);  // 005B8070 mov eax, [0x00921EBC]
    if (c.eax != 0) {  // 005B8077 jz 0x005B807E
        c.eax = c.eax + 0x4u;  // 005B8079 add eax, 0x04
        goto loc_005B8080;  // 005B807C jmp 0x005B8080
    }
    c.eax = 0u;  // 005B807E xor eax, eax
loc_005B8080:
    c.eax = R32(c.eax);  // 005B8080 mov eax, [eax]
    c.ecx = 0xDC2D68F1u;  // 005B8082 mov ecx, 0xDC2D68F1
    Push(c, c.ecx);  // 005B8087 push ecx
    Push(c, c.ecx);  // 005B8088 push ecx
    c.ecx = c.esp;  // 005B8089 mov ecx, esp
    W32(c.ecx, c.eax);  // 005B808B mov [ecx], eax
    CallAt(c, 0x0011E570, 0x005B8092);  // 005B808D call 0x0011E570
    c.esp = c.esp + 0x8u;  // 005B8092 add esp, 0x08
    return Jump(c, R32(0x922540u));  // 005B8095 jmp [0x00922540]
}

// BroLvl_gela_WaitTillLoop_5B7DDA (005B7DDA): a piece of FUN_0041a270 (+0x1A); calls Scr_WaitTill; a loop (the same code as BroLvl_prologue_WaitTillLoop_41A28A, 0x0041A28A, of PROLOGUE)
void BroLvl_gela_WaitTillLoop_5B7DDA(X86Context& c) {
    c.ebx = c.ebx;  // 005B7DDA lea ebx, [ebx]
loc_005B7DE0:
    c.eax = R32(0x921EBCu);  // 005B7DE0 mov eax, [0x00921EBC]
    if (c.eax != 0) {  // 005B7DE7 jz 0x005B7DEE
        c.ecx = c.eax + 0x4u;  // 005B7DE9 lea ecx, [eax+0x04]
        goto loc_005B7DF0;  // 005B7DEC jmp 0x005B7DF0
    }
    c.ecx = 0u;  // 005B7DEE xor ecx, ecx
loc_005B7DF0:
    Push(c, c.edi);  // 005B7DF0 push edi
    Push(c, c.ecx);  // 005B7DF1 push ecx
    c.ecx = R32(c.ecx);  // 005B7DF2 mov ecx, [ecx]
    c.eax = c.esp;  // 005B7DF4 mov eax, esp
    W32(c.eax, c.ecx);  // 005B7DF6 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x005B7DFD);  // 005B7DF8 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 005B7DFD add esp, 0x08
    c.esi = c.esi - 1u;  // 005B7E00 dec esi
    if (c.esi != 0) goto loc_005B7DE0;  // 005B7E01 jnz 0x005B7DE0
    c.edi = Pop(c);  // 005B7E03 pop edi
    c.esi = Pop(c);  // 005B7E04 pop esi
    return Ret(c);  // 005B7E05 ret
}

// BroLvl_gela_WaitTillLoop_5B80BA (005B80BA): a piece of FUN_0041a270 (+0x1A); calls Scr_WaitTill; a loop (the same code as BroLvl_prologue_WaitTillLoop_41A28A, 0x0041A28A, of PROLOGUE)
void BroLvl_gela_WaitTillLoop_5B80BA(X86Context& c) {
    c.ebx = c.ebx;  // 005B80BA lea ebx, [ebx]
loc_005B80C0:
    c.eax = R32(0x921EBCu);  // 005B80C0 mov eax, [0x00921EBC]
    if (c.eax != 0) {  // 005B80C7 jz 0x005B80CE
        c.ecx = c.eax + 0x4u;  // 005B80C9 lea ecx, [eax+0x04]
        goto loc_005B80D0;  // 005B80CC jmp 0x005B80D0
    }
    c.ecx = 0u;  // 005B80CE xor ecx, ecx
loc_005B80D0:
    Push(c, c.edi);  // 005B80D0 push edi
    Push(c, c.ecx);  // 005B80D1 push ecx
    c.ecx = R32(c.ecx);  // 005B80D2 mov ecx, [ecx]
    c.eax = c.esp;  // 005B80D4 mov eax, esp
    W32(c.eax, c.ecx);  // 005B80D6 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x005B80DD);  // 005B80D8 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 005B80DD add esp, 0x08
    c.esi = c.esi - 1u;  // 005B80E0 dec esi
    if (c.esi != 0) goto loc_005B80C0;  // 005B80E1 jnz 0x005B80C0
    c.edi = Pop(c);  // 005B80E3 pop edi
    c.esi = Pop(c);  // 005B80E4 pop esi
    return Ret(c);  // 005B80E5 ret
}

// BroLvl_gela_WaitTillLoop_5BAEDA (005BAEDA): a piece of FUN_0041a270 (+0x1A); calls Scr_WaitTill; a loop (the same code as BroLvl_prologue_WaitTillLoop_41A28A, 0x0041A28A, of PROLOGUE)
void BroLvl_gela_WaitTillLoop_5BAEDA(X86Context& c) {
    c.ebx = c.ebx;  // 005BAEDA lea ebx, [ebx]
loc_005BAEE0:
    c.eax = R32(0x921EBCu);  // 005BAEE0 mov eax, [0x00921EBC]
    if (c.eax != 0) {  // 005BAEE7 jz 0x005BAEEE
        c.ecx = c.eax + 0x4u;  // 005BAEE9 lea ecx, [eax+0x04]
        goto loc_005BAEF0;  // 005BAEEC jmp 0x005BAEF0
    }
    c.ecx = 0u;  // 005BAEEE xor ecx, ecx
loc_005BAEF0:
    Push(c, c.edi);  // 005BAEF0 push edi
    Push(c, c.ecx);  // 005BAEF1 push ecx
    c.ecx = R32(c.ecx);  // 005BAEF2 mov ecx, [ecx]
    c.eax = c.esp;  // 005BAEF4 mov eax, esp
    W32(c.eax, c.ecx);  // 005BAEF6 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x005BAEFD);  // 005BAEF8 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 005BAEFD add esp, 0x08
    c.esi = c.esi - 1u;  // 005BAF00 dec esi
    if (c.esi != 0) goto loc_005BAEE0;  // 005BAF01 jnz 0x005BAEE0
    c.edi = Pop(c);  // 005BAF03 pop edi
    c.esi = Pop(c);  // 005BAF04 pop esi
    return Ret(c);  // 005BAF05 ret
}

// BroLvl_gela_RunOn_5C6B60 (005C6B60): a piece of FUN_00432a80 (+0x210); calls BroLvl_prologue_TankTurretFire (the same code as BroLvl_prologue_RunOn_432C90, 0x00432C90, of PROLOGUE)
void BroLvl_gela_RunOn_5C6B60(X86Context& c) {
    Push(c, c.ecx);  // 005C6B60 push ecx
    LoadSS(c, 0, R32(0x922EACu));  // 005C6B61 movss xmm0, dword ptr [0x00922EAC]
    c.ecx = R32(c.esp + 0x14u);  // 005C6B69 mov ecx, [esp+0x14]
    c.edx = R32(c.esp + 0x10u);  // 005C6B6D mov edx, [esp+0x10]
    W32(c.esp, c.xmm[0].u[0]);  // 005C6B71 movss [esp], xmm0
    c.eax = R32(c.esp);  // 005C6B76 mov eax, [esp]
    Push(c, c.eax);  // 005C6B79 push eax
    Push(c, c.ecx);  // 005C6B7A push ecx
    Push(c, c.edx);  // 005C6B7B push edx
    c.edx = R32(c.esp + 0x14u);  // 005C6B7C mov edx, [esp+0x14]
    Push(c, c.ecx);  // 005C6B80 push ecx
    c.ecx = R32(c.esp + 0x1Cu);  // 005C6B81 mov ecx, [esp+0x1C]
    c.eax = c.esp;  // 005C6B85 mov eax, esp
    W32(c.eax, c.ecx);  // 005C6B87 mov [eax], ecx
    Push(c, c.ecx);  // 005C6B89 push ecx
    c.eax = c.esp;  // 005C6B8A mov eax, esp
    W32(c.eax, c.edx);  // 005C6B8C mov [eax], edx
    CallAt(c, 0x005C1EC0, 0x005C6B93);  // 005C6B8E call 0x005C1EC0
    c.esp = c.esp + 0x18u;  // 005C6B93 add esp, 0x18
    return Ret(c);  // 005C6B96 ret
}

// BroLvl_gela_RunOn_5D5450 (005D5450): a piece of FUN_00432a80 (+0x210); calls BroLvl_prologue_TankTurretFire (the same code as BroLvl_prologue_RunOn_432C90, 0x00432C90, of PROLOGUE)
void BroLvl_gela_RunOn_5D5450(X86Context& c) {
    Push(c, c.ecx);  // 005D5450 push ecx
    LoadSS(c, 0, R32(0x922EACu));  // 005D5451 movss xmm0, dword ptr [0x00922EAC]
    c.ecx = R32(c.esp + 0x14u);  // 005D5459 mov ecx, [esp+0x14]
    c.edx = R32(c.esp + 0x10u);  // 005D545D mov edx, [esp+0x10]
    W32(c.esp, c.xmm[0].u[0]);  // 005D5461 movss [esp], xmm0
    c.eax = R32(c.esp);  // 005D5466 mov eax, [esp]
    Push(c, c.eax);  // 005D5469 push eax
    Push(c, c.ecx);  // 005D546A push ecx
    Push(c, c.edx);  // 005D546B push edx
    c.edx = R32(c.esp + 0x14u);  // 005D546C mov edx, [esp+0x14]
    Push(c, c.ecx);  // 005D5470 push ecx
    c.ecx = R32(c.esp + 0x1Cu);  // 005D5471 mov ecx, [esp+0x1C]
    c.eax = c.esp;  // 005D5475 mov eax, esp
    W32(c.eax, c.ecx);  // 005D5477 mov [eax], ecx
    Push(c, c.ecx);  // 005D5479 push ecx
    c.eax = c.esp;  // 005D547A mov eax, esp
    W32(c.eax, c.edx);  // 005D547C mov [eax], edx
    CallAt(c, 0x005C69F0, 0x005D5483);  // 005D547E call 0x005C69F0
    c.esp = c.esp + 0x18u;  // 005D5483 add esp, 0x18
    return Ret(c);  // 005D5486 ret
}

// BroLvl_kasserine_pass_SpringfieldPickup_Wait_5FA920_GELA (005FA920): a piece of BroLvl_kasserine_pass_SpringfieldPickup (+0x5F0); calls Scr_Wait, Scr_AddThreadImport (the same code as BroLvl_kasserine_pass_SpringfieldPickup_Wait_5297E0, 0x005297E0, of KASSPASS)
void BroLvl_kasserine_pass_SpringfieldPickup_Wait_5FA920_GELA(X86Context& c) {
    Push(c, 0x3F800000u);  // 005FA920 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x005FA92A);  // 005FA925 call 0x0011E4F0
    c.eax = R32(0x921EBCu);  // 005FA92A mov eax, [0x00921EBC]
    c.esp = c.esp + 0x4u;  // 005FA92F add esp, 0x04
    if (c.eax != 0) {  // 005FA934 jz 0x005FA93B
        c.eax = c.eax + 0x4u;  // 005FA936 add eax, 0x04
        goto loc_005FA93D;  // 005FA939 jmp 0x005FA93D
    }
    c.eax = 0u;  // 005FA93B xor eax, eax
loc_005FA93D:
    c.eax = R32(c.eax);  // 005FA93D mov eax, [eax]
    Push(c, c.ecx);  // 005FA93F push ecx
    c.ecx = c.esp;  // 005FA940 mov ecx, esp
    Push(c, 0x5FA3E0u);  // 005FA942 push 0x5FA3E0
    Push(c, 0x0u);  // 005FA947 push 0x00
    Push(c, 0x0u);  // 005FA949 push 0x00
    Push(c, 0x0u);  // 005FA94B push 0x00
    Push(c, 0x0u);  // 005FA94D push 0x00
    W32(c.ecx, c.eax);  // 005FA94F mov [ecx], eax
    CallAt(c, 0x0011A910, 0x005FA956);  // 005FA951 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 005FA956 add esp, 0x18
    return Ret(c);  // 005FA959 ret
}

// BroLvl_gela_Event1Dukws_RunOn_5F8240 (005F8240): a piece of BroLvl_gela_Event1Dukws (+0x1520); calls BroLvl_gela_SpawnDukwPropCovered_2 (the same code as BroLvl_gela_Event1Dukws_RunOn_5F8200, 0x005F8200, of GELA)
void BroLvl_gela_Event1Dukws_RunOn_5F8240(X86Context& c) {
    c.edx = R32(c.esp + 0x14u);  // 005F8240 mov edx, [esp+0x14]
    Push(c, c.ecx);  // 005F8244 push ecx
    c.ecx = R32(c.esp + 0x14u);  // 005F8245 mov ecx, [esp+0x14]
    c.eax = c.esp;  // 005F8249 mov eax, esp
    W8(c.eax, uint8_t(0x1u));  // 005F824B mov byte ptr [eax], 0x01
    c.esp = c.esp - 0xCu;  // 005F824E sub esp, 0x0C
    c.eax = c.esp;  // 005F8251 mov eax, esp
    W32(c.eax, c.ecx);  // 005F8253 mov [eax], ecx
    c.ecx = R32(c.esp + 0x28u);  // 005F8255 mov ecx, [esp+0x28]
    W32(c.eax + 0x4u, c.edx);  // 005F8259 mov [eax+0x04], edx
    c.edx = R32(c.esp + 0x1Cu);  // 005F825C mov edx, [esp+0x1C]
    Push(c, c.edx);  // 005F8260 push edx
    c.edx = R32(c.esp + 0x18u);  // 005F8261 mov edx, [esp+0x18]
    W32(c.eax + 0x8u, c.ecx);  // 005F8265 mov [eax+0x08], ecx
    Push(c, c.ecx);  // 005F8268 push ecx
    c.ecx = R32(c.esp + 0x20u);  // 005F8269 mov ecx, [esp+0x20]
    c.eax = c.esp;  // 005F826D mov eax, esp
    W32(c.eax, c.ecx);  // 005F826F mov [eax], ecx
    Push(c, c.ecx);  // 005F8271 push ecx
    c.eax = c.esp;  // 005F8272 mov eax, esp
    W32(c.eax, c.edx);  // 005F8274 mov [eax], edx
    CallAt(c, 0x005F20A0, 0x005F827B);  // 005F8276 call 0x005F20A0
    c.esp = c.esp + 0x1Cu;  // 005F827B add esp, 0x1C
    return Ret(c);  // 005F827E ret
}

// BroLvl_gela_Event1Dukws_RunOn_5F8280 (005F8280): a piece of BroLvl_gela_Event1Dukws (+0x1520); calls BroLvl_gela_SpawnDukwPropCovered_2 (the same code as BroLvl_gela_Event1Dukws_RunOn_5F8200, 0x005F8200, of GELA)
void BroLvl_gela_Event1Dukws_RunOn_5F8280(X86Context& c) {
    c.edx = R32(c.esp + 0x14u);  // 005F8280 mov edx, [esp+0x14]
    Push(c, c.ecx);  // 005F8284 push ecx
    c.ecx = R32(c.esp + 0x14u);  // 005F8285 mov ecx, [esp+0x14]
    c.eax = c.esp;  // 005F8289 mov eax, esp
    W8(c.eax, uint8_t(0x1u));  // 005F828B mov byte ptr [eax], 0x01
    c.esp = c.esp - 0xCu;  // 005F828E sub esp, 0x0C
    c.eax = c.esp;  // 005F8291 mov eax, esp
    W32(c.eax, c.ecx);  // 005F8293 mov [eax], ecx
    c.ecx = R32(c.esp + 0x28u);  // 005F8295 mov ecx, [esp+0x28]
    W32(c.eax + 0x4u, c.edx);  // 005F8299 mov [eax+0x04], edx
    c.edx = R32(c.esp + 0x1Cu);  // 005F829C mov edx, [esp+0x1C]
    Push(c, c.edx);  // 005F82A0 push edx
    c.edx = R32(c.esp + 0x18u);  // 005F82A1 mov edx, [esp+0x18]
    W32(c.eax + 0x8u, c.ecx);  // 005F82A5 mov [eax+0x08], ecx
    Push(c, c.ecx);  // 005F82A8 push ecx
    c.ecx = R32(c.esp + 0x20u);  // 005F82A9 mov ecx, [esp+0x20]
    c.eax = c.esp;  // 005F82AD mov eax, esp
    W32(c.eax, c.ecx);  // 005F82AF mov [eax], ecx
    Push(c, c.ecx);  // 005F82B1 push ecx
    c.eax = c.esp;  // 005F82B2 mov eax, esp
    W32(c.eax, c.edx);  // 005F82B4 mov [eax], edx
    CallAt(c, 0x005F22C0, 0x005F82BB);  // 005F82B6 call 0x005F22C0
    c.esp = c.esp + 0x1Cu;  // 005F82BB add esp, 0x1C
    return Ret(c);  // 005F82BE ret
}

// BroLvl_gela_Event1Dukws_RunOn_5F82C0 (005F82C0): a piece of BroLvl_gela_Event1Dukws (+0x1520); calls BroLvl_gela_SpawnDukwPropCovered_2 (the same code as BroLvl_gela_Event1Dukws_RunOn_5F8200, 0x005F8200, of GELA)
void BroLvl_gela_Event1Dukws_RunOn_5F82C0(X86Context& c) {
    c.edx = R32(c.esp + 0x14u);  // 005F82C0 mov edx, [esp+0x14]
    Push(c, c.ecx);  // 005F82C4 push ecx
    c.ecx = R32(c.esp + 0x14u);  // 005F82C5 mov ecx, [esp+0x14]
    c.eax = c.esp;  // 005F82C9 mov eax, esp
    W8(c.eax, uint8_t(0x1u));  // 005F82CB mov byte ptr [eax], 0x01
    c.esp = c.esp - 0xCu;  // 005F82CE sub esp, 0x0C
    c.eax = c.esp;  // 005F82D1 mov eax, esp
    W32(c.eax, c.ecx);  // 005F82D3 mov [eax], ecx
    c.ecx = R32(c.esp + 0x28u);  // 005F82D5 mov ecx, [esp+0x28]
    W32(c.eax + 0x4u, c.edx);  // 005F82D9 mov [eax+0x04], edx
    c.edx = R32(c.esp + 0x1Cu);  // 005F82DC mov edx, [esp+0x1C]
    Push(c, c.edx);  // 005F82E0 push edx
    c.edx = R32(c.esp + 0x18u);  // 005F82E1 mov edx, [esp+0x18]
    W32(c.eax + 0x8u, c.ecx);  // 005F82E5 mov [eax+0x08], ecx
    Push(c, c.ecx);  // 005F82E8 push ecx
    c.ecx = R32(c.esp + 0x20u);  // 005F82E9 mov ecx, [esp+0x20]
    c.eax = c.esp;  // 005F82ED mov eax, esp
    W32(c.eax, c.ecx);  // 005F82EF mov [eax], ecx
    Push(c, c.ecx);  // 005F82F1 push ecx
    c.eax = c.esp;  // 005F82F2 mov eax, esp
    W32(c.eax, c.edx);  // 005F82F4 mov [eax], edx
    CallAt(c, 0x005F2610, 0x005F82FB);  // 005F82F6 call 0x005F2610
    c.esp = c.esp + 0x1Cu;  // 005F82FB add esp, 0x1C
    return Ret(c);  // 005F82FE ret
}

// BroLvl_gela_Wait_5BFB90 (005BFB90): the texts BG_GELA_PATH; calls Scr_Wait, ScriptString_FromText, ScriptString_Release; the script interface's 0x922314, 0x922308; an SEH frame (the same code as BroLvl_gela_Wait_5BF370, 0x005BF370, of GELA)
void BroLvl_gela_Wait_5BFB90(X86Context& c) {
    const uint32_t x86_frame = c.esp;
    try {
    Push(c, 0xFFFFFFFFu);  // 005BFB90 push 0xFFFFFFFF
    Push(c, 0x34F1AFu);  // 005BFB92 push 0x34F1AF
    c.eax = R32(c.fs_base);  // 005BFB97 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005BFB9D push eax
    W32(c.fs_base, c.esp);  // 005BFB9E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 005BFBA5 push ecx
    Push(c, 0x3F800000u);  // 005BFBA6 push 0x3F800000
    CallAt(c, R32(0x922314u), 0x005BFBB1);  // 005BFBAB call [0x00922314]
    Push(c, 0x3E800000u);  // 005BFBB1 push 0x3E800000
    CallAt(c, 0x0011E4F0, 0x005BFBBB);  // 005BFBB6 call 0x0011E4F0
    c.esp = c.esp + 0x8u;  // 005BFBBB add esp, 0x08
    Push(c, 0x808E98u);  // 005BFBBE push 0x808E98
    c.ecx = c.esp + 0x4u;  // 005BFBC3 lea ecx, [esp+0x04]
    CallAt(c, 0x0011EB50, 0x005BFBCC);  // 005BFBC7 call 0x0011EB50
    c.eax = c.esp;  // 005BFBCC lea eax, [esp]
    Push(c, c.eax);  // 005BFBCF push eax
    W32(c.esp + 0x10u, 0x0u);  // 005BFBD0 mov dword ptr [esp+0x10], 0x00
    CallAt(c, R32(0x922308u), 0x005BFBDE);  // 005BFBD8 call [0x00922308]
    c.esp = c.esp + 0x4u;  // 005BFBDE add esp, 0x04
    c.ecx = c.esp;  // 005BFBE1 lea ecx, [esp]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 005BFBE4 mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005BFBF1);  // 005BFBEC call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 005BFBF1 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 005BFBF5 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 005BFBFC add esp, 0x10
    return Ret(c);  // 005BFBFF ret
    } catch (const X86Resume& r) { if (r.esp >= x86_frame) throw; x86_resume(c, kernel::g_base, r); }  // the generated function's resume block
}

// BroLvl_gela_Scr_StartThread_ent_GELA_3_Wait_5C53A0 (005C53A0): a piece of Scr_StartThread_ent_GELA_3 (+0x4C0); the texts trig_evnt10_StreetA_1, <Point man> - Enemies spotted!, trig_evnt10_kcheck1020, Sarge - Clear that house <Player>., 1025; calls ScriptString_FromText, BroLvl_gela_WaitTriggerOff, ScrCall_SendGameMessageBoldCStr_GELA, Scr_Wait, BroLvl_gela_DelayedTriggerOff, BroLvl_gela_SetFriendlyChain (the same code as BroLvl_gela_Scr_StartThread_ent_GELA_3_Wait_5C5180, 0x005C5180, of GELA)
void BroLvl_gela_Scr_StartThread_ent_GELA_3_Wait_5C53A0(X86Context& c) {
    Push(c, c.ecx);  // 005C53A0 push ecx
    Push(c, c.ecx);  // 005C53A1 push ecx
    c.ecx = c.esp;  // 005C53A2 mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 005C53A4 mov [esp+0x04], esp
    Push(c, 0x809D64u);  // 005C53A8 push 0x809D64
    CallAt(c, 0x0011EB50, 0x005C53B2);  // 005C53AD call 0x0011EB50
    CallAt(c, 0x005BD600, 0x005C53B7);  // 005C53B2 call 0x005BD600
    Push(c, 0x809D2Cu);  // 005C53B7 push 0x809D2C
    CallAt(c, 0x006025B0, 0x005C53C1);  // 005C53BC call 0x006025B0
    Push(c, 0x3DCCCCCDu);  // 005C53C1 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x005C53CB);  // 005C53C6 call 0x0011E4F0
    c.esp = c.esp + 0x8u;  // 005C53CB add esp, 0x08
    c.ecx = c.esp;  // 005C53CE mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 005C53D0 mov [esp+0x04], esp
    Push(c, 0x809D14u);  // 005C53D4 push 0x809D14
    CallAt(c, 0x0011EB50, 0x005C53DE);  // 005C53D9 call 0x0011EB50
    CallAt(c, 0x005C30F0, 0x005C53E3);  // 005C53DE call 0x005C30F0
    Push(c, 0x809D00u);  // 005C53E3 push 0x809D00
    CallAt(c, 0x005B45B0, 0x005C53ED);  // 005C53E8 call 0x005B45B0
    c.esp = c.esp + 0x4u;  // 005C53ED add esp, 0x04
    c.ecx = c.esp;  // 005C53F0 mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 005C53F2 mov [esp+0x04], esp
    Push(c, 0x809CF8u);  // 005C53F6 push 0x809CF8
    CallAt(c, 0x0011EB50, 0x005C5400);  // 005C53FB call 0x0011EB50
    CallAt(c, 0x005BD570, 0x005C5405);  // 005C5400 call 0x005BD570
    c.esp = c.esp + 0x8u;  // 005C5405 add esp, 0x08
    return Ret(c);  // 005C5408 ret
}

// BroLvl_gela_WaitTillLoop_5B7DC0 (005B7DC0): calls Scr_WaitTill; a loop (the same code as BroLvl_prologue_WaitTillLoop_41A270, 0x0041A270, of PROLOGUE)
void BroLvl_gela_WaitTillLoop_5B7DC0(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 005B7DC0 mov eax, [esp+0x08]
    c.ecx = 0u;  // 005B7DC4 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 005B7DC8 setnle cl
    Push(c, c.esi);  // 005B7DCB push esi
    Push(c, c.edi);  // 005B7DCC push edi
    if (c.ecx == 0) goto loc_005B7E03;  // 005B7DCF jz 0x005B7E03
    c.edi = 0xB1ADA748u;  // 005B7DD1 mov edi, 0xB1ADA748
    c.esi = c.eax;  // 005B7DD6 mov esi, eax
    goto loc_005B7DE0;  // 005B7DD8 jmp 0x005B7DE0
loc_005B7DE0:
    c.eax = R32(0x921EBCu);  // 005B7DE0 mov eax, [0x00921EBC]
    if (c.eax != 0) {  // 005B7DE7 jz 0x005B7DEE
        c.ecx = c.eax + 0x4u;  // 005B7DE9 lea ecx, [eax+0x04]
        goto loc_005B7DF0;  // 005B7DEC jmp 0x005B7DF0
    }
    c.ecx = 0u;  // 005B7DEE xor ecx, ecx
loc_005B7DF0:
    Push(c, c.edi);  // 005B7DF0 push edi
    Push(c, c.ecx);  // 005B7DF1 push ecx
    c.ecx = R32(c.ecx);  // 005B7DF2 mov ecx, [ecx]
    c.eax = c.esp;  // 005B7DF4 mov eax, esp
    W32(c.eax, c.ecx);  // 005B7DF6 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x005B7DFD);  // 005B7DF8 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 005B7DFD add esp, 0x08
    c.esi = c.esi - 1u;  // 005B7E00 dec esi
    if (c.esi != 0) goto loc_005B7DE0;  // 005B7E01 jnz 0x005B7DE0
loc_005B7E03:
    c.edi = Pop(c);  // 005B7E03 pop edi
    c.esi = Pop(c);  // 005B7E04 pop esi
    return Ret(c);  // 005B7E05 ret
}

// BroLvl_gela_WaitTillLoop_5B80A0 (005B80A0): calls Scr_WaitTill; a loop (the same code as BroLvl_prologue_WaitTillLoop_41A270, 0x0041A270, of PROLOGUE)
void BroLvl_gela_WaitTillLoop_5B80A0(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 005B80A0 mov eax, [esp+0x08]
    c.ecx = 0u;  // 005B80A4 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 005B80A8 setnle cl
    Push(c, c.esi);  // 005B80AB push esi
    Push(c, c.edi);  // 005B80AC push edi
    if (c.ecx == 0) goto loc_005B80E3;  // 005B80AF jz 0x005B80E3
    c.edi = 0xB1ADA748u;  // 005B80B1 mov edi, 0xB1ADA748
    c.esi = c.eax;  // 005B80B6 mov esi, eax
    goto loc_005B80C0;  // 005B80B8 jmp 0x005B80C0
loc_005B80C0:
    c.eax = R32(0x921EBCu);  // 005B80C0 mov eax, [0x00921EBC]
    if (c.eax != 0) {  // 005B80C7 jz 0x005B80CE
        c.ecx = c.eax + 0x4u;  // 005B80C9 lea ecx, [eax+0x04]
        goto loc_005B80D0;  // 005B80CC jmp 0x005B80D0
    }
    c.ecx = 0u;  // 005B80CE xor ecx, ecx
loc_005B80D0:
    Push(c, c.edi);  // 005B80D0 push edi
    Push(c, c.ecx);  // 005B80D1 push ecx
    c.ecx = R32(c.ecx);  // 005B80D2 mov ecx, [ecx]
    c.eax = c.esp;  // 005B80D4 mov eax, esp
    W32(c.eax, c.ecx);  // 005B80D6 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x005B80DD);  // 005B80D8 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 005B80DD add esp, 0x08
    c.esi = c.esi - 1u;  // 005B80E0 dec esi
    if (c.esi != 0) goto loc_005B80C0;  // 005B80E1 jnz 0x005B80C0
loc_005B80E3:
    c.edi = Pop(c);  // 005B80E3 pop edi
    c.esi = Pop(c);  // 005B80E4 pop esi
    return Ret(c);  // 005B80E5 ret
}

// BroLvl_gela_WaitTillLoop_5BAEC0 (005BAEC0): calls Scr_WaitTill; a loop (the same code as BroLvl_prologue_WaitTillLoop_41A270, 0x0041A270, of PROLOGUE)
void BroLvl_gela_WaitTillLoop_5BAEC0(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 005BAEC0 mov eax, [esp+0x08]
    c.ecx = 0u;  // 005BAEC4 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 005BAEC8 setnle cl
    Push(c, c.esi);  // 005BAECB push esi
    Push(c, c.edi);  // 005BAECC push edi
    if (c.ecx == 0) goto loc_005BAF03;  // 005BAECF jz 0x005BAF03
    c.edi = 0xB1ADA748u;  // 005BAED1 mov edi, 0xB1ADA748
    c.esi = c.eax;  // 005BAED6 mov esi, eax
    goto loc_005BAEE0;  // 005BAED8 jmp 0x005BAEE0
loc_005BAEE0:
    c.eax = R32(0x921EBCu);  // 005BAEE0 mov eax, [0x00921EBC]
    if (c.eax != 0) {  // 005BAEE7 jz 0x005BAEEE
        c.ecx = c.eax + 0x4u;  // 005BAEE9 lea ecx, [eax+0x04]
        goto loc_005BAEF0;  // 005BAEEC jmp 0x005BAEF0
    }
    c.ecx = 0u;  // 005BAEEE xor ecx, ecx
loc_005BAEF0:
    Push(c, c.edi);  // 005BAEF0 push edi
    Push(c, c.ecx);  // 005BAEF1 push ecx
    c.ecx = R32(c.ecx);  // 005BAEF2 mov ecx, [ecx]
    c.eax = c.esp;  // 005BAEF4 mov eax, esp
    W32(c.eax, c.ecx);  // 005BAEF6 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x005BAEFD);  // 005BAEF8 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 005BAEFD add esp, 0x08
    c.esi = c.esi - 1u;  // 005BAF00 dec esi
    if (c.esi != 0) goto loc_005BAEE0;  // 005BAF01 jnz 0x005BAEE0
loc_005BAF03:
    c.edi = Pop(c);  // 005BAF03 pop edi
    c.esi = Pop(c);  // 005BAF04 pop esi
    return Ret(c);  // 005BAF05 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(005B8A40) { decomp::BroLvl_gela_Event10KellyTalk_WaitLoop_5B8A40(ctx); }
DECOMP_FUNC(005BA3F0) { decomp::BroLvl_gela_WaitLoop_5BA3F0(ctx); }
DECOMP_FUNC(005BA409) { decomp::BroLvl_gela_WaitLoop_5BA409(ctx); }
DECOMP_FUNC(005BC9D0) { decomp::BroLvl_gela_WaitTillLoop_5BC9D0(ctx); }
DECOMP_FUNC(005BD7B0) { decomp::BroLvl_gela_WaitOnZone_WaitOnObject_5BD7B0(ctx); }
DECOMP_FUNC(005BD800) { decomp::BroLvl_gela_FindZoneAndWait_WaitOnObject_5BD800(ctx); }
DECOMP_FUNC(005BDEB0) { decomp::BroLvl_gela_RunOn_5BDEB0(ctx); }
DECOMP_FUNC(005BF370) { decomp::BroLvl_gela_Wait_5BF370(ctx); }
DECOMP_FUNC(005C3620) { decomp::BroLvl_gela_Event5UpBridge_Wait_5C3620(ctx); }
DECOMP_FUNC(005C4DC0) { decomp::BroLvl_gela_Scr_StartThread_ent_GELA_3_Wait_5C4DC0(ctx); }
DECOMP_FUNC(005C5180) { decomp::BroLvl_gela_Scr_StartThread_ent_GELA_3_Wait_5C5180(ctx); }
DECOMP_FUNC(005C5470) { decomp::BroLvl_gela_Scr_StartThread_ent_GELA_3_Wait_5C5470(ctx); }
DECOMP_FUNC(005D5CF0) { decomp::BroLvl_gela_RunOn_5D5CF0(ctx); }
DECOMP_FUNC(005D5D50) { decomp::BroLvl_gela_RunOn_5D5D50(ctx); }
DECOMP_FUNC(005D5D80) { decomp::BroLvl_gela_RunOn_5D5D80(ctx); }
DECOMP_FUNC(005D5DD0) { decomp::BroLvl_gela_RunOn_5D5DD0(ctx); }
DECOMP_FUNC(005DBDF0) { decomp::BroLvl_gela_RunOn_5DBDF0(ctx); }
DECOMP_FUNC(005F8200) { decomp::BroLvl_gela_Event1Dukws_RunOn_5F8200(ctx); }
DECOMP_FUNC(005B8070) { decomp::BroLvl_kasserine_WaitTill_5B8070_GELA(ctx); }
DECOMP_FUNC(005B7DDA) { decomp::BroLvl_gela_WaitTillLoop_5B7DDA(ctx); }
DECOMP_FUNC(005B80BA) { decomp::BroLvl_gela_WaitTillLoop_5B80BA(ctx); }
DECOMP_FUNC(005BAEDA) { decomp::BroLvl_gela_WaitTillLoop_5BAEDA(ctx); }
DECOMP_FUNC(005C6B60) { decomp::BroLvl_gela_RunOn_5C6B60(ctx); }
DECOMP_FUNC(005D5450) { decomp::BroLvl_gela_RunOn_5D5450(ctx); }
DECOMP_FUNC(005FA920) { decomp::BroLvl_kasserine_pass_SpringfieldPickup_Wait_5FA920_GELA(ctx); }
DECOMP_FUNC(005F8240) { decomp::BroLvl_gela_Event1Dukws_RunOn_5F8240(ctx); }
DECOMP_FUNC(005F8280) { decomp::BroLvl_gela_Event1Dukws_RunOn_5F8280(ctx); }
DECOMP_FUNC(005F82C0) { decomp::BroLvl_gela_Event1Dukws_RunOn_5F82C0(ctx); }
DECOMP_FUNC(005BFB90) { decomp::BroLvl_gela_Wait_5BFB90(ctx); }
DECOMP_FUNC(005C53A0) { decomp::BroLvl_gela_Scr_StartThread_ent_GELA_3_Wait_5C53A0(ctx); }
DECOMP_FUNC(005B7DC0) { decomp::BroLvl_gela_WaitTillLoop_5B7DC0(ctx); }
DECOMP_FUNC(005B80A0) { decomp::BroLvl_gela_WaitTillLoop_5B80A0(ctx); }
DECOMP_FUNC(005BAEC0) { decomp::BroLvl_gela_WaitTillLoop_5BAEC0(ctx); }
