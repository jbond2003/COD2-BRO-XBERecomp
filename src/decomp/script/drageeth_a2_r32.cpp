// script / DRAGEETH mission section, agent 2 round 32: drageeth level script functions that do not reach a script wait
// and have no twin decompiled before (one per shape: the lead generates the identical copies in other sections),
// drafted by tools/decomp/draft.py and reviewed line by line against the game's listing (each line keeps the
// instruction it comes from): the same registers, pushes, SEH frames and return addresses as the game. The script
// interface's slots (0x922xxx) are named by the engine function the running game holds in each.
#include "decomp/fpu.h"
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

// BroLvl_drageeth_Start_teeth_Event18V2Bombs (007992F0): calls the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, BroLvl_drageeth_GetEntArrayFirst ("V2_Rocket1"), the script interface's ScrEnt_SetAnimname ("v2atower"), BroLvl_drageeth_GetEntArrayFirst ("V2_Rocket2"), the script interface's ScrEnt_SetAnimname ("v2btower"), BroLvl_drageeth_GetEntArrayFirst ("V2_launchpad1"), the script interface's ScrEnt_SetAnimname ("v2alpad"), BroLvl_drageeth_GetEntArrayFirst ("V2_launchpad2"), the script interface's ScrEnt_SetAnimname ("v2blpad"), BroLvl_drageeth_GetEntArrayFirst ("V2_trailer1"), the script interface's ScrEnt_SetAnimname ("v2a"), BroLvl_drageeth_GetEntArrayFirst ("V2_trailer2"), the script interface's ScrEnt_SetAnimname ("v2b"), BroLvl_drageeth_GetEntArrayFirst ("kubel1"), the script interface's ScrEnt_SetAnimname ("kubel1"), BroLvl_drageeth_GetEntArrayFirst ("kubel2"), the script interface's ScrEnt_SetAnimname ("kubel2"), BroLvl_drageeth_GetEntArrayFirst ("V2_FuelTruck"), the script interface's ScrEnt_SetAnimname ("tanker"), BroLvl_drageeth_GetEntArrayFirst ("ICG_panzer1"), the script interface's ScrEnt_SetAnimname ("tank1"), BroLvl_drageeth_GetEntArrayFirst ("ICG_panzer2"), the script interface's ScrEnt_SetAnimname ("tank2"), BroLvl_drageeth_GetEntArrayFirst ("detonator"), the script interface's ScrEnt_SetAnimname ("detonator"), BroLvl_drageeth_GetEntArrayFirst ("sherman1"), the script interface's ScrEnt_SetAnimname ("ustank1"), BroLvl_drageeth_GetEntArrayFirst ("sherman2"), the script interface's ScrEnt_SetAnimname ("ustank2"), BroLvl_drageeth_GetEntArrayFirst ("sherman3"), the script interface's ScrEnt_SetAnimname ("ustank3"), BroLvl_drageeth_GetEntArrayFirst ("sherman4"), the script interface's ScrEnt_SetAnimname ("ustank4"), BroLvl_drageeth_GetEntArrayFirst ("p47_igc1"), the script interface's ScrEnt_SetAnimname ("usplane1"), BroLvl_drageeth_GetEntArrayFirst ("p47_igc2"), the script interface's ScrEnt_SetAnimname ("usplane2"), BroLvl_drageeth_GetEntArrayFirst ("p47_igc3"), the script interface's ScrEnt_SetAnimname ("usplane3"), the script interface's GScr_SetEntFlag400 (10 times); threads of BroLvl_dragons_teeth_Event18V2Bombs; in an SEH frame, its script strings released
void BroLvl_drageeth_Start_teeth_Event18V2Bombs(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 007992F0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 007992F6 push 0xFFFFFFFF
    Push(c, 0x36A74Bu);  // 007992F8 push 0x36A74B
    Push(c, c.eax);  // 007992FD push eax
    c.eax = R32(0x9220D8u);  // 007992FE mov eax, [0x009220D8]
    W32(c.fs_base, c.esp);  // 00799303 mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 0079930A sub esp, 0x0C
    ua = c.eax;
    Push(c, c.esi);  // 0079930F push esi
    Push(c, c.edi);  // 00799310 push edi
    if (ua != 0) {  // 00799311 jz 0x00799318
        c.eax = c.eax + 0x4u;  // 00799313 add eax, 0x04
        goto loc_0079931A;  // 00799316 jmp 0x0079931A
    }
    c.eax = 0u;  // 00799318 xor eax, eax
loc_0079931A:
    c.esi = R32(c.eax);  // 0079931A mov esi, [eax]
    Push(c, 0xCu);  // 0079931C push 0x0C
    CallAt(c, R32(0x922928u), 0x00799324);  // 0079931E call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00799324 add esp, 0x04
    if (c.eax != 0) {  // 00799329 jz 0x0079933D
        W32(c.eax, 0x7F5BA0u);  // 0079932B mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x7970D0u);  // 00799331 mov dword ptr [eax+0x04], 0x7970D0
        W32(c.eax + 0x8u, c.esi);  // 00799338 mov [eax+0x08], esi
        goto loc_0079933F;  // 0079933B jmp 0x0079933F
    }
    c.eax = 0u;  // 0079933D xor eax, eax
loc_0079933F:
    Push(c, 0x0u);  // 0079933F push 0x00
    Push(c, c.eax);  // 00799341 push eax
    Push(c, c.esi);  // 00799342 push esi
    Push(c, 0x0u);  // 00799343 push 0x00
    Push(c, 0x0u);  // 00799345 push 0x00
    Push(c, 0x0u);  // 00799347 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0079934F);  // 00799349 call [0x0092216C]
    c.esp = c.esp + 0x14u;  // 0079934F add esp, 0x14
    c.ecx = c.esp;  // 00799352 mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 00799354 mov [esp+0x0C], esp
    Push(c, 0x8225BCu);  // 00799358 push 0x8225BC
    CallAt(c, 0x0011EB50, 0x00799362);  // 0079935D call 0x0011EB50
    c.eax = c.esp + 0xCu;  // 00799362 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 00799366 push eax
    CallAt(c, 0x007942F0, 0x0079936C);  // 00799367 call 0x007942F0
    c.ecx = R32(c.eax);  // 0079936C mov ecx, [eax]
    c.edx = R32(0x9220D8u);  // 0079936E mov edx, [0x009220D8]
    c.esp = c.esp + 0x8u;  // 00799374 add esp, 0x08
    W32(c.edx + 0x93Cu, c.ecx);  // 00799377 mov [edx+0x93C], ecx
    Push(c, 0x822A24u);  // 0079937D push 0x822A24
    c.ecx = c.esp + 0xCu;  // 00799382 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0079938B);  // 00799386 call 0x0011EB50
    c.esi = R32(0x9220D8u);  // 0079938B mov esi, [0x009220D8]
    Push(c, c.ecx);  // 00799391 push ecx
    c.eax = c.esp + 0xCu;  // 00799392 lea eax, [esp+0x0C]
    c.ecx = c.esp;  // 00799396 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 00799398 mov [esp+0x14], esp
    Push(c, c.eax);  // 0079939C push eax
    W32(c.esp + 0x24u, 0x0u);  // 0079939D mov dword ptr [esp+0x24], 0x00
    c.esi = c.esi + 0x93Cu;  // 007993A5 add esi, 0x93C
    CallAt(c, 0x0011D5E0, 0x007993B0);  // 007993AB call 0x0011D5E0
    c.ecx = R32(c.esi);  // 007993B0 mov ecx, [esi]
    Push(c, c.ecx);  // 007993B2 push ecx
    CallAt(c, R32(0x922C44u), 0x007993B9);  // 007993B3 call [0x00922C44]
    c.esi = c.esi | 0xFFFFFFFFu;  // 007993B9 or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x8u;  // 007993BC add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 007993BF lea ecx, [esp+0x08]
    W32(c.esp + 0x1Cu, c.esi);  // 007993C3 mov [esp+0x1C], esi
    CallAt(c, 0x0011D640, 0x007993CC);  // 007993C7 call 0x0011D640
    Push(c, c.ecx);  // 007993CC push ecx
    c.ecx = c.esp;  // 007993CD mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 007993CF mov [esp+0x14], esp
    Push(c, 0x822A18u);  // 007993D3 push 0x822A18
    CallAt(c, 0x0011EB50, 0x007993DD);  // 007993D8 call 0x0011EB50
    c.edx = c.esp + 0x14u;  // 007993DD lea edx, [esp+0x14]
    Push(c, c.edx);  // 007993E1 push edx
    CallAt(c, 0x007942F0, 0x007993E7);  // 007993E2 call 0x007942F0
    c.ecx = R32(0x9220D8u);  // 007993E7 mov ecx, [0x009220D8]
    c.eax = R32(c.eax);  // 007993ED mov eax, [eax]
    c.esp = c.esp + 0x8u;  // 007993EF add esp, 0x08
    W32(c.ecx + 0x88Cu, c.eax);  // 007993F2 mov [ecx+0x88C], eax
    Push(c, 0x822A0Cu);  // 007993F8 push 0x822A0C
    c.ecx = c.esp + 0xCu;  // 007993FD lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00799406);  // 00799401 call 0x0011EB50
    c.edi = R32(0x9220D8u);  // 00799406 mov edi, [0x009220D8]
    Push(c, c.ecx);  // 0079940C push ecx
    c.edx = c.esp + 0xCu;  // 0079940D lea edx, [esp+0x0C]
    c.ecx = c.esp;  // 00799411 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 00799413 mov [esp+0x14], esp
    Push(c, c.edx);  // 00799417 push edx
    W32(c.esp + 0x24u, 0x1u);  // 00799418 mov dword ptr [esp+0x24], 0x01
    c.edi = c.edi + 0x88Cu;  // 00799420 add edi, 0x88C
    CallAt(c, 0x0011D5E0, 0x0079942B);  // 00799426 call 0x0011D5E0
    c.eax = R32(c.edi);  // 0079942B mov eax, [edi]
    Push(c, c.eax);  // 0079942D push eax
    CallAt(c, R32(0x922C44u), 0x00799434);  // 0079942E call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 00799434 add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 00799437 lea ecx, [esp+0x08]
    W32(c.esp + 0x1Cu, c.esi);  // 0079943B mov [esp+0x1C], esi
    CallAt(c, 0x0011D640, 0x00799444);  // 0079943F call 0x0011D640
    Push(c, c.ecx);  // 00799444 push ecx
    c.ecx = c.esp;  // 00799445 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 00799447 mov [esp+0x14], esp
    Push(c, 0x8229FCu);  // 0079944B push 0x8229FC
    CallAt(c, 0x0011EB50, 0x00799455);  // 00799450 call 0x0011EB50
    c.ecx = c.esp + 0x14u;  // 00799455 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00799459 push ecx
    CallAt(c, 0x007942F0, 0x0079945F);  // 0079945A call 0x007942F0
    c.esp = c.esp + 0x8u;  // 0079945F add esp, 0x08
    c.edx = R32(c.eax);  // 00799462 mov edx, [eax]
    c.eax = R32(0x9220D8u);  // 00799464 mov eax, [0x009220D8]
    Push(c, 0x8229F4u);  // 00799469 push 0x8229F4
    c.ecx = c.esp + 0xCu;  // 0079946E lea ecx, [esp+0x0C]
    W32(c.eax + 0x90Cu, c.edx);  // 00799472 mov [eax+0x90C], edx
    CallAt(c, 0x0011EB50, 0x0079947D);  // 00799478 call 0x0011EB50
    c.edi = R32(0x9220D8u);  // 0079947D mov edi, [0x009220D8]
    Push(c, c.ecx);  // 00799483 push ecx
    c.edx = c.esp + 0xCu;  // 00799484 lea edx, [esp+0x0C]
    c.ecx = c.esp;  // 00799488 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 0079948A mov [esp+0x14], esp
    Push(c, c.edx);  // 0079948E push edx
    W32(c.esp + 0x24u, 0x2u);  // 0079948F mov dword ptr [esp+0x24], 0x02
    c.edi = c.edi + 0x90Cu;  // 00799497 add edi, 0x90C
    CallAt(c, 0x0011D5E0, 0x007994A2);  // 0079949D call 0x0011D5E0
    c.eax = R32(c.edi);  // 007994A2 mov eax, [edi]
    Push(c, c.eax);  // 007994A4 push eax
    CallAt(c, R32(0x922C44u), 0x007994AB);  // 007994A5 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 007994AB add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 007994AE lea ecx, [esp+0x08]
    W32(c.esp + 0x1Cu, c.esi);  // 007994B2 mov [esp+0x1C], esi
    CallAt(c, 0x0011D640, 0x007994BB);  // 007994B6 call 0x0011D640
    Push(c, c.ecx);  // 007994BB push ecx
    c.ecx = c.esp;  // 007994BC mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 007994BE mov [esp+0x14], esp
    Push(c, 0x8229E4u);  // 007994C2 push 0x8229E4
    CallAt(c, 0x0011EB50, 0x007994CC);  // 007994C7 call 0x0011EB50
    c.ecx = c.esp + 0x14u;  // 007994CC lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 007994D0 push ecx
    CallAt(c, 0x007942F0, 0x007994D6);  // 007994D1 call 0x007942F0
    c.edx = R32(c.eax);  // 007994D6 mov edx, [eax]
    c.eax = R32(0x9220D8u);  // 007994D8 mov eax, [0x009220D8]
    c.esp = c.esp + 0x8u;  // 007994DD add esp, 0x08
    Push(c, 0x8229DCu);  // 007994E0 push 0x8229DC
    c.ecx = c.esp + 0xCu;  // 007994E5 lea ecx, [esp+0x0C]
    W32(c.eax + 0x870u, c.edx);  // 007994E9 mov [eax+0x870], edx
    CallAt(c, 0x0011EB50, 0x007994F4);  // 007994EF call 0x0011EB50
    c.edi = R32(0x9220D8u);  // 007994F4 mov edi, [0x009220D8]
    Push(c, c.ecx);  // 007994FA push ecx
    c.edx = c.esp + 0xCu;  // 007994FB lea edx, [esp+0x0C]
    c.ecx = c.esp;  // 007994FF mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 00799501 mov [esp+0x14], esp
    Push(c, c.edx);  // 00799505 push edx
    W32(c.esp + 0x24u, 0x3u);  // 00799506 mov dword ptr [esp+0x24], 0x03
    c.edi = c.edi + 0x870u;  // 0079950E add edi, 0x870
    CallAt(c, 0x0011D5E0, 0x00799519);  // 00799514 call 0x0011D5E0
    c.eax = R32(c.edi);  // 00799519 mov eax, [edi]
    Push(c, c.eax);  // 0079951B push eax
    CallAt(c, R32(0x922C44u), 0x00799522);  // 0079951C call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 00799522 add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 00799525 lea ecx, [esp+0x08]
    W32(c.esp + 0x1Cu, c.esi);  // 00799529 mov [esp+0x1C], esi
    CallAt(c, 0x0011D640, 0x00799532);  // 0079952D call 0x0011D640
    Push(c, c.ecx);  // 00799532 push ecx
    c.ecx = c.esp;  // 00799533 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 00799535 mov [esp+0x14], esp
    Push(c, 0x8229D0u);  // 00799539 push 0x8229D0
    CallAt(c, 0x0011EB50, 0x00799543);  // 0079953E call 0x0011EB50
    c.ecx = c.esp + 0x14u;  // 00799543 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00799547 push ecx
    CallAt(c, 0x007942F0, 0x0079954D);  // 00799548 call 0x007942F0
    c.edx = R32(c.eax);  // 0079954D mov edx, [eax]
    c.eax = R32(0x9220D8u);  // 0079954F mov eax, [0x009220D8]
    c.esp = c.esp + 0x8u;  // 00799554 add esp, 0x08
    Push(c, 0x8229CCu);  // 00799557 push 0x8229CC
    c.ecx = c.esp + 0xCu;  // 0079955C lea ecx, [esp+0x0C]
    W32(c.eax + 0x85Cu, c.edx);  // 00799560 mov [eax+0x85C], edx
    CallAt(c, 0x0011EB50, 0x0079956B);  // 00799566 call 0x0011EB50
    c.edi = R32(0x9220D8u);  // 0079956B mov edi, [0x009220D8]
    Push(c, c.ecx);  // 00799571 push ecx
    c.edx = c.esp + 0xCu;  // 00799572 lea edx, [esp+0x0C]
    c.ecx = c.esp;  // 00799576 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 00799578 mov [esp+0x14], esp
    Push(c, c.edx);  // 0079957C push edx
    W32(c.esp + 0x24u, 0x4u);  // 0079957D mov dword ptr [esp+0x24], 0x04
    c.edi = c.edi + 0x85Cu;  // 00799585 add edi, 0x85C
    CallAt(c, 0x0011D5E0, 0x00799590);  // 0079958B call 0x0011D5E0
    c.eax = R32(c.edi);  // 00799590 mov eax, [edi]
    Push(c, c.eax);  // 00799592 push eax
    CallAt(c, R32(0x922C44u), 0x00799599);  // 00799593 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 00799599 add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 0079959C lea ecx, [esp+0x08]
    W32(c.esp + 0x1Cu, c.esi);  // 007995A0 mov [esp+0x1C], esi
    CallAt(c, 0x0011D640, 0x007995A9);  // 007995A4 call 0x0011D640
    Push(c, c.ecx);  // 007995A9 push ecx
    c.ecx = c.esp;  // 007995AA mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 007995AC mov [esp+0x14], esp
    Push(c, 0x8229C0u);  // 007995B0 push 0x8229C0
    CallAt(c, 0x0011EB50, 0x007995BA);  // 007995B5 call 0x0011EB50
    c.ecx = c.esp + 0x14u;  // 007995BA lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 007995BE push ecx
    CallAt(c, 0x007942F0, 0x007995C4);  // 007995BF call 0x007942F0
    c.edx = R32(c.eax);  // 007995C4 mov edx, [eax]
    c.eax = R32(0x9220D8u);  // 007995C6 mov eax, [0x009220D8]
    c.esp = c.esp + 0x8u;  // 007995CB add esp, 0x08
    Push(c, 0x8229BCu);  // 007995CE push 0x8229BC
    c.ecx = c.esp + 0xCu;  // 007995D3 lea ecx, [esp+0x0C]
    W32(c.eax + 0x8ECu, c.edx);  // 007995D7 mov [eax+0x8EC], edx
    CallAt(c, 0x0011EB50, 0x007995E2);  // 007995DD call 0x0011EB50
    c.edi = R32(0x9220D8u);  // 007995E2 mov edi, [0x009220D8]
    Push(c, c.ecx);  // 007995E8 push ecx
    c.edx = c.esp + 0xCu;  // 007995E9 lea edx, [esp+0x0C]
    c.ecx = c.esp;  // 007995ED mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 007995EF mov [esp+0x14], esp
    Push(c, c.edx);  // 007995F3 push edx
    W32(c.esp + 0x24u, 0x5u);  // 007995F4 mov dword ptr [esp+0x24], 0x05
    c.edi = c.edi + 0x8ECu;  // 007995FC add edi, 0x8EC
    CallAt(c, 0x0011D5E0, 0x00799607);  // 00799602 call 0x0011D5E0
    c.eax = R32(c.edi);  // 00799607 mov eax, [edi]
    Push(c, c.eax);  // 00799609 push eax
    CallAt(c, R32(0x922C44u), 0x00799610);  // 0079960A call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 00799610 add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 00799613 lea ecx, [esp+0x08]
    W32(c.esp + 0x1Cu, c.esi);  // 00799617 mov [esp+0x1C], esi
    CallAt(c, 0x0011D640, 0x00799620);  // 0079961B call 0x0011D640
    Push(c, c.ecx);  // 00799620 push ecx
    c.ecx = c.esp;  // 00799621 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 00799623 mov [esp+0x14], esp
    Push(c, 0x81026Cu);  // 00799627 push 0x81026C
    CallAt(c, 0x0011EB50, 0x00799631);  // 0079962C call 0x0011EB50
    c.ecx = c.esp + 0x14u;  // 00799631 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00799635 push ecx
    CallAt(c, 0x007942F0, 0x0079963B);  // 00799636 call 0x007942F0
    c.edx = R32(c.eax);  // 0079963B mov edx, [eax]
    c.eax = R32(0x9220D8u);  // 0079963D mov eax, [0x009220D8]
    c.esp = c.esp + 0x8u;  // 00799642 add esp, 0x08
    Push(c, 0x81026Cu);  // 00799645 push 0x81026C
    c.ecx = c.esp + 0xCu;  // 0079964A lea ecx, [esp+0x0C]
    W32(c.eax + 0x888u, c.edx);  // 0079964E mov [eax+0x888], edx
    CallAt(c, 0x0011EB50, 0x00799659);  // 00799654 call 0x0011EB50
    c.edi = R32(0x9220D8u);  // 00799659 mov edi, [0x009220D8]
    Push(c, c.ecx);  // 0079965F push ecx
    c.edx = c.esp + 0xCu;  // 00799660 lea edx, [esp+0x0C]
    c.ecx = c.esp;  // 00799664 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 00799666 mov [esp+0x14], esp
    Push(c, c.edx);  // 0079966A push edx
    W32(c.esp + 0x24u, 0x6u);  // 0079966B mov dword ptr [esp+0x24], 0x06
    c.edi = c.edi + 0x888u;  // 00799673 add edi, 0x888
    CallAt(c, 0x0011D5E0, 0x0079967E);  // 00799679 call 0x0011D5E0
    c.eax = R32(c.edi);  // 0079967E mov eax, [edi]
    Push(c, c.eax);  // 00799680 push eax
    CallAt(c, R32(0x922C44u), 0x00799687);  // 00799681 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 00799687 add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 0079968A lea ecx, [esp+0x08]
    W32(c.esp + 0x1Cu, c.esi);  // 0079968E mov [esp+0x1C], esi
    CallAt(c, 0x0011D640, 0x00799697);  // 00799692 call 0x0011D640
    Push(c, c.ecx);  // 00799697 push ecx
    c.ecx = c.esp;  // 00799698 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 0079969A mov [esp+0x14], esp
    Push(c, 0x810264u);  // 0079969E push 0x810264
    CallAt(c, 0x0011EB50, 0x007996A8);  // 007996A3 call 0x0011EB50
    c.ecx = c.esp + 0x14u;  // 007996A8 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 007996AC push ecx
    CallAt(c, 0x007942F0, 0x007996B2);  // 007996AD call 0x007942F0
    c.edx = R32(c.eax);  // 007996B2 mov edx, [eax]
    c.eax = R32(0x9220D8u);  // 007996B4 mov eax, [0x009220D8]
    c.esp = c.esp + 0x8u;  // 007996B9 add esp, 0x08
    Push(c, 0x810264u);  // 007996BC push 0x810264
    c.ecx = c.esp + 0xCu;  // 007996C1 lea ecx, [esp+0x0C]
    W32(c.eax + 0x91Cu, c.edx);  // 007996C5 mov [eax+0x91C], edx
    CallAt(c, 0x0011EB50, 0x007996D0);  // 007996CB call 0x0011EB50
    c.edi = R32(0x9220D8u);  // 007996D0 mov edi, [0x009220D8]
    Push(c, c.ecx);  // 007996D6 push ecx
    c.edx = c.esp + 0xCu;  // 007996D7 lea edx, [esp+0x0C]
    c.ecx = c.esp;  // 007996DB mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 007996DD mov [esp+0x14], esp
    Push(c, c.edx);  // 007996E1 push edx
    W32(c.esp + 0x24u, 0x7u);  // 007996E2 mov dword ptr [esp+0x24], 0x07
    c.edi = c.edi + 0x91Cu;  // 007996EA add edi, 0x91C
    CallAt(c, 0x0011D5E0, 0x007996F5);  // 007996F0 call 0x0011D5E0
    c.eax = R32(c.edi);  // 007996F5 mov eax, [edi]
    Push(c, c.eax);  // 007996F7 push eax
    CallAt(c, R32(0x922C44u), 0x007996FE);  // 007996F8 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 007996FE add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 00799701 lea ecx, [esp+0x08]
    W32(c.esp + 0x1Cu, c.esi);  // 00799705 mov [esp+0x1C], esi
    CallAt(c, 0x0011D640, 0x0079970E);  // 00799709 call 0x0011D640
    Push(c, c.ecx);  // 0079970E push ecx
    c.ecx = c.esp;  // 0079970F mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 00799711 mov [esp+0x14], esp
    Push(c, 0x8229ACu);  // 00799715 push 0x8229AC
    CallAt(c, 0x0011EB50, 0x0079971F);  // 0079971A call 0x0011EB50
    c.ecx = c.esp + 0x14u;  // 0079971F lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00799723 push ecx
    CallAt(c, 0x007942F0, 0x00799729);  // 00799724 call 0x007942F0
    c.edx = R32(c.eax);  // 00799729 mov edx, [eax]
    c.eax = R32(0x9220D8u);  // 0079972B mov eax, [0x009220D8]
    c.esp = c.esp + 0x8u;  // 00799730 add esp, 0x08
    Push(c, 0x82D97Cu);  // 00799733 push 0x82D97C
    c.ecx = c.esp + 0xCu;  // 00799738 lea ecx, [esp+0x0C]
    W32(c.eax + 0x848u, c.edx);  // 0079973C mov [eax+0x848], edx
    CallAt(c, 0x0011EB50, 0x00799747);  // 00799742 call 0x0011EB50
    c.edi = R32(0x9220D8u);  // 00799747 mov edi, [0x009220D8]
    Push(c, c.ecx);  // 0079974D push ecx
    c.edx = c.esp + 0xCu;  // 0079974E lea edx, [esp+0x0C]
    c.ecx = c.esp;  // 00799752 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 00799754 mov [esp+0x14], esp
    Push(c, c.edx);  // 00799758 push edx
    W32(c.esp + 0x24u, 0x8u);  // 00799759 mov dword ptr [esp+0x24], 0x08
    c.edi = c.edi + 0x848u;  // 00799761 add edi, 0x848
    CallAt(c, 0x0011D5E0, 0x0079976C);  // 00799767 call 0x0011D5E0
    c.eax = R32(c.edi);  // 0079976C mov eax, [edi]
    Push(c, c.eax);  // 0079976E push eax
    CallAt(c, R32(0x922C44u), 0x00799775);  // 0079976F call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 00799775 add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 00799778 lea ecx, [esp+0x08]
    W32(c.esp + 0x1Cu, c.esi);  // 0079977C mov [esp+0x1C], esi
    CallAt(c, 0x0011D640, 0x00799785);  // 00799780 call 0x0011D640
    Push(c, c.ecx);  // 00799785 push ecx
    c.ecx = c.esp;  // 00799786 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 00799788 mov [esp+0x14], esp
    Push(c, 0x8229A0u);  // 0079978C push 0x8229A0
    CallAt(c, 0x0011EB50, 0x00799796);  // 00799791 call 0x0011EB50
    c.ecx = c.esp + 0x14u;  // 00799796 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0079979A push ecx
    CallAt(c, 0x007942F0, 0x007997A0);  // 0079979B call 0x007942F0
    c.edx = R32(c.eax);  // 007997A0 mov edx, [eax]
    c.eax = R32(0x9220D8u);  // 007997A2 mov eax, [0x009220D8]
    c.esp = c.esp + 0x8u;  // 007997A7 add esp, 0x08
    Push(c, 0x822998u);  // 007997AA push 0x822998
    c.ecx = c.esp + 0xCu;  // 007997AF lea ecx, [esp+0x0C]
    W32(c.eax + 0x8A4u, c.edx);  // 007997B3 mov [eax+0x8A4], edx
    CallAt(c, 0x0011EB50, 0x007997BE);  // 007997B9 call 0x0011EB50
    c.edi = R32(0x9220D8u);  // 007997BE mov edi, [0x009220D8]
    Push(c, c.ecx);  // 007997C4 push ecx
    c.edx = c.esp + 0xCu;  // 007997C5 lea edx, [esp+0x0C]
    c.ecx = c.esp;  // 007997C9 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 007997CB mov [esp+0x14], esp
    Push(c, c.edx);  // 007997CF push edx
    W32(c.esp + 0x24u, 0x9u);  // 007997D0 mov dword ptr [esp+0x24], 0x09
    c.edi = c.edi + 0x8A4u;  // 007997D8 add edi, 0x8A4
    CallAt(c, 0x0011D5E0, 0x007997E3);  // 007997DE call 0x0011D5E0
    c.eax = R32(c.edi);  // 007997E3 mov eax, [edi]
    Push(c, c.eax);  // 007997E5 push eax
    CallAt(c, R32(0x922C44u), 0x007997EC);  // 007997E6 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 007997EC add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 007997EF lea ecx, [esp+0x08]
    W32(c.esp + 0x1Cu, c.esi);  // 007997F3 mov [esp+0x1C], esi
    CallAt(c, 0x0011D640, 0x007997FC);  // 007997F7 call 0x0011D640
    Push(c, c.ecx);  // 007997FC push ecx
    c.ecx = c.esp;  // 007997FD mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 007997FF mov [esp+0x14], esp
    Push(c, 0x82298Cu);  // 00799803 push 0x82298C
    CallAt(c, 0x0011EB50, 0x0079980D);  // 00799808 call 0x0011EB50
    c.ecx = c.esp + 0x14u;  // 0079980D lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00799811 push ecx
    CallAt(c, 0x007942F0, 0x00799817);  // 00799812 call 0x007942F0
    c.edx = R32(c.eax);  // 00799817 mov edx, [eax]
    c.eax = R32(0x9220D8u);  // 00799819 mov eax, [0x009220D8]
    c.esp = c.esp + 0x8u;  // 0079981E add esp, 0x08
    Push(c, 0x822984u);  // 00799821 push 0x822984
    c.ecx = c.esp + 0xCu;  // 00799826 lea ecx, [esp+0x0C]
    W32(c.eax + 0x8F8u, c.edx);  // 0079982A mov [eax+0x8F8], edx
    CallAt(c, 0x0011EB50, 0x00799835);  // 00799830 call 0x0011EB50
    c.edi = R32(0x9220D8u);  // 00799835 mov edi, [0x009220D8]
    Push(c, c.ecx);  // 0079983B push ecx
    c.edx = c.esp + 0xCu;  // 0079983C lea edx, [esp+0x0C]
    c.ecx = c.esp;  // 00799840 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 00799842 mov [esp+0x14], esp
    Push(c, c.edx);  // 00799846 push edx
    W32(c.esp + 0x24u, 0xAu);  // 00799847 mov dword ptr [esp+0x24], 0x0A
    c.edi = c.edi + 0x8F8u;  // 0079984F add edi, 0x8F8
    CallAt(c, 0x0011D5E0, 0x0079985A);  // 00799855 call 0x0011D5E0
    c.eax = R32(c.edi);  // 0079985A mov eax, [edi]
    Push(c, c.eax);  // 0079985C push eax
    CallAt(c, R32(0x922C44u), 0x00799863);  // 0079985D call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 00799863 add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 00799866 lea ecx, [esp+0x08]
    W32(c.esp + 0x1Cu, c.esi);  // 0079986A mov [esp+0x1C], esi
    CallAt(c, 0x0011D640, 0x00799873);  // 0079986E call 0x0011D640
    Push(c, c.ecx);  // 00799873 push ecx
    c.ecx = c.esp;  // 00799874 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 00799876 mov [esp+0x14], esp
    Push(c, 0x822978u);  // 0079987A push 0x822978
    CallAt(c, 0x0011EB50, 0x00799884);  // 0079987F call 0x0011EB50
    c.ecx = c.esp + 0x14u;  // 00799884 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00799888 push ecx
    CallAt(c, 0x007942F0, 0x0079988E);  // 00799889 call 0x007942F0
    c.edx = R32(c.eax);  // 0079988E mov edx, [eax]
    c.eax = R32(0x9220D8u);  // 00799890 mov eax, [0x009220D8]
    c.esp = c.esp + 0x8u;  // 00799895 add esp, 0x08
    Push(c, 0x822978u);  // 00799898 push 0x822978
    c.ecx = c.esp + 0xCu;  // 0079989D lea ecx, [esp+0x0C]
    W32(c.eax + 0x898u, c.edx);  // 007998A1 mov [eax+0x898], edx
    CallAt(c, 0x0011EB50, 0x007998AC);  // 007998A7 call 0x0011EB50
    c.edi = R32(0x9220D8u);  // 007998AC mov edi, [0x009220D8]
    Push(c, c.ecx);  // 007998B2 push ecx
    c.edx = c.esp + 0xCu;  // 007998B3 lea edx, [esp+0x0C]
    c.ecx = c.esp;  // 007998B7 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 007998B9 mov [esp+0x14], esp
    Push(c, c.edx);  // 007998BD push edx
    W32(c.esp + 0x24u, 0xBu);  // 007998BE mov dword ptr [esp+0x24], 0x0B
    c.edi = c.edi + 0x898u;  // 007998C6 add edi, 0x898
    CallAt(c, 0x0011D5E0, 0x007998D1);  // 007998CC call 0x0011D5E0
    c.eax = R32(c.edi);  // 007998D1 mov eax, [edi]
    Push(c, c.eax);  // 007998D3 push eax
    CallAt(c, R32(0x922C44u), 0x007998DA);  // 007998D4 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 007998DA add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 007998DD lea ecx, [esp+0x08]
    W32(c.esp + 0x1Cu, c.esi);  // 007998E1 mov [esp+0x1C], esi
    CallAt(c, 0x0011D640, 0x007998EA);  // 007998E5 call 0x0011D640
    Push(c, c.ecx);  // 007998EA push ecx
    c.ecx = c.esp;  // 007998EB mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 007998ED mov [esp+0x14], esp
    Push(c, 0x821F44u);  // 007998F1 push 0x821F44
    CallAt(c, 0x0011EB50, 0x007998FB);  // 007998F6 call 0x0011EB50
    c.ecx = c.esp + 0x14u;  // 007998FB lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 007998FF push ecx
    CallAt(c, 0x007942F0, 0x00799905);  // 00799900 call 0x007942F0
    c.edx = R32(c.eax);  // 00799905 mov edx, [eax]
    c.eax = R32(0x9220D8u);  // 00799907 mov eax, [0x009220D8]
    c.esp = c.esp + 0x8u;  // 0079990C add esp, 0x08
    W32(c.eax + 0x8F4u, c.edx);  // 0079990F mov [eax+0x8F4], edx
    Push(c, 0x822970u);  // 00799915 push 0x822970
    c.ecx = c.esp + 0xCu;  // 0079991A lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00799923);  // 0079991E call 0x0011EB50
    c.edi = R32(0x9220D8u);  // 00799923 mov edi, [0x009220D8]
    Push(c, c.ecx);  // 00799929 push ecx
    c.edx = c.esp + 0xCu;  // 0079992A lea edx, [esp+0x0C]
    c.ecx = c.esp;  // 0079992E mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 00799930 mov [esp+0x14], esp
    Push(c, c.edx);  // 00799934 push edx
    W32(c.esp + 0x24u, 0xCu);  // 00799935 mov dword ptr [esp+0x24], 0x0C
    c.edi = c.edi + 0x8F4u;  // 0079993D add edi, 0x8F4
    CallAt(c, 0x0011D5E0, 0x00799948);  // 00799943 call 0x0011D5E0
    c.eax = R32(c.edi);  // 00799948 mov eax, [edi]
    Push(c, c.eax);  // 0079994A push eax
    CallAt(c, R32(0x922C44u), 0x00799951);  // 0079994B call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 00799951 add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 00799954 lea ecx, [esp+0x08]
    W32(c.esp + 0x1Cu, c.esi);  // 00799958 mov [esp+0x1C], esi
    CallAt(c, 0x0011D640, 0x00799961);  // 0079995C call 0x0011D640
    Push(c, c.ecx);  // 00799961 push ecx
    c.ecx = c.esp;  // 00799962 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 00799964 mov [esp+0x14], esp
    Push(c, 0x821F38u);  // 00799968 push 0x821F38
    CallAt(c, 0x0011EB50, 0x00799972);  // 0079996D call 0x0011EB50
    c.ecx = c.esp + 0x14u;  // 00799972 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00799976 push ecx
    CallAt(c, 0x007942F0, 0x0079997C);  // 00799977 call 0x007942F0
    c.edx = R32(c.eax);  // 0079997C mov edx, [eax]
    c.eax = R32(0x9220D8u);  // 0079997E mov eax, [0x009220D8]
    c.esp = c.esp + 0x8u;  // 00799983 add esp, 0x08
    Push(c, 0x822968u);  // 00799986 push 0x822968
    c.ecx = c.esp + 0xCu;  // 0079998B lea ecx, [esp+0x0C]
    W32(c.eax + 0x868u, c.edx);  // 0079998F mov [eax+0x868], edx
    CallAt(c, 0x0011EB50, 0x0079999A);  // 00799995 call 0x0011EB50
    c.edi = R32(0x9220D8u);  // 0079999A mov edi, [0x009220D8]
    Push(c, c.ecx);  // 007999A0 push ecx
    c.edx = c.esp + 0xCu;  // 007999A1 lea edx, [esp+0x0C]
    c.ecx = c.esp;  // 007999A5 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 007999A7 mov [esp+0x14], esp
    Push(c, c.edx);  // 007999AB push edx
    W32(c.esp + 0x24u, 0xDu);  // 007999AC mov dword ptr [esp+0x24], 0x0D
    c.edi = c.edi + 0x868u;  // 007999B4 add edi, 0x868
    CallAt(c, 0x0011D5E0, 0x007999BF);  // 007999BA call 0x0011D5E0
    c.eax = R32(c.edi);  // 007999BF mov eax, [edi]
    Push(c, c.eax);  // 007999C1 push eax
    CallAt(c, R32(0x922C44u), 0x007999C8);  // 007999C2 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 007999C8 add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 007999CB lea ecx, [esp+0x08]
    W32(c.esp + 0x1Cu, c.esi);  // 007999CF mov [esp+0x1C], esi
    CallAt(c, 0x0011D640, 0x007999D8);  // 007999D3 call 0x0011D640
    Push(c, c.ecx);  // 007999D8 push ecx
    c.ecx = c.esp;  // 007999D9 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 007999DB mov [esp+0x14], esp
    Push(c, 0x7F7568u);  // 007999DF push 0x7F7568
    CallAt(c, 0x0011EB50, 0x007999E9);  // 007999E4 call 0x0011EB50
    c.ecx = c.esp + 0x14u;  // 007999E9 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 007999ED push ecx
    CallAt(c, 0x007942F0, 0x007999F3);  // 007999EE call 0x007942F0
    c.edx = R32(c.eax);  // 007999F3 mov edx, [eax]
    c.eax = R32(0x9220D8u);  // 007999F5 mov eax, [0x009220D8]
    c.esp = c.esp + 0x8u;  // 007999FA add esp, 0x08
    Push(c, 0x822960u);  // 007999FD push 0x822960
    c.ecx = c.esp + 0xCu;  // 00799A02 lea ecx, [esp+0x0C]
    W32(c.eax + 0x8E8u, c.edx);  // 00799A06 mov [eax+0x8E8], edx
    CallAt(c, 0x0011EB50, 0x00799A11);  // 00799A0C call 0x0011EB50
    c.edi = R32(0x9220D8u);  // 00799A11 mov edi, [0x009220D8]
    Push(c, c.ecx);  // 00799A17 push ecx
    c.edx = c.esp + 0xCu;  // 00799A18 lea edx, [esp+0x0C]
    c.ecx = c.esp;  // 00799A1C mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 00799A1E mov [esp+0x14], esp
    Push(c, c.edx);  // 00799A22 push edx
    W32(c.esp + 0x24u, 0xEu);  // 00799A23 mov dword ptr [esp+0x24], 0x0E
    c.edi = c.edi + 0x8E8u;  // 00799A2B add edi, 0x8E8
    CallAt(c, 0x0011D5E0, 0x00799A36);  // 00799A31 call 0x0011D5E0
    c.eax = R32(c.edi);  // 00799A36 mov eax, [edi]
    Push(c, c.eax);  // 00799A38 push eax
    CallAt(c, R32(0x922C44u), 0x00799A3F);  // 00799A39 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 00799A3F add esp, 0x08
    W32(c.esp + 0x1Cu, c.esi);  // 00799A42 mov [esp+0x1C], esi
    c.ecx = c.esp + 0x8u;  // 00799A46 lea ecx, [esp+0x08]
    CallAt(c, 0x0011D640, 0x00799A4F);  // 00799A4A call 0x0011D640
    Push(c, c.ecx);  // 00799A4F push ecx
    c.ecx = c.esp;  // 00799A50 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 00799A52 mov [esp+0x14], esp
    Push(c, 0x822954u);  // 00799A56 push 0x822954
    CallAt(c, 0x0011EB50, 0x00799A60);  // 00799A5B call 0x0011EB50
    c.ecx = c.esp + 0x14u;  // 00799A60 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00799A64 push ecx
    CallAt(c, 0x007942F0, 0x00799A6A);  // 00799A65 call 0x007942F0
    c.edx = R32(c.eax);  // 00799A6A mov edx, [eax]
    c.eax = R32(0x9220D8u);  // 00799A6C mov eax, [0x009220D8]
    c.esp = c.esp + 0x8u;  // 00799A71 add esp, 0x08
    Push(c, 0x82294Cu);  // 00799A74 push 0x82294C
    c.ecx = c.esp + 0xCu;  // 00799A79 lea ecx, [esp+0x0C]
    W32(c.eax + 0x920u, c.edx);  // 00799A7D mov [eax+0x920], edx
    CallAt(c, 0x0011EB50, 0x00799A88);  // 00799A83 call 0x0011EB50
    c.edi = R32(0x9220D8u);  // 00799A88 mov edi, [0x009220D8]
    Push(c, c.ecx);  // 00799A8E push ecx
    c.edx = c.esp + 0xCu;  // 00799A8F lea edx, [esp+0x0C]
    c.ecx = c.esp;  // 00799A93 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 00799A95 mov [esp+0x14], esp
    Push(c, c.edx);  // 00799A99 push edx
    W32(c.esp + 0x24u, 0xFu);  // 00799A9A mov dword ptr [esp+0x24], 0x0F
    c.edi = c.edi + 0x920u;  // 00799AA2 add edi, 0x920
    CallAt(c, 0x0011D5E0, 0x00799AAD);  // 00799AA8 call 0x0011D5E0
    c.eax = R32(c.edi);  // 00799AAD mov eax, [edi]
    Push(c, c.eax);  // 00799AAF push eax
    CallAt(c, R32(0x922C44u), 0x00799AB6);  // 00799AB0 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 00799AB6 add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 00799AB9 lea ecx, [esp+0x08]
    W32(c.esp + 0x1Cu, c.esi);  // 00799ABD mov [esp+0x1C], esi
    CallAt(c, 0x0011D640, 0x00799AC6);  // 00799AC1 call 0x0011D640
    Push(c, c.ecx);  // 00799AC6 push ecx
    c.ecx = c.esp;  // 00799AC7 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 00799AC9 mov [esp+0x14], esp
    Push(c, 0x822940u);  // 00799ACD push 0x822940
    CallAt(c, 0x0011EB50, 0x00799AD7);  // 00799AD2 call 0x0011EB50
    c.ecx = c.esp + 0x14u;  // 00799AD7 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00799ADB push ecx
    CallAt(c, 0x007942F0, 0x00799AE1);  // 00799ADC call 0x007942F0
    c.edx = R32(c.eax);  // 00799AE1 mov edx, [eax]
    c.eax = R32(0x9220D8u);  // 00799AE3 mov eax, [0x009220D8]
    c.esp = c.esp + 0x8u;  // 00799AE8 add esp, 0x08
    Push(c, 0x822934u);  // 00799AEB push 0x822934
    c.ecx = c.esp + 0xCu;  // 00799AF0 lea ecx, [esp+0x0C]
    W32(c.eax + 0x874u, c.edx);  // 00799AF4 mov [eax+0x874], edx
    CallAt(c, 0x0011EB50, 0x00799AFF);  // 00799AFA call 0x0011EB50
    c.edi = R32(0x9220D8u);  // 00799AFF mov edi, [0x009220D8]
    Push(c, c.ecx);  // 00799B05 push ecx
    c.edx = c.esp + 0xCu;  // 00799B06 lea edx, [esp+0x0C]
    c.ecx = c.esp;  // 00799B0A mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 00799B0C mov [esp+0x14], esp
    Push(c, c.edx);  // 00799B10 push edx
    W32(c.esp + 0x24u, 0x10u);  // 00799B11 mov dword ptr [esp+0x24], 0x10
    c.edi = c.edi + 0x874u;  // 00799B19 add edi, 0x874
    CallAt(c, 0x0011D5E0, 0x00799B24);  // 00799B1F call 0x0011D5E0
    c.eax = R32(c.edi);  // 00799B24 mov eax, [edi]
    Push(c, c.eax);  // 00799B26 push eax
    CallAt(c, R32(0x922C44u), 0x00799B2D);  // 00799B27 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 00799B2D add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 00799B30 lea ecx, [esp+0x08]
    W32(c.esp + 0x1Cu, c.esi);  // 00799B34 mov [esp+0x1C], esi
    CallAt(c, 0x0011D640, 0x00799B3D);  // 00799B38 call 0x0011D640
    Push(c, c.ecx);  // 00799B3D push ecx
    c.ecx = c.esp;  // 00799B3E mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 00799B40 mov [esp+0x14], esp
    Push(c, 0x822928u);  // 00799B44 push 0x822928
    CallAt(c, 0x0011EB50, 0x00799B4E);  // 00799B49 call 0x0011EB50
    c.ecx = c.esp + 0x14u;  // 00799B4E lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00799B52 push ecx
    CallAt(c, 0x007942F0, 0x00799B58);  // 00799B53 call 0x007942F0
    c.edx = R32(c.eax);  // 00799B58 mov edx, [eax]
    c.eax = R32(0x9220D8u);  // 00799B5A mov eax, [0x009220D8]
    c.esp = c.esp + 0x8u;  // 00799B5F add esp, 0x08
    Push(c, 0x82291Cu);  // 00799B62 push 0x82291C
    c.ecx = c.esp + 0xCu;  // 00799B67 lea ecx, [esp+0x0C]
    W32(c.eax + 0x918u, c.edx);  // 00799B6B mov [eax+0x918], edx
    CallAt(c, 0x0011EB50, 0x00799B76);  // 00799B71 call 0x0011EB50
    c.edi = R32(0x9220D8u);  // 00799B76 mov edi, [0x009220D8]
    Push(c, c.ecx);  // 00799B7C push ecx
    c.edx = c.esp + 0xCu;  // 00799B7D lea edx, [esp+0x0C]
    c.ecx = c.esp;  // 00799B81 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 00799B83 mov [esp+0x14], esp
    Push(c, c.edx);  // 00799B87 push edx
    W32(c.esp + 0x24u, 0x11u);  // 00799B88 mov dword ptr [esp+0x24], 0x11
    c.edi = c.edi + 0x918u;  // 00799B90 add edi, 0x918
    CallAt(c, 0x0011D5E0, 0x00799B9B);  // 00799B96 call 0x0011D5E0
    c.eax = R32(c.edi);  // 00799B9B mov eax, [edi]
    Push(c, c.eax);  // 00799B9D push eax
    CallAt(c, R32(0x922C44u), 0x00799BA4);  // 00799B9E call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 00799BA4 add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 00799BA7 lea ecx, [esp+0x08]
    W32(c.esp + 0x1Cu, c.esi);  // 00799BAB mov [esp+0x1C], esi
    CallAt(c, 0x0011D640, 0x00799BB4);  // 00799BAF call 0x0011D640
    Push(c, c.ecx);  // 00799BB4 push ecx
    c.ecx = c.esp;  // 00799BB5 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 00799BB7 mov [esp+0x14], esp
    Push(c, 0x822910u);  // 00799BBB push 0x822910
    CallAt(c, 0x0011EB50, 0x00799BC5);  // 00799BC0 call 0x0011EB50
    c.ecx = c.esp + 0x14u;  // 00799BC5 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00799BC9 push ecx
    CallAt(c, 0x007942F0, 0x00799BCF);  // 00799BCA call 0x007942F0
    c.edx = R32(c.eax);  // 00799BCF mov edx, [eax]
    c.eax = R32(0x9220D8u);  // 00799BD1 mov eax, [0x009220D8]
    c.esp = c.esp + 0x8u;  // 00799BD6 add esp, 0x08
    Push(c, 0x822904u);  // 00799BD9 push 0x822904
    c.ecx = c.esp + 0x10u;  // 00799BDE lea ecx, [esp+0x10]
    W32(c.eax + 0x8DCu, c.edx);  // 00799BE2 mov [eax+0x8DC], edx
    CallAt(c, 0x0011EB50, 0x00799BED);  // 00799BE8 call 0x0011EB50
    c.edi = R32(0x9220D8u);  // 00799BED mov edi, [0x009220D8]
    Push(c, c.ecx);  // 00799BF3 push ecx
    c.edx = c.esp + 0x10u;  // 00799BF4 lea edx, [esp+0x10]
    c.ecx = c.esp;  // 00799BF8 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 00799BFA mov [esp+0x14], esp
    Push(c, c.edx);  // 00799BFE push edx
    W32(c.esp + 0x24u, 0x12u);  // 00799BFF mov dword ptr [esp+0x24], 0x12
    c.edi = c.edi + 0x8DCu;  // 00799C07 add edi, 0x8DC
    CallAt(c, 0x0011D5E0, 0x00799C12);  // 00799C0D call 0x0011D5E0
    c.eax = R32(c.edi);  // 00799C12 mov eax, [edi]
    Push(c, c.eax);  // 00799C14 push eax
    CallAt(c, R32(0x922C44u), 0x00799C1B);  // 00799C15 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 00799C1B add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 00799C1E lea ecx, [esp+0x0C]
    W32(c.esp + 0x1Cu, c.esi);  // 00799C22 mov [esp+0x1C], esi
    CallAt(c, 0x0011D640, 0x00799C2B);  // 00799C26 call 0x0011D640
    c.ecx = R32(0x9220D8u);  // 00799C2B mov ecx, [0x009220D8]
    c.edx = R32(c.ecx + 0x8A4u);  // 00799C31 mov edx, [ecx+0x8A4]
    Push(c, c.edx);  // 00799C37 push edx
    CallAt(c, R32(0x922568u), 0x00799C3E);  // 00799C38 call [0x00922568]
    c.eax = R32(0x9220D8u);  // 00799C3E mov eax, [0x009220D8]
    c.ecx = R32(c.eax + 0x8F8u);  // 00799C43 mov ecx, [eax+0x8F8]
    Push(c, c.ecx);  // 00799C49 push ecx
    CallAt(c, R32(0x922568u), 0x00799C50);  // 00799C4A call [0x00922568]
    c.edx = R32(0x9220D8u);  // 00799C50 mov edx, [0x009220D8]
    c.eax = R32(c.edx + 0x898u);  // 00799C56 mov eax, [edx+0x898]
    Push(c, c.eax);  // 00799C5C push eax
    CallAt(c, R32(0x922568u), 0x00799C63);  // 00799C5D call [0x00922568]
    c.ecx = R32(0x9220D8u);  // 00799C63 mov ecx, [0x009220D8]
    c.edx = R32(c.ecx + 0x8F4u);  // 00799C69 mov edx, [ecx+0x8F4]
    Push(c, c.edx);  // 00799C6F push edx
    CallAt(c, R32(0x922568u), 0x00799C76);  // 00799C70 call [0x00922568]
    c.eax = R32(0x9220D8u);  // 00799C76 mov eax, [0x009220D8]
    c.ecx = R32(c.eax + 0x868u);  // 00799C7B mov ecx, [eax+0x868]
    Push(c, c.ecx);  // 00799C81 push ecx
    CallAt(c, R32(0x922568u), 0x00799C88);  // 00799C82 call [0x00922568]
    c.edx = R32(0x9220D8u);  // 00799C88 mov edx, [0x009220D8]
    c.eax = R32(c.edx + 0x8E8u);  // 00799C8E mov eax, [edx+0x8E8]
    Push(c, c.eax);  // 00799C94 push eax
    CallAt(c, R32(0x922568u), 0x00799C9B);  // 00799C95 call [0x00922568]
    c.ecx = R32(0x9220D8u);  // 00799C9B mov ecx, [0x009220D8]
    c.edx = R32(c.ecx + 0x920u);  // 00799CA1 mov edx, [ecx+0x920]
    Push(c, c.edx);  // 00799CA7 push edx
    CallAt(c, R32(0x922568u), 0x00799CAE);  // 00799CA8 call [0x00922568]
    c.eax = R32(0x9220D8u);  // 00799CAE mov eax, [0x009220D8]
    c.ecx = R32(c.eax + 0x874u);  // 00799CB3 mov ecx, [eax+0x874]
    Push(c, c.ecx);  // 00799CB9 push ecx
    CallAt(c, R32(0x922568u), 0x00799CC0);  // 00799CBA call [0x00922568]
    c.edx = R32(0x9220D8u);  // 00799CC0 mov edx, [0x009220D8]
    c.eax = R32(c.edx + 0x918u);  // 00799CC6 mov eax, [edx+0x918]
    Push(c, c.eax);  // 00799CCC push eax
    CallAt(c, R32(0x922568u), 0x00799CD3);  // 00799CCD call [0x00922568]
    c.ecx = R32(0x9220D8u);  // 00799CD3 mov ecx, [0x009220D8]
    c.edx = R32(c.ecx + 0x8DCu);  // 00799CD9 mov edx, [ecx+0x8DC]
    Push(c, c.edx);  // 00799CDF push edx
    CallAt(c, R32(0x922568u), 0x00799CE6);  // 00799CE0 call [0x00922568]
    c.ecx = R32(c.esp + 0x3Cu);  // 00799CE6 mov ecx, [esp+0x3C]
    c.esp = c.esp + 0x28u;  // 00799CEA add esp, 0x28
    c.edi = Pop(c);  // 00799CED pop edi
    W32(c.fs_base, c.ecx);  // 00799CEE mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00799CF5 pop esi
    c.esp = c.esp + 0x18u;  // 00799CF6 add esp, 0x18
    return Ret(c);  // 00799CF9 ret
}

// BroLvl_drageeth_GetFunctionByHash (007A0200): looks a script function up by its name hash ([esp+4], a tree of compares): writes its four handler words (function and wrapper pointers or 0) through the out pointers [esp+8]..[esp+0x14] that are not null; an unknown hash writes nothing
void BroLvl_drageeth_GetFunctionByHash(X86Context& c) {
    bool zf = false;  // the zero flag of the compares that the shared jz/jnz below read
    c.eax = R32(c.esp + 0x4u);  // 007A0200 mov eax, [esp+0x04]
    if (c.eax > 0x81047339u) goto loc_007A106F;  // 007A0209 jnbe 0x007A106F
    if (c.eax == 0x81047339u) goto loc_007A19D8;  // 007A020F jz 0x007A19D8
    if (c.eax > 0x31AAF853u) goto loc_007A09DD;  // 007A021A jnbe 0x007A09DD
    if (c.eax == 0x31AAF853u) goto loc_007A0539;  // 007A0220 jz 0x007A0539
    if (c.eax > 0x185C2BEBu) goto loc_007A06D5;  // 007A022B jnbe 0x007A06D5
    if (c.eax == 0x185C2BEBu) goto loc_007A0EA8;  // 007A0231 jz 0x007A0EA8
    if (c.eax > 0x881AAD6u) goto loc_007A0462;  // 007A023C jnbe 0x007A0462
    if (c.eax == 0x881AAD6u) goto loc_007A02B0;  // 007A0242 jz 0x007A02B0
    if (c.eax > 0x5374CC6u) goto loc_007A0359;  // 007A0249 jnbe 0x007A0359
    if (c.eax == 0x5374CC6u) goto loc_007A0E2C;  // 007A024F jz 0x007A0E2C
    if (c.eax > 0x38B194u) goto loc_007A02E9;  // 007A025A jnbe 0x007A02E9
    if (c.eax == 0x38B194u) goto loc_007A130A;  // 007A0260 jz 0x007A130A
    if (c.eax <= 0x325B53u) {  // 007A026B jnbe 0x007A0293
        if (c.eax == 0x325B53u) goto loc_007A0CA0;  // 007A026D jz 0x007A0CA0
        if (c.eax == 0x1B227u) goto loc_007A0EA8;  // 007A0278 jz 0x007A0EA8
        if (c.eax == 0x1CD93u) goto loc_007A1150;  // 007A0283 jz 0x007A1150
        zf = c.eax == 0x30B1C2u;  // 007A0289 cmp eax, 0x30B1C2
        goto loc_007A0C9A;  // 007A028E jmp 0x007A0C9A
    }
    if (c.eax == 0x32BC4Bu) goto loc_007A0539;  // 007A0298 jz 0x007A0539
    if (c.eax == 0x339844u) goto loc_007A058C;  // 007A02A3 jz 0x007A058C
    zf = c.eax == 0x382B25u;  // 007A02A9 cmp eax, 0x382B25
loc_007A02AE:
    if (!zf) goto loc_007A02E8;  // 007A02AE jnz 0x007A02E8
loc_007A02B0:
    c.eax = R32(c.esp + 0x8u);  // 007A02B0 mov eax, [esp+0x08]
    if (c.eax != 0) {  // 007A02B6 jz 0x007A02BE
        W32(c.eax, 0x11DA60u);  // 007A02B8 mov dword ptr [eax], 0x11DA60
    }
    c.eax = R32(c.esp + 0xCu);  // 007A02BE mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 007A02C4 jz 0x007A02CC
        W32(c.eax, 0x458F30u);  // 007A02C6 mov dword ptr [eax], 0x458F30
    }
    c.eax = R32(c.esp + 0x10u);  // 007A02CC mov eax, [esp+0x10]
    if (c.eax != 0) {  // 007A02D2 jz 0x007A02DA
        W32(c.eax, 0x11DA70u);  // 007A02D4 mov dword ptr [eax], 0x11DA70
    }
    c.eax = R32(c.esp + 0x14u);  // 007A02DA mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_007A02E8;  // 007A02E0 jz 0x007A02E8
    W32(c.eax, 0x458EC0u);  // 007A02E2 mov dword ptr [eax], 0x458EC0
loc_007A02E8:
    return Ret(c);  // 007A02E8 ret
loc_007A02E9:
    if (c.eax > 0x2D62A20u) goto loc_007A0344;  // 007A02EE jnbe 0x007A0344
    if (c.eax == 0x2D62A20u) goto loc_007A02B0;  // 007A02F0 jz 0x007A02B0
    if (c.eax == 0x398AE8u) goto loc_007A030B;  // 007A02F7 jz 0x007A030B
    if (c.eax == 0x1757A0Eu) goto loc_007A0414;  // 007A02FE jz 0x007A0414
    zf = c.eax == 0x26E8E55u;  // 007A0304 cmp eax, 0x26E8E55
    goto loc_007A02AE;  // 007A0309 jmp 0x007A02AE
loc_007A030B:
    c.eax = R32(c.esp + 0x8u);  // 007A030B mov eax, [esp+0x08]
    if (c.eax != 0) {  // 007A0311 jz 0x007A0319
        W32(c.eax, 0x0u);  // 007A0313 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 007A0319 mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 007A031F jz 0x007A0327
        W32(c.eax, 0x458F30u);  // 007A0321 mov dword ptr [eax], 0x458F30
    }
    c.eax = R32(c.esp + 0x10u);  // 007A0327 mov eax, [esp+0x10]
    if (c.eax != 0) {  // 007A032D jz 0x007A0335
        W32(c.eax, 0x0u);  // 007A032F mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 007A0335 mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_007A02E8;  // 007A033B jz 0x007A02E8
    W32(c.eax, 0x458EC0u);  // 007A033D mov dword ptr [eax], 0x458EC0
    return Ret(c);  // 007A0343 ret
loc_007A0344:
    if (c.eax == 0x2F1DFC6u) goto loc_007A02B0;  // 007A0349 jz 0x007A02B0
    zf = c.eax == 0x3375C37u;  // 007A034F cmp eax, 0x3375C37
    goto loc_007A02AE;  // 007A0354 jmp 0x007A02AE
loc_007A0359:
    if (c.eax <= 0x62BEA65u) {  // 007A035E jnbe 0x007A03E5
        if (c.eax == 0x62BEA65u) goto loc_007A19D8;  // 007A0364 jz 0x007A19D8
        if (c.eax <= 0x5C4CEB7u) {  // 007A036F jnbe 0x007A03D0
            if (c.eax == 0x5C4CEB7u) goto loc_007A0CA0;  // 007A0371 jz 0x007A0CA0
            if (c.eax != 0x53FE992u) {  // 007A037C jz 0x007A0393
                if (c.eax == 0x5903940u) goto loc_007A02B0;  // 007A0383 jz 0x007A02B0
                zf = c.eax == 0x5A82FEDu;  // 007A0389 cmp eax, 0x5A82FED
                goto loc_007A02AE;  // 007A038E jmp 0x007A02AE
            }
            c.eax = R32(c.esp + 0x8u);  // 007A0393 mov eax, [esp+0x08]
            if (c.eax != 0) {  // 007A0399 jz 0x007A03A1
                W32(c.eax, 0x0u);  // 007A039B mov dword ptr [eax], 0x00
            }
            c.eax = R32(c.esp + 0xCu);  // 007A03A1 mov eax, [esp+0x0C]
            if (c.eax != 0) {  // 007A03A7 jz 0x007A03AF
                W32(c.eax, 0x45E600u);  // 007A03A9 mov dword ptr [eax], 0x45E600
            }
            c.eax = R32(c.esp + 0x10u);  // 007A03AF mov eax, [esp+0x10]
            if (c.eax != 0) {  // 007A03B5 jz 0x007A03BD
                W32(c.eax, 0x0u);  // 007A03B7 mov dword ptr [eax], 0x00
            }
            c.eax = R32(c.esp + 0x14u);  // 007A03BD mov eax, [esp+0x14]
            if (c.eax == 0) goto loc_007A02E8;  // 007A03C3 jz 0x007A02E8
            W32(c.eax, 0x45E660u);  // 007A03C9 mov dword ptr [eax], 0x45E660
            return Ret(c);  // 007A03CF ret
        }
        if (c.eax == 0x5D2529Au) goto loc_007A19D8;  // 007A03D5 jz 0x007A19D8
        zf = c.eax == 0x605894Eu;  // 007A03DB cmp eax, 0x605894E
        goto loc_007A0C9A;  // 007A03E0 jmp 0x007A0C9A
    }
    if (c.eax > 0x718B2C3u) goto loc_007A0451;  // 007A03EA jnbe 0x007A0451
    if (c.eax == 0x718B2C3u) goto loc_007A058C;  // 007A03EC jz 0x007A058C
    if (c.eax == 0x6F63273u) goto loc_007A02B0;  // 007A03F7 jz 0x007A02B0
    if (c.eax == 0x70009E5u) goto loc_007A0414;  // 007A0402 jz 0x007A0414
    zf = c.eax == 0x70B8A34u;  // 007A0404 cmp eax, 0x70B8A34
    goto loc_007A02AE;  // 007A0409 jmp 0x007A02AE
loc_007A040E:
    if (!zf) goto loc_007A02E8;  // 007A040E jnz 0x007A02E8
loc_007A0414:
    c.eax = R32(c.esp + 0x8u);  // 007A0414 mov eax, [esp+0x08]
    if (c.eax != 0) {  // 007A041A jz 0x007A0422
        W32(c.eax, 0x11DA40u);  // 007A041C mov dword ptr [eax], 0x11DA40
    }
    c.eax = R32(c.esp + 0xCu);  // 007A0422 mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 007A0428 jz 0x007A0430
        W32(c.eax, 0x458ED0u);  // 007A042A mov dword ptr [eax], 0x458ED0
    }
    c.eax = R32(c.esp + 0x10u);  // 007A0430 mov eax, [esp+0x10]
    if (c.eax != 0) {  // 007A0436 jz 0x007A043E
        W32(c.eax, 0x11DA90u);  // 007A0438 mov dword ptr [eax], 0x11DA90
    }
    c.eax = R32(c.esp + 0x14u);  // 007A043E mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_007A02E8;  // 007A0444 jz 0x007A02E8
    W32(c.eax, 0x458EC0u);  // 007A044A mov dword ptr [eax], 0x458EC0
    return Ret(c);  // 007A0450 ret
loc_007A0451:
    if (c.eax == 0x7355C08u) goto loc_007A0414;  // 007A0456 jz 0x007A0414
    zf = c.eax == 0x86550BEu;  // 007A0458 cmp eax, 0x86550BE
    goto loc_007A02AE;  // 007A045D jmp 0x007A02AE
loc_007A0462:
    if (c.eax > 0xFEDDBEAu) goto loc_007A05C9;  // 007A0467 jnbe 0x007A05C9
    if (c.eax == 0xFEDDBEAu) goto loc_007A02B0;  // 007A046D jz 0x007A02B0
    if (c.eax > 0xCCEE5C1u) goto loc_007A050A;  // 007A0478 jnbe 0x007A050A
    if (c.eax == 0xCCEE5C1u) goto loc_007A0B89;  // 007A047E jz 0x007A0B89
    if (c.eax > 0xBC3EFC4u) goto loc_007A04EA;  // 007A0489 jnbe 0x007A04EA
    if (c.eax == 0xBC3EFC4u) goto loc_007A02B0;  // 007A048B jz 0x007A02B0
    if (c.eax == 0x95A5675u) goto loc_007A04AD;  // 007A0496 jz 0x007A04AD
    if (c.eax == 0xAA8C328u) goto loc_007A058C;  // 007A049D jz 0x007A058C
    zf = c.eax == 0xAEDCB08u;  // 007A04A3 cmp eax, 0xAEDCB08
    goto loc_007A19D2;  // 007A04A8 jmp 0x007A19D2
loc_007A04AD:
    c.eax = R32(c.esp + 0x8u);  // 007A04AD mov eax, [esp+0x08]
    if (c.eax != 0) {  // 007A04B3 jz 0x007A04BB
        W32(c.eax, 0x0u);  // 007A04B5 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 007A04BB mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 007A04C1 jz 0x007A04C9
        W32(c.eax, 0x458F30u);  // 007A04C3 mov dword ptr [eax], 0x458F30
    }
    c.eax = R32(c.esp + 0x10u);  // 007A04C9 mov eax, [esp+0x10]
    if (c.eax != 0) {  // 007A04CF jz 0x007A04D7
        W32(c.eax, 0x0u);  // 007A04D1 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 007A04D7 mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_007A02E8;  // 007A04DD jz 0x007A02E8
    W32(c.eax, 0x458EC0u);  // 007A04E3 mov dword ptr [eax], 0x458EC0
    return Ret(c);  // 007A04E9 ret
loc_007A04EA:
    if (c.eax == 0xBFD0E20u) goto loc_007A02B0;  // 007A04EF jz 0x007A02B0
    if (c.eax == 0xC4D3FA0u) goto loc_007A19D8;  // 007A04FA jz 0x007A19D8
    zf = c.eax == 0xCA29C7Fu;  // 007A0500 cmp eax, 0xCA29C7F
    goto loc_007A0B83;  // 007A0505 jmp 0x007A0B83
loc_007A050A:
    if (c.eax > 0xE625B35u) goto loc_007A0576;  // 007A050F jnbe 0x007A0576
    if (c.eax == 0xE625B35u) goto loc_007A02B0;  // 007A0511 jz 0x007A02B0
    if (c.eax == 0xD60FB3Du) goto loc_007A0539;  // 007A051C jz 0x007A0539
    if (c.eax == 0xE22C955u) goto loc_007A02B0;  // 007A0523 jz 0x007A02B0
    zf = c.eax == 0xE297820u;  // 007A0529 cmp eax, 0xE297820
    goto loc_007A02AE;  // 007A052E jmp 0x007A02AE
loc_007A0533:
    if (!zf) goto loc_007A02E8;  // 007A0533 jnz 0x007A02E8
loc_007A0539:
    c.eax = R32(c.esp + 0x8u);  // 007A0539 mov eax, [esp+0x08]
    if (c.eax != 0) {  // 007A053F jz 0x007A0547
        W32(c.eax, 0x0u);  // 007A0541 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 007A0547 mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 007A054D jz 0x007A0555
        W32(c.eax, 0x458F30u);  // 007A054F mov dword ptr [eax], 0x458F30
    }
    c.eax = R32(c.esp + 0x10u);  // 007A0555 mov eax, [esp+0x10]
    if (c.eax != 0) {  // 007A055B jz 0x007A0563
        W32(c.eax, 0x0u);  // 007A055D mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 007A0563 mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_007A02E8;  // 007A0569 jz 0x007A02E8
    W32(c.eax, 0x458EC0u);  // 007A056F mov dword ptr [eax], 0x458EC0
    return Ret(c);  // 007A0575 ret
loc_007A0576:
    if (c.eax == 0xF865995u) goto loc_007A02B0;  // 007A057B jz 0x007A02B0
    zf = c.eax == 0xFC14A52u;  // 007A0581 cmp eax, 0xFC14A52
loc_007A0586:
    if (!zf) goto loc_007A02E8;  // 007A0586 jnz 0x007A02E8
loc_007A058C:
    c.eax = R32(c.esp + 0x8u);  // 007A058C mov eax, [esp+0x08]
    if (c.eax != 0) {  // 007A0592 jz 0x007A059A
        W32(c.eax, 0x0u);  // 007A0594 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 007A059A mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 007A05A0 jz 0x007A05A8
        W32(c.eax, 0x458E20u);  // 007A05A2 mov dword ptr [eax], 0x458E20
    }
    c.eax = R32(c.esp + 0x10u);  // 007A05A8 mov eax, [esp+0x10]
    if (c.eax != 0) {  // 007A05AE jz 0x007A05B6
        W32(c.eax, 0x0u);  // 007A05B0 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 007A05B6 mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_007A02E8;  // 007A05BC jz 0x007A02E8
    W32(c.eax, 0x458EC0u);  // 007A05C2 mov dword ptr [eax], 0x458EC0
    return Ret(c);  // 007A05C8 ret
loc_007A05C9:
    if (c.eax <= 0x1666E7CFu) {  // 007A05CE jnbe 0x007A0655
        if (c.eax == 0x1666E7CFu) goto loc_007A0414;  // 007A05D4 jz 0x007A0414
        if (c.eax <= 0x147BEB00u) {  // 007A05DF jnbe 0x007A0640
            if (c.eax == 0x147BEB00u) goto loc_007A02B0;  // 007A05E1 jz 0x007A02B0
            if (c.eax != 0x12993A44u) {  // 007A05EC jz 0x007A0603
                if (c.eax == 0x14264808u) goto loc_007A0414;  // 007A05F3 jz 0x007A0414
                zf = c.eax == 0x142A3D9Eu;  // 007A05F9 cmp eax, 0x142A3D9E
                goto loc_007A19D2;  // 007A05FE jmp 0x007A19D2
            }
            c.eax = R32(c.esp + 0x8u);  // 007A0603 mov eax, [esp+0x08]
            if (c.eax != 0) {  // 007A0609 jz 0x007A0611
                W32(c.eax, 0x0u);  // 007A060B mov dword ptr [eax], 0x00
            }
            c.eax = R32(c.esp + 0xCu);  // 007A0611 mov eax, [esp+0x0C]
            if (c.eax != 0) {  // 007A0617 jz 0x007A061F
                W32(c.eax, 0x45BC20u);  // 007A0619 mov dword ptr [eax], 0x45BC20
            }
            c.eax = R32(c.esp + 0x10u);  // 007A061F mov eax, [esp+0x10]
            if (c.eax != 0) {  // 007A0625 jz 0x007A062D
                W32(c.eax, 0x0u);  // 007A0627 mov dword ptr [eax], 0x00
            }
            c.eax = R32(c.esp + 0x14u);  // 007A062D mov eax, [esp+0x14]
            if (c.eax == 0) goto loc_007A02E8;  // 007A0633 jz 0x007A02E8
            W32(c.eax, 0x45BC80u);  // 007A0639 mov dword ptr [eax], 0x45BC80
            return Ret(c);  // 007A063F ret
        }
        if (c.eax == 0x14B95ADAu) goto loc_007A058C;  // 007A0645 jz 0x007A058C
        zf = c.eax == 0x16246D58u;  // 007A064B cmp eax, 0x16246D58
        goto loc_007A02AE;  // 007A0650 jmp 0x007A02AE
    }
    if (c.eax <= 0x1751689Cu) {  // 007A065A jnbe 0x007A0682
        if (c.eax == 0x1751689Cu) goto loc_007A02B0;  // 007A065C jz 0x007A02B0
        if (c.eax == 0x166FE566u) goto loc_007A0414;  // 007A0667 jz 0x007A0414
        if (c.eax == 0x16E6CF7Eu) goto loc_007A19D8;  // 007A0672 jz 0x007A19D8
        zf = c.eax == 0x17138232u;  // 007A0678 cmp eax, 0x17138232
        goto loc_007A19D2;  // 007A067D jmp 0x007A19D2
    }
    if (c.eax == 0x175567A8u) goto loc_007A0B89;  // 007A0687 jz 0x007A0B89
    if (c.eax != 0x1791F035u) goto loc_007A02E8;  // 007A0692 jnz 0x007A02E8
    c.eax = R32(c.esp + 0x8u);  // 007A0698 mov eax, [esp+0x08]
    if (c.eax != 0) {  // 007A069E jz 0x007A06A6
        W32(c.eax, 0x0u);  // 007A06A0 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 007A06A6 mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 007A06AC jz 0x007A06B4
        W32(c.eax, 0x45E150u);  // 007A06AE mov dword ptr [eax], 0x45E150
    }
    c.eax = R32(c.esp + 0x10u);  // 007A06B4 mov eax, [esp+0x10]
    if (c.eax != 0) {  // 007A06BA jz 0x007A06C2
        W32(c.eax, 0x0u);  // 007A06BC mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 007A06C2 mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_007A02E8;  // 007A06C8 jz 0x007A02E8
    W32(c.eax, 0x45E330u);  // 007A06CE mov dword ptr [eax], 0x45E330
    return Ret(c);  // 007A06D4 ret
loc_007A06D5:
    if (c.eax <= 0x22CB4CDDu) {  // 007A06DA jnbe 0x007A0824
        if (c.eax == 0x22CB4CDDu) goto loc_007A19D8;  // 007A06E0 jz 0x007A19D8
        if (c.eax <= 0x1E46F957u) {  // 007A06EB jnbe 0x007A0793
            if (c.eax == 0x1E46F957u) goto loc_007A058C;  // 007A06F1 jz 0x007A058C
            if (c.eax <= 0x1AA720D8u) {  // 007A06FC jnbe 0x007A0751
                if (c.eax == 0x1AA720D8u) goto loc_007A02B0;  // 007A06FE jz 0x007A02B0
                if (c.eax <= 0x18CD6AF8u) {  // 007A0709 jnbe 0x007A0731
                    if (c.eax == 0x18CD6AF8u) goto loc_007A02B0;  // 007A070B jz 0x007A02B0
                    if (c.eax == 0x185CAC5Bu) goto loc_007A02B0;  // 007A0716 jz 0x007A02B0
                    if (c.eax == 0x185DADCAu) goto loc_007A058C;  // 007A0721 jz 0x007A058C
                    zf = c.eax == 0x18B0887Bu;  // 007A0727 cmp eax, 0x18B0887B
                    goto loc_007A0586;  // 007A072C jmp 0x007A0586
                }
                if (c.eax == 0x19738AF8u) goto loc_007A058C;  // 007A0736 jz 0x007A058C
                if (c.eax == 0x19A3D654u) goto loc_007A058C;  // 007A0741 jz 0x007A058C
                zf = c.eax == 0x1A7E7545u;  // 007A0747 cmp eax, 0x1A7E7545
                goto loc_007A19D2;  // 007A074C jmp 0x007A19D2
            }
            if (c.eax <= 0x1CCAAAF3u) {  // 007A0756 jnbe 0x007A077E
                if (c.eax == 0x1CCAAAF3u) goto loc_007A02B0;  // 007A0758 jz 0x007A02B0
                if (c.eax == 0x1B231515u) goto loc_007A19D8;  // 007A0763 jz 0x007A19D8
                if (c.eax == 0x1CC418A4u) goto loc_007A19D8;  // 007A076E jz 0x007A19D8
                zf = c.eax == 0x1CC76848u;  // 007A0774 cmp eax, 0x1CC76848
                goto loc_007A19D2;  // 007A0779 jmp 0x007A19D2
            }
            if (c.eax == 0x1DE0C645u) goto loc_007A0B89;  // 007A0783 jz 0x007A0B89
            zf = c.eax == 0x1E0D2E88u;  // 007A0789 cmp eax, 0x1E0D2E88
            goto loc_007A19D2;  // 007A078E jmp 0x007A19D2
        }
        if (c.eax <= 0x2181000Bu) {  // 007A0798 jnbe 0x007A07E2
            if (c.eax == 0x2181000Bu) goto loc_007A0B89;  // 007A079A jz 0x007A0B89
            if (c.eax <= 0x20B11EFCu) {  // 007A07A5 jnbe 0x007A07CD
                if (c.eax == 0x20B11EFCu) goto loc_007A02B0;  // 007A07A7 jz 0x007A02B0
                if (c.eax == 0x1EA97196u) goto loc_007A058C;  // 007A07B2 jz 0x007A058C
                if (c.eax == 0x1EE3F374u) goto loc_007A02B0;  // 007A07BD jz 0x007A02B0
                zf = c.eax == 0x1FBF2135u;  // 007A07C3 cmp eax, 0x1FBF2135
                goto loc_007A19D2;  // 007A07C8 jmp 0x007A19D2
            }
            if (c.eax == 0x210B183Cu) goto loc_007A19D8;  // 007A07D2 jz 0x007A19D8
            zf = c.eax == 0x217D7784u;  // 007A07D8 cmp eax, 0x217D7784
            goto loc_007A0586;  // 007A07DD jmp 0x007A0586
        }
        if (c.eax <= 0x227464A0u) {  // 007A07E7 jnbe 0x007A080F
            if (c.eax == 0x227464A0u) goto loc_007A02B0;  // 007A07E9 jz 0x007A02B0
            if (c.eax == 0x22282CA0u) goto loc_007A19D8;  // 007A07F4 jz 0x007A19D8
            if (c.eax == 0x2263CE3Du) goto loc_007A02B0;  // 007A07FF jz 0x007A02B0
            zf = c.eax == 0x2266F963u;  // 007A0805 cmp eax, 0x2266F963
            goto loc_007A02AE;  // 007A080A jmp 0x007A02AE
        }
        if (c.eax == 0x22950D34u) goto loc_007A19D8;  // 007A0814 jz 0x007A19D8
        zf = c.eax == 0x2297B461u;  // 007A081A cmp eax, 0x2297B461
        goto loc_007A040E;  // 007A081F jmp 0x007A040E
    }
    if (c.eax <= 0x2CD69A2Au) {  // 007A0829 jnbe 0x007A090E
        if (c.eax != 0x2CD69A2Au) {  // 007A082F jz 0x007A08D1
            if (c.eax <= 0x27ED5A85u) {  // 007A083A jnbe 0x007A088F
                if (c.eax == 0x27ED5A85u) goto loc_007A02B0;  // 007A083C jz 0x007A02B0
                if (c.eax <= 0x25BF26C6u) {  // 007A0847 jnbe 0x007A086F
                    if (c.eax == 0x25BF26C6u) goto loc_007A0414;  // 007A0849 jz 0x007A0414
                    if (c.eax == 0x230139DEu) goto loc_007A130A;  // 007A0854 jz 0x007A130A
                    if (c.eax == 0x236FC839u) goto loc_007A0539;  // 007A085F jz 0x007A0539
                    zf = c.eax == 0x257ACBA4u;  // 007A0865 cmp eax, 0x257ACBA4
                    goto loc_007A02AE;  // 007A086A jmp 0x007A02AE
                }
                if (c.eax == 0x262B2A4Bu) goto loc_007A058C;  // 007A0874 jz 0x007A058C
                if (c.eax == 0x2663B762u) goto loc_007A02B0;  // 007A087F jz 0x007A02B0
                zf = c.eax == 0x27CC2178u;  // 007A0885 cmp eax, 0x27CC2178
                goto loc_007A0533;  // 007A088A jmp 0x007A0533
            }
            if (c.eax <= 0x28CE30A6u) {  // 007A0894 jnbe 0x007A08BC
                if (c.eax == 0x28CE30A6u) goto loc_007A19D8;  // 007A0896 jz 0x007A19D8
                if (c.eax == 0x27F6BBD8u) goto loc_007A02B0;  // 007A08A1 jz 0x007A02B0
                if (c.eax == 0x2861269Au) goto loc_007A02B0;  // 007A08AC jz 0x007A02B0
                zf = c.eax == 0x28667A5Bu;  // 007A08B2 cmp eax, 0x28667A5B
                goto loc_007A0533;  // 007A08B7 jmp 0x007A0533
            }
            if (c.eax == 0x2A11980Eu) goto loc_007A19D8;  // 007A08C1 jz 0x007A19D8
            zf = c.eax == 0x2AFA5406u;  // 007A08C7 cmp eax, 0x2AFA5406
            goto loc_007A0B83;  // 007A08CC jmp 0x007A0B83
        }
        c.eax = R32(c.esp + 0x8u);  // 007A08D1 mov eax, [esp+0x08]
        if (c.eax != 0) {  // 007A08D7 jz 0x007A08DF
            W32(c.eax, 0x0u);  // 007A08D9 mov dword ptr [eax], 0x00
        }
        c.eax = R32(c.esp + 0xCu);  // 007A08DF mov eax, [esp+0x0C]
        if (c.eax != 0) {  // 007A08E5 jz 0x007A08ED
            W32(c.eax, 0x45E270u);  // 007A08E7 mov dword ptr [eax], 0x45E270
        }
        c.eax = R32(c.esp + 0x10u);  // 007A08ED mov eax, [esp+0x10]
        if (c.eax != 0) {  // 007A08F3 jz 0x007A08FB
            W32(c.eax, 0x0u);  // 007A08F5 mov dword ptr [eax], 0x00
        }
        c.eax = R32(c.esp + 0x14u);  // 007A08FB mov eax, [esp+0x14]
        if (c.eax == 0) goto loc_007A02E8;  // 007A0901 jz 0x007A02E8
        W32(c.eax, 0x45E330u);  // 007A0907 mov dword ptr [eax], 0x45E330
        return Ret(c);  // 007A090D ret
    }
    if (c.eax <= 0x2EBDBC24u) {  // 007A0913 jnbe 0x007A095D
        if (c.eax == 0x2EBDBC24u) goto loc_007A02B0;  // 007A0915 jz 0x007A02B0
        if (c.eax <= 0x2DAE9972u) {  // 007A0920 jnbe 0x007A0948
            if (c.eax == 0x2DAE9972u) goto loc_007A19D8;  // 007A0922 jz 0x007A19D8
            if (c.eax == 0x2CDBAAD4u) goto loc_007A058C;  // 007A092D jz 0x007A058C
            if (c.eax == 0x2D4A70B5u) goto loc_007A0414;  // 007A0938 jz 0x007A0414
            zf = c.eax == 0x2D7DB3F6u;  // 007A093E cmp eax, 0x2D7DB3F6
            goto loc_007A1304;  // 007A0943 jmp 0x007A1304
        }
        if (c.eax == 0x2DF5BA35u) goto loc_007A02B0;  // 007A094D jz 0x007A02B0
        zf = c.eax == 0x2E267BEBu;  // 007A0953 cmp eax, 0x2E267BEB
        goto loc_007A0533;  // 007A0958 jmp 0x007A0533
    }
    if (c.eax <= 0x2F66B4D8u) {  // 007A0962 jnbe 0x007A09C8
        if (c.eax == 0x2F66B4D8u) goto loc_007A02B0;  // 007A0964 jz 0x007A02B0
        if (c.eax == 0x2EECEFB8u) goto loc_007A058C;  // 007A096F jz 0x007A058C
        if (c.eax == 0x2F2D9764u) goto loc_007A02B0;  // 007A097A jz 0x007A02B0
        if (c.eax != 0x2F31323Bu) goto loc_007A02E8;  // 007A0985 jnz 0x007A02E8
        c.eax = R32(c.esp + 0x8u);  // 007A098B mov eax, [esp+0x08]
        if (c.eax != 0) {  // 007A0991 jz 0x007A0999
            W32(c.eax, 0x0u);  // 007A0993 mov dword ptr [eax], 0x00
        }
        c.eax = R32(c.esp + 0xCu);  // 007A0999 mov eax, [esp+0x0C]
        if (c.eax != 0) {  // 007A099F jz 0x007A09A7
            W32(c.eax, 0x458F30u);  // 007A09A1 mov dword ptr [eax], 0x458F30
        }
        c.eax = R32(c.esp + 0x10u);  // 007A09A7 mov eax, [esp+0x10]
        if (c.eax != 0) {  // 007A09AD jz 0x007A09B5
            W32(c.eax, 0x0u);  // 007A09AF mov dword ptr [eax], 0x00
        }
        c.eax = R32(c.esp + 0x14u);  // 007A09B5 mov eax, [esp+0x14]
        if (c.eax == 0) goto loc_007A02E8;  // 007A09BB jz 0x007A02E8
        W32(c.eax, 0x458EC0u);  // 007A09C1 mov dword ptr [eax], 0x458EC0
        return Ret(c);  // 007A09C7 ret
    }
    if (c.eax == 0x2F68C7A5u) goto loc_007A0539;  // 007A09CD jz 0x007A0539
    zf = c.eax == 0x30248704u;  // 007A09D3 cmp eax, 0x30248704
    goto loc_007A1304;  // 007A09D8 jmp 0x007A1304
loc_007A09DD:
    if (c.eax > 0x65637EE2u) goto loc_007A0D34;  // 007A09E2 jnbe 0x007A0D34
    if (c.eax == 0x65637EE2u) goto loc_007A1489;  // 007A09E8 jz 0x007A1489
    if (c.eax <= 0x4C9E9556u) {  // 007A09F3 jnbe 0x007A0B3D
        if (c.eax == 0x4C9E9556u) goto loc_007A0539;  // 007A09F9 jz 0x007A0539
        if (c.eax <= 0x3FD9BE84u) {  // 007A0A04 jnbe 0x007A0AAC
            if (c.eax == 0x3FD9BE84u) goto loc_007A0B89;  // 007A0A0A jz 0x007A0B89
            if (c.eax <= 0x35F3ABC6u) {  // 007A0A15 jnbe 0x007A0A6A
                if (c.eax == 0x35F3ABC6u) goto loc_007A19D8;  // 007A0A17 jz 0x007A19D8
                if (c.eax <= 0x33A4EA6Cu) {  // 007A0A22 jnbe 0x007A0A4A
                    if (c.eax == 0x33A4EA6Cu) goto loc_007A02B0;  // 007A0A24 jz 0x007A02B0
                    if (c.eax == 0x32222D6Eu) goto loc_007A02B0;  // 007A0A2F jz 0x007A02B0
                    if (c.eax == 0x32292CF8u) goto loc_007A02B0;  // 007A0A3A jz 0x007A02B0
                    zf = c.eax == 0x33197128u;  // 007A0A40 cmp eax, 0x33197128
                    goto loc_007A19D2;  // 007A0A45 jmp 0x007A19D2
                }
                if (c.eax == 0x34314719u) goto loc_007A058C;  // 007A0A4F jz 0x007A058C
                if (c.eax == 0x358AD77Bu) goto loc_007A0B89;  // 007A0A5A jz 0x007A0B89
                zf = c.eax == 0x35EE66AFu;  // 007A0A60 cmp eax, 0x35EE66AF
                goto loc_007A040E;  // 007A0A65 jmp 0x007A040E
            }
            if (c.eax <= 0x3BFCF651u) {  // 007A0A6F jnbe 0x007A0A97
                if (c.eax == 0x3BFCF651u) goto loc_007A19D8;  // 007A0A71 jz 0x007A19D8
                if (c.eax == 0x380A75C4u) goto loc_007A02B0;  // 007A0A7C jz 0x007A02B0
                if (c.eax == 0x384AD510u) goto loc_007A04AD;  // 007A0A87 jz 0x007A04AD
                zf = c.eax == 0x3873520Au;  // 007A0A8D cmp eax, 0x3873520A
                goto loc_007A040E;  // 007A0A92 jmp 0x007A040E
            }
            if (c.eax == 0x3D130364u) goto loc_007A130A;  // 007A0A9C jz 0x007A130A
            zf = c.eax == 0x3DBA7DEAu;  // 007A0AA2 cmp eax, 0x3DBA7DEA
            goto loc_007A040E;  // 007A0AA7 jmp 0x007A040E
        }
        if (c.eax <= 0x474F5086u) {  // 007A0AB1 jnbe 0x007A0AFB
            if (c.eax == 0x474F5086u) goto loc_007A0E2C;  // 007A0AB3 jz 0x007A0E2C
            if (c.eax <= 0x42F377F3u) {  // 007A0ABE jnbe 0x007A0AE6
                if (c.eax == 0x42F377F3u) goto loc_007A0B89;  // 007A0AC0 jz 0x007A0B89
                if (c.eax == 0x41A569D7u) goto loc_007A0414;  // 007A0ACB jz 0x007A0414
                if (c.eax == 0x41A849D7u) goto loc_007A19D8;  // 007A0AD6 jz 0x007A19D8
                zf = c.eax == 0x4225D5C5u;  // 007A0ADC cmp eax, 0x4225D5C5
                goto loc_007A0533;  // 007A0AE1 jmp 0x007A0533
            }
            if (c.eax == 0x460BF109u) goto loc_007A02B0;  // 007A0AEB jz 0x007A02B0
            zf = c.eax == 0x46861906u;  // 007A0AF1 cmp eax, 0x46861906
            goto loc_007A19D2;  // 007A0AF6 jmp 0x007A19D2
        }
        if (c.eax <= 0x4B1FAFE5u) {  // 007A0B00 jnbe 0x007A0B28
            if (c.eax == 0x4B1FAFE5u) goto loc_007A02B0;  // 007A0B02 jz 0x007A02B0
            if (c.eax == 0x484FD687u) goto loc_007A02B0;  // 007A0B0D jz 0x007A02B0
            if (c.eax == 0x4A3B5A6Cu) goto loc_007A02B0;  // 007A0B18 jz 0x007A02B0
            zf = c.eax == 0x4AF51227u;  // 007A0B1E cmp eax, 0x4AF51227
            goto loc_007A02AE;  // 007A0B23 jmp 0x007A02AE
        }
        if (c.eax == 0x4C5A47B9u) goto loc_007A02B0;  // 007A0B2D jz 0x007A02B0
        zf = c.eax == 0x4C7E3571u;  // 007A0B33 cmp eax, 0x4C7E3571
        goto loc_007A02AE;  // 007A0B38 jmp 0x007A02AE
    }
    if (c.eax > 0x59CB9DD1u) goto loc_007A0C61;  // 007A0B42 jnbe 0x007A0C61
    if (c.eax == 0x59CB9DD1u) goto loc_007A0B89;  // 007A0B48 jz 0x007A0B89
    if (c.eax > 0x54E90118u) goto loc_007A0C1F;  // 007A0B4F jnbe 0x007A0C1F
    if (c.eax == 0x54E90118u) goto loc_007A02B0;  // 007A0B55 jz 0x007A02B0
    if (c.eax > 0x4F7C0A56u) goto loc_007A0BC6;  // 007A0B60 jnbe 0x007A0BC6
    if (c.eax == 0x4F7C0A56u) goto loc_007A1150;  // 007A0B62 jz 0x007A1150
    if (c.eax == 0x4CED49F6u) goto loc_007A0CA0;  // 007A0B6D jz 0x007A0CA0
    if (c.eax == 0x4D917BA7u) goto loc_007A02B0;  // 007A0B78 jz 0x007A02B0
    zf = c.eax == 0x4DE32B74u;  // 007A0B7E cmp eax, 0x4DE32B74
loc_007A0B83:
    if (!zf) goto loc_007A02E8;  // 007A0B83 jnz 0x007A02E8
loc_007A0B89:
    c.eax = R32(c.esp + 0x8u);  // 007A0B89 mov eax, [esp+0x08]
    if (c.eax != 0) {  // 007A0B8F jz 0x007A0B97
        W32(c.eax, 0x0u);  // 007A0B91 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 007A0B97 mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 007A0B9D jz 0x007A0BA5
        W32(c.eax, 0x458F30u);  // 007A0B9F mov dword ptr [eax], 0x458F30
    }
    c.eax = R32(c.esp + 0x10u);  // 007A0BA5 mov eax, [esp+0x10]
    if (c.eax != 0) {  // 007A0BAB jz 0x007A0BB3
        W32(c.eax, 0x0u);  // 007A0BAD mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 007A0BB3 mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_007A02E8;  // 007A0BB9 jz 0x007A02E8
    W32(c.eax, 0x458EC0u);  // 007A0BBF mov dword ptr [eax], 0x458EC0
    return Ret(c);  // 007A0BC5 ret
loc_007A0BC6:
    if (c.eax == 0x512D9463u) goto loc_007A0BE2;  // 007A0BCB jz 0x007A0BE2
    if (c.eax == 0x515816FAu) goto loc_007A0414;  // 007A0BD2 jz 0x007A0414
    zf = c.eax == 0x521B4BF0u;  // 007A0BD8 cmp eax, 0x521B4BF0
    goto loc_007A02AE;  // 007A0BDD jmp 0x007A02AE
loc_007A0BE2:
    c.eax = R32(c.esp + 0x8u);  // 007A0BE2 mov eax, [esp+0x08]
    if (c.eax != 0) {  // 007A0BE8 jz 0x007A0BF0
        W32(c.eax, 0x0u);  // 007A0BEA mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 007A0BF0 mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 007A0BF6 jz 0x007A0BFE
        W32(c.eax, 0x45E1B0u);  // 007A0BF8 mov dword ptr [eax], 0x45E1B0
    }
    c.eax = R32(c.esp + 0x10u);  // 007A0BFE mov eax, [esp+0x10]
    if (c.eax != 0) {  // 007A0C04 jz 0x007A0C0C
        W32(c.eax, 0x0u);  // 007A0C06 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 007A0C0C mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_007A02E8;  // 007A0C12 jz 0x007A02E8
    W32(c.eax, 0x45E330u);  // 007A0C18 mov dword ptr [eax], 0x45E330
    return Ret(c);  // 007A0C1E ret
loc_007A0C1F:
    if (c.eax <= 0x56AED3DAu) {  // 007A0C24 jnbe 0x007A0C4C
        if (c.eax == 0x56AED3DAu) goto loc_007A02B0;  // 007A0C26 jz 0x007A02B0
        if (c.eax == 0x552CFCABu) goto loc_007A058C;  // 007A0C31 jz 0x007A058C
        if (c.eax == 0x5553515Du) goto loc_007A0539;  // 007A0C3C jz 0x007A0539
        zf = c.eax == 0x55576ED6u;  // 007A0C42 cmp eax, 0x55576ED6
        goto loc_007A19D2;  // 007A0C47 jmp 0x007A19D2
    }
    if (c.eax == 0x58489939u) goto loc_007A19D8;  // 007A0C51 jz 0x007A19D8
    zf = c.eax == 0x599FDCF6u;  // 007A0C57 cmp eax, 0x599FDCF6
    goto loc_007A02AE;  // 007A0C5C jmp 0x007A02AE
loc_007A0C61:
    if (c.eax > 0x6067ECE3u) goto loc_007A0CF2;  // 007A0C66 jnbe 0x007A0CF2
    if (c.eax == 0x6067ECE3u) goto loc_007A02B0;  // 007A0C6C jz 0x007A02B0
    if (c.eax > 0x5F01D656u) goto loc_007A0CDD;  // 007A0C77 jnbe 0x007A0CDD
    if (c.eax == 0x5F01D656u) goto loc_007A02B0;  // 007A0C79 jz 0x007A02B0
    if (c.eax == 0x5CD3D8B8u) goto loc_007A02B0;  // 007A0C84 jz 0x007A02B0
    if (c.eax == 0x5E1A2A0Cu) goto loc_007A02B0;  // 007A0C8F jz 0x007A02B0
    zf = c.eax == 0x5E241A2Au;  // 007A0C95 cmp eax, 0x5E241A2A
loc_007A0C9A:
    if (!zf) goto loc_007A02E8;  // 007A0C9A jnz 0x007A02E8
loc_007A0CA0:
    c.eax = R32(c.esp + 0x8u);  // 007A0CA0 mov eax, [esp+0x08]
    if (c.eax != 0) {  // 007A0CA6 jz 0x007A0CAE
        W32(c.eax, 0x0u);  // 007A0CA8 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 007A0CAE mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 007A0CB4 jz 0x007A0CBC
        W32(c.eax, 0x45CFD0u);  // 007A0CB6 mov dword ptr [eax], 0x45CFD0
    }
    c.eax = R32(c.esp + 0x10u);  // 007A0CBC mov eax, [esp+0x10]
    if (c.eax != 0) {  // 007A0CC2 jz 0x007A0CCA
        W32(c.eax, 0x0u);  // 007A0CC4 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 007A0CCA mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_007A02E8;  // 007A0CD0 jz 0x007A02E8
    W32(c.eax, 0x45E330u);  // 007A0CD6 mov dword ptr [eax], 0x45E330
    return Ret(c);  // 007A0CDC ret
loc_007A0CDD:
    if (c.eax == 0x60046515u) goto loc_007A02B0;  // 007A0CE2 jz 0x007A02B0
    zf = c.eax == 0x602384D4u;  // 007A0CE8 cmp eax, 0x602384D4
    goto loc_007A0586;  // 007A0CED jmp 0x007A0586
loc_007A0CF2:
    if (c.eax <= 0x629AFC27u) {  // 007A0CF7 jnbe 0x007A0D1F
        if (c.eax == 0x629AFC27u) goto loc_007A02B0;  // 007A0CF9 jz 0x007A02B0
        if (c.eax == 0x60A41C54u) goto loc_007A02B0;  // 007A0D04 jz 0x007A02B0
        if (c.eax == 0x60D7DF22u) goto loc_007A02B0;  // 007A0D0F jz 0x007A02B0
        zf = c.eax == 0x62271501u;  // 007A0D15 cmp eax, 0x62271501
        goto loc_007A02AE;  // 007A0D1A jmp 0x007A02AE
    }
    if (c.eax == 0x644536D0u) goto loc_007A02B0;  // 007A0D24 jz 0x007A02B0
    zf = c.eax == 0x64D387A6u;  // 007A0D2A cmp eax, 0x64D387A6
    goto loc_007A19D2;  // 007A0D2F jmp 0x007A19D2
loc_007A0D34:
    if (c.eax > 0x764918AEu) goto loc_007A0F3C;  // 007A0D39 jnbe 0x007A0F3C
    if (c.eax == 0x764918AEu) goto loc_007A0B89;  // 007A0D3F jz 0x007A0B89
    if (c.eax > 0x6E62EEDDu) goto loc_007A0E69;  // 007A0D4A jnbe 0x007A0E69
    if (c.eax == 0x6E62EEDDu) goto loc_007A0414;  // 007A0D50 jz 0x007A0414
    if (c.eax <= 0x6A80EC39u) {  // 007A0D5B jnbe 0x007A0DB0
        if (c.eax == 0x6A80EC39u) goto loc_007A0414;  // 007A0D5D jz 0x007A0414
        if (c.eax <= 0x66DB43F0u) {  // 007A0D68 jnbe 0x007A0D90
            if (c.eax == 0x66DB43F0u) goto loc_007A0414;  // 007A0D6A jz 0x007A0414
            if (c.eax == 0x6671D055u) goto loc_007A0539;  // 007A0D75 jz 0x007A0539
            if (c.eax == 0x66973BEEu) goto loc_007A130A;  // 007A0D80 jz 0x007A130A
            zf = c.eax == 0x66A44409u;  // 007A0D86 cmp eax, 0x66A44409
            goto loc_007A1304;  // 007A0D8B jmp 0x007A1304
        }
        if (c.eax == 0x677E856Bu) goto loc_007A0BE2;  // 007A0D95 jz 0x007A0BE2
        if (c.eax == 0x682EA6E9u) goto loc_007A130A;  // 007A0DA0 jz 0x007A130A
        zf = c.eax == 0x6937C3B9u;  // 007A0DA6 cmp eax, 0x6937C3B9
        goto loc_007A040E;  // 007A0DAB jmp 0x007A040E
    }
    if (c.eax <= 0x6CFAD87Au) {  // 007A0DB5 jnbe 0x007A0E16
        if (c.eax == 0x6CFAD87Au) goto loc_007A19D8;  // 007A0DB7 jz 0x007A19D8
        if (c.eax != 0x6BD99ABBu) {  // 007A0DC2 jz 0x007A0DD9
            if (c.eax == 0x6C663E5Fu) goto loc_007A0414;  // 007A0DC9 jz 0x007A0414
            zf = c.eax == 0x6C663F49u;  // 007A0DCF cmp eax, 0x6C663F49
            goto loc_007A040E;  // 007A0DD4 jmp 0x007A040E
        }
        c.eax = R32(c.esp + 0x8u);  // 007A0DD9 mov eax, [esp+0x08]
        if (c.eax != 0) {  // 007A0DDF jz 0x007A0DE7
            W32(c.eax, 0x0u);  // 007A0DE1 mov dword ptr [eax], 0x00
        }
        c.eax = R32(c.esp + 0xCu);  // 007A0DE7 mov eax, [esp+0x0C]
        if (c.eax != 0) {  // 007A0DED jz 0x007A0DF5
            W32(c.eax, 0x458F30u);  // 007A0DEF mov dword ptr [eax], 0x458F30
        }
        c.eax = R32(c.esp + 0x10u);  // 007A0DF5 mov eax, [esp+0x10]
        if (c.eax != 0) {  // 007A0DFB jz 0x007A0E03
            W32(c.eax, 0x0u);  // 007A0DFD mov dword ptr [eax], 0x00
        }
        c.eax = R32(c.esp + 0x14u);  // 007A0E03 mov eax, [esp+0x14]
        if (c.eax == 0) goto loc_007A02E8;  // 007A0E09 jz 0x007A02E8
        W32(c.eax, 0x458EC0u);  // 007A0E0F mov dword ptr [eax], 0x458EC0
        return Ret(c);  // 007A0E15 ret
    }
    if (c.eax == 0x6D482943u) goto loc_007A19D8;  // 007A0E1B jz 0x007A19D8
    if (c.eax != 0x6DCB7C56u) goto loc_007A02E8;  // 007A0E26 jnz 0x007A02E8
loc_007A0E2C:
    c.eax = R32(c.esp + 0x8u);  // 007A0E2C mov eax, [esp+0x08]
    if (c.eax != 0) {  // 007A0E32 jz 0x007A0E3A
        W32(c.eax, 0x0u);  // 007A0E34 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 007A0E3A mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 007A0E40 jz 0x007A0E48
        W32(c.eax, 0x458F30u);  // 007A0E42 mov dword ptr [eax], 0x458F30
    }
    c.eax = R32(c.esp + 0x10u);  // 007A0E48 mov eax, [esp+0x10]
    if (c.eax != 0) {  // 007A0E4E jz 0x007A0E56
        W32(c.eax, 0x0u);  // 007A0E50 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 007A0E56 mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_007A02E8;  // 007A0E5C jz 0x007A02E8
    W32(c.eax, 0x458EC0u);  // 007A0E62 mov dword ptr [eax], 0x458EC0
    return Ret(c);  // 007A0E68 ret
loc_007A0E69:
    if (c.eax > 0x72E59FFDu) goto loc_007A0EFA;  // 007A0E6E jnbe 0x007A0EFA
    if (c.eax == 0x72E59FFDu) goto loc_007A0B89;  // 007A0E74 jz 0x007A0B89
    if (c.eax > 0x70C2E5BBu) goto loc_007A0EE5;  // 007A0E7F jnbe 0x007A0EE5
    if (c.eax == 0x70C2E5BBu) goto loc_007A02B0;  // 007A0E81 jz 0x007A02B0
    if (c.eax == 0x6E688ECDu) goto loc_007A0539;  // 007A0E8C jz 0x007A0539
    if (c.eax == 0x6F631B0Eu) goto loc_007A0B89;  // 007A0E97 jz 0x007A0B89
    zf = c.eax == 0x6FF72745u;  // 007A0E9D cmp eax, 0x6FF72745
loc_007A0EA2:
    if (!zf) goto loc_007A02E8;  // 007A0EA2 jnz 0x007A02E8
loc_007A0EA8:
    c.eax = R32(c.esp + 0x8u);  // 007A0EA8 mov eax, [esp+0x08]
    if (c.eax != 0) {  // 007A0EAE jz 0x007A0EB6
        W32(c.eax, 0x0u);  // 007A0EB0 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 007A0EB6 mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 007A0EBC jz 0x007A0EC4
        W32(c.eax, 0x458E40u);  // 007A0EBE mov dword ptr [eax], 0x458E40
    }
    c.eax = R32(c.esp + 0x10u);  // 007A0EC4 mov eax, [esp+0x10]
    if (c.eax != 0) {  // 007A0ECA jz 0x007A0ED2
        W32(c.eax, 0x0u);  // 007A0ECC mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 007A0ED2 mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_007A02E8;  // 007A0ED8 jz 0x007A02E8
    W32(c.eax, 0x458F20u);  // 007A0EDE mov dword ptr [eax], 0x458F20
    return Ret(c);  // 007A0EE4 ret
loc_007A0EE5:
    if (c.eax == 0x7212D405u) goto loc_007A02B0;  // 007A0EEA jz 0x007A02B0
    zf = c.eax == 0x7212D513u;  // 007A0EF0 cmp eax, 0x7212D513
    goto loc_007A02AE;  // 007A0EF5 jmp 0x007A02AE
loc_007A0EFA:
    if (c.eax <= 0x7599373Du) {  // 007A0EFF jnbe 0x007A0F27
        if (c.eax == 0x7599373Du) goto loc_007A02B0;  // 007A0F01 jz 0x007A02B0
        if (c.eax == 0x73623F0Du) goto loc_007A02B0;  // 007A0F0C jz 0x007A02B0
        if (c.eax == 0x747CDE6Cu) goto loc_007A02B0;  // 007A0F17 jz 0x007A02B0
        zf = c.eax == 0x75545F54u;  // 007A0F1D cmp eax, 0x75545F54
        goto loc_007A19D2;  // 007A0F22 jmp 0x007A19D2
    }
    if (c.eax == 0x75C85F71u) goto loc_007A058C;  // 007A0F2C jz 0x007A058C
    zf = c.eax == 0x75F8CAEAu;  // 007A0F32 cmp eax, 0x75F8CAEA
    goto loc_007A19D2;  // 007A0F37 jmp 0x007A19D2
loc_007A0F3C:
    if (c.eax <= 0x7B6F1CB4u) {  // 007A0F41 jnbe 0x007A0FDE
        if (c.eax == 0x7B6F1CB4u) goto loc_007A058C;  // 007A0F47 jz 0x007A058C
        if (c.eax <= 0x78063481u) {  // 007A0F52 jnbe 0x007A0F9C
            if (c.eax == 0x78063481u) goto loc_007A02B0;  // 007A0F54 jz 0x007A02B0
            if (c.eax <= 0x77749BE9u) {  // 007A0F5F jnbe 0x007A0F87
                if (c.eax == 0x77749BE9u) goto loc_007A02B0;  // 007A0F61 jz 0x007A02B0
                if (c.eax == 0x766FE577u) goto loc_007A0414;  // 007A0F6C jz 0x007A0414
                if (c.eax == 0x77123C0Fu) goto loc_007A02B0;  // 007A0F77 jz 0x007A02B0
                zf = c.eax == 0x77123D19u;  // 007A0F7D cmp eax, 0x77123D19
                goto loc_007A02AE;  // 007A0F82 jmp 0x007A02AE
            }
            if (c.eax == 0x7790B9A1u) goto loc_007A02B0;  // 007A0F8C jz 0x007A02B0
            zf = c.eax == 0x77F1E6FAu;  // 007A0F92 cmp eax, 0x77F1E6FA
            goto loc_007A02AE;  // 007A0F97 jmp 0x007A02AE
        }
        if (c.eax <= 0x7AB1FDF4u) {  // 007A0FA1 jnbe 0x007A0FC9
            if (c.eax == 0x7AB1FDF4u) goto loc_007A02B0;  // 007A0FA3 jz 0x007A02B0
            if (c.eax == 0x788065EBu) goto loc_007A058C;  // 007A0FAE jz 0x007A058C
            if (c.eax == 0x7954A99Eu) goto loc_007A02B0;  // 007A0FB9 jz 0x007A02B0
            zf = c.eax == 0x7A6BF1DDu;  // 007A0FBF cmp eax, 0x7A6BF1DD
            goto loc_007A19D2;  // 007A0FC4 jmp 0x007A19D2
        }
        if (c.eax == 0x7AEB941Au) goto loc_007A0EA8;  // 007A0FCE jz 0x007A0EA8
        zf = c.eax == 0x7B1E85BAu;  // 007A0FD4 cmp eax, 0x7B1E85BA
        goto loc_007A02AE;  // 007A0FD9 jmp 0x007A02AE
    }
    if (c.eax <= 0x8007A3D3u) {  // 007A0FE3 jnbe 0x007A102D
        if (c.eax == 0x8007A3D3u) goto loc_007A19D8;  // 007A0FE5 jz 0x007A19D8
        if (c.eax <= 0x7D9F2C49u) {  // 007A0FF0 jnbe 0x007A1018
            if (c.eax == 0x7D9F2C49u) goto loc_007A0539;  // 007A0FF2 jz 0x007A0539
            if (c.eax == 0x7B74EA2Fu) goto loc_007A02B0;  // 007A0FFD jz 0x007A02B0
            if (c.eax == 0x7BC62F6Eu) goto loc_007A0B89;  // 007A1008 jz 0x007A0B89
            zf = c.eax == 0x7C52AC8Eu;  // 007A100E cmp eax, 0x7C52AC8E
            goto loc_007A19D2;  // 007A1013 jmp 0x007A19D2
        }
        if (c.eax == 0x7F3C9F90u) goto loc_007A02B0;  // 007A101D jz 0x007A02B0
        zf = c.eax == 0x7FA1FC35u;  // 007A1023 cmp eax, 0x7FA1FC35
        goto loc_007A02AE;  // 007A1028 jmp 0x007A02AE
    }
    if (c.eax <= 0x807116C4u) {  // 007A1032 jnbe 0x007A105A
        if (c.eax == 0x807116C4u) goto loc_007A0414;  // 007A1034 jz 0x007A0414
        if (c.eax == 0x8035694Du) goto loc_007A19D8;  // 007A103F jz 0x007A19D8
        if (c.eax == 0x8064B64Fu) goto loc_007A19D8;  // 007A104A jz 0x007A19D8
        zf = c.eax == 0x80658B23u;  // 007A1050 cmp eax, 0x80658B23
        goto loc_007A02AE;  // 007A1055 jmp 0x007A02AE
    }
    if (c.eax == 0x80BDB846u) goto loc_007A058C;  // 007A105F jz 0x007A058C
    zf = c.eax == 0x80CAB64Fu;  // 007A1065 cmp eax, 0x80CAB64F
    goto loc_007A02AE;  // 007A106A jmp 0x007A02AE
loc_007A106F:
    if (c.eax > 0xBE149B8Cu) goto loc_007A16C8;  // 007A1074 jnbe 0x007A16C8
    if (c.eax == 0xBE149B8Cu) goto loc_007A0414;  // 007A107A jz 0x007A0414
    if (c.eax > 0xA027AABFu) goto loc_007A13CF;  // 007A1085 jnbe 0x007A13CF
    if (c.eax == 0xA027AABFu) goto loc_007A02B0;  // 007A108B jz 0x007A02B0
    if (c.eax > 0x93348A05u) goto loc_007A121E;  // 007A1096 jnbe 0x007A121E
    if (c.eax == 0x93348A05u) goto loc_007A130A;  // 007A109C jz 0x007A130A
    if (c.eax > 0x872C50BFu) goto loc_007A118D;  // 007A10A7 jnbe 0x007A118D
    if (c.eax == 0x872C50BFu) goto loc_007A02B0;  // 007A10AD jz 0x007A02B0
    if (c.eax <= 0x83048760u) {  // 007A10B8 jnbe 0x007A110D
        if (c.eax == 0x83048760u) goto loc_007A19D8;  // 007A10BA jz 0x007A19D8
        if (c.eax <= 0x8166D37Cu) {  // 007A10C5 jnbe 0x007A10ED
            if (c.eax == 0x8166D37Cu) goto loc_007A0414;  // 007A10C7 jz 0x007A0414
            if (c.eax == 0x8109A0A9u) goto loc_007A02B0;  // 007A10D2 jz 0x007A02B0
            if (c.eax == 0x810BB259u) goto loc_007A02B0;  // 007A10DD jz 0x007A02B0
            zf = c.eax == 0x8135A338u;  // 007A10E3 cmp eax, 0x8135A338
            goto loc_007A02AE;  // 007A10E8 jmp 0x007A02AE
        }
        if (c.eax == 0x8177124Fu) goto loc_007A02B0;  // 007A10F2 jz 0x007A02B0
        if (c.eax == 0x81EA0DD3u) goto loc_007A19D8;  // 007A10FD jz 0x007A19D8
        zf = c.eax == 0x81F1FDCBu;  // 007A1103 cmp eax, 0x81F1FDCB
        goto loc_007A0B83;  // 007A1108 jmp 0x007A0B83
    }
    if (c.eax <= 0x846E4EEAu) {  // 007A1112 jnbe 0x007A113A
        if (c.eax == 0x846E4EEAu) goto loc_007A0EA8;  // 007A1114 jz 0x007A0EA8
        if (c.eax == 0x838D6A89u) goto loc_007A0414;  // 007A111F jz 0x007A0414
        if (c.eax == 0x83CCAF2Au) goto loc_007A058C;  // 007A112A jz 0x007A058C
        zf = c.eax == 0x846E35F4u;  // 007A1130 cmp eax, 0x846E35F4
        goto loc_007A02AE;  // 007A1135 jmp 0x007A02AE
    }
    if (c.eax == 0x8473DD9Du) goto loc_007A02B0;  // 007A113F jz 0x007A02B0
    if (c.eax != 0x85644AAAu) goto loc_007A02E8;  // 007A114A jnz 0x007A02E8
loc_007A1150:
    c.eax = R32(c.esp + 0x8u);  // 007A1150 mov eax, [esp+0x08]
    if (c.eax != 0) {  // 007A1156 jz 0x007A115E
        W32(c.eax, 0x0u);  // 007A1158 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 007A115E mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 007A1164 jz 0x007A116C
        W32(c.eax, 0x45D030u);  // 007A1166 mov dword ptr [eax], 0x45D030
    }
    c.eax = R32(c.esp + 0x10u);  // 007A116C mov eax, [esp+0x10]
    if (c.eax != 0) {  // 007A1172 jz 0x007A117A
        W32(c.eax, 0x0u);  // 007A1174 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 007A117A mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_007A02E8;  // 007A1180 jz 0x007A02E8
    W32(c.eax, 0x45E330u);  // 007A1186 mov dword ptr [eax], 0x45E330
    return Ret(c);  // 007A118C ret
loc_007A118D:
    if (c.eax <= 0x8BBF13FEu) {  // 007A1192 jnbe 0x007A11DC
        if (c.eax == 0x8BBF13FEu) goto loc_007A02B0;  // 007A1194 jz 0x007A02B0
        if (c.eax <= 0x8969D6D6u) {  // 007A119F jnbe 0x007A11C7
            if (c.eax == 0x8969D6D6u) goto loc_007A0CA0;  // 007A11A1 jz 0x007A0CA0
            if (c.eax == 0x88260B0Du) goto loc_007A058C;  // 007A11AC jz 0x007A058C
            if (c.eax == 0x88C31FB5u) goto loc_007A02B0;  // 007A11B7 jz 0x007A02B0
            zf = c.eax == 0x8903EF3Cu;  // 007A11BD cmp eax, 0x8903EF3C
            goto loc_007A0586;  // 007A11C2 jmp 0x007A0586
        }
        if (c.eax == 0x8B05303Fu) goto loc_007A0EA8;  // 007A11CC jz 0x007A0EA8
        zf = c.eax == 0x8BBE4822u;  // 007A11D2 cmp eax, 0x8BBE4822
        goto loc_007A02AE;  // 007A11D7 jmp 0x007A02AE
    }
    if (c.eax <= 0x900ED884u) {  // 007A11E1 jnbe 0x007A1209
        if (c.eax == 0x900ED884u) goto loc_007A02B0;  // 007A11E3 jz 0x007A02B0
        if (c.eax == 0x8C05EF86u) goto loc_007A02B0;  // 007A11EE jz 0x007A02B0
        if (c.eax == 0x8CB5047Au) goto loc_007A0B89;  // 007A11F9 jz 0x007A0B89
        zf = c.eax == 0x8EF2AD7Cu;  // 007A11FF cmp eax, 0x8EF2AD7C
        goto loc_007A02AE;  // 007A1204 jmp 0x007A02AE
    }
    if (c.eax == 0x90E6CDC7u) goto loc_007A0539;  // 007A120E jz 0x007A0539
    zf = c.eax == 0x916AA46Cu;  // 007A1214 cmp eax, 0x916AA46C
    goto loc_007A02AE;  // 007A1219 jmp 0x007A02AE
loc_007A121E:
    if (c.eax <= 0x99CCF0CCu) {  // 007A1223 jnbe 0x007A12CB
        if (c.eax == 0x99CCF0CCu) goto loc_007A02B0;  // 007A1229 jz 0x007A02B0
        if (c.eax <= 0x976440C4u) {  // 007A1234 jnbe 0x007A1289
            if (c.eax == 0x976440C4u) goto loc_007A19D8;  // 007A1236 jz 0x007A19D8
            if (c.eax <= 0x94CE2DCBu) {  // 007A1241 jnbe 0x007A1269
                if (c.eax == 0x94CE2DCBu) goto loc_007A02B0;  // 007A1243 jz 0x007A02B0
                if (c.eax == 0x93572AC3u) goto loc_007A19D8;  // 007A124E jz 0x007A19D8
                if (c.eax == 0x93655872u) goto loc_007A0414;  // 007A1259 jz 0x007A0414
                zf = c.eax == 0x93C3CF6Cu;  // 007A125F cmp eax, 0x93C3CF6C
                goto loc_007A02AE;  // 007A1264 jmp 0x007A02AE
            }
            if (c.eax == 0x95B9EDC3u) goto loc_007A02B0;  // 007A126E jz 0x007A02B0
            if (c.eax == 0x95EC6A8Du) goto loc_007A02B0;  // 007A1279 jz 0x007A02B0
            zf = c.eax == 0x96F9883Fu;  // 007A127F cmp eax, 0x96F9883F
            goto loc_007A02AE;  // 007A1284 jmp 0x007A02AE
        }
        if (c.eax <= 0x98D8D171u) {  // 007A128E jnbe 0x007A12B6
            if (c.eax == 0x98D8D171u) goto loc_007A058C;  // 007A1290 jz 0x007A058C
            if (c.eax == 0x97C730FDu) goto loc_007A0B89;  // 007A129B jz 0x007A0B89
            if (c.eax == 0x97C82B3Du) goto loc_007A02B0;  // 007A12A6 jz 0x007A02B0
            zf = c.eax == 0x98B54D9Fu;  // 007A12AC cmp eax, 0x98B54D9F
            goto loc_007A040E;  // 007A12B1 jmp 0x007A040E
        }
        if (c.eax == 0x99CA82D7u) goto loc_007A19D8;  // 007A12BB jz 0x007A19D8
        zf = c.eax == 0x99CB8902u;  // 007A12C1 cmp eax, 0x99CB8902
        goto loc_007A02AE;  // 007A12C6 jmp 0x007A02AE
    }
    if (c.eax > 0x9C1519ACu) goto loc_007A1358;  // 007A12D0 jnbe 0x007A1358
    if (c.eax == 0x9C1519ACu) goto loc_007A19D8;  // 007A12D6 jz 0x007A19D8
    if (c.eax > 0x9AEC9C1Au) goto loc_007A1347;  // 007A12E1 jnbe 0x007A1347
    if (c.eax == 0x9AEC9C1Au) goto loc_007A02B0;  // 007A12E3 jz 0x007A02B0
    if (c.eax == 0x9A44DF1Eu) goto loc_007A0414;  // 007A12EE jz 0x007A0414
    if (c.eax == 0x9A652FCDu) goto loc_007A02B0;  // 007A12F9 jz 0x007A02B0
    zf = c.eax == 0x9A7145F5u;  // 007A12FF cmp eax, 0x9A7145F5
loc_007A1304:
    if (!zf) goto loc_007A02E8;  // 007A1304 jnz 0x007A02E8
loc_007A130A:
    c.eax = R32(c.esp + 0x8u);  // 007A130A mov eax, [esp+0x08]
    if (c.eax != 0) {  // 007A1310 jz 0x007A1318
        W32(c.eax, 0x0u);  // 007A1312 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 007A1318 mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 007A131E jz 0x007A1326
        W32(c.eax, 0x458F30u);  // 007A1320 mov dword ptr [eax], 0x458F30
    }
    c.eax = R32(c.esp + 0x10u);  // 007A1326 mov eax, [esp+0x10]
    if (c.eax != 0) {  // 007A132C jz 0x007A1334
        W32(c.eax, 0x0u);  // 007A132E mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 007A1334 mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_007A02E8;  // 007A133A jz 0x007A02E8
    W32(c.eax, 0x458EC0u);  // 007A1340 mov dword ptr [eax], 0x458EC0
    return Ret(c);  // 007A1346 ret
loc_007A1347:
    if (c.eax == 0x9AF3E4C4u) goto loc_007A130A;  // 007A134C jz 0x007A130A
    zf = c.eax == 0x9C0E3C3Du;  // 007A134E cmp eax, 0x9C0E3C3D
    goto loc_007A02AE;  // 007A1353 jmp 0x007A02AE
loc_007A1358:
    if (c.eax <= 0x9ECCE58Au) {  // 007A135D jnbe 0x007A1381
        if (c.eax == 0x9ECCE58Au) goto loc_007A0CA0;  // 007A135F jz 0x007A0CA0
        if (c.eax == 0x9CAD0B77u) goto loc_007A02B0;  // 007A136A jz 0x007A02B0
        if (c.eax == 0x9DC74345u) goto loc_007A130A;  // 007A1375 jz 0x007A130A
        zf = c.eax == 0x9E8B61C4u;  // 007A1377 cmp eax, 0x9E8B61C4
        goto loc_007A19D2;  // 007A137C jmp 0x007A19D2
    }
    if (c.eax != 0x9EF08B23u) {  // 007A1386 jz 0x007A1392
        zf = c.eax == 0x9F19950Cu;  // 007A1388 cmp eax, 0x9F19950C
        goto loc_007A19D2;  // 007A138D jmp 0x007A19D2
    }
    c.eax = R32(c.esp + 0x8u);  // 007A1392 mov eax, [esp+0x08]
    if (c.eax != 0) {  // 007A1398 jz 0x007A13A0
        W32(c.eax, 0x0u);  // 007A139A mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 007A13A0 mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 007A13A6 jz 0x007A13AE
        W32(c.eax, 0x45E1B0u);  // 007A13A8 mov dword ptr [eax], 0x45E1B0
    }
    c.eax = R32(c.esp + 0x10u);  // 007A13AE mov eax, [esp+0x10]
    if (c.eax != 0) {  // 007A13B4 jz 0x007A13BC
        W32(c.eax, 0x0u);  // 007A13B6 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 007A13BC mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_007A02E8;  // 007A13C2 jz 0x007A02E8
    W32(c.eax, 0x45E330u);  // 007A13C8 mov dword ptr [eax], 0x45E330
    return Ret(c);  // 007A13CE ret
loc_007A13CF:
    if (c.eax > 0xAF6FD78Fu) goto loc_007A1595;  // 007A13D4 jnbe 0x007A1595
    if (c.eax == 0xAF6FD78Fu) goto loc_007A0539;  // 007A13DA jz 0x007A0539
    if (c.eax > 0xA8CD6CB7u) goto loc_007A14C6;  // 007A13E5 jnbe 0x007A14C6
    if (c.eax == 0xA8CD6CB7u) goto loc_007A02B0;  // 007A13EB jz 0x007A02B0
    if (c.eax <= 0xA287DC52u) {  // 007A13F6 jnbe 0x007A144B
        if (c.eax == 0xA287DC52u) goto loc_007A058C;  // 007A13F8 jz 0x007A058C
        if (c.eax <= 0xA1763CC1u) {  // 007A1403 jnbe 0x007A142B
            if (c.eax == 0xA1763CC1u) goto loc_007A19D8;  // 007A1405 jz 0x007A19D8
            if (c.eax == 0xA066A2F6u) goto loc_007A19D8;  // 007A1410 jz 0x007A19D8
            if (c.eax == 0xA0A79061u) goto loc_007A02B0;  // 007A141B jz 0x007A02B0
            zf = c.eax == 0xA171373Fu;  // 007A1421 cmp eax, 0xA171373F
            goto loc_007A040E;  // 007A1426 jmp 0x007A040E
        }
        if (c.eax == 0xA1930943u) goto loc_007A02B0;  // 007A1430 jz 0x007A02B0
        if (c.eax == 0xA22FA6BAu) goto loc_007A0414;  // 007A143B jz 0x007A0414
        zf = c.eax == 0xA264FBF5u;  // 007A1441 cmp eax, 0xA264FBF5
        goto loc_007A19D2;  // 007A1446 jmp 0x007A19D2
    }
    if (c.eax <= 0xA3D681E3u) {  // 007A1450 jnbe 0x007A1478
        if (c.eax == 0xA3D681E3u) goto loc_007A19D8;  // 007A1452 jz 0x007A19D8
        if (c.eax == 0xA31C116Eu) goto loc_007A02B0;  // 007A145D jz 0x007A02B0
        if (c.eax == 0xA33A251Du) goto loc_007A0E2C;  // 007A1468 jz 0x007A0E2C
        zf = c.eax == 0xA3B8E90Eu;  // 007A146E cmp eax, 0xA3B8E90E
        goto loc_007A040E;  // 007A1473 jmp 0x007A040E
    }
    if (c.eax == 0xA78B2C24u) goto loc_007A1489;  // 007A147D jz 0x007A1489
    zf = c.eax == 0xA7AD4A18u;  // 007A147F cmp eax, 0xA7AD4A18
    goto loc_007A02AE;  // 007A1484 jmp 0x007A02AE
loc_007A1489:
    c.eax = R32(c.esp + 0x8u);  // 007A1489 mov eax, [esp+0x08]
    if (c.eax != 0) {  // 007A148F jz 0x007A1497
        W32(c.eax, 0x0u);  // 007A1491 mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0xCu);  // 007A1497 mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 007A149D jz 0x007A14A5
        W32(c.eax, 0x458F30u);  // 007A149F mov dword ptr [eax], 0x458F30
    }
    c.eax = R32(c.esp + 0x10u);  // 007A14A5 mov eax, [esp+0x10]
    if (c.eax != 0) {  // 007A14AB jz 0x007A14B3
        W32(c.eax, 0x0u);  // 007A14AD mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esp + 0x14u);  // 007A14B3 mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_007A02E8;  // 007A14B9 jz 0x007A02E8
    W32(c.eax, 0x458EC0u);  // 007A14BF mov dword ptr [eax], 0x458EC0
    return Ret(c);  // 007A14C5 ret
loc_007A14C6:
    if (c.eax <= 0xAC91E5FBu) {  // 007A14CB jnbe 0x007A1515
        if (c.eax == 0xAC91E5FBu) goto loc_007A02B0;  // 007A14CD jz 0x007A02B0
        if (c.eax <= 0xAA7E54B7u) {  // 007A14D8 jnbe 0x007A1500
            if (c.eax == 0xAA7E54B7u) goto loc_007A02B0;  // 007A14DA jz 0x007A02B0
            if (c.eax == 0xA8CE4655u) goto loc_007A02B0;  // 007A14E5 jz 0x007A02B0
            if (c.eax == 0xAA35A0B5u) goto loc_007A02B0;  // 007A14F0 jz 0x007A02B0
            zf = c.eax == 0xAA3CDDDEu;  // 007A14F6 cmp eax, 0xAA3CDDDE
            goto loc_007A0586;  // 007A14FB jmp 0x007A0586
        }
        if (c.eax == 0xABC1DF0Au) goto loc_007A02B0;  // 007A1505 jz 0x007A02B0
        zf = c.eax == 0xAC835695u;  // 007A150B cmp eax, 0xAC835695
        goto loc_007A0586;  // 007A1510 jmp 0x007A0586
    }
    if (c.eax <= 0xAEB1527Du) {  // 007A151A jnbe 0x007A1580
        if (c.eax == 0xAEB1527Du) goto loc_007A130A;  // 007A151C jz 0x007A130A
        if (c.eax == 0xAD6D6FD5u) goto loc_007A02B0;  // 007A1527 jz 0x007A02B0
        if (c.eax == 0xAD8F34A0u) goto loc_007A02B0;  // 007A1532 jz 0x007A02B0
        if (c.eax != 0xAEAE4E0Bu) goto loc_007A02E8;  // 007A153D jnz 0x007A02E8
        c.eax = R32(c.esp + 0x8u);  // 007A1543 mov eax, [esp+0x08]
        if (c.eax != 0) {  // 007A1549 jz 0x007A1551
            W32(c.eax, 0x0u);  // 007A154B mov dword ptr [eax], 0x00
        }
        c.eax = R32(c.esp + 0xCu);  // 007A1551 mov eax, [esp+0x0C]
        if (c.eax != 0) {  // 007A1557 jz 0x007A155F
            W32(c.eax, 0x45E2D0u);  // 007A1559 mov dword ptr [eax], 0x45E2D0
        }
        c.eax = R32(c.esp + 0x10u);  // 007A155F mov eax, [esp+0x10]
        if (c.eax != 0) {  // 007A1565 jz 0x007A156D
            W32(c.eax, 0x0u);  // 007A1567 mov dword ptr [eax], 0x00
        }
        c.eax = R32(c.esp + 0x14u);  // 007A156D mov eax, [esp+0x14]
        if (c.eax == 0) goto loc_007A02E8;  // 007A1573 jz 0x007A02E8
        W32(c.eax, 0x45E330u);  // 007A1579 mov dword ptr [eax], 0x45E330
        return Ret(c);  // 007A157F ret
    }
    if (c.eax == 0xAEE44119u) goto loc_007A1489;  // 007A1585 jz 0x007A1489
    zf = c.eax == 0xAEE61F94u;  // 007A158B cmp eax, 0xAEE61F94
    goto loc_007A19D2;  // 007A1590 jmp 0x007A19D2
loc_007A1595:
    if (c.eax <= 0xB5EF42C3u) {  // 007A159A jnbe 0x007A1637
        if (c.eax == 0xB5EF42C3u) goto loc_007A02B0;  // 007A15A0 jz 0x007A02B0
        if (c.eax <= 0xB2F8556Fu) {  // 007A15AB jnbe 0x007A15F5
            if (c.eax == 0xB2F8556Fu) goto loc_007A058C;  // 007A15AD jz 0x007A058C
            if (c.eax <= 0xB13F0C5Eu) {  // 007A15B8 jnbe 0x007A15E0
                if (c.eax == 0xB13F0C5Eu) goto loc_007A19D8;  // 007A15BA jz 0x007A19D8
                if (c.eax == 0xAFF32D79u) goto loc_007A19D8;  // 007A15C5 jz 0x007A19D8
                if (c.eax == 0xAFF9C3B8u) goto loc_007A0414;  // 007A15D0 jz 0x007A0414
                zf = c.eax == 0xB0996BDCu;  // 007A15D6 cmp eax, 0xB0996BDC
                goto loc_007A0C9A;  // 007A15DB jmp 0x007A0C9A
            }
            if (c.eax == 0xB1812439u) goto loc_007A130A;  // 007A15E5 jz 0x007A130A
            zf = c.eax == 0xB217897Fu;  // 007A15EB cmp eax, 0xB217897F
            goto loc_007A0EA2;  // 007A15F0 jmp 0x007A0EA2
        }
        if (c.eax <= 0xB42C3B83u) {  // 007A15FA jnbe 0x007A1622
            if (c.eax == 0xB42C3B83u) goto loc_007A02B0;  // 007A15FC jz 0x007A02B0
            if (c.eax == 0xB31E91B0u) goto loc_007A02B0;  // 007A1607 jz 0x007A02B0
            if (c.eax == 0xB330B301u) goto loc_007A02B0;  // 007A1612 jz 0x007A02B0
            zf = c.eax == 0xB3845CC4u;  // 007A1618 cmp eax, 0xB3845CC4
            goto loc_007A040E;  // 007A161D jmp 0x007A040E
        }
        if (c.eax == 0xB5B3A1F8u) goto loc_007A02B0;  // 007A1627 jz 0x007A02B0
        zf = c.eax == 0xB5EA7CDFu;  // 007A162D cmp eax, 0xB5EA7CDF
        goto loc_007A02AE;  // 007A1632 jmp 0x007A02AE
    }
    if (c.eax <= 0xB89AEC99u) {  // 007A163C jnbe 0x007A1686
        if (c.eax == 0xB89AEC99u) goto loc_007A1150;  // 007A163E jz 0x007A1150
        if (c.eax <= 0xB7F3F874u) {  // 007A1649 jnbe 0x007A1671
            if (c.eax == 0xB7F3F874u) goto loc_007A0B89;  // 007A164B jz 0x007A0B89
            if (c.eax == 0xB61A7388u) goto loc_007A02B0;  // 007A1656 jz 0x007A02B0
            if (c.eax == 0xB66101F1u) goto loc_007A02B0;  // 007A1661 jz 0x007A02B0
            zf = c.eax == 0xB6ABDC5Eu;  // 007A1667 cmp eax, 0xB6ABDC5E
            goto loc_007A19D2;  // 007A166C jmp 0x007A19D2
        }
        if (c.eax == 0xB873524Fu) goto loc_007A0414;  // 007A1676 jz 0x007A0414
        zf = c.eax == 0xB8826C68u;  // 007A167C cmp eax, 0xB8826C68
        goto loc_007A02AE;  // 007A1681 jmp 0x007A02AE
    }
    if (c.eax <= 0xBAD1EF6Du) {  // 007A168B jnbe 0x007A16B3
        if (c.eax == 0xBAD1EF6Du) goto loc_007A0B89;  // 007A168D jz 0x007A0B89
        if (c.eax == 0xB8E86881u) goto loc_007A130A;  // 007A1698 jz 0x007A130A
        if (c.eax == 0xB8EAFADDu) goto loc_007A19D8;  // 007A16A3 jz 0x007A19D8
        zf = c.eax == 0xB9766E80u;  // 007A16A9 cmp eax, 0xB9766E80
        goto loc_007A0EA2;  // 007A16AE jmp 0x007A0EA2
    }
    if (c.eax == 0xBB50E708u) goto loc_007A0B89;  // 007A16B8 jz 0x007A0B89
    zf = c.eax == 0xBB86CAB1u;  // 007A16BE cmp eax, 0xBB86CAB1
    goto loc_007A02AE;  // 007A16C3 jmp 0x007A02AE
loc_007A16C8:
    if (c.eax > 0xDCE273FBu) goto loc_007A1A53;  // 007A16CD jnbe 0x007A1A53
    if (c.eax == 0xDCE273FBu) goto loc_007A0B89;  // 007A16D3 jz 0x007A0B89
    if (c.eax <= 0xCBA2ABE2u) {  // 007A16DE jnbe 0x007A18E5
        if (c.eax != 0xCBA2ABE2u) {  // 007A16E4 jz 0x007A18A8
            if (c.eax <= 0xC4813666u) {  // 007A16EF jnbe 0x007A17DA
                if (c.eax != 0xC4813666u) {  // 007A16F5 jz 0x007A179D
                    if (c.eax <= 0xC0F54BD1u) {  // 007A1700 jnbe 0x007A1755
                        if (c.eax == 0xC0F54BD1u) goto loc_007A058C;  // 007A1702 jz 0x007A058C
                        if (c.eax <= 0xBF9DC6E4u) {  // 007A170D jnbe 0x007A1735
                            if (c.eax == 0xBF9DC6E4u) goto loc_007A02B0;  // 007A170F jz 0x007A02B0
                            if (c.eax == 0xBE5F9A9Fu) goto loc_007A02B0;  // 007A171A jz 0x007A02B0
                            if (c.eax == 0xBE944753u) goto loc_007A058C;  // 007A1725 jz 0x007A058C
                            zf = c.eax == 0xBF1ECAAAu;  // 007A172B cmp eax, 0xBF1ECAAA
                            goto loc_007A19D2;  // 007A1730 jmp 0x007A19D2
                        }
                        if (c.eax == 0xBFC60F36u) goto loc_007A0B89;  // 007A173A jz 0x007A0B89
                        if (c.eax == 0xC07C63AAu) goto loc_007A02B0;  // 007A1745 jz 0x007A02B0
                        zf = c.eax == 0xC0BB2676u;  // 007A174B cmp eax, 0xC0BB2676
                        goto loc_007A0586;  // 007A1750 jmp 0x007A0586
                    }
                    if (c.eax <= 0xC25F482Cu) {  // 007A175A jnbe 0x007A1782
                        if (c.eax == 0xC25F482Cu) goto loc_007A19D8;  // 007A175C jz 0x007A19D8
                        if (c.eax == 0xC0F54BD2u) goto loc_007A058C;  // 007A1767 jz 0x007A058C
                        if (c.eax == 0xC0F54BD3u) goto loc_007A058C;  // 007A1772 jz 0x007A058C
                        zf = c.eax == 0xC0F54BD4u;  // 007A1778 cmp eax, 0xC0F54BD4
                        goto loc_007A0586;  // 007A177D jmp 0x007A0586
                    }
                    if (c.eax == 0xC271A9CFu) goto loc_007A19D8;  // 007A1787 jz 0x007A19D8
                    if (c.eax != 0xC3F4BDFCu) goto loc_007A02E8;  // 007A1792 jnz 0x007A02E8
                    goto loc_007A1489;  // 007A1798 jmp 0x007A1489
                }
                c.eax = R32(c.esp + 0x8u);  // 007A179D mov eax, [esp+0x08]
                if (c.eax != 0) {  // 007A17A3 jz 0x007A17AB
                    W32(c.eax, 0x0u);  // 007A17A5 mov dword ptr [eax], 0x00
                }
                c.eax = R32(c.esp + 0xCu);  // 007A17AB mov eax, [esp+0x0C]
                if (c.eax != 0) {  // 007A17B1 jz 0x007A17B9
                    W32(c.eax, 0x458EF0u);  // 007A17B3 mov dword ptr [eax], 0x458EF0
                }
                c.eax = R32(c.esp + 0x10u);  // 007A17B9 mov eax, [esp+0x10]
                if (c.eax != 0) {  // 007A17BF jz 0x007A17C7
                    W32(c.eax, 0x0u);  // 007A17C1 mov dword ptr [eax], 0x00
                }
                c.eax = R32(c.esp + 0x14u);  // 007A17C7 mov eax, [esp+0x14]
                if (c.eax == 0) goto loc_007A02E8;  // 007A17CD jz 0x007A02E8
                W32(c.eax, 0x458F20u);  // 007A17D3 mov dword ptr [eax], 0x458F20
                return Ret(c);  // 007A17D9 ret
            }
            if (c.eax <= 0xC6C08C3Fu) {  // 007A17DF jnbe 0x007A1866
                if (c.eax == 0xC6C08C3Fu) goto loc_007A02B0;  // 007A17E5 jz 0x007A02B0
                if (c.eax <= 0xC5121AEEu) {  // 007A17F0 jnbe 0x007A1851
                    if (c.eax == 0xC5121AEEu) goto loc_007A0CA0;  // 007A17F2 jz 0x007A0CA0
                    if (c.eax == 0xC4A03F16u) goto loc_007A0CA0;  // 007A17FD jz 0x007A0CA0
                    if (c.eax != 0xC511E266u) {  // 007A1808 jz 0x007A1814
                        zf = c.eax == 0xC51219A9u;  // 007A180A cmp eax, 0xC51219A9
                        goto loc_007A0533;  // 007A180F jmp 0x007A0533
                    }
                    c.eax = R32(c.esp + 0x8u);  // 007A1814 mov eax, [esp+0x08]
                    if (c.eax != 0) {  // 007A181A jz 0x007A1822
                        W32(c.eax, 0x0u);  // 007A181C mov dword ptr [eax], 0x00
                    }
                    c.eax = R32(c.esp + 0xCu);  // 007A1822 mov eax, [esp+0x0C]
                    if (c.eax != 0) {  // 007A1828 jz 0x007A1830
                        W32(c.eax, 0x458F30u);  // 007A182A mov dword ptr [eax], 0x458F30
                    }
                    c.eax = R32(c.esp + 0x10u);  // 007A1830 mov eax, [esp+0x10]
                    if (c.eax != 0) {  // 007A1836 jz 0x007A183E
                        W32(c.eax, 0x0u);  // 007A1838 mov dword ptr [eax], 0x00
                    }
                    c.eax = R32(c.esp + 0x14u);  // 007A183E mov eax, [esp+0x14]
                    if (c.eax == 0) goto loc_007A02E8;  // 007A1844 jz 0x007A02E8
                    W32(c.eax, 0x458EC0u);  // 007A184A mov dword ptr [eax], 0x458EC0
                    return Ret(c);  // 007A1850 ret
                }
                if (c.eax == 0xC548BCB7u) goto loc_007A0CA0;  // 007A1856 jz 0x007A0CA0
                zf = c.eax == 0xC54B0523u;  // 007A185C cmp eax, 0xC54B0523
                goto loc_007A0586;  // 007A1861 jmp 0x007A0586
            }
            if (c.eax <= 0xC8CE86D6u) {  // 007A186B jnbe 0x007A1893
                if (c.eax == 0xC8CE86D6u) goto loc_007A058C;  // 007A186D jz 0x007A058C
                if (c.eax == 0xC786FA48u) goto loc_007A02B0;  // 007A1878 jz 0x007A02B0
                if (c.eax == 0xC8B638D8u) goto loc_007A0414;  // 007A1883 jz 0x007A0414
                zf = c.eax == 0xC8B639CEu;  // 007A1889 cmp eax, 0xC8B639CE
                goto loc_007A040E;  // 007A188E jmp 0x007A040E
            }
            if (c.eax == 0xC904BB71u) goto loc_007A02B0;  // 007A1898 jz 0x007A02B0
            zf = c.eax == 0xCAEBA6A6u;  // 007A189E cmp eax, 0xCAEBA6A6
            goto loc_007A0B83;  // 007A18A3 jmp 0x007A0B83
        }
        c.eax = R32(c.esp + 0x8u);  // 007A18A8 mov eax, [esp+0x08]
        if (c.eax != 0) {  // 007A18AE jz 0x007A18B6
            W32(c.eax, 0x0u);  // 007A18B0 mov dword ptr [eax], 0x00
        }
        c.eax = R32(c.esp + 0xCu);  // 007A18B6 mov eax, [esp+0x0C]
        if (c.eax != 0) {  // 007A18BC jz 0x007A18C4
            W32(c.eax, 0x4E9BC0u);  // 007A18BE mov dword ptr [eax], 0x4E9BC0
        }
        c.eax = R32(c.esp + 0x10u);  // 007A18C4 mov eax, [esp+0x10]
        if (c.eax != 0) {  // 007A18CA jz 0x007A18D2
            W32(c.eax, 0x0u);  // 007A18CC mov dword ptr [eax], 0x00
        }
        c.eax = R32(c.esp + 0x14u);  // 007A18D2 mov eax, [esp+0x14]
        if (c.eax == 0) goto loc_007A02E8;  // 007A18D8 jz 0x007A02E8
        W32(c.eax, 0x4E9AA0u);  // 007A18DE mov dword ptr [eax], 0x4E9AA0
        return Ret(c);  // 007A18E4 ret
    }
    if (c.eax <= 0xD57E151Du) {  // 007A18EA jnbe 0x007A198F
        if (c.eax == 0xD57E151Du) goto loc_007A058C;  // 007A18F0 jz 0x007A058C
        if (c.eax <= 0xCE29C482u) {  // 007A18FB jnbe 0x007A1950
            if (c.eax == 0xCE29C482u) goto loc_007A02B0;  // 007A18FD jz 0x007A02B0
            if (c.eax <= 0xCC045C84u) {  // 007A1908 jnbe 0x007A1930
                if (c.eax == 0xCC045C84u) goto loc_007A0EA8;  // 007A190A jz 0x007A0EA8
                if (c.eax == 0xCBFBA6D8u) goto loc_007A02B0;  // 007A1915 jz 0x007A02B0
                if (c.eax == 0xCBFFAC0Du) goto loc_007A0B89;  // 007A1920 jz 0x007A0B89
                zf = c.eax == 0xCC043125u;  // 007A1926 cmp eax, 0xCC043125
                goto loc_007A0533;  // 007A192B jmp 0x007A0533
            }
            if (c.eax == 0xCC2BACA1u) goto loc_007A19D8;  // 007A1935 jz 0x007A19D8
            if (c.eax == 0xCC9734DCu) goto loc_007A0539;  // 007A1940 jz 0x007A0539
            zf = c.eax == 0xCD84C908u;  // 007A1946 cmp eax, 0xCD84C908
            goto loc_007A02AE;  // 007A194B jmp 0x007A02AE
        }
        if (c.eax <= 0xD4133AF2u) {  // 007A1955 jnbe 0x007A197A
            if (c.eax == 0xD4133AF2u) goto loc_007A02B0;  // 007A1957 jz 0x007A02B0
            if (c.eax == 0xCE8A66F4u) goto loc_007A0414;  // 007A1962 jz 0x007A0414
            if (c.eax == 0xCF1E52A5u) goto loc_007A0539;  // 007A196D jz 0x007A0539
            zf = c.eax == 0xD1C52A4Fu;  // 007A1973 cmp eax, 0xD1C52A4F
            goto loc_007A19D2;  // 007A1978 jmp 0x007A19D2
        }
        if (c.eax == 0xD4D42A1Du) goto loc_007A058C;  // 007A197F jz 0x007A058C
        zf = c.eax == 0xD553F35Au;  // 007A1985 cmp eax, 0xD553F35A
        goto loc_007A02AE;  // 007A198A jmp 0x007A02AE
    }
    if (c.eax > 0xD8E13E71u) goto loc_007A1A15;  // 007A1994 jnbe 0x007A1A15
    if (c.eax == 0xD8E13E71u) goto loc_007A058C;  // 007A1996 jz 0x007A058C
    if (c.eax <= 0xD82F7174u) {  // 007A19A1 jnbe 0x007A19C2
        if (c.eax == 0xD82F7174u) goto loc_007A0B89;  // 007A19A3 jz 0x007A0B89
        if (c.eax == 0xD66DCF8Cu) goto loc_007A02B0;  // 007A19AE jz 0x007A02B0
        if (c.eax == 0xD6EAFAD9u) goto loc_007A19D8;  // 007A19B9 jz 0x007A19D8
        zf = c.eax == 0xD70ABFB1u;  // 007A19BB cmp eax, 0xD70ABFB1
        goto loc_007A19D2;  // 007A19C0 jmp 0x007A19D2
    }
    if (c.eax == 0xD850F89Eu) goto loc_007A1489;  // 007A19C7 jz 0x007A1489
    zf = c.eax == 0xD8DBB2BBu;  // 007A19CD cmp eax, 0xD8DBB2BB
loc_007A19D2:
    if (!zf) goto loc_007A02E8;  // 007A19D2 jnz 0x007A02E8
loc_007A19D8:
    c.eax = R32(c.esp + 0x8u);  // 007A19D8 mov eax, [esp+0x08]
    if (c.eax != 0) {  // 007A19DE jz 0x007A19E6
        W32(c.eax, 0x11EFC0u);  // 007A19E0 mov dword ptr [eax], 0x11EFC0
    }
    c.eax = R32(c.esp + 0xCu);  // 007A19E6 mov eax, [esp+0x0C]
    if (c.eax != 0) {  // 007A19EC jz 0x007A19F4
        W32(c.eax, 0x458E70u);  // 007A19EE mov dword ptr [eax], 0x458E70
    }
    c.eax = R32(c.esp + 0x10u);  // 007A19F4 mov eax, [esp+0x10]
    if (c.eax != 0) {  // 007A19FA jz 0x007A1A02
        W32(c.eax, 0x11DAC0u);  // 007A19FC mov dword ptr [eax], 0x11DAC0
    }
    c.eax = R32(c.esp + 0x14u);  // 007A1A02 mov eax, [esp+0x14]
    if (c.eax == 0) goto loc_007A02E8;  // 007A1A08 jz 0x007A02E8
    W32(c.eax, 0x45BC10u);  // 007A1A0E mov dword ptr [eax], 0x45BC10
    return Ret(c);  // 007A1A14 ret
loc_007A1A15:
    if (c.eax <= 0xDA24DBE7u) {  // 007A1A1A jnbe 0x007A1A3E
        if (c.eax == 0xDA24DBE7u) goto loc_007A0539;  // 007A1A1C jz 0x007A0539
        if (c.eax == 0xD91B375Du) goto loc_007A0EA8;  // 007A1A27 jz 0x007A0EA8
        if (c.eax == 0xD91E5C5Bu) goto loc_007A19D8;  // 007A1A32 jz 0x007A19D8
        zf = c.eax == 0xD952B5CFu;  // 007A1A34 cmp eax, 0xD952B5CF
        goto loc_007A0533;  // 007A1A39 jmp 0x007A0533
    }
    if (c.eax == 0xDBCF23C0u) goto loc_007A058C;  // 007A1A43 jz 0x007A058C
    zf = c.eax == 0xDC26B4C4u;  // 007A1A49 cmp eax, 0xDC26B4C4
    goto loc_007A0586;  // 007A1A4E jmp 0x007A0586
loc_007A1A53:
    if (c.eax <= 0xEC05B8E0u) {  // 007A1A58 jnbe 0x007A1C1C
        if (c.eax == 0xEC05B8E0u) goto loc_007A19D8;  // 007A1A5E jz 0x007A19D8
        if (c.eax <= 0xE29137E5u) {  // 007A1A69 jnbe 0x007A1B4E
            if (c.eax == 0xE29137E5u) goto loc_007A058C;  // 007A1A6F jz 0x007A058C
            if (c.eax <= 0xE057503Bu) {  // 007A1A7A jnbe 0x007A1B0C
                if (c.eax != 0xE057503Bu) {  // 007A1A80 jz 0x007A1ACF
                    if (c.eax <= 0xDECA7F50u) {  // 007A1A87 jnbe 0x007A1AAF
                        if (c.eax == 0xDECA7F50u) goto loc_007A0CA0;  // 007A1A89 jz 0x007A0CA0
                        if (c.eax == 0xDD7E1820u) goto loc_007A02B0;  // 007A1A94 jz 0x007A02B0
                        if (c.eax == 0xDDFA2C42u) goto loc_007A058C;  // 007A1A9F jz 0x007A058C
                        zf = c.eax == 0xDE065107u;  // 007A1AA5 cmp eax, 0xDE065107
                        goto loc_007A02AE;  // 007A1AAA jmp 0x007A02AE
                    }
                    if (c.eax == 0xDEDBF624u) goto loc_007A058C;  // 007A1AB4 jz 0x007A058C
                    if (c.eax == 0xDF09FD77u) goto loc_007A0414;  // 007A1ABF jz 0x007A0414
                    zf = c.eax == 0xDFE2186Cu;  // 007A1AC5 cmp eax, 0xDFE2186C
                    goto loc_007A19D2;  // 007A1ACA jmp 0x007A19D2
                }
                c.eax = R32(c.esp + 0x8u);  // 007A1ACF mov eax, [esp+0x08]
                if (c.eax != 0) {  // 007A1AD5 jz 0x007A1ADD
                    W32(c.eax, 0x0u);  // 007A1AD7 mov dword ptr [eax], 0x00
                }
                c.eax = R32(c.esp + 0xCu);  // 007A1ADD mov eax, [esp+0x0C]
                if (c.eax != 0) {  // 007A1AE3 jz 0x007A1AEB
                    W32(c.eax, 0x458F30u);  // 007A1AE5 mov dword ptr [eax], 0x458F30
                }
                c.eax = R32(c.esp + 0x10u);  // 007A1AEB mov eax, [esp+0x10]
                if (c.eax != 0) {  // 007A1AF1 jz 0x007A1AF9
                    W32(c.eax, 0x0u);  // 007A1AF3 mov dword ptr [eax], 0x00
                }
                c.eax = R32(c.esp + 0x14u);  // 007A1AF9 mov eax, [esp+0x14]
                if (c.eax == 0) goto loc_007A02E8;  // 007A1AFF jz 0x007A02E8
                W32(c.eax, 0x458EC0u);  // 007A1B05 mov dword ptr [eax], 0x458EC0
                return Ret(c);  // 007A1B0B ret
            }
            if (c.eax <= 0xE104FD5Cu) {  // 007A1B11 jnbe 0x007A1B39
                if (c.eax == 0xE104FD5Cu) goto loc_007A0CA0;  // 007A1B13 jz 0x007A0CA0
                if (c.eax == 0xE0B632E1u) goto loc_007A130A;  // 007A1B1E jz 0x007A130A
                if (c.eax == 0xE0B632E2u) goto loc_007A130A;  // 007A1B29 jz 0x007A130A
                zf = c.eax == 0xE0E46B1Du;  // 007A1B2F cmp eax, 0xE0E46B1D
                goto loc_007A19D2;  // 007A1B34 jmp 0x007A19D2
            }
            if (c.eax == 0xE223AAD3u) goto loc_007A02B0;  // 007A1B3E jz 0x007A02B0
            zf = c.eax == 0xE223C6AAu;  // 007A1B44 cmp eax, 0xE223C6AA
            goto loc_007A040E;  // 007A1B49 jmp 0x007A040E
        }
        if (c.eax <= 0xE5D3A68Du) {  // 007A1B53 jnbe 0x007A1BDA
            if (c.eax == 0xE5D3A68Du) goto loc_007A19D8;  // 007A1B59 jz 0x007A19D8
            if (c.eax <= 0xE337F297u) {  // 007A1B64 jnbe 0x007A1BC5
                if (c.eax != 0xE337F297u) {  // 007A1B66 jz 0x007A1B88
                    if (c.eax == 0xE2A39A33u) goto loc_007A0CA0;  // 007A1B6D jz 0x007A0CA0
                    if (c.eax == 0xE2C9CCDDu) goto loc_007A02B0;  // 007A1B78 jz 0x007A02B0
                    zf = c.eax == 0xE2E8D8A5u;  // 007A1B7E cmp eax, 0xE2E8D8A5
                    goto loc_007A0EA2;  // 007A1B83 jmp 0x007A0EA2
                }
                c.eax = R32(c.esp + 0x8u);  // 007A1B88 mov eax, [esp+0x08]
                if (c.eax != 0) {  // 007A1B8E jz 0x007A1B96
                    W32(c.eax, 0x0u);  // 007A1B90 mov dword ptr [eax], 0x00
                }
                c.eax = R32(c.esp + 0xCu);  // 007A1B96 mov eax, [esp+0x0C]
                if (c.eax != 0) {  // 007A1B9C jz 0x007A1BA4
                    W32(c.eax, 0x45E210u);  // 007A1B9E mov dword ptr [eax], 0x45E210
                }
                c.eax = R32(c.esp + 0x10u);  // 007A1BA4 mov eax, [esp+0x10]
                if (c.eax != 0) {  // 007A1BAA jz 0x007A1BB2
                    W32(c.eax, 0x0u);  // 007A1BAC mov dword ptr [eax], 0x00
                }
                c.eax = R32(c.esp + 0x14u);  // 007A1BB2 mov eax, [esp+0x14]
                if (c.eax == 0) goto loc_007A02E8;  // 007A1BB8 jz 0x007A02E8
                W32(c.eax, 0x45E330u);  // 007A1BBE mov dword ptr [eax], 0x45E330
                return Ret(c);  // 007A1BC4 ret
            }
            if (c.eax == 0xE33CB884u) goto loc_007A19D8;  // 007A1BCA jz 0x007A19D8
            zf = c.eax == 0xE5D3774Fu;  // 007A1BD0 cmp eax, 0xE5D3774F
            goto loc_007A19D2;  // 007A1BD5 jmp 0x007A19D2
        }
        if (c.eax <= 0xE86F599Au) {  // 007A1BDF jnbe 0x007A1C07
            if (c.eax == 0xE86F599Au) goto loc_007A19D8;  // 007A1BE1 jz 0x007A19D8
            if (c.eax == 0xE5F891D2u) goto loc_007A02B0;  // 007A1BEC jz 0x007A02B0
            if (c.eax == 0xE6F61FA4u) goto loc_007A19D8;  // 007A1BF7 jz 0x007A19D8
            zf = c.eax == 0xE6F61FA7u;  // 007A1BFD cmp eax, 0xE6F61FA7
            goto loc_007A19D2;  // 007A1C02 jmp 0x007A19D2
        }
        if (c.eax == 0xEA4A313Au) goto loc_007A02B0;  // 007A1C0C jz 0x007A02B0
        zf = c.eax == 0xEC02FC10u;  // 007A1C12 cmp eax, 0xEC02FC10
        goto loc_007A19D2;  // 007A1C17 jmp 0x007A19D2
    }
    if (c.eax <= 0xEEAD8089u) {  // 007A1C21 jnbe 0x007A1CBE
        if (c.eax == 0xEEAD8089u) goto loc_007A0539;  // 007A1C27 jz 0x007A0539
        if (c.eax <= 0xEC2BCFDDu) {  // 007A1C32 jnbe 0x007A1C7C
            if (c.eax == 0xEC2BCFDDu) goto loc_007A19D8;  // 007A1C34 jz 0x007A19D8
            if (c.eax <= 0xEC0B8919u) {  // 007A1C3F jnbe 0x007A1C67
                if (c.eax == 0xEC0B8919u) goto loc_007A19D8;  // 007A1C41 jz 0x007A19D8
                if (c.eax == 0xEC070BE6u) goto loc_007A02B0;  // 007A1C4C jz 0x007A02B0
                if (c.eax == 0xEC099BBCu) goto loc_007A19D8;  // 007A1C57 jz 0x007A19D8
                zf = c.eax == 0xEC0A1800u;  // 007A1C5D cmp eax, 0xEC0A1800
                goto loc_007A040E;  // 007A1C62 jmp 0x007A040E
            }
            if (c.eax == 0xEC0BD591u) goto loc_007A19D8;  // 007A1C6C jz 0x007A19D8
            zf = c.eax == 0xEC299128u;  // 007A1C72 cmp eax, 0xEC299128
            goto loc_007A0586;  // 007A1C77 jmp 0x007A0586
        }
        if (c.eax <= 0xEDC6DDD3u) {  // 007A1C81 jnbe 0x007A1CA9
            if (c.eax == 0xEDC6DDD3u) goto loc_007A030B;  // 007A1C83 jz 0x007A030B
            if (c.eax == 0xEC5D0F65u) goto loc_007A02B0;  // 007A1C8E jz 0x007A02B0
            if (c.eax == 0xED4F70C4u) goto loc_007A058C;  // 007A1C99 jz 0x007A058C
            zf = c.eax == 0xED6F4CCCu;  // 007A1C9F cmp eax, 0xED6F4CCC
            goto loc_007A0586;  // 007A1CA4 jmp 0x007A0586
        }
        if (c.eax == 0xEE367AFAu) goto loc_007A02B0;  // 007A1CAE jz 0x007A02B0
        zf = c.eax == 0xEE885A52u;  // 007A1CB4 cmp eax, 0xEE885A52
        goto loc_007A02AE;  // 007A1CB9 jmp 0x007A02AE
    }
    if (c.eax <= 0xF8B8E073u) {  // 007A1CC3 jnbe 0x007A1D0D
        if (c.eax == 0xF8B8E073u) goto loc_007A1489;  // 007A1CC5 jz 0x007A1489
        if (c.eax <= 0xF203DF5Eu) {  // 007A1CD0 jnbe 0x007A1CF8
            if (c.eax == 0xF203DF5Eu) goto loc_007A19D8;  // 007A1CD2 jz 0x007A19D8
            if (c.eax == 0xEEADF3F2u) goto loc_007A0539;  // 007A1CDD jz 0x007A0539
            if (c.eax == 0xEF260D98u) goto loc_007A0CA0;  // 007A1CE8 jz 0x007A0CA0
            zf = c.eax == 0xEF6522F9u;  // 007A1CEE cmp eax, 0xEF6522F9
            goto loc_007A0533;  // 007A1CF3 jmp 0x007A0533
        }
        if (c.eax == 0xF3B8DCE5u) goto loc_007A02B0;  // 007A1CFD jz 0x007A02B0
        zf = c.eax == 0xF56955A1u;  // 007A1D03 cmp eax, 0xF56955A1
        goto loc_007A02AE;  // 007A1D08 jmp 0x007A02AE
    }
    if (c.eax <= 0xFBAC8485u) {  // 007A1D12 jnbe 0x007A1D3A
        if (c.eax == 0xFBAC8485u) goto loc_007A02B0;  // 007A1D14 jz 0x007A02B0
        if (c.eax == 0xF8CB7452u) goto loc_007A19D8;  // 007A1D1F jz 0x007A19D8
        if (c.eax == 0xFA79D674u) goto loc_007A0B89;  // 007A1D2A jz 0x007A0B89
        zf = c.eax == 0xFA9A8384u;  // 007A1D30 cmp eax, 0xFA9A8384
        goto loc_007A02AE;  // 007A1D35 jmp 0x007A02AE
    }
    if (c.eax == 0xFD6181BDu) goto loc_007A02B0;  // 007A1D3F jz 0x007A02B0
    zf = c.eax == 0xFF7C2A57u;  // 007A1D45 cmp eax, 0xFF7C2A57
    goto loc_007A19D2;  // 007A1D4A jmp 0x007A19D2
}

// BroLvl_drageeth_ScrEnt_GetTarget_script_sound_IsDefined_7A1D80 (007A1D80): calls ScrCall_ScrEnt_GetTarget, ScrField_script_sound_IsDefined, the script interface's ScrEnt_GetOrigin, ScrIface_Jump9E8, BroLvl_gela_KeyTable_GetArrayOrAdd, DynArray_Reserve12_PROLOGUE, ScrCall_ScrEnt_GetTarget, the script interface's GScr_GetEntArray, the script interface's ScrIface_Alloc, ScrIface_Jump9E8, BroLvl_gela_KeyTable_GetArrayOrAdd, ScrIface_Jump9E8, BroLvl_gela_KeyTable_GetArrayOrAdd, DynArray_Reserve12_PROLOGUE, the script interface's ScrEnt_GetOrigin, the script interface's Scr_Distance, ScrIface_Jump9E8, BroLvl_gela_KeyTable_GetArrayOrAdd, ScrIface_Jump9E8, BroLvl_gela_KeyTable_GetArrayOrAdd, DynArray_Reserve12_PROLOGUE, the script interface's ScrEnt_GetOrigin, the script interface's Scr_VectorToAngles, the script interface's Scr_AnglesToForward, ScrIface_Jump9E8, BroLvl_gela_KeyTable_GetArrayOrAdd, ScrIface_Jump9E8, BroLvl_gela_KeyTable_GetArrayOrAdd, DynArray_Reserve12_PROLOGUE, Vec3_SetScaled, ScrIface_Jump9E8, BroLvl_gela_KeyTable_GetArrayOrAdd, ScrIface_Jump9E8, BroLvl_gela_KeyTable_GetArrayOrAdd, DynArray_Reserve12_PROLOGUE, the script interface's ScrEnt_GetOrigin, ScrIface_Jump9E8, ScriptKeyTable_Find, BroLvl_gela_KeyTable_SetArrayCopy, ScrIface_Jump9E8, ScriptKeyTable_Find, BroLvl_gela_KeyTable_SetArrayCopy, DynArray_Reserve12_PROLOGUE, ScrCall_ScrEnt_GetTarget (2 times), the script interface's GScr_GetEntArray, the script interface's GScr_Delete, the script interface's Scr_CreateThread; in an SEH frame, its script strings released (the same code as BroLvl_pianlupo_ScrEnt_GetTarget_script_sound_IsDefined, 0x00645290, of PIANLUPO)
void BroLvl_drageeth_ScrEnt_GetTarget_script_sound_IsDefined_7A1D80(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    c.eax = R32(c.fs_base);  // 007A1D80 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 007A1D86 push 0xFFFFFFFF
    Push(c, 0x36AC64u);  // 007A1D88 push 0x36AC64
    Push(c, c.eax);  // 007A1D8D push eax
    W32(c.fs_base, c.esp);  // 007A1D8E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xD4u;  // 007A1D95 sub esp, 0xD4
    Push(c, c.ebx);  // 007A1D9B push ebx
    Push(c, c.ebp);  // 007A1D9C push ebp
    Push(c, c.esi);  // 007A1D9D push esi
    Push(c, c.edi);  // 007A1D9E push edi
    c.eax = c.esp + 0x10u;  // 007A1D9F lea eax, [esp+0x10]
    Push(c, c.eax);  // 007A1DA3 push eax
    c.ecx = c.esp + 0xF8u;  // 007A1DA4 lea ecx, [esp+0xF8]
    CallAt(c, 0x00119E50, 0x007A1DB0);  // 007A1DAB call 0x00119E50
    ua = R32(c.eax); ub = 0x0u;
    c.ecx = c.esp + 0x10u;  // 007A1DB3 lea ecx, [esp+0x10]
    SetLow8(c.ebx, (ua == ub) ? 1u : 0u);  // 007A1DB7 setz bl
    CallAt(c, 0x0011D640, 0x007A1DBF);  // 007A1DBA call 0x0011D640
    if ((c.ebx & 0xFF) != 0) goto loc_007A2504;  // 007A1DC1 jnz 0x007A2504
    c.esi = R32(c.esp + 0xF4u);  // 007A1DC7 mov esi, [esp+0xF4]
    Push(c, c.ecx);  // 007A1DCE push ecx
    c.eax = c.esp;  // 007A1DCF mov eax, esp
    c.ecx = c.esp + 0x2Bu;  // 007A1DD1 lea ecx, [esp+0x2B]
    W32(c.esp + 0x40u, c.esp);  // 007A1DD5 mov [esp+0x40], esp
    Push(c, c.ecx);  // 007A1DD9 push ecx
    W32(c.eax, c.esi);  // 007A1DDA mov [eax], esi
    CallAt(c, 0x00190730, 0x007A1DE1);  // 007A1DDC call 0x00190730
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 007A1DE1 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 007A1DE3 add esp, 0x08
    if ((c.ecx & 0xFF) == 0) goto loc_007A2504;  // 007A1DE8 jz 0x007A2504
    c.edx = c.esp + 0x74u;  // 007A1DEE lea edx, [esp+0x74]
    Push(c, c.esi);  // 007A1DF2 push esi
    Push(c, c.edx);  // 007A1DF3 push edx
    CallAt(c, R32(0x922B20u), 0x007A1DFA);  // 007A1DF4 call [0x00922B20]
    c.edi = R32(c.eax);  // 007A1DFA mov edi, [eax]
    c.ebx = R32(c.eax + 0x4u);  // 007A1DFC mov ebx, [eax+0x04]
    c.ebp = R32(c.eax + 0x8u);  // 007A1DFF mov ebp, [eax+0x08]
    Push(c, c.esi);  // 007A1E02 push esi
    CallAt(c, 0x0011DB20, 0x007A1E08);  // 007A1E03 call 0x0011DB20
    c.esp = c.esp + 0xCu;  // 007A1E08 add esp, 0x0C
    if (c.eax == 0) {  // 007A1E0D jnz 0x007A1E14
        c.eax = 0x922E94u;  // 007A1E0F mov eax, 0x922E94
    }
    Push(c, 0x1CD93u);  // 007A1E14 push 0x1CD93
    c.ecx = c.eax;  // 007A1E19 mov ecx, eax
    CallAt(c, 0x00602A40, 0x007A1E20);  // 007A1E1B call 0x00602A40
    c.esi = c.eax;  // 007A1E20 mov esi, eax
    c.eax = R32(c.esi + 0x8u);  // 007A1E22 mov eax, [esi+0x08]
    if (int32_t(c.eax) == 0) {  // 007A1E27 jnbe 0x007A1E34
        Push(c, 0x4u);  // 007A1E29 push 0x04
        Push(c, 0x1u);  // 007A1E2B push 0x01
        c.ecx = c.esi;  // 007A1E2D mov ecx, esi
        CallAt(c, 0x0045CDE0, 0x007A1E34);  // 007A1E2F call 0x0045CDE0
    }
    c.eax = R32(c.esi);  // 007A1E34 mov eax, [esi]
    W32(c.eax, c.edi);  // 007A1E36 mov [eax], edi
    W32(c.eax + 0x4u, c.ebx);  // 007A1E38 mov [eax+0x04], ebx
    W32(c.eax + 0x8u, c.ebp);  // 007A1E3B mov [eax+0x08], ebp
    c.eax = c.esp + 0x10u;  // 007A1E3E lea eax, [esp+0x10]
    Push(c, c.eax);  // 007A1E42 push eax
    c.ecx = c.esp + 0xF8u;  // 007A1E43 lea ecx, [esp+0xF8]
    CallAt(c, 0x00119E50, 0x007A1E4F);  // 007A1E4A call 0x00119E50
    Push(c, 0x0u);  // 007A1E4F push 0x00
    Push(c, 0x0u);  // 007A1E51 push 0x00
    Push(c, 0x0u);  // 007A1E53 push 0x00
    Push(c, 0xD786B4Cu);  // 007A1E55 push 0xD786B4C
    Push(c, c.eax);  // 007A1E5A push eax
    W32(c.esp + 0x100u, 0x0u);  // 007A1E5B mov dword ptr [esp+0x100], 0x00
    CallAt(c, R32(0x9221C4u), 0x007A1E6C);  // 007A1E66 call [0x009221C4]
    c.ebx = c.eax;  // 007A1E6C mov ebx, eax
    c.esp = c.esp + 0x14u;  // 007A1E6E add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 007A1E71 lea ecx, [esp+0x10]
    W32(c.esp + 0x14u, c.ebx);  // 007A1E75 mov [esp+0x14], ebx
    W32(c.esp + 0xECu, 0xFFFFFFFFu);  // 007A1E79 mov dword ptr [esp+0xEC], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x007A1E89);  // 007A1E84 call 0x0011D640
    LoadSS(c, 0, R32(0x922EB8u));  // 007A1E89 movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.ebx);  // 007A1E91 push ebx
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 007A1E92 movss [esp+0x1C], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 007A1E98 movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 007A1E9E movss [esp+0x24], xmm0
    CallAt(c, R32(0x922214u), 0x007A1EAA);  // 007A1EA4 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 007A1EAA add esp, 0x04
    if (c.eax != 0) goto loc_007A1EF0;  // 007A1EAF jnz 0x007A1EF0
    c.ebp = R32(c.esp + 0xF4u);  // 007A1EB1 mov ebp, [esp+0xF4]
loc_007A1EB8:
    Push(c, 0xCu);  // 007A1EB8 push 0x0C
    CallAt(c, R32(0x922928u), 0x007A1EC0);  // 007A1EBA call [0x00922928]
    c.esp = c.esp + 0x4u;  // 007A1EC0 add esp, 0x04
    if (c.eax == 0) goto loc_007A24EF;  // 007A1EC5 jz 0x007A24EF
    W32(c.eax, 0x7F5BA0u);  // 007A1ECB mov dword ptr [eax], 0x7F5BA0
    W32(c.eax + 0x4u, 0x79FAE0u);  // 007A1ED1 mov dword ptr [eax+0x04], 0x79FAE0
    W32(c.eax + 0x8u, c.ebp);  // 007A1ED8 mov [eax+0x08], ebp
    goto loc_007A24F1;  // 007A1EDB jmp 0x007A24F1
loc_007A1EE0:
    c.ebx = R32(c.esp + 0x14u);  // 007A1EE0 mov ebx, [esp+0x14]
    goto loc_007A1EF0;  // 007A1EE4 jmp 0x007A1EF0
loc_007A1EF0:
    c.ebp = R32(c.esp + 0xF4u);  // 007A1EF0 mov ebp, [esp+0xF4]
    Push(c, c.ebp);  // 007A1EF7 push ebp
    CallAt(c, 0x0011DB20, 0x007A1EFD);  // 007A1EF8 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 007A1EFD add esp, 0x04
    if (c.eax == 0) {  // 007A1F02 jnz 0x007A1F09
        c.eax = 0x922E94u;  // 007A1F04 mov eax, 0x922E94
    }
    Push(c, 0x1CD93u);  // 007A1F09 push 0x1CD93
    c.ecx = c.eax;  // 007A1F0E mov ecx, eax
    CallAt(c, 0x00602A40, 0x007A1F15);  // 007A1F10 call 0x00602A40
    c.esi = R32(c.eax + 0x8u);  // 007A1F15 mov esi, [eax+0x08]
    Push(c, c.ebp);  // 007A1F18 push ebp
    CallAt(c, 0x0011DB20, 0x007A1F1E);  // 007A1F19 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 007A1F1E add esp, 0x04
    if (c.eax == 0) {  // 007A1F23 jnz 0x007A1F2A
        c.eax = 0x922E94u;  // 007A1F25 mov eax, 0x922E94
    }
    Push(c, 0x1CD93u);  // 007A1F2A push 0x1CD93
    c.ecx = c.eax;  // 007A1F2F mov ecx, eax
    CallAt(c, 0x00602A40, 0x007A1F36);  // 007A1F31 call 0x00602A40
    c.edi = c.eax;  // 007A1F36 mov edi, eax
    c.eax = R32(c.edi + 0x8u);  // 007A1F38 mov eax, [edi+0x08]
    c.esi = c.esi - 1u;  // 007A1F3B dec esi
    if (c.esi < c.eax) {  // 007A1F3E jnb 0x007A1F4A
        c.edx = R32(c.edi);  // 007A1F40 mov edx, [edi]
        c.ecx = c.esi + c.esi * 2;  // 007A1F42 lea ecx, [esi+esi*2]
        c.esi = c.edx + c.ecx * 4;  // 007A1F45 lea esi, [edx+ecx*4]
        goto loc_007A1F61;  // 007A1F48 jmp 0x007A1F61
    }
    c.eax = c.esi + 0x4u;  // 007A1F4A lea eax, [esi+0x04]
    Push(c, c.eax);  // 007A1F4D push eax
    c.ecx = c.esi + 0x1u;  // 007A1F4E lea ecx, [esi+0x01]
    Push(c, c.ecx);  // 007A1F51 push ecx
    c.ecx = c.edi;  // 007A1F52 mov ecx, edi
    CallAt(c, 0x0045CDE0, 0x007A1F59);  // 007A1F54 call 0x0045CDE0
    c.eax = R32(c.edi);  // 007A1F59 mov eax, [edi]
    c.edx = c.esi + c.esi * 2;  // 007A1F5B lea edx, [esi+esi*2]
    c.esi = c.eax + c.edx * 4;  // 007A1F5E lea esi, [eax+edx*4]
loc_007A1F61:
    c.ecx = c.esp + 0xB4u;  // 007A1F61 lea ecx, [esp+0xB4]
    Push(c, c.ebx);  // 007A1F68 push ebx
    Push(c, c.ecx);  // 007A1F69 push ecx
    CallAt(c, R32(0x922B20u), 0x007A1F70);  // 007A1F6A call [0x00922B20]
    c.edx = R32(c.eax);  // 007A1F70 mov edx, [eax]
    W32(c.esp + 0x94u, c.edx);  // 007A1F72 mov [esp+0x94], edx
    c.ecx = R32(c.eax + 0x4u);  // 007A1F79 mov ecx, [eax+0x04]
    W32(c.esp + 0x98u, c.ecx);  // 007A1F7C mov [esp+0x98], ecx
    c.edx = R32(c.eax + 0x8u);  // 007A1F83 mov edx, [eax+0x08]
    c.eax = c.esp + 0x94u;  // 007A1F86 lea eax, [esp+0x94]
    Push(c, c.esi);  // 007A1F8D push esi
    Push(c, c.eax);  // 007A1F8E push eax
    W32(c.esp + 0xA4u, c.edx);  // 007A1F8F mov [esp+0xA4], edx
    CallAt(c, R32(0x922268u), 0x007A1F9C);  // 007A1F96 call [0x00922268]
    FstpF(c, c.esp + 0x48u);  // 007A1F9C fstp [esp+0x48]
    Push(c, c.ebp);  // 007A1FA0 push ebp
    CallAt(c, 0x0011DB20, 0x007A1FA6);  // 007A1FA1 call 0x0011DB20
    c.esp = c.esp + 0x14u;  // 007A1FA6 add esp, 0x14
    if (c.eax == 0) {  // 007A1FAB jnz 0x007A1FB2
        c.eax = 0x922E94u;  // 007A1FAD mov eax, 0x922E94
    }
    Push(c, 0x1CD93u);  // 007A1FB2 push 0x1CD93
    c.ecx = c.eax;  // 007A1FB7 mov ecx, eax
    CallAt(c, 0x00602A40, 0x007A1FBE);  // 007A1FB9 call 0x00602A40
    c.esi = R32(c.eax + 0x8u);  // 007A1FBE mov esi, [eax+0x08]
    Push(c, c.ebp);  // 007A1FC1 push ebp
    CallAt(c, 0x0011DB20, 0x007A1FC7);  // 007A1FC2 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 007A1FC7 add esp, 0x04
    if (c.eax == 0) {  // 007A1FCC jnz 0x007A1FD3
        c.eax = 0x922E94u;  // 007A1FCE mov eax, 0x922E94
    }
    Push(c, 0x1CD93u);  // 007A1FD3 push 0x1CD93
    c.ecx = c.eax;  // 007A1FD8 mov ecx, eax
    CallAt(c, 0x00602A40, 0x007A1FDF);  // 007A1FDA call 0x00602A40
    c.edi = c.eax;  // 007A1FDF mov edi, eax
    c.eax = R32(c.edi + 0x8u);  // 007A1FE1 mov eax, [edi+0x08]
    c.esi = c.esi - 1u;  // 007A1FE4 dec esi
    if (c.esi < c.eax) {  // 007A1FE7 jnb 0x007A1FF3
        c.edx = R32(c.edi);  // 007A1FE9 mov edx, [edi]
        c.ecx = c.esi + c.esi * 2;  // 007A1FEB lea ecx, [esi+esi*2]
        c.eax = c.edx + c.ecx * 4;  // 007A1FEE lea eax, [edx+ecx*4]
        goto loc_007A200A;  // 007A1FF1 jmp 0x007A200A
    }
    c.eax = c.esi + 0x4u;  // 007A1FF3 lea eax, [esi+0x04]
    Push(c, c.eax);  // 007A1FF6 push eax
    c.ecx = c.esi + 0x1u;  // 007A1FF7 lea ecx, [esi+0x01]
    Push(c, c.ecx);  // 007A1FFA push ecx
    c.ecx = c.edi;  // 007A1FFB mov ecx, edi
    CallAt(c, 0x0045CDE0, 0x007A2002);  // 007A1FFD call 0x0045CDE0
    c.eax = R32(c.edi);  // 007A2002 mov eax, [edi]
    c.edx = c.esi + c.esi * 2;  // 007A2004 lea edx, [esi+esi*2]
    c.eax = c.eax + c.edx * 4;  // 007A2007 lea eax, [eax+edx*4]
loc_007A200A:
    c.ecx = R32(c.eax);  // 007A200A mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 007A200C mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 007A200F mov eax, [eax+0x08]
    W32(c.esp + 0x28u, c.ecx);  // 007A2012 mov [esp+0x28], ecx
    c.ecx = R32(c.esp + 0x38u);  // 007A2016 mov ecx, [esp+0x38]
    W32(c.esp + 0x10u, c.ecx);  // 007A201A mov [esp+0x10], ecx
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 007A201E movss xmm0, dword ptr [esp+0x10]
    fa = c.xmm[0].f[0]; fb = F(0x83EBB8u);
    W32(c.esp + 0x2Cu, c.edx);  // 007A202B mov [esp+0x2C], edx
    W32(c.esp + 0x30u, c.eax);  // 007A202F mov [esp+0x30], eax
    if (fa > fb) {  // 007A2033 jbe 0x007A203C
        c.eax = 0x1u;  // 007A2035 mov eax, 0x01
        goto loc_007A203E;  // 007A203A jmp 0x007A203E
    }
    c.eax = 0u;  // 007A203C xor eax, eax
loc_007A203E:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 007A203E cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 007A2049 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_007A2324;  // 007A204D jnp 0x007A2324
    LoadSS(c, 0, R32(c.esp + 0x38u));  // 007A2053 movss xmm0, dword ptr [esp+0x38]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83F028u));  // 007A2059 mulss xmm0, [0x0083F028]
    c.ecx = R32(0x922EC0u);  // 007A2061 mov ecx, [0x00922EC0]
    c.eax = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 007A2067 cvttss2si eax, xmm0
    ua = c.eax; ub = c.ecx;
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 007A206D cvtsi2ss xmm0, eax
    if (ua == ub) {  // 007A2071 jnz 0x007A207B
        LoadSS(c, 0, R32(0x922EACu));  // 007A2073 movss xmm0, dword ptr [0x00922EAC]
    }
    c.edx = c.esp + 0xCCu;  // 007A207B lea edx, [esp+0xCC]
    Push(c, c.ebx);  // 007A2082 push ebx
    Push(c, c.edx);  // 007A2083 push edx
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 007A2084 movss [esp+0x3C], xmm0
    CallAt(c, R32(0x922B20u), 0x007A2090);  // 007A208A call [0x00922B20]
    c.ecx = R32(c.eax);  // 007A2090 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 007A2092 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 007A2095 mov eax, [eax+0x08]
    W32(c.esp + 0x64u, c.ecx);  // 007A2098 mov [esp+0x64], ecx
    LoadSS(c, 2, R32(c.esp + 0x64u));  // 007A209C movss xmm2, dword ptr [esp+0x64]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esp + 0x30u);  // 007A20A2 subss xmm2, [esp+0x30]
    W32(c.esp + 0x68u, c.edx);  // 007A20A8 mov [esp+0x68], edx
    LoadSS(c, 1, R32(c.esp + 0x68u));  // 007A20AC movss xmm1, dword ptr [esp+0x68]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x34u);  // 007A20B2 subss xmm1, [esp+0x34]
    W32(c.esp + 0x6Cu, c.eax);  // 007A20B8 mov [esp+0x6C], eax
    LoadSS(c, 0, R32(c.esp + 0x6Cu));  // 007A20BC movss xmm0, dword ptr [esp+0x6C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x38u);  // 007A20C2 subss xmm0, [esp+0x38]
    c.ecx = c.esp + 0x88u;  // 007A20C8 lea ecx, [esp+0x88]
    Push(c, c.ecx);  // 007A20CF push ecx
    c.edx = c.esp + 0x58u;  // 007A20D0 lea edx, [esp+0x58]
    W32(c.esp + 0x94u, c.xmm[0].u[0]);  // 007A20D4 movss [esp+0x94], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 007A20DD movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.edx);  // 007A20E5 push edx
    W32(c.esp + 0x90u, c.xmm[2].u[0]);  // 007A20E6 movss [esp+0x90], xmm2
    W32(c.esp + 0x94u, c.xmm[1].u[0]);  // 007A20EF movss [esp+0x94], xmm1
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 007A20F8 movss [esp+0x5C], xmm0
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 007A20FE movss [esp+0x60], xmm0
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 007A2104 movss [esp+0x64], xmm0
    CallAt(c, R32(0x922284u), 0x007A2110);  // 007A210A call [0x00922284]
    c.eax = R32(c.esp + 0x5Cu);  // 007A2110 mov eax, [esp+0x5C]
    c.ecx = R32(c.esp + 0x60u);  // 007A2114 mov ecx, [esp+0x60]
    LoadSS(c, 0, R32(0x922EB8u));  // 007A2118 movss xmm0, dword ptr [0x00922EB8]
    c.edx = R32(c.esp + 0x64u);  // 007A2120 mov edx, [esp+0x64]
    W32(c.esp + 0x28u, c.eax);  // 007A2124 mov [esp+0x28], eax
    c.eax = c.esp + 0x28u;  // 007A2128 lea eax, [esp+0x28]
    W32(c.esp + 0x2Cu, c.ecx);  // 007A212C mov [esp+0x2C], ecx
    Push(c, c.eax);  // 007A2130 push eax
    c.ecx = c.esp + 0x54u;  // 007A2131 lea ecx, [esp+0x54]
    Push(c, c.ecx);  // 007A2135 push ecx
    W32(c.esp + 0x38u, c.edx);  // 007A2136 mov [esp+0x38], edx
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 007A213A movss [esp+0x58], xmm0
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 007A2140 movss [esp+0x5C], xmm0
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 007A2146 movss [esp+0x60], xmm0
    CallAt(c, R32(0x922290u), 0x007A2152);  // 007A214C call [0x00922290]
    c.edx = R32(c.esp + 0x58u);  // 007A2152 mov edx, [esp+0x58]
    c.eax = R32(c.esp + 0x5Cu);  // 007A2156 mov eax, [esp+0x5C]
    c.ecx = R32(c.esp + 0x60u);  // 007A215A mov ecx, [esp+0x60]
    W32(c.esp + 0x30u, c.edx);  // 007A215E mov [esp+0x30], edx
    c.edx = R32(c.esp + 0x4Cu);  // 007A2162 mov edx, [esp+0x4C]
    c.esp = c.esp + 0x18u;  // 007A2166 add esp, 0x18
    W32(c.esp + 0x1Cu, c.eax);  // 007A2169 mov [esp+0x1C], eax
    W32(c.esp + 0x20u, c.ecx);  // 007A216D mov [esp+0x20], ecx
    c.ebx = 0u;  // 007A2171 xor ebx, ebx
    W32(c.esp + 0x10u, c.edx);  // 007A2173 mov [esp+0x10], edx
    goto loc_007A2180;  // 007A2177 jmp 0x007A2180
loc_007A2180:
    LoadSS(c, 1, R32(c.esp + 0x10u));  // 007A2180 movss xmm1, dword ptr [esp+0x10]
    c.xmm[0].f[0] = float(int32_t(c.ebx));  // 007A2186 cvtsi2ss xmm0, ebx
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 007A218D jbe 0x007A2196
        c.eax = 0x1u;  // 007A218F mov eax, 0x01
        goto loc_007A2198;  // 007A2194 jmp 0x007A2198
    }
    c.eax = 0u;  // 007A2196 xor eax, eax
loc_007A2198:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 007A2198 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 007A21A3 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_007A2320;  // 007A21A7 jnp 0x007A2320
    Push(c, c.ebp);  // 007A21AD push ebp
    CallAt(c, 0x0011DB20, 0x007A21B3);  // 007A21AE call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 007A21B3 add esp, 0x04
    if (c.eax == 0) {  // 007A21B8 jnz 0x007A21BF
        c.eax = 0x922E94u;  // 007A21BA mov eax, 0x922E94
    }
    Push(c, 0x1CD93u);  // 007A21BF push 0x1CD93
    c.ecx = c.eax;  // 007A21C4 mov ecx, eax
    CallAt(c, 0x00602A40, 0x007A21CB);  // 007A21C6 call 0x00602A40
    c.esi = R32(c.eax + 0x8u);  // 007A21CB mov esi, [eax+0x08]
    Push(c, c.ebp);  // 007A21CE push ebp
    CallAt(c, 0x0011DB20, 0x007A21D4);  // 007A21CF call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 007A21D4 add esp, 0x04
    if (c.eax == 0) {  // 007A21D9 jnz 0x007A21E0
        c.eax = 0x922E94u;  // 007A21DB mov eax, 0x922E94
    }
    Push(c, 0x1CD93u);  // 007A21E0 push 0x1CD93
    c.ecx = c.eax;  // 007A21E5 mov ecx, eax
    CallAt(c, 0x00602A40, 0x007A21EC);  // 007A21E7 call 0x00602A40
    c.edi = c.eax;  // 007A21EC mov edi, eax
    c.eax = R32(c.edi + 0x8u);  // 007A21EE mov eax, [edi+0x08]
    c.esi = c.esi - 1u;  // 007A21F1 dec esi
    if (c.esi < c.eax) {  // 007A21F4 jnb 0x007A2200
        c.ecx = R32(c.edi);  // 007A21F6 mov ecx, [edi]
        c.eax = c.esi + c.esi * 2;  // 007A21F8 lea eax, [esi+esi*2]
        c.eax = c.ecx + c.eax * 4;  // 007A21FB lea eax, [ecx+eax*4]
        goto loc_007A2217;  // 007A21FE jmp 0x007A2217
    }
    c.edx = c.esi + 0x4u;  // 007A2200 lea edx, [esi+0x04]
    Push(c, c.edx);  // 007A2203 push edx
    c.eax = c.esi + 0x1u;  // 007A2204 lea eax, [esi+0x01]
    Push(c, c.eax);  // 007A2207 push eax
    c.ecx = c.edi;  // 007A2208 mov ecx, edi
    CallAt(c, 0x0045CDE0, 0x007A220F);  // 007A220A call 0x0045CDE0
    c.edx = R32(c.edi);  // 007A220F mov edx, [edi]
    c.ecx = c.esi + c.esi * 2;  // 007A2211 lea ecx, [esi+esi*2]
    c.eax = c.edx + c.ecx * 4;  // 007A2214 lea eax, [edx+ecx*4]
loc_007A2217:
    c.ecx = R32(c.eax);  // 007A2217 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 007A2219 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 007A221C mov eax, [eax+0x08]
    LoadSS(c, 0, R32(0x83EBB8u));  // 007A221F movss xmm0, dword ptr [0x0083EBB8]
    Push(c, c.ecx);  // 007A2227 push ecx
    W32(c.esp + 0x34u, c.eax);  // 007A2228 mov [esp+0x34], eax
    c.eax = c.esp;  // 007A222C mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 007A222E movss [eax], xmm0
    c.eax = R32(c.esp + 0x20u);  // 007A2232 mov eax, [esp+0x20]
    W32(c.esp + 0x2Cu, c.ecx);  // 007A2236 mov [esp+0x2C], ecx
    W32(c.esp + 0xB4u, c.esp);  // 007A223A mov [esp+0xB4], esp
    W32(c.esp + 0x30u, c.edx);  // 007A2241 mov [esp+0x30], edx
    c.edx = R32(c.esp + 0x1Cu);  // 007A2245 mov edx, [esp+0x1C]
    c.esp = c.esp - 0xCu;  // 007A2249 sub esp, 0x0C
    c.ecx = c.esp;  // 007A224C mov ecx, esp
    W32(c.ecx, c.edx);  // 007A224E mov [ecx], edx
    c.edx = R32(c.esp + 0x30u);  // 007A2250 mov edx, [esp+0x30]
    W32(c.ecx + 0x4u, c.eax);  // 007A2254 mov [ecx+0x04], eax
    c.eax = c.esp + 0xD0u;  // 007A2257 lea eax, [esp+0xD0]
    Push(c, c.eax);  // 007A225E push eax
    W32(c.ecx + 0x8u, c.edx);  // 007A225F mov [ecx+0x08], edx
    CallAt(c, 0x00182090, 0x007A2267);  // 007A2262 call 0x00182090
    LoadSS(c, 0, R32(c.eax));  // 007A2267 movss xmm0, dword ptr [eax]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x3Cu));  // 007A226B addss xmm0, [esp+0x3C]
    W32(c.esp + 0x7Cu, c.xmm[0].u[0]);  // 007A2271 movss [esp+0x7C], xmm0
    LoadSS(c, 0, R32(c.eax + 0x4u));  // 007A2277 movss xmm0, dword ptr [eax+0x04]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x40u));  // 007A227C addss xmm0, [esp+0x40]
    W32(c.esp + 0x80u, c.xmm[0].u[0]);  // 007A2282 movss [esp+0x80], xmm0
    LoadSS(c, 0, R32(c.eax + 0x8u));  // 007A228B movss xmm0, dword ptr [eax+0x08]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x44u));  // 007A2290 addss xmm0, [esp+0x44]
    Push(c, c.ebp);  // 007A2296 push ebp
    W32(c.esp + 0x88u, c.xmm[0].u[0]);  // 007A2297 movss [esp+0x88], xmm0
    CallAt(c, 0x0011DB20, 0x007A22A5);  // 007A22A0 call 0x0011DB20
    c.esp = c.esp + 0x18u;  // 007A22A5 add esp, 0x18
    if (c.eax == 0) {  // 007A22AA jnz 0x007A22B1
        c.eax = 0x922E94u;  // 007A22AC mov eax, 0x922E94
    }
    Push(c, 0x1CD93u);  // 007A22B1 push 0x1CD93
    c.ecx = c.eax;  // 007A22B6 mov ecx, eax
    CallAt(c, 0x00602A40, 0x007A22BD);  // 007A22B8 call 0x00602A40
    c.esi = R32(c.eax + 0x8u);  // 007A22BD mov esi, [eax+0x08]
    Push(c, c.ebp);  // 007A22C0 push ebp
    CallAt(c, 0x0011DB20, 0x007A22C6);  // 007A22C1 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 007A22C6 add esp, 0x04
    if (c.eax == 0) {  // 007A22CB jnz 0x007A22D2
        c.eax = 0x922E94u;  // 007A22CD mov eax, 0x922E94
    }
    Push(c, 0x1CD93u);  // 007A22D2 push 0x1CD93
    c.ecx = c.eax;  // 007A22D7 mov ecx, eax
    CallAt(c, 0x00602A40, 0x007A22DE);  // 007A22D9 call 0x00602A40
    c.edi = c.eax;  // 007A22DE mov edi, eax
    if (c.esi < R32(c.edi + 0x8u)) {  // 007A22E3 jnb 0x007A22EF
        c.edx = R32(c.edi);  // 007A22E5 mov edx, [edi]
        c.ecx = c.esi + c.esi * 2;  // 007A22E7 lea ecx, [esi+esi*2]
        c.eax = c.edx + c.ecx * 4;  // 007A22EA lea eax, [edx+ecx*4]
        goto loc_007A2306;  // 007A22ED jmp 0x007A2306
    }
    c.eax = c.esi + 0x4u;  // 007A22EF lea eax, [esi+0x04]
    Push(c, c.eax);  // 007A22F2 push eax
    c.ecx = c.esi + 0x1u;  // 007A22F3 lea ecx, [esi+0x01]
    Push(c, c.ecx);  // 007A22F6 push ecx
    c.ecx = c.edi;  // 007A22F7 mov ecx, edi
    CallAt(c, 0x0045CDE0, 0x007A22FE);  // 007A22F9 call 0x0045CDE0
    c.eax = R32(c.edi);  // 007A22FE mov eax, [edi]
    c.edx = c.esi + c.esi * 2;  // 007A2300 lea edx, [esi+esi*2]
    c.eax = c.eax + c.edx * 4;  // 007A2303 lea eax, [eax+edx*4]
loc_007A2306:
    c.ecx = R32(c.esp + 0x68u);  // 007A2306 mov ecx, [esp+0x68]
    c.edx = R32(c.esp + 0x6Cu);  // 007A230A mov edx, [esp+0x6C]
    W32(c.eax, c.ecx);  // 007A230E mov [eax], ecx
    c.ecx = R32(c.esp + 0x70u);  // 007A2310 mov ecx, [esp+0x70]
    W32(c.eax + 0x4u, c.edx);  // 007A2314 mov [eax+0x04], edx
    W32(c.eax + 0x8u, c.ecx);  // 007A2317 mov [eax+0x08], ecx
    c.ebx = c.ebx + 1u;  // 007A231A inc ebx
    goto loc_007A2180;  // 007A231B jmp 0x007A2180
loc_007A2320:
    c.ebx = R32(c.esp + 0x14u);  // 007A2320 mov ebx, [esp+0x14]
loc_007A2324:
    c.edx = c.esp + 0xD8u;  // 007A2324 lea edx, [esp+0xD8]
    Push(c, c.ebx);  // 007A232B push ebx
    Push(c, c.edx);  // 007A232C push edx
    CallAt(c, R32(0x922B20u), 0x007A2333);  // 007A232D call [0x00922B20]
    c.ecx = R32(c.eax + 0x4u);  // 007A2333 mov ecx, [eax+0x04]
    c.edx = R32(c.eax + 0x8u);  // 007A2336 mov edx, [eax+0x08]
    c.ebx = R32(c.eax);  // 007A2339 mov ebx, [eax]
    Push(c, c.ebp);  // 007A233B push ebp
    W32(c.esp + 0x84u, c.ecx);  // 007A233C mov [esp+0x84], ecx
    W32(c.esp + 0x88u, c.edx);  // 007A2343 mov [esp+0x88], edx
    CallAt(c, 0x0011DB20, 0x007A234F);  // 007A234A call 0x0011DB20
    c.esi = c.eax;  // 007A234F mov esi, eax
    c.edi = 0u;  // 007A2351 xor edi, edi
    c.esp = c.esp + 0xCu;  // 007A2353 add esp, 0x0C
    if (c.esi == c.edi) {  // 007A2358 jnz 0x007A235F
        c.esi = 0x922E94u;  // 007A235A mov esi, 0x922E94
    }
    Push(c, 0x1CD93u);  // 007A235F push 0x1CD93
    c.ecx = c.esi;  // 007A2364 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x007A236B);  // 007A2366 call 0x0011DB70
    if (c.eax == c.edi) {  // 007A236D jnz 0x007A23B0
        W32(c.esp + 0xA4u, c.edi);  // 007A236F mov [esp+0xA4], edi
        W32(c.esp + 0xA8u, c.edi);  // 007A2376 mov [esp+0xA8], edi
        W32(c.esp + 0xACu, c.edi);  // 007A237D mov [esp+0xAC], edi
        c.eax = c.esp + 0xA4u;  // 007A2384 lea eax, [esp+0xA4]
        Push(c, c.eax);  // 007A238B push eax
        Push(c, 0x1CD93u);  // 007A238C push 0x1CD93
        c.ecx = c.esi;  // 007A2391 mov ecx, esi
        W32(c.esp + 0xF4u, 0x1u);  // 007A2393 mov dword ptr [esp+0xF4], 0x01
        CallAt(c, 0x006029C0, 0x007A23A3);  // 007A239E call 0x006029C0
        W32(c.esp + 0xECu, 0xFFFFFFFFu);  // 007A23A3 mov dword ptr [esp+0xEC], 0xFFFFFFFF
        c.edi = c.edi;  // 007A23AE mov edi, edi
    }
    c.eax = R32(c.eax);  // 007A23B0 mov eax, [eax]
    c.edi = R32(c.eax + 0x8u);  // 007A23B2 mov edi, [eax+0x08]
    Push(c, c.ebp);  // 007A23B5 push ebp
    CallAt(c, 0x0011DB20, 0x007A23BB);  // 007A23B6 call 0x0011DB20
    c.esi = c.eax;  // 007A23BB mov esi, eax
    c.esp = c.esp + 0x4u;  // 007A23BD add esp, 0x04
    if (c.esi == 0) {  // 007A23C2 jnz 0x007A23C9
        c.esi = 0x922E94u;  // 007A23C4 mov esi, 0x922E94
    }
    Push(c, 0x1CD93u);  // 007A23C9 push 0x1CD93
    c.ecx = c.esi;  // 007A23CE mov ecx, esi
    CallAt(c, 0x0011DB70, 0x007A23D5);  // 007A23D0 call 0x0011DB70
    c.ecx = 0u;  // 007A23D5 xor ecx, ecx
    if (c.eax == c.ecx) {  // 007A23D9 jnz 0x007A2420
        W32(c.esp + 0x98u, c.ecx);  // 007A23DB mov [esp+0x98], ecx
        W32(c.esp + 0x9Cu, c.ecx);  // 007A23E2 mov [esp+0x9C], ecx
        W32(c.esp + 0xA0u, c.ecx);  // 007A23E9 mov [esp+0xA0], ecx
        c.ecx = c.esp + 0x98u;  // 007A23F0 lea ecx, [esp+0x98]
        Push(c, c.ecx);  // 007A23F7 push ecx
        Push(c, 0x1CD93u);  // 007A23F8 push 0x1CD93
        c.ecx = c.esi;  // 007A23FD mov ecx, esi
        W32(c.esp + 0xF4u, 0x2u);  // 007A23FF mov dword ptr [esp+0xF4], 0x02
        CallAt(c, 0x006029C0, 0x007A240F);  // 007A240A call 0x006029C0
        W32(c.esp + 0xECu, 0xFFFFFFFFu);  // 007A240F mov dword ptr [esp+0xEC], 0xFFFFFFFF
        c.ecx = 0u;  // 007A241A xor ecx, ecx
        c.esp = c.esp;  // 007A241C lea esp, [esp]
    }
    c.esi = R32(c.eax);  // 007A2420 mov esi, [eax]
    if (c.edi < R32(c.esi + 0x8u)) {  // 007A2425 jnb 0x007A2431
        c.eax = R32(c.esi);  // 007A2427 mov eax, [esi]
        c.edx = c.edi + c.edi * 2;  // 007A2429 lea edx, [edi+edi*2]
        c.eax = c.eax + c.edx * 4;  // 007A242C lea eax, [eax+edx*4]
        goto loc_007A244A;  // 007A242F jmp 0x007A244A
    }
    c.ecx = c.edi + 0x4u;  // 007A2431 lea ecx, [edi+0x04]
    Push(c, c.ecx);  // 007A2434 push ecx
    c.edx = c.edi + 0x1u;  // 007A2435 lea edx, [edi+0x01]
    Push(c, c.edx);  // 007A2438 push edx
    c.ecx = c.esi;  // 007A2439 mov ecx, esi
    CallAt(c, 0x0045CDE0, 0x007A2440);  // 007A243B call 0x0045CDE0
    c.ecx = R32(c.esi);  // 007A2440 mov ecx, [esi]
    c.eax = c.edi + c.edi * 2;  // 007A2442 lea eax, [edi+edi*2]
    c.eax = c.ecx + c.eax * 4;  // 007A2445 lea eax, [ecx+eax*4]
    c.ecx = 0u;  // 007A2448 xor ecx, ecx
loc_007A244A:
    c.edx = R32(c.esp + 0x78u);  // 007A244A mov edx, [esp+0x78]
    c.esi = R32(c.esp + 0x14u);  // 007A244E mov esi, [esp+0x14]
    W32(c.eax, c.ebx);  // 007A2452 mov [eax], ebx
    W32(c.eax + 0x4u, c.edx);  // 007A2454 mov [eax+0x04], edx
    c.edx = R32(c.esp + 0x7Cu);  // 007A2457 mov edx, [esp+0x7C]
    W32(c.eax + 0x8u, c.edx);  // 007A245B mov [eax+0x08], edx
    c.eax = c.esp + 0x58u;  // 007A245E lea eax, [esp+0x58]
    W32(c.esp + 0x14u, c.ecx);  // 007A2462 mov [esp+0x14], ecx
    Push(c, c.eax);  // 007A2466 push eax
    c.ecx = c.esp + 0x14u;  // 007A2467 lea ecx, [esp+0x14]
    W32(c.esp + 0x14u, c.esi);  // 007A246B mov [esp+0x14], esi
    CallAt(c, 0x00119E50, 0x007A2474);  // 007A246F call 0x00119E50
    ua = R32(c.eax); ub = 0x0u;
    c.ecx = c.esp + 0x58u;  // 007A2477 lea ecx, [esp+0x58]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 007A247B setnz bl
    CallAt(c, 0x0011D640, 0x007A2483);  // 007A247E call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 007A2485 jz 0x007A24CD
        c.ecx = c.esp + 0x3Cu;  // 007A2487 lea ecx, [esp+0x3C]
        Push(c, c.ecx);  // 007A248B push ecx
        c.ecx = c.esp + 0x14u;  // 007A248C lea ecx, [esp+0x14]
        CallAt(c, 0x00119E50, 0x007A2495);  // 007A2490 call 0x00119E50
        Push(c, 0x0u);  // 007A2495 push 0x00
        Push(c, 0x0u);  // 007A2497 push 0x00
        Push(c, 0x0u);  // 007A2499 push 0x00
        Push(c, 0xD786B4Cu);  // 007A249B push 0xD786B4C
        Push(c, c.eax);  // 007A24A0 push eax
        W32(c.esp + 0x100u, 0x3u);  // 007A24A1 mov dword ptr [esp+0x100], 0x03
        CallAt(c, R32(0x9221C4u), 0x007A24B2);  // 007A24AC call [0x009221C4]
        c.esp = c.esp + 0x14u;  // 007A24B2 add esp, 0x14
        c.ecx = c.esp + 0x3Cu;  // 007A24B5 lea ecx, [esp+0x3C]
        W32(c.esp + 0x14u, c.eax);  // 007A24B9 mov [esp+0x14], eax
        W32(c.esp + 0xECu, 0xFFFFFFFFu);  // 007A24BD mov dword ptr [esp+0xEC], 0xFFFFFFFF
        CallAt(c, 0x0011D640, 0x007A24CD);  // 007A24C8 call 0x0011D640
    }
    Push(c, c.esi);  // 007A24CD push esi
    CallAt(c, R32(0x922540u), 0x007A24D4);  // 007A24CE call [0x00922540]
    c.edx = R32(c.esp + 0x18u);  // 007A24D4 mov edx, [esp+0x18]
    Push(c, c.edx);  // 007A24D8 push edx
    CallAt(c, R32(0x922214u), 0x007A24DF);  // 007A24D9 call [0x00922214]
    c.esp = c.esp + 0x8u;  // 007A24DF add esp, 0x08
    if (c.eax != 0) goto loc_007A1EE0;  // 007A24E4 jnz 0x007A1EE0
    goto loc_007A1EB8;  // 007A24EA jmp 0x007A1EB8
loc_007A24EF:
    c.eax = 0u;  // 007A24EF xor eax, eax
loc_007A24F1:
    Push(c, 0x0u);  // 007A24F1 push 0x00
    Push(c, c.eax);  // 007A24F3 push eax
    Push(c, c.ebp);  // 007A24F4 push ebp
    Push(c, 0x0u);  // 007A24F5 push 0x00
    Push(c, 0x0u);  // 007A24F7 push 0x00
    Push(c, 0x0u);  // 007A24F9 push 0x00
    CallAt(c, R32(0x92216Cu), 0x007A2501);  // 007A24FB call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 007A2501 add esp, 0x18
loc_007A2504:
    c.ecx = R32(c.esp + 0xE4u);  // 007A2504 mov ecx, [esp+0xE4]
    c.edi = Pop(c);  // 007A250B pop edi
    c.esi = Pop(c);  // 007A250C pop esi
    c.ebp = Pop(c);  // 007A250D pop ebp
    W32(c.fs_base, c.ecx);  // 007A250E mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 007A2515 pop ebx
    c.esp = c.esp + 0xE0u;  // 007A2516 add esp, 0xE0
    return Ret(c);  // 007A251C ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(007992F0) { decomp::BroLvl_drageeth_Start_teeth_Event18V2Bombs(ctx); }
DECOMP_FUNC(007A0200) { decomp::BroLvl_drageeth_GetFunctionByHash(ctx); }
DECOMP_FUNC(007A1D80) { decomp::BroLvl_drageeth_ScrEnt_GetTarget_script_sound_IsDefined_7A1D80(ctx); }
