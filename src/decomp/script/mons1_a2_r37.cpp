// script / MONS1 mission section, agent 2 round 37: mons1 level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
// and have no twin decompiled before (one per shape; the identical copies are generated from these in the same round),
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

// Bro_mons1_rail__event3_endRail_fx (006D3F00): calls Scr_HashName ("mons1_rail::event3_endRail_fx"), the script interface's GScr_GetEntVar, the script interface's ScrEnt_GetOrigin ("script_origin"), the script interface's GScr_Spawn, the script interface's GScr_LinkTo, the script interface's GScr_PlayLoopSound ("Mons_Railend"), Scr_WaitTill, Scr_Wait, the script interface's GScr_StopSound, Scr_Wait, the script interface's GScr_Delete; in an SEH frame, its script strings released
void Bro_mons1_rail__event3_endRail_fx(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006D3F00 push 0xFFFFFFFF
    Push(c, 0x35F910u);  // 006D3F02 push 0x35F910
    c.eax = R32(c.fs_base);  // 006D3F07 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006D3F0D push eax
    W32(c.fs_base, c.esp);  // 006D3F0E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x20u;  // 006D3F15 sub esp, 0x20
    Push(c, c.esi);  // 006D3F18 push esi
    Push(c, c.edi);  // 006D3F19 push edi
    c.eax = c.esp + 0x8u;  // 006D3F1A lea eax, [esp+0x08]
    Push(c, 0x819BE8u);  // 006D3F1E push 0x819BE8
    Push(c, c.eax);  // 006D3F23 push eax
    CallAt(c, 0x0011D890, 0x006D3F29);  // 006D3F24 call 0x0011D890
    c.eax = R32(c.eax);  // 006D3F29 mov eax, [eax]
    c.ecx = R32(c.esp + 0x40u);  // 006D3F2B mov ecx, [esp+0x40]
    Push(c, c.eax);  // 006D3F2F push eax
    Push(c, 0xE2A210CFu);  // 006D3F30 push 0xE2A210CF
    Push(c, c.ecx);  // 006D3F35 push ecx
    CallAt(c, R32(0x9221C0u), 0x006D3F3C);  // 006D3F36 call [0x009221C0]
    c.esp = c.esp + 0x14u;  // 006D3F3C add esp, 0x14
    Push(c, 0x83AB88u);  // 006D3F3F push 0x83AB88
    c.ecx = c.esp + 0xCu;  // 006D3F44 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x006D3F4D);  // 006D3F48 call 0x0011EB50
    c.edx = R32(0x921FFCu);  // 006D3F4D mov edx, [0x00921FFC]
    Push(c, c.edx);  // 006D3F53 push edx
    c.eax = c.esp + 0x20u;  // 006D3F54 lea eax, [esp+0x20]
    Push(c, c.eax);  // 006D3F58 push eax
    W32(c.esp + 0x38u, 0x0u);  // 006D3F59 mov dword ptr [esp+0x38], 0x00
    CallAt(c, R32(0x922B20u), 0x006D3F67);  // 006D3F61 call [0x00922B20]
    c.ecx = R32(c.eax);  // 006D3F67 mov ecx, [eax]
    W32(c.esp + 0x18u, c.ecx);  // 006D3F69 mov [esp+0x18], ecx
    c.edx = R32(c.eax + 0x4u);  // 006D3F6D mov edx, [eax+0x04]
    W32(c.esp + 0x1Cu, c.edx);  // 006D3F70 mov [esp+0x1C], edx
    c.eax = R32(c.eax + 0x8u);  // 006D3F74 mov eax, [eax+0x08]
    Push(c, 0x0u);  // 006D3F77 push 0x00
    c.ecx = c.esp + 0x1Cu;  // 006D3F79 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 006D3F7D push ecx
    c.edx = c.esp + 0x18u;  // 006D3F7E lea edx, [esp+0x18]
    Push(c, c.edx);  // 006D3F82 push edx
    W32(c.esp + 0x2Cu, c.eax);  // 006D3F83 mov [esp+0x2C], eax
    CallAt(c, R32(0x9222F0u), 0x006D3F8D);  // 006D3F87 call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 006D3F8D add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 006D3F90 lea ecx, [esp+0x08]
    c.esi = c.eax;  // 006D3F94 mov esi, eax
    W32(c.esp + 0x30u, 0xFFFFFFFFu);  // 006D3F96 mov dword ptr [esp+0x30], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006D3FA3);  // 006D3F9E call 0x0011D640
    c.eax = R32(0x921FFCu);  // 006D3FA3 mov eax, [0x00921FFC]
    Push(c, c.eax);  // 006D3FA8 push eax
    Push(c, c.esi);  // 006D3FA9 push esi
    CallAt(c, R32(0x9224FCu), 0x006D3FB0);  // 006D3FAA call [0x009224FC]
    c.esp = c.esp + 0x8u;  // 006D3FB0 add esp, 0x08
    Push(c, 0x819BD8u);  // 006D3FB3 push 0x819BD8
    c.ecx = c.esp + 0x10u;  // 006D3FB8 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x006D3FC1);  // 006D3FBC call 0x0011EB50
    Push(c, 0x0u);  // 006D3FC1 push 0x00
    Push(c, 0x0u);  // 006D3FC3 push 0x00
    Push(c, 0x25635B90u);  // 006D3FC5 push 0x25635B90
    c.ecx = c.esp + 0x18u;  // 006D3FCA lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 006D3FCE push ecx
    Push(c, c.esi);  // 006D3FCF push esi
    W32(c.esp + 0x44u, 0x1u);  // 006D3FD0 mov dword ptr [esp+0x44], 0x01
    CallAt(c, R32(0x9221E4u), 0x006D3FDE);  // 006D3FD8 call [0x009221E4]
    c.esp = c.esp + 0x14u;  // 006D3FDE add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 006D3FE1 lea ecx, [esp+0x0C]
    c.edi = c.eax;  // 006D3FE5 mov edi, eax
    W32(c.esp + 0x30u, 0xFFFFFFFFu);  // 006D3FE7 mov dword ptr [esp+0x30], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006D3FF4);  // 006D3FEF call 0x0011D640
    c.eax = 0x25635B90u;  // 006D3FF4 mov eax, 0x25635B90
    Push(c, c.eax);  // 006D3FF9 push eax
    Push(c, c.ecx);  // 006D3FFA push ecx
    c.eax = c.esp;  // 006D3FFB mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 006D3FFD mov [esp+0x10], esp
    W32(c.eax, c.esi);  // 006D4001 mov [eax], esi
    CallAt(c, 0x0011E570, 0x006D4008);  // 006D4003 call 0x0011E570
    Push(c, 0x40000000u);  // 006D4008 push 0x40000000
    CallAt(c, 0x0011E4F0, 0x006D4012);  // 006D400D call 0x0011E4F0
    Push(c, c.edi);  // 006D4012 push edi
    CallAt(c, R32(0x9221ECu), 0x006D4019);  // 006D4013 call [0x009221EC]
    Push(c, 0x41700000u);  // 006D4019 push 0x41700000
    CallAt(c, 0x0011E4F0, 0x006D4023);  // 006D401E call 0x0011E4F0
    Push(c, c.esi);  // 006D4023 push esi
    CallAt(c, R32(0x922540u), 0x006D402A);  // 006D4024 call [0x00922540]
    c.ecx = R32(c.esp + 0x40u);  // 006D402A mov ecx, [esp+0x40]
    c.esp = c.esp + 0x18u;  // 006D402E add esp, 0x18
    W32(c.fs_base, c.ecx);  // 006D4031 mov fs:[0x00000000], ecx
    c.edi = Pop(c);  // 006D4038 pop edi
    c.esi = Pop(c);  // 006D4039 pop esi
    c.esp = c.esp + 0x2Cu;  // 006D403A add esp, 0x2C
    return Ret(c);  // 006D403D ret
}

// BroLvl_mons1_SpawnMillTank (006DD5C0): calls the script interface's GameApi_SetFloat34AndBump, Scr_WaitOnObject, the script interface's GScr_GetVehicleNode ("targetname", "ss_585"), the script interface's ScrVehNode_GetAngles ("PanzerIV", "mill_tank1", "v_panzerIV"), the script interface's ScrVehNode_GetOrigin, the script interface's GScr_SpawnVehicle; sets to 1 the byte +0x60 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_mons1_SpawnMillTank(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006DD5C0 push 0xFFFFFFFF
    Push(c, 0x360137u);  // 006DD5C2 push 0x360137
    c.eax = R32(c.fs_base);  // 006DD5C7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006DD5CD push eax
    W32(c.fs_base, c.esp);  // 006DD5CE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x44u;  // 006DD5D5 sub esp, 0x44
    c.eax = R32(0x921FDCu);  // 006DD5D8 mov eax, [0x00921FDC]
    Push(c, c.esi);  // 006DD5DD push esi
    c.esi = R32(c.eax + 0xA10u);  // 006DD5DE mov esi, [eax+0xA10]
    Push(c, 0x0u);  // 006DD5E4 push 0x00
    Push(c, c.esi);  // 006DD5E6 push esi
    CallAt(c, R32(0x9224A4u), 0x006DD5ED);  // 006DD5E7 call [0x009224A4]
    Push(c, c.esi);  // 006DD5ED push esi
    CallAt(c, 0x0011E780, 0x006DD5F3);  // 006DD5EE call 0x0011E780
    c.esp = c.esp + 0xCu;  // 006DD5F3 add esp, 0x0C
    Push(c, 0x82DDA8u);  // 006DD5F6 push 0x82DDA8
    c.ecx = c.esp + 0xCu;  // 006DD5FB lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x006DD604);  // 006DD5FF call 0x0011EB50
    Push(c, 0x81A750u);  // 006DD604 push 0x81A750
    c.ecx = c.esp + 0x8u;  // 006DD609 lea ecx, [esp+0x08]
    W32(c.esp + 0x54u, 0x0u);  // 006DD60D mov dword ptr [esp+0x54], 0x00
    CallAt(c, 0x0011EB50, 0x006DD61A);  // 006DD615 call 0x0011EB50
    Push(c, 0x0u);  // 006DD61A push 0x00
    Push(c, 0x0u);  // 006DD61C push 0x00
    c.ecx = c.esp + 0x10u;  // 006DD61E lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 006DD622 push ecx
    c.edx = c.esp + 0x10u;  // 006DD623 lea edx, [esp+0x10]
    Push(c, c.edx);  // 006DD627 push edx
    W8(c.esp + 0x60u, uint8_t(0x1u));  // 006DD628 mov byte ptr [esp+0x60], 0x01
    CallAt(c, R32(0x9221D0u), 0x006DD633);  // 006DD62D call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 006DD633 add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 006DD636 lea ecx, [esp+0x04]
    c.esi = c.eax;  // 006DD63A mov esi, eax
    W8(c.esp + 0x50u, uint8_t(0x0u));  // 006DD63C mov byte ptr [esp+0x50], 0x00
    CallAt(c, 0x0011D640, 0x006DD646);  // 006DD641 call 0x0011D640
    c.ecx = c.esp + 0x8u;  // 006DD646 lea ecx, [esp+0x08]
    W32(c.esp + 0x50u, 0xFFFFFFFFu);  // 006DD64A mov dword ptr [esp+0x50], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006DD657);  // 006DD652 call 0x0011D640
    Push(c, 0x7F6638u);  // 006DD657 push 0x7F6638
    c.ecx = c.esp + 0x18u;  // 006DD65C lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006DD665);  // 006DD660 call 0x0011EB50
    Push(c, 0x81A744u);  // 006DD665 push 0x81A744
    c.ecx = c.esp + 0x14u;  // 006DD66A lea ecx, [esp+0x14]
    W32(c.esp + 0x54u, 0x2u);  // 006DD66E mov dword ptr [esp+0x54], 0x02
    CallAt(c, 0x0011EB50, 0x006DD67B);  // 006DD676 call 0x0011EB50
    Push(c, 0x81A738u);  // 006DD67B push 0x81A738
    c.ecx = c.esp + 0x10u;  // 006DD680 lea ecx, [esp+0x10]
    W8(c.esp + 0x54u, uint8_t(0x3u));  // 006DD684 mov byte ptr [esp+0x54], 0x03
    CallAt(c, 0x0011EB50, 0x006DD68E);  // 006DD689 call 0x0011EB50
    c.eax = c.esp + 0x30u;  // 006DD68E lea eax, [esp+0x30]
    Push(c, c.esi);  // 006DD692 push esi
    Push(c, c.eax);  // 006DD693 push eax
    W8(c.esp + 0x58u, uint8_t(0x4u));  // 006DD694 mov byte ptr [esp+0x58], 0x04
    CallAt(c, R32(0x922AF8u), 0x006DD69F);  // 006DD699 call [0x00922AF8]
    c.ecx = R32(c.eax);  // 006DD69F mov ecx, [eax]
    W32(c.esp + 0x20u, c.ecx);  // 006DD6A1 mov [esp+0x20], ecx
    c.edx = R32(c.eax + 0x4u);  // 006DD6A5 mov edx, [eax+0x04]
    W32(c.esp + 0x24u, c.edx);  // 006DD6A8 mov [esp+0x24], edx
    c.eax = R32(c.eax + 0x8u);  // 006DD6AC mov eax, [eax+0x08]
    c.ecx = c.esp + 0x44u;  // 006DD6AF lea ecx, [esp+0x44]
    Push(c, c.esi);  // 006DD6B3 push esi
    Push(c, c.ecx);  // 006DD6B4 push ecx
    W32(c.esp + 0x30u, c.eax);  // 006DD6B5 mov [esp+0x30], eax
    CallAt(c, R32(0x922AF0u), 0x006DD6BF);  // 006DD6B9 call [0x00922AF0]
    c.edx = R32(c.eax);  // 006DD6BF mov edx, [eax]
    W32(c.esp + 0x34u, c.edx);  // 006DD6C1 mov [esp+0x34], edx
    c.ecx = R32(c.eax + 0x4u);  // 006DD6C5 mov ecx, [eax+0x04]
    W32(c.esp + 0x38u, c.ecx);  // 006DD6C8 mov [esp+0x38], ecx
    c.edx = R32(c.eax + 0x8u);  // 006DD6CC mov edx, [eax+0x08]
    c.eax = R32(0x921FDCu);  // 006DD6CF mov eax, [0x00921FDC]
    W32(c.esp + 0x3Cu, c.edx);  // 006DD6D4 mov [esp+0x3C], edx
    c.eax = R32(c.eax + 0xA10u);  // 006DD6D8 mov eax, [eax+0xA10]
    Push(c, c.eax);  // 006DD6DE push eax
    c.ecx = c.esp + 0x2Cu;  // 006DD6DF lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 006DD6E3 push ecx
    c.edx = c.esp + 0x3Cu;  // 006DD6E4 lea edx, [esp+0x3C]
    Push(c, c.edx);  // 006DD6E8 push edx
    c.eax = c.esp + 0x30u;  // 006DD6E9 lea eax, [esp+0x30]
    Push(c, c.eax);  // 006DD6ED push eax
    c.ecx = c.esp + 0x30u;  // 006DD6EE lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 006DD6F2 push ecx
    c.edx = c.esp + 0x30u;  // 006DD6F3 lea edx, [esp+0x30]
    Push(c, c.edx);  // 006DD6F7 push edx
    CallAt(c, R32(0x9222FCu), 0x006DD6FE);  // 006DD6F8 call [0x009222FC]
    c.esp = c.esp + 0x28u;  // 006DD6FE add esp, 0x28
    c.ecx = c.esp + 0xCu;  // 006DD701 lea ecx, [esp+0x0C]
    W8(c.esp + 0x50u, uint8_t(0x3u));  // 006DD705 mov byte ptr [esp+0x50], 0x03
    CallAt(c, 0x0011D640, 0x006DD70F);  // 006DD70A call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 006DD70F lea ecx, [esp+0x10]
    W8(c.esp + 0x50u, uint8_t(0x2u));  // 006DD713 mov byte ptr [esp+0x50], 0x02
    CallAt(c, 0x0011D640, 0x006DD71D);  // 006DD718 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 006DD71D lea ecx, [esp+0x14]
    W32(c.esp + 0x50u, 0xFFFFFFFFu);  // 006DD721 mov dword ptr [esp+0x50], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006DD72E);  // 006DD729 call 0x0011D640
    c.ecx = R32(c.esp + 0x48u);  // 006DD72E mov ecx, [esp+0x48]
    c.esi = Pop(c);  // 006DD732 pop esi
    W32(c.fs_base, c.ecx);  // 006DD733 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x50u;  // 006DD73A add esp, 0x50
    return Ret(c);  // 006DD73D ret
}

// BroLvl_mons1_Sdkfz222Fire (006DE470): calls the script interface's GScr_GetTagOrigin ("script_origin"), the script interface's GScr_Spawn, the script interface's GScr_PlaySound, the script interface's GScr_PlaySound ("SDKFZ222_fire", "muzzleflash_20mm"), Scr_Wait, the script interface's GScr_Delete; sets to 1 the bytes +0x2C, +0x2C of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_mons1_Sdkfz222Fire(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006DE470 push 0xFFFFFFFF
    Push(c, 0x360233u);  // 006DE472 push 0x360233
    c.eax = R32(c.fs_base);  // 006DE477 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006DE47D push eax
    W32(c.fs_base, c.esp);  // 006DE47E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x1Cu;  // 006DE485 sub esp, 0x1C
    Push(c, c.esi);  // 006DE488 push esi
    Push(c, c.edi);  // 006DE489 push edi
    Push(c, 0x83AB88u);  // 006DE48A push 0x83AB88
    c.ecx = c.esp + 0xCu;  // 006DE48F lea ecx, [esp+0x0C]
    W32(c.esp + 0x30u, 0x1u);  // 006DE493 mov dword ptr [esp+0x30], 0x01
    CallAt(c, 0x0011EB50, 0x006DE4A0);  // 006DE49B call 0x0011EB50
    LoadSS(c, 0, R32(0x922EB8u));  // 006DE4A0 movss xmm0, dword ptr [0x00922EB8]
    c.edi = R32(c.esp + 0x3Cu);  // 006DE4A8 mov edi, [esp+0x3C]
    c.eax = c.esp + 0x40u;  // 006DE4AC lea eax, [esp+0x40]
    Push(c, c.eax);  // 006DE4B0 push eax
    c.ecx = c.esp + 0x10u;  // 006DE4B1 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 006DE4B5 push ecx
    Push(c, c.edi);  // 006DE4B6 push edi
    W8(c.esp + 0x38u, uint8_t(0x2u));  // 006DE4B7 mov byte ptr [esp+0x38], 0x02
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 006DE4BC movss [esp+0x18], xmm0
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 006DE4C2 movss [esp+0x1C], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 006DE4C8 movss [esp+0x20], xmm0
    CallAt(c, R32(0x92261Cu), 0x006DE4D4);  // 006DE4CE call [0x0092261C]
    c.edx = R32(c.esp + 0x18u);  // 006DE4D4 mov edx, [esp+0x18]
    c.eax = R32(c.esp + 0x1Cu);  // 006DE4D8 mov eax, [esp+0x1C]
    c.ecx = R32(c.esp + 0x20u);  // 006DE4DC mov ecx, [esp+0x20]
    W32(c.esp + 0x24u, c.edx);  // 006DE4E0 mov [esp+0x24], edx
    Push(c, 0x0u);  // 006DE4E4 push 0x00
    c.edx = c.esp + 0x28u;  // 006DE4E6 lea edx, [esp+0x28]
    W32(c.esp + 0x2Cu, c.eax);  // 006DE4EA mov [esp+0x2C], eax
    Push(c, c.edx);  // 006DE4EE push edx
    c.eax = c.esp + 0x1Cu;  // 006DE4EF lea eax, [esp+0x1C]
    Push(c, c.eax);  // 006DE4F3 push eax
    W32(c.esp + 0x38u, c.ecx);  // 006DE4F4 mov [esp+0x38], ecx
    CallAt(c, R32(0x9222F0u), 0x006DE4FE);  // 006DE4F8 call [0x009222F0]
    c.esp = c.esp + 0x18u;  // 006DE4FE add esp, 0x18
    c.ecx = c.esp + 0x8u;  // 006DE501 lea ecx, [esp+0x08]
    c.esi = c.eax;  // 006DE505 mov esi, eax
    W8(c.esp + 0x2Cu, uint8_t(0x1u));  // 006DE507 mov byte ptr [esp+0x2C], 0x01
    CallAt(c, 0x0011D640, 0x006DE511);  // 006DE50C call 0x0011D640
    Push(c, 0x0u);  // 006DE511 push 0x00
    Push(c, 0x0u);  // 006DE513 push 0x00
    Push(c, 0x9A73C1C0u);  // 006DE515 push 0x9A73C1C0
    c.ecx = c.esp + 0x44u;  // 006DE51A lea ecx, [esp+0x44]
    Push(c, c.ecx);  // 006DE51E push ecx
    Push(c, c.esi);  // 006DE51F push esi
    CallAt(c, R32(0x9221DCu), 0x006DE526);  // 006DE520 call [0x009221DC]
    c.edx = c.esp + 0x4Cu;  // 006DE526 lea edx, [esp+0x4C]
    Push(c, 0x81A8D0u);  // 006DE52A push 0x81A8D0
    Push(c, c.edx);  // 006DE52F push edx
    CallAt(c, 0x0011D7C0, 0x006DE535);  // 006DE530 call 0x0011D7C0
    c.esp = c.esp + 0x1Cu;  // 006DE535 add esp, 0x1C
    if ((c.eax & 0xFF) != 0) {  // 006DE53A jz 0x006DE572
        Push(c, 0x81A8BCu);  // 006DE53C push 0x81A8BC
        c.ecx = c.esp + 0xCu;  // 006DE541 lea ecx, [esp+0x0C]
        CallAt(c, 0x0011EB50, 0x006DE54A);  // 006DE545 call 0x0011EB50
        Push(c, 0x0u);  // 006DE54A push 0x00
        Push(c, 0x0u);  // 006DE54C push 0x00
        Push(c, 0x0u);  // 006DE54E push 0x00
        c.eax = c.esp + 0x14u;  // 006DE550 lea eax, [esp+0x14]
        Push(c, c.eax);  // 006DE554 push eax
        Push(c, c.edi);  // 006DE555 push edi
        W8(c.esp + 0x40u, uint8_t(0x3u));  // 006DE556 mov byte ptr [esp+0x40], 0x03
        CallAt(c, R32(0x9221DCu), 0x006DE561);  // 006DE55B call [0x009221DC]
        c.esp = c.esp + 0x14u;  // 006DE561 add esp, 0x14
        c.ecx = c.esp + 0x8u;  // 006DE564 lea ecx, [esp+0x08]
        W8(c.esp + 0x2Cu, uint8_t(0x1u));  // 006DE568 mov byte ptr [esp+0x2C], 0x01
        CallAt(c, 0x0011D640, 0x006DE572);  // 006DE56D call 0x0011D640
    }
    Push(c, 0x40000000u);  // 006DE572 push 0x40000000
    CallAt(c, 0x0011E4F0, 0x006DE57C);  // 006DE577 call 0x0011E4F0
    Push(c, c.esi);  // 006DE57C push esi
    CallAt(c, R32(0x922540u), 0x006DE583);  // 006DE57D call [0x00922540]
    c.esp = c.esp + 0x8u;  // 006DE583 add esp, 0x08
    c.ecx = c.esp + 0x38u;  // 006DE586 lea ecx, [esp+0x38]
    W8(c.esp + 0x2Cu, uint8_t(0x0u));  // 006DE58A mov byte ptr [esp+0x2C], 0x00
    CallAt(c, 0x0011D640, 0x006DE594);  // 006DE58F call 0x0011D640
    c.ecx = c.esp + 0x40u;  // 006DE594 lea ecx, [esp+0x40]
    W32(c.esp + 0x2Cu, 0xFFFFFFFFu);  // 006DE598 mov dword ptr [esp+0x2C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006DE5A5);  // 006DE5A0 call 0x0011D640
    c.ecx = R32(c.esp + 0x24u);  // 006DE5A5 mov ecx, [esp+0x24]
    c.edi = Pop(c);  // 006DE5A9 pop edi
    c.esi = Pop(c);  // 006DE5AA pop esi
    W32(c.fs_base, c.ecx);  // 006DE5AB mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x28u;  // 006DE5B2 add esp, 0x28
    return Ret(c);  // 006DE5B5 ret
}

// BroLvl_mons1_MusicPlay_ScrIface_Alloc_BG_MX_MON_Hawkins (006E65D0): calls the script interface's GScr_MusicPlay ("BG_MX_MON_Hawkins"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Wait, the script interface's GScr_MusicStop, Scr_Wait, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread; in an SEH frame, its script strings released
void BroLvl_mons1_MusicPlay_ScrIface_Alloc_BG_MX_MON_Hawkins(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006E65D0 push 0xFFFFFFFF
    Push(c, 0x3609D0u);  // 006E65D2 push 0x3609D0
    c.eax = R32(c.fs_base);  // 006E65D7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006E65DD push eax
    W32(c.fs_base, c.esp);  // 006E65DE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 006E65E5 push ecx
    Push(c, c.esi);  // 006E65E6 push esi
    Push(c, 0x81ACF0u);  // 006E65E7 push 0x81ACF0
    c.ecx = c.esp + 0x8u;  // 006E65EC lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x006E65F5);  // 006E65F0 call 0x0011EB50
    c.eax = c.esp + 0x4u;  // 006E65F5 lea eax, [esp+0x04]
    Push(c, c.eax);  // 006E65F9 push eax
    W32(c.esp + 0x14u, 0x0u);  // 006E65FA mov dword ptr [esp+0x14], 0x00
    CallAt(c, R32(0x922308u), 0x006E6608);  // 006E6602 call [0x00922308]
    c.esp = c.esp + 0x4u;  // 006E6608 add esp, 0x04
    c.ecx = c.esp + 0x4u;  // 006E660B lea ecx, [esp+0x04]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 006E660F mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006E661C);  // 006E6617 call 0x0011D640
    c.eax = R32(0x921FDCu);  // 006E661C mov eax, [0x00921FDC]
    if (c.eax != 0) {  // 006E6623 jz 0x006E662A
        c.eax = c.eax + 0x4u;  // 006E6625 add eax, 0x04
        goto loc_006E662C;  // 006E6628 jmp 0x006E662C
    }
    c.eax = 0u;  // 006E662A xor eax, eax
loc_006E662C:
    c.esi = R32(c.eax);  // 006E662C mov esi, [eax]
    Push(c, 0xCu);  // 006E662E push 0x0C
    CallAt(c, R32(0x922928u), 0x006E6636);  // 006E6630 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006E6636 add esp, 0x04
    if (c.eax != 0) {  // 006E663B jz 0x006E664F
        W32(c.eax, 0x7F5BA0u);  // 006E663D mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6DAB70u);  // 006E6643 mov dword ptr [eax+0x04], 0x6DAB70
        W32(c.eax + 0x8u, c.esi);  // 006E664A mov [eax+0x08], esi
        goto loc_006E6651;  // 006E664D jmp 0x006E6651
    }
    c.eax = 0u;  // 006E664F xor eax, eax
loc_006E6651:
    Push(c, 0x0u);  // 006E6651 push 0x00
    Push(c, c.eax);  // 006E6653 push eax
    Push(c, c.esi);  // 006E6654 push esi
    Push(c, 0x0u);  // 006E6655 push 0x00
    Push(c, 0x0u);  // 006E6657 push 0x00
    Push(c, 0x0u);  // 006E6659 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006E6661);  // 006E665B call [0x0092216C]
    c.ecx = R32(0x921FDCu);  // 006E6661 mov ecx, [0x00921FDC]
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x971u)));  // 006E6667 mov al, byte ptr [ecx+0x971]
    c.esp = c.esp + 0x18u;  // 006E666D add esp, 0x18
    if ((c.eax & 0xFF) != 0) goto loc_006E6691;  // 006E6672 jnz 0x006E6691
loc_006E6674:
    Push(c, 0x3DCCCCCDu);  // 006E6674 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x006E667E);  // 006E6679 call 0x0011E4F0
    c.edx = R32(0x921FDCu);  // 006E667E mov edx, [0x00921FDC]
    SetLow8(c.eax, uint32_t(R8(c.edx + 0x971u)));  // 006E6684 mov al, byte ptr [edx+0x971]
    c.esp = c.esp + 0x4u;  // 006E668A add esp, 0x04
    if ((c.eax & 0xFF) == 0) goto loc_006E6674;  // 006E668F jz 0x006E6674
loc_006E6691:
    Push(c, 0x0u);  // 006E6691 push 0x00
    CallAt(c, R32(0x92230Cu), 0x006E6699);  // 006E6693 call [0x0092230C]
    Push(c, 0x3DCCCCCDu);  // 006E6699 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x006E66A3);  // 006E669E call 0x0011E4F0
    c.eax = R32(0x921FDCu);  // 006E66A3 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x8u;  // 006E66A8 add esp, 0x08
    if (c.eax != 0) {  // 006E66AD jz 0x006E66B4
        c.eax = c.eax + 0x4u;  // 006E66AF add eax, 0x04
        goto loc_006E66B6;  // 006E66B2 jmp 0x006E66B6
    }
    c.eax = 0u;  // 006E66B4 xor eax, eax
loc_006E66B6:
    c.esi = R32(c.eax);  // 006E66B6 mov esi, [eax]
    Push(c, 0x10u);  // 006E66B8 push 0x10
    CallAt(c, R32(0x922928u), 0x006E66C0);  // 006E66BA call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006E66C0 add esp, 0x04
    if (c.eax != 0) {  // 006E66C5 jz 0x006E66DD
        W32(c.eax, 0x7F4ADCu);  // 006E66C7 mov dword ptr [eax], 0x7F4ADC
        W32(c.eax + 0x4u, 0x6DAC00u);  // 006E66CD mov dword ptr [eax+0x04], 0x6DAC00
        W32(c.eax + 0x8u, c.esi);  // 006E66D4 mov [eax+0x08], esi
        W8(c.eax + 0xCu, uint8_t(0x0u));  // 006E66D7 mov byte ptr [eax+0x0C], 0x00
        goto loc_006E66DF;  // 006E66DB jmp 0x006E66DF
    }
    c.eax = 0u;  // 006E66DD xor eax, eax
loc_006E66DF:
    Push(c, 0x0u);  // 006E66DF push 0x00
    Push(c, c.eax);  // 006E66E1 push eax
    Push(c, c.esi);  // 006E66E2 push esi
    Push(c, 0x0u);  // 006E66E3 push 0x00
    Push(c, 0x0u);  // 006E66E5 push 0x00
    Push(c, 0x0u);  // 006E66E7 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006E66EF);  // 006E66E9 call [0x0092216C]
    c.ecx = R32(c.esp + 0x20u);  // 006E66EF mov ecx, [esp+0x20]
    c.esp = c.esp + 0x18u;  // 006E66F3 add esp, 0x18
    W32(c.fs_base, c.ecx);  // 006E66F6 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 006E66FD pop esi
    c.esp = c.esp + 0x10u;  // 006E66FE add esp, 0x10
    return Ret(c);  // 006E6701 ret
}

// BroLvl_mons1_GetHealth_WaitTillOutputEnt_KASSPASS_52D8C0_event6_sdks_dead (006EA3F0): calls the script interface's ScrEnt_GetHealth, Scr_WaitTillOutputEnt_KASSPASS_52D8C0, the script interface's ScrEnt_GetHealth, Scr_Wait, Scr_HashName ("event6_sdks_dead"), the script interface's Scr_QueueNotify, the script interface's Scr_SetObjectiveState ("done"), the script interface's GScr_ObjectiveCurrent, the script interface's Objective_Delete (notify hashes 0xFFFFFFFF, 0x3E800000); sets to 1 the byte +0x970 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_mons1_GetHealth_WaitTillOutputEnt_KASSPASS_52D8C0_event6_sdks_dead(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006EA3F0 push 0xFFFFFFFF
    Push(c, 0x360DE9u);  // 006EA3F2 push 0x360DE9
    c.eax = R32(c.fs_base);  // 006EA3F7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006EA3FD push eax
    W32(c.fs_base, c.esp);  // 006EA3FE mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 006EA405 sub esp, 0x0C
    LoadSS(c, 0, R32(0x922EACu));  // 006EA408 movss xmm0, dword ptr [0x00922EAC]
    Push(c, c.esi);  // 006EA410 push esi
    c.esi = R32(c.esp + 0x20u);  // 006EA411 mov esi, [esp+0x20]
    Push(c, c.edi);  // 006EA415 push edi
    Push(c, c.esi);  // 006EA416 push esi
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 006EA417 movss [esp+0x10], xmm0
    CallAt(c, R32(0x922B90u), 0x006EA423);  // 006EA41D call [0x00922B90]
    c.ecx = 0u;  // 006EA423 xor ecx, ecx
    c.esp = c.esp + 0x4u;  // 006EA425 add esp, 0x04
    SetLow8(c.ecx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 006EA42A setnle cl
    c.eax = c.ecx;  // 006EA42D mov eax, ecx
    if (c.eax == 0) goto loc_006EA463;  // 006EA431 jz 0x006EA463
    c.edi = 0xCE270885u;  // 006EA433 mov edi, 0xCE270885
loc_006EA438:
    c.edx = c.esp + 0xCu;  // 006EA438 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 006EA43C push edx
    Push(c, c.edi);  // 006EA43D push edi
    Push(c, c.ecx);  // 006EA43E push ecx
    c.eax = c.esp;  // 006EA43F mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 006EA441 mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 006EA445 mov [eax], esi
    CallAt(c, 0x0052D8C0, 0x006EA44C);  // 006EA447 call 0x0052D8C0
    Push(c, c.esi);  // 006EA44C push esi
    CallAt(c, R32(0x922B90u), 0x006EA453);  // 006EA44D call [0x00922B90]
    c.ecx = 0u;  // 006EA453 xor ecx, ecx
    c.esp = c.esp + 0x10u;  // 006EA455 add esp, 0x10
    SetLow8(c.ecx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 006EA45A setnle cl
    c.eax = c.ecx;  // 006EA45D mov eax, ecx
    if (c.eax != 0) goto loc_006EA438;  // 006EA461 jnz 0x006EA438
loc_006EA463:
    c.edx = R32(0x921FDCu);  // 006EA463 mov edx, [0x00921FDC]
    W8(c.edx + 0x970u, uint8_t(0x1u));  // 006EA469 mov byte ptr [edx+0x970], 0x01
    c.eax = R32(0x921FDCu);  // 006EA470 mov eax, [0x00921FDC]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x864u)));  // 006EA475 mov cl, byte ptr [eax+0x864]
    if ((c.ecx & 0xFF) != 0) goto loc_006EA49C;  // 006EA47D jnz 0x006EA49C
loc_006EA480:
    Push(c, 0x3E800000u);  // 006EA480 push 0x3E800000
    CallAt(c, 0x0011E4F0, 0x006EA48A);  // 006EA485 call 0x0011E4F0
    c.eax = R32(0x921FDCu);  // 006EA48A mov eax, [0x00921FDC]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x864u)));  // 006EA48F mov cl, byte ptr [eax+0x864]
    c.esp = c.esp + 0x4u;  // 006EA495 add esp, 0x04
    if ((c.ecx & 0xFF) == 0) goto loc_006EA480;  // 006EA49A jz 0x006EA480
loc_006EA49C:
    c.esi = c.eax + 0x4u;  // 006EA49C lea esi, [eax+0x04]
    c.eax = c.esp + 0x10u;  // 006EA49F lea eax, [esp+0x10]
    Push(c, 0x81AF4Cu);  // 006EA4A3 push 0x81AF4C
    Push(c, c.eax);  // 006EA4A8 push eax
    CallAt(c, 0x0011D890, 0x006EA4AE);  // 006EA4A9 call 0x0011D890
    c.eax = R32(c.eax);  // 006EA4AE mov eax, [eax]
    c.esi = R32(c.esi);  // 006EA4B0 mov esi, [esi]
    Push(c, c.eax);  // 006EA4B2 push eax
    Push(c, c.esi);  // 006EA4B3 push esi
    CallAt(c, R32(0x9221A4u), 0x006EA4BA);  // 006EA4B4 call [0x009221A4]
    c.esp = c.esp + 0x10u;  // 006EA4BA add esp, 0x10
    Push(c, 0x83AE34u);  // 006EA4BD push 0x83AE34
    c.ecx = c.esp + 0xCu;  // 006EA4C2 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x006EA4CB);  // 006EA4C6 call 0x0011EB50
    c.ecx = c.esp + 0x8u;  // 006EA4CB lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 006EA4CF push ecx
    Push(c, 0xEu);  // 006EA4D0 push 0x0E
    W32(c.esp + 0x24u, 0x0u);  // 006EA4D2 mov dword ptr [esp+0x24], 0x00
    CallAt(c, R32(0x9222BCu), 0x006EA4E0);  // 006EA4DA call [0x009222BC]
    c.esp = c.esp + 0x8u;  // 006EA4E0 add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 006EA4E3 lea ecx, [esp+0x08]
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 006EA4E7 mov dword ptr [esp+0x1C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006EA4F4);  // 006EA4EF call 0x0011D640
    Push(c, 0x5u);  // 006EA4F4 push 0x05
    CallAt(c, R32(0x9222D0u), 0x006EA4FC);  // 006EA4F6 call [0x009222D0]
    Push(c, 0xEu);  // 006EA4FC push 0x0E
    CallAt(c, R32(0x9222B8u), 0x006EA504);  // 006EA4FE call [0x009222B8]
    c.ecx = R32(c.esp + 0x1Cu);  // 006EA504 mov ecx, [esp+0x1C]
    c.esp = c.esp + 0x8u;  // 006EA508 add esp, 0x08
    c.edi = Pop(c);  // 006EA50B pop edi
    W32(c.fs_base, c.ecx);  // 006EA50C mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 006EA513 pop esi
    c.esp = c.esp + 0x18u;  // 006EA514 add esp, 0x18
    return Ret(c);  // 006EA517 ret
}

// BroLvl_mons1_Wait_DynArray_Resize_6EDF00 (006EDF00): calls Scr_Wait, DynArray_Resize, the script interface's GScr_IsAlive, DynArray_Resize, the script interface's ScrActor_SetInt_1308, Scr_Free; in an SEH frame, its script strings released (the same code as BroLvl_pianlupo_Wait_DynArray_Resize, 0x00626970, of PIANLUPO)
void BroLvl_mons1_Wait_DynArray_Resize_6EDF00(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 006EDF00 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 006EDF06 push 0xFFFFFFFF
    Push(c, 0x3610D7u);  // 006EDF08 push 0x3610D7
    Push(c, c.eax);  // 006EDF0D push eax
    W32(c.fs_base, c.esp);  // 006EDF0E mov fs:[0x00000000], esp
    Push(c, c.ebx);  // 006EDF15 push ebx
    Push(c, c.ebp);  // 006EDF16 push ebp
    Push(c, c.esi);  // 006EDF17 push esi
    Push(c, c.edi);  // 006EDF18 push edi
    c.ecx = R32(c.esp + 0x34u);  // 006EDF19 mov ecx, [esp+0x34]
    c.ebx = 0u;  // 006EDF1D xor ebx, ebx
    W32(c.esp + 0x34u, c.ecx);  // 006EDF1F mov [esp+0x34], ecx
    LoadSS(c, 0, R32(c.esp + 0x34u));  // 006EDF23 movss xmm0, dword ptr [esp+0x34]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x922EACu)));  // 006EDF30 lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    W32(c.esp + 0x18u, c.ebx);  // 006EDF34 mov [esp+0x18], ebx
    if (EvenParity(ua & ub)) {  // 006EDF38 jnp 0x006EDF43
        Push(c, c.ecx);  // 006EDF3A push ecx
        CallAt(c, 0x0011E4F0, 0x006EDF40);  // 006EDF3B call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 006EDF40 add esp, 0x04
    }
    c.edx = R32(c.esp + 0x2Cu);  // 006EDF43 mov edx, [esp+0x2C]
    c.ebp = R32(c.esp + 0x24u);  // 006EDF47 mov ebp, [esp+0x24]
    c.eax = 0u;  // 006EDF4B xor eax, eax
    SetLow8(c.eax, (int32_t(c.edx) > int32_t(c.ebx)) ? 1u : 0u);  // 006EDF4F setnle al
    if (c.eax == c.ebx) goto loc_006EDFDD;  // 006EDF54 jz 0x006EDFDD
    c.esi = 0x1u;  // 006EDF5A mov esi, 0x01
loc_006EDF60:
    c.ecx = R32(c.esp + 0x2Cu);  // 006EDF60 mov ecx, [esp+0x2C]
    c.eax = c.esi - 0x1u;  // 006EDF64 lea eax, [esi-0x01]
    if (c.eax >= c.ecx) {  // 006EDF69 jb 0x006EDF7D
        c.eax = c.esi + 0x3u;  // 006EDF6B lea eax, [esi+0x03]
        Push(c, c.eax);  // 006EDF6E push eax
        Push(c, c.esi);  // 006EDF6F push esi
        c.ecx = c.esp + 0x2Cu;  // 006EDF70 lea ecx, [esp+0x2C]
        CallAt(c, 0x00015A90, 0x006EDF79);  // 006EDF74 call 0x00015A90
        c.ebp = R32(c.esp + 0x24u);  // 006EDF79 mov ebp, [esp+0x24]
    }
    c.edi = c.ebx + c.ebp * 1;  // 006EDF7D lea edi, [ebx+ebp*1]
    c.eax = c.edi;  // 006EDF80 mov eax, edi
    c.eax = R32(c.eax);  // 006EDF82 mov eax, [eax]
    Push(c, c.eax);  // 006EDF84 push eax
    CallAt(c, R32(0x922210u), 0x006EDF8B);  // 006EDF85 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 006EDF8B add esp, 0x04
    if (c.eax != 0) {  // 006EDF90 jz 0x006EDFC5
        c.ecx = R32(c.esp + 0x2Cu);  // 006EDF92 mov ecx, [esp+0x2C]
        c.eax = c.esi - 0x1u;  // 006EDF96 lea eax, [esi-0x01]
        if (c.eax >= c.ecx) {  // 006EDF9B jb 0x006EDFB2
            c.ecx = c.esi + 0x3u;  // 006EDF9D lea ecx, [esi+0x03]
            Push(c, c.ecx);  // 006EDFA0 push ecx
            Push(c, c.esi);  // 006EDFA1 push esi
            c.ecx = c.esp + 0x2Cu;  // 006EDFA2 lea ecx, [esp+0x2C]
            CallAt(c, 0x00015A90, 0x006EDFAB);  // 006EDFA6 call 0x00015A90
            c.ebp = R32(c.esp + 0x24u);  // 006EDFAB mov ebp, [esp+0x24]
            c.edi = c.ebx + c.ebp * 1;  // 006EDFAF lea edi, [ebx+ebp*1]
        }
        c.eax = uint32_t(sse_cvtt(F(c.esp + 0x30u)));  // 006EDFB2 cvttss2si eax, [esp+0x30]
        c.edx = R32(c.edi);  // 006EDFB8 mov edx, [edi]
        Push(c, c.eax);  // 006EDFBA push eax
        Push(c, c.edx);  // 006EDFBB push edx
        CallAt(c, R32(0x922D24u), 0x006EDFC2);  // 006EDFBC call [0x00922D24]
        c.esp = c.esp + 0x8u;  // 006EDFC2 add esp, 0x08
    }
    c.edx = R32(c.esp + 0x2Cu);  // 006EDFC5 mov edx, [esp+0x2C]
    c.esi = c.esi + 1u;  // 006EDFC9 inc esi
    c.ecx = 0u;  // 006EDFCA xor ecx, ecx
    c.eax = c.esi - 0x1u;  // 006EDFCC lea eax, [esi-0x01]
    c.ebx = c.ebx + 0x4u;  // 006EDFCF add ebx, 0x04
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(c.edx)) ? 1u : 0u);  // 006EDFD4 setl cl
    c.eax = c.ecx;  // 006EDFD7 mov eax, ecx
    if (c.eax != 0) goto loc_006EDF60;  // 006EDFDB jnz 0x006EDF60
loc_006EDFDD:
    ua = c.ebp;
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 006EDFDF mov dword ptr [esp+0x18], 0xFFFFFFFF
    if (ua != 0) {  // 006EDFE7 jz 0x006EDFF2
        Push(c, c.ebp);  // 006EDFE9 push ebp
        CallAt(c, 0x002F5E10, 0x006EDFEF);  // 006EDFEA call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006EDFEF add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x10u);  // 006EDFF2 mov ecx, [esp+0x10]
    c.edi = Pop(c);  // 006EDFF6 pop edi
    c.esi = Pop(c);  // 006EDFF7 pop esi
    c.ebp = Pop(c);  // 006EDFF8 pop ebp
    W32(c.fs_base, c.ecx);  // 006EDFF9 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006EE000 pop ebx
    c.esp = c.esp + 0xCu;  // 006EE001 add esp, 0x0C
    return Ret(c);  // 006EE004 ret
}

// BroLvl_mons1_DynArray_Resize_ScrObj_GetString_B18_script_origin (006EECE0): calls DynArray_Resize, ScrObj_GetString_B18, DynArray_Resize ("script_origin"), the script interface's GScr_Delete, Scr_WaitFrames, Scr_Free; sets to 1 the byte +0x24 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_mons1_DynArray_Resize_ScrObj_GetString_B18_script_origin(X86Context& c) {
    bool zf = false;  // the zero flag of the compares the jumps and moves marked zf read
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 006EECE0 push 0xFFFFFFFF
    Push(c, 0x361219u);  // 006EECE2 push 0x361219
    c.eax = R32(c.fs_base);  // 006EECE7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006EECED push eax
    W32(c.fs_base, c.esp);  // 006EECEE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 006EECF5 push ecx
    Push(c, c.ebp);  // 006EECF6 push ebp
    c.ecx = R32(c.esp + 0x24u);  // 006EECF7 mov ecx, [esp+0x24]
    c.ebp = 0u;  // 006EECFB xor ebp, ebp
    ua = c.ecx; ub = c.ebp;
    W32(c.esp + 0x10u, c.ebp);  // 006EECFF mov [esp+0x10], ebp
    if (int32_t(ua) <= int32_t(ub)) {  // 006EED03 jnle 0x006EED10
        c.eax = R32(c.esp + 0x1Cu);  // 006EED05 mov eax, [esp+0x1C]
        zf = c.eax == c.ebp;  // 006EED09 cmp eax, ebp
        goto loc_006EEDE3;  // 006EED0B jmp 0x006EEDE3
    }
    c.eax = 0u;  // 006EED10 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebp)) ? 1u : 0u);  // 006EED14 setnle al
    if (c.eax == c.ebp) goto loc_006EEDDD;  // 006EED19 jz 0x006EEDDD
    Push(c, c.ebx);  // 006EED1F push ebx
    Push(c, c.esi);  // 006EED20 push esi
    Push(c, c.edi);  // 006EED21 push edi
    c.esi = 0x1u;  // 006EED22 mov esi, 0x01
    goto loc_006EED30;  // 006EED27 jmp 0x006EED30
loc_006EED29:
    c.ecx = R32(c.esp + 0x30u);  // 006EED29 mov ecx, [esp+0x30]
    c.ecx = c.ecx;  // 006EED2D lea ecx, [ecx]
loc_006EED30:
    c.eax = c.esi - 0x1u;  // 006EED30 lea eax, [esi-0x01]
    if (c.eax < c.ecx) {  // 006EED35 jnb 0x006EED40
        c.eax = R32(c.esp + 0x28u);  // 006EED37 mov eax, [esp+0x28]
        c.edi = c.eax + c.ebp * 1;  // 006EED3B lea edi, [eax+ebp*1]
        goto loc_006EED55;  // 006EED3E jmp 0x006EED55
    }
    c.ecx = c.esi + 0x3u;  // 006EED40 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 006EED43 push ecx
    Push(c, c.esi);  // 006EED44 push esi
    c.ecx = c.esp + 0x30u;  // 006EED45 lea ecx, [esp+0x30]
    CallAt(c, 0x00015A90, 0x006EED4E);  // 006EED49 call 0x00015A90
    c.edx = R32(c.esp + 0x28u);  // 006EED4E mov edx, [esp+0x28]
    c.edi = c.edx + c.ebp * 1;  // 006EED52 lea edi, [edx+ebp*1]
loc_006EED55:
    c.eax = c.esp + 0x10u;  // 006EED55 lea eax, [esp+0x10]
    c.ecx = c.edi;  // 006EED59 mov ecx, edi
    Push(c, c.eax);  // 006EED5B push eax
    CallAt(c, 0x00119D00, 0x006EED61);  // 006EED5C call 0x00119D00
    Push(c, 0x83AB88u);  // 006EED61 push 0x83AB88
    Push(c, c.eax);  // 006EED66 push eax
    W8(c.esp + 0x24u, uint8_t(0x1u));  // 006EED67 mov byte ptr [esp+0x24], 0x01
    CallAt(c, 0x0011D7C0, 0x006EED71);  // 006EED6C call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 006EED71 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 006EED74 lea ecx, [esp+0x10]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 006EED78 mov bl, al
    W8(c.esp + 0x1Cu, uint8_t(0x0u));  // 006EED7A mov byte ptr [esp+0x1C], 0x00
    CallAt(c, 0x0011D640, 0x006EED84);  // 006EED7F call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 006EED86 jz 0x006EEDB4
        c.ecx = R32(c.esp + 0x30u);  // 006EED88 mov ecx, [esp+0x30]
        c.eax = c.esi - 0x1u;  // 006EED8C lea eax, [esi-0x01]
        if (c.eax >= c.ecx) {  // 006EED91 jb 0x006EEDA8
            c.ecx = c.esi + 0x3u;  // 006EED93 lea ecx, [esi+0x03]
            Push(c, c.ecx);  // 006EED96 push ecx
            Push(c, c.esi);  // 006EED97 push esi
            c.ecx = c.esp + 0x30u;  // 006EED98 lea ecx, [esp+0x30]
            CallAt(c, 0x00015A90, 0x006EEDA1);  // 006EED9C call 0x00015A90
            c.edx = R32(c.esp + 0x28u);  // 006EEDA1 mov edx, [esp+0x28]
            c.edi = c.edx + c.ebp * 1;  // 006EEDA5 lea edi, [edx+ebp*1]
        }
        c.edi = R32(c.edi);  // 006EEDA8 mov edi, [edi]
        Push(c, c.edi);  // 006EEDAA push edi
        CallAt(c, R32(0x922540u), 0x006EEDB1);  // 006EEDAB call [0x00922540]
        c.esp = c.esp + 0x4u;  // 006EEDB1 add esp, 0x04
    }
    Push(c, 0x0u);  // 006EEDB4 push 0x00
    CallAt(c, 0x0011E540, 0x006EEDBB);  // 006EEDB6 call 0x0011E540
    c.edx = R32(c.esp + 0x34u);  // 006EEDBB mov edx, [esp+0x34]
    c.esp = c.esp + 0x4u;  // 006EEDBF add esp, 0x04
    c.esi = c.esi + 1u;  // 006EEDC2 inc esi
    c.ecx = 0u;  // 006EEDC3 xor ecx, ecx
    c.eax = c.esi - 0x1u;  // 006EEDC5 lea eax, [esi-0x01]
    c.ebp = c.ebp + 0x4u;  // 006EEDC8 add ebp, 0x04
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(c.edx)) ? 1u : 0u);  // 006EEDCD setl cl
    c.eax = c.ecx;  // 006EEDD0 mov eax, ecx
    if (c.eax != 0) goto loc_006EED29;  // 006EEDD4 jnz 0x006EED29
    c.edi = Pop(c);  // 006EEDDA pop edi
    c.esi = Pop(c);  // 006EEDDB pop esi
    c.ebx = Pop(c);  // 006EEDDC pop ebx
loc_006EEDDD:
    c.eax = R32(c.esp + 0x1Cu);  // 006EEDDD mov eax, [esp+0x1C]
    zf = c.eax == 0;  // 006EEDE1 test eax, eax
loc_006EEDE3:
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 006EEDE3 mov dword ptr [esp+0x10], 0xFFFFFFFF
    if (!zf) {  // 006EEDEB jz 0x006EEDF6
        Push(c, c.eax);  // 006EEDED push eax
        CallAt(c, 0x002F5E10, 0x006EEDF3);  // 006EEDEE call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006EEDF3 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x8u);  // 006EEDF6 mov ecx, [esp+0x08]
    c.ebp = Pop(c);  // 006EEDFA pop ebp
    W32(c.fs_base, c.ecx);  // 006EEDFB mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 006EEE02 add esp, 0x10
    return Ret(c);  // 006EEE05 ret
}

// BroLvl_mons1_StartThread_ent_vec_vec_f_TROINA_WaitTill (006EF020): calls Scr_StartThread_ent_vec_vec_f_TROINA, Scr_WaitTill, DynArray_Resize, Scr_StartThread_ent_vec_vec_f_TROINA
void BroLvl_mons1_StartThread_ent_vec_vec_f_TROINA_WaitTill(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 006EF020 push ecx
    c.eax = R32(0x921FDCu);  // 006EF021 mov eax, [0x00921FDC]
    SetLow8(c.eax, uint32_t(R8(c.eax + 0x848u)));  // 006EF026 mov al, byte ptr [eax+0x848]
    ua = (c.eax & 0xFF);
    Push(c, c.ebx);  // 006EF02E push ebx
    Push(c, c.esi);  // 006EF02F push esi
    Push(c, c.edi);  // 006EF030 push edi
    if (ua != 0) goto loc_006EF12A;  // 006EF031 jnz 0x006EF12A
    c.ecx = c.esp + 0xCu;  // 006EF037 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 006EF03B push ecx
    c.edx = c.esp + 0x24u;  // 006EF03C lea edx, [esp+0x24]
    Push(c, c.edx);  // 006EF040 push edx
    c.eax = c.esp + 0x1Cu;  // 006EF041 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 006EF045 push eax
    Push(c, c.ecx);  // 006EF046 push ecx
    c.ecx = R32(0x921FFCu);  // 006EF047 mov ecx, [0x00921FFC]
    c.eax = c.esp;  // 006EF04D mov eax, esp
    Push(c, 0x6E60F0u);  // 006EF04F push 0x6E60F0
    Push(c, 0x0u);  // 006EF054 push 0x00
    Push(c, 0x0u);  // 006EF056 push 0x00
    Push(c, 0x0u);  // 006EF058 push 0x00
    Push(c, 0x0u);  // 006EF05A push 0x00
    W32(c.esp + 0x30u, 0x0u);  // 006EF05C mov dword ptr [esp+0x30], 0x00
    W32(c.eax, c.ecx);  // 006EF064 mov [eax], ecx
    CallAt(c, 0x00690B90, 0x006EF06B);  // 006EF066 call 0x00690B90
    c.eax = R32(0x921FDCu);  // 006EF06B mov eax, [0x00921FDC]
    c.esp = c.esp + 0x24u;  // 006EF070 add esp, 0x24
    if (c.eax != 0) {  // 006EF075 jz 0x006EF07C
        c.ecx = c.eax + 0x4u;  // 006EF077 lea ecx, [eax+0x04]
        goto loc_006EF07E;  // 006EF07A jmp 0x006EF07E
    }
    c.ecx = 0u;  // 006EF07C xor ecx, ecx
loc_006EF07E:
    c.edx = R32(c.ecx);  // 006EF07E mov edx, [ecx]
    c.eax = 0x17E378D8u;  // 006EF080 mov eax, 0x17E378D8
    Push(c, c.eax);  // 006EF085 push eax
    Push(c, c.ecx);  // 006EF086 push ecx
    c.eax = c.esp;  // 006EF087 mov eax, esp
    W32(c.eax, c.edx);  // 006EF089 mov [eax], edx
    CallAt(c, 0x0011E570, 0x006EF090);  // 006EF08B call 0x0011E570
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x34u)));  // 006EF090 mov al, byte ptr [esp+0x34]
    c.esp = c.esp + 0x8u;  // 006EF094 add esp, 0x08
    if ((c.eax & 0xFF) != 0) goto loc_006EF12A;  // 006EF099 jnz 0x006EF12A
    c.edi = R32(0x921FDCu);  // 006EF09F mov edi, [0x00921FDC]
    c.eax = R32(c.edi + 0xA6Cu);  // 006EF0A5 mov eax, [edi+0xA6C]
    c.ecx = 0u;  // 006EF0AB xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 006EF0AF setnle cl
    c.eax = c.ecx;  // 006EF0B2 mov eax, ecx
    if (c.eax == 0) goto loc_006EF12A;  // 006EF0B6 jz 0x006EF12A
    c.ebx = 0u;  // 006EF0B8 xor ebx, ebx
    c.esi = 0x1u;  // 006EF0BA mov esi, 0x01
loc_006EF0C0:
    c.eax = R32(c.edi + 0xA6Cu);  // 006EF0C0 mov eax, [edi+0xA6C]
    c.edi = c.edi + 0xA64u;  // 006EF0C6 add edi, 0xA64
    c.edx = c.esi - 0x1u;  // 006EF0CC lea edx, [esi-0x01]
    ua = c.edx; ub = c.eax;
    W32(c.esp + 0xCu, c.esi);  // 006EF0D1 mov [esp+0x0C], esi
    if (ua >= ub) {  // 006EF0D5 jb 0x006EF0E3
        c.eax = c.esi + 0x3u;  // 006EF0D7 lea eax, [esi+0x03]
        Push(c, c.eax);  // 006EF0DA push eax
        Push(c, c.esi);  // 006EF0DB push esi
        c.ecx = c.edi;  // 006EF0DC mov ecx, edi
        CallAt(c, 0x00015A90, 0x006EF0E3);  // 006EF0DE call 0x00015A90
    }
    c.eax = R32(c.edi);  // 006EF0E3 mov eax, [edi]
    c.ecx = c.esp + 0xCu;  // 006EF0E5 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 006EF0E9 push ecx
    c.edx = c.esp + 0x24u;  // 006EF0EA lea edx, [esp+0x24]
    Push(c, c.edx);  // 006EF0EE push edx
    c.edx = R32(c.eax + c.ebx * 1);  // 006EF0EF mov edx, [eax+ebx*1]
    c.ecx = c.esp + 0x1Cu;  // 006EF0F2 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 006EF0F6 push ecx
    Push(c, c.ecx);  // 006EF0F7 push ecx
    c.ecx = c.esp;  // 006EF0F8 mov ecx, esp
    Push(c, 0x6E60F0u);  // 006EF0FA push 0x6E60F0
    Push(c, 0x0u);  // 006EF0FF push 0x00
    Push(c, 0x0u);  // 006EF101 push 0x00
    c.eax = c.eax + c.ebx;  // 006EF103 add eax, ebx
    Push(c, 0x0u);  // 006EF105 push 0x00
    Push(c, 0x0u);  // 006EF107 push 0x00
    W32(c.ecx, c.edx);  // 006EF109 mov [ecx], edx
    CallAt(c, 0x00690B90, 0x006EF110);  // 006EF10B call 0x00690B90
    c.edi = R32(0x921FDCu);  // 006EF110 mov edi, [0x00921FDC]
    c.ecx = R32(c.edi + 0xA6Cu);  // 006EF116 mov ecx, [edi+0xA6C]
    c.esp = c.esp + 0x24u;  // 006EF11C add esp, 0x24
    c.esi = c.esi + 1u;  // 006EF11F inc esi
    c.eax = c.esi - 0x1u;  // 006EF120 lea eax, [esi-0x01]
    c.ebx = c.ebx + 0x4u;  // 006EF123 add ebx, 0x04
    if (int32_t(c.eax) < int32_t(c.ecx)) goto loc_006EF0C0;  // 006EF128 jl 0x006EF0C0
loc_006EF12A:
    c.edi = Pop(c);  // 006EF12A pop edi
    c.esi = Pop(c);  // 006EF12B pop esi
    c.ebx = Pop(c);  // 006EF12C pop ebx
    c.ecx = Pop(c);  // 006EF12D pop ecx
    return Ret(c);  // 006EF12E ret
}

// Bro_mons1_mill__Event5_HeadToMill_KillBridgeRunners (006EFEA0): calls Scr_HashName ("mons1_mill::Event5_HeadToMill_KillBridgeRunners"), the script interface's GScr_GetEntVar, Scr_GetEntArray ("event5_axis_bridgeRunners"), DynArray_Resize, the script interface's GScr_IsAlive, the script interface's GScr_IsSentient, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Wait, the script interface's GScr_Delete; sets to 1 the bytes +0x34, +0x0C of an object it holds (the level object for a notify); threads of BroLvl_mons1_RandomBoneHits; in an SEH frame, its script strings released
void Bro_mons1_mill__Event5_HeadToMill_KillBridgeRunners(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006EFEA0 push 0xFFFFFFFF
    Push(c, 0x3613BBu);  // 006EFEA2 push 0x3613BB
    c.eax = R32(c.fs_base);  // 006EFEA7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006EFEAD push eax
    W32(c.fs_base, c.esp);  // 006EFEAE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 006EFEB5 sub esp, 0x10
    Push(c, c.ebx);  // 006EFEB8 push ebx
    Push(c, c.esi);  // 006EFEB9 push esi
    Push(c, c.edi);  // 006EFEBA push edi
    c.eax = c.esp + 0xCu;  // 006EFEBB lea eax, [esp+0x0C]
    Push(c, 0x81B218u);  // 006EFEBF push 0x81B218
    Push(c, c.eax);  // 006EFEC4 push eax
    CallAt(c, 0x0011D890, 0x006EFECA);  // 006EFEC5 call 0x0011D890
    c.eax = R32(c.eax);  // 006EFECA mov eax, [eax]
    c.ecx = R32(c.esp + 0x34u);  // 006EFECC mov ecx, [esp+0x34]
    Push(c, c.eax);  // 006EFED0 push eax
    Push(c, 0xE2A210CFu);  // 006EFED1 push 0xE2A210CF
    Push(c, c.ecx);  // 006EFED6 push ecx
    CallAt(c, R32(0x9221C0u), 0x006EFEDD);  // 006EFED7 call [0x009221C0]
    c.ebx = 0u;  // 006EFEDD xor ebx, ebx
    c.esp = c.esp + 0x14u;  // 006EFEDF add esp, 0x14
    W32(c.esp + 0x10u, c.ebx);  // 006EFEE2 mov [esp+0x10], ebx
    W32(c.esp + 0x14u, c.ebx);  // 006EFEE6 mov [esp+0x14], ebx
    W32(c.esp + 0x18u, c.ebx);  // 006EFEEA mov [esp+0x18], ebx
    Push(c, 0x81B1FCu);  // 006EFEEE push 0x81B1FC
    c.ecx = c.esp + 0x10u;  // 006EFEF3 lea ecx, [esp+0x10]
    W32(c.esp + 0x28u, c.ebx);  // 006EFEF7 mov [esp+0x28], ebx
    CallAt(c, 0x0011EB50, 0x006EFF00);  // 006EFEFB call 0x0011EB50
    Push(c, c.ebx);  // 006EFF00 push ebx
    c.edx = c.esp + 0x14u;  // 006EFF01 lea edx, [esp+0x14]
    Push(c, c.edx);  // 006EFF05 push edx
    c.eax = 0x2D36ED4Eu;  // 006EFF06 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 006EFF0B push eax
    c.eax = c.esp + 0x18u;  // 006EFF0C lea eax, [esp+0x18]
    Push(c, c.eax);  // 006EFF10 push eax
    W8(c.esp + 0x34u, uint8_t(0x1u));  // 006EFF11 mov byte ptr [esp+0x34], 0x01
    CallAt(c, 0x0011F5D0, 0x006EFF1B);  // 006EFF16 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 006EFF1B add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 006EFF1E lea ecx, [esp+0x0C]
    W8(c.esp + 0x24u, uint8_t((c.ebx & 0xFF)));  // 006EFF22 mov byte ptr [esp+0x24], bl
    CallAt(c, 0x0011D640, 0x006EFF2B);  // 006EFF26 call 0x0011D640
    c.eax = R32(c.esp + 0x18u);  // 006EFF2B mov eax, [esp+0x18]
    c.ecx = 0u;  // 006EFF2F xor ecx, ecx
    c.esi = 0u;  // 006EFF31 xor esi, esi
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.ebx)) ? 1u : 0u);  // 006EFF35 setnle cl
    if (c.ecx == c.ebx) goto loc_006EFFE2;  // 006EFF3A jz 0x006EFFE2
loc_006EFF40:
    if (c.esi < c.eax) {  // 006EFF42 jnb 0x006EFF4D
        c.ecx = R32(c.esp + 0x10u);  // 006EFF44 mov ecx, [esp+0x10]
        c.eax = c.ecx + c.esi * 4;  // 006EFF48 lea eax, [ecx+esi*4]
        goto loc_006EFF65;  // 006EFF4B jmp 0x006EFF65
    }
    c.eax = c.esi + 0x1u;  // 006EFF4D lea eax, [esi+0x01]
    c.edx = c.eax + 0x3u;  // 006EFF50 lea edx, [eax+0x03]
    Push(c, c.edx);  // 006EFF53 push edx
    Push(c, c.eax);  // 006EFF54 push eax
    c.ecx = c.esp + 0x18u;  // 006EFF55 lea ecx, [esp+0x18]
    CallAt(c, 0x00015A90, 0x006EFF5E);  // 006EFF59 call 0x00015A90
    c.eax = R32(c.esp + 0x10u);  // 006EFF5E mov eax, [esp+0x10]
    c.eax = c.eax + c.esi * 4;  // 006EFF62 lea eax, [eax+esi*4]
loc_006EFF65:
    c.edi = R32(c.eax);  // 006EFF65 mov edi, [eax]
    Push(c, c.edi);  // 006EFF67 push edi
    CallAt(c, R32(0x922210u), 0x006EFF6E);  // 006EFF68 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 006EFF6E add esp, 0x04
    if (c.eax == 0) goto loc_006EFFCE;  // 006EFF73 jz 0x006EFFCE
    Push(c, c.edi);  // 006EFF75 push edi
    CallAt(c, R32(0x922220u), 0x006EFF7C);  // 006EFF76 call [0x00922220]
    c.esp = c.esp + 0x4u;  // 006EFF7C add esp, 0x04
    if (c.eax == 0) goto loc_006EFFCE;  // 006EFF81 jz 0x006EFFCE
    LoadSS(c, 0, R32(0x83EBA8u));  // 006EFF83 movss xmm0, dword ptr [0x0083EBA8]
    Push(c, 0x14u);  // 006EFF8B push 0x14
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 006EFF8D movss [esp+0x10], xmm0
    CallAt(c, R32(0x922928u), 0x006EFF99);  // 006EFF93 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006EFF99 add esp, 0x04
    if (c.eax != c.ebx) {  // 006EFF9E jz 0x006EFFBD
        c.ecx = R32(c.esp + 0xCu);  // 006EFFA0 mov ecx, [esp+0x0C]
        W32(c.eax, 0x7F8FA0u);  // 006EFFA4 mov dword ptr [eax], 0x7F8FA0
        W32(c.eax + 0x4u, 0x6ED1D0u);  // 006EFFAA mov dword ptr [eax+0x04], 0x6ED1D0
        W32(c.eax + 0x8u, c.edi);  // 006EFFB1 mov [eax+0x08], edi
        W8(c.eax + 0xCu, uint8_t(0x1u));  // 006EFFB4 mov byte ptr [eax+0x0C], 0x01
        W32(c.eax + 0x10u, c.ecx);  // 006EFFB8 mov [eax+0x10], ecx
        goto loc_006EFFBF;  // 006EFFBB jmp 0x006EFFBF
    }
    c.eax = 0u;  // 006EFFBD xor eax, eax
loc_006EFFBF:
    Push(c, c.ebx);  // 006EFFBF push ebx
    Push(c, c.eax);  // 006EFFC0 push eax
    Push(c, c.edi);  // 006EFFC1 push edi
    Push(c, c.ebx);  // 006EFFC2 push ebx
    Push(c, c.ebx);  // 006EFFC3 push ebx
    Push(c, c.ebx);  // 006EFFC4 push ebx
    CallAt(c, R32(0x92216Cu), 0x006EFFCB);  // 006EFFC5 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 006EFFCB add esp, 0x18
loc_006EFFCE:
    c.eax = R32(c.esp + 0x18u);  // 006EFFCE mov eax, [esp+0x18]
    c.esi = c.esi + 1u;  // 006EFFD2 inc esi
    c.ecx = 0u;  // 006EFFD3 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.esi) < int32_t(c.eax)) ? 1u : 0u);  // 006EFFD7 setl cl
    if (c.ecx != c.ebx) goto loc_006EFF40;  // 006EFFDC jnz 0x006EFF40
loc_006EFFE2:
    Push(c, 0x3F800000u);  // 006EFFE2 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x006EFFEC);  // 006EFFE7 call 0x0011E4F0
    c.edx = R32(c.esp + 0x30u);  // 006EFFEC mov edx, [esp+0x30]
    Push(c, c.edx);  // 006EFFF0 push edx
    CallAt(c, R32(0x922540u), 0x006EFFF7);  // 006EFFF1 call [0x00922540]
    c.eax = R32(c.esp + 0x18u);  // 006EFFF7 mov eax, [esp+0x18]
    c.esp = c.esp + 0x8u;  // 006EFFFB add esp, 0x08
    {  // 006EFFFE cmp eax, ebx: the flags the next entry (0x6F0000, a piece of this function) reads
        const uint32_t a = c.eax, b = c.ebx, r = a - b;
        c.cf = a < b, c.of = ((a ^ b) & (a ^ r)) >> 31 & 1, c.zf = r == 0, c.sf = r >> 31 & 1, c.pf = EvenParity(r & 0xFF);
    }
    return Jump(c, 0x006F0000);  // runs on into 0x6F0000
}

// BroLvl_mons1_PlayChaseMusic (006F34E0): calls the script interface's GScr_MusicPlay ("BG_Mons_2_DriveMX"), ScrWait_NotifyName ("play_music_BG_Mons_3_ChaseMX"), the script interface's GScr_MusicStop, Scr_Wait, the script interface's GScr_MusicPlay ("BG_Mons_3_ChaseMX"), ScrWait_NotifyName ("play_music_BG_Mons_3b_Shellshock"), the script interface's GScr_MusicStop, Scr_Wait, the script interface's GScr_MusicPlay ("BG_Mons_3b_Shellshock"), Scr_Wait, the script interface's GScr_MusicStop, Scr_Wait, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread; in an SEH frame, its script strings released
void BroLvl_mons1_PlayChaseMusic(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006F34E0 push 0xFFFFFFFF
    Push(c, 0x36175Au);  // 006F34E2 push 0x36175A
    c.eax = R32(c.fs_base);  // 006F34E7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006F34ED push eax
    W32(c.fs_base, c.esp);  // 006F34EE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 006F34F5 push ecx
    Push(c, c.esi);  // 006F34F6 push esi
    Push(c, 0x81B3C0u);  // 006F34F7 push 0x81B3C0
    c.ecx = c.esp + 0x8u;  // 006F34FC lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x006F3505);  // 006F3500 call 0x0011EB50
    c.eax = c.esp + 0x4u;  // 006F3505 lea eax, [esp+0x04]
    Push(c, c.eax);  // 006F3509 push eax
    W32(c.esp + 0x14u, 0x0u);  // 006F350A mov dword ptr [esp+0x14], 0x00
    CallAt(c, R32(0x922308u), 0x006F3518);  // 006F3512 call [0x00922308]
    c.esp = c.esp + 0x4u;  // 006F3518 add esp, 0x04
    c.ecx = c.esp + 0x4u;  // 006F351B lea ecx, [esp+0x04]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 006F351F mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006F352C);  // 006F3527 call 0x0011D640
    c.esi = R32(c.esp + 0x18u);  // 006F352C mov esi, [esp+0x18]
    Push(c, 0x81B3A0u);  // 006F3530 push 0x81B3A0
    Push(c, c.ecx);  // 006F3535 push ecx
    c.eax = c.esp;  // 006F3536 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 006F3538 mov [esp+0x0C], esp
    W32(c.eax, c.esi);  // 006F353C mov [eax], esi
    CallAt(c, 0x0011E750, 0x006F3543);  // 006F353E call 0x0011E750
    Push(c, 0x0u);  // 006F3543 push 0x00
    CallAt(c, R32(0x92230Cu), 0x006F354B);  // 006F3545 call [0x0092230C]
    Push(c, 0x3DCCCCCDu);  // 006F354B push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x006F3555);  // 006F3550 call 0x0011E4F0
    c.esp = c.esp + 0x10u;  // 006F3555 add esp, 0x10
    Push(c, 0x81B38Cu);  // 006F3558 push 0x81B38C
    c.ecx = c.esp + 0x1Cu;  // 006F355D lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x006F3566);  // 006F3561 call 0x0011EB50
    c.ecx = c.esp + 0x18u;  // 006F3566 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 006F356A push ecx
    W32(c.esp + 0x14u, 0x1u);  // 006F356B mov dword ptr [esp+0x14], 0x01
    CallAt(c, R32(0x922308u), 0x006F3579);  // 006F3573 call [0x00922308]
    c.esp = c.esp + 0x4u;  // 006F3579 add esp, 0x04
    c.ecx = c.esp + 0x18u;  // 006F357C lea ecx, [esp+0x18]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 006F3580 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006F358D);  // 006F3588 call 0x0011D640
    Push(c, 0x81B368u);  // 006F358D push 0x81B368
    Push(c, c.ecx);  // 006F3592 push ecx
    c.eax = c.esp;  // 006F3593 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 006F3595 mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 006F3599 mov [eax], esi
    CallAt(c, 0x0011E750, 0x006F35A0);  // 006F359B call 0x0011E750
    Push(c, 0x0u);  // 006F35A0 push 0x00
    CallAt(c, R32(0x92230Cu), 0x006F35A8);  // 006F35A2 call [0x0092230C]
    Push(c, 0x3DCCCCCDu);  // 006F35A8 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x006F35B2);  // 006F35AD call 0x0011E4F0
    c.esp = c.esp + 0x10u;  // 006F35B2 add esp, 0x10
    Push(c, 0x81B350u);  // 006F35B5 push 0x81B350
    c.ecx = c.esp + 0x1Cu;  // 006F35BA lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x006F35C3);  // 006F35BE call 0x0011EB50
    c.edx = c.esp + 0x18u;  // 006F35C3 lea edx, [esp+0x18]
    Push(c, c.edx);  // 006F35C7 push edx
    W32(c.esp + 0x14u, 0x2u);  // 006F35C8 mov dword ptr [esp+0x14], 0x02
    CallAt(c, R32(0x922308u), 0x006F35D6);  // 006F35D0 call [0x00922308]
    c.esp = c.esp + 0x4u;  // 006F35D6 add esp, 0x04
    c.ecx = c.esp + 0x18u;  // 006F35D9 lea ecx, [esp+0x18]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 006F35DD mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006F35EA);  // 006F35E5 call 0x0011D640
    Push(c, 0x41200000u);  // 006F35EA push 0x41200000
    CallAt(c, 0x0011E4F0, 0x006F35F4);  // 006F35EF call 0x0011E4F0
    Push(c, 0x0u);  // 006F35F4 push 0x00
    CallAt(c, R32(0x92230Cu), 0x006F35FC);  // 006F35F6 call [0x0092230C]
    Push(c, 0x3DCCCCCDu);  // 006F35FC push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x006F3606);  // 006F3601 call 0x0011E4F0
    c.eax = R32(0x921FDCu);  // 006F3606 mov eax, [0x00921FDC]
    c.esp = c.esp + 0xCu;  // 006F360B add esp, 0x0C
    if (c.eax != 0) {  // 006F3610 jz 0x006F3617
        c.eax = c.eax + 0x4u;  // 006F3612 add eax, 0x04
        goto loc_006F3619;  // 006F3615 jmp 0x006F3619
    }
    c.eax = 0u;  // 006F3617 xor eax, eax
loc_006F3619:
    c.esi = R32(c.eax);  // 006F3619 mov esi, [eax]
    Push(c, 0xCu);  // 006F361B push 0x0C
    CallAt(c, R32(0x922928u), 0x006F3623);  // 006F361D call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006F3623 add esp, 0x04
    if (c.eax != 0) {  // 006F3628 jz 0x006F363C
        W32(c.eax, 0x7F5BA0u);  // 006F362A mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6EF130u);  // 006F3630 mov dword ptr [eax+0x04], 0x6EF130
        W32(c.eax + 0x8u, c.esi);  // 006F3637 mov [eax+0x08], esi
        goto loc_006F363E;  // 006F363A jmp 0x006F363E
    }
    c.eax = 0u;  // 006F363C xor eax, eax
loc_006F363E:
    Push(c, 0x0u);  // 006F363E push 0x00
    Push(c, c.eax);  // 006F3640 push eax
    Push(c, c.esi);  // 006F3641 push esi
    Push(c, 0x0u);  // 006F3642 push 0x00
    Push(c, 0x0u);  // 006F3644 push 0x00
    Push(c, 0x0u);  // 006F3646 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006F364E);  // 006F3648 call [0x0092216C]
    c.ecx = R32(c.esp + 0x20u);  // 006F364E mov ecx, [esp+0x20]
    c.esp = c.esp + 0x18u;  // 006F3652 add esp, 0x18
    W32(c.fs_base, c.ecx);  // 006F3655 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 006F365C pop esi
    c.esp = c.esp + 0x10u;  // 006F365D add esp, 0x10
    return Ret(c);  // 006F3660 ret
}

// BroLvl_mons1_Spawn_RandomIntRange_script_origin_6FFE60 (006FFE60): calls the script interface's GScr_Spawn ("script_origin"), the script interface's Scr_RandomIntRange (3 times), the script interface's ScrEnt_SetOrigin, the script interface's Scr_RandomFloat, Scr_Wait, StringMap_Index_PROLOGUE_461120, the script interface's GScr_PlaySound, the script interface's GScr_Delete; in an SEH frame, its script strings released (the same code as BroLvl_prologue_Spawn_RandomIntRange_script_origin, 0x00447B10, of PROLOGUE)
void BroLvl_mons1_Spawn_RandomIntRange_script_origin_6FFE60(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 006FFE60 push 0xFFFFFFFF
    Push(c, 0x3623CCu);  // 006FFE62 push 0x3623CC
    c.eax = R32(c.fs_base);  // 006FFE67 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006FFE6D push eax
    W32(c.fs_base, c.esp);  // 006FFE6E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 006FFE75 sub esp, 0x10
    Push(c, c.ebx);  // 006FFE78 push ebx
    Push(c, c.ebp);  // 006FFE79 push ebp
    Push(c, c.esi);  // 006FFE7A push esi
    Push(c, c.edi);  // 006FFE7B push edi
    Push(c, 0x83AB88u);  // 006FFE7C push 0x83AB88
    c.ecx = c.esp + 0x14u;  // 006FFE81 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006FFE8A);  // 006FFE85 call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 006FFE8A xorps xmm0, xmm0
    Push(c, 0x0u);  // 006FFE8D push 0x00
    c.eax = c.esp + 0x18u;  // 006FFE8F lea eax, [esp+0x18]
    Push(c, c.eax);  // 006FFE93 push eax
    c.ecx = c.esp + 0x18u;  // 006FFE94 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 006FFE98 push ecx
    W32(c.esp + 0x34u, 0x0u);  // 006FFE99 mov dword ptr [esp+0x34], 0x00
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 006FFEA1 movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 006FFEA7 movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 006FFEAD movss [esp+0x28], xmm0
    CallAt(c, R32(0x9222F0u), 0x006FFEB9);  // 006FFEB3 call [0x009222F0]
    c.esp = c.esp + 0xCu;  // 006FFEB9 add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 006FFEBC lea ecx, [esp+0x10]
    c.esi = c.eax;  // 006FFEC0 mov esi, eax
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 006FFEC2 mov dword ptr [esp+0x28], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006FFECF);  // 006FFECA call 0x0011D640
    c.eax = R32(c.esp + 0x50u);  // 006FFECF mov eax, [esp+0x50]
    ua = c.eax;
    c.ebx = uint32_t(sse_cvtt(F(c.esp + 0x38u)));  // 006FFED5 cvttss2si ebx, [esp+0x38]
    c.ebp = uint32_t(sse_cvtt(F(c.esp + 0x44u)));  // 006FFEDB cvttss2si ebp, [esp+0x44]
    if (ua == 0) goto loc_006FFFAD;  // 006FFEE1 jz 0x006FFFAD
    c.edx = R32(c.esp + 0x54u);  // 006FFEE7 mov edx, [esp+0x54]
    W32(c.esp + 0x50u, c.edx);  // 006FFEEB mov [esp+0x50], edx
loc_006FFEF0:
    Push(c, c.ebp);  // 006FFEF0 push ebp
    Push(c, c.ebx);  // 006FFEF1 push ebx
    CallAt(c, R32(0x922234u), 0x006FFEF8);  // 006FFEF2 call [0x00922234]
    c.edi = c.eax;  // 006FFEF8 mov edi, eax
    c.eax = uint32_t(sse_cvtt(F(c.esp + 0x50u)));  // 006FFEFA cvttss2si eax, [esp+0x50]
    Push(c, c.eax);  // 006FFF00 push eax
    c.eax = uint32_t(sse_cvtt(F(c.esp + 0x48u)));  // 006FFF01 cvttss2si eax, [esp+0x48]
    Push(c, c.eax);  // 006FFF07 push eax
    CallAt(c, R32(0x922234u), 0x006FFF0E);  // 006FFF08 call [0x00922234]
    c.xmm[0].f[0] = float(int32_t(c.edi));  // 006FFF0E cvtsi2ss xmm0, edi
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 006FFF12 movss [esp+0x24], xmm0
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 006FFF18 cvtsi2ss xmm0, eax
    c.eax = uint32_t(sse_cvtt(F(c.esp + 0x5Cu)));  // 006FFF1C cvttss2si eax, [esp+0x5C]
    Push(c, c.eax);  // 006FFF22 push eax
    c.eax = uint32_t(sse_cvtt(F(c.esp + 0x54u)));  // 006FFF23 cvttss2si eax, [esp+0x54]
    Push(c, c.eax);  // 006FFF29 push eax
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 006FFF2A movss [esp+0x30], xmm0
    CallAt(c, R32(0x922234u), 0x006FFF36);  // 006FFF30 call [0x00922234]
    c.ecx = R32(c.esp + 0x2Cu);  // 006FFF36 mov ecx, [esp+0x2C]
    c.edx = R32(c.esp + 0x30u);  // 006FFF3A mov edx, [esp+0x30]
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 006FFF3E cvtsi2ss xmm0, eax
    c.esp = c.esp + 0xCu;  // 006FFF42 add esp, 0x0C
    c.eax = c.esp;  // 006FFF45 mov eax, esp
    W32(c.eax, c.ecx);  // 006FFF47 mov [eax], ecx
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 006FFF49 movss [esp+0x28], xmm0
    c.ecx = R32(c.esp + 0x28u);  // 006FFF4F mov ecx, [esp+0x28]
    W32(c.eax + 0x4u, c.edx);  // 006FFF53 mov [eax+0x04], edx
    Push(c, c.esi);  // 006FFF56 push esi
    W32(c.eax + 0x8u, c.ecx);  // 006FFF57 mov [eax+0x08], ecx
    CallAt(c, R32(0x922B24u), 0x006FFF60);  // 006FFF5A call [0x00922B24]
    c.edx = R32(c.esp + 0x68u);  // 006FFF60 mov edx, [esp+0x68]
    Push(c, c.edx);  // 006FFF64 push edx
    CallAt(c, R32(0x922230u), 0x006FFF6B);  // 006FFF65 call [0x00922230]
    x87_push(c, double(F(c.esp + 0x64u)));  // 006FFF6B fld [esp+0x64]
    { double s = ST(c, 1); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s)); }  // 006FFF6F fadd st0, st1
    c.esp = c.esp + 0x10u;  // 006FFF71 add esp, 0x10
    FstpF(c, c.esp);  // 006FFF74 fstp [esp]
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 006FFF77 fstp st0
    CallAt(c, 0x0011E4F0, 0x006FFF7E);  // 006FFF79 call 0x0011E4F0
    c.ecx = R32(0x921FDCu);  // 006FFF7E mov ecx, [0x00921FDC]
    c.esp = c.esp + 0x4u;  // 006FFF84 add esp, 0x04
    c.eax = c.esp + 0x34u;  // 006FFF87 lea eax, [esp+0x34]
    Push(c, c.eax);  // 006FFF8B push eax
    c.ecx = c.ecx + 0x57Cu;  // 006FFF8C add ecx, 0x57C
    CallAt(c, 0x00461120, 0x006FFF97);  // 006FFF92 call 0x00461120
    Push(c, 0x0u);  // 006FFF97 push 0x00
    Push(c, 0x0u);  // 006FFF99 push 0x00
    Push(c, 0x0u);  // 006FFF9B push 0x00
    Push(c, c.eax);  // 006FFF9D push eax
    Push(c, c.esi);  // 006FFF9E push esi
    CallAt(c, R32(0x9221DCu), 0x006FFFA5);  // 006FFF9F call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 006FFFA5 add esp, 0x14
    goto loc_006FFEF0;  // 006FFFA8 jmp 0x006FFEF0
loc_006FFFAD:
    Push(c, c.esi);  // 006FFFAD push esi
    CallAt(c, R32(0x922540u), 0x006FFFB4);  // 006FFFAE call [0x00922540]
    c.ecx = R32(c.esp + 0x24u);  // 006FFFB4 mov ecx, [esp+0x24]
    c.esp = c.esp + 0x4u;  // 006FFFB8 add esp, 0x04
    c.edi = Pop(c);  // 006FFFBB pop edi
    c.esi = Pop(c);  // 006FFFBC pop esi
    c.ebp = Pop(c);  // 006FFFBD pop ebp
    W32(c.fs_base, c.ecx);  // 006FFFBE mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006FFFC5 pop ebx
    c.esp = c.esp + 0x1Cu;  // 006FFFC6 add esp, 0x1C
    return Ret(c);  // 006FFFC9 ret
}

// BroLvl_mons1_ScrEnt_GetAnimname_HashScriptString (007086D0): calls ScrCall_ScrEnt_GetAnimname, Scr_HashScriptString, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_GetOrigin, the script interface's GScr_AnimScriptedNoNotify, Scr_WaitTill; in an SEH frame, its script strings released
void BroLvl_mons1_ScrEnt_GetAnimname_HashScriptString(X86Context& c) {
    Push(c, c.ebp);  // 007086D0 push ebp
    c.ebp = c.esp;  // 007086D1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF8u;  // 007086D3 and esp, 0xFFFFFFF8
    Push(c, 0xFFFFFFFFu);  // 007086D6 push 0xFFFFFFFF
    Push(c, 0x3629A4u);  // 007086D8 push 0x3629A4
    c.eax = R32(c.fs_base);  // 007086DD mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 007086E3 push eax
    W32(c.fs_base, c.esp);  // 007086E4 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x58u;  // 007086EB sub esp, 0x58
    Push(c, c.ebx);  // 007086EE push ebx
    Push(c, c.esi);  // 007086EF push esi
    c.esi = R32(c.ebp + 0x8u);  // 007086F0 mov esi, [ebp+0x08]
    Push(c, c.edi);  // 007086F3 push edi
    W32(c.esp + 0x10u, 0x995DD736u);  // 007086F4 mov dword ptr [esp+0x10], 0x995DD736
    c.ebx = 0x54E3B2B6u;  // 007086FC mov ebx, 0x54E3B2B6
loc_00708701:
    c.eax = c.esp + 0x14u;  // 00708701 lea eax, [esp+0x14]
    Push(c, c.eax);  // 00708705 push eax
    c.ecx = c.ebp + 0x8u;  // 00708706 lea ecx, [ebp+0x08]
    CallAt(c, 0x0011A170, 0x0070870E);  // 00708709 call 0x0011A170
    Push(c, c.eax);  // 0070870E push eax
    c.ecx = c.esp + 0x1Cu;  // 0070870F lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00708713 push ecx
    W32(c.esp + 0x74u, 0x0u);  // 00708714 mov dword ptr [esp+0x74], 0x00
    CallAt(c, 0x0011D8B0, 0x00708721);  // 0070871C call 0x0011D8B0
    c.ecx = R32(0x921FDCu);  // 00708721 mov ecx, [0x00921FDC]
    c.esp = c.esp + 0x8u;  // 00708727 add esp, 0x08
    Push(c, c.eax);  // 0070872A push eax
    c.ecx = c.ecx + 0x19Cu;  // 0070872B add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x00708736);  // 00708731 call 0x004641E0
    c.edi = c.eax;  // 00708736 mov edi, eax
    c.edx = c.esp + 0x10u;  // 00708738 lea edx, [esp+0x10]
    Push(c, c.edx);  // 0070873C push edx
    c.eax = c.esp + 0x10u;  // 0070873D lea eax, [esp+0x10]
    Push(c, c.eax);  // 00708741 push eax
    c.ecx = c.edi;  // 00708742 mov ecx, edi
    CallAt(c, 0x0045E6D0, 0x00708749);  // 00708744 call 0x0045E6D0
    c.ecx = R32(c.edi + 0x8u);  // 00708749 mov ecx, [edi+0x08]
    c.eax = R32(c.esp + 0xCu);  // 0070874C mov eax, [esp+0x0C]
    if (c.eax == c.ecx) {  // 00708752 jnz 0x0070877B
        c.ecx = c.esp + 0x20u;  // 00708754 lea ecx, [esp+0x20]
        Push(c, c.ecx);  // 00708758 push ecx
        c.edx = c.esp + 0x2Cu;  // 00708759 lea edx, [esp+0x2C]
        Push(c, c.edx);  // 0070875D push edx
        c.ecx = c.edi;  // 0070875E mov ecx, edi
        W32(c.esp + 0x28u, 0x995DD736u);  // 00708760 mov dword ptr [esp+0x28], 0x995DD736
        W32(c.esp + 0x2Cu, 0x0u);  // 00708768 mov dword ptr [esp+0x2C], 0x00
        CallAt(c, 0x004608A0, 0x00708775);  // 00708770 call 0x004608A0
        c.eax = R32(c.eax);  // 00708775 mov eax, [eax]
        W32(c.esp + 0xCu, c.eax);  // 00708777 mov [esp+0x0C], eax
    }
    c.edi = R32(c.eax + 0xCu);  // 0070877B mov edi, [eax+0x0C]
    c.eax = c.esp + 0x48u;  // 0070877E lea eax, [esp+0x48]
    Push(c, c.esi);  // 00708782 push esi
    Push(c, c.eax);  // 00708783 push eax
    CallAt(c, R32(0x922BA0u), 0x0070878A);  // 00708784 call [0x00922BA0]
    c.ecx = R32(c.eax);  // 0070878A mov ecx, [eax]
    W32(c.esp + 0x38u, c.ecx);  // 0070878C mov [esp+0x38], ecx
    c.edx = R32(c.eax + 0x4u);  // 00708790 mov edx, [eax+0x04]
    W32(c.esp + 0x3Cu, c.edx);  // 00708793 mov [esp+0x3C], edx
    c.eax = R32(c.eax + 0x8u);  // 00708797 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x5Cu;  // 0070879A lea ecx, [esp+0x5C]
    Push(c, c.esi);  // 0070879E push esi
    Push(c, c.ecx);  // 0070879F push ecx
    W32(c.esp + 0x48u, c.eax);  // 007087A0 mov [esp+0x48], eax
    CallAt(c, R32(0x922B20u), 0x007087AA);  // 007087A4 call [0x00922B20]
    c.edx = R32(c.eax);  // 007087AA mov edx, [eax]
    W32(c.esp + 0x4Cu, c.edx);  // 007087AC mov [esp+0x4C], edx
    c.ecx = R32(c.eax + 0x4u);  // 007087B0 mov ecx, [eax+0x04]
    W32(c.esp + 0x50u, c.ecx);  // 007087B3 mov [esp+0x50], ecx
    c.edx = R32(c.eax + 0x8u);  // 007087B7 mov edx, [eax+0x08]
    Push(c, c.edi);  // 007087BA push edi
    c.eax = c.esp + 0x44u;  // 007087BB lea eax, [esp+0x44]
    Push(c, c.eax);  // 007087BF push eax
    c.ecx = c.esp + 0x54u;  // 007087C0 lea ecx, [esp+0x54]
    Push(c, c.ecx);  // 007087C4 push ecx
    Push(c, 0x54E3B2B6u);  // 007087C5 push 0x54E3B2B6
    Push(c, c.esi);  // 007087CA push esi
    W32(c.esp + 0x68u, c.edx);  // 007087CB mov [esp+0x68], edx
    CallAt(c, R32(0x9224C0u), 0x007087D5);  // 007087CF call [0x009224C0]
    c.esp = c.esp + 0x24u;  // 007087D5 add esp, 0x24
    c.ecx = c.esp + 0x14u;  // 007087D8 lea ecx, [esp+0x14]
    W32(c.esp + 0x6Cu, 0xFFFFFFFFu);  // 007087DC mov dword ptr [esp+0x6C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x007087E9);  // 007087E4 call 0x0011D640
    Push(c, c.ebx);  // 007087E9 push ebx
    Push(c, c.ecx);  // 007087EA push ecx
    c.eax = c.esp;  // 007087EB mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 007087ED mov [esp+0x24], esp
    W32(c.eax, c.esi);  // 007087F1 mov [eax], esi
    CallAt(c, 0x0011E570, 0x007087F8);  // 007087F3 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 007087F8 add esp, 0x08
    goto loc_00708701;  // 007087FB jmp 0x00708701
}

// BroLvl_mons1_ScrEnt_GetAnimname_HashScriptString_708800 (00708800): calls ScrCall_ScrEnt_GetAnimname, Scr_HashScriptString, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_GetOrigin, the script interface's GScr_AnimScriptedNoNotify, Scr_WaitTill; in an SEH frame, its script strings released (the same code as BroLvl_mons1_ScrEnt_GetAnimname_HashScriptString, 0x007086D0, of MONS1)
void BroLvl_mons1_ScrEnt_GetAnimname_HashScriptString_708800(X86Context& c) {
    Push(c, c.ebp);  // 00708800 push ebp
    c.ebp = c.esp;  // 00708801 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF8u;  // 00708803 and esp, 0xFFFFFFF8
    Push(c, 0xFFFFFFFFu);  // 00708806 push 0xFFFFFFFF
    Push(c, 0x3629B6u);  // 00708808 push 0x3629B6
    c.eax = R32(c.fs_base);  // 0070880D mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00708813 push eax
    W32(c.fs_base, c.esp);  // 00708814 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x58u;  // 0070881B sub esp, 0x58
    Push(c, c.ebx);  // 0070881E push ebx
    Push(c, c.esi);  // 0070881F push esi
    c.esi = R32(c.ebp + 0x8u);  // 00708820 mov esi, [ebp+0x08]
    Push(c, c.edi);  // 00708823 push edi
    W32(c.esp + 0x10u, 0x995DD735u);  // 00708824 mov dword ptr [esp+0x10], 0x995DD735
    c.ebx = 0x54E3B2B6u;  // 0070882C mov ebx, 0x54E3B2B6
loc_00708831:
    c.eax = c.esp + 0x14u;  // 00708831 lea eax, [esp+0x14]
    Push(c, c.eax);  // 00708835 push eax
    c.ecx = c.ebp + 0x8u;  // 00708836 lea ecx, [ebp+0x08]
    CallAt(c, 0x0011A170, 0x0070883E);  // 00708839 call 0x0011A170
    Push(c, c.eax);  // 0070883E push eax
    c.ecx = c.esp + 0x1Cu;  // 0070883F lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00708843 push ecx
    W32(c.esp + 0x74u, 0x0u);  // 00708844 mov dword ptr [esp+0x74], 0x00
    CallAt(c, 0x0011D8B0, 0x00708851);  // 0070884C call 0x0011D8B0
    c.ecx = R32(0x921FDCu);  // 00708851 mov ecx, [0x00921FDC]
    c.esp = c.esp + 0x8u;  // 00708857 add esp, 0x08
    Push(c, c.eax);  // 0070885A push eax
    c.ecx = c.ecx + 0x19Cu;  // 0070885B add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x00708866);  // 00708861 call 0x004641E0
    c.edi = c.eax;  // 00708866 mov edi, eax
    c.edx = c.esp + 0x10u;  // 00708868 lea edx, [esp+0x10]
    Push(c, c.edx);  // 0070886C push edx
    c.eax = c.esp + 0x10u;  // 0070886D lea eax, [esp+0x10]
    Push(c, c.eax);  // 00708871 push eax
    c.ecx = c.edi;  // 00708872 mov ecx, edi
    CallAt(c, 0x0045E6D0, 0x00708879);  // 00708874 call 0x0045E6D0
    c.ecx = R32(c.edi + 0x8u);  // 00708879 mov ecx, [edi+0x08]
    c.eax = R32(c.esp + 0xCu);  // 0070887C mov eax, [esp+0x0C]
    if (c.eax == c.ecx) {  // 00708882 jnz 0x007088AB
        c.ecx = c.esp + 0x20u;  // 00708884 lea ecx, [esp+0x20]
        Push(c, c.ecx);  // 00708888 push ecx
        c.edx = c.esp + 0x2Cu;  // 00708889 lea edx, [esp+0x2C]
        Push(c, c.edx);  // 0070888D push edx
        c.ecx = c.edi;  // 0070888E mov ecx, edi
        W32(c.esp + 0x28u, 0x995DD735u);  // 00708890 mov dword ptr [esp+0x28], 0x995DD735
        W32(c.esp + 0x2Cu, 0x0u);  // 00708898 mov dword ptr [esp+0x2C], 0x00
        CallAt(c, 0x004608A0, 0x007088A5);  // 007088A0 call 0x004608A0
        c.eax = R32(c.eax);  // 007088A5 mov eax, [eax]
        W32(c.esp + 0xCu, c.eax);  // 007088A7 mov [esp+0x0C], eax
    }
    c.edi = R32(c.eax + 0xCu);  // 007088AB mov edi, [eax+0x0C]
    c.eax = c.esp + 0x48u;  // 007088AE lea eax, [esp+0x48]
    Push(c, c.esi);  // 007088B2 push esi
    Push(c, c.eax);  // 007088B3 push eax
    CallAt(c, R32(0x922BA0u), 0x007088BA);  // 007088B4 call [0x00922BA0]
    c.ecx = R32(c.eax);  // 007088BA mov ecx, [eax]
    W32(c.esp + 0x38u, c.ecx);  // 007088BC mov [esp+0x38], ecx
    c.edx = R32(c.eax + 0x4u);  // 007088C0 mov edx, [eax+0x04]
    W32(c.esp + 0x3Cu, c.edx);  // 007088C3 mov [esp+0x3C], edx
    c.eax = R32(c.eax + 0x8u);  // 007088C7 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x5Cu;  // 007088CA lea ecx, [esp+0x5C]
    Push(c, c.esi);  // 007088CE push esi
    Push(c, c.ecx);  // 007088CF push ecx
    W32(c.esp + 0x48u, c.eax);  // 007088D0 mov [esp+0x48], eax
    CallAt(c, R32(0x922B20u), 0x007088DA);  // 007088D4 call [0x00922B20]
    c.edx = R32(c.eax);  // 007088DA mov edx, [eax]
    W32(c.esp + 0x4Cu, c.edx);  // 007088DC mov [esp+0x4C], edx
    c.ecx = R32(c.eax + 0x4u);  // 007088E0 mov ecx, [eax+0x04]
    W32(c.esp + 0x50u, c.ecx);  // 007088E3 mov [esp+0x50], ecx
    c.edx = R32(c.eax + 0x8u);  // 007088E7 mov edx, [eax+0x08]
    Push(c, c.edi);  // 007088EA push edi
    c.eax = c.esp + 0x44u;  // 007088EB lea eax, [esp+0x44]
    Push(c, c.eax);  // 007088EF push eax
    c.ecx = c.esp + 0x54u;  // 007088F0 lea ecx, [esp+0x54]
    Push(c, c.ecx);  // 007088F4 push ecx
    Push(c, 0x54E3B2B6u);  // 007088F5 push 0x54E3B2B6
    Push(c, c.esi);  // 007088FA push esi
    W32(c.esp + 0x68u, c.edx);  // 007088FB mov [esp+0x68], edx
    CallAt(c, R32(0x9224C0u), 0x00708905);  // 007088FF call [0x009224C0]
    c.esp = c.esp + 0x24u;  // 00708905 add esp, 0x24
    c.ecx = c.esp + 0x14u;  // 00708908 lea ecx, [esp+0x14]
    W32(c.esp + 0x6Cu, 0xFFFFFFFFu);  // 0070890C mov dword ptr [esp+0x6C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00708919);  // 00708914 call 0x0011D640
    Push(c, c.ebx);  // 00708919 push ebx
    Push(c, c.ecx);  // 0070891A push ecx
    c.eax = c.esp;  // 0070891B mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 0070891D mov [esp+0x24], esp
    W32(c.eax, c.esi);  // 00708921 mov [eax], esi
    CallAt(c, 0x0011E570, 0x00708928);  // 00708923 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00708928 add esp, 0x08
    goto loc_00708831;  // 0070892B jmp 0x00708831
}

// BroLvl_mons1_ScrEnt_GetAnimname_HashScriptString_708930 (00708930): calls ScrCall_ScrEnt_GetAnimname, Scr_HashScriptString, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_GetOrigin, the script interface's GScr_AnimScriptedNoNotify, Scr_WaitTill; in an SEH frame, its script strings released (the same code as BroLvl_mons1_ScrEnt_GetAnimname_HashScriptString, 0x007086D0, of MONS1)
void BroLvl_mons1_ScrEnt_GetAnimname_HashScriptString_708930(X86Context& c) {
    Push(c, c.ebp);  // 00708930 push ebp
    c.ebp = c.esp;  // 00708931 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF8u;  // 00708933 and esp, 0xFFFFFFF8
    Push(c, 0xFFFFFFFFu);  // 00708936 push 0xFFFFFFFF
    Push(c, 0x3629C8u);  // 00708938 push 0x3629C8
    c.eax = R32(c.fs_base);  // 0070893D mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00708943 push eax
    W32(c.fs_base, c.esp);  // 00708944 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x58u;  // 0070894B sub esp, 0x58
    Push(c, c.ebx);  // 0070894E push ebx
    Push(c, c.esi);  // 0070894F push esi
    c.esi = R32(c.ebp + 0x8u);  // 00708950 mov esi, [ebp+0x08]
    Push(c, c.edi);  // 00708953 push edi
    W32(c.esp + 0x10u, 0x46F56557u);  // 00708954 mov dword ptr [esp+0x10], 0x46F56557
    c.ebx = 0x54E3B2B6u;  // 0070895C mov ebx, 0x54E3B2B6
loc_00708961:
    c.eax = c.esp + 0x14u;  // 00708961 lea eax, [esp+0x14]
    Push(c, c.eax);  // 00708965 push eax
    c.ecx = c.ebp + 0x8u;  // 00708966 lea ecx, [ebp+0x08]
    CallAt(c, 0x0011A170, 0x0070896E);  // 00708969 call 0x0011A170
    Push(c, c.eax);  // 0070896E push eax
    c.ecx = c.esp + 0x1Cu;  // 0070896F lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00708973 push ecx
    W32(c.esp + 0x74u, 0x0u);  // 00708974 mov dword ptr [esp+0x74], 0x00
    CallAt(c, 0x0011D8B0, 0x00708981);  // 0070897C call 0x0011D8B0
    c.ecx = R32(0x921FDCu);  // 00708981 mov ecx, [0x00921FDC]
    c.esp = c.esp + 0x8u;  // 00708987 add esp, 0x08
    Push(c, c.eax);  // 0070898A push eax
    c.ecx = c.ecx + 0x19Cu;  // 0070898B add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x00708996);  // 00708991 call 0x004641E0
    c.edi = c.eax;  // 00708996 mov edi, eax
    c.edx = c.esp + 0x10u;  // 00708998 lea edx, [esp+0x10]
    Push(c, c.edx);  // 0070899C push edx
    c.eax = c.esp + 0x10u;  // 0070899D lea eax, [esp+0x10]
    Push(c, c.eax);  // 007089A1 push eax
    c.ecx = c.edi;  // 007089A2 mov ecx, edi
    CallAt(c, 0x0045E6D0, 0x007089A9);  // 007089A4 call 0x0045E6D0
    c.ecx = R32(c.edi + 0x8u);  // 007089A9 mov ecx, [edi+0x08]
    c.eax = R32(c.esp + 0xCu);  // 007089AC mov eax, [esp+0x0C]
    if (c.eax == c.ecx) {  // 007089B2 jnz 0x007089DB
        c.ecx = c.esp + 0x20u;  // 007089B4 lea ecx, [esp+0x20]
        Push(c, c.ecx);  // 007089B8 push ecx
        c.edx = c.esp + 0x2Cu;  // 007089B9 lea edx, [esp+0x2C]
        Push(c, c.edx);  // 007089BD push edx
        c.ecx = c.edi;  // 007089BE mov ecx, edi
        W32(c.esp + 0x28u, 0x46F56557u);  // 007089C0 mov dword ptr [esp+0x28], 0x46F56557
        W32(c.esp + 0x2Cu, 0x0u);  // 007089C8 mov dword ptr [esp+0x2C], 0x00
        CallAt(c, 0x004608A0, 0x007089D5);  // 007089D0 call 0x004608A0
        c.eax = R32(c.eax);  // 007089D5 mov eax, [eax]
        W32(c.esp + 0xCu, c.eax);  // 007089D7 mov [esp+0x0C], eax
    }
    c.edi = R32(c.eax + 0xCu);  // 007089DB mov edi, [eax+0x0C]
    c.eax = c.esp + 0x48u;  // 007089DE lea eax, [esp+0x48]
    Push(c, c.esi);  // 007089E2 push esi
    Push(c, c.eax);  // 007089E3 push eax
    CallAt(c, R32(0x922BA0u), 0x007089EA);  // 007089E4 call [0x00922BA0]
    c.ecx = R32(c.eax);  // 007089EA mov ecx, [eax]
    W32(c.esp + 0x38u, c.ecx);  // 007089EC mov [esp+0x38], ecx
    c.edx = R32(c.eax + 0x4u);  // 007089F0 mov edx, [eax+0x04]
    W32(c.esp + 0x3Cu, c.edx);  // 007089F3 mov [esp+0x3C], edx
    c.eax = R32(c.eax + 0x8u);  // 007089F7 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x5Cu;  // 007089FA lea ecx, [esp+0x5C]
    Push(c, c.esi);  // 007089FE push esi
    Push(c, c.ecx);  // 007089FF push ecx
    W32(c.esp + 0x48u, c.eax);  // 00708A00 mov [esp+0x48], eax
    CallAt(c, R32(0x922B20u), 0x00708A0A);  // 00708A04 call [0x00922B20]
    c.edx = R32(c.eax);  // 00708A0A mov edx, [eax]
    W32(c.esp + 0x4Cu, c.edx);  // 00708A0C mov [esp+0x4C], edx
    c.ecx = R32(c.eax + 0x4u);  // 00708A10 mov ecx, [eax+0x04]
    W32(c.esp + 0x50u, c.ecx);  // 00708A13 mov [esp+0x50], ecx
    c.edx = R32(c.eax + 0x8u);  // 00708A17 mov edx, [eax+0x08]
    Push(c, c.edi);  // 00708A1A push edi
    c.eax = c.esp + 0x44u;  // 00708A1B lea eax, [esp+0x44]
    Push(c, c.eax);  // 00708A1F push eax
    c.ecx = c.esp + 0x54u;  // 00708A20 lea ecx, [esp+0x54]
    Push(c, c.ecx);  // 00708A24 push ecx
    Push(c, 0x54E3B2B6u);  // 00708A25 push 0x54E3B2B6
    Push(c, c.esi);  // 00708A2A push esi
    W32(c.esp + 0x68u, c.edx);  // 00708A2B mov [esp+0x68], edx
    CallAt(c, R32(0x9224C0u), 0x00708A35);  // 00708A2F call [0x009224C0]
    c.esp = c.esp + 0x24u;  // 00708A35 add esp, 0x24
    c.ecx = c.esp + 0x14u;  // 00708A38 lea ecx, [esp+0x14]
    W32(c.esp + 0x6Cu, 0xFFFFFFFFu);  // 00708A3C mov dword ptr [esp+0x6C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00708A49);  // 00708A44 call 0x0011D640
    Push(c, c.ebx);  // 00708A49 push ebx
    Push(c, c.ecx);  // 00708A4A push ecx
    c.eax = c.esp;  // 00708A4B mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 00708A4D mov [esp+0x24], esp
    W32(c.eax, c.esi);  // 00708A51 mov [eax], esi
    CallAt(c, 0x0011E570, 0x00708A58);  // 00708A53 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00708A58 add esp, 0x08
    goto loc_00708961;  // 00708A5B jmp 0x00708961
}

// BroLvl_mons1_Event3AiTrig5 (00725090): calls the script interface's GScr_GetEntArray ("event3_ai_trig5", "trigger"), ScrWait_NotifyName, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetEntArray ("event3_ai_trig5_delete", "trigger"), ScrWait_NotifyName; sets to 1 the bytes +0x34, +0x30, +0x30 of an object it holds (the level object for a notify); threads of BroLvl_mons1_PanzerTrigger; in an SEH frame, its script strings released
void BroLvl_mons1_Event3AiTrig5(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00725090 push 0xFFFFFFFF
    Push(c, 0x363F5Bu);  // 00725092 push 0x363F5B
    c.eax = R32(c.fs_base);  // 00725097 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0072509D push eax
    W32(c.fs_base, c.esp);  // 0072509E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x20u;  // 007250A5 sub esp, 0x20
    Push(c, c.esi);  // 007250A8 push esi
    c.esi = 0u;  // 007250A9 xor esi, esi
    Push(c, c.edi);  // 007250AB push edi
    W32(c.esp + 0x10u, c.esi);  // 007250AC mov [esp+0x10], esi
    W32(c.esp + 0x14u, c.esi);  // 007250B0 mov [esp+0x14], esi
    W32(c.esp + 0x18u, c.esi);  // 007250B4 mov [esp+0x18], esi
    W32(c.esp + 0x30u, c.esi);  // 007250B8 mov [esp+0x30], esi
    W32(c.esp + 0x1Cu, c.esi);  // 007250BC mov [esp+0x1C], esi
    W32(c.esp + 0x20u, c.esi);  // 007250C0 mov [esp+0x20], esi
    W32(c.esp + 0x24u, c.esi);  // 007250C4 mov [esp+0x24], esi
    Push(c, 0x81CCD8u);  // 007250C8 push 0x81CCD8
    c.ecx = c.esp + 0xCu;  // 007250CD lea ecx, [esp+0x0C]
    W8(c.esp + 0x34u, uint8_t(0x1u));  // 007250D1 mov byte ptr [esp+0x34], 0x01
    CallAt(c, 0x0011EB50, 0x007250DB);  // 007250D6 call 0x0011EB50
    Push(c, 0x83AA58u);  // 007250DB push 0x83AA58
    Push(c, c.ecx);  // 007250E0 push ecx
    W32(c.esp + 0x14u, c.esp);  // 007250E1 mov [esp+0x14], esp
    c.edi = c.esp;  // 007250E5 mov edi, esp
    Push(c, c.esi);  // 007250E7 push esi
    Push(c, c.esi);  // 007250E8 push esi
    Push(c, c.esi);  // 007250E9 push esi
    c.eax = c.esp + 0x1Cu;  // 007250EA lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 007250EE push 0xD786B4C
    Push(c, c.eax);  // 007250F3 push eax
    W8(c.esp + 0x4Cu, uint8_t(0x2u));  // 007250F4 mov byte ptr [esp+0x4C], 0x02
    CallAt(c, R32(0x9221C4u), 0x007250FF);  // 007250F9 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 007250FF add esp, 0x14
    W32(c.edi, c.eax);  // 00725102 mov [edi], eax
    CallAt(c, 0x0011E750, 0x00725109);  // 00725104 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 00725109 add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 0072510C lea ecx, [esp+0x08]
    W8(c.esp + 0x30u, uint8_t(0x1u));  // 00725110 mov byte ptr [esp+0x30], 0x01
    CallAt(c, 0x0011D640, 0x0072511A);  // 00725115 call 0x0011D640
    c.eax = R32(0x921FDCu);  // 0072511A mov eax, [0x00921FDC]
    if (c.eax != c.esi) {  // 00725121 jz 0x00725128
        c.eax = c.eax + 0x4u;  // 00725123 add eax, 0x04
        goto loc_0072512A;  // 00725126 jmp 0x0072512A
    }
    c.eax = 0u;  // 00725128 xor eax, eax
loc_0072512A:
    c.edi = R32(c.eax);  // 0072512A mov edi, [eax]
    Push(c, 0xCu);  // 0072512C push 0x0C
    CallAt(c, R32(0x922928u), 0x00725134);  // 0072512E call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00725134 add esp, 0x04
    if (c.eax != c.esi) {  // 00725139 jz 0x0072514D
        W32(c.eax, 0x7F5BA0u);  // 0072513B mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x723710u);  // 00725141 mov dword ptr [eax+0x04], 0x723710
        W32(c.eax + 0x8u, c.edi);  // 00725148 mov [eax+0x08], edi
        goto loc_0072514F;  // 0072514B jmp 0x0072514F
    }
    c.eax = 0u;  // 0072514D xor eax, eax
loc_0072514F:
    Push(c, c.esi);  // 0072514F push esi
    Push(c, c.eax);  // 00725150 push eax
    Push(c, c.edi);  // 00725151 push edi
    Push(c, c.esi);  // 00725152 push esi
    Push(c, c.esi);  // 00725153 push esi
    Push(c, c.esi);  // 00725154 push esi
    CallAt(c, R32(0x92216Cu), 0x0072515B);  // 00725155 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0072515B add esp, 0x18
    Push(c, 0x81CCC0u);  // 0072515E push 0x81CCC0
    c.ecx = c.esp + 0xCu;  // 00725163 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0072516C);  // 00725167 call 0x0011EB50
    Push(c, 0x83AA58u);  // 0072516C push 0x83AA58
    Push(c, c.ecx);  // 00725171 push ecx
    W32(c.esp + 0x14u, c.esp);  // 00725172 mov [esp+0x14], esp
    c.edi = c.esp;  // 00725176 mov edi, esp
    Push(c, c.esi);  // 00725178 push esi
    Push(c, c.esi);  // 00725179 push esi
    Push(c, c.esi);  // 0072517A push esi
    c.ecx = c.esp + 0x1Cu;  // 0072517B lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0072517F push 0xD786B4C
    Push(c, c.ecx);  // 00725184 push ecx
    W8(c.esp + 0x4Cu, uint8_t(0x3u));  // 00725185 mov byte ptr [esp+0x4C], 0x03
    CallAt(c, R32(0x9221C4u), 0x00725190);  // 0072518A call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00725190 add esp, 0x14
    W32(c.edi, c.eax);  // 00725193 mov [edi], eax
    CallAt(c, 0x0011E750, 0x0072519A);  // 00725195 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 0072519A add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 0072519D lea ecx, [esp+0x08]
    W8(c.esp + 0x30u, uint8_t(0x1u));  // 007251A1 mov byte ptr [esp+0x30], 0x01
    CallAt(c, 0x0011D640, 0x007251AB);  // 007251A6 call 0x0011D640
    c.ecx = R32(c.esp + 0x28u);  // 007251AB mov ecx, [esp+0x28]
    c.edi = Pop(c);  // 007251AF pop edi
    W32(c.fs_base, c.ecx);  // 007251B0 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 007251B7 pop esi
    c.esp = c.esp + 0x2Cu;  // 007251B8 add esp, 0x2C
    return Ret(c);  // 007251BB ret
}

// BroLvl_mons1_HashName_QueueNotify_objective_10_complete (00726E00): calls Scr_HashName ("objective 10 complete"), the script interface's Scr_QueueNotify, Scr_Wait, the script interface's GScr_GetNode ("targetname", "delaney_spot100"), the script interface's GScr_SetGoalPosFromNode, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread (notify hashes 0xFFFFFFFF, 0x40000000); sets to 1 the bytes +0x28, +0x0C of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_mons1_HashName_QueueNotify_objective_10_complete(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 00726E00 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00726E06 push 0xFFFFFFFF
    Push(c, 0x3640DDu);  // 00726E08 push 0x3640DD
    Push(c, c.eax);  // 00726E0D push eax
    c.eax = R32(0x921FDCu);  // 00726E0E mov eax, [0x00921FDC]
    W32(c.fs_base, c.esp);  // 00726E13 mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 00726E1A sub esp, 0x0C
    ua = c.eax;
    Push(c, c.esi);  // 00726E1F push esi
    if (ua != 0) {  // 00726E20 jz 0x00726E27
        c.esi = c.eax + 0x4u;  // 00726E22 lea esi, [eax+0x04]
        goto loc_00726E29;  // 00726E25 jmp 0x00726E29
    }
    c.esi = 0u;  // 00726E27 xor esi, esi
loc_00726E29:
    c.eax = c.esp + 0xCu;  // 00726E29 lea eax, [esp+0x0C]
    Push(c, 0x81AAC4u);  // 00726E2D push 0x81AAC4
    Push(c, c.eax);  // 00726E32 push eax
    CallAt(c, 0x0011D890, 0x00726E38);  // 00726E33 call 0x0011D890
    c.eax = R32(c.eax);  // 00726E38 mov eax, [eax]
    c.ecx = R32(c.esi);  // 00726E3A mov ecx, [esi]
    Push(c, c.eax);  // 00726E3C push eax
    Push(c, c.ecx);  // 00726E3D push ecx
    CallAt(c, R32(0x9221A4u), 0x00726E44);  // 00726E3E call [0x009221A4]
    Push(c, 0x40000000u);  // 00726E44 push 0x40000000
    CallAt(c, 0x0011E4F0, 0x00726E4E);  // 00726E49 call 0x0011E4F0
    c.esp = c.esp + 0x14u;  // 00726E4E add esp, 0x14
    Push(c, 0x82DDA8u);  // 00726E51 push 0x82DDA8
    c.ecx = c.esp + 0x10u;  // 00726E56 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00726E5F);  // 00726E5A call 0x0011EB50
    Push(c, 0x81CF84u);  // 00726E5F push 0x81CF84
    c.ecx = c.esp + 0xCu;  // 00726E64 lea ecx, [esp+0x0C]
    W32(c.esp + 0x1Cu, 0x0u);  // 00726E68 mov dword ptr [esp+0x1C], 0x00
    CallAt(c, 0x0011EB50, 0x00726E75);  // 00726E70 call 0x0011EB50
    Push(c, 0x0u);  // 00726E75 push 0x00
    Push(c, 0x0u);  // 00726E77 push 0x00
    c.ecx = c.esp + 0x14u;  // 00726E79 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00726E7D push ecx
    c.edx = c.esp + 0x14u;  // 00726E7E lea edx, [esp+0x14]
    Push(c, c.edx);  // 00726E82 push edx
    W8(c.esp + 0x28u, uint8_t(0x1u));  // 00726E83 mov byte ptr [esp+0x28], 0x01
    CallAt(c, R32(0x9221CCu), 0x00726E8E);  // 00726E88 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 00726E8E add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x4u, c.eax);  // 00726E94 mov [esp+0x04], eax
    if (ua == ub) {  // 00726E98 jnz 0x00726EA2
        W32(c.esp + 0x4u, 0x0u);  // 00726E9A mov dword ptr [esp+0x04], 0x00
    }
    c.eax = R32(0x921FDCu);  // 00726EA2 mov eax, [0x00921FDC]
    c.eax = R32(c.eax + 0xA78u);  // 00726EA7 mov eax, [eax+0xA78]
    c.ecx = c.esp + 0x4u;  // 00726EAD lea ecx, [esp+0x04]
    Push(c, c.ecx);  // 00726EB1 push ecx
    Push(c, c.eax);  // 00726EB2 push eax
    CallAt(c, R32(0x922688u), 0x00726EB9);  // 00726EB3 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 00726EB9 add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 00726EBC lea ecx, [esp+0x08]
    W8(c.esp + 0x18u, uint8_t(0x0u));  // 00726EC0 mov byte ptr [esp+0x18], 0x00
    CallAt(c, 0x0011D640, 0x00726ECA);  // 00726EC5 call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 00726ECA lea ecx, [esp+0x0C]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 00726ECE mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00726EDB);  // 00726ED6 call 0x0011D640
    c.eax = R32(0x921FDCu);  // 00726EDB mov eax, [0x00921FDC]
    if (c.eax != 0) {  // 00726EE2 jz 0x00726EE9
        c.eax = c.eax + 0x4u;  // 00726EE4 add eax, 0x04
        goto loc_00726EEB;  // 00726EE7 jmp 0x00726EEB
    }
    c.eax = 0u;  // 00726EE9 xor eax, eax
loc_00726EEB:
    c.esi = R32(c.eax);  // 00726EEB mov esi, [eax]
    Push(c, 0x10u);  // 00726EED push 0x10
    CallAt(c, R32(0x922928u), 0x00726EF5);  // 00726EEF call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00726EF5 add esp, 0x04
    if (c.eax != 0) {  // 00726EFA jz 0x00726F12
        W32(c.eax, 0x7F4ADCu);  // 00726EFC mov dword ptr [eax], 0x7F4ADC
        W32(c.eax + 0x4u, 0x7267E0u);  // 00726F02 mov dword ptr [eax+0x04], 0x7267E0
        W32(c.eax + 0x8u, c.esi);  // 00726F09 mov [eax+0x08], esi
        W8(c.eax + 0xCu, uint8_t(0x1u));  // 00726F0C mov byte ptr [eax+0x0C], 0x01
        goto loc_00726F14;  // 00726F10 jmp 0x00726F14
    }
    c.eax = 0u;  // 00726F12 xor eax, eax
loc_00726F14:
    Push(c, 0x0u);  // 00726F14 push 0x00
    Push(c, c.eax);  // 00726F16 push eax
    Push(c, c.esi);  // 00726F17 push esi
    Push(c, 0x0u);  // 00726F18 push 0x00
    Push(c, 0x0u);  // 00726F1A push 0x00
    Push(c, 0x0u);  // 00726F1C push 0x00
    CallAt(c, R32(0x92216Cu), 0x00726F24);  // 00726F1E call [0x0092216C]
    c.ecx = R32(c.esp + 0x28u);  // 00726F24 mov ecx, [esp+0x28]
    c.esp = c.esp + 0x18u;  // 00726F28 add esp, 0x18
    W32(c.fs_base, c.ecx);  // 00726F2B mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00726F32 pop esi
    c.esp = c.esp + 0x18u;  // 00726F33 add esp, 0x18
    return Ret(c);  // 00726F36 ret
}

// BroLvl_mons1_Wait_QueueNotify (0072BDE9): calls Scr_Wait, the script interface's Scr_QueueNotify, Scr_WaitTill (2 times), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, BroLvl_kasspass_ReleaseStringB970 (notify hashes 0x3F800000, 0x7B448EC9, 0xFFFFFFFF); threads of BroLvl_mons1_Event6MillFinaleP47; in an SEH frame, its script strings released
void BroLvl_mons1_Wait_QueueNotify(X86Context& c) {
    c.esp = c.esp;  // 0072BDE9 lea esp, [esp]
loc_0072BDF0:
    Push(c, 0x3F800000u);  // 0072BDF0 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x0072BDFA);  // 0072BDF5 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0072BDFA add esp, 0x04
    c.esi = c.esi - 1u;  // 0072BDFD dec esi
    c.eax = 0u;  // 0072BDFE xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) > 0) ? 1u : 0u);  // 0072BE02 setnle al
    if (c.eax != 0) goto loc_0072BDF0;  // 0072BE07 jnz 0x0072BDF0
    goto loc_0072BE29;  // 0072BE09 jmp 0x0072BE29
loc_0072BE29:
    c.eax = R32(0x921FDCu);  // 0072BE29 mov eax, [0x00921FDC]
    if (c.eax != 0) {  // 0072BE30 jz 0x0072BE37
        c.eax = c.eax + 0x4u;  // 0072BE32 add eax, 0x04
        goto loc_0072BE39;  // 0072BE35 jmp 0x0072BE39
    }
    c.eax = 0u;  // 0072BE37 xor eax, eax
loc_0072BE39:
    c.eax = R32(c.eax);  // 0072BE39 mov eax, [eax]
    Push(c, 0x7B448EC9u);  // 0072BE3B push 0x7B448EC9
    Push(c, c.eax);  // 0072BE40 push eax
    CallAt(c, R32(0x9221A4u), 0x0072BE47);  // 0072BE41 call [0x009221A4]
    c.eax = R32(0x921FDCu);  // 0072BE47 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x8u;  // 0072BE4C add esp, 0x08
    if (c.eax != 0) {  // 0072BE51 jz 0x0072BE58
        c.ecx = c.eax + 0x4u;  // 0072BE53 lea ecx, [eax+0x04]
        goto loc_0072BE5A;  // 0072BE56 jmp 0x0072BE5A
    }
    c.ecx = 0u;  // 0072BE58 xor ecx, ecx
loc_0072BE5A:
    c.eax = 0xBC0731A6u;  // 0072BE5A mov eax, 0xBC0731A6
    Push(c, c.eax);  // 0072BE5F push eax
    Push(c, c.ecx);  // 0072BE60 push ecx
    c.ecx = R32(c.ecx);  // 0072BE61 mov ecx, [ecx]
    c.eax = c.esp;  // 0072BE63 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 0072BE65 mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 0072BE69 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0072BE70);  // 0072BE6B call 0x0011E570
    c.eax = R32(0x921FDCu);  // 0072BE70 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x8u;  // 0072BE75 add esp, 0x08
    if (c.eax != 0) {  // 0072BE7A jz 0x0072BE81
        c.ecx = c.eax + 0x4u;  // 0072BE7C lea ecx, [eax+0x04]
        goto loc_0072BE83;  // 0072BE7F jmp 0x0072BE83
    }
    c.ecx = 0u;  // 0072BE81 xor ecx, ecx
loc_0072BE83:
    c.edx = R32(c.ecx);  // 0072BE83 mov edx, [ecx]
    c.eax = 0x68EC6D59u;  // 0072BE85 mov eax, 0x68EC6D59
    Push(c, c.eax);  // 0072BE8A push eax
    Push(c, c.ecx);  // 0072BE8B push ecx
    c.eax = c.esp;  // 0072BE8C mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 0072BE8E mov [esp+0x0C], esp
    W32(c.eax, c.edx);  // 0072BE92 mov [eax], edx
    CallAt(c, 0x0011E570, 0x0072BE99);  // 0072BE94 call 0x0011E570
    c.eax = R32(0x921FDCu);  // 0072BE99 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x8u;  // 0072BE9E add esp, 0x08
    if (c.eax != 0) {  // 0072BEA3 jz 0x0072BEAA
        c.eax = c.eax + 0x4u;  // 0072BEA5 add eax, 0x04
        goto loc_0072BEAC;  // 0072BEA8 jmp 0x0072BEAC
    }
    c.eax = 0u;  // 0072BEAA xor eax, eax
loc_0072BEAC:
    c.esi = R32(c.eax);  // 0072BEAC mov esi, [eax]
    Push(c, 0xCu);  // 0072BEAE push 0x0C
    CallAt(c, R32(0x922928u), 0x0072BEB6);  // 0072BEB0 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0072BEB6 add esp, 0x04
    if (c.eax != 0) {  // 0072BEBB jz 0x0072BECF
        W32(c.eax, 0x7F5BA0u);  // 0072BEBD mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x72B450u);  // 0072BEC3 mov dword ptr [eax+0x04], 0x72B450
        W32(c.eax + 0x8u, c.esi);  // 0072BECA mov [eax+0x08], esi
        goto loc_0072BED1;  // 0072BECD jmp 0x0072BED1
    }
    c.eax = 0u;  // 0072BECF xor eax, eax
loc_0072BED1:
    Push(c, 0x0u);  // 0072BED1 push 0x00
    Push(c, c.eax);  // 0072BED3 push eax
    Push(c, c.esi);  // 0072BED4 push esi
    Push(c, 0x0u);  // 0072BED5 push 0x00
    Push(c, 0x0u);  // 0072BED7 push 0x00
    Push(c, 0x0u);  // 0072BED9 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0072BEE1);  // 0072BEDB call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0072BEE1 add esp, 0x18
    c.ecx = c.esp + 0xCu;  // 0072BEE4 lea ecx, [esp+0x0C]
    W32(c.esp + 0xF4u, 0xFFFFFFFFu);  // 0072BEE8 mov dword ptr [esp+0xF4], 0xFFFFFFFF
    CallAt(c, 0x0052B970, 0x0072BEF8);  // 0072BEF3 call 0x0052B970
    c.ecx = R32(c.esp + 0xECu);  // 0072BEF8 mov ecx, [esp+0xEC]
    W32(c.fs_base, c.ecx);  // 0072BEFF mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0072BF06 pop esi
    c.esp = c.esp + 0xF4u;  // 0072BF07 add esp, 0xF4
    return Ret(c);  // 0072BF0D ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(006D3F00) { decomp::Bro_mons1_rail__event3_endRail_fx(ctx); }
DECOMP_FUNC(006DD5C0) { decomp::BroLvl_mons1_SpawnMillTank(ctx); }
DECOMP_FUNC(006DE470) { decomp::BroLvl_mons1_Sdkfz222Fire(ctx); }
DECOMP_FUNC(006E65D0) { decomp::BroLvl_mons1_MusicPlay_ScrIface_Alloc_BG_MX_MON_Hawkins(ctx); }
DECOMP_FUNC(006EA3F0) { decomp::BroLvl_mons1_GetHealth_WaitTillOutputEnt_KASSPASS_52D8C0_event6_sdks_dead(ctx); }
DECOMP_FUNC(006EDF00) { decomp::BroLvl_mons1_Wait_DynArray_Resize_6EDF00(ctx); }
DECOMP_FUNC(006EECE0) { decomp::BroLvl_mons1_DynArray_Resize_ScrObj_GetString_B18_script_origin(ctx); }
DECOMP_FUNC(006EF020) { decomp::BroLvl_mons1_StartThread_ent_vec_vec_f_TROINA_WaitTill(ctx); }
DECOMP_FUNC(006EFEA0) { decomp::Bro_mons1_mill__Event5_HeadToMill_KillBridgeRunners(ctx); }
DECOMP_FUNC(006F34E0) { decomp::BroLvl_mons1_PlayChaseMusic(ctx); }
DECOMP_FUNC(006FFE60) { decomp::BroLvl_mons1_Spawn_RandomIntRange_script_origin_6FFE60(ctx); }
DECOMP_FUNC(007086D0) { decomp::BroLvl_mons1_ScrEnt_GetAnimname_HashScriptString(ctx); }
DECOMP_FUNC(00708800) { decomp::BroLvl_mons1_ScrEnt_GetAnimname_HashScriptString_708800(ctx); }
DECOMP_FUNC(00708930) { decomp::BroLvl_mons1_ScrEnt_GetAnimname_HashScriptString_708930(ctx); }
DECOMP_FUNC(00725090) { decomp::BroLvl_mons1_Event3AiTrig5(ctx); }
DECOMP_FUNC(00726E00) { decomp::BroLvl_mons1_HashName_QueueNotify_objective_10_complete(ctx); }
DECOMP_FUNC(0072BDE9) { decomp::BroLvl_mons1_Wait_QueueNotify(ctx); }
