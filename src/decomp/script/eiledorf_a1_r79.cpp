// script / EILEDORF mission section, agent 1 round 79: eiledorf level script functions (one per code shape; the functions of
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
inline uint32_t LahfOf(double a, double b) {
    const bool un = a != a || b != b;
    return ((un || a == b) ? 0x40u : 0u) | (un ? 0x4u : 0u) | 0x2u | ((un || a < b) ? 0x1u : 0u);
}
inline bool EvenParity(uint32_t v) {
    v &= 0xFF;
    v ^= v >> 4;
    v ^= v >> 2;
    v ^= v >> 1;
    return !(v & 1);
}

// BroLvl_eiledorf_SetupTrenchTriggers_WaitOnObject_740960 (00740960): the texts spawn_cemetary5, spawn_trench1_guys, spawn_trench1b_guys, trench_T_approach, trench3_start, spawn_trench3a_guys, CP279, CP371; calls Scr_WaitOnObject, ScriptString_FromText, ScriptString_Release; the script interface's 0x9221C4, 0x922540; an SEH frame
void BroLvl_eiledorf_SetupTrenchTriggers_WaitOnObject_740960(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00740960 push 0xFFFFFFFF
    Push(c, 0x3658DAu);  // 00740962 push 0x3658DA
    c.eax = R32(c.fs_base);  // 00740967 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0074096D push eax
    W32(c.fs_base, c.esp);  // 0074096E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00740975 sub esp, 0x08
    c.eax = R32(0x922030u);  // 00740978 mov eax, [0x00922030]
    c.ecx = R32(c.eax + 0x900u);  // 0074097D mov ecx, [eax+0x900]
    Push(c, c.esi);  // 00740983 push esi
    Push(c, c.ecx);  // 00740984 push ecx
    CallAt(c, 0x0011E780, 0x0074098A);  // 00740985 call 0x0011E780
    c.esp = c.esp + 0x4u;  // 0074098A add esp, 0x04
    Push(c, 0x81E714u);  // 0074098D push 0x81E714
    c.ecx = c.esp + 0x8u;  // 00740992 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x0074099B);  // 00740996 call 0x0011EB50
    Push(c, 0x0u);  // 0074099B push 0x00
    Push(c, 0x0u);  // 0074099D push 0x00
    Push(c, 0x0u);  // 0074099F push 0x00
    c.edx = c.esp + 0x10u;  // 007409A1 lea edx, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 007409A5 push 0xD786B4C
    Push(c, c.edx);  // 007409AA push edx
    W32(c.esp + 0x28u, 0x0u);  // 007409AB mov dword ptr [esp+0x28], 0x00
    CallAt(c, R32(0x9221C4u), 0x007409B9);  // 007409B3 call [0x009221C4]
    Push(c, c.eax);  // 007409B9 push eax
    CallAt(c, R32(0x922540u), 0x007409C0);  // 007409BA call [0x00922540]
    c.esi = c.esi | 0xFFFFFFFFu;  // 007409C0 or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x18u;  // 007409C3 add esp, 0x18
    c.ecx = c.esp + 0x4u;  // 007409C6 lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 007409CA mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x007409D3);  // 007409CE call 0x0011D640
    Push(c, 0x81E700u);  // 007409D3 push 0x81E700
    c.ecx = c.esp + 0x8u;  // 007409D8 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x007409E1);  // 007409DC call 0x0011EB50
    Push(c, 0x0u);  // 007409E1 push 0x00
    Push(c, 0x0u);  // 007409E3 push 0x00
    Push(c, 0x0u);  // 007409E5 push 0x00
    c.eax = c.esp + 0x10u;  // 007409E7 lea eax, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 007409EB push 0xD786B4C
    Push(c, c.eax);  // 007409F0 push eax
    W32(c.esp + 0x28u, 0x1u);  // 007409F1 mov dword ptr [esp+0x28], 0x01
    CallAt(c, R32(0x9221C4u), 0x007409FF);  // 007409F9 call [0x009221C4]
    Push(c, c.eax);  // 007409FF push eax
    CallAt(c, R32(0x922540u), 0x00740A06);  // 00740A00 call [0x00922540]
    c.esp = c.esp + 0x18u;  // 00740A06 add esp, 0x18
    c.ecx = c.esp + 0x4u;  // 00740A09 lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 00740A0D mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x00740A16);  // 00740A11 call 0x0011D640
    Push(c, 0x81E6ECu);  // 00740A16 push 0x81E6EC
    c.ecx = c.esp + 0x8u;  // 00740A1B lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00740A24);  // 00740A1F call 0x0011EB50
    Push(c, 0x0u);  // 00740A24 push 0x00
    Push(c, 0x0u);  // 00740A26 push 0x00
    Push(c, 0x0u);  // 00740A28 push 0x00
    c.ecx = c.esp + 0x10u;  // 00740A2A lea ecx, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 00740A2E push 0xD786B4C
    Push(c, c.ecx);  // 00740A33 push ecx
    W32(c.esp + 0x28u, 0x2u);  // 00740A34 mov dword ptr [esp+0x28], 0x02
    CallAt(c, R32(0x9221C4u), 0x00740A42);  // 00740A3C call [0x009221C4]
    Push(c, c.eax);  // 00740A42 push eax
    CallAt(c, R32(0x922540u), 0x00740A49);  // 00740A43 call [0x00922540]
    c.esp = c.esp + 0x18u;  // 00740A49 add esp, 0x18
    c.ecx = c.esp + 0x4u;  // 00740A4C lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 00740A50 mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x00740A59);  // 00740A54 call 0x0011D640
    Push(c, 0x81E6D8u);  // 00740A59 push 0x81E6D8
    c.ecx = c.esp + 0x8u;  // 00740A5E lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00740A67);  // 00740A62 call 0x0011EB50
    Push(c, 0x0u);  // 00740A67 push 0x00
    Push(c, 0x0u);  // 00740A69 push 0x00
    Push(c, 0x0u);  // 00740A6B push 0x00
    c.edx = c.esp + 0x10u;  // 00740A6D lea edx, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 00740A71 push 0xD786B4C
    Push(c, c.edx);  // 00740A76 push edx
    W32(c.esp + 0x28u, 0x3u);  // 00740A77 mov dword ptr [esp+0x28], 0x03
    CallAt(c, R32(0x9221C4u), 0x00740A85);  // 00740A7F call [0x009221C4]
    Push(c, c.eax);  // 00740A85 push eax
    CallAt(c, R32(0x922540u), 0x00740A8C);  // 00740A86 call [0x00922540]
    c.esp = c.esp + 0x18u;  // 00740A8C add esp, 0x18
    c.ecx = c.esp + 0x4u;  // 00740A8F lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 00740A93 mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x00740A9C);  // 00740A97 call 0x0011D640
    Push(c, 0x81E6C8u);  // 00740A9C push 0x81E6C8
    c.ecx = c.esp + 0x8u;  // 00740AA1 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00740AAA);  // 00740AA5 call 0x0011EB50
    Push(c, 0x0u);  // 00740AAA push 0x00
    Push(c, 0x0u);  // 00740AAC push 0x00
    Push(c, 0x0u);  // 00740AAE push 0x00
    c.eax = c.esp + 0x10u;  // 00740AB0 lea eax, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 00740AB4 push 0xD786B4C
    Push(c, c.eax);  // 00740AB9 push eax
    W32(c.esp + 0x28u, 0x4u);  // 00740ABA mov dword ptr [esp+0x28], 0x04
    CallAt(c, R32(0x9221C4u), 0x00740AC8);  // 00740AC2 call [0x009221C4]
    Push(c, c.eax);  // 00740AC8 push eax
    CallAt(c, R32(0x922540u), 0x00740ACF);  // 00740AC9 call [0x00922540]
    c.esp = c.esp + 0x18u;  // 00740ACF add esp, 0x18
    c.ecx = c.esp + 0x4u;  // 00740AD2 lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 00740AD6 mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x00740ADF);  // 00740ADA call 0x0011D640
    Push(c, 0x81E6B4u);  // 00740ADF push 0x81E6B4
    c.ecx = c.esp + 0x8u;  // 00740AE4 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00740AED);  // 00740AE8 call 0x0011EB50
    Push(c, 0x0u);  // 00740AED push 0x00
    Push(c, 0x0u);  // 00740AEF push 0x00
    Push(c, 0x0u);  // 00740AF1 push 0x00
    c.ecx = c.esp + 0x10u;  // 00740AF3 lea ecx, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 00740AF7 push 0xD786B4C
    Push(c, c.ecx);  // 00740AFC push ecx
    W32(c.esp + 0x28u, 0x5u);  // 00740AFD mov dword ptr [esp+0x28], 0x05
    CallAt(c, R32(0x9221C4u), 0x00740B0B);  // 00740B05 call [0x009221C4]
    Push(c, c.eax);  // 00740B0B push eax
    CallAt(c, R32(0x922540u), 0x00740B12);  // 00740B0C call [0x00922540]
    c.esp = c.esp + 0x18u;  // 00740B12 add esp, 0x18
    c.ecx = c.esp + 0x4u;  // 00740B15 lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 00740B19 mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x00740B22);  // 00740B1D call 0x0011D640
    Push(c, 0x81E6ACu);  // 00740B22 push 0x81E6AC
    c.ecx = c.esp + 0x8u;  // 00740B27 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00740B30);  // 00740B2B call 0x0011EB50
    Push(c, 0x0u);  // 00740B30 push 0x00
    Push(c, 0x0u);  // 00740B32 push 0x00
    Push(c, 0x0u);  // 00740B34 push 0x00
    c.edx = c.esp + 0x10u;  // 00740B36 lea edx, [esp+0x10]
    Push(c, 0xEE2890D4u);  // 00740B3A push 0xEE2890D4
    Push(c, c.edx);  // 00740B3F push edx
    W32(c.esp + 0x28u, 0x6u);  // 00740B40 mov dword ptr [esp+0x28], 0x06
    CallAt(c, R32(0x9221C4u), 0x00740B4E);  // 00740B48 call [0x009221C4]
    Push(c, c.eax);  // 00740B4E push eax
    CallAt(c, R32(0x922540u), 0x00740B55);  // 00740B4F call [0x00922540]
    c.esp = c.esp + 0x18u;  // 00740B55 add esp, 0x18
    c.ecx = c.esp + 0x4u;  // 00740B58 lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 00740B5C mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x00740B65);  // 00740B60 call 0x0011D640
    Push(c, 0x81E6A4u);  // 00740B65 push 0x81E6A4
    c.ecx = c.esp + 0xCu;  // 00740B6A lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00740B73);  // 00740B6E call 0x0011EB50
    Push(c, 0x0u);  // 00740B73 push 0x00
    Push(c, 0x0u);  // 00740B75 push 0x00
    Push(c, 0x0u);  // 00740B77 push 0x00
    c.eax = c.esp + 0x14u;  // 00740B79 lea eax, [esp+0x14]
    Push(c, 0xEE2890D4u);  // 00740B7D push 0xEE2890D4
    Push(c, c.eax);  // 00740B82 push eax
    W32(c.esp + 0x28u, 0x7u);  // 00740B83 mov dword ptr [esp+0x28], 0x07
    CallAt(c, R32(0x9221C4u), 0x00740B91);  // 00740B8B call [0x009221C4]
    Push(c, c.eax);  // 00740B91 push eax
    CallAt(c, R32(0x922540u), 0x00740B98);  // 00740B92 call [0x00922540]
    c.esp = c.esp + 0x18u;  // 00740B98 add esp, 0x18
    c.ecx = c.esp + 0x8u;  // 00740B9B lea ecx, [esp+0x08]
    W32(c.esp + 0x14u, c.esi);  // 00740B9F mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x00740BA8);  // 00740BA3 call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 00740BA8 mov ecx, [esp+0x0C]
    c.esi = Pop(c);  // 00740BAC pop esi
    W32(c.fs_base, c.ecx);  // 00740BAD mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 00740BB4 add esp, 0x14
    return Ret(c);  // 00740BB7 ret
}

// BroLvl_eiledorf_BoatDronePositions_WaitLoop_7423F0 (007423F0): the texts eilendorf_drones, tag_middleposition, tag_rearposition, tag_player; calls ScriptString_FromText, ScriptString_Release, ScriptString_Equals, Scr_Wait, Scr_WaitTillArgs; the script interface's 0x9225F0, 0x92261C, 0x922B24, 0x922620, 0x922BA4, 0x9224F8, 0x922238, 0x9225E4; a loop; an SEH frame
void BroLvl_eiledorf_BoatDronePositions_WaitLoop_7423F0(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 007423F0 push 0xFFFFFFFF
    Push(c, 0x365B8Eu);  // 007423F2 push 0x365B8E
    c.eax = R32(c.fs_base);  // 007423F7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 007423FD push eax
    W32(c.fs_base, c.esp);  // 007423FE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 00742405 sub esp, 0x10
    Push(c, c.ebx);  // 00742408 push ebx
    Push(c, c.ebp);  // 00742409 push ebp
    Push(c, c.esi);  // 0074240A push esi
    Push(c, c.edi);  // 0074240B push edi
    Push(c, 0x81DDE8u);  // 0074240C push 0x81DDE8
    c.ecx = c.esp + 0x14u;  // 00742411 lea ecx, [esp+0x14]
    W32(c.esp + 0x2Cu, 0x0u);  // 00742415 mov dword ptr [esp+0x2C], 0x00
    CallAt(c, 0x0011EB50, 0x00742422);  // 0074241D call 0x0011EB50
    c.esi = R32(c.esp + 0x30u);  // 00742422 mov esi, [esp+0x30]
    c.eax = c.esp + 0x10u;  // 00742426 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0074242A push eax
    Push(c, c.esi);  // 0074242B push esi
    W8(c.esp + 0x30u, uint8_t(0x1u));  // 0074242C mov byte ptr [esp+0x30], 0x01
    CallAt(c, R32(0x9225F0u), 0x00742437);  // 00742431 call [0x009225F0]
    c.esp = c.esp + 0x8u;  // 00742437 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 0074243A lea ecx, [esp+0x10]
    W8(c.esp + 0x28u, uint8_t(0x0u));  // 0074243E mov byte ptr [esp+0x28], 0x00
    CallAt(c, 0x0011D640, 0x00742448);  // 00742443 call 0x0011D640
    LoadSS(c, 0, R32(0x922EB8u));  // 00742448 movss xmm0, dword ptr [0x00922EB8]
    c.edi = R32(c.esp + 0x34u);  // 00742450 mov edi, [esp+0x34]
    c.ecx = c.esp + 0x38u;  // 00742454 lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 00742458 push ecx
    c.edx = c.esp + 0x18u;  // 00742459 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0074245D push edx
    Push(c, c.edi);  // 0074245E push edi
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0074245F movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00742465 movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0074246B movss [esp+0x28], xmm0
    CallAt(c, R32(0x92261Cu), 0x00742477);  // 00742471 call [0x0092261C]
    c.ecx = R32(c.esp + 0x20u);  // 00742477 mov ecx, [esp+0x20]
    c.edx = R32(c.esp + 0x24u);  // 0074247B mov edx, [esp+0x24]
    c.eax = c.esp;  // 0074247F mov eax, esp
    W32(c.eax, c.ecx);  // 00742481 mov [eax], ecx
    c.ecx = R32(c.esp + 0x28u);  // 00742483 mov ecx, [esp+0x28]
    W32(c.eax + 0x4u, c.edx);  // 00742487 mov [eax+0x04], edx
    Push(c, c.esi);  // 0074248A push esi
    W32(c.eax + 0x8u, c.ecx);  // 0074248B mov [eax+0x08], ecx
    CallAt(c, R32(0x922B24u), 0x00742494);  // 0074248E call [0x00922B24]
    LoadSS(c, 0, R32(0x922EB8u));  // 00742494 movss xmm0, dword ptr [0x00922EB8]
    c.edx = c.esp + 0x48u;  // 0074249C lea edx, [esp+0x48]
    Push(c, c.edx);  // 007424A0 push edx
    c.eax = c.esp + 0x28u;  // 007424A1 lea eax, [esp+0x28]
    Push(c, c.eax);  // 007424A5 push eax
    Push(c, c.edi);  // 007424A6 push edi
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 007424A7 movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 007424AD movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 007424B3 movss [esp+0x38], xmm0
    CallAt(c, R32(0x922620u), 0x007424BF);  // 007424B9 call [0x00922620]
    c.edx = R32(c.esp + 0x30u);  // 007424BF mov edx, [esp+0x30]
    c.eax = R32(c.esp + 0x34u);  // 007424C3 mov eax, [esp+0x34]
    c.esp = c.esp + 0x10u;  // 007424C7 add esp, 0x10
    c.ecx = c.esp;  // 007424CA mov ecx, esp
    W32(c.ecx, c.edx);  // 007424CC mov [ecx], edx
    c.edx = R32(c.esp + 0x28u);  // 007424CE mov edx, [esp+0x28]
    W32(c.ecx + 0x4u, c.eax);  // 007424D2 mov [ecx+0x04], eax
    Push(c, c.esi);  // 007424D5 push esi
    W32(c.ecx + 0x8u, c.edx);  // 007424D6 mov [ecx+0x08], edx
    CallAt(c, R32(0x922BA4u), 0x007424DF);  // 007424D9 call [0x00922BA4]
    c.eax = c.esp + 0x48u;  // 007424DF lea eax, [esp+0x48]
    Push(c, c.eax);  // 007424E3 push eax
    Push(c, c.edi);  // 007424E4 push edi
    Push(c, c.esi);  // 007424E5 push esi
    CallAt(c, R32(0x9224F8u), 0x007424EC);  // 007424E6 call [0x009224F8]
    c.ecx = c.esp + 0x54u;  // 007424EC lea ecx, [esp+0x54]
    Push(c, 0x81EA5Cu);  // 007424F0 push 0x81EA5C
    Push(c, c.ecx);  // 007424F5 push ecx
    CallAt(c, 0x0011D7C0, 0x007424FB);  // 007424F6 call 0x0011D7C0
    c.esp = c.esp + 0x24u;  // 007424FB add esp, 0x24
    if ((c.eax & 0xFF) != 0) {  // 00742500 jz 0x0074251A
        SetLow8(c.eax, uint32_t(R8(c.esp + 0x3Cu)));  // 00742502 mov al, byte ptr [esp+0x3C]
        if ((c.eax & 0xFF) == 0) {  // 00742508 jnz 0x00742512
            c.ebx = R32(0x8CC35Cu);  // 0074250A mov ebx, [0x008CC35C]
            goto loc_0074257E;  // 00742510 jmp 0x0074257E
        }
        c.ebx = R32(0x8CC368u);  // 00742512 mov ebx, [0x008CC368]
        goto loc_0074257E;  // 00742518 jmp 0x0074257E
    }
    c.edx = c.esp + 0x38u;  // 0074251A lea edx, [esp+0x38]
    Push(c, 0x81EA48u);  // 0074251E push 0x81EA48
    Push(c, c.edx);  // 00742523 push edx
    CallAt(c, 0x0011D7C0, 0x00742529);  // 00742524 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 00742529 add esp, 0x08
    if ((c.eax & 0xFF) != 0) goto loc_0074256A;  // 0074252E jnz 0x0074256A
    c.eax = c.esp + 0x38u;  // 00742530 lea eax, [esp+0x38]
    Push(c, 0x838A54u);  // 00742534 push 0x838A54
    Push(c, c.eax);  // 00742539 push eax
    CallAt(c, 0x0011D7C0, 0x0074253F);  // 0074253A call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0074253F add esp, 0x08
    if ((c.eax & 0xFF) != 0) goto loc_0074256A;  // 00742544 jnz 0x0074256A
    c.ecx = c.esp + 0x38u;  // 00742546 lea ecx, [esp+0x38]
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 0074254A mov dword ptr [esp+0x28], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00742557);  // 00742552 call 0x0011D640
    c.ecx = R32(c.esp + 0x20u);  // 00742557 mov ecx, [esp+0x20]
    c.edi = Pop(c);  // 0074255B pop edi
    c.esi = Pop(c);  // 0074255C pop esi
    c.ebp = Pop(c);  // 0074255D pop ebp
    W32(c.fs_base, c.ecx);  // 0074255E mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00742565 pop ebx
    c.esp = c.esp + 0x1Cu;  // 00742566 add esp, 0x1C
    return Ret(c);  // 00742569 ret
loc_0074256A:
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x3Cu)));  // 0074256A mov al, byte ptr [esp+0x3C]
    ua = (c.eax & 0xFF);
    c.ebx = R32(0x8CC374u);  // 00742570 mov ebx, [0x008CC374]
    if (ua == 0) goto loc_0074257E;  // 00742576 jz 0x0074257E
    c.ebx = R32(0x8CC380u);  // 00742578 mov ebx, [0x008CC380]
loc_0074257E:
    Push(c, 0x3F800000u);  // 0074257E push 0x3F800000
    Push(c, 0x0u);  // 00742583 push 0x00
    CallAt(c, R32(0x922238u), 0x0074258B);  // 00742585 call [0x00922238]
    FstpF(c, c.esp + 0x4u);  // 0074258B fstp [esp+0x04]
    c.esp = c.esp + 0x4u;  // 0074258F add esp, 0x04
    CallAt(c, 0x0011E4F0, 0x00742597);  // 00742592 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00742597 add esp, 0x04
    c.edi = 0x199A4u;  // 0074259A mov edi, 0x199A4
    c.ebp = 0x4FCDC42Eu;  // 0074259F mov ebp, 0x4FCDC42E
    goto loc_007425B0;  // 007425A4 jmp 0x007425B0
loc_007425B0:
    c.ecx = R32(0x8CC38Cu);  // 007425B0 mov ecx, [0x008CC38C]
    Push(c, 0x1u);  // 007425B6 push 0x01
    Push(c, 0x3F800000u);  // 007425B8 push 0x3F800000
    Push(c, 0x3E4CCCCDu);  // 007425BD push 0x3E4CCCCD
    Push(c, 0x3F800000u);  // 007425C2 push 0x3F800000
    Push(c, c.ecx);  // 007425C7 push ecx
    Push(c, c.ebx);  // 007425C8 push ebx
    Push(c, 0x4FCDC42Eu);  // 007425C9 push 0x4FCDC42E
    Push(c, c.esi);  // 007425CE push esi
    CallAt(c, R32(0x9225E4u), 0x007425D5);  // 007425CF call [0x009225E4]
    c.esp = c.esp + 0x1Cu;  // 007425D5 add esp, 0x1C
    c.eax = c.esp;  // 007425D8 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 007425DA mov [esp+0x14], esp
    Push(c, c.ecx);  // 007425DE push ecx
    W32(c.eax, 0x0u);  // 007425DF mov dword ptr [eax], 0x00
    c.eax = c.esp;  // 007425E5 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 007425E7 mov [esp+0x18], esp
    Push(c, c.edi);  // 007425EB push edi
    Push(c, c.ebp);  // 007425EC push ebp
    Push(c, c.ecx);  // 007425ED push ecx
    W32(c.eax, 0x0u);  // 007425EE mov dword ptr [eax], 0x00
    c.eax = c.esp;  // 007425F4 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 007425F6 mov [esp+0x24], esp
    W32(c.eax, c.esi);  // 007425FA mov [eax], esi
    CallAt(c, 0x0011E650, 0x00742601);  // 007425FC call 0x0011E650
    c.esp = c.esp + 0x14u;  // 00742601 add esp, 0x14
    goto loc_007425B0;  // 00742604 jmp 0x007425B0
}

// BroLvl_eiledorf_Event4RallyArea_Wait_743610 (00743610): the texts targetname, kelly_event4_spot, smith_event4_spot, event4_rally_area; calls ScriptString_FromText, ScriptString_Release, Scr_Wait, Scr_WaitTill; the script interface's 0x922DF4, 0x9221CC, 0x922688, 0x9221C4, 0x922214, 0x922928, 0x92216C; an SEH frame
void BroLvl_eiledorf_Event4RallyArea_Wait_743610(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00743610 push 0xFFFFFFFF
    Push(c, 0x365CD4u);  // 00743612 push 0x365CD4
    c.eax = R32(c.fs_base);  // 00743617 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0074361D push eax
    W32(c.fs_base, c.esp);  // 0074361E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 00743625 sub esp, 0x0C
    c.eax = R32(0x922030u);  // 00743628 mov eax, [0x00922030]
    c.ecx = R32(c.eax + 0x848u);  // 0074362D mov ecx, [eax+0x848]
    Push(c, c.esi);  // 00743633 push esi
    Push(c, 0x42800000u);  // 00743634 push 0x42800000
    Push(c, c.ecx);  // 00743639 push ecx
    CallAt(c, R32(0x922DF4u), 0x00743640);  // 0074363A call [0x00922DF4]
    c.edx = R32(0x922030u);  // 00743640 mov edx, [0x00922030]
    c.eax = R32(c.edx + 0x908u);  // 00743646 mov eax, [edx+0x908]
    Push(c, 0x42800000u);  // 0074364C push 0x42800000
    Push(c, c.eax);  // 00743651 push eax
    CallAt(c, R32(0x922DF4u), 0x00743658);  // 00743652 call [0x00922DF4]
    c.esp = c.esp + 0x10u;  // 00743658 add esp, 0x10
    Push(c, 0x82DDA8u);  // 0074365B push 0x82DDA8
    c.ecx = c.esp + 0x10u;  // 00743660 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00743669);  // 00743664 call 0x0011EB50
    Push(c, 0x81EAE0u);  // 00743669 push 0x81EAE0
    c.ecx = c.esp + 0xCu;  // 0074366E lea ecx, [esp+0x0C]
    W32(c.esp + 0x1Cu, 0x0u);  // 00743672 mov dword ptr [esp+0x1C], 0x00
    CallAt(c, 0x0011EB50, 0x0074367F);  // 0074367A call 0x0011EB50
    Push(c, 0x0u);  // 0074367F push 0x00
    Push(c, 0x0u);  // 00743681 push 0x00
    c.ecx = c.esp + 0x14u;  // 00743683 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00743687 push ecx
    c.edx = c.esp + 0x14u;  // 00743688 lea edx, [esp+0x14]
    Push(c, c.edx);  // 0074368C push edx
    W8(c.esp + 0x28u, uint8_t(0x1u));  // 0074368D mov byte ptr [esp+0x28], 0x01
    CallAt(c, R32(0x9221CCu), 0x00743698);  // 00743692 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 00743698 add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x4u, c.eax);  // 0074369E mov [esp+0x04], eax
    if (ua == ub) {  // 007436A2 jnz 0x007436AC
        W32(c.esp + 0x4u, 0x0u);  // 007436A4 mov dword ptr [esp+0x04], 0x00
    }
    c.eax = R32(0x922030u);  // 007436AC mov eax, [0x00922030]
    c.eax = R32(c.eax + 0x848u);  // 007436B1 mov eax, [eax+0x848]
    c.ecx = c.esp + 0x4u;  // 007436B7 lea ecx, [esp+0x04]
    Push(c, c.ecx);  // 007436BB push ecx
    Push(c, c.eax);  // 007436BC push eax
    CallAt(c, R32(0x922688u), 0x007436C3);  // 007436BD call [0x00922688]
    c.esp = c.esp + 0x8u;  // 007436C3 add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 007436C6 lea ecx, [esp+0x08]
    W8(c.esp + 0x18u, uint8_t(0x0u));  // 007436CA mov byte ptr [esp+0x18], 0x00
    CallAt(c, 0x0011D640, 0x007436D4);  // 007436CF call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 007436D4 lea ecx, [esp+0x0C]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 007436D8 mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x007436E5);  // 007436E0 call 0x0011D640
    Push(c, 0x3FC00000u);  // 007436E5 push 0x3FC00000
    CallAt(c, 0x0011E4F0, 0x007436EF);  // 007436EA call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 007436EF add esp, 0x04
    Push(c, 0x82DDA8u);  // 007436F2 push 0x82DDA8
    c.ecx = c.esp + 0x8u;  // 007436F7 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00743700);  // 007436FB call 0x0011EB50
    Push(c, 0x81EACCu);  // 00743700 push 0x81EACC
    c.ecx = c.esp + 0xCu;  // 00743705 lea ecx, [esp+0x0C]
    W32(c.esp + 0x1Cu, 0x2u);  // 00743709 mov dword ptr [esp+0x1C], 0x02
    CallAt(c, 0x0011EB50, 0x00743716);  // 00743711 call 0x0011EB50
    Push(c, 0x0u);  // 00743716 push 0x00
    Push(c, 0x0u);  // 00743718 push 0x00
    c.edx = c.esp + 0xCu;  // 0074371A lea edx, [esp+0x0C]
    Push(c, c.edx);  // 0074371E push edx
    c.eax = c.esp + 0x14u;  // 0074371F lea eax, [esp+0x14]
    Push(c, c.eax);  // 00743723 push eax
    W8(c.esp + 0x28u, uint8_t(0x3u));  // 00743724 mov byte ptr [esp+0x28], 0x03
    CallAt(c, R32(0x9221CCu), 0x0074372F);  // 00743729 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0074372F add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0xCu, c.eax);  // 00743735 mov [esp+0x0C], eax
    if (ua == ub) {  // 00743739 jnz 0x00743743
        W32(c.esp + 0xCu, 0x0u);  // 0074373B mov dword ptr [esp+0x0C], 0x00
    }
    c.ecx = R32(0x922030u);  // 00743743 mov ecx, [0x00922030]
    c.eax = R32(c.ecx + 0x908u);  // 00743749 mov eax, [ecx+0x908]
    c.edx = c.esp + 0xCu;  // 0074374F lea edx, [esp+0x0C]
    Push(c, c.edx);  // 00743753 push edx
    Push(c, c.eax);  // 00743754 push eax
    CallAt(c, R32(0x922688u), 0x0074375B);  // 00743755 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 0074375B add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 0074375E lea ecx, [esp+0x08]
    W8(c.esp + 0x18u, uint8_t(0x2u));  // 00743762 mov byte ptr [esp+0x18], 0x02
    CallAt(c, 0x0011D640, 0x0074376C);  // 00743767 call 0x0011D640
    c.ecx = c.esp + 0x4u;  // 0074376C lea ecx, [esp+0x04]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 00743770 mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0074377D);  // 00743778 call 0x0011D640
    c.eax = 0x32304Cu;  // 0074377D mov eax, 0x32304C
    Push(c, c.eax);  // 00743782 push eax
    Push(c, c.ecx);  // 00743783 push ecx
    c.ecx = R32(0x922030u);  // 00743784 mov ecx, [0x00922030]
    c.edx = R32(c.ecx + 0x848u);  // 0074378A mov edx, [ecx+0x848]
    c.eax = c.esp;  // 00743790 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 00743792 mov [esp+0x14], esp
    W32(c.eax, c.edx);  // 00743796 mov [eax], edx
    CallAt(c, 0x0011E570, 0x0074379D);  // 00743798 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0074379D add esp, 0x08
    Push(c, 0x81E61Cu);  // 007437A0 push 0x81E61C
    c.ecx = c.esp + 0x10u;  // 007437A5 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x007437AE);  // 007437A9 call 0x0011EB50
    Push(c, 0x1u);  // 007437AE push 0x01
    Push(c, 0x0u);  // 007437B0 push 0x00
    Push(c, 0x0u);  // 007437B2 push 0x00
    c.eax = c.esp + 0x18u;  // 007437B4 lea eax, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 007437B8 push 0xD786B4C
    Push(c, c.eax);  // 007437BD push eax
    W32(c.esp + 0x2Cu, 0x4u);  // 007437BE mov dword ptr [esp+0x2C], 0x04
    CallAt(c, R32(0x9221C4u), 0x007437CC);  // 007437C6 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 007437CC add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 007437CF lea ecx, [esp+0x0C]
    c.esi = c.eax;  // 007437D3 mov esi, eax
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 007437D5 mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x007437E2);  // 007437DD call 0x0011D640
    Push(c, c.esi);  // 007437E2 push esi
    CallAt(c, R32(0x922214u), 0x007437E9);  // 007437E3 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 007437E9 add esp, 0x04
    if (c.eax != 0) {  // 007437EE jz 0x00743807
        c.eax = 0xE2A210CFu;  // 007437F0 mov eax, 0xE2A210CF
        Push(c, c.eax);  // 007437F5 push eax
        Push(c, c.ecx);  // 007437F6 push ecx
        c.eax = c.esp;  // 007437F7 mov eax, esp
        W32(c.esp + 0x14u, c.esp);  // 007437F9 mov [esp+0x14], esp
        W32(c.eax, c.esi);  // 007437FD mov [eax], esi
        CallAt(c, 0x0011E570, 0x00743804);  // 007437FF call 0x0011E570
        c.esp = c.esp + 0x8u;  // 00743804 add esp, 0x08
    }
    c.eax = R32(0x922030u);  // 00743807 mov eax, [0x00922030]
    if (c.eax != 0) {  // 0074380E jz 0x00743815
        c.eax = c.eax + 0x4u;  // 00743810 add eax, 0x04
        goto loc_00743817;  // 00743813 jmp 0x00743817
    }
    c.eax = 0u;  // 00743815 xor eax, eax
loc_00743817:
    c.esi = R32(c.eax);  // 00743817 mov esi, [eax]
    Push(c, 0xCu);  // 00743819 push 0x0C
    CallAt(c, R32(0x922928u), 0x00743821);  // 0074381B call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00743821 add esp, 0x04
    if (c.eax != 0) {  // 00743826 jz 0x0074383A
        W32(c.eax, 0x7F5BA0u);  // 00743828 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x73E800u);  // 0074382E mov dword ptr [eax+0x04], 0x73E800
        W32(c.eax + 0x8u, c.esi);  // 00743835 mov [eax+0x08], esi
        goto loc_0074383C;  // 00743838 jmp 0x0074383C
    }
    c.eax = 0u;  // 0074383A xor eax, eax
loc_0074383C:
    Push(c, 0x0u);  // 0074383C push 0x00
    Push(c, c.eax);  // 0074383E push eax
    Push(c, c.esi);  // 0074383F push esi
    Push(c, 0x0u);  // 00743840 push 0x00
    Push(c, 0x0u);  // 00743842 push 0x00
    Push(c, 0x0u);  // 00743844 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0074384C);  // 00743846 call [0x0092216C]
    c.eax = R32(0x922030u);  // 0074384C mov eax, [0x00922030]
    c.esp = c.esp + 0x18u;  // 00743851 add esp, 0x18
    if (c.eax != 0) {  // 00743856 jz 0x0074385D
        c.eax = c.eax + 0x4u;  // 00743858 add eax, 0x04
        goto loc_0074385F;  // 0074385B jmp 0x0074385F
    }
    c.eax = 0u;  // 0074385D xor eax, eax
loc_0074385F:
    c.esi = R32(c.eax);  // 0074385F mov esi, [eax]
    Push(c, 0xCu);  // 00743861 push 0x0C
    CallAt(c, R32(0x922928u), 0x00743869);  // 00743863 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00743869 add esp, 0x04
    if (c.eax != 0) {  // 0074386E jz 0x00743882
        W32(c.eax, 0x7F5BA0u);  // 00743870 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x73EAD0u);  // 00743876 mov dword ptr [eax+0x04], 0x73EAD0
        W32(c.eax + 0x8u, c.esi);  // 0074387D mov [eax+0x08], esi
        goto loc_00743884;  // 00743880 jmp 0x00743884
    }
    c.eax = 0u;  // 00743882 xor eax, eax
loc_00743884:
    Push(c, 0x0u);  // 00743884 push 0x00
    Push(c, c.eax);  // 00743886 push eax
    Push(c, c.esi);  // 00743887 push esi
    Push(c, 0x0u);  // 00743888 push 0x00
    Push(c, 0x0u);  // 0074388A push 0x00
    Push(c, 0x0u);  // 0074388C push 0x00
    CallAt(c, R32(0x92216Cu), 0x00743894);  // 0074388E call [0x0092216C]
    c.ecx = R32(c.esp + 0x28u);  // 00743894 mov ecx, [esp+0x28]
    c.esp = c.esp + 0x18u;  // 00743898 add esp, 0x18
    W32(c.fs_base, c.ecx);  // 0074389B mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 007438A2 pop esi
    c.esp = c.esp + 0x18u;  // 007438A3 add esp, 0x18
    return Ret(c);  // 007438A6 ret
}

// BroLvl_eiledorf__sherman_proximity_trigger_RunOn_7460E0 (007460E0): the texts eilendorf::sherman_proximity_trigger, bridge_sherman2, mortar_walk5; calls Scr_HashName, ScriptString_FromText, ScriptString_Release, Mission_Call15C390Then16FA40, FUN_007450e0; the script interface's 0x9221C0, 0x9221C4, 0x922B20, 0x922B90, 0x922558; an SEH frame
void BroLvl_eiledorf__sherman_proximity_trigger_RunOn_7460E0(X86Context& c) {
    c.eax = R32(c.fs_base);  // 007460E0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 007460E6 push 0xFFFFFFFF
    Push(c, 0x366022u);  // 007460E8 push 0x366022
    Push(c, c.eax);  // 007460ED push eax
    c.eax = R32(0x922030u);  // 007460EE mov eax, [0x00922030]
    W32(c.fs_base, c.esp);  // 007460F3 mov fs:[0x00000000], esp
    c.ecx = R32(c.eax + 0x9B4u);  // 007460FA mov ecx, [eax+0x9B4]
    c.esp = c.esp - 0x30u;  // 00746100 sub esp, 0x30
    Push(c, c.esi);  // 00746103 push esi
    Push(c, c.edi);  // 00746104 push edi
    c.edi = 0x1u;  // 00746105 mov edi, 0x01
    if (c.ecx != c.edi) goto loc_007462E3;  // 0074610C jnz 0x007462E3
    c.ecx = c.esp + 0x10u;  // 00746112 lea ecx, [esp+0x10]
    Push(c, 0x81EC60u);  // 00746116 push 0x81EC60
    Push(c, c.ecx);  // 0074611B push ecx
    CallAt(c, 0x0011D890, 0x00746121);  // 0074611C call 0x0011D890
    c.eax = R32(c.eax);  // 00746121 mov eax, [eax]
    c.edx = R32(c.esp + 0x50u);  // 00746123 mov edx, [esp+0x50]
    Push(c, c.eax);  // 00746127 push eax
    Push(c, 0xE2A210CFu);  // 00746128 push 0xE2A210CF
    Push(c, c.edx);  // 0074612D push edx
    CallAt(c, R32(0x9221C0u), 0x00746134);  // 0074612E call [0x009221C0]
    c.eax = R32(0x922030u);  // 00746134 mov eax, [0x00922030]
    c.esp = c.esp + 0x14u;  // 00746139 add esp, 0x14
    Push(c, 0x81E934u);  // 0074613C push 0x81E934
    c.ecx = c.esp + 0xCu;  // 00746141 lea ecx, [esp+0x0C]
    W32(c.eax + 0x9B4u, 0x2u);  // 00746145 mov dword ptr [eax+0x9B4], 0x02
    CallAt(c, 0x0011EB50, 0x00746154);  // 0074614F call 0x0011EB50
    Push(c, 0x0u);  // 00746154 push 0x00
    Push(c, 0x0u);  // 00746156 push 0x00
    Push(c, 0x0u);  // 00746158 push 0x00
    c.ecx = c.esp + 0x14u;  // 0074615A lea ecx, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 0074615E push 0xD786B4C
    Push(c, c.ecx);  // 00746163 push ecx
    W32(c.esp + 0x54u, 0x0u);  // 00746164 mov dword ptr [esp+0x54], 0x00
    CallAt(c, R32(0x9221C4u), 0x00746172);  // 0074616C call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00746172 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 00746175 lea ecx, [esp+0x08]
    c.esi = c.eax;  // 00746179 mov esi, eax
    W32(c.esp + 0x40u, 0xFFFFFFFFu);  // 0074617B mov dword ptr [esp+0x40], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00746188);  // 00746183 call 0x0011D640
    Push(c, 0x81EC50u);  // 00746188 push 0x81EC50
    c.ecx = c.esp + 0xCu;  // 0074618D lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00746196);  // 00746191 call 0x0011EB50
    Push(c, 0x0u);  // 00746196 push 0x00
    Push(c, 0x0u);  // 00746198 push 0x00
    Push(c, 0x0u);  // 0074619A push 0x00
    c.edx = c.esp + 0x14u;  // 0074619C lea edx, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 007461A0 push 0xD786B4C
    Push(c, c.edx);  // 007461A5 push edx
    W32(c.esp + 0x54u, c.edi);  // 007461A6 mov [esp+0x54], edi
    CallAt(c, R32(0x9221C4u), 0x007461B0);  // 007461AA call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 007461B0 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 007461B3 lea ecx, [esp+0x08]
    c.edi = c.eax;  // 007461B7 mov edi, eax
    W32(c.esp + 0x40u, 0xFFFFFFFFu);  // 007461B9 mov dword ptr [esp+0x40], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x007461C6);  // 007461C1 call 0x0011D640
    LoadSS(c, 0, R32(0x922EACu));  // 007461C6 movss xmm0, dword ptr [0x00922EAC]
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 007461CE movss [esp+0x08], xmm0
    c.eax = 0x3A09EBu;  // 007461D4 mov eax, 0x3A09EB
    Push(c, c.eax);  // 007461D9 push eax
    c.eax = R32(c.esp + 0xCu);  // 007461DA mov eax, [esp+0x0C]
    Push(c, c.eax);  // 007461DE push eax
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 007461DF movss [esp+0x14], xmm0
    c.ecx = R32(c.esp + 0x14u);  // 007461E5 mov ecx, [esp+0x14]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 007461E9 movss [esp+0x18], xmm0
    c.edx = R32(c.esp + 0x18u);  // 007461EF mov edx, [esp+0x18]
    c.xmm[0] = X86Xmm{};  // 007461F3 xorps xmm0, xmm0
    Push(c, c.ecx);  // 007461F6 push ecx
    Push(c, c.edx);  // 007461F7 push edx
    Push(c, c.ecx);  // 007461F8 push ecx
    c.eax = c.esp;  // 007461F9 mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 007461FB movss [eax], xmm0
    LoadSS(c, 0, R32(0x83EB5Cu));  // 007461FF movss xmm0, dword ptr [0x0083EB5C]
    W32(c.esp + 0x24u, c.esp);  // 00746207 mov [esp+0x24], esp
    Push(c, c.ecx);  // 0074620B push ecx
    c.eax = c.esp;  // 0074620C mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 0074620E movss [eax], xmm0
    LoadSS(c, 0, R32(0x83EB90u));  // 00746212 movss xmm0, dword ptr [0x0083EB90]
    W32(c.esp + 0x28u, c.esp);  // 0074621A mov [esp+0x28], esp
    Push(c, c.ecx);  // 0074621E push ecx
    c.eax = c.esp;  // 0074621F mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 00746221 mov [esp+0x2C], esp
    Push(c, c.ecx);  // 00746225 push ecx
    W32(c.eax, c.xmm[0].u[0]);  // 00746226 movss [eax], xmm0
    c.eax = c.esp;  // 0074622A mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 0074622C mov [esp+0x30], esp
    W32(c.eax, c.edi);  // 00746230 mov [eax], edi
    CallAt(c, 0x001705A0, 0x00746237);  // 00746232 call 0x001705A0
    Push(c, c.esi);  // 00746237 push esi
    c.eax = c.esp + 0x44u;  // 00746238 lea eax, [esp+0x44]
    Push(c, c.eax);  // 0074623C push eax
    CallAt(c, R32(0x922B20u), 0x00746243);  // 0074623D call [0x00922B20]
    c.ecx = R32(c.eax);  // 00746243 mov ecx, [eax]
    W32(c.esp + 0x3Cu, c.ecx);  // 00746245 mov [esp+0x3C], ecx
    c.edx = R32(c.eax + 0x4u);  // 00746249 mov edx, [eax+0x04]
    W32(c.esp + 0x40u, c.edx);  // 0074624C mov [esp+0x40], edx
    c.eax = R32(c.eax + 0x8u);  // 00746250 mov eax, [eax+0x08]
    Push(c, c.esi);  // 00746253 push esi
    W32(c.esp + 0x48u, c.eax);  // 00746254 mov [esp+0x48], eax
    CallAt(c, R32(0x922B90u), 0x0074625E);  // 00746258 call [0x00922B90]
    c.eax = c.eax + 0x32u;  // 0074625E add eax, 0x32
    W32(c.esp + 0x3Cu, c.eax);  // 00746261 mov [esp+0x3C], eax
    { uint32_t ea = (uint32_t)(c.esp + 0x3Cu); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 00746265 fild [esp+0x3C]
    c.ecx = c.esp + 0x40u;  // 00746269 lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 0074626D push ecx
    FstpF(c, c.esp + 0x40u);  // 0074626E fstp [esp+0x40]
    c.edx = R32(c.esp + 0x40u);  // 00746272 mov edx, [esp+0x40]
    Push(c, c.edx);  // 00746276 push edx
    Push(c, c.esi);  // 00746277 push esi
    CallAt(c, R32(0x922558u), 0x0074627E);  // 00746278 call [0x00922558]
    c.eax = R32(0x922030u);  // 0074627E mov eax, [0x00922030]
    c.esp = c.esp + 0x38u;  // 00746283 add esp, 0x38
    if (c.eax != 0) {  // 00746288 jz 0x0074628F
        c.edi = c.eax + 0x4u;  // 0074628A lea edi, [eax+0x04]
        goto loc_00746291;  // 0074628D jmp 0x00746291
    }
    c.edi = 0u;  // 0074628F xor edi, edi
loc_00746291:
    LoadSS(c, 0, R32(0x83EBF4u));  // 00746291 movss xmm0, dword ptr [0x0083EBF4]
    Push(c, c.ecx);  // 00746299 push ecx
    c.eax = c.esp;  // 0074629A mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0074629C mov [esp+0x14], esp
    Push(c, c.ecx);  // 007462A0 push ecx
    W32(c.eax, 0x3u);  // 007462A1 mov dword ptr [eax], 0x03
    c.eax = c.esp;  // 007462A7 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 007462A9 mov [esp+0x18], esp
    W32(c.eax, c.xmm[0].u[0]);  // 007462AD movss [eax], xmm0
    c.eax = c.esp + 0x34u;  // 007462B1 lea eax, [esp+0x34]
    Push(c, c.esi);  // 007462B5 push esi
    Push(c, c.eax);  // 007462B6 push eax
    CallAt(c, R32(0x922B20u), 0x007462BD);  // 007462B7 call [0x00922B20]
    c.edx = R32(c.eax);  // 007462BD mov edx, [eax]
    Push(c, c.ecx);  // 007462BF push ecx
    c.ecx = c.esp;  // 007462C0 mov ecx, esp
    W32(c.ecx, c.edx);  // 007462C2 mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 007462C4 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 007462C7 mov eax, [eax+0x08]
    W32(c.ecx + 0x4u, c.edx);  // 007462CA mov [ecx+0x04], edx
    Push(c, c.ecx);  // 007462CD push ecx
    W32(c.ecx + 0x8u, c.eax);  // 007462CE mov [ecx+0x08], eax
    c.ecx = R32(c.edi);  // 007462D1 mov ecx, [edi]
    c.eax = c.esp;  // 007462D3 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 007462D5 mov [esp+0x28], esp
    W32(c.eax, c.ecx);  // 007462D9 mov [eax], ecx
    CallAt(c, 0x007450E0, 0x007462E0);  // 007462DB call 0x007450E0
    c.esp = c.esp + 0x18u;  // 007462E0 add esp, 0x18
loc_007462E3:
    c.ecx = R32(c.esp + 0x38u);  // 007462E3 mov ecx, [esp+0x38]
    c.edi = Pop(c);  // 007462E7 pop edi
    W32(c.fs_base, c.ecx);  // 007462E8 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 007462EF pop esi
    c.esp = c.esp + 0x3Cu;  // 007462F0 add esp, 0x3C
    return Ret(c);  // 007462F3 ret
}

// BroLvl_eiledorf_FlakvierlingExplode_Wait_7478E0 (007478E0): the texts vehicle_explode, exp_dirt; calls ScriptString_FromText, ScriptString_Release, FUN_00747580, FUN_007450e0, Scr_Wait, BroLvl_eilendorf_FlakvierlingsLeftLine; the script interface's 0x9221DC, 0x922B20, 0x922444, 0x922B90, 0x922558; an SEH frame
void BroLvl_eiledorf_FlakvierlingExplode_Wait_7478E0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 007478E0 push 0xFFFFFFFF
    Push(c, 0x3661AEu);  // 007478E2 push 0x3661AE
    c.eax = R32(c.fs_base);  // 007478E7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 007478ED push eax
    W32(c.fs_base, c.esp);  // 007478EE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x34u;  // 007478F5 sub esp, 0x34
    Push(c, c.esi);  // 007478F8 push esi
    Push(c, c.edi);  // 007478F9 push edi
    Push(c, 0x7F4E40u);  // 007478FA push 0x7F4E40
    c.ecx = c.esp + 0xCu;  // 007478FF lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00747908);  // 00747903 call 0x0011EB50
    c.esi = R32(c.esp + 0x4Cu);  // 00747908 mov esi, [esp+0x4C]
    Push(c, 0x0u);  // 0074790C push 0x00
    Push(c, 0x0u);  // 0074790E push 0x00
    Push(c, 0x0u);  // 00747910 push 0x00
    c.eax = c.esp + 0x14u;  // 00747912 lea eax, [esp+0x14]
    Push(c, c.eax);  // 00747916 push eax
    Push(c, c.esi);  // 00747917 push esi
    W32(c.esp + 0x58u, 0x0u);  // 00747918 mov dword ptr [esp+0x58], 0x00
    CallAt(c, R32(0x9221DCu), 0x00747926);  // 00747920 call [0x009221DC]
    c.edi = c.edi | 0xFFFFFFFFu;  // 00747926 or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 00747929 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 0074792C lea ecx, [esp+0x08]
    W32(c.esp + 0x44u, c.edi);  // 00747930 mov [esp+0x44], edi
    CallAt(c, 0x0011D640, 0x00747939);  // 00747934 call 0x0011D640
    Push(c, 0x81CA70u);  // 00747939 push 0x81CA70
    c.ecx = c.esp + 0xCu;  // 0074793E lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00747947);  // 00747942 call 0x0011EB50
    Push(c, 0x0u);  // 00747947 push 0x00
    Push(c, 0x0u);  // 00747949 push 0x00
    Push(c, 0x0u);  // 0074794B push 0x00
    c.ecx = c.esp + 0x14u;  // 0074794D lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00747951 push ecx
    Push(c, c.esi);  // 00747952 push esi
    W32(c.esp + 0x58u, 0x1u);  // 00747953 mov dword ptr [esp+0x58], 0x01
    CallAt(c, R32(0x9221DCu), 0x00747961);  // 0074795B call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00747961 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 00747964 lea ecx, [esp+0x08]
    W32(c.esp + 0x44u, c.edi);  // 00747968 mov [esp+0x44], edi
    CallAt(c, 0x0011D640, 0x00747971);  // 0074796C call 0x0011D640
    c.edx = c.esp + 0x24u;  // 00747971 lea edx, [esp+0x24]
    Push(c, c.esi);  // 00747975 push esi
    Push(c, c.edx);  // 00747976 push edx
    CallAt(c, R32(0x922B20u), 0x0074797D);  // 00747977 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0074797D mov ecx, [eax]
    W32(c.esp + 0x14u, c.ecx);  // 0074797F mov [esp+0x14], ecx
    c.edx = R32(c.eax + 0x4u);  // 00747983 mov edx, [eax+0x04]
    Push(c, 0x44BB8000u);  // 00747986 push 0x44BB8000
    c.ecx = c.esp + 0x18u;  // 0074798B lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0074798F push ecx
    W32(c.esp + 0x20u, c.edx);  // 00747990 mov [esp+0x20], edx
    c.eax = R32(c.eax + 0x8u);  // 00747994 mov eax, [eax+0x08]
    Push(c, 0x40400000u);  // 00747997 push 0x40400000
    Push(c, 0x3ECCCCCDu);  // 0074799C push 0x3ECCCCCD
    W32(c.esp + 0x2Cu, c.eax);  // 007479A1 mov [esp+0x2C], eax
    CallAt(c, R32(0x922444u), 0x007479AB);  // 007479A5 call [0x00922444]
    c.edx = c.esp + 0x3Cu;  // 007479AB lea edx, [esp+0x3C]
    Push(c, c.esi);  // 007479AF push esi
    Push(c, c.edx);  // 007479B0 push edx
    CallAt(c, R32(0x922B20u), 0x007479B7);  // 007479B1 call [0x00922B20]
    c.ecx = R32(c.eax);  // 007479B7 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 007479B9 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 007479BC mov eax, [eax+0x08]
    W32(c.esp + 0x2Cu, c.ecx);  // 007479BF mov [esp+0x2C], ecx
    LoadSS(c, 2, R32(c.esp + 0x2Cu));  // 007479C3 movss xmm2, dword ptr [esp+0x2C]
    W32(c.esp + 0x30u, c.edx);  // 007479C9 mov [esp+0x30], edx
    LoadSS(c, 1, R32(c.esp + 0x30u));  // 007479CD movss xmm1, dword ptr [esp+0x30]
    W32(c.esp + 0x34u, c.eax);  // 007479D3 mov [esp+0x34], eax
    LoadSS(c, 0, R32(c.esp + 0x34u));  // 007479D7 movss xmm0, dword ptr [esp+0x34]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x7E5BF4u));  // 007479DD addss xmm0, [0x007E5BF4]
    c.esp = c.esp + 0x14u;  // 007479E5 add esp, 0x14
    W32(c.esp + 0x18u, c.xmm[2].u[0]);  // 007479E8 movss [esp+0x18], xmm2
    c.edx = R32(c.esp + 0x18u);  // 007479EE mov edx, [esp+0x18]
    W32(c.esp + 0x1Cu, c.xmm[1].u[0]);  // 007479F2 movss [esp+0x1C], xmm1
    c.eax = R32(c.esp + 0x1Cu);  // 007479F8 mov eax, [esp+0x1C]
    c.ecx = c.esp;  // 007479FC mov ecx, esp
    W32(c.ecx, c.edx);  // 007479FE mov [ecx], edx
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00747A00 movss [esp+0x20], xmm0
    c.edx = R32(c.esp + 0x20u);  // 00747A06 mov edx, [esp+0x20]
    W32(c.ecx + 0x4u, c.eax);  // 00747A0A mov [ecx+0x04], eax
    W32(c.ecx + 0x8u, c.edx);  // 00747A0D mov [ecx+0x08], edx
    CallAt(c, 0x00747580, 0x00747A15);  // 00747A10 call 0x00747580
    c.eax = R32(0x922030u);  // 00747A15 mov eax, [0x00922030]
    c.esp = c.esp + 0xCu;  // 00747A1A add esp, 0x0C
    if (c.eax != 0) {  // 00747A1F jz 0x00747A26
        c.edi = c.eax + 0x4u;  // 00747A21 lea edi, [eax+0x04]
        goto loc_00747A28;  // 00747A24 jmp 0x00747A28
    }
    c.edi = 0u;  // 00747A26 xor edi, edi
loc_00747A28:
    LoadSS(c, 0, R32(0x7E5C14u));  // 00747A28 movss xmm0, dword ptr [0x007E5C14]
    Push(c, c.ecx);  // 00747A30 push ecx
    c.eax = c.esp;  // 00747A31 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 00747A33 mov [esp+0x0C], esp
    Push(c, c.ecx);  // 00747A37 push ecx
    W32(c.eax, 0x3u);  // 00747A38 mov dword ptr [eax], 0x03
    c.eax = c.esp;  // 00747A3E mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 00747A40 mov [esp+0x10], esp
    W32(c.eax, c.xmm[0].u[0]);  // 00747A44 movss [eax], xmm0
    c.eax = c.esp + 0x2Cu;  // 00747A48 lea eax, [esp+0x2C]
    Push(c, c.esi);  // 00747A4C push esi
    Push(c, c.eax);  // 00747A4D push eax
    CallAt(c, R32(0x922B20u), 0x00747A54);  // 00747A4E call [0x00922B20]
    c.edx = R32(c.eax);  // 00747A54 mov edx, [eax]
    Push(c, c.ecx);  // 00747A56 push ecx
    c.ecx = c.esp;  // 00747A57 mov ecx, esp
    W32(c.ecx, c.edx);  // 00747A59 mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 00747A5B mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00747A5E mov eax, [eax+0x08]
    W32(c.ecx + 0x4u, c.edx);  // 00747A61 mov [ecx+0x04], edx
    Push(c, c.ecx);  // 00747A64 push ecx
    W32(c.ecx + 0x8u, c.eax);  // 00747A65 mov [ecx+0x08], eax
    c.ecx = R32(c.edi);  // 00747A68 mov ecx, [edi]
    c.eax = c.esp;  // 00747A6A mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 00747A6C mov [esp+0x20], esp
    W32(c.eax, c.ecx);  // 00747A70 mov [eax], ecx
    CallAt(c, 0x007450E0, 0x00747A77);  // 00747A72 call 0x007450E0
    c.edx = c.esp + 0x48u;  // 00747A77 lea edx, [esp+0x48]
    Push(c, c.esi);  // 00747A7B push esi
    Push(c, c.edx);  // 00747A7C push edx
    CallAt(c, R32(0x922B20u), 0x00747A83);  // 00747A7D call [0x00922B20]
    c.ecx = R32(c.eax);  // 00747A83 mov ecx, [eax]
    W32(c.esp + 0x38u, c.ecx);  // 00747A85 mov [esp+0x38], ecx
    c.edx = R32(c.eax + 0x4u);  // 00747A89 mov edx, [eax+0x04]
    W32(c.esp + 0x3Cu, c.edx);  // 00747A8C mov [esp+0x3C], edx
    c.eax = R32(c.eax + 0x8u);  // 00747A90 mov eax, [eax+0x08]
    Push(c, c.esi);  // 00747A93 push esi
    W32(c.esp + 0x44u, c.eax);  // 00747A94 mov [esp+0x44], eax
    CallAt(c, R32(0x922B90u), 0x00747A9E);  // 00747A98 call [0x00922B90]
    c.esp = c.esp + 0x24u;  // 00747A9E add esp, 0x24
    c.ecx = c.esp + 0x18u;  // 00747AA1 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00747AA5 push ecx
    c.eax = c.eax + 0x32u;  // 00747AA6 add eax, 0x32
    Push(c, c.ecx);  // 00747AA9 push ecx
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00747AAA cvtsi2ss xmm0, eax
    W32(c.esp, c.xmm[0].u[0]);  // 00747AAE movss [esp], xmm0
    Push(c, c.esi);  // 00747AB3 push esi
    CallAt(c, R32(0x922558u), 0x00747ABA);  // 00747AB4 call [0x00922558]
    Push(c, 0x40000000u);  // 00747ABA push 0x40000000
    CallAt(c, 0x0011E4F0, 0x00747AC4);  // 00747ABF call 0x0011E4F0
    c.eax = R32(0x922030u);  // 00747AC4 mov eax, [0x00922030]
    c.esp = c.esp + 0x10u;  // 00747AC9 add esp, 0x10
    if (c.eax != 0) {  // 00747ACE jz 0x00747AD5
        c.eax = c.eax + 0x4u;  // 00747AD0 add eax, 0x04
        goto loc_00747AD7;  // 00747AD3 jmp 0x00747AD7
    }
    c.eax = 0u;  // 00747AD5 xor eax, eax
loc_00747AD7:
    c.edx = R32(c.eax);  // 00747AD7 mov edx, [eax]
    Push(c, c.ecx);  // 00747AD9 push ecx
    c.ecx = c.esp;  // 00747ADA mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 00747ADC mov [esp+0x0C], esp
    W32(c.ecx, c.edx);  // 00747AE0 mov [ecx], edx
    CallAt(c, 0x0073DDF0, 0x00747AE7);  // 00747AE2 call 0x0073DDF0
    c.ecx = R32(c.esp + 0x40u);  // 00747AE7 mov ecx, [esp+0x40]
    c.esp = c.esp + 0x4u;  // 00747AEB add esp, 0x04
    c.edi = Pop(c);  // 00747AEE pop edi
    W32(c.fs_base, c.ecx);  // 00747AEF mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00747AF6 pop esi
    c.esp = c.esp + 0x40u;  // 00747AF7 add esp, 0x40
    return Ret(c);  // 00747AFA ret
}

// BroLvl_eiledorf_WaterMortarImpacts_WaitLoop_748980 (00748980): the texts water_mortar_impacts, wmi_0, wmi_; calls ScriptString_FromRep, ScriptString_FromText, Scr_GetArgStrings, ScriptString_Release, ScrString_AppendInt, ScriptString_Assign, BroLvl_eiledorf_PlaySound_Wait_Shell_incoming, Scr_Wait, DynArray_Resize; the script interface's 0x922188, 0x9221C4, 0x92222C; a loop; an SEH frame; no return of its own (runs on or jumps on)
void BroLvl_eiledorf_WaterMortarImpacts_WaitLoop_748980(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00748980 push 0xFFFFFFFF
    Push(c, 0x3662F8u);  // 00748982 push 0x3662F8
    c.eax = R32(c.fs_base);  // 00748987 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0074898D push eax
    W32(c.fs_base, c.esp);  // 0074898E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x20u;  // 00748995 sub esp, 0x20
    Push(c, c.ebx);  // 00748998 push ebx
    Push(c, c.ebp);  // 00748999 push ebp
    c.ebp = 0u;  // 0074899A xor ebp, ebp
    Push(c, c.esi);  // 0074899C push esi
    Push(c, c.edi);  // 0074899D push edi
    W32(c.esp + 0x24u, c.ebp);  // 0074899E mov [esp+0x24], ebp
    W32(c.esp + 0x28u, c.ebp);  // 007489A2 mov [esp+0x28], ebp
    W32(c.esp + 0x2Cu, c.ebp);  // 007489A6 mov [esp+0x2C], ebp
    Push(c, c.ebp);  // 007489AA push ebp
    c.ecx = c.esp + 0x18u;  // 007489AB lea ecx, [esp+0x18]
    W32(c.esp + 0x3Cu, c.ebp);  // 007489AF mov [esp+0x3C], ebp
    CallAt(c, 0x0011D5D0, 0x007489B8);  // 007489B3 call 0x0011D5D0
    c.eax = R32(0x922030u);  // 007489B8 mov eax, [0x00922030]
    ua = c.eax; ub = c.ebp;
    SetLow8(c.ebx, 0x1u);  // 007489BF mov bl, 0x01
    W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 007489C1 mov byte ptr [esp+0x38], bl
    if (ua != ub) {  // 007489C5 jz 0x007489CC
        c.eax = c.eax + 0x4u;  // 007489C7 add eax, 0x04
        goto loc_007489CE;  // 007489CA jmp 0x007489CE
    }
    c.eax = 0u;  // 007489CC xor eax, eax
loc_007489CE:
    c.eax = R32(c.eax);  // 007489CE mov eax, [eax]
    Push(c, 0xD6503E69u);  // 007489D0 push 0xD6503E69
    Push(c, c.eax);  // 007489D5 push eax
    CallAt(c, R32(0x922188u), 0x007489DC);  // 007489D6 call [0x00922188]
    c.esp = c.esp + 0x8u;  // 007489DC add esp, 0x08
    Push(c, 0x81EDE0u);  // 007489DF push 0x81EDE0
    c.ecx = c.esp + 0x14u;  // 007489E4 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x007489ED);  // 007489E8 call 0x0011EB50
    Push(c, c.ebp);  // 007489ED push ebp
    c.ecx = c.esp + 0x28u;  // 007489EE lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 007489F2 push ecx
    c.eax = 0x2D36ED4Eu;  // 007489F3 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 007489F8 push eax
    c.edx = c.esp + 0x1Cu;  // 007489F9 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 007489FD push edx
    W8(c.esp + 0x48u, uint8_t(0x2u));  // 007489FE mov byte ptr [esp+0x48], 0x02
    CallAt(c, 0x0011F5D0, 0x00748A08);  // 00748A03 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 00748A08 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 00748A0B lea ecx, [esp+0x10]
    W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 00748A0F mov byte ptr [esp+0x38], bl
    CallAt(c, 0x0011D640, 0x00748A18);  // 00748A13 call 0x0011D640
    c.eax = R32(c.esp + 0x2Cu);  // 00748A18 mov eax, [esp+0x2C]
    LoadSS(c, 0, R32(0x7E5A64u));  // 00748A1C movss xmm0, dword ptr [0x007E5A64]
    c.ecx = 0u;  // 00748A24 xor ecx, ecx
    c.esi = 0u;  // 00748A26 xor esi, esi
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.ebp)) ? 1u : 0u);  // 00748A2A setnle cl
    c.edi = c.eax;  // 00748A2D mov edi, eax
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00748A2F movss [esp+0x10], xmm0
    c.eax = c.ecx;  // 00748A35 mov eax, ecx
    if (c.eax == c.ebp) goto loc_00748B24;  // 00748A39 jz 0x00748B24
loc_00748A40:
    c.eax = 0u;  // 00748A40 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(0xAu)) ? 1u : 0u);  // 00748A45 setl al
    Push(c, c.esi);  // 00748A48 push esi
    if (c.eax != c.ebp) {  // 00748A4B jz 0x00748A74
        c.edx = c.esp + 0x1Cu;  // 00748A4D lea edx, [esp+0x1C]
        Push(c, 0x81EDD8u);  // 00748A51 push 0x81EDD8
        Push(c, c.edx);  // 00748A56 push edx
        CallAt(c, 0x0011A7D0, 0x00748A5C);  // 00748A57 call 0x0011A7D0
        c.esp = c.esp + 0xCu;  // 00748A5C add esp, 0x0C
        Push(c, c.eax);  // 00748A5F push eax
        c.ecx = c.esp + 0x18u;  // 00748A60 lea ecx, [esp+0x18]
        W8(c.esp + 0x3Cu, uint8_t(0x3u));  // 00748A64 mov byte ptr [esp+0x3C], 0x03
        CallAt(c, 0x0011D600, 0x00748A6E);  // 00748A69 call 0x0011D600
        c.ecx = c.esp + 0x18u;  // 00748A6E lea ecx, [esp+0x18]
        goto loc_00748A99;  // 00748A72 jmp 0x00748A99
    }
    c.eax = c.esp + 0x20u;  // 00748A74 lea eax, [esp+0x20]
    Push(c, 0x81EDD0u);  // 00748A78 push 0x81EDD0
    Push(c, c.eax);  // 00748A7D push eax
    CallAt(c, 0x0011A7D0, 0x00748A83);  // 00748A7E call 0x0011A7D0
    c.esp = c.esp + 0xCu;  // 00748A83 add esp, 0x0C
    Push(c, c.eax);  // 00748A86 push eax
    c.ecx = c.esp + 0x18u;  // 00748A87 lea ecx, [esp+0x18]
    W8(c.esp + 0x3Cu, uint8_t(0x4u));  // 00748A8B mov byte ptr [esp+0x3C], 0x04
    CallAt(c, 0x0011D600, 0x00748A95);  // 00748A90 call 0x0011D600
    c.ecx = c.esp + 0x1Cu;  // 00748A95 lea ecx, [esp+0x1C]
loc_00748A99:
    W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 00748A99 mov byte ptr [esp+0x38], bl
    CallAt(c, 0x0011D640, 0x00748AA2);  // 00748A9D call 0x0011D640
    Push(c, c.ebp);  // 00748AA2 push ebp
    Push(c, c.ebp);  // 00748AA3 push ebp
    Push(c, c.ebp);  // 00748AA4 push ebp
    c.ecx = c.esp + 0x20u;  // 00748AA5 lea ecx, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 00748AA9 push 0xD786B4C
    Push(c, c.ecx);  // 00748AAE push ecx
    CallAt(c, R32(0x9221C4u), 0x00748AB5);  // 00748AAF call [0x009221C4]
    c.ecx = R32(0x922030u);  // 00748AB5 mov ecx, [0x00922030]
    c.esp = c.esp + 0x14u;  // 00748ABB add esp, 0x14
    if (c.ecx != c.ebp) {  // 00748AC0 jz 0x00748AC7
        c.edx = c.ecx + 0x4u;  // 00748AC2 lea edx, [ecx+0x04]
        goto loc_00748AC9;  // 00748AC5 jmp 0x00748AC9
    }
    c.edx = 0u;  // 00748AC7 xor edx, edx
loc_00748AC9:
    Push(c, c.ecx);  // 00748AC9 push ecx
    c.ecx = c.esp;  // 00748ACA mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 00748ACC mov [esp+0x24], esp
    W32(c.ecx, c.eax);  // 00748AD0 mov [ecx], eax
    c.edx = R32(c.edx);  // 00748AD2 mov edx, [edx]
    Push(c, c.ecx);  // 00748AD4 push ecx
    c.eax = c.esp;  // 00748AD5 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 00748AD7 mov [esp+0x28], esp
    W32(c.eax, c.edx);  // 00748ADB mov [eax], edx
    CallAt(c, 0x00742BC0, 0x00748AE2);  // 00748ADD call 0x00742BC0
    c.eax = R32(c.esp + 0x18u);  // 00748AE2 mov eax, [esp+0x18]
    Push(c, c.eax);  // 00748AE6 push eax
    CallAt(c, 0x0011E4F0, 0x00748AEC);  // 00748AE7 call 0x0011E4F0
    LoadSS(c, 1, R32(c.esp + 0x1Cu));  // 00748AEC movss xmm1, dword ptr [esp+0x1C]
    LoadSS(c, 0, R32(0x7E5A64u));  // 00748AF2 movss xmm0, dword ptr [0x007E5A64]
    c.esp = c.esp + 0xCu;  // 00748AFA add esp, 0x0C
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 00748B00 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 00748B04 jp 0x00748B0E
        LoadSS(c, 0, R32(0x83EBC0u));  // 00748B06 movss xmm0, dword ptr [0x0083EBC0]
    }
    c.esi = c.esi + 1u;  // 00748B0E inc esi
    c.eax = 0u;  // 00748B0F xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.edi)) ? 1u : 0u);  // 00748B13 setl al
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00748B16 movss [esp+0x10], xmm0
    if (c.eax != c.ebp) goto loc_00748A40;  // 00748B1E jnz 0x00748A40
loc_00748B24:
    Push(c, c.edi);  // 00748B24 push edi
    CallAt(c, R32(0x92222Cu), 0x00748B2B);  // 00748B25 call [0x0092222C]
    c.esi = c.eax;  // 00748B2B mov esi, eax
    c.eax = R32(c.esp + 0x30u);  // 00748B2D mov eax, [esp+0x30]
    c.esp = c.esp + 0x4u;  // 00748B31 add esp, 0x04
    if (c.esi >= c.eax) {  // 00748B36 jb 0x00748B49
        c.edx = c.esi + 0x4u;  // 00748B38 lea edx, [esi+0x04]
        Push(c, c.edx);  // 00748B3B push edx
        c.eax = c.esi + 0x1u;  // 00748B3C lea eax, [esi+0x01]
        Push(c, c.eax);  // 00748B3F push eax
        c.ecx = c.esp + 0x2Cu;  // 00748B40 lea ecx, [esp+0x2C]
        CallAt(c, 0x00015A90, 0x00748B49);  // 00748B44 call 0x00015A90
    }
    c.ecx = R32(c.esp + 0x24u);  // 00748B49 mov ecx, [esp+0x24]
    c.edx = R32(c.ecx + c.esi * 4);  // 00748B4D mov edx, [ecx+esi*4]
    c.eax = c.ecx + c.esi * 4;  // 00748B50 lea eax, [ecx+esi*4]
    c.eax = R32(0x922030u);  // 00748B53 mov eax, [0x00922030]
    if (c.eax != c.ebp) {  // 00748B5A jz 0x00748B61
        c.ecx = c.eax + 0x4u;  // 00748B5C lea ecx, [eax+0x04]
        goto loc_00748B63;  // 00748B5F jmp 0x00748B63
    }
    c.ecx = 0u;  // 00748B61 xor ecx, ecx
loc_00748B63:
    Push(c, c.ecx);  // 00748B63 push ecx
    c.eax = c.esp;  // 00748B64 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 00748B66 mov [esp+0x24], esp
    W32(c.eax, c.edx);  // 00748B6A mov [eax], edx
    c.edx = R32(c.ecx);  // 00748B6C mov edx, [ecx]
    Push(c, c.ecx);  // 00748B6E push ecx
    c.eax = c.esp;  // 00748B6F mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 00748B71 mov [esp+0x28], esp
    W32(c.eax, c.edx);  // 00748B75 mov [eax], edx
    CallAt(c, 0x00742BC0, 0x00748B7C);  // 00748B77 call 0x00742BC0
    c.eax = R32(c.esp + 0x18u);  // 00748B7C mov eax, [esp+0x18]
    Push(c, c.eax);  // 00748B80 push eax
    CallAt(c, 0x0011E4F0, 0x00748B86);  // 00748B81 call 0x0011E4F0
    LoadSS(c, 1, R32(c.esp + 0x1Cu));  // 00748B86 movss xmm1, dword ptr [esp+0x1C]
    LoadSS(c, 0, R32(0x7E5A64u));  // 00748B8C movss xmm0, dword ptr [0x007E5A64]
    c.esp = c.esp + 0xCu;  // 00748B94 add esp, 0x0C
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 00748B9A lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 00748B9E jp 0x00748BA8
        LoadSS(c, 0, R32(0x83EBC0u));  // 00748BA0 movss xmm0, dword ptr [0x0083EBC0]
    }
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00748BA8 movss [esp+0x10], xmm0
    goto loc_00748B24;  // 00748BAE jmp 0x00748B24
}

// BroLvl_eiledorf_WaitTill_749230 (00749230): a piece of FUN_00749150 (+0xE0); the texts targetname, outro_kelly_spot, outro_smith_spot; calls ScriptString_FromText, ScriptString_Release, BroLvl_eiledorf_AlliesLoop, Scr_WaitTill; the script interface's 0x922928, 0x92216C, 0x9221CC, 0x922688, 0x922DF4, 0x9221A4; an SEH frame
void BroLvl_eiledorf_WaitTill_749230(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 00749230 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00749236 push 0xFFFFFFFF
    Push(c, 0x3663C0u);  // 00749238 push 0x3663C0
    Push(c, c.eax);  // 0074923D push eax
    c.eax = R32(0x922030u);  // 0074923E mov eax, [0x00922030]
    W32(c.fs_base, c.esp);  // 00749243 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x18u;  // 0074924A sub esp, 0x18
    Push(c, c.ebx);  // 0074924D push ebx
    c.ebx = 0u;  // 0074924E xor ebx, ebx
    W8(c.eax + 0x854u, uint8_t((c.ebx & 0xFF)));  // 00749250 mov byte ptr [eax+0x854], bl
    c.eax = R32(0x922030u);  // 00749256 mov eax, [0x00922030]
    ua = c.eax; ub = c.ebx;
    Push(c, c.esi);  // 0074925D push esi
    if (ua != ub) {  // 0074925E jz 0x00749265
        c.eax = c.eax + 0x4u;  // 00749260 add eax, 0x04
        goto loc_00749267;  // 00749263 jmp 0x00749267
    }
    c.eax = 0u;  // 00749265 xor eax, eax
loc_00749267:
    c.esi = R32(c.eax);  // 00749267 mov esi, [eax]
    Push(c, 0xCu);  // 00749269 push 0x0C
    CallAt(c, R32(0x922928u), 0x00749271);  // 0074926B call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00749271 add esp, 0x04
    if (c.eax != c.ebx) {  // 00749276 jz 0x0074928A
        W32(c.eax, 0x7F5BA0u);  // 00749278 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x744DE0u);  // 0074927E mov dword ptr [eax+0x04], 0x744DE0
        W32(c.eax + 0x8u, c.esi);  // 00749285 mov [eax+0x08], esi
        goto loc_0074928C;  // 00749288 jmp 0x0074928C
    }
    c.eax = 0u;  // 0074928A xor eax, eax
loc_0074928C:
    Push(c, c.ebx);  // 0074928C push ebx
    Push(c, c.eax);  // 0074928D push eax
    Push(c, c.esi);  // 0074928E push esi
    Push(c, c.ebx);  // 0074928F push ebx
    Push(c, c.ebx);  // 00749290 push ebx
    Push(c, c.ebx);  // 00749291 push ebx
    CallAt(c, R32(0x92216Cu), 0x00749298);  // 00749292 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00749298 add esp, 0x18
    Push(c, 0x82DDA8u);  // 0074929B push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 007492A0 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x007492A9);  // 007492A4 call 0x0011EB50
    Push(c, 0x81EE34u);  // 007492A9 push 0x81EE34
    c.ecx = c.esp + 0x10u;  // 007492AE lea ecx, [esp+0x10]
    W32(c.esp + 0x2Cu, c.ebx);  // 007492B2 mov [esp+0x2C], ebx
    CallAt(c, 0x0011EB50, 0x007492BB);  // 007492B6 call 0x0011EB50
    Push(c, c.ebx);  // 007492BB push ebx
    Push(c, c.ebx);  // 007492BC push ebx
    c.ecx = c.esp + 0x18u;  // 007492BD lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 007492C1 push ecx
    c.edx = c.esp + 0x18u;  // 007492C2 lea edx, [esp+0x18]
    Push(c, c.edx);  // 007492C6 push edx
    W8(c.esp + 0x38u, uint8_t(0x1u));  // 007492C7 mov byte ptr [esp+0x38], 0x01
    CallAt(c, R32(0x9221CCu), 0x007492D2);  // 007492CC call [0x009221CC]
    c.esi = c.esi | 0xFFFFFFFFu;  // 007492D2 or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x10u;  // 007492D5 add esp, 0x10
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x8u, c.eax);  // 007492DA mov [esp+0x08], eax
    if (ua == ub) {  // 007492DE jnz 0x007492E4
        W32(c.esp + 0x8u, c.ebx);  // 007492E0 mov [esp+0x08], ebx
    }
    c.eax = R32(0x922030u);  // 007492E4 mov eax, [0x00922030]
    c.eax = R32(c.eax + 0x848u);  // 007492E9 mov eax, [eax+0x848]
    c.ecx = c.esp + 0x8u;  // 007492EF lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 007492F3 push ecx
    Push(c, c.eax);  // 007492F4 push eax
    CallAt(c, R32(0x922688u), 0x007492FB);  // 007492F5 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 007492FB add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 007492FE lea ecx, [esp+0x0C]
    W8(c.esp + 0x28u, uint8_t((c.ebx & 0xFF)));  // 00749302 mov byte ptr [esp+0x28], bl
    CallAt(c, 0x0011D640, 0x0074930B);  // 00749306 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0074930B lea ecx, [esp+0x10]
    W32(c.esp + 0x28u, c.esi);  // 0074930F mov [esp+0x28], esi
    CallAt(c, 0x0011D640, 0x00749318);  // 00749313 call 0x0011D640
    c.edx = R32(0x922030u);  // 00749318 mov edx, [0x00922030]
    c.eax = R32(c.edx + 0x848u);  // 0074931E mov eax, [edx+0x848]
    Push(c, 0x42000000u);  // 00749324 push 0x42000000
    Push(c, c.eax);  // 00749329 push eax
    CallAt(c, R32(0x922DF4u), 0x00749330);  // 0074932A call [0x00922DF4]
    c.esp = c.esp + 0x8u;  // 00749330 add esp, 0x08
    Push(c, 0x82DDA8u);  // 00749333 push 0x82DDA8
    c.ecx = c.esp + 0x20u;  // 00749338 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x00749341);  // 0074933C call 0x0011EB50
    Push(c, 0x81EE20u);  // 00749341 push 0x81EE20
    c.ecx = c.esp + 0x1Cu;  // 00749346 lea ecx, [esp+0x1C]
    W32(c.esp + 0x2Cu, 0x2u);  // 0074934A mov dword ptr [esp+0x2C], 0x02
    CallAt(c, 0x0011EB50, 0x00749357);  // 00749352 call 0x0011EB50
    Push(c, c.ebx);  // 00749357 push ebx
    Push(c, c.ebx);  // 00749358 push ebx
    c.ecx = c.esp + 0x24u;  // 00749359 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0074935D push ecx
    c.edx = c.esp + 0x24u;  // 0074935E lea edx, [esp+0x24]
    Push(c, c.edx);  // 00749362 push edx
    W8(c.esp + 0x38u, uint8_t(0x3u));  // 00749363 mov byte ptr [esp+0x38], 0x03
    CallAt(c, R32(0x9221CCu), 0x0074936E);  // 00749368 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0074936E add esp, 0x10
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x14u, c.eax);  // 00749373 mov [esp+0x14], eax
    if (ua == ub) {  // 00749377 jnz 0x0074937D
        W32(c.esp + 0x14u, c.ebx);  // 00749379 mov [esp+0x14], ebx
    }
    c.eax = R32(0x922030u);  // 0074937D mov eax, [0x00922030]
    c.eax = R32(c.eax + 0x908u);  // 00749382 mov eax, [eax+0x908]
    c.ecx = c.esp + 0x14u;  // 00749388 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0074938C push ecx
    Push(c, c.eax);  // 0074938D push eax
    CallAt(c, R32(0x922688u), 0x00749394);  // 0074938E call [0x00922688]
    c.esp = c.esp + 0x8u;  // 00749394 add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 00749397 lea ecx, [esp+0x18]
    W8(c.esp + 0x28u, uint8_t(0x2u));  // 0074939B mov byte ptr [esp+0x28], 0x02
    CallAt(c, 0x0011D640, 0x007493A5);  // 007493A0 call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 007493A5 lea ecx, [esp+0x1C]
    W32(c.esp + 0x28u, c.esi);  // 007493A9 mov [esp+0x28], esi
    CallAt(c, 0x0011D640, 0x007493B2);  // 007493AD call 0x0011D640
    c.edx = R32(0x922030u);  // 007493B2 mov edx, [0x00922030]
    c.eax = R32(c.edx + 0x908u);  // 007493B8 mov eax, [edx+0x908]
    Push(c, 0x42000000u);  // 007493BE push 0x42000000
    Push(c, c.eax);  // 007493C3 push eax
    CallAt(c, R32(0x922DF4u), 0x007493CA);  // 007493C4 call [0x00922DF4]
    c.eax = R32(0x922030u);  // 007493CA mov eax, [0x00922030]
    c.esp = c.esp + 0x8u;  // 007493CF add esp, 0x08
    if (c.eax != c.ebx) {  // 007493D4 jz 0x007493DB
        c.ecx = c.eax + 0x4u;  // 007493D6 lea ecx, [eax+0x04]
        goto loc_007493DD;  // 007493D9 jmp 0x007493DD
    }
    c.ecx = 0u;  // 007493DB xor ecx, ecx
loc_007493DD:
    Push(c, c.ecx);  // 007493DD push ecx
    c.ecx = R32(c.ecx);  // 007493DE mov ecx, [ecx]
    c.eax = c.esp;  // 007493E0 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 007493E2 mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 007493E6 mov [eax], ecx
    CallAt(c, 0x00749150, 0x007493ED);  // 007493E8 call 0x00749150
    c.edx = R32(0x922030u);  // 007493ED mov edx, [0x00922030]
    c.esp = c.esp + 0x4u;  // 007493F3 add esp, 0x04
    c.eax = 0x32304Cu;  // 007493F6 mov eax, 0x32304C
    Push(c, c.eax);  // 007493FB push eax
    Push(c, c.ecx);  // 007493FC push ecx
    c.ecx = R32(c.edx + 0x848u);  // 007493FD mov ecx, [edx+0x848]
    c.eax = c.esp;  // 00749403 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00749405 mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 00749409 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00749410);  // 0074940B call 0x0011E570
    c.edx = R32(0x922030u);  // 00749410 mov edx, [0x00922030]
    c.esp = c.esp + 0x8u;  // 00749416 add esp, 0x08
    c.eax = 0x32304Cu;  // 00749419 mov eax, 0x32304C
    Push(c, c.eax);  // 0074941E push eax
    Push(c, c.ecx);  // 0074941F push ecx
    c.ecx = R32(c.edx + 0x908u);  // 00749420 mov ecx, [edx+0x908]
    c.eax = c.esp;  // 00749426 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00749428 mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 0074942C mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00749433);  // 0074942E call 0x0011E570
    c.edx = R32(0x922030u);  // 00749433 mov edx, [0x00922030]
    W32(c.edx + 0x158u, c.ebx);  // 00749439 mov [edx+0x158], ebx
    c.eax = R32(0x922030u);  // 0074943F mov eax, [0x00922030]
    W8(c.eax + 0x996u, uint8_t(0x1u));  // 00749444 mov byte ptr [eax+0x996], 0x01
    c.ecx = R32(0x922030u);  // 0074944B mov ecx, [0x00922030]
    c.edx = R32(c.ecx + 0x4u);  // 00749451 mov edx, [ecx+0x04]
    Push(c, 0xB47B1A32u);  // 00749454 push 0xB47B1A32
    Push(c, c.edx);  // 00749459 push edx
    CallAt(c, R32(0x9221A4u), 0x00749460);  // 0074945A call [0x009221A4]
    c.ecx = R32(c.esp + 0x30u);  // 00749460 mov ecx, [esp+0x30]
    c.esp = c.esp + 0x10u;  // 00749464 add esp, 0x10
    c.esi = Pop(c);  // 00749467 pop esi
    W32(c.fs_base, c.ecx);  // 00749468 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0074946F pop ebx
    c.esp = c.esp + 0x24u;  // 00749470 add esp, 0x24
    return Ret(c);  // 00749473 ret
}

// BroLvl_eiledorf_WaitTill_74F270 (0074F270): the texts t_e7_move_friendlies_into_cemetary, spawn_cemetary3; calls ScriptString_FromText, ScriptString_Release, Scr_WaitTill; the script interface's 0x9221C4, 0x922214, 0x9221A4, 0x922928, 0x92216C; an SEH frame
void BroLvl_eiledorf_WaitTill_74F270(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0074F270 push 0xFFFFFFFF
    Push(c, 0x3669BEu);  // 0074F272 push 0x3669BE
    c.eax = R32(c.fs_base);  // 0074F277 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0074F27D push eax
    W32(c.fs_base, c.esp);  // 0074F27E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0074F285 push ecx
    Push(c, c.ebx);  // 0074F286 push ebx
    Push(c, c.esi);  // 0074F287 push esi
    Push(c, 0x81E640u);  // 0074F288 push 0x81E640
    c.ecx = c.esp + 0xCu;  // 0074F28D lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0074F296);  // 0074F291 call 0x0011EB50
    c.ebx = 0x1u;  // 0074F296 mov ebx, 0x01
    Push(c, c.ebx);  // 0074F29B push ebx
    Push(c, 0x0u);  // 0074F29C push 0x00
    Push(c, 0x0u);  // 0074F29E push 0x00
    c.eax = c.esp + 0x14u;  // 0074F2A0 lea eax, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 0074F2A4 push 0xD786B4C
    Push(c, c.eax);  // 0074F2A9 push eax
    W32(c.esp + 0x28u, 0x0u);  // 0074F2AA mov dword ptr [esp+0x28], 0x00
    CallAt(c, R32(0x9221C4u), 0x0074F2B8);  // 0074F2B2 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0074F2B8 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 0074F2BB lea ecx, [esp+0x08]
    c.esi = c.eax;  // 0074F2BF mov esi, eax
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 0074F2C1 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0074F2CE);  // 0074F2C9 call 0x0011D640
    Push(c, c.esi);  // 0074F2CE push esi
    CallAt(c, R32(0x922214u), 0x0074F2D5);  // 0074F2CF call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0074F2D5 add esp, 0x04
    if (c.eax != 0) {  // 0074F2DA jz 0x0074F2F3
        c.eax = 0xE2A210CFu;  // 0074F2DC mov eax, 0xE2A210CF
        Push(c, c.eax);  // 0074F2E1 push eax
        Push(c, c.ecx);  // 0074F2E2 push ecx
        c.eax = c.esp;  // 0074F2E3 mov eax, esp
        W32(c.esp + 0x10u, c.esp);  // 0074F2E5 mov [esp+0x10], esp
        W32(c.eax, c.esi);  // 0074F2E9 mov [eax], esi
        CallAt(c, 0x0011E570, 0x0074F2F0);  // 0074F2EB call 0x0011E570
        c.esp = c.esp + 0x8u;  // 0074F2F0 add esp, 0x08
    }
    c.ecx = R32(0x922030u);  // 0074F2F3 mov ecx, [0x00922030]
    W8(c.ecx + 0x988u, uint8_t((c.ebx & 0xFF)));  // 0074F2F9 mov byte ptr [ecx+0x988], bl
    c.eax = R32(0x922030u);  // 0074F2FF mov eax, [0x00922030]
    if (c.eax != 0) {  // 0074F306 jz 0x0074F30D
        c.eax = c.eax + 0x4u;  // 0074F308 add eax, 0x04
        goto loc_0074F30F;  // 0074F30B jmp 0x0074F30F
    }
    c.eax = 0u;  // 0074F30D xor eax, eax
loc_0074F30F:
    c.eax = R32(c.eax);  // 0074F30F mov eax, [eax]
    Push(c, 0xA8CDEE5u);  // 0074F311 push 0xA8CDEE5
    Push(c, c.eax);  // 0074F316 push eax
    CallAt(c, R32(0x9221A4u), 0x0074F31D);  // 0074F317 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 0074F31D add esp, 0x08
    Push(c, 0x81E630u);  // 0074F320 push 0x81E630
    c.ecx = c.esp + 0xCu;  // 0074F325 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0074F32E);  // 0074F329 call 0x0011EB50
    Push(c, c.ebx);  // 0074F32E push ebx
    Push(c, 0x0u);  // 0074F32F push 0x00
    Push(c, 0x0u);  // 0074F331 push 0x00
    c.edx = c.esp + 0x14u;  // 0074F333 lea edx, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 0074F337 push 0xD786B4C
    Push(c, c.edx);  // 0074F33C push edx
    W32(c.esp + 0x28u, c.ebx);  // 0074F33D mov [esp+0x28], ebx
    CallAt(c, R32(0x9221C4u), 0x0074F347);  // 0074F341 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0074F347 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 0074F34A lea ecx, [esp+0x08]
    c.esi = c.eax;  // 0074F34E mov esi, eax
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 0074F350 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0074F35D);  // 0074F358 call 0x0011D640
    Push(c, c.esi);  // 0074F35D push esi
    CallAt(c, R32(0x922214u), 0x0074F364);  // 0074F35E call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0074F364 add esp, 0x04
    if (c.eax != 0) {  // 0074F369 jz 0x0074F382
        c.eax = 0xE2A210CFu;  // 0074F36B mov eax, 0xE2A210CF
        Push(c, c.eax);  // 0074F370 push eax
        Push(c, c.ecx);  // 0074F371 push ecx
        c.eax = c.esp;  // 0074F372 mov eax, esp
        W32(c.esp + 0x10u, c.esp);  // 0074F374 mov [esp+0x10], esp
        W32(c.eax, c.esi);  // 0074F378 mov [eax], esi
        CallAt(c, 0x0011E570, 0x0074F37F);  // 0074F37A call 0x0011E570
        c.esp = c.esp + 0x8u;  // 0074F37F add esp, 0x08
    }
    c.eax = R32(0x922030u);  // 0074F382 mov eax, [0x00922030]
    W8(c.eax + 0x96Au, uint8_t((c.ebx & 0xFF)));  // 0074F387 mov byte ptr [eax+0x96A], bl
    c.eax = R32(0x922030u);  // 0074F38D mov eax, [0x00922030]
    if (c.eax != 0) {  // 0074F394 jz 0x0074F39B
        c.eax = c.eax + 0x4u;  // 0074F396 add eax, 0x04
        goto loc_0074F39D;  // 0074F399 jmp 0x0074F39D
    }
    c.eax = 0u;  // 0074F39B xor eax, eax
loc_0074F39D:
    c.eax = R32(c.eax);  // 0074F39D mov eax, [eax]
    Push(c, 0x88CDEE5u);  // 0074F39F push 0x88CDEE5
    Push(c, c.eax);  // 0074F3A4 push eax
    CallAt(c, R32(0x9221A4u), 0x0074F3AB);  // 0074F3A5 call [0x009221A4]
    c.eax = R32(0x922030u);  // 0074F3AB mov eax, [0x00922030]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x905u)));  // 0074F3B0 mov cl, byte ptr [eax+0x905]
    c.esp = c.esp + 0x8u;  // 0074F3B6 add esp, 0x08
    if ((c.ecx & 0xFF) == 0) {  // 0074F3BB jnz 0x0074F3DC
        c.edx = R32(c.eax + 0x4u);  // 0074F3BD mov edx, [eax+0x04]
        c.ecx = 0xA742DB01u;  // 0074F3C0 mov ecx, 0xA742DB01
        Push(c, c.ecx);  // 0074F3C5 push ecx
        Push(c, c.ecx);  // 0074F3C6 push ecx
        c.ecx = c.esp;  // 0074F3C7 mov ecx, esp
        W32(c.esp + 0x10u, c.esp);  // 0074F3C9 mov [esp+0x10], esp
        W32(c.ecx, c.edx);  // 0074F3CD mov [ecx], edx
        CallAt(c, 0x0011E570, 0x0074F3D4);  // 0074F3CF call 0x0011E570
        c.eax = R32(0x922030u);  // 0074F3D4 mov eax, [0x00922030]
        c.esp = c.esp + 0x8u;  // 0074F3D9 add esp, 0x08
    }
    W8(c.eax + 0x959u, uint8_t((c.ebx & 0xFF)));  // 0074F3DC mov byte ptr [eax+0x959], bl
    c.eax = R32(0x922030u);  // 0074F3E2 mov eax, [0x00922030]
    c.ecx = R32(c.eax + 0x4u);  // 0074F3E7 mov ecx, [eax+0x04]
    Push(c, 0x68CDEE5u);  // 0074F3EA push 0x68CDEE5
    Push(c, c.ecx);  // 0074F3EF push ecx
    CallAt(c, R32(0x9221A4u), 0x0074F3F6);  // 0074F3F0 call [0x009221A4]
    c.eax = R32(0x922030u);  // 0074F3F6 mov eax, [0x00922030]
    c.esp = c.esp + 0x8u;  // 0074F3FB add esp, 0x08
    if (c.eax != 0) {  // 0074F400 jz 0x0074F407
        c.eax = c.eax + 0x4u;  // 0074F402 add eax, 0x04
        goto loc_0074F409;  // 0074F405 jmp 0x0074F409
    }
    c.eax = 0u;  // 0074F407 xor eax, eax
loc_0074F409:
    c.esi = R32(c.eax);  // 0074F409 mov esi, [eax]
    Push(c, 0xCu);  // 0074F40B push 0x0C
    CallAt(c, R32(0x922928u), 0x0074F413);  // 0074F40D call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0074F413 add esp, 0x04
    if (c.eax != 0) {  // 0074F418 jz 0x0074F42C
        W32(c.eax, 0x7F5BA0u);  // 0074F41A mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x74ACE0u);  // 0074F420 mov dword ptr [eax+0x04], 0x74ACE0
        W32(c.eax + 0x8u, c.esi);  // 0074F427 mov [eax+0x08], esi
        goto loc_0074F42E;  // 0074F42A jmp 0x0074F42E
    }
    c.eax = 0u;  // 0074F42C xor eax, eax
loc_0074F42E:
    Push(c, 0x0u);  // 0074F42E push 0x00
    Push(c, c.eax);  // 0074F430 push eax
    Push(c, c.esi);  // 0074F431 push esi
    Push(c, 0x0u);  // 0074F432 push 0x00
    Push(c, 0x0u);  // 0074F434 push 0x00
    Push(c, 0x0u);  // 0074F436 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0074F43E);  // 0074F438 call [0x0092216C]
    c.ecx = R32(c.esp + 0x24u);  // 0074F43E mov ecx, [esp+0x24]
    c.esp = c.esp + 0x18u;  // 0074F442 add esp, 0x18
    c.esi = Pop(c);  // 0074F445 pop esi
    W32(c.fs_base, c.ecx);  // 0074F446 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0074F44D pop ebx
    c.esp = c.esp + 0x10u;  // 0074F44E add esp, 0x10
    return Ret(c);  // 0074F451 ret
}

// BroLvl_eiledorf_WaitTill_751EF0 (00751EF0): the texts active, done; calls ScriptString_FromText, ScriptString_Release, Scr_WaitTill; the script interface's 0x9222B0, 0x9222D0, 0x9222CC, 0x9222BC, 0x922928, 0x92216C; an SEH frame
void BroLvl_eiledorf_WaitTill_751EF0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00751EF0 push 0xFFFFFFFF
    Push(c, 0x366AD6u);  // 00751EF2 push 0x366AD6
    c.eax = R32(c.fs_base);  // 00751EF7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00751EFD push eax
    W32(c.fs_base, c.esp);  // 00751EFE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 00751F05 sub esp, 0x10
    Push(c, c.esi);  // 00751F08 push esi
    Push(c, 0x83AECCu);  // 00751F09 push 0x83AECC
    c.ecx = c.esp + 0x8u;  // 00751F0E lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00751F17);  // 00751F12 call 0x0011EB50
    Push(c, 0x5C578BA3u);  // 00751F17 push 0x5C578BA3
    c.eax = c.esp + 0x8u;  // 00751F1C lea eax, [esp+0x08]
    Push(c, c.eax);  // 00751F20 push eax
    Push(c, 0x4u);  // 00751F21 push 0x04
    W32(c.esp + 0x28u, 0x0u);  // 00751F23 mov dword ptr [esp+0x28], 0x00
    CallAt(c, R32(0x9222B0u), 0x00751F31);  // 00751F2B call [0x009222B0]
    c.esi = c.esi | 0xFFFFFFFFu;  // 00751F31 or esi, 0xFFFFFFFF
    c.esp = c.esp + 0xCu;  // 00751F34 add esp, 0x0C
    c.ecx = c.esp + 0x4u;  // 00751F37 lea ecx, [esp+0x04]
    W32(c.esp + 0x1Cu, c.esi);  // 00751F3B mov [esp+0x1C], esi
    CallAt(c, 0x0011D640, 0x00751F44);  // 00751F3F call 0x0011D640
    Push(c, 0x4u);  // 00751F44 push 0x04
    CallAt(c, R32(0x9222D0u), 0x00751F4C);  // 00751F46 call [0x009222D0]
    c.ecx = R32(0x922030u);  // 00751F4C mov ecx, [0x00922030]
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x997u)));  // 00751F52 mov al, byte ptr [ecx+0x997]
    c.esp = c.esp + 0x4u;  // 00751F58 add esp, 0x04
    if ((c.eax & 0xFF) != 0) goto loc_00751FC2;  // 00751F5D jnz 0x00751FC2
    LoadSS(c, 0, R32(0x81F83Cu));  // 00751F5F movss xmm0, dword ptr [0x0081F83C]
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 00751F67 movss [esp+0x08], xmm0
    LoadSS(c, 0, R32(0x81F838u));  // 00751F6D movss xmm0, dword ptr [0x0081F838]
    c.edx = c.esp + 0x8u;  // 00751F75 lea edx, [esp+0x08]
    Push(c, c.edx);  // 00751F79 push edx
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00751F7A movss [esp+0x10], xmm0
    LoadSS(c, 0, R32(0x81F834u));  // 00751F80 movss xmm0, dword ptr [0x0081F834]
    Push(c, 0x4u);  // 00751F88 push 0x04
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00751F8A movss [esp+0x18], xmm0
    CallAt(c, R32(0x9222CCu), 0x00751F96);  // 00751F90 call [0x009222CC]
    c.eax = R32(0x922030u);  // 00751F96 mov eax, [0x00922030]
    c.esp = c.esp + 0x8u;  // 00751F9B add esp, 0x08
    if (c.eax != 0) {  // 00751FA0 jz 0x00751FA7
        c.ecx = c.eax + 0x4u;  // 00751FA2 lea ecx, [eax+0x04]
        goto loc_00751FA9;  // 00751FA5 jmp 0x00751FA9
    }
    c.ecx = 0u;  // 00751FA7 xor ecx, ecx
loc_00751FA9:
    c.eax = 0xF6F4128Bu;  // 00751FA9 mov eax, 0xF6F4128B
    Push(c, c.eax);  // 00751FAE push eax
    Push(c, c.ecx);  // 00751FAF push ecx
    c.ecx = R32(c.ecx);  // 00751FB0 mov ecx, [ecx]
    c.eax = c.esp;  // 00751FB2 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 00751FB4 mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 00751FB8 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00751FBF);  // 00751FBA call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00751FBF add esp, 0x08
loc_00751FC2:
    c.edx = R32(0x922030u);  // 00751FC2 mov edx, [0x00922030]
    SetLow8(c.eax, uint32_t(R8(c.edx + 0x894u)));  // 00751FC8 mov al, byte ptr [edx+0x894]
    if ((c.eax & 0xFF) != 0) goto loc_00752035;  // 00751FD0 jnz 0x00752035
    LoadSS(c, 0, R32(0x81F830u));  // 00751FD2 movss xmm0, dword ptr [0x0081F830]
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 00751FDA movss [esp+0x08], xmm0
    LoadSS(c, 0, R32(0x81F82Cu));  // 00751FE0 movss xmm0, dword ptr [0x0081F82C]
    c.eax = c.esp + 0x8u;  // 00751FE8 lea eax, [esp+0x08]
    Push(c, c.eax);  // 00751FEC push eax
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00751FED movss [esp+0x10], xmm0
    LoadSS(c, 0, R32(0x81F828u));  // 00751FF3 movss xmm0, dword ptr [0x0081F828]
    Push(c, 0x4u);  // 00751FFB push 0x04
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00751FFD movss [esp+0x18], xmm0
    CallAt(c, R32(0x9222CCu), 0x00752009);  // 00752003 call [0x009222CC]
    c.eax = R32(0x922030u);  // 00752009 mov eax, [0x00922030]
    c.esp = c.esp + 0x8u;  // 0075200E add esp, 0x08
    if (c.eax != 0) {  // 00752013 jz 0x0075201A
        c.eax = c.eax + 0x4u;  // 00752015 add eax, 0x04
        goto loc_0075201C;  // 00752018 jmp 0x0075201C
    }
    c.eax = 0u;  // 0075201A xor eax, eax
loc_0075201C:
    c.edx = R32(c.eax);  // 0075201C mov edx, [eax]
    c.ecx = 0x781389C6u;  // 0075201E mov ecx, 0x781389C6
    Push(c, c.ecx);  // 00752023 push ecx
    Push(c, c.ecx);  // 00752024 push ecx
    c.ecx = c.esp;  // 00752025 mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 00752027 mov [esp+0x0C], esp
    W32(c.ecx, c.edx);  // 0075202B mov [ecx], edx
    CallAt(c, 0x0011E570, 0x00752032);  // 0075202D call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00752032 add esp, 0x08
loc_00752035:
    LoadSS(c, 0, R32(0x81F824u));  // 00752035 movss xmm0, dword ptr [0x0081F824]
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 0075203D movss [esp+0x08], xmm0
    LoadSS(c, 0, R32(0x81F820u));  // 00752043 movss xmm0, dword ptr [0x0081F820]
    c.eax = c.esp + 0x8u;  // 0075204B lea eax, [esp+0x08]
    Push(c, c.eax);  // 0075204F push eax
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00752050 movss [esp+0x10], xmm0
    LoadSS(c, 0, R32(0x81F81Cu));  // 00752056 movss xmm0, dword ptr [0x0081F81C]
    Push(c, 0x4u);  // 0075205E push 0x04
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00752060 movss [esp+0x18], xmm0
    CallAt(c, R32(0x9222CCu), 0x0075206C);  // 00752066 call [0x009222CC]
    c.eax = R32(0x922030u);  // 0075206C mov eax, [0x00922030]
    c.esp = c.esp + 0x8u;  // 00752071 add esp, 0x08
    if (c.eax != 0) {  // 00752076 jz 0x0075207D
        c.ecx = c.eax + 0x4u;  // 00752078 lea ecx, [eax+0x04]
        goto loc_0075207F;  // 0075207B jmp 0x0075207F
    }
    c.ecx = 0u;  // 0075207D xor ecx, ecx
loc_0075207F:
    c.eax = 0x4BEB4305u;  // 0075207F mov eax, 0x4BEB4305
    Push(c, c.eax);  // 00752084 push eax
    Push(c, c.ecx);  // 00752085 push ecx
    c.ecx = R32(c.ecx);  // 00752086 mov ecx, [ecx]
    c.eax = c.esp;  // 00752088 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 0075208A mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 0075208E mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00752095);  // 00752090 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00752095 add esp, 0x08
    Push(c, 0x83AE34u);  // 00752098 push 0x83AE34
    c.ecx = c.esp + 0x8u;  // 0075209D lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x007520A6);  // 007520A1 call 0x0011EB50
    c.edx = c.esp + 0x4u;  // 007520A6 lea edx, [esp+0x04]
    Push(c, c.edx);  // 007520AA push edx
    Push(c, 0x4u);  // 007520AB push 0x04
    W32(c.esp + 0x24u, 0x1u);  // 007520AD mov dword ptr [esp+0x24], 0x01
    CallAt(c, R32(0x9222BCu), 0x007520BB);  // 007520B5 call [0x009222BC]
    c.esp = c.esp + 0x8u;  // 007520BB add esp, 0x08
    c.ecx = c.esp + 0x4u;  // 007520BE lea ecx, [esp+0x04]
    W32(c.esp + 0x1Cu, c.esi);  // 007520C2 mov [esp+0x1C], esi
    CallAt(c, 0x0011D640, 0x007520CB);  // 007520C6 call 0x0011D640
    c.eax = R32(0x922030u);  // 007520CB mov eax, [0x00922030]
    if (c.eax != 0) {  // 007520D2 jz 0x007520D9
        c.eax = c.eax + 0x4u;  // 007520D4 add eax, 0x04
        goto loc_007520DB;  // 007520D7 jmp 0x007520DB
    }
    c.eax = 0u;  // 007520D9 xor eax, eax
loc_007520DB:
    c.esi = R32(c.eax);  // 007520DB mov esi, [eax]
    Push(c, 0xCu);  // 007520DD push 0x0C
    CallAt(c, R32(0x922928u), 0x007520E5);  // 007520DF call [0x00922928]
    c.esp = c.esp + 0x4u;  // 007520E5 add esp, 0x04
    if (c.eax != 0) {  // 007520EA jz 0x007520FE
        W32(c.eax, 0x7F5BA0u);  // 007520EC mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x74EDF0u);  // 007520F2 mov dword ptr [eax+0x04], 0x74EDF0
        W32(c.eax + 0x8u, c.esi);  // 007520F9 mov [eax+0x08], esi
        goto loc_00752100;  // 007520FC jmp 0x00752100
    }
    c.eax = 0u;  // 007520FE xor eax, eax
loc_00752100:
    Push(c, 0x0u);  // 00752100 push 0x00
    Push(c, c.eax);  // 00752102 push eax
    Push(c, c.esi);  // 00752103 push esi
    Push(c, 0x0u);  // 00752104 push 0x00
    Push(c, 0x0u);  // 00752106 push 0x00
    Push(c, 0x0u);  // 00752108 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00752110);  // 0075210A call [0x0092216C]
    c.ecx = R32(c.esp + 0x2Cu);  // 00752110 mov ecx, [esp+0x2C]
    c.esp = c.esp + 0x18u;  // 00752114 add esp, 0x18
    W32(c.fs_base, c.ecx);  // 00752117 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0075211E pop esi
    c.esp = c.esp + 0x1Cu;  // 0075211F add esp, 0x1C
    return Ret(c);  // 00752122 ret
}

// BroLvl_eiledorf_VierlingsKilledObjective_WaitNotify_752F40 (00752F40): the texts active, killed_vierling1, killed_vierling2, killed_vierling3, done; calls ScriptString_FromText, ScriptString_Release, ScrWait_NotifyName; the script interface's 0x9222B4, 0x9222D0, 0x9222CC, 0x9222C4, 0x9222BC, 0x922928, 0x92216C; an SEH frame
void BroLvl_eiledorf_VierlingsKilledObjective_WaitNotify_752F40(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00752F40 push 0xFFFFFFFF
    Push(c, 0x366BFCu);  // 00752F42 push 0x366BFC
    c.eax = R32(c.fs_base);  // 00752F47 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00752F4D push eax
    W32(c.fs_base, c.esp);  // 00752F4E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x1Cu;  // 00752F55 sub esp, 0x1C
    Push(c, c.esi);  // 00752F58 push esi
    Push(c, 0x83AECCu);  // 00752F59 push 0x83AECC
    c.ecx = c.esp + 0x8u;  // 00752F5E lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00752F67);  // 00752F62 call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 00752F67 xorps xmm0, xmm0
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 00752F6A movss [esp+0x08], xmm0
    c.eax = R32(c.esp + 0x8u);  // 00752F70 mov eax, [esp+0x08]
    W32(c.esp + 0x14u, c.eax);  // 00752F74 mov [esp+0x14], eax
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 00752F78 movss [esp+0x0C], xmm0
    c.ecx = R32(c.esp + 0xCu);  // 00752F7E mov ecx, [esp+0x0C]
    c.eax = c.esp + 0x14u;  // 00752F82 lea eax, [esp+0x14]
    Push(c, c.eax);  // 00752F86 push eax
    W32(c.esp + 0x1Cu, c.ecx);  // 00752F87 mov [esp+0x1C], ecx
    Push(c, 0x8AF174EAu);  // 00752F8B push 0x8AF174EA
    c.ecx = c.esp + 0xCu;  // 00752F90 lea ecx, [esp+0x0C]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00752F94 movss [esp+0x18], xmm0
    c.edx = R32(c.esp + 0x18u);  // 00752F9A mov edx, [esp+0x18]
    Push(c, c.ecx);  // 00752F9E push ecx
    Push(c, 0x3u);  // 00752F9F push 0x03
    W32(c.esp + 0x38u, 0x0u);  // 00752FA1 mov dword ptr [esp+0x38], 0x00
    W32(c.esp + 0x2Cu, c.edx);  // 00752FA9 mov [esp+0x2C], edx
    CallAt(c, R32(0x9222B4u), 0x00752FB3);  // 00752FAD call [0x009222B4]
    c.esi = c.esi | 0xFFFFFFFFu;  // 00752FB3 or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x10u;  // 00752FB6 add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 00752FB9 lea ecx, [esp+0x04]
    W32(c.esp + 0x28u, c.esi);  // 00752FBD mov [esp+0x28], esi
    CallAt(c, 0x0011D640, 0x00752FC6);  // 00752FC1 call 0x0011D640
    Push(c, 0x3u);  // 00752FC6 push 0x03
    CallAt(c, R32(0x9222D0u), 0x00752FCE);  // 00752FC8 call [0x009222D0]
    c.edx = R32(0x922030u);  // 00752FCE mov edx, [0x00922030]
    SetLow8(c.eax, uint32_t(R8(c.edx + 0x93Du)));  // 00752FD4 mov al, byte ptr [edx+0x93D]
    c.esp = c.esp + 0x4u;  // 00752FDA add esp, 0x04
    if ((c.eax & 0xFF) != 0) goto loc_00753043;  // 00752FDF jnz 0x00753043
    LoadSS(c, 0, R32(0x81F91Cu));  // 00752FE1 movss xmm0, dword ptr [0x0081F91C]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00752FE9 movss [esp+0x14], xmm0
    LoadSS(c, 0, R32(0x81F918u));  // 00752FEF movss xmm0, dword ptr [0x0081F918]
    c.eax = c.esp + 0x14u;  // 00752FF7 lea eax, [esp+0x14]
    Push(c, c.eax);  // 00752FFB push eax
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00752FFC movss [esp+0x1C], xmm0
    LoadSS(c, 0, R32(0x81F914u));  // 00753002 movss xmm0, dword ptr [0x0081F914]
    Push(c, 0x3u);  // 0075300A push 0x03
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0075300C movss [esp+0x24], xmm0
    CallAt(c, R32(0x9222CCu), 0x00753018);  // 00753012 call [0x009222CC]
    c.eax = R32(0x922030u);  // 00753018 mov eax, [0x00922030]
    c.esp = c.esp + 0x8u;  // 0075301D add esp, 0x08
    if (c.eax != 0) {  // 00753022 jz 0x00753029
        c.eax = c.eax + 0x4u;  // 00753024 add eax, 0x04
        goto loc_0075302B;  // 00753027 jmp 0x0075302B
    }
    c.eax = 0u;  // 00753029 xor eax, eax
loc_0075302B:
    c.edx = R32(c.eax);  // 0075302B mov edx, [eax]
    Push(c, 0x81ED68u);  // 0075302D push 0x81ED68
    Push(c, c.ecx);  // 00753032 push ecx
    c.ecx = c.esp;  // 00753033 mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 00753035 mov [esp+0x0C], esp
    W32(c.ecx, c.edx);  // 00753039 mov [ecx], edx
    CallAt(c, 0x0011E750, 0x00753040);  // 0075303B call 0x0011E750
    c.esp = c.esp + 0x8u;  // 00753040 add esp, 0x08
loc_00753043:
    c.eax = R32(0x922030u);  // 00753043 mov eax, [0x00922030]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x9A0u)));  // 00753048 mov cl, byte ptr [eax+0x9A0]
    if ((c.ecx & 0xFF) != 0) goto loc_007530B4;  // 00753050 jnz 0x007530B4
    LoadSS(c, 0, R32(0x81F910u));  // 00753052 movss xmm0, dword ptr [0x0081F910]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 0075305A movss [esp+0x14], xmm0
    LoadSS(c, 0, R32(0x81F90Cu));  // 00753060 movss xmm0, dword ptr [0x0081F90C]
    c.ecx = c.esp + 0x14u;  // 00753068 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0075306C push ecx
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0075306D movss [esp+0x1C], xmm0
    LoadSS(c, 0, R32(0x81F908u));  // 00753073 movss xmm0, dword ptr [0x0081F908]
    Push(c, 0x3u);  // 0075307B push 0x03
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0075307D movss [esp+0x24], xmm0
    CallAt(c, R32(0x9222CCu), 0x00753089);  // 00753083 call [0x009222CC]
    c.eax = R32(0x922030u);  // 00753089 mov eax, [0x00922030]
    c.esp = c.esp + 0x8u;  // 0075308E add esp, 0x08
    if (c.eax != 0) {  // 00753093 jz 0x0075309A
        c.eax = c.eax + 0x4u;  // 00753095 add eax, 0x04
        goto loc_0075309C;  // 00753098 jmp 0x0075309C
    }
    c.eax = 0u;  // 0075309A xor eax, eax
loc_0075309C:
    c.edx = R32(c.eax);  // 0075309C mov edx, [eax]
    Push(c, 0x81F154u);  // 0075309E push 0x81F154
    Push(c, c.ecx);  // 007530A3 push ecx
    c.ecx = c.esp;  // 007530A4 mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 007530A6 mov [esp+0x0C], esp
    W32(c.ecx, c.edx);  // 007530AA mov [ecx], edx
    CallAt(c, 0x0011E750, 0x007530B1);  // 007530AC call 0x0011E750
    c.esp = c.esp + 0x8u;  // 007530B1 add esp, 0x08
loc_007530B4:
    c.eax = R32(0x922030u);  // 007530B4 mov eax, [0x00922030]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x89Cu)));  // 007530B9 mov cl, byte ptr [eax+0x89C]
    if ((c.ecx & 0xFF) != 0) goto loc_00753125;  // 007530C1 jnz 0x00753125
    LoadSS(c, 0, R32(0x81F904u));  // 007530C3 movss xmm0, dword ptr [0x0081F904]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 007530CB movss [esp+0x14], xmm0
    LoadSS(c, 0, R32(0x81F900u));  // 007530D1 movss xmm0, dword ptr [0x0081F900]
    c.ecx = c.esp + 0x14u;  // 007530D9 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 007530DD push ecx
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 007530DE movss [esp+0x1C], xmm0
    LoadSS(c, 0, R32(0x81F8FCu));  // 007530E4 movss xmm0, dword ptr [0x0081F8FC]
    Push(c, 0x3u);  // 007530EC push 0x03
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 007530EE movss [esp+0x24], xmm0
    CallAt(c, R32(0x9222CCu), 0x007530FA);  // 007530F4 call [0x009222CC]
    c.eax = R32(0x922030u);  // 007530FA mov eax, [0x00922030]
    c.esp = c.esp + 0x8u;  // 007530FF add esp, 0x08
    if (c.eax != 0) {  // 00753104 jz 0x0075310B
        c.eax = c.eax + 0x4u;  // 00753106 add eax, 0x04
        goto loc_0075310D;  // 00753109 jmp 0x0075310D
    }
    c.eax = 0u;  // 0075310B xor eax, eax
loc_0075310D:
    c.edx = R32(c.eax);  // 0075310D mov edx, [eax]
    Push(c, 0x81F1B0u);  // 0075310F push 0x81F1B0
    Push(c, c.ecx);  // 00753114 push ecx
    c.ecx = c.esp;  // 00753115 mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 00753117 mov [esp+0x0C], esp
    W32(c.ecx, c.edx);  // 0075311B mov [ecx], edx
    CallAt(c, 0x0011E750, 0x00753122);  // 0075311D call 0x0011E750
    c.esp = c.esp + 0x8u;  // 00753122 add esp, 0x08
loc_00753125:
    Push(c, 0x0u);  // 00753125 push 0x00
    Push(c, 0x8AF174EAu);  // 00753127 push 0x8AF174EA
    Push(c, 0x3u);  // 0075312C push 0x03
    CallAt(c, R32(0x9222C4u), 0x00753134);  // 0075312E call [0x009222C4]
    c.esp = c.esp + 0xCu;  // 00753134 add esp, 0x0C
    Push(c, 0x83AE34u);  // 00753137 push 0x83AE34
    c.ecx = c.esp + 0x8u;  // 0075313C lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00753145);  // 00753140 call 0x0011EB50
    c.eax = c.esp + 0x4u;  // 00753145 lea eax, [esp+0x04]
    Push(c, c.eax);  // 00753149 push eax
    Push(c, 0x3u);  // 0075314A push 0x03
    W32(c.esp + 0x30u, 0x1u);  // 0075314C mov dword ptr [esp+0x30], 0x01
    CallAt(c, R32(0x9222BCu), 0x0075315A);  // 00753154 call [0x009222BC]
    c.esp = c.esp + 0x8u;  // 0075315A add esp, 0x08
    c.ecx = c.esp + 0x4u;  // 0075315D lea ecx, [esp+0x04]
    W32(c.esp + 0x28u, c.esi);  // 00753161 mov [esp+0x28], esi
    CallAt(c, 0x0011D640, 0x0075316A);  // 00753165 call 0x0011D640
    c.eax = R32(0x922030u);  // 0075316A mov eax, [0x00922030]
    if (c.eax != 0) {  // 00753171 jz 0x00753178
        c.eax = c.eax + 0x4u;  // 00753173 add eax, 0x04
        goto loc_0075317A;  // 00753176 jmp 0x0075317A
    }
    c.eax = 0u;  // 00753178 xor eax, eax
loc_0075317A:
    c.esi = R32(c.eax);  // 0075317A mov esi, [eax]
    Push(c, 0xCu);  // 0075317C push 0x0C
    CallAt(c, R32(0x922928u), 0x00753184);  // 0075317E call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00753184 add esp, 0x04
    if (c.eax != 0) {  // 00753189 jz 0x0075319D
        W32(c.eax, 0x7F5BA0u);  // 0075318B mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x751EF0u);  // 00753191 mov dword ptr [eax+0x04], 0x751EF0
        W32(c.eax + 0x8u, c.esi);  // 00753198 mov [eax+0x08], esi
        goto loc_0075319F;  // 0075319B jmp 0x0075319F
    }
    c.eax = 0u;  // 0075319D xor eax, eax
loc_0075319F:
    Push(c, 0x0u);  // 0075319F push 0x00
    Push(c, c.eax);  // 007531A1 push eax
    Push(c, c.esi);  // 007531A2 push esi
    Push(c, 0x0u);  // 007531A3 push 0x00
    Push(c, 0x0u);  // 007531A5 push 0x00
    Push(c, 0x0u);  // 007531A7 push 0x00
    CallAt(c, R32(0x92216Cu), 0x007531AF);  // 007531A9 call [0x0092216C]
    c.ecx = R32(c.esp + 0x38u);  // 007531AF mov ecx, [esp+0x38]
    c.esp = c.esp + 0x18u;  // 007531B3 add esp, 0x18
    W32(c.fs_base, c.ecx);  // 007531B6 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 007531BD pop esi
    c.esp = c.esp + 0x28u;  // 007531BE add esp, 0x28
    return Ret(c);  // 007531C1 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00740960) { decomp::BroLvl_eiledorf_SetupTrenchTriggers_WaitOnObject_740960(ctx); }
DECOMP_FUNC(007423F0) { decomp::BroLvl_eiledorf_BoatDronePositions_WaitLoop_7423F0(ctx); }
DECOMP_FUNC(00743610) { decomp::BroLvl_eiledorf_Event4RallyArea_Wait_743610(ctx); }
DECOMP_FUNC(007460E0) { decomp::BroLvl_eiledorf__sherman_proximity_trigger_RunOn_7460E0(ctx); }
DECOMP_FUNC(007478E0) { decomp::BroLvl_eiledorf_FlakvierlingExplode_Wait_7478E0(ctx); }
DECOMP_FUNC(00748980) { decomp::BroLvl_eiledorf_WaterMortarImpacts_WaitLoop_748980(ctx); }
DECOMP_FUNC(00749230) { decomp::BroLvl_eiledorf_WaitTill_749230(ctx); }
DECOMP_FUNC(0074F270) { decomp::BroLvl_eiledorf_WaitTill_74F270(ctx); }
DECOMP_FUNC(00751EF0) { decomp::BroLvl_eiledorf_WaitTill_751EF0(ctx); }
DECOMP_FUNC(00752F40) { decomp::BroLvl_eiledorf_VierlingsKilledObjective_WaitNotify_752F40(ctx); }
