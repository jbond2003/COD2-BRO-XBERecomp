// script / DRAGEETH mission section, agent 2 round 40: drageeth level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
// and have no twin decompiled before (one per shape; the identical copies are generated from these in the same round),
// drafted by tools/decomp/draft.py and reviewed line by line against the game's listing (each line keeps the
// instruction it comes from): the same registers, pushes, SEH frames and return addresses as the game. The script
// interface's slots (0x922xxx) are named by the engine function the running game holds in each.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;
// st(i) of the x87 stack
inline double& ST(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }
// fstp dword [a]: st0 stored as a float and popped
inline void FstpF(X86Context& c, uint32_t a) {
    kernel::G<float>(a) = float(ST(c, 0));
    x87_pop(c);
}
// lahf after ucomiss a, b (or fucomip with st0 a, st(i) b): ah from the compare's flags (zf 0x40, pf 4, cf 1;
// bit 1 is always set, sf and af clear)
inline uint32_t LahfOf(double a, double b) {
    const bool un = a != a || b != b;
    return ((un || a == b) ? 0x40u : 0u) | (un ? 0x4u : 0u) | 0x2u | ((un || a < b) ? 0x1u : 0u);
}
// the parity flag: set when the low byte of a result has an even number of bits set
inline bool EvenParity(uint32_t v) {
    v &= 0xFF;
    v ^= v >> 4;
    v ^= v >> 2;
    v ^= v >> 1;
    return !(v & 1);
}

// BroLvl_dragons_teeth_UsPlaneFlyover (00790200): calls ScrWait_NotifyName ("Usplane flyover"), the script interface's GScr_PlaySound ("P47_By_1"), ScrWait_NotifyName ("Usplane flyover"), the script interface's GScr_PlaySound ("P47_By_2"), ScrWait_NotifyName ("Usplane flyover"), the script interface's GScr_PlaySound ("P47_By_3"), ScrWait_NotifyName ("Usplane flyover"), the script interface's GScr_PlaySound ("P47_By_1"), ScrWait_NotifyName ("Usplane flyover"), the script interface's GScr_PlaySound ("P47_By_2"), ScrWait_NotifyName ("Usplane flyover"), the script interface's GScr_PlaySound ("P47_By_3"), ScrWait_NotifyName ("Usplane flyover"), the script interface's GScr_PlaySound ("P47_By_1"), ScrWait_NotifyName ("Usplane flyover"), the script interface's GScr_PlaySound ("P47_By_3"); in an SEH frame, its script strings released
void BroLvl_dragons_teeth_UsPlaneFlyover(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00790200 push 0xFFFFFFFF
    Push(c, 0x369C53u);  // 00790202 push 0x369C53
    c.eax = R32(c.fs_base);  // 00790207 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0079020D push eax
    W32(c.fs_base, c.esp);  // 0079020E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00790215 sub esp, 0x08
    Push(c, c.esi);  // 00790218 push esi
    Push(c, 0x8222B8u);  // 00790219 push 0x8222B8
    Push(c, c.ecx);  // 0079021E push ecx
    c.ecx = R32(0x9220D8u);  // 0079021F mov ecx, [0x009220D8]
    c.edx = R32(c.ecx + 0x914u);  // 00790225 mov edx, [ecx+0x914]
    c.eax = c.esp;  // 0079022B mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 0079022D mov [esp+0x0C], esp
    W32(c.eax, c.edx);  // 00790231 mov [eax], edx
    CallAt(c, 0x0011E750, 0x00790238);  // 00790233 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 00790238 add esp, 0x08
    Push(c, 0x8141C0u);  // 0079023B push 0x8141C0
    c.ecx = c.esp + 0x8u;  // 00790240 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00790249);  // 00790244 call 0x0011EB50
    c.eax = R32(0x9220D8u);  // 00790249 mov eax, [0x009220D8]
    c.eax = R32(c.eax + 0x874u);  // 0079024E mov eax, [eax+0x874]
    Push(c, 0x0u);  // 00790254 push 0x00
    Push(c, 0x0u);  // 00790256 push 0x00
    Push(c, 0x0u);  // 00790258 push 0x00
    c.ecx = c.esp + 0x10u;  // 0079025A lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0079025E push ecx
    Push(c, c.eax);  // 0079025F push eax
    W32(c.esp + 0x28u, 0x0u);  // 00790260 mov dword ptr [esp+0x28], 0x00
    CallAt(c, R32(0x9221DCu), 0x0079026E);  // 00790268 call [0x009221DC]
    c.esi = c.esi | 0xFFFFFFFFu;  // 0079026E or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 00790271 add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 00790274 lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 00790278 mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x00790281);  // 0079027C call 0x0011D640
    c.edx = R32(0x9220D8u);  // 00790281 mov edx, [0x009220D8]
    Push(c, 0x8222B8u);  // 00790287 push 0x8222B8
    Push(c, c.ecx);  // 0079028C push ecx
    c.ecx = R32(c.edx + 0x914u);  // 0079028D mov ecx, [edx+0x914]
    c.eax = c.esp;  // 00790293 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 00790295 mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 00790299 mov [eax], ecx
    CallAt(c, 0x0011E750, 0x007902A0);  // 0079029B call 0x0011E750
    c.esp = c.esp + 0x8u;  // 007902A0 add esp, 0x08
    Push(c, 0x814154u);  // 007902A3 push 0x814154
    c.ecx = c.esp + 0x8u;  // 007902A8 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x007902B1);  // 007902AC call 0x0011EB50
    c.edx = R32(0x9220D8u);  // 007902B1 mov edx, [0x009220D8]
    c.eax = R32(c.edx + 0x918u);  // 007902B7 mov eax, [edx+0x918]
    Push(c, 0x0u);  // 007902BD push 0x00
    Push(c, 0x0u);  // 007902BF push 0x00
    Push(c, 0x0u);  // 007902C1 push 0x00
    c.ecx = c.esp + 0x10u;  // 007902C3 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 007902C7 push ecx
    Push(c, c.eax);  // 007902C8 push eax
    W32(c.esp + 0x28u, 0x1u);  // 007902C9 mov dword ptr [esp+0x28], 0x01
    CallAt(c, R32(0x9221DCu), 0x007902D7);  // 007902D1 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 007902D7 add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 007902DA lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 007902DE mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x007902E7);  // 007902E2 call 0x0011D640
    c.edx = R32(0x9220D8u);  // 007902E7 mov edx, [0x009220D8]
    Push(c, 0x8222B8u);  // 007902ED push 0x8222B8
    Push(c, c.ecx);  // 007902F2 push ecx
    c.ecx = R32(c.edx + 0x914u);  // 007902F3 mov ecx, [edx+0x914]
    c.eax = c.esp;  // 007902F9 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 007902FB mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 007902FF mov [eax], ecx
    CallAt(c, 0x0011E750, 0x00790306);  // 00790301 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 00790306 add esp, 0x08
    Push(c, 0x8140B8u);  // 00790309 push 0x8140B8
    c.ecx = c.esp + 0x8u;  // 0079030E lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00790317);  // 00790312 call 0x0011EB50
    c.edx = R32(0x9220D8u);  // 00790317 mov edx, [0x009220D8]
    c.eax = R32(c.edx + 0x874u);  // 0079031D mov eax, [edx+0x874]
    Push(c, 0x0u);  // 00790323 push 0x00
    Push(c, 0x0u);  // 00790325 push 0x00
    Push(c, 0x0u);  // 00790327 push 0x00
    c.ecx = c.esp + 0x10u;  // 00790329 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0079032D push ecx
    Push(c, c.eax);  // 0079032E push eax
    W32(c.esp + 0x28u, 0x2u);  // 0079032F mov dword ptr [esp+0x28], 0x02
    CallAt(c, R32(0x9221DCu), 0x0079033D);  // 00790337 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0079033D add esp, 0x14
    W32(c.esp + 0x14u, c.esi);  // 00790340 mov [esp+0x14], esi
    c.ecx = c.esp + 0x4u;  // 00790344 lea ecx, [esp+0x04]
    CallAt(c, 0x0011D640, 0x0079034D);  // 00790348 call 0x0011D640
    c.edx = R32(0x9220D8u);  // 0079034D mov edx, [0x009220D8]
    Push(c, 0x8222B8u);  // 00790353 push 0x8222B8
    Push(c, c.ecx);  // 00790358 push ecx
    c.ecx = R32(c.edx + 0x914u);  // 00790359 mov ecx, [edx+0x914]
    c.eax = c.esp;  // 0079035F mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 00790361 mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 00790365 mov [eax], ecx
    CallAt(c, 0x0011E750, 0x0079036C);  // 00790367 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 0079036C add esp, 0x08
    Push(c, 0x8141C0u);  // 0079036F push 0x8141C0
    c.ecx = c.esp + 0x8u;  // 00790374 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x0079037D);  // 00790378 call 0x0011EB50
    c.edx = R32(0x9220D8u);  // 0079037D mov edx, [0x009220D8]
    c.eax = R32(c.edx + 0x918u);  // 00790383 mov eax, [edx+0x918]
    Push(c, 0x0u);  // 00790389 push 0x00
    Push(c, 0x0u);  // 0079038B push 0x00
    Push(c, 0x0u);  // 0079038D push 0x00
    c.ecx = c.esp + 0x10u;  // 0079038F lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00790393 push ecx
    Push(c, c.eax);  // 00790394 push eax
    W32(c.esp + 0x28u, 0x3u);  // 00790395 mov dword ptr [esp+0x28], 0x03
    CallAt(c, R32(0x9221DCu), 0x007903A3);  // 0079039D call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 007903A3 add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 007903A6 lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 007903AA mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x007903B3);  // 007903AE call 0x0011D640
    c.edx = R32(0x9220D8u);  // 007903B3 mov edx, [0x009220D8]
    Push(c, 0x8222B8u);  // 007903B9 push 0x8222B8
    Push(c, c.ecx);  // 007903BE push ecx
    c.ecx = R32(c.edx + 0x914u);  // 007903BF mov ecx, [edx+0x914]
    c.eax = c.esp;  // 007903C5 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 007903C7 mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 007903CB mov [eax], ecx
    CallAt(c, 0x0011E750, 0x007903D2);  // 007903CD call 0x0011E750
    c.esp = c.esp + 0x8u;  // 007903D2 add esp, 0x08
    Push(c, 0x814154u);  // 007903D5 push 0x814154
    c.ecx = c.esp + 0x8u;  // 007903DA lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x007903E3);  // 007903DE call 0x0011EB50
    c.edx = R32(0x9220D8u);  // 007903E3 mov edx, [0x009220D8]
    c.eax = R32(c.edx + 0x918u);  // 007903E9 mov eax, [edx+0x918]
    Push(c, 0x0u);  // 007903EF push 0x00
    Push(c, 0x0u);  // 007903F1 push 0x00
    Push(c, 0x0u);  // 007903F3 push 0x00
    c.ecx = c.esp + 0x10u;  // 007903F5 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 007903F9 push ecx
    Push(c, c.eax);  // 007903FA push eax
    W32(c.esp + 0x28u, 0x4u);  // 007903FB mov dword ptr [esp+0x28], 0x04
    CallAt(c, R32(0x9221DCu), 0x00790409);  // 00790403 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00790409 add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 0079040C lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 00790410 mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x00790419);  // 00790414 call 0x0011D640
    c.edx = R32(0x9220D8u);  // 00790419 mov edx, [0x009220D8]
    Push(c, 0x8222B8u);  // 0079041F push 0x8222B8
    Push(c, c.ecx);  // 00790424 push ecx
    c.ecx = R32(c.edx + 0x914u);  // 00790425 mov ecx, [edx+0x914]
    c.eax = c.esp;  // 0079042B mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 0079042D mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 00790431 mov [eax], ecx
    CallAt(c, 0x0011E750, 0x00790438);  // 00790433 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 00790438 add esp, 0x08
    Push(c, 0x8140B8u);  // 0079043B push 0x8140B8
    c.ecx = c.esp + 0x8u;  // 00790440 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00790449);  // 00790444 call 0x0011EB50
    c.edx = R32(0x9220D8u);  // 00790449 mov edx, [0x009220D8]
    c.eax = R32(c.edx + 0x918u);  // 0079044F mov eax, [edx+0x918]
    Push(c, 0x0u);  // 00790455 push 0x00
    Push(c, 0x0u);  // 00790457 push 0x00
    Push(c, 0x0u);  // 00790459 push 0x00
    c.ecx = c.esp + 0x10u;  // 0079045B lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0079045F push ecx
    Push(c, c.eax);  // 00790460 push eax
    W32(c.esp + 0x28u, 0x5u);  // 00790461 mov dword ptr [esp+0x28], 0x05
    CallAt(c, R32(0x9221DCu), 0x0079046F);  // 00790469 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0079046F add esp, 0x14
    W32(c.esp + 0x14u, c.esi);  // 00790472 mov [esp+0x14], esi
    c.ecx = c.esp + 0x4u;  // 00790476 lea ecx, [esp+0x04]
    CallAt(c, 0x0011D640, 0x0079047F);  // 0079047A call 0x0011D640
    c.edx = R32(0x9220D8u);  // 0079047F mov edx, [0x009220D8]
    Push(c, 0x8222B8u);  // 00790485 push 0x8222B8
    Push(c, c.ecx);  // 0079048A push ecx
    c.ecx = R32(c.edx + 0x914u);  // 0079048B mov ecx, [edx+0x914]
    c.eax = c.esp;  // 00790491 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 00790493 mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 00790497 mov [eax], ecx
    CallAt(c, 0x0011E750, 0x0079049E);  // 00790499 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 0079049E add esp, 0x08
    Push(c, 0x8141C0u);  // 007904A1 push 0x8141C0
    c.ecx = c.esp + 0x8u;  // 007904A6 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x007904AF);  // 007904AA call 0x0011EB50
    c.edx = R32(0x9220D8u);  // 007904AF mov edx, [0x009220D8]
    c.eax = R32(c.edx + 0x918u);  // 007904B5 mov eax, [edx+0x918]
    Push(c, 0x0u);  // 007904BB push 0x00
    Push(c, 0x0u);  // 007904BD push 0x00
    Push(c, 0x0u);  // 007904BF push 0x00
    c.ecx = c.esp + 0x10u;  // 007904C1 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 007904C5 push ecx
    Push(c, c.eax);  // 007904C6 push eax
    W32(c.esp + 0x28u, 0x6u);  // 007904C7 mov dword ptr [esp+0x28], 0x06
    CallAt(c, R32(0x9221DCu), 0x007904D5);  // 007904CF call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 007904D5 add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 007904D8 lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 007904DC mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x007904E5);  // 007904E0 call 0x0011D640
    c.edx = R32(0x9220D8u);  // 007904E5 mov edx, [0x009220D8]
    Push(c, 0x8222B8u);  // 007904EB push 0x8222B8
    Push(c, c.ecx);  // 007904F0 push ecx
    c.ecx = R32(c.edx + 0x914u);  // 007904F1 mov ecx, [edx+0x914]
    c.eax = c.esp;  // 007904F7 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 007904F9 mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 007904FD mov [eax], ecx
    CallAt(c, 0x0011E750, 0x00790504);  // 007904FF call 0x0011E750
    c.esp = c.esp + 0x8u;  // 00790504 add esp, 0x08
    Push(c, 0x8140B8u);  // 00790507 push 0x8140B8
    c.ecx = c.esp + 0xCu;  // 0079050C lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00790515);  // 00790510 call 0x0011EB50
    c.edx = R32(0x9220D8u);  // 00790515 mov edx, [0x009220D8]
    c.eax = R32(c.edx + 0x918u);  // 0079051B mov eax, [edx+0x918]
    Push(c, 0x0u);  // 00790521 push 0x00
    Push(c, 0x0u);  // 00790523 push 0x00
    Push(c, 0x0u);  // 00790525 push 0x00
    c.ecx = c.esp + 0x14u;  // 00790527 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0079052B push ecx
    Push(c, c.eax);  // 0079052C push eax
    W32(c.esp + 0x28u, 0x7u);  // 0079052D mov dword ptr [esp+0x28], 0x07
    CallAt(c, R32(0x9221DCu), 0x0079053B);  // 00790535 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0079053B add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 0079053E lea ecx, [esp+0x08]
    W32(c.esp + 0x14u, c.esi);  // 00790542 mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x0079054B);  // 00790546 call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 0079054B mov ecx, [esp+0x0C]
    W32(c.fs_base, c.ecx);  // 0079054F mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00790556 pop esi
    c.esp = c.esp + 0x14u;  // 00790557 add esp, 0x14
    return Ret(c);  // 0079055A ret
}

// BroLvl_drageeth_StartThreadFunctor1_ScrIface_Jump9E8_79FAE0 (0079FAE0): calls Scr_StartThreadFunctor1, ScrIface_Jump9E8, BroLvl_gela_KeyTable_GetArrayOrAdd, ScrIface_Jump9E8, BroLvl_gela_KeyTable_GetArrayOrAdd, DynArray_Reserve12_PROLOGUE, the script interface's ScrEnt_GetOrigin, the script interface's Scr_Distance, ScrIface_Jump9E8, BroLvl_gela_KeyTable_GetArrayOrAdd, DynArray_Reserve12_PROLOGUE, the script interface's ScrEnt_SetOrigin, Scr_Wait (4 times) (the same code as BroLvl_gela_StartThreadFunctor1_ScrIface_Jump9E8, 0x005DD6A0, of GELA)
void BroLvl_drageeth_StartThreadFunctor1_ScrIface_Jump9E8_79FAE0(X86Context& c) {
    c.esp = c.esp - 0x3Cu;  // 0079FAE0 sub esp, 0x3C
    LoadSS(c, 0, R32(0x922EACu));  // 0079FAE3 movss xmm0, dword ptr [0x00922EAC]
    Push(c, c.ebx);  // 0079FAEB push ebx
    Push(c, c.ebp);  // 0079FAEC push ebp
    Push(c, c.esi);  // 0079FAED push esi
    c.esi = R32(c.esp + 0x4Cu);  // 0079FAEE mov esi, [esp+0x4C]
    Push(c, c.edi);  // 0079FAF2 push edi
    Push(c, c.ecx);  // 0079FAF3 push ecx
    c.eax = c.esp;  // 0079FAF4 mov eax, esp
    Push(c, 0x79F3D0u);  // 0079FAF6 push 0x79F3D0
    Push(c, 0x0u);  // 0079FAFB push 0x00
    Push(c, 0x0u);  // 0079FAFD push 0x00
    Push(c, 0x0u);  // 0079FAFF push 0x00
    Push(c, 0x0u);  // 0079FB01 push 0x00
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0079FB03 movss [esp+0x30], xmm0
    W32(c.eax, c.esi);  // 0079FB09 mov [eax], esi
    CallAt(c, 0x0011A910, 0x0079FB10);  // 0079FB0B call 0x0011A910
    LoadSS(c, 0, R32(0x922EB8u));  // 0079FB10 movss xmm0, dword ptr [0x00922EB8]
    c.esp = c.esp + 0x18u;  // 0079FB18 add esp, 0x18
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0079FB1B movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0079FB21 movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0079FB27 movss [esp+0x30], xmm0
    c.ecx = c.ecx;  // 0079FB2D lea ecx, [ecx]
loc_0079FB30:
    LoadSS(c, 0, R32(0x83F010u));  // 0079FB30 movss xmm0, dword ptr [0x0083F010]
    c.ebx = 0u;  // 0079FB38 xor ebx, ebx
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 0079FB3A movss [esp+0x14], xmm0
    W32(c.esp + 0x10u, c.ebx);  // 0079FB40 mov [esp+0x10], ebx
    c.edi = 0x1u;  // 0079FB44 mov edi, 0x01
    c.esp = c.esp;  // 0079FB49 lea esp, [esp]
loc_0079FB50:
    Push(c, c.esi);  // 0079FB50 push esi
    CallAt(c, 0x0011DB20, 0x0079FB56);  // 0079FB51 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0079FB56 add esp, 0x04
    if (c.eax == 0) {  // 0079FB5B jnz 0x0079FB62
        c.eax = 0x922E94u;  // 0079FB5D mov eax, 0x922E94
    }
    Push(c, 0x1CD93u);  // 0079FB62 push 0x1CD93
    c.ecx = c.eax;  // 0079FB67 mov ecx, eax
    CallAt(c, 0x00602A40, 0x0079FB6E);  // 0079FB69 call 0x00602A40
    c.edx = R32(c.eax + 0x8u);  // 0079FB6E mov edx, [eax+0x08]
    c.ecx = c.edi - 0x1u;  // 0079FB71 lea ecx, [edi-0x01]
    if (int32_t(c.ecx) >= int32_t(c.edx)) goto loc_0079FC96;  // 0079FB76 jnl 0x0079FC96
    Push(c, c.esi);  // 0079FB7C push esi
    CallAt(c, 0x0011DB20, 0x0079FB82);  // 0079FB7D call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0079FB82 add esp, 0x04
    if (c.eax == 0) {  // 0079FB87 jnz 0x0079FB8E
        c.eax = 0x922E94u;  // 0079FB89 mov eax, 0x922E94
    }
    Push(c, 0x1CD93u);  // 0079FB8E push 0x1CD93
    c.ecx = c.eax;  // 0079FB93 mov ecx, eax
    CallAt(c, 0x00602A40, 0x0079FB9A);  // 0079FB95 call 0x00602A40
    c.esi = c.eax;  // 0079FB9A mov esi, eax
    c.eax = R32(c.esi + 0x8u);  // 0079FB9C mov eax, [esi+0x08]
    c.ebp = c.edi - 0x1u;  // 0079FB9F lea ebp, [edi-0x01]
    if (c.ebp >= c.eax) {  // 0079FBA4 jb 0x0079FBB2
        c.edx = c.edi + 0x3u;  // 0079FBA6 lea edx, [edi+0x03]
        Push(c, c.edx);  // 0079FBA9 push edx
        Push(c, c.edi);  // 0079FBAA push edi
        c.ecx = c.esi;  // 0079FBAB mov ecx, esi
        CallAt(c, 0x0045CDE0, 0x0079FBB2);  // 0079FBAD call 0x0045CDE0
    }
    c.eax = R32(0x9220ECu);  // 0079FBB2 mov eax, [0x009220EC]
    c.esi = R32(c.esi);  // 0079FBB7 mov esi, [esi]
    Push(c, c.eax);  // 0079FBB9 push eax
    c.ecx = c.esp + 0x44u;  // 0079FBBA lea ecx, [esp+0x44]
    Push(c, c.ecx);  // 0079FBBE push ecx
    c.esi = c.esi + c.ebx;  // 0079FBBF add esi, ebx
    CallAt(c, R32(0x922B20u), 0x0079FBC7);  // 0079FBC1 call [0x00922B20]
    c.edx = R32(c.eax);  // 0079FBC7 mov edx, [eax]
    W32(c.esp + 0x3Cu, c.edx);  // 0079FBC9 mov [esp+0x3C], edx
    c.ecx = R32(c.eax + 0x4u);  // 0079FBCD mov ecx, [eax+0x04]
    W32(c.esp + 0x40u, c.ecx);  // 0079FBD0 mov [esp+0x40], ecx
    c.edx = R32(c.eax + 0x8u);  // 0079FBD4 mov edx, [eax+0x08]
    c.eax = c.esp + 0x3Cu;  // 0079FBD7 lea eax, [esp+0x3C]
    Push(c, c.esi);  // 0079FBDB push esi
    Push(c, c.eax);  // 0079FBDC push eax
    W32(c.esp + 0x4Cu, c.edx);  // 0079FBDD mov [esp+0x4C], edx
    CallAt(c, R32(0x922268u), 0x0079FBE7);  // 0079FBE1 call [0x00922268]
    c.ecx = R32(c.esp + 0x24u);  // 0079FBE7 mov ecx, [esp+0x24]
    FstpF(c, c.esp + 0x2Cu);  // 0079FBEB fstp [esp+0x2C]
    c.ebx = R32(c.esp + 0x2Cu);  // 0079FBEF mov ebx, [esp+0x2C]
    W32(c.esp + 0x30u, c.ecx);  // 0079FBF3 mov [esp+0x30], ecx
    LoadSS(c, 0, R32(c.esp + 0x30u));  // 0079FBF7 movss xmm0, dword ptr [esp+0x30]
    c.esp = c.esp + 0x10u;  // 0079FBFD add esp, 0x10
    W32(c.esp + 0x24u, c.ebx);  // 0079FC00 mov [esp+0x24], ebx
    if (c.xmm[0].f[0] > F(c.esp + 0x24u)) {  // 0079FC09 jbe 0x0079FC12
        c.eax = 0x1u;  // 0079FC0B mov eax, 0x01
        goto loc_0079FC14;  // 0079FC10 jmp 0x0079FC14
    }
    c.eax = 0u;  // 0079FC12 xor eax, eax
loc_0079FC14:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0079FC14 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 0079FC1F lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0079FC23 jnp 0x0079FC7F
        c.edx = R32(c.esp + 0x50u);  // 0079FC25 mov edx, [esp+0x50]
        Push(c, c.edx);  // 0079FC29 push edx
        CallAt(c, 0x0011DB20, 0x0079FC2F);  // 0079FC2A call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0079FC2F add esp, 0x04
        if (c.eax == 0) {  // 0079FC34 jnz 0x0079FC3B
            c.eax = 0x922E94u;  // 0079FC36 mov eax, 0x922E94
        }
        Push(c, 0x1CD93u);  // 0079FC3B push 0x1CD93
        c.ecx = c.eax;  // 0079FC40 mov ecx, eax
        CallAt(c, 0x00602A40, 0x0079FC47);  // 0079FC42 call 0x00602A40
        c.esi = c.eax;  // 0079FC47 mov esi, eax
        if (c.ebp >= R32(c.esi + 0x8u)) {  // 0079FC4C jb 0x0079FC5A
            c.eax = c.edi + 0x3u;  // 0079FC4E lea eax, [edi+0x03]
            Push(c, c.eax);  // 0079FC51 push eax
            Push(c, c.edi);  // 0079FC52 push edi
            c.ecx = c.esi;  // 0079FC53 mov ecx, esi
            CallAt(c, 0x0045CDE0, 0x0079FC5A);  // 0079FC55 call 0x0045CDE0
        }
        c.ecx = R32(c.esp + 0x10u);  // 0079FC5A mov ecx, [esp+0x10]
        c.eax = R32(c.esi);  // 0079FC5E mov eax, [esi]
        c.edx = R32(c.eax + c.ecx * 1 + 0x4u);  // 0079FC60 mov edx, [eax+ecx*1+0x04]
        c.eax = c.eax + c.ecx;  // 0079FC64 add eax, ecx
        c.ecx = R32(c.eax);  // 0079FC66 mov ecx, [eax]
        c.eax = R32(c.eax + 0x8u);  // 0079FC68 mov eax, [eax+0x08]
        W32(c.esp + 0x28u, c.ecx);  // 0079FC6B mov [esp+0x28], ecx
        W32(c.esp + 0x2Cu, c.edx);  // 0079FC6F mov [esp+0x2C], edx
        W32(c.esp + 0x30u, c.eax);  // 0079FC73 mov [esp+0x30], eax
        W32(c.esp + 0x14u, c.ebx);  // 0079FC77 mov [esp+0x14], ebx
        W32(c.esp + 0x18u, c.ebx);  // 0079FC7B mov [esp+0x18], ebx
    }
    c.eax = R32(c.esp + 0x10u);  // 0079FC7F mov eax, [esp+0x10]
    c.esi = R32(c.esp + 0x50u);  // 0079FC83 mov esi, [esp+0x50]
    c.edi = c.edi + 1u;  // 0079FC87 inc edi
    c.eax = c.eax + 0xCu;  // 0079FC88 add eax, 0x0C
    W32(c.esp + 0x10u, c.eax);  // 0079FC8B mov [esp+0x10], eax
    c.ebx = c.eax;  // 0079FC8F mov ebx, eax
    goto loc_0079FB50;  // 0079FC91 jmp 0x0079FB50
loc_0079FC96:
    LoadSS(c, 0, R32(0x922EB8u));  // 0079FC96 movss xmm0, dword ptr [0x00922EB8]
    LoadSS(c, 1, R32(c.esp + 0x28u));  // 0079FC9E movss xmm1, dword ptr [esp+0x28]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 0079FCA7 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0079FCCF;  // 0079FCAB jp 0x0079FCCF
    LoadSS(c, 1, R32(c.esp + 0x2Cu));  // 0079FCAD movss xmm1, dword ptr [esp+0x2C]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 0079FCB6 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0079FCCF;  // 0079FCBA jp 0x0079FCCF
    LoadSS(c, 1, R32(c.esp + 0x30u));  // 0079FCBC movss xmm1, dword ptr [esp+0x30]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 0079FCC5 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0079FD81;  // 0079FCC9 jnp 0x0079FD81
loc_0079FCCF:
    c.edx = R32(c.esp + 0x28u);  // 0079FCCF mov edx, [esp+0x28]
    c.eax = R32(c.esp + 0x2Cu);  // 0079FCD3 mov eax, [esp+0x2C]
    c.esp = c.esp - 0xCu;  // 0079FCD7 sub esp, 0x0C
    c.ecx = c.esp;  // 0079FCDA mov ecx, esp
    W32(c.ecx, c.edx);  // 0079FCDC mov [ecx], edx
    c.edx = R32(c.esp + 0x3Cu);  // 0079FCDE mov edx, [esp+0x3C]
    W32(c.ecx + 0x4u, c.eax);  // 0079FCE2 mov [ecx+0x04], eax
    Push(c, c.esi);  // 0079FCE5 push esi
    W32(c.ecx + 0x8u, c.edx);  // 0079FCE6 mov [ecx+0x08], edx
    CallAt(c, R32(0x922B24u), 0x0079FCEF);  // 0079FCE9 call [0x00922B24]
    c.ecx = R32(c.esp + 0x28u);  // 0079FCEF mov ecx, [esp+0x28]
    W32(c.esp + 0x34u, c.ecx);  // 0079FCF3 mov [esp+0x34], ecx
    LoadSS(c, 0, R32(c.esp + 0x34u));  // 0079FCF7 movss xmm0, dword ptr [esp+0x34]
    c.esp = c.esp + 0x10u;  // 0079FCFD add esp, 0x10
    if (c.xmm[0].f[0] > F(0x83EFF8u)) {  // 0079FD07 jbe 0x0079FD10
        c.eax = 0x1u;  // 0079FD09 mov eax, 0x01
        goto loc_0079FD12;  // 0079FD0E jmp 0x0079FD12
    }
    c.eax = 0u;  // 0079FD10 xor eax, eax
loc_0079FD12:
    c.xmm[0] = X86Xmm{};  // 0079FD12 xorps xmm0, xmm0
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 0079FD15 cvtsi2ss xmm1, eax
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 0079FD1C lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0079FD20 jnp 0x0079FD34
        Push(c, 0x40000000u);  // 0079FD22 push 0x40000000
        CallAt(c, 0x0011E4F0, 0x0079FD2C);  // 0079FD27 call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 0079FD2C add esp, 0x04
        goto loc_0079FB30;  // 0079FD2F jmp 0x0079FB30
    }
    W32(c.esp + 0x24u, c.ecx);  // 0079FD34 mov [esp+0x24], ecx
    LoadSS(c, 1, R32(c.esp + 0x24u));  // 0079FD38 movss xmm1, dword ptr [esp+0x24]
    if (c.xmm[1].f[0] > F(0x83EBF4u)) {  // 0079FD45 jbe 0x0079FD4E
        c.eax = 0x1u;  // 0079FD47 mov eax, 0x01
        goto loc_0079FD50;  // 0079FD4C jmp 0x0079FD50
    }
    c.eax = 0u;  // 0079FD4E xor eax, eax
loc_0079FD50:
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 0079FD50 cvtsi2ss xmm1, eax
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 0079FD57 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0079FD5B jnp 0x0079FD6F
        Push(c, 0x3F800000u);  // 0079FD5D push 0x3F800000
        CallAt(c, 0x0011E4F0, 0x0079FD67);  // 0079FD62 call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 0079FD67 add esp, 0x04
        goto loc_0079FB30;  // 0079FD6A jmp 0x0079FB30
    }
    Push(c, 0x3F000000u);  // 0079FD6F push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x0079FD79);  // 0079FD74 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0079FD79 add esp, 0x04
    goto loc_0079FB30;  // 0079FD7C jmp 0x0079FB30
loc_0079FD81:
    Push(c, 0x40400000u);  // 0079FD81 push 0x40400000
    CallAt(c, 0x0011E4F0, 0x0079FD8B);  // 0079FD86 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0079FD8B add esp, 0x04
    goto loc_0079FB30;  // 0079FD8E jmp 0x0079FB30
}

// BroLvl_dragons_teeth_DeadBloomfield (007A4AB0): calls the script interface's GScr_FindZone ("dragons_teeth_characters"), the script interface's Scr_Spawn ("script_model"), the script interface's ScrEnt_SetAngles, the script interface's GScr_SetModel ("c_brookeur2_lod2"), the script interface's GScr_IsAlive, Scr_HashName ("stop magic bullet shield"), the script interface's Scr_QueueNotify, the script interface's ScrEnt_SetHealth, the script interface's ScrEnt_GetHealth, the script interface's GScr_DoDamage, the script interface's GScr_Delete, the script interface's GScr_UseAnimTree ("generic_human"), the script interface's ScrEnt_SetAnimname ("deadbloom"), HashMap_Index_PROLOGUE_464380, EntArrayMap_Index_PROLOGUE, DynArray_ReserveInt0_PROLOGUE, BroScr_AnimLoopAtNodeArrayCall (notify hashes 0xFFFFFFFF, 0x1C7F258B, 0x8E17D6BD); in an SEH frame, its script strings released
void BroLvl_dragons_teeth_DeadBloomfield(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 007A4AB0 push 0xFFFFFFFF
    Push(c, 0x36AD82u);  // 007A4AB2 push 0x36AD82
    c.eax = R32(c.fs_base);  // 007A4AB7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 007A4ABD push eax
    W32(c.fs_base, c.esp);  // 007A4ABE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 007A4AC5 sub esp, 0x14
    c.eax = R32(0x9220D8u);  // 007A4AC8 mov eax, [0x009220D8]
    Push(c, c.esi);  // 007A4ACD push esi
    Push(c, c.edi);  // 007A4ACE push edi
    Push(c, 0x822468u);  // 007A4ACF push 0x822468
    c.ecx = c.esp + 0xCu;  // 007A4AD4 lea ecx, [esp+0x0C]
    W32(c.eax + 0x910u, 0x1u);  // 007A4AD8 mov dword ptr [eax+0x910], 0x01
    CallAt(c, 0x0011EB50, 0x007A4AE7);  // 007A4AE2 call 0x0011EB50
    c.ecx = c.esp + 0x8u;  // 007A4AE7 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 007A4AEB push ecx
    W32(c.esp + 0x28u, 0x0u);  // 007A4AEC mov dword ptr [esp+0x28], 0x00
    CallAt(c, R32(0x922494u), 0x007A4AFA);  // 007A4AF4 call [0x00922494]
    c.edi = c.edi | 0xFFFFFFFFu;  // 007A4AFA or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x4u;  // 007A4AFD add esp, 0x04
    c.ecx = c.esp + 0x8u;  // 007A4B00 lea ecx, [esp+0x08]
    c.esi = c.eax;  // 007A4B04 mov esi, eax
    W32(c.esp + 0x24u, c.edi);  // 007A4B06 mov [esp+0x24], edi
    CallAt(c, 0x0011D640, 0x007A4B0F);  // 007A4B0A call 0x0011D640
    Push(c, 0x83AB98u);  // 007A4B0F push 0x83AB98
    c.ecx = c.esp + 0xCu;  // 007A4B14 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x007A4B1D);  // 007A4B18 call 0x0011EB50
    LoadSS(c, 0, R32(0x823348u));  // 007A4B1D movss xmm0, dword ptr [0x00823348]
    Push(c, 0x0u);  // 007A4B25 push 0x00
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 007A4B27 movss [esp+0x14], xmm0
    LoadSS(c, 0, R32(0x823344u));  // 007A4B2D movss xmm0, dword ptr [0x00823344]
    Push(c, 0x2u);  // 007A4B35 push 0x02
    c.edx = c.esp + 0x18u;  // 007A4B37 lea edx, [esp+0x18]
    Push(c, c.edx);  // 007A4B3B push edx
    c.eax = c.esp + 0x14u;  // 007A4B3C lea eax, [esp+0x14]
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 007A4B40 movss [esp+0x20], xmm0
    LoadSS(c, 0, R32(0x823340u));  // 007A4B46 movss xmm0, dword ptr [0x00823340]
    Push(c, c.eax);  // 007A4B4E push eax
    W32(c.esp + 0x34u, 0x1u);  // 007A4B4F mov dword ptr [esp+0x34], 0x01
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 007A4B57 movss [esp+0x28], xmm0
    CallAt(c, R32(0x9222F4u), 0x007A4B63);  // 007A4B5D call [0x009222F4]
    c.ecx = R32(0x9220D8u);  // 007A4B63 mov ecx, [0x009220D8]
    W32(c.ecx + 0x8E4u, c.eax);  // 007A4B69 mov [ecx+0x8E4], eax
    c.esp = c.esp + 0x10u;  // 007A4B6F add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 007A4B72 lea ecx, [esp+0x08]
    W32(c.esp + 0x24u, c.edi);  // 007A4B76 mov [esp+0x24], edi
    CallAt(c, 0x0011D640, 0x007A4B7F);  // 007A4B7A call 0x0011D640
    LoadSS(c, 0, R32(0x82333Cu));  // 007A4B7F movss xmm0, dword ptr [0x0082333C]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 007A4B87 movss [esp+0x10], xmm0
    LoadSS(c, 0, R32(0x823338u));  // 007A4B8D movss xmm0, dword ptr [0x00823338]
    c.eax = R32(c.esp + 0x10u);  // 007A4B95 mov eax, [esp+0x10]
    c.esp = c.esp - 0xCu;  // 007A4B99 sub esp, 0x0C
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 007A4B9C movss [esp+0x20], xmm0
    LoadSS(c, 0, R32(0x823334u));  // 007A4BA2 movss xmm0, dword ptr [0x00823334]
    c.ecx = R32(c.esp + 0x20u);  // 007A4BAA mov ecx, [esp+0x20]
    c.edx = c.esp;  // 007A4BAE mov edx, esp
    W32(c.edx, c.eax);  // 007A4BB0 mov [edx], eax
    W32(c.edx + 0x4u, c.ecx);  // 007A4BB2 mov [edx+0x04], ecx
    c.ecx = R32(0x9220D8u);  // 007A4BB5 mov ecx, [0x009220D8]
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 007A4BBB movss [esp+0x24], xmm0
    c.eax = R32(c.esp + 0x24u);  // 007A4BC1 mov eax, [esp+0x24]
    W32(c.edx + 0x8u, c.eax);  // 007A4BC5 mov [edx+0x08], eax
    c.edx = R32(c.ecx + 0x8E4u);  // 007A4BC8 mov edx, [ecx+0x8E4]
    Push(c, c.edx);  // 007A4BCE push edx
    CallAt(c, R32(0x922BA4u), 0x007A4BD5);  // 007A4BCF call [0x00922BA4]
    c.esp = c.esp + 0x10u;  // 007A4BD5 add esp, 0x10
    Push(c, 0x820658u);  // 007A4BD8 push 0x820658
    c.ecx = c.esp + 0xCu;  // 007A4BDD lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x007A4BE6);  // 007A4BE1 call 0x0011EB50
    c.eax = R32(0x9220D8u);  // 007A4BE6 mov eax, [0x009220D8]
    c.eax = R32(c.eax + 0x8E4u);  // 007A4BEB mov eax, [eax+0x8E4]
    Push(c, c.esi);  // 007A4BF1 push esi
    c.ecx = c.esp + 0xCu;  // 007A4BF2 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 007A4BF6 push ecx
    Push(c, c.eax);  // 007A4BF7 push eax
    W32(c.esp + 0x30u, 0x2u);  // 007A4BF8 mov dword ptr [esp+0x30], 0x02
    CallAt(c, R32(0x922548u), 0x007A4C06);  // 007A4C00 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 007A4C06 add esp, 0x0C
    c.ecx = c.esp + 0x8u;  // 007A4C09 lea ecx, [esp+0x08]
    W32(c.esp + 0x24u, c.edi);  // 007A4C0D mov [esp+0x24], edi
    CallAt(c, 0x0011D640, 0x007A4C16);  // 007A4C11 call 0x0011D640
    c.edx = R32(0x9220D8u);  // 007A4C16 mov edx, [0x009220D8]
    c.eax = R32(c.edx + 0x854u);  // 007A4C1C mov eax, [edx+0x854]
    Push(c, c.eax);  // 007A4C22 push eax
    CallAt(c, R32(0x922210u), 0x007A4C29);  // 007A4C23 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 007A4C29 add esp, 0x04
    if (c.eax != 0) {  // 007A4C2E jz 0x007A4CDD
        c.esi = R32(0x9220D8u);  // 007A4C34 mov esi, [0x009220D8]
        c.eax = c.esp + 0xCu;  // 007A4C3A lea eax, [esp+0x0C]
        Push(c, 0x7F64F4u);  // 007A4C3E push 0x7F64F4
        Push(c, c.eax);  // 007A4C43 push eax
        c.esi = c.esi + 0x854u;  // 007A4C44 add esi, 0x854
        CallAt(c, 0x0011D890, 0x007A4C4F);  // 007A4C4A call 0x0011D890
        c.eax = R32(c.eax);  // 007A4C4F mov eax, [eax]
        c.esi = R32(c.esi);  // 007A4C51 mov esi, [esi]
        Push(c, c.eax);  // 007A4C53 push eax
        Push(c, c.esi);  // 007A4C54 push esi
        CallAt(c, R32(0x9221A4u), 0x007A4C5B);  // 007A4C55 call [0x009221A4]
        c.ecx = R32(0x9220D8u);  // 007A4C5B mov ecx, [0x009220D8]
        c.edx = R32(c.ecx + 0x854u);  // 007A4C61 mov edx, [ecx+0x854]
        Push(c, 0x1u);  // 007A4C67 push 0x01
        Push(c, c.edx);  // 007A4C69 push edx
        CallAt(c, R32(0x922B94u), 0x007A4C70);  // 007A4C6A call [0x00922B94]
        LoadSS(c, 0, R32(0x922EB8u));  // 007A4C70 movss xmm0, dword ptr [0x00922EB8]
        c.eax = R32(0x9220D8u);  // 007A4C78 mov eax, [0x009220D8]
        W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 007A4C7D movss [esp+0x28], xmm0
        W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 007A4C83 movss [esp+0x2C], xmm0
        W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 007A4C89 movss [esp+0x30], xmm0
        c.ecx = R32(c.eax + 0x854u);  // 007A4C8F mov ecx, [eax+0x854]
        Push(c, c.ecx);  // 007A4C95 push ecx
        CallAt(c, R32(0x922B90u), 0x007A4C9C);  // 007A4C96 call [0x00922B90]
        c.edx = R32(0x9220D8u);  // 007A4C9C mov edx, [0x009220D8]
        c.eax = c.eax + 0x64u;  // 007A4CA2 add eax, 0x64
        W32(c.esp + 0x24u, c.eax);  // 007A4CA5 mov [esp+0x24], eax
        { uint32_t ea = (uint32_t)(c.esp + 0x24u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 007A4CA9 fild [esp+0x24]
        c.eax = R32(c.edx + 0x854u);  // 007A4CAD mov eax, [edx+0x854]
        c.ecx = c.esp + 0x2Cu;  // 007A4CB3 lea ecx, [esp+0x2C]
        Push(c, c.ecx);  // 007A4CB7 push ecx
        FstpF(c, c.esp + 0x28u);  // 007A4CB8 fstp [esp+0x28]
        c.edx = R32(c.esp + 0x28u);  // 007A4CBC mov edx, [esp+0x28]
        Push(c, c.edx);  // 007A4CC0 push edx
        Push(c, c.eax);  // 007A4CC1 push eax
        CallAt(c, R32(0x922558u), 0x007A4CC8);  // 007A4CC2 call [0x00922558]
        c.eax = R32(0x9220D8u);  // 007A4CC8 mov eax, [0x009220D8]
        c.eax = R32(c.eax + 0x854u);  // 007A4CCD mov eax, [eax+0x854]
        Push(c, c.eax);  // 007A4CD3 push eax
        CallAt(c, R32(0x922540u), 0x007A4CDA);  // 007A4CD4 call [0x00922540]
        c.esp = c.esp + 0x2Cu;  // 007A4CDA add esp, 0x2C
    }
    Push(c, 0x83A894u);  // 007A4CDD push 0x83A894
    c.ecx = c.esp + 0xCu;  // 007A4CE2 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x007A4CEB);  // 007A4CE6 call 0x0011EB50
    c.ecx = R32(0x9220D8u);  // 007A4CEB mov ecx, [0x009220D8]
    c.eax = R32(c.ecx + 0x8E4u);  // 007A4CF1 mov eax, [ecx+0x8E4]
    c.edx = c.esp + 0x8u;  // 007A4CF7 lea edx, [esp+0x08]
    Push(c, c.edx);  // 007A4CFB push edx
    Push(c, c.eax);  // 007A4CFC push eax
    W32(c.esp + 0x2Cu, 0x3u);  // 007A4CFD mov dword ptr [esp+0x2C], 0x03
    CallAt(c, R32(0x9225F0u), 0x007A4D0B);  // 007A4D05 call [0x009225F0]
    c.esp = c.esp + 0x8u;  // 007A4D0B add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 007A4D0E lea ecx, [esp+0x08]
    W32(c.esp + 0x24u, c.edi);  // 007A4D12 mov [esp+0x24], edi
    CallAt(c, 0x0011D640, 0x007A4D1B);  // 007A4D16 call 0x0011D640
    Push(c, 0x823328u);  // 007A4D1B push 0x823328
    c.ecx = c.esp + 0xCu;  // 007A4D20 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x007A4D29);  // 007A4D24 call 0x0011EB50
    c.esi = R32(0x9220D8u);  // 007A4D29 mov esi, [0x009220D8]
    Push(c, c.ecx);  // 007A4D2F push ecx
    c.eax = c.esp + 0xCu;  // 007A4D30 lea eax, [esp+0x0C]
    c.ecx = c.esp;  // 007A4D34 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 007A4D36 mov [esp+0x10], esp
    Push(c, c.eax);  // 007A4D3A push eax
    W32(c.esp + 0x2Cu, 0x4u);  // 007A4D3B mov dword ptr [esp+0x2C], 0x04
    c.esi = c.esi + 0x8E4u;  // 007A4D43 add esi, 0x8E4
    CallAt(c, 0x0011D5E0, 0x007A4D4E);  // 007A4D49 call 0x0011D5E0
    c.ecx = R32(c.esi);  // 007A4D4E mov ecx, [esi]
    Push(c, c.ecx);  // 007A4D50 push ecx
    CallAt(c, R32(0x922C44u), 0x007A4D57);  // 007A4D51 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 007A4D57 add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 007A4D5A lea ecx, [esp+0x08]
    W32(c.esp + 0x24u, c.edi);  // 007A4D5E mov [esp+0x24], edi
    CallAt(c, 0x0011D640, 0x007A4D67);  // 007A4D62 call 0x0011D640
    c.ecx = R32(0x9220D8u);  // 007A4D67 mov ecx, [0x009220D8]
    c.edx = c.esp + 0x8u;  // 007A4D6D lea edx, [esp+0x08]
    Push(c, c.edx);  // 007A4D71 push edx
    c.eax = c.esp + 0x10u;  // 007A4D72 lea eax, [esp+0x10]
    Push(c, c.eax);  // 007A4D76 push eax
    c.ecx = c.ecx + 0x744u;  // 007A4D77 add ecx, 0x744
    W32(c.esp + 0x10u, 0x1C7F258Bu);  // 007A4D7D mov dword ptr [esp+0x10], 0x1C7F258B
    W32(c.esp + 0x14u, 0x8E17D6BDu);  // 007A4D85 mov dword ptr [esp+0x14], 0x8E17D6BD
    CallAt(c, 0x00464380, 0x007A4D92);  // 007A4D8D call 0x00464380
    c.ecx = c.eax;  // 007A4D92 mov ecx, eax
    CallAt(c, 0x004612F0, 0x007A4D99);  // 007A4D94 call 0x004612F0
    c.esi = c.eax;  // 007A4D99 mov esi, eax
    c.eax = R32(c.esi + 0x8u);  // 007A4D9B mov eax, [esi+0x08]
    if (int32_t(c.eax) == 0) {  // 007A4DA0 jnbe 0x007A4DAD
        Push(c, 0x4u);  // 007A4DA2 push 0x04
        Push(c, 0x1u);  // 007A4DA4 push 0x01
        c.ecx = c.esi;  // 007A4DA6 mov ecx, esi
        CallAt(c, 0x0045D480, 0x007A4DAD);  // 007A4DA8 call 0x0045D480
    }
    c.esi = R32(c.esi);  // 007A4DAD mov esi, [esi]
    c.ecx = R32(0x8CC9ACu);  // 007A4DAF mov ecx, [0x008CC9AC]
    W32(c.esi, c.ecx);  // 007A4DB5 mov [esi], ecx
    c.eax = R32(0x9220D8u);  // 007A4DB7 mov eax, [0x009220D8]
    if (c.eax != 0) {  // 007A4DBE jz 0x007A4DC5
        c.esi = c.eax + 0x4u;  // 007A4DC0 lea esi, [eax+0x04]
        goto loc_007A4DC7;  // 007A4DC3 jmp 0x007A4DC7
    }
    c.esi = 0u;  // 007A4DC5 xor esi, esi
loc_007A4DC7:
    c.edx = R32(0x922E84u);  // 007A4DC7 mov edx, [0x00922E84]
    Push(c, c.ecx);  // 007A4DCD push ecx
    c.eax = c.esp;  // 007A4DCE mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 007A4DD0 mov [esp+0x10], esp
    W32(c.eax, c.edx);  // 007A4DD4 mov [eax], edx
    c.eax = R32(0x922EA0u);  // 007A4DD6 mov eax, [0x00922EA0]
    Push(c, c.eax);  // 007A4DDB push eax
    c.eax = 0x3FC28021u;  // 007A4DDC mov eax, 0x3FC28021
    Push(c, c.eax);  // 007A4DE1 push eax
    Push(c, c.ecx);  // 007A4DE2 push ecx
    c.ecx = c.esp;  // 007A4DE3 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 007A4DE5 mov [esp+0x1C], esp
    Push(c, 0x922E90u);  // 007A4DE9 push 0x922E90
    CallAt(c, 0x0011D5E0, 0x007A4DF3);  // 007A4DEE call 0x0011D5E0
    c.eax = 0x1C7F258Bu;  // 007A4DF3 mov eax, 0x1C7F258B
    Push(c, c.eax);  // 007A4DF8 push eax
    Push(c, c.ecx);  // 007A4DF9 push ecx
    c.ecx = R32(0x9220D8u);  // 007A4DFA mov ecx, [0x009220D8]
    c.edx = R32(c.ecx + 0x8E4u);  // 007A4E00 mov edx, [ecx+0x8E4]
    c.eax = c.esp;  // 007A4E06 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 007A4E08 mov [esp+0x24], esp
    Push(c, c.ecx);  // 007A4E0C push ecx
    W32(c.eax, c.edx);  // 007A4E0D mov [eax], edx
    c.ecx = R32(c.esi);  // 007A4E0F mov ecx, [esi]
    c.eax = c.esp;  // 007A4E11 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 007A4E13 mov [esp+0x28], esp
    W32(c.eax, c.ecx);  // 007A4E17 mov [eax], ecx
    CallAt(c, 0x00179650, 0x007A4E1E);  // 007A4E19 call 0x00179650
    c.ecx = R32(c.esp + 0x38u);  // 007A4E1E mov ecx, [esp+0x38]
    c.esp = c.esp + 0x1Cu;  // 007A4E22 add esp, 0x1C
    c.edi = Pop(c);  // 007A4E25 pop edi
    W32(c.fs_base, c.ecx);  // 007A4E26 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 007A4E2D pop esi
    c.esp = c.esp + 0x20u;  // 007A4E2E add esp, 0x20
    return Ret(c);  // 007A4E31 ret
}

// BroLvl_drageeth_QueueNotify_FindZone_dragons_teeth_zone5 (007A4E40): calls the script interface's Scr_QueueNotify, the script interface's GScr_FindZone ("dragons_teeth_zone5"), Scr_WaitOnObject, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, BroLvl_drageeth_GetEntArrayFirst ("final_IGC_trig"), BroScr_TriggerOff, the script interface's GScr_SetCvar ("r_znear"), the script interface's GScr_SetFogDistances, the script interface's GScr_SetFogColor, Scr_GetEntArray ("Event16_drones_start", "event15_drones"), Scr_StartThread_ent_arrent_str_i_f_f_f_f_b_KASSPASS, Scr_WaitTill, BroScr_NotifyEntsByTargetname, Scr_Free (notify hashes 0xFFFFFFFF, 0xCEC43F41, 0x45FD2000, 0x44480000, 0x3F0F9DB2, 0x3F0D9168, 0x3F0872B0); sets to 1 the byte +0x40 of an object it holds (the level object for a notify); threads of BroLvl_dragons_teeth_P47BridgeFlak, BroScr_DronePathsStartAll; in an SEH frame, its script strings released
void BroLvl_drageeth_QueueNotify_FindZone_dragons_teeth_zone5(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 007A4E40 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 007A4E46 push 0xFFFFFFFF
    Push(c, 0x36ADACu);  // 007A4E48 push 0x36ADAC
    Push(c, c.eax);  // 007A4E4D push eax
    c.eax = R32(0x9220D8u);  // 007A4E4E mov eax, [0x009220D8]
    W32(c.fs_base, c.esp);  // 007A4E53 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x30u;  // 007A4E5A sub esp, 0x30
    Push(c, c.ebx);  // 007A4E5D push ebx
    c.ebx = 0u;  // 007A4E5E xor ebx, ebx
    ua = c.eax; ub = c.ebx;
    Push(c, c.esi);  // 007A4E62 push esi
    if (ua != ub) {  // 007A4E63 jz 0x007A4E6A
        c.eax = c.eax + 0x4u;  // 007A4E65 add eax, 0x04
        goto loc_007A4E6C;  // 007A4E68 jmp 0x007A4E6C
    }
    c.eax = 0u;  // 007A4E6A xor eax, eax
loc_007A4E6C:
    c.eax = R32(c.eax);  // 007A4E6C mov eax, [eax]
    Push(c, 0xCEC43F41u);  // 007A4E6E push 0xCEC43F41
    Push(c, c.eax);  // 007A4E73 push eax
    CallAt(c, R32(0x9221A4u), 0x007A4E7A);  // 007A4E74 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 007A4E7A add esp, 0x08
    Push(c, 0x8226CCu);  // 007A4E7D push 0x8226CC
    c.ecx = c.esp + 0x14u;  // 007A4E82 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x007A4E8B);  // 007A4E86 call 0x0011EB50
    c.eax = c.esp + 0x10u;  // 007A4E8B lea eax, [esp+0x10]
    Push(c, c.eax);  // 007A4E8F push eax
    W32(c.esp + 0x44u, c.ebx);  // 007A4E90 mov [esp+0x44], ebx
    CallAt(c, R32(0x922494u), 0x007A4E9A);  // 007A4E94 call [0x00922494]
    c.esp = c.esp + 0x4u;  // 007A4E9A add esp, 0x04
    c.ecx = c.esp + 0x10u;  // 007A4E9D lea ecx, [esp+0x10]
    c.esi = c.eax;  // 007A4EA1 mov esi, eax
    W32(c.esp + 0x40u, 0xFFFFFFFFu);  // 007A4EA3 mov dword ptr [esp+0x40], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x007A4EB0);  // 007A4EAB call 0x0011D640
    Push(c, c.esi);  // 007A4EB0 push esi
    CallAt(c, 0x0011E780, 0x007A4EB6);  // 007A4EB1 call 0x0011E780
    c.eax = R32(0x9220D8u);  // 007A4EB6 mov eax, [0x009220D8]
    c.esp = c.esp + 0x4u;  // 007A4EBB add esp, 0x04
    if (c.eax != c.ebx) {  // 007A4EC0 jz 0x007A4EC7
        c.eax = c.eax + 0x4u;  // 007A4EC2 add eax, 0x04
        goto loc_007A4EC9;  // 007A4EC5 jmp 0x007A4EC9
    }
    c.eax = 0u;  // 007A4EC7 xor eax, eax
loc_007A4EC9:
    c.esi = R32(c.eax);  // 007A4EC9 mov esi, [eax]
    Push(c, 0xCu);  // 007A4ECB push 0x0C
    CallAt(c, R32(0x922928u), 0x007A4ED3);  // 007A4ECD call [0x00922928]
    c.esp = c.esp + 0x4u;  // 007A4ED3 add esp, 0x04
    if (c.eax != c.ebx) {  // 007A4ED8 jz 0x007A4EEC
        W32(c.eax, 0x7F5BA0u);  // 007A4EDA mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x7A3D10u);  // 007A4EE0 mov dword ptr [eax+0x04], 0x7A3D10
        W32(c.eax + 0x8u, c.esi);  // 007A4EE7 mov [eax+0x08], esi
        goto loc_007A4EEE;  // 007A4EEA jmp 0x007A4EEE
    }
    c.eax = 0u;  // 007A4EEC xor eax, eax
loc_007A4EEE:
    Push(c, c.ebx);  // 007A4EEE push ebx
    Push(c, c.eax);  // 007A4EEF push eax
    Push(c, c.esi);  // 007A4EF0 push esi
    Push(c, c.ebx);  // 007A4EF1 push ebx
    Push(c, c.ebx);  // 007A4EF2 push ebx
    Push(c, c.ebx);  // 007A4EF3 push ebx
    CallAt(c, R32(0x92216Cu), 0x007A4EFA);  // 007A4EF4 call [0x0092216C]
    c.esp = c.esp + 0x14u;  // 007A4EFA add esp, 0x14
    c.ecx = c.esp;  // 007A4EFD mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 007A4EFF mov [esp+0x28], esp
    Push(c, 0x8227A4u);  // 007A4F03 push 0x8227A4
    CallAt(c, 0x0011EB50, 0x007A4F0D);  // 007A4F08 call 0x0011EB50
    c.ecx = c.esp + 0x14u;  // 007A4F0D lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 007A4F11 push ecx
    CallAt(c, 0x007942F0, 0x007A4F17);  // 007A4F12 call 0x007942F0
    c.edx = R32(c.esp + 0x18u);  // 007A4F17 mov edx, [esp+0x18]
    c.esp = c.esp + 0x4u;  // 007A4F1B add esp, 0x04
    c.eax = c.esp;  // 007A4F1E mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 007A4F20 mov [esp+0x28], esp
    W32(c.eax, c.edx);  // 007A4F24 mov [eax], edx
    CallAt(c, 0x0019B830, 0x007A4F2B);  // 007A4F26 call 0x0019B830
    Push(c, 0x823280u);  // 007A4F2B push 0x823280
    Push(c, 0x83C35Cu);  // 007A4F30 push 0x83C35C
    CallAt(c, R32(0x9222E4u), 0x007A4F3B);  // 007A4F35 call [0x009222E4]
    Push(c, 0x45FD2000u);  // 007A4F3B push 0x45FD2000
    Push(c, 0x44480000u);  // 007A4F40 push 0x44480000
    CallAt(c, R32(0x922A08u), 0x007A4F4B);  // 007A4F45 call [0x00922A08]
    Push(c, 0x3F0F9DB2u);  // 007A4F4B push 0x3F0F9DB2
    Push(c, 0x3F0D9168u);  // 007A4F50 push 0x3F0D9168
    Push(c, 0x3F0872B0u);  // 007A4F55 push 0x3F0872B0
    CallAt(c, R32(0x922A10u), 0x007A4F60);  // 007A4F5A call [0x00922A10]
    c.esp = c.esp + 0x20u;  // 007A4F60 add esp, 0x20
    W32(c.esp + 0x2Cu, c.ebx);  // 007A4F63 mov [esp+0x2C], ebx
    W32(c.esp + 0x30u, c.ebx);  // 007A4F67 mov [esp+0x30], ebx
    W32(c.esp + 0x34u, c.ebx);  // 007A4F6B mov [esp+0x34], ebx
    Push(c, 0x82334Cu);  // 007A4F6F push 0x82334C
    c.ecx = c.esp + 0x10u;  // 007A4F74 lea ecx, [esp+0x10]
    W32(c.esp + 0x44u, 0x1u);  // 007A4F78 mov dword ptr [esp+0x44], 0x01
    CallAt(c, 0x0011EB50, 0x007A4F85);  // 007A4F80 call 0x0011EB50
    Push(c, 0x822844u);  // 007A4F85 push 0x822844
    c.ecx = c.esp + 0x18u;  // 007A4F8A lea ecx, [esp+0x18]
    W8(c.esp + 0x44u, uint8_t(0x2u));  // 007A4F8E mov byte ptr [esp+0x44], 0x02
    CallAt(c, 0x0011EB50, 0x007A4F98);  // 007A4F93 call 0x0011EB50
    Push(c, c.ebx);  // 007A4F98 push ebx
    c.ecx = c.esp + 0x30u;  // 007A4F99 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 007A4F9D push ecx
    c.eax = 0xD786B4Cu;  // 007A4F9E mov eax, 0xD786B4C
    Push(c, c.eax);  // 007A4FA3 push eax
    c.edx = c.esp + 0x18u;  // 007A4FA4 lea edx, [esp+0x18]
    Push(c, c.edx);  // 007A4FA8 push edx
    W8(c.esp + 0x50u, uint8_t(0x3u));  // 007A4FA9 mov byte ptr [esp+0x50], 0x03
    CallAt(c, 0x0011F5D0, 0x007A4FB3);  // 007A4FAE call 0x0011F5D0
    c.eax = R32(0x9220D8u);  // 007A4FB3 mov eax, [0x009220D8]
    c.esp = c.esp + 0x10u;  // 007A4FB8 add esp, 0x10
    if (c.eax != c.ebx) {  // 007A4FBD jz 0x007A4FC4
        c.ecx = c.eax + 0x4u;  // 007A4FBF lea ecx, [eax+0x04]
        goto loc_007A4FC6;  // 007A4FC2 jmp 0x007A4FC6
    }
    c.ecx = 0u;  // 007A4FC4 xor ecx, ecx
loc_007A4FC6:
    LoadSS(c, 0, R32(0x83EE48u));  // 007A4FC6 movss xmm0, dword ptr [0x0083EE48]
    c.eax = c.esp + 0xBu;  // 007A4FCE lea eax, [esp+0x0B]
    Push(c, c.eax);  // 007A4FD2 push eax
    c.edx = c.esp + 0x14u;  // 007A4FD3 lea edx, [esp+0x14]
    Push(c, c.edx);  // 007A4FD7 push edx
    c.eax = c.esp + 0x20u;  // 007A4FD8 lea eax, [esp+0x20]
    Push(c, c.eax);  // 007A4FDC push eax
    c.edx = c.esp + 0x28u;  // 007A4FDD lea edx, [esp+0x28]
    Push(c, c.edx);  // 007A4FE1 push edx
    c.eax = c.esp + 0x30u;  // 007A4FE2 lea eax, [esp+0x30]
    Push(c, c.eax);  // 007A4FE6 push eax
    c.edx = c.esp + 0x38u;  // 007A4FE7 lea edx, [esp+0x38]
    Push(c, c.edx);  // 007A4FEB push edx
    c.eax = c.esp + 0x2Cu;  // 007A4FEC lea eax, [esp+0x2C]
    Push(c, c.eax);  // 007A4FF0 push eax
    c.edx = c.esp + 0x48u;  // 007A4FF1 lea edx, [esp+0x48]
    Push(c, c.edx);  // 007A4FF5 push edx
    Push(c, c.ecx);  // 007A4FF6 push ecx
    c.ecx = R32(c.ecx);  // 007A4FF7 mov ecx, [ecx]
    c.eax = c.esp;  // 007A4FF9 mov eax, esp
    W32(c.esp + 0x4Cu, c.esp);  // 007A4FFB mov [esp+0x4C], esp
    Push(c, 0x171F80u);  // 007A4FFF push 0x171F80
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 007A5004 movss [esp+0x38], xmm0
    LoadSS(c, 0, R32(0x83EC84u));  // 007A500A movss xmm0, dword ptr [0x0083EC84]
    Push(c, c.ebx);  // 007A5012 push ebx
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 007A5013 movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x83EF10u));  // 007A5019 movss xmm0, dword ptr [0x0083EF10]
    Push(c, c.ebx);  // 007A5021 push ebx
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 007A5022 movss [esp+0x4C], xmm0
    LoadSS(c, 0, R32(0x83ECE8u));  // 007A5028 movss xmm0, dword ptr [0x0083ECE8]
    Push(c, c.ebx);  // 007A5030 push ebx
    Push(c, c.ebx);  // 007A5031 push ebx
    W8(c.esp + 0x43u, uint8_t((c.ebx & 0xFF)));  // 007A5032 mov byte ptr [esp+0x43], bl
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 007A5036 movss [esp+0x58], xmm0
    W32(c.esp + 0x5Cu, c.ebx);  // 007A503C mov [esp+0x5C], ebx
    W32(c.eax, c.ecx);  // 007A5040 mov [eax], ecx
    CallAt(c, 0x0052DCA0, 0x007A5047);  // 007A5042 call 0x0052DCA0
    c.eax = R32(0x9220D8u);  // 007A5047 mov eax, [0x009220D8]
    c.esp = c.esp + 0x38u;  // 007A504C add esp, 0x38
    if (c.eax != c.ebx) {  // 007A5051 jz 0x007A5058
        c.ecx = c.eax + 0x4u;  // 007A5053 lea ecx, [eax+0x04]
        goto loc_007A505A;  // 007A5056 jmp 0x007A505A
    }
    c.ecx = 0u;  // 007A5058 xor ecx, ecx
loc_007A505A:
    c.edx = R32(c.ecx);  // 007A505A mov edx, [ecx]
    c.eax = 0x56C97D3Bu;  // 007A505C mov eax, 0x56C97D3B
    Push(c, c.eax);  // 007A5061 push eax
    Push(c, c.ecx);  // 007A5062 push ecx
    c.eax = c.esp;  // 007A5063 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 007A5065 mov [esp+0x30], esp
    W32(c.eax, c.edx);  // 007A5069 mov [eax], edx
    CallAt(c, 0x0011E570, 0x007A5070);  // 007A506B call 0x0011E570
    c.eax = R32(0x9220D8u);  // 007A5070 mov eax, [0x009220D8]
    c.esp = c.esp + 0x8u;  // 007A5075 add esp, 0x08
    if (c.eax != c.ebx) {  // 007A507A jz 0x007A5081
        c.esi = c.eax + 0x4u;  // 007A507C lea esi, [eax+0x04]
        goto loc_007A5083;  // 007A507F jmp 0x007A5083
    }
    c.esi = 0u;  // 007A5081 xor esi, esi
loc_007A5083:
    Push(c, c.ecx);  // 007A5083 push ecx
    c.eax = c.esp + 0x10u;  // 007A5084 lea eax, [esp+0x10]
    c.ecx = c.esp;  // 007A5088 mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 007A508A mov [esp+0x2C], esp
    Push(c, c.eax);  // 007A508E push eax
    CallAt(c, 0x0011D5E0, 0x007A5094);  // 007A508F call 0x0011D5E0
    Push(c, c.ecx);  // 007A5094 push ecx
    c.ecx = R32(c.esi);  // 007A5095 mov ecx, [esi]
    c.eax = c.esp;  // 007A5097 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 007A5099 mov [esp+0x30], esp
    W32(c.eax, c.ecx);  // 007A509D mov [eax], ecx
    CallAt(c, 0x00135ED0, 0x007A50A4);  // 007A509F call 0x00135ED0
    c.esp = c.esp + 0x8u;  // 007A50A4 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 007A50A7 lea ecx, [esp+0x14]
    W8(c.esp + 0x40u, uint8_t(0x2u));  // 007A50AB mov byte ptr [esp+0x40], 0x02
    CallAt(c, 0x0011D640, 0x007A50B5);  // 007A50B0 call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 007A50B5 lea ecx, [esp+0x0C]
    W8(c.esp + 0x40u, uint8_t(0x1u));  // 007A50B9 mov byte ptr [esp+0x40], 0x01
    CallAt(c, 0x0011D640, 0x007A50C3);  // 007A50BE call 0x0011D640
    c.eax = R32(c.esp + 0x2Cu);  // 007A50C3 mov eax, [esp+0x2C]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x40u, 0xFFFFFFFFu);  // 007A50C9 mov dword ptr [esp+0x40], 0xFFFFFFFF
    if (ua != ub) {  // 007A50D1 jz 0x007A50DC
        Push(c, c.eax);  // 007A50D3 push eax
        CallAt(c, 0x002F5E10, 0x007A50D9);  // 007A50D4 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 007A50D9 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x38u);  // 007A50DC mov ecx, [esp+0x38]
    c.esi = Pop(c);  // 007A50E0 pop esi
    W32(c.fs_base, c.ecx);  // 007A50E1 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 007A50E8 pop ebx
    c.esp = c.esp + 0x3Cu;  // 007A50E9 add esp, 0x3C
    return Ret(c);  // 007A50EC ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00790200) { decomp::BroLvl_dragons_teeth_UsPlaneFlyover(ctx); }
DECOMP_FUNC(0079FAE0) { decomp::BroLvl_drageeth_StartThreadFunctor1_ScrIface_Jump9E8_79FAE0(ctx); }
DECOMP_FUNC(007A4AB0) { decomp::BroLvl_dragons_teeth_DeadBloomfield(ctx); }
DECOMP_FUNC(007A4E40) { decomp::BroLvl_drageeth_QueueNotify_FindZone_dragons_teeth_zone5(ctx); }
