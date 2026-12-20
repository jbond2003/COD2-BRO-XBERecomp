// script / KASSRINE mission section, agent 2 round 40: kassrine level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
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

// BroLvl_kasserine_NebelwerferBomb (00535340): calls the script interface's GScr_GetEntArray ("mimi_charge_active"), the script interface's Ent_SetRefFlagEF, the script interface's GScr_PlaySound ("Plant_Bomb"), the script interface's GScr_GetCurrentZoneId, the script interface's ScrHudElem_Set_04, the script interface's ScrHudElem_Set_08, the script interface's ScrHudElem_Set_14, the script interface's ScrHudElem_Set_18, the script interface's HudElem_SetShaderTimer8 ("stopwatch"), Scr_Wait, the script interface's GScr_HudDestroy, the script interface's ScrEnt_GetOrigin, the script interface's GScr_RadiusDamage, the script interface's GScr_PlaySound ("nebelwerfer_death"), the script interface's GScr_PlaySound ("vehicle_explode"), the script interface's ScrEnt_GetOrigin, the script interface's GScr_Earthquake, Scr_Wait, the script interface's GScr_Delete, the script interface's GScr_SetModel ("p_sta_desert_nebelwerfer_d1.xmp"), the script interface's Scr_QueueNotify (notify hashes 0xFFFFFFFF, 0x42700000, 0x40A00000, 0x41200000, 0x42C80000, 0x43160000, 0x450CA000, 0x40000000, 0x3EB851EC, 0x3E99999A, 0x5B5BA628); sets to 1 the bytes +0x938, +0x9A4 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_kasserine_NebelwerferBomb(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 00535340 push 0xFFFFFFFF
    Push(c, 0x349AB6u);  // 00535342 push 0x349AB6
    c.eax = R32(c.fs_base);  // 00535347 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0053534D push eax
    W32(c.fs_base, c.esp);  // 0053534E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x20u;  // 00535355 sub esp, 0x20
    Push(c, c.ebx);  // 00535358 push ebx
    c.ebx = R32(c.esp + 0x38u);  // 00535359 mov ebx, [esp+0x38]
    Push(c, c.ebp);  // 0053535D push ebp
    Push(c, c.esi);  // 0053535E push esi
    Push(c, c.edi);  // 0053535F push edi
    Push(c, c.ebx);  // 00535360 push ebx
    c.eax = c.esp + 0x14u;  // 00535361 lea eax, [esp+0x14]
    Push(c, 0x802820u);  // 00535365 push 0x802820
    Push(c, c.eax);  // 0053536A push eax
    CallAt(c, 0x0011A7D0, 0x00535370);  // 0053536B call 0x0011A7D0
    Push(c, 0x0u);  // 00535370 push 0x00
    Push(c, 0x0u);  // 00535372 push 0x00
    Push(c, 0x0u);  // 00535374 push 0x00
    Push(c, 0xD786B4Cu);  // 00535376 push 0xD786B4C
    Push(c, c.eax);  // 0053537B push eax
    W32(c.esp + 0x58u, 0x0u);  // 0053537C mov dword ptr [esp+0x58], 0x00
    CallAt(c, R32(0x9221C4u), 0x0053538A);  // 00535384 call [0x009221C4]
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 0053538A or ebp, 0xFFFFFFFF
    c.esp = c.esp + 0x20u;  // 0053538D add esp, 0x20
    c.ecx = c.esp + 0x10u;  // 00535390 lea ecx, [esp+0x10]
    c.edi = c.eax;  // 00535394 mov edi, eax
    W32(c.esp + 0x38u, c.ebp);  // 00535396 mov [esp+0x38], ebp
    CallAt(c, 0x0011D640, 0x0053539F);  // 0053539A call 0x0011D640
    Push(c, 0x0u);  // 0053539F push 0x00
    Push(c, c.edi);  // 005353A1 push edi
    CallAt(c, R32(0x922544u), 0x005353A8);  // 005353A2 call [0x00922544]
    c.esp = c.esp + 0x8u;  // 005353A8 add esp, 0x08
    Push(c, 0x7F69FCu);  // 005353AB push 0x7F69FC
    c.ecx = c.esp + 0x14u;  // 005353B0 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005353B9);  // 005353B4 call 0x0011EB50
    Push(c, 0x0u);  // 005353B9 push 0x00
    Push(c, 0x0u);  // 005353BB push 0x00
    Push(c, 0x0u);  // 005353BD push 0x00
    c.ecx = c.esp + 0x1Cu;  // 005353BF lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 005353C3 push ecx
    Push(c, c.edi);  // 005353C4 push edi
    W32(c.esp + 0x4Cu, 0x1u);  // 005353C5 mov dword ptr [esp+0x4C], 0x01
    CallAt(c, R32(0x9221DCu), 0x005353D3);  // 005353CD call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 005353D3 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 005353D6 lea ecx, [esp+0x10]
    W32(c.esp + 0x38u, c.ebp);  // 005353DA mov [esp+0x38], ebp
    CallAt(c, 0x0011D640, 0x005353E3);  // 005353DE call 0x0011D640
    c.edx = c.esp + 0x10u;  // 005353E3 lea edx, [esp+0x10]
    Push(c, c.edx);  // 005353E7 push edx
    W32(c.esp + 0x48u, c.ebp);  // 005353E8 mov [esp+0x48], ebp
    CallAt(c, R32(0x92248Cu), 0x005353F2);  // 005353EC call [0x0092248C]
    c.ecx = R32(c.eax);  // 005353F2 mov ecx, [eax]
    c.eax = c.ebx;  // 005353F4 mov eax, ebx
    c.eax = c.eax << 6u;  // 005353F6 shl eax, 0x06
    c.eax = c.eax + 0x40u;  // 005353F9 add eax, 0x40
    Push(c, c.eax);  // 005353FC push eax
    Push(c, c.ecx);  // 005353FD push ecx
    W32(c.esp + 0x50u, c.ecx);  // 005353FE mov [esp+0x50], ecx
    CallAt(c, R32(0x922A48u), 0x00535408);  // 00535402 call [0x00922A48]
    c.eax = R32(c.esp + 0x50u);  // 00535408 mov eax, [esp+0x50]
    Push(c, 0xF0u);  // 0053540C push 0xF0
    Push(c, c.eax);  // 00535411 push eax
    CallAt(c, R32(0x922A50u), 0x00535418);  // 00535412 call [0x00922A50]
    c.ecx = R32(c.esp + 0x58u);  // 00535418 mov ecx, [esp+0x58]
    Push(c, 0x1u);  // 0053541C push 0x01
    Push(c, c.ecx);  // 0053541E push ecx
    CallAt(c, R32(0x922A58u), 0x00535425);  // 0053541F call [0x00922A58]
    c.edx = R32(c.esp + 0x60u);  // 00535425 mov edx, [esp+0x60]
    Push(c, 0x1u);  // 00535429 push 0x01
    Push(c, c.edx);  // 0053542B push edx
    CallAt(c, R32(0x922A60u), 0x00535432);  // 0053542C call [0x00922A60]
    c.esp = c.esp + 0x24u;  // 00535432 add esp, 0x24
    Push(c, 0x7F6484u);  // 00535435 push 0x7F6484
    c.ecx = c.esp + 0x14u;  // 0053543A lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00535443);  // 0053543E call 0x0011EB50
    Push(c, 0x40u);  // 00535443 push 0x40
    Push(c, 0x40u);  // 00535445 push 0x40
    c.eax = c.esp + 0x18u;  // 00535447 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0053544B push eax
    Push(c, 0x42700000u);  // 0053544C push 0x42700000
    W32(c.esp + 0x48u, 0x2u);  // 00535451 mov dword ptr [esp+0x48], 0x02
    Push(c, 0x40A00000u);  // 00535459 push 0x40A00000
    c.ecx = c.esp + 0x58u;  // 0053545E lea ecx, [esp+0x58]
    Push(c, c.ecx);  // 00535462 push ecx
    CallAt(c, R32(0x922900u), 0x00535469);  // 00535463 call [0x00922900]
    c.esp = c.esp + 0x18u;  // 00535469 add esp, 0x18
    c.ecx = c.esp + 0x10u;  // 0053546C lea ecx, [esp+0x10]
    W32(c.esp + 0x38u, c.ebp);  // 00535470 mov [esp+0x38], ebp
    CallAt(c, 0x0011D640, 0x00535479);  // 00535474 call 0x0011D640
    Push(c, 0x40A00000u);  // 00535479 push 0x40A00000
    CallAt(c, 0x0011E4F0, 0x00535483);  // 0053547E call 0x0011E4F0
    c.edx = c.esp + 0x48u;  // 00535483 lea edx, [esp+0x48]
    Push(c, c.edx);  // 00535487 push edx
    CallAt(c, R32(0x92291Cu), 0x0053548E);  // 00535488 call [0x0092291C]
    c.esi = R32(c.esp + 0x48u);  // 0053548E mov esi, [esp+0x48]
    c.eax = c.esp + 0x2Cu;  // 00535492 lea eax, [esp+0x2C]
    Push(c, c.esi);  // 00535496 push esi
    Push(c, c.eax);  // 00535497 push eax
    CallAt(c, R32(0x922B20u), 0x0053549E);  // 00535498 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0053549E mov ecx, [eax]
    W32(c.esp + 0x28u, c.ecx);  // 005354A0 mov [esp+0x28], ecx
    c.edx = R32(c.eax + 0x4u);  // 005354A4 mov edx, [eax+0x04]
    Push(c, 0x41200000u);  // 005354A7 push 0x41200000
    Push(c, 0x42C80000u);  // 005354AC push 0x42C80000
    W32(c.esp + 0x34u, c.edx);  // 005354B1 mov [esp+0x34], edx
    c.eax = R32(c.eax + 0x8u);  // 005354B5 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x30u;  // 005354B8 lea ecx, [esp+0x30]
    Push(c, 0x43160000u);  // 005354BC push 0x43160000
    Push(c, c.ecx);  // 005354C1 push ecx
    W32(c.esp + 0x40u, c.eax);  // 005354C2 mov [esp+0x40], eax
    CallAt(c, R32(0x922428u), 0x005354CC);  // 005354C6 call [0x00922428]
    c.esp = c.esp + 0x20u;  // 005354CC add esp, 0x20
    Push(c, 0x80280Cu);  // 005354CF push 0x80280C
    c.ecx = c.esp + 0x14u;  // 005354D4 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005354DD);  // 005354D8 call 0x0011EB50
    Push(c, 0x0u);  // 005354DD push 0x00
    Push(c, 0x0u);  // 005354DF push 0x00
    Push(c, 0x0u);  // 005354E1 push 0x00
    c.edx = c.esp + 0x1Cu;  // 005354E3 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 005354E7 push edx
    Push(c, c.esi);  // 005354E8 push esi
    W32(c.esp + 0x4Cu, 0x3u);  // 005354E9 mov dword ptr [esp+0x4C], 0x03
    CallAt(c, R32(0x9221DCu), 0x005354F7);  // 005354F1 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 005354F7 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 005354FA lea ecx, [esp+0x10]
    W32(c.esp + 0x38u, c.ebp);  // 005354FE mov [esp+0x38], ebp
    CallAt(c, 0x0011D640, 0x00535507);  // 00535502 call 0x0011D640
    Push(c, 0x7F4E40u);  // 00535507 push 0x7F4E40
    c.ecx = c.esp + 0x14u;  // 0053550C lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00535515);  // 00535510 call 0x0011EB50
    Push(c, 0x0u);  // 00535515 push 0x00
    Push(c, 0x0u);  // 00535517 push 0x00
    Push(c, 0x0u);  // 00535519 push 0x00
    c.eax = c.esp + 0x1Cu;  // 0053551B lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0053551F push eax
    Push(c, c.esi);  // 00535520 push esi
    W32(c.esp + 0x4Cu, 0x4u);  // 00535521 mov dword ptr [esp+0x4C], 0x04
    CallAt(c, R32(0x9221DCu), 0x0053552F);  // 00535529 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0053552F add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00535532 lea ecx, [esp+0x10]
    W32(c.esp + 0x38u, c.ebp);  // 00535536 mov [esp+0x38], ebp
    CallAt(c, 0x0011D640, 0x0053553F);  // 0053553A call 0x0011D640
    c.ecx = c.esp + 0x24u;  // 0053553F lea ecx, [esp+0x24]
    Push(c, c.esi);  // 00535543 push esi
    Push(c, c.ecx);  // 00535544 push ecx
    CallAt(c, R32(0x922B20u), 0x0053554B);  // 00535545 call [0x00922B20]
    c.edx = R32(c.eax);  // 0053554B mov edx, [eax]
    W32(c.esp + 0x20u, c.edx);  // 0053554D mov [esp+0x20], edx
    c.ecx = R32(c.eax + 0x4u);  // 00535551 mov ecx, [eax+0x04]
    W32(c.esp + 0x24u, c.ecx);  // 00535554 mov [esp+0x24], ecx
    c.edx = R32(c.eax + 0x8u);  // 00535558 mov edx, [eax+0x08]
    Push(c, 0x450CA000u);  // 0053555B push 0x450CA000
    c.eax = c.esp + 0x24u;  // 00535560 lea eax, [esp+0x24]
    Push(c, c.eax);  // 00535564 push eax
    Push(c, 0x40000000u);  // 00535565 push 0x40000000
    Push(c, 0x3EB851ECu);  // 0053556A push 0x3EB851EC
    W32(c.esp + 0x38u, c.edx);  // 0053556F mov [esp+0x38], edx
    CallAt(c, R32(0x922444u), 0x00535579);  // 00535573 call [0x00922444]
    Push(c, 0x3E99999Au);  // 00535579 push 0x3E99999A
    CallAt(c, 0x0011E4F0, 0x00535583);  // 0053557E call 0x0011E4F0
    Push(c, c.edi);  // 00535583 push edi
    CallAt(c, R32(0x922540u), 0x0053558A);  // 00535584 call [0x00922540]
    c.esp = c.esp + 0x20u;  // 0053558A add esp, 0x20
    Push(c, 0x8027ECu);  // 0053558D push 0x8027EC
    c.ecx = c.esp + 0x18u;  // 00535592 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0053559B);  // 00535596 call 0x0011EB50
    c.ecx = R32(0x921E04u);  // 0053559B mov ecx, [0x00921E04]
    c.eax = R32(c.ecx + 0x90Cu);  // 005355A1 mov eax, [ecx+0x90C]
    Push(c, c.eax);  // 005355A7 push eax
    c.edx = c.esp + 0x18u;  // 005355A8 lea edx, [esp+0x18]
    Push(c, c.edx);  // 005355AC push edx
    Push(c, c.esi);  // 005355AD push esi
    W32(c.esp + 0x44u, 0x5u);  // 005355AE mov dword ptr [esp+0x44], 0x05
    CallAt(c, R32(0x922548u), 0x005355BC);  // 005355B6 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 005355BC add esp, 0x0C
    c.ecx = c.esp + 0x14u;  // 005355BF lea ecx, [esp+0x14]
    W32(c.esp + 0x38u, c.ebp);  // 005355C3 mov [esp+0x38], ebp
    CallAt(c, 0x0011D640, 0x005355CC);  // 005355C7 call 0x0011D640
    c.eax = R32(0x921E04u);  // 005355CC mov eax, [0x00921E04]
    c.ecx = R32(c.eax + 0x8F0u);  // 005355D1 mov ecx, [eax+0x8F0]
    c.edi = Pop(c);  // 005355D7 pop edi
    c.esi = Pop(c);  // 005355D8 pop esi
    c.ecx = c.ecx + 1u;  // 005355D9 inc ecx
    c.ebp = Pop(c);  // 005355DA pop ebp
    ua = c.ebx;
    W32(c.eax + 0x8F0u, c.ecx);  // 005355DD mov [eax+0x8F0], ecx
    c.ebx = Pop(c);  // 005355E3 pop ebx
    if (ua == 0) {  // 005355E4 jnz 0x005355F4
        c.eax = R32(0x921E04u);  // 005355E6 mov eax, [0x00921E04]
        W8(c.eax + 0x938u, uint8_t(0x1u));  // 005355EB mov byte ptr [eax+0x938], 0x01
        goto loc_00535601;  // 005355F2 jmp 0x00535601
    }
    c.ecx = R32(0x921E04u);  // 005355F4 mov ecx, [0x00921E04]
    W8(c.ecx + 0x9A4u, uint8_t(0x1u));  // 005355FA mov byte ptr [ecx+0x9A4], 0x01
loc_00535601:
    c.edx = R32(0x921E04u);  // 00535601 mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x4u);  // 00535607 mov eax, [edx+0x04]
    Push(c, 0x5B5BA628u);  // 0053560A push 0x5B5BA628
    Push(c, c.eax);  // 0053560F push eax
    CallAt(c, R32(0x9221A4u), 0x00535616);  // 00535610 call [0x009221A4]
    c.ecx = R32(c.esp + 0x28u);  // 00535616 mov ecx, [esp+0x28]
    W32(c.fs_base, c.ecx);  // 0053561A mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x34u;  // 00535621 add esp, 0x34
    return Ret(c);  // 00535624 ret
}

// BroLvl_kasserine_HanomagDeath (00538330): calls the script interface's GScr_PlaySound ("vehicle_explode"), the script interface's ScrEnt_GetOrigin, the script interface's GScr_Earthquake, the script interface's ScrEnt_GetOrigin, the script interface's GScr_RadiusDamage, Scr_Wait, the script interface's ScrEnt_GetHealth, the script interface's GScr_DoDamage, Scr_Wait, the script interface's GScr_SetModel ("v_hanomag_desert_d1"), Scr_Wait, ScrField_mgturret, the script interface's ScrEnt_GetOrigin ("script_origin"), the script interface's GScr_Spawn, the script interface's GScr_LinkToTagWithOffset ("tag_gunner"), the script interface's GScr_PlaySound ("hanomag_on_fire"); in an SEH frame, its script strings released
void BroLvl_kasserine_HanomagDeath(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00538330 push 0xFFFFFFFF
    Push(c, 0x349D24u);  // 00538332 push 0x349D24
    c.eax = R32(c.fs_base);  // 00538337 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0053833D push eax
    W32(c.fs_base, c.esp);  // 0053833E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x20u;  // 00538345 sub esp, 0x20
    Push(c, c.esi);  // 00538348 push esi
    Push(c, c.edi);  // 00538349 push edi
    Push(c, 0x7F4E40u);  // 0053834A push 0x7F4E40
    c.ecx = c.esp + 0xCu;  // 0053834F lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00538358);  // 00538353 call 0x0011EB50
    c.esi = R32(c.esp + 0x38u);  // 00538358 mov esi, [esp+0x38]
    Push(c, 0x0u);  // 0053835C push 0x00
    Push(c, 0x0u);  // 0053835E push 0x00
    Push(c, 0x0u);  // 00538360 push 0x00
    c.eax = c.esp + 0x14u;  // 00538362 lea eax, [esp+0x14]
    Push(c, c.eax);  // 00538366 push eax
    Push(c, c.esi);  // 00538367 push esi
    W32(c.esp + 0x44u, 0x0u);  // 00538368 mov dword ptr [esp+0x44], 0x00
    CallAt(c, R32(0x9221DCu), 0x00538376);  // 00538370 call [0x009221DC]
    c.edi = c.edi | 0xFFFFFFFFu;  // 00538376 or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 00538379 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 0053837C lea ecx, [esp+0x08]
    W32(c.esp + 0x30u, c.edi);  // 00538380 mov [esp+0x30], edi
    CallAt(c, 0x0011D640, 0x00538389);  // 00538384 call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 00538389 lea ecx, [esp+0x1C]
    Push(c, c.esi);  // 0053838D push esi
    Push(c, c.ecx);  // 0053838E push ecx
    CallAt(c, R32(0x922B20u), 0x00538395);  // 0053838F call [0x00922B20]
    c.edx = R32(c.eax);  // 00538395 mov edx, [eax]
    W32(c.esp + 0x18u, c.edx);  // 00538397 mov [esp+0x18], edx
    c.ecx = R32(c.eax + 0x4u);  // 0053839B mov ecx, [eax+0x04]
    W32(c.esp + 0x1Cu, c.ecx);  // 0053839E mov [esp+0x1C], ecx
    c.edx = R32(c.eax + 0x8u);  // 005383A2 mov edx, [eax+0x08]
    Push(c, 0x44834000u);  // 005383A5 push 0x44834000
    c.eax = c.esp + 0x1Cu;  // 005383AA lea eax, [esp+0x1C]
    Push(c, c.eax);  // 005383AE push eax
    Push(c, 0x40400000u);  // 005383AF push 0x40400000
    Push(c, 0x3E800000u);  // 005383B4 push 0x3E800000
    W32(c.esp + 0x30u, c.edx);  // 005383B9 mov [esp+0x30], edx
    CallAt(c, R32(0x922444u), 0x005383C3);  // 005383BD call [0x00922444]
    c.ecx = c.esp + 0x34u;  // 005383C3 lea ecx, [esp+0x34]
    Push(c, c.esi);  // 005383C7 push esi
    Push(c, c.ecx);  // 005383C8 push ecx
    CallAt(c, R32(0x922B20u), 0x005383CF);  // 005383C9 call [0x00922B20]
    c.edx = R32(c.eax);  // 005383CF mov edx, [eax]
    W32(c.esp + 0x30u, c.edx);  // 005383D1 mov [esp+0x30], edx
    c.ecx = R32(c.eax + 0x4u);  // 005383D5 mov ecx, [eax+0x04]
    Push(c, 0x43FA0000u);  // 005383D8 push 0x43FA0000
    W32(c.esp + 0x38u, c.ecx);  // 005383DD mov [esp+0x38], ecx
    c.edx = R32(c.eax + 0x8u);  // 005383E1 mov edx, [eax+0x08]
    Push(c, 0x447A0000u);  // 005383E4 push 0x447A0000
    c.eax = c.esp + 0x38u;  // 005383E9 lea eax, [esp+0x38]
    Push(c, 0x43FA0000u);  // 005383ED push 0x43FA0000
    Push(c, c.eax);  // 005383F2 push eax
    W32(c.esp + 0x48u, c.edx);  // 005383F3 mov [esp+0x48], edx
    CallAt(c, R32(0x922428u), 0x005383FD);  // 005383F7 call [0x00922428]
    Push(c, 0x3E99999Au);  // 005383FD push 0x3E99999A
    CallAt(c, 0x0011E4F0, 0x00538407);  // 00538402 call 0x0011E4F0
    c.ecx = R32(0x921E04u);  // 00538407 mov ecx, [0x00921E04]
    c.edx = R32(c.ecx + 0x880u);  // 0053840D mov edx, [ecx+0x880]
    Push(c, c.edx);  // 00538413 push edx
    CallAt(c, R32(0x922214u), 0x0053841A);  // 00538414 call [0x00922214]
    c.esp = c.esp + 0x38u;  // 0053841A add esp, 0x38
    if (c.eax != 0) {  // 0053841F jz 0x00538477
        c.xmm[0] = X86Xmm{};  // 00538421 xorps xmm0, xmm0
        c.eax = R32(0x921E04u);  // 00538424 mov eax, [0x00921E04]
        W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00538429 movss [esp+0x10], xmm0
        W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 0053842F movss [esp+0x14], xmm0
        W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00538435 movss [esp+0x18], xmm0
        c.ecx = R32(c.eax + 0x880u);  // 0053843B mov ecx, [eax+0x880]
        Push(c, c.ecx);  // 00538441 push ecx
        CallAt(c, R32(0x922B90u), 0x00538448);  // 00538442 call [0x00922B90]
        c.edx = R32(0x921E04u);  // 00538448 mov edx, [0x00921E04]
        c.eax = c.eax + 0x32u;  // 0053844E add eax, 0x32
        W32(c.esp + 0xCu, c.eax);  // 00538451 mov [esp+0x0C], eax
        { uint32_t ea = (uint32_t)(c.esp + 0xCu); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 00538455 fild [esp+0x0C]
        c.eax = R32(c.edx + 0x880u);  // 00538459 mov eax, [edx+0x880]
        c.ecx = c.esp + 0x14u;  // 0053845F lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 00538463 push ecx
        FstpF(c, c.esp + 0x10u);  // 00538464 fstp [esp+0x10]
        c.edx = R32(c.esp + 0x10u);  // 00538468 mov edx, [esp+0x10]
        Push(c, c.edx);  // 0053846C push edx
        Push(c, c.eax);  // 0053846D push eax
        CallAt(c, R32(0x922558u), 0x00538474);  // 0053846E call [0x00922558]
        c.esp = c.esp + 0x10u;  // 00538474 add esp, 0x10
    }
    Push(c, 0x3E4CCCCDu);  // 00538477 push 0x3E4CCCCD
    CallAt(c, 0x0011E4F0, 0x00538481);  // 0053847C call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00538481 add esp, 0x04
    Push(c, 0x802B68u);  // 00538484 push 0x802B68
    c.ecx = c.esp + 0xCu;  // 00538489 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00538492);  // 0053848D call 0x0011EB50
    c.eax = R32(0x921E04u);  // 00538492 mov eax, [0x00921E04]
    c.eax = R32(c.eax + 0x900u);  // 00538497 mov eax, [eax+0x900]
    Push(c, c.eax);  // 0053849D push eax
    c.ecx = c.esp + 0xCu;  // 0053849E lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 005384A2 push ecx
    Push(c, c.esi);  // 005384A3 push esi
    W32(c.esp + 0x3Cu, 0x1u);  // 005384A4 mov dword ptr [esp+0x3C], 0x01
    CallAt(c, R32(0x922548u), 0x005384B2);  // 005384AC call [0x00922548]
    c.esp = c.esp + 0xCu;  // 005384B2 add esp, 0x0C
    c.ecx = c.esp + 0x8u;  // 005384B5 lea ecx, [esp+0x08]
    W32(c.esp + 0x30u, c.edi);  // 005384B9 mov [esp+0x30], edi
    CallAt(c, 0x0011D640, 0x005384C2);  // 005384BD call 0x0011D640
    Push(c, 0x3F800000u);  // 005384C2 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x005384CC);  // 005384C7 call 0x0011E4F0
    c.edx = R32(0x921E04u);  // 005384CC mov edx, [0x00921E04]
    c.ecx = R32(c.edx + 0x8E0u);  // 005384D2 mov ecx, [edx+0x8E0]
    c.eax = c.esp;  // 005384D8 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 005384DA mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 005384DE mov [eax], ecx
    CallAt(c, 0x0012D8B0, 0x005384E5);  // 005384E0 call 0x0012D8B0
    c.edx = R32(c.eax);  // 005384E5 mov edx, [eax]
    c.eax = R32(0x921E04u);  // 005384E7 mov eax, [0x00921E04]
    c.esp = c.esp + 0x4u;  // 005384EC add esp, 0x04
    Push(c, 0x83AB88u);  // 005384EF push 0x83AB88
    c.ecx = c.esp + 0xCu;  // 005384F4 lea ecx, [esp+0x0C]
    W32(c.eax + 0x8D8u, c.edx);  // 005384F8 mov [eax+0x8D8], edx
    CallAt(c, 0x0011EB50, 0x00538503);  // 005384FE call 0x0011EB50
    c.ecx = c.esp + 0x1Cu;  // 00538503 lea ecx, [esp+0x1C]
    Push(c, c.esi);  // 00538507 push esi
    Push(c, c.ecx);  // 00538508 push ecx
    W32(c.esp + 0x38u, 0x2u);  // 00538509 mov dword ptr [esp+0x38], 0x02
    CallAt(c, R32(0x922B20u), 0x00538517);  // 00538511 call [0x00922B20]
    c.edx = R32(c.eax);  // 00538517 mov edx, [eax]
    W32(c.esp + 0x18u, c.edx);  // 00538519 mov [esp+0x18], edx
    c.ecx = R32(c.eax + 0x4u);  // 0053851D mov ecx, [eax+0x04]
    W32(c.esp + 0x1Cu, c.ecx);  // 00538520 mov [esp+0x1C], ecx
    c.edx = R32(c.eax + 0x8u);  // 00538524 mov edx, [eax+0x08]
    Push(c, 0x0u);  // 00538527 push 0x00
    c.eax = c.esp + 0x1Cu;  // 00538529 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0053852D push eax
    c.ecx = c.esp + 0x18u;  // 0053852E lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00538532 push ecx
    W32(c.esp + 0x2Cu, c.edx);  // 00538533 mov [esp+0x2C], edx
    CallAt(c, R32(0x9222F0u), 0x0053853D);  // 00538537 call [0x009222F0]
    c.edx = R32(0x921E04u);  // 0053853D mov edx, [0x00921E04]
    c.esp = c.esp + 0x14u;  // 00538543 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 00538546 lea ecx, [esp+0x08]
    W32(c.edx + 0x990u, c.eax);  // 0053854A mov [edx+0x990], eax
    W32(c.esp + 0x30u, c.edi);  // 00538550 mov [esp+0x30], edi
    CallAt(c, 0x0011D640, 0x00538559);  // 00538554 call 0x0011D640
    Push(c, 0x7FA47Cu);  // 00538559 push 0x7FA47C
    c.ecx = c.esp + 0xCu;  // 0053855E lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00538567);  // 00538562 call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 00538567 xorps xmm0, xmm0
    c.eax = R32(0x921E04u);  // 0053856A mov eax, [0x00921E04]
    Push(c, 0x0u);  // 0053856F push 0x00
    c.ecx = c.esp + 0x14u;  // 00538571 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00538575 push ecx
    c.edx = c.esp + 0x24u;  // 00538576 lea edx, [esp+0x24]
    Push(c, c.edx);  // 0053857A push edx
    c.ecx = c.esp + 0x14u;  // 0053857B lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0053857F push ecx
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00538580 movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00538586 movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0053858C movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00538592 movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00538598 movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0053859E movss [esp+0x34], xmm0
    c.eax = R32(c.eax + 0x990u);  // 005385A4 mov eax, [eax+0x990]
    Push(c, c.esi);  // 005385AA push esi
    W32(c.esp + 0x44u, 0x3u);  // 005385AB mov dword ptr [esp+0x44], 0x03
    Push(c, c.eax);  // 005385B3 push eax
    CallAt(c, R32(0x9224F4u), 0x005385BA);  // 005385B4 call [0x009224F4]
    c.esp = c.esp + 0x18u;  // 005385BA add esp, 0x18
    c.ecx = c.esp + 0x8u;  // 005385BD lea ecx, [esp+0x08]
    W32(c.esp + 0x30u, c.edi);  // 005385C1 mov [esp+0x30], edi
    CallAt(c, 0x0011D640, 0x005385CA);  // 005385C5 call 0x0011D640
    Push(c, 0x802B58u);  // 005385CA push 0x802B58
    c.ecx = c.esp + 0x10u;  // 005385CF lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x005385D8);  // 005385D3 call 0x0011EB50
    c.edx = R32(0x921E04u);  // 005385D8 mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x990u);  // 005385DE mov eax, [edx+0x990]
    Push(c, 0x0u);  // 005385E4 push 0x00
    Push(c, 0x0u);  // 005385E6 push 0x00
    Push(c, 0x0u);  // 005385E8 push 0x00
    c.ecx = c.esp + 0x18u;  // 005385EA lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 005385EE push ecx
    Push(c, c.eax);  // 005385EF push eax
    W32(c.esp + 0x44u, 0x4u);  // 005385F0 mov dword ptr [esp+0x44], 0x04
    CallAt(c, R32(0x9221DCu), 0x005385FE);  // 005385F8 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 005385FE add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 00538601 lea ecx, [esp+0x0C]
    W32(c.esp + 0x30u, c.edi);  // 00538605 mov [esp+0x30], edi
    CallAt(c, 0x0011D640, 0x0053860E);  // 00538609 call 0x0011D640
    c.ecx = R32(c.esp + 0x28u);  // 0053860E mov ecx, [esp+0x28]
    c.edi = Pop(c);  // 00538612 pop edi
    W32(c.fs_base, c.ecx);  // 00538613 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0053861A pop esi
    c.esp = c.esp + 0x2Cu;  // 0053861B add esp, 0x2C
    return Ret(c);  // 0053861E ret
}

// BroLvl_kasserine_PreClimbinNodes (0053A8F0): calls Scr_Wait, the script interface's GScr_GetNode ("targetname", "pre_climbin_node_hawkins"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetNode ("targetname", "pre_climbin_node_kelly"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetNode ("targetname", "pre_climbin_node_denley"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetNode ("targetname", "pre_climbin_node_bloomfield"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread; sets to 1 the byte +0x38 of an object it holds (the level object for a notify); threads of BroLvl_kasserine_GoToNodeUntilNear; in an SEH frame, its script strings released
void BroLvl_kasserine_PreClimbinNodes(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 0053A8F0 push 0xFFFFFFFF
    Push(c, 0x349EAAu);  // 0053A8F2 push 0x349EAA
    c.eax = R32(c.fs_base);  // 0053A8F7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0053A8FD push eax
    W32(c.fs_base, c.esp);  // 0053A8FE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 0053A905 sub esp, 0x10
    Push(c, c.ebx);  // 0053A908 push ebx
    Push(c, c.ebp);  // 0053A909 push ebp
    Push(c, c.esi);  // 0053A90A push esi
    Push(c, c.edi);  // 0053A90B push edi
    Push(c, 0x40400000u);  // 0053A90C push 0x40400000
    CallAt(c, 0x0011E4F0, 0x0053A916);  // 0053A911 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0053A916 add esp, 0x04
    Push(c, 0x82DDA8u);  // 0053A919 push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 0053A91E lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0053A927);  // 0053A922 call 0x0011EB50
    Push(c, 0x802D00u);  // 0053A927 push 0x802D00
    c.ecx = c.esp + 0x14u;  // 0053A92C lea ecx, [esp+0x14]
    W32(c.esp + 0x2Cu, 0x0u);  // 0053A930 mov dword ptr [esp+0x2C], 0x00
    CallAt(c, 0x0011EB50, 0x0053A93D);  // 0053A938 call 0x0011EB50
    Push(c, 0x0u);  // 0053A93D push 0x00
    Push(c, 0x0u);  // 0053A93F push 0x00
    c.eax = c.esp + 0x1Cu;  // 0053A941 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0053A945 push eax
    c.ecx = c.esp + 0x1Cu;  // 0053A946 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0053A94A push ecx
    W8(c.esp + 0x38u, uint8_t(0x1u));  // 0053A94B mov byte ptr [esp+0x38], 0x01
    CallAt(c, R32(0x9221CCu), 0x0053A956);  // 0053A950 call [0x009221CC]
    c.edi = c.eax;  // 0053A956 mov edi, eax
    c.esp = c.esp + 0x10u;  // 0053A958 add esp, 0x10
    if (c.edi == 0xFFFFFFFFu) {  // 0053A95E jnz 0x0053A962
        c.edi = 0u;  // 0053A960 xor edi, edi
    }
    c.edx = R32(0x921E04u);  // 0053A962 mov edx, [0x00921E04]
    c.esi = R32(c.edx + 0x890u);  // 0053A968 mov esi, [edx+0x890]
    Push(c, 0x14u);  // 0053A96E push 0x14
    CallAt(c, R32(0x922928u), 0x0053A976);  // 0053A970 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0053A976 add esp, 0x04
    ua = c.eax;
    c.ebp = 0x400u;  // 0053A97B mov ebp, 0x400
    if (ua != 0) {  // 0053A980 jz 0x0053A99A
        W32(c.eax, 0x8023BCu);  // 0053A982 mov dword ptr [eax], 0x8023BC
        W32(c.eax + 0x4u, 0x531B70u);  // 0053A988 mov dword ptr [eax+0x04], 0x531B70
        W32(c.eax + 0x8u, c.esi);  // 0053A98F mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.edi);  // 0053A992 mov [eax+0x0C], edi
        W32(c.eax + 0x10u, c.ebp);  // 0053A995 mov [eax+0x10], ebp
        goto loc_0053A99C;  // 0053A998 jmp 0x0053A99C
    }
    c.eax = 0u;  // 0053A99A xor eax, eax
loc_0053A99C:
    Push(c, 0x0u);  // 0053A99C push 0x00
    Push(c, c.eax);  // 0053A99E push eax
    Push(c, c.esi);  // 0053A99F push esi
    Push(c, 0x0u);  // 0053A9A0 push 0x00
    Push(c, 0x0u);  // 0053A9A2 push 0x00
    Push(c, 0x0u);  // 0053A9A4 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0053A9AC);  // 0053A9A6 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0053A9AC add esp, 0x18
    c.ecx = c.esp + 0x10u;  // 0053A9AF lea ecx, [esp+0x10]
    W8(c.esp + 0x28u, uint8_t(0x0u));  // 0053A9B3 mov byte ptr [esp+0x28], 0x00
    CallAt(c, 0x0011D640, 0x0053A9BD);  // 0053A9B8 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 0053A9BD lea ecx, [esp+0x14]
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 0053A9C1 mov dword ptr [esp+0x28], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0053A9CE);  // 0053A9C9 call 0x0011D640
    Push(c, 0x82DDA8u);  // 0053A9CE push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 0053A9D3 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0053A9DC);  // 0053A9D7 call 0x0011EB50
    c.ebx = 0x2u;  // 0053A9DC mov ebx, 0x02
    Push(c, 0x802CE8u);  // 0053A9E1 push 0x802CE8
    c.ecx = c.esp + 0x18u;  // 0053A9E6 lea ecx, [esp+0x18]
    W32(c.esp + 0x2Cu, c.ebx);  // 0053A9EA mov [esp+0x2C], ebx
    CallAt(c, 0x0011EB50, 0x0053A9F3);  // 0053A9EE call 0x0011EB50
    Push(c, 0x0u);  // 0053A9F3 push 0x00
    Push(c, 0x0u);  // 0053A9F5 push 0x00
    c.eax = c.esp + 0x18u;  // 0053A9F7 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0053A9FB push eax
    c.ecx = c.esp + 0x20u;  // 0053A9FC lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0053AA00 push ecx
    W8(c.esp + 0x38u, uint8_t(0x3u));  // 0053AA01 mov byte ptr [esp+0x38], 0x03
    CallAt(c, R32(0x9221CCu), 0x0053AA0C);  // 0053AA06 call [0x009221CC]
    c.esi = c.eax;  // 0053AA0C mov esi, eax
    c.esp = c.esp + 0x10u;  // 0053AA0E add esp, 0x10
    if (c.esi == 0xFFFFFFFFu) {  // 0053AA14 jnz 0x0053AA18
        c.esi = 0u;  // 0053AA16 xor esi, esi
    }
    c.edx = R32(0x921E04u);  // 0053AA18 mov edx, [0x00921E04]
    c.edi = R32(c.edx + 0x848u);  // 0053AA1E mov edi, [edx+0x848]
    Push(c, 0x14u);  // 0053AA24 push 0x14
    CallAt(c, R32(0x922928u), 0x0053AA2C);  // 0053AA26 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0053AA2C add esp, 0x04
    if (c.eax != 0) {  // 0053AA31 jz 0x0053AA4B
        W32(c.eax, 0x8023BCu);  // 0053AA33 mov dword ptr [eax], 0x8023BC
        W32(c.eax + 0x4u, 0x531B70u);  // 0053AA39 mov dword ptr [eax+0x04], 0x531B70
        W32(c.eax + 0x8u, c.edi);  // 0053AA40 mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.esi);  // 0053AA43 mov [eax+0x0C], esi
        W32(c.eax + 0x10u, c.ebp);  // 0053AA46 mov [eax+0x10], ebp
        goto loc_0053AA4D;  // 0053AA49 jmp 0x0053AA4D
    }
    c.eax = 0u;  // 0053AA4B xor eax, eax
loc_0053AA4D:
    Push(c, 0x0u);  // 0053AA4D push 0x00
    Push(c, c.eax);  // 0053AA4F push eax
    Push(c, c.edi);  // 0053AA50 push edi
    Push(c, 0x0u);  // 0053AA51 push 0x00
    Push(c, 0x0u);  // 0053AA53 push 0x00
    Push(c, 0x0u);  // 0053AA55 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0053AA5D);  // 0053AA57 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0053AA5D add esp, 0x18
    c.ecx = c.esp + 0x14u;  // 0053AA60 lea ecx, [esp+0x14]
    W8(c.esp + 0x28u, uint8_t((c.ebx & 0xFF)));  // 0053AA64 mov byte ptr [esp+0x28], bl
    CallAt(c, 0x0011D640, 0x0053AA6D);  // 0053AA68 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0053AA6D lea ecx, [esp+0x10]
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 0053AA71 mov dword ptr [esp+0x28], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0053AA7E);  // 0053AA79 call 0x0011D640
    Push(c, 0x82DDA8u);  // 0053AA7E push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 0053AA83 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0053AA8C);  // 0053AA87 call 0x0011EB50
    c.ebx = 0x4u;  // 0053AA8C mov ebx, 0x04
    Push(c, 0x802CD0u);  // 0053AA91 push 0x802CD0
    c.ecx = c.esp + 0x18u;  // 0053AA96 lea ecx, [esp+0x18]
    W32(c.esp + 0x2Cu, c.ebx);  // 0053AA9A mov [esp+0x2C], ebx
    CallAt(c, 0x0011EB50, 0x0053AAA3);  // 0053AA9E call 0x0011EB50
    Push(c, 0x0u);  // 0053AAA3 push 0x00
    Push(c, 0x0u);  // 0053AAA5 push 0x00
    c.eax = c.esp + 0x18u;  // 0053AAA7 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0053AAAB push eax
    c.ecx = c.esp + 0x20u;  // 0053AAAC lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0053AAB0 push ecx
    W8(c.esp + 0x38u, uint8_t(0x5u));  // 0053AAB1 mov byte ptr [esp+0x38], 0x05
    CallAt(c, R32(0x9221CCu), 0x0053AABC);  // 0053AAB6 call [0x009221CC]
    c.esi = c.eax;  // 0053AABC mov esi, eax
    c.esp = c.esp + 0x10u;  // 0053AABE add esp, 0x10
    if (c.esi == 0xFFFFFFFFu) {  // 0053AAC4 jnz 0x0053AAC8
        c.esi = 0u;  // 0053AAC6 xor esi, esi
    }
    c.edx = R32(0x921E04u);  // 0053AAC8 mov edx, [0x00921E04]
    c.edi = R32(c.edx + 0x934u);  // 0053AACE mov edi, [edx+0x934]
    Push(c, 0x14u);  // 0053AAD4 push 0x14
    CallAt(c, R32(0x922928u), 0x0053AADC);  // 0053AAD6 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0053AADC add esp, 0x04
    if (c.eax != 0) {  // 0053AAE1 jz 0x0053AAFB
        W32(c.eax, 0x8023BCu);  // 0053AAE3 mov dword ptr [eax], 0x8023BC
        W32(c.eax + 0x4u, 0x531B70u);  // 0053AAE9 mov dword ptr [eax+0x04], 0x531B70
        W32(c.eax + 0x8u, c.edi);  // 0053AAF0 mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.esi);  // 0053AAF3 mov [eax+0x0C], esi
        W32(c.eax + 0x10u, c.ebp);  // 0053AAF6 mov [eax+0x10], ebp
        goto loc_0053AAFD;  // 0053AAF9 jmp 0x0053AAFD
    }
    c.eax = 0u;  // 0053AAFB xor eax, eax
loc_0053AAFD:
    Push(c, 0x0u);  // 0053AAFD push 0x00
    Push(c, c.eax);  // 0053AAFF push eax
    Push(c, c.edi);  // 0053AB00 push edi
    Push(c, 0x0u);  // 0053AB01 push 0x00
    Push(c, 0x0u);  // 0053AB03 push 0x00
    Push(c, 0x0u);  // 0053AB05 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0053AB0D);  // 0053AB07 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0053AB0D add esp, 0x18
    c.ecx = c.esp + 0x14u;  // 0053AB10 lea ecx, [esp+0x14]
    W8(c.esp + 0x28u, uint8_t((c.ebx & 0xFF)));  // 0053AB14 mov byte ptr [esp+0x28], bl
    CallAt(c, 0x0011D640, 0x0053AB1D);  // 0053AB18 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0053AB1D lea ecx, [esp+0x10]
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 0053AB21 mov dword ptr [esp+0x28], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0053AB2E);  // 0053AB29 call 0x0011D640
    Push(c, 0x82DDA8u);  // 0053AB2E push 0x82DDA8
    c.ecx = c.esp + 0x20u;  // 0053AB33 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0053AB3C);  // 0053AB37 call 0x0011EB50
    c.ebx = 0x6u;  // 0053AB3C mov ebx, 0x06
    Push(c, 0x802CB4u);  // 0053AB41 push 0x802CB4
    c.ecx = c.esp + 0x1Cu;  // 0053AB46 lea ecx, [esp+0x1C]
    W32(c.esp + 0x2Cu, c.ebx);  // 0053AB4A mov [esp+0x2C], ebx
    CallAt(c, 0x0011EB50, 0x0053AB53);  // 0053AB4E call 0x0011EB50
    Push(c, 0x0u);  // 0053AB53 push 0x00
    Push(c, 0x0u);  // 0053AB55 push 0x00
    c.eax = c.esp + 0x24u;  // 0053AB57 lea eax, [esp+0x24]
    Push(c, c.eax);  // 0053AB5B push eax
    c.ecx = c.esp + 0x24u;  // 0053AB5C lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0053AB60 push ecx
    W8(c.esp + 0x38u, uint8_t(0x7u));  // 0053AB61 mov byte ptr [esp+0x38], 0x07
    CallAt(c, R32(0x9221CCu), 0x0053AB6C);  // 0053AB66 call [0x009221CC]
    c.esi = c.eax;  // 0053AB6C mov esi, eax
    c.esp = c.esp + 0x10u;  // 0053AB6E add esp, 0x10
    if (c.esi == 0xFFFFFFFFu) {  // 0053AB74 jnz 0x0053AB78
        c.esi = 0u;  // 0053AB76 xor esi, esi
    }
    c.edx = R32(0x921E04u);  // 0053AB78 mov edx, [0x00921E04]
    c.edi = R32(c.edx + 0x860u);  // 0053AB7E mov edi, [edx+0x860]
    Push(c, 0x14u);  // 0053AB84 push 0x14
    CallAt(c, R32(0x922928u), 0x0053AB8C);  // 0053AB86 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0053AB8C add esp, 0x04
    if (c.eax != 0) {  // 0053AB91 jz 0x0053ABAB
        W32(c.eax, 0x8023BCu);  // 0053AB93 mov dword ptr [eax], 0x8023BC
        W32(c.eax + 0x4u, 0x531B70u);  // 0053AB99 mov dword ptr [eax+0x04], 0x531B70
        W32(c.eax + 0x8u, c.edi);  // 0053ABA0 mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.esi);  // 0053ABA3 mov [eax+0x0C], esi
        W32(c.eax + 0x10u, c.ebp);  // 0053ABA6 mov [eax+0x10], ebp
        goto loc_0053ABAD;  // 0053ABA9 jmp 0x0053ABAD
    }
    c.eax = 0u;  // 0053ABAB xor eax, eax
loc_0053ABAD:
    Push(c, 0x0u);  // 0053ABAD push 0x00
    Push(c, c.eax);  // 0053ABAF push eax
    Push(c, c.edi);  // 0053ABB0 push edi
    Push(c, 0x0u);  // 0053ABB1 push 0x00
    Push(c, 0x0u);  // 0053ABB3 push 0x00
    Push(c, 0x0u);  // 0053ABB5 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0053ABBD);  // 0053ABB7 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0053ABBD add esp, 0x18
    c.ecx = c.esp + 0x18u;  // 0053ABC0 lea ecx, [esp+0x18]
    W8(c.esp + 0x28u, uint8_t((c.ebx & 0xFF)));  // 0053ABC4 mov byte ptr [esp+0x28], bl
    CallAt(c, 0x0011D640, 0x0053ABCD);  // 0053ABC8 call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 0053ABCD lea ecx, [esp+0x1C]
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 0053ABD1 mov dword ptr [esp+0x28], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0053ABDE);  // 0053ABD9 call 0x0011D640
    c.ecx = R32(c.esp + 0x20u);  // 0053ABDE mov ecx, [esp+0x20]
    c.edi = Pop(c);  // 0053ABE2 pop edi
    c.esi = Pop(c);  // 0053ABE3 pop esi
    c.ebp = Pop(c);  // 0053ABE4 pop ebp
    W32(c.fs_base, c.ecx);  // 0053ABE5 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0053ABEC pop ebx
    c.esp = c.esp + 0x1Cu;  // 0053ABED add esp, 0x1C
    return Ret(c);  // 0053ABF0 ret
}

// BroLvl_kasserine_Event7Halftrack (0053AC00): calls the script interface's GameApi_SetFloat34AndBump, Scr_WaitOnObjectNoFlag, the script interface's GScr_FindZone ("kasserine_m3a1"), the script interface's GameApi_SetFloat34AndBump, Scr_WaitOnObject, the script interface's GScr_SpawnVehicle ("m3a1_troop", "ev07_halftrack", "v_m3a1_halftrack_troop_desert"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetVehicleNode ("targetname", "ev08_m3a1_path"), the script interface's GScr_Vehicle_AttachPath, the script interface's GScr_Vehicle_StartPath, the script interface's GScr_Vehicle_SetSpeed, the script interface's ScrEnt_GetOrigin ("script_model"), the script interface's GScr_Spawn, the script interface's ScrEnt_SetTargetname ("driver"), the script interface's Scr_EntSetModel ("c_1stInfafr_Multi_2M"), Call16DAE0_Args_16F6B0 ("driver"); sets to 1 the byte +0x3C of an object it holds (the level object for a notify); threads of BroScr_VehicleSetHealth_Halftrack; in an SEH frame, its script strings released
void BroLvl_kasserine_Event7Halftrack(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0053AC00 push 0xFFFFFFFF
    Push(c, 0x349EFCu);  // 0053AC02 push 0x349EFC
    c.eax = R32(c.fs_base);  // 0053AC07 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0053AC0D push eax
    W32(c.fs_base, c.esp);  // 0053AC0E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x2Cu;  // 0053AC15 sub esp, 0x2C
    c.eax = R32(0x921E04u);  // 0053AC18 mov eax, [0x00921E04]
    c.eax = R32(c.eax + 0x900u);  // 0053AC1D mov eax, [eax+0x900]
    Push(c, c.esi);  // 0053AC23 push esi
    Push(c, c.edi);  // 0053AC24 push edi
    Push(c, 0xBF800000u);  // 0053AC25 push 0xBF800000
    Push(c, c.eax);  // 0053AC2A push eax
    CallAt(c, R32(0x9224A4u), 0x0053AC31);  // 0053AC2B call [0x009224A4]
    c.ecx = R32(0x921E04u);  // 0053AC31 mov ecx, [0x00921E04]
    c.edx = R32(c.ecx + 0x900u);  // 0053AC37 mov edx, [ecx+0x900]
    Push(c, c.edx);  // 0053AC3D push edx
    CallAt(c, 0x0011E7C0, 0x0053AC43);  // 0053AC3E call 0x0011E7C0
    c.esp = c.esp + 0xCu;  // 0053AC43 add esp, 0x0C
    Push(c, 0x802D4Cu);  // 0053AC46 push 0x802D4C
    c.ecx = c.esp + 0xCu;  // 0053AC4B lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0053AC54);  // 0053AC4F call 0x0011EB50
    c.eax = c.esp + 0x8u;  // 0053AC54 lea eax, [esp+0x08]
    Push(c, c.eax);  // 0053AC58 push eax
    W32(c.esp + 0x40u, 0x0u);  // 0053AC59 mov dword ptr [esp+0x40], 0x00
    CallAt(c, R32(0x922494u), 0x0053AC67);  // 0053AC61 call [0x00922494]
    c.ecx = R32(0x921E04u);  // 0053AC67 mov ecx, [0x00921E04]
    W32(c.ecx + 0x974u, c.eax);  // 0053AC6D mov [ecx+0x974], eax
    c.edi = c.edi | 0xFFFFFFFFu;  // 0053AC73 or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x4u;  // 0053AC76 add esp, 0x04
    c.ecx = c.esp + 0x8u;  // 0053AC79 lea ecx, [esp+0x08]
    W32(c.esp + 0x3Cu, c.edi);  // 0053AC7D mov [esp+0x3C], edi
    CallAt(c, 0x0011D640, 0x0053AC86);  // 0053AC81 call 0x0011D640
    c.edx = R32(0x921E04u);  // 0053AC86 mov edx, [0x00921E04]
    c.esi = R32(c.edx + 0x974u);  // 0053AC8C mov esi, [edx+0x974]
    Push(c, 0x0u);  // 0053AC92 push 0x00
    Push(c, c.esi);  // 0053AC94 push esi
    CallAt(c, R32(0x9224A4u), 0x0053AC9B);  // 0053AC95 call [0x009224A4]
    Push(c, c.esi);  // 0053AC9B push esi
    CallAt(c, 0x0011E780, 0x0053ACA1);  // 0053AC9C call 0x0011E780
    c.esp = c.esp + 0xCu;  // 0053ACA1 add esp, 0x0C
    Push(c, 0x7FAC00u);  // 0053ACA4 push 0x7FAC00
    c.ecx = c.esp + 0x14u;  // 0053ACA9 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0053ACB2);  // 0053ACAD call 0x0011EB50
    Push(c, 0x802D3Cu);  // 0053ACB2 push 0x802D3C
    c.ecx = c.esp + 0x10u;  // 0053ACB7 lea ecx, [esp+0x10]
    W32(c.esp + 0x40u, 0x1u);  // 0053ACBB mov dword ptr [esp+0x40], 0x01
    CallAt(c, 0x0011EB50, 0x0053ACC8);  // 0053ACC3 call 0x0011EB50
    Push(c, 0x7FA2C4u);  // 0053ACC8 push 0x7FA2C4
    c.ecx = c.esp + 0xCu;  // 0053ACCD lea ecx, [esp+0x0C]
    W8(c.esp + 0x40u, uint8_t(0x2u));  // 0053ACD1 mov byte ptr [esp+0x40], 0x02
    CallAt(c, 0x0011EB50, 0x0053ACDB);  // 0053ACD6 call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 0053ACDB xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x802D38u));  // 0053ACDE movss xmm1, dword ptr [0x00802D38]
    c.eax = R32(0x921E04u);  // 0053ACE6 mov eax, [0x00921E04]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0053ACEB movss [esp+0x1C], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0053ACF1 movss [esp+0x24], xmm0
    LoadSS(c, 0, R32(0x802D34u));  // 0053ACF7 movss xmm0, dword ptr [0x00802D34]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0053ACFF movss [esp+0x28], xmm0
    LoadSS(c, 0, R32(0x802D30u));  // 0053AD05 movss xmm0, dword ptr [0x00802D30]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0053AD0D movss [esp+0x2C], xmm0
    LoadSS(c, 0, R32(0x802D2Cu));  // 0053AD13 movss xmm0, dword ptr [0x00802D2C]
    W32(c.esp + 0x20u, c.xmm[1].u[0]);  // 0053AD1B movss [esp+0x20], xmm1
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0053AD21 movss [esp+0x30], xmm0
    c.eax = R32(c.eax + 0x974u);  // 0053AD27 mov eax, [eax+0x974]
    Push(c, c.eax);  // 0053AD2D push eax
    c.ecx = c.esp + 0x20u;  // 0053AD2E lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0053AD32 push ecx
    c.edx = c.esp + 0x30u;  // 0053AD33 lea edx, [esp+0x30]
    Push(c, c.edx);  // 0053AD37 push edx
    c.eax = c.esp + 0x1Cu;  // 0053AD38 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0053AD3C push eax
    c.ecx = c.esp + 0x1Cu;  // 0053AD3D lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0053AD41 push ecx
    c.edx = c.esp + 0x1Cu;  // 0053AD42 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0053AD46 push edx
    W8(c.esp + 0x54u, uint8_t(0x3u));  // 0053AD47 mov byte ptr [esp+0x54], 0x03
    CallAt(c, R32(0x9222FCu), 0x0053AD52);  // 0053AD4C call [0x009222FC]
    c.ecx = R32(0x921E04u);  // 0053AD52 mov ecx, [0x00921E04]
    W32(c.ecx + 0x898u, c.eax);  // 0053AD58 mov [ecx+0x898], eax
    c.esp = c.esp + 0x18u;  // 0053AD5E add esp, 0x18
    c.ecx = c.esp + 0x8u;  // 0053AD61 lea ecx, [esp+0x08]
    W8(c.esp + 0x3Cu, uint8_t(0x2u));  // 0053AD65 mov byte ptr [esp+0x3C], 0x02
    CallAt(c, 0x0011D640, 0x0053AD6F);  // 0053AD6A call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 0053AD6F lea ecx, [esp+0x0C]
    W8(c.esp + 0x3Cu, uint8_t(0x1u));  // 0053AD73 mov byte ptr [esp+0x3C], 0x01
    CallAt(c, 0x0011D640, 0x0053AD7D);  // 0053AD78 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0053AD7D lea ecx, [esp+0x10]
    W32(c.esp + 0x3Cu, c.edi);  // 0053AD81 mov [esp+0x3C], edi
    CallAt(c, 0x0011D640, 0x0053AD8A);  // 0053AD85 call 0x0011D640
    c.edx = R32(0x921E04u);  // 0053AD8A mov edx, [0x00921E04]
    c.esi = R32(c.edx + 0x898u);  // 0053AD90 mov esi, [edx+0x898]
    Push(c, 0xCu);  // 0053AD96 push 0x0C
    CallAt(c, R32(0x922928u), 0x0053AD9E);  // 0053AD98 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0053AD9E add esp, 0x04
    if (c.eax != 0) {  // 0053ADA3 jz 0x0053ADB7
        W32(c.eax, 0x7F5BA0u);  // 0053ADA5 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x155500u);  // 0053ADAB mov dword ptr [eax+0x04], 0x155500
        W32(c.eax + 0x8u, c.esi);  // 0053ADB2 mov [eax+0x08], esi
        goto loc_0053ADB9;  // 0053ADB5 jmp 0x0053ADB9
    }
    c.eax = 0u;  // 0053ADB7 xor eax, eax
loc_0053ADB9:
    Push(c, 0x0u);  // 0053ADB9 push 0x00
    Push(c, c.eax);  // 0053ADBB push eax
    Push(c, c.esi);  // 0053ADBC push esi
    Push(c, 0x0u);  // 0053ADBD push 0x00
    Push(c, 0x0u);  // 0053ADBF push 0x00
    Push(c, 0x0u);  // 0053ADC1 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0053ADC9);  // 0053ADC3 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0053ADC9 add esp, 0x18
    Push(c, 0x82DDA8u);  // 0053ADCC push 0x82DDA8
    c.ecx = c.esp + 0x10u;  // 0053ADD1 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0053ADDA);  // 0053ADD5 call 0x0011EB50
    Push(c, 0x802D1Cu);  // 0053ADDA push 0x802D1C
    c.ecx = c.esp + 0x14u;  // 0053ADDF lea ecx, [esp+0x14]
    W32(c.esp + 0x40u, 0x4u);  // 0053ADE3 mov dword ptr [esp+0x40], 0x04
    CallAt(c, 0x0011EB50, 0x0053ADF0);  // 0053ADEB call 0x0011EB50
    Push(c, 0x0u);  // 0053ADF0 push 0x00
    Push(c, 0x0u);  // 0053ADF2 push 0x00
    c.eax = c.esp + 0x14u;  // 0053ADF4 lea eax, [esp+0x14]
    Push(c, c.eax);  // 0053ADF8 push eax
    c.ecx = c.esp + 0x1Cu;  // 0053ADF9 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0053ADFD push ecx
    W8(c.esp + 0x4Cu, uint8_t(0x5u));  // 0053ADFE mov byte ptr [esp+0x4C], 0x05
    CallAt(c, R32(0x9221D0u), 0x0053AE09);  // 0053AE03 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 0053AE09 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 0053AE0C lea ecx, [esp+0x10]
    W32(c.esp + 0x18u, c.eax);  // 0053AE10 mov [esp+0x18], eax
    W8(c.esp + 0x3Cu, uint8_t(0x4u));  // 0053AE14 mov byte ptr [esp+0x3C], 0x04
    CallAt(c, 0x0011D640, 0x0053AE1E);  // 0053AE19 call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 0053AE1E lea ecx, [esp+0x0C]
    W32(c.esp + 0x3Cu, c.edi);  // 0053AE22 mov [esp+0x3C], edi
    CallAt(c, 0x0011D640, 0x0053AE2B);  // 0053AE26 call 0x0011D640
    c.edx = R32(0x921E04u);  // 0053AE2B mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x898u);  // 0053AE31 mov eax, [edx+0x898]
    c.ecx = c.esp + 0x18u;  // 0053AE37 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0053AE3B push ecx
    Push(c, c.eax);  // 0053AE3C push eax
    CallAt(c, R32(0x92287Cu), 0x0053AE43);  // 0053AE3D call [0x0092287C]
    c.edx = R32(0x921E04u);  // 0053AE43 mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x898u);  // 0053AE49 mov eax, [edx+0x898]
    Push(c, c.eax);  // 0053AE4F push eax
    CallAt(c, R32(0x922880u), 0x0053AE56);  // 0053AE50 call [0x00922880]
    c.eax = R32(0x921E04u);  // 0053AE56 mov eax, [0x00921E04]
    c.eax = R32(c.eax + 0x898u);  // 0053AE5B mov eax, [eax+0x898]
    Push(c, 0x41700000u);  // 0053AE61 push 0x41700000
    Push(c, 0x0u);  // 0053AE66 push 0x00
    Push(c, c.eax);  // 0053AE68 push eax
    CallAt(c, R32(0x922890u), 0x0053AE6F);  // 0053AE69 call [0x00922890]
    c.esp = c.esp + 0x18u;  // 0053AE6F add esp, 0x18
    Push(c, 0x83AB98u);  // 0053AE72 push 0x83AB98
    c.ecx = c.esp + 0x14u;  // 0053AE77 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0053AE80);  // 0053AE7B call 0x0011EB50
    c.ecx = R32(0x921E04u);  // 0053AE80 mov ecx, [0x00921E04]
    c.edx = R32(c.ecx + 0x898u);  // 0053AE86 mov edx, [ecx+0x898]
    Push(c, c.edx);  // 0053AE8C push edx
    c.eax = c.esp + 0x20u;  // 0053AE8D lea eax, [esp+0x20]
    Push(c, c.eax);  // 0053AE91 push eax
    W32(c.esp + 0x44u, 0x6u);  // 0053AE92 mov dword ptr [esp+0x44], 0x06
    CallAt(c, R32(0x922B20u), 0x0053AEA0);  // 0053AE9A call [0x00922B20]
    c.ecx = R32(c.eax);  // 0053AEA0 mov ecx, [eax]
    W32(c.esp + 0x30u, c.ecx);  // 0053AEA2 mov [esp+0x30], ecx
    c.edx = R32(c.eax + 0x4u);  // 0053AEA6 mov edx, [eax+0x04]
    W32(c.esp + 0x34u, c.edx);  // 0053AEA9 mov [esp+0x34], edx
    c.eax = R32(c.eax + 0x8u);  // 0053AEAD mov eax, [eax+0x08]
    Push(c, 0x0u);  // 0053AEB0 push 0x00
    c.ecx = c.esp + 0x34u;  // 0053AEB2 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 0053AEB6 push ecx
    c.edx = c.esp + 0x20u;  // 0053AEB7 lea edx, [esp+0x20]
    Push(c, c.edx);  // 0053AEBB push edx
    W32(c.esp + 0x44u, c.eax);  // 0053AEBC mov [esp+0x44], eax
    CallAt(c, R32(0x9222F0u), 0x0053AEC6);  // 0053AEC0 call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 0053AEC6 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0053AEC9 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 0053AECD mov esi, eax
    W32(c.esp + 0x3Cu, c.edi);  // 0053AECF mov [esp+0x3C], edi
    CallAt(c, 0x0011D640, 0x0053AED8);  // 0053AED3 call 0x0011D640
    Push(c, 0x7FC068u);  // 0053AED8 push 0x7FC068
    c.ecx = c.esp + 0x14u;  // 0053AEDD lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0053AEE6);  // 0053AEE1 call 0x0011EB50
    Push(c, c.ecx);  // 0053AEE6 push ecx
    c.eax = c.esp + 0x14u;  // 0053AEE7 lea eax, [esp+0x14]
    c.ecx = c.esp;  // 0053AEEB mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 0053AEED mov [esp+0x10], esp
    Push(c, c.eax);  // 0053AEF1 push eax
    W32(c.esp + 0x44u, 0x7u);  // 0053AEF2 mov dword ptr [esp+0x44], 0x07
    CallAt(c, 0x0011D5E0, 0x0053AEFF);  // 0053AEFA call 0x0011D5E0
    Push(c, c.esi);  // 0053AEFF push esi
    CallAt(c, R32(0x922B54u), 0x0053AF06);  // 0053AF00 call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 0053AF06 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 0053AF09 lea ecx, [esp+0x10]
    W32(c.esp + 0x3Cu, c.edi);  // 0053AF0D mov [esp+0x3C], edi
    CallAt(c, 0x0011D640, 0x0053AF16);  // 0053AF11 call 0x0011D640
    Push(c, 0x80246Cu);  // 0053AF16 push 0x80246C
    c.ecx = c.esp + 0x18u;  // 0053AF1B lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0053AF24);  // 0053AF1F call 0x0011EB50
    c.ecx = c.esp + 0x14u;  // 0053AF24 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0053AF28 push ecx
    Push(c, c.esi);  // 0053AF29 push esi
    W32(c.esp + 0x44u, 0x8u);  // 0053AF2A mov dword ptr [esp+0x44], 0x08
    CallAt(c, R32(0x922674u), 0x0053AF38);  // 0053AF32 call [0x00922674]
    c.esp = c.esp + 0x8u;  // 0053AF38 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 0053AF3B lea ecx, [esp+0x14]
    W32(c.esp + 0x3Cu, c.edi);  // 0053AF3F mov [esp+0x3C], edi
    CallAt(c, 0x0011D640, 0x0053AF48);  // 0053AF43 call 0x0011D640
    Push(c, c.ecx);  // 0053AF48 push ecx
    c.ecx = c.esp;  // 0053AF49 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 0053AF4B mov [esp+0x14], esp
    Push(c, 0x7FC068u);  // 0053AF4F push 0x7FC068
    CallAt(c, 0x0011EB50, 0x0053AF59);  // 0053AF54 call 0x0011EB50
    Push(c, c.ecx);  // 0053AF59 push ecx
    c.eax = c.esp;  // 0053AF5A mov eax, esp
    W32(c.eax, c.esi);  // 0053AF5C mov [eax], esi
    c.edx = R32(0x921E04u);  // 0053AF5E mov edx, [0x00921E04]
    W32(c.esp + 0x18u, c.esp);  // 0053AF64 mov [esp+0x18], esp
    Push(c, c.ecx);  // 0053AF68 push ecx
    c.ecx = R32(c.edx + 0x898u);  // 0053AF69 mov ecx, [edx+0x898]
    c.eax = c.esp;  // 0053AF6F mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0053AF71 mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 0053AF75 mov [eax], ecx
    CallAt(c, 0x0016F6B0, 0x0053AF7C);  // 0053AF77 call 0x0016F6B0
    c.ecx = R32(c.esp + 0x40u);  // 0053AF7C mov ecx, [esp+0x40]
    c.esp = c.esp + 0xCu;  // 0053AF80 add esp, 0x0C
    c.edi = Pop(c);  // 0053AF83 pop edi
    W32(c.fs_base, c.ecx);  // 0053AF84 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0053AF8B pop esi
    c.esp = c.esp + 0x38u;  // 0053AF8C add esp, 0x38
    return Ret(c);  // 0053AF8F ret
}

// BroLvl_kassrine_DynArray_Resize_IsAlive (0053EC40): calls DynArray_Resize, the script interface's GScr_IsAlive, DynArray_Resize, the script interface's ScrEnt_GetOrigin, DynArray_Resize, the script interface's ScrEnt_GetOrigin, DynArray_Resize, the script interface's ScrEnt_GetAngles, DynArray_Resize, the script interface's GScr_ActorTryTeleport, Scr_WaitFrames, Scr_Free; in an SEH frame, its script strings released
void BroLvl_kassrine_DynArray_Resize_IsAlive(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    Push(c, 0xFFFFFFFFu);  // 0053EC40 push 0xFFFFFFFF
    Push(c, 0x34A434u);  // 0053EC42 push 0x34A434
    c.eax = R32(c.fs_base);  // 0053EC47 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0053EC4D push eax
    W32(c.fs_base, c.esp);  // 0053EC4E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x68u;  // 0053EC55 sub esp, 0x68
    Push(c, c.ebx);  // 0053EC58 push ebx
    Push(c, c.ebp);  // 0053EC59 push ebp
    c.edx = R32(c.esp + 0x8Cu);  // 0053EC5A mov edx, [esp+0x8C]
    LoadSS(c, 0, R32(c.esp + 0xA8u));  // 0053EC61 movss xmm0, dword ptr [esp+0xA8]
    c.ebp = R32(c.esp + 0x84u);  // 0053EC6A mov ebp, [esp+0x84]
    c.ebx = 0u;  // 0053EC71 xor ebx, ebx
    c.eax = 0u;  // 0053EC73 xor eax, eax
    SetLow8(c.eax, (int32_t(c.edx) > int32_t(c.ebx)) ? 1u : 0u);  // 0053EC77 setnle al
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 0053EC7A movss [esp+0x08], xmm0
    LoadSS(c, 0, R32(c.esp + 0xACu));  // 0053EC80 movss xmm0, dword ptr [esp+0xAC]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0053EC89 movss [esp+0x18], xmm0
    LoadSS(c, 0, R32(c.esp + 0x9Cu));  // 0053EC8F movss xmm0, dword ptr [esp+0x9C]
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0053EC98 movss [esp+0x20], xmm0
    LoadSS(c, 0, R32(c.esp + 0xA0u));  // 0053EC9E movss xmm0, dword ptr [esp+0xA0]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x78u, c.ebx);  // 0053ECA9 mov [esp+0x78], ebx
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0053ECAD movss [esp+0x24], xmm0
    if (ua == ub) goto loc_0053EF42;  // 0053ECB3 jz 0x0053EF42
    Push(c, c.esi);  // 0053ECB9 push esi
    Push(c, c.edi);  // 0053ECBA push edi
    c.esi = 0x1u;  // 0053ECBB mov esi, 0x01
loc_0053ECC0:
    c.ecx = R32(c.esp + 0x94u);  // 0053ECC0 mov ecx, [esp+0x94]
    c.eax = c.esi - 0x1u;  // 0053ECC7 lea eax, [esi-0x01]
    if (c.eax >= c.ecx) {  // 0053ECCC jb 0x0053ECE6
        c.eax = c.esi + 0x3u;  // 0053ECCE lea eax, [esi+0x03]
        Push(c, c.eax);  // 0053ECD1 push eax
        Push(c, c.esi);  // 0053ECD2 push esi
        c.ecx = c.esp + 0x94u;  // 0053ECD3 lea ecx, [esp+0x94]
        CallAt(c, 0x00015A90, 0x0053ECDF);  // 0053ECDA call 0x00015A90
        c.ebp = R32(c.esp + 0x8Cu);  // 0053ECDF mov ebp, [esp+0x8C]
    }
    c.edi = c.ebx + c.ebp * 1;  // 0053ECE6 lea edi, [ebx+ebp*1]
    c.eax = c.edi;  // 0053ECE9 mov eax, edi
    c.eax = R32(c.eax);  // 0053ECEB mov eax, [eax]
    Push(c, c.eax);  // 0053ECED push eax
    CallAt(c, R32(0x922210u), 0x0053ECF4);  // 0053ECEE call [0x00922210]
    c.esp = c.esp + 0x4u;  // 0053ECF4 add esp, 0x04
    if (c.eax == 0) goto loc_0053EF21;  // 0053ECF9 jz 0x0053EF21
    c.ecx = R32(c.esp + 0x94u);  // 0053ECFF mov ecx, [esp+0x94]
    c.eax = c.esi - 0x1u;  // 0053ED06 lea eax, [esi-0x01]
    if (c.eax >= c.ecx) {  // 0053ED0B jb 0x0053ED28
        c.ecx = c.esi + 0x3u;  // 0053ED0D lea ecx, [esi+0x03]
        Push(c, c.ecx);  // 0053ED10 push ecx
        Push(c, c.esi);  // 0053ED11 push esi
        c.ecx = c.esp + 0x94u;  // 0053ED12 lea ecx, [esp+0x94]
        CallAt(c, 0x00015A90, 0x0053ED1E);  // 0053ED19 call 0x00015A90
        c.ebp = R32(c.esp + 0x8Cu);  // 0053ED1E mov ebp, [esp+0x8C]
        c.edi = c.ebx + c.ebp * 1;  // 0053ED25 lea edi, [ebx+ebp*1]
    }
    c.eax = c.edi;  // 0053ED28 mov eax, edi
    c.edx = R32(c.eax);  // 0053ED2A mov edx, [eax]
    Push(c, c.edx);  // 0053ED2C push edx
    c.eax = c.esp + 0x58u;  // 0053ED2D lea eax, [esp+0x58]
    Push(c, c.eax);  // 0053ED31 push eax
    CallAt(c, R32(0x922B20u), 0x0053ED38);  // 0053ED32 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0053ED38 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0053ED3A mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0053ED3D mov eax, [eax+0x08]
    W32(c.esp + 0x38u, c.ecx);  // 0053ED40 mov [esp+0x38], ecx
    c.ecx = R32(c.esp + 0x9Cu);  // 0053ED44 mov ecx, [esp+0x9C]
    LoadSS(c, 0, R32(c.esp + 0x38u));  // 0053ED4B movss xmm0, dword ptr [esp+0x38]
    W32(c.esp + 0x40u, c.eax);  // 0053ED51 mov [esp+0x40], eax
    c.eax = c.esi - 0x1u;  // 0053ED55 lea eax, [esi-0x01]
    c.esp = c.esp + 0x8u;  // 0053ED58 add esp, 0x08
    ua = c.eax; ub = c.ecx;
    W32(c.esp + 0x34u, c.edx);  // 0053ED5D mov [esp+0x34], edx
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 0053ED61 movss [esp+0x14], xmm0
    if (ua >= ub) {  // 0053ED67 jb 0x0053ED84
        c.ecx = c.esi + 0x3u;  // 0053ED69 lea ecx, [esi+0x03]
        Push(c, c.ecx);  // 0053ED6C push ecx
        Push(c, c.esi);  // 0053ED6D push esi
        c.ecx = c.esp + 0x94u;  // 0053ED6E lea ecx, [esp+0x94]
        CallAt(c, 0x00015A90, 0x0053ED7A);  // 0053ED75 call 0x00015A90
        c.ebp = R32(c.esp + 0x8Cu);  // 0053ED7A mov ebp, [esp+0x8C]
        c.edi = c.ebx + c.ebp * 1;  // 0053ED81 lea edi, [ebx+ebp*1]
    }
    c.eax = c.edi;  // 0053ED84 mov eax, edi
    c.edx = R32(c.eax);  // 0053ED86 mov edx, [eax]
    Push(c, c.edx);  // 0053ED88 push edx
    c.eax = c.esp + 0x64u;  // 0053ED89 lea eax, [esp+0x64]
    Push(c, c.eax);  // 0053ED8D push eax
    CallAt(c, R32(0x922B20u), 0x0053ED94);  // 0053ED8E call [0x00922B20]
    c.ecx = R32(c.eax);  // 0053ED94 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0053ED96 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0053ED99 mov eax, [eax+0x08]
    W32(c.esp + 0x44u, c.ecx);  // 0053ED9C mov [esp+0x44], ecx
    c.ecx = R32(c.esp + 0x18u);  // 0053EDA0 mov ecx, [esp+0x18]
    W32(c.esp + 0x20u, c.ecx);  // 0053EDA4 mov [esp+0x20], ecx
    c.ecx = R32(c.esp + 0x1Cu);  // 0053EDA8 mov ecx, [esp+0x1C]
    W32(c.esp + 0x48u, c.edx);  // 0053EDAC mov [esp+0x48], edx
    LoadSS(c, 0, R32(c.esp + 0x48u));  // 0053EDB0 movss xmm0, dword ptr [esp+0x48]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0053EDB6 movss [esp+0x2C], xmm0
    LoadSS(c, 0, R32(c.esp + 0x20u));  // 0053EDBC movss xmm0, dword ptr [esp+0x20]
    c.esp = c.esp + 0x8u;  // 0053EDC2 add esp, 0x08
    W32(c.esp + 0x1Cu, c.ecx);  // 0053EDC5 mov [esp+0x1C], ecx
    fa = c.xmm[0].f[0]; fb = F(c.esp + 0x1Cu);
    W32(c.esp + 0x44u, c.eax);  // 0053EDCE mov [esp+0x44], eax
    if (fa > fb) {  // 0053EDD2 jbe 0x0053EDDB
        c.eax = 0x1u;  // 0053EDD4 mov eax, 0x01
        goto loc_0053EDDD;  // 0053EDD9 jmp 0x0053EDDD
    }
    c.eax = 0u;  // 0053EDDB xor eax, eax
loc_0053EDDD:
    c.xmm[0] = X86Xmm{};  // 0053EDDD xorps xmm0, xmm0
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 0053EDE0 cvtsi2ss xmm1, eax
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 0053EDE7 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0053EE86;  // 0053EDEB jnp 0x0053EE86
    c.edx = R32(c.esp + 0x20u);  // 0053EDF1 mov edx, [esp+0x20]
    W32(c.esp + 0x1Cu, c.edx);  // 0053EDF5 mov [esp+0x1C], edx
    c.edx = R32(c.esp + 0x24u);  // 0053EDF9 mov edx, [esp+0x24]
    LoadSS(c, 1, R32(c.esp + 0x1Cu));  // 0053EDFD movss xmm1, dword ptr [esp+0x1C]
    W32(c.esp + 0x18u, c.edx);  // 0053EE03 mov [esp+0x18], edx
    if (c.xmm[1].f[0] > F(c.esp + 0x18u)) {  // 0053EE0C jbe 0x0053EE15
        c.eax = 0x1u;  // 0053EE0E mov eax, 0x01
        goto loc_0053EE17;  // 0053EE13 jmp 0x0053EE17
    }
    c.eax = 0u;  // 0053EE15 xor eax, eax
loc_0053EE17:
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 0053EE17 cvtsi2ss xmm1, eax
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 0053EE1E lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0053EE86;  // 0053EE22 jnp 0x0053EE86
    c.eax = R32(c.esp + 0x28u);  // 0053EE24 mov eax, [esp+0x28]
    W32(c.esp + 0x1Cu, c.ecx);  // 0053EE28 mov [esp+0x1C], ecx
    LoadSS(c, 1, R32(c.esp + 0x1Cu));  // 0053EE2C movss xmm1, dword ptr [esp+0x1C]
    W32(c.esp + 0x18u, c.eax);  // 0053EE32 mov [esp+0x18], eax
    if (c.xmm[1].f[0] > F(c.esp + 0x18u)) {  // 0053EE3B jbe 0x0053EE44
        c.eax = 0x1u;  // 0053EE3D mov eax, 0x01
        goto loc_0053EE46;  // 0053EE42 jmp 0x0053EE46
    }
    c.eax = 0u;  // 0053EE44 xor eax, eax
loc_0053EE46:
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 0053EE46 cvtsi2ss xmm1, eax
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 0053EE4D lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0053EE86;  // 0053EE51 jnp 0x0053EE86
    c.ecx = R32(c.esp + 0x2Cu);  // 0053EE53 mov ecx, [esp+0x2C]
    W32(c.esp + 0x1Cu, c.edx);  // 0053EE57 mov [esp+0x1C], edx
    LoadSS(c, 1, R32(c.esp + 0x1Cu));  // 0053EE5B movss xmm1, dword ptr [esp+0x1C]
    W32(c.esp + 0x18u, c.ecx);  // 0053EE61 mov [esp+0x18], ecx
    if (c.xmm[1].f[0] > F(c.esp + 0x18u)) {  // 0053EE6A jbe 0x0053EE73
        c.eax = 0x1u;  // 0053EE6C mov eax, 0x01
        goto loc_0053EE75;  // 0053EE71 jmp 0x0053EE75
    }
    c.eax = 0u;  // 0053EE73 xor eax, eax
loc_0053EE75:
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 0053EE75 cvtsi2ss xmm1, eax
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 0053EE7C lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0053EF21;  // 0053EE80 jp 0x0053EF21
loc_0053EE86:
    c.ecx = R32(c.esp + 0x94u);  // 0053EE86 mov ecx, [esp+0x94]
    c.eax = c.esi - 0x1u;  // 0053EE8D lea eax, [esi-0x01]
    if (c.eax >= c.ecx) {  // 0053EE92 jb 0x0053EEAF
        c.edx = c.esi + 0x3u;  // 0053EE94 lea edx, [esi+0x03]
        Push(c, c.edx);  // 0053EE97 push edx
        Push(c, c.esi);  // 0053EE98 push esi
        c.ecx = c.esp + 0x94u;  // 0053EE99 lea ecx, [esp+0x94]
        CallAt(c, 0x00015A90, 0x0053EEA5);  // 0053EEA0 call 0x00015A90
        c.ebp = R32(c.esp + 0x8Cu);  // 0053EEA5 mov ebp, [esp+0x8C]
        c.edi = c.ebx + c.ebp * 1;  // 0053EEAC lea edi, [ebx+ebp*1]
    }
    c.eax = c.edi;  // 0053EEAF mov eax, edi
    c.eax = R32(c.eax);  // 0053EEB1 mov eax, [eax]
    Push(c, c.eax);  // 0053EEB3 push eax
    c.ecx = c.esp + 0x70u;  // 0053EEB4 lea ecx, [esp+0x70]
    Push(c, c.ecx);  // 0053EEB8 push ecx
    CallAt(c, R32(0x922BA0u), 0x0053EEBF);  // 0053EEB9 call [0x00922BA0]
    c.edx = R32(c.eax);  // 0053EEBF mov edx, [eax]
    W32(c.esp + 0x50u, c.edx);  // 0053EEC1 mov [esp+0x50], edx
    c.ecx = R32(c.eax + 0x4u);  // 0053EEC5 mov ecx, [eax+0x04]
    W32(c.esp + 0x54u, c.ecx);  // 0053EEC8 mov [esp+0x54], ecx
    c.edx = R32(c.eax + 0x8u);  // 0053EECC mov edx, [eax+0x08]
    c.ecx = R32(c.esp + 0x9Cu);  // 0053EECF mov ecx, [esp+0x9C]
    c.eax = c.esi - 0x1u;  // 0053EED6 lea eax, [esi-0x01]
    c.esp = c.esp + 0x8u;  // 0053EED9 add esp, 0x08
    ua = c.eax; ub = c.ecx;
    W32(c.esp + 0x50u, c.edx);  // 0053EEDE mov [esp+0x50], edx
    if (ua >= ub) {  // 0053EEE2 jb 0x0053EEFF
        c.eax = c.esi + 0x3u;  // 0053EEE4 lea eax, [esi+0x03]
        Push(c, c.eax);  // 0053EEE7 push eax
        Push(c, c.esi);  // 0053EEE8 push esi
        c.ecx = c.esp + 0x94u;  // 0053EEE9 lea ecx, [esp+0x94]
        CallAt(c, 0x00015A90, 0x0053EEF5);  // 0053EEF0 call 0x00015A90
        c.ebp = R32(c.esp + 0x8Cu);  // 0053EEF5 mov ebp, [esp+0x8C]
        c.edi = c.ebx + c.ebp * 1;  // 0053EEFC lea edi, [ebx+ebp*1]
    }
    c.edi = R32(c.edi);  // 0053EEFF mov edi, [edi]
    Push(c, 0x1u);  // 0053EF01 push 0x01
    c.ecx = c.esp + 0x4Cu;  // 0053EF03 lea ecx, [esp+0x4C]
    Push(c, c.ecx);  // 0053EF07 push ecx
    c.edx = c.esp + 0xA0u;  // 0053EF08 lea edx, [esp+0xA0]
    Push(c, c.edx);  // 0053EF0F push edx
    Push(c, c.edi);  // 0053EF10 push edi
    CallAt(c, R32(0x9226F8u), 0x0053EF17);  // 0053EF11 call [0x009226F8]
    Push(c, 0x0u);  // 0053EF17 push 0x00
    CallAt(c, 0x0011E540, 0x0053EF1E);  // 0053EF19 call 0x0011E540
    c.esp = c.esp + 0x14u;  // 0053EF1E add esp, 0x14
loc_0053EF21:
    c.edx = R32(c.esp + 0x94u);  // 0053EF21 mov edx, [esp+0x94]
    c.esi = c.esi + 1u;  // 0053EF28 inc esi
    c.ecx = 0u;  // 0053EF29 xor ecx, ecx
    c.eax = c.esi - 0x1u;  // 0053EF2B lea eax, [esi-0x01]
    c.ebx = c.ebx + 0x4u;  // 0053EF2E add ebx, 0x04
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(c.edx)) ? 1u : 0u);  // 0053EF33 setl cl
    c.eax = c.ecx;  // 0053EF36 mov eax, ecx
    if (c.eax != 0) goto loc_0053ECC0;  // 0053EF3A jnz 0x0053ECC0
    c.edi = Pop(c);  // 0053EF40 pop edi
    c.esi = Pop(c);  // 0053EF41 pop esi
loc_0053EF42:
    ua = c.ebp;
    W32(c.esp + 0x78u, 0xFFFFFFFFu);  // 0053EF44 mov dword ptr [esp+0x78], 0xFFFFFFFF
    if (ua != 0) {  // 0053EF4C jz 0x0053EF57
        Push(c, c.ebp);  // 0053EF4E push ebp
        CallAt(c, 0x002F5E10, 0x0053EF54);  // 0053EF4F call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0053EF54 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x70u);  // 0053EF57 mov ecx, [esp+0x70]
    c.ebp = Pop(c);  // 0053EF5B pop ebp
    c.ebx = Pop(c);  // 0053EF5C pop ebx
    W32(c.fs_base, c.ecx);  // 0053EF5D mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x74u;  // 0053EF64 add esp, 0x74
    return Ret(c);  // 0053EF67 ret
}

// BroLvl_kasserine_Event5Nebelwerfers (005425C0): calls the script interface's GScr_FindZone ("kasserine_nebelwerfers"), the script interface's GameApi_SetFloat34AndBump, Scr_WaitOnObject, the script interface's GScr_GetEntArray ("ev05_nebelwerfer00"), DynArray_Resize, the script interface's GScr_GetEntArray ("ev05_nebelwerfer01"), DynArray_Resize, DynArray_Resize ("ev05_nebelwerfer00"), BroScr_SpawnVehicleFromEnt, DynArray_Resize, DynArray_Resize ("ev05_nebelwerfer01"), BroScr_SpawnVehicleFromEnt, DynArray_Resize; in an SEH frame, its script strings released
void BroLvl_kasserine_Event5Nebelwerfers(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 005425C0 push 0xFFFFFFFF
    Push(c, 0x34A752u);  // 005425C2 push 0x34A752
    c.eax = R32(c.fs_base);  // 005425C7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005425CD push eax
    W32(c.fs_base, c.esp);  // 005425CE mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 005425D5 sub esp, 0x0C
    Push(c, c.ebx);  // 005425D8 push ebx
    Push(c, c.ebp);  // 005425D9 push ebp
    Push(c, c.esi);  // 005425DA push esi
    Push(c, c.edi);  // 005425DB push edi
    Push(c, 0x803AC4u);  // 005425DC push 0x803AC4
    c.ecx = c.esp + 0x14u;  // 005425E1 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005425EA);  // 005425E5 call 0x0011EB50
    c.eax = c.esp + 0x10u;  // 005425EA lea eax, [esp+0x10]
    Push(c, c.eax);  // 005425EE push eax
    W32(c.esp + 0x28u, 0x0u);  // 005425EF mov dword ptr [esp+0x28], 0x00
    CallAt(c, R32(0x922494u), 0x005425FD);  // 005425F7 call [0x00922494]
    c.ecx = R32(0x921E04u);  // 005425FD mov ecx, [0x00921E04]
    W32(c.ecx + 0x90Cu, c.eax);  // 00542603 mov [ecx+0x90C], eax
    c.ebx = c.ebx | 0xFFFFFFFFu;  // 00542609 or ebx, 0xFFFFFFFF
    c.esp = c.esp + 0x4u;  // 0054260C add esp, 0x04
    c.ecx = c.esp + 0x10u;  // 0054260F lea ecx, [esp+0x10]
    W32(c.esp + 0x24u, c.ebx);  // 00542613 mov [esp+0x24], ebx
    CallAt(c, 0x0011D640, 0x0054261C);  // 00542617 call 0x0011D640
    c.edx = R32(0x921E04u);  // 0054261C mov edx, [0x00921E04]
    c.esi = R32(c.edx + 0x90Cu);  // 00542622 mov esi, [edx+0x90C]
    Push(c, 0x0u);  // 00542628 push 0x00
    Push(c, c.esi);  // 0054262A push esi
    CallAt(c, R32(0x9224A4u), 0x00542631);  // 0054262B call [0x009224A4]
    Push(c, c.esi);  // 00542631 push esi
    CallAt(c, 0x0011E780, 0x00542637);  // 00542632 call 0x0011E780
    c.esp = c.esp + 0xCu;  // 00542637 add esp, 0x0C
    Push(c, 0x803AB0u);  // 0054263A push 0x803AB0
    c.ecx = c.esp + 0x14u;  // 0054263F lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00542648);  // 00542643 call 0x0011EB50
    Push(c, 0x0u);  // 00542648 push 0x00
    Push(c, 0x0u);  // 0054264A push 0x00
    Push(c, 0x0u);  // 0054264C push 0x00
    c.eax = c.esp + 0x1Cu;  // 0054264E lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00542652 push 0xD786B4C
    c.ebp = 0x1u;  // 00542657 mov ebp, 0x01
    Push(c, c.eax);  // 0054265C push eax
    W32(c.esp + 0x38u, c.ebp);  // 0054265D mov [esp+0x38], ebp
    CallAt(c, R32(0x9221C4u), 0x00542667);  // 00542661 call [0x009221C4]
    c.esi = R32(0x921E04u);  // 00542667 mov esi, [0x00921E04]
    c.esi = c.esi + 0x8B0u;  // 0054266D add esi, 0x8B0
    c.edi = c.eax;  // 00542673 mov edi, eax
    c.eax = R32(c.esi + 0x8u);  // 00542675 mov eax, [esi+0x08]
    c.esp = c.esp + 0x14u;  // 00542678 add esp, 0x14
    if (int32_t(c.eax) == 0) {  // 0054267D jnbe 0x00542689
        Push(c, 0x4u);  // 0054267F push 0x04
        Push(c, c.ebp);  // 00542681 push ebp
        c.ecx = c.esi;  // 00542682 mov ecx, esi
        CallAt(c, 0x00015A90, 0x00542689);  // 00542684 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 00542689 mov esi, [esi]
    c.ecx = c.esp + 0x10u;  // 0054268B lea ecx, [esp+0x10]
    W32(c.esi, c.edi);  // 0054268F mov [esi], edi
    W32(c.esp + 0x24u, c.ebx);  // 00542691 mov [esp+0x24], ebx
    CallAt(c, 0x0011D640, 0x0054269A);  // 00542695 call 0x0011D640
    Push(c, 0x803A9Cu);  // 0054269A push 0x803A9C
    c.ecx = c.esp + 0x14u;  // 0054269F lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x005426A8);  // 005426A3 call 0x0011EB50
    Push(c, 0x0u);  // 005426A8 push 0x00
    Push(c, 0x0u);  // 005426AA push 0x00
    Push(c, 0x0u);  // 005426AC push 0x00
    c.ecx = c.esp + 0x1Cu;  // 005426AE lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 005426B2 push 0xD786B4C
    Push(c, c.ecx);  // 005426B7 push ecx
    W32(c.esp + 0x38u, 0x2u);  // 005426B8 mov dword ptr [esp+0x38], 0x02
    CallAt(c, R32(0x9221C4u), 0x005426C6);  // 005426C0 call [0x009221C4]
    c.esi = R32(0x921E04u);  // 005426C6 mov esi, [0x00921E04]
    c.esi = c.esi + 0x8B0u;  // 005426CC add esi, 0x8B0
    c.edi = c.eax;  // 005426D2 mov edi, eax
    c.eax = R32(c.esi + 0x8u);  // 005426D4 mov eax, [esi+0x08]
    c.esp = c.esp + 0x14u;  // 005426D7 add esp, 0x14
    if (c.eax <= c.ebp) {  // 005426DC jnbe 0x005426E9
        Push(c, 0x5u);  // 005426DE push 0x05
        Push(c, 0x2u);  // 005426E0 push 0x02
        c.ecx = c.esi;  // 005426E2 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005426E9);  // 005426E4 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 005426E9 mov esi, [esi]
    c.esi = c.esi + 0x4u;  // 005426EB add esi, 0x04
    c.ecx = c.esp + 0x10u;  // 005426EE lea ecx, [esp+0x10]
    W32(c.esi, c.edi);  // 005426F2 mov [esi], edi
    W32(c.esp + 0x24u, c.ebx);  // 005426F4 mov [esp+0x24], ebx
    CallAt(c, 0x0011D640, 0x005426FD);  // 005426F8 call 0x0011D640
    c.edx = R32(0x921E04u);  // 005426FD mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x90Cu);  // 00542703 mov eax, [edx+0x90C]
    Push(c, c.eax);  // 00542709 push eax
    Push(c, c.ecx);  // 0054270A push ecx
    c.ecx = c.esp;  // 0054270B mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 0054270D mov [esp+0x18], esp
    Push(c, 0x803AB0u);  // 00542711 push 0x803AB0
    CallAt(c, 0x0011EB50, 0x0054271B);  // 00542716 call 0x0011EB50
    c.esi = R32(0x921E04u);  // 0054271B mov esi, [0x00921E04]
    c.eax = R32(c.esi + 0x8B8u);  // 00542721 mov eax, [esi+0x8B8]
    c.esi = c.esi + 0x8B0u;  // 00542727 add esi, 0x8B0
    ua = c.eax;
    W32(c.esp + 0x2Cu, 0x3u);  // 0054272F mov dword ptr [esp+0x2C], 0x03
    if (int32_t(ua) == 0) {  // 00542737 jnbe 0x00542743
        Push(c, 0x4u);  // 00542739 push 0x04
        Push(c, c.ebp);  // 0054273B push ebp
        c.ecx = c.esi;  // 0054273C mov ecx, esi
        CallAt(c, 0x00015A90, 0x00542743);  // 0054273E call 0x00015A90
    }
    c.esi = R32(c.esi);  // 00542743 mov esi, [esi]
    Push(c, c.ecx);  // 00542745 push ecx
    c.ecx = R32(c.esi);  // 00542746 mov ecx, [esi]
    c.eax = c.esp;  // 00542748 mov eax, esp
    c.edx = c.esp + 0x20u;  // 0054274A lea edx, [esp+0x20]
    W32(c.esp + 0x1Cu, c.esp);  // 0054274E mov [esp+0x1C], esp
    Push(c, c.edx);  // 00542752 push edx
    W32(c.eax, c.ecx);  // 00542753 mov [eax], ecx
    W32(c.esp + 0x34u, c.ebx);  // 00542755 mov [esp+0x34], ebx
    CallAt(c, 0x00133EB0, 0x0054275E);  // 00542759 call 0x00133EB0
    c.esi = R32(0x921E04u);  // 0054275E mov esi, [0x00921E04]
    c.esi = c.esi + 0x8B0u;  // 00542764 add esi, 0x8B0
    c.edi = c.eax;  // 0054276A mov edi, eax
    c.eax = R32(c.esi + 0x8u);  // 0054276C mov eax, [esi+0x08]
    c.esp = c.esp + 0x10u;  // 0054276F add esp, 0x10
    if (int32_t(c.eax) == 0) {  // 00542774 jnbe 0x00542780
        Push(c, 0x4u);  // 00542776 push 0x04
        Push(c, c.ebp);  // 00542778 push ebp
        c.ecx = c.esi;  // 00542779 mov ecx, esi
        CallAt(c, 0x00015A90, 0x00542780);  // 0054277B call 0x00015A90
    }
    c.esi = R32(c.esi);  // 00542780 mov esi, [esi]
    c.eax = R32(c.edi);  // 00542782 mov eax, [edi]
    W32(c.esi, c.eax);  // 00542784 mov [esi], eax
    c.ecx = R32(0x921E04u);  // 00542786 mov ecx, [0x00921E04]
    c.edx = R32(c.ecx + 0x90Cu);  // 0054278C mov edx, [ecx+0x90C]
    Push(c, c.edx);  // 00542792 push edx
    Push(c, c.ecx);  // 00542793 push ecx
    c.ecx = c.esp;  // 00542794 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00542796 mov [esp+0x1C], esp
    Push(c, 0x803A9Cu);  // 0054279A push 0x803A9C
    CallAt(c, 0x0011EB50, 0x005427A4);  // 0054279F call 0x0011EB50
    c.esi = R32(0x921E04u);  // 005427A4 mov esi, [0x00921E04]
    c.eax = R32(c.esi + 0x8B8u);  // 005427AA mov eax, [esi+0x8B8]
    c.esi = c.esi + 0x8B0u;  // 005427B0 add esi, 0x8B0
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x2Cu, 0x4u);  // 005427B8 mov dword ptr [esp+0x2C], 0x04
    if (ua <= ub) {  // 005427C0 jnbe 0x005427CD
        Push(c, 0x5u);  // 005427C2 push 0x05
        Push(c, 0x2u);  // 005427C4 push 0x02
        c.ecx = c.esi;  // 005427C6 mov ecx, esi
        CallAt(c, 0x00015A90, 0x005427CD);  // 005427C8 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 005427CD mov eax, [esi]
    Push(c, c.ecx);  // 005427CF push ecx
    c.eax = c.eax + 0x4u;  // 005427D0 add eax, 0x04
    c.eax = R32(c.eax);  // 005427D3 mov eax, [eax]
    c.ecx = c.esp;  // 005427D5 mov ecx, esp
    W32(c.ecx, c.eax);  // 005427D7 mov [ecx], eax
    c.ecx = c.esp + 0x24u;  // 005427D9 lea ecx, [esp+0x24]
    W32(c.esp + 0x20u, c.esp);  // 005427DD mov [esp+0x20], esp
    Push(c, c.ecx);  // 005427E1 push ecx
    W32(c.esp + 0x34u, c.ebx);  // 005427E2 mov [esp+0x34], ebx
    CallAt(c, 0x00133EB0, 0x005427EB);  // 005427E6 call 0x00133EB0
    c.esi = R32(0x921E04u);  // 005427EB mov esi, [0x00921E04]
    c.esi = c.esi + 0x8B0u;  // 005427F1 add esi, 0x8B0
    c.edi = c.eax;  // 005427F7 mov edi, eax
    c.eax = R32(c.esi + 0x8u);  // 005427F9 mov eax, [esi+0x08]
    c.esp = c.esp + 0x10u;  // 005427FC add esp, 0x10
    if (c.eax > c.ebp) {  // 00542801 jbe 0x0054281F
        c.esi = R32(c.esi);  // 00542803 mov esi, [esi]
        c.edx = R32(c.edi);  // 00542805 mov edx, [edi]
        c.esi = c.esi + 0x4u;  // 00542807 add esi, 0x04
        W32(c.esi, c.edx);  // 0054280A mov [esi], edx
        c.ecx = R32(c.esp + 0x1Cu);  // 0054280C mov ecx, [esp+0x1C]
        W32(c.fs_base, c.ecx);  // 00542810 mov fs:[0x00000000], ecx
        c.edi = Pop(c);  // 00542817 pop edi
        c.esi = Pop(c);  // 00542818 pop esi
        c.ebp = Pop(c);  // 00542819 pop ebp
        c.ebx = Pop(c);  // 0054281A pop ebx
        c.esp = c.esp + 0x18u;  // 0054281B add esp, 0x18
        return Ret(c);  // 0054281E ret
    }
    Push(c, 0x5u);  // 0054281F push 0x05
    Push(c, 0x2u);  // 00542821 push 0x02
    c.ecx = c.esi;  // 00542823 mov ecx, esi
    CallAt(c, 0x00015A90, 0x0054282A);  // 00542825 call 0x00015A90
    c.esi = R32(c.esi);  // 0054282A mov esi, [esi]
    c.eax = R32(c.edi);  // 0054282C mov eax, [edi]
    c.ecx = R32(c.esp + 0x1Cu);  // 0054282E mov ecx, [esp+0x1C]
    c.esi = c.esi + 0x4u;  // 00542832 add esi, 0x04
    c.edi = Pop(c);  // 00542835 pop edi
    W32(c.esi, c.eax);  // 00542836 mov [esi], eax
    c.esi = Pop(c);  // 00542838 pop esi
    c.ebp = Pop(c);  // 00542839 pop ebp
    W32(c.fs_base, c.ecx);  // 0054283A mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00542841 pop ebx
    c.esp = c.esp + 0x18u;  // 00542842 add esp, 0x18
    return Ret(c);  // 00542845 ret
}

// BroLvl_kasserine_Ev05FirstLedgeRoofy (00542850): calls Scr_WaitTill, the script interface's GScr_GetEntArray ("ev05_first_ledge"), the script interface's GScr_GetAI ("axis"), DynArray_Resize, ScrCall_ScrEnt_GetScriptNoteworthy, DynArray_Resize, ScrCall_ScrEnt_GetScriptNoteworthy, DynArray_Resize ("roofy"), DynArray_Resize (2 times), the script interface's GScr_Delete, Scr_Free (2 times); sets to 1 the bytes +0x38, +0x38 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_kasserine_Ev05FirstLedgeRoofy(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00542850 push 0xFFFFFFFF
    Push(c, 0x34A784u);  // 00542852 push 0x34A784
    c.eax = R32(c.fs_base);  // 00542857 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0054285D push eax
    W32(c.fs_base, c.esp);  // 0054285E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x20u;  // 00542865 sub esp, 0x20
    Push(c, c.ebx);  // 00542868 push ebx
    Push(c, c.ebp);  // 00542869 push ebp
    Push(c, c.esi);  // 0054286A push esi
    Push(c, c.edi);  // 0054286B push edi
    c.eax = 0xE2A210CFu;  // 0054286C mov eax, 0xE2A210CF
    Push(c, c.eax);  // 00542871 push eax
    Push(c, c.ecx);  // 00542872 push ecx
    c.ecx = R32(c.esp + 0x48u);  // 00542873 mov ecx, [esp+0x48]
    c.eax = c.esp;  // 00542877 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00542879 mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 0054287D mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00542884);  // 0054287F call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00542884 add esp, 0x08
    Push(c, 0x803ADCu);  // 00542887 push 0x803ADC
    c.ecx = c.esp + 0x44u;  // 0054288C lea ecx, [esp+0x44]
    CallAt(c, 0x0011EB50, 0x00542895);  // 00542890 call 0x0011EB50
    c.ebx = 0u;  // 00542895 xor ebx, ebx
    Push(c, c.ebx);  // 00542897 push ebx
    Push(c, c.ebx);  // 00542898 push ebx
    Push(c, c.ebx);  // 00542899 push ebx
    c.edx = c.esp + 0x4Cu;  // 0054289A lea edx, [esp+0x4C]
    Push(c, 0xD786B4Cu);  // 0054289E push 0xD786B4C
    Push(c, c.edx);  // 005428A3 push edx
    W32(c.esp + 0x4Cu, c.ebx);  // 005428A4 mov [esp+0x4C], ebx
    CallAt(c, R32(0x9221C4u), 0x005428AE);  // 005428A8 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 005428AE add esp, 0x14
    c.ecx = c.esp + 0x40u;  // 005428B1 lea ecx, [esp+0x40]
    W32(c.esp + 0x38u, 0xFFFFFFFFu);  // 005428B5 mov dword ptr [esp+0x38], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005428C2);  // 005428BD call 0x0011D640
    W32(c.esp + 0x18u, c.ebx);  // 005428C2 mov [esp+0x18], ebx
    W32(c.esp + 0x1Cu, c.ebx);  // 005428C6 mov [esp+0x1C], ebx
    W32(c.esp + 0x20u, c.ebx);  // 005428CA mov [esp+0x20], ebx
    c.esi = 0x1u;  // 005428CE mov esi, 0x01
    Push(c, 0x83208Cu);  // 005428D3 push 0x83208C
    c.ecx = c.esp + 0x44u;  // 005428D8 lea ecx, [esp+0x44]
    W32(c.esp + 0x3Cu, c.esi);  // 005428DC mov [esp+0x3C], esi
    CallAt(c, 0x0011EB50, 0x005428E5);  // 005428E0 call 0x0011EB50
    c.eax = c.esp + 0x40u;  // 005428E5 lea eax, [esp+0x40]
    Push(c, c.eax);  // 005428E9 push eax
    c.ecx = c.esp + 0x1Cu;  // 005428EA lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 005428EE push ecx
    W8(c.esp + 0x40u, uint8_t(0x2u));  // 005428EF mov byte ptr [esp+0x40], 0x02
    CallAt(c, R32(0x9223D0u), 0x005428FA);  // 005428F4 call [0x009223D0]
    c.esp = c.esp + 0x8u;  // 005428FA add esp, 0x08
    c.ecx = c.esp + 0x40u;  // 005428FD lea ecx, [esp+0x40]
    W8(c.esp + 0x38u, uint8_t(0x1u));  // 00542901 mov byte ptr [esp+0x38], 0x01
    CallAt(c, 0x0011D640, 0x0054290B);  // 00542906 call 0x0011D640
    c.edi = 0u;  // 0054290B xor edi, edi
    c.ebp = 0u;  // 0054290D xor ebp, ebp
    W32(c.esp + 0x24u, c.edi);  // 0054290F mov [esp+0x24], edi
    W32(c.esp + 0x28u, c.ebx);  // 00542913 mov [esp+0x28], ebx
    W32(c.esp + 0x2Cu, c.ebp);  // 00542917 mov [esp+0x2C], ebp
    c.eax = R32(c.esp + 0x20u);  // 0054291B mov eax, [esp+0x20]
    c.ecx = 0u;  // 0054291F xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.ebx)) ? 1u : 0u);  // 00542923 setnle cl
    W8(c.esp + 0x38u, uint8_t(0x3u));  // 00542926 mov byte ptr [esp+0x38], 0x03
    if (c.ecx == c.ebx) goto loc_00542A38;  // 0054292D jz 0x00542A38
loc_00542933:
    c.ecx = c.esi - 0x1u;  // 00542933 lea ecx, [esi-0x01]
    if (c.ecx < c.eax) {  // 00542938 jnb 0x00542943
        c.edx = R32(c.esp + 0x18u);  // 0054293A mov edx, [esp+0x18]
        c.ecx = c.edi + c.edx * 1;  // 0054293E lea ecx, [edi+edx*1]
        goto loc_00542957;  // 00542941 jmp 0x00542957
    }
    c.eax = c.esi + 0x3u;  // 00542943 lea eax, [esi+0x03]
    Push(c, c.eax);  // 00542946 push eax
    Push(c, c.esi);  // 00542947 push esi
    c.ecx = c.esp + 0x20u;  // 00542948 lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x00542951);  // 0054294C call 0x00015A90
    c.ecx = R32(c.esp + 0x18u);  // 00542951 mov ecx, [esp+0x18]
    c.ecx = c.ecx + c.edi;  // 00542955 add ecx, edi
loc_00542957:
    c.edx = c.esp + 0x40u;  // 00542957 lea edx, [esp+0x40]
    Push(c, c.edx);  // 0054295B push edx
    CallAt(c, 0x0011A0D0, 0x00542961);  // 0054295C call 0x0011A0D0
    ua = R32(c.eax); ub = c.ebx;
    c.ecx = c.esp + 0x40u;  // 00542963 lea ecx, [esp+0x40]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 00542967 setnz bl
    CallAt(c, 0x0011D640, 0x0054296F);  // 0054296A call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_00542A18;  // 00542971 jz 0x00542A18
    c.ecx = R32(c.esp + 0x20u);  // 00542977 mov ecx, [esp+0x20]
    c.eax = c.esi - 0x1u;  // 0054297B lea eax, [esi-0x01]
    if (c.eax < c.ecx) {  // 00542980 jnb 0x0054298B
        c.eax = R32(c.esp + 0x18u);  // 00542982 mov eax, [esp+0x18]
        c.ecx = c.edi + c.eax * 1;  // 00542986 lea ecx, [edi+eax*1]
        goto loc_005429A0;  // 00542989 jmp 0x005429A0
    }
    c.ecx = c.esi + 0x3u;  // 0054298B lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 0054298E push ecx
    Push(c, c.esi);  // 0054298F push esi
    c.ecx = c.esp + 0x20u;  // 00542990 lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x00542999);  // 00542994 call 0x00015A90
    c.edx = R32(c.esp + 0x18u);  // 00542999 mov edx, [esp+0x18]
    c.ecx = c.edi + c.edx * 1;  // 0054299D lea ecx, [edi+edx*1]
loc_005429A0:
    c.eax = c.esp + 0x10u;  // 005429A0 lea eax, [esp+0x10]
    Push(c, c.eax);  // 005429A4 push eax
    CallAt(c, 0x0011A0D0, 0x005429AA);  // 005429A5 call 0x0011A0D0
    Push(c, 0x8038E0u);  // 005429AA push 0x8038E0
    Push(c, c.eax);  // 005429AF push eax
    W8(c.esp + 0x40u, uint8_t(0x4u));  // 005429B0 mov byte ptr [esp+0x40], 0x04
    CallAt(c, 0x0011D7C0, 0x005429BA);  // 005429B5 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 005429BA add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 005429BD lea ecx, [esp+0x10]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 005429C1 mov bl, al
    W8(c.esp + 0x38u, uint8_t(0x3u));  // 005429C3 mov byte ptr [esp+0x38], 0x03
    CallAt(c, 0x0011D640, 0x005429CD);  // 005429C8 call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_00542A18;  // 005429CF jz 0x00542A18
    c.ecx = R32(c.esp + 0x20u);  // 005429D1 mov ecx, [esp+0x20]
    c.eax = c.esi - 0x1u;  // 005429D5 lea eax, [esi-0x01]
    if (c.eax < c.ecx) {  // 005429DA jnb 0x005429E5
        c.ecx = R32(c.esp + 0x18u);  // 005429DC mov ecx, [esp+0x18]
        c.ebx = c.edi + c.ecx * 1;  // 005429E0 lea ebx, [edi+ecx*1]
        goto loc_005429FA;  // 005429E3 jmp 0x005429FA
    }
    c.edx = c.esi + 0x3u;  // 005429E5 lea edx, [esi+0x03]
    Push(c, c.edx);  // 005429E8 push edx
    Push(c, c.esi);  // 005429E9 push esi
    c.ecx = c.esp + 0x20u;  // 005429EA lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x005429F3);  // 005429EE call 0x00015A90
    c.eax = R32(c.esp + 0x18u);  // 005429F3 mov eax, [esp+0x18]
    c.ebx = c.edi + c.eax * 1;  // 005429F7 lea ebx, [edi+eax*1]
loc_005429FA:
    c.ecx = c.ebp + 0x4u;  // 005429FA lea ecx, [ebp+0x04]
    Push(c, c.ecx);  // 005429FD push ecx
    c.edx = c.ebp + 0x1u;  // 005429FE lea edx, [ebp+0x01]
    Push(c, c.edx);  // 00542A01 push edx
    c.ecx = c.esp + 0x2Cu;  // 00542A02 lea ecx, [esp+0x2C]
    CallAt(c, 0x00015A90, 0x00542A0B);  // 00542A06 call 0x00015A90
    c.eax = R32(c.ebx);  // 00542A0B mov eax, [ebx]
    c.ecx = R32(c.esp + 0x24u);  // 00542A0D mov ecx, [esp+0x24]
    W32(c.ecx + c.ebp * 4, c.eax);  // 00542A11 mov [ecx+ebp*4], eax
    c.ebp = R32(c.esp + 0x2Cu);  // 00542A14 mov ebp, [esp+0x2C]
loc_00542A18:
    c.eax = R32(c.esp + 0x20u);  // 00542A18 mov eax, [esp+0x20]
    c.esi = c.esi + 1u;  // 00542A1C inc esi
    c.ecx = 0u;  // 00542A1D xor ecx, ecx
    c.edi = c.edi + 0x4u;  // 00542A1F add edi, 0x04
    c.edx = c.esi - 0x1u;  // 00542A22 lea edx, [esi-0x01]
    SetLow8(c.ecx, (int32_t(c.edx) < int32_t(c.eax)) ? 1u : 0u);  // 00542A27 setl cl
    c.ebx = 0u;  // 00542A2A xor ebx, ebx
    if (c.ecx != 0) goto loc_00542933;  // 00542A2E jnz 0x00542933
    c.edi = R32(c.esp + 0x24u);  // 00542A34 mov edi, [esp+0x24]
loc_00542A38:
    c.eax = 0u;  // 00542A38 xor eax, eax
    c.esi = 0u;  // 00542A3A xor esi, esi
    SetLow8(c.eax, (int32_t(c.ebp) > int32_t(c.ebx)) ? 1u : 0u);  // 00542A3E setnle al
    if (c.eax == c.ebx) goto loc_00542A84;  // 00542A43 jz 0x00542A84
loc_00542A45:
    if (c.esi < c.ebp) {  // 00542A47 jnb 0x00542A4E
        c.eax = c.edi + c.esi * 4;  // 00542A49 lea eax, [edi+esi*4]
        goto loc_00542A6C;  // 00542A4C jmp 0x00542A6C
    }
    c.eax = c.esi + 0x1u;  // 00542A4E lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 00542A51 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 00542A54 push ecx
    Push(c, c.eax);  // 00542A55 push eax
    c.ecx = c.esp + 0x2Cu;  // 00542A56 lea ecx, [esp+0x2C]
    CallAt(c, 0x00015A90, 0x00542A5F);  // 00542A5A call 0x00015A90
    c.edx = R32(c.esp + 0x24u);  // 00542A5F mov edx, [esp+0x24]
    c.ebp = R32(c.esp + 0x2Cu);  // 00542A63 mov ebp, [esp+0x2C]
    c.eax = c.edx + c.esi * 4;  // 00542A67 lea eax, [edx+esi*4]
    c.edi = c.edx;  // 00542A6A mov edi, edx
loc_00542A6C:
    c.eax = R32(c.eax);  // 00542A6C mov eax, [eax]
    Push(c, c.eax);  // 00542A6E push eax
    CallAt(c, R32(0x922540u), 0x00542A75);  // 00542A6F call [0x00922540]
    c.esp = c.esp + 0x4u;  // 00542A75 add esp, 0x04
    c.esi = c.esi + 1u;  // 00542A78 inc esi
    c.eax = 0u;  // 00542A79 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ebp)) ? 1u : 0u);  // 00542A7D setl al
    if (c.eax != c.ebx) goto loc_00542A45;  // 00542A82 jnz 0x00542A45
loc_00542A84:
    ua = c.edi; ub = c.ebx;
    W8(c.esp + 0x38u, uint8_t(0x1u));  // 00542A86 mov byte ptr [esp+0x38], 0x01
    if (ua != ub) {  // 00542A8B jz 0x00542A96
        Push(c, c.edi);  // 00542A8D push edi
        CallAt(c, 0x002F5E10, 0x00542A93);  // 00542A8E call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00542A93 add esp, 0x04
    }
    c.eax = R32(c.esp + 0x18u);  // 00542A96 mov eax, [esp+0x18]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x38u, 0xFFFFFFFFu);  // 00542A9C mov dword ptr [esp+0x38], 0xFFFFFFFF
    if (ua != ub) {  // 00542AA4 jz 0x00542AAF
        Push(c, c.eax);  // 00542AA6 push eax
        CallAt(c, 0x002F5E10, 0x00542AAC);  // 00542AA7 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00542AAC add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x30u);  // 00542AAF mov ecx, [esp+0x30]
    c.edi = Pop(c);  // 00542AB3 pop edi
    c.esi = Pop(c);  // 00542AB4 pop esi
    c.ebp = Pop(c);  // 00542AB5 pop ebp
    W32(c.fs_base, c.ecx);  // 00542AB6 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00542ABD pop ebx
    c.esp = c.esp + 0x2Cu;  // 00542ABE add esp, 0x2C
    return Ret(c);  // 00542AC1 ret
}

// BroLvl_kasserine_Event6TankTargetByExit (00543B70): calls Scr_Wait, the script interface's GScr_GetEntArray ("ev06_tank_target_by_first_exit00"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, BroLvl_kasserine_WaitFramesLoop_5397B0, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's ScrEnt_GetAngles, the script interface's Scr_AnglesToForward, the script interface's ScrEnt_GetOrigin, the script interface's GScr_Earthquake, the script interface's Ent_PlaySoundWithNotify ("bldg_exp_a"), the script interface's GScr_PlaySound ("Building_explo"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread; threads of BroScr_Exploder; in an SEH frame, its script strings released
void BroLvl_kasserine_Event6TankTargetByExit(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 00543B70 push 0xFFFFFFFF
    Push(c, 0x34A888u);  // 00543B72 push 0x34A888
    c.eax = R32(c.fs_base);  // 00543B77 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00543B7D push eax
    W32(c.fs_base, c.esp);  // 00543B7E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x28u;  // 00543B85 sub esp, 0x28
    Push(c, c.esi);  // 00543B88 push esi
    Push(c, c.edi);  // 00543B89 push edi
    Push(c, 0x3F000000u);  // 00543B8A push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x00543B94);  // 00543B8F call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00543B94 add esp, 0x04
    Push(c, 0x803BA4u);  // 00543B97 push 0x803BA4
    c.ecx = c.esp + 0xCu;  // 00543B9C lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00543BA5);  // 00543BA0 call 0x0011EB50
    Push(c, 0x0u);  // 00543BA5 push 0x00
    Push(c, 0x0u);  // 00543BA7 push 0x00
    Push(c, 0x0u);  // 00543BA9 push 0x00
    c.eax = c.esp + 0x14u;  // 00543BAB lea eax, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 00543BAF push 0xD786B4C
    Push(c, c.eax);  // 00543BB4 push eax
    W32(c.esp + 0x4Cu, 0x0u);  // 00543BB5 mov dword ptr [esp+0x4C], 0x00
    CallAt(c, R32(0x9221C4u), 0x00543BC3);  // 00543BBD call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00543BC3 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 00543BC6 lea ecx, [esp+0x08]
    c.esi = c.eax;  // 00543BCA mov esi, eax
    W32(c.esp + 0x38u, 0xFFFFFFFFu);  // 00543BCC mov dword ptr [esp+0x38], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00543BD9);  // 00543BD4 call 0x0011D640
    c.ecx = R32(0x921E04u);  // 00543BD9 mov ecx, [0x00921E04]
    c.edi = R32(c.ecx + 0x924u);  // 00543BDF mov edi, [ecx+0x924]
    Push(c, 0x14u);  // 00543BE5 push 0x14
    CallAt(c, R32(0x922928u), 0x00543BED);  // 00543BE7 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00543BED add esp, 0x04
    if (c.eax != 0) {  // 00543BF2 jz 0x00543C0D
        W32(c.eax, 0x802434u);  // 00543BF4 mov dword ptr [eax], 0x802434
        W32(c.eax + 0x4u, 0x539570u);  // 00543BFA mov dword ptr [eax+0x04], 0x539570
        W32(c.eax + 0x8u, c.edi);  // 00543C01 mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.esi);  // 00543C04 mov [eax+0x0C], esi
        W8(c.eax + 0x10u, uint8_t(0x0u));  // 00543C07 mov byte ptr [eax+0x10], 0x00
        goto loc_00543C0F;  // 00543C0B jmp 0x00543C0F
    }
    c.eax = 0u;  // 00543C0D xor eax, eax
loc_00543C0F:
    Push(c, 0x0u);  // 00543C0F push 0x00
    Push(c, c.eax);  // 00543C11 push eax
    Push(c, c.edi);  // 00543C12 push edi
    Push(c, 0x0u);  // 00543C13 push 0x00
    Push(c, 0x0u);  // 00543C15 push 0x00
    Push(c, 0x0u);  // 00543C17 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00543C1F);  // 00543C19 call [0x0092216C]
    c.edx = R32(0x921E04u);  // 00543C1F mov edx, [0x00921E04]
    c.ecx = R32(c.edx + 0x924u);  // 00543C25 mov ecx, [edx+0x924]
    c.esp = c.esp + 0x14u;  // 00543C2B add esp, 0x14
    c.eax = c.esp;  // 00543C2E mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 00543C30 mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 00543C34 mov [eax], ecx
    CallAt(c, 0x005397B0, 0x00543C3B);  // 00543C36 call 0x005397B0
    c.edx = R32(0x921E04u);  // 00543C3B mov edx, [0x00921E04]
    c.eax = R32(c.edx + 0x924u);  // 00543C41 mov eax, [edx+0x924]
    Push(c, c.eax);  // 00543C47 push eax
    CallAt(c, 0x0011DB20, 0x00543C4D);  // 00543C48 call 0x0011DB20
    c.edi = c.eax;  // 00543C4D mov edi, eax
    c.esp = c.esp + 0x8u;  // 00543C4F add esp, 0x08
    if (c.edi == 0) {  // 00543C54 jnz 0x00543C5B
        c.edi = 0x922E94u;  // 00543C56 mov edi, 0x922E94
    }
    Push(c, 0x744FCCC2u);  // 00543C5B push 0x744FCCC2
    c.ecx = c.edi;  // 00543C60 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x00543C67);  // 00543C62 call 0x0011DB70
    if (c.eax == 0) {  // 00543C69 jnz 0x00543C85
        SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 00543C6B mov al, byte ptr [0x00922ED0]
        W8(c.esp + 0x8u, uint8_t((c.eax & 0xFF)));  // 00543C70 mov byte ptr [esp+0x08], al
        c.ecx = R32(c.esp + 0x8u);  // 00543C74 mov ecx, [esp+0x08]
        Push(c, c.ecx);  // 00543C78 push ecx
        Push(c, 0x744FCCC2u);  // 00543C79 push 0x744FCCC2
        c.ecx = c.edi;  // 00543C7E mov ecx, edi
        CallAt(c, 0x0011EA10, 0x00543C85);  // 00543C80 call 0x0011EA10
    }
    if (uint32_t(R8(c.eax)) != 0x0u) goto loc_00543E8E;  // 00543C88 jnz 0x00543E8E
    c.edx = c.esp + 0x24u;  // 00543C8E lea edx, [esp+0x24]
    Push(c, c.esi);  // 00543C92 push esi
    Push(c, c.edx);  // 00543C93 push edx
    CallAt(c, R32(0x922BA0u), 0x00543C9A);  // 00543C94 call [0x00922BA0]
    c.ecx = R32(c.eax);  // 00543C9A mov ecx, [eax]
    LoadSS(c, 0, R32(0x922EB8u));  // 00543C9C movss xmm0, dword ptr [0x00922EB8]
    W32(c.esp + 0x20u, c.ecx);  // 00543CA4 mov [esp+0x20], ecx
    c.edx = R32(c.eax + 0x4u);  // 00543CA8 mov edx, [eax+0x04]
    W32(c.esp + 0x24u, c.edx);  // 00543CAB mov [esp+0x24], edx
    c.eax = R32(c.eax + 0x8u);  // 00543CAF mov eax, [eax+0x08]
    c.ecx = c.esp + 0x20u;  // 00543CB2 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00543CB6 push ecx
    c.edx = c.esp + 0x18u;  // 00543CB7 lea edx, [esp+0x18]
    Push(c, c.edx);  // 00543CBB push edx
    W32(c.esp + 0x30u, c.eax);  // 00543CBC mov [esp+0x30], eax
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00543CC0 movss [esp+0x1C], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00543CC6 movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00543CCC movss [esp+0x24], xmm0
    CallAt(c, R32(0x922290u), 0x00543CD8);  // 00543CD2 call [0x00922290]
    c.eax = c.esp + 0x34u;  // 00543CD8 lea eax, [esp+0x34]
    Push(c, c.esi);  // 00543CDC push esi
    Push(c, c.eax);  // 00543CDD push eax
    CallAt(c, R32(0x922B20u), 0x00543CE4);  // 00543CDE call [0x00922B20]
    c.ecx = R32(c.eax);  // 00543CE4 mov ecx, [eax]
    W32(c.esp + 0x30u, c.ecx);  // 00543CE6 mov [esp+0x30], ecx
    c.edx = R32(c.eax + 0x4u);  // 00543CEA mov edx, [eax+0x04]
    Push(c, 0x450CA000u);  // 00543CED push 0x450CA000
    c.ecx = c.esp + 0x34u;  // 00543CF2 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 00543CF6 push ecx
    W32(c.esp + 0x3Cu, c.edx);  // 00543CF7 mov [esp+0x3C], edx
    c.eax = R32(c.eax + 0x8u);  // 00543CFB mov eax, [eax+0x08]
    Push(c, 0x40000000u);  // 00543CFE push 0x40000000
    Push(c, 0x3EB851ECu);  // 00543D03 push 0x3EB851EC
    W32(c.esp + 0x48u, c.eax);  // 00543D08 mov [esp+0x48], eax
    CallAt(c, R32(0x922444u), 0x00543D12);  // 00543D0C call [0x00922444]
    c.esp = c.esp + 0x28u;  // 00543D12 add esp, 0x28
    Push(c, 0x803B98u);  // 00543D15 push 0x803B98
    c.ecx = c.esp + 0xCu;  // 00543D1A lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00543D23);  // 00543D1E call 0x0011EB50
    c.edx = R32(c.esp + 0xCu);  // 00543D23 mov edx, [esp+0x0C]
    c.eax = R32(c.esp + 0x10u);  // 00543D27 mov eax, [esp+0x10]
    c.ecx = R32(c.esp + 0x14u);  // 00543D2B mov ecx, [esp+0x14]
    Push(c, 0x0u);  // 00543D2F push 0x00
    W32(c.esp + 0x1Cu, c.edx);  // 00543D31 mov [esp+0x1C], edx
    Push(c, 0x0u);  // 00543D35 push 0x00
    c.edx = c.esp + 0x20u;  // 00543D37 lea edx, [esp+0x20]
    W32(c.esp + 0x24u, c.eax);  // 00543D3B mov [esp+0x24], eax
    Push(c, c.edx);  // 00543D3F push edx
    c.eax = c.esp + 0x14u;  // 00543D40 lea eax, [esp+0x14]
    Push(c, c.eax);  // 00543D44 push eax
    Push(c, c.esi);  // 00543D45 push esi
    W32(c.esp + 0x4Cu, 0x1u);  // 00543D46 mov dword ptr [esp+0x4C], 0x01
    W32(c.esp + 0x34u, c.ecx);  // 00543D4E mov [esp+0x34], ecx
    CallAt(c, R32(0x9221E0u), 0x00543D58);  // 00543D52 call [0x009221E0]
    c.esp = c.esp + 0x14u;  // 00543D58 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 00543D5B lea ecx, [esp+0x08]
    W32(c.esp + 0x38u, 0xFFFFFFFFu);  // 00543D5F mov dword ptr [esp+0x38], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00543D6C);  // 00543D67 call 0x0011D640
    Push(c, 0x802C68u);  // 00543D6C push 0x802C68
    c.ecx = c.esp + 0xCu;  // 00543D71 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00543D7A);  // 00543D75 call 0x0011EB50
    Push(c, 0x0u);  // 00543D7A push 0x00
    Push(c, 0x0u);  // 00543D7C push 0x00
    Push(c, 0x0u);  // 00543D7E push 0x00
    c.ecx = c.esp + 0x14u;  // 00543D80 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00543D84 push ecx
    Push(c, c.esi);  // 00543D85 push esi
    W32(c.esp + 0x4Cu, 0x2u);  // 00543D86 mov dword ptr [esp+0x4C], 0x02
    CallAt(c, R32(0x9221DCu), 0x00543D94);  // 00543D8E call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00543D94 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 00543D97 lea ecx, [esp+0x08]
    W32(c.esp + 0x38u, 0xFFFFFFFFu);  // 00543D9B mov dword ptr [esp+0x38], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00543DA8);  // 00543DA3 call 0x0011D640
    c.eax = R32(0x921E04u);  // 00543DA8 mov eax, [0x00921E04]
    if (c.eax != 0) {  // 00543DAF jz 0x00543DB6
        c.eax = c.eax + 0x4u;  // 00543DB1 add eax, 0x04
        goto loc_00543DB8;  // 00543DB4 jmp 0x00543DB8
    }
    c.eax = 0u;  // 00543DB6 xor eax, eax
loc_00543DB8:
    c.esi = R32(c.eax);  // 00543DB8 mov esi, [eax]
    Push(c, 0x10u);  // 00543DBA push 0x10
    CallAt(c, R32(0x922928u), 0x00543DC2);  // 00543DBC call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00543DC2 add esp, 0x04
    ua = c.eax;
    c.edi = 0x1A9BF0u;  // 00543DC7 mov edi, 0x1A9BF0
    if (ua != 0) {  // 00543DCC jz 0x00543DE3
        W32(c.eax, 0x7F4A1Cu);  // 00543DCE mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, c.edi);  // 00543DD4 mov [eax+0x04], edi
        W32(c.eax + 0x8u, c.esi);  // 00543DD7 mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0x96u);  // 00543DDA mov dword ptr [eax+0x0C], 0x96
        goto loc_00543DE5;  // 00543DE1 jmp 0x00543DE5
    }
    c.eax = 0u;  // 00543DE3 xor eax, eax
loc_00543DE5:
    Push(c, 0x0u);  // 00543DE5 push 0x00
    Push(c, c.eax);  // 00543DE7 push eax
    Push(c, c.esi);  // 00543DE8 push esi
    Push(c, 0x0u);  // 00543DE9 push 0x00
    Push(c, 0x0u);  // 00543DEB push 0x00
    Push(c, 0x0u);  // 00543DED push 0x00
    CallAt(c, R32(0x92216Cu), 0x00543DF5);  // 00543DEF call [0x0092216C]
    c.eax = R32(0x921E04u);  // 00543DF5 mov eax, [0x00921E04]
    c.esp = c.esp + 0x18u;  // 00543DFA add esp, 0x18
    if (c.eax != 0) {  // 00543DFF jz 0x00543E06
        c.eax = c.eax + 0x4u;  // 00543E01 add eax, 0x04
        goto loc_00543E08;  // 00543E04 jmp 0x00543E08
    }
    c.eax = 0u;  // 00543E06 xor eax, eax
loc_00543E08:
    c.esi = R32(c.eax);  // 00543E08 mov esi, [eax]
    Push(c, 0x10u);  // 00543E0A push 0x10
    CallAt(c, R32(0x922928u), 0x00543E12);  // 00543E0C call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00543E12 add esp, 0x04
    if (c.eax != 0) {  // 00543E17 jz 0x00543E2E
        W32(c.eax, 0x7F4A1Cu);  // 00543E19 mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, c.edi);  // 00543E1F mov [eax+0x04], edi
        W32(c.eax + 0x8u, c.esi);  // 00543E22 mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0x97u);  // 00543E25 mov dword ptr [eax+0x0C], 0x97
        goto loc_00543E30;  // 00543E2C jmp 0x00543E30
    }
    c.eax = 0u;  // 00543E2E xor eax, eax
loc_00543E30:
    Push(c, 0x0u);  // 00543E30 push 0x00
    Push(c, c.eax);  // 00543E32 push eax
    Push(c, c.esi);  // 00543E33 push esi
    Push(c, 0x0u);  // 00543E34 push 0x00
    Push(c, 0x0u);  // 00543E36 push 0x00
    Push(c, 0x0u);  // 00543E38 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00543E40);  // 00543E3A call [0x0092216C]
    c.eax = R32(0x921E04u);  // 00543E40 mov eax, [0x00921E04]
    c.esp = c.esp + 0x18u;  // 00543E45 add esp, 0x18
    if (c.eax != 0) {  // 00543E4A jz 0x00543E51
        c.eax = c.eax + 0x4u;  // 00543E4C add eax, 0x04
        goto loc_00543E53;  // 00543E4F jmp 0x00543E53
    }
    c.eax = 0u;  // 00543E51 xor eax, eax
loc_00543E53:
    c.esi = R32(c.eax);  // 00543E53 mov esi, [eax]
    Push(c, 0x10u);  // 00543E55 push 0x10
    CallAt(c, R32(0x922928u), 0x00543E5D);  // 00543E57 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00543E5D add esp, 0x04
    if (c.eax != 0) {  // 00543E62 jz 0x00543E79
        W32(c.eax, 0x7F4A1Cu);  // 00543E64 mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, c.edi);  // 00543E6A mov [eax+0x04], edi
        W32(c.eax + 0x8u, c.esi);  // 00543E6D mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0x98u);  // 00543E70 mov dword ptr [eax+0x0C], 0x98
        goto loc_00543E7B;  // 00543E77 jmp 0x00543E7B
    }
    c.eax = 0u;  // 00543E79 xor eax, eax
loc_00543E7B:
    Push(c, 0x0u);  // 00543E7B push 0x00
    Push(c, c.eax);  // 00543E7D push eax
    Push(c, c.esi);  // 00543E7E push esi
    Push(c, 0x0u);  // 00543E7F push 0x00
    Push(c, 0x0u);  // 00543E81 push 0x00
    Push(c, 0x0u);  // 00543E83 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00543E8B);  // 00543E85 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00543E8B add esp, 0x18
loc_00543E8E:
    c.ecx = R32(c.esp + 0x30u);  // 00543E8E mov ecx, [esp+0x30]
    c.edi = Pop(c);  // 00543E92 pop edi
    W32(c.fs_base, c.ecx);  // 00543E93 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00543E9A pop esi
    c.esp = c.esp + 0x34u;  // 00543E9B add esp, 0x34
    return Ret(c);  // 00543E9E ret
}

// BroLvl_kasserine_Ev06PanzerPath (005446E0): calls ScrString_CopyAppendInt ("ev06_panzer_path"), Scr_Wait, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, ScrString_CopyAppendInt ("targetname"), the script interface's GScr_GetVehicleNode, the script interface's GScr_Vehicle_AttachPath, the script interface's GScr_Vehicle_StartPath, BroLvl_kassrine_ScrIface_Jump9E8_ScriptKeyTable_Find, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, Scr_WaitTill, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, Scr_Wait, the script interface's Scr_QueueNotify (notify hashes 0xFFFFFFFF, 0x40C00000, 0x3A6C2307, 0x3E4CCCCD, 0x40800000, 0xBB9D630F); sets to 1 the byte +0x24 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_kasserine_Ev06PanzerPath(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 005446E0 push 0xFFFFFFFF
    Push(c, 0x34A904u);  // 005446E2 push 0x34A904
    c.eax = R32(c.fs_base);  // 005446E7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005446ED push eax
    W32(c.fs_base, c.esp);  // 005446EE mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 005446F5 sub esp, 0x0C
    Push(c, c.ebp);  // 005446F8 push ebp
    Push(c, c.esi);  // 005446F9 push esi
    Push(c, c.edi);  // 005446FA push edi
    Push(c, 0x803C3Cu);  // 005446FB push 0x803C3C
    c.ecx = c.esp + 0x10u;  // 00544700 lea ecx, [esp+0x10]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 00544704 mov dword ptr [esp+0x14], 0xFFFFFFFF
    c.esi = 0u;  // 0054470C xor esi, esi
    CallAt(c, 0x0011EB50, 0x00544713);  // 0054470E call 0x0011EB50
    c.edi = R32(c.esp + 0x2Cu);  // 00544713 mov edi, [esp+0x2C]
    Push(c, c.edi);  // 00544717 push edi
    c.eax = c.esp + 0x10u;  // 00544718 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0054471C push eax
    c.ecx = c.esp + 0x1Cu;  // 0054471D lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00544721 push ecx
    W32(c.esp + 0x2Cu, c.esi);  // 00544722 mov [esp+0x2C], esi
    CallAt(c, 0x0011B1C0, 0x0054472B);  // 00544726 call 0x0011B1C0
    c.esp = c.esp + 0xCu;  // 0054472B add esp, 0x0C
    Push(c, c.eax);  // 0054472E push eax
    c.ecx = c.esp + 0x10u;  // 0054472F lea ecx, [esp+0x10]
    W8(c.esp + 0x24u, uint8_t(0x1u));  // 00544733 mov byte ptr [esp+0x24], 0x01
    CallAt(c, 0x0011D600, 0x0054473D);  // 00544738 call 0x0011D600
    c.ecx = c.esp + 0x14u;  // 0054473D lea ecx, [esp+0x14]
    W8(c.esp + 0x20u, uint8_t(0x0u));  // 00544741 mov byte ptr [esp+0x20], 0x00
    CallAt(c, 0x0011D640, 0x0054474B);  // 00544746 call 0x0011D640
    Push(c, 0x803C38u);  // 0054474B push 0x803C38
    c.edx = c.esp + 0x10u;  // 00544750 lea edx, [esp+0x10]
    Push(c, c.edx);  // 00544754 push edx
    c.eax = c.esp + 0x1Cu;  // 00544755 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00544759 push eax
    CallAt(c, 0x0011EEC0, 0x0054475F);  // 0054475A call 0x0011EEC0
    c.esp = c.esp + 0xCu;  // 0054475F add esp, 0x0C
    Push(c, c.eax);  // 00544762 push eax
    c.ecx = c.esp + 0x10u;  // 00544763 lea ecx, [esp+0x10]
    W8(c.esp + 0x24u, uint8_t(0x2u));  // 00544767 mov byte ptr [esp+0x24], 0x02
    CallAt(c, 0x0011D600, 0x00544771);  // 0054476C call 0x0011D600
    c.ecx = c.esp + 0x14u;  // 00544771 lea ecx, [esp+0x14]
    W8(c.esp + 0x20u, uint8_t(0x0u));  // 00544775 mov byte ptr [esp+0x20], 0x00
    CallAt(c, 0x0011D640, 0x0054477F);  // 0054477A call 0x0011D640
    ua = c.edi;
    c.ebp = R32(c.esp + 0x30u);  // 00544781 mov ebp, [esp+0x30]
    if (ua == 0) {  // 00544785 jnz 0x00544795
        c.ecx = R32(0x921E04u);  // 00544787 mov ecx, [0x00921E04]
        c.esi = R32(c.ecx + 0x924u);  // 0054478D mov esi, [ecx+0x924]
        goto loc_005447B0;  // 00544793 jmp 0x005447B0
    }
    if (c.edi != 0x1u) goto loc_005447B0;  // 00544798 jnz 0x005447B0
    if (c.ebp != 0) goto loc_005447B0;  // 0054479C jnz 0x005447B0
    Push(c, 0x40C00000u);  // 0054479E push 0x40C00000
loc_005447A3:
    CallAt(c, 0x0011E4F0, 0x005447A8);  // 005447A3 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 005447A8 add esp, 0x04
    goto loc_005447B0;  // 005447AB jmp 0x005447B0
loc_005447B0:
    Push(c, c.esi);  // 005447B0 push esi
    CallAt(c, 0x0011DB20, 0x005447B6);  // 005447B1 call 0x0011DB20
    c.edi = c.eax;  // 005447B6 mov edi, eax
    c.esp = c.esp + 0x4u;  // 005447B8 add esp, 0x04
    if (c.edi == 0) {  // 005447BD jnz 0x005447C4
        c.edi = 0x922E94u;  // 005447BF mov edi, 0x922E94
    }
    Push(c, 0x3A6C2307u);  // 005447C4 push 0x3A6C2307
    c.ecx = c.edi;  // 005447C9 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x005447D0);  // 005447CB call 0x0011DB70
    if (c.eax == 0) {  // 005447D2 jnz 0x005447EF
        SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 005447D4 mov dl, byte ptr [0x00922ED0]
        W8(c.esp + 0x30u, uint8_t((c.edx & 0xFF)));  // 005447DA mov byte ptr [esp+0x30], dl
        c.eax = R32(c.esp + 0x30u);  // 005447DE mov eax, [esp+0x30]
        Push(c, c.eax);  // 005447E2 push eax
        Push(c, 0x3A6C2307u);  // 005447E3 push 0x3A6C2307
        c.ecx = c.edi;  // 005447E8 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x005447EF);  // 005447EA call 0x0011EA10
    }
    if (uint32_t(R8(c.eax)) != 0x0u) {  // 005447F2 jz 0x005447FB
        Push(c, 0x3E4CCCCDu);  // 005447F4 push 0x3E4CCCCD
        goto loc_005447A3;  // 005447F9 jmp 0x005447A3
    }
    Push(c, 0x82DDA8u);  // 005447FB push 0x82DDA8
    c.ecx = c.esp + 0x34u;  // 00544800 lea ecx, [esp+0x34]
    CallAt(c, 0x0011EB50, 0x00544809);  // 00544804 call 0x0011EB50
    Push(c, c.ebp);  // 00544809 push ebp
    c.ecx = c.esp + 0x10u;  // 0054480A lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0054480E push ecx
    c.edx = c.esp + 0x1Cu;  // 0054480F lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00544813 push edx
    W8(c.esp + 0x2Cu, uint8_t(0x3u));  // 00544814 mov byte ptr [esp+0x2C], 0x03
    CallAt(c, 0x0011B1C0, 0x0054481E);  // 00544819 call 0x0011B1C0
    Push(c, 0x0u);  // 0054481E push 0x00
    Push(c, 0x0u);  // 00544820 push 0x00
    c.ecx = c.esp + 0x44u;  // 00544822 lea ecx, [esp+0x44]
    Push(c, c.ecx);  // 00544826 push ecx
    Push(c, c.eax);  // 00544827 push eax
    W8(c.esp + 0x3Cu, uint8_t(0x4u));  // 00544828 mov byte ptr [esp+0x3C], 0x04
    CallAt(c, R32(0x9221D0u), 0x00544833);  // 0054482D call [0x009221D0]
    c.esp = c.esp + 0x1Cu;  // 00544833 add esp, 0x1C
    c.ecx = c.esp + 0x14u;  // 00544836 lea ecx, [esp+0x14]
    W32(c.esp + 0x10u, c.eax);  // 0054483A mov [esp+0x10], eax
    W8(c.esp + 0x20u, uint8_t(0x3u));  // 0054483E mov byte ptr [esp+0x20], 0x03
    CallAt(c, 0x0011D640, 0x00544848);  // 00544843 call 0x0011D640
    c.ecx = c.esp + 0x30u;  // 00544848 lea ecx, [esp+0x30]
    W8(c.esp + 0x20u, uint8_t(0x0u));  // 0054484C mov byte ptr [esp+0x20], 0x00
    CallAt(c, 0x0011D640, 0x00544856);  // 00544851 call 0x0011D640
    c.edx = c.esp + 0x10u;  // 00544856 lea edx, [esp+0x10]
    Push(c, c.edx);  // 0054485A push edx
    Push(c, c.esi);  // 0054485B push esi
    CallAt(c, R32(0x92287Cu), 0x00544862);  // 0054485C call [0x0092287C]
    Push(c, c.esi);  // 00544862 push esi
    CallAt(c, R32(0x922880u), 0x00544869);  // 00544863 call [0x00922880]
    c.esp = c.esp + 0xCu;  // 00544869 add esp, 0x0C
    if (c.ebp == 0) {  // 0054486E jnz 0x00544888
        Push(c, c.ecx);  // 00544870 push ecx
        c.eax = c.esp;  // 00544871 mov eax, esp
        W32(c.esp + 0x34u, c.esp);  // 00544873 mov [esp+0x34], esp
        W32(c.eax, 0x19u);  // 00544877 mov dword ptr [eax], 0x19
        Push(c, c.ecx);  // 0054487D push ecx
        c.eax = c.esp;  // 0054487E mov eax, esp
        W32(c.eax, 0xCu);  // 00544880 mov dword ptr [eax], 0x0C
        goto loc_005448C0;  // 00544886 jmp 0x005448C0
    }
    if (c.ebp == 0x1u) {  // 0054488B jnz 0x005448A5
        Push(c, c.ecx);  // 0054488D push ecx
        c.eax = c.esp;  // 0054488E mov eax, esp
        W32(c.esp + 0x34u, c.esp);  // 00544890 mov [esp+0x34], esp
        W32(c.eax, 0x19u);  // 00544894 mov dword ptr [eax], 0x19
        Push(c, c.ecx);  // 0054489A push ecx
        c.eax = c.esp;  // 0054489B mov eax, esp
        W32(c.eax, 0x8u);  // 0054489D mov dword ptr [eax], 0x08
        goto loc_005448C0;  // 005448A3 jmp 0x005448C0
    }
    if (c.ebp != 0x2u) goto loc_005448D5;  // 005448A8 jnz 0x005448D5
    Push(c, c.ecx);  // 005448AA push ecx
    c.eax = c.esp;  // 005448AB mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 005448AD mov [esp+0x34], esp
    W32(c.eax, 0x19u);  // 005448B1 mov dword ptr [eax], 0x19
    Push(c, c.ecx);  // 005448B7 push ecx
    c.eax = c.esp;  // 005448B8 mov eax, esp
    W32(c.eax, 0x4u);  // 005448BA mov dword ptr [eax], 0x04
loc_005448C0:
    W32(c.esp + 0x38u, c.esp);  // 005448C0 mov [esp+0x38], esp
    Push(c, c.ecx);  // 005448C4 push ecx
    c.eax = c.esp;  // 005448C5 mov eax, esp
    W32(c.eax, c.esi);  // 005448C7 mov [eax], esi
    W32(c.esp + 0x3Cu, c.esp);  // 005448C9 mov [esp+0x3C], esp
    CallAt(c, 0x005394F0, 0x005448D2);  // 005448CD call 0x005394F0
    c.esp = c.esp + 0xCu;  // 005448D2 add esp, 0x0C
loc_005448D5:
    Push(c, c.esi);  // 005448D5 push esi
    CallAt(c, 0x0011DB20, 0x005448DB);  // 005448D6 call 0x0011DB20
    c.edi = c.eax;  // 005448DB mov edi, eax
    c.esp = c.esp + 0x4u;  // 005448DD add esp, 0x04
    if (c.edi == 0) {  // 005448E2 jnz 0x005448E9
        c.edi = 0x922E94u;  // 005448E4 mov edi, 0x922E94
    }
    Push(c, 0x3A6C2307u);  // 005448E9 push 0x3A6C2307
    c.ecx = c.edi;  // 005448EE mov ecx, edi
    CallAt(c, 0x0011DB70, 0x005448F5);  // 005448F0 call 0x0011DB70
    if (c.eax == 0) {  // 005448F7 jnz 0x00544913
        SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 005448F9 mov al, byte ptr [0x00922ED0]
        W8(c.esp + 0x30u, uint8_t((c.eax & 0xFF)));  // 005448FE mov byte ptr [esp+0x30], al
        c.ecx = R32(c.esp + 0x30u);  // 00544902 mov ecx, [esp+0x30]
        Push(c, c.ecx);  // 00544906 push ecx
        Push(c, 0x3A6C2307u);  // 00544907 push 0x3A6C2307
        c.ecx = c.edi;  // 0054490C mov ecx, edi
        CallAt(c, 0x0011EA10, 0x00544913);  // 0054490E call 0x0011EA10
    }
    W8(c.eax, uint8_t(0x1u));  // 00544913 mov byte ptr [eax], 0x01
    c.eax = 0x485DE552u;  // 00544916 mov eax, 0x485DE552
    Push(c, c.eax);  // 0054491B push eax
    Push(c, c.ecx);  // 0054491C push ecx
    c.eax = c.esp;  // 0054491D mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 0054491F mov [esp+0x38], esp
    W32(c.eax, c.esi);  // 00544923 mov [eax], esi
    CallAt(c, 0x0011E570, 0x0054492A);  // 00544925 call 0x0011E570
    Push(c, c.esi);  // 0054492A push esi
    CallAt(c, 0x0011DB20, 0x00544930);  // 0054492B call 0x0011DB20
    c.esi = c.eax;  // 00544930 mov esi, eax
    c.esp = c.esp + 0xCu;  // 00544932 add esp, 0x0C
    if (c.esi == 0) {  // 00544937 jnz 0x0054493E
        c.esi = 0x922E94u;  // 00544939 mov esi, 0x922E94
    }
    Push(c, 0x3A6C2307u);  // 0054493E push 0x3A6C2307
    c.ecx = c.esi;  // 00544943 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0054494A);  // 00544945 call 0x0011DB70
    if (c.eax == 0) {  // 0054494C jnz 0x00544969
        SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 0054494E mov dl, byte ptr [0x00922ED0]
        W8(c.esp + 0x30u, uint8_t((c.edx & 0xFF)));  // 00544954 mov byte ptr [esp+0x30], dl
        c.eax = R32(c.esp + 0x30u);  // 00544958 mov eax, [esp+0x30]
        Push(c, c.eax);  // 0054495C push eax
        Push(c, 0x3A6C2307u);  // 0054495D push 0x3A6C2307
        c.ecx = c.esi;  // 00544962 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00544969);  // 00544964 call 0x0011EA10
    }
    W8(c.eax, uint8_t(0x0u));  // 00544969 mov byte ptr [eax], 0x00
    c.eax = R32(c.esp + 0x2Cu);  // 0054496C mov eax, [esp+0x2C]
    if (c.eax != 0) goto loc_005449A7;  // 00544972 jnz 0x005449A7
    if (c.ebp != 0x2u) goto loc_005449A7;  // 00544977 jnz 0x005449A7
    Push(c, 0x40800000u);  // 00544979 push 0x40800000
    CallAt(c, 0x0011E4F0, 0x00544983);  // 0054497E call 0x0011E4F0
    c.eax = R32(0x921E04u);  // 00544983 mov eax, [0x00921E04]
    c.esp = c.esp + 0x4u;  // 00544988 add esp, 0x04
    if (c.eax != 0) {  // 0054498D jz 0x00544994
        c.eax = c.eax + 0x4u;  // 0054498F add eax, 0x04
        goto loc_00544996;  // 00544992 jmp 0x00544996
    }
    c.eax = 0u;  // 00544994 xor eax, eax
loc_00544996:
    c.eax = R32(c.eax);  // 00544996 mov eax, [eax]
    Push(c, 0xBB9D630Fu);  // 00544998 push 0xBB9D630F
    Push(c, c.eax);  // 0054499D push eax
    CallAt(c, R32(0x9221A4u), 0x005449A4);  // 0054499E call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 005449A4 add esp, 0x08
loc_005449A7:
    c.ecx = c.esp + 0xCu;  // 005449A7 lea ecx, [esp+0x0C]
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 005449AB mov dword ptr [esp+0x20], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x005449B8);  // 005449B3 call 0x0011D640
    c.ecx = R32(c.esp + 0x18u);  // 005449B8 mov ecx, [esp+0x18]
    c.edi = Pop(c);  // 005449BC pop edi
    c.esi = Pop(c);  // 005449BD pop esi
    W32(c.fs_base, c.ecx);  // 005449BE mov fs:[0x00000000], ecx
    c.ebp = Pop(c);  // 005449C5 pop ebp
    c.esp = c.esp + 0x18u;  // 005449C6 add esp, 0x18
    return Ret(c);  // 005449C9 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00535340) { decomp::BroLvl_kasserine_NebelwerferBomb(ctx); }
DECOMP_FUNC(00538330) { decomp::BroLvl_kasserine_HanomagDeath(ctx); }
DECOMP_FUNC(0053A8F0) { decomp::BroLvl_kasserine_PreClimbinNodes(ctx); }
DECOMP_FUNC(0053AC00) { decomp::BroLvl_kasserine_Event7Halftrack(ctx); }
DECOMP_FUNC(0053EC40) { decomp::BroLvl_kassrine_DynArray_Resize_IsAlive(ctx); }
DECOMP_FUNC(005425C0) { decomp::BroLvl_kasserine_Event5Nebelwerfers(ctx); }
DECOMP_FUNC(00542850) { decomp::BroLvl_kasserine_Ev05FirstLedgeRoofy(ctx); }
DECOMP_FUNC(00543B70) { decomp::BroLvl_kasserine_Event6TankTargetByExit(ctx); }
DECOMP_FUNC(005446E0) { decomp::BroLvl_kasserine_Ev06PanzerPath(ctx); }
