// script / ORAN mission section, agent 2 round 37: oran level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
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

// BroLvl_oran_AttachNotebook (0046A340): calls Scr_WaitTill, the script interface's GScr_FindZone ("oran_Cutscene", "p_lvl_notebook"), the script interface's GScr_DetachEx, Scr_WaitTill, the script interface's GScr_Attach ("p_lvl_notebook"); sets to 1 the bytes +0x20, +0x1C of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_oran_AttachNotebook(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0046A340 push 0xFFFFFFFF
    Push(c, 0x33F3E5u);  // 0046A342 push 0x33F3E5
    c.eax = R32(c.fs_base);  // 0046A347 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0046A34D push eax
    W32(c.fs_base, c.esp);  // 0046A34E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 0046A355 sub esp, 0x14
    c.eax = 0xC57B8808u;  // 0046A358 mov eax, 0xC57B8808
    Push(c, c.eax);  // 0046A35D push eax
    Push(c, c.ecx);  // 0046A35E push ecx
    c.ecx = R32(0x921D04u);  // 0046A35F mov ecx, [0x00921D04]
    c.edx = R32(c.ecx + 0x84Cu);  // 0046A365 mov edx, [ecx+0x84C]
    c.eax = c.esp;  // 0046A36B mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 0046A36D mov [esp+0x10], esp
    W32(c.eax, c.edx);  // 0046A371 mov [eax], edx
    CallAt(c, 0x0011E570, 0x0046A378);  // 0046A373 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0046A378 add esp, 0x08
    Push(c, 0x7F9000u);  // 0046A37B push 0x7F9000
    c.ecx = c.esp + 0xCu;  // 0046A380 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0046A389);  // 0046A384 call 0x0011EB50
    Push(c, 0x7F644Cu);  // 0046A389 push 0x7F644C
    c.ecx = c.esp + 0x8u;  // 0046A38E lea ecx, [esp+0x08]
    W32(c.esp + 0x20u, 0x0u);  // 0046A392 mov dword ptr [esp+0x20], 0x00
    CallAt(c, 0x0011EB50, 0x0046A39F);  // 0046A39A call 0x0011EB50
    Push(c, 0x7F8FF0u);  // 0046A39F push 0x7F8FF0
    c.ecx = c.esp + 0x4u;  // 0046A3A4 lea ecx, [esp+0x04]
    W8(c.esp + 0x20u, uint8_t(0x1u));  // 0046A3A8 mov byte ptr [esp+0x20], 0x01
    CallAt(c, 0x0011EB50, 0x0046A3B2);  // 0046A3AD call 0x0011EB50
    c.eax = c.esp + 0x8u;  // 0046A3B2 lea eax, [esp+0x08]
    Push(c, c.eax);  // 0046A3B6 push eax
    W8(c.esp + 0x20u, uint8_t(0x2u));  // 0046A3B7 mov byte ptr [esp+0x20], 0x02
    CallAt(c, R32(0x922494u), 0x0046A3C2);  // 0046A3BC call [0x00922494]
    c.ecx = R32(0x921D04u);  // 0046A3C2 mov ecx, [0x00921D04]
    c.ecx = R32(c.ecx + 0x84Cu);  // 0046A3C8 mov ecx, [ecx+0x84C]
    Push(c, c.eax);  // 0046A3CE push eax
    c.edx = c.esp + 0xCu;  // 0046A3CF lea edx, [esp+0x0C]
    Push(c, c.edx);  // 0046A3D3 push edx
    c.eax = c.esp + 0xCu;  // 0046A3D4 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 0046A3D8 push eax
    Push(c, c.ecx);  // 0046A3D9 push ecx
    CallAt(c, R32(0x9224D0u), 0x0046A3E0);  // 0046A3DA call [0x009224D0]
    c.esp = c.esp + 0x14u;  // 0046A3E0 add esp, 0x14
    c.ecx = c.esp;  // 0046A3E3 lea ecx, [esp]
    W8(c.esp + 0x1Cu, uint8_t(0x1u));  // 0046A3E6 mov byte ptr [esp+0x1C], 0x01
    CallAt(c, 0x0011D640, 0x0046A3F0);  // 0046A3EB call 0x0011D640
    c.ecx = c.esp + 0x4u;  // 0046A3F0 lea ecx, [esp+0x04]
    W8(c.esp + 0x1Cu, uint8_t(0x0u));  // 0046A3F4 mov byte ptr [esp+0x1C], 0x00
    CallAt(c, 0x0011D640, 0x0046A3FE);  // 0046A3F9 call 0x0011D640
    c.ecx = c.esp + 0x8u;  // 0046A3FE lea ecx, [esp+0x08]
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 0046A402 mov dword ptr [esp+0x1C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0046A40F);  // 0046A40A call 0x0011D640
    c.eax = 0xCE6B8808u;  // 0046A40F mov eax, 0xCE6B8808
    Push(c, c.eax);  // 0046A414 push eax
    Push(c, c.ecx);  // 0046A415 push ecx
    c.ecx = R32(0x921D04u);  // 0046A416 mov ecx, [0x00921D04]
    c.edx = R32(c.ecx + 0x84Cu);  // 0046A41C mov edx, [ecx+0x84C]
    c.eax = c.esp;  // 0046A422 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 0046A424 mov [esp+0x10], esp
    W32(c.eax, c.edx);  // 0046A428 mov [eax], edx
    CallAt(c, 0x0011E570, 0x0046A42F);  // 0046A42A call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0046A42F add esp, 0x08
    Push(c, 0x7F644Cu);  // 0046A432 push 0x7F644C
    c.ecx = c.esp + 0x14u;  // 0046A437 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0046A440);  // 0046A43B call 0x0011EB50
    Push(c, 0x7F8FF0u);  // 0046A440 push 0x7F8FF0
    c.ecx = c.esp + 0x10u;  // 0046A445 lea ecx, [esp+0x10]
    W32(c.esp + 0x20u, 0x3u);  // 0046A449 mov dword ptr [esp+0x20], 0x03
    CallAt(c, 0x0011EB50, 0x0046A456);  // 0046A451 call 0x0011EB50
    c.eax = R32(0x921D04u);  // 0046A456 mov eax, [0x00921D04]
    c.eax = R32(c.eax + 0x84Cu);  // 0046A45B mov eax, [eax+0x84C]
    c.ecx = c.esp + 0x10u;  // 0046A461 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0046A465 push ecx
    c.edx = c.esp + 0x10u;  // 0046A466 lea edx, [esp+0x10]
    Push(c, c.edx);  // 0046A46A push edx
    Push(c, c.eax);  // 0046A46B push eax
    W8(c.esp + 0x28u, uint8_t(0x4u));  // 0046A46C mov byte ptr [esp+0x28], 0x04
    CallAt(c, R32(0x9224D8u), 0x0046A477);  // 0046A471 call [0x009224D8]
    c.esp = c.esp + 0xCu;  // 0046A477 add esp, 0x0C
    c.ecx = c.esp + 0xCu;  // 0046A47A lea ecx, [esp+0x0C]
    W8(c.esp + 0x1Cu, uint8_t(0x3u));  // 0046A47E mov byte ptr [esp+0x1C], 0x03
    CallAt(c, 0x0011D640, 0x0046A488);  // 0046A483 call 0x0011D640
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 0046A488 mov dword ptr [esp+0x1C], 0xFFFFFFFF
    c.ecx = c.esp + 0x10u;  // 0046A490 lea ecx, [esp+0x10]
    CallAt(c, 0x0011D640, 0x0046A499);  // 0046A494 call 0x0011D640
    c.ecx = R32(c.esp + 0x14u);  // 0046A499 mov ecx, [esp+0x14]
    W32(c.fs_base, c.ecx);  // 0046A49D mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x20u;  // 0046A4A4 add esp, 0x20
    return Ret(c);  // 0046A4A7 ret
}

// BroLvl_oran_SetCutsceneModels_2 (0046A530): calls the script interface's GScr_FindZone ("oran_Cutscene"), the script interface's GameApi_SetFloat34AndBump, Scr_WaitOnObject, the script interface's GScr_SetModel ("c_hawkafr1_lod0"), the script interface's GScr_SetModel ("c_brookafr1_lod0"), the script interface's GScr_SetModel ("c_kellyafr1_lod0"), the script interface's GScr_SetModel ("c_vicafr1_lod0"); in an SEH frame, its script strings released
void BroLvl_oran_SetCutsceneModels_2(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0046A530 push 0xFFFFFFFF
    Push(c, 0x33F429u);  // 0046A532 push 0x33F429
    c.eax = R32(c.fs_base);  // 0046A537 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0046A53D push eax
    W32(c.fs_base, c.esp);  // 0046A53E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 0046A545 sub esp, 0x08
    Push(c, c.esi);  // 0046A548 push esi
    Push(c, c.edi);  // 0046A549 push edi
    Push(c, 0x7F9000u);  // 0046A54A push 0x7F9000
    c.ecx = c.esp + 0xCu;  // 0046A54F lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0046A558);  // 0046A553 call 0x0011EB50
    c.eax = c.esp + 0x8u;  // 0046A558 lea eax, [esp+0x08]
    Push(c, c.eax);  // 0046A55C push eax
    W32(c.esp + 0x1Cu, 0x0u);  // 0046A55D mov dword ptr [esp+0x1C], 0x00
    CallAt(c, R32(0x922494u), 0x0046A56B);  // 0046A565 call [0x00922494]
    c.edi = c.edi | 0xFFFFFFFFu;  // 0046A56B or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x4u;  // 0046A56E add esp, 0x04
    c.ecx = c.esp + 0x8u;  // 0046A571 lea ecx, [esp+0x08]
    c.esi = c.eax;  // 0046A575 mov esi, eax
    W32(c.esp + 0x18u, c.edi);  // 0046A577 mov [esp+0x18], edi
    CallAt(c, 0x0011D640, 0x0046A580);  // 0046A57B call 0x0011D640
    Push(c, 0x0u);  // 0046A580 push 0x00
    Push(c, c.esi);  // 0046A582 push esi
    CallAt(c, R32(0x9224A4u), 0x0046A589);  // 0046A583 call [0x009224A4]
    Push(c, c.esi);  // 0046A589 push esi
    CallAt(c, 0x0011E780, 0x0046A58F);  // 0046A58A call 0x0011E780
    c.esp = c.esp + 0xCu;  // 0046A58F add esp, 0x0C
    Push(c, 0x7F9048u);  // 0046A592 push 0x7F9048
    c.ecx = c.esp + 0xCu;  // 0046A597 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0046A5A0);  // 0046A59B call 0x0011EB50
    c.ecx = R32(0x921D04u);  // 0046A5A0 mov ecx, [0x00921D04]
    c.eax = R32(c.ecx + 0x85Cu);  // 0046A5A6 mov eax, [ecx+0x85C]
    Push(c, c.esi);  // 0046A5AC push esi
    c.edx = c.esp + 0xCu;  // 0046A5AD lea edx, [esp+0x0C]
    Push(c, c.edx);  // 0046A5B1 push edx
    Push(c, c.eax);  // 0046A5B2 push eax
    W32(c.esp + 0x24u, 0x1u);  // 0046A5B3 mov dword ptr [esp+0x24], 0x01
    CallAt(c, R32(0x922548u), 0x0046A5C1);  // 0046A5BB call [0x00922548]
    c.esp = c.esp + 0xCu;  // 0046A5C1 add esp, 0x0C
    c.ecx = c.esp + 0x8u;  // 0046A5C4 lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, c.edi);  // 0046A5C8 mov [esp+0x18], edi
    CallAt(c, 0x0011D640, 0x0046A5D1);  // 0046A5CC call 0x0011D640
    Push(c, 0x7F9034u);  // 0046A5D1 push 0x7F9034
    c.ecx = c.esp + 0xCu;  // 0046A5D6 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0046A5DF);  // 0046A5DA call 0x0011EB50
    c.eax = R32(0x921D04u);  // 0046A5DF mov eax, [0x00921D04]
    c.eax = R32(c.eax + 0x850u);  // 0046A5E4 mov eax, [eax+0x850]
    Push(c, c.esi);  // 0046A5EA push esi
    c.ecx = c.esp + 0xCu;  // 0046A5EB lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0046A5EF push ecx
    Push(c, c.eax);  // 0046A5F0 push eax
    W32(c.esp + 0x24u, 0x2u);  // 0046A5F1 mov dword ptr [esp+0x24], 0x02
    CallAt(c, R32(0x922548u), 0x0046A5FF);  // 0046A5F9 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 0046A5FF add esp, 0x0C
    c.ecx = c.esp + 0x8u;  // 0046A602 lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, c.edi);  // 0046A606 mov [esp+0x18], edi
    CallAt(c, 0x0011D640, 0x0046A60F);  // 0046A60A call 0x0011D640
    Push(c, 0x7F9020u);  // 0046A60F push 0x7F9020
    c.ecx = c.esp + 0xCu;  // 0046A614 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0046A61D);  // 0046A618 call 0x0011EB50
    c.edx = R32(0x921D04u);  // 0046A61D mov edx, [0x00921D04]
    c.eax = R32(c.edx + 0x84Cu);  // 0046A623 mov eax, [edx+0x84C]
    Push(c, c.esi);  // 0046A629 push esi
    c.ecx = c.esp + 0xCu;  // 0046A62A lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0046A62E push ecx
    Push(c, c.eax);  // 0046A62F push eax
    W32(c.esp + 0x24u, 0x3u);  // 0046A630 mov dword ptr [esp+0x24], 0x03
    CallAt(c, R32(0x922548u), 0x0046A63E);  // 0046A638 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 0046A63E add esp, 0x0C
    c.ecx = c.esp + 0x8u;  // 0046A641 lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, c.edi);  // 0046A645 mov [esp+0x18], edi
    CallAt(c, 0x0011D640, 0x0046A64E);  // 0046A649 call 0x0011D640
    Push(c, 0x7F9010u);  // 0046A64E push 0x7F9010
    c.ecx = c.esp + 0x10u;  // 0046A653 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0046A65C);  // 0046A657 call 0x0011EB50
    c.edx = R32(0x921D04u);  // 0046A65C mov edx, [0x00921D04]
    c.eax = R32(c.edx + 0x948u);  // 0046A662 mov eax, [edx+0x948]
    Push(c, c.esi);  // 0046A668 push esi
    c.ecx = c.esp + 0x10u;  // 0046A669 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0046A66D push ecx
    W32(c.esp + 0x20u, 0x4u);  // 0046A66E mov dword ptr [esp+0x20], 0x04
    Push(c, c.eax);  // 0046A676 push eax
    CallAt(c, R32(0x922548u), 0x0046A67D);  // 0046A677 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 0046A67D add esp, 0x0C
    c.ecx = c.esp + 0xCu;  // 0046A680 lea ecx, [esp+0x0C]
    W32(c.esp + 0x18u, c.edi);  // 0046A684 mov [esp+0x18], edi
    CallAt(c, 0x0011D640, 0x0046A68D);  // 0046A688 call 0x0011D640
    c.ecx = R32(c.esp + 0x10u);  // 0046A68D mov ecx, [esp+0x10]
    c.edi = Pop(c);  // 0046A691 pop edi
    c.esi = Pop(c);  // 0046A692 pop esi
    W32(c.fs_base, c.ecx);  // 0046A693 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 0046A69A add esp, 0x14
    return Ret(c);  // 0046A69D ret
}

// BroLvl_oran_EndOn_Wait_Spit_By_1 (0046BAA0): calls the script interface's Scr_EndOn, Scr_Wait, the script interface's ScrEnt_GetOrigin (2 times), the script interface's Scr_Distance, the script interface's Scr_RandomInt, the script interface's GScr_PlaySound ("Spit_By_1"), the script interface's GScr_PlaySound ("Spit_By_3"), the script interface's GScr_PlaySound ("Spit_By_2"), Scr_Wait; in an SEH frame, its script strings released
void BroLvl_oran_EndOn_Wait_Spit_By_1(X86Context& c) {
    double da = 0, db = 0;
    c.eax = R32(c.fs_base);  // 0046BAA0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0046BAA6 push 0xFFFFFFFF
    Push(c, 0x33F5B7u);  // 0046BAA8 push 0x33F5B7
    Push(c, c.eax);  // 0046BAAD push eax
    W32(c.fs_base, c.esp);  // 0046BAAE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x38u;  // 0046BAB5 sub esp, 0x38
    Push(c, c.esi);  // 0046BAB8 push esi
    c.esi = R32(c.esp + 0x4Cu);  // 0046BAB9 mov esi, [esp+0x4C]
    Push(c, 0x710AFFEFu);  // 0046BABD push 0x710AFFEF
    Push(c, c.esi);  // 0046BAC2 push esi
    CallAt(c, R32(0x922188u), 0x0046BAC9);  // 0046BAC3 call [0x00922188]
    c.esp = c.esp + 0x8u;  // 0046BAC9 add esp, 0x08
    c.esp = c.esp;  // 0046BACC lea esp, [esp]
loc_0046BAD0:
    Push(c, 0x3E800000u);  // 0046BAD0 push 0x3E800000
    CallAt(c, 0x0011E4F0, 0x0046BADA);  // 0046BAD5 call 0x0011E4F0
    c.eax = R32(0x921D1Cu);  // 0046BADA mov eax, [0x00921D1C]
    Push(c, c.eax);  // 0046BADF push eax
    c.ecx = c.esp + 0x2Cu;  // 0046BAE0 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 0046BAE4 push ecx
    CallAt(c, R32(0x922B20u), 0x0046BAEB);  // 0046BAE5 call [0x00922B20]
    c.edx = R32(c.eax);  // 0046BAEB mov edx, [eax]
    W32(c.esp + 0x18u, c.edx);  // 0046BAED mov [esp+0x18], edx
    c.ecx = R32(c.eax + 0x4u);  // 0046BAF1 mov ecx, [eax+0x04]
    W32(c.esp + 0x1Cu, c.ecx);  // 0046BAF4 mov [esp+0x1C], ecx
    c.edx = R32(c.eax + 0x8u);  // 0046BAF8 mov edx, [eax+0x08]
    c.eax = c.esp + 0x3Cu;  // 0046BAFB lea eax, [esp+0x3C]
    Push(c, c.esi);  // 0046BAFF push esi
    Push(c, c.eax);  // 0046BB00 push eax
    W32(c.esp + 0x28u, c.edx);  // 0046BB01 mov [esp+0x28], edx
    CallAt(c, R32(0x922B20u), 0x0046BB0B);  // 0046BB05 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0046BB0B mov ecx, [eax]
    W32(c.esp + 0x2Cu, c.ecx);  // 0046BB0D mov [esp+0x2C], ecx
    c.edx = R32(c.eax + 0x4u);  // 0046BB11 mov edx, [eax+0x04]
    W32(c.esp + 0x30u, c.edx);  // 0046BB14 mov [esp+0x30], edx
    c.eax = R32(c.eax + 0x8u);  // 0046BB18 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x20u;  // 0046BB1B lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0046BB1F push ecx
    c.edx = c.esp + 0x30u;  // 0046BB20 lea edx, [esp+0x30]
    Push(c, c.edx);  // 0046BB24 push edx
    W32(c.esp + 0x3Cu, c.eax);  // 0046BB25 mov [esp+0x3C], eax
    CallAt(c, R32(0x922268u), 0x0046BB2F);  // 0046BB29 call [0x00922268]
    x87_push(c, double(F(0x7F9148u)));  // 0046BB2F fld [0x007F9148]
    c.esp = c.esp + 0x1Cu;  // 0046BB35 add esp, 0x1C
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 0046BB38 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0046BB3A fstp st0
    if (!(da > db)) goto loc_0046BAD0;  // 0046BB3C jbe 0x0046BAD0
    Push(c, 0x3u);  // 0046BB3E push 0x03
    CallAt(c, R32(0x92222Cu), 0x0046BB46);  // 0046BB40 call [0x0092222C]
    c.esp = c.esp + 0x4u;  // 0046BB46 add esp, 0x04
    c.eax = c.eax - 1u;  // 0046BB49 dec eax
    if (c.eax != 0) {  // 0046BB4A jz 0x0046BBAB
        c.eax = c.eax - 1u;  // 0046BB4C dec eax
        if (c.eax != 0) {  // 0046BB4D jz 0x0046BB7D
            Push(c, 0x7F913Cu);  // 0046BB4F push 0x7F913C
            c.ecx = c.esp + 0x50u;  // 0046BB54 lea ecx, [esp+0x50]
            CallAt(c, 0x0011EB50, 0x0046BB5D);  // 0046BB58 call 0x0011EB50
            Push(c, 0x0u);  // 0046BB5D push 0x00
            Push(c, 0x0u);  // 0046BB5F push 0x00
            Push(c, 0x0u);  // 0046BB61 push 0x00
            c.eax = c.esp + 0x58u;  // 0046BB63 lea eax, [esp+0x58]
            Push(c, c.eax);  // 0046BB67 push eax
            Push(c, c.esi);  // 0046BB68 push esi
            W32(c.esp + 0x58u, 0x0u);  // 0046BB69 mov dword ptr [esp+0x58], 0x00
            CallAt(c, R32(0x9221DCu), 0x0046BB77);  // 0046BB71 call [0x009221DC]
            c.ecx = c.esp + 0x60u;  // 0046BB77 lea ecx, [esp+0x60]
            goto loc_0046BBD7;  // 0046BB7B jmp 0x0046BBD7
        }
        Push(c, 0x7F9130u);  // 0046BB7D push 0x7F9130
        c.ecx = c.esp + 0x8u;  // 0046BB82 lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x0046BB8B);  // 0046BB86 call 0x0011EB50
        Push(c, 0x0u);  // 0046BB8B push 0x00
        Push(c, 0x0u);  // 0046BB8D push 0x00
        Push(c, 0x0u);  // 0046BB8F push 0x00
        c.ecx = c.esp + 0x10u;  // 0046BB91 lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 0046BB95 push ecx
        Push(c, c.esi);  // 0046BB96 push esi
        W32(c.esp + 0x58u, 0x2u);  // 0046BB97 mov dword ptr [esp+0x58], 0x02
        CallAt(c, R32(0x9221DCu), 0x0046BBA5);  // 0046BB9F call [0x009221DC]
        c.ecx = c.esp + 0x18u;  // 0046BBA5 lea ecx, [esp+0x18]
        goto loc_0046BBD7;  // 0046BBA9 jmp 0x0046BBD7
    }
    Push(c, 0x7F9124u);  // 0046BBAB push 0x7F9124
    c.ecx = c.esp + 0xCu;  // 0046BBB0 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0046BBB9);  // 0046BBB4 call 0x0011EB50
    Push(c, 0x0u);  // 0046BBB9 push 0x00
    Push(c, 0x0u);  // 0046BBBB push 0x00
    Push(c, 0x0u);  // 0046BBBD push 0x00
    c.edx = c.esp + 0x14u;  // 0046BBBF lea edx, [esp+0x14]
    Push(c, c.edx);  // 0046BBC3 push edx
    Push(c, c.esi);  // 0046BBC4 push esi
    W32(c.esp + 0x58u, 0x1u);  // 0046BBC5 mov dword ptr [esp+0x58], 0x01
    CallAt(c, R32(0x9221DCu), 0x0046BBD3);  // 0046BBCD call [0x009221DC]
    c.ecx = c.esp + 0x1Cu;  // 0046BBD3 lea ecx, [esp+0x1C]
loc_0046BBD7:
    c.esp = c.esp + 0x14u;  // 0046BBD7 add esp, 0x14
    W32(c.esp + 0x44u, 0xFFFFFFFFu);  // 0046BBDA mov dword ptr [esp+0x44], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0046BBE7);  // 0046BBE2 call 0x0011D640
    Push(c, 0x40800000u);  // 0046BBE7 push 0x40800000
    CallAt(c, 0x0011E4F0, 0x0046BBF1);  // 0046BBEC call 0x0011E4F0
    c.ecx = R32(c.esp + 0x40u);  // 0046BBF1 mov ecx, [esp+0x40]
    c.esp = c.esp + 0x4u;  // 0046BBF5 add esp, 0x04
    W32(c.fs_base, c.ecx);  // 0046BBF8 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0046BBFF pop esi
    c.esp = c.esp + 0x44u;  // 0046BC00 add esp, 0x44
    return Ret(c);  // 0046BC03 ret
}

// BroLvl_oran_EndOn_GetOrigin (0046C0C0): calls the script interface's Scr_EndOn (2 times), the script interface's 0x170E0, the script interface's ScrEnt_GetOrigin (2 times), the script interface's Scr_DistanceSquared, Scr_Wait, the script interface's ScrEnt_GetOrigin, the script interface's GScr_Earthquake, Scr_Wait
void BroLvl_oran_EndOn_GetOrigin(X86Context& c) {
    double da = 0, db = 0;
    c.esp = c.esp - 0x48u;  // 0046C0C0 sub esp, 0x48
    Push(c, c.esi);  // 0046C0C3 push esi
    c.esi = R32(c.esp + 0x50u);  // 0046C0C4 mov esi, [esp+0x50]
    Push(c, c.edi);  // 0046C0C8 push edi
    Push(c, 0x6730AE8u);  // 0046C0C9 push 0x6730AE8
    Push(c, c.esi);  // 0046C0CE push esi
    CallAt(c, R32(0x922188u), 0x0046C0D5);  // 0046C0CF call [0x00922188]
    Push(c, 0x22A5E972u);  // 0046C0D5 push 0x22A5E972
    Push(c, c.esi);  // 0046C0DA push esi
    CallAt(c, R32(0x922188u), 0x0046C0E1);  // 0046C0DB call [0x00922188]
    c.edi = R32(c.esp + 0x68u);  // 0046C0E1 mov edi, [esp+0x68]
    c.esp = c.esp + 0x10u;  // 0046C0E5 add esp, 0x10
loc_0046C0E8:
    Push(c, c.esi);  // 0046C0E8 push esi
    CallAt(c, R32(0x922B38u), 0x0046C0EF);  // 0046C0E9 call [0x00922B38]
    x87_push(c, double(F(0x83EBA8u)));  // 0046C0EF fld [0x0083EBA8]
    c.esp = c.esp + 0x4u;  // 0046C0F5 add esp, 0x04
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 0046C0F8 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0046C0FA fstp st0
    if (da > db) {  // 0046C0FC jbe 0x0046C105
        c.eax = 0x1u;  // 0046C0FE mov eax, 0x01
        goto loc_0046C107;  // 0046C103 jmp 0x0046C107
    }
    c.eax = 0u;  // 0046C105 xor eax, eax
loc_0046C107:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0046C107 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 0046C112 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0046C19C;  // 0046C116 jp 0x0046C19C
    c.eax = R32(0x921D1Cu);  // 0046C11C mov eax, [0x00921D1C]
    Push(c, c.eax);  // 0046C121 push eax
    c.ecx = c.esp + 0x30u;  // 0046C122 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 0046C126 push ecx
    CallAt(c, R32(0x922B20u), 0x0046C12D);  // 0046C127 call [0x00922B20]
    c.edx = R32(c.eax);  // 0046C12D mov edx, [eax]
    W32(c.esp + 0x10u, c.edx);  // 0046C12F mov [esp+0x10], edx
    c.ecx = R32(c.eax + 0x4u);  // 0046C133 mov ecx, [eax+0x04]
    W32(c.esp + 0x14u, c.ecx);  // 0046C136 mov [esp+0x14], ecx
    c.edx = R32(c.eax + 0x8u);  // 0046C13A mov edx, [eax+0x08]
    c.eax = c.esp + 0x40u;  // 0046C13D lea eax, [esp+0x40]
    Push(c, c.esi);  // 0046C141 push esi
    Push(c, c.eax);  // 0046C142 push eax
    W32(c.esp + 0x20u, c.edx);  // 0046C143 mov [esp+0x20], edx
    CallAt(c, R32(0x922B20u), 0x0046C14D);  // 0046C147 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0046C14D mov ecx, [eax]
    W32(c.esp + 0x24u, c.ecx);  // 0046C14F mov [esp+0x24], ecx
    c.edx = R32(c.eax + 0x4u);  // 0046C153 mov edx, [eax+0x04]
    W32(c.esp + 0x28u, c.edx);  // 0046C156 mov [esp+0x28], edx
    c.eax = R32(c.eax + 0x8u);  // 0046C15A mov eax, [eax+0x08]
    c.ecx = c.esp + 0x18u;  // 0046C15D lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0046C161 push ecx
    c.edx = c.esp + 0x28u;  // 0046C162 lea edx, [esp+0x28]
    Push(c, c.edx);  // 0046C166 push edx
    W32(c.esp + 0x34u, c.eax);  // 0046C167 mov [esp+0x34], eax
    CallAt(c, R32(0x92226Cu), 0x0046C171);  // 0046C16B call [0x0092226C]
    x87_push(c, double(F(0x7F51CCu)));  // 0046C171 fld [0x007F51CC]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 0046C177 fxch st1
    c.esp = c.esp + 0x18u;  // 0046C179 add esp, 0x18
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 0046C17C fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0046C17E fstp st0
    if (da > db) {  // 0046C180 jbe 0x0046C189
        c.eax = 0x1u;  // 0046C182 mov eax, 0x01
        goto loc_0046C18B;  // 0046C187 jmp 0x0046C18B
    }
    c.eax = 0u;  // 0046C189 xor eax, eax
loc_0046C18B:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0046C18B cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 0046C196 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0046C1AE;  // 0046C19A jnp 0x0046C1AE
loc_0046C19C:
    Push(c, 0x3E800000u);  // 0046C19C push 0x3E800000
    CallAt(c, 0x0011E4F0, 0x0046C1A6);  // 0046C1A1 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0046C1A6 add esp, 0x04
    goto loc_0046C0E8;  // 0046C1A9 jmp 0x0046C0E8
loc_0046C1AE:
    c.eax = c.esp + 0x44u;  // 0046C1AE lea eax, [esp+0x44]
    Push(c, c.esi);  // 0046C1B2 push esi
    Push(c, c.eax);  // 0046C1B3 push eax
    CallAt(c, R32(0x922B20u), 0x0046C1BA);  // 0046C1B4 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0046C1BA mov ecx, [eax]
    W32(c.esp + 0x28u, c.ecx);  // 0046C1BC mov [esp+0x28], ecx
    c.edx = R32(c.eax + 0x4u);  // 0046C1C0 mov edx, [eax+0x04]
    Push(c, 0x44000000u);  // 0046C1C3 push 0x44000000
    c.ecx = c.esp + 0x2Cu;  // 0046C1C8 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 0046C1CC push ecx
    W32(c.esp + 0x34u, c.edx);  // 0046C1CD mov [esp+0x34], edx
    c.eax = R32(c.eax + 0x8u);  // 0046C1D1 mov eax, [eax+0x08]
    Push(c, 0x3E800000u);  // 0046C1D4 push 0x3E800000
    Push(c, c.edi);  // 0046C1D9 push edi
    W32(c.esp + 0x40u, c.eax);  // 0046C1DA mov [esp+0x40], eax
    CallAt(c, R32(0x922444u), 0x0046C1E4);  // 0046C1DE call [0x00922444]
    Push(c, 0x3E4CCCCDu);  // 0046C1E4 push 0x3E4CCCCD
    CallAt(c, 0x0011E4F0, 0x0046C1EE);  // 0046C1E9 call 0x0011E4F0
    c.esp = c.esp + 0x1Cu;  // 0046C1EE add esp, 0x1C
    goto loc_0046C0E8;  // 0046C1F1 jmp 0x0046C0E8
}

// Bro_oran_event1__Event2_Gate_Guy (0046CB00): calls Scr_HashName ("oran_event1::Event2_Gate_Guy"), the script interface's GScr_GetEntVar, Scr_Wait, the script interface's GScr_GetEntArray ("gate_closer_guy"), the script interface's Scr_EndOn, Scr_WaitTill, the script interface's GScr_GetEntArray ("event2_gate_right"), the script interface's GScr_RotateTo, Scr_WaitTill, the script interface's GScr_DisconnectPaths; in an SEH frame, its script strings released
void Bro_oran_event1__Event2_Gate_Guy(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0046CB00 push 0xFFFFFFFF
    Push(c, 0x33F6C1u);  // 0046CB02 push 0x33F6C1
    c.eax = R32(c.fs_base);  // 0046CB07 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0046CB0D push eax
    W32(c.fs_base, c.esp);  // 0046CB0E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 0046CB15 sub esp, 0x10
    Push(c, c.esi);  // 0046CB18 push esi
    c.eax = c.esp + 0x4u;  // 0046CB19 lea eax, [esp+0x04]
    Push(c, 0x7F922Cu);  // 0046CB1D push 0x7F922C
    Push(c, c.eax);  // 0046CB22 push eax
    CallAt(c, 0x0011D890, 0x0046CB28);  // 0046CB23 call 0x0011D890
    c.eax = R32(c.eax);  // 0046CB28 mov eax, [eax]
    c.ecx = R32(c.esp + 0x2Cu);  // 0046CB2A mov ecx, [esp+0x2C]
    Push(c, c.eax);  // 0046CB2E push eax
    Push(c, 0xE2A210CFu);  // 0046CB2F push 0xE2A210CF
    Push(c, c.ecx);  // 0046CB34 push ecx
    CallAt(c, R32(0x9221C0u), 0x0046CB3B);  // 0046CB35 call [0x009221C0]
    Push(c, 0x3F000000u);  // 0046CB3B push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x0046CB45);  // 0046CB40 call 0x0011E4F0
    c.esp = c.esp + 0x18u;  // 0046CB45 add esp, 0x18
    Push(c, 0x7F921Cu);  // 0046CB48 push 0x7F921C
    c.ecx = c.esp + 0x8u;  // 0046CB4D lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x0046CB56);  // 0046CB51 call 0x0011EB50
    Push(c, 0x0u);  // 0046CB56 push 0x00
    Push(c, 0x0u);  // 0046CB58 push 0x00
    Push(c, 0x0u);  // 0046CB5A push 0x00
    c.edx = c.esp + 0x10u;  // 0046CB5C lea edx, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 0046CB60 push 0xD786B4C
    Push(c, c.edx);  // 0046CB65 push edx
    W32(c.esp + 0x30u, 0x0u);  // 0046CB66 mov dword ptr [esp+0x30], 0x00
    CallAt(c, R32(0x9221C4u), 0x0046CB74);  // 0046CB6E call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0046CB74 add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 0046CB77 lea ecx, [esp+0x04]
    c.esi = c.eax;  // 0046CB7B mov esi, eax
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 0046CB7D mov dword ptr [esp+0x1C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0046CB8A);  // 0046CB85 call 0x0011D640
    Push(c, 0x6730AE8u);  // 0046CB8A push 0x6730AE8
    Push(c, c.esi);  // 0046CB8F push esi
    CallAt(c, R32(0x922188u), 0x0046CB96);  // 0046CB90 call [0x00922188]
    c.esp = c.esp + 0x8u;  // 0046CB96 add esp, 0x08
    c.eax = 0x32304Cu;  // 0046CB99 mov eax, 0x32304C
    Push(c, c.eax);  // 0046CB9E push eax
    Push(c, c.ecx);  // 0046CB9F push ecx
    c.eax = c.esp;  // 0046CBA0 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 0046CBA2 mov [esp+0x0C], esp
    W32(c.eax, c.esi);  // 0046CBA6 mov [eax], esi
    CallAt(c, 0x0011E570, 0x0046CBAD);  // 0046CBA8 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0046CBAD add esp, 0x08
    Push(c, 0x7F9208u);  // 0046CBB0 push 0x7F9208
    c.ecx = c.esp + 0x8u;  // 0046CBB5 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x0046CBBE);  // 0046CBB9 call 0x0011EB50
    Push(c, 0x0u);  // 0046CBBE push 0x00
    Push(c, 0x0u);  // 0046CBC0 push 0x00
    Push(c, 0x0u);  // 0046CBC2 push 0x00
    c.eax = c.esp + 0x10u;  // 0046CBC4 lea eax, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 0046CBC8 push 0xD786B4C
    Push(c, c.eax);  // 0046CBCD push eax
    W32(c.esp + 0x30u, 0x1u);  // 0046CBCE mov dword ptr [esp+0x30], 0x01
    CallAt(c, R32(0x9221C4u), 0x0046CBDC);  // 0046CBD6 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0046CBDC add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 0046CBDF lea ecx, [esp+0x04]
    c.esi = c.eax;  // 0046CBE3 mov esi, eax
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 0046CBE5 mov dword ptr [esp+0x1C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0046CBF2);  // 0046CBED call 0x0011D640
    c.xmm[0] = X86Xmm{};  // 0046CBF2 xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x83EEB0u));  // 0046CBF5 movss xmm1, dword ptr [0x0083EEB0]
    Push(c, 0x3FC00000u);  // 0046CBFD push 0x3FC00000
    Push(c, 0x0u);  // 0046CC02 push 0x00
    Push(c, 0x3FC00000u);  // 0046CC04 push 0x3FC00000
    c.ecx = c.esp + 0x14u;  // 0046CC09 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0046CC0D push ecx
    Push(c, c.esi);  // 0046CC0E push esi
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0046CC0F movss [esp+0x1C], xmm0
    W32(c.esp + 0x20u, c.xmm[1].u[0]);  // 0046CC15 movss [esp+0x20], xmm1
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0046CC1B movss [esp+0x24], xmm0
    CallAt(c, R32(0x9227A8u), 0x0046CC27);  // 0046CC21 call [0x009227A8]
    c.esp = c.esp + 0x14u;  // 0046CC27 add esp, 0x14
    c.eax = 0xAE6D9D1Du;  // 0046CC2A mov eax, 0xAE6D9D1D
    Push(c, c.eax);  // 0046CC2F push eax
    Push(c, c.ecx);  // 0046CC30 push ecx
    c.eax = c.esp;  // 0046CC31 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 0046CC33 mov [esp+0x0C], esp
    W32(c.eax, c.esi);  // 0046CC37 mov [eax], esi
    CallAt(c, 0x0011E570, 0x0046CC3E);  // 0046CC39 call 0x0011E570
    Push(c, c.esi);  // 0046CC3E push esi
    CallAt(c, R32(0x922570u), 0x0046CC45);  // 0046CC3F call [0x00922570]
    c.ecx = R32(c.esp + 0x20u);  // 0046CC45 mov ecx, [esp+0x20]
    c.esp = c.esp + 0xCu;  // 0046CC49 add esp, 0x0C
    W32(c.fs_base, c.ecx);  // 0046CC4C mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0046CC53 pop esi
    c.esp = c.esp + 0x1Cu;  // 0046CC54 add esp, 0x1C
    return Ret(c);  // 0046CC57 ret
}

// BroLvl_oran_Wait_GetOrigin_aaaaaazzzzzzzfffffzzzzzzaaaa (0046D880): calls Scr_Wait, the script interface's ScrEnt_GetOrigin, the script interface's GScr_Earthquake, ScrIface_CallString3B8 ("aaaaaazzzzzzzfffffzzzzzzaaaaaazzzzzzffffffaaaaa", "aaaaaaaaaaaaaaazzzzzzzzzzzzzzzzzaaaaaaaaaaaaaaa"), Scr_Wait, the script interface's ScrEnt_GetOrigin, the script interface's GScr_Earthquake, ScrIface_CallString3B8; sets to 1 the byte +0x54 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_oran_Wait_GetOrigin_aaaaaazzzzzzzfffffzzzzzzaaaa(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0046D880 push 0xFFFFFFFF
    Push(c, 0x33F7EBu);  // 0046D882 push 0x33F7EB
    c.eax = R32(c.fs_base);  // 0046D887 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0046D88D push eax
    W32(c.fs_base, c.esp);  // 0046D88E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x3Cu;  // 0046D895 sub esp, 0x3C
    Push(c, c.esi);  // 0046D898 push esi
    Push(c, 0x40FCCCCDu);  // 0046D899 push 0x40FCCCCD
    CallAt(c, 0x0011E4F0, 0x0046D8A3);  // 0046D89E call 0x0011E4F0
    c.esi = R32(c.esp + 0x54u);  // 0046D8A3 mov esi, [esp+0x54]
    c.eax = c.esp + 0x2Cu;  // 0046D8A7 lea eax, [esp+0x2C]
    Push(c, c.esi);  // 0046D8AB push esi
    Push(c, c.eax);  // 0046D8AC push eax
    CallAt(c, R32(0x922B20u), 0x0046D8B3);  // 0046D8AD call [0x00922B20]
    c.ecx = R32(c.eax);  // 0046D8B3 mov ecx, [eax]
    W32(c.esp + 0x1Cu, c.ecx);  // 0046D8B5 mov [esp+0x1C], ecx
    c.edx = R32(c.eax + 0x4u);  // 0046D8B9 mov edx, [eax+0x04]
    Push(c, 0x44FA0000u);  // 0046D8BC push 0x44FA0000
    c.ecx = c.esp + 0x20u;  // 0046D8C1 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0046D8C5 push ecx
    W32(c.esp + 0x28u, c.edx);  // 0046D8C6 mov [esp+0x28], edx
    c.eax = R32(c.eax + 0x8u);  // 0046D8CA mov eax, [eax+0x08]
    Push(c, 0x3FC00000u);  // 0046D8CD push 0x3FC00000
    Push(c, 0x3F000000u);  // 0046D8D2 push 0x3F000000
    W32(c.esp + 0x34u, c.eax);  // 0046D8D7 mov [esp+0x34], eax
    CallAt(c, R32(0x922444u), 0x0046D8E1);  // 0046D8DB call [0x00922444]
    c.esp = c.esp + 0x1Cu;  // 0046D8E1 add esp, 0x1C
    Push(c, 0x7F93B4u);  // 0046D8E4 push 0x7F93B4
    c.ecx = c.esp + 0xCu;  // 0046D8E9 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0046D8F2);  // 0046D8ED call 0x0011EB50
    Push(c, 0x7F9384u);  // 0046D8F2 push 0x7F9384
    c.ecx = c.esp + 0x8u;  // 0046D8F7 lea ecx, [esp+0x08]
    W32(c.esp + 0x4Cu, 0x0u);  // 0046D8FB mov dword ptr [esp+0x4C], 0x00
    CallAt(c, 0x0011EB50, 0x0046D908);  // 0046D903 call 0x0011EB50
    Push(c, 0x3F800000u);  // 0046D908 push 0x3F800000
    Push(c, c.ecx);  // 0046D90D push ecx
    c.edx = c.esp + 0xCu;  // 0046D90E lea edx, [esp+0x0C]
    c.ecx = c.esp;  // 0046D912 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 0046D914 mov [esp+0x14], esp
    Push(c, c.edx);  // 0046D918 push edx
    W8(c.esp + 0x54u, uint8_t(0x1u));  // 0046D919 mov byte ptr [esp+0x54], 0x01
    CallAt(c, 0x0011D5E0, 0x0046D923);  // 0046D91E call 0x0011D5E0
    c.eax = c.esp + 0x10u;  // 0046D923 lea eax, [esp+0x10]
    Push(c, 0x3F800000u);  // 0046D927 push 0x3F800000
    Push(c, c.eax);  // 0046D92C push eax
    CallAt(c, 0x0011B3D0, 0x0046D932);  // 0046D92D call 0x0011B3D0
    Push(c, 0x408CCCCDu);  // 0046D932 push 0x408CCCCD
    CallAt(c, 0x0011E4F0, 0x0046D93C);  // 0046D937 call 0x0011E4F0
    c.ecx = c.esp + 0x48u;  // 0046D93C lea ecx, [esp+0x48]
    Push(c, c.esi);  // 0046D940 push esi
    Push(c, c.ecx);  // 0046D941 push ecx
    CallAt(c, R32(0x922B20u), 0x0046D948);  // 0046D942 call [0x00922B20]
    c.edx = R32(c.eax);  // 0046D948 mov edx, [eax]
    W32(c.esp + 0x38u, c.edx);  // 0046D94A mov [esp+0x38], edx
    c.ecx = R32(c.eax + 0x4u);  // 0046D94E mov ecx, [eax+0x04]
    W32(c.esp + 0x3Cu, c.ecx);  // 0046D951 mov [esp+0x3C], ecx
    c.edx = R32(c.eax + 0x8u);  // 0046D955 mov edx, [eax+0x08]
    Push(c, 0x44FA0000u);  // 0046D958 push 0x44FA0000
    c.eax = c.esp + 0x3Cu;  // 0046D95D lea eax, [esp+0x3C]
    Push(c, c.eax);  // 0046D961 push eax
    Push(c, 0x3F800000u);  // 0046D962 push 0x3F800000
    Push(c, 0x3F333333u);  // 0046D967 push 0x3F333333
    W32(c.esp + 0x50u, c.edx);  // 0046D96C mov [esp+0x50], edx
    CallAt(c, R32(0x922444u), 0x0046D976);  // 0046D970 call [0x00922444]
    c.esp = c.esp + 0x2Cu;  // 0046D976 add esp, 0x2C
    Push(c, 0x3F800000u);  // 0046D979 push 0x3F800000
    Push(c, c.ecx);  // 0046D97E push ecx
    c.edx = c.esp + 0xCu;  // 0046D97F lea edx, [esp+0x0C]
    c.ecx = c.esp;  // 0046D983 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 0046D985 mov [esp+0x14], esp
    Push(c, c.edx);  // 0046D989 push edx
    CallAt(c, 0x0011D5E0, 0x0046D98F);  // 0046D98A call 0x0011D5E0
    c.eax = c.esp + 0x10u;  // 0046D98F lea eax, [esp+0x10]
    Push(c, 0x3F800000u);  // 0046D993 push 0x3F800000
    Push(c, c.eax);  // 0046D998 push eax
    CallAt(c, 0x0011B3D0, 0x0046D99E);  // 0046D999 call 0x0011B3D0
    c.esp = c.esp + 0x10u;  // 0046D99E add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 0046D9A1 lea ecx, [esp+0x04]
    W8(c.esp + 0x48u, uint8_t(0x0u));  // 0046D9A5 mov byte ptr [esp+0x48], 0x00
    CallAt(c, 0x0011D640, 0x0046D9AF);  // 0046D9AA call 0x0011D640
    c.ecx = c.esp + 0x8u;  // 0046D9AF lea ecx, [esp+0x08]
    W32(c.esp + 0x48u, 0xFFFFFFFFu);  // 0046D9B3 mov dword ptr [esp+0x48], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0046D9C0);  // 0046D9BB call 0x0011D640
    c.ecx = R32(c.esp + 0x40u);  // 0046D9C0 mov ecx, [esp+0x40]
    W32(c.fs_base, c.ecx);  // 0046D9C4 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0046D9CB pop esi
    c.esp = c.esp + 0x48u;  // 0046D9CC add esp, 0x48
    return Ret(c);  // 0046D9CF ret
}

// BroLvl_oran_GetEntArray_ScrIface_Alloc (00470E20): calls the script interface's GScr_GetEntArray, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetEntArray, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_WaitTill, Scr_Wait; in an SEH frame, its script strings released
void BroLvl_oran_GetEntArray_ScrIface_Alloc(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 00470E20 push 0xFFFFFFFF
    Push(c, 0x33FC55u);  // 00470E22 push 0x33FC55
    c.eax = R32(c.fs_base);  // 00470E27 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00470E2D push eax
    W32(c.fs_base, c.esp);  // 00470E2E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00470E35 push ecx
    Push(c, c.esi);  // 00470E36 push esi
    Push(c, c.edi);  // 00470E37 push edi
    c.eax = R32(0x921D04u);  // 00470E38 mov eax, [0x00921D04]
    ua = c.eax;
    W32(c.esp + 0x14u, 0x1u);  // 00470E3F mov dword ptr [esp+0x14], 0x01
    if (ua != 0) {  // 00470E47 jz 0x00470E4E
        c.esi = c.eax + 0x4u;  // 00470E49 lea esi, [eax+0x04]
        goto loc_00470E50;  // 00470E4C jmp 0x00470E50
    }
    c.esi = 0u;  // 00470E4E xor esi, esi
loc_00470E50:
    Push(c, 0x0u);  // 00470E50 push 0x00
    Push(c, 0x0u);  // 00470E52 push 0x00
    Push(c, 0x0u);  // 00470E54 push 0x00
    c.eax = c.esp + 0x28u;  // 00470E56 lea eax, [esp+0x28]
    Push(c, 0xD786B4Cu);  // 00470E5A push 0xD786B4C
    Push(c, c.eax);  // 00470E5F push eax
    CallAt(c, R32(0x9221C4u), 0x00470E66);  // 00470E60 call [0x009221C4]
    c.esi = R32(c.esi);  // 00470E66 mov esi, [esi]
    Push(c, 0x10u);  // 00470E68 push 0x10
    c.edi = c.eax;  // 00470E6A mov edi, eax
    CallAt(c, R32(0x922928u), 0x00470E72);  // 00470E6C call [0x00922928]
    c.esp = c.esp + 0x18u;  // 00470E72 add esp, 0x18
    if (c.eax != 0) {  // 00470E77 jz 0x00470E8E
        W32(c.eax, 0x7F4A28u);  // 00470E79 mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, 0x46AF50u);  // 00470E7F mov dword ptr [eax+0x04], 0x46AF50
        W32(c.eax + 0x8u, c.esi);  // 00470E86 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.edi);  // 00470E89 mov [eax+0x0C], edi
        goto loc_00470E90;  // 00470E8C jmp 0x00470E90
    }
    c.eax = 0u;  // 00470E8E xor eax, eax
loc_00470E90:
    Push(c, 0x0u);  // 00470E90 push 0x00
    Push(c, c.eax);  // 00470E92 push eax
    Push(c, c.esi);  // 00470E93 push esi
    Push(c, 0x0u);  // 00470E94 push 0x00
    Push(c, 0x0u);  // 00470E96 push 0x00
    Push(c, 0x0u);  // 00470E98 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00470EA0);  // 00470E9A call [0x0092216C]
    c.eax = R32(0x921D04u);  // 00470EA0 mov eax, [0x00921D04]
    c.esp = c.esp + 0x18u;  // 00470EA5 add esp, 0x18
    if (c.eax != 0) {  // 00470EAA jz 0x00470EB1
        c.esi = c.eax + 0x4u;  // 00470EAC lea esi, [eax+0x04]
        goto loc_00470EB3;  // 00470EAF jmp 0x00470EB3
    }
    c.esi = 0u;  // 00470EB1 xor esi, esi
loc_00470EB3:
    Push(c, 0x0u);  // 00470EB3 push 0x00
    Push(c, 0x0u);  // 00470EB5 push 0x00
    Push(c, 0x0u);  // 00470EB7 push 0x00
    c.ecx = c.esp + 0x2Cu;  // 00470EB9 lea ecx, [esp+0x2C]
    Push(c, 0xD786B4Cu);  // 00470EBD push 0xD786B4C
    Push(c, c.ecx);  // 00470EC2 push ecx
    CallAt(c, R32(0x9221C4u), 0x00470EC9);  // 00470EC3 call [0x009221C4]
    c.esi = R32(c.esi);  // 00470EC9 mov esi, [esi]
    Push(c, 0x10u);  // 00470ECB push 0x10
    c.edi = c.eax;  // 00470ECD mov edi, eax
    CallAt(c, R32(0x922928u), 0x00470ED5);  // 00470ECF call [0x00922928]
    c.esp = c.esp + 0x18u;  // 00470ED5 add esp, 0x18
    if (c.eax != 0) {  // 00470EDA jz 0x00470EF1
        W32(c.eax, 0x7F4A28u);  // 00470EDC mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, 0x46AFE0u);  // 00470EE2 mov dword ptr [eax+0x04], 0x46AFE0
        W32(c.eax + 0x8u, c.esi);  // 00470EE9 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.edi);  // 00470EEC mov [eax+0x0C], edi
        goto loc_00470EF3;  // 00470EEF jmp 0x00470EF3
    }
    c.eax = 0u;  // 00470EF1 xor eax, eax
loc_00470EF3:
    Push(c, 0x0u);  // 00470EF3 push 0x00
    Push(c, c.eax);  // 00470EF5 push eax
    Push(c, c.esi);  // 00470EF6 push esi
    Push(c, 0x0u);  // 00470EF7 push 0x00
    Push(c, 0x0u);  // 00470EF9 push 0x00
    Push(c, 0x0u);  // 00470EFB push 0x00
    CallAt(c, R32(0x92216Cu), 0x00470F03);  // 00470EFD call [0x0092216C]
    c.eax = R32(0x921D04u);  // 00470F03 mov eax, [0x00921D04]
    c.esp = c.esp + 0x18u;  // 00470F08 add esp, 0x18
    if (c.eax != 0) {  // 00470F0D jz 0x00470F14
        c.ecx = c.eax + 0x4u;  // 00470F0F lea ecx, [eax+0x04]
        goto loc_00470F16;  // 00470F12 jmp 0x00470F16
    }
    c.ecx = 0u;  // 00470F14 xor ecx, ecx
loc_00470F16:
    c.edx = R32(c.ecx);  // 00470F16 mov edx, [ecx]
    c.eax = 0xB33EB49Bu;  // 00470F18 mov eax, 0xB33EB49B
    Push(c, c.eax);  // 00470F1D push eax
    Push(c, c.ecx);  // 00470F1E push ecx
    c.eax = c.esp;  // 00470F1F mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 00470F21 mov [esp+0x10], esp
    W32(c.eax, c.edx);  // 00470F25 mov [eax], edx
    CallAt(c, 0x0011E570, 0x00470F2C);  // 00470F27 call 0x0011E570
    Push(c, 0x3DCCCCCDu);  // 00470F2C push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x00470F36);  // 00470F31 call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 00470F36 add esp, 0x0C
    c.ecx = c.esp + 0x1Cu;  // 00470F39 lea ecx, [esp+0x1C]
    W8(c.esp + 0x14u, uint8_t(0x0u));  // 00470F3D mov byte ptr [esp+0x14], 0x00
    CallAt(c, 0x0011D640, 0x00470F47);  // 00470F42 call 0x0011D640
    c.ecx = c.esp + 0x20u;  // 00470F47 lea ecx, [esp+0x20]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 00470F4B mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00470F58);  // 00470F53 call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 00470F58 mov ecx, [esp+0x0C]
    c.edi = Pop(c);  // 00470F5C pop edi
    W32(c.fs_base, c.ecx);  // 00470F5D mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00470F64 pop esi
    c.esp = c.esp + 0x10u;  // 00470F65 add esp, 0x10
    return Ret(c);  // 00470F68 ret
}

// BroLvl_oran_EndOn_Wait_active (00471370): calls the script interface's Scr_EndOn (2 times), Scr_Wait, BroLvl_oran_NextId, the script interface's HudApi_SetPair13D4, the script interface's Scr_SetObjectiveString ("active"), the script interface's Scr_SetObjectiveState ("current"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrEnt_GetOrigin, the script interface's Objective_SetOrigin, Scr_Wait; sets to 1 the byte +0x38 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_oran_EndOn_Wait_active(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00471370 push 0xFFFFFFFF
    Push(c, 0x33FCDFu);  // 00471372 push 0x33FCDF
    c.eax = R32(c.fs_base);  // 00471377 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0047137D push eax
    W32(c.fs_base, c.esp);  // 0047137E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x1Cu;  // 00471385 sub esp, 0x1C
    Push(c, c.esi);  // 00471388 push esi
    Push(c, c.edi);  // 00471389 push edi
    c.edi = R32(c.esp + 0x34u);  // 0047138A mov edi, [esp+0x34]
    Push(c, 0x710AFFEFu);  // 0047138E push 0x710AFFEF
    Push(c, c.edi);  // 00471393 push edi
    CallAt(c, R32(0x922188u), 0x0047139A);  // 00471394 call [0x00922188]
    Push(c, 0x6730AE8u);  // 0047139A push 0x6730AE8
    Push(c, c.edi);  // 0047139F push edi
    CallAt(c, R32(0x922188u), 0x004713A6);  // 004713A0 call [0x00922188]
    Push(c, 0x3F000000u);  // 004713A6 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x004713B0);  // 004713AB call 0x0011E4F0
    c.eax = c.esp + 0x48u;  // 004713B0 lea eax, [esp+0x48]
    Push(c, c.eax);  // 004713B4 push eax
    CallAt(c, 0x004663D0, 0x004713BA);  // 004713B5 call 0x004663D0
    c.esi = R32(c.esp + 0x4Cu);  // 004713BA mov esi, [esp+0x4C]
    Push(c, c.esi);  // 004713BE push esi
    Push(c, 0x1u);  // 004713BF push 0x01
    CallAt(c, R32(0x922354u), 0x004713C7);  // 004713C1 call [0x00922354]
    c.esp = c.esp + 0x20u;  // 004713C7 add esp, 0x20
    Push(c, 0x82DFEBu);  // 004713CA push 0x82DFEB
    c.ecx = c.esp + 0xCu;  // 004713CF lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x004713D8);  // 004713D3 call 0x0011EB50
    Push(c, 0x83AECCu);  // 004713D8 push 0x83AECC
    c.ecx = c.esp + 0x38u;  // 004713DD lea ecx, [esp+0x38]
    W32(c.esp + 0x30u, 0x0u);  // 004713E1 mov dword ptr [esp+0x30], 0x00
    CallAt(c, 0x0011EB50, 0x004713EE);  // 004713E9 call 0x0011EB50
    c.ecx = c.esp + 0x8u;  // 004713EE lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 004713F2 push ecx
    c.edx = c.esp + 0x38u;  // 004713F3 lea edx, [esp+0x38]
    Push(c, c.edx);  // 004713F7 push edx
    Push(c, c.esi);  // 004713F8 push esi
    W8(c.esp + 0x38u, uint8_t(0x1u));  // 004713F9 mov byte ptr [esp+0x38], 0x01
    CallAt(c, R32(0x9222A4u), 0x00471404);  // 004713FE call [0x009222A4]
    c.esp = c.esp + 0xCu;  // 00471404 add esp, 0x0C
    c.ecx = c.esp + 0x34u;  // 00471407 lea ecx, [esp+0x34]
    W8(c.esp + 0x2Cu, uint8_t(0x0u));  // 0047140B mov byte ptr [esp+0x2C], 0x00
    CallAt(c, 0x0011D640, 0x00471415);  // 00471410 call 0x0011D640
    c.ecx = c.esp + 0x8u;  // 00471415 lea ecx, [esp+0x08]
    W32(c.esp + 0x2Cu, 0xFFFFFFFFu);  // 00471419 mov dword ptr [esp+0x2C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00471426);  // 00471421 call 0x0011D640
    Push(c, 0x83AE6Cu);  // 00471426 push 0x83AE6C
    c.ecx = c.esp + 0x38u;  // 0047142B lea ecx, [esp+0x38]
    CallAt(c, 0x0011EB50, 0x00471434);  // 0047142F call 0x0011EB50
    c.eax = c.esp + 0x34u;  // 00471434 lea eax, [esp+0x34]
    Push(c, c.eax);  // 00471438 push eax
    Push(c, c.esi);  // 00471439 push esi
    W32(c.esp + 0x34u, 0x2u);  // 0047143A mov dword ptr [esp+0x34], 0x02
    CallAt(c, R32(0x9222BCu), 0x00471448);  // 00471442 call [0x009222BC]
    c.esp = c.esp + 0x8u;  // 00471448 add esp, 0x08
    c.ecx = c.esp + 0x34u;  // 0047144B lea ecx, [esp+0x34]
    W32(c.esp + 0x2Cu, 0xFFFFFFFFu);  // 0047144F mov dword ptr [esp+0x2C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0047145C);  // 00471457 call 0x0011D640
    Push(c, 0x10u);  // 0047145C push 0x10
    CallAt(c, R32(0x922928u), 0x00471464);  // 0047145E call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00471464 add esp, 0x04
    if (c.eax != 0) {  // 00471469 jz 0x00471480
        W32(c.eax, 0x7F4A1Cu);  // 0047146B mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, 0x46BD70u);  // 00471471 mov dword ptr [eax+0x04], 0x46BD70
        W32(c.eax + 0x8u, c.edi);  // 00471478 mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.esi);  // 0047147B mov [eax+0x0C], esi
        goto loc_00471482;  // 0047147E jmp 0x00471482
    }
    c.eax = 0u;  // 00471480 xor eax, eax
loc_00471482:
    Push(c, 0x0u);  // 00471482 push 0x00
    Push(c, c.eax);  // 00471484 push eax
    Push(c, c.edi);  // 00471485 push edi
    Push(c, 0x0u);  // 00471486 push 0x00
    Push(c, 0x0u);  // 00471488 push 0x00
    Push(c, 0x0u);  // 0047148A push 0x00
    CallAt(c, R32(0x92216Cu), 0x00471492);  // 0047148C call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00471492 add esp, 0x18
loc_00471495:
    c.ecx = c.esp + 0x18u;  // 00471495 lea ecx, [esp+0x18]
    Push(c, c.edi);  // 00471499 push edi
    Push(c, c.ecx);  // 0047149A push ecx
    CallAt(c, R32(0x922B20u), 0x004714A1);  // 0047149B call [0x00922B20]
    c.edx = R32(c.eax);  // 004714A1 mov edx, [eax]
    W32(c.esp + 0x14u, c.edx);  // 004714A3 mov [esp+0x14], edx
    c.ecx = R32(c.eax + 0x4u);  // 004714A7 mov ecx, [eax+0x04]
    W32(c.esp + 0x18u, c.ecx);  // 004714AA mov [esp+0x18], ecx
    c.edx = R32(c.eax + 0x8u);  // 004714AE mov edx, [eax+0x08]
    c.eax = c.esp + 0x14u;  // 004714B1 lea eax, [esp+0x14]
    Push(c, c.eax);  // 004714B5 push eax
    Push(c, c.esi);  // 004714B6 push esi
    W32(c.esp + 0x24u, c.edx);  // 004714B7 mov [esp+0x24], edx
    CallAt(c, R32(0x9222CCu), 0x004714C1);  // 004714BB call [0x009222CC]
    Push(c, 0x3D4CCCCDu);  // 004714C1 push 0x3D4CCCCD
    CallAt(c, 0x0011E4F0, 0x004714CB);  // 004714C6 call 0x0011E4F0
    c.esp = c.esp + 0x14u;  // 004714CB add esp, 0x14
    goto loc_00471495;  // 004714CE jmp 0x00471495
}

// BroLvl_oran_Event1Mg2Guy (00471B40): calls the script interface's GScr_GetEntArray ("event1_mg2_spawner"), the script interface's Scr_QueueNotify, Scr_Wait, the script interface's GScr_GetEntArray ("mg2guy"), the script interface's GScr_IsAlive, Mission_Call128430_Undef, Scr_WaitFrames, the script interface's GScr_GetEntArray ("event1_mg_friendly_mg"), the script interface's GScr_Delete (2 times) (notify hashes 0xFFFFFFFF, 0x3DCCCCCD); in an SEH frame, its script strings released
void BroLvl_oran_Event1Mg2Guy(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00471B40 push 0xFFFFFFFF
    Push(c, 0x33FD7Fu);  // 00471B42 push 0x33FD7F
    c.eax = R32(c.fs_base);  // 00471B47 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00471B4D push eax
    W32(c.fs_base, c.esp);  // 00471B4E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 00471B55 sub esp, 0x14
    Push(c, c.esi);  // 00471B58 push esi
    Push(c, c.edi);  // 00471B59 push edi
    Push(c, 0x7F9874u);  // 00471B5A push 0x7F9874
    c.ecx = c.esp + 0xCu;  // 00471B5F lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00471B68);  // 00471B63 call 0x0011EB50
    Push(c, 0x0u);  // 00471B68 push 0x00
    Push(c, 0x0u);  // 00471B6A push 0x00
    Push(c, 0x0u);  // 00471B6C push 0x00
    c.eax = c.esp + 0x14u;  // 00471B6E lea eax, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 00471B72 push 0xD786B4C
    Push(c, c.eax);  // 00471B77 push eax
    W32(c.esp + 0x38u, 0x0u);  // 00471B78 mov dword ptr [esp+0x38], 0x00
    CallAt(c, R32(0x9221C4u), 0x00471B86);  // 00471B80 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00471B86 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 00471B89 lea ecx, [esp+0x08]
    c.edi = c.eax;  // 00471B8D mov edi, eax
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 00471B8F mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00471B9C);  // 00471B97 call 0x0011D640
    Push(c, 0xC34930Du);  // 00471B9C push 0xC34930D
    Push(c, c.edi);  // 00471BA1 push edi
    CallAt(c, R32(0x9221A4u), 0x00471BA8);  // 00471BA2 call [0x009221A4]
    Push(c, 0x3DCCCCCDu);  // 00471BA8 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x00471BB2);  // 00471BAD call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 00471BB2 add esp, 0x0C
    Push(c, 0x7F986Cu);  // 00471BB5 push 0x7F986C
    c.ecx = c.esp + 0xCu;  // 00471BBA lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00471BC3);  // 00471BBE call 0x0011EB50
    Push(c, 0x1u);  // 00471BC3 push 0x01
    Push(c, 0x0u);  // 00471BC5 push 0x00
    Push(c, 0x0u);  // 00471BC7 push 0x00
    c.ecx = c.esp + 0x14u;  // 00471BC9 lea ecx, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 00471BCD push 0xD786B4C
    Push(c, c.ecx);  // 00471BD2 push ecx
    W32(c.esp + 0x38u, 0x1u);  // 00471BD3 mov dword ptr [esp+0x38], 0x01
    CallAt(c, R32(0x9221C4u), 0x00471BE1);  // 00471BDB call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00471BE1 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 00471BE4 lea ecx, [esp+0x08]
    c.esi = c.eax;  // 00471BE8 mov esi, eax
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 00471BEA mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00471BF7);  // 00471BF2 call 0x0011D640
    Push(c, c.esi);  // 00471BF7 push esi
    CallAt(c, R32(0x922214u), 0x00471BFE);  // 00471BF8 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00471BFE add esp, 0x04
    if (c.eax == 0) goto loc_00471C7A;  // 00471C03 jz 0x00471C7A
    Push(c, c.esi);  // 00471C05 push esi
    CallAt(c, R32(0x922210u), 0x00471C0C);  // 00471C06 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 00471C0C add esp, 0x04
    if (c.eax == 0) goto loc_00471C7A;  // 00471C11 jz 0x00471C7A
    LoadSS(c, 0, R32(0x7F6180u));  // 00471C13 movss xmm0, dword ptr [0x007F6180]
    Push(c, c.ecx);  // 00471C1B push ecx
    c.eax = c.esp;  // 00471C1C mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 00471C1E movss [eax], xmm0
    LoadSS(c, 0, R32(0x83EB34u));  // 00471C22 movss xmm0, dword ptr [0x0083EB34]
    W32(c.esp + 0xCu, c.esp);  // 00471C2A mov [esp+0x0C], esp
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00471C2E movss [esp+0x14], xmm0
    LoadSS(c, 0, R32(0x83EB28u));  // 00471C34 movss xmm0, dword ptr [0x0083EB28]
    c.eax = R32(c.esp + 0x14u);  // 00471C3C mov eax, [esp+0x14]
    c.esp = c.esp - 0xCu;  // 00471C40 sub esp, 0x0C
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00471C43 movss [esp+0x24], xmm0
    c.ecx = R32(c.esp + 0x24u);  // 00471C49 mov ecx, [esp+0x24]
    LoadSS(c, 0, R32(0x83EB20u));  // 00471C4D movss xmm0, dword ptr [0x0083EB20]
    c.edx = c.esp;  // 00471C55 mov edx, esp
    W32(c.edx, c.eax);  // 00471C57 mov [edx], eax
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00471C59 movss [esp+0x28], xmm0
    c.eax = R32(c.esp + 0x28u);  // 00471C5F mov eax, [esp+0x28]
    W32(c.edx + 0x4u, c.ecx);  // 00471C63 mov [edx+0x04], ecx
    Push(c, c.ecx);  // 00471C66 push ecx
    W32(c.edx + 0x8u, c.eax);  // 00471C67 mov [edx+0x08], eax
    c.eax = c.esp;  // 00471C6A mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00471C6C mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 00471C70 mov [eax], esi
    CallAt(c, 0x00132B40, 0x00471C77);  // 00471C72 call 0x00132B40
    c.esp = c.esp + 0x14u;  // 00471C77 add esp, 0x14
loc_00471C7A:
    Push(c, 0x0u);  // 00471C7A push 0x00
    CallAt(c, 0x0011E540, 0x00471C81);  // 00471C7C call 0x0011E540
    c.esp = c.esp + 0x4u;  // 00471C81 add esp, 0x04
    Push(c, 0x7F9854u);  // 00471C84 push 0x7F9854
    c.ecx = c.esp + 0x10u;  // 00471C89 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00471C92);  // 00471C8D call 0x0011EB50
    Push(c, 0x0u);  // 00471C92 push 0x00
    Push(c, 0x0u);  // 00471C94 push 0x00
    Push(c, 0x0u);  // 00471C96 push 0x00
    c.ecx = c.esp + 0x18u;  // 00471C98 lea ecx, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 00471C9C push 0xD786B4C
    Push(c, c.ecx);  // 00471CA1 push ecx
    W32(c.esp + 0x38u, 0x2u);  // 00471CA2 mov dword ptr [esp+0x38], 0x02
    CallAt(c, R32(0x9221C4u), 0x00471CB0);  // 00471CAA call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00471CB0 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 00471CB3 lea ecx, [esp+0x0C]
    c.esi = c.eax;  // 00471CB7 mov esi, eax
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 00471CB9 mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00471CC6);  // 00471CC1 call 0x0011D640
    Push(c, c.esi);  // 00471CC6 push esi
    CallAt(c, R32(0x922540u), 0x00471CCD);  // 00471CC7 call [0x00922540]
    Push(c, c.edi);  // 00471CCD push edi
    CallAt(c, R32(0x922540u), 0x00471CD4);  // 00471CCE call [0x00922540]
    c.ecx = R32(c.esp + 0x24u);  // 00471CD4 mov ecx, [esp+0x24]
    c.esp = c.esp + 0x8u;  // 00471CD8 add esp, 0x08
    c.edi = Pop(c);  // 00471CDB pop edi
    W32(c.fs_base, c.ecx);  // 00471CDC mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00471CE3 pop esi
    c.esp = c.esp + 0x20u;  // 00471CE4 add esp, 0x20
    return Ret(c);  // 00471CE7 ret
}

// BroLvl_oran_FindLevelVehicleByTargetname_GameApi_GetOwnerEntity_flakvierling_1 (00472680): calls BroScr_FindLevelVehicleByTargetname ("flakvierling_1"), the script interface's GameApi_GetOwnerEntity, Scr_Wait, the script interface's Ent_SetFlag100000, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_HudSetTextByHash, the script interface's HudApi_SetShortPair13D0, the script interface's GScr_FindZone ("oran_zone08d"), the script interface's GameApi_SetFloat34AndBump, the script interface's GScr_FindZone ("oran_zone08c"), the script interface's GameApi_SetFloat34AndBump, the script interface's GScr_FindZone ("oran_hangars"), the script interface's GameApi_SetFloat34AndBump; in an SEH frame, its script strings released
void BroLvl_oran_FindLevelVehicleByTargetname_GameApi_GetOwnerEntity_flakvierling_1(X86Context& c) {
    c.eax = R32(c.fs_base);  // 00472680 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00472686 push 0xFFFFFFFF
    Push(c, 0x33FE0Du);  // 00472688 push 0x33FE0D
    Push(c, c.eax);  // 0047268D push eax
    W32(c.fs_base, c.esp);  // 0047268E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 00472695 sub esp, 0x0C
    Push(c, c.esi);  // 00472698 push esi
    c.esp = c.esp;  // 00472699 lea esp, [esp]
loc_004726A0:
    Push(c, c.ecx);  // 004726A0 push ecx
    c.ecx = c.esp;  // 004726A1 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 004726A3 mov [esp+0x08], esp
    Push(c, 0x7F8CB8u);  // 004726A7 push 0x7F8CB8
    CallAt(c, 0x0011EB50, 0x004726B1);  // 004726AC call 0x0011EB50
    c.eax = c.esp + 0x10u;  // 004726B1 lea eax, [esp+0x10]
    Push(c, c.eax);  // 004726B5 push eax
    CallAt(c, 0x001366B0, 0x004726BB);  // 004726B6 call 0x001366B0
    c.eax = R32(c.eax);  // 004726BB mov eax, [eax]
    Push(c, c.eax);  // 004726BD push eax
    CallAt(c, R32(0x9228A8u), 0x004726C4);  // 004726BE call [0x009228A8]
    c.ecx = R32(0x921D04u);  // 004726C4 mov ecx, [0x00921D04]
    c.edx = R32(c.ecx + 0x7F8u);  // 004726CA mov edx, [ecx+0x7F8]
    c.esp = c.esp + 0xCu;  // 004726D0 add esp, 0x0C
    if (c.eax != c.edx) {  // 004726D5 jz 0x004726E6
        Push(c, 0x3D4CCCCDu);  // 004726D7 push 0x3D4CCCCD
        CallAt(c, 0x0011E4F0, 0x004726E1);  // 004726DC call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 004726E1 add esp, 0x04
        goto loc_004726A0;  // 004726E4 jmp 0x004726A0
    }
    c.ecx = R32(c.ecx + 0x7F8u);  // 004726E6 mov ecx, [ecx+0x7F8]
    Push(c, 0x0u);  // 004726EC push 0x00
    Push(c, c.ecx);  // 004726EE push ecx
    CallAt(c, R32(0x92281Cu), 0x004726F5);  // 004726EF call [0x0092281C]
    c.ecx = R32(0x921D04u);  // 004726F5 mov ecx, [0x00921D04]
    c.esi = R32(c.ecx + 0x7F8u);  // 004726FB mov esi, [ecx+0x7F8]
    Push(c, 0xCu);  // 00472701 push 0x0C
    CallAt(c, R32(0x922928u), 0x00472709);  // 00472703 call [0x00922928]
    c.esp = c.esp + 0xCu;  // 00472709 add esp, 0x0C
    if (c.eax != 0) {  // 0047270E jz 0x00472722
        W32(c.eax, 0x7F5BA0u);  // 00472710 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x466960u);  // 00472716 mov dword ptr [eax+0x04], 0x466960
        W32(c.eax + 0x8u, c.esi);  // 0047271D mov [eax+0x08], esi
        goto loc_00472724;  // 00472720 jmp 0x00472724
    }
    c.eax = 0u;  // 00472722 xor eax, eax
loc_00472724:
    Push(c, 0x0u);  // 00472724 push 0x00
    Push(c, c.eax);  // 00472726 push eax
    Push(c, c.esi);  // 00472727 push esi
    Push(c, 0x0u);  // 00472728 push 0x00
    Push(c, 0x0u);  // 0047272A push 0x00
    Push(c, 0x0u);  // 0047272C push 0x00
    CallAt(c, R32(0x92216Cu), 0x00472734);  // 0047272E call [0x0092216C]
    Push(c, 0x8B563A15u);  // 00472734 push 0x8B563A15
    CallAt(c, R32(0x922364u), 0x0047273F);  // 00472739 call [0x00922364]
    Push(c, 0x5u);  // 0047273F push 0x05
    Push(c, 0x1u);  // 00472741 push 0x01
    CallAt(c, R32(0x922350u), 0x00472749);  // 00472743 call [0x00922350]
    c.esp = c.esp + 0x24u;  // 00472749 add esp, 0x24
    Push(c, 0x7F9520u);  // 0047274C push 0x7F9520
    c.ecx = c.esp + 0x8u;  // 00472751 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x0047275A);  // 00472755 call 0x0011EB50
    c.edx = c.esp + 0x4u;  // 0047275A lea edx, [esp+0x04]
    Push(c, c.edx);  // 0047275E push edx
    W32(c.esp + 0x1Cu, 0x0u);  // 0047275F mov dword ptr [esp+0x1C], 0x00
    CallAt(c, R32(0x922494u), 0x0047276D);  // 00472767 call [0x00922494]
    Push(c, 0xBF800000u);  // 0047276D push 0xBF800000
    Push(c, c.eax);  // 00472772 push eax
    CallAt(c, R32(0x9224A4u), 0x00472779);  // 00472773 call [0x009224A4]
    c.esi = c.esi | 0xFFFFFFFFu;  // 00472779 or esi, 0xFFFFFFFF
    c.esp = c.esp + 0xCu;  // 0047277C add esp, 0x0C
    c.ecx = c.esp + 0x4u;  // 0047277F lea ecx, [esp+0x04]
    W32(c.esp + 0x18u, c.esi);  // 00472783 mov [esp+0x18], esi
    CallAt(c, 0x0011D640, 0x0047278C);  // 00472787 call 0x0011D640
    Push(c, 0x7F9588u);  // 0047278C push 0x7F9588
    c.ecx = c.esp + 0x8u;  // 00472791 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x0047279A);  // 00472795 call 0x0011EB50
    c.eax = c.esp + 0x4u;  // 0047279A lea eax, [esp+0x04]
    Push(c, c.eax);  // 0047279E push eax
    W32(c.esp + 0x1Cu, 0x1u);  // 0047279F mov dword ptr [esp+0x1C], 0x01
    CallAt(c, R32(0x922494u), 0x004727AD);  // 004727A7 call [0x00922494]
    Push(c, 0xBF800000u);  // 004727AD push 0xBF800000
    Push(c, c.eax);  // 004727B2 push eax
    CallAt(c, R32(0x9224A4u), 0x004727B9);  // 004727B3 call [0x009224A4]
    c.esp = c.esp + 0xCu;  // 004727B9 add esp, 0x0C
    c.ecx = c.esp + 0x4u;  // 004727BC lea ecx, [esp+0x04]
    W32(c.esp + 0x18u, c.esi);  // 004727C0 mov [esp+0x18], esi
    CallAt(c, 0x0011D640, 0x004727C9);  // 004727C4 call 0x0011D640
    Push(c, 0x7F9510u);  // 004727C9 push 0x7F9510
    c.ecx = c.esp + 0xCu;  // 004727CE lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x004727D7);  // 004727D2 call 0x0011EB50
    c.ecx = c.esp + 0x8u;  // 004727D7 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 004727DB push ecx
    W32(c.esp + 0x1Cu, 0x2u);  // 004727DC mov dword ptr [esp+0x1C], 0x02
    CallAt(c, R32(0x922494u), 0x004727EA);  // 004727E4 call [0x00922494]
    Push(c, 0xBF800000u);  // 004727EA push 0xBF800000
    Push(c, c.eax);  // 004727EF push eax
    CallAt(c, R32(0x9224A4u), 0x004727F6);  // 004727F0 call [0x009224A4]
    c.esp = c.esp + 0xCu;  // 004727F6 add esp, 0x0C
    c.ecx = c.esp + 0x8u;  // 004727F9 lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, c.esi);  // 004727FD mov [esp+0x18], esi
    CallAt(c, 0x0011D640, 0x00472806);  // 00472801 call 0x0011D640
    c.ecx = R32(c.esp + 0x10u);  // 00472806 mov ecx, [esp+0x10]
    W32(c.fs_base, c.ecx);  // 0047280A mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00472811 pop esi
    c.esp = c.esp + 0x18u;  // 00472812 add esp, 0x18
    return Ret(c);  // 00472815 ret
}

// BroLvl_oran_GetEntArray_DynArray_Resize (00474830): calls Scr_GetEntArray, DynArray_Resize, the script interface's GScr_IsAlive, DynArray_Resize, the script interface's GScr_IsAI, Scr_WaitFrames, Scr_Free; sets to 1 the byte +0x34 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_oran_GetEntArray_DynArray_Resize(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00474830 push 0xFFFFFFFF
    Push(c, 0x340058u);  // 00474832 push 0x340058
    c.eax = R32(c.fs_base);  // 00474837 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0047483D push eax
    W32(c.fs_base, c.esp);  // 0047483E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 00474845 sub esp, 0x0C
    Push(c, c.ebx);  // 00474848 push ebx
    Push(c, c.ebp);  // 00474849 push ebp
    Push(c, c.esi);  // 0047484A push esi
    Push(c, c.edi);  // 0047484B push edi
    c.edi = 0u;  // 0047484C xor edi, edi
    W32(c.esp + 0x24u, c.edi);  // 0047484E mov [esp+0x24], edi
    W32(c.esp + 0x10u, c.edi);  // 00474852 mov [esp+0x10], edi
    W32(c.esp + 0x14u, c.edi);  // 00474856 mov [esp+0x14], edi
    W32(c.esp + 0x18u, c.edi);  // 0047485A mov [esp+0x18], edi
    c.ecx = R32(c.esp + 0x30u);  // 0047485E mov ecx, [esp+0x30]
    Push(c, c.edi);  // 00474862 push edi
    c.eax = c.esp + 0x14u;  // 00474863 lea eax, [esp+0x14]
    Push(c, c.eax);  // 00474867 push eax
    Push(c, c.ecx);  // 00474868 push ecx
    c.edx = c.esp + 0x38u;  // 00474869 lea edx, [esp+0x38]
    Push(c, c.edx);  // 0047486D push edx
    W8(c.esp + 0x34u, uint8_t(0x1u));  // 0047486E mov byte ptr [esp+0x34], 0x01
    CallAt(c, 0x0011F5D0, 0x00474878);  // 00474873 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 00474878 add esp, 0x10
    goto loc_00474880;  // 0047487B jmp 0x00474880
loc_00474880:
    c.ecx = R32(c.esp + 0x18u);  // 00474880 mov ecx, [esp+0x18]
    c.eax = 0u;  // 00474884 xor eax, eax
    SetLow8(c.ebx, 0u);  // 00474886 xor bl, bl
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.edi)) ? 1u : 0u);  // 0047488A setnle al
    if (c.eax == c.edi) goto loc_00474927;  // 0047488F jz 0x00474927
    c.esi = 0x1u;  // 00474895 mov esi, 0x01
    c.ebx = c.ebx;  // 0047489A lea ebx, [ebx]
loc_004748A0:
    c.ebp = c.esi - 0x1u;  // 004748A0 lea ebp, [esi-0x01]
    if (c.ebp < c.ecx) {  // 004748A5 jnb 0x004748AF
        c.eax = R32(c.esp + 0x10u);  // 004748A7 mov eax, [esp+0x10]
        c.eax = c.eax + c.edi;  // 004748AB add eax, edi
        goto loc_004748C4;  // 004748AD jmp 0x004748C4
    }
    c.ecx = c.esi + 0x3u;  // 004748AF lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 004748B2 push ecx
    Push(c, c.esi);  // 004748B3 push esi
    c.ecx = c.esp + 0x18u;  // 004748B4 lea ecx, [esp+0x18]
    CallAt(c, 0x00015A90, 0x004748BD);  // 004748B8 call 0x00015A90
    c.edx = R32(c.esp + 0x10u);  // 004748BD mov edx, [esp+0x10]
    c.eax = c.edi + c.edx * 1;  // 004748C1 lea eax, [edi+edx*1]
loc_004748C4:
    c.eax = R32(c.eax);  // 004748C4 mov eax, [eax]
    Push(c, c.eax);  // 004748C6 push eax
    CallAt(c, R32(0x922210u), 0x004748CD);  // 004748C7 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 004748CD add esp, 0x04
    if (c.eax == 0) goto loc_00474909;  // 004748D2 jz 0x00474909
    if (c.ebp < R32(c.esp + 0x18u)) {  // 004748D8 jnb 0x004748E2
        c.eax = R32(c.esp + 0x10u);  // 004748DA mov eax, [esp+0x10]
        c.eax = c.eax + c.edi;  // 004748DE add eax, edi
        goto loc_004748F7;  // 004748E0 jmp 0x004748F7
    }
    c.ecx = c.esi + 0x3u;  // 004748E2 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 004748E5 push ecx
    Push(c, c.esi);  // 004748E6 push esi
    c.ecx = c.esp + 0x18u;  // 004748E7 lea ecx, [esp+0x18]
    CallAt(c, 0x00015A90, 0x004748F0);  // 004748EB call 0x00015A90
    c.edx = R32(c.esp + 0x10u);  // 004748F0 mov edx, [esp+0x10]
    c.eax = c.edi + c.edx * 1;  // 004748F4 lea eax, [edi+edx*1]
loc_004748F7:
    c.eax = R32(c.eax);  // 004748F7 mov eax, [eax]
    Push(c, c.eax);  // 004748F9 push eax
    CallAt(c, R32(0x92221Cu), 0x00474900);  // 004748FA call [0x0092221C]
    c.esp = c.esp + 0x4u;  // 00474900 add esp, 0x04
    if (c.eax == 0) goto loc_00474909;  // 00474905 jz 0x00474909
    SetLow8(c.ebx, 0x1u);  // 00474907 mov bl, 0x01
loc_00474909:
    c.ecx = R32(c.esp + 0x18u);  // 00474909 mov ecx, [esp+0x18]
    c.esi = c.esi + 1u;  // 0047490D inc esi
    c.edx = 0u;  // 0047490E xor edx, edx
    c.eax = c.esi - 0x1u;  // 00474910 lea eax, [esi-0x01]
    c.edi = c.edi + 0x4u;  // 00474913 add edi, 0x04
    SetLow8(c.edx, (int32_t(c.eax) < int32_t(c.ecx)) ? 1u : 0u);  // 00474918 setl dl
    c.eax = c.edx;  // 0047491B mov eax, edx
    if (c.eax != 0) goto loc_004748A0;  // 0047491F jnz 0x004748A0
    c.edi = 0u;  // 00474925 xor edi, edi
loc_00474927:
    Push(c, c.edi);  // 00474927 push edi
    CallAt(c, 0x0011E540, 0x0047492D);  // 00474928 call 0x0011E540
    c.esp = c.esp + 0x4u;  // 0047492D add esp, 0x04
    if ((c.ebx & 0xFF) != 0) goto loc_00474880;  // 00474932 jnz 0x00474880
    c.eax = R32(c.esp + 0x10u);  // 00474938 mov eax, [esp+0x10]
    ua = c.eax; ub = c.edi;
    c.edi = Pop(c);  // 0047493E pop edi
    c.esi = Pop(c);  // 0047493F pop esi
    c.ebp = Pop(c);  // 00474940 pop ebp
    W8(c.esp + 0x18u, uint8_t((c.ebx & 0xFF)));  // 00474941 mov byte ptr [esp+0x18], bl
    c.ebx = Pop(c);  // 00474945 pop ebx
    if (ua != ub) {  // 00474946 jz 0x00474951
        Push(c, c.eax);  // 00474948 push eax
        CallAt(c, 0x002F5E10, 0x0047494E);  // 00474949 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0047494E add esp, 0x04
    }
    c.ecx = c.esp + 0x1Cu;  // 00474951 lea ecx, [esp+0x1C]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 00474955 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00474962);  // 0047495D call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 00474962 mov ecx, [esp+0x0C]
    W32(c.fs_base, c.ecx);  // 00474966 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x18u;  // 0047496D add esp, 0x18
    return Ret(c);  // 00474970 ret
}

// BroLvl_oran_Event3OutsideLines (004778E0): calls BroLvl_oran_Call ("ORA_E03L04_HAW_SoldierTak"), BroLvl_oran_Call_474FA0 ("ORA_E03L05_BLO_CanDoSarge"), the script interface's GScr_GetNode ("targetname", "node_event3_outside_0"), the script interface's GScr_SetGoalPosFromNode, Scr_Wait, BroLvl_oran_Call ("ORA_E03L03_HAW_DenleyOnMe"), the script interface's Scr_QueueNotify (notify hashes 0xFFFFFFFF, 0x3E800000, 0x536B74F0); sets to 1 the byte +0x2C of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_oran_Event3OutsideLines(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 004778E0 push 0xFFFFFFFF
    Push(c, 0x340374u);  // 004778E2 push 0x340374
    c.eax = R32(c.fs_base);  // 004778E7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004778ED push eax
    W32(c.fs_base, c.esp);  // 004778EE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 004778F5 sub esp, 0x10
    Push(c, c.ebx);  // 004778F8 push ebx
    Push(c, c.ecx);  // 004778F9 push ecx
    c.ecx = c.esp;  // 004778FA mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 004778FC mov [esp+0x14], esp
    Push(c, 0x7F9D90u);  // 00477900 push 0x7F9D90
    CallAt(c, 0x0011EB50, 0x0047790A);  // 00477905 call 0x0011EB50
    Push(c, c.ecx);  // 0047790A push ecx
    c.ecx = R32(0x921D04u);  // 0047790B mov ecx, [0x00921D04]
    c.edx = R32(c.ecx + 0x85Cu);  // 00477911 mov edx, [ecx+0x85C]
    c.eax = c.esp;  // 00477917 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00477919 mov [esp+0x18], esp
    W32(c.eax, c.edx);  // 0047791D mov [eax], edx
    CallAt(c, 0x00470FE0, 0x00477924);  // 0047791F call 0x00470FE0
    c.esp = c.esp + 0x4u;  // 00477924 add esp, 0x04
    c.ecx = c.esp;  // 00477927 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 00477929 mov [esp+0x14], esp
    Push(c, 0x7F9D74u);  // 0047792D push 0x7F9D74
    CallAt(c, 0x0011EB50, 0x00477937);  // 00477932 call 0x0011EB50
    Push(c, c.ecx);  // 00477937 push ecx
    c.ecx = R32(0x921D04u);  // 00477938 mov ecx, [0x00921D04]
    c.edx = R32(c.ecx + 0x850u);  // 0047793E mov edx, [ecx+0x850]
    c.eax = c.esp;  // 00477944 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00477946 mov [esp+0x18], esp
    W32(c.eax, c.edx);  // 0047794A mov [eax], edx
    CallAt(c, 0x00474FA0, 0x00477951);  // 0047794C call 0x00474FA0
    c.esp = c.esp + 0x8u;  // 00477951 add esp, 0x08
    Push(c, 0x82DDA8u);  // 00477954 push 0x82DDA8
    c.ecx = c.esp + 0x10u;  // 00477959 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00477962);  // 0047795D call 0x0011EB50
    c.ebx = 0u;  // 00477962 xor ebx, ebx
    Push(c, 0x7F9D5Cu);  // 00477964 push 0x7F9D5C
    c.ecx = c.esp + 0xCu;  // 00477969 lea ecx, [esp+0x0C]
    W32(c.esp + 0x20u, c.ebx);  // 0047796D mov [esp+0x20], ebx
    CallAt(c, 0x0011EB50, 0x00477976);  // 00477971 call 0x0011EB50
    Push(c, c.ebx);  // 00477976 push ebx
    Push(c, c.ebx);  // 00477977 push ebx
    c.eax = c.esp + 0x14u;  // 00477978 lea eax, [esp+0x14]
    Push(c, c.eax);  // 0047797C push eax
    c.ecx = c.esp + 0x14u;  // 0047797D lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00477981 push ecx
    W8(c.esp + 0x2Cu, uint8_t(0x1u));  // 00477982 mov byte ptr [esp+0x2C], 0x01
    CallAt(c, R32(0x9221CCu), 0x0047798D);  // 00477987 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0047798D add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x4u, c.eax);  // 00477993 mov [esp+0x04], eax
    if (ua == ub) {  // 00477997 jnz 0x0047799D
        W32(c.esp + 0x4u, c.ebx);  // 00477999 mov [esp+0x04], ebx
    }
    c.edx = R32(0x921D04u);  // 0047799D mov edx, [0x00921D04]
    c.eax = R32(c.edx + 0x85Cu);  // 004779A3 mov eax, [edx+0x85C]
    c.ecx = c.esp + 0x4u;  // 004779A9 lea ecx, [esp+0x04]
    Push(c, c.ecx);  // 004779AD push ecx
    Push(c, c.eax);  // 004779AE push eax
    CallAt(c, R32(0x922688u), 0x004779B5);  // 004779AF call [0x00922688]
    c.esp = c.esp + 0x8u;  // 004779B5 add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 004779B8 lea ecx, [esp+0x08]
    W8(c.esp + 0x1Cu, uint8_t((c.ebx & 0xFF)));  // 004779BC mov byte ptr [esp+0x1C], bl
    CallAt(c, 0x0011D640, 0x004779C5);  // 004779C0 call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 004779C5 lea ecx, [esp+0x0C]
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 004779C9 mov dword ptr [esp+0x1C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004779D6);  // 004779D1 call 0x0011D640
    Push(c, 0x3E800000u);  // 004779D6 push 0x3E800000
    CallAt(c, 0x0011E4F0, 0x004779E0);  // 004779DB call 0x0011E4F0
    c.ecx = c.esp;  // 004779E0 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 004779E2 mov [esp+0x14], esp
    Push(c, 0x7F9D40u);  // 004779E6 push 0x7F9D40
    CallAt(c, 0x0011EB50, 0x004779F0);  // 004779EB call 0x0011EB50
    c.edx = R32(0x921D04u);  // 004779F0 mov edx, [0x00921D04]
    Push(c, c.ecx);  // 004779F6 push ecx
    c.ecx = R32(c.edx + 0x85Cu);  // 004779F7 mov ecx, [edx+0x85C]
    c.eax = c.esp;  // 004779FD mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 004779FF mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 00477A03 mov [eax], ecx
    CallAt(c, 0x00470FE0, 0x00477A0A);  // 00477A05 call 0x00470FE0
    c.eax = R32(0x921D04u);  // 00477A0A mov eax, [0x00921D04]
    c.esp = c.esp + 0x8u;  // 00477A0F add esp, 0x08
    if (c.eax != c.ebx) {  // 00477A14 jz 0x00477A19
        c.ebx = c.eax + 0x4u;  // 00477A16 lea ebx, [eax+0x04]
    }
    c.edx = R32(c.ebx);  // 00477A19 mov edx, [ebx]
    Push(c, 0x536B74F0u);  // 00477A1B push 0x536B74F0
    Push(c, c.edx);  // 00477A20 push edx
    CallAt(c, R32(0x9221A4u), 0x00477A27);  // 00477A21 call [0x009221A4]
    c.ecx = R32(c.esp + 0x1Cu);  // 00477A27 mov ecx, [esp+0x1C]
    c.esp = c.esp + 0x8u;  // 00477A2B add esp, 0x08
    W32(c.fs_base, c.ecx);  // 00477A2E mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00477A35 pop ebx
    c.esp = c.esp + 0x1Cu;  // 00477A36 add esp, 0x1C
    return Ret(c);  // 00477A39 ret
}

// BroLvl_oran_EndOn_DynArray_Resize (0048DFD0): calls the script interface's Scr_EndOn, DynArray_Resize, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, DynArray_Resize, BroLvl_oran_GetTime_ReserveEntries16, Scr_WaitFrames; sets to 1 the byte +0x14 of an object it holds (the level object for a notify)
void BroLvl_oran_EndOn_DynArray_Resize(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x921D04u);  // 0048DFD0 mov eax, [0x00921D04]
    c.esp = c.esp - 0xCu;  // 0048DFD5 sub esp, 0x0C
    ua = c.eax;
    Push(c, c.ebx);  // 0048DFDA push ebx
    Push(c, c.ebp);  // 0048DFDB push ebp
    Push(c, c.esi);  // 0048DFDC push esi
    Push(c, c.edi);  // 0048DFDD push edi
    if (ua != 0) {  // 0048DFDE jz 0x0048DFE5
        c.eax = c.eax + 0x4u;  // 0048DFE0 add eax, 0x04
        goto loc_0048DFE7;  // 0048DFE3 jmp 0x0048DFE7
    }
    c.eax = 0u;  // 0048DFE5 xor eax, eax
loc_0048DFE7:
    c.eax = R32(c.eax);  // 0048DFE7 mov eax, [eax]
    Push(c, 0x1074CEC6u);  // 0048DFE9 push 0x1074CEC6
    Push(c, c.eax);  // 0048DFEE push eax
    CallAt(c, R32(0x922188u), 0x0048DFF5);  // 0048DFEF call [0x00922188]
    c.esp = c.esp + 0x8u;  // 0048DFF5 add esp, 0x08
    W8(c.esp + 0x14u, uint8_t(0x1u));  // 0048DFF8 mov byte ptr [esp+0x14], 0x01
    c.ecx = c.ecx;  // 0048DFFD lea ecx, [ecx]
loc_0048E000:
    c.eax = R32(0x921D04u);  // 0048E000 mov eax, [0x00921D04]
    c.ecx = R32(c.eax + 0x9E0u);  // 0048E005 mov ecx, [eax+0x9E0]
    c.edx = 0u;  // 0048E00B xor edx, edx
    SetLow8(c.edx, (int32_t(c.ecx) > 0) ? 1u : 0u);  // 0048E00F setnle dl
    c.ecx = c.edx;  // 0048E012 mov ecx, edx
    if (c.ecx == 0) goto loc_0048E0E3;  // 0048E016 jz 0x0048E0E3
    c.ebp = 0u;  // 0048E01C xor ebp, ebp
    c.edi = 0x1u;  // 0048E01E mov edi, 0x01
loc_0048E023:
    c.esi = c.eax + 0x9D8u;  // 0048E023 lea esi, [eax+0x9D8]
    c.eax = R32(c.esi + 0x8u);  // 0048E029 mov eax, [esi+0x08]
    c.ebx = c.edi - 0x1u;  // 0048E02C lea ebx, [edi-0x01]
    if (c.ebx >= c.eax) {  // 0048E031 jb 0x0048E03F
        c.eax = c.edi + 0x3u;  // 0048E033 lea eax, [edi+0x03]
        Push(c, c.eax);  // 0048E036 push eax
        Push(c, c.edi);  // 0048E037 push edi
        c.ecx = c.esi;  // 0048E038 mov ecx, esi
        CallAt(c, 0x00015A90, 0x0048E03F);  // 0048E03A call 0x00015A90
    }
    c.eax = R32(c.esi);  // 0048E03F mov eax, [esi]
    c.eax = c.eax + c.ebp;  // 0048E041 add eax, ebp
    c.eax = R32(c.eax);  // 0048E043 mov eax, [eax]
    Push(c, c.eax);  // 0048E045 push eax
    CallAt(c, 0x0011DB20, 0x0048E04B);  // 0048E046 call 0x0011DB20
    c.esi = c.eax;  // 0048E04B mov esi, eax
    c.esp = c.esp + 0x4u;  // 0048E04D add esp, 0x04
    if (c.esi == 0) {  // 0048E052 jnz 0x0048E059
        c.esi = 0x922E94u;  // 0048E054 mov esi, 0x922E94
    }
    Push(c, 0x19C98AF3u);  // 0048E059 push 0x19C98AF3
    c.ecx = c.esi;  // 0048E05E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0048E065);  // 0048E060 call 0x0011DB70
    if (c.eax == 0) {  // 0048E067 jnz 0x0048E084
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0048E069 mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x18u, uint8_t((c.ecx & 0xFF)));  // 0048E06F mov byte ptr [esp+0x18], cl
        c.edx = R32(c.esp + 0x18u);  // 0048E073 mov edx, [esp+0x18]
        Push(c, c.edx);  // 0048E077 push edx
        Push(c, 0x19C98AF3u);  // 0048E078 push 0x19C98AF3
        c.ecx = c.esi;  // 0048E07D mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0048E084);  // 0048E07F call 0x0011EA10
    }
    if (uint32_t(R8(c.eax)) == 0x0u) {  // 0048E087 jnz 0x0048E0C9
        c.esi = R32(0x921D04u);  // 0048E089 mov esi, [0x00921D04]
        c.eax = R32(c.esi + 0x9E0u);  // 0048E08F mov eax, [esi+0x9E0]
        c.esi = c.esi + 0x9D8u;  // 0048E095 add esi, 0x9D8
        if (c.ebx >= c.eax) {  // 0048E09D jb 0x0048E0AB
            c.eax = c.edi + 0x3u;  // 0048E09F lea eax, [edi+0x03]
            Push(c, c.eax);  // 0048E0A2 push eax
            Push(c, c.edi);  // 0048E0A3 push edi
            c.ecx = c.esi;  // 0048E0A4 mov ecx, esi
            CallAt(c, 0x00015A90, 0x0048E0AB);  // 0048E0A6 call 0x00015A90
        }
        c.eax = R32(c.esi);  // 0048E0AB mov eax, [esi]
        c.ecx = R32(c.esp + 0x14u);  // 0048E0AD mov ecx, [esp+0x14]
        c.edx = R32(c.eax + c.ebp * 1);  // 0048E0B1 mov edx, [eax+ebp*1]
        Push(c, c.ecx);  // 0048E0B4 push ecx
        c.eax = c.eax + c.ebp;  // 0048E0B5 add eax, ebp
        Push(c, c.ecx);  // 0048E0B7 push ecx
        c.ecx = c.esp;  // 0048E0B8 mov ecx, esp
        c.eax = c.esp + 0x1Bu;  // 0048E0BA lea eax, [esp+0x1B]
        Push(c, c.eax);  // 0048E0BE push eax
        W32(c.ecx, c.edx);  // 0048E0BF mov [ecx], edx
        CallAt(c, 0x0048ADC0, 0x0048E0C6);  // 0048E0C1 call 0x0048ADC0
        c.esp = c.esp + 0xCu;  // 0048E0C6 add esp, 0x0C
    }
    c.eax = R32(0x921D04u);  // 0048E0C9 mov eax, [0x00921D04]
    c.edx = R32(c.eax + 0x9E0u);  // 0048E0CE mov edx, [eax+0x9E0]
    c.edi = c.edi + 1u;  // 0048E0D4 inc edi
    c.ecx = c.edi - 0x1u;  // 0048E0D5 lea ecx, [edi-0x01]
    c.ebp = c.ebp + 0x4u;  // 0048E0D8 add ebp, 0x04
    if (int32_t(c.ecx) < int32_t(c.edx)) goto loc_0048E023;  // 0048E0DD jl 0x0048E023
loc_0048E0E3:
    Push(c, 0x0u);  // 0048E0E3 push 0x00
    W8(c.esp + 0x18u, uint8_t(0x0u));  // 0048E0E5 mov byte ptr [esp+0x18], 0x00
    CallAt(c, 0x0011E540, 0x0048E0EF);  // 0048E0EA call 0x0011E540
    c.esp = c.esp + 0x4u;  // 0048E0EF add esp, 0x04
    goto loc_0048E000;  // 0048E0F2 jmp 0x0048E000
}

// BroLvl_oran_FindLevelVehicleByTargetname_SetHealth_flakvierling_0 (004A2480): calls BroScr_FindLevelVehicleByTargetname ("flakvierling_0"), the script interface's ScrEnt_SetHealth, BroScr_SetFlakManned, DynArray_Resize, the script interface's Scr_ActorStopUseTurret, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's Scr_QueueNotify; threads of BroLvl_oran_Event7AtFlak
void BroLvl_oran_FindLevelVehicleByTargetname_SetHealth_flakvierling_0(X86Context& c) {
    c.esp = c.esp - 0x8u;  // 004A2480 sub esp, 0x08
    Push(c, c.esi);  // 004A2483 push esi
    Push(c, c.ecx);  // 004A2484 push ecx
    c.ecx = c.esp;  // 004A2485 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 004A2487 mov [esp+0x08], esp
    Push(c, 0x7F90CCu);  // 004A248B push 0x7F90CC
    CallAt(c, 0x0011EB50, 0x004A2495);  // 004A2490 call 0x0011EB50
    c.eax = c.esp + 0x8u;  // 004A2495 lea eax, [esp+0x08]
    Push(c, c.eax);  // 004A2499 push eax
    CallAt(c, 0x001366B0, 0x004A249F);  // 004A249A call 0x001366B0
    c.ecx = R32(c.esp + 0xCu);  // 004A249F mov ecx, [esp+0x0C]
    Push(c, c.ecx);  // 004A24A3 push ecx
    CallAt(c, R32(0x922214u), 0x004A24AA);  // 004A24A4 call [0x00922214]
    c.esp = c.esp + 0xCu;  // 004A24AA add esp, 0x0C
    if (c.eax != 0) {  // 004A24AF jz 0x004A24E2
        c.edx = R32(c.esp + 0x4u);  // 004A24B1 mov edx, [esp+0x04]
        Push(c, 0x1F4u);  // 004A24B5 push 0x1F4
        Push(c, c.edx);  // 004A24BA push edx
        CallAt(c, R32(0x922B94u), 0x004A24C1);  // 004A24BB call [0x00922B94]
        c.esp = c.esp + 0x4u;  // 004A24C1 add esp, 0x04
        c.eax = c.esp;  // 004A24C4 mov eax, esp
        W32(c.esp + 0xCu, c.esp);  // 004A24C6 mov [esp+0x0C], esp
        Push(c, c.ecx);  // 004A24CA push ecx
        W8(c.eax, uint8_t(0x0u));  // 004A24CB mov byte ptr [eax], 0x00
        c.ecx = R32(c.esp + 0xCu);  // 004A24CE mov ecx, [esp+0x0C]
        c.eax = c.esp;  // 004A24D2 mov eax, esp
        W32(c.esp + 0x10u, c.esp);  // 004A24D4 mov [esp+0x10], esp
        W32(c.eax, c.ecx);  // 004A24D8 mov [eax], ecx
        CallAt(c, 0x0015AA80, 0x004A24DF);  // 004A24DA call 0x0015AA80
        c.esp = c.esp + 0x8u;  // 004A24DF add esp, 0x08
    }
    c.esi = R32(0x921D04u);  // 004A24E2 mov esi, [0x00921D04]
    c.eax = R32(c.esi + 0x8D0u);  // 004A24E8 mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 004A24EE add esi, 0x8C8
    if (int32_t(c.eax) == 0) {  // 004A24F6 jnbe 0x004A2503
        Push(c, 0x4u);  // 004A24F8 push 0x04
        Push(c, 0x1u);  // 004A24FA push 0x01
        c.ecx = c.esi;  // 004A24FC mov ecx, esi
        CallAt(c, 0x00015A90, 0x004A2503);  // 004A24FE call 0x00015A90
    }
    c.esi = R32(c.esi);  // 004A2503 mov esi, [esi]
    c.edx = R32(c.esi);  // 004A2505 mov edx, [esi]
    Push(c, c.edx);  // 004A2507 push edx
    CallAt(c, R32(0x922730u), 0x004A250E);  // 004A2508 call [0x00922730]
    c.eax = R32(0x921D04u);  // 004A250E mov eax, [0x00921D04]
    c.esp = c.esp + 0x4u;  // 004A2513 add esp, 0x04
    if (c.eax != 0) {  // 004A2518 jz 0x004A251F
        c.eax = c.eax + 0x4u;  // 004A251A add eax, 0x04
        goto loc_004A2521;  // 004A251D jmp 0x004A2521
    }
    c.eax = 0u;  // 004A251F xor eax, eax
loc_004A2521:
    c.esi = R32(c.eax);  // 004A2521 mov esi, [eax]
    Push(c, 0xCu);  // 004A2523 push 0x0C
    CallAt(c, R32(0x922928u), 0x004A252B);  // 004A2525 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004A252B add esp, 0x04
    if (c.eax != 0) {  // 004A2530 jz 0x004A2544
        W32(c.eax, 0x7F5BA0u);  // 004A2532 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x49D290u);  // 004A2538 mov dword ptr [eax+0x04], 0x49D290
        W32(c.eax + 0x8u, c.esi);  // 004A253F mov [eax+0x08], esi
        goto loc_004A2546;  // 004A2542 jmp 0x004A2546
    }
    c.eax = 0u;  // 004A2544 xor eax, eax
loc_004A2546:
    Push(c, 0x0u);  // 004A2546 push 0x00
    Push(c, c.eax);  // 004A2548 push eax
    Push(c, c.esi);  // 004A2549 push esi
    Push(c, 0x0u);  // 004A254A push 0x00
    Push(c, 0x0u);  // 004A254C push 0x00
    Push(c, 0x0u);  // 004A254E push 0x00
    CallAt(c, R32(0x92216Cu), 0x004A2556);  // 004A2550 call [0x0092216C]
    c.eax = R32(0x921D04u);  // 004A2556 mov eax, [0x00921D04]
    c.esp = c.esp + 0x18u;  // 004A255B add esp, 0x18
    if (c.eax != 0) {  // 004A2560 jz 0x004A2567
        c.eax = c.eax + 0x4u;  // 004A2562 add eax, 0x04
        goto loc_004A2569;  // 004A2565 jmp 0x004A2569
    }
    c.eax = 0u;  // 004A2567 xor eax, eax
loc_004A2569:
    c.esi = R32(c.eax);  // 004A2569 mov esi, [eax]
    Push(c, 0xCu);  // 004A256B push 0x0C
    CallAt(c, R32(0x922928u), 0x004A2573);  // 004A256D call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004A2573 add esp, 0x04
    if (c.eax != 0) {  // 004A2578 jz 0x004A258C
        W32(c.eax, 0x7F5BA0u);  // 004A257A mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x491CA0u);  // 004A2580 mov dword ptr [eax+0x04], 0x491CA0
        W32(c.eax + 0x8u, c.esi);  // 004A2587 mov [eax+0x08], esi
        goto loc_004A258E;  // 004A258A jmp 0x004A258E
    }
    c.eax = 0u;  // 004A258C xor eax, eax
loc_004A258E:
    Push(c, 0x0u);  // 004A258E push 0x00
    Push(c, c.eax);  // 004A2590 push eax
    Push(c, c.esi);  // 004A2591 push esi
    Push(c, 0x0u);  // 004A2592 push 0x00
    Push(c, 0x0u);  // 004A2594 push 0x00
    Push(c, 0x0u);  // 004A2596 push 0x00
    CallAt(c, R32(0x92216Cu), 0x004A259E);  // 004A2598 call [0x0092216C]
    c.eax = R32(0x921D04u);  // 004A259E mov eax, [0x00921D04]
    c.esp = c.esp + 0x18u;  // 004A25A3 add esp, 0x18
    if (c.eax != 0) {  // 004A25A8 jz 0x004A25AF
        c.eax = c.eax + 0x4u;  // 004A25AA add eax, 0x04
        goto loc_004A25B1;  // 004A25AD jmp 0x004A25B1
    }
    c.eax = 0u;  // 004A25AF xor eax, eax
loc_004A25B1:
    c.eax = R32(c.eax);  // 004A25B1 mov eax, [eax]
    Push(c, 0x2268ED0u);  // 004A25B3 push 0x2268ED0
    Push(c, c.eax);  // 004A25B8 push eax
    CallAt(c, R32(0x9221A4u), 0x004A25BF);  // 004A25B9 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 004A25BF add esp, 0x08
    c.esi = Pop(c);  // 004A25C2 pop esi
    c.esp = c.esp + 0x8u;  // 004A25C3 add esp, 0x08
    return Ret(c);  // 004A25C6 ret
}

// BroLvl_oran_PlayLevelMusic_ScrIface_Alloc_ORA_E01_MXBG_Rail (004AF3E0): calls BroScr_PlayLevelMusic ("ORA_E01_MXBG_Rail"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, BroScr_PlayLevelMusic, BroLvl_oran_IntroCutscene, BroLvl_oran_Event1Convoy, BroLvl_oran_Event3Start, BroLvl_oran_Event4Hangar1, BroLvl_oran_Event4SupplyDepot, BroLvl_oran_FlakGunners, a tail jump to BroLvl_oran_Event6Flakvierling
void BroLvl_oran_PlayLevelMusic_ScrIface_Alloc_ORA_E01_MXBG_Rail(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ecx);  // 004AF3E0 push ecx
    c.eax = R32(0x921D04u);  // 004AF3E1 mov eax, [0x00921D04]
    c.eax = R32(c.eax + 0x95Cu);  // 004AF3E6 mov eax, [eax+0x95C]
    ua = c.eax;
    Push(c, c.esi);  // 004AF3EE push esi
    Push(c, c.ecx);  // 004AF3EF push ecx
    W32(c.esp + 0x8u, c.esp);  // 004AF3F0 mov [esp+0x08], esp
    c.ecx = c.esp;  // 004AF3F4 mov ecx, esp
    if (int32_t(ua) > 0) goto loc_004AF454;  // 004AF3F6 jnle 0x004AF454
    Push(c, 0x7FCE9Cu);  // 004AF3F8 push 0x7FCE9C
    CallAt(c, 0x0011EB50, 0x004AF402);  // 004AF3FD call 0x0011EB50
    CallAt(c, 0x00182670, 0x004AF407);  // 004AF402 call 0x00182670
    c.eax = R32(0x921D04u);  // 004AF407 mov eax, [0x00921D04]
    c.esp = c.esp + 0x4u;  // 004AF40C add esp, 0x04
    if (c.eax != 0) {  // 004AF411 jz 0x004AF418
        c.eax = c.eax + 0x4u;  // 004AF413 add eax, 0x04
        goto loc_004AF41A;  // 004AF416 jmp 0x004AF41A
    }
    c.eax = 0u;  // 004AF418 xor eax, eax
loc_004AF41A:
    c.esi = R32(c.eax);  // 004AF41A mov esi, [eax]
    Push(c, 0xCu);  // 004AF41C push 0x0C
    CallAt(c, R32(0x922928u), 0x004AF424);  // 004AF41E call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004AF424 add esp, 0x04
    if (c.eax != 0) {  // 004AF429 jz 0x004AF43D
        W32(c.eax, 0x7F5BA0u);  // 004AF42B mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x466360u);  // 004AF431 mov dword ptr [eax+0x04], 0x466360
        W32(c.eax + 0x8u, c.esi);  // 004AF438 mov [eax+0x08], esi
        goto loc_004AF43F;  // 004AF43B jmp 0x004AF43F
    }
    c.eax = 0u;  // 004AF43D xor eax, eax
loc_004AF43F:
    Push(c, 0x0u);  // 004AF43F push 0x00
    Push(c, c.eax);  // 004AF441 push eax
    Push(c, c.esi);  // 004AF442 push esi
    Push(c, 0x0u);  // 004AF443 push 0x00
    Push(c, 0x0u);  // 004AF445 push 0x00
    Push(c, 0x0u);  // 004AF447 push 0x00
    CallAt(c, R32(0x92216Cu), 0x004AF44F);  // 004AF449 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 004AF44F add esp, 0x18
    goto loc_004AF472;  // 004AF452 jmp 0x004AF472
loc_004AF454:
    if (int32_t(c.eax) <= int32_t(0x3u)) {  // 004AF457 jnle 0x004AF460
        Push(c, 0x7F8C84u);  // 004AF459 push 0x7F8C84
        goto loc_004AF465;  // 004AF45E jmp 0x004AF465
    }
    Push(c, 0x7FCC80u);  // 004AF460 push 0x7FCC80
loc_004AF465:
    CallAt(c, 0x0011EB50, 0x004AF46A);  // 004AF465 call 0x0011EB50
    CallAt(c, 0x00182670, 0x004AF46F);  // 004AF46A call 0x00182670
    c.esp = c.esp + 0x4u;  // 004AF46F add esp, 0x04
loc_004AF472:
    c.ecx = R32(0x921D04u);  // 004AF472 mov ecx, [0x00921D04]
    c.eax = R32(c.ecx + 0x95Cu);  // 004AF478 mov eax, [ecx+0x95C]
    if (int32_t(c.eax) > 0) goto loc_004AF4A6;  // 004AF480 jnle 0x004AF4A6
    CallAt(c, 0x004ACE50, 0x004AF487);  // 004AF482 call 0x004ACE50
    c.eax = R32(0x921D04u);  // 004AF487 mov eax, [0x00921D04]
    if (c.eax != 0) {  // 004AF48E jz 0x004AF495
        c.eax = c.eax + 0x4u;  // 004AF490 add eax, 0x04
        goto loc_004AF497;  // 004AF493 jmp 0x004AF497
    }
    c.eax = 0u;  // 004AF495 xor eax, eax
loc_004AF497:
    c.edx = R32(c.eax);  // 004AF497 mov edx, [eax]
    Push(c, c.ecx);  // 004AF499 push ecx
    c.ecx = c.esp;  // 004AF49A mov ecx, esp
    W32(c.ecx, c.edx);  // 004AF49C mov [ecx], edx
    CallAt(c, 0x004A3490, 0x004AF4A3);  // 004AF49E call 0x004A3490
    c.esp = c.esp + 0x4u;  // 004AF4A3 add esp, 0x04
loc_004AF4A6:
    c.eax = R32(0x921D04u);  // 004AF4A6 mov eax, [0x00921D04]
    if (int32_t(R32(c.eax + 0x95Cu)) <= int32_t(0x1u)) {  // 004AF4B2 jnle 0x004AF4B9
        CallAt(c, 0x004A9E20, 0x004AF4B9);  // 004AF4B4 call 0x004A9E20
    }
    c.ecx = R32(0x921D04u);  // 004AF4B9 mov ecx, [0x00921D04]
    if (int32_t(R32(c.ecx + 0x95Cu)) <= int32_t(0x3u)) {  // 004AF4C6 jnle 0x004AF4CD
        CallAt(c, 0x004AF0E0, 0x004AF4CD);  // 004AF4C8 call 0x004AF0E0
    }
    c.edx = R32(0x921D04u);  // 004AF4CD mov edx, [0x00921D04]
    c.eax = R32(c.edx + 0x95Cu);  // 004AF4D3 mov eax, [edx+0x95C]
    c.esi = 0x4u;  // 004AF4D9 mov esi, 0x04
    if (int32_t(c.eax) <= int32_t(c.esi)) {  // 004AF4E0 jnle 0x004AF4E7
        CallAt(c, 0x004AAD10, 0x004AF4E7);  // 004AF4E2 call 0x004AAD10
    }
    c.eax = R32(0x921D04u);  // 004AF4E7 mov eax, [0x00921D04]
    if (int32_t(R32(c.eax + 0x95Cu)) <= int32_t(c.esi)) {  // 004AF4F2 jnle 0x004AF4F9
        CallAt(c, 0x00481520, 0x004AF4F9);  // 004AF4F4 call 0x00481520
    }
    c.ecx = R32(0x921D04u);  // 004AF4F9 mov ecx, [0x00921D04]
    if (int32_t(R32(c.ecx + 0x95Cu)) <= int32_t(0x5u)) {  // 004AF506 jnle 0x004AF511
        c.esi = Pop(c);  // 004AF508 pop esi
        c.esp = c.esp + 0x4u;  // 004AF509 add esp, 0x04
        return Jump(c, 0x004A5C00);  // 004AF50C jmp 0x004A5C00
    }
    c.esi = Pop(c);  // 004AF511 pop esi
    c.ecx = Pop(c);  // 004AF512 pop ecx
    return Ret(c);  // 004AF513 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0046A340) { decomp::BroLvl_oran_AttachNotebook(ctx); }
DECOMP_FUNC(0046A530) { decomp::BroLvl_oran_SetCutsceneModels_2(ctx); }
DECOMP_FUNC(0046BAA0) { decomp::BroLvl_oran_EndOn_Wait_Spit_By_1(ctx); }
DECOMP_FUNC(0046C0C0) { decomp::BroLvl_oran_EndOn_GetOrigin(ctx); }
DECOMP_FUNC(0046CB00) { decomp::Bro_oran_event1__Event2_Gate_Guy(ctx); }
DECOMP_FUNC(0046D880) { decomp::BroLvl_oran_Wait_GetOrigin_aaaaaazzzzzzzfffffzzzzzzaaaa(ctx); }
DECOMP_FUNC(00470E20) { decomp::BroLvl_oran_GetEntArray_ScrIface_Alloc(ctx); }
DECOMP_FUNC(00471370) { decomp::BroLvl_oran_EndOn_Wait_active(ctx); }
DECOMP_FUNC(00471B40) { decomp::BroLvl_oran_Event1Mg2Guy(ctx); }
DECOMP_FUNC(00472680) { decomp::BroLvl_oran_FindLevelVehicleByTargetname_GameApi_GetOwnerEntity_flakvierling_1(ctx); }
DECOMP_FUNC(00474830) { decomp::BroLvl_oran_GetEntArray_DynArray_Resize(ctx); }
DECOMP_FUNC(004778E0) { decomp::BroLvl_oran_Event3OutsideLines(ctx); }
DECOMP_FUNC(0048DFD0) { decomp::BroLvl_oran_EndOn_DynArray_Resize(ctx); }
DECOMP_FUNC(004A2480) { decomp::BroLvl_oran_FindLevelVehicleByTargetname_SetHealth_flakvierling_0(ctx); }
DECOMP_FUNC(004AF3E0) { decomp::BroLvl_oran_PlayLevelMusic_ScrIface_Alloc_ORA_E01_MXBG_Rail(ctx); }
